"""Archive exact ordinary-C probes and their complete comparison receipts."""
from pathlib import Path
import json,hashlib,shutil,subprocess
ROOT=Path(__file__).resolve().parents[3]; OUT=Path(__file__).resolve().parent
scratch=ROOT/'scratch/unknown/pre_main_06'
sha=lambda b:hashlib.sha256(b).hexdigest()
results=[]
for c in sorted(scratch.glob('*.c')):
 name=c.stem; records=[]
 for r in (scratch/name/'experiments').glob('*/result.json'):
  record=json.loads(r.read_text());records.append((record.get('created_at',''),r,record))
 records.sort(); candidates=[x for x in records if x[2]['status']=='match']
 item=dict(function=name,attempts=len(records),latest_status=records[-1][2]['status'] if records else None)
 if candidates:
  _,r,record=candidates[-1]; exp=r.parent
  for s in ['.c','.h']:
   current=scratch/(name+s); saved=exp/(name+s)
   assert current.read_bytes()==saved.read_bytes(), (name,s,'candidate changed since match')
  expected=(exp/'expected.bin').read_bytes();actual=(exp/'actual.bin').read_bytes()
  assert expected==actual and len(expected)>=32
  assert record['compiler']=='prodg' and record['compiler_version']=='3.9.3' and record['flags']==['-c','-O3']
  dest=OUT/'probes'/name;dest.mkdir(parents=True,exist_ok=True)
  for filename in [name+'.c',name+'.h','result.json']:
   shutil.copyfile(exp/filename,dest/filename)
  notes=scratch/(name+'.notes.md')
  if notes.exists():shutil.copyfile(notes,dest/notes.name)
  dis=subprocess.run(['powerpc-linux-gnu-objdump','-D','-b','binary','-m','powerpc:common','-EB',str(exp/'actual.bin')],capture_output=True,text=True,check=True).stdout
  dump=OUT/'artifacts'/'probe-disassembly';dump.mkdir(parents=True,exist_ok=True);(dump/(name+'.txt')).write_text(dis)
  item.update(status='exact',bytes=len(expected),sha256=sha(expected),receipt=str(r.relative_to(ROOT)),archive=str(dest.relative_to(OUT)),source_sha256=sha(c.read_bytes()),header_sha256=sha((scratch/(name+'.h')).read_bytes()))
 else:
  item.update(status='unmatched',receipt=str(records[-1][1].relative_to(ROOT)),comparison=records[-1][2])
 results.append(item)
(OUT/'compiler-probes.json').write_text(json.dumps(results,indent=2)+'\n')
exact=[x for x in results if x['status']=='exact']
print(json.dumps(dict(exact_functions=len(exact),distinct_bytes=sum(x['bytes'] for x in exact),unmatched=[x['function'] for x in results if x['status']!='exact'])))
