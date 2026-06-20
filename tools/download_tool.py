#!/usr/bin/env python3
from __future__ import annotations

import argparse
import io
import os
import platform
import shutil
import stat
import urllib.request
import zipfile
from pathlib import Path


def dtk_url(tag: str) -> str:
    system = platform.system().lower()
    if system == "darwin":
        system = "macos"
    elif system == "windows":
        system = "windows"

    arch = platform.machine().lower()
    if arch == "amd64":
        arch = "x86_64"

    suffix = ".exe" if system == "windows" else ""
    return f"https://github.com/encounter/decomp-toolkit/releases/download/{tag}/dtk-{system}-{arch}{suffix}"


def compilers_url(tag: str) -> str:
    return f"https://files.decomp.dev/compilers_{tag}.zip"


def wibo_url(tag: str) -> str:
    arch = platform.machine().lower()
    if platform.system().lower() == "darwin":
        arch = "macos"

    return f"https://github.com/decompals/wibo/releases/download/{tag}/wibo-{arch}"


URLS = {
    "compilers": compilers_url,
    "dtk": dtk_url,
    "wibo": wibo_url,
}


def make_executable(path: Path) -> None:
    st = os.stat(path)
    os.chmod(path, st.st_mode | stat.S_IEXEC)


def main() -> None:
    parser = argparse.ArgumentParser(description="Download a pinned project tool.")
    parser.add_argument("tool", choices=sorted(URLS))
    parser.add_argument("output", type=Path)
    parser.add_argument("--tag", required=True)
    args = parser.parse_args()

    url = URLS[args.tool](args.tag)
    args.output.parent.mkdir(parents=True, exist_ok=True)

    print(f"Downloading {url} to {args.output}")
    request = urllib.request.Request(url, headers={"User-Agent": "Mozilla/5.0"})
    with urllib.request.urlopen(request) as response:
        if url.endswith(".zip"):
            data = io.BytesIO(response.read())
            with zipfile.ZipFile(data) as archive:
                archive.extractall(args.output)
            for root, _, files in os.walk(args.output):
                for name in files:
                    make_executable(Path(root) / name)
            args.output.touch(mode=0o755)
        else:
            with args.output.open("wb") as f:
                shutil.copyfileobj(response, f)
            make_executable(args.output)


if __name__ == "__main__":
    main()
