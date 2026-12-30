"""Gates over configuration: key sync, nginx copies, env placeholders, production profile."""

import json
import os
import re

from common import GateError, cpp_files, indented, read, require

TRIPLE_RE = re.compile(r'\.(?:get|require)<[^<>]*>\(\s*"([^"]*)"\s*,\s*"([A-Z][A-Z0-9_]*)"', re.S)
GETENV_RE = re.compile(r'(?:std::getenv|env_flag_true)\(\s*"([A-Z][A-Z0-9_]*)"')
HELM_ENV_RE = re.compile(r"(?m)^\s*-\s*name:\s*([A-Z][A-Z0-9_]+)\s*$")
MIN_TRIPLES = 70


def _node_paths(node, prefix=""):
    paths = set()
    if isinstance(node, dict):
        for name, value in node.items():
            path = "%s.%s" % (prefix, name) if prefix else name
            paths.add(path)
            paths |= _node_paths(value, path)
    return paths


def _allowlist(path):
    triples, absent = set(), set()
    for number, raw in enumerate(read(path).splitlines(), 1):
        parts = raw.split("#", 1)[0].split()
        if not parts:
            continue
        if parts[0] == "triple" and len(parts) == 3:
            triples.add((parts[1], parts[2]))
        elif parts[0] == "absent-json" and len(parts) == 2:
            absent.add(parts[1])
        else:
            raise GateError("✗ %s:%d: malformed line: %r (expected 'triple <json.path> <ENV>' or "
                            "'absent-json <json.path>')" % (path.name, number, raw.strip()), code=2)
    return triples, absent


def config_sync(root):
    """Every config read in src/ is in both config JSONs, docs/CONFIG.md and no helm env is stale."""
    require(root, "src", "config/config.json", "config/config.sample.json", "docs/CONFIG.md",
            "docs/config-sync-allowlist.txt")
    extracted, env_only = set(), set()
    for path in cpp_files(root / "src"):
        text = read(path)
        extracted.update(TRIPLE_RE.findall(text))
        env_only.update(GETENV_RE.findall(text))
    if len(extracted) < MIN_TRIPLES:
        raise GateError("✗ extractor found only %d config-read triples in src/ (expected well over %d) — TRIPLE_RE "
                        "no longer matches the codebase's read pattern. Fix scripts/gates/config.py, do not trust "
                        "this run." % (len(extracted), MIN_TRIPLES), code=2)

    allowed, absent = _allowlist(root / "docs/config-sync-allowlist.txt")
    failures = ["stale allowlist entry: 'triple %s %s' is now extracted directly from src/ — remove it from "
                "docs/config-sync-allowlist.txt" % pair for pair in sorted(allowed & extracted)]
    keys = {key for key, _ in extracted | allowed if key}
    failures += ["stale allowlist entry: 'absent-json %s' but nothing in src/ reads that key — remove it from "
                 "docs/config-sync-allowlist.txt" % key for key in sorted(absent - keys)]
    triples = extracted | allowed

    documents = {name: _node_paths(json.loads(read(root / "config" / name)))
                 for name in ("config.json", "config.sample.json")}
    for key, env in sorted(triples):
        if not key or key in absent:
            continue
        failures += ["config key '%s' (env %s) is read in src/ but missing from config/%s" % (key, env, name)
                     for name, paths in documents.items() if key not in paths]
    failures += ["allowlist says 'absent-json %s' but the key IS present in a config json — remove the exemption "
                 "from docs/config-sync-allowlist.txt" % key
                 for key in sorted(absent) if any(key in paths for paths in documents.values())]

    doc = read(root / "docs/CONFIG.md")
    mentioned = set(re.findall(r"`([A-Z][A-Z0-9_]{2,})`", doc))
    rows = set(re.findall(r"(?m)^\|\s*`([A-Z][A-Z0-9_]+)`\s*\|", doc))
    known = {env for _, env in triples} | env_only
    failures += ["env '%s' is read in src/ but not documented in docs/CONFIG.md" % env
                 for env in sorted(known - mentioned)]
    failures += ["stale doc row: docs/CONFIG.md documents env '%s' but nothing in src/ reads it" % env
                 for env in sorted(rows - known)]

    for chart in ("cpp-api", "cpp-worker"):
        deployment = root / "helm" / chart / "templates/deployment.yaml"
        if deployment.is_file():
            failures += ["helm/%s/templates/deployment.yaml sets env '%s' but nothing in src/ reads it — stale or "
                         "misspelled env line" % (chart, env)
                         for env in sorted(set(HELM_ENV_RE.findall(read(deployment))) - known)]
    if failures:
        raise GateError("✗ config-key drift (%d finding(s)):\n%s\n\n"
                        "Fix: a NEW key belongs in config/config.json AND config/config.sample.json\n"
                        "(as a '${ENV:-default}' placeholder matching the code default) AND as a row\n"
                        "in docs/CONFIG.md. A REMOVED/RENAMED key must also leave those copies and\n"
                        "the helm env lists. A read the extractor genuinely cannot see gets a\n"
                        "commented entry in docs/config-sync-allowlist.txt." % (len(failures), indented(failures)))
    return ("✓ config keys in sync: %d extracted read triples (+%d allowlisted), %d env names covered"
            % (len(extracted), len(allowed), len(known)))


