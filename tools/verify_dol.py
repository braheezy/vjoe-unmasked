#!/usr/bin/env python3
from __future__ import annotations

import argparse
import hashlib
from pathlib import Path


def sha1_file(path: Path) -> str:
    digest = hashlib.sha1()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def load_expected_sha1(path: Path) -> str:
    for line_number, line in enumerate(path.read_text().splitlines(), start=1):
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        digest = line.split()[0].lower()
        if len(digest) != 40:
            raise SystemExit(f"{path}:{line_number}: expected SHA1 digest")
        return digest
    raise SystemExit(f"{path}: missing SHA1 digest")


def main() -> None:
    parser = argparse.ArgumentParser(description="Verify the extracted main.dol.")
    parser.add_argument("--dol", required=True, type=Path)
    parser.add_argument("--checksum", required=True, type=Path)
    parser.add_argument("--stamp", required=True, type=Path)
    parser.add_argument("--report", required=True, type=Path)
    args = parser.parse_args()

    if not args.dol.exists():
        raise SystemExit(f"missing DOL: {args.dol}")
    if not args.checksum.exists():
        raise SystemExit(f"missing checksum file: {args.checksum}")

    expected = load_expected_sha1(args.checksum)
    actual = sha1_file(args.dol)

    args.report.parent.mkdir(parents=True, exist_ok=True)
    args.report.write_text(f"dol: {args.dol}\nsha1: {actual}\n")

    if actual != expected:
        raise SystemExit(f"DOL verification failed: got {actual}, expected {expected}")

    args.stamp.parent.mkdir(parents=True, exist_ok=True)
    args.stamp.write_text("ok\n")
    print(f"verified main.dol SHA1 {actual}")


if __name__ == "__main__":
    main()

