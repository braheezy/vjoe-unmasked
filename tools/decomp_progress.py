"""Durable compiler experiments. Scores guide search; they never authorize integration."""
from __future__ import annotations

import datetime as dt
import hashlib
import json
import os
import uuid
from pathlib import Path
from tools.compiler_config import compiler_settings


def atomic_json(path: Path, value: dict) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_name(f".{path.name}.{uuid.uuid4().hex}.tmp")
    try:
        with temporary.open("w") as stream:
            json.dump(value, stream, indent=2)
            stream.write("\n")
            stream.flush()
            os.fsync(stream.fileno())
        temporary.replace(path)
    finally:
        temporary.unlink(missing_ok=True)


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def scratch_files(unit: str, function: str) -> list[Path]:
    return [Path("scratch") / unit / f"{function}{suffix}"
            for suffix in (".c", ".h", ".notes.md")]


def experiment_root(root: Path, unit: str, function: str) -> Path:
    return root / "scratch" / unit / function / "experiments"


def begin_experiment(root: Path, unit: str, function: str, version: str,
                     expected: bytes) -> Path:
    directory = experiment_root(root, unit, function) / uuid.uuid4().hex
    directory.mkdir(parents=True)
    files = {}
    for relative in scratch_files(unit, function):
        source = root / relative
        if source.is_file():
            data = source.read_bytes()
            (directory / relative.name).write_bytes(data)
            files[relative.name] = digest(data)
    # Invalidate scores when the oracle, relocation code, or symbol map changes.
    inputs = {}
    for relative in ("tools/decomp_function.py", "tools/relink.py",
                     "tools/decomp_progress.py", "tools/compiler_config.py",
                     "config/GVJE08/compiler.json", "config/GVJE08/symbols.txt",
                     "config/GVJE08/symbol_aliases.json",
                     f"build/GVJE08/obj/{unit}.o"):
        path = root / relative
        if path.is_file():
            inputs[relative] = digest(path.read_bytes())
    settings = compiler_settings(unit, function=function, version=version)
    record = {
        "unit": unit, "function": function, "compiler": settings["compiler"],
        "compiler_version": settings["version"], "flags": settings["flags"],
        "created_at": dt.datetime.now(dt.timezone.utc).isoformat(),
        "status": "started", "files": files, "inputs": inputs,
        "target_sha256": digest(expected), "expected_size": len(expected),
    }
    (directory / "expected.bin").write_bytes(expected)
    atomic_json(directory / "result.json", record)
    return directory


def finish_experiment(directory: Path, actual: bytes | None = None,
                      *, error: str | None = None) -> dict:
    record = json.loads((directory / "result.json").read_text())
    if error is not None:
        record.update(status="error", error=error)
    else:
        if actual is None:
            raise ValueError("actual bytes or an error are required")
        expected = (directory / "expected.bin").read_bytes()
        offsets = [i for i, (a, b) in enumerate(zip(expected, actual)) if a != b]
        mismatch = len(offsets) + abs(len(expected) - len(actual))
        record.update(
            status="match" if expected == actual else "diff",
            actual_size=len(actual), mismatched_bytes=mismatch,
            actual_sha256=digest(actual),
            # Bounded display, with complete operands saved for later analysis.
            differences=[{"offset": i, "expected": expected[i], "actual": actual[i]}
                         for i in offsets[:64]],
        )
        (directory / "actual.bin").write_bytes(actual)
    atomic_json(directory / "result.json", record)
    return record
