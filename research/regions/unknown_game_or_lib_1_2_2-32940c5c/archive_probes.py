"""Archive current exact standalone probe inputs and compact receipts."""
from pathlib import Path
import json, hashlib, shutil

P=Path(__file__).resolve().parent
R=P.parents[2]
UNIT='unknown/game_or_lib_1_2_2'
NAMES=['fn_80194208','fn_8019BEFC','fn_8019CAC0','fn_8019D8A4','fn_8019E94C','fn_801A3C94']

def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()

def main():
    receipts=[]
    for n in NAMES:
        scratch=R/'scratch'/UNIT
        candidates=[]
        for receipt in (scratch/n/'experiments').glob('*/result.json'):
            r=json.loads(receipt.read_text())
            if r.get('status')!='match':continue
            if all(r['files'][n+ext]==digest(scratch/(n+ext)) for ext in ('.c','.h')):
                candidates.append((r['created_at'],receipt,r))
        assert candidates,n
        _,receipt,r=max(candidates)
        exp=receipt.parent
        assert r['compiler']=='prodg' and r['compiler_version']=='3.9.3' and r['flags']==['-c','-O3']
        assert r['expected_size']==r['actual_size']>=32 and r['mismatched_bytes']==0
        assert (exp/'actual.bin').read_bytes()==(exp/'expected.bin').read_bytes()
        dest=P/'probes'/n
        dest.mkdir(parents=True,exist_ok=True)
        for ext in ('.c','.h','.notes.md'):
            shutil.copyfile(exp/(n+ext),dest/(n+ext))
        shutil.copyfile(receipt,dest/'result.json')
        generated=P/'artifacts'/'probes'/n
        generated.mkdir(parents=True,exist_ok=True)
        for f in ('actual.bin','expected.bin'):
            shutil.copyfile(exp/f,generated/f)
        receipts.append(dict(function=n,bytes=r['expected_size'],status=r['status'],
            compiler=r['compiler'],version=r['compiler_version'],flags=r['flags'],
            experiment=exp.relative_to(R).as_posix(),source_sha256=digest(dest/(n+'.c')),
            header_sha256=digest(dest/(n+'.h')),expected_sha256=r['target_sha256'],
            actual_sha256=r['actual_sha256'],mismatched_bytes=r['mismatched_bytes']))
    (P/'compiler-probes.json').write_text(json.dumps(receipts,indent=2)+'\n')
    paths=['build/native-tools/wibo']+['build/tools/compilers/ProDG/3.9.3/'+n for n in ('ngccc.exe','cc1.exe','CPP.exe','NgcAs.exe')]
    (P/'tool-provenance.json').write_text(json.dumps(dict(compiler='prodg',version='3.9.3',flags=['-c','-O3'],tools=[dict(path=p,sha256=digest(R/p)) for p in paths]),indent=2)+'\n')
    print(json.dumps(dict(exact_probes=len(receipts),exact_bytes=sum(r['bytes'] for r in receipts))))

if __name__=='__main__':main()
