"""Versions and changelog: the sync gate, the fragment gate and the release bump."""

import datetime
import re
import subprocess

from common import GateError, changelog_version, cmake_version, indented, read, require, write

OVERLAYS = ("values.yaml", "values-demo.yaml", "values-stage.yaml")
CHARTS = ("cpp-api", "cpp-worker", "cpp-frontend", "cpp-env")
TAG_PIN = r'(?m)^([ \t]*tag:[ \t]*")([0-9][0-9.]*)(")'
APP_VERSION = r'(?m)^(appVersion:[ \t]*")([^"]*)(")'


def is_fork(root):
    project = root / "project.env"
    return project.is_file() and re.search(r"(?m)^TEMPLATE_FORK=1", read(project)) is not None


def versions(root):
    """CMake, helm tag pins, appVersions and .template-version equal the newest CHANGELOG release."""
    require(root, "CMakeLists.txt", "CHANGELOG.md")
    cmake, released = cmake_version(root), changelog_version(root)
    if not cmake:
        raise GateError("✗ could not parse project(... VERSION x.y.z ...) from CMakeLists.txt")
    if not released:
        raise GateError("✗ could not parse a released '## [x.y.z]' heading from CHANGELOG.md")
    problems = []
    if cmake != released:
        problems.append("✗ version drift:\n    CMakeLists.txt  project(VERSION %s)\n"
                        "    CHANGELOG.md    newest release heading [%s]\n\n"
                        "Bump project(VERSION ...) in CMakeLists.txt in the same commit as the changelog\n"
                        "entry. Leave vcpkg.json's version alone: the Dockerfile keys the whole\n"
                        "dependency-install layer on that manifest." % (cmake, released))
    for overlay in OVERLAYS:
        path = "helm/cpp-env/%s" % overlay
        tags = [found[1] for found in re.findall(TAG_PIN, read(root / path))]
        if len(tags) != 3:
            problems.append("✗ %s: expected exactly 3 pinned image tags (cpp-api, cpp-worker, cpp-frontend), "
                            "parsed %d — the file layout changed under the parser" % (path, len(tags)))
            continue
        problems += ['✗ helm image tag drift: %s pins tag "%s"\n    but the newest CHANGELOG release heading is [%s].'
                     "\n    A stale pin deploys an old image (or one that never existed)." % (path, tag, released)
                     for tag in tags if tag != released]
    stamp_note = ""
    if is_fork(root):
        stamp_note = " (.template-version: fork mode, owned by sync-upstream.sh)"
    else:
        stamp_file = root / ".template-version"
        stamp = "".join(read(stamp_file).split()) if stamp_file.is_file() else ""
        if not stamp:
            problems.append("✗ .template-version is missing or empty — the one-line stamp "
                            "scripts/sync-upstream.sh uses as a fork's patch base")
        elif stamp != released:
            problems.append('✗ .template-version drift: the stamp says "%s"\n'
                            "    but the newest CHANGELOG release heading is [%s].\n"
                            "    A release tarball whose stamp lies gives every downstream fork a\n"
                            "    wrong three-way patch base (scripts/sync-upstream.sh)." % (stamp, released))
        else:
            stamp_note = " == .template-version"
    for chart in CHARTS:
        path = "helm/%s/Chart.yaml" % chart
        found = re.search(APP_VERSION, read(root / path))
        if not found:
            problems.append('✗ %s: could not parse appVersion — expected appVersion: "x.y.z"' % path)
        elif found.group(2) != released:
            problems.append('✗ appVersion drift: %s has appVersion "%s"\n'
                            "    but the newest CHANGELOG release heading is [%s]." % (path, found.group(2), released))
    if problems:
        raise GateError("\n".join(problems) + "\n\n`python3 scripts/gates release <version>` bumps every one of "
                        "these points in one command.")
    return ("✓ version in sync: %s (CMakeLists.txt == newest CHANGELOG heading == 9 helm image-tag pins "
            "== 4 Chart.yaml appVersions%s)" % (cmake, stamp_note))


