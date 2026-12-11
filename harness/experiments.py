"""Archive attempts and assemble resumable worker context without running agents."""
from __future__ import annotations

import json
import shutil
from pathlib import Path
from typing import Any

from tools.decomp_progress import atomic_json, digest, experiment_root, scratch_files
from tools.relink import read_asm_function_bytes

FAILURE_KINDS = {"none", "codegen", "compiler", "types", "relocation", "tooling",
                 "infrastructure", "timeout", "unknown"}
RESEARCH_KINDS = {"compiler", "types", "relocation", "tooling"}


def artifacts(root: Path, unit: str, function: str) -> Path:
    return root / "build/GVJE08/harness/artifacts" / unit / function


def read_json(path: Path) -> dict:
    try:
        value = json.loads(path.read_text())
        return value if isinstance(value, dict) else {}
    except (OSError, ValueError):
        return {}


def classify_failure(result: dict) -> str:
    if result.get("status") == "matched" and result.get("byte_check") == "MATCH":
        return "none"
    explicit = result.get("failure_kind")
    if explicit in FAILURE_KINDS and explicit != "none":
        return explicit
    summary = result.get("summary", "").lower()
    if "timed out" in summary:
        return "timeout"
    if any(word in summary for word in ("codex exited", "could not launch", "invalid codex",
                                         "permission", "workspace")):
        return "infrastructure"
    if "relocat" in summary:
        return "relocation"
    if any(word in summary for word in ("compiler family", "compiler version", "c++")):
        return "compiler"
    if "struct" in summary and any(word in summary for word in ("unknown", "recover", "missing")):
        return "types"
    if any(word in summary for word in ("register", "scheduling", "codegen", "instruction")):
        return "codegen"
    return "unknown"


def classify_result(result: dict) -> dict:
    result = dict(result)
    result["failure_kind"] = classify_failure(result)
    result.setdefault("next_experiment", "")
    result.setdefault("dependencies", [])
    return result


def event_usage(path: Path) -> dict | None:
    totals: dict[str, int] = {}
    try:
        with path.open() as stream:
            for line in stream:
                try:
                    event = json.loads(line)
                except ValueError:
                    continue
                if not isinstance(event, dict) or event.get("type") != "turn.completed":
                    continue
                usage = event.get("usage")
                if not isinstance(usage, dict):
                    continue
                for key in ("input_tokens", "cached_input_tokens", "cache_write_input_tokens",
                            "output_tokens", "reasoning_output_tokens"):
                    value = usage.get(key)
                    if isinstance(value, int) and not isinstance(value, bool) and value >= 0:
                        totals[key] = totals.get(key, 0) + value
    except OSError:
        pass
    return totals or None


def copy_regular(source: Path, destination: Path, boundary: Path) -> bool:
    # Never follow a worker-created symlink into shared build or canonical files.
    if source.is_symlink() or not source.is_file():
        return False
    if not source.resolve().is_relative_to(boundary.resolve()):
        return False
    destination.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(source, destination)
    return True


def save_checkpoint(root: Path, row: Any) -> Path | None:
    workspace = Path(row["worktree_path"])
    if not workspace.is_dir():
        return None
    destination = artifacts(root, row["unit"], row["function"]) / f"attempt-{row['attempts']}.checkpoint"
    candidate_saved = False
    for relative in scratch_files(row["unit"], row["function"]):
        copied = copy_regular(workspace / relative, destination / relative, workspace)
        candidate_saved = candidate_saved or (copied and relative.suffix == ".c")
    experiments = experiment_root(workspace, row["unit"], row["function"])
    for source in experiments.glob("*/*"):
        if source.name in {"result.json", "expected.bin", "actual.bin",
                           *(p.name for p in scratch_files(row["unit"], row["function"]))}:
            relative = source.relative_to(workspace)
            copied = copy_regular(source, destination / relative, workspace)
            candidate_saved = candidate_saved or (copied and source.suffix == ".c")
    return destination if candidate_saved else None


def attempt_history(root: Path, unit: str, function: str, *, before: int | None = None) -> list[dict]:
    directory = artifacts(root, unit, function)
    history = []
    directories = [directory]
    # Receipts retain their original identity; SDK renames do not erase history.
    aliases = read_json(root / 'config/GVJE08/symbol_aliases.json')
    directories.extend(artifacts(root, unit, old) for old, current in aliases.items() if current == function and old != function)
    for path in (p for d in directories for p in d.glob("attempt-*.result.json")):
        try:
            attempt = int(path.name.split("-")[1].split(".")[0])
        except ValueError:
            continue
        if before is not None and attempt >= before:
            continue
        result = read_json(path)
        if not result:
            continue
        review = read_json(path.parent / f"attempt-{attempt}.review.json")
        history.append({"attempt": attempt, **classify_result(result),
                        "review": review, "result_path": str(path)})
    return sorted(history, key=lambda entry: entry["attempt"])


