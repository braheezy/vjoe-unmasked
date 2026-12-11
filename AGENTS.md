# AGENTS.md

This repository is a GameCube decompilation scaffold for `Viewtiful Joe`
(`GVJE08`). It is separate from the older PS2-focused `unmasked` work.

Read `research.md` before making compiler/toolchain assumptions. Current
evidence suggests this DOL may mix toolchains: runtime/MSL-looking code appears
Metrowerks-related, while at least one `redhot/movie` game function matches
ProDG codegen exactly in decomp.dev.

## Current State

- Expected input ISO: `Viewtiful-Joe.iso`.
- Extracted disc output lives under `out/` and is ignored by git.
- `dtk` splits `out/P-GVJE/sys/main.dol` using:
  - `config/GVJE08/config.yml`
  - `config/GVJE08/splits.txt`
  - `config/GVJE08/symbols.txt`
- The relink baseline uses split asm/data objects and currently passes:
  - `task vm-build`
- The Lima build VM is the local Linux environment: `task vm-up`, then
  `task vm-build` or `task vm-check`. It runs the compiler and linker directly
  under `wibo`, without Docker. Source is shared at `/work`; build output lives
  on the VM disk at `/var/lib/vjoe/build`, mounted over `/work/build`.
- `main.elf` is the linker output; `dtk elf2dol` converts it to `main.dol`.

## Important Commands

VM access and build:

```sh
task vm-up
task vm-build
task vm-check
task vm-ssh
# Inside /work in the VM:
python3 tools/build.py build
ninja -f build/build.ninja diff
```

The native build uses the same relocation fixes and replacement compiler as
`tools/relink.py`. Its generated Ninja graph stays inside `build/`, and
all compilers execute directly on x86 Linux. The graph is generated at
`build/build.ninja`. The host dashboard and `task decomp-*` worker commands dispatch
over SSH. Coordinators, Codex workers, reviewers, queues, artifacts, and worker
worktrees run in the VM. Workers use the guest's Codex login and bypass approvals
and the Codex sandbox inside this dedicated VM; reviewers remain read-only.
Only integrated source and manifest changes are shared back into `/work`.

Factory work runs in this project VM. On the host use `task decomp-*`; inside
`/work` use `python3 harness/decompctl.py ...`. Direct host factory execution
is refused. Use `task vm-build` for full DOL verification.

## Known Relink Patches

`tools/relink.py` patches copied objects before linking:

- `runtime/init.o`: preserves original startup immediates for `_SDA2_BASE_` and
  the second BSS clear end.
- Objects with unsupported small-data relocation type `109`: removes those
  relocation entries and restores original instruction bytes from
  `build/GVJE08/asm`.
- ProDG replacement functions: materializes supported compiled-object
  relocations, including local branches and SDA21 loads, before patching bytes
  into copied split objects.
- Compiler-local `.rodata`, `.sdata`, and `.sdata2` literals: maps relocation-free 4/8-byte constants
  by exact contents to uniquely addressed constants referenced by the original
  function. Scratch checks, promoted-source checks, and relinking use the same
  mapping. Missing or ambiguous addresses remain errors; instruction comparisons
  are never masked. Existing split data objects retain the original constants.
  For direct `lfs`/`lfd` loads, infer literal width from the compiled instruction,
  not the distance to the next pool entry. Accept only zero-filled alignment
  padding; preserve exact content checks for original symbols that include it.
  Original literals can belong to another split object. Resolve referenced
  undefined symbols through unique literal-section owners in the generated split
  inventory, retaining the owner's exact bytes and relocation checks.
  Addressed `.rodata` tables larger than eight bytes can reuse a referenced
  retail object when its entire extent matches, including padding. Both
  functions must form the table address with a relocated `lis`/`addi` pair
  that preserves the base register between the two instructions.

These patches are part of the current matching asm baseline. Do not remove them
unless replacing them with a better systemic fix and proving that the native
full DOL diff still passes.

## Include-Asm Scaffold

### Symbol names

`config/GVJE08/symbols.txt` is the authoritative address-to-name map. Rename
functions only with concrete identity evidence, updating source declarations and
callers, replacement manifest entries, assembly snippets and factory task keys
together. Serialize canonical integration and split regeneration with the coordinator/source
locks; unrelated agents continue against their private workspaces. Block only
overlapping function reservations; require exact replacement checks and a full
DOL comparison. Preserve attempt history when migrating task keys.

