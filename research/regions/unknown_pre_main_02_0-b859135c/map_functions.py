"""Map every original function to observed static roles and reconstructed names."""
from pathlib import Path
import json,re,collections
O=Path(__file__).resolve().parent;A=O/'artifacts'
fs=json.loads((A/'inventory.json').read_text());g=json.loads((A/'call-graph.json').read_text());tables=json.loads((A/'all-tables.json').read_text());plan=json.loads((O/'proposal.json').read_text());by={f['name']:f for f in g}
notes={
0x80040494:'Common action 14: target-facing staged attack, kind 0x14 branch, contact windows and bone-0x13 ESP 0x124',
0x8004093c:'Common action 15: six-stage launch/turn/attack sequence, vertical/horizontal motion, sound and floor transition; exact 836-byte probe',
0x80040c80:'Common action 16: six-stage linked ESP/actor choreography, trigonometric positions, animation variants and cleanup',
0x8004147c:'Selector 09 primary update: frame-scaled gravity/bounds, major dispatch, attached effect cleanup and contact templates',
0x800416d0:'Selector 09 contact/response: health/contact class routing, state restoration, effect cleanup and selector fallback',
0x80041b48:'Selector 09 major 0 initializer: contact/model/health setup and action selection',
0x80041e0c:'09 major 1 dispatcher: countdown/cleanup gate, context/subtype speed factor and 4-entry action table',
0x80041ee0:'09 action 0: face target, animate, distance/random decisions and interruption helper',
0x800421b0:'09 action 1: four-stage target/orbital movement, paired model-attached ESP 0x823D and timed animation transitions',
0x80042e64:'09 action 2: eight-stage orbit/dive/rise sequence, actor spawning, contact/motion windows and interruption',
0x80043928:'09 action 3: staged animation/target-relative movement, effect helper and return to major 1',
0x80043fb4:'09 major 2 response dispatcher: flag normalization, opacity and 9-entry response table; exact 104-byte probe',
0x8004401c:'09 response 0: cleanup, animation/gravity, paired attachment removal and fallback selector/state',
0x800442c0:'09 response 1: cleanup/reaction animation, contact handling and attached ESP',
0x800445d8:'09 response 2: health/effect helper, contact reaction, animation and return',
0x80044880:'09 response 7: cleanup, reaction animation/audio/countdown, fallback to common selector',
0x80044aec:'09 response 8: randomized animation/motion and recovery transition',
0x80044cdc:'09 helper: attached-effect allocation/support and looping audio handle',
0x80044e8c:'09 cleanup: stop handle +0x7FC, clear flag 0x200/count +0xFB0, fade and clear six effect links; exact 128-byte probe',
0x80044f0c:'09 major 3 terminal sequence: six-case randomized bone debris/ESP, sound, reward/service calls and removal flags',
0x80045428:'09 major 4: transition to major/action 1/1; small wrapper, not compiler proof',
0x80045450:'09 major 5: mark actor removal flag; tiny setter, not compiler proof',
0x80045460:'09 major 6: animation-tick forwarding callback; not compiler proof',
0x80045480:'09 attached-effect updater: bone-space data, configured ESP allocations and linked fields',
0x80045684:'09 interruption helper: subtype/context/floor gate, switch to common selector and paired ESP 0x128',
0x800457b0:'Selector 0B primary update: frame/gravity/gates, major dispatch and seven contact templates',
0x80045a84:'Selector 0B contact/response: contact class/health routing, reaction states and target interactions',
0x80045ec4:'0B major 0 initializer: health/model/animation/contact templates, flags and major 1 transition',
0x80046050:'0B major 1 dispatcher: countdown/32-link cleanup gate and 14-entry action table',
0x800460b0:'0B action 0: idle/target facing, animation and range/random action choice',
0x800462bc:'0B action 2: multi-stage target-facing movement, animation, ESP and action recovery',
0x8004686c:'0B action 3: timed contact-window attack, facing, ESP and follow-up selection',
0x80046d34:'0B action 4: eleven-stage attack, player state snapshot into linked ESP, contact windows, motion and paired bone effects',
0x80047580:'0B action 5: staged animation/target motion, effects, vector/distance services and completion',
0x80047ad0:'0B action 6: animation 0x1F setup/fallthrough, end gate and timer-dependent action 1/7; exact 196-byte probe',
0x80047b94:'0B action 7: animation, sound, target/action helpers and completion',
0x80047d3c:'0B action 8: staged animation, attached effect and transition',
0x80047f78:'0B action 9: animation/facing interpolation and shared target/random action helper',
0x80048200:'0B action 10: animation, target gate, attached ESP and action selection',
0x800483bc:'0B action 11: staged target-facing motion, animation, ESP and recovery',
0x800488c8:'0B action 12: staged contact-window attack, animation, linked ESP lifecycle and follow-ups',
0x80048ef8:'0B action 13: target-facing animation/movement and distance-based action selection',
0x8004912c:'0B major 2 dispatcher: reaction setup and 8-entry response table indexed by action',
0x800491d0:'0B responses 0..3: effect/health cleanup, reaction animation/contact callback and recovery',
0x800496e4:'0B response 4: thirteen-stage launch/reaction, linked ESP, contact callback and state changes',
0x80049d70:'0B response 5: related staged health/contact/effect reaction and recovery',
0x8004a1d0:'0B response 6: thirteen-stage reaction with linked ESP, linked actor manipulation and contact callback',
0x8004a920:'0B response 7: cleanup/reward/audio/animation and completion',
0x8004aa7c:'0B major 3 terminal sequence: six-case debris, sound, effects, reward/service calls and removal flags',
0x8004af44:'0B major 4 empty callback; not compiler proof',
0x8004af48:'0B major 5 empty callback; not compiler proof',
0x8004af4c:'0B major 6 animation-tick forwarding callback; not compiler proof',
0x8004af6c:'0B reaction effect callback: attach/configure bone effects and actor links; passed at reaction call sites',
0x8004b1a4:'0B helper: bone-attached effect allocation/support and looping audio handle',
0x8004b370:'0B cleanup: stop handle +0x7FC, clear flag/count, fade and clear 32 effect links; exact 128-byte probe',
0x8004b3f0:'0B target/environment decision helper: vertical/contact samples and transitions with status return',
0x8004b654:'0B action 1 nested dispatcher: floor/target gates, +0x92 table and stage-dependent contact flag',
0x8004b770:'0B action 1 substage 0: target-facing animation/motion and shared environment decision',
0x8004b980:'0B action 1 substage 1: target-facing animation/motion and shared environment decision',
0x8004bbc4:'0B action 1 substage 2: target state/facing/motion and decision helper',
0x8004be84:'0B action 1 substage 3: animation, height predicate, facing interpolation and environment decisions',
0x8004c2f0:'0B action 1 substage 4: animation/motion and transition',
0x8004c46c:'0B action 1 substage 5: facing/animation and environment decisions',
0x8004c62c:'0B action 1 substage 6: animation and movement/transition',
0x8004c728:'0B action 1 substage 7: animation and movement/transition',
0x8004c80c:'0B height predicate: compare +0xB1C and floor +0x2D4; 32 bytes alone not compiler proof',
0x8004c82c:'0B target/random follow-up: set timer +0x7C8 and choose actions 4/3/1',
0x8004c8b8:'Variant major 0 initializer: earlier-controller templates, health 1000, subtype 0xE/0xF branches and shared setup',
0x8004ca10:'Variant major 1 dispatcher: 15-entry action table and signed health tiers <250/<666; exact 108-byte probe',
0x8004ca7c:'Variant action 0: randomized wait, target facing, animation and action-decision helper',
0x8004cc3c:'Variant predicate returning zero; not compiler proof',
0x8004cc44:'Variant action decision: target position/state, float RNG and signed tier gate -> actions 14/7/1/0',
0x8004cd88:'Variant action 1: +0x92 static table and frame-scaled saturating countdown',
0x8004cdf4:'Variant action-1 substages 0/1: randomized vertical launch, animation/facing and recovery',
0x8004cfd8:'Variant action-1 substage 2: related randomized launch/facing/recovery',
0x8004d1b0:'Variant action 14: four-stage randomized leap/trajectory, double animation tick, earlier motion helper and recovery',
0x8004d4a0:'Variant major 2 response dispatcher: flag setup and reuse of nine earlier response callbacks',
0x8004d508:'Variant major 3 terminal sequence: release linked object, clear prior-controller state, timer/ESP/audio/removal',
0x8004d6ac:'Variant major 4 empty callback; not compiler proof',
0x8004d6b0:'Variant major 5 empty callback; not compiler proof',
0x8004d6b4:'Variant major 6 animation-tick forwarding callback; not compiler proof',
0x8004d6d4:'Shared actor-setup forwarding helper to 0x800A42C4; used by variant and external actors; full signature requires caller audit',
0x8004d6f4:'0D state-transition forwarding helper to 0x800FE8C0; all observed callers are 0D family; not compiler proof',
0x8004d714:'Selector 0D primary update: frame/gates, 8-entry major table, contact templates and paired model-bone matrix motion',
0x8004db70:'Selector 0D contact/response: damage helper, contact-class routing, restored states, health and reaction selection',
0x8004de90:'0D attached bone effect allocator/configurator, called by initializer and later-container helper',
0x8004dfe0:'Shared visual effect helper: zero local vectors, allocate/configure attached ESP and parent state snapshot',
0x8004e170:'0D predicate returning zero; not compiler proof',
0x8004e178:'0D target/heading decision helper: signed mode, geometric thresholds, RNG and action transitions',
0x8004e3f4:'0D target/heading decision helper variant with geometry thresholds and action transitions',
0x8004e58c:'0D empty stack-frame helper; no compiler-family inference',
0x8004e598:'0D three-case attack/spawn helper: sound, transformed vector and actor/projectile creation/configuration',
0x8004e9c8:'0D major 0 initializer: contact templates/health/model/animation and paired attached effects',
0x8004eb24:'0D major 1 dispatcher: range/timer gate, 14-entry action table and signed health tiers <1000/<2666; exact 176-byte probe',
0x8004ebd4:'0D action 0: timers, animation, setup/gate, heading interpolation and target decision helper',
0x8004eea4:'Shared impact/debris helper: sound, bone/random position transform, ESP allocation and setup',
0x8004f084:'0D action 1: timers, animation/heading/motion and alternate target decision helper',
0x8004f2c8:'0D action 2: contact-window attack, spawn helper 0x8004E598 and later-container helper 0x800508F8',
0x8004f3ec:'0D action 3 empty callback; not compiler proof',
0x8004f3f0:'0D action 4: randomized side/animation, contact window, motion setup and linked actor interaction',
0x8004f710:'0D actions 5/6: side-dependent contact window/movement and linked actor interaction; reaches exact scope end',
}
entries=collections.defaultdict(list)
for t in tables:
 for e in t['function_entries']:
  if e.get('function'):entries[e['function']].append(f'{t["address"]}[{e["index"]}] @ {e["entry_address"]}')
