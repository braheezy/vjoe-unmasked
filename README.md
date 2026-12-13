# vjoe-unmasked

A byte-matching decomp for Viewtiful Joe on Gamecube.

The project verifies the expected disc/DOL, splits `main.dol` into coarse
assembly objects with `dtk`, and runs a function-matching factory in the local
build VM. Region identification is a separate research skill; functions can be
matched before their original source-file identities are recovered.

Optional [LAN runners](runner/README.md) add Docker/Compose matching workers on
other machines while the existing Lima coordinator continues managing the queue.
The setup also provides opt-in verified commit exports with a user-run import script.

## Layout

- `config/GVJE08/config.yml`: target metadata for the extracted DOL.
- `config/GVJE08/splits.txt`: coarse object split map consumed by `dtk`.
- `config/GVJE08/symbols.txt`: generated/seeded symbol table consumed by `dtk`.
- `config/GVJE08/build.sha1`: expected `main.dol` SHA-1.
- `config/GVJE08/checksum.sha`: expected ISO SHA-1/SHA-256.
- `out/`: local WIT extraction output, ignored by git.
- `build/GVJE08/asm/`: generated assembly objects from `ninja split`.
- `build/tools/compilers/`: pinned compiler pack, ignored by git.
- `tools/relink.py`: native Linux compiler, relocation patching, and linker driver.
- `config/GVJE08/functions.json`: manifest of C function replacements.
- `config/GVJE08/compiler.json`: selected game C compiler and flags.
- `.agents/skills/identify-decomp-region/`: standalone region research skill.
- `src/` and `asm/nonmatchings/`: early function-level decomp scaffold.
- `tools/add_function_replacement.py`: helper for registering one lifted C
  function in the replacement manifest.
- `tools/decomp_function.py`: scratch-first helper for iterating on one C
  function before promoting it into `src/`.
- `harness/`: coordinator CLI, worker/reviewer prompts, schemas, and queue
  workflow for parallel Codex-assisted decompilation.

Generated `INCLUDE_ASM` shells currently exist for the source-backed Red Hot
units `redhot/main_or_core`, `redhot/main_sub`, `redhot/movie`,
`redhot/mvpl_sub`, and `redhot/snd_seq2`.

## Compiler and region research

Game C matching is pinned to **ProDG 3.9.3 with `-O3`**. The shared compiler
configuration supplies the defaults and flags for scratch compilation, workers,
experiment records, promotion, and canonical integration. Explicit version
overrides remain available for targeted research. Runtime/SDK and C++ compiler
settings remain separate research questions.

From a Codex session opened in this project, invoke the standalone skill with a
portion to investigate:

```text
Use $identify-decomp-region on unknown/pre_main_00_0. Investigate the whole
portion deeply and determine a coarse split with useful names and evidence.
```

The skill writes a report and split proposal under `research/regions/`. Ask it
to apply the division when that is desired. This research is independent of
factory batches; existing function matching can continue on prepared units.

## Input

By default, the build expects the ISO here:

```sh
Viewtiful-Joe.iso
```

Keep the ISO and extracted DOL at their expected paths so factory preflight
can validate them.

## Commands

### Local Linux build VM

The local Lima VM runs the pinned compilers and linker directly. Install `lima`, `qemu`, and `go-task` with Homebrew if needed:

```sh
brew install lima qemu go-task
task vm-up
task vm-build
task vm-check
task vm-ssh
```

`vm-build` compiles all registered C replacements, applies the existing object
relocation fixes, relinks `main.elf`, converts it to `main.dol`, and runs the
full DOL diff. `vm-check` also verifies the ISO and original DOL checksums.
The ISO and extracted DOL must already be present as described above.

The Debian 12 VM uses x86 emulation on Apple Silicon to preserve the known
working wibo/ProDG runtime. First startup downloads the OS and installs tools;
later starts reuse its disk and installed packages. Emulation makes cold builds
slower than native x86 hardware. Only this project directory is shared, at `/work`.
Source edits appear on the host immediately. `/work/build` is a bind mount of
`/var/lib/vjoe/build` on the VM disk, so Linux tools, objects, Ninja state, and
factory state do not overwrite the host's build directory. The initial
startup can seed the pinned compiler pack from the host cache; split objects
are rebuilt from the original DOL.

