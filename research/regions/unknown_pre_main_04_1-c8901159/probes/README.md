# Standalone compiler evidence

All archived inputs were written as standalone C/header pairs for original unit `unknown/pre_main_04_1`. They use the existing ProDG 3.9.3 `-c -O3` configuration. No source promotion, replacement registration or compiler override occurred.

The matching current scratch pairs remain at `scratch/unknown/pre_main_04_1/<function>.{c,h}`. To reproduce before any split application, run:

```sh
python3 tools/decomp_function.py try unknown/pre_main_04_1 fn_8008DC48
python3 tools/decomp_function.py try unknown/pre_main_04_1 fn_8008E1DC
python3 tools/decomp_function.py try unknown/pre_main_04_1 fn_800900E8
python3 tools/decomp_function.py try unknown/pre_main_04_1 fn_8009348C
python3 tools/decomp_function.py try unknown/pre_main_04_1 fn_80093534
python3 tools/decomp_function.py try unknown/pre_main_04_1 fn_80096594
python3 tools/decomp_function.py try unknown/pre_main_04_1 fn_8009752C
python3 tools/decomp_function.py try unknown/pre_main_04_1 fn_800998E0
python3 tools/decomp_function.py try unknown/pre_main_04_1 fn_8009A450
```

A clean recreation can copy each archived `.c/.h` pair into that scratch location; original split assembly/object, symbol addresses and pinned installed compiler must be available. Ordinary `try` saves full expected/relocated byte products and experiment snapshots in private scratch. Only source/header/notes and compact receipts are archived here; generated binaries/objects are not durable report files.

`result.json` identifies compiler/version/flags and input/source hashes. Successful comparisons cover the complete linked body, including call/branch/SDA/literal relocations. `../compiler-probes.json` indexes nine distinct exact functions, totaling 1,632 bytes; five primary probes total 932 bytes. Harness review must freshly recompile its selected primaries.

The field macros express measured access widths/offsets, not complete recovered canonical types. `fn_8009752C.h` exposes an actor-sized child byte view: index +0xA2, signed-byte tail beginning +0x2B4, total child view 0x1270 (the independently observed actor stride). Its parent view exposes only three pointers at +0x1060; do not use the partial parent size for array traversal or claim that the byte tail is an original array declaration. The 16-bit return followed by caller sign extension is preserved. Positioned-sound argument casts in `fn_80096594` follow original `extsb`, 16-bit narrowing and `extsh` instructions; opaque handle semantics remain unrecovered.

The 7E primary `fn_8009348C` is an actual attached-effect helper used by the inspected controller bodies. Its exact result does not imply that the separately attempted gravity body `fn_80091098` matches. That 196-byte target still compiles to 200 bytes; its latest C/header and compact receipt are in `../unmatched-probes/fn_80091098/`, with full experiment history in scratch. Resume by replacing the macro-based field view with a faithful typed actor layout and checking store scheduling/aliasing against original instructions; do not change compiler flags to evade the difference.
