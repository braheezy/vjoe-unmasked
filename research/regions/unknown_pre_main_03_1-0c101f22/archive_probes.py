"""Archive only reproducible C/header/context and compact exact-match receipts."""
from pathlib import Path
import json,hashlib,shutil
P=Path(__file__).resolve().parent;R=P.parents[2];S=R/'scratch/unknown/pre_main_03_1'
names=['fn_80070094','fn_80070C50','fn_800733FC','fn_80077468','fn_8007BB24','fn_8007C9D8','fn_8007D898']
def sha(b):return hashlib.sha256(b).hexdigest()
receipts=[];history=[]
for name in names:
 c=S/f'{name}.c';h=S/f'{name}.h';matching=[]
 for record in sorted((S/name/'experiments').glob('*/result.json')):
  data=json.loads(record.read_text())
  history.append({k:data[k] for k in ('function','status','created_at','expected_size','actual_size','mismatched_bytes','error') if k in data}|{'record':str(record.relative_to(R))})
  if data.get('status')=='match' and data['files'][c.name]==sha(c.read_bytes()) and data['files'][h.name]==sha(h.read_bytes()):matching.append(record)
 assert matching,name
 record=max(matching,key=lambda p:p.stat().st_mtime);data=json.loads(record.read_text());exp=record.parent
 assert data['compiler']=='prodg' and data['compiler_version']=='3.9.3' and data['flags']==['-c','-O3']
 expected=(exp/'expected.bin').read_bytes();actual=(exp/'actual.bin').read_bytes()
 assert expected==actual and data['expected_size']>=32
 dest=P/'probes'/name;dest.mkdir(parents=True,exist_ok=True)
 for suffix in ('.c','.h','.notes.md'):shutil.copyfile(exp/(name+suffix),dest/(name+suffix))
 shutil.copyfile(record,dest/'result.json')
 receipts.append(dict(function=name,bytes=len(expected),status='match',compiler='prodg',version='3.9.3',flags=['-c','-O3'],expected_sha256=sha(expected),actual_sha256=sha(actual),source_sha256=sha(c.read_bytes()),header_sha256=sha(h.read_bytes()),source=str(c.relative_to(R)),header=str(h.relative_to(R)),scratch_result=str(record.relative_to(R)),archived_result=str((dest/'result.json').relative_to(P))))
# Include the unsuccessful gravity probe in attempt history, never the proof index.
for record in sorted((S/'fn_80071E88/experiments').glob('*/result.json')):
 data=json.loads(record.read_text());history.append({k:data[k] for k in ('function','status','created_at','expected_size','actual_size','mismatched_bytes','error') if k in data}|{'record':str(record.relative_to(R))})
summary=dict(compiler='prodg',version='3.9.3',flags=['-c','-O3'],compiler_sha256=sha((R/'build/tools/compilers/ProDG/3.9.3/ngccc.exe').read_bytes()),original_dol_sha1=hashlib.sha1((R/'out/P-GVJE/sys/main.dol').read_bytes()).hexdigest(),functions=len(receipts),exact_bytes=sum(r['bytes'] for r in receipts),probes=receipts)
(P/'compiler-probes.json').write_text(json.dumps(summary,indent=2)+'\n')
(P/'artifacts/probe-attempt-history.json').write_text(json.dumps(history,indent=2)+'\n')
print(json.dumps(dict(functions=len(receipts),exact_bytes=summary['exact_bytes'],attempts=len(history))))
