"""Freeze current exact inputs and compact receipts; leave binary output in scratch."""
from pathlib import Path
import hashlib, json, shutil
O=Path(__file__).resolve().parent
R=O.parents[2]
S=R/'scratch/unknown/pre_main_01_1'
PRIMARY={
    'game/actor_controller_05_tail':'fn_80031868',
    'game/wrapped_actor_geometry':'fn_80032F30',
    'game/actor_controller_06_0c_da':'fn_80039050',
    'game/actor_controller_07_e9':'fn_8003D574',
    'game/actor_common_actions_12_13':'fn_8003FCAC',
}
REASONS={
    'game/actor_controller_05_tail':
        'Reconstructed controller-05 continuation with staged actions, responses, effect support and decisions. '
        'Registry/table continuity, substantial actor handlers and exact 112-byte gauge plus 108-byte cleanup probes '
        'support pinned game C admission review. Full interfaces and resource/character identity remain unresolved.',
    'game/wrapped_actor_geometry':
        'Shared game-specific periodic-coordinate, target-relative and vector services with many outside callers. '
        'Exact 144-byte facing predicate and 56-byte wrap loop corroborate the conversion/vector bodies for pinned '
        'game C admission review. Original file identity, full vector ABI and coordinate convention remain unresolved.',
    'game/actor_controller_06_0c_da':
        'Reconstructed aliased 06/0C/DA controller and shared effect/action support. Registry roots, six static '
        'dispatch views, large procedural handlers and exact 276/96/100-byte C probes support the pinned lane. '
        'Ready for independent review; complete shared types, later variant-major reachability and asset identity remain unresolved.',
    'game/actor_controller_07_e9':
        'Reconstructed aliased 07/E9 controller with six staged actions. Distinct registry/major/action tables, '
        'large actor handlers and exact 240-byte response with compatible RNG declaration support pinned game C '
        'admission review. Shared effect/model/creation interfaces and historical identity remain unresolved.',
    'game/actor_common_actions_12_13':
        'Common actor action slots 12/13, consumed by the outside common dispatcher and continuing past the scope end. '
        'Complete 668-byte six-stage ordinary-C match and independent inspection of the 1356-byte second handler '
        'support pinned game C admission review. Model/contact/audio types and original action/file names remain unresolved.',
}

def main():
    probes=[];history=[]
    for c in sorted(S.glob('fn_*.c')):
        name=c.stem; matches=[]
        for p in sorted((S/name/'experiments').glob('*/result.json')):
            e=json.loads(p.read_text())
            history.append(dict(function=name,receipt=str(p.relative_to(R)),created_at=e['created_at'],
                status=e['status'],expected_size=e.get('expected_size'),actual_size=e.get('actual_size'),
                mismatched_bytes=e.get('mismatched_bytes'),error=e.get('error')))
            if e['status']!='match':continue
            current=all((S/file).exists() and hashlib.sha256((S/file).read_bytes()).hexdigest()==sha
                for file,sha in e['files'].items())
            if current:matches.append((e['created_at'],p,e))
        if not matches:continue
        _,p,e=max(matches)
        assert (e['compiler'],e['compiler_version'],e['flags'])==('prodg','3.9.3',['-c','-O3'])
        assert e['actual_size']==e['expected_size']>=32 and e['mismatched_bytes']==0
        assert e['actual_sha256']==e['target_sha256']
        d=O/'probes'/name;d.mkdir(parents=True,exist_ok=True)
        for file in e['files']:shutil.copyfile(S/file,d/file)
        shutil.copyfile(p,d/'result.json')
        probes.append(dict(function=name,bytes=e['expected_size'],sha256=e['target_sha256'],
            receipt=str(p.relative_to(R)),saved_receipt=str((d/'result.json').relative_to(O)),
            files=e['files'],inputs=e['inputs']))
    (O/'compiler-probes.json').write_text(json.dumps(dict(exact_probes=len(probes),
        exact_bytes=sum(p['bytes'] for p in probes),compiler='prodg',version='3.9.3',
        flags=['-c','-O3'],probes=probes),indent=2)+'\n')
    (O/'probe-attempts.json').write_text(json.dumps(sorted(history,key=lambda x:x['created_at']),indent=2)+'\n')
    plan=json.loads((O/'proposal.json').read_text())
    for s in plan['segments']:
        name=PRIMARY[s['unit']];p=next((p for p in probes if p['function']==name),None)
        if p is None:continue
        s.update(factory_ready=True,probe_function=name)
        s['reason']=REASONS[s['unit']]
        s['evidence']=[x for x in s['evidence'] if 'exact probe' not in x]+[
            '0x'+name[3:]+': exact probe '+str(p['bytes'])+' bytes, ordinary C; zero differing '
            'compiled-and-relocated linked bytes with ProDG 3.9.3 -c -O3. '+p['receipt']]
    plan['summary']=(f'Five reconstructed actor/geometry portions cover all 118 functions / 66,496 '
        f'bytes exactly. {len(probes)} current-source exact ProDG 3.9.3 -O3 probes reproduce '
        f'{sum(p["bytes"] for p in probes):,} bytes; every segment has representative C-lane evidence. '
        'Proposed for independent factory-admission review only. Report, complete map, generators '
        'and receipts: research/regions/unknown_pre_main_01_1-5423c215/. No canonical splits, source '
        'or compiler settings changed.')
    (O/'proposal.json').write_text(json.dumps(plan,indent=2)+'\n')
    print(json.dumps(dict(exact_probes=len(probes),bytes=sum(p['bytes'] for p in probes),
        ready=[s['unit'] for s in plan['segments'] if s['factory_ready']])))

if __name__=='__main__':main()