TYPES = ("added", "changed", "fixed", "removed", "security")
SECTION_ORDER = ("Added", "Changed", "Removed", "Fixed", "Security")


def _fragments(root):
    """[(path, section, lines)] of changelog.d/; raises on the first broken set."""
    directory = root / "changelog.d"
    fragments, errors = [], []
    for path in sorted(directory.iterdir()) if directory.is_dir() else []:
        name, shown = path.name, "changelog.d/" + path.name
        if not path.is_file() or name == "README.md":
            continue
        if name.startswith("."):
            errors.append("%s: hidden files do not belong here" % shown)
            continue
        if not name.endswith(".md"):
            errors.append("%s: not a .md file — fragments are <topic>.<type>.md" % shown)
            continue
        topic, dot, kind = name[:-3].rpartition(".")
        if not dot or not topic or not kind:
            errors.append("%s: name must be <topic>.<type>.md (e.g. fix-login.fixed.md)" % shown)
            continue
        if kind not in TYPES:
            errors.append("%s: unknown type '%s' (valid: %s)" % (shown, kind, "|".join(TYPES)))
            continue
        lines = [line.rstrip() for line in read(path).strip().splitlines()]
        if not lines:
            errors.append("%s: empty fragment — write the bullet text (without the leading '- ')" % shown)
        elif lines[0].startswith(("- ", "* ")):
            errors.append("%s: starts with a bullet prefix — the assembler adds '- ' itself" % shown)
        elif not all(lines):
            errors.append("%s: must be a single paragraph (no blank lines inside the text)" % shown)
        else:
            fragments.append((path, kind.capitalize(), lines))
    if errors:
        raise GateError("\n".join(errors) + "\n%d broken fragment(s) — see changelog.d/README.md" % len(errors))
    return fragments


def changelog(root):
    """The fragments in changelog.d/ are well formed (having none is fine)."""
    return "✓ changelog: %d fragment(s) in changelog.d/, format OK" % len(_fragments(root))


def _strip_blank(lines):
    while lines and not lines[0].strip():
        lines.pop(0)
    while lines and not lines[-1].strip():
        lines.pop()
    return lines


def assemble(root):
    """Fold the fragments into CHANGELOG.md's [Unreleased] and delete them."""
    fragments = _fragments(root)
    if not fragments:
        return "changelog: no fragments in changelog.d/ — nothing to assemble"
    lines = read(root / "CHANGELOG.md").splitlines()
    headings = [i for i, line in enumerate(lines) if line.strip() == "## [Unreleased]"]
    if len(headings) > 1:
        raise GateError("CHANGELOG.md has %d '## [Unreleased]' headings — expected at most 1" % len(headings))
    if headings:
        start = headings[0]
    else:
        start = next((i for i, line in enumerate(lines) if line.startswith("## [")), len(lines))
        lines[start:start] = ["## [Unreleased]", ""]
    end = next((i for i in range(start + 1, len(lines)) if lines[i].startswith("## ")), len(lines))

    preamble, sections, body = [], [], None
    for line in lines[start + 1:end]:
        found = re.match(r"^###\s+(\S.*?)\s*$", line)
        if found:
            body = []
            sections.append((found.group(1), body))
        elif body is None:
            preamble.append(line)
        else:
            body.append(line)
    for _, existing in sections:
        _strip_blank(existing)
    _strip_blank(preamble)

    by_title, added = dict(sections), []
    for title in SECTION_ORDER:
        bullets = [text for _, section, content in fragments if section == title
                   for text in ["- " + content[0]] + ["  " + rest for rest in content[1:]]]
        if not bullets:
            continue
        added.append("  %-9s %d bullet(s)" % (title, sum(1 for _, s, _ in fragments if s == title)))
        if title in by_title:
            by_title[title].extend(bullets)
        else:
            sections.append((title, bullets))

    block = [""] + preamble if preamble else []
    for title, content in sections:
        block += ["", "### " + title] + content
    if end < len(lines):
        block.append("")
    lines[start + 1:end] = block
    write(root / "CHANGELOG.md", "\n".join(lines) + "\n")
    for path, _, _ in fragments:
        path.unlink()
    return "\n".join(["changelog: folded %d fragment(s) into CHANGELOG.md [Unreleased]:" % len(fragments), *added,
                      "  fragments deleted — commit CHANGELOG.md together with the deletions"])


