# Decompilation worker harness

`decompctl` is the workflow layer around the existing compiler and DOL
verification tools. The normal interface is one factory command; the lower
level subcommands are for inspection and recovery.

## Local dashboard

The **Factory pulse** below the live runner view summarizes all machines over
rolling 1-, 6-, or 24-hour windows. Green bars show canonical integrations per
wall-clock minute; idle time, provider pauses, and verification waits remain in
the denominator. Red and amber strips show infrastructure failures and other
unfinished worker attempts as shares of completed attempts, including retries.
Review decisions are separate from these worker outcome percentages. Pending
verification counts and median target size versus the previous window provide
context for a rate change; larger functions alone do not establish difficulty.

The compact `/api/health` request refreshes independently of the inventory poll,
with a VM-local 30-second cache and incremental receipt index. Initial integrated
inventory rows without attempts are excluded from integration timing. Legacy
attempts use receipt-save times, explicitly disclosed in the view; new worker
results record their completion timestamp. No-agent setup failures without a
result receipt are not completed attempts. Requeueing does not erase prior
worker failure receipts.

Factory pulse also displays the signed-in VM account's **weekly Codex allowance
remaining**, reset time, and the shorter window when reported by Codex. The
`/api/usage` endpoint reuses the existing App Server quota reader without starting
an agent turn, with an independent 60-second display cache. This account-wide
display does not enable or change any batch's optional budget floor. Failed
refreshes retain and label the last successful reading; expired readings are
hidden until refreshed rather than assuming that the allowance reset to 100%.

```sh
task decomp-dashboard
# Or, without Task:
python3 harness/dashboard.py --port 8765
```

Open **http://127.0.0.1:8765**. The server uses Python's standard library and
plain browser JavaScript; no package installation or frontend build is needed.
Use `PORT=8766` or `--port 8766` to choose another port.

The dashboard includes:

- A **Build VM** panel with live Lima status, background start/stop controls,
  activity output, and a selectable SSH command with a Copy button. It uses the
  same `tools/vm.py` helper as the VM tasks. Stopping preserves the VM disk.
  The default name is `vjoe-factory`; set `VJOE_VM` when starting the dashboard
  to manage another project VM. VM controls are available on the host running
  Lima; the panel reports unavailable when Lima is missing.
