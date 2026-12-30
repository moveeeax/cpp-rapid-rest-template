"""Proves the gates bite: each passes a copy of the tracked tree and fails a broken one.

    python3 -m unittest discover -s scripts/gates -v

The helm cases need helm on PATH; without it they fail rather than skip.
"""

import contextlib
import io
import os
import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))

import config  # noqa: E402
import helm  # noqa: E402
import modules  # noqa: E402
import release  # noqa: E402
import source  # noqa: E402
from common import GateError  # noqa: E402

REPO = Path(__file__).resolve().parents[2]

VERSION_PATHS = ("CMakeLists.txt", "CHANGELOG.md", "helm")
NGINX_PATHS = ("frontend/nginx.conf", "helm/cpp-frontend/templates/configmap.yaml")
CONFIG_PATHS = ("src", "config/config.json", "config/config.sample.json", "docs/CONFIG.md",
                "docs/config-sync-allowlist.txt", "helm/cpp-api/templates/deployment.yaml",
                "helm/cpp-worker/templates/deployment.yaml")


def edit(tree, path, pattern, replacement, expected=1, count=0):
    """Regex edit that fails loudly when its anchor moved: a no-op mutation proves nothing."""
    target = tree / path
    text, found = re.subn(pattern, replacement, target.read_text(encoding="utf-8"), count=count)
    if found != expected:
        raise AssertionError("%s: anchor %r matched %d time(s), expected %d" % (path, pattern, found, expected))
    target.write_text(text, encoding="utf-8")


def append(tree, path, line):
    target = tree / path
    if not target.is_file():
        raise AssertionError("%s is gone — re-point the case" % path)
    with open(target, "a", encoding="utf-8") as handle:
        handle.write("\n// planted by test_gates.py\n%s\n" % line)


