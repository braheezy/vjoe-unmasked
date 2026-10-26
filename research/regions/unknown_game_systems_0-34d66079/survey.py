"""Write complete function dispositions and a compact large-handler survey."""
from pathlib import Path
import json,collections,re
HERE=Path(__file__).resolve().parent;A=HERE/'artifacts'
fs=json.loads((A/'inventory.json').read_text());g=json.loads((A/'call-graph.json').read_text());plan=json.loads((HERE/'proposal.json').read_text());fam={q['function']:q for q in json.loads((A/'om-families.json').read_text())};pairs=json.loads((A/'player-action-pairs.json').read_text())
def owner(a):return next(s['unit'] for s in plan['segments'] if int(s['start'],16)<=a<int(s['end'],16))
roles={
 'fn_800F4578':'conditional OM spawn from 0x18-byte descriptors and resource lookup',
 'fn_800F46B0':'remove OM records selected by +0x94 predicate',
 'fn_800F4758':'descriptor spawn and initial type callback',
 'fn_800F47C8':'build 0x2C-byte spawn descriptor; allocate and initialize callback',
 'fn_800F48A4':'build spawn descriptor; allocate without initial callback',
 'fn_800F4974':'null-checked OM type dispatch',
 'fn_800F49B4':'OM pool lookup by +0x94',
 'fn_800F4A14':'OM pool lookup by +0x94 and +0x95',
 'fn_800F4A80':'OM pool lookup by +0x94 and signed +0x798',
 'fn_800F4AF0':'OM pool tick, type dispatch and context flag housekeeping',
 'fn_800F4C28':'clear OM pool and establish free-list links',
 'fn_800F5528':'set time/substate and snapshot vectors on parent/three children',
 'fn_800F7C38':'OM-style initialization in table 0x80226234; no direct consumer found',
 'fn_800F7C90':'empty callback in unreferenced table 0x80226234',
 'fn_800F7C94':'state-1 callback in unreferenced table 0x80226234',
 'fn_800F7CA0':'state-1 callback in unreferenced table 0x80226234',
 'fn_800F89C4':'compose Z then Y then X axis rotations',
 'fn_800F8A3C':'compose Y then X then Z axis rotations',
 'fn_800F8AB4':'concatenate scale matrix',
 'fn_800F8B00':'conditional transform composition and 0x30-byte matrix copy',
 'fn_800F8D34':'initialize pad calls and globals 20/4/0 (global purpose unresolved)',
 'fn_800F8D7C':'poll, clamp, normalize four pads; button edges/repeat and game input suppression',
 'fn_800F9330':'conditional port-0 motor countdown',
 'fn_800F93A4':'animation helper selecting game resource +0x168 for index above 0x6F',
 'fn_800F93F8':'consume queued player/record entries and clear flags',
 'fn_800F947C':'player interaction/reward dispatcher with object type classification',
 'fn_800F9D48':'reset/clamp player action counters',
 'fn_800FA450':'increment combo/reward timer fields and issue cue',
 'fn_800FA4B4':'credit pending +0x28E8 amount into context currency +0xF8',
 'fn_800FB054':'large player/world interaction and state decision helper',
 'fn_800FBEAC':'per-frame player status timers, effects, resources and reactions',
 'fn_800FC564':'difficulty-sensitive meter deduction and overflow into context halfword',
 'fn_800FC6E8':'large player contact/damage response and state selection',
 'fn_800FD5D8':'initialize 60-record history from animation/transform snapshot',
 'fn_800FD6DC':'shift history via 0x805C8000 scratch then insert current state',
 'fn_800FD838':'release 20 owned pointers at +0x8B4',
 'fn_800FD890':'release two arrays of 32 owned pointers',
 'fn_800FD90C':'apply a 0x64-byte history snapshot',
 'fn_800FDAE8':'history playback/restoration and game-context status',
 'fn_800FE1AC':'player auxiliary effect/resource control',
 'fn_800FE634':'clear action-chain flags and counters',
 'fn_800FE664':'two optional sound cues and packed animation selection',
 'fn_800FE6DC':'animation-frame interval predicate from packed byte range',
 'fn_800FE750':'animation-frame interval predicate gated by +0x796',
 'fn_800FE808':'move actor using Y rotation and local offset',
 'fn_800FE8C0':'set action/state bytes and zero two lower substates',
 'fn_800FE8D8':'set all four action/state bytes',
 'fn_800FE8EC':'move/copy actor position and rotation state',
 'fn_800FE970':'emit transformed contact/effect data',
 'fn_800FEA9C':'classify object ID using persistent context collection bits',
 'fn_800FF638':'input-driven action transition/guard helper',
 'fn_800FFF8C':'input-driven action transition/guard helper',
 'fn_80100D68':'input-driven action transition/guard helper',
 'fn_80101DDC':'set motion/facing flags and enter action 1/6',
 'fn_80104FE0':'reset counters and select action by player flags',
 'fn_80105064':'guarded action 1/0x10 transition',
 'fn_80105D04':'guarded action transition helper'
}
for p in pairs:
 for field,role in [('selector_name','selector'),('runner_name','runner')]:
  n=p[field]
  if n and any(f['name']==n for f in fs):roles.setdefault(n,'player action '+p['index']+' '+role)
