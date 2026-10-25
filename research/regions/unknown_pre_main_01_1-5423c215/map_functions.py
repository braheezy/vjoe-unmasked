"""Account for every scoped function, callback membership and observed helper path."""
from pathlib import Path
from collections import defaultdict, deque
import json
O=Path(__file__).resolve().parent
A=O/'artifacts'
ROLES={
0x800300D4:'05 action 8: height gate, animation/facing interpolation, contact and actor-pattern creation.',
0x800302F8:'05 action 9: staged animation/contact handler and state transition.',
0x8003049C:'05 action 10: staged sound/animation, movement reset and transition.',
0x800305E8:'05 action 11: staged animation/heading, random actor pattern and gauge update.',
0x80030830:'05 action 12: animation/effect setup, target-facing movement and state transition.',
0x80030AA0:'05 actions 13/15/16: five-stage repeated patterns, two facing phases, gauge consumption and return.',
0x80030F5C:'05 cleanup: iterate 32 links at +0x8B4, validate ESP 0x11C, remove valid handles and clear links. Exact C.',
0x80030FC8:'05 response dispatcher through 9 entries at 0x802158D0, indexed by +0x91.',
0x80031000:'05 common response body, also reused by secondary-response array.',
0x800311A8:'05 response body: contact, sound, target-relative movement, gauge/flags and transition.',
0x80031534:'05 response slot 8: contact, animation, facing/movement and transition.',
0x80031700:'05 terminal/removal sequence: reset flags/motion, frame-scaled countdown and removal flag.',
0x8003180C:'05 secondary-response dispatcher through 8 entries at 0x802158F4.',
0x80031844:'05 major-5 empty callback; no compiler identification value.',
0x80031848:'05 major-6 animation-tick wrapper; no independent compiler identification value.',
0x80031868:'05 gauge: subtract amount at +0x9D4, clamp to zero, conditionally emit links and arm below 333.33334. Exact C.',
0x800318D8:'05 paired model-linked ESP 0x28D setup at +0xFE0/+0xFE4; invoke effect-link initializer.',
0x80031A20:'05 decision helper: flags +0x9B6 choose level 0..3, subdecision +0x9C2, range/RNG and action transitions; logs level:%d.',
0x80032020:'05 forwarding helper into decision routine 0x80031A20.',
0x80032040:'05 second forwarding helper into decision routine 0x80031A20.',
0x80032060:'05 attachment initializer: clear/rebuild linked ESP 0x11C by bone list, status/timer +0x1041/+0x1050.',
0x80032268:'05 32-link ESP 0x11C emission/transform loop and gauge-flag changes.',
0x800324C0:'05 six-pattern actor creation: model-space transforms, per-pattern offsets/velocities, links and sound.',
0x80032CB8:'05 motion reset: clear +0x7A8 bit, zero +0x7DC and call common movement reset.',
0x80032CF4:'Shared empty callback in 05/04/0D and other tables; conservatively retained with preceding controller tail.',
0x80032CF8:'Wrapped actor-to-player third-coordinate difference via 0x80033188; actor position +0x60 and player +0x60.',
0x80032D24:'Distance to player after vector subtraction and integer-remainder/wrap correction of the third coordinate.',
0x80032DE0:'Copy actor position and forward to wrapped player-distance calculation.',
0x80032E28:'Select heading 0 or pi from sign of wrapped actor-to-player third-coordinate difference.',
0x80032E68:'Copy actor/player positions, wrap each third component, call two-vector heading service.',
0x80032EF8:'Scalar period wrap into [-half,+half], using context +0xC9C. Exact C, both loop arms.',
0x80032F30:'Facing-side predicate combining wrapped target delta sign and heading bounds +/-pi/2. Exact C.',
0x80032FC0:'Three-component subtraction with integer-remainder and centered-wrap correction of third component.',
0x8003307C:'Signed inclination-style calculation from wrapped Y/Z difference, normalized vector, dot product and scalar angle service.',
0x80033188:'Two-position third-coordinate difference: integer conversions, remainder by context period, then centered wrap.',
0x8003320C:'Two-position distance using vector subtraction, integer-remainder/wrap correction and vector magnitude service.',
0x800332C4:'Vector scale/add helper: multiply direction by incoming f1, then add origin into output; floating argument is inherited from caller.',
0x8003330C:'Registry 06/0C/DA update: frame-scaled gravity/bounds, major dispatch, kind/subtype conditions and contact templates.',
0x800337A0:'Registry 06/0C/DA response: health/contact gates, callback-driven effects, saved state and reaction decisions.',
0x80033C84:'06/0C/DA initializer: contact/model/health, DA-to-06 kind rewrite, subtype-specific setup and state selection.',
0x80033FA4:'06/0C/DA action dispatcher: common predicate, empty hook and 20-entry static action table. Exact C.',
0x80034004:'Action 0: staged waiting/facing, RNG/timer decisions, event status query and transitions.',
0x800343E4:'Action 1: five-entry substage dispatch plus frame/timescale-scaled countdown.',
0x80034458:'Action-1 substage 0: animation, heading/motion and next-substage behavior.',
0x800346F0:'Action-1 substage 1: state-transition wrapper.',
0x80034718:'Action-1 substage 2: invoke staged helpers 0x8003474C/0x80034990.',
0x8003474C:'Action-1 helper: setup, actor/effect creation and transition into continued movement.',
0x80034990:'Action-1 helper: RNG, heading/animation and staged movement decisions.',
0x80034EE4:'Response dispatcher: actor/model flag masks, kind-0C branch and nine-entry static reaction array.',
0x80034F78:'Major-3 terminal sequence: staged debris/effects, RNG/sound, cleanup and removal-related state.',
0x80035564:'Major-4/5 callback: linked-status cleanup and animation tick.',
0x80035598:'Major-6 callback: linked-status cleanup, animation tick and event test.',
0x800355D8:'Major-7 staged movement/animation and link cleanup; reused by later variant major array.',
0x80035744:'Major-8 staged movement/animation and link cleanup; reused by later variant major array.',
0x80035864:'Major-9 dispatcher through three-entry table 0x80216948.',
0x8003589C:'Major-9 action 0: cleanup, actor animation, motion and spawned-effect handling.',
0x80035B40:'Major-9 action 1: cleanup, animation/heading and staged motion.',
0x80035D78:'Major-9 action 2: cleanup, animation/heading, motion and external actor interaction.',
0x800360E0:'Action 15: animation/actor creation and next state.',
0x8003629C:'Shared 06/07 linked-status trigger: flag/threshold gates, caller-supplied effect callback, timers and ESP 0x127.',
0x800363C0:'Action 14: staged animation/heading/motion, helper 0x800369B4 and state changes.',
0x800369B4:'Shared motion/actor-emission helper, countdown at +0x9D4 and animation tick; reused by later variant.',
0x80036B1C:'Clear linked status after removing recognized handles: +0x1041/+0x1050/+0x830 resets.',
0x80036B58:'Iterate 32 links at +0x8B4, remove ESP ids 0x11E/0x11F and clear nonnull slots. Exact C.',
0x80036BBC:'Terminal support: actor animation, movement, effect and sound helper called by 0x80034F78.',
0x80036EB8:'Empty action-dispatch hook; no compiler identification value.',
0x80036EBC:'Empty response hook; no compiler identification value.',
0x80036EC0:'Action 2: 2,696-byte staged movement/animation/contact sequence with kind-06/0C and substage variants.',
0x80037948:'Action-1 substage 3: animation/contact, movement and transition.',
0x80037C24:'Action-1 substage 4: animation/contact, movement and transition.',
0x80037E74:'Response slots 0/7: staged common reaction, empty hook, animation/movement and transition.',
0x800383A8:'Response slot 1: staged randomized reaction, animation, movement and sound.',
0x80038790:'Response slot 2: randomized state/animation, countdown and movement.',
0x80038A74:'Response slots 3..6: staged heading/animation/movement recovery.',
0x80038EC4:'Action 3: animation/motion flags, link cleanup and next state.',
0x8003904C:'Action 4 empty callback; no compiler identification value.',
0x80039050:'Action 5: phase wrap, scalar trigonometry, frame-scaled vertical motion and three substages. Exact C.',
0x80039164:'Action-5 substage 0: actor animation, sound and state transition.',
0x8003931C:'Action-5 substage 1: helper-driven contact/effects, heading/animation and event-status transition.',
0x800395D4:'Action-5 substage 2: heading/animation, contact/effect helper, motion and audio-handle handling.',
0x8003984C:'Action-5 contact/visual helper: phase value, descriptors and periodic ESP 0x248 emission.',
0x80039A30:'Action 6: 2,368-byte staged attack/contact/effect sequence, kind-06/0C/A9 branches; reused by later A9 table.',
0x8003A370:'Action 7: 2,072-byte staged animation, heading/movement, actor/player interaction and effects.',
0x8003AB88:'Action 8: staged animation/sound, attached effect, movement and contact/state changes.',
0x8003AF60:'Action 9: randomized animation/heading/contact and movement transitions.',
0x8003B2D8:'Caller-supplied effect callback: replace ten bone-linked ESPs using signed short list and per-bone scale.',
0x8003B420:'Randomized positional particle/ESP helper, effect configuration and velocities.',
0x8003B5FC:'Shared frame-gated randomized positional ESP emitter; parameters select count/range/id and effect attributes.',
0x8003B8C0:'Action 12: animation, contact setup, effect transform, sound and state change.',
0x8003B9A4:'Action 13: staged heading/animation/motion and state transitions.',
0x8003BCFC:'Shared linked-effect transform/filter loop, recognized effect-id range, model/bone matrices and coordinates.',
0x8003BF24:'Action 10: staged attached-effect/contact/movement sequence; reused by 04, later variant and A9 code.',
0x8003C398:'Action 11: staged attached-effect/contact/movement and wrapped geometry; reused by 04 and later variant.',
0x8003C870:'ESP 0x248 emitter using supplied vectors/flag, effect configuration and RNG flags.',
0x8003C968:'Action 16: zero local vector, interpolate vectors over frame and call ESP emitter.',
0x8003CAD8:'Common action-0 helper selecting/restoring actor state and transitions.',
0x8003CBEC:'Action 17: staged animation/sound/contact and state changes.',
0x8003CD40:'Response slot 8: later shared animation wrapper, link cleanup, animation and transition.',
0x8003CEB8:'Action 18: staged randomized animation, actor creation, heading/motion and transition.',
0x8003D1DC:'Subtype/model flag-mask helper called by controller initializer.',
0x8003D224:'Action 19: animation variants, subtype/counter decisions and state transitions; final 06-family action.',
0x8003D3CC:'Registry 07/E9 update: frame-scaled gravity/bounds, seven major callbacks and two contact templates.',
0x8003D574:'Registry 07/E9 response: contact gate, randomized sounds, context-dependent response duration and zero-health state. Exact C.',
0x8003D664:'07/E9 initializer: descriptors, actor animation, paired attached ESPs, model flags and initial state.',
0x8003D8B8:'07/E9 six-action dispatcher; linked-status overlay emits ESPs/contact descriptor after current action.',
0x8003D9A8:'07/E9 action 0: vector/heading math, animation, scalar trigonometry and action choice.',
0x8003DD30:'07/E9 action 1: RNG, target direction, animation, motion and scalar trigonometry.',
0x8003E024:'07/E9 action 2: linked-status callback, five projectile creation sites, attached effects and position math.',
0x8003E5E4:'07/E9 action 3: staged attached actors/effects, transforms, heading/animation and transitions.',
0x8003ECA0:'07/E9 action 4: 2,112-byte six-stage targeting/trajectory/actor-emission attack with scalar trigonometry.',
0x8003F4E0:'07/E9 action 5: heading/animation, actor/effect spawning and next state.',
0x8003F7A0:'07/E9 major-2 response: frame/contact/animation, linked effects and periodic particles.',
0x8003F9F8:'07/E9 major-3 terminal sequence: cleanup, effects, sound and actor removal.',
0x8003FC34:'07/E9 major-4 animation-tick wrapper.',
0x8003FC54:'07/E9 major-5 animation-tick wrapper.',
0x8003FC74:'07/E9 major-6 animation tick and event test; last controller callback.',
0x8003FCAC:'Common action 12: six-stage approach/turn/animation, squared target distance, kind-14 flags and state transition. Exact C.',
0x8003FF48:'Common action 13: staged animation/contact/effects, kind-14 branch, external callback and player-state interaction.',
}

