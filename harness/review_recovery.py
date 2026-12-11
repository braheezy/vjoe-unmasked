"""Recover matched patches after reviewer failures without rematching functions."""
from __future__ import annotations

import json
from pathlib import Path
import re
import subprocess
import sys
import uuid
from contextlib import nullcontext
from tools.decomp_progress import atomic_json


def inaccessible_review(review):
    """A reviewer unable to read its inputs has not rejected the candidate."""
    if review.get('approved'):
        return False
    text=' '.join([review.get('summary',''),*review.get('issues',[])]).lower()
    cannot_inspect=re.search(r'unable|could not|cannot|failed to|blocked before',text)
    sandbox_failure=re.search(r'bubblewrap|user.namespace|create.{0,35}namespace|sandbox.{0,60}(?:blocked|failed|denied)|blocked.{0,60}sandbox|shell could not start|restricted environment|file access failed',text)
    return bool(cannot_inspect and sandbox_failure)


def matched_patch(root, row):
    from harness.decompctl import path_from_root, validate_result
    if not row["artifact_path"] or not row["result_path"]:
        return None
    artifact = path_from_root(root, row["artifact_path"])
    result_file = path_from_root(root, row["result_path"])
    try:
        result = validate_result(json.loads(result_file.read_text()), unit=row["unit"], function=row["function"])
        if result["status"] != "matched" or result["byte_check"] != "MATCH" or not artifact.read_text().strip():
            return None
    except (OSError, ValueError):
        return None
    return artifact


def review_retry_available(root, row):
    return (row["status"] == "blocked" and row["review_status"] == "unreviewed"
            and "integration failed" not in (row["last_failure"] or "").lower()
            and matched_patch(root, row) is not None)


def queue_review_retry(root, row):
    from harness.decompctl import utc_now
    if not review_retry_available(root, row):
        raise ValueError("No saved match is available for review retry")
    directory = root / "build/GVJE08/harness/artifacts" / row["unit"] / row["function"]
    atomic_json(directory / "review-retry.json", dict(state="queued", unit=row["unit"],
                function=row["function"], attempt=row["attempts"], created_at=utc_now()))
    return {"message": "Saved match queued for review in the next batch; no new decomp attempt is needed"}


def consume_review_retries(root, queue, unit=None):
    from harness.decompctl import utc_now
    from harness.experiments import read_json
    restored = 0
    for path in (root / "build/GVJE08/harness/artifacts").glob("**/review-retry.json"):
        request = read_json(path)
        if request.get("state") != "queued" or (unit and request.get("unit") != unit):
            continue
        try:
            row = queue.get(request["unit"], request["function"])
            if path.parent != root / "build/GVJE08/harness/artifacts" / row["unit"] / row["function"]:
                raise ValueError("Invalid review retry request location")
            if row["status"] == "integrated":
                request.update(state="completed", summary="Function is already integrated")
            else:
                linked = queue.connection.execute("""
                    SELECT 1 FROM task_blockers l JOIN blockers b ON b.key = l.blocker_key
                    WHERE l.unit = ? AND l.function = ? AND b.status = 'open'
                """, (row["unit"], row["function"])).fetchone()
                if linked:
                    continue
                if row["attempts"] != request["attempt"]:
                    raise ValueError("Function changed after its retry was requested; inspect its latest result")
                queue.retry_review(root, row["unit"], row["function"])
                request.update(state="accepted", summary="Saved match returned to review")
                restored += 1
            request["updated_at"] = utc_now()
        except (KeyError, ValueError) as error:
            request.update(state="failed", summary=str(error), updated_at=utc_now())
        atomic_json(path, request)
    return restored


def replacement_from_patch(patch, unit, function):
    """Recover one INCLUDE_ASM replacement, retaining common hunk context.

    This recovers a final closing brace that may be unchanged patch context.
    Multiple hunks and edits outside the assembly block are refused.
    """
    source = f"src/{unit}.c"
    paths = re.findall(r"^(?:---|\+\+\+) (?:a/|b/)?([^\t\n]+)", patch, re.MULTILINE)
    if not paths or set(paths) != {source}:
        raise ValueError("Saved patch contains unrelated source files")
    if len(re.findall(r"^@@ ", patch, re.MULTILINE)) != 1:
        raise ValueError("Cannot safely reconstruct a legacy patch with multiple hunks")
    hunk = patch[patch.index("@@ "):].splitlines(keepends=True)[1:]
    before = "".join(line[1:] for line in hunk if line.startswith((" ", "-")))
    after = "".join(line[1:] for line in hunk if line.startswith((" ", "+")))
    snippet = re.escape(f"asm/nonmatchings/{unit}/{function}.s")
    pattern = re.compile(rf"INCLUDE_ASM\({re.escape(function)}\)\s*\{{\s*#include \"{snippet}\"\s*\}}")
    original = pattern.search(before)
    if not original:
        raise ValueError("Saved patch does not replace the assigned assembly block")
    prefix, suffix = before[:original.start()], before[original.end():]
    if not after.startswith(prefix) or (suffix and not after.endswith(suffix)):
        raise ValueError("Saved patch also changes code outside the assigned function")
    replacement = after[len(prefix):len(after) - len(suffix) if suffix else None]
    if not re.search(rf"\b{re.escape(function)}\s*\(", replacement) or "INCLUDE_ASM" in replacement:
        raise ValueError("Saved patch does not contain a C replacement")
    return replacement


