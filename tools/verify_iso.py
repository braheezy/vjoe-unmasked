#!/usr/bin/env python3
from __future__ import annotations

import argparse
import hashlib
import struct
from pathlib import Path


EXPECTED_GAME_ID = "GVJE08"
EXPECTED_TITLE = "Viewtiful Joe"
EXPECTED_REVISION = 0


def read_c_string(raw: bytes) -> str:
    return raw.split(b"\0", 1)[0].decode("ascii", errors="replace")


def hash_file(path: Path) -> tuple[str, str]:
    sha1 = hashlib.sha1()
    sha256 = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            sha1.update(chunk)
            sha256.update(chunk)
    return sha1.hexdigest(), sha256.hexdigest()


def load_expected_hashes(path: Path) -> dict[str, str]:
    hashes: dict[str, str] = {}
    for line_number, line in enumerate(path.read_text().splitlines(), start=1):
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        digest = line.split()[0].lower()
        if len(digest) == 40:
            hashes["sha1"] = digest
        elif len(digest) == 64:
            hashes["sha256"] = digest
        else:
            raise SystemExit(f"{path}:{line_number}: unsupported checksum length")

    missing = {"sha1", "sha256"} - hashes.keys()
    if missing:
        raise SystemExit(f"{path}: missing expected {', '.join(sorted(missing))}")
    return hashes


def main() -> None:
    parser = argparse.ArgumentParser(description="Verify the Viewtiful Joe GameCube ISO.")
    parser.add_argument("--iso", required=True, type=Path)
    parser.add_argument("--checksum", required=True, type=Path)
    parser.add_argument("--stamp", required=True, type=Path)
    parser.add_argument("--report", required=True, type=Path)
    args = parser.parse_args()

    iso_path = args.iso
    if not iso_path.exists():
        raise SystemExit(f"missing ISO: {iso_path}")
    if not args.checksum.exists():
        raise SystemExit(f"missing checksum file: {args.checksum}")

    expected_hashes = load_expected_hashes(args.checksum)

    with iso_path.open("rb") as f:
        header = f.read(0x460)

    game_id = header[0:6].decode("ascii", errors="replace")
    revision = header[7]
    title = read_c_string(header[0x20:0x60])
    main_dol_offset = struct.unpack(">I", header[0x420:0x424])[0]
    fst_offset = struct.unpack(">I", header[0x424:0x428])[0]
    fst_size = struct.unpack(">I", header[0x428:0x42C])[0]
    max_fst_size = struct.unpack(">I", header[0x42C:0x430])[0]

    sha1, sha256 = hash_file(iso_path)

    checks = [
        ("game id", game_id, EXPECTED_GAME_ID),
        ("title", title, EXPECTED_TITLE),
        ("revision", revision, EXPECTED_REVISION),
        ("sha1", sha1, expected_hashes["sha1"]),
        ("sha256", sha256, expected_hashes["sha256"]),
    ]
    failures = [f"{name}: got {actual!r}, expected {expected!r}" for name, actual, expected in checks if actual != expected]

    report = "\n".join(
        [
            f"iso: {iso_path}",
            f"game_id: {game_id}",
            f"title: {title}",
            f"revision: {revision}",
            f"sha1: {sha1}",
            f"sha256: {sha256}",
            f"main_dol_offset: 0x{main_dol_offset:08x}",
            f"fst_offset: 0x{fst_offset:08x}",
            f"fst_size: 0x{fst_size:08x}",
            f"max_fst_size: 0x{max_fst_size:08x}",
            "",
        ]
    )
    args.report.parent.mkdir(parents=True, exist_ok=True)
    args.report.write_text(report)

    if failures:
        raise SystemExit("ISO verification failed:\n" + "\n".join(failures))

    args.stamp.parent.mkdir(parents=True, exist_ok=True)
    args.stamp.write_text("ok\n")
    print(f"verified {game_id} Rev {revision}: {title}")


if __name__ == "__main__":
    main()
