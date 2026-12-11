"""A bounded specialist lane for shared blockers, with independently checked fixes."""
from __future__ import annotations

import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import time
import uuid

from harness.agent_roles import role_arguments
from tools.decomp_progress import atomic_json


EXPECTED_DOL_SHA1 = "d146bb1d3ee33a3350a5c22117f64b65cd19296d"
ACTIVE = ("investigating", "reviewing", "verifying")


def ensure_schema(connection):
    columns = {r["name"] for r in connection.execute("PRAGMA table_info(blockers)")}
    if "generation" not in columns:
        connection.execute("ALTER TABLE blockers ADD COLUMN generation INTEGER NOT NULL DEFAULT 0")
    connection.executescript("""
        CREATE TABLE IF NOT EXISTS blocker_investigations (
            id TEXT PRIMARY KEY, blocker_key TEXT NOT NULL, generation INTEGER NOT NULL,
            state TEXT NOT NULL, summary TEXT NOT NULL DEFAULT '', input_needed TEXT,
            workspace TEXT, artifact_dir TEXT, created_at TEXT NOT NULL, updated_at TEXT NOT NULL
        );
        CREATE INDEX IF NOT EXISTS investigations_key_idx
            ON blocker_investigations(blocker_key, generation, created_at);
    """)


def update_job(queue, job_id, state, summary="", input_needed=None, **fields):
    from harness.decompctl import utc_now
    values = dict(state=state, summary=summary, input_needed=input_needed,
                  updated_at=utc_now(), **fields)
    if set(values) - {"state", "summary", "input_needed", "updated_at", "workspace", "artifact_dir"}:
        raise ValueError("invalid investigation update")
    with queue.connection:
        queue.connection.execute(
            "UPDATE blocker_investigations SET " + ", ".join(f"{k} = ?" for k in values) + " WHERE id = ?",
            [*values.values(), job_id])


def recover_investigations(queue, root):
    # Called only after acquiring the exclusive coordinator lock. Pending reviews
    # and verified proposals survive; an interrupted agent is not restarted blindly.
    from harness.decompctl import utc_now
    restored = False
    for job in queue.connection.execute("SELECT * FROM blocker_investigations WHERE state = 'verifying'").fetchall():
        directory = root / "build/GVJE08/harness/blockers" / job["id"]
        marker = directory / "canonical-transaction.json"
        if not marker.exists():
            continue
        changes = json.loads(marker.read_text())
        originals = {}
        units = {t["unit"] for t in affected_tasks(queue, job["blocker_key"])}
        for relative, hashes in changes.items():
            path = Path(relative)
            if path.is_absolute() or ".." in path.parts or not allowed_path(path, units):
                raise ValueError(f"Invalid interrupted blocker transaction path: {path}")
            target = root / path
            if target.is_symlink() or not target.resolve().is_relative_to(root.resolve()):
                raise ValueError(f"Interrupted blocker target escapes checkout: {path}")
            current = hashlib.sha256(target.read_bytes()).hexdigest() if target.exists() else None
            if current not in (hashes["before"], hashes["after"]):
                raise ValueError(f"Interrupted blocker fix overlaps newer edits in {path}; saved backup: {directory}")
            backup = directory / "canonical-before" / path
            data = backup.read_bytes() if hashes["before"] is not None else None
            if (hashlib.sha256(data).hexdigest() if data is not None else None) != hashes["before"]:
                raise ValueError(f"Interrupted blocker backup checksum mismatch: {path}")
            originals[path] = data
        write_changes(root, originals)
        restored = True
    with queue.connection:
        queue.connection.execute("""
            UPDATE blocker_investigations SET state = 'exhausted',
                summary = 'Investigation interrupted. Evidence retained; retry when ready.', updated_at = ?
            WHERE state IN ('investigating', 'reviewing', 'verifying')
        """, (utc_now(),))
    return restored


