#!/usr/bin/env python3
from __future__ import annotations

from pathlib import Path


VERSION = "GVJE08"


def main() -> None:
    build_dir = Path("build") / VERSION
    symbols = Path("config") / VERSION / "symbols.txt"
    diff_symbols = build_dir / "diff_symbols.txt"
    diff_symbols.write_text(
        "\n".join(
            line
            for line in symbols.read_text().splitlines()
            if not line.startswith("lbl_80338710 ")
        )
        + "\n"
    )

    config = Path("config") / VERSION / "config.yml"
    diff_config = build_dir / "diff_config.yml"
    diff_config.write_text(
        config.read_text().replace(
            f"symbols: config/{VERSION}/symbols.txt",
            f"symbols: {diff_symbols.as_posix()}",
        )
    )


if __name__ == "__main__":
    main()
