# Adapted from ../unknown_game_or_lib_1_1-a83df1d0/archive_probes.py; regenerated against current original inputs.
"""Archive current exact probe inputs and compact receipts; binary output stays in artifacts/."""
from pathlib import Path
import json,shutil,hashlib
HERE=Path(__file__).resolve().parent; ROOT=HERE.parents[2]
UNIT='unknown/game_or_lib_1_1'
FUNCTIONS=['fn_8017D8EC','fn_8017E720','fn_8017FE64']
receipts=[]
for n in FUNCTIONS:
 scratch=ROOT/'scratch'/UNIT
 exps=list((scratch/n/'experiments').glob('*/result.json'))
 valid=[]
 for path in exps:
  r=json.loads(path.read_text())
  if r['status']=='match' and all(hashlib.sha256((scratch/file).read_bytes()).hexdigest()==digest for file,digest in r['files'].items()):valid.append((r['created_at'],path,r))
 assert valid,n
 _,path,r=max(valid)
 out=HERE/'probes'/n; out.mkdir(parents=True,exist_ok=True)
 for suffix in ('.c','.h','.notes.md'):shutil.copyfile(scratch/(n+suffix),out/(n+suffix))
 shutil.copyfile(path,out/'result.json')
 bins=HERE/'artifacts/compiler'/n; bins.mkdir(parents=True,exist_ok=True)
 for name in ('expected.bin','actual.bin'):shutil.copyfile(path.parent/name,bins/name)
 receipts.append(dict(function=n,size=r['expected_size'],status=r['status'],mismatched_bytes=r['mismatched_bytes'],compiler=r['compiler'],compiler_version=r['compiler_version'],flags=r['flags'],experiment=path.parent.relative_to(ROOT).as_posix(),receipt=(out/'result.json').relative_to(HERE).as_posix(),source_sha256=r['files'][n+'.c'],header_sha256=r['files'][n+'.h'],target_sha256=r['target_sha256'],actual_sha256=r['actual_sha256']))
(HERE/'compiler-probes.json').write_text(json.dumps(receipts,indent=2)+'\n')
print(json.dumps(dict(probes=len(receipts),exact_bytes=sum(r['size'] for r in receipts),experiments=[r['experiment'] for r in receipts])))