def enqueue_investigations(queue, unit=None):
    from harness.decompctl import utc_now
    with queue.connection:
        queue.connection.execute("""
            INSERT INTO blocker_investigations
                (id, blocker_key, generation, state, created_at, updated_at)
            SELECT lower(hex(randomblob(16))), b.key, b.generation, 'queued', ?, ?
            FROM blockers b WHERE b.status = 'open' AND EXISTS (
                SELECT 1 FROM task_blockers l JOIN tasks t USING (unit, function)
                WHERE l.blocker_key = b.key AND t.status = 'blocked'
                    AND (? IS NULL OR t.unit = ?)
            ) AND NOT EXISTS (
                SELECT 1 FROM blocker_investigations j
                WHERE j.blocker_key = b.key AND j.generation = b.generation
            )
        """, (utc_now(), utc_now(), unit, unit))


def retry_investigation(queue, key):
    from harness.decompctl import utc_now
    blocker = queue.connection.execute("SELECT * FROM blockers WHERE key = ? AND status = 'open'", (key,)).fetchone()
    if blocker is None:
        raise ValueError("Only open blockers can be investigated")
    current = queue.connection.execute("""
        SELECT * FROM blocker_investigations WHERE blocker_key = ? AND generation = ?
        ORDER BY created_at DESC, rowid DESC LIMIT 1
    """, (key, blocker["generation"])).fetchone()
    if current and current["state"] in (*ACTIVE, "queued", "awaiting_review", "awaiting_verification"):
        raise ValueError("This blocker already has a pending investigation")
    job_id, now = uuid.uuid4().hex, utc_now()
    with queue.connection:
        queue.connection.execute("""
            INSERT INTO blocker_investigations (id, blocker_key, generation, state, created_at, updated_at)
            VALUES (?, ?, ?, 'queued', ?, ?)
        """, (job_id, key, blocker["generation"], now, now))
    return {"message": "Investigation queued for the next batch", "id": job_id}


def pending_jobs(queue, unit=None, states=("queued", "awaiting_review")):
    placeholders = ",".join("?" for _ in states)
    return [dict(row) for row in queue.connection.execute(f"""
        SELECT j.*, b.kind, b.summary AS blocker_summary FROM blocker_investigations j
        JOIN blockers b ON b.key = j.blocker_key AND b.generation = j.generation
        WHERE b.status = 'open' AND j.state IN ({placeholders}) AND EXISTS (
            SELECT 1 FROM task_blockers l JOIN tasks t USING (unit, function)
            WHERE l.blocker_key = b.key AND t.status = 'blocked' AND (? IS NULL OR t.unit = ?)
        ) ORDER BY j.created_at, j.rowid
    """, (*states, unit, unit))]


def affected_tasks(queue, key):
    return [dict(row) for row in queue.connection.execute("""
        SELECT t.* FROM tasks t JOIN task_blockers l USING (unit, function)
        WHERE l.blocker_key = ? AND t.status = 'blocked' ORDER BY t.unit, t.function
    """, (key,))]


def code_snapshot(root):
    excluded = {".git", "build", "scratch", "out", "orig", "__pycache__", "node_modules"}
    files = {}
    for directory, names, filenames in os.walk(root, followlinks=False):
        names[:] = [n for n in names if n not in excluded and not (Path(directory) / n).is_symlink()]
        for name in filenames:
            path = Path(directory) / name
            if (path.is_symlink() or name == ".git" or name.endswith((".iso", ".pyc", ".TMP"))
                    or name in {".ninja_log", ".ninja_deps", ".DS_Store"}):
                continue
            files[path.relative_to(root)] = path.read_bytes()
    return files


def allowed_path(path, units):
    return ((path.parts[0] == "tools" and path.suffix == ".py")
            or (path.parts[0] == "include" and path.suffix == ".h")
            or path in {Path("src") / f"{unit}.c" for unit in units})


