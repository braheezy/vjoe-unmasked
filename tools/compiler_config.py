"""Compiler profiles shared by scratch tools, workers, and the native build."""
from __future__ import annotations

import json
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONFIG_PATH = Path("config/GVJE08/compiler.json")
SUPPORTED_PRODG = {"3.5", "3.7", "3.9.3"}
SUPPORTED_COMPILERS = {"prodg": SUPPORTED_PRODG, "mwcc": {"1.2.5n", "1.3", "1.3.2", "2.6"}}


@lru_cache(maxsize=16)
def _read_config(path: Path, mtime: int, ctime: int, size: int) -> dict:
    return json.loads(path.read_text())


def configuration() -> dict:
    path = ROOT / CONFIG_PATH
    stat = path.stat()
    return _read_config(path, stat.st_mtime_ns, stat.st_ctime_ns, stat.st_size)


def game_c_compiler(config: dict | None = None) -> dict:
    config = configuration() if config is None else config
    config = {key: value for key, value in config.items() if key not in {"profiles", "units", "functions"}}
    if config.get("compiler") != "prodg" or config.get("version") not in SUPPORTED_PRODG:
        raise ValueError(f"{CONFIG_PATH}: unsupported game C compiler")
    flags = config.get("flags")
    if (not isinstance(flags, list) or not flags or "-c" not in flags
            or any(not isinstance(flag, str) or not flag.startswith("-") for flag in flags)
            or "-o" in flags):
        raise ValueError(f"{CONFIG_PATH}: expected compile-only flags; output paths are managed by the tools")
    config["flags"] = list(flags)
    return config


DEFAULT_PRODG_VERSION = game_c_compiler()["version"]


def prodg_flags() -> list[str]:
    return list(game_c_compiler()["flags"])


def compiler_profiles(config: dict | None = None) -> list[dict]:
    config = configuration() if config is None else config
    return [dict(game_c_compiler(config), profile="game-c")] + [
        dict(value, profile=name) for name, value in config.get("profiles", {}).items()
    ]


def compiler_settings(unit: str, *, function: str | None = None, compiler: str | None = None,
                      version: str | None = None) -> dict:
    config = configuration()
    if unit.startswith(("dolphin/", "runtime/")) and unit not in config.get("units", {}):
        raise ValueError(f"{unit}: no compiler profile assigned; classify this library unit first")
    profile = config.get("units", {}).get(unit, "game-c")
    profile = config.get("functions", {}).get(unit, {}).get(function, profile)
    profiles = {entry["profile"]: entry for entry in compiler_profiles(config)}
    if profile not in profiles:
        raise ValueError(f"{unit}: unknown compiler profile {profile!r}")
    selected = dict(profiles[profile])
    family = selected.get("compiler")
    if compiler is not None and compiler != family:
        raise ValueError(f"{unit}: profile {profile} requires {family}, not {compiler}")
    if family == 'mwcc' and version is not None and version != selected.get('version'):
        raise ValueError(f"{unit}: profile {profile} requires MWCC {selected.get('version')}; classify a different profile before using {version}")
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