def prepare_review_workspace(args, root, queue, row):
    from harness.decompctl import (
        create_worker_workspace, default_worktree_root, default_artifact_root,
        source_relpath, source_patch, git_blob_hash, utc_now,
    )
    from tools.decomp_function import replace_include_asm
    selected = Path(getattr(args, "workspace", row["worktree_path"] or root))
    if selected != root and selected.is_dir():
        return selected
    artifact = matched_patch(root, row)
    if artifact is None:
        raise ValueError("Review needs a preserved matched source patch")
    workspace = default_worktree_root(root) / row["unit"] / f"{row['function']}-review-{uuid.uuid4().hex}"
    args._review_created_workspace = workspace
    with getattr(args, "_source_lock", nullcontext()):
        create_worker_workspace(root, {"worktree_path": str(workspace)})
        source = source_relpath(row["unit"])
        before = (workspace / source).read_bytes()
        patch = artifact.read_text()
        paths = re.findall(r"^(?:---|\+\+\+) (?:a/|b/)?([^\t\n]+)", patch, re.MULTILINE)
        if not paths or set(paths) != {source.as_posix()}:
            raise ValueError("Review recovery patch contains unrelated files")
        checked = subprocess.run(["git", "apply", "--check", str(artifact)], cwd=workspace,
                                 capture_output=True, check=False)
        if checked.returncode == 0:
            subprocess.run(["git", "apply", str(artifact)], cwd=workspace, check=True)
        else:
            replacement = replacement_from_patch(patch, row["unit"], row["function"])
            replace_include_asm(workspace / source, row["function"], replacement)
        directory = default_artifact_root(root) / row["unit"] / row["function"]
        recovered = directory / f"attempt-{row['attempts']}.review-recovery-{uuid.uuid4().hex}.patch"
        recovered.write_text(source_patch(workspace, workspace, paths={source}, before_files={source: before}))
        subprocess.run(["git", "hash-object", "-w", "--stdin"], cwd=root, input=before,
                       check=True, stdout=subprocess.DEVNULL)
        recovered.with_suffix(".base.json").write_text(json.dumps({"source": source.as_posix(), "blob": git_blob_hash(before)}, indent=2) + "\n")
        with queue.connection:
            queue.connection.execute("""
                UPDATE tasks SET worktree_path = ?, artifact_path = ?, updated_at = ?
                WHERE unit = ? AND function = ? AND status = 'submitted'
            """, (str(workspace), str(recovered), utc_now(), row["unit"], row["function"]))
    # Re-establish current evidence for imported or interrupted submissions. This
    # does not register the function in the canonical manifest or spend an attempt.
    from harness.decompctl import run_agent_process
    check_manifest = recovered.with_suffix(".check-manifest.json")
    atomic_json(check_manifest, {row["unit"]: {"functions": {row["function"]: {
        "source": source.as_posix(), "compiler": row["compiler"], "version": row["version"]}}}})
    log_path = recovered.with_suffix(".bytecheck.log")
    with log_path.open("w") as log:
        checked = run_agent_process([sys.executable, "tools/check_replacement_bytes.py", "--manifest", str(check_manifest)],
                                    cwd=workspace, input="", text=True, stdout=log, stderr=subprocess.STDOUT,
                                    timeout=args.agent_timeout_seconds, abort_event=getattr(args, "_abort_event", None))
    atomic_json(recovered.with_suffix(".bytecheck.json"), {"status": "MATCH" if checked.returncode == 0 else "FAILED",
                "unit": row["unit"], "function": row["function"], "log": str(log_path)})
    if checked.returncode:
        raise ValueError(f"The saved match failed its fresh promoted-source byte check; see {log_path}")
    return workspace


def review_diagnostic(events):
    """Surface the provider/process error instead of just a missing receipt."""
    try:
        with events.open("rb") as stream:
            stream.seek(max(0, events.stat().st_size - 16000))
            tail = stream.read().decode(errors="replace")
    except OSError:
        return None
    for line in reversed(tail.splitlines()):
        try:
            item = json.loads(line)
            if isinstance(item, dict) and item.get("type") in {"error", "turn.failed"}:
                error = item.get("error", item)
                if isinstance(error, dict) and error.get("message"):
                    return str(error["message"])[:1200]
        except ValueError:
            if "ERROR " in line or "Rejected(" in line:
                return line[-1200:]
    return None
