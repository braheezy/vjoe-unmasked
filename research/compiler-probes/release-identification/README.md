# GVJE08 compiler release identification

The retail US revision 0 DOL has SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.
There are three distinct questions here. Retail instructions can identify a working
compiler. An original library object can identify its producer. Identifying a
specific historical executable requires evidence that distinguishes it from the
other builds that produce those instructions.

| Component | Working compiler | What the retail and vendor evidence establishes |
| --- | --- | --- |
| Dolphin SDK controls | GC/1.2.5n, CodeWarrior 2.3.3 build 163 | Unique among 20 installed binaries with the recovered source and SDK flags. |
| HVQM4 1.5 decoder | GC/1.3, CodeWarrior 2.4.2 build 53 | Hudson's June 2002 reference object records the 2.4.2 line. Twelve complete functions match retail. The object header and the six C controls admit both build 53 and build 81. The retail decoder includes changes relative to this object. |
| Game C and sound-sequencer C++ | ProDG 3.9.3, GCC 2.95.3 SN build 1.76 | All five installed ProDG releases reproduce the 30 game C and three sound C++ controls. The historical frontend build is unresolved. |
| SN runtime | ProDG 3.9.3 for admitted C | Nineteen retail routines match named functions in the 3.9.3 runtime archives. Three entire SN monitor objects were previously verified. Those archive matches identify shipped implementations. |

The original disc contains 313 files in its file-system table. Checking file names
and leading signatures found no standalone original ELF, map, or object archive.
A second search covered the entire raw ISO, SHA-1
`7731dfedec98750cdb57fa401a19be24956e38a2`, including file contents and
padding. It found zero 32-bit big-endian ELF or Unix archive signatures, zero
`CodeWarrior`, `SN BUILD`, `GameCube BUILD`, `MW EABI PPC`, `ProDG`,
`ngccc.exe` or `mwcceppc` strings, and one `hvqm4dec 1.5` at ISO offset
`0x229f60`. Compressed contents could conceal additional records. The ELF and
map generated during relinking describe the reconstruction. Other unclassified
units and assembly entry points have no new compiler assignment from this investigation.

## Dolphin SDK

The six controls cover OS/interrupts, PAD, CARD, DSP and GX, totaling 2,784
original instruction bytes. Interrupt dispatch at `0x801C1214` is the strongest
discriminator. With the same reconstructed C, including its local peephole pragma,
plain GC/1.2.5 differs in 11 bytes across an equal 836-byte output. GC/1.2.5n
matches every byte. Both executables identify themselves as 2.3.3 build 163
and have different SHA-256 digests. Every other tested executable also differs
on this function. As an independent control, we replayed the original MKDD
donor compile commands with only the executable and private output path changed.
All 43 uniquely matched, relocation-free donor functions of at least 32 bytes
reproduced 6,168 retail bytes with **both** GC/1.2.5 and GC/1.2.5n. They corroborate the
compiler family. The distinction between these two packages currently rests on
the recovered interrupt dispatcher under its recorded settings. [Donor comparison](../../sdk/mkdd-comparison/README.md)

Thirteen module banners in the original DOL carry `0x2301`, with build dates
from September 2002 to March 2003. Five installed compilers, GC/1.0 through
GC/1.2.5n, actually emit that value for `__MWERKS__`. Even if the banner was
generated from the macro, it cannot distinguish those builds. The unique result
above applies to the tested source and flags. [Retail SDK banners](../../sdk/tww-comparison/banners.json)

## HVQM4 decoder