- A byte-weighted code treemap, inspired by [decomp.dev](https://github.com/encounter/decomp.dev),
  with unit drill-down, function inspection, and source/assembly views.
- Whole-executable source coverage from registered C replacements divided by
  all `.init` and `.text` bytes in the split map. Assembly retained for a matching
  relink contributes no source coverage. Factory inventory and ready counts are
  separate; unclassified C++ work is shown as needing a compiler adapter.
- Bounded factory starts, setup checks, live output, a **Copy log** button for
  the displayed log (latest 60 KB), and persistent run history.
- A compact **Recent batches** view of the last five VM batches, showing their
  outcome, integration and attempt counts, and final DOL check. Select a row
  to open its log. The factory controls also show the latest batch result.
- **Stop after current batch**, which finishes review/integration and final
  verification before exiting. During setup, the stop request takes effect after
  preflight. It does not interrupt a compiler or discard a worker's current work.
- Searchable function status, saved attempts, next experiments, and shared
  blocker resolution with evidence. Queue edits are disabled while a coordinator
  runs. Requeue only blocked tasks; open shared dependencies must be resolved first.
- A source-progress chart built from real observations while the dashboard is
  open. It starts with a single baseline rather than inventing historical data.

The dashboard stays on the host and reads the guest queue over SSH. **Sync
inventory** is explicit. Run metadata/logs and progress observations live under
`/work/build/GVJE08/harness/dashboard/` on the VM disk. Started coordinators
continue if the browser, SSH session, or web server is closed; reopen the
dashboard to see their status and request a stop. Batches can also be submitted
while an external coordinator or another dashboard batch is running. **Queue
batch** saves their options; **Queued batches** shows submission order and lets
you open their logs or cancel them. Each detached runner waits for its turn and
acquires the coordinator lock before preflight or agents start. This lock is
inherited by the factory child, avoiding a race with external launches. Waiting
does not consume the attempt budget or agent time limit. Weekly usage is checked
when the batch starts and during work. Queued batches survive closing the browser
or restarting the dashboard; a VM reboot interrupts them instead of silently
restarting agents.

Stopping the VM is disabled while a batch is queued or a run/setup check is
active. Cancel queued batches first. When the VM is offline, batch controls
are disabled and coverage remains visible without treating the host queue as
the current factory queue.
The server binds only to loopback and checks the request origin and a session
token for changes. It serves only its own assets and specific factory views.

The UI uses the existing factory's preflight, reviewer, byte checker, and DOL
verification. Starting the dashboard does not start agents. Start the VM with
`task vm-up` (or the VM panel), install Codex in the guest, and authenticate
there using your ChatGPT account. **Check VM setup** checks that guest login,
disposable worktrees, pinned compilers, and the native DOL baseline. No Docker
daemon or login is required. Workers use
`--dangerously-bypass-approvals-and-sandbox` inside this dedicated VM; reviewers
retain their read-only sandbox. The guest's `~/.local/bin` is included in PATH.
The initial controls use two workers, eight attempts total, three automatic
attempts per function, and fifteen minutes per agent.

`task vm-migrate` imports a previous host queue, attempt artifacts, and run
history once; the dashboard also imports them before the first guest run.
Existing guest queues are never overwritten, and the host history is preserved.
Imported runs are labeled **Host history**; new runs are labeled **VM**.

### Import existing SDK C from MKDD

Dedicated unblock sessions can run concurrently on different reserved functions.
Open another module (or another blocked function) to start a separate session.
Duplicate targets are rejected atomically. Sessions retain private ledgers,
checkouts and reviews; integrations/full builds are serialized. Grouped attempts
capture one cached baseline per pass and copy only the target unit's assembly.
They currently run in Lima, independently of ordinary LAN matching slots.

Select **runtime/msl** on the map and choose **Scan runtime matches** for the
runtime donor path. It snapshots PowerPC_EABI_Support from MKDD and Wind Waker,
reads their runtime flags and per-library/object overrides without executing
configure.py, and tests installed CodeWarrior compiler hypotheses. It uses no AI
agents and records real compilation failures alongside exact/relocation matches.
Runtime units need an evidenced compiler profile before imports are enabled;
discovery does not silently assign ProDG or the Dolphin SDK profile. Startup
`.init` assembly and donor handwritten assembly/C++ are outside this C path.

The code map's **Scan all SDK modules** action performs mechanical discovery
across every `dolphin/` split, including unclassified modules such as `si_dvd`.
It uses cached MKDD and Wind Waker compilations with installed GC/1.2.5n and
GC/1.3.2 compilers, donor release flags, and bounded `-O3,p`/`-O4,p` alternatives.
It creates no worktree and starts no AI agents. Run-log results summarize unique
unintegrated functions and bytes by module and compiler recipe; alternatives
are retained without counting the same target repeatedly. Exact donor bytes,
unverified relocation candidates and ambiguous identities are distinct.

Discovery does not assign a compiler or register source. Unclassified modules
remain scan-only until compiler evidence is reviewed; the existing per-module
import workflow retains its profile, review, byte-check and full-DOL gates.

Open a finished SDK scan in **Run log → SDK scan and import results → Import
verified matches** to reuse its results. This path performs no new scan and
starts no adaptation agent. It recovers matching preserved source from prior
sessions first; otherwise it preprocesses exact donor C with its pinned compiler
and original headers. Fresh function checks isolate failures, followed by a
combined-unit check, one independent review and grouped private/canonical DOL
verification. Sources, baseline hashes, per-function diagnostics and deferred
cases survive failed or stopped runs. Compiler assignments remain fixed; SDK
modules without an assigned profile stay deferred. Imports wait for active
function work before symbol renames regenerate shared assembly.

Private verification can seed its compiler cache from the canonical build when
source, flags and executable hashes are identical and only the checkout location
changed. Directives, path/time macros and debug flags disable this reuse. Objects
are copied and hash-checked; relocation, exact bytes and full-DOL checks still run.
Agent prompts are supplied through a complete temporary input file, so a slow
CLI startup cannot leave a large prompt half-written after a polling timeout.
Cancellation and whole-process-group deadlines continue to apply.

Keep the local donor checkout beside this repository: `vjoe/mkdd`. The dashboard's
**Import MKDD matches** action appears inside supported `dolphin/` modules on
the code map and targets that module only. The dialog shows the host checkout
path and snapshots only its SDK sources, headers and license into ignored
scratch for the VM. It does not need a new Lima mount or change the donor
checkout. A unit must have an assigned CodeWarrior profile to offer imports.
Restart the host dashboard after backend updates; guest metadata intentionally
does not resolve the host checkout relative to `/work`.

- **Scan only** compiles donor translation units and compares them against the
  original DOL without starting an agent. Compiler objects are cached by donor
  contents, compiler/tool hashes and flags. Ambiguous target identities and donor
  handwritten assembly are excluded from import candidates.
- **Scan and import** defaults to eight functions and one shared 20-minute
  adaptation session. Exact donor matches come first, followed by unique
  relocation-only candidates. `donor_importer` uses the local C and headers;
  expensive reconstruction, unknown globals and revision differences are deferred.
  It uses the model/effort in `.codex/agents/donor_importer.toml`.
- One independent `reviewer` reviews the proposed group. Every new replacement
  and the affected units are recompiled; the merged private and canonical full
  DOL must match before functions become integrated. Shape matches never bypass
  relocation checks. Verified SDK identities replace generic address-based names
  in the master symbol map, C references, snippets, manifest and task records.
  Old-name aliases and attempt history are preserved. Colliding or ambiguous
  names are deferred with a reason in the import receipt. Compiler profiles stay
  fixed. Renames wait for active function work and pass the same transaction checks.

One donor session may run alongside a batch, dedicated work or region research.
For an older completed import that retained generic symbols, run in the VM:
`python3 -m harness.donor_session --root /work --run-id RUN_ID --rename-import`.
This reuses its reviewed identities, privately recompiles the renames, then
updates canonical source and task keys with rollback protection. It starts no
agents and leaves the original import receipt intact. An already named import
does nothing; active function work must finish first.

Integration waits for the coordinator and refuses targets currently claimed,
submitted or already integrated. Changes to other functions merge from the saved
baseline; conflicting edits leave the proposal preserved. A journal guards source
and manifest updates against interruption. **Stop after phase** preserves evidence
and stops before the next phase/integration; an integration already writing source
finishes verification or rolls back.

Run log contains the scan, candidate list, deferred work and review. Successful
imports write compact provenance receipts to `research/sdk/imports/`; snapshots,
compiled objects, scratch attempts and agent logs stay ignored under scratch/build.
Donor functions outside assigned SDK compiler units still need classification.
No source is promoted from a cached historical research report alone.

### Dashboard validation

```sh
python3 -m unittest harness.test_dashboard -v
node harness/web/test-layout.mjs
```

HTTP tests bind a temporary loopback port and use disposable fixtures. They do
not start agents or change the project's real queue.

## Command-line factory

```sh
task decomp-factory UNIT=redhot/mvpl_sub WORKERS=2
```

With no `UNIT`, the factory drains every dispatchable supported C task:

```sh
task decomp-factory WORKERS=2
```

These tasks execute over SSH in the VM, including `decomp-run`,
`decomp-run-many`, `decomp-review`, `decomp-inventory`, `decomp-status`, and
`decomp-recover`. `task decomp-preflight` checks guest readiness. Use
`VM=another-name` to select a different VM; set `VJOE_VM` for the dashboard.
Run `task vm-migrate` first when carrying over a legacy host queue on the CLI.

The queue database, isolated worktrees, worker event logs, result JSON, and
patch artifacts are generated under `/work/build/GVJE08/harness/` on the guest
disk. Source-only integration updates the shared checkout. Run direct
`python3 harness/decompctl.py ...` commands inside `/work` in the VM; direct
host factory execution is refused.

Workers are expected to run in disposable worktrees and return a structured
result. Integration is intentionally single-writer: only `integrate` updates
the canonical source and function manifest. Factory/preflight commands and
manual integration share a repository lock that is released on process exit.
The factory invokes `python3 tools/build.py build` for the native full DOL
diff automatically after successful integrations.

That one command runs this pipeline until the lane is exhausted:

1. Inventory discovers every `asm/generated/**/*.s` function and records
   compiler metadata in SQLite.
2. Worker processes claim ready tasks atomically, create isolated
   worktrees, and invoke `codex exec` with `task-result.json` as their output
   contract.
3. Successful exact byte matches become `submitted` with source-only patches.
   Every attempt preserves scratch source, headers, notes, compiler experiments,
   usage when reported, and its classified outcome. Successful submissions keep
   their worktree until review finishes.
4. Read-only reviewer processes inspect each worker's saved source snapshot
   while matching workers continue. Approved patches are integrated one at a
   time, with a fresh canonical byte check. Partial codegen attempts and timeouts with a saved
   candidate and next experiment are resumed within `--max-attempts` (default 3).
   Rejected submissions also use that lifetime automatic retry ceiling.
5. The coordinator runs the fast replacement check and, by default, the full
   native DOL diff after the factory run.

Temporary provider rate limits, model-capacity errors, server failures and
recognized transport failures pause all batch agent launches together. Cooldowns
are 5, 10, 20, then 30 minutes, plus up to 30 seconds of jitter; retries continue
at the cap until recovery, a stop request or the weekly usage floor. Explicit
quota exhaustion still stops the batch. Recovery uses the same function attempt,
workspace and saved evidence, with launches spaced 30 seconds apart. Failed
connections before any agent item activity do not consume its work allowance;
invocations that emitted work still count against it. Authentication and unknown
infrastructure failures remain hard stops. This applies to newly launched batches.

Known candidate integration failures, such as conflicting declarations or a
byte mismatch, block only that function after its source and manifest backups
are restored and compared byte-for-byte. Its patch and diagnostic remain saved;
the batch continues and still requires final full DOL verification. Unknown
integration errors, infrastructure errors and failed rollbacks halt the batch.
Exhausted review attempts also quarantine the function rather than stopping
unrelated work. Summary fields `integration_rejections` and `review_exhaustions`
record these outcomes separately from fatal `integration_failures`.

Different functions
in the same source unit can run concurrently. Claims remain atomic per function;
worktree snapshots and canonical integration share a source lock. Source patches
retain their exact baseline blobs for three-way merging.

`--workers` controls matching slots. Reviews have a separate pool of
`max(1, workers // 2)` slots, so two matching workers can run alongside one
reviewer. New matching work pauses when the pending submission count reaches
twice the matching slot count (at least two). In-flight workers reserve attempts
against `--max-tasks`; an unclaimed slot does not consume the budget. Manual stop
drains assigned work and reviews; the weekly quota floor stops new matching and
reviews while preserving submissions for the next batch. The dashboard shows
live matching, review, integration, and integrated counts.

Canonical replacement compiles use an object cache keyed by extracted C,
compiler flags, source path, wibo, and the contents of the selected compiler
toolchain. Per-key locks, atomic publication, and object hashes protect reuse.
Relocations and exact byte checks still run against current inputs. The full
relink prints how many objects were reused or compiled. Ninja's split rule uses
`restat`, and the split input digest includes DTK, so an unchanged split does
not trigger another full relink.
Each worker and reviewer has a 15-minute wall-clock limit by default; use
`TIMEOUT=SECONDS` or `--agent-timeout-seconds` to change it. A timeout blocks
the attempt, saves its candidate, and stops the agent process group before
cleanup. The factory can then resume useful partial work. It prioritizes fewer
previous attempts, so unfinished functions do not starve new work.

## Experiments and resumption

The single-function `try` command now snapshots C, header, and notes before
compiling. Each experiment has `result.json`, `expected.bin`, and (after a
successful compilation and relocation) `actual.bin` under:

```text
scratch/<unit>/<function>/experiments/<id>/
```

The JSON records compiler version/flags, hashes of source and checker inputs,
sizes, differing-byte count, and the first 64 differing bytes. Both byte arrays
are retained for complete inspection. A compiler/tool error or interrupted
experiment also retains its input. The expected operand is linked assembly
instruction bytes, so unresolved split-object relocation fields are never used
as the oracle.

Before workspace cleanup, the coordinator copies those experiments and current
scratch files into `attempt-N.checkpoint/` beside the result and event log.
On resumption it restores the candidate with the smallest measured byte distance
for the current target, compiler version, and checker inputs. If no measurement
is compatible, it restores the most recent available scratch candidate and
requires a fresh check. Current notes, earlier results, and reviewer feedback
are included in `<function>.resume.json`. The worker must not run `init --force`
over restored files.

The score guides search only. Submission still requires an exact match;
integration independently recompiles the source, followed by the full DOL diff.
Neither a saved score nor an agent's description of relocation-only differences
can bypass those checks.

Automatic resumption requires a candidate, a next experiment, and no open
dependency. It stops after `--max-stagnant-attempts` consecutive attempts without
a better measured candidate (default 2), or at `--max-attempts`. Infrastructure
failures still halt the run. `--max-tasks` bounds total dispatched attempts in
one run, including retries. Resolved dependencies or an explicit `release` can
start a new attempt even when the automatic retry ceiling was reached.

```sh
task decomp-factory WORKERS=2 MAX_TASKS=8 MAX_ATTEMPTS=3 MAX_STAGNANT=2
python3 harness/decompctl.py history redhot/movie fn_800E8A34
python3 harness/decompctl.py audit
```

Each batch can optionally preserve a percentage of the weekly Codex subscription
allowance. In the dashboard, set **Keep weekly remaining above (%)**, or use:

```sh
task decomp-factory UNIT=redhot/mvpl_sub MAX_TASKS=1000 WEEKLY_REMAINING_MIN=60
# Inside the VM:
python3 harness/decompctl.py factory --unit redhot/mvpl_sub --max-tasks 1000 --weekly-remaining-min 60
```

Blank means disabled: no subscription usage requests are made. When enabled,
the coordinator reads `account/rateLimits/read` through the signed-in guest's
Codex App Server before dispatch and every 60 seconds while workers or reviewers
are running. It identifies the weekly window by duration, whether it appears
as primary or secondary. At or below the configured remaining percentage, it
stops launching agents and lets already assigned agents finish. Unreviewed
matches remain submitted for the next batch; approved matches can still be
integrated and checked locally. The latest reading and pause reason appear in
the dashboard and run history. Polling and active agents can overshoot the
threshold. If the weekly reading cannot be obtained, the batch pauses with
**Usage unavailable**. The attempt budget still applies independently.

`audit` and `history` read artifacts without updating the queue. Legacy results
remain readable; their failure classifications are inferred from prose and are
advisory. Older deleted scratch candidates cannot be reconstructed by this
change. Existing blocked tasks remain blocked until explicitly released after
their cause is investigated.

## Shared blockers

Batch summaries report the number of open blockers without dumping unrelated
historical records into the run log. The dashboard shows open blockers by
default; resolved records are under **Resolved history**. Integration failures
identify the function, stage, and compiler diagnostic above the run log.

Workers identify compiler, type, relocation, and tooling blockers with stable
keys and a concrete next experiment. The coordinator records them in SQLite and
links affected functions. An unresolved key prevents dispatch even after a
manual task release. `blockers` lists the shared work by affected-function count.

```sh
python3 harness/decompctl.py blockers
python3 harness/decompctl.py resolve-blocker tooling/relocations \
  --evidence "Describe the verified fix, command, result, and relevant artifact here."
```

During a batch, shared blockers are queued automatically for a dedicated
specialist. Functions depending on them remain parked while unrelated matching
continues. One specialist runs at a time, with two investigation jobs per batch
by default. Each occurrence receives one automatic attempt; unresolved findings
are retained rather than repeatedly consuming subscription usage. The dashboard
shows Queued, Investigating, Reviewing, Verifying, Resolved, Investigation paused,
or Needs your input. **View investigation** opens evidence, the patch, and logs.
**Retry investigation** queues an explicit retry for the next batch.

The specialist works in an isolated checkout with private generated build
outputs. It can change Python tooling, shared headers, and declarations in
affected C units. An independent read-only reviewer examines the patch. The
serial coordinator merges it against current source in another fresh checkout,
restores all affected candidates, runs exact scratch checks, promotes candidates
there to check real source extraction, compiles all registered replacements, and
requires the complete original DOL SHA1. Only the proposed shared fix is applied
to canonical source, followed by canonical replacement checks and another full
DOL comparison. Normal workers still own function promotion. Rejected canonical
changes are restored; compiler pins, splits, original inputs, and harness edits
are outside the automatic fix scope.

All agents use the guest's existing ChatGPT Codex authentication. Specialist and
review admission obey the same optional weekly floor. Assigned agents save their
work; a proposal paused before review resumes on the next batch. Local verification
can finish without further model usage. Specialist sessions are separate from
the function attempt budget and have their own visible limits under **Run limits**:

```sh
python3 harness/decompctl.py factory --max-tasks 32 --max-blocker-investigations 2 --blocker-timeout-seconds 1800
python3 harness/decompctl.py investigate-blocker types/redhot/movie/example
task decomp-factory MAX_TASKS=32 MAX_BLOCKERS=2 BLOCKER_TIMEOUT=1800
```

Set `--max-blocker-investigations 0` to disable specialist admission. The timeout
bounds each specialist/reviewer process and the complete verification stage.
Investigations and their immutable evidence directories live under
`build/GVJE08/harness/blockers/<id>/`; an interrupted agent does not restart
blindly. Pending review and verification survive batch changes. A blocker
reopened after verified resolution starts a new occurrence.

Manual resolution remains available for an independently verified fix. It
records the finding and releases functions only when all dependencies are
resolved. Worker prose alone never counts as automatic resolution.

### Role and model configuration

`.codex/agents/*.toml` is the shared definition for native Codex subagents and
factory sessions. The initial choices, available in the guest model catalog, are:

| Role | Model | Reasoning |
| --- | --- | --- |
| `decomp_worker` | `gpt-6.2-astra` | high |
| `reviewer` | `gpt-6-luna` | high |
| `blocker_specialist` | `gpt-6.1-sol` | xhigh |
| `blocker_reviewer` | `gpt-6.1-sol` | high |
| `region_researcher` | `gpt-6.1-sol` | xhigh |

These are starting choices, not measured throughput winners. Edit `model` and
`model_reasoning_effort` in a role file. Explicit CLI `--model` overrides role
model selection for that run. The harness applies role instructions and settings
to `codex exec` directly and disables nested spawning to enforce its slot limits.
Interactive Codex can spawn the same custom roles from `.codex/agents/` with a
two-child concurrency cap in `.codex/config.toml`. For example:

```text
Use region_researcher to identify unknown/game_systems_3 with the project skill.
```

Region research remains standalone; it is not automatically scheduled by the
function factory and does not apply splits without an explicit request.

See the [official custom-agent documentation](https://learn.chatgpt.com/docs/agent-configuration/subagents#custom-agents)
for interactive Codex role configuration.

## Validation

```sh
python3 -m unittest harness.test_experiments -v
python3 -m unittest harness.test_decompctl -v
```

The experiment tests exercise timeout and crash recovery, restoration of a
better candidate after a regression, stale evidence, dependency resolution,
bounded factory retries, and the linked-byte comparison. They use temporary
fixtures and do not launch Codex or Docker. The existing worktree test uses Git.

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

### Retrying a failed review

A worker match and a completed review are separate stages. A reviewer process
failure preserves the patch and does not require rematching the function. The
pipeline retries a failed reviewer once; review sessions have a separate counter
from function attempts. If review still cannot complete, the matched patch stays
blocked for an explicit retry, with its actual process diagnostic and logs.

The function dialog shows saved matched C (or the saved patch) even when an old
imported attempt has no scratch checkpoint. **Retry review** queues the preserved
match for the next batch, including while another batch is running. This request
does not change the active coordinator's task ownership. The next batch restores
it to review without spending a function attempt. The reviewer sees a fresh
isolated checkout with the patch applied and a new promoted-source byte receipt.
Legacy patches can be reconstructed only when they replace exactly the assigned
assembly block; unrelated/multiple-hunk edits are not silently reconstructed.
Integration still requires approval, a fresh canonical byte check, and the final
full DOL comparison. Prior patches and failed reviewer receipts remain archived.

`decompctl.py release UNIT FUNCTION` also preserves a matched patch by queueing
review retry. Ordinary incomplete functions still return to the matching queue.

`run-many` automatically selects ProDG or CodeWarrior from each task's unit profile.
`--compiler prodg` or `--compiler mwcc` can restrict CLI worker dispatch;
the default is `auto`. `redhot/snd_seq2` uses the unit-specific ProDG C++ profile.

The task ledger is deliberately coordinator-owned. Workers return patches and
evidence; they do not edit the canonical checkout, `TODO.md`, or the manifest.
This makes parallel attempts safe to review and serialize at integration time.

On Apple Silicon, the factory uses the x86 Lima VM. Workers compile and
byte-check locally; the VM is the only factory execution backend.

For a bounded smoke run, use `--max-tasks`:

```sh
task decomp-factory UNIT=redhot/mvpl_sub WORKERS=2 MAX_TASKS=4
```

Use a small worker count while the VM CPU and memory are shared. A blocked or
stale claim can be returned to the queue with `release` inside the VM.

## Factory throughput and timing

Factory inventory is synchronized at admission and after a region handoff.
Matching slots claim from that inventory; canonical integration updates the
claimed row directly. Explicit inventory/status commands still refresh discovery.
Unit-filtered discovery reads only that unit, and unchanged database rows retain
their timestamps. Compiler configuration is cached until its file identity changes.

A batch captures staged, unstaged and untracked project inputs once into a
VM-local baseline. Generated region `artifacts/` are omitted. Isolated Git
worktrees use independent local copies of that baseline, with canonical source
and manifest overlays refreshed after integrations and at task admission.
Shared blocker fixes and region promotions invalidate the baseline. Scratch
checkpoints, source baseline blobs and three-way merges retain their existing
recovery behavior. The live shared journal is still read from the primary tree.
Worktree metadata has a separate lock; completed reviews enqueue cleanup and
release the reviewer slot immediately.

First attempts at recognized ProDG leaf functions can use bounded C templates
(empty callbacks, immediate integer returns and simple integer field getters).
They share batch preparation and run the ordinary scratch compiler/relocation
comparison. A failed template preserves its candidate and falls through to the
matching agent. Restored candidates and retry attempts use ordinary matching.
Every successful template receives independent ABI/scope review, canonical unit
byte checks and the final full DOL gate. `--no-templates` disables this path.

Canonical integration validates the changed unit and byte-checks the new function.
When shared declarations change, it also checks all registered replacements in
that unit, including neighbors affected by those declarations. It
avoids redundant configure/global validation subprocesses. Final builds still
configure and validate the complete manifest and compare the full DOL.

Reviewed region sessions publish a `region-ready.json` request. At the next idle
boundary after 16 completed matching attempts, the coordinator drains agents,
reviews and integrations, verifies the full DOL and checksum, and releases its
lock for region preparation. Queued batches give that promotion priority. The
same factory reacquires the lock, recovers interrupted transactions, refreshes
inventory and resumes within its original attempt/budget limits. Only claims or
submitted work overlapping the original or proposed region owners must finish
before region preparation; unrelated private workers may continue.
Reviewed region preparation queues a blocking coordinator lock request so it
does not repeatedly miss brief integration windows. Set
`--region-boundary-size N` to change the interval or `0` to disable handoffs.

New attempt receipts include `timings_seconds`; pipeline summaries distinguish
agent execution, inventory, checkout, source-lock waits, capture, reviewer setup,
cleanup, integration checks and region waits. Region summaries record each
research/review/verification/wait stage. Analytics session rows expose these
phase clocks. They are cumulative across slots, and lock-held clocks include
nested phases: neither their sum nor historical worker/review totals is run wall
time. Older records retain missing phase measurements rather than estimates.
Changes to coordinator behavior take effect in newly launched processes.

## Public progress dashboard

Build and preview the GitHub Pages site from the repository root.

```sh
python3 harness/build_pages.py
python3 -m http.server 8000 --bind 127.0.0.1 --directory build/pages
```

Open <http://127.0.0.1:8000/>. The export uses the symbol map, compiled and
retained function manifests, and registered source files. Select a function
in the map or table to load its unit's definitions on demand. The public
viewer excludes generated assembly, private candidates and runner logs.
The gold ring tracks named functions here and compiled bytes in the factory. Each sized function counts once.
Names matching `fn_` or `func_` followed by eight hexadecimal digits count as
address placeholders. The naming percentage measures symbol coverage, without
judging whether a descriptive name is historically accurate.

Select **GitHub Actions** under **Settings → Pages → Build and deployment**.
The Progress dashboard workflow publishes the static export on pushes to
`main` or a manual run on that branch. It requires no game files, factory
database, or runner credentials. The batch button is disabled on Pages.

The full-width progress graph uses the last first-parent commit for each
Git author date. Use a full clone to include the entire timeline. Source
bytes are the symbol sizes of registered compiled replacements at each
revision. The other series count compiled functions and named sized symbols.
The progress log links to the sampled revisions. Dates reflect commits and
can group work completed over several days. The factory sidebar reuses the
local batch fields in a disabled fieldset without a submission route.