`config/GVJE08/symbol_aliases.json` maps historical names to current canonical
names for compiled-candidate relocation resolution. This keeps saved candidates
usable without duplicate definitions in the master map. Keep historical receipts
unchanged and record verified renames separately.

There is an initial include-asm scaffold for `redhot/movie`:

- `src/redhot/movie.c`
- `asm/nonmatchings/redhot/movie/*.s`
- `include/include_asm.h`
- `tools/make_include_asm_unit.py`
- `config/GVJE08/functions.json`

`fn_800E5E2C` is active in the native relink through the manifest. The current
replacement system compiles that function with ProDG, applies local relocations
and supported SDA21 relocations from the compiled object, and patches the
compiled bytes into a copied `redhot/movie.o`. This is a bridge toward a cleaner
function/object replacement system, not the final architecture.

CodeWarrior `asm void` accepts simple inline asm, but it does not accept the
dtk/GAS-style labels and relocations in the generated snippets.

## Working Rules

- Keep generated/build output out of git unless intentionally changing
  checked-in scaffold files.
- Region `artifacts/` tables, cross-references, inventories and disassembly are
  generated local output. Commit their generators, reports, probe C/headers and
  compact compiler/coverage receipts instead. The checked-in
  `asm/nonmatchings/` scaffold is separate: factory discovery depends on it.
- Prefer narrow changes and verify with `task vm-build`.
- Do not assume the whole game uses one compiler. Classify by function/unit.
- Use decomp.dev for quick compiler/codegen probes, then record findings in
  `research.md`.

## Preparing commits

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

## Selected Compiler

Game C matching uses **ProDG 3.9.3 with `-O3`**, selected in
`config/GVJE08/compiler.json`. Scratch compilation, experiment records, workers,
promotion defaults, and canonical relinking read this shared configuration.
Keep it fixed during normal function matching. Investigate concrete compiler
evidence before changing it; a difficult source-shape mismatch alone is not a
reason to switch versions. The choice is supported by the integrated exact
matches, and does not establish the compiler for runtime/SDK code or C++.

Dolphin SDK C imports use the **CodeWarrior `GC/1.2.5n`** `dolphin-sdk` profile,
with `-O4,p` and the complete flags in the same config. Its `units` map assigns
profiles explicitly; scratch checks, promotion, manifest validation, permuter,
workers, and relinking select the profile automatically. The top-level settings
remain the default for established game C. Unassigned Dolphin/runtime units are
unclassified, never implicitly ProDG. Keep each task's assigned settings fixed.
See `research/sdk/mkdd-comparison/imports.md` for the first five imports and donor
provenance. Other functions in those coarse units still require fresh evidence;
the imported subset does not establish a compiler for every function in the unit.

## Shared Decomp Journal

Read [DECOMP_JOURNAL.md](DECOMP_JOURNAL.md) for reusable codegen tricks, ABI
findings, and tooling traps before planning matching, dedicated, blocker, or
region work. The compiler pin and original assembly remain authoritative.
From a VM worktree, `python3 tools/decomp_journal.py show` reads the latest
canonical journal rather than its potentially stale checkout snapshot.

Add only rare, reusable findings with concrete evidence, applicability and
limits. Most sessions should add nothing. Follow the journal's entry format;
keep detailed attempt logs in scratch. Append using
`python3 tools/decomp_journal.py add --entry-json scratch/<unit>/<function>.journal.json`.
The helper writes directly to the primary journal under a lock, so discoveries
survive source-only integration and worktree cleanup. This documentation-only
append is explicitly permitted alongside an assigned function's normal scope;
it does not permit other canonical edits or changing a match/review decision.

## Region Identification

Use the project skill `$identify-decomp-region` at
`.agents/skills/identify-decomp-region/SKILL.md` for a deep standalone session
that determines an evidenced coarse division and useful names for a specified
portion. It writes a durable report and split proposal under `research/regions/`.
This research runs independently of the function-matching factory. Applying
splits when requested includes preserving existing function history and a
passing full native DOL comparison.

## Codex Worker Harness

### Optional LAN runners

