"""Read-only project/queue views for the local factory dashboard."""
from __future__ import annotations

import fcntl
import re
import sqlite3
from collections import Counter
from pathlib import Path

from harness.decompctl import unit_compiler, default_db
from harness.experiments import artifacts, attempt_history, classify_failure, read_json
from tools.function_manifest import load_function_replacements
from tools.compiler_config import game_c_compiler, compiler_profiles, SUPPORTED_COMPILERS
from tools.relink import extract_c_function


def text_file(path: Path, limit: int = 40000, *, tail: bool = False) -> str:
    try:
        with path.open("rb") as stream:
            if tail:
                stream.seek(max(0, path.stat().st_size - limit))
            return stream.read(limit).decode("utf-8", errors="replace")
    except OSError:
        return ""


def source_export(root: Path, source: str, path: Path | None, boundary: Path) -> dict:
    """Expand saved local headers for export without reading outside the checkout."""
    include = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]\s*(?://.*|/\*.*\*/\s*)?$')
    seen = set()
    missing = set()
    headers = []

    def expand(text: str, parent: Path, allowed_parent: Path, *, context: bool = False) -> str:
        lines = []
        for line in text.splitlines(keepends=True):
            match = include.match(line.rstrip('\r\n'))
            if not match:
                lines.append(line)
                continue
            name = match[1]
            choices = [(parent / name, allowed_parent), (root / 'include' / name, root / 'include')]
            selected_pair = next(((p, allowed) for p, allowed in choices if not p.is_symlink()
                             and p.resolve().is_relative_to(allowed.resolve()) and p.is_file()), None)
            if selected_pair is None:
                missing.add(name)
                lines.append(line)
                continue
            selected, allowed = selected_pair
            resolved = selected.resolve()
            if resolved in seen:
                continue
            if len(seen) >= 64 or selected.stat().st_size > 2_000_000:
                missing.add(name)
                lines.append(line)
                continue
            seen.add(resolved)
            expanded = f'/* {name} */\n' + expand(selected.read_text(errors='replace'), selected.parent, allowed, context=True) + '\n'
            if context:
                lines.append(expanded)
            else:
                headers.append(expanded)
        return ''.join(lines)

    code = expand(source, path.parent if path else boundary, boundary)
    return {'source_copy': code, 'header_context': '\n'.join(headers),
            'missing_headers': sorted(missing)}


def code_ranges(root: Path) -> list[dict]:
    ranges = []
    unit = None
    for line in (root / "config/GVJE08/splits.txt").read_text().splitlines():
        if line and not line[0].isspace() and line.endswith(":"):
            unit = line[:-1]
        match = re.match(r"\s+(\.text|\.init)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)", line)
        if match and unit and unit != "Sections":
            ranges.append({"unit": unit, "section": match[1], "start": int(match[2], 16), "end": int(match[3], 16)})
    return ranges


def read_ledger(root: Path) -> tuple[dict, list[dict], list[dict]]:
    path = default_db(root)
    if not path.exists():
        return {}, [], []
    # Viewing the dashboard must not sync inventory, clear failures, or migrate SQLite.
    connection = sqlite3.connect(path.resolve().as_uri() + "?mode=ro", uri=True, timeout=3)
    connection.row_factory = sqlite3.Row
    try:
        tables = {row[0] for row in connection.execute("SELECT name FROM sqlite_master WHERE type='table'")}
        tasks = {(row["unit"], row["function"]): dict(row)
                 for row in connection.execute("SELECT * FROM tasks")} if "tasks" in tables else {}
        blockers = [dict(row) for row in connection.execute("SELECT * FROM blockers")] if "blockers" in tables else []
        if "blocker_investigations" in tables:
            for blocker in blockers:
                latest = connection.execute("""
                    SELECT * FROM blocker_investigations WHERE blocker_key = ? AND generation = ?
                    ORDER BY created_at DESC, rowid DESC LIMIT 1
                """, (blocker["key"], blocker.get("generation", 0))).fetchone()
                blocker["investigation"] = dict(latest) if latest else None
        links = [dict(row) for row in connection.execute("SELECT * FROM task_blockers")] if "task_blockers" in tables else []
        return tasks, blockers, links
    finally:
        connection.close()


def blocker_detail(root: Path, key: str) -> dict:
    _, blockers, _ = read_ledger(root)
    blocker = next((b for b in blockers if b["key"] == key), None)
    if blocker is None:
        raise ValueError("Unknown blocker")
    job = blocker.get("investigation")
    if not job:
        return {"blocker": blocker, "log": "Investigation will be queued when a batch runs."}
    if not re.fullmatch(r"[a-f0-9]{32}", job["id"]):
        raise ValueError("Invalid investigation ID")
    directory = root / "build/GVJE08/harness/blockers" / job["id"]
    logs = []
    for name in ("specialist.events.jsonl", "review.events.jsonl", "verification.log"):
        content = text_file(directory / name, 20000, tail=True)
        if content:
            logs.append(f"{name}\n{content}")
    result = read_json(directory / "specialist.json")
    return {"blocker": blocker, "log": "\n\n".join(logs) or "Waiting for the specialist session.",
            "result": result, "review": read_json(directory / "review.json"),
            "patch": text_file(directory / "fix.patch", 40000)}


def coordinator_busy(root: Path) -> bool:
    path = root / "build/GVJE08/harness/coordinator.lock"
    if not path.exists():
        return False
    with path.open("rb") as stream:
        try:
            fcntl.flock(stream, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            return True
        fcntl.flock(stream, fcntl.LOCK_UN)
    return False


def project_snapshot(root: Path, *, ledger_view: tuple | None = None) -> dict:
    from harness.retained_assembly import load, valid_record
    retained_registry = load(root)
    ranges = code_ranges(root)
    ledger, blockers, links = read_ledger(root) if ledger_view is None else ledger_view
    replacements = {(entry.unit, entry.name): entry for entry in
                    load_function_replacements(root / "config/GVJE08/functions.json")}
    from harness.attention import attention_by_task
    attention = attention_by_task(root, ledger, replacements)
    scaffold = {(p.parent.relative_to(root / "asm/nonmatchings").as_posix(), p.stem)
                for p in (root / "asm/nonmatchings").glob("**/*.s")}
    open_keys = {b["key"] for b in blockers if b["status"] == "open"}
    dependencies = {}
    for link in links:
        dependencies.setdefault((link["unit"], link["function"]), []).append(link["blocker_key"])
    units = {}
    for item in ranges:
        unit = item["unit"]
        entry = units.setdefault(unit, {"name": unit, "code_bytes": 0, "registered_bytes": 0,
                                       "functions": 0, "registered_functions": 0, "inventory_functions": 0,
                                       "ready": 0, "blocked": 0, "active": 0, "needs_deeper_work": 0, "retained_asm_functions": 0, "retained_asm_bytes": 0})
        entry["code_bytes"] += item["end"] - item["start"]
    functions = []
    # Compiler profiles belong to units. Resolve once per unit in this snapshot
    # instead of reopening shared config files for every unfinished function.
    # Keep this cache request-local so later polls see configuration changes.
    unit_compilers = {}
    symbols = re.compile(r"^(\S+) = (\.text|\.init):0x([0-9A-Fa-f]+);.*\btype:function\b.*\bsize:0x([0-9A-Fa-f]+)")
    for line in (root / "config/GVJE08/symbols.txt").read_text().splitlines():
        match = symbols.match(line)
        if not match:
            continue
        name, section, address, size = match[1], match[2], int(match[3], 16), int(match[4], 16)
        span = next((r for r in ranges if r["section"] == section and r["start"] <= address < r["end"]), None)
        if span is None:
            continue
        unit = span["unit"]
        key = (unit, name)
        task = ledger.get(key, {})
        replacement = replacements.get(key)
        in_inventory = key in scaffold
        if replacement:
            compiler = replacement.compiler
        elif in_inventory:
            if unit not in unit_compilers:
                unit_compilers[unit] = unit_compiler(unit)[0]
            compiler = unit_compilers[unit]
        else:
            compiler = "unclassified"
        # Manifest source coverage takes precedence over stale queue rows. A queue
        # 'integrated' flag without a replacement does not count as source coverage.
        status = "integrated" if replacement else task.get("status", "ready" if in_inventory else "unscaffolded")
        if not replacement and status == "integrated":
            status = "ready" if in_inventory else "unscaffolded"
        retained = valid_record(root, unit, name, retained_registry) if not replacement else None
        if retained:
            status = 'retained_asm'
        elif status == 'retained_asm':
            status = 'blocked'
        task_dependencies = dependencies.get(key, [])
        if status == "ready" and in_inventory and compiler not in SUPPORTED_COMPILERS:
            status = "unclassified"
        elif status == "ready" and open_keys & set(task_dependencies):
            status = "blocked"
        dispatchable = in_inventory and compiler in SUPPORTED_COMPILERS and status == "ready" and not (open_keys & set(task_dependencies))
        failure_kind = task.get("failure_kind") or (
            classify_failure({"summary": task.get("last_failure") or ""}) if status == "blocked" else None)
        entry = {"unit": unit, "name": name, "address": address, "size": size,
                 "status": status, "compiler": compiler, "in_inventory": in_inventory,
                 "dispatchable": dispatchable, "attempts": task.get("attempts", 0),
                 "failure_kind": None if replacement else failure_kind,
                 "last_failure": None if replacement else task.get("last_failure"),
                 "next_experiment": None if replacement else task.get("next_experiment"),
                 "best_mismatched_bytes": task.get("best_mismatched_bytes"),
                 "dependencies": task_dependencies,
                 "open_dependencies": [key for key in task_dependencies if key in open_keys],
                 "registered": bool(replacement), "retained_assembly": retained}
        entry.update(attention.get(key, {"needs_deeper_work": False, "normal_attempts": 0,
                                         "dedicated_attempts": 0, "dedicated_infrastructure_failures": 0}))
        if retained:
            entry.update(needs_deeper_work=False, failure_kind=None, last_failure=None, next_experiment=None, open_dependencies=[])
        functions.append(entry)
        summary = units[unit]
        summary["functions"] += 1
        summary["inventory_functions"] += int(in_inventory)
        summary["retained_asm_functions"] += int(bool(retained))
        summary["retained_asm_bytes"] += min(size, span["end"] - address) if retained else 0
        summary["registered_functions"] += int(bool(replacement))
        summary["registered_bytes"] += min(size, span["end"] - address) if replacement else 0
        summary["ready"] += int(dispatchable)
        summary["blocked"] += int(status == "blocked")
        summary["needs_deeper_work"] += int(entry["needs_deeper_work"])
        summary["active"] += int(status in {"claimed", "submitted"})
    retained_keys = {(f["unit"], f["name"]) for f in functions if f["status"] == "retained_asm"}
    for blocker in blockers:
        blocker["functions"] = [{"unit": link["unit"], "name": link["function"]}
                                for link in links if link["blocker_key"] == blocker["key"] and (link["unit"], link["function"]) not in retained_keys]
    blockers = [b for b in blockers if b["functions"] or not any(l["blocker_key"] == b["key"] for l in links)]
    blockers.sort(key=lambda b: (b["status"] != "open", -len(b["functions"]), b["key"]))
    code_bytes = sum(unit["code_bytes"] for unit in units.values())
    registered = sum(unit["registered_bytes"] for unit in units.values())
    retained_bytes = sum(u["retained_asm_bytes"] for u in units.values())
    totals = {"retained_asm_functions": sum(u["retained_asm_functions"] for u in units.values()), "retained_asm_bytes": retained_bytes, "handled_percent": (registered + retained_bytes) / code_bytes * 100 if code_bytes else 0, "code_bytes": code_bytes, "registered_bytes": registered,
              "source_percent": registered / code_bytes * 100 if code_bytes else 0,
              "functions": len(functions), "registered_functions": sum(f["registered"] for f in functions),
              "inventory_functions": sum(f["in_inventory"] for f in functions),
              "ready": sum(f["dispatchable"] for f in functions),
              "needs_deeper_work": sum(f["needs_deeper_work"] for f in functions),
              "statuses": dict(Counter(f["status"] for f in functions))}
    # Accepted assembly is complete by decision, so it is not a C target.
    totals["c_target_functions"] = totals["functions"] - totals["retained_asm_functions"]
    totals["c_completion_percent"] = (totals["registered_functions"] / totals["c_target_functions"] * 100
                                       if totals["c_target_functions"] else 100)
    for unit in units.values():
        unit["c_target_functions"] = unit["functions"] - unit["retained_asm_functions"]
    from harness.regions import candidates
    regions = candidates(root, list(units.values()))
    return {"regions": regions, "project": "Viewtiful Joe", "version": "GVJE08", "totals": totals,
            "compiler_config": game_c_compiler(),
            "compiler_profiles": compiler_profiles(),
            "units": sorted(units.values(), key=lambda u: u["name"]), "functions": functions,
            "blockers": blockers, "coordinator_busy": coordinator_busy(root),
            "coverage_note": "Registered C replacement bytes / all .init and .text bytes. Original assembly retained by the relink is not counted as decompiled source."}


def task_detail(root: Path, unit: str, name: str) -> dict:
    snapshot = project_snapshot(root)
    task = next((f for f in snapshot["functions"] if f["unit"] == unit and f["name"] == name), None)
    if task is None:
        raise ValueError("Unknown function")
    history = attempt_history(root, unit, name)
    directory = artifacts(root, unit, name)
    snippet = root / "asm/nonmatchings" / unit / f"{name}.s"
    assembly = text_file(snippet, 2_000_000)
    if not assembly:
        lines = text_file(root / "build/GVJE08/asm" / f"{unit}.s", 10_000_000).splitlines()
        collecting = False
        selected = []
        for line in lines:
            if line.startswith(f".fn {name},"):
                collecting = True
            if collecting:
                selected.append(line)
            if collecting and line.startswith(".endfn"):
                break
        assembly = "\n".join(selected)
    source = ""
    source_path = None
    source_boundary = root
    source_label = "No saved candidate"
    comparison = None
    ledger, _, _ = read_ledger(root)
    row = ledger.get((unit, name))
    from harness.review_recovery import review_retry_available, matched_patch, replacement_from_patch
    task["can_retry_review"] = bool(task["status"] != "retained_asm" and row and review_retry_available(root, row))
    request = read_json(directory / "review-retry.json")
    task["review_retry_pending"] = task["status"] != "retained_asm" and request.get("state") == "queued"
    if task["registered"]:
        replacement = next(e for e in load_function_replacements(root / "config/GVJE08/functions.json")
                           if e.unit == unit and e.name == name)
        try:
            source_path = root / replacement.source
            source = extract_c_function(source_path, name)
            source_label = "Registered source"
        except (OSError, ValueError, StopIteration):
            pass
    for attempt in reversed(history):
        checkpoint = directory / f"attempt-{attempt['attempt']}.checkpoint"
        if not source:
            source_path = checkpoint / "scratch" / unit / f"{name}.c"
            source = text_file(source_path, 2_000_000)
            if source:
                source_boundary = checkpoint
                source_label = f"Saved candidate · attempt {attempt['attempt']}"
        for path in sorted(checkpoint.glob("scratch/**/experiments/*/result.json")):
            record = read_json(path)
            score = record.get("mismatched_bytes")
            if isinstance(score, int) and (comparison is None or score < comparison["mismatched_bytes"]):
                comparison = {k: record.get(k) for k in ("status", "mismatched_bytes", "expected_size", "actual_size", "compiler", "compiler_version", "flags", "differences")}
                if not task["registered"]:
                    candidate = text_file(path.parent / f"{name}.c", 2_000_000)
                    if candidate:
                        source = candidate
                        source_path = path.parent / f"{name}.c"
                        source_boundary = checkpoint
                        source_label = f"Best saved experiment · attempt {attempt['attempt']}"
    last_log = ""
    if not source and row:
        source_path = None
        patch = matched_patch(root, row)
        if patch:
            try:
                source = replacement_from_patch(patch.read_text(), unit, name)
                source_label = "Saved matched C · preserved patch"
            except ValueError:
                source = text_file(patch)
                source_label = "Saved matched patch"
    if history:
        number = history[-1]["attempt"]
        last_log = text_file(directory / f"attempt-{number}.events.jsonl", tail=True)
        shared = history[-1].get("shared_session")
        if isinstance(shared, str) and re.fullmatch(r"[a-f0-9]{32}/pass-[1-9][0-9]*", shared):
            run_id, pass_name = shared.split("/")
            last_log = text_file(root / "build/GVJE08/harness/dashboard/runs" / run_id /
                                 (pass_name + ".events.jsonl"), tail=True)
    review_log = text_file(directory / f"attempt-{history[-1]['attempt']}.review.events.jsonl", tail=True) if history else ""
    return {"task": task, "history": history, "assembly": assembly, "source": source,
            **source_export(root, source, source_path, source_boundary),
            "source_label": source_label, "comparison": comparison, "log": last_log,
            "review_log": review_log}
