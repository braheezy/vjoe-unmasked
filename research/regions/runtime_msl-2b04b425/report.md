# runtime/msl: identification and factory admission plan

**Decision: propose five coarse text units; admit zero functions in this session.**
The first two functions are game actor helpers. A supplemental ProDG 3.9.3
`-c -O3` diagnostic reproduces all **116 linked bytes** of `func_801B02C4`.
However, the required ordinary scratch command and the harness's independent
recheck refuse the original `runtime/msl` container because it has no assigned
compiler profile. This is a concrete admission-tooling blocker, not evidence
against the game identity. All five segments therefore have
`factory_ready: false`; the two game helpers are the first candidates for a
separate, narrow unblock task.

The rest is debug-monitor/host I/O support, scalar math, C-library/ABI support,
and Dolphin processor/OS initialization. The old `msl` label does not establish
MSL identity, a uniform compiler, or an original source file. The proposed names
are **reconstructed responsibility names**, except for individually discussed
SDK/source-family correspondences. No canonical symbol is renamed.

Status: **research and proposal only**. No splits, source, manifest, queue,
compiler decisions, original inputs, installed tools, or shared build outputs
were edited. No Ninja/full build, download of tools, promotion, commit, or nested
agent was run. Review and any application remain with the harness.

## Scope, prior evidence and reproducibility

Requested `.text`: **[0x801B02AC, 0x801BD9E0)**, **55,092 bytes** (`0xD734`).
The canonical map supplies **211 nonempty sized functions**, plus a
size-unspecified function label at `0x801BC720`. Its generated zero size is not an
established function extent. Sized functions occupy 53,900 bytes; the other
1,192 bytes include executable label entries, exception bridges, alignment and
the terminal trap/return interval. They are all retained in the proposal.

Read before classification:

- Repository `AGENTS.md`, `research.md`, the identification skill, and the latest
  canonical journal via `python3 tools/decomp_journal.py show`.
- [Scripted entity layout research](../game_scripted_entity_layout-e90d3e14/report.md):
  the preceding game routine calls the two actor helpers; its exact 3,352-byte
  ProDG proof does not classify the rest of this container.
- [Small identified support regions](../tiny-game-support/report.md): explicitly
  warned that the old runtime boundary contained actor setters.
- [MKDD comparison](../../sdk/mkdd-comparison/README.md),
  `functions.jsonl` and provenance: established individual PPCArch byte
  correspondences and a pattern-only OS callback candidate.
- Relevant journal limits: an empty body does not establish its ABI; the
  `memset_like` alias finding establishes a caller binding, not this library's
  compiler.

[evidence.py](evidence.py) reads the original DOL, current symbols and existing
split assembly. Every one of the **13,773 original four-byte words** in scope
was checked against the DOL. SHA1:
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The inventory is not based solely on
the supplied function list or convenient generated `gap_` labels.

The local [complete function map](artifacts/function-map.md) annotates all 211
sized functions. Its durable annotations/generator are
[function_notes.py](function_notes.py). Generated disassembly, references and
large tables stay in `artifacts/`; preserve the generators, this report, proposal,
compact [verification receipt](verification.json),
[source comparison receipt](source-comparison.json), and probe C/header/notes.

Reproduction from this isolated workspace, with original inputs installed:

```sh
PYTHONDONTWRITEBYTECODE=1 python3 research/regions/runtime_msl-2b04b425/evidence.py
PYTHONDONTWRITEBYTECODE=1 python3 research/regions/runtime_msl-2b04b425/function_notes.py
PYTHONDONTWRITEBYTECODE=1 python3 research/regions/runtime_msl-2b04b425/source_comparison.py
PYTHONDONTWRITEBYTECODE=1 python3 research/regions/runtime_msl-2b04b425/validate.py
```

Source comparison uses the existing `/work/scratch/mkdd-sdk-comparison/upstream`
snapshot; its selected files have individual hashes in the compact receipt.
No new library build was performed. Original disassembly remains authoritative.
No Ghidra connection or runtime execution trace was used.

### Analysis limits

