"""Gates over src/ and tests/: routes, OpenAPI paths, test buckets, layers."""

import graphlib
import re

from common import GateError, cpp_files, indented, read, require

ENDPOINT_ROW = re.compile(r'"([A-Z]+)",\s*"(/[^"]*)"')
ROUTE_MACRO = re.compile(r'ADD_METHOD_TO\(\s*[\w:]+\s*,\s*"([^"]+)"\s*,\s*([A-Za-z_:]+)')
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


def openapi_drift(root):
    """Api::get_endpoints() and docs/openapi.yaml list the same operations."""
    require(root, "src/app/Endpoints.hpp", "docs/openapi.yaml")
    code = {_normalize(m, p) for m, p in ENDPOINT_ROW.findall(read(root / "src/app/Endpoints.hpp"))}
    spec = _spec_operations(read(root / "docs/openapi.yaml"))
    problems = []
    if code - spec:
        problems.append("✗ (method, path) tuples in Api::get_endpoints() but missing from openapi.yaml:\n"
                        + indented(sorted(code - spec)))
    if spec - code:
        problems.append("✗ (method, path) tuples in openapi.yaml but not registered in Api::get_endpoints():\n"
                        + indented(sorted(spec - code)))
    if problems:
        raise GateError("\n".join(problems))
    return "✓ OpenAPI spec is in sync with Api::get_endpoints() (%d operations)" % len(code)


def routes(root):
    """Every ADD_METHOD_TO is in the registry, and every /api route is versioned."""
    require(root, "src/app/Endpoints.hpp")

    def key(method, path):
        return "%s %s" % (method, re.sub(r"\{[^}]*\}", "{}", path))

    rows = ENDPOINT_ROW.findall(read(root / "src/app/Endpoints.hpp"))
    registry = {key(m, p) for m, p in rows}
    declared = []
    for header in sorted((root / "src").rglob("*Controller.hpp")):
        declared += [(method.split("::")[-1].upper(), path) for path, method in ROUTE_MACRO.findall(read(header))]
    if not declared:
        raise GateError("no ADD_METHOD_TO found under src/ — the gate would check nothing")

    missing = [key(m, p) for m, p in declared if key(m, p) not in registry]
    if missing:
        raise GateError("\n".join("MISSING from Api::get_endpoints() (Endpoints.hpp): %s" % m for m in missing)
                        + "\n\nAdd the missing route(s) to Api::get_endpoints() in src/app/Endpoints.hpp\n"
                        "(method + path), or --print-routes and the OpenAPI drift check won't see them.")
    paths = {p for _, p in declared} | {p for _, p in rows}
    unversioned = sorted(p for p in paths if p.startswith("/api/") and not re.match(r"/api/v[0-9]+/", p))
    if unversioned:
        raise GateError("UNVERSIONED API route(s) — must be /api/v<N>/... (see docs/adr/0006-api-versioning.md):\n"
                        + indented(unversioned))
    return "✓ routes registered: %d ADD_METHOD_TO in Api::get_endpoints(), all /api routes versioned" % len(declared)


def test_buckets(root):
    """A suite name lives either in tests/unit or in tests/{integration,api}."""

    def suites(*directories):
        names = set()
        for directory in directories:
            for path in (root / "tests" / directory).rglob("*.cpp"):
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
