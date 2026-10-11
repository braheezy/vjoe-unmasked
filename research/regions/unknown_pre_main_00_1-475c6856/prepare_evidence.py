"""Archive research receipts and annotate the verified function inventory.

Writes only this session directory. Scratch probes remain in their original
unit for independent harness reproduction. This is not promotion tooling.
"""
from pathlib import Path
import hashlib
import json
import shutil

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
EXACT = {
    'fn_8001887C': '9ce841872d7948b9817162a52a1533cc',
    'fn_80018CF0': '5832c6955c8c40cc8c74c03fe6d6f2d7',
    'fn_8001EB18': '19ca2149049f466da984e4d1a0908e70',
    'fn_8001EDFC': '5ceb2de0775d41c6ab1cd4a3b2cac615',
    'fn_8001E41C': '1f40b5bd1e524d288352b8ccb76faa9d',
}
GROUPS = [
    ('game/actor_common_actions_tail', 0x80012E44, 0x80018E80),
    ('game/actor_controller_01_b3', 0x80018E80, 0x8001EC2C),
    ('game/actor_controller_02_b2_front', 0x8001EC2C, 0x800200EC),
]
ROLES = {
    'fn_80012E44': 'Bone-index loop; creates attached effects using the requested effect ID.',
    'fn_80013018': 'Kind 0x0F coordination: linked actor scan, proximity/facing and next-action selection.',
    'fn_800133F8': 'Common next-action selector; kind/subtype cases, random choice and player-side counter.',
    'fn_800137E0': 'Boolean comparison of actor floats +0xB1C and +0x2D4.',
    'fn_80013800': 'Height/terrain comparisons and common action/substate transitions.',
    'fn_80013A64': 'Common action 1 wrapper; movement/delay checks and seven-way substate dispatch.',
    'fn_80013C10': 'Action 1 substate 0: facing, animation 2/0x8A, movement and next-substate decisions.',
    'fn_80013F14': 'Action 1 substate 1: facing, animation 5/0x75, flag helper and movement.',
    'fn_800141F0': 'Action 1 substate 2: animation 6/0x76, flag helper and next-action selection.',
    'fn_800145F8': 'Action 1 substate 3: animation 8/0x74, terrain/height and next-action decisions.',
    'fn_80014A3C': 'Action 1 substate 4: animation 3, movement and substate reset.',
    'fn_80014BD4': 'Action 1 substate 5: facing, animation 2/0x8A and terrain-dependent transitions.',
    'fn_80014DD0': 'Action 1 substate 6: animation 6/0x49 and movement/substate transition.',
    'fn_80014EF8': 'Randomized effect spawn around the actor; effect ID supplied by caller.',
    'fn_80015054': 'Current/maximum health threshold checks, effect spawning and flag/sound changes.',
    'fn_8001560C': 'Common action 40: multi-stage reaction, health/effects, animation and next action.',
    'fn_80015F7C': 'Common action 41: multi-stage reaction with attached effect/transform and motion.',
    'fn_80016638': 'Common action 42: large kind-dependent reaction, health/effects and state selection.',
    'fn_80016FC0': 'Common action 43: reaction/movement, countdown setup and vector helper.',
    'fn_80017588': 'Common action 44: reaction, attached effects, movement and terminal-state tests.',
    'fn_80017C78': 'Common action 45: reaction, attached effects, movement and terminal-state tests.',
    'fn_8001815C': 'Common action 46: reaction, attached effects, movement and terminal-state tests.',
    'fn_8001887C': 'Common action 47: two-stage animation/sound/vector setup, countdown and recovery transition.',
    'fn_800189E4': 'Common action 48: randomized animation, timers, health/terrain checks and flag restoration.',
    'fn_80018CE0': 'Clears selected actor flag bits at +0x17C (mask 0xFFC0FFFF).',
    'fn_80018CF0': 'Kind-specific two-pair flag update; special service call for kind 0x14.',
    'fn_80018DA8': 'Kind/subtype-dependent countdown +0x7DC and flag +0x7A8 setup.',
    'fn_80018E80': 'Controller 01/B3 update: physics/bounds, major-state dispatch and collision descriptors.',
    'fn_80019184': 'Controller 01/B3 contact/damage callback; nearby actor checks and health/state responses.',
    'fn_800194B0': 'Major state 0 initializer: health, collision, animation, attached object and display setup.',
    'fn_800196C8': 'Major state 1 wrapper: fourteen-way action dispatch and contact-state flag.',
    'fn_80019778': 'Action 0: staged animation, facing/movement and next-action transition.',
    'fn_80019A50': 'Action 1: target-facing movement, distance checks and shared action routing.',
    'fn_8001A168': 'Action 2: jump/vertical motion, collision activation and attached effect ID 0x128.',
    'fn_8001AADC': 'Action 3: staged movement/target interaction and shared next-action routing.',
    'fn_8001B1B4': 'Action 4: staged attack/movement, world effects and collision activation.',
    'fn_8001B8C0': 'Proximity and player packed state 1/6 predicate; returns 2 or 0.',
    'fn_8001B924': 'Action 5: staged movement, kind-specific animation and proximity predicate.',
    'fn_8001BE60': 'Action 6: randomized sound, staged animation and next-action/event transition.',
    'fn_8001C094': 'Action 7: distance/trajectory calculations, staged animation and attached effects.',
    'fn_8001C8D0': 'Action 8: animation/movement stages and spawned actor/object interaction.',
    'fn_8001CD14': 'Action 9: animation, effect/timer helpers and next-action routing.',
    'fn_8001CF60': 'Action 10: related-actor lookup, animation/movement and attachment updates.',
    'fn_8001D398': 'Action 11: large facing/vertical movement sequence with distance-dependent variants.',
    'fn_8001DC6C': 'Action 12: staged animation, attached effect creation and next-action/event transition.',
    'fn_8001DFB4': 'Action 13: randomized sound, attachment/effects and distance-dependent action routing.',
    'fn_8001E41C': 'Major state 2 wrapper: static reaction table, countdown expiry/clamp and flag clear.',
    'fn_8001E4A4': 'Timed reaction entries 0..6: animation/sound and recovery routing.',
    'fn_8001E79C': 'Timed reaction entry 7: distinct animation/sound and recovery routing.',
    'fn_8001E9A8': 'Major state 3 terminal sequence: disables contact, stages a timer and marks removal.',
    'fn_8001EAB8': 'Major state 4 animation-tick wrapper.',
    'fn_8001EAD8': 'Major state 5 animation-tick wrapper.',
    'fn_8001EAF8': 'Major state 6 animation-tick wrapper.',
    'fn_8001EB18': 'Shared next-action routing: mode tests, alternating 6/7 and limited action 5 repetitions.',
    'fn_8001EC2C': 'Controller 02/B2 update: bounds, major-state dispatch and collision descriptors.',
    'fn_8001EDFC': 'Controller 02/B2 contact/damage callback: hit flags, health deltas and reaction/death states.',
    'fn_8001F030': 'Major state 0 initializer: health, animation remapping, collision and display setup.',
    'fn_8001F174': 'Major state 1 wrapper: target vector selection and twelve-way action dispatch.',
    'fn_8001F330': 'Action 0: staged animation, facing/movement and timer/state changes.',
    'fn_8001F6E8': 'Action 1: target following, phase-driven vertical oscillation and timer/state changes.',
    'fn_8001FDBC': 'Action 2: staged movement and timed effect ID 0x203 plus collision activation.',
}