class GateCase(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.tree = Path(directory.name)

    def assert_bites(self, gate, paths, mutate, *needles):
        tracked = subprocess.run(["git", "-C", str(REPO), "ls-files", "-z", "--", *paths],
                                 check=True, capture_output=True, text=True).stdout.split("\0")
        for name in filter(None, tracked):
            (self.tree / name).parent.mkdir(parents=True, exist_ok=True)
            shutil.copy(REPO / name, self.tree / name)
        gate(self.tree)  # the control: a healthy tree must pass
        mutate(self.tree)
        with self.assertRaises(GateError) as caught:
            gate(self.tree)
        for needle in needles:
            self.assertIn(needle, str(caught.exception))


class ModuleRemoval(GateCase):
    def test_every_module_can_be_removed_and_the_gates_still_pass(self):
        names = sorted(p.name for p in (REPO / "src/modules").iterdir() if p.is_dir())
        self.assertTrue(names)
        tracked = subprocess.run(["git", "-C", str(REPO), "ls-files", "-z"],
                                 check=True, capture_output=True, text=True).stdout.split("\0")
        for name in names:
            with self.subTest(module=name), tempfile.TemporaryDirectory() as directory:
                tree = Path(directory)
                for path in filter(None, tracked):
                    if (REPO / path).is_file():
                        (tree / path).parent.mkdir(parents=True, exist_ok=True)
                        shutil.copy(REPO / path, tree / path)
                modules.remove(tree, name)
                self.assertFalse((tree / "src/modules" / name).exists())
                # config-sync is left out on purpose: it is the gate that lists
                # the config keys and chart values still to be deleted by hand.
                for gate in (source.openapi_drift, source.routes, source.module_deps, source.test_buckets):
                    with contextlib.redirect_stdout(io.StringIO()):
                        gate(tree)


class SourceGates(GateCase):
    PATHS = ("src", "docs/openapi.yaml")

    def test_a_route_outside_the_module_switch_is_caught(self):
        self.assert_bites(source.routes, self.PATHS,
                          lambda tree: edit(tree, "src/modules/billing/Module.cpp", r"/api/v1/admin/billing/\*",
                                            "/api/v1/admin/nothing/*"),
                          "billing: route /api/v1/admin/billing/payments")

    def test_undocumented_route(self):
        self.assert_bites(
            source.openapi_drift, self.PATHS,
            lambda t: append(t, "src/app/HealthController.hpp",
                             'ADD_METHOD_TO(HealthController::ghost, "/api/v1/selftest-ghost", Get);'),
            "missing from openapi.yaml", "get /api/v1/selftest-ghost")

    def test_spec_method_flip(self):
        self.assert_bites(
            source.openapi_drift, self.PATHS,
            lambda t: edit(t, "docs/openapi.yaml", r"(?m)^(  /api/v1/jobs:\n)    get:", r"\1    put:"),
            "missing from openapi.yaml", "get /api/v1/jobs",
            "no controller serves", "put /api/v1/jobs")

    def test_unversioned_route(self):
        self.assert_bites(
            source.routes, ("src",),
            lambda t: append(t, "src/app/HealthController.hpp",
                             'ADD_METHOD_TO(HealthController::ghost, "/api/selftest-unversioned", Get);'),
            "UNVERSIONED API route(s)", "/api/selftest-unversioned")

    def test_module_named_outside_the_lists(self):
        self.assert_bites(
            source.module_deps, ("src",),
            lambda t: append(t, "src/app/Core.cpp", '#include "modules/billing/Module.hpp"'),
            "only app/Api.hpp and app/Features.cpp name modules")

    def test_bucket_duplicate_in_integration(self):
        self.assert_bites(
            source.test_buckets, ("tests/unit", "tests/integration", "tests/api"),
            lambda t: append(t, "tests/integration/test_account_flow.cpp", "TEST(AuthTest, Planted) {}"),
            "appear in BOTH unit and integration buckets", "AuthTest")

    def test_bucket_duplicate_in_api(self):
        self.assert_bites(
            source.test_buckets, ("tests/unit", "tests/integration", "tests/api"),
            lambda t: append(t, "tests/api/test_api_endpoints.cpp", "TEST(Base64Test, Planted) {}"),
            "appear in BOTH unit and integration buckets", "Base64Test")

    def test_include_cycle(self):
        self.assert_bites(
            source.module_deps, ("src",),
            lambda t: append(t, "src/platform/jobs/Jobs.hpp", '#include "platform/webhooks/Webhooks.hpp"'),
            "include cycle between directories", "platform/webhooks")

    def test_platform_includes_app(self):
        self.assert_bites(
            source.module_deps, ("src",),
            lambda t: append(t, "src/platform/http/Guards.hpp", '#include "app/Core.hpp"'),
            "forbidden dependency platform -> app", 'src/platform/http/Guards.hpp includes "app/Core.hpp"')


class ReleaseGates(GateCase):
    def test_phantom_release_heading(self):
        self.assert_bites(
            release.versions, VERSION_PATHS,
            lambda t: edit(t, "CHANGELOG.md", r"## \[Unreleased\]", "## [Unreleased]\n\n## [99.99.99] — 2099-01-01"),
            "version drift", "newest release heading [99.99.99]")

    def test_heading_format(self):
        def debracket(tree):
            path = tree / "CHANGELOG.md"
            path.write_text(re.sub(r"(?m)^## \[(\d[0-9.]*)\]", r"## \1", path.read_text(encoding="utf-8")),
                            encoding="utf-8")

        self.assert_bites(release.versions, VERSION_PATHS, debracket, "could not parse a released '## [x.y.z]' heading")

    def test_helm_tag_drift(self):
        self.assert_bites(
            release.versions, VERSION_PATHS,
            lambda t: edit(t, "helm/cpp-env/values-stage.yaml", release.TAG_PIN, r"\g<1>9.9.9\g<3>", count=1),
            'helm image tag drift: helm/cpp-env/values-stage.yaml pins tag "9.9.9"')

    def test_appversion_drift(self):
        self.assert_bites(
            release.versions, VERSION_PATHS,
            lambda t: edit(t, "helm/cpp-api/Chart.yaml", release.APP_VERSION, r"\g<1>0.0.1\g<3>"),
            'appVersion drift: helm/cpp-api/Chart.yaml has appVersion "0.0.1"')

    def test_unknown_fragment_type(self):
        self.assert_bites(
            release.changelog, ("changelog.d",),
            lambda t: os.rename(t / "changelog.d/README.md", t / "changelog.d/planted.badtype.md"),
            "changelog.d/planted.badtype.md", "unknown type 'badtype'")


class ReleaseCommand(unittest.TestCase):
    def test_release_bumps_every_version_point(self):
        with tempfile.TemporaryDirectory() as directory:
            tree = Path(directory)
            paths = [*VERSION_PATHS, "changelog.d"]
            tracked = subprocess.run(["git", "-C", str(REPO), "ls-files", "-z", "--", *paths],
                                     check=True, capture_output=True, text=True).stdout.split("\0")
            for name in filter(None, tracked):
                (tree / name).parent.mkdir(parents=True, exist_ok=True)
                shutil.copy(REPO / name, tree / name)
            (tree / "changelog.d/planted.fixed.md").write_text("Planted fix.\n", encoding="utf-8")
            with contextlib.redirect_stdout(io.StringIO()):
                release.release(tree, "99.0.0")
            release.versions(tree)
            text = (tree / "CHANGELOG.md").read_text(encoding="utf-8")
            self.assertIn("## [99.0.0]", text)
            self.assertIn("- Planted fix.", text)
            self.assertFalse((tree / "changelog.d/planted.fixed.md").exists())
            with self.assertRaises(GateError):
                release.release(tree, "99.0.0")


class ConfigGates(GateCase):
    def test_nginx_location_drift(self):
        self.assert_bites(
            config.nginx_sync, NGINX_PATHS,
            lambda t: edit(t, "frontend/nginx.conf", r"(?m)^(\s*location = /healthz .*)$",
                           r"\1\n    location = /selftest-drift { return 404; }"),
            "location sets drifted", "only in frontend/nginx.conf", "location = /selftest-drift")

    def test_nginx_body_cap(self):
        def cap(tree):
            path = tree / "frontend/nginx.conf"
            text, found = re.subn(r"client_max_body_size\s+[0-9]+[kKmMgG]?", "client_max_body_size 999m",
                                  path.read_text(encoding="utf-8"))
            self.assertTrue(found)
            path.write_text(text, encoding="utf-8")

        self.assert_bites(config.nginx_sync, NGINX_PATHS, cap,
                          "client_max_body_size drifted", "will 413 in one environment only")

    def test_unregistered_config_key(self):
        read_call = 'cfg.get<int>("selftest.planted_key", "SELFTEST_PLANTED_KEY", 1);'
        self.assert_bites(
            config.config_sync, CONFIG_PATHS,
            lambda t: append(t, "src/app/Core.cpp", "static void planted_(Config::AppConfig& cfg) { %s }" % read_call),
            "config key 'selftest.planted_key'", "missing from config/config.json",
            "missing from config/config.sample.json", "env 'SELFTEST_PLANTED_KEY'")

    def test_removed_config_doc_row(self):
        self.assert_bites(
            config.config_sync, CONFIG_PATHS,
            lambda t: edit(t, "docs/CONFIG.md", r"(?m)^\|\s*`MAIL_TIMEOUT_SEC`.*\n", ""),
            "env 'MAIL_TIMEOUT_SEC' is read in src/ but not documented in docs/CONFIG.md")


class HelmGate(GateCase):
    def test_prod_limiter_fails_open(self):
        self.assert_bites(
            helm.helm_render, ("helm",),
            lambda t: edit(t, "helm/cpp-api/values-prod.example.yaml", r"(?m)^(\s*)failOpen: false\b",
                           r"\1failOpen: true"),
            "rate limiter is fail-OPEN", "Set rateLimit.failOpen=false.")

    def test_committed_jwt_secret(self):
        self.assert_bites(
            helm.helm_render, ("helm",),
            lambda t: edit(t, "helm/cpp-env/values.yaml", r'(?m)^(\s*)jwtSecret: ""', r'\1jwtSecret: "planted"',
                           expected=3),
            "rendered Secret carries a committed credential (jwt-secret)")


if __name__ == "__main__":
    unittest.main()
