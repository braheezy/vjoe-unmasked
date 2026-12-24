# GVJE08 research index

The executable for Viewtiful Joe, GameCube revision 0, rebuilds byte-for-byte.
The [verified reducer matches](../research/recovery/sn-argument-reducer-small-data.md#exact-kernel-matches-december-13)
completed the inventory of 5,452 compiled functions and 200 retained assembly
functions. Run `task coverage` to check the current checkout. Earlier reports
describe the evidence available when each experiment was run.

| Question | Starting point |
| --- | --- |
| How do I reproduce the result? | [Inputs and build checks](building.md) |
| Why are split objects still needed? | [Relinker and data ownership](architecture.md) |
| How do we choose and verify names? | [Naming workflow](../.agents/skills/name-decomp-symbols/SKILL.md) and [entity lookup example](../research/naming/entity-lookup.md) |
| Which compiler applies here? | [Profiles](compilers.md) and [release controls](../research/compiler-probes/release-identification/README.md) |
| Which source shapes have worked? | [Journal by topic](DECOMP_JOURNAL.md#topics) and [matching](matching.md) |
| Where did the SDK sources come from? | [MKDD](../research/sdk/mkdd-comparison/imports.md), [Wind Waker](../research/sdk/tww-comparison/README.md) and [factory admission](../research/sdk/factory/README.md) |
| What stayed in assembly? | [Decisions and verification](retained-assembly.md) |
| How did the last blockers resolve? | [Recovery outcomes](../research/recovery/index.md) |
| How are old runs preserved? | [Cleanup and restoration](cleanup.md) |

## Selected game C compiler

Use the settings in [compiler.json](../config/GVJE08/compiler.json). Game C uses
ProDG 3.9.3 at `-O3`. The [initial comparison](archive/research.md#selected-game-c-compiler)
matched the same movie routine with several ProDG releases. The selected
compiler reproduces the game code. Library code, sound C++ and the movie
decoder have their own assignments.

## Legacy movie candidate recovery

Early attempts compared relocated instructions to unresolved split objects.
The [recovery report](archive/research.md#legacy-movie-candidate-recovery)
explains why those distances were misleading. Always compare the fully
relocated candidate against the original instruction bytes.

## Shared padding and actor ABI findings — 2026-10-10

The [recorded cases](archive/research.md#shared-padding-and-actor-abi-findings--2026-10-10)
cover shared declarations, caller arguments, padding and literal widths.
See also [cross-object literal ownership](archive/research.md#shared-literal-ownership-and-forwarding-abi--2026-10-11).

## Historical evidence

The [investigation log](archive/research.md) preserves the original disc,
toolchain and split notes, including superseded Docker experiments. The
[early progress log](archive/early-progress.md) records the first matching
workflow. [Maintenance tasks](TODO.md) track remaining engineering work.

## Region reports

The [split map](../config/GVJE08/splits.txt) and [symbol map](../config/GVJE08/symbols.txt)
give the current boundaries. The individual investigations below explain how
the splits were chosen. Names starting with `unknown` describe the original
input range of an investigation.

- [dolphin_si_dvd-3ce0b366](../research/regions/dolphin_si_dvd-3ce0b366/report.md)
- [game_screen_ripple_fastcast-73d164cf](../research/regions/game_screen_ripple_fastcast-73d164cf/report.md)
- [game_scripted_entity_layout-e90d3e14](../research/regions/game_scripted_entity_layout-e90d3e14/report.md)
- [runtime_msl-2b04b425](../research/regions/runtime_msl-2b04b425/report.md)
- [tiny-game-support](../research/regions/tiny-game-support/report.md)
- [unknown_game_or_lib_0_0_0-0c784749](../research/regions/unknown_game_or_lib_0_0_0-0c784749/report.md)
- [unknown_game_or_lib_0_0_1-72e94f2f](../research/regions/unknown_game_or_lib_0_0_1-72e94f2f/report.md)
- [unknown_game_or_lib_0_1_0-cec1742f](../research/regions/unknown_game_or_lib_0_1_0-cec1742f/report.md)
- [unknown_game_or_lib_0_1_1-98af5546](../research/regions/unknown_game_or_lib_0_1_1-98af5546/report.md)
- [unknown_game_or_lib_0_1_2-99179c79](../research/regions/unknown_game_or_lib_0_1_2-99179c79/report.md)
- [unknown_game_or_lib_1_0-ed17be86](../research/regions/unknown_game_or_lib_1_0-ed17be86/report.md)
- [unknown_game_or_lib_1_1-154e2f83](../research/regions/unknown_game_or_lib_1_1-154e2f83/report.md)
- [unknown_game_or_lib_1_1-a83df1d0](../research/regions/unknown_game_or_lib_1_1-a83df1d0/report.md)
- [unknown_game_or_lib_1_2_0-49a11a06](../research/regions/unknown_game_or_lib_1_2_0-49a11a06/report.md)
- [unknown_game_or_lib_1_2_1-62dccd43](../research/regions/unknown_game_or_lib_1_2_1-62dccd43/report.md)
- [unknown_game_or_lib_1_2_2-32940c5c](../research/regions/unknown_game_or_lib_1_2_2-32940c5c/report.md)
- [unknown_game_or_lib_2_0-2e78ecab](../research/regions/unknown_game_or_lib_2_0-2e78ecab/report.md)
- [unknown_game_or_lib_2_1-d3b90561](../research/regions/unknown_game_or_lib_2_1-d3b90561/report.md)
- [unknown_game_systems_0-34d66079](../research/regions/unknown_game_systems_0-34d66079/report.md)
- [unknown_game_systems_1-fe874a92](../research/regions/unknown_game_systems_1-fe874a92/report.md)
- [unknown_game_systems_2-d821ca77](../research/regions/unknown_game_systems_2-d821ca77/report.md)
- [unknown_pre_main_00_0-e80021a7](../research/regions/unknown_pre_main_00_0-e80021a7/report.md)
- [unknown_pre_main_00_1-475c6856](../research/regions/unknown_pre_main_00_1-475c6856/report.md)
- [unknown_pre_main_01_0-60293fb0](../research/regions/unknown_pre_main_01_0-60293fb0/report.md)
- [unknown_pre_main_01_1-5423c215](../research/regions/unknown_pre_main_01_1-5423c215/report.md)
- [unknown_pre_main_02_0-b859135c](../research/regions/unknown_pre_main_02_0-b859135c/report.md)
- [unknown_pre_main_02_1-27575192](../research/regions/unknown_pre_main_02_1-27575192/report.md)
- [unknown_pre_main_03_0-36b6fabb](../research/regions/unknown_pre_main_03_0-36b6fabb/report.md)
- [unknown_pre_main_03_1-0c101f22](../research/regions/unknown_pre_main_03_1-0c101f22/report.md)
- [unknown_pre_main_04_0-8a32c174](../research/regions/unknown_pre_main_04_0-8a32c174/report.md)
- [unknown_pre_main_04_1-c8901159](../research/regions/unknown_pre_main_04_1-c8901159/report.md)
- [unknown_pre_main_05_0-ab53ffd0](../research/regions/unknown_pre_main_05_0-ab53ffd0/report.md)
- [unknown_pre_main_05_1-45ff391b](../research/regions/unknown_pre_main_05_1-45ff391b/report.md)
- [unknown_pre_main_05_2-3e54a2f9](../research/regions/unknown_pre_main_05_2-3e54a2f9/report.md)
- [unknown_pre_main_06-92a803b8](../research/regions/unknown_pre_main_06-92a803b8/report.md)
- [unknown_pre_main_07-cd8a8618](../research/regions/unknown_pre_main_07-cd8a8618/report.md)
