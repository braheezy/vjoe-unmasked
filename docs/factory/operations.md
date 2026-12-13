# Factory operations

These instructions apply to factory work, even when there is no pending queue.
All paths in commands are relative to the checkout root. The build is independent
of the queue. See [build verification](../building.md) for ordinary rebuilds.

## Codex Worker Harness

### Optional LAN runners

See [runner/README.md](../../runner/README.md). New dashboard batches use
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
`docs/TODO.md`. Review with `decompctl.py review` and integrate serially, optionally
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
model and reasoning effort. Its budget counts new attempts rather than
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
