"""Assign conservative observed responsibilities to all original function extents."""
from pathlib import Path
import json
from evidence import closure

P=Path(__file__).resolve().parent
A=P/'artifacts'
FS=json.loads((A/'inventory.json').read_text())
ROLES={
'80193110':'Event 116 continuation: five major phases, actor separation/action changes, fades, effect-pool visibility and handoff to event 117.',
'801938AC':'Event 116 camera/node tracking: four +CE phases, camera vectors, timer and actor separation.',
'80193C44':'Event 116 periodic projected resource 9A emission, sound and event short timer.',
'80193E10':'Event 116 input/action interaction: five +92 phases, movement correction, animation checks, timed fades/audio.',
'80194208':'Shared scene motion correction: build rotation matrix, transform initialized vector and add to actor +184/+188/+18C. Exact 184-byte probe.',
'801942C0':'Event 117 registry root: cancellation gate and global state-table dispatch through 8024A560.',
'80194314':'Event 117 initializer: +90=1; contextual 12-byte body.',
'80194320':'Event 117 main sequence: five phases, actor proximity, camera/effects/interaction, actor spawning and cleanup.',
'8019494C':'Event 117 camera/layout preparation: actor lookup, layout selector 1, joint and camera distance.',
'80194A78':'Event 117 projected timed resource emission: resource 9A with field/flag configuration and sound.',
'80194C1C':'Event 117 nested actor action/input sequence, controller masks, animation and timed fades/audio.',
'80195060':'Event 117 final camera/actor handoff: three phases, layout selector 4, actor creation and scene completion.',
'801953A4':'Event 118 registry root: context +104 gate, otherwise dispatch 8024A5A0 by +90.',
'801953F8':'Event 118 initializer: +90=1; contextual 12-byte body.',
'80195404':'Event 118 main sequence: save context bytes EC/ED, layout 1, actor/effect phases, visibility loop and restore.',
'801956FC':'Event 118 camera tracking of actor joint; changes global camera vectors and camera distance.',
'80195844':'Event 118 empty callback; four-byte body is not compiler evidence.',
'80195848':'Event 118 nested actor action/input progression with animation and completion checks.',
'80195A98':'Event 118 timer/random action selector: copies tables 8020D3E0/D3F4, PRNG, actor lookup and controller/action gates.',
'80195CAC':'Event 119 registry root: static two-entry table 8024A5A8 indexed by +90.',
'80195CE4':'Event 119 initializer: context +DF20 flags, resource B0 and +90=1.',
'80195D0C':'Event 119 outer four-phase sequence: selected actor handle, separation, nested interaction, effect visibility and restoration.',
'8019610C':'Event 119 large 16-subphase interactive scene: actor/node camera, input filtering, effect 11F, timed action branches and cleanup.',
'80196F44':'Event 119 projected effects with input/timer cases, resources and audio; mode argument changes emission branches.',
'80197504':'Event 119 controller-mask filtering helper at 8026E940; 36 bytes, not used as admission proof.',
'80197528':'Event 119 interaction variant A: three +93 phases, frame-specific audio/fades and spawned actors.',
'801979EC':'Event 119 interaction variant B: three +93 phases, frame-specific audio/fades and spawned actors.',
'80197EB8':'Event 11A registry root: static two-entry table 8024A5B0 indexed by +90.',
'80197EF0':'Event 11A initializer: context +F4 flags, event marker and context +DF20 setup.',
'80197F40':'Event 11A five-phase actor/camera interaction, projected effects, pool visibility, audio and event cleanup.',
'8019837C':'Event 11A camera/layout setup: joint vectors, fades, layout selector 6 and resource 11E.',
'8019874C':'Event 11A input/timer-dependent projected effects and character-code-dependent voice requests.',
'80198C6C':'Event 11A nested actor-pair sequence with animation-frame sound/fades and shared actor-state completion.',
'8019910C':'Event 11B registry root: cancellation gate and global state-table dispatch through 8024A5B8.',
'80199160':'Event 11B initializer: +90=1; contextual 12-byte body.',
'8019916C':'Event 11B five-phase actor/effect/camera sequence, resource 63, visibility and event restoration.',
'80199694':'Event 11B camera tracking: joint anchor, four +CE phases and game camera vectors.',
'801999EC':'Event 11B alternating timed resources 14E/14F with independent field values and flags.',
'80199B5C':'Event 11B input/action phases; registers explicit fn_80199E94 callback through fn_800A23F8 and invokes it directly too.',
'80199E94':'Event 11B attached-effect callback: signed-byte joint list 8020D5A8, resource argument, joint-dependent positioning/scale.',
'8019A01C':'Event 11C registry root: seven-entry state table 8024A5C0 indexed by +90.',
'8019A054':'Event 11C state 0: audio wait, actor/effect/layout preparation, resource 120, controller reset and advance.',
'8019A308':'Event 11C state 2: controller reset, shared actor motion stop and select record state 3.',
'8019A36C':'Event 11C state 4: controller reset, layout selector 5, timing/flags and select record state 5.',
'8019A404':'Event 11C state 6: timed fade/effect cleanup, restore scene/audio and release event.',
'8019A63C':'Shared event 11C projected resource emitter with mode/resource variants and timed sound.',
'8019A968':'Shared event 11C controller-word reset helper; 24-byte body not compiler evidence.',
'8019A980':'Shared event 11C scene visibility helper: three pool families, resource/type filters and screen-effect request bit.',
'8019AB3C':'Event 11C state 1: six actor-action phases, character-dependent voice, projected effects and timed fades.',
'8019AF30':'Event 11C state 3: five phases, randomized actor group spawning, timed effects and resource 120/126 retirement helper.',
'8019B58C':'Event 11C state 5: eleven phases, actor 9 and four linked actors, input masks, camera/timing transitions and effects.',
'8019BEFC':'Event 11C effect retirement: short-index occupancy scan for resources 120/126, sets +D0 bit 1000. Exact 132-byte probe.',
'8019BF80':'Shared gated gameplay marker: external flags and context +A80 gate a write to context +5242C; 40 external callers.',
'8019BFA8':'Allocate first unused 44-byte MODEL_INFO pool record at context +28/count +5E; clear and flag or print diagnostic.',
'8019C05C':'Null-guarded release/clear of one 44-byte model-info record.',
'8019C090':'Allocate first unused 14C-byte PARTS record at context +24/count +5A; initialize transform/scale fields or print diagnostic.',
'8019C174':'Null-guarded release/clear of one 14C-byte parts record.',
'8019C1A8':'Release model-info linked chain through next pointer +C, calling fn_8019C05C.',
'8019C1E8':'Release parts/joint linked chain through next pointer +84, calling fn_8019C174.',
'8019C228':'Shared actor cleanup: model/parts/auxiliary release, flags/attachments and dependent cleanup.',
'8019C2C4':'Find owned dependent actors in up-to-256-pointer local list; dispatch release by type +97 (2/3/4/5).',
'8019C378':'Allocate/select FA8-byte MU actor slot, scan from index 1 for selector -1, then initialize/type/index or diagnostic.',
'8019C444':'FA8 actor release wrapper: null guard and shared actor cleanup.',
'8019C478':'Allocate primary 1270-byte actor from free list or explicit index, move links between free/active lists and initialize.',
'8019C570':'Actor-triggered cleanup requests 1/B through fn_800D75D4, gated by actor +790 bits 0x100000/0x200000.',
'8019C5C0':'Release primary dynamic actor: 16 audio handles, progression bit, spatial/dependent cleanup and list relinking.',
'8019C6E8':'Allocate secondary A88-byte actor from free list or explicit index; relink and initialize.',
'8019C7CC':'Release secondary actor: auxiliary record, 16 audio handles, free/active relinking and shared cleanup.',
'8019C8AC':'Allocate/select 7C8-byte render actor slot, initialize and assign type/index.',
'8019C964':'Render-actor release wrapper: null guard and shared actor cleanup.',
'8019C998':'Allocate 388-byte ESP/effect slot from occupancy bits; optional priority-1 recycle; distinct exhaustion diagnostics.',
'8019CAC0':'Release effect by pointer search, clear resource +222 and corresponding LSB-first occupancy bit. Exact 112-byte probe.',
'8019CB30':'Allocate 74-byte primitive record from context +14/count +4A; initialize primitive defaults.',
'8019CBF4':'Null-guarded clear/free of 74-byte primitive record.',
'8019CC28':'Allocate 2C-byte camera/control record from context +18/count +4E.',
'8019CCCC':'Null-guarded clear/free of 2C-byte camera/control record.',
'8019CD00':'Allocate 2C-byte auxiliary record from fixed 64-entry pool at context +1DE4.',
'8019CD98':'Null-guarded clear/free of fixed-pool 2C-byte auxiliary record.',
'8019CDCC':'Allocate 54-byte auxiliary record from context +1C/count +52.',
'8019CE70':'Null-guarded clear/free of 54-byte auxiliary record.',
'8019CEA4':'Allocate 208-byte event from descriptor/index, flags and selector +200; set signed marker +CF.',
'8019CF9C':'Clear 208-byte event and set +CF=-1; widely used registered-event completion API.',
'8019CFE4':'Allocate 120-byte descriptor-driven interaction record; difficulty byte +F1 indexes short parameter arrays.',
'8019D1D4':'Null-guarded clear/free of 120-byte interaction record.',
'8019D208':'Common actor defaults: active/type/scale/color fields, owner link and spatial/culling initialization.',
'8019D2C8':'Initialize 1270-byte actor, preserving list links/index; category 3, local work pointer and serial counter.',
'8019D378':'Initialize A88-byte actor, preserving list links/index; category 4 and local work pointer.',
'8019D3E8':'Initialize category-1 actor common fields/work pointer without clearing the containing actor.',
'8019D424':'Clear/initialize FA8-byte category-2 actor and local work pointer.',
'8019D47C':'Clear/initialize 7C8-byte category-5 render actor with context work buffer and flags.',
'8019D4E0':'Initialize 388-byte ESP slot: set occupancy bit, clear, identity/scale matrix, explicit callback 800C3C08 and defaults.',
'8019D610':'Joint-chain lookup by integer count through next +84; 32-byte body not used as sole compiler proof.',
'8019D630':'Game PRNG: mutate context halfword +C2 with shift/add/repetition avoidance and return high byte.',
'8019D66C':'Combine two byte-PRNG outputs into an unsigned 16-bit random value.',
'8019D6A4':'Three-byte PRNG mantissa construction yielding scalar float in [0,1).',
'8019D704':'Three-byte PRNG mantissa construction yielding scalar float in [-1,1).',
'8019D768':'Game world-to-screen projection wrapper: context viewport/scissor/matrices, GX state queries and projection.',
'8019D8A4':'Clamp vector X/Y to unsigned context screen width/height; preserve Z. Exact 152-byte probe.',
'8019D93C':'Save four actor state bytes +90..+93 into +B30..+B33.',
'8019D960':'Restore actor state bytes from +B30..+B33 to +90..+93.',
'8019D984':'Return mode 0/1/2 from context +AA4 flag bits, with second condition taking priority.',
'8019D9AC':'Registered title/menu entry: clear 294-byte state at 8030BAE0, install 80338244 and pump update/frame loop.',
'8019DA00':'Title/menu update dispatcher: signed state byte indexes 14-entry table 8024A9DC; animation and final update.',
'8019DA58':'Shared title background animation: four sprite offsets, 600-tick wrap and interpolated RGB palette 8024AA14.',
'8019DCEC':'Menu state 0: progressive-scan prompt then data/card.dat asynchronous load and card/title preparation.',
'8019DE58':'Menu state 1: startup presentation wait/timing, title data load and transition.',
'8019DF60':'Menu state 2: title resource completion, presentation request and main title state initialization.',
'8019DFFC':'Menu state 3: title/logo/background sprite construction and initial fields.',
'8019E2AC':'Menu state 4: title entrance animation and NEW GAME/LOAD GAME/OPTIONS text creation.',
'8019E5D8':'Menu state 5: main title selection/highlights, directional input, confirm and next-state routing.',
'8019E94C':'Input-reset idle timer; after 480 ticks enter menu state 11 and reset phases. Exact 88-byte probe.',
'8019E9A4':'Menu state 6: new-game/difficulty choices, unlock-dependent layout, confirmation, context +F1 and gameplay callback handoff.',
'8019FC6C':'Menu sprite/resource helper: selector-dependent resource 330/32F or cyclic 32F..331, complete XYZ and scale/flags.',
'8019FD74':'Menu state 7: SLOT A/B selection, fade and save-card UI transition to state 9; cancel reconstructs title menu.',
'801A0520':'Menu state 8: CONFIG./@-GALLERY options selection; routes to state 12/13 and reconstructs main menu on cancel.',
'801A0CB8':'Menu state 9: save-card UI service fn_80118BC0; reconstruct previous title/slot screens while preserving input.',
'801A0E98':'Menu state 10: JOE/SILVIA/ALASTOR/BLUE selection, SUPER toggle, unlock gates and character code writes.',
'801A2458':'Menu state 11: release text, request timed presentation and route back after context completion flag.',
'801A256C':'Menu state 12, reached from CONFIG.: controller/audio/persistent-setting controls, multiple sprites and helper fn_801A3084.',
'801A3084':'State-12 configuration sprite/value/highlight update from selection and control values.',
'801A3430':'Menu state 13, reached from @-GALLERY: resource-driven selection, fades/presentation requests and helper fn_801A3C94.',
'801A3C94':'State-13 sprite resource/highlight update for three selections and context +D4 flag. Exact 240-byte probe.',
}