def best_candidate(root: Path, row: Any) -> tuple[Path, dict] | None:
    """Choose by measured byte distance, scoped to the current target and tool inputs."""
    unit, function = row["unit"], row["function"]
    asm = root / "build/GVJE08/asm" / f"{unit}.s"
    try:
        target = read_asm_function_bytes(asm, function)
    except (OSError, ValueError):
        return None
    choices = []
    # Every experiment repeats the same oracle/tool input hashes. On the host
    # mount, rereading those inputs for hundreds of receipts makes a saved-match
    # lookup take minutes. Cache within this lookup only; future calls must
    # still detect changed canonical inputs.
    input_digests = {}

    def current_digest(relative):
        if relative not in input_digests:
            path = root / relative
            input_digests[relative] = digest(path.read_bytes()) if path.is_file() else None
        return input_digests[relative]
    for path in artifacts(root, unit, function).glob("attempt-*.checkpoint/scratch/**/experiments/*/result.json"):
        record = read_json(path)
        if (record.get("unit") != unit or record.get("function") != function
                or record.get("compiler", "prodg") != row["compiler"]
                or record.get("compiler_version") != row["version"]
                or record.get("target_sha256") != digest(target)
                or record.get("status") not in {"match", "diff"}):
            continue
        try:
            if any(current_digest(relative) != sha for relative, sha in record["inputs"].items()):
                continue
            directory = path.parent
            if (directory / "expected.bin").read_bytes() != target:
                continue
            if any(digest((directory / p.name).read_bytes()) != record["files"][p.name]
                   for p in scratch_files(unit, function)[:2]):
                continue
            actual = (directory / "actual.bin").read_bytes()
            score = sum(a != b for a, b in zip(target, actual)) + abs(len(target) - len(actual))
        except (OSError, KeyError, TypeError):
            continue
        choices.append((score, str(path), directory, {**record, "mismatched_bytes": score}))
    if not choices:
        return None
    _, _, directory, record = min(choices, key=lambda item: (item[0], item[1]))
    return directory, record


def restore_checkpoint(root: Path, row: Any, workspace: Path) -> dict:
    unit, function = row["unit"], row["function"]
    history = attempt_history(root, unit, function, before=row["attempts"])
    restored = []
    checkpoints = []
    # A coordinator may preserve a corrected candidate/notes without spending
    # another matching attempt. Prefer that checkpoint, fenced to this task's
    # archive, rather than silently restoring older notes from attempt history.
    saved = row["checkpoint_path"] if "checkpoint_path" in row.keys() else None
    if saved:
        checkpoint = Path(saved)
        if not checkpoint.is_absolute():
            checkpoint = root / checkpoint
        if (not checkpoint.is_symlink() and checkpoint.is_dir()
                and checkpoint.resolve().parent == artifacts(root, unit, function).resolve()):
            checkpoints.append(checkpoint)
    checkpoints.extend(artifacts(root, unit, function) / f"attempt-{attempt['attempt']}.checkpoint"
                       for attempt in reversed(history))
    # Restore latest notes and last edited candidate even if compilation never finished.
    for checkpoint in checkpoints:
        source = scratch_files(unit, function)[0]
        if not (checkpoint / source).is_file():
            continue
        for relative in scratch_files(unit, function):
            if copy_regular(checkpoint / relative, workspace / relative, checkpoint):
                restored.append(str(relative))
        break
    best = best_candidate(root, row)
    if best:
        directory, record = best
        for relative in scratch_files(unit, function)[:2]:
            if copy_regular(directory / relative.name, workspace / relative, directory):
                if str(relative) not in restored:
                    restored.append(str(relative))
    context = {"restored_files": restored,
               "best_measurement": best[1] if best else None,
               "must_recheck": bool(restored), "history": history}
    atomic_json(workspace / "scratch" / unit / f"{function}.resume.json", context)
    return context


def audit(root: Path) -> dict:
    counts: dict[str, int] = {}
    tasks = []
    base = root / "build/GVJE08/harness/artifacts"
    directories = {p.parent for p in base.glob("**/attempt-*.result.json")}
    for directory in sorted(directories):
        relative = directory.relative_to(base)
        unit, function = relative.parent.as_posix(), relative.name
        history = attempt_history(root, unit, function)
        if not history:
            continue
        latest = history[-1]
        category = latest["failure_kind"]
        counts[category] = counts.get(category, 0) + 1
        tasks.append({"unit": unit, "function": function, "attempts": len(history),
                      "failure_kind": category, "summary": latest["summary"],
                      "next_experiment": latest["next_experiment"],
                      "usage": latest.get("usage"),
                      "checkpoint_available": any(directory.glob("attempt-*.checkpoint/scratch/**/*.c"))})
    return {"latest_outcomes": counts, "tasks": tasks}
