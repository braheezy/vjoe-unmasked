"""Archive matching C/H/notes and compact receipts, retaining experiments in scratch."""
from pathlib import Path
import hashlib,json,shutil
P=Path(__file__).resolve().parent
R=P.parents[2]
UNIT='unknown/game_or_lib_0_1_1'
NAMES=['fn_801500D0','fn_8014FF04','fn_801513AC','fn_801517DC','fn_80151974']
def sha(data):return hashlib.sha256(data).hexdigest()
def main():
    receipts=[]
    for n in NAMES:
        s=R/'scratch'/UNIT
        paths=sorted((s/n/'experiments').glob('*/result.json'),key=lambda p:p.stat().st_mtime_ns,reverse=True)
        assert paths,n
        latest=paths[0];record=json.loads(latest.read_text());e=latest.parent
        assert record['status']=='match' and record['mismatched_bytes']==0,(n,record['status'])
        assert record['compiler']=='prodg' and record['compiler_version']=='3.9.3' and record['flags']==['-c','-O3']
        expected=(e/'expected.bin').read_bytes();actual=(e/'actual.bin').read_bytes()
        assert expected==actual and len(expected)==record['expected_size']>=32
        assert sha(expected)==record['target_sha256']==record['actual_sha256']
        dst=P/'probes'/n;dst.mkdir(parents=True,exist_ok=True)
        for suffix in ['.c','.h','.notes.md']:
            src=s/(n+suffix)
            assert sha(src.read_bytes())==record['files'][src.name]
            assert (e/src.name).read_bytes()==src.read_bytes()
            shutil.copyfile(src,dst/src.name)
        for name,digest in record['inputs'].items():assert sha((R/name).read_bytes())==digest,name
        shutil.copyfile(latest,dst/'result.json')
        receipts.append(dict(function=n,bytes=len(expected),experiment=str(latest.relative_to(R)),archived_receipt=str((dst/'result.json').relative_to(P)),source=str((s/(n+'.c')).relative_to(R)),header=str((s/(n+'.h')).relative_to(R)),expected_sha256=sha(expected),actual_sha256=sha(actual),compiler=record['compiler'],version=record['compiler_version'],flags=record['flags'],status=record['status']))
    data=dict(unit=UNIT,probe_count=len(receipts),exact_bytes=sum(r['bytes'] for r in receipts),probes=receipts)
    (P/'probe-summary.json').write_text(json.dumps(data,indent=2)+'\n')
    print(json.dumps(data,indent=2))
if __name__=='__main__':main()
