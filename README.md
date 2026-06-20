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
The normal target uses `dtk dol split --no-update` so generated config rewrites
do not churn `config/GVJE08/splits.txt` / `config/GVJE08/symbols.txt`.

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

`docker-diff` exits nonzero while the rebuilt DOL is still mismatching. That is
expected for now; the useful output is the first reported symbol mismatch.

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