def owner(a):return next((s['unit'] for s in plan['segments'] if int(s['start'],16)<=a<int(s['end'],16)),None)
rows=[]
for f in fs:
 assert f['address'] in notes,f['name']
 rows.append(dict(function=f['name'],start=f'0x{f["address"]:08X}',end=f'0x{f["end"]:08X}',size=f['size'],unit=owner(f['address']),responsibility=notes[f['address']],tables=entries[f['name']],calls=f['calls'],data_references=f['references']))
(A/'annotated-function-map.json').write_text(json.dumps(rows,indent=2)+'\n')
lines=['# Complete function map','', 'Responsibilities and names are reconstructed from original instructions and table membership. Every function is accounted for. A table entry does not prove the table is currently reached; the alternate major array remains unresolved. Blank table membership means direct/callback use or an unconfirmed helper, as described.','', '| Function / start | End exclusive | Bytes | Proposed unit | Responsibility | Static table slots |','|---|---|---:|---|---|---|']
for x in rows:lines.append('| `'+x['function']+'` | `'+x['end']+'` | '+str(x['size'])+' | `'+x['unit']+'` | '+x['responsibility']+' | '+', '.join(x['tables'])+' |')
(O/'function-map.md').write_text('\n'.join(lines)+'\n')
cross=[]
for f in g:
 for c in f['calls']:
  a,b=owner(f['address']),owner(c['address'])
  if (a or b) and a!=b:cross.append(dict(caller=f['name'],caller_owner=a or f['unit'],callee=c['target'],callee_owner=b or by.get(c['target'],{}).get('unit'),pc=f'0x{c["pc"]:08X}'))
(A/'cross-boundary-calls.json').write_text(json.dumps(cross,indent=2)+'\n')
print(json.dumps(dict(mapped=len(rows),segments=[dict(unit=s['unit'],functions=sum(r['unit']==s['unit'] for r in rows)) for s in plan['segments']],direct_calls_between_proposed_segments=[c for c in cross if owner(by[c['caller']]['address']) and owner(by[c['callee']]['address'])]),indent=2))