def main():
    fs=json.loads((A/'inventory.json').read_text())
    graph=json.loads((A/'call-graph.json').read_text())
    tables=json.loads((A/'tables.json').read_text())
    registry=json.loads((A/'registry.json').read_text())
    plan=json.loads((O/'proposal.json').read_text())
    by={f['name']:f for f in fs}
    assert set(ROLES)=={f['address'] for f in fs},'Map every function, no out-of-scope descriptions'
    slots=defaultdict(list)
    for t in tables:
        for e in t['entries']:
            if e['function'] in by:
                slots[e['function']].append(f"{t['address']}[{e['index']}] ({t['role']})")
    witnesses={}; summaries=[]
    for s in plan['segments']:
        a,b=int(s['start'],16),int(s['end'],16)
        names={f['name'] for f in fs if a<=f['address']<b}
        root={}
        for name in sorted(names):
            if slots[name]:root[name]=dict(kind='observed static table member',evidence=slots[name][0])
        for f in graph:
            if a<=f['address']<b:continue
            for c in f['calls']:
                if c['target'] in names and c['target'] not in root:
                    root[c['target']]=dict(kind='external direct caller',evidence=f"{f['name']} @ 0x{c['pc']:08X}")
            for r in f['references']:
                if r['symbol'] in names and r['symbol'] not in root:
                    root[r['symbol']]=dict(kind='external static code reference',evidence=f"{f['name']} @ 0x{r['pc']:08X}")
        for r in registry:
            for role in ('update','contact'):
                n='fn_'+r[role][2:]
                if n in names:root[n]=dict(kind='actor registry '+role,evidence=r['selector']+' @ '+r['address'])
        visited=dict(root);q=deque(root)
        while q:
            parent=q.popleft();f=by[parent]
            edges=[(c['target'],c['pc'],'direct helper') for c in f['calls']]
            edges += [(r['symbol'],r['pc'],'static code reference') for r in f['references']]
            for name,pc,kind in edges:
                if name in names and name not in visited:
                    visited[name]=dict(kind=kind,evidence=f'{parent} @ 0x{pc:08X}',parent=parent)
                    q.append(name)
        assert set(visited)==names,(s['unit'],'Unexplained functions: '+str(names-set(visited)))
        witnesses.update(visited)
        summaries.append(dict(unit=s['unit'],functions=len(names),bytes=b-a,
            root_functions=len(root),helper_functions=len(visited)-len(root),
            all_members_have_observed_table_registry_or_call_path=True))
    (A/'membership.json').write_text(json.dumps(dict(segments=summaries,witnesses=witnesses),indent=2)+'\n')
    lines=['# Complete function map: unknown/pre_main_01_1','',
        'Observed addresses/extent/table or caller membership are separate from reconstructed responsibility names. '
        'Every function has a registry/static-table/direct-call/code-reference witness; none is assigned solely from adjacency. '
        'Shared empty callback 0x80032CF4 has explicit multi-controller table membership and intentionally conservative physical ownership. '
        'Original filenames and complete source-level types are not recovered.','']
    for s in plan['segments']:
        a,b=int(s['start'],16),int(s['end'],16)
        lines += ['## '+s['unit'],'',
            '| Function / start | End exclusive | Bytes | Reconstructed responsibility | Observed membership / helper witness |',
            '|---|---|---:|---|---|']
        for f in fs:
            if not a<=f['address']<b:continue
            w=witnesses[f['name']]
            membership='; '.join(slots[f['name']]) if slots[f['name']] else w['kind']+': '+w['evidence']
            lines.append(f"| `{f['name']}` | `0x{f['end']:08X}` | {f['size']} | {ROLES[f['address']]} | {membership} |")
        lines.append('')
    (O/'function-map.md').write_text('\n'.join(lines)+'\n')
    print(json.dumps(summaries,indent=2))

if __name__=='__main__': main()
