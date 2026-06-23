from __future__ import annotations

import json
from dataclasses import dataclass
from pathlib import Path
from typing import Any


@dataclass(frozen=True)
class FunctionReplacement:
    unit: str
    name: str
    source: Path
    compiler: str
    version: str


def load_function_replacements(path: Path) -> list[FunctionReplacement]:
    if not path.exists():
        return []

    raw = json.loads(path.read_text())
    replacements: list[FunctionReplacement] = []
    for unit, unit_config in raw.items():
        if not isinstance(unit_config, dict):
            raise ValueError(f"{path}: {unit} must be an object")
        functions = unit_config.get("functions", {})
        if not isinstance(functions, dict):
            raise ValueError(f"{path}: {unit}.functions must be an object")

        for name, function_config in functions.items():
            missing = {"source", "compiler", "version"} - function_config.keys()
            if missing:
                missing_text = ", ".join(sorted(missing))
                raise ValueError(f"{path}: {unit}.{name} missing {missing_text}")
            replacements.append(
                FunctionReplacement(
                    unit=unit,
                    name=name,
                    source=Path(function_config["source"]),
                    compiler=function_config["compiler"],
                    version=function_config["version"],
                )
            )
    return replacements


def replacement_sources(path: Path) -> list[Path]:
    return sorted({replacement.source for replacement in load_function_replacements(path)})


def load_raw_manifest(path: Path) -> dict[str, Any]:
    if not path.exists():
        return {}
    raw = json.loads(path.read_text())
    if not isinstance(raw, dict):
        raise ValueError(f"{path}: manifest must be an object")
    return raw


def write_raw_manifest(path: Path, manifest: dict[str, Any]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(manifest, indent=2) + "\n")