def main():
    inventory = json.loads((HERE/'artifacts/inventory.json').read_text())
    proofs = []
    for name, experiment in EXACT.items():
        source = ROOT/'scratch/unknown/pre_main_00_1'/name/'experiments'/experiment
        result = json.loads((source/'result.json').read_text())
        expected, actual = (source/'expected.bin').read_bytes(), (source/'actual.bin').read_bytes()
        assert result['status'] == 'match' and expected == actual and len(actual) >= 32
        f = next(f for f in inventory if f['name'] == name)
        assert hashlib.sha256(expected).hexdigest() == f['linked_sha256']
        for suffix in ('.c', '.h', '.notes.md'):
            assert (ROOT/'scratch/unknown/pre_main_00_1'/(name+suffix)).read_bytes() == (source/(name+suffix)).read_bytes()
        destination = HERE/'probes'/name
        destination.mkdir(parents=True, exist_ok=True)
        for file in source.iterdir():
            if file.is_file(): shutil.copy2(file, destination/file.name)
        proofs.append(dict(function=name, address=f"0x{f['address']:08X}", bytes=len(actual),
            experiment=experiment, compiler=result['compiler'], version=result['compiler_version'],
            flags=result['flags'], status=result['status'], sha256=hashlib.sha256(actual).hexdigest(),
            receipt=source.relative_to(ROOT).as_posix()+'/result.json',
            archived_receipt=destination.relative_to(HERE).as_posix()+'/result.json'))
    (HERE/'artifacts/compiler-probes.json').write_text(json.dumps(proofs, indent=2)+'\n')
    history = []
    for path in sorted((ROOT/'scratch/unknown/pre_main_00_1').glob('*/experiments/*/result.json')):
        result = json.loads(path.read_text())
        keys = ['function','compiler','compiler_version','flags','created_at','status',
                'expected_size','actual_size','mismatched_bytes','error']
        history.append(dict(receipt=path.relative_to(ROOT).as_posix(),
                            **{k:result[k] for k in keys if k in result}))
    (HERE/'artifacts/probe-history.json').write_text(json.dumps(history, indent=2)+'\n')
    annotated = []
    rows = ['# Complete function map', '',
            'All extents are observed in the split assembly and verified against the DOL. '
            'Numeric table membership is observed; semantic responsibility labels are reconstructed. '
            'This map covers all 61 functions exactly. End addresses are exclusive.', '',
            '| Function | End | Bytes | Proposed unit | Observed behavior / reconstructed responsibility |',
            '|---|---|---:|---|---|']
    assert len(ROLES) == len(inventory)
    for f in inventory:
        unit = next(unit for unit, a, b in GROUPS if a <= f['address'] < b)
        role = ROLES[f['name']]
        annotated.append(dict(function=f['name'],start=f"0x{f['address']:08X}",
            end=f"0x{f['end']:08X}",bytes=f['size'],unit=unit,responsibility=role,
            calls=[dict(site=f"0x{c['pc']:08X}",target=c['target']) for c in f['calls']]))
        rows.append(f"| `{f['name']}` | `0x{f['end']:08X}` | {f['size']} | `{unit}` | {role} |")
    (HERE/'artifacts/functions-annotated.json').write_text(json.dumps(annotated, indent=2)+'\n')
    (HERE/'function-map.md').write_text('\n'.join(rows)+'\n')
    print(json.dumps(dict(exact_probes=len(proofs), compiled_matching_bytes=sum(p['bytes'] for p in proofs),
                          functions=len(annotated), experiments=len(history))))

if __name__ == '__main__': main()
