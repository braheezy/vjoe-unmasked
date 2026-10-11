# fn_8008ACEC: standalone region probe

Original unit: unknown/pre_main_04_0. Session 8a32c174.

Observed responsibility: Selector 0x74 major state 1: static action dispatch followed by current-position minus base-position Vec passed to linked transform fn_800E9730 with integer flags 1,1.

Pinned compiler: ProDG 3.9.3, flags `-c -O3`, ordinary standalone C/header. No promotion, source scaffold, compiler change, or byte masking. Successful checks compare the whole compiled-and-relocated body to original linked instructions, including constants and calls. Experiment histories remain under `fn_8008ACEC/experiments/`; report archives contain source/header, expected.bin, actual.bin, result.json and disassembly.

Layout macros and partial structs express observed byte offsets for this probe; they do not recover original typedefs or full actor layouts. Callee names remain canonical address names. Integer arguments are passed in GPRs and float arguments in FPRs according to inspected call sequences; unused declarations in shared probe headers are not identity claims.

Factory readiness is the report's research recommendation. The independent harness recompiles the selected primary probe and reviews its surrounding language/compiler evidence before application. No full DOL build was run in this session.
