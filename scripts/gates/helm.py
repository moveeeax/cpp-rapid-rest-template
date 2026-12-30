"""Render the charts and assert deploy-path invariants. Needs helm and PyYAML."""

import re
import shutil
import subprocess

from common import GateError

CREDENTIAL_KEYS = re.compile(r"^(password|database-password|redis-password|jwt-secret|mail-smtp-password|s3-secret-key)$")


def _helm(*arguments):
    done = subprocess.run(["helm", *map(str, arguments)], capture_output=True, text=True)
    if done.returncode:
        raise GateError("FAIL: helm %s\n%s%s" % (" ".join(map(str, arguments)), done.stdout, done.stderr))
    return done.stdout


def _render(*arguments):
    import yaml

    return [doc for doc in yaml.safe_load_all(_helm("template", *arguments)) if doc]


def _find(documents, kind, name=None):
    return [d for d in documents if d.get("kind") == kind and (name is None or d["metadata"]["name"] == name)]


def _env(documents, name, deployment=None):
    for found in _find(documents, "Deployment", deployment):
        for entry in found["spec"]["template"]["spec"]["containers"][0].get("env") or []:
            if entry["name"] == name:
                return str(entry.get("value") or "")
    return ""


def _check(ok, message):
    if not ok:
        raise GateError("FAIL: " + message)


def _no_committed_credentials(label, documents):
    leaked = sorted({key for secret in _find(documents, "Secret")
                     for block in ("data", "stringData")
                     for key, value in (secret.get(block) or {}).items()
                     if value not in (None, "") and CREDENTIAL_KEYS.match(key)})
    _check(not leaked, "%s: rendered Secret carries a committed credential (%s) — tracked overlays must leave these "
                       "empty and take them via --set / external-secrets" % (label, " ".join(leaked)))


def helm_render(root):
    """The umbrella renders, ports and hosts line up, no overlay commits a credential."""
    if not shutil.which("helm"):
        raise GateError("helm not installed", code=2)
    try:
        import yaml  # noqa: F401
    except ImportError:
        raise GateError("the python3 'yaml' module (PyYAML) is required", code=2) from None
    chart = root / "helm/cpp-env"
    ci = chart / "values-ci.yaml"
    _helm("dependency", "build", chart)
    _helm("lint", chart, "-f", ci)

    rendered = _render("ci-smoke", chart, "-f", ci)
    for name, label in (("api", "api"), ("app", "app/web")):
        ports = [d["spec"]["rules"][0]["http"]["paths"][0]["backend"]["service"]["port"].get("number")
                 for d in _find(rendered, "Ingress", name)]
        _check(ports == [8080], "%s ingress backend port != 8080" % label)
    _check(_env(rendered, "MAIL_VIA_JOBS", "api") == "true",
           "MAIL_VIA_JOBS not rendered =true on api (set cpp-api.mail.enabled=true)")
    hosts = [d["spec"]["rules"][0]["host"] for d in _find(rendered, "Ingress", "api")]
    _check(hosts == ["api.ci.ci.example.test"], "api ingress host did not expand from baseDomain (got: %s)" % hosts)
    null_ports = [p for s in _find(rendered, "Service") for p in s["spec"].get("ports", []) if p.get("port") is None]
    _check(not null_ports, "%d service port(s) rendered null" % len(null_ports))

    minimal = _render("ci-smoke", chart, "-f", ci, "-f", chart / "values-minimal.yaml")
    workloads = [d["metadata"]["name"].lower() for d in minimal if d.get("kind") in ("Deployment", "StatefulSet")]
    for unwanted in ("kafka", "jaeger"):
        _check(not any(unwanted in w for w in workloads), "values-minimal still renders a %s workload" % unwanted)

    api = root / "helm/cpp-api"
    prod = _render("prod-smoke", api, "-f", api / "values-prod.example.yaml")
    for name, value, why in (
            ("RATE_LIMIT_ENABLED", "true", "prod overlay: RATE_LIMIT_ENABLED != true (login is unthrottled)"),
            ("RATE_LIMIT_FAIL_OPEN", "false", "prod overlay: rate limiter is fail-OPEN — a Redis outage disables the "
                                              "brute-force throttle on login. Set rateLimit.failOpen=false."),
            ("AUTH_MODE", "jwt", "prod overlay: AUTH_MODE != jwt (endpoints would be public)"),
            ("AUTH_COOKIE_SECURE", "true", "prod overlay: AUTH_COOKIE_SECURE != true (__Host- cookies need Secure)")):
        _check(_env(prod, name) == value, why)
    for name in ("DATABASE_PASSWORD", "JWT_SECRET"):
        _check(not _env(prod, name), "prod overlay: %s carries a plaintext value — pass it via --set / "
                                     "external-secrets, never a tracked overlay" % name)
    _no_committed_credentials("cpp-api values-prod.example.yaml", prod)

    _no_committed_credentials("umbrella defaults (values.yaml)", _render("env-smoke", chart))
    for overlay in ("values-stage.yaml", "values-demo.yaml", "values-minimal.yaml"):
        _check((chart / overlay).is_file(), "env overlay %s is gone — update the list in scripts/gates/helm.py" % overlay)
        _no_committed_credentials("umbrella + " + overlay, _render("env-smoke", chart, "-f", chart / overlay))
    return "✓ helm render: all assertions passed"
