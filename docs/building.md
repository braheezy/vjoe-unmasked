# Building GVJE08

Use the GameCube release of Viewtiful Joe, game ID `GVJE08`, revision 0.
Install Go Task. Run `task setup` once, then `task decomp` from the checkout
root with your own `Viewtiful-Joe.iso` there. On systems that package Go Task
as `go-task`, use `go-task setup` and `go-task decomp`.

Setup needs network access for missing packages and the pinned tools. It
doesn't require game files. Decomp checks the [ISO hashes](../config/GVJE08/checksum.sha)
and extracts `out/P-GVJE/sys/main.dol` if missing. It checks the
[DOL hash](../config/GVJE08/build.sha1) and preserves an existing extraction.
If that file differs, move it aside and retry. The build reuses cached objects
and compares the rebuilt executable byte for byte with the original.

## macOS with Lima

Only Apple Silicon (arm64) is supported. Install Homebrew before setup.
Setup installs missing Python, Lima, additional guest agents and QEMU packages.
The x86-64 Linux guest runs the original tools under emulation. Both tasks
start the VM if needed. Use `task vm-down` to stop it after a build.

The default VM is `vjoe-factory`.
After verification, `task decomp` copies the rebuilt DOL back to
`build/GVJE08/main.dol` on the Mac and compares it again before replacing
any previous local build. The lower-level VM tasks keep their outputs in
the guest. The VM shares this checkout at `/work` and mounts its own output directory at
`/work/build`. Use `task vm-ssh` to inspect that directory. No factory ledger,
dashboard, Codex login or LAN runner is required for an ordinary build.

| Command | Checks |
| --- | --- |
| `task coverage` | Symbol inventory and duplicate decisions, plus retained listing hashes when local listings exist |
| `task vm-build` | Replacement validation, incremental relink and dtk comparison |
| `task vm-check` | The same build plus ISO and DOL verification |
| `task vm-fresh` | Private rebuild from empty split output and compiler cache, then byte comparison |
| `task replacement-bytes UNIT=runtime/scalar_math` | All relocated functions in one unit |

The split step generates per-function assembly in `asm/generated/` from the
local executable. It also checks the hashes in `retained_assembly.json`.
Run `task vm-build` before using the dashboard or matching tools. Inside the VM,
`ninja -f build/build.ninja listings` restores missing files. Keep this
directory out of source control.

For a fresh build, install the toolchain with an ordinary build first.
`task vm-fresh JOBS=3` copies only source inputs and installed tools to a
temporary directory. Three processes populate that directory's new cache.
The normal relink checks the cache entries and applies relocations. Use
`JOBS=1` for serial compilation. The temporary directory is discarded on exit.
Keep the checkout idle during the snapshot.

## Native x86-64 Linux

Setup installs missing packages with apt, dnf or pacman. On other distributions
install the [Linux dependencies](../vm/lima.yaml) yourself before setup.

With the inputs already extracted, use `python3 tools/build.py check` for the regular
build and `python3 tools/fresh_build.py --jobs 3` for the independent rebuild.


The regular outputs are `build/GVJE08/main.elf` and `build/GVJE08/main.dol`.
The expected DOL has 2,452,928 bytes and SHA-1
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`. For an explicit comparison
inside the VM or on Linux run

```sh
cmp out/P-GVJE/sys/main.dol build/GVJE08/main.dol
```

See [build architecture](architecture.md), [compiler profiles](compilers.md),
[matching](matching.md), [cleanup](cleanup.md) and [factory operations](factory/operations.md).

## Optional PowerPC reducer regression

Install QEMU with the PowerPC system emulator on the host. To exercise the
double and float kernels after rebuilding, copy the linked DOL to a new
ignored path on the shared mount and run the comparison from the checkout root.

```sh
mkdir -p scratch
task vm-exec -- cp build/GVJE08/main.dol scratch/reducer-check.dol
python3 tools/check_reducers.py scratch/reducer-check.dol
```

This runs 49,756 calls across the wrapper and direct kernel paths on emulated
PPC750s. It compares quotients, output buffers, FPSCR and preserved CR fields
for all four rounding modes. It complements the byte comparison. Only run it
with trusted local game builds.
