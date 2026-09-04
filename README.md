# vjoe-unmasked-gc

GameCube decomp scaffold for Viewtiful Joe.

The current scaffold verifies the expected disc/DOL, splits `main.dol` into
coarse assembly objects with `dtk`, and has the first relink targets wired up.
Replacing assembly with C comes after these coarse split ranges are refined.

## Layout

- `config/GVJE08/config.yml`: target metadata for the extracted DOL.
- `config/GVJE08/splits.txt`: coarse object split map consumed by `dtk`.
- `config/GVJE08/symbols.txt`: generated/seeded symbol table consumed by `dtk`.
- `config/GVJE08/build.sha1`: expected `main.dol` SHA-1.
- `config/GVJE08/checksum.sha`: expected ISO SHA-1/SHA-256.
- `out/`: local WIT extraction output, ignored by git.
- `build/GVJE08/asm/`: generated assembly objects from `ninja split`.
- `build/tools/compilers/`: downloaded CodeWarrior compiler pack, ignored by git.
- `tools/docker_run.sh`: amd64 Linux Docker runner for CodeWarrior tools.
- `config/GVJE08/functions.json`: manifest of C function replacements.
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

## Input

By default, the build expects the ISO here:

```sh
Viewtiful-Joe.iso
```

You can override that path per command:

```sh
ISO_PATH=/path/to/Viewtiful-Joe.iso ninja setup
```

## Commands

```sh
python3 configure.py
```

Regenerates `build.ninja` from `config/GVJE08/config.yml`.

```sh
ninja setup
```

Verifies the ISO header, revision, checksum, useful GameCube offsets, and the
extracted `main.dol` checksum.

```sh
ninja
```

Runs the default verification target.

```sh
ninja split
```

Downloads `dtk` if needed and splits the original DOL into relocatable objects.
The target runs through `tools/split_dol.py`, which hashes `config.yml`,
`splits.txt`, `symbols.txt`, and `main.dol` so timestamp-only churn does not
rerun `dtk dol split`. The wrapper bootstraps its cache from an existing
`build/GVJE08/config.json` only when its unit list matches `splits.txt`.

```sh
ninja relink
```

Downloads the CodeWarrior compiler pack and `wibo` if needed, links the split
objects into `build/GVJE08/main.elf`, and converts it to `build/GVJE08/main.dol`.
The default linker is `build/tools/compilers/GC/1.3.2/mwldeppc.exe`.

On Apple Silicon without Rosetta, use Docker's amd64 emulation:

```sh
ninja docker-relink
```

This expects Docker to point at an amd64 Linux daemon, for example Colima
started with `--arch x86_64`, and Docker must be able to find Homebrew CLI
plugins such as `buildx`.

```sh
ninja diff
```

Runs `dtk dol diff` against the linked ELF.

Docker equivalent:

```sh
ninja docker-diff
```

Builds the Docker relink, writes the diff config, and verifies the linked ELF
against the original DOL. This is the current end-to-end check for replacement
functions.

Function replacements are declared in `config/GVJE08/functions.json`. Each entry
names the split unit, function, source file, compiler family, and compiler
version. The Docker relink compiles those functions, applies supported local
relocations, patches them into the original split object, and then runs the
normal link/diff path.

To register a newly matched function after replacing its `INCLUDE_ASM` block
with C:

```sh
tools/add_function_replacement.py redhot/movie fn_800E5E2C
python3 configure.py
ninja -v function-check
ninja -v docker-diff
```

The helper defaults to `src/<unit>.c`, ProDG `3.9.3`, and
`config/GVJE08/functions.json`. Use `--version 3.5`, `--version 3.7`, or
`--force` when the target needs it.

For normal decomp work, start in an ignored scratch file, iterate locally, then
promote only once the function matches:

```sh
task objdiff fn_800E5E6C
task try UNIT=redhot/movie FUNC=fn_800E5E6C
task promote UNIT=redhot/movie FUNC=fn_800E5E6C
ninja -v function-check
ninja -v docker-diff
```

`task objdiff` writes the scratch C file, scratch header, notes, and objdiff
config, builds the first target object, then opens objdiff on the sandbox
directory. Edit the sibling scratch C file and scratch header,
`scratch/redhot/movie/fn_800E5E6C.c` and `scratch/redhot/movie/fn_800E5E6C.h`.
The sandbox's `build.sh` uses a resident Docker compiler container, so objdiff
can rebuild by running `docker exec` instead of starting a new container on every
edit.

To manage that container directly:

```sh
task compiler-start
task compiler-stop
```

If objdiff is not on `PATH` or installed as `/Applications/objdiff.app`, set the
app path explicitly:

```sh
OBJDIFF_APP=/Applications/objdiff.app task objdiff fn_800E5E6C
```

Use `VERSION=3.7` or `VERSION=3.5` with any of these tasks when needed.

For agent-driven batch selection, list unpromoted candidates by size and simple
asm pattern:

```sh
task candidates UNIT=redhot/mvpl_sub
task candidate-snippets UNIT=redhot/mvpl_sub
```

After promoting a batch, use the fast byte checker before running the full DOL
diff:

```sh
ninja -v function-check
task replacement-bytes UNIT=redhot/mvpl_sub
ninja -v docker-diff
```

`replacement-bytes` compiles registered replacement functions and compares their
patched `.text` bytes directly against the original split object. Use it as the
inner agent loop; reserve `docker-diff` for final confirmation.

For the automated Codex software factory, see [`harness/README.md`](harness/README.md):

```sh
task decomp-factory WORKERS=2
```

The factory dispatches parallel workers, reviews their source-only patches,
integrates approved matches serially, retries reviewer rejections within a
limit, and runs final verification. Integration or Codex infrastructure
failures stop the factory and quarantine the failed task for inspection;
low-level `decompctl` commands are for inspection and recovery.

```sh
ninja function-check
```

Runs the fast local replacement sanity check. It verifies that manifest entries
refer to known split units, existing C definitions, generated split asm, and
matching `asm/nonmatchings` snippets before the slower Docker relink.

```sh
ninja docker-prodg-versions
```

Verifies the bundled ProDG GameCube compiler versions under Docker/wibo. The
downloaded compiler pack already includes ProDG `3.5`, `3.7`, and `3.9.3`.

Useful overrides:

```sh
COMPILERS=/path/to/compilers ninja relink
MWLDEPPC=/path/to/mwldeppc.exe ninja relink
MW_WRAPPER=/path/to/wibo ninja relink
MW_NO_WRAPPER=1 ninja relink
VJOE_DOCKER_IMAGE=my-image-name ninja docker-relink
```

## Known Disc

- Game ID: `GVJE08`
- Title: `Viewtiful Joe`
- Revision: `0`
- SHA1: `7731dfedec98750cdb57fa401a19be24956e38a2`
- SHA256: `fb4ddbbd62759fbc3ddb0ce3fbba82b1c71a05c640faee3fb07c73a8b025b1b1`
- main.dol SHA1: `d146bb1d3ee33a3350a5c22117f64b65cd19296d`
- Main DOL offset: `0x0001ec00`
- FST offset: `0x00275a00`