See [runner/README.md](runner/README.md). New dashboard batches use
`harness.batch_session`: machine concurrency is configured once, separately
from batch scope/attempt budgets, and read live during work. Lima and each LAN
runner scale independently; offline/paused machines receive no new work and
active attempts finish when a limit is lowered. CLI `--remote-workers -1` uses
online capacity automatically; 0 disables remote work and N retains an explicit
legacy cap when shared machine settings are not enabled. The broker leases coordinator-reserved functions, delivers source
and attempt history, and fences expired results. Remote agent launches and
provider failures use the same batch admission gate as local agents. Returned
matches still require normal canonical byte checks and integration. Do not run
an independent factory queue on a secondary machine.

The opt-in `committer` container may create verified function-export commits with
the user's explicitly configured author/committer identity, **only inside its
independent `/state/jobs/` clone** after approved patches, all replacement bytes,
and the original full DOL checksum pass. This permission does not extend to the
host checkout, shared `/work/.git`, staging unrelated changes, pushes, or changing
Git identity globally. The user previews and executes
`tools/apply-factory-results.sh` locally; agents must not execute it. The existing
commit-plan skill remains the path for mixed tooling/research changes.

`harness/decompctl.py` is the coordinator for parallel function work. Use
`task decomp-factory UNIT=<unit> WORKERS=<n>` from the host, or
`factory --unit <unit> --workers <n>` inside `/work`, for the automated loop.
Workers return source-only patches and exact-match evidence under
`build/GVJE08/harness/`; they do not update the canonical manifest or
`TODO.md`. Review with `decompctl.py review` and integrate serially, optionally
with `--require-review`. Use ProDG 3.9.3 with `-lang=c++ -O3` for `redhot/snd_seq2`. Write ordinary function definitions and extern declarations for address-named symbols. The compiler adapter supplies C linkage.

The factory pipelines matching, read-only review, and serial integration.
Different functions in one source unit may be claimed concurrently. Batch baseline capture and canonical integration share a source lock; workers
copy the VM-local baseline into isolated worktrees. Git worktree metadata and
review cleanup use a separate lock. Reviews inspect each worker's saved checkout. Preserve the per-function baseline blobs used for
three-way merges. `--workers` counts matching slots; a separate reviewer pool
uses `max(1, workers // 2)` slots.

Transient provider 429, model-capacity, server and transport failures share a batch-wide cooldown across matching,
review and blocker agents: 5, 10, 20, then 30 minutes, plus up to 30 seconds of
jitter. Concurrent failures share one cooldown; recovery launches are spaced
30 seconds apart for ten minutes. Retry the same workspace and function attempt,
preserving source, scratch and event logs; waiting does not spend agent runtime.
Recovery keeps retrying at the capped interval; explicit subscription/quota
exhaustion still stops the batch with its diagnostic. Failed connections before
any agent item activity do not consume the function work allowance. Invocations
that did work retain their elapsed-time charge. Stop and weekly-budget limits
cancel waiting retries. Already-running agents may finish; compilation/integration can continue.
The dashboard pipeline shows the cooldown and automatic retry time. This gate
belongs to each batch; independently launched dedicated/research sessions do not
share it. Existing processes must finish or restart to load harness changes.

Known candidate integration failures (including conflicting declarations) block
that function and preserve its artifact after source and manifest bytes are
restored and compared to their backups. Other functions continue; final full
DOL verification remains required. Infrastructure, unknown integration failures
and rollback errors still halt admission. Exhausted review attempts quarantine
that function without terminating the batch. Batch summaries retain these
rejections separately from fatal integration failures.

Automatic dashboard batches (`shared_workers`) admit concurrent matching through
`harness.batch_session`, with private ledgers, canonical function reservations and
process-fenced shared machine slots. They do not wait for an older batch's
coordinator lock to match on available machines. Scope, attempt budget and weekly
floor remain per batch; reservations prevent duplicate functions or machine slots.
Reviews remain independent. Only canonical source integration/full DOL verification
acquire coordinator/source locks, with exact rollback on failure. Legacy CLI or
explicit fixed-worker dashboard batches retain ordered full-coordinator admission.
Count waiting/running sessions as active for VM shutdown; machine-capacity waits
do not consume attempts. Recover interrupted concurrent ledgers before releasing
their canonical reservations.