def refresh_private_tool_log(workspace):
    """Reconcile copied tool mtimes with Ninja's copied installation records."""
    log = workspace / "build/.ninja_log"
    outputs = [name for name in ("native-tools/dtk", "native-tools/wibo", "tools/compilers")
               if (workspace / "build" / name).exists()]
    if not outputs or not log.is_file():
        return
    # Touching installed outputs alone is insufficient: Ninja compares download
    # inputs with the *recorded* output mtime in .ninja_log. Snapshot creation
    # gives download_tool.py a newer mtime than the installation's old record.
    # Restat updates those timestamps without changing commands, tags, or tools.
    # Ninja runs this tool before loading its manifest, so -f cannot select the
    # builddir's log. Give it an isolated log and a build symlink for stat paths.
    with tempfile.TemporaryDirectory(prefix="tool-restat-", dir=workspace / "build") as temporary:
        temporary = Path(temporary)
        (temporary / "build").symlink_to((workspace / "build").resolve(), target_is_directory=True)
        copied_log = temporary / ".ninja_log"
        shutil.copy2(log, copied_log)
        subprocess.run(["ninja", "-t", "restat", *["build/" + name for name in outputs]],
                       cwd=temporary, check=True)
        copied_log.replace(log)


def copy_private_build_inputs(root, workspace):
    """Copy original split inputs, never other sessions or generated C objects."""
    source = root / "build/GVJE08"
    destination = workspace / "build/GVJE08"
    if not source.is_dir():
        return
    destination.mkdir(parents=True, exist_ok=True)
    for path in source.iterdir():
        if path.is_file() and not path.is_symlink():
            shutil.copy2(path, destination / path.name)
    for name in ("asm", "include", "dep"):
        if (source / name).is_dir():
            shutil.copytree(source / name, destination / name)
    config = source / "config.json"
    if config.is_file():
        for unit in json.loads(config.read_text()).get("units", []):
            if not unit.get("object"):
                continue
            path = Path(unit["object"])
            relative = path.relative_to("build/GVJE08")
            if ".." in relative.parts or not (root / path).resolve().is_relative_to(source.resolve()):
                raise ValueError(f"Split object escapes build inputs: {path}")
            target = destination / relative
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(root / path, target)


def private_workspace(root, workspace):
    from harness.decompctl import create_worker_workspace
    from harness.storage_health import storage_health
    storage = storage_health(root / "build")
    if not storage['ok']:
        raise RuntimeError('Insufficient storage for private build snapshot: '+storage['reason'])
    create_worker_workspace(root, {"worktree_path": str(workspace)})
    # create_worker_workspace shares generated inputs for ordinary matching.
    # A tooling specialist can run configure/relink: give it private build outputs.
    shutil.rmtree(workspace / "build")
    (workspace / "build").mkdir()
    for name in ("tools", "native-tools"):
        source = root / "build" / name
        if source.exists():
            # Ninja may refresh download targets after a new source snapshot.
            # Never let that overwrite a shared compiler or running executable.
            shutil.copytree(source, workspace / "build" / name)
    ninja_log = root / "build/.ninja_log"
    if ninja_log.exists():
        shutil.copy2(ninja_log, workspace / "build/.ninja_log")
    for output in ("native-tools/dtk", "native-tools/wibo", "tools/compilers"):
        target = workspace / "build" / output
        if target.exists():
            target.touch()
    copy_private_build_inputs(root, workspace)
    # Reuse identical pinned compilation inputs when only the checkout path
    # changed. The compiler helper refuses path/time-sensitive C and debug flags.
    atomic_json(workspace/'build/compiler-cache-source.json', dict(root=str(root.resolve())))
    refresh_private_tool_log(workspace)
    return workspace


def restore_candidate(root, task, workspace):
    from harness.experiments import restore_checkpoint
    # restore_checkpoint normally receives a newly claimed row (attempt N+1).
    # Specialists inspect an already finished row and must include attempt N.
    return restore_checkpoint(root, {**task, "attempts": task["attempts"] + 1}, workspace)


