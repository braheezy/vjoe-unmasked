"""Preserve standalone probe inputs and compact exact-comparison receipts."""
from pathlib import Path
import json,hashlib,shutil
ROOT=Path(__file__).resolve().parents[3]
OUT=Path(__file__).resolve().parent
SCRATCH=ROOT/'scratch/unknown/pre_main_05_0'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
rows=[]
for source in sorted(SCRATCH.glob('fn_*.c')):
 n=source.stem; header=source.with_suffix('.h')
 records=[]
 for receipt in (SCRATCH/n/'experiments').glob('*/result.json'):
  r=json.loads(receipt.read_text());r['receipt']=str(receipt.relative_to(ROOT));records.append(r)
 records.sort(key=lambda r:r['created_at'])
 current=[r for r in records if r['files'].get(source.name)==sha(source) and r['files'].get(header.name)==sha(header)]
 assert current,(n,'no current-source experiment')
 r=current[-1];dest=OUT/'probes'/n;dest.mkdir(parents=True,exist_ok=True)
 for suffix in ('.c','.h','.notes.md'):
  p=SCRATCH/(n+suffix)
  if p.exists():shutil.copyfile(p,dest/p.name)
 (dest/'result.json').write_text(json.dumps(r,indent=2)+'\n')
 if r['status']=='match':
  p=ROOT/r['receipt'];d=p.parent
  assert (d/'expected.bin').read_bytes()==(d/'actual.bin').read_bytes()
  assert sha(d/'actual.bin')==r['target_sha256']==r['actual_sha256']
  assert r['mismatched_bytes']==0 and r['actual_size']==r['expected_size']
  assert r['compiler']=='prodg' and r['compiler_version']=='3.9.3' and r['flags']==['-c','-O3']
 row=dict(function=n,status=r['status'],expected_size=r['expected_size'],actual_size=r.get('actual_size'),mismatched_bytes=r.get('mismatched_bytes'),compiler=r['compiler'],version=r['compiler_version'],flags=r['flags'],receipt=r['receipt'],source_sha256=sha(source),header_sha256=sha(header),linked_sha256=r['target_sha256'],error=r.get('error'),experiments=len(records))
 rows.append(row)
exact=[r for r in rows if r['status']=='match']
summary=dict(exact_probe_count=len(exact),exact_probe_bytes=sum(r['expected_size'] for r in exact),probes=rows)
(OUT/'compiler-probes.json').write_text(json.dumps(summary,indent=2)+'\n')
print(json.dumps(summary,indent=2))