Workers must read their task's `scratch/<unit>/<function>.resume.json` when
present and recheck restored candidates before editing or promoting. Do not
overwrite restored scratch with `init --force`. The single-function `try`
command snapshots compiler experiments automatically; keep scratch notes
current between experiments. Return a failure category, concrete next
experiment, and stable dependency keys for shared blockers. The coordinator
archives scratch and experiment records before removing worktrees and bounds
automatic retries by attempts and measured progress. Research/tooling blockers
require a verified finding recorded through `resolve-blocker` before affected
functions are dispatched again.

## Focused Agent Roles

For stubborn game C candidates, use `$decomp-permuter` at
`.agents/skills/decomp-permuter/SKILL.md`. Its VM helper prepares a local upstream
permuter session, runs bounded structured/random source searches, and exposes
scores, diffs, and exact-byte receipts. Invoke it within an assigned function
session when useful; it is not a separate factory lane. Preserve useful findings
in scratch notes and keep the ordinary review/integration checks.

Project roles live in `.codex/agents/*.toml`. These files define both native
Codex subagents and the factory's top-level agent sessions; edit the model and
reasoning effort there. Matching uses `decomp_worker`; function review uses
`reviewer`; shared investigations use `blocker_specialist` and an independent
`blocker_reviewer`. `region_researcher` invokes the identification skill in a
standalone research session, outside the function factory.

The harness owns concurrency, persistence, source locks, and budget admission.
Factory agent sessions disable nested delegation so extra children cannot bypass
slot limits. Interactive Codex sessions can delegate to the project roles when
the user asks. Do not spawn extra agents merely because role files exist.

Shared blockers automatically receive one investigation per unresolved occurrence.
One specialist runs alongside matching/review, with at most two specialist jobs
per batch by default. Unsuccessful investigations preserve findings and wait for
an explicit retry; budget pauses preserve pending review/verification. Only the
serial coordinator applies independently reviewed fixes after exact scratch,
promoted-source, and private/canonical full DOL checks. Source/header/tooling
fixes are permitted within the supplied scope; compiler pins, split layouts,
original inputs, and the harness are outside automatic specialist edit scope.
Changes to those decisions require a concrete finding for the user.

A reviewed shared type correction can be resolved when affected candidates
compile and relocate successfully even if ordinary codegen differences remain.
Those candidates stay unpromoted; exact matching is still required for every C
replacement. Preserve fresh comparison receipts and verify all registered
replacements plus private/canonical full DOL checks. Private specialist builds
copy installed tools rather than exposing shared executables to Ninja downloads.

## Dedicated attempts

The dashboard marks unfinished functions red ("Needs deeper work") after a
normal factory attempt followed by at least three dedicated matching attempts.
Dedicated group passes count per function; infrastructure failures do not count.
Saved exact matches awaiting review and integrated replacements are excluded.
This is a history-derived display flag: requeueing preserves it without changing
factory eligibility. Worker receipts record `attempt_kind`; older history is
classified using shared-session receipts and coordinator dispatch logs.

The function detail also accepts user-supplied C and optional header context.
`harness/submission.py` reserves an unfinished ProDG task and uses a private
ledger/worktree without a matching agent. It preserves the input as a new attempt,
requires fresh scratch and promoted-source/unit checks, uses the existing
read-only reviewer, then waits for the coordinator before normal integration
and the original full-DOL checksum check. Compile/review failures preserve the
candidate and diagnostics; the canonical function is complete only after final
verification. Source submissions reserve only their own function and can run
alongside dedicated work and submissions for other functions. An initial check
uses a small local workspace and reports byte distance before Git checkout
creation, review, source-unit checks, and serial full-game integration.

The dashboard function detail can launch a dedicated run on one blocked ProDG
function while a batch is active. `.codex/agents/decomp_focus.toml` selects its
stronger model and reasoning effort. Its budget counts new attempts rather than
the function’s lifetime attempts. `harness/focused.py` reserves the canonical task,
uses a private ledger for its workers and reviewers, and restores ordinary attempt
history/checkpoints. Source snapshots share an interprocess lock with new batches.
Integration waits for the batch coordinator, requires review and exact bytes, and
verifies the full DOL. Stop finishes the current attempt and preserves its work.

