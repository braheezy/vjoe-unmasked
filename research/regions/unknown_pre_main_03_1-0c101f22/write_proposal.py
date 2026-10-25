"""Maintain a text-only region application proposal; never apply it."""
from pathlib import Path
import json
P=Path(__file__).resolve().parent
plan={'unit':'unknown/pre_main_03_1','summary':'Saved report.md, proposal.json and proposal.splits.txt under research/regions/unknown_pre_main_03_1-0c101f22/. Two proposed game C units cover 220 functions and 65,556 bytes exactly. Seven exact ProDG 3.9.3 -O3 probes cover 1,256 bytes. Read-only coverage, input/hash and harness plan validation passed. Independent review/application remain required; no canonical splits, compiler settings or source changed and no full build ran.','segments':[
{'unit':'game/stage_actor_controllers_26_4b','start':'0x80070094','end':'0x8007C9D8','category':'game_c','confidence':'medium','factory_ready':True,'probe_function':'fn_80070C50','evidence':[
'0x8021CFC8 actor registry: 34 selectors use 23 distinct scoped update functions; 0x8009F5FC/0x8009F618 establish actor selector +0x9A and first callback consumption.',
'0x8007152C, 0x800722A0, 0x80077654, 0x80078220 and 0x8007A898 are substantial procedural actor state, motion, contact and effect handlers. All 28 controller indirect sites use static global arrays.',
'Exact ordinary C with ProDG 3.9.3 -c -O3: 0x80070094 (152 bytes), 0x800733FC (148), 0x80077468 (144), 0x8007BB24 (152), 0x80070C50 (224). Receipts and source/header snapshots retained.',
'0x80075034..0x8007514C is dormant major-table support at 0x80219FE0; no current direct table consumer established. It is retained within the coarse controller responsibility, without inventing a selector/file name.'
],'reason':'Recommend the fixed game C lane based on distributed exact probes and inspected procedural families. Names and coarse grouping are reconstructed, not original filenames. Recover asset identities, complete actor/helper types and dormant-table users during matching; do not infer a new compiler from ordinary source-shape differences.'},
{'unit':'game/common_actions27_30_effect_support','start':'0x8007C9D8','end':'0x800800A8','category':'game_c','confidence':'medium','factory_ready':True,'probe_function':'fn_8007D898','evidence':[
'0x802140C8..0x802140D4 register common actions 27..30 as 0x8007DFB4/0x8007EFF8/0x8007F4C8/0x8007FE48; 0x8000D6E4..0x8000D700 dispatches this array through actor action +0x91.',
'0x8021AAB0 maps nine substage callbacks 0x8007CB6C..0x8007DC48; 0x8007E134..0x8007EC30 support action 28; local and neighboring effect/motion helpers have concrete call PCs.',
'0x8007D898 exactly matches 252 bytes of mixed-argument animation/timer/movement C; 0x8007C9D8 exactly matches 184 original linked bytes as ordinary C with pinned ProDG 3.9.3 -c -O3; it conditionally configures two model-joint effects, not an empty stub or setter.',
'0x8007C9D4 is the final selector-4B empty callback; 0x8007C9D8 begins common action effect support. Right neighbor 0x800800A8 is common action 35 in a separately prepared existing unit.'
],'reason':'Recommend the fixed game C lane for common animation/motion actions and effect support, corroborated by substantial handlers and static-table dispatch. Keep the supplied end boundary and existing neighbor; recover action/animation names and mixed integer/float callback ABI before promoting individual bodies.'}
]}
(P/'proposal.json').write_text(json.dumps(plan,indent=2)+'\n')
(P/'proposal.splits.txt').write_text('# Proposed .text ownership only; retain all existing data ownership.\n# See report.md. Independent review and harness application still required.\n\n'+''.join(f'{s["unit"]}:\n\t.text       start:{s["start"]} end:{s["end"]}\n\n' for s in plan['segments']))
print('Saved',len(plan['segments']),'proposed segments.')
