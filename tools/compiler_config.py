"""The selected game C compiler settings shared by workers and build tools."""
from __future__ import annotations

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONFIG_PATH = Path("config/GVJE08/compiler.json")
SUPPORTED_PRODG = {"3.5", "3.7", "3.9.3"}


def game_c_compiler() -> dict:
    config = json.loads((ROOT / CONFIG_PATH).read_text())
    if config.get("compiler") != "prodg" or config.get("version") not in SUPPORTED_PRODG:
        raise ValueError(f"{CONFIG_PATH}: unsupported game C compiler")
    flags = config.get("flags")
    if (not isinstance(flags, list) or not flags or "-c" not in flags
            or any(not isinstance(flag, str) or not flag.startswith("-") for flag in flags)
            or "-o" in flags):
        raise ValueError(f"{CONFIG_PATH}: expected compile-only flags; output paths are managed by the tools")
    return config


DEFAULT_PRODG_VERSION = game_c_compiler()["version"]


def prodg_flags() -> list[str]:
    return list(game_c_compiler()["flags"])
