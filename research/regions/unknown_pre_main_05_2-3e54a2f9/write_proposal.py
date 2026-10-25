"""Write the proposed text-only division, with concrete compiler-admission evidence."""
from pathlib import Path
import json
OUT=Path(__file__).resolve().parent
segments=[
 dict(unit='game/actor_controller_a9_tail',start='0x800B1524',end='0x800B5BF0',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_800B2618',
      evidence=[
       'A9 registry pair 0x8021D510 points to preceding 0x800AD3DC/0x800AD870. Major array 0x8021E36C and 41-action array 0x8021E3D8 own this tail; word 0x8021E400 is 0x800B1524.',
       '0x800B1524 (4340 bytes), 0x800B2854 (1640), 0x800B3DB8 (1836) and 0x800B5030 (928) use explicit actor substages, linked children, motion/animation, audio and ESP effects. 0x800B44E4 dispatches static 0x8021E524 at 0x800B4588.',
       'Helpers 0x800B58F4/0x800B5A04/0x800B5B84 are directly used by preceding A9 initializer/actions/update at 0x800ADB24, 0x800AF7EC and 0x800AD420. AD primary callback begins at 0x800B5BF0.',
       'Exact ordinary-C ProDG 3.9.3 -c -O3 scratch probe fn_800B2618: 276/276 linked bytes, zero differences; corroborating fn_800B58B0: 68/68. Sources, headers and receipts: probes/ and compiler-probes.json.'
      ],
      reason='Recommend the 26-function A9 state/helper tail for the pinned game C lane. Positive procedural/table/layout evidence and a nontrivial exact float/state handler support compatibility. Name is reconstructed; character, original file and exact historical language/release are not recovered. Review/recompile and harness DOL verification remain required.'),
 dict(unit='game/actor_controllers_ad_be',start='0x800B5BF0',end='0x800BAE20',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_800B8EF4',
      evidence=[
       'Nine registry families AD/AE/AF/B0/B8/BA/BC/BD/BE have scoped primary callbacks at 0x800B5BF0..0x800B8EF4, with fixed state arrays 0x8021E6B4..0x8021EB84 and shared actor state fields +0x90..+0x93.',
       'Large bodies 0x800B693C (1424 bytes), 0x800B7490 (664), 0x800B7CB0 (760), 0x800B93E4 (2520), 0x800B9DBC (2208) and 0x800BA894 (1404) implement contact/health, surface or target motion, child requests, animation and visual teardown.',
       'BE tables 0x8021EB54/0x8021EB70/0x8021EB84 close with scoped 0x800BAE1C. C1 registry word 0x8021D5D0 starts the next independent primary callback at 0x800BAE20.',
       'Exact ordinary-C ProDG 3.9.3 -c -O3 fn_800B8EF4: 428/428 linked bytes including height clamp, target visibility, fixed dispatch and eight contact descriptors. Corroborating exact AD fn_800B5BF0 (176), AE fn_800B6010 (88) and B0 fn_800B7880 (136).'
      ],
      reason='Recommend all 83 functions as a coarse aggregation of procedural gameplay controller families. Full callback/large-handler survey and four exact probes support game C compatibility; no scoped object-vtable or runtime/SDK implementation was found. Grouping is organizational, not an original-file claim. Recover full actor/contact types and asset identities during matching.'),
 dict(unit='game/actor_controllers_c1_db_front',start='0x800BAE20',end='0x800C0264',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_800BF258',
      evidence=[
       'C1/C4/C5/C6/C7/C8-CD/CE-EA/CF-D0-D8/D9/DB registry families use fixed actor-state arrays 0x8021EF7C..0x8021F280. CE and EA explicitly share callback 0x800BD5AC (registry 0x8021D638/0x8021D718).',
       '0x800BAF44 (1472 bytes) drives a directed geometry/ESP/audio ramp; 0x800BB654 (1336) emits a timed five-effect contact sequence; 0x800BC304 (1164) drives bursts/volumes; 0x800BD998/0x800BE2D0 create and update composite children/bitsets; 0x800BEDA0 (904) submits moving volumes.',
       'DB 0x800BF720 (1708 bytes) follows targets with normalized vectors and response/color changes. Final 0x800BFF0C ends exactly at 0x800C0264; major table 0x8021F264 has entry 2 at 0x8021F26C pointing to neighboring 0x800C0264. This is a continuing family.',
       'Exact ordinary-C ProDG 3.9.3 -c -O3 fn_800BF258: 292/292 linked bytes; corroborating C1 fn_800BAE20 (180), C6 fn_800BBE50 (112), CF/D0/D8 fn_800BD89C (248, typed child array and signed-short loops), D9 fn_800BEC4C (96).'
      ],
      reason='Recommend all 82 functions as game C compatible stage/composite/linked actor controllers, including the CE/EA alias. Five exact probes and representative substantial bodies support the pinned lane. The reconstructed front name records DB continuation into the existing neighboring unit. Full child/geometry/ABI recovery and independent review/application checks remain outstanding.')
]
plan=dict(unit='unknown/pre_main_05_2',summary='Mapped all 191 functions / 60,736 bytes into three reconstructed actor-controller groups with exact ordered coverage. Eleven ordinary-C ProDG 3.9.3 -O3 probes reproduce 2,100 original linked bytes, including a representative probe in each group. Recommend all three for independent factory admission review. Report, complete function map, archived probes, proposal and text-only fragment: research/regions/unknown_pre_main_05_2-3e54a2f9/. No canonical application, promotion, compiler change or full build was performed.',segments=segments)
(OUT/'proposal.json').write_text(json.dumps(plan,indent=2)+'\n')
(OUT/'proposal.splits.txt').write_text('# Proposed .text ownership only. All existing data ownership is retained.\n# Reconstructed responsibilities, not recovered original source filenames.\n# See report.md; application belongs to the harness after independent review.\n\n'+'\n'.join(s['unit']+':\n\t.text       start:'+s['start']+' end:'+s['end']+'\n' for s in segments))
print(json.dumps(dict(segments=len(segments),factory_ready=sum(s['factory_ready'] for s in segments))))
