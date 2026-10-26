"""Complete dispositions and large-handler excerpts; no canonical writes."""
from pathlib import Path
import collections
import json
import re

HERE=Path(__file__).resolve().parent
A=HERE/'artifacts'
fs=json.loads((A/'inventory.json').read_text())
plan=json.loads((HERE/'proposal.json').read_text())
pairs=json.loads((A/'player-action-pairs.json').read_text())
registry=json.loads((A/'stage-registry.json').read_text())
tables=json.loads((A/'tables.json').read_text())

roles={
'fn_80109480':'spawn/configure player-associated effect using fn_800C503C; helper of action 0x19/0x1A',
'fn_8010AF28':'input/unlock/state gate, float timer, and transition to action 0x1F; exact 216-byte C',
'fn_8010C714':'randomized player-associated effects; helper of secondary action 4',
'fn_8010D1BC':'empty initialization hook; called by stage lifecycle initializer',
'fn_8010D1C0':'initialize global player state, scene/model/resource links and OM children',
'fn_8010D424':'global player tick, lifecycle dispatch, movement and contact descriptor submission',
'fn_8010DBB8':'player lifecycle 0 initialization, history/resource setup and HUD construction',
'fn_8010DF1C':'player lifecycle 1: paired selector/runner dispatch and history maintenance',
'fn_8010DF88':'player lifecycle 2: secondary action dispatch; variant-dependent position update',
'fn_8010DFD4':'player lifecycle 3: large animation/meter/effects state sequence',
'fn_8010E7CC':'empty player lifecycle 4 callback',
'fn_8010E7D0':'empty player lifecycle 5 callback',
'fn_8010E7D4':'player lifecycle 6: call animation-step service',
'fn_8010E7F4':'player lifecycle 7 substate 0: camera/effect/animation sequence',
'fn_8010EC04':'player lifecycle 7 substate dispatcher through 0x80226A4C',
'fn_8010EC3C':'configure UI node flags, optional color state, and position snapshot (widely reused)',
'fn_8010ECAC':'spawn/configure player HUD resource nodes',
'fn_8010EDCC':'build/rebuild player HUD, bars/icons and two-digit counters',
'fn_8010F5F8':'clear two player action-configuration bit ranges',
'fn_8010F614':'select player action-bit configuration from context and record conditions',
'fn_8010F73C':'normalize action bit indices, select mode-specific groups and set configuration bits; probe remains DIFF',
'fn_8010F878':'initialize linked effect pose/motion data for player effect family A',
'fn_8010F9EC':'replace/spawn player-linked effects in family A, configure and issue sound cue',
'fn_8010FB48':'replace/spawn player-linked effect from family A descriptor table',
'fn_8010FC98':'initialize linked effect pose/motion data for player effect family B',
'fn_8010FE0C':'replace/spawn player-linked effects in family B, configure and issue sound cue',
'fn_8010FF68':'replace/spawn player-linked effect from family B descriptor table',
'fn_801100B8':'embedded recovery-flow lifecycle dispatcher (context record +0x164)',
'fn_801100F0':'recovery initialization: clear player auxiliary state, stop owned sound and advance lifecycle',
'fn_80110140':'large loss/recovery flow: player animation, context gates, timers, camera/effect transitions',
'fn_80110620':'recovery choice-state dispatcher plus context +0xA70 mask 0x08000000',
'fn_80110668':'two-choice recovery interface, confirmation/cancel and sound/effect completion paths',
'fn_80110920':'alternate recovery choice interface and timeout/confirmation paths',
'fn_80110B7C':'clear 16/32 UI-node pointer groups and optional node animation flags; probe remains DIFF',
'fn_80110BF0':'animate/color a selected UI-node range using mode-dependent floating behavior',
'fn_80110DAC':'exit/clear embedded recovery flow and context gates',
'fn_80110EFC':'player animation/effect sequence used during recovery',
'fn_80111244':'transform player-relative effect coordinates using matrix/vector services',
'fn_801112FC':'spawn recovery UI node group A from packed descriptors',
'fn_8011142C':'spawn recovery UI node group B from packed descriptors',
'fn_80111544':'spawn/configure alternate recovery banner/choice group',
'fn_8011172C':'spawn/configure recovery banner/choice group',
'fn_801118C4':'spawn randomized recovery presentation nodes and optional shared effects',
'fn_80111C04':'null-checked UI-node animation and flags initialization',
'fn_80111C98':'clear recovery record and restore checkpoint/progression snapshot through fn_8011A468',
'fn_80111DCC':'change actor/player visibility/resource flags from global context conditions',
'fn_80111EE0':'embedded secondary flow lifecycle dispatcher (context record +0x36C)',
'fn_80111F18':'secondary player/stage transition flow: timers, context masks, animation and UI construction',
'fn_801121DC':'animation and position completion test during secondary transition',
'fn_801123EC':'two independent context-flag gates for stage actor-state overrides; exact 68-byte C',
'fn_80112430':'apply per-stage descriptor overrides to actor pool (stride 0x1270), bitmaps and state/animation',
'fn_801125C8':'release matching per-stage actor overrides and clear context flag',
'fn_801126EC':'step embedded secondary/recovery flows and report completion condition',
'fn_80112758':'context-flag gate for embedded recovery dispatcher',
'fn_80112794':'select stage/room setup properties and reset progression/scene state',
'fn_801128E0':'construct stage/player transition presentation from many UI resource IDs',
'fn_80113124':'RESULT progression grid with copied KIDS/ADULTS/@-RATED labels, per-character/difficulty tables and completion flags',
'fn_80113D50':'animate progression display node groups and selection/flash state',
'fn_80113FE0':'render/position progression counters through shared numeric/text primitive helpers',
'fn_80114120':'animated stage results/tallies, stage-indexed awards and currency updates',
'fn_80114B28':'test whether counted progression-display status bytes are all zero',
'fn_80114B70':'test context +0x9D0 against 249',
'fn_8011710C':'load data/eme6.dat, eme3.dat or eme7.dat and update stage resource pointer by character code',
'fn_801178F8':'replace the first matching ID in a 0x18-stride runtime resource list',
'fn_80117934':'materialize 0x18-byte runtime resource records from 0x20-byte packed descriptors and loaded files',
'fn_80117C3C':'initialize three resource lists; character-specific ID remaps; reset actor/OM pools',
'fn_80117DDC':'lookup first (actor) runtime resource by ID and return +0x14 pointer',
'fn_80117E48':'lookup second (OM) runtime resource by ID and return +0x14 pointer; exact 108-byte C',
'fn_80117EB4':'lookup third runtime resource list by ID and return +0x14 pointer',
'fn_80117F20':'load selected stage archive, resolve resource indices and load formatted stage message/effect filename',
'fn_80118124':'initialize selected stage resource descriptor and event descriptor, with common lifecycle setup',
'fn_801181B4':'invoke static stage/room setup callback and create common actor/transition presentation',
'fn_8011825C':'resolve indexed file offset relative to context +0xA5C resource base',
'fn_80118274':'replace indexed file offset relative to context +0xA5C resource base',
'fn_8011828C':'in-game save/card screen state machine, ten-slot checksums/recovery, selection and rendering',
'fn_80118BC0':'title-side load/card screen state machine, slot selection, validation and completion transition',
'fn_8011930C':'card dialog result/channel selection and cancel transition; exact 148-byte C',
'fn_801193A0':'confirm slot reset, checksum/shadow copy, asynchronous card write and dialog/result handling',
'fn_8011960C':'confirm game-file deletion, call SDK with VIEWTIFULJOEUSA and poll completion',
'fn_80119788':'removed-card/retry dialog and confirmation transition',
'fn_801197F8':'card result/dialog handler with selected-game metadata refresh',
'fn_801198BC':'card confirmation/result transition helper',
'fn_80119984':'two-stage card-format confirmation, SDK request/poll and completion dialogs',
'fn_80119B30':'reset 0x10-byte menu state at 0x802D0C00 and card service state fields',
'fn_80119B94':'construct selected game save data, title/comment/calendar metadata and icon/banner data',
'fn_80119F50':'refresh title and formatted calendar comment in card data buffer',
'fn_8011A03C':'serialize game options/progress fields into common save buffer',
'fn_8011A15C':'copy current progress into persistent snapshot 0x802D8C20 and refresh checkpoint snapshot',
'fn_8011A244':'copy current progress into checkpoint snapshot 0x802D8FD0',
'fn_8011A328':'restore persistent progress snapshot, reset collection state and initialize difficulty-dependent count +0xF2 (life-like)',
'fn_8011A468':'restore checkpoint snapshot, reset player/collection state and conditionally request scene transition',
'fn_8011A628':'set two menu state bytes and reset selection/auxiliary byte',
'fn_8011A63C':'build common save/load screen resource nodes',
'fn_8011A884':'render one save slot, calendar/date/time, character/difficulty/progression icons and selection styles',
'fn_8011B2FC':'remove non-null nodes from 15-entry widget group; exact 88-byte C',
'fn_8011B354':'scale 15 optional widget nodes, factor 1.5 for resource 0x34C; exact 64-byte C',
'fn_8011B394':'animate a widget group with wave or coordinate-placement modes',
'fn_8011B53C':'set widget color/alpha and visibility policy, including special resource cases',
'fn_8011B5E0':'widget color/alpha policy plus draw-order halfword assignment',
'fn_8011B688':'create resource glyph nodes from text and eight-byte glyph metrics; advance internal coordinate cursor',
'fn_8011B87C':'scan 45 eight-byte glyph records by character code',
'fn_8011B8BC':'remove active ESP/UI pool entries matching signed tag +0xC9',
'fn_8011B954':'initialize stage SCR pool, relative scene data, route/camera auxiliaries and model workspace',
'fn_8011BCA8':'instantiate SCR records from 0x14-byte packed placements, resolve model/material resources and set +0x7B8 IDs',
'fn_8011C268':'tick SCR pool, camera-facing transforms, opacity/distance policies and model updates',
'fn_8011C75C':'context-dependent SCR flags and packed color-byte scaling; exact 312-byte C',
}
for pair in pairs:
    for field,kind in [('selector_name','selector'),('runner_name','runner')]:
        if pair[field]:
            roles.setdefault(pair[field],f'player action {pair["index"]} {kind}')