The per-file code map also offers a grouped unblock session for all currently
blocked ProDG functions in that unit. Defaults are **two shared passes of 30
minutes each**, across the entire group, rather than that budget per function.
One `decomp_focus` agent receives every target's history and separate checkouts;
`harness/prompts/decomp-focus.md` records coarse-pass triage lessons. Cheap fresh
rechecks precede hard codegen experiments. Individual source patches, checkpoints,
and independent reviews remain separate. Existing unit replacements are checked
when declarations change. Incremental result receipts preserve completed work on
timeout; review/provider failures preserve matches for review rather than spending
another matching attempt. The dashboard reports matched, integrated, and remaining
blocked counts. Independent dedicated sessions may run concurrently, including
separate functions in the same unit. Canonical task reservations reject overlap;
each session retains its private ledger and independent review. Canonical
integration and full builds share the coordinator/source locks. These sessions
currently execute in the Lima VM; LAN matching capacity does not automatically
offload dedicated sessions. Group passes use one cached source baseline and
unit-scoped assembly copies, with storage admission before setup.

## Dashboard donor imports

Classified Dolphin SDK C uses the ordinary factory, with the unit's pinned MWCC
profile and normal matching/review/merge/full-DOL gates. Donor reuse is an optional
head start, not an admission requirement. `python3 -m harness.sdk_factory --apply
--scan-run <completed-discovery-id>` scaffolds missing functions in already assigned
SDK units without replacing existing C, moving splits or renaming symbols. It
keeps paired-single, privileged/register/cache operations out until an adapter
exists. `research/sdk/factory/admission.json` records exclusions and compact donor
hints; verified upstream reference C and licenses under `references/` travel with
normal worker snapshots, including LAN runners. Workers must not rescan libraries
or require donor equality before ordinary reconstruction. Failed SDK attempts use
the same preserved candidates and shared blocker flow as game C. New compiler
assignments still require separate evidence. Factory preparation changes admission,
not source coverage: only verified C replacements count as decompiled.

Runtime modules also expose **Scan runtime matches**. Runtime scans snapshot
the donors' PowerPC_EABI_Support C sources, headers and configure.py, then read
literal runtime/library/object flags through AST parsing without executing donor
configuration. Installed GC/1.2.5n, GC/1.3, GC/1.3.2 and GC/2.6 are discovery
hypotheses, with donor release and optimization variants. Actual per-source flags,
tool hashes, failures and exact/relocation candidates remain in scan receipts.
Runtime and SDK scans may run independently. Runtime compiler assignments remain
unclassified until evidence is assessed; no discovery result automatically
changes compiler.json or promotes C. C++ and handwritten assembly are excluded
from C imports. After a runtime unit receives an evidenced MWCC profile, the
same donor import/review/full-DOL gates apply. Existing game and SDK pins stay fixed.

Finished SDK scans expose **Import verified matches**, implemented by
`harness/donor_fast.py`. This reuses immutable donor snapshots and saved scan
evidence without rescanning or invoking an adaptation agent. Preserved adapted
C takes priority; simple exact donor C can be preprocessed with its actual
headers, keeping only required context and preserving type semantics. Fresh
per-function checks isolate failures, then combined-unit checks and one
independent review precede grouped private/canonical full-DOL verification.
Save source, baselines and failed experiments; never promote scan equality
alone. Unassigned compiler units remain deferred. Normal source/coordinator
locks, naming evidence, alias/history migration and rollback rules still apply.

`harness/donor_session.py` supports a separate MKDD + Wind Waker source-reuse workflow. The
code map offers imports only within supported `dolphin/` modules, scoped to the
selected module. The host resolves and snapshots `../mkdd` and `../tww` SDK C/headers/license
(and uses the pinned `scratch/tww-sdk-comparison/upstream` archive when `../tww` is absent or lacks SDK libraries);
guest metadata must not resolve host checkout paths from `/work`. VM compiler scans use cached
objects keyed by source, donor-specific release flags, and tool hashes. Results are
deduplicated per target across both projects; exact candidates take priority and
the other source is retained as an explicit alternative. Each import must name
its selected donor, snapshot, source hash and upstream symbol. Known GX wrappers
around handwritten paired-single assembly are excluded from C imports. Only unique C candidates in assigned
SDK compiler units reach the bounded `donor_importer` role. One agent adapts a
group, then one independent reviewer checks it. Exact promoted/unit checks and
private/canonical full DOL checks precede integration under coordinator/source
locks. No normal matching workers are launched for discovery or incomplete
candidates. Preserve upstream names, source hashes and adaptations in receipts.
After review, the coordinator renames generic address-based symbols to supported
SDK names, updating source references, snippets, manifest and task keys together.
Colliding or ambiguous names are deferred explicitly. Serialize split regeneration with the coordinator/source locks; unrelated
private matching work continues; retain old-name aliases and attempt history.
Renames share import rollback and private/canonical byte and full DOL checks.
Compiler profiles remain unchanged.