rows=[]
for f in fs:
 n=f['name'];role=roles.get(n)
 if not role and f['address']<0x800F89C4:
  q=fam[n]
  if q['registry_root']:role='OM type root '+','.join(q['direct_registry_selectors'])
  elif q['selectors']:role='OM state/helper associated with '+','.join(q['selectors'][:8])+(' (shared)' if len(q['selectors'])>8 else '')
  else:role='OM-layout helper; affiliation unresolved'
 if not role:role='player support/helper; exact semantics unresolved'
 rows.append(dict(function=n,start=f'0x{f["address"]:08X}',end=f'0x{f["end"]:08X}',bytes=f['size'],unit=owner(f['address']),role=role,calls=[dict(pc=f'0x{c["pc"]:08X}',target=c['target']) for c in f['calls']]))
(A/'function-dispositions.json').write_text(json.dumps(rows,indent=2)+'\n')
text=['# Complete function map','', 'All extents are start-inclusive/end-exclusive and match the original DOL. Names below are reconstructed responsibilities; unresolved semantics do not imply an unsupported language. Every function is assigned to exactly one proposed group. Data-word family associations are evidence leads rather than proof that a callback executes.','']
for s in plan['segments']:
 text += ['## '+s['unit'],'','| Function | End | Bytes | Observed role / bounded inference |','| --- | --- | ---: | --- |']
 for r in rows:
  if r['unit']==s['unit']:text.append('| `'+r['function']+'` | `'+r['end']+'` | '+str(r['bytes'])+' | '+r['role']+' |')
 text.append('')
(HERE/'function-map.md').write_text('\n'.join(text)+'\n')
# Save a survey of every >=512-byte function, including state loads, calls and stores.
large=[]
for f in fs:
 if f['size']<512:continue
 inst=f['instructions'];states=[dict(pc=f'0x{i["pc"]:08X}',instruction=i['instruction']) for i in inst if re.search(r'\b(lbz|stb|lhz|lha|sth)\b.*\b0x(?:90|91|92|93|9c|9a)\(',i['instruction'])]
 stores=collections.Counter(i['instruction'].split(', ',1)[-1] for i in inst if re.match(r'st(?:w|b|h|fs) ',i['instruction']))
 large.append(dict(function=f['name'],size=f['size'],role=roles.get(f['name'],'OM state/helper'),state_accesses=states,calls=[dict(pc=f'0x{c["pc"]:08X}',target=c['target']) for c in f['calls']],stores=stores))
(A/'large-handler-survey.json').write_text(json.dumps(large,indent=2)+'\n')
print(json.dumps(dict(mapped=len(rows),mapped_bytes=sum(r['bytes'] for r in rows),large_handlers=len(large))))
