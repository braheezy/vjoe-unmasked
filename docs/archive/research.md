# Historical toolchain and split investigations

These are dated observations from development. See [current findings](../research.md) for the verified outcome.


Current execution uses the x86 Linux Lima VM and `task vm-build`. Docker
references below record earlier experiments; those execution paths have been
removed. The shared native compiler/linker implementation is `tools/relink.py`.

## Disc

- Game ID: `GVJE08`
- Title: `Viewtiful Joe`
- Revision: `0`
- ISO SHA1: `7731dfedec98750cdb57fa401a19be24956e38a2`
- ISO SHA256:
  `fb4ddbbd62759fbc3ddb0ce3fbba82b1c71a05c640faee3fb07c73a8b025b1b1`
- `main.dol` SHA1: `d146bb1d3ee33a3350a5c22117f64b65cd19296d`

## Toolchain Evidence

The [compiler release investigation](../../research/compiler-probes/release-identification/README.md)
compares 20 CodeWarrior and five ProDG packages against retail instructions.
It identifies the SDK control that distinguishes GC/1.2.5n, records Hudson's
decoder object metadata, and ties named runtime functions to ProDG 3.9.3 archives.

Two more Hudson decoder functions in the coarse GX split now use the existing
GC/1.3 movie-decoder profile. Their relocated archive functions match all 520
and 1,480 retail bytes. Both C candidates still differ in register allocation.
[Decoder comparisons](../../research/recovery/synth-reverb-and-hudson.md#hudson-movie-decoder)

The same GC/1.3 profile reproduces all 1,732 bytes of Hudson’s movie buffer
initializer and the entry and interpolation paths of its block predictor.
[Buffer and prediction comparison](../../research/recovery/hudson-buffer-and-prediction.md)

Three math routines in the coarse GX split reproduce retail bytes with ProDG
3.9.3 at `-O3`. The shipped `sf_tan.o` also reproduces the tangent after all
relocations. The two logarithms required C reconstruction. [Math comparisons](../../research/recovery/sn-scalar-math-pass.md)

The float tangent kernel called by that wrapper now uses the same small-data
profile as the SN argument reducers. Its C reproduces the retail size and the
conversion-bias load at `+0x158`. [Tangent kernel comparison](../../research/recovery/sn-argument-reducer-small-data.md#float-tangent-kernel)

The same GX split contains double-precision `fmod` and single-precision `powf`.
Both have named counterparts in the ProDG math archive. The retail signed-zero
table and conversion-bias load distinguish their data references. [Remainder
and power comparison](../../research/recovery/sn-scalar-math-pass.md#remainder-and-power)

Named Pikmin and historical math sources were compiled against all six GX
targets. The Pikmin decoder supplied the control flow for exact reconstructions
of `PrediAotBlock` and `spread_PB_descMap`. [Per-function C references and
comparisons](../../research/recovery/gx-named-c-references.md)

### Legacy movie candidate recovery

The old `fn_800E8700`, `fn_800E8A34`, and `fn_800E5DC4` attempts compared
relocated candidate instructions against unresolved split-object bytes. Recovery
uses the current original-assembly oracle with ProDG 3.9.3 `-O3`; it does not
normalize away or ignore operand differences. Lost worktrees require source
reconstruction from archived experiments rather than trusting historical scores.

`fn_800E77E0` retained a narrowly scoped exact-match patch. Its first recovered
review incorrectly attributed previously integrated checkout changes to that
patch. Review instructions now make the submitted patch the scope authority;
checkout-wide diffs against HEAD are not evidence of worker edits. VM worktree
creation also includes staged and unstaged changes when capturing the current
baseline. Necessary ABI declaration corrections remain part of review.

Fresh recovery patches, scratch comparison records, reviews, and baseline blobs
are preserved under `build/GVJE08/harness/artifacts/redhot/movie/` and their
isolated recovery worktrees.

All four recovered functions passed fresh scratch checks, independent review,
and canonical promoted-source checks on 2026-10-09 UTC. Recovery also corrected
the existing return declarations for `fn_800E8A34`, the count declaration for
`fn_800E77E0`, and `fn_800E5DC4`'s helper signatures and output-size type to
agree with the already recovered callees. Comparison receipts are explicitly
attached to recovery patches; normal review context now supplies the current
experiment directory and preserved checkpoint. `fn_800E7168` is outside this
recovery scope.
The full native DOL comparison passed with 229 registered replacements after
these four integrations.

### Local literal relocation support

The native replacement bridge now resolves compiler-local `.rodata` constants
using the original split object's data and relocation references for the target
function. Eligible literals are relocation-free 4/8-byte objects. Exact contents
must identify one original symbol address; missing or ambiguous matches fail.
The mapper does not copy expected instruction operands or ignore byte differences.
The original data object remains in the relink, preserving constant addresses.

This addresses the shared `tooling/relocations/local-rodata`, `anonymous-rodata`,
and `constant-pool` blockers. On 2026-10-08 UTC, the preserved candidates for
`redhot/movie.fn_800E67D8`, `fn_800E68B0`, `fn_800E6A60`, `fn_800E6BF8`, and
`fn_800E6CB8` each passed the ordinary scratch byte check with ProDG 3.9.3
`-c -O3`. These checks use the same relocation implementation as canonical
promotion checks and full relinking.

All five were subsequently reviewed and integrated, with helper declarations
made consistent with the existing `fn_800E7168` signature. The full native DOL
comparison passed with 180 registered replacements. Recovery batch
`2d94b41ce3754242abd5d685a683a4df` records the final successful build; batch
`b22f92b6214242e4ba6608714779d017` records the first two integrations and the
prototype issue caught by review. All three shared relocation blockers are
resolved with the preserved scratch recheck evidence.

### Selected game C compiler

The selected game C matching configuration is **ProDG 3.9.3, `-O3`**, using
`ngccc.exe` from the pinned compiler pack. `-c` selects compile-only operation.
The authoritative values are in `config/GVJE08/compiler.json`; compiler calls,
worker defaults, promotion defaults, and experiment records consume those values.

Selection evidence as of 2026-10-08 UTC: all 172 registered functions use
ProDG 3.9.3, and the native full DOL comparison passed after integrating them.
The saved experiment archive contains 116 unique records using `-c -O3` and
version 3.9.3: 29 matches, 84 differences, and 3 compilation errors. These
experiments are separate from the total registered function count.

The early recorded compiler comparison used Metrowerks compiler 2.4.2 build 81
(`GC/1.3.2`) on `redhot/movie.fn_800E5E2C`; it reached about 84%. ProDG 3.5,
3.7, and 3.9.3 each matched that sample. This supports the move to ProDG while
leaving the precise historical ProDG release ambiguous. Normal matching now
uses the selected 3.9.3 configuration consistently. Differences on individual
functions are preserved as search evidence; they do not automatically change
the compiler decision.

Game C and the `redhot/snd_seq2` C++ profile both select ProDG 3.9.3.
The 40 relocated game, sound and runtime controls also match four earlier
ProDG packages. Selected Dolphin SDK C uses GC/1.2.5n. The HVQM4 decoder
has separate CodeWarrior evidence. The reconstruction linker is a separate
build decision. See the [release comparison](../../research/compiler-probes/release-identification/README.md).

### Metrowerks / CodeWarrior

Reasons Metrowerks was initially assumed:

- GameCube SDK and many GC decomp projects commonly use Metrowerks
  CodeWarrior.
- The project uses the decomp.me GC compiler pack, including GC CodeWarrior
  `1.3.2`.
- `runtime/sdk_msl` and startup/runtime naming strongly suggest MSL or
  Metrowerks-linked runtime/library code is present.
- `mwldeppc.exe` can relink the split asm/data baseline well enough for
  `docker-diff` to pass after object-level relocation patches.

This is evidence that Metrowerks/MSL code exists in the DOL. It is not proof
that all game code was compiled with Metrowerks.

### ProDG

`fn_800E5E2C` from `redhot/movie` was tested in decomp.dev.

The current `build/tools/compilers` pack already includes:

- `build/tools/compilers/ProDG/3.5`
- `build/tools/compilers/ProDG/3.7`
- `build/tools/compilers/ProDG/3.9.3`

Run `task vm-versions` to verify these under wibo inside the VM.

Observed:

- GC Metrowerks `1.3.2` / compiler `2.4.2 build 81` with `-O3` reached about
  84% but emitted Metrowerks-style differences:
  - stack frame `0x10` instead of original `0x8`
  - `rlwinm.` bit test instead of original `andi.`
- ProDG versions `3.5` through `3.9.3` matched the function 100%.

Current matched target asm:

```asm
nofralloc
stwu r1, -0x8(r1)
mflr r0
stw r0, 0xc(r1)
lwz r9, lbl_80337674@sda21(r0)
addi r0, r9, 0xc
cmpw r3, r0
bne .L_800E5E5C
lwz r0, 0xc(r9)
andi. r9, r0, 0x2
beq .L_800E5E5C
lwz r3, 0x14(r3)
bl fn_801D0E9C
.L_800E5E5C:
lwz r0, 0xc(r1)
mtlr r0
addi r1, r1, 0x8
blr
```

Likely matching C shape:

```c
typedef unsigned int u32;

extern u32* lbl_80337674;
extern void fn_801D0E9C(void*);

void fn_800E5E2C(int arg0) {
    u32* base = lbl_80337674;

    if (arg0 == (int)(base + 3) && (base[3] & 2)) {
        fn_801D0E9C(*(void**)(arg0 + 0x14));
    }
}
```

Conclusion: at least this `redhot/movie` function matches ProDG better than GC
Metrowerks. The current hypothesis is that `redhot` game code may be ProDG,
while runtime/MSL-looking units may be Metrowerks-derived. More samples are
needed before making project-wide assumptions.

Local build status:

- `src/redhot/movie.c` now contains this C implementation for `fn_800E5E2C`.
- `src/redhot/main_or_core.c`, `src/redhot/main_sub.c`,
  `src/redhot/mvpl_sub.c`, and `src/redhot/snd_seq2.c` are generated
  `INCLUDE_ASM` shells backed by embedded Red Hot source-path strings. They are
  intended as additional function-lifting targets beyond `redhot/movie`.
- `tools/relink.py` compiles that function with ProDG `3.9.3` during
  `docker-diff`.
- Active function replacements are listed in `config/GVJE08/functions.json`.
- `tools/add_function_replacement.py` registers one newly matched C function in
  `config/GVJE08/functions.json` after an `INCLUDE_ASM` block has been replaced.
- Full function-level object replacement is not implemented yet. For now, the
  relink copies `redhot/movie.o`, patches the compiled ProDG `.text` bytes for
  `fn_800E5E2C` into the original function range, materializes supported local
  branch and SDA21 relocations, and links the full DOL with the existing object
  order.
- `ninja -v docker-diff` passes with this compiled function in the relink path.

## Split Evidence

### Standalone region identification

- [unknown/game_systems_2 decision](../../research/regions/game_systems_2.md): all 22
  functions are accounted for as one general entity lookup helper, 17 upgrade
  shop functions, and four audio AUX effect control functions. A concrete split
  fragment is saved beside the report. The audio responsibility continues into
  the beginning of the existing `redhot/snd_seq2` container. The reconstructed
  entity lookup and upgrade shop units are applied and scaffolded (18 factory
  functions); the audio division remains proposed. Full native DOL comparison
  passed after applying the game units.

Current coarse text split:

- `unknown/pre_main_00_0`: `0x80003480..0x80012E44`
- `unknown/pre_main_00_1`: `0x80012E44..0x800200EC`
- `unknown/pre_main_01_0`: `0x800200EC..0x800300D4`
- `unknown/pre_main_01_1`: `0x800300D4..0x80040494`
- `unknown/pre_main_02_0`: `0x80040494..0x8004F998`
- `unknown/pre_main_02_1`: `0x8004F998..0x80060094`
- `unknown/pre_main_03_0`: `0x80060094..0x80070094`
- `unknown/pre_main_03_1`: `0x80070094..0x800800A8`
- `unknown/pre_main_04_0`: `0x800800A8..0x8008CB18`
- `unknown/pre_main_04_1`: `0x8008CB18..0x8009A538`
- `unknown/pre_main_05_0`: `0x8009A538..0x800AB2D0`
- `unknown/pre_main_05_1`: `0x800AB2D0..0x800B1524`
- `unknown/pre_main_05_2`: `0x800B1524..0x800C0264`
- `unknown/pre_main_06`: `0x800C0264..0x800CFE14`
- `unknown/pre_main_07`: `0x800CFE14..0x800E0178`
- `redhot/main_or_core`: `0x800E0178..0x800E1DF4`
- `redhot/main_sub`: `0x800E1DF4..0x800E5CC8`
- `redhot/movie`: `0x800E5CC8..0x800E8D88`
- `redhot/mvpl_sub`: `0x800E8D88..0x800F01F4`
- `unknown/game_systems_0`: `0x800F01F4..0x80108C50`
- `unknown/game_systems_1`: `0x80108C50..0x8011C894`
- `unknown/game_systems_2`: `0x8011C894..0x8012005C`
- `redhot/snd_seq2`: `0x8012005C..0x8012426C`
- `unknown/game_or_lib_0_0_0`: `0x8012426C..0x80129E1C`
- `unknown/game_or_lib_0_0_1`: `0x80129E1C..0x8013C228`
- `unknown/game_or_lib_0_1_0`: `0x8013C228..0x8014EDB4`
- `unknown/game_or_lib_0_1_1`: `0x8014EDB4..0x80152B30`
- `unknown/game_or_lib_0_1_2`: `0x80152B30..0x80161128`
- `unknown/game_or_lib_1_0`: `0x80161128..0x8017B1BC`
- `unknown/game_or_lib_1_1`: `0x8017B1BC..0x80180030`
- `unknown/game_or_lib_1_2_0`: `0x80180030..0x8018F740`
- `unknown/game_or_lib_1_2_1`: `0x8018F740..0x80193110`
- `unknown/game_or_lib_1_2_2`: `0x80193110..0x801A3D84`
- `unknown/game_or_lib_2_0`: `0x801A3D84..0x801AA000`
- `unknown/game_or_lib_2_1`: `0x801AA000..0x801B02AC`
- `runtime/msl`: `0x801B02AC..0x801BD9E0`
- `dolphin/os_exi`: `0x801BD9E0..0x801C6B10`
- `dolphin/si_dvd`: `0x801C6B10..0x801CD8BC`
- `dolphin/vi_ai_ar_ax_dsp_card`: `0x801CD8BC..0x801E6CFC`
- `dolphin/gx`: `0x801E6CFC..0x801F6AB4`
- `runtime/gpr`: `0x801F6AB4..0x801F6B60`
- `runtime/init`: `.init 0x80003100..0x80003480`

Embedded source path strings found in the DOL:

- `D:/NGC/redhot/prog/aram.c` at `0x801F6BA0`
- `D:/NGC/redhot/prog/main.c` at `0x80201CF8`
- `D:/NGC/redhot/prog/main_sub.c` at `0x80201D30`
- `D:/NGC/redhot/prog/movie.c` at `0x80201F70`
- `D:/NGC/redhot/prog/mvpl_sub.c` at `0x80202104`
- `D:/NGC/redhot/prog/snd_seq2.cpp` at `0x80205440`

The `runtime/msl` / `dolphin/os_exi` boundary is based on the first function
that references the Dolphin OS banner:

- `0x801BD9E0` references `lbl_8024B680`, which contains
  `<< Dolphin SDK - OS release build: Mar 17 2003 ... >>`.

The numbered `unknown/pre_main_*` chunks are intentionally coarse anonymous
ranges. The internal boundaries are real function starts chosen to reduce the
large early gameplay/entity-state blobs without implying source-file identity.
Sampled Ghidra output around `0x80012E44`, `0x800200EC`, `0x80060094`,
`0x8009A538`, and `0x800CFE14` shows more state/action handler code, not clear
library or SDK code.

The numbered `unknown/game_or_lib_*` chunks are also anonymous ranges. The
`0x8013C228` boundary starts a large state/cutscene-style handler. The
`0x8014EDB4` and `0x80152B30` boundaries isolate additional large handlers.
The `0x8017B1BC` boundary starts a very large state handler, while `0x80180030`
starts a smaller system/menu-style handler region. The `0x8018F740` and
`0x80193110` boundaries split that large region around major function starts.
The `0x801A3D84` boundary starts a display/menu/GX-heavy region, and
`0x801AA000` starts a compact display routine observed in Ghidra.

The numbered `unknown/game_systems_*` chunks are anonymous ranges bounded by
real function starts. Sampled Ghidra output suggests:

- `unknown/game_systems_0`: dispatcher/spawn/entity helper code.
- `unknown/game_systems_1`: larger state/action handlers.
- `unknown/game_systems_2`: entity lookup/control helpers before sound code.

`ninja -v split` and `ninja -v docker-diff` pass with the current coarse split
layout. On 2026-06-21, fresh `dtk v1.7.6 dol split` attempts were killed with
exit 137 during relocation rebuilding on both native macOS `dtk` and Linux
`dtk` under Docker. The project is now pinned to `dtk v1.8.3`; a fresh split
with the Dolphin/runtime split below completed successfully in about 12 seconds.

On 2026-10-04, a cold x86 Linux Lima build reproduced the excessive allocation
in v1.8.3: relocation rebuilding requested 103079215104 bytes. The startup
clear boundary `0x80338710` is outside the DOL sections. `Tracker::apply` creates
a label with `section: Some(SectionIndex::MAX)` when this absolute target has no
symbol; `ObjSymbols::add_direct` then expands its section table to 2^32 entries.
Declaring `lbl_80338710 = ABS:0x80338710` in `symbols.txt` avoids that path. A
fresh split with the canonical configuration and the existing 12 GiB process
limit completed in 6.4 seconds and wrote 44 objects. No splitter upgrade or
larger VM was required. The existing startup relocation patches still apply;
`write_diff_config.py` already omits this linker boundary from symbol comparison.

The Lima cold build then compiled all 154 registered ProDG replacements,
relinked with GC/1.3.2 CodeWarrior, and passed the full DOL diff. The resulting
`build/GVJE08/main.dol` has SHA1
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`, identical to the original. `task
vm-check` also passed the ISO/header and extracted DOL checksum checks.
The native scratch check for `redhot/movie.fn_800E5E6C` with ProDG 3.9.3
returned `MATCH` (0x64 bytes). Stopping and restarting the VM preserved the
build outputs; the incremental `task vm-build` passed after the mount was
restored. The VM uses Debian 12 x86_64, QEMU, 4 CPUs, and 8 GiB RAM. It shares
the checkout at `/work` and binds guest-local `/var/lib/vjoe/build` over
`/work/build`. No Docker daemon is involved in these checks.

`tools/split_dol.py` guards `dtk dol split` with a content hash over
`config.yml`, `splits.txt`, `symbols.txt`, and `main.dol`. This prevents a
timestamp-only edit from forcing a fresh split. The wrapper bootstraps its cache
from an existing `build/GVJE08/config.json` only if that file's unit list exactly
matches `splits.txt`.

Current `.rodata` ownership is split more finely for the first high-confidence
regions:

- `main_data`: `0x801F6B60..0x801F6BD0`.
- `unknown/pre_main_00_0`: `0x801F6BD0..0x801F7560`.
- `unknown/pre_main_00_1`: `0x801F7560..0x801F7EAC`.
- `unknown/pre_main_01_0`: `0x801F7EAC..0x801F88C4`.
- `unknown/pre_main_01_1`: `0x801F88C4..0x801F96DC`.
- `unknown/pre_main_02_0`: `0x801F96DC..0x801FA40C`.
- `unknown/pre_main_02_1`: `0x801FA40C..0x801FB1C4`.
- `unknown/pre_main_03_0`: `0x801FB1C4..0x801FC36C`.
- `unknown/pre_main_03_1`: `0x801FC36C..0x801FD1F4`.
- `unknown/pre_main_04_0`: `0x801FD1F4..0x801FDD44`.
- `unknown/pre_main_04_1`: `0x801FDD44..0x801FE780`.
- `unknown/pre_main_05_0`: `0x801FE780..0x801FF368`.
- `unknown/pre_main_05_1`: `0x801FF368..0x801FF85C`.
- `unknown/pre_main_05_2`: `0x801FF85C..0x80200544`.
- `unknown/pre_main_06`: `0x80200544..0x80201014`.
- `unknown/pre_main_07`: `0x80201014..0x80201A60`.
- `redhot/main_or_core`: `0x80201A60..0x80201D30`.
- `redhot/main_sub`: `0x80201D30..0x80201F5C`.
- `redhot/movie`: `0x80201F5C..0x80202104`.
- `redhot/mvpl_sub`: `0x80202104..0x802026B8`.
- `unknown/game_systems_0`: `0x802026B8..0x8020354C`.
- `unknown/game_systems_1`: `0x8020354C..0x80204EC8`.
- `unknown/game_systems_2`: `0x80204EC8..0x8020525C`.
- `redhot/snd_seq2`: `0x8020525C..0x802054C0`.
- `unknown/game_or_lib_0_0_0`: `0x802054C0..0x802064F0`.
- `unknown/game_or_lib_0_0_1`: `0x802064F0..0x80207E00`.
- `unknown/game_or_lib_0_1_rodata`: `0x80207E00..0x8020A250`.
- `unknown/game_or_lib_1_0`: `0x8020A250..0x8020C1B8`.
- `unknown/game_or_lib_1_1`: `0x8020C1B8..0x8020C56C`.
- `unknown/game_or_lib_1_2_0`: `0x8020C56C..0x8020D06C`.
- `unknown/game_or_lib_1_2_1`: `0x8020D06C..0x8020D278`.
- `unknown/game_or_lib_1_2_2`: `0x8020D278..0x8020DC20`.
- `unknown/game_or_lib_2_0`: `0x8020DC20..0x8020DD8C`.
- `unknown/game_or_lib_2_1`: `0x8020DD8C..0x8020E4A0`.

These boundaries come from direct rodata references in the generated assembly,
with source-path strings used as supporting evidence. `unknown/game_or_lib_0_1_rodata`
is intentionally anonymous because the adjacent `unknown/game_or_lib_0_1_*`
text chunks share constants across an arbitrary text boundary. `dtk` warns that
several rodata starts are not 8-byte aligned, but the current split still
relinks and diffs cleanly.

Finer Dolphin candidate boundaries observed but not committed:

- `0x801C6B10`: references the SI SDK banner.
- `0x801C91F8`: first observed DVD-flavored code path via `dvdfs.c` sdata.
- `0x801CD8BC`: references VI SDK data.
- `0x801DFB04`: references DSP SDK data.
- `0x801E6CFC`: `GXInit`, strong GX boundary.
- `0x801F6AB4`: `__save_gpr`, compiler support stub tail.

Attempting to split all of those Dolphin candidates produced valid `dtk` objects
but made `mwldeppc.exe` segfault under Docker. Keep them as research targets;
do not commit the finer Dolphin split until the linker/relocation path can
handle it and `ninja -v docker-diff` passes.

## Decomp.dev Workflow

For first-pass function work, paste a single function body from:

```text
asm/nonmatchings/<unit>/<function>.s
```

Example:

```text
asm/nonmatchings/redhot/movie/fn_800E5E2C.s
```

The local snippets are useful for decomp.dev targets. They are not yet directly
usable as local CodeWarrior inline asm because dtk/GAS-style labels and
relocations do not compile inside `asm void` functions.

## Open Questions

- Which units are ProDG, Metrowerks, SDK library code, middleware, or hand asm?
- Can a local ProDG toolchain be obtained and automated under Docker?
- Should unmatched local asm be represented as standalone assembler objects
  rather than inline `asm void` wrappers?
- Can the `runtime/init.o` and small-data relocation object patches be replaced by
  better split/symbol/linker-script metadata?

- Region preparation session: [unknown_game_systems_2-d821ca77](../../research/regions/unknown_game_systems_2-d821ca77/report.md).

## Shared padding and actor ABI findings — 2026-10-10

ProDG 3.9.3 `-O3` can emit four-byte zero padding after a float in an
eight-aligned local literal pool. `tools/relink.py` now uses direct compiled
`lfs`/`lfd` loads to establish the literal width and validates padding separately.
Original referenced addresses still require unique, exact literal contents;
instruction differences are never masked. Original symbols that include the
same padding retain full-symbol content comparison. This preserved the existing
`redhot/movie.fn_800E73B0` match while admitting unpadded original float symbols.
Independent review approved the fix, all 353 then-registered canonical
replacements passed fresh exact checks, and the native DOL retained SHA1
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`.

`redhot/mvpl_sub.fn_800ED9EC` passes its actor in `r3` to `fn_800EDDDC`.
The callee ignores that argument; representing it as an unused `void*` parameter
preserves all 184 callee bytes. The consistent caller declaration and call
produce all 1,008 original bytes and received an independent function review.

`game/upgrade_shop.fn_8011F584` now reaches an ordinary byte comparison. A
bounded decomp-permuter search over seven independent reset stores, followed by
the ordinary compiler check, improved its 632-byte candidate to four differing
bytes. It remains unpromoted; source, measurements, rejected experiments and
notes are preserved in its existing attempt checkpoint. Newly linked
`fn_8011EF08` also reaches comparison but remains 1,016/1,024 bytes. Both can
resume codegen work after resolution of the shared padding blocker.

During canonical verification, overlapping batch integrations exposed duplicate
`AuxEffectState` definitions and conflicting `debug_printf` declarations in
`audio/aux_effects_front.c`. Reconciliation retained the complete 0x6A8-byte
layout and one compatible variadic declaration without changing function
bodies. Independent review and fresh exact checks passed for both replacements
(380 and 196 bytes); the full native DOL comparison also passed.

Guest-local receipts, independent reviews, private checkouts and the permuter
session are under
`build/GVJE08/harness/manual-resolutions/padding-actor/`.

- Region preparation session: [unknown_pre_main_00_1-475c6856](../../research/regions/unknown_pre_main_00_1-475c6856/report.md).

- Region preparation session: [unknown_game_or_lib_1_2_1-62dccd43](../../research/regions/unknown_game_or_lib_1_2_1-62dccd43/report.md).

## Shared literal ownership and forwarding ABI — 2026-10-11

`game/actor_common_actions_tail.fn_80018DA8` references seven literals owned by
`unknown/pre_main_00_1.o`, rather than its own text-only split object. The
reviewed relinker correction resolves unique original `.rodata` definitions
through the generated split inventory. Exact contents, supported load widths,
relocation-free extents and zero alignment padding remain required. No
instruction differences are masked. The preserved candidate now matches all
216 bytes, including after temporary promotion in the verification checkout.

`redhot/mvpl_sub.fn_800E93E8` is a float forwarding thunk:
`float fn_800E93E8(float current, float target, float limit)`. Correcting its
previous `void(void*)` signature preserves all 32 original bytes. Original ABI
evidence includes 145 calls across 121 functions. Its affected caller,
`fn_800EB188`, now compiles and relocates but remains 1,620/1,616 bytes with
754 differing bytes; it was not promoted.

Shared type-fix verification now distinguishes successful compilation from
remaining codegen differences. Exact matches are still required for promotion.
Fresh compiler receipts are preserved outside disposable worktrees. Private
verification builds copy installed tools, preventing Ninja downloads from
overwriting shared running executables.

Both independently reviewed fixes passed all 389 canonical replacement checks.
The external-literal verification also passed 390 private replacement checks,
including its temporary candidate. Private and canonical full DOL builds
retained SHA1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. Both shared blockers
are resolved and their affected functions returned to the queue with their
saved attempts. Canonical replacement membership is unchanged.

Guest-local verification evidence is under
`build/GVJE08/harness/blockers/a6cb959d34cf66f4b93112d164f32162/` and
`build/GVJE08/harness/blockers/1ba60000ff7c23f504ce8f3eb4eab8b8/`.
Reusable findings are recorded in [the journal](../DECOMP_JOURNAL.md).

- Region preparation session: [unknown_game_or_lib_2_0-2e78ecab](../../research/regions/unknown_game_or_lib_2_0-2e78ecab/report.md).

- Region preparation session: [unknown_game_or_lib_0_0_0-0c784749](../../research/regions/unknown_game_or_lib_0_0_0-0c784749/report.md).

### MKDD SDK source comparison (2026-10-10)

Compiled 67 unmodified Dolphin SDK source files from MKDD revision
`1d2918ca577817ba431baddb78dda24831e0e0bb` with CodeWarrior `GC/1.2.5n` and its
SDK optimization settings. The probe reproduces 115 distinct original function
locations exactly (9,348 bytes), including C checksum, interrupt-mask, card-icon,
controller-clamp, and DSP task functions. Another 159 locations have unique
instruction-pattern candidates whose relocation fields still need verification.

This supports a separate CodeWarrior SDK path; the ProDG game C pin is unchanged.
MKDD has later SDK banners, and its GX source files are placeholders. No source
replacement or symbol rename was integrated. See the
[report, reproducible probes, and byte receipts](../../research/sdk/mkdd-comparison/README.md).

Follow-up: [five SDK C imports](../../research/sdk/mkdd-comparison/imports.md) now use
the `dolphin-sdk` CodeWarrior profile through the normal scratch, promotion,
factory, and relink paths. All 1,212 imported instruction bytes match exactly;
the mixed build validated 441 replacements and retained the original DOL SHA-1
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The ProDG game C defaults remain fixed.

The five verified imports now use their upstream names in the master symbol map:
`OSInitMessageQueue`, `OSInitThreadQueue`, `ClampStick`, `__CARDCheckSum`, and
`bitrev`. Source callers, replacement registrations, assembly snippets and factory
task identities follow the rename. Historical relocation references retain aliases.
Fresh SDK and game-caller byte checks plus the complete 450-replacement DOL build
passed; see [the rename receipt](../../research/sdk/mkdd-comparison/symbol-renames.json).
The rebuild also exposed duplicate signed/unsigned handle declarations for the
audio helper `fn_80125A48`; its existing unsigned declaration is now shared by
both callers, with exact checks covering the registered audio functions.

- Region preparation session: [unknown_game_or_lib_0_1_2-99179c79](../../research/regions/unknown_game_or_lib_0_1_2-99179c79/report.md).

- Region preparation session: [unknown_pre_main_04_0-8a32c174](../../research/regions/unknown_pre_main_04_0-8a32c174/report.md).

- Region preparation session: [unknown_game_or_lib_2_1-d3b90561](../../research/regions/unknown_game_or_lib_2_1-d3b90561/report.md).

- Region preparation session: [unknown_pre_main_05_1-45ff391b](../../research/regions/unknown_pre_main_05_1-45ff391b/report.md).

- Region preparation session: [unknown_pre_main_06-92a803b8](../../research/regions/unknown_pre_main_06-92a803b8/report.md).

- Region preparation session: [unknown_game_or_lib_1_1-a83df1d0](../../research/regions/unknown_game_or_lib_1_1-a83df1d0/report.md).

- Region preparation session: [unknown_game_or_lib_1_1-154e2f83](../../research/regions/unknown_game_or_lib_1_1-154e2f83/report.md).

- Region preparation session: [unknown_pre_main_00_0-e80021a7](../../research/regions/unknown_pre_main_00_0-e80021a7/report.md).

- Region preparation session: [unknown_pre_main_02_0-b859135c](../../research/regions/unknown_pre_main_02_0-b859135c/report.md).

- Region preparation session: [unknown_pre_main_05_2-3e54a2f9](../../research/regions/unknown_pre_main_05_2-3e54a2f9/report.md).

- Region preparation session: [unknown_pre_main_04_1-c8901159](../../research/regions/unknown_pre_main_04_1-c8901159/report.md).

- Region preparation session: [unknown_game_or_lib_1_2_0-49a11a06](../../research/regions/unknown_game_or_lib_1_2_0-49a11a06/report.md).

- Region preparation session: [unknown_pre_main_01_0-60293fb0](../../research/regions/unknown_pre_main_01_0-60293fb0/report.md).

- Region preparation session: [unknown_pre_main_03_0-36b6fabb](../../research/regions/unknown_pre_main_03_0-36b6fabb/report.md).

- Region preparation session: [unknown_game_or_lib_1_2_2-32940c5c](../../research/regions/unknown_game_or_lib_1_2_2-32940c5c/report.md).

- Region preparation session: [unknown_pre_main_01_1-5423c215](../../research/regions/unknown_pre_main_01_1-5423c215/report.md).

- Region preparation session: [unknown_pre_main_03_1-0c101f22](../../research/regions/unknown_pre_main_03_1-0c101f22/report.md).

- Region preparation session: [unknown_game_or_lib_0_1_0-cec1742f](../../research/regions/unknown_game_or_lib_0_1_0-cec1742f/report.md).

- Region preparation session: [unknown_pre_main_07-cd8a8618](../../research/regions/unknown_pre_main_07-cd8a8618/report.md).

- Region preparation session: [unknown_pre_main_02_1-27575192](../../research/regions/unknown_pre_main_02_1-27575192/report.md).

- Region preparation session: [unknown_pre_main_05_0-ab53ffd0](../../research/regions/unknown_pre_main_05_0-ab53ffd0/report.md).

- Region preparation session: [unknown_game_or_lib_0_0_1-72e94f2f](../../research/regions/unknown_game_or_lib_0_0_1-72e94f2f/report.md).

- Region preparation session: [unknown_game_systems_0-34d66079](../../research/regions/unknown_game_systems_0-34d66079/report.md).

- Region preparation session: [unknown_game_systems_1-fe874a92](../../research/regions/unknown_game_systems_1-fe874a92/report.md).

- Region preparation session: [unknown_game_or_lib_1_0-ed17be86](../../research/regions/unknown_game_or_lib_1_0-ed17be86/report.md).

- Region preparation session: [unknown_game_or_lib_0_1_1-98af5546](../../research/regions/unknown_game_or_lib_0_1_1-98af5546/report.md).

- Identified tiny game support: [quantized vertex transforms, screen ripple fast casts, and scripted entity layout](../../research/regions/tiny-game-support/report.md). Naming is separate from factory admission and C completion.

- Region preparation session: [game_scripted_entity_layout-e90d3e14](../../research/regions/game_scripted_entity_layout-e90d3e14/report.md).

- Region preparation session: [dolphin_si_dvd-3ce0b366](../../research/regions/dolphin_si_dvd-3ce0b366/report.md).

- Region preparation session: [runtime_msl-2b04b425](../../research/regions/runtime_msl-2b04b425/report.md).

- Region preparation session: [game_screen_ripple_fastcast-73d164cf](../../research/regions/game_screen_ripple_fastcast-73d164cf/report.md).