Importer scope is the shortlisted source files and new manifest entries in a
private workspace. Tools, headers, symbols, splits, donor snapshot and existing
replacements are outside its edit scope. SDK provenance is evidence to investigate;
relocation-masked equality is never sufficient to integrate. Donor transaction
recovery runs before subsequent coordinators; retain its journal until verified
source/manifest changes and queue synchronization are complete.

## Dashboard region preparation

The Regions view inventories unknown containers and named modules outside the
function factory. `region` dashboard runs invoke `region_researcher` with the
identification skill, with a default 60-minute research budget, separate from
matching batches. The researcher produces a durable report and structured text
split proposal in `research/regions/<unit>_<session>/`. It never edits canonical
source, compiler decisions, or splits itself. Every proposed game C segment needs
representative ProDG 3.9.3 -O3 evidence and a nontrivial exact scratch probe; the
harness recompiles probes and `region_reviewer` independently assesses boundaries,
names, language/compiler assumptions, and factory admission.

After review, `harness/regions.py` waits for the coordinator and dedicated claims,
changes text ownership only, retains data ownership, validates exact function
coverage, and generates INCLUDE_ASM source/snippets for supported new units. It
requires the existing and changed native DOL comparisons and original DOL checksum
before syncing their factory tasks. Existing scaffold, source, task history,
replacement manifests, compiler pin, and symbol identities cannot be overwritten
by this workflow; portions needing migration must receive separate work. Unknown,
C++, runtime/SDK, and unsupported middleware portions retain explicit research
dispositions and stay outside the game C lane. Reports, proposals, logs, proofs,
and private research checkouts survive unsuccessful or stopped sessions.

Promotion journals cover split/source and inventory changes. Every coordinator
recovers interrupted region promotions under the source lock before proceeding;
newer user edits or task attempts prevent automatic rollback. No nested agents
are permitted. One researcher may run alongside a batch and a dedicated attempt.

## Researched SN runtime lanes

The former `runtime/msl` container is split by responsibility. For these lanes,
read `research/runtime/factory/README.md` and the linked region report before
matching. `sn-runtime-c` uses ProDG 3.9.3 -O3 as an explicit starting hypothesis,
not a proven historical library compiler version. Ordinary C candidates need
no donor match to enter the factory. Preserve the actual caller ABI and require
fresh exact scratch/promoted checks, independent review and full-DOL equality.
Systematic compiler mismatches warrant a targeted profile investigation; do not
relax comparisons. Assembly-specific entries are excluded in the admission
receipt. Do not resubmit fixed-r31 monitor entries as ordinary C functions.

## Intentionally retained assembly

`config/GVJE08/retained_assembly.json` records explicit decisions to keep a
function in its original assembly form. Each entry needs a reason, supporting
research/ABI evidence, an acceptance timestamp and SHA-256 of its assembly
listing. This is appropriate for established assembly contracts (patch slots,
register-specific entry points, hardware operations), not merely a failed C
attempt. Do not automatically accept difficult functions or broaden a worker's
scope to change these decisions.

The dashboard function detail offers **Accept as retained assembly** and
**Reopen decision**. Accepted entries use `retained_asm` in the ledger, stay out
of matching/review retry queues and attention counts, and retain all attempt
history. Inventory synchronization preserves the decision. A changed listing
requires renewed review. Reopening restores an unfinished state; assembly-only
runtime policy still prevents dispatch through an ordinary C lane.

Blue-grey map segments and the Retained Assembly count show these separately.
C source coverage remains C-only; handled coverage is C plus accepted assembly.
The Functions in C denominator excludes accepted assembly functions: C targets
= all sized functions minus retained ASM. Reopening a decision restores that
function to the C target; it never creates an additional C match.
Acceptance changes metadata only: it neither modifies original code nor proves
a new C replacement. Shared blockers affecting only accepted assembly disappear
from the active dashboard view, while their historical records remain intact.