`artifacts/incoming.json` includes symbolic instruction references from **current
split units only**. Stale renamed `.s` files also exist in the shared assembly
directory and were excluded; otherwise the actor caller would be counted twice.
`branches.json` additionally decodes actual relative/absolute branch words,
including branches printed as numeric section offsets. Nine selected neighboring
caller/callee bodies were also independently checked against the DOL; see
`artifacts/neighbors.json`. `pointers.json` scans
aligned original data words for pointers into the whole region, including
interior/non-function entries. The 48 found pointers are evidence candidates,
not automatically all callbacks.

The scans do not recover every computed pointer, aggregate-base access,
indirect call, runtime patch target or dynamically selected string. Materialized
addresses in handwritten code were inspected separately. Printable bytes in
float constants are not strings; only meaningful referenced text is cited here.
Negative absence of C++ features is not a language/compiler proof.

## Proposed division

All ranges are start-inclusive/end-exclusive and all internal boundaries are
sized canonical function starts. Counts exclude the size-unspecified trap label.
No proposed unit collides with another existing unit.

| Proposed text owner | Range | Bytes | Functions | Category / confidence | Disposition |
|---|---|---:|---:|---|---|
| `game/actor_presentation_parameters` | `0x801B02AC..0x801B0340` | 148 | 2 | game C / high | Exact supplemental 116-byte diagnostic; required original-unit gate blocked |
| `runtime/debug_monitor_support` | `0x801B0340..0x801B40E4` | 15,780 | 123 | runtime / high | Debug monitor and host I/O, with an explicit ABI-helper island; C/assembly/profile work needed |
| `runtime/scalar_math` | `0x801B40E4..0x801B7E38` | 15,700 | 29 | runtime / high | fdlibm-family scalar math; source/version/compiler work needed |
| `runtime/c_library_support` | `0x801B7E38..0x801BD618` | 22,496 | 31 | runtime / high | Reentrant stdio, strings, sort, locale, startup and multiword arithmetic; runtime profile needed |
| `dolphin/processor_os_startup` | `0x801BD618..0x801BD9E0` | 968 | 26 | SDK / high | Privileged/paired assembly and OS helpers; separate SDK handling needed |

The confidence refers to responsibility/category and these coarse cuts, not a
claim that every original filename, source spelling or compiler is recovered.
No code needs an anonymous gameplay remainder to disguise uncertainty: the
remaining uncertainty is explicitly source provenance, ABI, toolchain and adapter
support within known runtime responsibilities.

## 1. Actor presentation parameters

**Observations.** `func_801B02AC` (24 bytes) returns for null, otherwise writes
`f3` to actor `+0xB0`, `f1` to `+0xA8`, and `f2` to `+0xAC`. The caller prepares
three floating arguments. Its short body cannot independently identify a
compiler family.

`func_801B02C4` (116 bytes) returns for null, then initializes two floats at
actor `+0x138/+0x13C` to 4096 and 0.1, actor `+0x88/+0x98` to 125 and 3,
computes `256-x` and `224-y` into `+0x230/+0x234`, and ORs `+0x22C` with
`0x40000`. At `0x801B02D8` it forms the embedded record base `actor+0x114`,
whose `+0x24/+0x28` fields produce the first two stores.

The six float literals at `0x8020E138..0x8020E150` have direct loads at
`0x801B02D4/02DC/02F4/0300/0310/0318`. They belong to the preceding coarse
rodata owner and stay there. The numeric meanings of these fields remain
unrecovered; names such as "physics speed" or an original filename are not
claimed.

The preceding `fn_801AF594` has **23 direct calls** to `02C4`, including
`0x801AF998`, `0x801AF9E4`, `0x801B0254` and `0x801B0280`, and **12 calls**
to `02AC`, including `0x801AF9F8` and `0x801B0204`. It obtains actor pointers
through game allocation, selects resource/vector tables, and lays out a stage
presentation. The earlier report has a nontrivial exact ProDG proof for that
caller. The helpers' actual actor offsets, scalar argument ABI, fixed game
constants and this caller establish game responsibility independently of the
container name.

**Measured compiler evidence.** The retained candidate uses a real contained
`RegionParameters` member at `+0x114`, then ordinary independent field stores.
It has no inline assembly or volatile barriers. A supplemental diagnostic using
unchanged pinned ProDG 3.9.3 `-c -O3` and the existing original-object relocation
routine matches **116/116 bytes**, zero differences. Target and actual SHA256:
`2a4f84985958d6824f1bee0dcb36ee31ee3ebdb207eb76217c5dc67ac16263ef`.

