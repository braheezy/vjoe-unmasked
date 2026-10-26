"""Render every scoped function with observed callback membership and neutral roles."""
from pathlib import Path
import json,collections
P=Path(__file__).resolve().parent;A=P/'artifacts'
fs=json.loads((A/'inventory.json').read_text());tables=json.loads((A/'logical-tables.json').read_text());registry=json.loads((A/'actor-registry.json').read_text());plan=json.loads((P/'proposal.json').read_text())
roles={
'fn_8004F998':'0D action 7: staged facing/animation/contact sequence, repeated contact counters and earlier effect/projectile helpers; +0x92 stages 0..8.',
'fn_800502A8':'0D action 8: staged animation, attached effect and transformed vector/movement, earlier 0D projectile helper.',
'fn_800505D4':'0D action 9: animation/contact-template sequence and state restoration.',
'fn_80050788':'0D action 10: preceding-family cleanup/animation and movement/interaction setup.',
'fn_800508F8':'0D flag/mode reset: +0x17C/+0x7A8 masks, sign-selected +0x9B4, +0x9B6 bit, +0x1041/+0x9DC/+0x1050 clear. Also called before scope.',
'fn_8005095C':'0D action 12: flag/mode helper, earlier paired effects, animation and timed movement.',
'fn_80050BCC':'0D shared reaction: repeated-hit counter, audio choice, target-relative displacement, timer/animation recovery.',
'fn_80050D78':'0D shared extended reaction: staged animation/contact/movement and target-relative heading recovery.',
'fn_80051100':'0D response slot 8: contact template, animation 14, easing/radian-wrap loops, frame-scaled retreat and state change. 368-byte candidate remains 31-byte DIFF.',
'fn_80051270':'0D response slot 9: input-rearmed countdown and alternating five-unit Z shake; 248-byte exact primary probe.',
'fn_80051368':'0D terminal sequence: six model-bone-dependent debris/effect cases, fade/velocity setup, timed final removal flags.',
'fn_80051888':'0D helper calls earlier paired-effect creator 0x8004DE90, then clears actor halfword +0x9BE. Sole observed caller outside scope; forwarding argument registers must be preserved.',
'fn_800518BC':'Kind-0D four-way mode (+0x9B4) predicate using +0x9DC/+0x9D4; 116-byte exact support.',
'fn_80051930':'Registered 0E/52 update: static major callback plus removal cleanup gate; 88-byte exact primary.',
'fn_80051988':'Registered 0E/52 response: empty callback.',
'fn_8005198C':'0E/52 initializer: clear flag mask, select major/action (1,0).',
'fn_800519CC':'0E/52 parent-linked animation: frame-scaled scale/rotation, parent state/input-driven audio, shrink/rearm and missing/terminal-parent removal.',
'fn_80051CC8':'0E/52 major 3: set actor +0x7A8 sign/removal flag.',
'fn_80051CE4':'Common action 17 decimal: five-stage contact/attack/effect sequence, randomized pattern table, timed trail ESP 0x119 and actor-kind branches.',
'fn_800526C4':'Common action 18 decimal: stage-fallthrough animation, heading/motion flags, frame-scaled movement and floor/airborne state transitions; 484-byte exact primary.',
'fn_800528A8':'Common action 19 decimal: nine-stage airborne animation and acceleration/movement, contact template and ground-state transitions.',
'fn_80052C64':'Action-38 projectile helper: matrix transforms/scales two vectors, selects spawn kind/subtype, sets parent +0x7A4 and orientation/ground fields.',
'fn_80052DE0':'Common action 38 decimal: twelve-stage subtype-dependent animation/flag sequence, attached ESP 0x128, transformed projectile via 0x80052C64.',
'fn_80054B8C':'10/1F action 5: target-relative matrix motion, linked effects 0x122/0x103, timed interpolation/trigonometric movement and terminal routing.',
'fn_80055FB4':'10/1F terminal action 1: zero scales, conditionally call audio-stop service, clear flags and mark removal.',
'fn_80056378':'10/1F response/terminal support: audio plus lazy attached ESP 0x105 at +0x834 with effect +0x98=2.5; 108-byte exact.',
'fn_80056578':'11 response: contact flags, timeout/response transitions, target-bone squared-distance gate and sine-driven scale oscillation.',
'fn_800574E8':'11 response support: audio plus lazy attached ESP 0x105; 108-byte exact.',
'fn_80057A4C':'12 action 1: target-bone distance, randomized/aimed trajectory, frame timers, matrix-transformed acceleration, follow-up spawn/count choice.',
'fn_800585F4':'12 major 2: ESP 0x124 and byte countdown, floor+40 recovery and state change; 168-byte exact primary.',
'fn_80058758':'12 effect helper: attached ESP 0x240, flags +0xD0, lifetime +0xD4, variant +0x10B and float parameters.',
'fn_800587D0':'12 five-state opacity/flag helper used by action 1: halfword +0xA2, byte +0x277, timer +0xB0 and context-input gate.',
'fn_80058B20':'13 response: contact halfword and descriptor flag choose major/action (2,5) or (2,4).',
'fn_800593B4':'13 action 3: staged facing reversal, ESP 0x242/0x22E, model-bone offset, periodic spawn and linked-effect deletion, final flag restoration.',
'fn_800597E4':'13 response dispatcher: flag setup then action-indexed static response array.',
'fn_80059CA4':'13 lazy attached ESP helper: ESP 0x105, mode 3, +0x98=2.5; 96-byte exact.',
'fn_80059D04':'13 model/contact helper: copy 0x38-byte descriptor, transform bone-relative vector, register descriptor with contact service.',
'fn_8005B5F8':'Common action-31 terrain/target decision helper: target height, floor/ceiling/platform fields and directional counters choose state/return code.',
'fn_8005B8BC':'Common action 31 decimal: target height/input/airborne gates, compute absolute Z separation in f1 and height gate in r4, dispatch nine substages by +0x92.',
'fn_8005BA48':'Common action 32 decimal: nine-stage animation, callback-timed bone effects, attached/link effects, context-driven spawn and contact window/descriptor processing.',
'fn_8005C608':'Common action 33 decimal: six-stage contact/attack sequence; uses 160-byte facing predicate, variant-indexed contact records and callback/audio/movement services.',
'fn_8005CD2C':'Common action 34 decimal: vector/heading setup, attached effects, actor/terrain queries and orientation-flag helper.',
'fn_8005D0CC':'Common action 36 decimal: empty callback (action 35 is external at 0x800800A8).',
'fn_8005D0D0':'Common action 37 decimal: staged animation/motion/effects, contact descriptor, ground/airborne transition.',
'fn_8005D4C4':'Squared-distance <32400 plus context input/facing-side predicate; 160-byte exact primary.',
'fn_8005D564':'Shared two-argument three-way orientation/behavior flag-mode helper; 144-byte exact supporting probe; six earlier external callers.',
'fn_8005D5F4':'Shared five-actor spawn helper, loop indices 0..4; only observed direct caller 0x8009696C is external. Kept with coarse common-action/support block without claiming original ownership.',
'fn_8005D778':'Registered selector-15 update: frame/frozen gates, static major array, contact registration/removal/animation services.',
'fn_8005D8F8':'Selector-15 response: contact/subtype/flag gates, color-byte clamps and sine-driven scale oscillation.',
'fn_8005E190':'Selector-15 action 2: complete stage-fallthrough vertical/horizontal integration and speed-threshold state transition; 220-byte exact primary.',
'fn_8005EC40':'Selector-15 action 5: target-relative transform/effects/interpolation/trigonometric movement and pitch settling; 2204 bytes.',
'fn_8005F4DC':'Selector-15 action 6: five stages of randomized trajectory, vector normalization/cross product/math, angle wrap and recovery gates; 1796 bytes.',
'fn_8005FCF0':'Selector-15 terminal action 1: two-stage launched movement/effects; calls next-scope effect helper 0x80060094 at 0x8005FD8C.',
}
# Numeric labels are observed callback indices, not character/asset names.
membership=collections.defaultdict(list)
for t in tables:
 for e in t['function_entries']:
  if e['scope']:membership[e['function']].append(f'{t["role"]} [{e["index"]}] @ {e["entry_address"]}')
