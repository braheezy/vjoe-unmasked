# Complete function map

All labels are reconstructed responsibilities. The observation column records instruction/data behavior; scene, character, resource and original-file identities remain hypotheses. Every row is proposed game C, ready subject to independent review. Empty/setter functions are admitted by surrounding evidence, not counted as compiler probes. Boundaries are start-inclusive/end-exclusive.

## game/scripted_actor_sequence_tail

| Function | End exclusive | Bytes | Reconstructed responsibility | Observations |
|---|---|---:|---|---|
| `fn_8018F740` / `0x8018F740` | `0x80190690` | 3920 | scripted actor/scene choreography | Substate switch 0..9/100/101/200; linked actors +D8/+DC; two spawns at 8018FBEC/8018FC54; transformed camera offsets and effect/audio phases; completion bit at context +C5C. |
| `fn_80190690` / `0x80190690` | `0x801908C8` | 568 | linked actor animation/timer phase | Six +92 substates, context +AAC flags, linked actor +90 high-word tests, float +A4 timer and short +A2 action markers; 801907D4/80190820/8019086C call the same action helper. |
| `fn_801908C8` / `0x801908C8` | `0x80190A04` | 316 | sequence wait and actor teardown | Four states; audio start/wait; consumes linked actor +790 bit 40000; signed-short loop over three +1060 pointers; clears/sets +A14 flags and returns completion. Exact 316-byte C probe. |

## game/stage_flow_effect_helpers

