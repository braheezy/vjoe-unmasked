# Commit plans


When asked to organize uncommitted work, inspect read-only Git status, diffs and
recent subjects in the VM. Group coherent changes with short, imperative subjects;
use a body only to explain a non-obvious decision. Keep each unit's source and
replacement manifest entries together. Include researched splits with their
reports and scaffolds; exclude generated compiler outputs. Split shared files
using intermediate snapshots where whole-file staging would mix unrelated work.

Use `tools/commit_plan.py prepare --spec scratch/<plan>.json
--output commit-plans/<name>` in the VM to freeze a plan without writing Git.
The spec contains `commits`, each with a `message`, optional `body`, and `files`.
A file is either a project-relative path or `{ "path": "target", "content_path":
"scratch/intermediate" }` for partial changes. The last snapshot of each file
must equal its working contents. Plans and snapshots are local and ignored.

The user reviews `commit-plans/<name>/README.md` and runs `run.sh` for a preview,
then `run.sh --execute` to stage and commit exact snapshots. Agents must not
execute the plan without explicit Git write authorization. Execution requires
the expected HEAD, an empty index, unchanged planned files, and idle source
integrations; it preserves working files and leaves unrelated changes alone.
Execution sleeps for a fresh random 2–7 minutes between commits, with no pause
before the first or after the last. Successful commits record progress before
sleeping so an interrupted pause can be resumed. Partial staging can resume only
when every staged entry exactly matches the next planned commit; unrelated or
changed staged contents require inspection. Each batch uses one atomic index
update and waits up to 30 seconds for a busy Git index without deleting locks.
Re-plan after further factory integrations or source edits.
