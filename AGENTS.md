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
  - `ninja -v docker-diff`
- The Docker path is the reliable path on Apple Silicon. It uses amd64 emulation
  through Docker/Colima and runs CodeWarrior tools under `wibo`.
- `main.elf` is the linker output; `dtk elf2dol` converts it to `main.dol`.

## Important Commands

```sh
python3 configure.py
ninja setup
ninja split
ninja -v docker-relink
ninja -v docker-diff
```

Use `docker-diff` for meaningful verification. Host relink depends on wrapper
availability and is less important for this machine.

## Known Relink Patches

`tools/docker_link.py` patches copied Docker-only objects before linking:

- `runtime/init.o`: preserves original startup immediates for `_SDA2_BASE_` and
  the second BSS clear end.
- Objects with unsupported small-data relocation type `109`: removes those
  relocation entries and restores original instruction bytes from
  `build/GVJE08/asm`.
- ProDG replacement functions: materializes supported compiled-object
  relocations, including local branches and SDA21 loads, before patching bytes
  into copied split objects.

These patches are part of the current matching asm baseline. Do not remove them
unless replacing them with a better systemic fix and proving `docker-diff`
still passes.

## Include-Asm Scaffold

There is an initial include-asm scaffold for `redhot/movie`:

- `src/redhot/movie.c`
- `asm/nonmatchings/redhot/movie/*.s`
- `include/include_asm.h`
- `tools/make_include_asm_unit.py`
- `config/GVJE08/functions.json`

`fn_800E5E2C` is active in the Docker relink through the manifest. The current
replacement system compiles that function with ProDG, applies local relocations
and supported SDA21 relocations from the compiled object, and patches the
compiled bytes into a copied `redhot/movie.o`. This is a bridge toward a cleaner
function/object replacement system, not the final architecture.

CodeWarrior `asm void` accepts simple inline asm, but it does not accept the
dtk/GAS-style labels and relocations in the generated snippets.

## Working Rules

- Keep generated/build output out of git unless intentionally changing
  checked-in scaffold files.
- Prefer narrow changes and verify with `ninja -v docker-diff`.
- Do not assume the whole game uses one compiler. Classify by function/unit.
- Use decomp.dev for quick compiler/codegen probes, then record findings in
  `research.md`.

## Codex Worker Harness

`harness/decompctl.py` is the coordinator for parallel function work. Use
`factory --unit <unit> --workers <n>` for the automated software-factory loop.
Workers return source-only patches and exact-match evidence under
`build/GVJE08/harness/`; they do not update the canonical manifest or
`TODO.md`. Review with `decompctl.py review` and integrate serially, optionally
with `--require-review`. The `redhot/snd_seq2` lane is currently unclassified
and must wait for a C++ compiler/worker adapter.