| Function | End exclusive | Bytes | Reconstructed responsibility | Observations |
|---|---|---:|---|---|
| `fn_80190A04` / `0x80190A04` | `0x80190B90` | 396 | reusable stage transition router | Major +91 states 0..4/100/101, skip-preparation helper and calls scoped setup/audio/camera/presentation/completion phases; five outside direct callers. |
| `fn_80190B90` / `0x80190B90` | `0x80190FA4` | 1044 | staged actor/audio/camera transition | 56-byte descriptors at 8024A2E4 indexed by signed context +C8C; linked-node lookup, +92 states, fade +198, sound waits, camera vectors and timed-resource scheduler. |
| `fn_80190FA4` / `0x80190FA4` | `0x801911D0` | 556 | stage-dependent resource/audio transition | 20-byte descriptors at 8024A1C8 indexed by signed context +C8C; +92 phases, stage-specific resource removals/settings, sound start/completion wrappers and option bits. |
| `fn_801911D0` / `0x801911D0` | `0x801915AC` | 988 | timed actor and camera transition | Four +92 states; context +52478 time scale, actor flags/attachments, short +9C counter, periodic transformed effect emission at 80191464 and camera-vector writes near 80191544. |
| `fn_801915AC` / `0x801915AC` | `0x80191928` | 892 | timed stage resource presentation | 20-byte descriptor rows at 8024A1C8, +92/+93 nested phases, variant-selected resources and 12-byte timed entries calling fn_8018B2E8 at 801917D8; fade/effect release. |
| `fn_80191928` / `0x80191928` | `0x80191A18` | 240 | stage completion and destination handoff | Fallthrough +92 states 0/1/2; effect release, +A74 gate, result-helper completion, pending +C97 and two destination bytes +158/+159, record reset. Exact 240-byte C probe. |
| `fn_80191A18` / `0x80191A18` | `0x80191B0C` | 244 | periodic actor-relative effect emission | Subtracts context +52478 from timer; on expiry rotates/translates offsets with matrix/vector helpers, spawns ID 141 subtype 33, sets effect flags and sound/camera response. |
| `fn_80191B0C` / `0x80191B0C` | `0x80191B7C` | 112 | periodic supplied-position effect emission | Similar timer decrement/reset; uses supplied position pointer; spawn ID 141 subtype 33 and sound/response calls, without the transformed-position construction. |
| `fn_80191B7C` / `0x80191B7C` | `0x80191DDC` | 608 | scripted actor interpolation | +92 states 2/3; captures shared actor position/channel values, calls fn_800EAC80 four times with signed +9C frame conversion, propagates interpolated fields and camera/context flags. |
| `fn_80191DDC` / `0x80191DDC` | `0x801920D0` | 756 | scripted context interpolation and fade | +91 states 0/1; fn_800EAC80 interpolates camera-like context channels, increments +1B10 toward a target; counters, fade/effect cleanup and stage-specific actor helpers. |
| `fn_801920D0` / `0x801920D0` | `0x801920F4` | 36 | start timed-resource scheduler | Stores options/count/table at context +524F0/+524FC/+52500; clears index/frame +524F4/+524F8. A 36-byte setter is not used for compiler admission. |
| `fn_801920F4` / `0x801920F4` | `0x801921D0` | 220 | update timed-resource scheduler | Options shift schedule by +/-10; context +A70 gate, index/count and 12-byte table entries at +52500; equality frame trigger calls fn_8018B2E8 at 80192178 and advances counters; inactive path clears fields. |
| `fn_801921D0` / `0x801921D0` | `0x801921F0` | 32 | clear timed-resource scheduler | Clears index/count/table/frame at context +524F4/+524FC/+52500/+524F8. A 32-byte reset is not used for compiler admission. |
| `fn_801921F0` / `0x801921F0` | `0x80192408` | 536 | spawn randomized effect array | Signed-short ID-array loop; copies a position, spawns/configures each effect, copies actor +794 selector to effect +24C; game PRNG-derived rotations/velocities and two mode-specific settings. |
| `fn_80192408` / `0x80192408` | `0x80192638` | 560 | spawn scaled randomized effect array | Parallel ID-array effect loop with extra f1 scaling, more literal settings and mode-specific velocities; game PRNG calls and actor selector propagation. |
| `fn_80192638` / `0x80192638` | `0x8019263C` | 4 | empty gameplay callback | Only blr; directly called by fn_8006E1C0. Behavior exact; argument/semantic role unknown. Context classification only, never compiler proof. |
| `fn_8019263C` / `0x8019263C` | `0x80192640` | 4 | empty gameplay callback | Only blr; directly called by fn_8013F2AC. Behavior exact; argument/semantic role unknown. Context classification only, never compiler proof. |
| `fn_80192640` / `0x80192640` | `0x8019284C` | 524 | spawn four symmetric point effects | Four ID 128 spawns/configurations at plus/minus two scaled coordinate offsets from supplied vector; conditional allocation checks and scalar floating literals. |
| `fn_8019284C` / `0x8019284C` | `0x80192930` | 228 | proximity effect/audio lifecycle | Squared-distance and floating helper comparison; +158 effect allocation/release flag, two audio handles +1C0/+1C4 and effect ID 12F liveness query. |
| `fn_80192930` / `0x80192930` | `0x80192A6C` | 316 | create paired configured effects | Two ID 12F/subtype 30 allocations using shared actor +84; initializes positions/channel values, CA selector 0/1, flags 01040100 and short D4=-1. |
| `fn_80192A6C` / `0x80192A6C` | `0x80192AA0` | 52 | map game variant selector | Signed context byte +160: value 6 -> 1, 7 -> 2, 8 -> 3, otherwise 0. Character/costume/difficulty meaning unresolved. |
| `fn_80192AA0` / `0x80192AA0` | `0x80192B94` | 244 | variant/stage resource selector | Copies 3 four-word arrays from 8020D228/238/248; input mode and stage high word 06040000 select array; fn_80192A6C supplies index. |
| `fn_80192B94` / `0x80192B94` | `0x80192C20` | 140 | stage-dependent resource selector | Context +C8C high-word checks: 06000000/06030000 -> C2; 02010000 -> C3; 03000000/03010000/03030000/03040000 -> A; otherwise 0. |
| `fn_80192C20` / `0x80192C20` | `0x80192CE4` | 196 | variant/stage index selector | Three stack copies of [0,1,2,1] at 8020D258; mode and special stage branch select one; shared fn_80192A6C variant index. Why identical arrays are retained is unresolved. |
| `fn_80192CE4` / `0x80192CE4` | `0x80192D40` | 92 | set shared actor counter/flag mode | Writes shared actor +111A, +7A8 flags; context signed +E0 controls +111C=0 or BE and actor +8C flag adjustment. |
| `fn_80192D40` / `0x80192D40` | `0x80192DA8` | 104 | variant-dependent actor flag remap | Only for variant 1, converts shared actor +17C flag pairs C00000 -> 1000000 and 180000 -> 200000 while clearing consumed flags. |
| `fn_80192DA8` / `0x80192DA8` | `0x80192EDC` | 308 | actor attachment and scripted control toggle | Linked node lookup; two modes clear or set actor/context flags, call fn_800EA618 for attachment changes, optionally set animation 5B and copy shared actor/node position. |
| `fn_80192EDC` / `0x80192EDC` | `0x80193028` | 332 | consume spatial trigger and drive effects | Context +A90 MSB-first bit, time scale +52478, actor timers +9A0/+99C; fn_8018E1F4/fn_8018EDEC actions then bit clear; inactive path stops +B70 audio handle. |
| `fn_80193028` / `0x80193028` | `0x8019309C` | 116 | set spatial trigger inside strict Y/Z bounds | Four strict floating comparisons, X unused; signed bit >> 5 word index and 80000000 >> (bit & 31) mask at context +A90. Exact 116-byte corroborating C probe. |

## game/stage_event_116_front

| Function | End exclusive | Bytes | Reconstructed responsibility | Observations |
|---|---|---:|---|---|
| `fn_8019309C` / `0x8019309C` | `0x80193104` | 104 | event 0x116 callback dispatcher | Registered at 80249A24=802495CC+116*4; cancellation bits or update gate choose record reset or global table 8024A520 indexed by +90; exact 104-byte C probe. |
| `fn_80193104` / `0x80193104` | `0x80193110` | 12 | event 0x116 initializer | Writes +90=1; table next state is outside fn_80193110. 12-byte initializer is not compiler proof. |

