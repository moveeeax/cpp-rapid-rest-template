"""Spectral lint of the spec and its JSON copy for the e2e bucket."""

import json
import os
import shutil
import subprocess

from common import GateError, require


def lint_openapi(root):
    """Spectral over docs/openapi.yaml; skips when no runner is installed."""
    require(root, "docs/openapi.yaml")
    severity = os.environ.get("SPECTRAL_FAIL_SEVERITY", "error")
    arguments = ["lint", "--ruleset", ".spectral.yaml", "--fail-severity", severity, "docs/openapi.yaml"]
    runners = (("spectral", ["spectral"]),
               ("npx", ["npx", "--yes", "-p", "@stoplight/spectral-cli", "spectral"]),
               ("docker", ["docker", "run", "--rm", "-v", "%s:/work" % root, "-w", "/work", "stoplight/spectral:6"]))
    for tool, command in runners:
        if shutil.which(tool):
            if subprocess.run(command + arguments, cwd=root).returncode:
                raise GateError("spectral reported problems in docs/openapi.yaml")
            return "✓ OpenAPI lint passed"
    return "skip: spectral, npx, and docker all unavailable — install one to enable OpenAPI lint"


def openapi_json(root):
    """Regenerate tests/e2e/openapi.gen.json from docs/openapi.yaml."""
    require(root, "docs/openapi.yaml")
    try:
        import yaml
    except ImportError:
        raise GateError("the python3 'yaml' module (PyYAML) is required — pip install pyyaml", code=2) from None
    raw = (root / "docs/openapi.yaml").read_bytes()
    digest = 0xCBF29CE484222325  # FNV-1a 64, mirrored in tests/e2e/openapi_check.hpp
    for byte in raw:
        digest = ((digest ^ byte) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    document = yaml.safe_load(raw)
    paths = document.get("paths") or {}
    schemas = (document.get("components") or {}).get("schemas") or {}
    if not paths or not schemas:
        raise GateError("conversion produced no paths or no components.schemas — refusing to write")
    document["x-generated"] = {"by": "scripts/gates openapi-json", "source": "docs/openapi.yaml",
                               "source_bytes": len(raw), "source_fnv1a64": "%016x" % digest}
    with open(root / "tests/e2e/openapi.gen.json", "w", encoding="utf-8") as handle:
        json.dump(document, handle, ensure_ascii=False, indent=1, sort_keys=False)
        handle.write("\n")
    return ("openapi-json: wrote tests/e2e/openapi.gen.json (%d paths, %d schemas, source fnv1a64 %016x)"
            % (len(paths), len(schemas), digest))
