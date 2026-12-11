"""Verify combined unit patches in a disposable checkout before publication."""
import argparse
import json
from pathlib import Path
import sys

from harness.decompctl import (Queue, IntegrationError, _integrate,
                              candidate_integration_diagnostic, integration_command)


def verify_unit(workspace, queue, unit, names, timeout, results):
    manifest = workspace / "config/GVJE08/functions.json"
    source = workspace / "src" / (unit + ".c")
    original_manifest = manifest.read_bytes()
    original_source = source.read_bytes()
    try:
        for name in names:
            args = argparse.Namespace(unit=unit, function=name, artifact=None, dry_run=False,
                                      require_review=True, _stage_only=True,
                                      command_timeout_seconds=timeout)
            _integrate(args, workspace, queue)
        for script in ("check_replacements", "check_replacement_bytes"):
            integration_command([sys.executable, f"tools/{script}.py", "--unit", unit],
                                stage=script, cwd=workspace, timeout=timeout)
    except IntegrationError as error:
        if not (getattr(error, "candidate_rejected_after_restore", False)
                or candidate_integration_diagnostic(error.diagnostic)):
            raise
        source.write_bytes(original_source)
        manifest.write_bytes(original_manifest)
        if len(names) == 1:
            results.append([unit, names[0], str(error)])
            return
        midpoint = len(names) // 2
        for group in (names[:midpoint], names[midpoint:]):
            verify_unit(workspace, queue, unit, group, timeout, results)
    else:
        results.extend([unit, name, None] for name in names)


def main():
    request, output = map(Path, sys.argv[1:])
    data = json.loads(request.read_text())
    queue = Queue(Path(data["queue"]))
    results = []
    try:
        for unit, names in data["units"].items():
            verify_unit(Path.cwd(), queue, unit, names, data["timeout"], results)
    finally:
        queue.close()
    output.write_text(json.dumps(results))


if __name__ == "__main__":
    main()
