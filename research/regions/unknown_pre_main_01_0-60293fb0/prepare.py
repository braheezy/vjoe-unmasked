"""Preserve compact probe receipts and annotate every scoped function."""
from pathlib import Path
import json,hashlib,shutil
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
UNIT='unknown/pre_main_01_0'
EXACT={
 'fn_800232C4':'74243a3641344563a47436bf0da9836c',
 'fn_800276F8':'dace654835004697a6df78c47b040413',
 'fn_80028980':'9fc9db15f5994496b7292786c205b41b',
 'fn_8002DBE0':'f8f7c5bab41c494d9dbee8b6c395f071',
 'fn_8002E4B0':'784ec33653a146e89519d9b3e6cc97e7',
}
ROLES='''
800200EC|Multi-stage movement/attack; bone-effect callback, actor spawning, collision descriptor 0x80214F44 and player interaction.
80020B5C|Animation 1/11, target-facing movement and return to action 1.
80020E30|Animation 8/9/10, attached effect 0x203, collision descriptor 0x80214F0C and transition to action 6.
800213E0|Target-facing/vertical motion, countdown, next-action router and animation-frame effect helper.
80021654|Target-facing/vertical motion with actions 0/1/3 selection and animation-frame effects.
80021900|Animation 8/9/10, attached effect 0x203, contact activation and actions 0/6/7 routing.
80021BF4|Static reaction dispatch using action byte +0x91; clears actor flag 0x1000.
80021C3C|Large reaction sequence with motion, random effects, health/context checks and shared action routing.
800223F8|Reaction recovery; starts timed sound/bone effects, changes animation and resumes action 6.
80022564|Ten-stage reaction/recovery; gravity, attached effects, health drain, motion and alternating routing.
80022D08|Starts sound/timer and up to six effect 0x105 attachments at model bones.
80022EF0|Stops sound handle, clears timer/flag and expires six attached effects.
80022F70|Terminal sequence: kind-dependent event, timer stages, sounds and removal flag.
80023104|Four-byte no-op major-state entry; excluded as compiler proof.
80023108|State-reset/animation-tick wrapper through fn_800FE8D8 and fn_800E36CC.
8002314C|Animation-tick wrapper; excluded as primary compiler proof.
8002316C|Signed bone-index loop creates requested effects and stores handles at +0x8B4.
800232C4|Exact branch-rich next-action selector: active mode, predicate(30), alternating actions 4/5 or action 0.
80023370|At animation frames 5/11/17, randomized position/ground-related effect creation.
800237F8|Registered controller update: gravity/bounds, major dispatch, timers and collision descriptor processing.
80023AC4|Registered contact/damage callback: contact arrays, health deltas and reaction/death transitions.
80023D60|Initializer: kind-specific health 5000/7000, difficulty scaling, collision and animation setup.
80023E98|Action dispatcher with timer/health regeneration and attached-effect cleanup.
80023F88|Initial animation, actor/player spatial-sector selection, timed motion and action choice.
800242AC|Large target/sector-dependent pursuit and jump sequence with vector transforms and action cycling.
80024CA8|Animation 3/22 and spawned attached actor, timed animation completion then action 0.
80024EAC|Large sector/trajectory attack: effect 0x119/0x23C, timed collision windows, vector movement.
80025894|Animation 15, randomized/spawned actor activity, collision descriptor 0x802152F8 and action 0.
80025D7C|Animation 12/13/14 sequence with sound, motion/flags and return to action 0.
80025F9C|Animation 24, attached effect 0x23C, countdown/flag cleanup and action 0.
80026184|Staged animation 4/5/16, facing interpolation, collision descriptor 0x802152F8 and actor spawning.
80026920|Staged animation 17/18/19, attached actor/collision descriptor 0x802153A0, next-action selection.
80026F6C|Spatial-sector-dependent movement, staged animation 4/5/24 and attached effect 0x23C.
80027578|Animation 15, timed collision descriptor 0x802152F8 and return to action 0.
800276F8|Exact static reaction dispatcher, float countdown <=0, expiry service and flag clear.
80027784|Common reaction slots 0..6: animation 20, sound/timed effects and mode-dependent action choice.
800279B8|Reaction slot 7: animation 23, attached effect 0x126 and return to action 0.
80027B04|Reaction slot 8: animation 23, context/actor flags, attached effect and return to action 0.
80027C40|Terminal/removal sequence using timer and cleanup service.
80027D4C|Animation-tick wrapper for major state 4.
80027D6C|Animation-tick wrapper for major state 5.
80027D8C|Animation-tick wrapper for major state 6.
80027DAC|Sets major/action 1/7; no use as compiler-family evidence.
80027DD4|Spatial sector classification from height and longitudinal position: boundaries 0/1800/3100.
80027E28|Starts sound/timer and up to nine effect 0x105 bone attachments.
800280D0|Stops sound handle, clears timer/flag and expires nine attached effects; last 03/B4 function.
80028150|Registered update: gravity/bounds, angle wrapping, subordinate handles and collision processing.
800285F4|Registered contact/damage callback; subtype gate, linked actor loss and damage/death reactions.
80028828|Initializer: health/difficulty, subtype paths, collision, animation/attachment setup, normalize kind to 4.
80028980|Exact action dispatch plus health thresholds 1333/2666 and phase/reset halfwords.
80028A14|Common next-action selection using spatial sector and actor flags.
80028AD4|Randomized phase/sector-based action routing; can delegate to fn_80028EC4.
80028EC4|Randomized action routing and shared movement/state helpers.
800291A4|Action 0/17: action selector, flag configuration, animation, facing and movement decisions.
80029394|Shared actions 1/7/19/23: animation/facing, randomized sound and linked actor/vector activity.
8002983C|Action 9: animation/facing, random sound and shared controller movement/transition helpers.
80029B94|Uses sector and random slot to select from the 44-triple coordinate table 0x802153E8.
80029C88|Actions 16/24: animation/facing, movement checks and recovery transition.
80029EE8|Forwards to shared handler fn_800B2EBC; no use as compiler evidence.
80029F08|Action 15: staged animation, facing, matrix/vector calculations and state transition.
8002A570|Action 22: world-position/facing calculations, flags, attached effect and subordinate spawn.
8002A82C|Action 2: animation/sound, linked actor spawn through fn_8002D854 and next state.
8002A958|Actions 3/13: related animation/sound and linked actor spawn/recovery.
8002AA94|Actions 4/6/10/20: phase-dependent multi-spawn patterns, effects, actor/context flags and facing.
8002B338|Action 5: sector/random coordinate selection, subordinate handle lifecycle, animation-driven relocation.
8002BA18|Action 8: movement/animation, effect creation and contact descriptor 0x8021579C.
8002BD30|Action 21: staged animation, collision descriptors, actor spawning and attachment updates.
8002C1AC|Reaction dispatcher: countdown, clears actor flags and static +0x91 array dispatch.
8002C26C|Reaction 0: facing, animation/sound, common movement helpers and recovery transition.
8002C488|Reaction 1: animation/random sound, countdown/movement and state recovery.
8002C7D4|Reaction 2: animation/random decisions, countdown/movement and recovery.
8002CB24|Reaction slots 3..6: common staged animation, sound, facing/timers and movement.
8002CF00|Reaction 7: facing, animation/sound and state transition.
8002D09C|Reaction 8: staged animation/random sound, countdown/facing and movement.
8002D41C|Animation-tick wrapper for major state 6.
8002D43C|Terminal sequence with effect/timer cleanup and removal flag.
8002D580|Shared animation-tick wrapper for major states 4/5.
8002D5A0|Clears/configures flags, creates subtype-zero attached model/object and visual setup.
8002D67C|Spawns kind 0xA4 subordinate with subtype, target-vector tables and parent/link fields.
8002D854|Spawns kind 0xA5 linked actor; random variants and reciprocal +0x106C pointers.
8002D9E8|Action 18: staged animation, timed fade at +0x277 and removal flag.
8002DAF0|Spawns kind 4/B5 subtype 1 and sets health/flags/visual byte for a subordinate.
8002DBE0|Exact kind-dependent paired flag selector; external reuse by other actor handlers is explicit.
8002DCF4|Wraps longitudinal position by context width and classifies four spatial sectors; external reuse.
8002DDA0|Controller-05 state-setter forwarding helper; all observed callers belong to 05, including continuation.
8002DDC0|Registered 05 update: physics/bounds, major dispatch, player link and paired effect/contact maintenance.
8002E06C|Registered 05 contact callback: guarded reactions, health/damage, secondary gauge +0x9DC and state restore.
8002E330|05 initializer: health 6000/9000, difficulty scaling, three contact descriptors, animation and flags.
8002E4B0|Exact action dispatch, gated collision descriptors and health thresholds 1500/4000 into phase +0x9BA.
8002E5B8|Action 0: shared facing/state selection, animation/motion and controller service calls.
8002E8A8|Action 1: animation/sound, float facing interpolation/wrap, movement and terrain-flag transitions.
8002EA7C|Action 2: coordinate/vector effect activity, animation/sound and transition through 05 helper.
8002ECC8|Action 3: animation, callback effect setup, collision descriptor and movement/state changes.
8002F080|Action 4: health-phase-dependent attack, facing/motion, collision, player interaction and callback setup.
8002F578|Actions 5/6: collision descriptors and position/motion helpers; transitions through 05 helper.
8002F810|Action 7 height guard: chooses action 2 or delegates to fn_8002F854.
8002F854|Large action-7 body: approach, repeated animation/attack substages, contact descriptors and effect capture.
'''