Durable [candidate/header/notes](probes/func_801B02C4/),
[diagnostic receipt](probes/func_801B02C4/diagnostic-result.json), and
[reproducer](probe.py) are saved. The initial direct-field source emitted 112
bytes; the embedded pointer and ten bounded statement-order variants recovered
the exact 116-byte shape. This is measured compatibility, not unique historical
ProDG-version identification. The caller and second helper's inspected
procedural actor behavior provide the additional language/context evidence.

**Admission blocker.** The specifically requested command was run, and rerun
with the final candidate:

```text
python3 tools/decomp_function.py try runtime/msl func_801B02C4
error: runtime/msl: no compiler profile assigned; classify this library unit first
```

[Required-command log](probes/func_801B02C4/required-try.log).
`tools/compiler_config.py:compiler_settings` rejects unassigned `runtime/`
units before compilation; `harness/region_session.py` repeats that same
original-unit command for ready segments. The supplemental diagnostic deliberately
selects the unmodified game C settings as a hypothesis while reading the real
runtime/msl original object. It is **not an ordinary scratch experiment or a
substitute for the mandatory harness proof**. No profile/configuration/tool was
patched. Admission remains false.

**Next task.** Add separately reviewed support for a region probe's selected
hypothesis/profile to differ from its original mixed container, using the same
original-byte/relocation checks for research and independent recheck. Alternatively,
a separately authorized ownership-only migration of these two helpers can make
their new game unit addressable by ordinary `try`. Do not assign this entire
mixed runtime container to ProDG. Then rerun the final candidate through the
ordinary required gate, review both actor ABIs/record offsets, and allow normal
harness scaffolding and full-DOL verification. A merge into the already existing
`game/scripted_entity_layout` is not this automatic workflow's scope.

## 2. Debug monitor, host I/O and interleaved ABI support

**Observations.** The monitor is initialized from startup: `__start` calls
`0x801B051C` at `0x8000319C`. It uses fixed context `0x8030E2A0`, transports
through a seven-callback record copied to context `+0x694`, and keeps command
packets at context `+0x700`. Initialization selects tables at `0x8024AD30`,
`0x8024AD4C` and `0x8024AD68`. The last table contains entries
`2700/2854/289C/2924/2AE0/2C78/2C7C`; the first two point outside this scope.
This is selectable host transport, not a game-entity dispatch table.

At `0x801B0340` a word/byte copy uses caller-supplied monitor `r31` and toggles
context `+0x6EC`. The exception bridge at `0x801B1C64` checks the same flag and
redirects SRR0 to `0x801B03B8`, which clears it and returns failure. Treating
this as ordinary `memcpy` would lose its fault protocol and nonstandard entry
ABI. The unguarded `0x801B89C8` copy later in this region is a separate routine.

`0x801B0780` polls a callback, reads at most `0x8008` bytes, checks command byte
`<20`, and loads the function pointer from `0x8024ADA0` at
`0x801B0848..0858`. Direct error-string references include:

| Referencing instructions | String address | Meaning |
|---|---|---|
| `0x801B04E8/04EC` | `0x8024ADF8` | Interrupt mode enabled |
| `0x801B07D0/07D4` | `0x8024AE0C` | Command read error |
| `0x801B0810/0814` | `0x8024AE25` | Bad command |
| `0x801B086C/0870` and several `23B0` paths | `0x8024AE82` | Communications error |
| `0x801B1BA0/1BA4` | `0x8024AE5C` | Cannot patch exception vector |
| `0x801B2680/2684` | `0x8024AF71` | File server unavailable outside debug mode |
| `0x801B3F24/3F28` | `0x8020E158` | Unknown DVD command |

The otherwise unlabeled dispatcher at `0x801B189C` also constructs
`0x8024AE45` at **`0x801B197C/1980`**: `snPause() :  Stopped.`. Its raw branch
at `0x801B1990` resolves to canonical `debug_printf` at `0x801BFC64`, despite
numeric section-offset rendering in generated asm. This is an actual text xref,
not an attribution based on a neighboring string. It supports an **SN/ProDG
monitor provenance hypothesis**. No specific SN library filename/release or
complete donor identity is established; it was not matched to MetroTRK sources.