def _bump(root, path, pattern, replacement, expected):
    text, count = re.subn(pattern, replacement, read(root / path))
    if count != expected:
        raise GateError("release: %s: replaced %d occurrence(s) of %r — expected exactly %d"
                        % (path, count, pattern, expected))
    write(root / path, text)


def release(root, version):
    """Bump every version point and fold the changelog. Commits nothing."""
    if not re.fullmatch(r"[0-9]+\.[0-9]+\.[0-9]+", version):
        raise GateError("release: '%s' is not plain x.y.z semver (no v prefix, no pre-release)" % version)
    current = cmake_version(root)
    if not current:
        raise GateError("release: could not parse project(VERSION ...) from CMakeLists.txt")

    def numbers(value):
        return tuple(int(part) for part in value.split("."))

    if numbers(version) <= numbers(current):
        raise GateError("release: new version %s must be strictly greater than the current %s" % (version, current))

    had_fragments = bool(_fragments(root))
    if had_fragments:
        print(assemble(root))
    if changelog_version(root) == version:
        if had_fragments:
            raise GateError("release: CHANGELOG.md already carries a [%s] heading, but changelog.d/ fragments were "
                            "just folded into [Unreleased] ABOVE it — move those bullets into [%s] (or pick a newer "
                            "version) and re-run" % (version, version))
        print("  CHANGELOG.md [%s] heading already in place" % version)
    else:
        text = read(root / "CHANGELOG.md")
        if text.count("## [Unreleased]") != 1:
            raise GateError("release: CHANGELOG.md needs exactly 1 '## [Unreleased]' heading")
        section = re.search(r"(?ms)^## \[Unreleased\]\n(.*?)(?=^## |\Z)", text)
        if not section or not section.group(1).strip():
            raise GateError("release: CHANGELOG.md's [Unreleased] section is empty — nothing to release. Add "
                            "changelog.d/<topic>.<type>.md fragments or edit the section directly.")
        today = datetime.date.today().isoformat()
        write(root / "CHANGELOG.md", text.replace(
            "## [Unreleased]", "## [Unreleased]\n\n## [%s] — %s" % (version, today), 1))
        print("  CHANGELOG.md [Unreleased] -> [%s] — %s" % (version, today))

    _bump(root, "CMakeLists.txt", r"(?m)^(project\(.*VERSION[ \t]+)[0-9][0-9.]*", r"\g<1>" + version, 1)
    for overlay in OVERLAYS:
        _bump(root, "helm/cpp-env/" + overlay, TAG_PIN, r"\g<1>" + version + r"\g<3>", 3)
    for chart in CHARTS:
        _bump(root, "helm/%s/Chart.yaml" % chart, APP_VERSION, r"\g<1>" + version + r"\g<3>", 1)
    if not is_fork(root):
        _bump(root, ".template-version", r"(?m)^[0-9][0-9.]*$", version, 1)
    print(versions(root))
    if (root / ".git").exists():
        subprocess.run(["git", "-C", str(root), "--no-pager", "diff", "--stat"], check=False)
    return ("Next steps (nothing has been committed):\n"
            "  1. review:  git diff\n"
            "  2. commit everything (changelog + bumps) as ONE commit:\n"
            "       git commit -am 'chore(release): %s — <one-line summary>'\n"
            "  3. after it lands on master, tag to trigger release.yml:\n"
            "       git tag v%s && git push origin v%s" % (version, version, version))
