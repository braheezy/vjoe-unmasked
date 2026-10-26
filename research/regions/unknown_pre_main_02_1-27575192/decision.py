"""Render this session's text-only coarse proposal from evidenced decisions."""
from pathlib import Path
import json
P=Path(__file__).resolve().parent
segments=[
 dict(unit='game/actor_controller_0d_tail',start='0x8004F998',end='0x80051930',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_80051270',evidence=[
 '0x80051270: complete 248-byte reaction/timer/input/position-shake handler matches ProDG 3.9.3 -c -O3 exactly; supporting 0x800518BC matches 116 bytes.',
 'Registry 0x8021D030 reaches earlier 0x8004D714/0x8004DB70; major/action arrays 0x80217118/138 and response arrays 0x8021717C/19C connect all 19 scoped functions to selector 0D.',
 'Large 0x8004F998 (2320 bytes) is action 7 at 0x80217154; 0x80051368 (1304 bytes) performs six bone-dependent debris/effect cases. Last helper 0x800518BC is called by the earlier 0D response at 0x8004DBB4.'
 ],reason='19 procedural actor callbacks/support functions are compatible with the pinned game C lane. Reconstructed tail name records continuity with existing earlier 0D code. Recover complete contact/model/projectile ABI and assets; retain shared calls and earlier source/history.'),
 dict(unit='game/actor_controller_0e_52',start='0x80051930',end='0x80051CE4',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_80051930',evidence=[
 '0x80051930: exact 88-byte ProDG 3.9.3 -c -O3 static-state-dispatch and removal-gate probe.',
 'Registry slots 0x8021D038 and 0x8021D258 share update 0x80051930 and empty response 0x80051988. Major array 0x80217720 is consumed at 0x8005195C.',
 '0x800519CC (760 bytes) follows parent +0x250, scales/rotates with context frame factor, responds to parent selector/state and context input masks, and marks removal when parent is absent or terminal.'
 ],reason='Nine functions form a directly registered procedural linked-actor controller. Selector aliases are observed; original filename and rendered actor identity are unresolved. Audit parent lifetime, field types and input meanings before normal matching.'),
 dict(unit='game/actor_common_actions_17_19_38',start='0x80051CE4',end='0x80053160',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_800526C4',evidence=[
 '0x800526C4: complete 484-byte staged animation/motion/ground-transition handler matches ProDG 3.9.3 -c -O3 exactly.',
 'Common action table 0x8021405C entries 17/18/19/38 (decimal), at 0x802140A0/A4/A8/F4, point to 0x80051CE4/0x800526C4/0x800528A8/0x80052DE0. Actual consumer 0x8000D700 indexes actor +0x91.',
 '0x80051CE4 (2528 bytes) implements staged contact/attack/effect logic; 0x800528A8 (956) implements airborne animation/motion; 0x80052DE0 (896) calls vector-transform/projectile helper 0x80052C64 (380).'
 ],reason='Five C-compatible common action/support functions are distinct from adjacent registered controllers. Numeric action indices are decimal and noncontiguous. Recover contact templates, spawn subtype/argument layout and assets; no original source filename is claimed.'),
 dict(unit='game/actor_controllers_10_13_and_1f',start='0x80053160',end='0x80059ED8',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_800585F4',evidence=[
 'Four families have exact ProDG 3.9.3 -c -O3 evidence: 0x80056378 (108 bytes, 10/1F), 0x800574E8 (108, 11), 0x800585F4 (168, 12), 0x80059CA4 (96, 13).',
 'Registry slots 0x8021D048/0x8021D0C0, 0x8021D050, 0x8021D058 and 0x8021D060 identify the four controller families. Major arrays 0x8021773C/0x802178B8/0x802179A0/0x80217AB0 feed static callback graphs.',
 'Large inspected examples 0x80054B8C (1872), 0x80056578 (840), 0x80057A4C (1020), 0x800593B4 (1072) use direct actor layouts, staged animation/movement/contact, model-attached effects and common engine services.'
 ],reason='72 procedural actor functions support one deliberately coarse admission group covering selectors 10..13 plus 1F alias. This is a reconstructed responsibility grouping, not one recovered translation unit. Retain per-family callback/ABI maps; recover complete contact/effect/spawn interfaces and actor assets before finer splits.'),
 dict(unit='game/actor_common_actions_31_37_support',start='0x80059ED8',end='0x8005D778',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_8005D4C4',evidence=[
 '0x8005D4C4: exact 160-byte ProDG 3.9.3 -c -O3 squared-distance/input/facing predicate. Supporting two-argument flag-mode helper 0x8005D564 matches 144 bytes.',
 'Common table 0x8021405C entries 31/32/33/34/36/37 (decimal) point to 0x8005B8BC/0x8005BA48/0x8005C608/0x8005CD2C/0x8005D0CC/0x8005D0D0. Entry 35 is outside this scope.',
 'Substage table 0x80217BE0[0..8] consumed at 0x8005BA14 explains nine earlier local handlers 0x80059ED8..0x8005B2CC and shared decision helper 0x8005B5F8. Large 0x8005BA48 (3008) and 0x8005C608 (1828) combine staged contact, movement, effects and state decisions.'
 ],reason='19 procedural common combat/motion action and support functions, including one shared five-actor spawn helper, support C admission review. The numeric interval has an external action-35 gap; no selector-14 ownership is inferred from kind comparisons. Audit multi-argument substage ABI, terrain/contact fields, descriptor strides and spawn interfaces; preserve observed external callers.'),
 dict(unit='game/actor_controller_15_front',start='0x8005D778',end='0x80060094',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_8005E190',evidence=[
 '0x8005E190: complete 220-byte staged frame-scaled vertical/horizontal movement and speed-threshold transition handler matches ProDG 3.9.3 -c -O3 exactly.',
 'Registry pair 0x8021D070 identifies 0x8005D778/0x8005D8F8. Static arrays 0x80217E80, 0x80217E9C and 0x80217EB8 are consumed at 0x8005D878/0x8005DBE4/0x8005FC08.',
 'Large 0x8005EC40 (2204) and 0x8005F4DC (1796) implement model/vector/projectile and timed movement effects. Final scoped handler 0x8005FCF0 (920) calls next-container attached-effect helper 0x80060094 at 0x8005FD8C.'
 ],reason='18 C-compatible actor controller functions form an explicitly partial front. The helper at 0x80060094 remains outside scope and earlier research already records its selector-15 support role. Recover movement matrices, contact/projectile and audio ABI and assets; do not expand this plan beyond the supplied end.')]
proposal=dict(unit='unknown/pre_main_02_1',summary='Report, proposal and text-only split fragment saved under research/regions/unknown_pre_main_02_1-27575192/. Six reconstructed game C groups cover all 142 functions / 67,324 bytes. Eleven exact ProDG 3.9.3 -O3 probes reproduce 1,940 bytes, with supporting large-handler/table/ABI inspection. Read-only coverage and harness plan validation passed. Independent admission review and harness application remain required; no canonical edits or full builds.',segments=segments)
(P/'proposal.json').write_text(json.dumps(proposal,indent=2)+'\n')
(P/'proposal.splits.txt').write_text('# Proposed .text ownership only. All existing data ownership is retained.\n# See research/regions/unknown_pre_main_02_1-27575192/report.md\n\n'+''.join(f'{s["unit"]}:\n\t.text       start:{s["start"]} end:{s["end"]}\n\n' for s in segments))
if __name__=='__main__':print(json.dumps(dict(segments=len(segments),proposed_only=True)))
