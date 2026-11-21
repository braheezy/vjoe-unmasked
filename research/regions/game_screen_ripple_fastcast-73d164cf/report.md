# Screen ripple fast-cast updater: identification and factory admission

Propose admitting **one function / 1,208 bytes** to the pinned game C lane, retaining the existing unit and its complete text interval. The cleaned standalone probe matches **all 1,208 linked bytes**, including the quantized conversion, with **ProDG 3.9.3 `-c -O3`**. This resolves this function's earlier source-support deferral. Admission is proposed for independent review; no split, scaffold, C replacement, compiler decision or queue change has been applied.

| Text owner | Start inclusive | End exclusive | Functions | Responsibility | Category / confidence | Disposition |
|---|---|---|---:|---|---|---|
| `game/screen_ripple_fastcast` | `0x801AA158` | `0x801AA610` | 1 | Advance a screen ripple grid and produce a tiled, quantized two-channel distortion field | `game_c` / high | `factory_ready: true`; probe `fn_801AA158` |

The sole function is `fn_801AA158`, size `0x4B8`. Its useful descriptive name is **screen_ripple_grid_update**. This and the existing unit name are reconstructed responsibilities, not recovered original identifiers or filenames. Keep the canonical address-based symbol unchanged. There is no unknown remainder or defensible interior function boundary.

[proposal.json](proposal.json) and [proposal.splits.txt](proposal.splits.txt) retain exactly the requested text ownership. All data ownership remains unchanged, including constants in `unknown/game_or_lib_2_1`. [proof.json](proof.json) records the exact compiler receipt; [validation.json](validation.json) records coverage, hashes and plan validation.

## Sources and verification limits

Read `AGENTS.md`, `research.md`, the identification skill and the latest canonical shared journal through `python3 tools/decomp_journal.py show`. Relevant previous decisions are [the original screen-effect investigation](../unknown_game_or_lib_2_1-d3b90561/report.md), [the preceding screen-effect family](../unknown_game_or_lib_2_0-2e78ecab/report.md), and [the applied descriptive renaming](../tiny-game-support/report.md). The latter already identifies game ownership while explicitly deferring supported C admission. Those reports guide this investigation; current original instructions and data were rechecked.