for r in registry:
 for slot in ('update','response'):
  addr=int(r[slot],16)
  f=next((f for f in fs if f['address']==addr),None)
  if f:membership[f['name']].append(f'registry {r["selector"]} {slot} @ {r["address"]}')
result=[]
for f in fs:
 group=next(s['unit'] for s in plan['segments'] if int(s['start'],16)<=f['address']<int(s['end'],16))
 role=roles.get(f['name'])
 if not role:
  if f['size']==4:role='Empty actor callback (blr).'
  elif f['size']==32:role='Actor callback forwards to animation tick; argument/return ABI requires full caller context.'
  elif f['size']==56:role='Static action-indexed callback dispatcher; no object-loaded vtable.'
  else:role='Procedural actor callback; '+('; '.join(membership[f['name']]) or 'support helper')+'. Direct services: '+', '.join(dict.fromkeys(c['target'] for c in f['calls']))+'. Exact behavior/asset names remain unresolved.'
 result.append(dict(function=f['name'],address=f'0x{f["address"]:08X}',end=f'0x{f["end"]:08X}',size=f['size'],segment=group,role=role,callback_membership=membership[f['name']],calls=f['calls']))
(A/'annotated-function-map.json').write_text(json.dumps(result,indent=2)+'\n')
lines=['# Complete function map','', 'All names/roles below are reconstructed responsibilities. State/table indices are binary observations. Every listed extent was checked against the original DOL; no canonical symbols are renamed.','', '| Function / start | End exclusive | Bytes | Proposed unit | Observed responsibility and callback evidence |','|---|---|---:|---|---|']
for x in result:lines.append(f'| `{x["function"]}` / `{x["address"]}` | `{x["end"]}` | {x["size"]} | `{x["segment"]}` | {x["role"]} '+(' Membership: '+ '; '.join(x['callback_membership']) if x['callback_membership'] else '')+' |')
(P/'function-map.md').write_text('\n'.join(lines)+'\n')
print(json.dumps(dict(functions=len(result),bytes=sum(f['size'] for f in result),empty_callbacks=sum(f['size']==4 for f in result))))