HELM_ONLY_LOCATIONS = {"location = /trace-ui.js"}


def _locations(text):
    found = re.findall(r"(?m)^[ \t]*(location[ \t][^{\n]*)", text)
    return {" ".join(line.split()) for line in found}


def _body_sizes(text):
    return sorted(set(re.findall(r"client_max_body_size\s+([0-9]+[kKmMgG]?)", text)))


def nginx_sync(root):
    """frontend/nginx.conf and the helm ConfigMap route the same locations with the same body cap."""
    require(root, "frontend/nginx.conf", "helm/cpp-frontend/templates/configmap.yaml")
    compose = read(root / "frontend/nginx.conf")
    helm = read(root / "helm/cpp-frontend/templates/configmap.yaml")
    ours, theirs = _locations(compose), _locations(helm) - HELM_ONLY_LOCATIONS
    if ours != theirs:
        raise GateError("✗ frontend nginx location sets drifted between the compose copy and the helm ConfigMap:\n"
                        "--- only in frontend/nginx.conf:\n%s\n"
                        "--- only in helm/cpp-frontend/templates/configmap.yaml:\n%s\n"
                        "Add the missing location to the other copy (or, for a deliberate helm-only block,\n"
                        "extend HELM_ONLY_LOCATIONS in scripts/gates/config.py with a reason)."
                        % (indented(sorted(ours - theirs)), indented(sorted(theirs - ours))))
    if _body_sizes(compose) != _body_sizes(helm):
        raise GateError("✗ client_max_body_size drifted: compose=%s helm=%s — uploads will 413 in one environment "
                        "only" % (_body_sizes(compose), _body_sizes(helm)))
    return "✓ frontend nginx configs in sync (%d locations, body cap %s)" % (len(ours), ", ".join(_body_sizes(compose)))


PLACEHOLDER = re.compile(r"\$\{([A-Z_][A-Z0-9_]*)(:-[^}]*)?\}")


def _strings(node, path=""):
    if isinstance(node, dict):
        for name, value in node.items():
            yield from _strings(value, "%s.%s" % (path, name) if path else name)
    elif isinstance(node, list):
        for index, value in enumerate(node):
            yield from _strings(value, "%s.%d" % (path, index))
    elif isinstance(node, str):
        yield path, node


def env_check(root, config="config/config.json"):
    """Every `${VAR}` placeholder without a default is set in the environment."""
    if not (root / config).is_file():
        raise GateError("error: %s not found" % config, code=2)
    missing = [(path, name) for path, value in _strings(json.loads(read(root / config)))
               for name, default in PLACEHOLDER.findall(value) if not default and name not in os.environ]
    if missing:
        raise GateError("\n".join("  %-46s %s" % pair for pair in missing)
                        + "\n\n✗ %d placeholder(s) in %s are unset and have no default.\n"
                        "  Set them in your shell or via direnv/.envrc before running the app." % (len(missing), config))
    return "✓ all required env placeholders in %s are satisfied" % config


