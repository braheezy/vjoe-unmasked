"""Write the final, text-only recommendation. Does not apply ownership changes."""
from pathlib import Path
import json
P=Path(__file__).resolve().parent
segments=[
 dict(unit='game/actor_controllers_15_tail_16',start='0x80060094',end='0x800619F0',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_80060250',
 evidence=[
 '0x80060250: exact 156-byte ProDG 3.9.3 -c -O3 C probe; subtype range/contact-pointer tests and three state transitions. Supporting 0x80060094 matches 96 bytes.',
 '0x8021D078 registers 0x800600F4/0x80060250 as selector 16. Static arrays 0x80218010/2C/3C/44 explain its state/action/response graph; 0x80060C7C is a 932-byte staged movement/contact/effect handler.',
 '0x80060094 is called at 0x8005FD8C by preceding selector-15 action 8, reached through 0x80217E9C. Identical attachment helper 0x80061614 belongs to 16. Last 16 orientation helper 0x8006186C ends at 0x800619F0.'
 ],reason='22 procedural actor/effect functions, including the explicit selector-15 support tail and complete scoped selector-16 family, are recommended for independent game C admission. The name is a reconstructed coarse aggregate. Recover complete actor/contact/animation interfaces and identify assets; preceding selector-15 ownership remains outside scope.'),
 dict(unit='game/actor_controller_17_d1',start='0x800619F0',end='0x80065A98',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_80064F54',
 evidence=[
 '0x80064F54: exact 324-byte ProDG 3.9.3 -c -O3 C probe covering parent and four child callback arrays plus three frame-scaled timer clamps. Supporting 0x80065098 matches 140 bytes.',
 'Registry pairs 0x8021D080 and 0x8021D650 share update 0x800619F0/response 0x80061B7C. Major table 0x80218504, parent actions 0x80218520 and child arrays 0x80218540/550/560/570 are directly consumed.',
 '0x80061D7C creates seven linked actors; 0x800627D4 and 0x80065124 implement substantial staged child motion, fades, spawning and effects. Final 0x800658EC scans 0x1270-byte actor records and ends at the next update 0x80065A98.'
 ],reason='40 functions form a linked multi-part actor controller for selectors 17/D1. Exact nontrivial C probes and inspected large procedural bodies support admission. Recover spawn/template and parent-child callback declarations; shared contact helper 0x80061C60 also has three callers from the next group, so this is a responsibility boundary rather than an original file claim.'),
 dict(unit='game/actor_controller_18_97',start='0x80065A98',end='0x80069AC8',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_8006915C',
 evidence=[
 '0x8006915C: exact 192-byte ProDG 3.9.3 -c -O3 C probe covering static action dispatch, float-epsilon timer clamp, vector displacement and attachment propagation.',
 'Registry pairs 0x8021D088 and 0x8021D480 share 0x80065A98/0x80065E50. Tables 0x80218908/924/958 directly select major/actions/late callbacks; kind 97 branches are visible in 0x80065A98 and 0x800686BC.',
 'Large bodies 0x80068020 (1520 bytes), 0x800686BC (824) and 0x800692CC (1048) implement timed randomized emission, height/motion and terminal effects. Final table member 0x800699C0 ends at selector-1A update 0x80069AC8.'
 ],reason='40 procedural linked-actor action/motion/effect functions support independent game C admission. The selector-based name is reconstructed; no character or original filename is recovered. Complete the linked actor, attachment, contact and float/double helper interfaces and preserve the earlier shared-response dependency.'),
 dict(unit='game/actor_controllers_1a_25_and_aliases',start='0x80069AC8',end='0x80070094',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_8006F674',
 evidence=[
 '0x8006F674: exact 228-byte ProDG 3.9.3 -c -O3 C probe with by-value vector arguments/return, rotation matrix, SDK-vector calls and linked actor position update. Supporting 0x8006B878 (108 bytes) and 0x8006FD88 (164) also match.',
 'Registry 0x8021D098..0x8021D0F0 identifies scoped families 1A/1B/1C/1D/1E/21-23/24/25. Slots 0x8021D108/120 alias 28/2B; 0x8021D13C shares the 1D response with external selector 2E. Selectors 1F/20 have external updates.',
 '0x80069C60, 0x80069E1C, 0x8006AB60, 0x8006B994, 0x8006C2EC and 0x8006CCA4 show staged animation, motion/contact, static kind-indexed effects and templates. 0x8006DE00/0x8006E1C0/0x8006EDB0 build and move linked objects with event/audio/effect state.',
 'All remaining indirect calls are fixed global tables or the local copy of 0x801FBE10. 0x8006FE90 is a linked/bone-relative motion action; final empty callback 0x80070090 ends where selector-26 update 0x80070094 begins.'
 ],reason='84 functions form eight smaller update families and their effect/motion/event helpers; selector aliases and gaps are explicit in the report. Exact C probes span early contact, the substantial selector-24 aggregate/motion helper, and the final update family. Recommend coarse C admission, retaining original data ownership. Recover 0x70-stride template addressing, mixed spawn ABI, full linked-object/resource types and asset identities before finer splits.'),
]
proposal=dict(unit='unknown/pre_main_03_0',summary='Four reconstructed game C groups exactly cover 186 functions and 65,536 original-DOL-checked bytes. Eight exact pinned ProDG 3.9.3 -O3 probes cover 1,408 bytes. Report, function/family maps, reproducible generators, compact receipts and text-only split proposal are saved beside this file. Factory admission is recommended for independent review; no canonical changes or builds were performed.',segments=segments)
(P/'proposal.json').write_text(json.dumps(proposal,indent=2)+'\n')
(P/'proposal.splits.txt').write_text('# Proposed only; .text ownership within unknown/pre_main_03_0.\n# Reconstructed responsibilities, not recovered original filenames.\n# Retain ALL existing data ownership, including original .rodata 0x801FB1C4..0x801FC36C.\n\n'+'\n\n'.join(f'{s["unit"]}:\n\t.text       start:{s["start"]} end:{s["end"]}' for s in segments)+'\n')
if __name__=='__main__': print('Wrote four-segment proposal; no canonical files changed.')
