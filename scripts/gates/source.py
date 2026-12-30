"""Gates over src/ and tests/: routes, OpenAPI paths, test buckets, layers."""

import graphlib
import re

from common import GateError, cpp_files, indented, read, require

REGEX_ROUTE = re.compile(r'ADD_METHOD_VIA_REGEX\(\s*[\w:]+\s*,\s*"([^"]+)\(\.\*\)"\s*,\s*([A-Za-z_:]+)')
HANDLER_CALL = re.compile(r'registerHandler\(\s*"(/[^"]*)"')
ROUTE_MACRO = re.compile(r'ADD_METHOD_TO\(\s*[\w:]+\s*,\s*"([^"]+)"\s*,\s*([A-Za-z_:]+)')
# Swagger UI and the spec itself are not part of the API they describe.
UNDOCUMENTED = ("/api/v1/docs", "/api/v1/openapi.yaml")
HTTP_METHODS = ("get", "post", "put", "delete", "patch", "options", "head")


def _normalize(method, path):
    return ("%s %s" % (method, re.sub(r"\{[^}]+\}", ":id", path))).lower()


def _spec_operations(text):
    """(method, path) pairs of the `paths:` block, read without a YAML library."""
    operations, in_paths, path = set(), False, None
    for line in text.splitlines():
        if line.startswith("paths:"):
            in_paths = True
            continue
        if line and not line[0].isspace():
            in_paths = False
        if not in_paths:
            continue
        found = re.match(r"  (/[^:]*):", line)
        if found:
            path = found.group(1)
            continue
        found = re.match(r"    (%s):" % "|".join(HTTP_METHODS), line)
        if found and path:
            operations.add(_normalize(found.group(1), path))
    return operations


def _declared(root):
    """(METHOD, path) of every ADD_METHOD_TO under src/."""
    require(root, "src")
    declared = []
    for header in sorted((root / "src").rglob("*Controller.hpp")):
        declared += [(method.split("::")[-1].upper(), path) for path, method in ROUTE_MACRO.findall(read(header))]
        declared += [(method.split("::")[-1].upper(), path + "{1}") for path, method in REGEX_ROUTE.findall(read(header))]
    if not declared:
        raise GateError("no ADD_METHOD_TO found under src/ — the gate would check nothing")
    return declared


def openapi_drift(root):
    """The controllers and docs/openapi.yaml list the same operations."""
    require(root, "docs/openapi.yaml")
    code = {_normalize(m, p) for m, p in _declared(root)}
    # Documentation endpoints are registered as lambdas, not controller methods.
    middleware = root / "src/platform/http/Middleware.cpp"
    if middleware.is_file():
        code |= {_normalize("get", p) for p in HANDLER_CALL.findall(read(middleware))}
    spec = _spec_operations(read(root / "docs/openapi.yaml"))
    undocumented = {_normalize("get", p) for p in UNDOCUMENTED}
    problems = []
    if code - spec - undocumented:
        problems.append("✗ routes in the code but missing from openapi.yaml:\n"
                        + indented(sorted(code - spec - undocumented)))
    if spec - code:
        problems.append("✗ operations in openapi.yaml that no controller serves:\n" + indented(sorted(spec - code)))
    if problems:
        raise GateError("\n".join(problems))
    return "✓ OpenAPI spec is in sync with the controllers (%d operations)" % len(spec)


# Routes that stay up while their module is off.
ALWAYS_ON = {"/sitemap.xml"}


def _switched_routes(root):
    """A module with a master switch lists every route of its controllers in Platform::Feature."""
    problems = []
    for switch in sorted((root / "src/modules").glob("*/Enabled.hpp")):
        module = switch.parent
        source = read(module / "Module.cpp")
        listed = re.search(r'\.routes\s*=\s*((?:"[^"]*"\s*)+)', source)
        if not listed or ".enabled" not in source:
            problems.append("%s: has Enabled.hpp, but Module.cpp sets no .routes and .enabled" % module.name)
            continue
        patterns = "".join(re.findall(r'"([^"]*)"', listed.group(1))).split(",")
        for header in sorted(module.rglob("*Controller.hpp")):
            text = read(header)
            paths = [path for path, _ in ROUTE_MACRO.findall(text)] + [p + "{1}" for p, _ in REGEX_ROUTE.findall(text)]
            for path in paths:
                covered = any(path.startswith(p[:-1]) if p.endswith("*") else path == p for p in patterns)
                if not covered and path not in ALWAYS_ON:
                    problems.append("%s: route %s answers while the module is off (add it to .routes)"
                                    % (module.name, path))
    return problems