Primary inputs are the current symbol/split maps, original split assembly/objects and `out/P-GVJE/sys/main.dol`, SHA1 **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`**. The scoped original-body SHA256 is **`1ab30cbd5e3bef9d75a40d7f2d7eb78decbeac878d3ce71417e2072a82c949a5`**. Every scoped instruction and 12 complete related/neighbor bodies were checked against the DOL, for 13 saved bodies total. No Ghidra names, external donor identity or PS2 labels were used.

[analyze.py](analyze.py) scans only **current split owners**: old generated assembly files can remain in the shared build tree, so a blind recursive assembly scan produced duplicate stale owners and was rejected by coverage validation. [evidence.py](evidence.py) decodes actual callback entries, typed constants and saved bodies. Generated inventories/disassembly live in `artifacts/`; the durable decision, generators, source/header and compact receipts are outside that generated directory.

Static scans found zero direct branch/call sites to the scoped entry and one aligned initialized pointer to it, at `0x8024AB30`. They found three direct outgoing calls, 13 referenced symbol bases, and no in-function indirect call. This does not exhaust computed/interior pointers or indirectly accessed asset strings.

## Observations: callers, state and neighboring boundaries

`fn_801A910C` dispatches the 26-entry update table at `0x8024AB1C`. At `0x801A9158` it loads the selected function address; `0x801A915C/0x801A9160` install LR and call through it. `r3` carries the signed-short loop index, ranging 0–25. **Slot 5 at `0x8024AB30` contains `0x801AA158`.** This is a flat indexed callback, with an integer selector rather than an observed object pointer or vtable dispatch.

The corresponding final drawing table is at `0x8024AC54`; its slot 5 at `0x8024AC68` contains `fn_801AA610`. The dispatcher `fn_801A92C8` passes the index and invokes the selected entry at `0x801A931C`. The complete draw body sets width 64 and texture pointer `state+0x21A0`, captures the screen, and calls common compositor `fn_801A9614` with its indirect-field option `0x10`. In that helper, `0x801A9820..0x801A9858` read the width and field pointer, flush `width*width*2` bytes through `0x801BEECC`, and initialize a texture from the buffer with numeric format 3. This directly connects the updater's output to screen composition, without identifying an original effect name from table proximity alone.

`fn_801A8EF0` establishes `lbl_80338248 = lbl_803381B0 + 0xDF20` at `0x801A8EF0..0x801A8EFC`. The resetter `fn_801A9400` establishes the same state pointer, initializes six 8,192-byte two-channel banks with byte 128, and zeroes three 4,096-float banks from `state+0xC1A0`. At `0x801A94D4/0x801A94D8` it initializes the current-grid pointer at `state+0x181A0` to `state+0xC1A0`. This updater alternates the first two float banks; the third is initialized but not selected by this body.

| Address | Evidence on both sides | Boundary decision |
|---|---|---|
| `0x801AA158` | Preceding `fn_801AA0D0` is a 136-byte capture/composition callback returning at `0x801AA154`. The scoped entry starts its own 128-byte stack frame and wave update. | Retain the actual function boundary. Its earlier admission-support distinction is now resolved by a full probe; this is still not a recovered source-file boundary. |
| `0x801AA610` | Scoped epilogue returns at `0x801AA60C`. Following `fn_801AA610` begins a separate 148-byte drawing callback and consumes this updater's exact state/field. | Retain the end-exclusive function boundary. Update/draw coupling explains the cross-unit references; it does not justify moving existing neighboring source/history. |

Merging these callbacks into the existing neighboring screen units would need a separate source/history migration. Splitting the GQR sequence into a new unit would bisect the only function. Neither is necessary for admission.

## Observations: complete scoped behavior

The entire 302-instruction body was inspected, including its large loops and both branches of initialization and buffer selection.

| Instruction interval | Observed behavior |
|---|---|
| `0x801AA158..0x801AA1C4` | Save registers/CR, set width 64 and output pointer `state+0x21A0`, test a rising effect bit using context words `+0xA9C` and `+0xAA0`. |
| `0x801AA1C4..0x801AA2FC` | On that edge, obtain a supplied screen-space vector or copy actor position `0x802C6280+0x60`, add linked model `+0x64` to its Y component, project/clamp it, and inject 180.0f into the current float grid. |
| `0x801AA2FC..0x801AA338` | Alternate current between banks at `state+0xC1A0` and `state+0x101A0`; keep the previous current as the source and the other bank as the destination. |
| `0x801AA338..0x801AA490` | Sweep all 64×64 cells, summing available cardinal neighbors with boundary checks, then damping and storing the new value in the destination bank. |
| `0x801AA490..0x801AA4C0` | Initialize GQR2–GQR5 to `0x00040004`, `0x00050005`, `0x00060006`, `0x00070007`. The actual special-register writes are at `0x801AA498`, `0x801AA4A4`, `0x801AA4B0`, `0x801AA4BC`. |
| `0x801AA4C0..0x801AA5E8` | Sweep the new grid, calculate a 4×4-tiled output address, call scalar math, map the result around 128, quantize one byte with `psq_st` at `0x801AA590`, and store that same byte to both output channels. |
| `0x801AA5E8..0x801AA610` | Restore saved GPRs/FPRs, CR4 and LR, then return. GQR2–GQR5 are not restored, matching their persistent side effects in the original. |

The update is, in observed arithmetic order:

```
new = (sum_available_cardinal_neighbors(source) * 0.5f - old_destination)
new = new * 99.0f / 100.0f
if (fabs((double)new) <= 0.5) new = new * 0.5f
```

The fused multiply/subtract and single-precision operations are retained by the exact probe. The small-amplitude condition uses a **double** 0.5 comparison literal, distinct from the float 0.5 multiplier. Input projection scales both X and Y by `1/512` times 64 and converts through signed shorts before indexing. Do not silently substitute a 448 divisor for Y.

For output cell `(x,y)`, the observed byte offset is:

```
2 * ((y / 4) * (4 * width) + (x / 4) * 16 + (y % 4) * 4 + x % 4)
```

At width 64 this covers 4,096 two-byte cells in 4×4 tiles. Retain the hardware conversion; a scalar byte cast is not a proof of its behavior.

### Callees and ABI

All three direct call sites were traced into their bodies:

| Call site → callee | Evidence / declaration used in probe |
|---|---|
| `0x801AA25C` → `fn_8019D768` (`0x8019D768..0x8019D8A4`) | Loads vector components through input `r3`, uses game matrices/view state and GX projection, writes output through `r4`. Probe uses `void(float *, float *)`; the stack copy is not taken as evidence for a by-value struct ABI. |
| `0x801AA264` → `fn_8019D8A4` (`0x8019D8A4..0x8019D93C`) | Clamps the first two floats against zero and context dimensions at `+0xAC/+0xB0`. Probe uses `void(float *)`. |
| `0x801AA588` → `func_801B5D1C` (`0x801B5D1C..0x801B5DF8`) | Single-float input/result in `f1`; bit-range checks, argument reduction, quadrant selection and polynomial kernels. Probe preserves `float(float)` and the canonical symbol. Calling runtime math does not make this updater runtime code. |

### Constants, strings and data ownership

Every referenced initialized data base is a numeric literal. Other references are the game context pointer, screen-state pointer and global actor. No assertion, source pathname, debug string or SDK banner is directly referenced by this body. String-table adjacency supplies no source filename.

| Original address | Type/value | Referencing instructions / use |
|---|---|---|
| `0x8020DD8C` | float `1/512` | `0x801AA288`: injection coordinate scaling |
| `0x8020DD90` | double `2^52 + 2^31` | `0x801AA27C`: integer-to-float bias sequence |
| `0x8020DD98` | float `180` | `0x801AA2C0`: injected amplitude; `0x801AA4F0`: angle divisor |
| `0x8020DD9C` | float `0` | `0x801AA35C`: initial neighbor sum |
| `0x8020DDA0` | float `0.5` | `0x801AA36C`: wave scale and small-amplitude damping |
| `0x8020DDA4` | float `99` | address `0x801AA360`, load `0x801AA394`: damping numerator |
| `0x8020DDA8` | float `100` | address `0x801AA370`, load `0x801AA398`: damping divisor |
| `0x8020DDB0` | double `0.5` | address `0x801AA374`, load `0x801AA3A0`: absolute-amplitude threshold |
| `0x8020DDB8` | float π (`0x40490FDB`) | `0x801AA4EC`: math argument scaling |
| `0x8020DDBC` | float `128` | `0x801AA4F8`: output scale and center |

These constants strongly associate with the function by direct references, but this session proposes **no data split**. Preserve the existing anonymous `.rodata` owner and shared `.sbss` / actor `.bss` ownership. The current original split object has text only; ordinary probe relocation resolved referenced literals through their existing data owner.

## Hypotheses and confidence

**High-confidence responsibility:** game screen ripple/distortion update. This follows the fully traced effect callback, actor/context integration, two-grid wave recurrence, tiled field producer and exact draw consumer. Ordinary C records, loops, flat callbacks and direct calls suffice; no constructor, exception, RTTI or class/vtable machinery appears. Absence alone would not establish language, but the complete exact C probe now supports compatibility independently.

**Inferred math identity:** `func_801B5D1C` is sine-like, very likely a scalar `sinf` wrapper. Its small-argument kernel `0x801B6538` has an odd polynomial returning X for tiny X; the alternate kernel `0x801B6450` has the complementary even-polynomial shape, with quadrant-dependent sign selection in the wrapper. This is an assembly-derived inference, not a recovered symbol or a donor-source comparison. Preserve the actual call ABI/name regardless.

**Unrecovered:** original source filename, original effect/function/type names, exact artistic effect name, historical compiler release, and whether the hardware blocks originally came from a game wrapper or an adapted platform header. No SDK/middleware implementation identity was established for the scoped function. Hardware instructions inside a game callback do not by themselves establish library provenance.

## Exact compiler evidence and source-support limits

The qualifying cleaned receipt is experiment **`488b65db0abf4f3794db00dae1cb7c49`**, preserved at [probes/fn_801AA158/result.json](probes/fn_801AA158/result.json). Expected and relocated actual sizes are `0x4B8`, mismatched bytes **0**, and both SHA256 values equal the original-body hash above. The first exact source was experiment `4b5e7807e887487086da80d122dd9bde`; comments, names and a more precise texture-buffer prefix were then cleaned up and freshly rechecked. The fixed compiler configuration and original-byte oracle were unchanged.

This is **289 instructions generated from C, plus 13 instructions of essential hardware inline assembly**: the 12-instruction GQR initialization block and one quantized store. No prologue, epilogue, branch, address calculation or floating-point recurrence is copied as assembly, and no `.long` instruction words are used. This is a nontrivial full-function compiler probe, not an easy leaf or an assembly re-encoding of the whole function.

The GNU hardware setup declares `r3` clobbered. The `psq_st` block declares its one-byte memory output, float input and non-r0 base-register input. Both hardware blocks are volatile and the final linked instructions retain their original ordering. These forms compile and relocate through the existing C tool path; no compiler/assembler adapter edit is proposed for this specific function. Independent review must still assess the inline constraints and persistent GQR effects.

A separate empty `+r` constraint on the short Y remainder emits **zero instructions**, preserving scalar tile-index scheduling. It is a measured source-lifetime hint, not recovered original source. Initial all-literal source hit the strict mapper's unsupported indirect-load padding case: 100.0f followed by alignment before a double was interpreted as an eight-byte extent. Referencing the original float 0.5 at `lbl_8020DDA0` through an incomplete external const array changes the compiler pool layout while preserving every original load. The normal literal byte/uniqueness checks remain active; no expected operand was copied or masked. Details and failed/exact experiments remain in the scratch notes and bounded grid receipts.

The result proves compatibility with the selected compiler/version/flags for **this function**. It does not identify the exact historical ProDG release, establish a project-wide toolchain, or admit unrelated paired-single assembly, SDK wrappers or runtime veneers.

## Application plan and remaining work

1. Independently recompile the preserved standalone `scratch/game/screen_ripple_fastcast/fn_801AA158.c` and `.h` with `python3 tools/decomp_function.py try game/screen_ripple_fastcast fn_801AA158`. Require exact full-function equality again.
2. Review the callback/float-pointer ABI, reconstructed offsets, hardware assembly constraints, GQR side effects, and whole-region coverage. There are no other scoped functions from which to extrapolate language/compiler assumptions.
3. If approved and canonical claims are idle, retain this unit name and text interval, preserve all data owners and symbol identities, and let the harness create the missing INCLUDE_ASM scaffold/snippet and sync its one-function factory inventory. This report does not promote the probe into canonical C.
4. Let the harness perform its required baseline/changed native full-DOL comparisons and original checksum validation. Existing neighboring source/history and compiler profiles remain preserved.

Specific remaining research is original naming/header provenance and stronger upstream identity for the scalar math helper; neither changes the measured admission evidence. No unresolved adapter or compiler blocker remains for the complete scoped function, subject to independent review accepting the evidenced narrow inline-hardware form.

No `init`, promotion, Ninja/full build, download, commit, nested agent or canonical edit was run. Only this session's report/proposal/generators/receipts and probe scratch were edited; ordinary `try` produced its own temporary compiler/experiment outputs. The skill's general research-index update is superseded by the explicit session-only edit scope. The journal was read; no generally new finding beyond this unit's evidence warranted a canonical append.

## Factory preparation

{
  "final_check": "proposal preserved",
  "new_functions": 0,
  "new_units": [],
  "unprepared_functions": 0,
  "timings_seconds": {
    "starting": 0.182,
    "researching region": 1865.48,
    "checking compiler compatibility": 15.065,
    "reviewing region proposal": 110.183
  },
  "report": "research/regions/game_screen_ripple_fastcast-73d164cf/report.md",
  "usage": {
    "input_tokens": 8686729,
    "cached_input_tokens": 8488320,
    "cache_write_input_tokens": 0,
    "output_tokens": 39634,
    "reasoning_output_tokens": 16870
  },
  "stopped": true
}
