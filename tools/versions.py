#!/usr/bin/env python3
from __future__ import annotations

import hashlib
import shutil
import subprocess
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
GAME = "GVJE08"
PRODG_VERSIONS = ("3.5", "3.7", "3.9.3")
PRODG_FILES = ("ngccc.exe", "NgcAs.exe", "ngcld.exe")


def sha(path: Path, algorithm: str) -> str | None:
    if not path.exists() or not path.is_file():
        return None

    digest = hashlib.new(algorithm)
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def print_hash(path: Path, *, label: str | None = None, rel: bool = True) -> None:
    name = label or (path.relative_to(ROOT).as_posix() if rel and path.is_relative_to(ROOT) else path.as_posix())
    if not path.exists():
        print(f"{name}: missing")
        return
    print(f"{name}:")
    print(f"  sha1:   {sha(path, 'sha1')}")
    print(f"  sha256: {sha(path, 'sha256')}")


def print_saved_hash_file(path: Path) -> None:
    print(path.relative_to(ROOT).as_posix() + ":")
    if not path.exists():
        print("  missing")
        return
    for line in path.read_text().splitlines():
        if line.strip():
            print(f"  {line}")


def command_version(command: list[str]) -> str:
    exe = shutil.which(command[0])
    if not exe:
        return "missing"
    try:
        result = subprocess.run(
            [exe, *command[1:]],
            check=False,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            text=True,
            timeout=5,
        )
    except Exception as error:
        return f"error: {error}"
    output = " ".join(result.stdout.strip().split())
    return output or f"exit {result.returncode}"


def main() -> int:
    print("Project:")
    print(f"  root: {ROOT}")
    print(f"  game: {GAME}")
    print()

    print("Inputs:")
    print_hash(ROOT / "Viewtiful-Joe.iso")
    print_hash(ROOT / "build" / GAME / "main.dol")
    print_saved_hash_file(ROOT / "config" / GAME / "checksum.sha")
    print_saved_hash_file(ROOT / "config" / GAME / "build.sha1")
    print()

    print("Local tools:")
    for path in (
        ROOT / "build" / "docker-tools" / "dtk",
        ROOT / "build" / "docker-tools" / "wibo",
        ROOT / "build" / "tools" / "dtk",
        ROOT / "build" / "tools" / "wibo",
    ):
        print_hash(path)
    print()

    print("Host commands:")
    for command in (
        ["task", "--version"],
        ["ninja", "--version"],
        ["docker", "--version"],
        ["objdiff", "--version"],
        ["python3", "--version"],
    ):
        print(f"  {' '.join(command)}: {command_version(command)}")
    print()

    print("ProDG toolchains:")
    for version in PRODG_VERSIONS:
        base = ROOT / "build" / "tools" / "compilers" / "ProDG" / version
        print(f"  ProDG {version}:")
        if not base.exists():
            print("    missing")
            continue
        for name in PRODG_FILES:
            path = base / name
            if path.exists():
                print(f"    {name}:")
                print(f"      sha1:   {sha(path, 'sha1')}")
                print(f"      sha256: {sha(path, 'sha256')}")
            else:
                print(f"    {name}: missing")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