WEAK_PASSWORDS = {"", "postgres", "password", "changeme", "admin", "root", "123456"}


def _lookup(document, path):
    for name in path.split("."):
        document = document.get(name) if isinstance(document, dict) else None
    return document


def prod_check(root, config="config/config.production.json"):
    """Semantic production gate: auth on, fail-closed limiter, strong secrets."""
    if not (root / config).is_file():
        raise GateError("error: %s not found" % config, code=2)
    document = json.loads(read(root / config))
    results = []

    def check(ok, passed, failed):
        results.append(("✓ " + passed) if ok else ("✗ " + failed))

    def resolved(path, env):
        if os.environ.get(env):
            return os.environ[env]
        value = _lookup(document, path)
        return "" if value is None or value is False else str(value).lower() if value is True else str(value)

    mode = resolved("auth.mode", "AUTH_MODE")
    check(mode in ("jwt", "bearer"), "auth.mode = %s" % mode,
          "auth.mode unresolved placeholder ('%s') — set AUTH_MODE" % mode if "${" in mode
          else "auth.mode = '%s' (must be jwt or bearer in production)" % mode)
    if mode == "jwt":
        secret = os.environ.get("JWT_SECRET", "")
        if not secret:
            check(False, "", "JWT_SECRET is unset")
        elif len(secret) < 32:
            check(False, "", "JWT_SECRET is shorter than 32 chars (have %d) — use 'openssl rand -hex 32'"
                  % len(secret))
        else:
            check(not any(word in secret for word in ("dev", "test", "secret", "change")),
                  "JWT_SECRET set (%d chars)" % len(secret), "JWT_SECRET looks like a dev placeholder")
    if _lookup(document, "auth.cookies.enabled") in (True, "true"):
        check(_lookup(document, "auth.cookies.secure") in (True, "true"), "auth.cookies.secure = true",
              "auth.cookies.secure must be true in production (cookies over https only)")
    check(_lookup(document, "rate_limit.enabled") in (True, "true"), "rate_limit.enabled = true",
          "rate_limit.enabled must be true in production")
    check(_lookup(document, "rate_limit.fail_open") in (False, "false"), "rate_limit.fail_open = false",
          "rate_limit.fail_open must be false (Redis outage must not disable the limiter)")
    check(_lookup(document, "rate_limit.protected_requests") is not None,
          "rate_limit.protected_requests set (login/register/reset throttled)",
          "rate_limit.protected_requests must be set so the public auth endpoints are rate-limited")
    check(resolved("docs.enabled", "DOCS_ENABLED") in ("false", ""), "docs.enabled = false",
          "docs.enabled must be false in production (Swagger UI exposes the surface)")
    check(os.environ.get("DATABASE_REQUIRE_SECURE_PASSWORD") == "true", "DATABASE_REQUIRE_SECURE_PASSWORD=true",
          "set DATABASE_REQUIRE_SECURE_PASSWORD=true so weak DB passwords abort boot")
    check(os.environ.get("DATABASE_PASSWORD", "") not in WEAK_PASSWORDS, "DATABASE_PASSWORD set",
          "DATABASE_PASSWORD is unset or a known-weak default")
    check(_lookup(document, "logging.format") == "json", "logging.format = json",
          "logging.format should be json in production")
    try:
        env_check(root, config)
        check(True, "env-check: all required placeholders satisfied", "")
    except GateError:
        check(False, "", "env-check found unsatisfied placeholders — run: python3 scripts/gates env-check %s" % config)

    report = "\n".join(["== prod-check: %s ==" % config, *results, "",
                        "NOTE: also run 'make helm-validate' — it checks the rendered Helm deploy-path",
                        "      (rate-limit fail-open, auth mode/cookies, no committed secrets)."])
    failed = sum(1 for line in results if line.startswith("✗"))
    if failed:
        raise GateError("%s\n\nprod-check FAILED: %d issue(s)." % (report, failed))
    return report + "\n\nprod-check passed — configuration is production-shaped."
