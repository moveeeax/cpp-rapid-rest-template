"""Removing a module: the folders it owns, the lines that register it and the
paths it serves. CI removes each module this way and builds what is left, so a
new dependency of the base on a module fails there."""

import re
import shutil

from common import GateError
from openapi import openapi_json
from source import REGEX_ROUTE, ROUTE_MACRO

# Every folder a module may own. {0} is its name.
FOLDERS = (
    "src/modules/{0}",
    "frontend/src/modules/{0}",
    "migrations/modules/{0}",
    "tests/modules/{0}",
    "templates/email/{0}",
)


def _edit(path, pattern, replacement, expected=True):
    text = path.read_text()
    changed, count = re.subn(pattern, replacement, text, flags=re.M)
    if expected and not count:
        raise GateError("%s: nothing matches %r" % (path, pattern))
    path.write_text(changed)


def _served_paths(root, name):
    """Paths of the module's controllers, as docs/openapi.yaml spells them."""
    paths = set()
    for header in (root / "src/modules" / name).rglob("*Controller.hpp"):
        text = header.read_text()
        routes = [path for path, _ in ROUTE_MACRO.findall(text)]
        routes += [path + "{1}" for path, _ in REGEX_ROUTE.findall(text)]
        paths.update(re.sub(r"\{[^}]*\}", "{}", route) for route in routes)
    return paths


def _drop_openapi_paths(spec, served):
    """Cut the whole block of every served path, keeping the rest byte for byte."""
    kept = []
    skipping = False
    for line in spec.read_text().splitlines(keepends=True):
        key = re.match(r"  (/\S*):\s*$", line)
        if key:
            skipping = re.sub(r"\{[^}]*\}", "{}", key.group(1)) in served
        elif skipping and re.match(r"\S|  \S", line):
            # A comment above the next path, or the next top-level key.
            skipping = False
        if not skipping:
            kept.append(line)
    spec.write_text("".join(kept))


def remove(root, name):
    """Delete a module: its folders, registration lines and OpenAPI paths."""
    if not (root / "src/modules" / name).is_dir():
        available = sorted(p.name for p in (root / "src/modules").iterdir() if p.is_dir())
        raise GateError("no module %r; there are: %s" % (name, ", ".join(available)))

    served = _served_paths(root, name)
    _edit(root / "src/app/Features.cpp", r'^#include "modules/%s/.*\n' % name, "")
    _edit(root / "src/app/Features.cpp", r"^\s*%s\(\),\n" % name, "")
    _edit(root / "src/app/Api.hpp", r'^#include "modules/%s/.*\n' % name, "")
    modules_ts = root / "frontend/src/app/modules.ts"
    _edit(modules_ts, r"^import .* from '@/modules/%s';\n" % name, "")
    _edit(modules_ts, r"(?<=[\[ ])%s(, |(?=\]))" % name, "")
    _edit(modules_ts, r", \]", "]", expected=False)
    _drop_openapi_paths(root / "docs/openapi.yaml", served)
    openapi_json(root)  # the e2e suite refuses a stale copy of the spec

    removed = []
    for folder in FOLDERS:
        path = root / folder.format(name)
        if path.is_dir():
            shutil.rmtree(path)
            removed.append(folder.format(name))
    return (
        "remove-module %s: deleted %s and %d OpenAPI path(s).\n"
        "By hand: its config keys and chart values (docs/MODULES.md)." % (name, ", ".join(removed), len(served))
    )