def main():
    assert set(ROLES)=={f['name'][3:] for f in FS}
    plan=json.loads((P/'proposal.json').read_text())
    tables=json.loads((A/'registration-tables.json').read_text())
    extra={}
    pairs=[('fn_801942C0','0x8024a560'),('fn_801953A4','0x8024a5a0'),
           ('fn_80195CAC','0x8024a5a8'),('fn_80197EB8','0x8024a5b0'),
           ('fn_8019910C','0x8024a5b8'),('fn_8019A01C','0x8024a5c0')]
    for n,t in pairs:extra[n]=[r['function'] for r in tables['event_tables'][t] if r['function']]
    roots=[('0x116','fn_80193110')]+[(r['selector'],r['function']) for r in tables['registry'][1:]]
    memberships={selector:set(closure([n],extra)) for selector,n in roots}
    rows=[]
    lines=['# Complete function disposition map','',
        'All labels below reconstruct responsibilities; authoritative function names remain unchanged. Every member is proposed game C with medium confidence, subject to independent review. Exact helper evidence does not imply that every function already matches.','',
        '| Function / start | End exclusive | Bytes | Proposed responsibility | Observed role |',
        '|---|---|---:|---|---|']
    for f in FS:
        segment=next(s for s in plan['segments'] if int(s['start'],16)<=f['address']<int(s['end'],16))
        ev=[sel for sel,names in memberships.items() if f['name'] in names and f['address']<0x8019BF80]
        row=dict(function=f['name'],start=hex(f['address']),end=hex(f['end']),bytes=f['size'],unit=segment['unit'],category=segment['category'],confidence=segment['confidence'],factory_ready=segment['factory_ready'],event_roots=ev,responsibility=ROLES[f['name'][3:]])
        rows.append(row)
        lines.append('| [`%s`](artifacts/%s.s) / `0x%08X` | `0x%08X` | %d | `%s` | %s |'%(f['name'],f['name'],f['address'],f['end'],f['size'],segment['unit'],row['responsibility']))
    (A/'responsibility-map.json').write_text(json.dumps(rows,indent=2)+'\n')
    (P/'function-map.md').write_text('\n'.join(lines)+'\n')
    print('Mapped all %d functions.'%len(rows))

if __name__=='__main__':main()