**Large/control handlers.** `0x801B2010` (920 bytes) extracts PowerPC primary
opcode bits, extended opcodes, register numbers and addressing fields from the
saved instruction and computes watched memory accesses. It is a debugger
instruction decoder. `1130/12F0/14B0`, the unlisted exception bridges, and
`1CBC/1D84/1EAC` save/restore GPRs, FPRs, paired registers, SRRs, HID/BAT/segment
registers and OSContext state, often returning with `rfi` rather than a C return.

`0x801B25B0` writes command numbers **16..27** into the first words of twelve
veneer entries `0x801B26A0,26A8,...,26F8`. Their original bodies branch to the
unavailable-file-server diagnostic; alternating companion entries return.
This is runtime text patching into trap encodings. The adjacent four-byte
bodies neither establish C ABI nor justify factory admission.

`2700..3124` implement the EXI host link. Initialization compares an assembled
**`0x534E444C` / `SNDL`** handshake at `0x801B27F0..27FC`. The low-level helpers
select/deselect EXI via `0xCC006828`, wait on `0xCC006834`, and exchange
byte/word values through `0xCC006838`. `2924` and `2AE0` are large receive/send
protocol implementations using cache helpers. `3284..3A44` manage shared transfer
cursors/counts and `0x400`-byte chunks; `353C` (388 bytes) drains/completes
pending operations and `3894` is the monitor interrupt callback.

`3AB4..40E4` contain DVD interception. `3AB4/3AD4` clear/arm DABR;
`3FAC` installs handler `3C64` through the external OS exception service.
`3D18` (628 bytes) decodes the trapped instruction/effective address against
DVD MMIO `0xCC00601C`, snapshots controller registers, dispatches command classes
such as inquiry/read/status, and reports the directly referenced unknown-command
message. `4028` returns/toggles encoded interception flags. These paths reuse
monitor and host globals, which argues against cutting them into unrelated
SDK/game units merely because they access DVD hardware.

**Explicit support island.** `3124..3284` prevents claiming that this whole
coarse segment is one original debugger file. `3124` converts double to unsigned
32-bit with a `2^31` split. Seven four-byte veneers `316C..3188` tail-branch to
64-bit shifts/division/remainders in the later C-runtime group. `3188` (244
bytes) extracts EABI variadic arguments using counters at `+0/+1`, overflow
pointer `+4`, save area `+8`, FPR area offset 32 and alignment rules. It has an
extra type-4 path aligning storage to 16 bytes. The existing MKDD runtime
`__va_arg.c` has closely corresponding GPR/FPR logic but **lacks that path**;
this is not exact donor-source proof. `327C` returns -1 and is used by monitor
protocol handling. We keep this small, known-runtime island in the broad support
unit instead of inventing several original object files.

**Disposition and next steps.** Runtime, factory false. Recover a versioned SN
monitor/host-I/O reference and classify C versus handwritten assembly per source;
preserve exception entry labels, nonstandard registers, text-patch sites and
indirect callback ABIs. Reconstruct safe original function extents for the
executable generated-gap entries before a source importer can own them. Verify
the variadic/numeric island independently; monitor provenance cannot assign its
compiler. An assembly-capable adapter is required for the privileged and paired
state handlers. No selected compiler is changed here.

## 3. Scalar math library

**Observations.** The group has no actor or monitor context. It operates on
floating arguments, IEEE sign/exponent/fraction fields and coefficient tables.
Useful semantic identities across all 29 bodies are in the function map:

- `40E4`: binary64 asin; `4340`: atan2; `45C0`: pow; `4DD8`: software sqrt;
  `503C`: atan; `527C/5398`: cosine/sine wrappers; `535C`: fabs.
- `5478`: **binary32 acos**, not an assumed float asin companion: at
  `0x801B54AC..54C4`, magnitude one returns 0 for positive input and pi for
  negative input. Small input returns pi/2 at `54F4`; larger cases use half-angle
  square root and the shared rational polynomial.
- `56C8/5900/5A0C/5C1C/5CF8/5D1C`: binary32 atan2, sqrt, atan, cosine, fabs,
  sine behaviors.
- `5DF8/7CE8`: double/float exponent scaling; `6934/7E04`: sign transfer;
  `7218/7C10`: double/float floor.
