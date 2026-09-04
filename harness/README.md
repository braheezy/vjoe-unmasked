# Decompilation worker harness

`decompctl` is the workflow layer around the existing compiler and DOL
verification tools. The normal interface is one factory command; the lower
level subcommands are for inspection and recovery.

```sh
task decomp-factory UNIT=redhot/mvpl_sub WORKERS=2
```

With no `UNIT`, the factory drains every dispatchable ProDG task:

```sh
task decomp-factory WORKERS=2
```

The queue database, isolated worktrees, worker event logs, result JSON, and
patch artifacts are generated under `build/GVJE08/harness/`, which is already
ignored by the repository.

Workers are expected to run in disposable worktrees and return a structured
result. Integration is intentionally single-writer: only `integrate` updates
the canonical source and function manifest. The factory invokes the final
`ninja -v docker-diff` automatically after successful integrations.

That one command runs this pipeline until the lane is exhausted:

1. Inventory discovers every `asm/nonmatchings/**/*.s` function and records
   compiler metadata in SQLite.
2. Worker processes claim ready tasks atomically, create isolated
   worktrees, and invoke `codex exec` with `task-result.json` as their output
   contract.
3. Successful exact byte matches become `submitted` with source-only patches;
   failed or incomplete workers become `blocked` with their event log and
   evidence preserved.
4. Read-only reviewer processes inspect submissions. Approved patches are
   integrated one at a time; rejected patches are retried up to
   `--max-attempts`.
5. The coordinator runs the fast replacement check and, by default, the full
   Docker DOL diff after the factory run.

An integration failure or Codex infrastructure failure is a hard stop. The
failed task is marked `blocked`, its artifacts remain available for diagnosis,
and the factory does not keep retrying the same submission. Workers also
serialize claims per source unit, since each unit is a monolithic C file.
Each worker and reviewer has a 15-minute wall-clock limit by default; use
`TIMEOUT=SECONDS` or `--agent-timeout-seconds` to change it. A timeout blocks
that task and lets the factory continue with other independent work.

The low-level commands remain useful for recovery:

```sh
python3 harness/decompctl.py status
python3 harness/decompctl.py release UNIT FUNCTION
python3 harness/decompctl.py review UNIT FUNCTION
python3 harness/decompctl.py recover --owner HOST-PID-N
python3 harness/decompctl.py quarantine UNIT FUNCTION \
  --reason "known integration failure"
```

Each worker still produces a successful exact byte match as a prerequisite;
the factory does not promote semantic guesses. Failed or incomplete workers
become `blocked` with their event log and evidence preserved.

`run-many` currently dispatches only the ProDG C lane. `redhot/snd_seq2` is
classified as `unclassified` because the project research identifies it as C++;
it remains visible in the queue but is not claimed by the default worker.

The task ledger is deliberately coordinator-owned. Workers return patches and
evidence; they do not edit the canonical checkout, `TODO.md`, or the manifest.
This makes parallel attempts safe to review and serialize at integration time.

The current ProDG path on Apple Silicon still requires the x86 Docker profile.
The harness automatically uses the `vjoe-gc` Colima socket when it is present;
an explicitly set `DOCKER_HOST` still takes precedence.

For a bounded smoke run, use `--max-tasks`:

```sh
python3 harness/decompctl.py factory --unit redhot/mvpl_sub \
  --workers 2 --max-tasks 4
```

Use a small worker count while the compiler container and Docker emulation are
shared. A blocked or stale claim can be returned to the queue with `release`.
