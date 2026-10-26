"""Preserve final candidate text and compact receipts in this research session."""
from pathlib import Path
import hashlib,json,shutil
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[2];S=ROOT/'scratch/unknown/game_systems_1'
plan=json.loads((HERE/'proposal.json').read_text());inventory=json.loads((HERE/'artifacts/inventory.json').read_text());fs={f['name']:f for f in inventory}
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
rows=[];attempts=[]
for p in sorted(S.glob('*.c')):
 name=p.stem;h=p.with_suffix('.h');notes=p.with_suffix('.notes.md')
 results=sorted((S/name/'experiments').glob('*/result.json'),key=lambda p:p.stat().st_mtime)
 if not results:continue
 latest=results[-1];r=json.loads(latest.read_text())
 for rp in results:
  x=json.loads(rp.read_text());attempts.append(dict(function=name,experiment=rp.parent.name,status=x['status'],expected_size=x.get('expected_size'),actual_size=x.get('actual_size'),mismatched_bytes=x.get('mismatched_bytes'),error=x.get('error')))
 exact=r['status']=='match' and r['files'].get(p.name)==sha(p) and r['files'].get(h.name)==sha(h)
 out=HERE/('probes' if exact else 'unmatched')/name;out.mkdir(parents=True,exist_ok=True)
 for path in (p,h,notes):
  if path.exists():shutil.copyfile(path,out/path.name)
 shutil.copyfile(latest,out/'result.json')
 group=next(s for s in plan['segments'] if int(s['start'],16)<=fs[name]['address']<int(s['end'],16))
 row=dict(function=name,address=f'0x{fs[name]["address"]:08X}',group=group['unit'],primary=group['probe_function']==name,exact_current_candidate=exact,source=f'{out.relative_to(HERE)}/{p.name}',header=f'{out.relative_to(HERE)}/{h.name}',receipt=f'{out.relative_to(HERE)}/result.json',scratch_source=p.relative_to(ROOT).as_posix(),scratch_header=h.relative_to(ROOT).as_posix(),experiment=latest.parent.name,status=r['status'],expected_size=r['expected_size'],actual_size=r.get('actual_size'),mismatched_bytes=r.get('mismatched_bytes'),source_sha256=sha(p),header_sha256=sha(h),target_sha256=r['target_sha256'],actual_sha256=r.get('actual_sha256'))
 rows.append(row)
 if group['probe_function']==name:assert exact
settings=json.loads((ROOT/'config/GVJE08/compiler.json').read_text());assert (settings['compiler'],settings['version'],settings['flags'])==('prodg','3.9.3',['-c','-O3'])
receipt=dict(original_unit=plan['unit'],compiler='prodg',version='3.9.3',flags=['-c','-O3'],compiler_executable_sha256=sha(ROOT/'build/tools/compilers/ProDG/3.9.3/ngccc.exe'),wibo_sha256=sha(ROOT/'build/native-tools/wibo'),compiler_config_sha256=sha(ROOT/'config/GVJE08/compiler.json'),exact_functions=sum(r['exact_current_candidate'] for r in rows),exact_bytes=sum(r['expected_size'] for r in rows if r['exact_current_candidate']),probes=rows)
(HERE/'compiler-probes.json').write_text(json.dumps(receipt,indent=2)+'\n');(HERE/'artifacts/probe-attempts.json').write_text(json.dumps(attempts,indent=2)+'\n')
print(json.dumps({k:v for k,v in receipt.items() if k!='probes'}))