The DOL contains `hvqm4dec 1.5` at `0x8020E360`, and all six movie files
declare HVQM4 1.5. Hudson's June 2002 SDK update contains `hvqm4dec.a`,
whose sole member is `hvqm4dec.o`. Its ELF `.comment` starts with
`436f646557617272696f720a02040201`. The first 11 bytes identify CodeWarrior,
the next byte is comment format 10, and the four compiler-version bytes are
`02 04 02 01`. I compared this header with objects produced by all 20 installed
executables. GC/1.3 (build 53), GC/1.3.2 (build 81), and GC/1.3.2r (build 81)
emit the same prefix. Later GC/2.x compilers that match the six C controls
record a different producer version. [Hudson SDK disc](https://archive.org/details/GameCubeHVQM4)

Twelve named functions from the June release archive match unique, complete
retail function bodies, totaling 4,196 bytes. They include the three motion
interpolators, the 928-byte `MakeNest`, and the 1,012-byte `decode_PB_cc`.
The earlier December 2001 base archive has a different producer header and
matches just two functions totaling 100 bytes under this check. The June
`hvqm4dec13.a` also shares the twelve functions. The 1.5 identity comes from
the game itself. The June release is a related revision: for example,
`HVQM4SetBuffer` immediately follows the exact `HVQM4BuffSize` in the archive
and is 1,128 bytes there. The corresponding next retail function at
`0x801F4164` is 1,732 bytes. A producer record from the specific retail revision
or a build-sensitive retail function would settle the remaining attribution.
[Archive hashes, addresses, and per-function results](hudson-matches.json)

All six recovered decoder C functions (1,376 bytes) match with GC/1.3,
1.3.2, 1.3.2r, 2.0, 2.0p1, 2.5, 2.6, and 2.7 under the pinned flags.
GC/2.7's executable has a July 2004 PE timestamp. North American release
was in October 2003. This is a directly observed example of a later compiler
reproducing already shipped instructions. [Capcom's US launch announcement](https://www.nintendoworldreport.com/pr/9015/viewtiful-tv-ad-campaign)

### Motion compensation assembly

At the following four addresses, the retail DOL, Hudson's optimized archive,
and Hudson's debug archive contain identical complete instruction sequences.
The debug object records a distinct source line for every instruction, including
the return. Its debug records keep the four parameters in registers r3–r6.
The debug build of ordinary C in the same object behaves differently. For
example, `getByte` grows from 96 to 128 bytes and has mixed source-line
instruction counts. The matching debug/release bodies and instruction-by-instruction
source mapping identify the motion kernels as Hudson's register-written assembly.

| Retail address | Hudson symbol | Bytes | Distinct source lines in debug object |
| --- | --- | ---: | --- |
| 0x801F18E4 | _MotionComp_00 | 36 | 9, lines 2088–2096 |
| 0x801F1908 | _MotionComp_10 | 292 | 73, lines 2153–2240 |
| 0x801F1A2C | _MotionComp_01 | 276 | 69, lines 2372–2458 |
| 0x801F1B40 | _MotionComp_11 | 372 | 93, lines 2589–2704 |

The latter three are recorded as retained assembly, with their 8, 6, and 7 previous attempts preserved. The first
already has a verified nine-instruction ProDG C replacement. That replacement
is a byte-exact reconstruction of an identified Hudson routine. Its compiler
setting describes how to reproduce the checked-in C.

After recording the three decisions, the ledger showed 85 blocked, 197 retained
assembly, and 5,370 integrated functions. The native build validated all 5,370
registered replacements and passed the full DOL comparison. A direct `cmp` also
passed and the rebuilt DOL had SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.

## ProDG game code and runtime

With the pinned `-O3` flags and C++ mode where applicable, the 3.5, 3.5b140,
3.7, 3.8.1, and 3.9.3 distributions all reproduce the same 41,396 bytes across 40 functions:
34,876 bytes of game C, 1,968 bytes of sound C++, and 4,552 bytes of runtime C.
The comparison applies every supported relocation and checks every resulting byte
against the original DOL. The five C frontend builds range from GCC 2.95.2 SN
1.37 to GCC 2.95.3 SN 1.76. A verbose compilation in each language verified
which backend each driver actually invoked. [Compiler and target fingerprints](matrix.json)

The oldest and newest installed ProDG releases also produced identical instructions
for **all 4,529 registered functions** in `game/`, `redhot/`, and `audio/` at
the time of this check. For 106 units, we compared the 4,428 sized function
bodies in whole-unit objects, before relocation. This includes 122 C++ sound
functions. The remaining unit, `game/player_actions_front`, has conflicting
declarations when compiled whole. Both releases compiled its 101 functions
separately and matched all 63,660 bytes after relocation against the original
DOL. Together with the five-release controls, these results establish why the
retail instructions have not identified a unique game compiler build. [Whole-unit screen](unit-screen.json)

The 3.9.3 distribution's `libc.a` reproduces 11 complete functions, including
the 2,444-byte `qsort`, `memcmp`, `strncmp`, and `strncpy`. Its `libgcc.a`
reproduces five helpers, and `libm.a` reproduces `fabs`, `fabsf`, and
`copysignf`. Together they cover 4,656 unique retail bytes. Both `libc.a`
variants in the cabinet match the same eleven. These results supplement the
11,748 bytes of linked monitor code previously verified from `libsn.a`.
The kit's May 19, 2003 release notes recommend linking the prebuilt Nintendo
libraries and list HVQM4 with a February 2003 player update among the tested
SDKs. This accounts for different compiler families coexisting in a ProDG build.
[Runtime archive matches](archive-matches.json) · [Monitor archive verification](../../recovery/sn-monitor-register-contracts.md) · [Pinned ProDG distribution](https://github.com/natebag/Sims2DECOMP/tree/72278b244e431de11a88e658fb81df8e5057a3aa/compiler/ProDGforNGCv393/Disk1)

## Reproduction

Run inside the project VM at `/work`. The detailed results and temporary compiler
files go under `build/GVJE08/release-identification/`. Archive comparisons also
run from the host checkout against the extracted original DOL.

```sh
p=research/compiler-probes/release-identification
b=build/GVJE08/release-identification
python3 "$p/probe.py"
python3 "$p/probe.py" --extended
python3 "$p/receipt.py" "$b/baseline/results.json" "$b/extended/results.json"
python3 "$p/unit_screen.py"
python3 "$p/archives.py" scratch/release-identification/[0-9]*.a
python3 "$p/hudson.py" scratch/release-identification/hvqm4-base.a scratch/release-identification/HVQM4DEC.A 'scratch/release-identification/HVQM4D~1.A' 'scratch/release-identification/HVQM4D~3.A'
```

Each matrix row gives the source and original hashes, flags, function size, and
byte distances in the listed version order. Zero means the complete relocated
text equals the retail function. Text entries record a relocation check that
could not complete. In each of those SDK trials the changed function extent
prevented placement of a local jump table.

The Hudson disc catalog lists ISO SHA-1 `6ff2dbddfdf265f37b071d4397b37a82204627ef`.
The June libraries are in `HVQM4PlayerEx_020617/HVQM4/lib`. Their ISO 9660
sector numbers (2,048 bytes per sector) are 82912, 82926, and 82979 for
`hvqm4dec.a`, `hvqm4dec13.a`, and `hvqm4decD.a` respectively. Their lengths
are 28,298, 28,210, and 78,474 bytes. Range reads retrieved the directory records
and relevant files. The base installer indexes `hvqm4dec.a` at offset 5,374,062
of its `data2.cab` (sector 86175). Its 24,041 compressed bytes expand to
67,002 bytes with cabinet MD5 `02cd4f7c78319afe346e51b8a07e8075`.

The ProDG archives use the same cabinet format as the prior monitor verification.
The numeric file prefixes in the receipt are the data offsets in `data2.cab`.
Each archive was expanded from its exact byte range and verified against the
MD5 and length in the pinned installer index. The linked-byte comparison accepts
self-contained archive members after applying their local relative branches.