- `5F4C/6040/60EC` and `6450/6538/65E4`: reduced cosine/sine kernels and
  pi/2 reduction; `698C/7384`: large-argument reduction cores.

The 2,072-byte `45C0` checks exponent zero, exceptional operands and exponent
parity for negative bases, approximates logarithms using constants including
split `1/log(2)`, then reconstructs/scales the result. `4DD8` performs normalized
bitwise square-root accumulation; it is not merely a hardware `fsqrt` wrapper.
The 2,188-byte kernels at `698C` and `7384` split the argument into respectively
24-bit and eight-bit chunks, multiply selected 2/pi table terms, manage carries
and precision/recomputation, and combine signed remainder parts. The first uses
precision table `0x80339098`; the second uses `0x80339110`.

**Source comparison.** [source-comparison.json](source-comparison.json) records
**32 selected binary64 constants**, each exactly present among the actual
referenced original objects, against existing pinned MKDD fdlibm sources:
13 from `e_asin.c` for `40E4`, six each from `k_cos.c` and `k_sin.c` for
`5F4C/6040`, and seven from `e_rem_pio2.c` for `60EC`. For example,
`40E4` loads pS/qS polynomial constants at `0x803378A0..0x803378E8` and split
pi/2 at `0x80337880/88`; `60EC` references the standard split pi/2 terms at
`0x80337BE0..0x80337C20` and 2/pi table `0x80338AC8`.
These constants plus control flow establish **fdlibm ancestry**, not a uniquely
MSL/Newlib library or original object name. Local MSL donor `e_asin.c` returns
its `NAN` macro where the original explicitly computes `(x-x)/(x-x)` at
`0x801B4158..415C`; source revisions/port adaptations matter.

Game callers, such as effects `0x800C441C` to `40E4`, and many scene/actor users
of `5398/5C1C/5D1C/5900`, are consumers of the math library. They do not transfer
game ownership to it. Conversely, float-to-text conversion in the next group
calls `7218`, demonstrating ordinary cross-boundary library reuse.

**Disposition and next steps.** Runtime, factory false. Obtain the matching
fdlibm port/revision, including the float acos and small-chunk reduction variants;
compare NaN/signed-zero/subnormal cases and compiler contraction/precision
behavior. Perform representative nontrivial runtime compiler probes under a
separately justified profile, including the large kernels, before assignment.
ProDG-like prologues and fused arithmetic are supporting observations, not a
measured compiler decision for these bodies. No game C probe elsewhere admits
this mathematical library.

## 4. C library, locale, startup and arithmetic support

**Observations.** `7E38` and `7EE4` save integer/FPR variadic arguments and
use reentrancy root **`0x80337D64`**. `7E38` selects the stdout-like stream
through root `+8`; `7EE4` builds a local string-stream record with flags
`0x208`, large remaining count, destination buffer and root at stream `+0x5C`,
then NUL-terminates after formatting. These support printf/sprintf-compatible
responsibilities. Game calls at `0x80008F14`, `0x8000902C`, and the main
initialization print sequence are clients of this service.

`7FBC` walks registered exit callback blocks at root `+0x148` backwards, calls
cleanup at `+0x3C`, then branches to the size-unspecified trap label at `BC720`.
Startup reaches this routine at `0x80003244`. `803C` (2,444 bytes) sorts generic
records through an indirect comparator in `r23`, chooses byte/word swaps from
alignment and element size, handles small counts by insertion, selects pivots,
partitions equal/less/greater elements and recurses at `0x801B899C`. Movie code
calls it at `0x800E8EFC/0x800E8FE8`; it is a qsort-compatible library, not movie
ownership.

`89C8` is a forward memcpy-compatible byte/word copy and `8A6C` is the audited
`memset_like` fill. `8B00/8BA8/8C2C` compare/copy/measure strings using
`0x80808080` and `0x01010101` zero-byte detection, with byte tails. `BF9C` is a
bounded byte search with a similar detector. `8C98` rounds a decimal digit string
and propagates carry; `8CF4` reverses a NUL-terminated string; `8D40` converts
signed integer values using alphabet `0x8024AFE8`. These distinct small helpers
were inspected rather than inferred from ordering.