Inside an SSH session:

```sh
cd /work
python3 tools/build.py build
python3 tools/build.py check
python3 tools/build.py versions
python3 tools/build.py replacement-bytes --unit redhot/movie
python3 tools/decomp_function.py try redhot/movie fn_800E5E6C --version 3.9.3
```

The single-function `try` and `objdiff-build` commands run the compiler directly
on x86 Linux. The native Ninja graph is `build/build.ninja`; the host
build directory remains independent. Use `ninja -f build/build.ninja diff` for
incremental checks after the first build.

Host helpers:

```sh
task vm-exec -- uname -m
task vm-versions
task vm-status
task vm-ssh-config  # prints the plain ssh command
task vm-down       # preserves the VM disk
```

The default VM name is `vjoe-factory`; override it with `VM=another-name` on
any VM task. `vm-up` reapplies the build mount after a restart. Configuration
lives in `vm/lima.yaml`, with the checkout path rendered automatically.
Changing VM resources or provisioning for an existing instance requires
`limactl edit vjoe-factory`; stopping it does not recreate it.

The management dashboard runs on the host at port 8765 and dispatches batches
over SSH. `task decomp-factory`, worker/review tasks, inventory, and status also
run inside the VM. Install Codex in the guest and authenticate there with your
ChatGPT account before running `task decomp-preflight`. Workers use bypass mode
inside this dedicated VM. Compiling, byte comparisons, and the final DOL diff
run directly on Linux.

If this checkout has a previous host queue, `task vm-migrate` copies its ledger,
attempt evidence, and history into the VM once. The dashboard also does this
before its first run. It preserves the host data and never overwrites an
existing guest queue. Factory commands require this project VM.

### Native build commands

Inside `/work` in the VM:

```sh
python3 configure.py
ninja -f build/build.ninja setup
ninja -f build/build.ninja split
ninja -f build/build.ninja relink
ninja -f build/build.ninja diff
```

Configuration produces only the native Linux graph at `build/build.ninja`.
`setup` verifies the ISO and extracted DOL. `split` uses a content cache for the
split map, symbols, and original DOL. `relink` compiles registered replacements,
applies the supported relocation fixes, links the ELF with the pinned
CodeWarrior linker under wibo, and converts it to a DOL. `diff` verifies the
linked ELF against the original DOL.

Function replacements live in `config/GVJE08/functions.json`; each names the
unit, function, source, compiler family, and version. After replacing an
`INCLUDE_ASM` block with a byte-matched C function, register it inside the VM:

```sh
python3 tools/add_function_replacement.py redhot/movie fn_800E5E2C
python3 tools/build.py build
```

### Single-function work

From the host:

```sh
task objdiff fn_800E5E6C
task try UNIT=redhot/movie FUNC=fn_800E5E6C
task promote UNIT=redhot/movie FUNC=fn_800E5E6C
task replacement-bytes UNIT=redhot/movie
task vm-build
```

Scratch source is shared with the guest. `try` compiles and compares in the VM.
The desktop objdiff helper compiles in the VM, copies the target and original
objects into a host cache, and opens the local GUI. Its generated `build.sh`
also rebuilds over SSH. Set `OBJDIFF_APP=/Applications/objdiff.app` if needed.
Use `VM=another-name` and `VERSION=3.7` or `VERSION=3.5` to select the VM and
assigned compiler version.

`promote` replaces the assigned source function and registers it in the
manifest. Factory workers promote only in their disposable guest worktree;
the coordinator serializes canonical integration and final verification.

List potential work with:

```sh
task candidates UNIT=redhot/mvpl_sub
task candidate-snippets UNIT=redhot/mvpl_sub
```

For the automated Codex software factory, see [`harness/README.md`](harness/README.md):

