"""Preserve current exact ordinary-C probes and compact receipts, never compiler output."""
from pathlib import Path
import json,hashlib,shutil
O=Path(__file__).resolve().parent;R=O.parents[2];S=R/'scratch/unknown/pre_main_02_0'
plan=json.loads((O/'proposal.json').read_text())
names=[s['probe_function'] for s in plan['segments']]+['fn_80044E8C','fn_8004B370']
receipts=[];attempts=[]
for n in names:
 hashes={n+s:hashlib.sha256((S/(n+s)).read_bytes()).hexdigest() for s in ['.c','.h','.notes.md']}
 records=[]
 for p in sorted((S/n/'experiments').glob('*/result.json')):
  r=json.loads(p.read_text());attempts.append(dict(function=n,experiment=p.relative_to(R).as_posix(),status=r['status'],expected_size=r['expected_size'],actual_size=r.get('actual_size'),mismatched_bytes=r.get('mismatched_bytes'),error=r.get('error')))
  if r.get('status')=='match' and all(r['files'].get(k)==v for k,v in hashes.items()):records.append((p,r))
 assert records,('no matching receipt for current source/header/notes',n)
 p,r=max(records,key=lambda x:x[1]['created_at']);assert r['actual_sha256']==r['target_sha256'] and r['actual_size']==r['expected_size']>=32
 out=O/'probes'/n;out.mkdir(parents=True,exist_ok=True)
 for suffix in ['.c','.h','.notes.md']:shutil.copyfile(S/(n+suffix),out/(n+suffix))
 shutil.copyfile(p,out/'result.json')
 receipts.append(dict(function=n,unit='unknown/pre_main_02_0',probe_source=(S/(n+'.c')).relative_to(R).as_posix(),probe_header=(S/(n+'.h')).relative_to(R).as_posix(),saved_source=(out/(n+'.c')).relative_to(O).as_posix(),saved_receipt=(out/'result.json').relative_to(O).as_posix(),experiment=p.relative_to(R).as_posix(),compiler=r['compiler'],version=r['compiler_version'],flags=r['flags'],expected_size=r['expected_size'],actual_size=r['actual_size'],mismatched_bytes=0,sha256=r['actual_sha256'],files=r['files'],inputs=r['inputs']))
(O/'compiler-probes.json').write_text(json.dumps(dict(original_unit=plan['unit'],exact_probes=len(receipts),exact_bytes=sum(r['actual_size'] for r in receipts),probes=receipts),indent=2)+'\n')
(O/'probe-attempts.json').write_text(json.dumps(sorted(attempts,key=lambda r:(r['function'],r['experiment'])),indent=2)+'\n')
print(json.dumps(dict(exact_probes=len(receipts),exact_bytes=sum(r['actual_size'] for r in receipts),attempts=len(attempts))))