secondary=next(t for t in tables if t['address']=='0x80226A28')
for entry in secondary['function_entries']:
    roles.setdefault(entry['function'],f'player secondary action {entry["index"]} runner')
for row in registry:
    name=row.get('setup_name') or row.get('update_name')
    if name:
        role=f'stage/room {row["stage"]}/{row["room"]} setup callback (static registry 0x8023AC74)'
        roles.setdefault(name,role)

def owner(address):
    return next(s for s in plan['segments'] if int(s['start'],16)<=address<int(s['end'],16))

rows=[]
function_dir=A/'functions';function_dir.mkdir(exist_ok=True)
for f in fs:
    assert f['name'] in roles, f['name']
    s=owner(f['address'])
    rows.append(dict(function=f['name'],start=f'0x{f["address"]:08X}',end=f'0x{f["end"]:08X}',bytes=f['size'],unit=s['unit'],category=s['category'],factory_ready=s['factory_ready'],role=roles[f['name']],calls=[dict(pc=f'0x{c["pc"]:08X}',target=c['target']) for c in f['calls']]))
    (function_dir/(f['name']+'.s')).write_text('\n'.join(f['lines'])+'\n')
(A/'function-dispositions.json').write_text(json.dumps(rows,indent=2)+'\n')
text=['# Complete function map','', 'All 177 extents are start-inclusive/end-exclusive, contiguous, canonical-symbol checked and original-DOL checked. Responsibilities and names are reconstructed. Stage/room numbers are raw indices, not recovered episode titles. Every function inherits its proposed group disposition; no symbol is renamed. Some detailed UI/resource semantics remain hypotheses as stated in the report.','']
for s in plan['segments']:
    text+=['## '+s['unit'],'',f"Category `{s['category']}`, confidence `{s['confidence']}`, proposed factory readiness `{s['factory_ready']}`.",'','| Function / inclusive start | Exclusive end | Bytes | Observed role / bounded interpretation |','| --- | --- | ---: | --- |']
    for row in rows:
        if row['unit']==s['unit']:
            text.append(f"| [{row['function']}](artifacts/functions/{row['function']}.s) / `{row['start']}` | `{row['end']}` | {row['bytes']} | {row['role']} |")
    text.append('')
