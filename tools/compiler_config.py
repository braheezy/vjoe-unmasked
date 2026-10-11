"""Compiler profiles shared by scratch tools, workers, and the native build."""
from __future__ import annotations

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONFIG_PATH = Path("config/GVJE08/compiler.json")
SUPPORTED_PRODG = {"3.5", "3.7", "3.9.3"}
SUPPORTED_COMPILERS = {"prodg": SUPPORTED_PRODG, "mwcc": {"1.2.5n"}}


def game_c_compiler() -> dict:
    config = json.loads((ROOT / CONFIG_PATH).read_text())
    config = {key: value for key, value in config.items() if key not in {"profiles", "units"}}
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


def compiler_profiles() -> list[dict]:
    config = json.loads((ROOT / CONFIG_PATH).read_text())
    return [dict(game_c_compiler(), profile="game-c")] + [
        dict(value, profile=name) for name, value in config.get("profiles", {}).items()
    ]


def compiler_settings(unit: str, *, compiler: str | None = None,
                      version: str | None = None) -> dict:
    config = json.loads((ROOT / CONFIG_PATH).read_text())
    if unit.startswith(("dolphin/", "runtime/")) and unit not in config.get("units", {}):
        raise ValueError(f"{unit}: no compiler profile assigned; classify this library unit first")
    profile = config.get("units", {}).get(unit, "game-c")
    profiles = {entry["profile"]: entry for entry in compiler_profiles()}
    if profile not in profiles:
        raise ValueError(f"{unit}: unknown compiler profile {profile!r}")
    selected = dict(profiles[profile])
    family = selected.get("compiler")
    if compiler is not None and compiler != family:
        raise ValueError(f"{unit}: profile {profile} requires {family}, not {compiler}")
    selected["version"] = version or selected.get("version")
    if family not in SUPPORTED_COMPILERS or selected["version"] not in SUPPORTED_COMPILERS[family]:
        raise ValueError(f"{unit}: unsupported compiler {family}/{selected['version']}")
    flags = selected.get("flags")
    if (not isinstance(flags, list) or "-c" not in flags
            or any(not isinstance(flag, str) or not flag or "\x00" in flag for flag in flags)
            or any(flag in {"-o", "-E", "-S"} for flag in flags)):
        raise ValueError(f"{profile}: expected compile-only flags without output paths")
    selected["flags"] = list(flags)
    return selected


def compiler_command(compilers: Path, settings: dict) -> tuple[Path, dict[str, str]]:
    if settings["compiler"] == "prodg":
        directory = compilers / "ProDG" / settings["version"]
        return directory / "ngccc.exe", {"SN_NGC_PATH": directory.as_posix()}
    return compilers / "GC" / settings["version"] / "mwcceppc.exe", {}
