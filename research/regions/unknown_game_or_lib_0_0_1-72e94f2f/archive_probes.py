"""Preserve ordinary C/H/notes and compact receipts; binaries stay local."""
from pathlib import Path
import hashlib, json, shutil

P=Path(__file__).resolve().parent
R=P.parents[2]
UNIT='unknown/game_or_lib_0_0_1'
NAMES=['fn_8012A688','fn_8012A898','fn_8012DB98','fn_8013A550','fn_8013B644']
H=lambda b: hashlib.sha256(b).hexdigest()

def main():
    records=[];history=[]
    for name in NAMES:
        base=R/'scratch'/UNIT
        experiments=[]
        for path in (base/name/'experiments').glob('*/result.json'):
            record=json.loads(path.read_text())
            experiments.append((record['created_at'],path,record))
            history.append(dict(function=name,experiment=str(path.relative_to(R)),
                status=record['status'],expected_size=record['expected_size'],actual_size=record.get('actual_size'),
                mismatched_bytes=record.get('mismatched_bytes'),error=record.get('error')))
        fresh=[(t,p,r) for t,p,r in experiments if r['status']=='match' and all(
            r['files'].get(name+suffix)==H((base/(name+suffix)).read_bytes()) for suffix in ('.c','.h','.notes.md'))]
        assert fresh,name
        _,receipt,r=sorted(fresh)[-1]
        assert r['compiler']=='prodg' and r['compiler_version']=='3.9.3' and r['flags']==['-c','-O3']
        assert r['expected_size']==r['actual_size']>=32 and r['mismatched_bytes']==0
        assert (receipt.parent/'expected.bin').read_bytes()==(receipt.parent/'actual.bin').read_bytes()
        dst=P/'probes'/name;dst.mkdir(parents=True,exist_ok=True)
        for suffix in ('.c','.h','.notes.md'): shutil.copy2(base/(name+suffix),dst/(name+suffix))
        shutil.copy2(receipt,dst/'result.json')
        binary=P/'artifacts/probes'/name;binary.mkdir(parents=True,exist_ok=True)
        for filename in ['expected.bin','actual.bin',name+'.o']:shutil.copy2(receipt.parent/filename,binary/filename)
        records.append(dict(function=name,bytes=r['actual_size'],exact=True,
            experiment_path=str(receipt.relative_to(R)),receipt='probes/'+name+'/result.json',
            expected_sha256=r['target_sha256'],actual_sha256=r['actual_sha256'],
            source_sha256=r['files'][name+'.c'],header_sha256=r['files'][name+'.h']))
    (P/'artifacts/compiler-probes.json').write_text(json.dumps(records,indent=2)+'\n')
    (P/'probe-summary.json').write_text(json.dumps(dict(compiler='prodg',version='3.9.3',flags=['-c','-O3'],
        total_exact_bytes=sum(r['bytes'] for r in records),probes=records),indent=2)+'\n')
    (P/'artifacts/probe-history.json').write_text(json.dumps(history,indent=2)+'\n')
    print('Archived',len(records),'exact probes,',sum(r['bytes'] for r in records),'bytes')

if __name__=='__main__': main()