`8DBC` (1,240 bytes) handles `Inf/-Inf/NaN/Ind` through direct xrefs at
`0x801B8E64..8E8C` to `0x8020E170/174/17C/180`, scales decimal output, calls
floor at `0x801B8EFC`, and uses the rounding/reversal/conversion helpers.
`936C` scans format conversions and selects the full engine for float-related
letters at `0x801B940C..9410`, otherwise the integer engine at `0x801B9430`.

The full engine **`9444`, 5,184 bytes**, and integer engine **`A95C`, 4,852
bytes**, contain flag/width/precision parsing, signed/unsigned multiword
conversion, strings/null strings, base alphabets and padding/output loops.
For example `0x801B97C8..97E8` accumulates decimal widths; `9804..981C`
recognizes a doubled length modifier; `9A54..9B18` chooses float formatting and
calls `8DBC`; `9B24..9BC0` handles count-storage argument forms. Actual xrefs:

| Engine | Referencing instructions | Data |
|---|---|---|
| `9444` | `0x801BA308/0x801BA30C` | `0x8020E208`: `bug in vfprintf: bad base` |
| `A95C` | `0x801BB6D8/0x801BB6DC` | `0x8020E298`: same diagnostic |
| `9444` | `0x801B9E28/9E30`, `0x801BA05C/A060` | lower/upper digit alphabets `0x8020E1D8/1F4` |
| `A95C` | `0x801BB1F8/B200`, `0x801BB42C/B430` | corresponding alphabets `0x8020E268/284` |
| `9444/A95C` | `0x801B9EA4/9EA8`, `0x801BB274/B278` | `(null)` strings `0x8020E1EC/27C` |

Their output adapters `9294/A884` buffer bytes through shared globals and call
out-of-scope `0x801F5600`. That wrapper calls `0x801F55B0`, whose file-descriptor path calls monitor
file-service veneer `0x801B26C8` at `0x801F55DC`; descriptors 1/2 instead
route through `0x801F5554`. This is a concrete library/monitor backend
relationship across the proposed groups. The floating engine
also uses out-of-scope numerical code `0x801F59AC`; `8DBC` uses `0x801F5620`.
Those are library-like bodies inside the current coarse `dolphin/gx` owner;
this report does not expand its scope or assign their ownership. Likewise,
SDK `debug_printf` at `0x801BFC64` eventually reaches this formatter through
external `0x801F6758`. Cross-container consumers do not make these engines GX
or OS implementations.

`BC50/BC5C` return locale numeric-format information. `BC80` (796 bytes)
decodes multibyte sequences, directly compares locale names at
`0x801BBCE4/BCE8` -> `0x8020E30C` (`C-SJIS`),
`0x801BBD44/BD48` -> `0x8020E314` (`C-EUCJP`), and
`0x801BBD9C/BDA0` -> `0x8020E31C` (`C-JIS`). It has state/error paths and
uses the string helpers. `C05C` walks the sentinel list at `0x801F6B60` in
reverse; `C0EC` invokes it once, reached from game main at `0x800E16B4`.
This is constructor/startup support and does not classify the containing game
code as C++.

`C124/C164/C728` implement double-word left/arithmetic-right/logical-right
shifts. The substantial `C1A4/C768/CC9C/D180` bodies implement signed division,
signed remainder, unsigned division and unsigned remainder. They normalize
operands, use leading-zero lookup tables, estimate quotients and correct them.
The two formatters call `D180` then `CC9C` for multiword decimal digits, e.g.
`0x801BA284/0x801BA2A4`. The earlier `316C..3184` veneers are explicit cross-boundary
aliases to this same support. Keeping these helpers with the C-library unit is a
coarse responsibility choice, not a claim of one original C file.

