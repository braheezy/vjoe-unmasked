#!/usr/bin/env python3
from __future__ import annotations

import argparse
import hashlib
import json
import os
import resource
import subprocess
import sys
from pathlib import Path


def load_simple_config(path: Path) -> dict[str, str]:
    config: dict[str, str] = {}
    for line in path.read_text().splitlines():
        line = line.split("#", 1)[0].strip()
        if not line or ":" not in line:
            continue
        key, value = line.split(":", 1)
        config[key.strip()] = value.strip().strip("'\"")
    return config


def load_split_units(path: Path) -> list[str]:
    units: list[str] = []
    for line in path.read_text().splitlines():
        if not line or line.startswith((" ", "\t", "#")):
            continue
        if not line.endswith(":"):
            continue
        name = line[:-1]
        if name != "Sections":
            units.append(name)
    return units


def generated_units(path: Path) -> list[str] | None:
    if not path.exists():
        return None
    raw = json.loads(path.read_text())
    return [unit["name"] for unit in raw.get("units", [])]


def input_digest(paths: list[Path]) -> str:
    digest = hashlib.sha256()
    for path in paths:
        digest.update(path.as_posix().encode("utf-8"))
        digest.update(b"\0")
        digest.update(path.read_bytes())
        digest.update(b"\0")
    return digest.hexdigest()


def stamp_path(out_dir: Path) -> Path:
    return out_dir / "split-inputs.sha256"


def can_trust_existing(config_path: Path, out_dir: Path, splits_path: Path) -> bool:
    expected = load_split_units(splits_path)
    actual = generated_units(out_dir / "config.json")
    return actual == expected


def main() -> int:
    parser = argparse.ArgumentParser(description="Content-hashed guard for dtk dol split.")
    parser.add_argument("--dtk", required=True, type=Path)
    parser.add_argument("--config", required=True, type=Path)
    parser.add_argument("--out-dir", required=True, type=Path)
    parser.add_argument("--timeout", default=900, type=int)
    parser.add_argument("--max-memory-gb", default=12, type=int)
    parser.add_argument("--no-update", action="store_true")
    args = parser.parse_args()

    config = load_simple_config(args.config)
    splits_path = Path(config["splits"])
    symbols_path = Path(config["symbols"])
    dol_path = Path(config["object_base"]) / config["object"]
    inputs = [args.config, splits_path, symbols_path, dol_path, args.dtk]
    digest = input_digest(inputs)
    stamp = stamp_path(args.out_dir)

    if stamp.exists() and stamp.read_text().strip() == digest:
        print(f"SPLIT cached {args.out_dir}/config.json")
        return 0

    if not stamp.exists() and can_trust_existing(args.config, args.out_dir, splits_path):
        stamp.write_text(digest + "\n")
        print(f"SPLIT bootstrapped cache for {args.out_dir}/config.json")
        return 0

    command = [args.dtk, "dol", "split"]
    if args.no_update:
        command.append("--no-update")
    command.extend([args.config, args.out_dir])
    memory_bytes = args.max_memory_gb * 1024 * 1024 * 1024

    def limit_child() -> None:
        if os.name == "posix":
            for limit in ("RLIMIT_DATA", "RLIMIT_RSS"):
                if not hasattr(resource, limit):
                    continue
                try:
                    resource.setrlimit(getattr(resource, limit), (memory_bytes, memory_bytes))
                except (OSError, ValueError):
                    pass

    try:
        subprocess.run(
            [str(part) for part in command],
            check=True,
            timeout=args.timeout,
            preexec_fn=limit_child if os.name == "posix" else None,
        )
    except subprocess.TimeoutExpired:
        print(f"error: dtk split timed out after {args.timeout}s", file=sys.stderr)
        return 124
    except subprocess.CalledProcessError as error:
        return error.returncode

    stamp.write_text(digest + "\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
