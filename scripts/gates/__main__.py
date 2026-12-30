"""Repository gates and release tooling.

    python3 scripts/gates              # every fast gate
    python3 scripts/gates <command>    # one of them, see --help
"""

import argparse
import os
import sys
from pathlib import Path

sys.dont_write_bytecode = True

import config  # noqa: E402
import helm  # noqa: E402
import modules  # noqa: E402
import openapi  # noqa: E402
import release  # noqa: E402
import source  # noqa: E402
from common import GateError  # noqa: E402

# Run by `all`: no network, no helm, seconds in total.
FAST = {
    "openapi-drift": source.openapi_drift,
    "routes": source.routes,
    "test-buckets": source.test_buckets,
    "versions": release.versions,
    "nginx-sync": config.nginx_sync,
    "module-deps": source.module_deps,
    "config-sync": config.config_sync,
    "changelog": release.changelog,
}
SLOW = {
    "helm-render": helm.helm_render,
    "lint-openapi": openapi.lint_openapi,
    "openapi-json": openapi.openapi_json,
}


def main():
    default_root = Path(__file__).resolve().parents[2]
    root = Path(os.environ.get("REPO_ROOT", default_root)).resolve()

    parser = argparse.ArgumentParser(prog="scripts/gates", description="Repository gates and release tooling.")
    commands = parser.add_subparsers(dest="command")
    commands.add_parser("all", help="every fast gate (the default)")
    for name, function in {**FAST, **SLOW}.items():
        commands.add_parser(name, help=function.__doc__)
    commands.add_parser("assemble", help=release.assemble.__doc__)
    commands.add_parser("remove-module", help=modules.remove.__doc__).add_argument("name")
    commands.add_parser("release", help=release.release.__doc__).add_argument("version")
    for name, function in (("env-check", config.env_check), ("prod-check", config.prod_check)):
        commands.add_parser(name, help=function.__doc__).add_argument("config", nargs="?")
    arguments = parser.parse_args()
    command = arguments.command or "all"

    if command == "all":
        steps = list(FAST.values())
    elif command in FAST or command in SLOW:
        steps = [{**FAST, **SLOW}[command]]
    elif command == "assemble":
        steps = [release.assemble]
    elif command == "release":
        steps = [lambda r: release.release(r, arguments.version)]
    elif command == "remove-module":
        steps = [lambda r: modules.remove(r, arguments.name)]
    else:
        function = config.env_check if command == "env-check" else config.prod_check
        extra = [arguments.config] if arguments.config else []
        steps = [lambda r: function(r, *extra)]

    code = 0
    for step in steps:
        try:
            print(step(root), flush=True)
        except GateError as error:
            print(error, file=sys.stderr, flush=True)
            code = max(code, error.code)
    return code


if __name__ == "__main__":
    sys.exit(main())