def read_result(path, key, review=False):
    value = json.loads(path.read_text())
    if value.get("key") != key or not isinstance(value.get("summary"), str) or not value["summary"].strip():
        raise ValueError("Investigation result has an invalid key or summary")
    if review:
        if not isinstance(value.get("approved"), bool) or not isinstance(value.get("issues"), list):
            raise ValueError("Invalid blocker review")
    elif (value.get("status") not in {"fix_proposed", "unresolved", "needs_input"}
          or not isinstance(value.get("evidence"), list)
          or not value["evidence"] or not all(isinstance(e, str) and e.strip() for e in value["evidence"])):
        raise ValueError("Investigation must return concrete evidence and a valid status")
    if not review and value["status"] == "needs_input" and not value.get("input_needed"):
        raise ValueError("Needs input must name a specific missing asset or decision")
    return value


def quota_stopped(args):
    budget = getattr(args, "_weekly_budget", None)
    return bool(budget and budget.stop_requested.is_set())


def call_agent(args, root, workspace, directory, key, context, review=False):
    from harness.decompctl import run_agent_process
    stem = "review" if review else "specialist"
    role = "blocker_reviewer" if review else "blocker_specialist"
    prompt_file = root / "harness/prompts" / ("blocker-reviewer.md" if review else "blocker-specialist.md")
    schema = root / "harness/schemas" / ("blocker-review.json" if review else "blocker-result.json")
    result_file = directory / f"{stem}.json"
    command = [args.codex, "exec", "--json", "--ephemeral", "-C", str(workspace),
               "--output-schema", str(schema), "--output-last-message", str(result_file)]
    command += (["-s", "read-only"] if review else ["--dangerously-bypass-approvals-and-sandbox"])
    command += role_arguments(root, role, getattr(args, "model", None)) + ["-"]
    prompt = prompt_file.read_text().replace("{{BLOCKER_CONTEXT}}", json.dumps(context, indent=2))
    with (directory / f"{stem}.events.jsonl").open("w") as log:
        result = run_agent_process(command, cwd=workspace, input=prompt, text=True, stdout=log,
                                   stderr=subprocess.STDOUT,
                                   timeout=getattr(args, "blocker_timeout_seconds", 1800),
                                   rate_limit=getattr(args, "_rate_limit", None),
                                   abort_event=getattr(args, "_abort_event", None))
    if result.returncode:
        raise ValueError(f"{role} exited {result.returncode}; evidence retained")
    return read_result(result_file, key, review)