(HERE/'function-map.md').write_text('\n'.join(text)+'\n')
large=[]
for f in fs:
    if f['size']<512:
        continue
    instructions=f['instructions']
    windows=set(range(min(24,len(instructions))))
    for i,ins in enumerate(instructions):
        if ins['instruction'].startswith('bl ') or ins['instruction'] in ('blrl','bctrl'):
            windows.update(range(max(0,i-5),min(len(instructions),i+4)))
        if re.search(r'(?:lbz|stb).*0x(?:90|91|92|93)\(',ins['instruction']):
            windows.update(range(max(0,i-1),min(len(instructions),i+2)))
    large.append(dict(function=f['name'],size=f['size'],unit=owner(f['address'])['unit'],role=roles[f['name']],calls=f['calls'],references=f['references'],stores=collections.Counter(i['instruction'].split(', ',1)[-1] for i in instructions if re.match(r'st(?:w|b|h|fs) ',i['instruction'])),highlights=[dict(pc=f'0x{instructions[i]["pc"]:08X}',instruction=instructions[i]['instruction']) for i in sorted(windows)]))
(A/'large-handler-survey.json').write_text(json.dumps(large,indent=2)+'\n')
print(json.dumps(dict(mapped=len(rows),mapped_bytes=sum(r['bytes'] for r in rows),large_handlers=len(large))))
