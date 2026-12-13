# Compiler selection

[compiler.json](../config/GVJE08/compiler.json) defines the flags, unit assignments
and function overrides. [functions.json](../config/GVJE08/functions.json) records
the compiler and version for each compiled replacement. Use both when checking
a function. A coarse unit can contain code from more than one library.

| Code | Selected profile and distinguishing options |
| --- | --- |
| Game C | Default ProDG 3.9.3, `-O3` |
| Sound sequence C++ | `snd-seq2-cpp`, ProDG 3.9.3 with `-lang=c++` and C linkage |
| SN runtime | `sn-runtime-c`, ProDG 3.9.3 |
| Selected SN math | `sn-runtime-small-data`, ProDG 3.9.3 with `-msafe-sda` |
| Dolphin SDK C | `dolphin-sdk`, GC/1.2.5n with `-O4,p` |
| Hudson decoder | `movie-decoder-c`, GC/1.3 |
| Hudson table initializer | `movie-decoder-tables`, GC/1.3.2 |

The [release comparison](../research/compiler-probes/release-identification/README.md)
tests the historical evidence. Several ProDG releases produce identical code
for some controls. A matching profile establishes a reproducible build without
settling every historical version. The linker version is a separate decision.

See [sound sequence probes](../research/compiler-probes/snd_seq2/README.md),
[SDK imports](../research/sdk/mkdd-comparison/imports.md),
[SN runtime admission](../research/runtime/factory/README.md) and
[argument reducer matches](../research/recovery/sn-argument-reducer-small-data.md#exact-kernel-matches-december-13).
Keep the selected settings fixed during routine matching.
