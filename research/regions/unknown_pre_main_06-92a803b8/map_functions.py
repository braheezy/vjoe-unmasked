"""Build an exhaustive map from observed code/tables; labels are reconstructed."""
from pathlib import Path
import json,re,collections
OUT=Path(__file__).resolve().parent
A=OUT/'artifacts'
funcs=json.loads((A/'inventory.json').read_text())
graph=json.loads((A/'call-graph.json').read_text())
tables=json.loads((A/'referenced-tables.json').read_text())
plan=json.loads((OUT/'proposal.json').read_text())
byname={x['name']:x for x in graph}
entries=collections.defaultdict(list)
for t in tables:
 for e in t['function_entries']:
  entries[e['function']].append(f"{t['address']}[{e['index']}] at {e['entry_address']}")
notes={
0x800C0264:'DB major 2: flag set and subtype-dependent transition (3,0)/(1,2)',
0x800C02B4:'DB major 3: timed attached-effect allocation/audio/removal substages',
0x800C04C0:'DC update: fixed major dispatch, matrix identity/translation, removal flag',
0x800C053C:'DC init: bind actor +0x220 matrix to model +0xC, set major/flags',
0x800C0560:'DC action: cyclic ramp, subtype-directed volume/contact sweep and randomized ESP spawning',
0x800C0CB8:'DC helper: normalize direction and test 32 radial contact samples',
0x800C0EBC:'DD update: frame/gate/major dispatch, two contact templates and cleanup',
0x800C0FC0:'DD response: health/contact update and action transition',
0x800C1018:'DD init: contact templates, model/flags/health setup and transition',
0x800C10A8:'DD action dispatcher indexed by actor +0x91',
0x800C10E0:'DD initial movement/effect/audio action with flags and transition',
0x800C1288:'DD action: gravity/floor clamp, paired attached effects, staged DB actor spawning',
0x800C1640:'DD action: stepped vertical descent, context bit clear and actor removal',
0x800C16C0:'DD major 2: clear +0x830 and select action (1,1)',
0x800C16F0:'DD major 3: randomized death/effect sequence with audio and model helpers',
0x800C1A14:'F9 update: major dispatch and linked allocation cleanup/contact',
0x800C1A8C:'F9 response: play sound 0x6E when contact halfword is nonzero',
0x800C1AC0:'F9 init: allocate linked geometry/effect and initialize fields',
0x800C1B68:'F9 action: staged target-relative/sinusoidal movement, 32-vector history and two geometry updates',
0x800C2344:'FA update: fixed major dispatch and removal',
0x800C23A0:'FA init: model request 0x42, scale/flags and major transition',
0x800C2454:'FA action: model update, frame-scaled movement, mode-gated alpha decay/removal',
0x800C2560:'Shared default actor update: fixed major dispatch and pool removal',
0x800C25F0:'Default major 6: model-update forwarding callback; not compiler proof',
0x800C2610:'Variadic debug text wrapper with fixed glyph dimensions 8/14',
0x800C26B8:'Variadic debug text wrapper with explicit glyph dimensions',
0x800C2770:'Store text x/y/style/bank/options in shared formatter state',
0x800C2790:'Custom format parser: signs, width, precision, s/c/d/X/x/b/f/v and queue emission',
0x800C2ED4:'Decimal float formatter: rounding table, sign/width/padding, clamped integer and fractional digits',
0x800C3194:'Initialize debug font texture/LOD and glyph scale matrix',
0x800C3294:'Queue formatted text: 128-slot bank scan, 7-byte header, copy/NUL and allocation cursor',
0x800C3358:'Compare effect animation id +0x222 against requested id with bit 15 removed',
0x800C3370:'Submit active ESP draw callbacks with transforms/depth/gates and actor attachment checks',
0x800C35F4:'Resolve effect texture/palette asset offsets and initialize GX texture/UV matrix',
0x800C37E0:'Draw effect quad in orthographic mode; texture/UV flips, color and FIFO vertices',
0x800C3C08:'Draw transformed/world effect quad with attachment/billboard matrices and FIFO vertices',
0x800C418C:'Bind effect texture/palette/UV matrix through context id-to-slot table',
0x800C429C:'Store animation resource pointer in context slot selected by id map',
0x800C42C4:'Attachment lifetime countdown and delayed detach/transform conversion',
0x800C4358:'Detach effect from parent matrix; preserve world position/orientation and wrap angles',
0x800C45D4:'Configure GX channel state and pack effect float RGBA into a color argument',
0x800C468C:'Reset 0x500-entry resource map to 0xFFFF and resource count to zero',
0x800C46C4:'Update active 0x388-byte ESP pool records via signed type +0xC9 and snapshot transform fields',
0x800C4898:'Iterate relative texture/palette records until 0xFFFF and register resources',
0x800C490C:'Assign animation id to resource slot and install texture/palette data/flags',
0x800C49D4:'Initialize sprite animation and randomized starting frame',
0x800C4A34:'Validate ESP animation resource; format on-screen and console diagnostics on failure',
0x800C4AE4:'Bind animation descriptor, dimensions/origin/flags, atlas subdivision and initial tick',
0x800C4C4C:'Sprite animation tick: atlas coordinates, variable frame durations, reverse/loop/end status',
0x800C503C:'Allocate model-attached ESP, validate animation and initialize attachment/ids',
0x800C513C:'Allocate position-based ESP and initialize current/previous position and ids',
0x800C5228:'Allocate screen/projected ESP with draw callback 0x800C37E0 and layer',
0x800C52FC:'Configure flags/alpha/random speed/scale/lifetime, bind animation and update helper',
0x800C53F8:'Release actor 16-effect links by setting fade factor 0.95 and nulling slots',
0x800C5430:'Mark all active pool effects with matching animation id for removal',
0x800C54D4:'Find active matching-animation effect with required flags',
0x800C5588:'Find active matching-animation effect',
0x800C562C:'Remove active effects with animation/resource id +0x224 in 0x400..0x48F',
0x800C56C0:'Remove active effects whose draw callback equals world renderer 0x800C3C08',
0x800C5758:'ESP type 0/general tick: state dispatch, lifetime, surface/mode checks and fade/scale removal',
0x800C5940:'Integrate motion/rotation/scale/color with frame factor or per-tick path; animation status',
0x800C5C38:'Switch to fading state; clear visibility flag and set fade/scale rates',
0x800C8834:'Target-seeking pickup motion; distance/time completion updates counters by animation id',
0x800C95D0:'Pickup/UI feedback: animate counters and create digit/indicator ESP objects',
0x800CA86C:'Pickup reward routing: sounds, health/time/counters, inventory/status and digit displays',
0x800CC1F0:'Numeric overlay controller: choose motion helper/digit watcher and fade state',
0x800CC518:'Numeric overlay staged entrance/drift/oscillation/exit with alpha/scale',
0x800CCE00:'Compare hundreds digit of linked display value and start transition on change',
0x800CCE88:'Compare tens digit of linked display value and start transition on change',
0x800CCF10:'Compare ones digit of linked display value and start transition on change',
0x800CE1B4:'ESP type 34: variant-dependent delayed move, expand/alpha ramp, audio and oscillation',
0x800CEB24:'Context flag visibility gating and multiplicative alpha fade',
0x800CF8E0:'ESP type 40: nested staged position/scale interpolation, fade and linked-state invalidation',
}
rows=[]
for f in funcs:
 a=f['address']; unit=next(s['unit'] for s in plan['segments'] if int(s['start'],16)<=a<int(s['end'],16))
 ins=f['instructions']; stores=[x for x in ins if x['instruction'].startswith(('stw ','stb ','sth ','stfs ')) and '(r1)' not in x['instruction']]
 if a in notes: role=notes[a]
 elif len(ins)==1 and ins[0]['instruction']=='blr': role='Empty callback (table role below); no language/compiler inference'
 elif f['size']<=16:role='Short state/field callback: '+'; '.join(x['instruction'] for x in ins if x['instruction']!='blr')
 elif a>=0x800C5758:
  primary=[t for t in tables if t['symbol']=='lbl_80220F40'][0]
  types=[e['index'] for e in primary['function_entries'] if e['function']==f['name']]
  role=('ESP type '+','.join(str(n) for n in types)+' update callback' if types else 'ESP state/helper body')
  if any('fn_800C49D4'==c['target'] for c in f['calls']):role+='; initialize animation/random frame'
  if any('fn_800C4C4C'==c['target'] for c in f['calls']):role+='; tick sprite animation'
  if any('fn_8019CAC0'==c['target'] for c in f['calls']):role+='; remove effect when gated'
  fields=list(dict.fromkeys(re.findall(r', (0x[0-9a-f]+)\(r(?:3|30|31)\)', '\n'.join(s['instruction'] for s in stores))))
  if fields:role+='; observed stores '+','.join(fields[:8])
 else:role='Actor state callback; see table membership and complete instruction/call survey'
 row=dict(name=f['name'],start=f"0x{a:08X}",end=f"0x{f['end']:08X}",bytes=f['size'],unit=unit,responsibility=role,table_entries=entries[f['name']],calls=list(dict.fromkeys(c['target'] for c in f['calls'])))
 rows.append(row)