def investigate(args, root, db_path, job):
    from harness.decompctl import Queue, remove_worker_workspace, source_patch
    queue = Queue(db_path)
    directory = Path(job.get("artifact_dir") or root / "build/GVJE08/harness/blockers" / job["id"])
    workspace = Path(job.get("workspace") or root / "build/GVJE08/harness/worktrees/blockers" / job["id"])
    directory.mkdir(parents=True, exist_ok=True)
    context = None
    try:
        if job["state"] == "queued":
            with args._source_lock:
                if quota_stopped(args) or args._halt_event.is_set() or (args.stop_file and Path(args.stop_file).exists()):
                    return
                update_job(queue, job["id"], "investigating", "Reproducing the shared failure",
                           workspace=str(workspace), artifact_dir=str(directory))
                private_workspace(root, workspace)
                tasks = affected_tasks(queue, job["blocker_key"])
                for task in tasks:
                    restore_candidate(root, task, workspace)
                before = code_snapshot(workspace)
            for path, content in before.items():
                target = directory / "baseline" / path
                target.parent.mkdir(parents=True, exist_ok=True)
                target.write_bytes(content)
            context = dict(key=job["blocker_key"], kind=job["kind"], summary=job["blocker_summary"],
                           functions=tasks, workspace=str(workspace), artifact_dir=str(directory),
                           allowed_files=["tools/*.py", "include/**/*.h",
                                          *[f"src/{unit}.c" for unit in sorted({t['unit'] for t in tasks})]])
            atomic_json(directory / "context.json", context)
            print(f"Investigating shared blocker {job['blocker_key']} in {workspace}", flush=True)
            result = call_agent(args, root, workspace, directory, job["blocker_key"], context)
            after = code_snapshot(workspace)
            changed = {p for p in before.keys() | after.keys() if before.get(p) != after.get(p)}
            units = {t["unit"] for t in tasks}
            forbidden = [str(p) for p in changed if not allowed_path(p, units)]
            if forbidden:
                raise ValueError("Specialist changed forbidden files: " + ", ".join(forbidden))
            patch = source_patch(workspace, workspace, paths=changed,
                                 before_files={p: before[p] for p in changed if p in before})
            (directory / "fix.patch").write_text(patch)
            atomic_json(directory / "changes.json", [p.as_posix() for p in sorted(changed)])
            for path in changed:
                if path in after:
                    target = directory / "proposed" / path
                    target.parent.mkdir(parents=True, exist_ok=True)
                    target.write_bytes(after[path])
            if (workspace / "scratch").exists():
                shutil.copytree(workspace / "scratch", directory / "scratch", dirs_exist_ok=True)
            if result["status"] != "fix_proposed":
                update_job(queue, job["id"], "needs_input" if result["status"] == "needs_input" else "exhausted",
                           result["summary"], result.get("input_needed"))
                return
            if not changed:
                raise ValueError("A proposed fix must contain a nonempty patch")
            update_job(queue, job["id"], "awaiting_review", result["summary"])
        else:
            context = json.loads((directory / "context.json").read_text())
        if quota_stopped(args) or args._halt_event.is_set():
            return
        update_job(queue, job["id"], "reviewing", "Independent review of the shared fix")
        context.update(patch=str(directory / "fix.patch"), result=str(directory / "specialist.json"))
        review = call_agent(args, root, workspace, directory, job["blocker_key"], context, review=True)
        update_job(queue, job["id"], "awaiting_verification" if review["approved"] else "exhausted",
                   review["summary"] + ("; " + "; ".join(review["issues"]) if review["issues"] else ""))
    except Exception as error:
        try:
            if workspace.exists() and (workspace / "scratch").exists():
                shutil.copytree(workspace / "scratch", directory / "scratch", dirs_exist_ok=True)
            # Preserve a timed-out session's edits even without a final response.
            if workspace.exists() and (directory / "baseline").exists():
                before = code_snapshot(directory / "baseline")
                after = code_snapshot(workspace)
                changed = {p for p in before.keys() | after.keys() if before.get(p) != after.get(p)}
                (directory / "unfinished.patch").write_text(
                    source_patch(workspace, workspace, paths=changed,
                                 before_files={p: before[p] for p in changed if p in before}))
        except Exception as archival_error:
            error = ValueError(f"{error}; additional evidence could not be archived: {archival_error}")
        update_job(queue, job["id"], "exhausted", str(error))
        print(f"decompctl: blocker investigation {job['blocker_key']}: {error}", flush=True)
    finally:
        latest = queue.connection.execute("SELECT state FROM blocker_investigations WHERE id = ?", (job["id"],)).fetchone()
        if latest and latest["state"] in {"exhausted", "needs_input"} and workspace.exists():
            with args._source_lock:
                remove_worker_workspace(root, workspace)
        queue.close()


def merge_changes(root, directory, units):
    paths = [Path(p) for p in json.loads((directory / "changes.json").read_text())]
    if not paths or len(set(paths)) != len(paths):
        raise ValueError("Invalid blocker change list")
    merged = {}
    with tempfile.TemporaryDirectory(prefix="decomp-blocker-merge-") as temporary:
        for path in paths:
            if path.is_absolute() or ".." in path.parts or not allowed_path(path, units):
                raise ValueError(f"Forbidden blocker fix path: {path}")
            target = root / path
            if target.is_symlink() or not target.resolve().is_relative_to(root.resolve()):
                raise ValueError(f"Blocker fix target escapes checkout: {path}")
            base_path, proposed_path = directory / "baseline" / path, directory / "proposed" / path
            base = base_path.read_bytes() if base_path.exists() else None
            proposed = proposed_path.read_bytes() if proposed_path.exists() else None
            current = target.read_bytes() if target.exists() else None
            if current == base or current == proposed:
                merged[path] = proposed
            elif base is not None and current is not None and proposed is not None:
                files = [Path(temporary) / name for name in ("current", "base", "proposed")]
                for file, data in zip(files, (current, base, proposed)):
                    file.write_bytes(data)
                result = subprocess.run(["git", "merge-file", "-p", *map(str, files)],
                                        capture_output=True, check=False)
                if result.returncode:
                    raise ValueError(f"Blocker fix conflicts with newer work: {path}")
                merged[path] = result.stdout
            else:
                raise ValueError(f"Blocker fix conflicts with newer work: {path}")
    return merged