def main():
    fs=json.loads((HERE/'artifacts/inventory.json').read_text())
    plan=json.loads((HERE/'proposal.json').read_text())
    roles={'fn_'+a:r for a,r in (line.split('|',1) for line in ROLES.strip().splitlines())}
    assert set(roles)=={f['name'] for f in fs}, (set(roles)^{f['name'] for f in fs})
    proofs=[]
    for name,run in EXACT.items():
        d=ROOT/'scratch'/UNIT/name/'experiments'/run
        result=json.loads((d/'result.json').read_text())
        expected=(d/'expected.bin').read_bytes(); actual=(d/'actual.bin').read_bytes()
        f=next(f for f in fs if f['name']==name)
        assert result['status']=='match' and actual==expected and len(actual)==f['size']>=32
        assert hashlib.sha256(actual).hexdigest()==f['linked_sha256']
        out=HERE/'probes'/name;out.mkdir(parents=True,exist_ok=True)
        for suffix in ('.c','.h','.notes.md'):
            src=ROOT/'scratch'/UNIT/(name+suffix)
            assert src.read_bytes()==(d/(name+suffix)).read_bytes()
            shutil.copy2(src,out/src.name)
        shutil.copy2(d/'result.json',out/'result.json')
        proofs.append(dict(function=name,bytes=len(actual),compiler=result['compiler'],version=result['compiler_version'],flags=result['flags'],status='match',sha256=f['linked_sha256'],experiment=run,receipt=str((d/'result.json').relative_to(ROOT)),archive=f'probes/{name}/result.json'))
    (HERE/'compiler-probes.json').write_text(json.dumps(proofs,indent=2)+'\n')
    tables=json.loads((HERE/'artifacts/tables.json').read_text())
    annotated=[]
    rows=['# Complete scoped function map','','All 97 functions are included in address order; ends are exclusive. Extents/bytes are observations checked against the original DOL. Numeric callback membership is observed; responsibility descriptions are reconstructed. See report.md for evidence strength and uncertainties.','','| Function | End | Bytes | Responsibility | Table membership |','|---|---|---:|---|---|']
    last=None
    for f in fs:
        s=next(s for s in plan['segments'] if int(s['start'],16)<=f['address']<int(s['end'],16))
        membership=[f"{t['role']} @ {t['address']} [{','.join(str(e['index']) for e in t['entries'] if e['function']==f['name'])}]" for t in tables if any(e['function']==f['name'] for e in t['entries'])]
        if s['unit']!=last:
            rows.extend(['',f"Proposed unit: `{s['unit']}`. Category game C compatible; medium confidence; factory review recommended.",'','| Function | End | Bytes | Responsibility | Table membership |','|---|---|---:|---|---|']);last=s['unit']
        rows.append(f"| `{f['name']}` | `0x{f['end']:08X}` | {f['size']} | {roles[f['name']]} | {'; '.join(membership) or 'Helper / direct callers'} |")
        annotated.append(dict(function=f['name'],start=f"0x{f['address']:08X}",end=f"0x{f['end']:08X}",bytes=f['size'],unit=s['unit'],responsibility=roles[f['name']],table_membership=membership,call_sites=f['calls']))
    (HERE/'function-map.md').write_text('\n'.join(rows)+'\n')
    (HERE/'artifacts/functions-annotated.json').write_text(json.dumps(annotated,indent=2)+'\n')
    history=[]
    for p in sorted((ROOT/'scratch'/UNIT).glob('*/experiments/*/result.json')):
        r=json.loads(p.read_text());history.append({k:r[k] for k in ('function','created_at','status','expected_size','actual_size','mismatched_bytes','error') if k in r})
    (HERE/'probe-history.json').write_text(json.dumps(history,indent=2)+'\n')
    print(json.dumps(dict(functions=len(fs),exact_probes=len(proofs),exact_compiled_bytes=sum(r['bytes'] for r in proofs),experiments=len(history))))
if __name__=='__main__':main()