(A/'annotated-function-map.json').write_text(json.dumps(rows,indent=2)+'\n')
lines=['# Complete function map','', 'All labels describe reconstructed responsibilities. Every address, extent, static table slot, direct callee and instruction-store observation comes from the original linked inputs. Table slot counts include repeats; a short callback does not identify language/compiler. Detailed assembly/surveys remain generated local artifacts.','', '| Function / start | End exclusive | Bytes | Proposed unit | Responsibility and table evidence | Direct callees |','|---|---|---:|---|---|---|']
for r in rows:
 evidence='; static entries '+', '.join(r['table_entries']) if r['table_entries'] else ''
 lines.append(f"| `{r['name']}` / `{r['start']}` | `{r['end']}` | {r['bytes']} | `{r['unit']}` | {r['responsibility']}{evidence} | {', '.join(r['calls']) or 'none'} |")
(OUT/'function-map.md').write_text('\n'.join(lines)+'\n')
# Keep exact cross-boundary call PCs; table edges are separately documented.
def owner(a):
 return next((s['unit'] for s in plan['segments'] if int(s['start'],16)<=a<int(s['end'],16)),None)
cross=[]
for f in graph:
 for c in f['calls']:
  a,b=owner(f['address']),owner(c['address'])
  if (a or b) and a!=b:cross.append(dict(caller=f['name'],caller_owner=a or f['unit'],callee=c['target'],callee_owner=b or byname.get(c['target'],{}).get('unit'),pc=f"0x{c['pc']:08X}"))
(A/'cross-boundary-calls.json').write_text(json.dumps(cross,indent=2)+'\n')
print(json.dumps(dict(rows=len(rows),cross_calls=len(cross),proposed_cross_calls=[x for x in cross if x['caller_owner'] in {s['unit'] for s in plan['segments']} and x['callee_owner'] in {s['unit'] for s in plan['segments']}]),indent=2))