def write_changes(root, changes):
    for path, data in changes.items():
        target = root / path
        if data is None:
            target.unlink(missing_ok=True)
        else:
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(data)


def verify_fix(args, root, db_path, job):
    """Called by the serial integrator under the shared source lock."""
    from harness.decompctl import Queue, remove_worker_workspace, run_agent_process
    queue = Queue(db_path)
    directory = Path(job["artifact_dir"])
    workspace = root / "build/GVJE08/harness/worktrees/blockers" / f"{job['id']}-verification"
    original_workspace = Path(job["workspace"])
    canonical_touched = False
    backups = {}
    try:
        current = queue.connection.execute("SELECT * FROM blockers WHERE key = ?", (job["blocker_key"],)).fetchone()
        if not current or current["status"] != "open" or current["generation"] != job["generation"]:
            raise ValueError("Blocker changed while its fix was under review")
        tasks = affected_tasks(queue, job["blocker_key"])
        if not tasks or any(t["compiler"] not in {"prodg", "mwcc"} or not t["checkpoint_path"] for t in tasks):
            raise ValueError("Independent verification requires preserved candidates in the supported compiler lane")
        if not read_result(directory / "review.json", job["blocker_key"], review=True)["approved"]:
            raise ValueError("Blocker proposal has no independent approval")
        update_job(queue, job["id"], "verifying", "Rechecking candidates, promoted source, and the complete DOL")
        changes = merge_changes(root, directory, {t["unit"] for t in tasks})
        deadline = time.monotonic() + getattr(args, "blocker_timeout_seconds", 1800)
        private_workspace(root, workspace)
        write_changes(workspace, changes)
        with (directory / "verification.log").open("w") as log:
            candidate_checks = []

            def check(command, cwd=workspace, *, allow_diff=False):
                log.write("$ " + " ".join(map(str, command)) + "\n")
                log.flush()
                remaining = deadline - time.monotonic()
                if remaining <= 0:
                    raise ValueError("Blocker verification reached its time limit")
                completed = run_agent_process(list(map(str, command)), cwd=cwd, input="", text=True,
                                              stdout=log, stderr=subprocess.STDOUT,
                                              timeout=remaining,
                                              abort_event=getattr(args, "_abort_event", None))
                if completed.returncode and not (allow_diff and completed.returncode == 1):
                    raise ValueError(f"Verification failed ({completed.returncode}): {' '.join(map(str, command))}")
                return completed.returncode

            for task in tasks:
                restore_candidate(root, task, workspace)
                experiments = workspace / 'scratch' / task['unit'] / task['function'] / 'experiments'
                previous = set(experiments.glob('*/result.json'))
                code = check([sys.executable, "tools/decomp_function.py", "try", task["unit"], task["function"]],
                             allow_diff=current['kind'] == 'types')
                fresh = set(experiments.glob('*/result.json')) - previous
                if len(fresh) != 1:
                    raise ValueError('Candidate recheck did not produce one fresh compiler receipt')
                receipt_path = fresh.pop()
                receipt = json.loads(receipt_path.read_text())
                if receipt.get('error') or not (receipt_path.parent / 'actual.bin').is_file():
                    raise ValueError('Candidate still fails compilation or relocation after the type correction')
                saved_receipt = directory / 'verification-candidates' / task['unit'] / task['function'] / receipt_path.parent.name
                saved_receipt.parent.mkdir(parents=True, exist_ok=True)
                shutil.copytree(receipt_path.parent, saved_receipt)
                candidate_checks.append(dict(unit=task['unit'], function=task['function'],
                    matched=code == 0, receipt=str(saved_receipt / 'result.json'),
                    actual_size=receipt.get('actual_size'), expected_size=receipt.get('expected_size'),
                    mismatched_bytes=receipt.get('mismatched_bytes')))
                if code == 0:
                    check([sys.executable, "tools/decomp_function.py", "promote", task["unit"], task["function"]])
                else:
                    log.write('Type correction compiled successfully; remaining DIFF is unpromoted codegen work.\n')
                    log.flush()
            check([sys.executable, "tools/check_replacements.py"])
            check([sys.executable, "tools/check_replacement_bytes.py"])
            check([sys.executable, "tools/build.py", "build"])
            digest = hashlib.sha1((workspace / "build/GVJE08/main.dol").read_bytes()).hexdigest()
            if digest != EXPECTED_DOL_SHA1:
                raise ValueError(f"Independent DOL checksum mismatch: {digest}")
            # Candidate promotions above prove the fixed extraction/ABI path.
            # Integrate only the specialist fix; normal workers own C promotion.
            backups = {p: (root / p).read_bytes() if (root / p).exists() else None for p in changes}
            for path, data in backups.items():
                if data is not None:
                    saved = directory / "canonical-before" / path
                    saved.parent.mkdir(parents=True, exist_ok=True)
                    saved.write_bytes(data)
            atomic_json(directory / "canonical-transaction.json", {
                str(path): {"before": hashlib.sha256(backups[path]).hexdigest() if backups[path] is not None else None,
                            "after": hashlib.sha256(data).hexdigest() if data is not None else None}
                for path, data in changes.items()})
            canonical_touched = True
            write_changes(root, changes)
            check([sys.executable, "tools/check_replacements.py"], root)
            check([sys.executable, "tools/check_replacement_bytes.py"], root)
            check([sys.executable, "tools/build.py", "build"], root)
            if hashlib.sha1((root / "build/GVJE08/main.dol").read_bytes()).hexdigest() != EXPECTED_DOL_SHA1:
                raise ValueError("Canonical DOL checksum mismatch")
        matches = sum(item['matched'] for item in candidate_checks)
        evidence = (f"{read_result(directory / 'specialist.json', job['blocker_key'])['summary']} "
                    f"Independent review approved. {matches}/{len(tasks)} preserved candidates passed exact scratch "
                    f"and promoted-source checks; {len(tasks)-matches} compiled with remaining codegen DIFF and were not promoted. "
                    f"All registered replacements passed; private and canonical full DOL SHA1 {EXPECTED_DOL_SHA1}. "
                    f"Evidence: {directory}")
        # Do not silently release newly reported candidates that were not checked.
        atomic_json(directory / "verified.json", dict(dol_sha1=EXPECTED_DOL_SHA1,
                    candidate_checks=candidate_checks,
                    functions=[f"{t['unit']}/{t['function']}" for t in tasks],
                    files={str(p): hashlib.sha256(data).hexdigest() if data is not None else None
                           for p, data in changes.items()}))
        released = queue.resolve_blocker(job["blocker_key"], evidence,
                    investigation_id=job["id"], generation=job["generation"],
                    verified_identity={(t["unit"], t["function"], t["attempts"], t["checkpoint_path"]) for t in tasks})
        canonical_touched = False
        print(f"Resolved shared blocker {job['blocker_key']}; {released} functions returned to the queue", flush=True)
        return True
    except Exception as error:
        if canonical_touched:
            write_changes(root, backups)
            # Outputs from a rejected build must not be reused as a successful
            # final check. The factory reruns its baseline after rollback.
            args._blocker_rollback = True
        update_job(queue, job["id"], "exhausted", str(error))
        print(f"decompctl: blocker fix {job['blocker_key']} not accepted: {error}", flush=True)
        return False
    finally:
        for saved in (workspace, original_workspace):
            if saved.exists():
                remove_worker_workspace(root, saved)
        queue.close()
