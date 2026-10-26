"""Preserve compiler inputs/compact receipts, never objects or generated binaries."""
from pathlib import Path
import json,hashlib,shutil
P=Path(__file__).resolve().parent;R=P.parents[2];S=R/'scratch/unknown/pre_main_02_1'
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
exact=['fn_80051270','fn_800518BC','fn_80051930','fn_800526C4','fn_80056378','fn_800574E8','fn_800585F4','fn_80059CA4','fn_8005D4C4','fn_8005D564','fn_8005E190']
receipts=[]
for name in exact:
 ex=sorted((S/name/'experiments').glob('*/result.json'),key=lambda p:p.stat().st_mtime)[-1];r=json.loads(ex.read_text())
 assert r['status']=='match' and r['mismatched_bytes']==0 and r['expected_size']==r['actual_size']>=32,name
 assert r['compiler']=='prodg' and r['compiler_version']=='3.9.3' and r['flags']==['-c','-O3'],name
 dst=P/'probes'/name;dst.mkdir(parents=True,exist_ok=True)
 for f,h in r['files'].items():
  assert sha(S/f)==h,(name,f)
  shutil.copyfile(S/f,dst/f)
 shutil.copyfile(ex,dst/'result.json')
 receipts.append(dict(function=name,unit='unknown/pre_main_02_1',compiler='prodg',version='3.9.3',flags=r['flags'],status=r['status'],expected_size=r['expected_size'],actual_size=r['actual_size'],mismatched_bytes=r['mismatched_bytes'],sha256=r['actual_sha256'],probe_source=(S/(name+'.c')).relative_to(R).as_posix(),probe_header=(S/(name+'.h')).relative_to(R).as_posix(),saved_directory=dst.relative_to(P).as_posix(),experiment=ex.relative_to(R).as_posix(),files=r['files'],inputs=r['inputs']))
# Keep the two incomplete candidates explicitly separate from admission evidence.
for name in ['fn_800508F8','fn_80051100']:
 dst=P/'incomplete-probes'/name;dst.mkdir(parents=True,exist_ok=True)
 for ext in ['.c','.h','.notes.md']:shutil.copyfile(S/(name+ext),dst/(name+ext))
 ex=sorted((S/name/'experiments').glob('*/result.json'),key=lambda p:p.stat().st_mtime)[-1]
 r=json.loads(ex.read_text());compact={k:v for k,v in r.items() if k!='differences'}
 compact['current_source_hashes']={name+ext:sha(S/(name+ext)) for ext in ['.c','.h','.notes.md']}
 compact['current_inputs_not_rechecked_after_declaration_audit']=True
 compact['admission_evidence']=False
 (dst/'result.json').write_text(json.dumps(compact,indent=2)+'\n')
attempts=[]
for p in sorted(S.glob('*/experiments/*/result.json')):
 r=json.loads(p.read_text());attempts.append(dict(function=r['function'],experiment=p.relative_to(R).as_posix(),created_at=r['created_at'],status=r['status'],expected_size=r.get('expected_size'),actual_size=r.get('actual_size'),mismatched_bytes=r.get('mismatched_bytes'),error=r.get('error'),files=r['files']))
attempts.sort(key=lambda r:r['created_at'])
(P/'compiler-probes.json').write_text(json.dumps(dict(exact_probes=len(receipts),exact_bytes=sum(r['actual_size'] for r in receipts),probes=receipts),indent=2)+'\n')
(P/'probe-attempts.json').write_text(json.dumps(attempts,indent=2)+'\n')
print(json.dumps(dict(exact_probes=len(receipts),exact_bytes=sum(r['actual_size'] for r in receipts),attempts=len(attempts))))
