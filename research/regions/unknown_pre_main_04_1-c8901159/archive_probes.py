"""Archive C/header inputs and compact receipts; binary products stay in scratch."""
from pathlib import Path
import hashlib,json,shutil
S=Path(__file__).resolve().parent; ROOT=S.parents[2]
SCRATCH=ROOT/'scratch/unknown/pre_main_04_1'
sha=lambda b:hashlib.sha256(b).hexdigest()
index=[]
for source in sorted(SCRATCH.glob('fn_*.c')):
 n=source.stem; matching=[]
 for path in (SCRATCH/n/'experiments').glob('*/result.json'):
  r=json.loads(path.read_text())
  if all(r.get('files',{}).get(n+x)==sha((SCRATCH/(n+x)).read_bytes()) for x in ['.c','.h']):matching.append((r['created_at'],path,r))
 assert matching,n
 _,path,r=max(matching)
 status='exact' if r['status']=='match' else r['status']
 dest=S/('probes' if status=='exact' else 'unmatched-probes')/n;dest.mkdir(parents=True,exist_ok=True)
 for suffix in ['.c','.h','.notes.md']:
  src=path.parent/(n+suffix)
  if src.exists():shutil.copy2(src,dest/src.name)
 shutil.copy2(path,dest/'result.json')
 expected=(path.parent/'expected.bin').read_bytes();actual=(path.parent/'actual.bin').read_bytes()
 assert sha(expected)==r['target_sha256'] and sha(actual)==r['actual_sha256']
 if status=='exact':assert expected==actual and len(expected)>=32
 index.append(dict(function=n,status=status,expected_bytes=len(expected),actual_bytes=len(actual),mismatched_bytes=r['mismatched_bytes'],receipt=str(path.relative_to(ROOT)),archive=str(dest.relative_to(S)),compiler=r['compiler'],version=r['compiler_version'],flags=r['flags'],target_sha256=sha(expected),actual_sha256=sha(actual),source_sha256=sha(source.read_bytes()),header_sha256=sha((SCRATCH/(n+'.h')).read_bytes())))
(S/'compiler-probes.json').write_text(json.dumps(index,indent=2)+'\n')
print(json.dumps(dict(exact_probes=sum(r['status']=='exact' for r in index),exact_bytes=sum(r['expected_bytes'] for r in index if r['status']=='exact'),unmatched=[r['function'] for r in index if r['status']!='exact'])))
