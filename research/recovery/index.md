# Recovery outcomes

The current [manifest](../../config/GVJE08/functions.json) and
[retained decisions](../../config/GVJE08/retained_assembly.json) supersede
the candidate counts in individual reports. Those counts measure particular
experiments. The links below keep the evidence for each outcome together.

| Area | What resolved the issue | Evidence |
| --- | --- | --- |
| Scalar math | The final single and double reducers match all 2,188 bytes each. The inline extension loop preserves the compare order. | [Reducer verification](sn-argument-reducer-small-data.md#exact-kernel-matches-december-13), [double power](sn-scalar-math-pass.md#double-power-exact-match), [float power](sn-scalar-math-pass.md#single-precision-power-exact-match) |
| Movie rendering and spawn records | The earlier mismatches now have compiled replacements. The report preserves the calling conventions and intermediate frame comparisons. | [Renderer investigation](movie-renderers-and-spawn-records.md), [main helpers](../../src/redhot/main_sub.c), [spawn records](../../src/redhot/mvpl_sub.c) |
| SDK and GX | Donor comparisons identified candidate implementations. Per-function compiler settings, shared storage and exact relocations determined admission. | [GX references](gx-named-c-references.md), [jump tables](sdk-jump-tables-2026-11-16.md), [small data](sdk-small-data-followup-2026-11-17.md), [initializers](sdk-initializers-2026-11-27.md) |
| Hudson decoder | Archive comparisons isolated the relevant compiler releases in the coarse GX unit. | [Buffer and prediction](hudson-buffer-and-prediction.md), [library comparisons](synth-reverb-and-hudson.md), [source](../../src/dolphin/gx.c) |
| Game and stage logic | Layout and initializer evidence supported source replacements across coarse splits. | [Stage initializers](stage-array-initializers.md), [stage events](stage-event-pose-pass.md), [scene and font](font-and-scene-2026-11-30.md) |
| Runtime and hardware | Register contracts distinguish retained assembly from compiled functions that use inline instructions. | [Monitor contracts](sn-monitor-register-contracts.md), [context and DMA](sn-monitor-context-and-dma.md), [retention audit](retained-assembly-audit-2026-11-18.md) |

For chronology, start with the [November audit](blocked-audit-2026-11-25.md).
The [journal](../../docs/DECOMP_JOURNAL.md) groups reusable findings by topic.
Use [the build checks](../../docs/building.md) to reproduce current results.
