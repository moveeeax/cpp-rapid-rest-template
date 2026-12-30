#!/usr/bin/env bash
# Layer gate for src/ (docs/adr/0008-feature-layout.md).
#
# Every `#include "..."` of a project header must follow these rules:
#
#   app/            may include anything.
#   modules/<name>/ may include platform/, core/users/ and itself.
#   core/<name>/    may include platform/, core/users/ and itself.
#   core/users/     may include platform/ and itself.
#   platform/       may include platform/ only.
#
# Directories must not include each other in a ring.
#
# platform/utils/ is the bottom: it includes nothing but itself. Includes must be
# written from src/ (no relative paths), so that a rule cannot be walked around.
#
# Pure bash, no build needed.
set -euo pipefail

REPO="${REPO_ROOT:-$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)}"
SRC="$REPO/src"

[ -d "$SRC" ] || {
    echo "check-module-deps: $SRC not found" >&2
    exit 1
}

# The unit a path belongs to: app, platform, platform/utils, core/<name>, modules/<name>.
unit_of() {
    local IFS=/
    # shellcheck disable=SC2086
    set -- $1
    case "$1" in
    app) echo app ;;
    platform) if [ "${2:-}" = utils ]; then echo platform/utils; else echo platform; fi ;;
    core | modules) echo "$1/${2:-}" ;;
    *) echo "?" ;;
    esac
}

allowed() { # from to
    [ "$1" = "$2" ] && return 0
    case "$1" in
    app) return 0 ;;
    platform/utils) return 1 ;;
    platform) [[ "$2" == platform* ]] ;;
    core/users) [[ "$2" == platform* ]] ;;
    core/* | modules/*) [[ "$2" == platform* || "$2" == core/users ]] ;;
    *) return 1 ;;
    esac
}

fail=0
seen=0
edges=""
while IFS=: read -r file line; do
    rel="${file#"$SRC"/}"
    inc="${line#*\"}"
    inc="${inc%%\"*}"
    [ "$inc" = "version.hpp" ] && inc="app/version.hpp" # generated from app/version.hpp.in
    from="$(unit_of "$rel")"
    to="$(unit_of "$inc")"
    seen=$((seen + 1))
    if [ "$from" = "?" ]; then
        echo "ERROR: src/$rel is outside app/, core/, modules/ and platform/" >&2
        fail=1
    elif [ "$to" = "?" ]; then
        echo "ERROR: src/$rel includes \"$inc\": write project includes from src/ (platform/..., core/..., modules/..., app/...)" >&2
        fail=1
    elif ! allowed "$from" "$to"; then
        echo "ERROR: forbidden dependency $from -> $to: src/$rel includes \"$inc\"" >&2
        fail=1
    fi
    # Directory-level edge (platform/jobs -> platform/cache) for the cycle check.
    a="$(cut -d/ -f1,2 <<<"$rel")"
    b="$(cut -d/ -f1,2 <<<"$inc")"
    [ "$a" = "$b" ] || edges+="$a $b"$'\n'
done < <(grep -r --include='*.hpp' --include='*.cpp' -E '^[[:space:]]*#include[[:space:]]+"' "$SRC" || true)

# Sources next to the four roots would escape every rule above.
while IFS= read -r stray; do
    echo "ERROR: ${stray#"$REPO"/} is outside app/, core/, modules/ and platform/" >&2
    fail=1
done < <(find "$SRC" -type f \( -name '*.hpp' -o -name '*.cpp' \) \
    ! -path "$SRC/app/*" ! -path "$SRC/core/*" ! -path "$SRC/modules/*" ! -path "$SRC/platform/*")

if [ "$seen" -eq 0 ]; then
    echo "check-module-deps: no project includes found under $SRC — the gate would check nothing" >&2
    exit 1
fi

# The layers say who may look down; inside one layer the directories must not
# form a ring. app/ is exempt: nothing may include it, so it cannot close one.
if ! loop="$(grep -v '^app/' <<<"$edges" | grep . | sort -u | tsort 2>&1 >/dev/null)"; then
    echo "ERROR: include cycle between directories:" >&2
    sed 's/^tsort: /  /' <<<"$loop" >&2
    fail=1
fi

[ "$fail" -eq 0 ] || exit 1
echo "✓ layers OK: $seen project include(s) follow docs/adr/0008-feature-layout.md"
