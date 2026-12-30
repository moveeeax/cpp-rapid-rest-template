"""Shared helpers: every gate is a function `gate(root) -> success message`."""

import re
from pathlib import Path


class GateError(Exception):
    """A gate found a problem (exit code 1), or cannot run at all (exit code 2)."""

    def __init__(self, message, code=1):
        super().__init__(message)
        self.code = code


def read(path):
    return Path(path).read_text(encoding="utf-8")


def write(path, text):
    Path(path).write_text(text, encoding="utf-8")


def require(root, *paths):
    missing = [p for p in paths if not (root / p).exists()]
    if missing:
        raise GateError("not found: %s — nothing to check against" % ", ".join(missing), code=2)


def cpp_files(directory):
    return sorted(p for p in directory.rglob("*") if p.suffix in (".hpp", ".cpp") and p.is_file())


def indented(lines):
    return "\n".join("    %s" % line for line in lines)


def changelog_version(root):
    """The newest released `## [x.y.z]` heading; [Unreleased] is skipped."""
    found = re.search(r"(?m)^## \[([0-9][0-9.]*)\]", read(root / "CHANGELOG.md"))
    return found.group(1) if found else None


def cmake_version(root):
    found = re.search(r"(?m)^project\(.*VERSION[ \t]+([0-9][0-9.]*)", read(root / "CMakeLists.txt"))
    return found.group(1) if found else None