def routes(root):
    """Every /api route is versioned; a module switch covers the module's routes."""
    declared = _declared(root)
    unversioned = sorted({p for _, p in declared if p.startswith("/api/") and not re.match(r"/api/v[0-9]+/", p)})
    if unversioned:
        raise GateError("UNVERSIONED API route(s) — must be /api/v<N>/... (see docs/adr/0006-api-versioning.md):\n"
                        + indented(unversioned))
    open_while_off = _switched_routes(root)
    if open_while_off:
        raise GateError("switched-off modules would still serve routes:\n" + indented(open_while_off))
    return "✓ routes: %d declared, /api routes versioned, module switches cover theirs" % len(declared)


def test_buckets(root):
    """A suite name lives either in tests/unit or in tests/{integration,api}."""

    def suites(*directories):
        names = set()
        tests = root / "tests"
        for directory in directories:
            for path in [*(tests / directory).rglob("*.cpp"), *tests.glob("modules/*/%s/*.cpp" % directory)]:
                names.update(re.findall(r"TEST(?:_F)?\(([A-Za-z0-9_]+),", read(path)))
        return names

    unit, integration = suites("unit"), suites("integration", "api")
    overlap = sorted(unit & integration)
    if overlap:
        raise GateError("ERROR: suite name(s) appear in BOTH unit and integration buckets:\n"
                        + indented(overlap) + "\nRename one of the conflicting suites.")
    if not unit or not integration:
        raise GateError("no TEST suites found in one of the buckets — the gate would check nothing")
    return ("✓ test buckets OK: %d unit suite(s) in tests/unit/, %d integration suite(s) in tests/{integration,api}/"
            % (len(unit), len(integration)))


LAYER_ROOTS = ("app", "core", "modules", "platform")
MODULE_LISTS = ("app/Api.hpp", "app/Features.cpp")


def _unit_of(path):
    parts = path.split("/")
    if parts[0] == "app":
        return "app"
    if parts[0] == "platform":
        return "platform/utils" if parts[1:2] == ["utils"] else "platform"
    if parts[0] in ("core", "modules"):
        return "/".join(parts[:2])
    return None


def _allowed(source, target):
    if source == target or source == "app":
        return True
    if source == "platform/utils":
        return False
    if source in ("platform", "core/users"):
        return target.startswith("platform")
    return target.startswith("platform") or target == "core/users"


def module_deps(root):
    """Includes follow the layer rules of ADR 0008 and form no directory cycle."""
    require(root, "src")
    src = root / "src"
    problems, edges, seen = [], {}, 0
    for path in cpp_files(src):
        relative = path.relative_to(src).as_posix()
        if relative.split("/")[0] not in LAYER_ROOTS:
            problems.append("ERROR: src/%s is outside app/, core/, modules/ and platform/" % relative)
            continue
        for included in re.findall(r'(?m)^\s*#include\s+"([^"]+)"', read(path)):
            if included == "version.hpp":  # generated from app/version.hpp.in
                included = "app/version.hpp"
            seen += 1
            if relative.startswith("app/") and included.startswith("modules/") and relative not in MODULE_LISTS:
                problems.append('ERROR: src/%s includes "%s": only %s name modules, so that a module can be '
                                "removed there" % (relative, included, " and ".join(MODULE_LISTS)))
            source, target = _unit_of(relative), _unit_of(included)
            if target is None:
                problems.append('ERROR: src/%s includes "%s": write project includes from src/ '
                                "(platform/..., core/..., modules/..., app/...)" % (relative, included))
            elif not _allowed(source, target):
                problems.append('ERROR: forbidden dependency %s -> %s: src/%s includes "%s"'
                                % (source, target, relative, included))
            here = "/".join(relative.split("/")[:2])
            there = "/".join(included.split("/")[:2])
            if here != there and not here.startswith("app/"):
                edges.setdefault(here, set()).add(there)
    if not seen:
        raise GateError("no project includes found under src/ — the gate would check nothing")
    try:
        graphlib.TopologicalSorter(edges).prepare()
    except graphlib.CycleError as error:
        problems.append("ERROR: include cycle between directories:\n" + indented(error.args[1]))
    if problems:
        raise GateError("\n".join(problems))
    return "✓ layers OK: %d project include(s) follow docs/adr/0008-feature-layout.md" % seen