**Source-family hypothesis and limits.** The diagnostic/control structure is
present in [Newlib vfprintf source](https://chromium.googlesource.com/native_client/nacl-newlib/+/ae3c49ca6ea1e77e9292a255ef55c477c512f8c9/newlib/libc/stdio/vfprintf.c),
but also in [BSD-derived stdio](https://android.googlesource.com/platform/bionic/+/4bd97cee28dd815fff54fc97560be60d566c1fa5/libc/stdio/vfprintf.c).
The diagnostic alone is not unique. Reentrancy state, the legacy locale decoder
and paired formatters support a **Newlib-derived/SN-adapted library hypothesis**.
Historical [Newlib multibyte source](https://chromium.googlesource.com/external/github.com/zephyrproject-rtos/picolibc/+/e57c0627c395e397916c6c5157200825761326c5/newlib/libc/stdlib/mbtowc_r.c)
provides a concrete comparison for the locale/state machinery; newer source has
additional encodings and ABI differences. No historical release, exact donor
function source, or runtime compiler profile is proved here. This evidence does
not justify retaining a blanket MSL identification.

**Disposition and next steps.** Runtime, factory false. Find a versioned legacy
Newlib/SN port, recover `_reent`/FILE/variadic layouts and output-callback ABI,
then compare the complete formatting, float conversion and multibyte handlers.
Keep the `BC720` invalid-word/return terminal sequence intact and resolve its
platform exit contract rather than treating it as an empty C function. Recover
constructor-list semantics and each arithmetic helper's two-word ABI separately.
A matching game `memset` caller is not a supported runtime compiler assignment.

## 5. Dolphin processor and OS startup

**Observed and previously measured identities.** `D618..D72C` follows the
PPCArch primitive sequence: MSR, HID0, L2CR, decrementer, syscall synchronization,
halt, performance monitor, FPSCR, HID2/WPAR, speculation and FP-mode operations.
The compact source comparison rechecks **22 prior exact target hashes** against
fresh original-DOL-verified bodies: 21 raw equalities and one prior resolved-call
PPCDisableSpeculation equality. These are prior donor measurements, not new
compilations in this session. Most donor implementations are handwritten or
inline assembly, so equality does not identify a C compiler.

Existing pinned `libs/dolphin/os/OS.c` gives detailed structural correspondences:

| Address | Correspondence and actual callers |
|---|---|
| `0x801BD72C` | `__OSFPRInit`: enable FP in MSR, initialize paired registers when HID2 permits, initialize all scalar FPRs/FPSCR. Startup calls it at `0x80003470`. |
| `0x801BD854` | `OSGetConsoleType`: nullable BootInfo `+0x2C`, fallback `0x10000002`. SDK clients include `0x801C5180/0x801C684C`. |
| `0x801BD87C` | `ClearArena`: reset-code branch, reboot saved-region bounds at `0x812FDFF0/DFEC`, arena getters and zero fills preserving the saved span. Neighboring OSInit calls it at `0x801BDD44`. |
| `0x801BD9A4` | `InquiryCallback`: inspect command block `+0xC`, set low-memory `0x800030E6` to drive device code OR `0x8000`, or 1 on error. OSInit passes it at `0x801BDD88/BD8C`. |

The last callback had only a relocation-pattern candidate in prior discovery;
its structural correspondence is not upgraded here into fresh byte equality.
The arena/init functions similarly lack a fresh donor compiler proof in this
session. Source file hashes and comparison limits are saved in the receipt.

**Disposition and next steps.** SDK, factory false. Preserve privileged/paired
assembly, investigate SDK source revision and explicit compiler profile for the
few C functions, then use the SDK donor/import path with normal exact checks.
The preexisting SDK game-C-independent profile is not automatically assigned to
this new unit. A paired/privileged assembly adapter is needed for much of it.

## Boundaries and alternatives

| Boundary | Both sides and rationale | Limit / alternative |
|---|---|---|
| `0x801B02AC` | Preceding game layout ends at `0x801B02A8` and calls both actor helpers. | Requested left edge, **not** the true runtime start. Merging into the existing game unit would require separate migration. |
| `0x801B0340` | Actor setup returns at `0x801B0334`; eight zero bytes precede a protected monitor copy with nonstandard `r31` context/fault protocol. | High-confidence game/runtime transition; zeros corroborate but do not establish a source file. |
| `0x801B40E4` | `4028` finishes monitor/DVD control at `40E0`; next function is scalar asin with fdlibm constants and no host context. | High-confidence responsibility cut, not an asserted vendor/object boundary. |
| `0x801B7E38` | Float sign-transfer routine `7E04` ends at `7E34`; next body creates a variadic stdout call using reentrant FILE state. | Math/libc call relationships remain; a single library archive may contain both. |
| `0x801BD618` | Unsigned multiword remainder ends at `D614`; next instruction is MSR access beginning the donor-supported PPCArch sequence. | Strong runtime/SDK responsibility transition; no compiler claim from assembly equality. |
| `0x801BD9E0` | Inquiry callback returns at `D9DC`; the existing right neighbor is banner-bearing OSInit, which consumes these scoped helpers. | Requested right edge lies **within the wider OS component**, not an original OS source-file end. Keep the unique new unit instead of overwriting `dolphin/os_exi`. |

We considered a single retained MSL container and rejected its attribution: it
mixes game actors, trap-based monitor code, fdlibm ancestry, Newlib-like stdio,
and a supported Dolphin sequence. Finer splits around each standard math/string
routine, each monitor transport and the small `3124..3284` ABI island would
suggest original object identities without sufficient provenance. The five cuts
capture clear changes in responsibility while explicitly retaining that island.

### All bytes outside sized functions

| Range | Bytes | Observation / owner in proposal |
|---|---:|---|
| `0338..0340` | 8 | Zero alignment; actor helper unit |
| `0D04..0D20` | 28 | Reset/MMIO loop, command-table target `0x8024ADDC`; monitor |
| `0D20..0D34` | 20 | Clear command flag, table target `0x8024ADE0`; monitor |
| `0EA4..0ED4` | 48 | Hardware/resume command entry, table target `0x8024ADD8`; monitor |
| `16C4..189C` | 472 | Exception entry/transition code plus short zero slots; monitor |
| `189C..1A9C` | 512 | Common exception/command dispatcher, including snPause string xref; monitor |
| `1C64..1CBC` | 88 | Protected-copy fault bridge and exception transfer; monitor |
| `23A8..23B0` | 8 | Zero alignment; monitor |
| `C720..C728` | 8 | Size-unspecified `func_801BC720`: zero/invalid instruction then blr, terminal call from exit-like routine; C-runtime support |

Addresses in this table have prefix `0x801B`. A generated `gap_` name is not a
license to discard bytes, call them padding, or split through their execution
flow. No function-size or canonical-symbol repair is applied in this session.

## Data ownership and admission sequence

The application fragment contains **only `.text`**. Existing data ownership is
retained, including actor literals under the preceding anonymous rodata owner,
monitor callback/command records at `0x8024AD10..0x8024AFDC`, monitor BSS rooted
at `0x8030E2A0` and host state `0x80316AE0..0x80316B91`, math constants/tables
under existing sdata/sdata2 owners, and reentrant stdio/locale globals. In
particular `0x80337D64` is a C-library state root even though the current data
split labels it under an SDK owner. This is a data attribution hypothesis for
future work, not a proposed reassignment. Common constants and cross-unit
references must continue resolving to their original unique addresses.

The concrete admission plan is:

1. **Current transaction: research only.** Preserve all five dispositions and
   the exact diagnostic. With zero ready segments, `harness/regions.py` leaves
   canonical ownership and factory inventory unchanged.
2. **First potential admission: the two actor helpers only.** Resolve the
   original-owner/profile probe interface in a separate authorized task, or use
   a reviewed ownership-only migration. Re-run the ordinary original-byte check,
   review the actor ABI/partial record, and only then request supported game C
   admission. Reuse the saved contained-member candidate; do not invent a match
   receipt for the currently rejected ordinary command.
3. **Deferred monitor:** recover source/assembly boundaries, SN provenance and
   self-patching/privileged adapter support; do not dispatch its stubs as game C.
4. **Deferred math and C runtime:** acquire matching source variants and
   per-source compiler/ABI evidence; obtain explicit runtime profiles/import
   support, then exact function checks. Standard library semantics alone do
   not establish the ProDG game lane.
5. **Deferred Dolphin tail:** use per-source SDK evidence and preserve the
   paired/privileged assembly exclusions. Do not reuse the existing unrelated
   `dolphin/os_exi` unit name or silently extend its profile assignment.

After independent review, any separate application must preserve existing
source/task history, verify exact text ownership including label code and
alignment, retain data/symbol identities, and run the harness's native full-DOL
checks. **No full-DOL relink was run here** under the research-only constraints;
the successful verification is original-input byte equality plus static plan
validation, not a promoted build result.

No shared-journal entry was appended: these new findings belong in this region
report; the reusable empty-body/ABI and memset-binding limits already exist.