Start the local management dashboard with `task decomp-dashboard` and open
**http://127.0.0.1:8765**. It shows a code treemap, whole-game source coverage,
function attempts, shared blockers, and bounded factory run controls. It needs
no frontend dependencies or build step. Starting it does not launch agents.
Start the VM, authenticate Codex there, then use **Check VM setup** and start a
batch. Queue state, attempt history, logs, and stop requests come from the VM.

```sh
task decomp-factory WORKERS=2
```

The factory dispatches parallel workers, preserves compiler experiments and
partial candidates, resumes useful attempts within explicit limits, reviews
source-only patches, and integrates approved matches serially before final
verification. Shared compiler/type/tooling blockers are tracked separately.
Transient Codex 429 responses pause all batch agent launches for 5 minutes,
then 10, 20, and up to 30 minutes on repeated throttling, with small random
delays and staggered recovery. Workers and reviewers retry in the same checkout
without spending another function attempt; cooldown time is excluded from agent
timeouts. The dashboard shows **Cooling down** and the next retry time. Active
agents can finish, and Stop cancels waiting retries. This applies to new batches,
not already-running processes or independent dedicated/research sessions.
Explicit usage exhaustion, persistent throttling after six cooldowns, integration
failures, and other infrastructure failures stop the factory and retain the
task's evidence. See the harness README for `audit`, `history`, and
`blockers` commands and dependency resolution.

Inside a supported Dolphin module, **Import SDK matches** scans both local
`../mkdd` and `../tww` checkouts. Wind Waker can also use the pinned research
archive at `scratch/tww-sdk-comparison/upstream` when the sibling checkout is
missing or lacks SDK libraries. The dialog shows each resolved
path and availability; missing checkouts are skipped. Sources are snapshotted,
compiled with their donor's release settings, and deduplicated per target, keeping
the other project's candidate as an alternative. Imports use the target's assigned
compiler profile and retain donor/source hashes and verified SDK names. Scan-only
uses no Codex quota. Known handwritten-assembly wrappers are not C candidates.

The dashboard's **Insights** tab reads all saved attempt and session receipts:
function size versus recorded matching time, factory/dedicated session wall
clocks, region research yield, and SDK donor scan exactness versus verified import
conversion. Filter by unit/function or attempt origin, switch between cumulative
function time and individual attempts, and select chart points to inspect their
history. Missing older timings remain unknown; shared dedicated passes are not
charged once per function. Session clocks include setup, review, builds and
coordinator waits after admission; queue wait is shown separately. Concurrent
job durations are summed stage time, not batch wall time. Token counts are partial
receipt measurements, not subscription percentages or dollar estimates.

Fast replacement checks run with `task replacement-bytes`; use
`task vm-build` for final DOL verification. `task vm-versions` verifies the
pinned ProDG 3.5, 3.7, and 3.9.3 compilers inside the guest.

## Known Disc

- Game ID: `GVJE08`
- Title: `Viewtiful Joe`
- Revision: `0`
- SHA1: `7731dfedec98750cdb57fa401a19be24956e38a2`
- SHA256: `fb4ddbbd62759fbc3ddb0ce3fbba82b1c71a05c640faee3fb07c73a8b025b1b1`
- main.dol SHA1: `d146bb1d3ee33a3350a5c22117f64b65cd19296d`
- Main DOL offset: `0x0001ec00`
- FST offset: `0x00275a00`

### SDK functions in ordinary batches

Select a prepared `dolphin/` module on the map and choose **Decompile SDK
functions**, or include it in **All supported units**. These functions use the
same worker/review/integration pipeline as game C, with their assigned CodeWarrior
profile. **Reuse donor source** is an optional shortcut, not a prerequisite.
Workers receive saved donor references when available and otherwise reconstruct
from assembly normally. Hardware/paired-single routines and unclassified compiler
units stay outside this C lane.

To prepare newly supported SDK functions in the VM, preview with
`python3 -m harness.sdk_factory`; apply with `--apply`, optionally providing
`--scan-run <completed-discovery-id>` to attach verified donor references. This is
idempotent and preserves existing source, replacements and attempt history.
