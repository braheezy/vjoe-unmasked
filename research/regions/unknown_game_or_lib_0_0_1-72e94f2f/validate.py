"""Local read-only canonical checks; only write this session's compact receipt."""
from pathlib import Path
import hashlib,json,re,struct,sys
P=Path(__file__).resolve().parent;R=P.parents[2];A=P/'artifacts'
START,END=0x80129E1C,0x8013C228
UNIT='unknown/game_or_lib_0_0_1'
H=lambda b:hashlib.sha256(b).hexdigest()
def check_schema(value,schema):
 kind=schema.get('type')
 if kind=='object':
  assert isinstance(value,dict)
  assert set(schema.get('required',[]))<=set(value)
  if schema.get('additionalProperties') is False:assert set(value)<=set(schema['properties'])
  for k,v in value.items():check_schema(v,schema['properties'][k])
 elif kind=='array':
  assert isinstance(value,list)
  for v in value:check_schema(v,schema['items'])
 elif kind=='string':assert isinstance(value,str)
 elif kind=='boolean':assert type(value) is bool
 if 'enum' in schema:assert value in schema['enum']
def main():
 q=json.loads((P/'proposal.json').read_text());check_schema(q,json.loads((R/'harness/schemas/region-result.json').read_text()))
 assert q['unit']==UNIT
 fs=json.loads((A/'inventory.json').read_text());assert len(fs)==172
 master=[]
 for line in (R/'config/GVJE08/symbols.txt').read_text().splitlines():
  m=re.match(r'(\S+) = \.text:0x([\dA-Fa-f]+);.*type:function.*size:0x([\dA-Fa-f]+)',line)
  if m and START<=int(m[2],16)<END:master.append((m[1],int(m[2],16),int(m[3],16)))
 assert sorted(master,key=lambda f:f[1])==[(f['name'],f['address'],f['size']) for f in fs]
 dol=(R/'out/P-GVJE/sys/main.dol').read_bytes();assert hashlib.sha1(dol).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
 h=struct.unpack('>64I',dol[:256])
 def mem(a,n):
  for i in range(18):
   b,z,o=h[i+18],h[i+36],h[i]
   if b<=a and a+n<=b+z:return dol[o+a-b:o+a-b+n]
  raise ValueError(hex(a))
 cursor=START
 for f in fs:
  assert f['address']==cursor
  raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
  assert raw==mem(f['address'],f['size']) and len(raw)==f['size'] and H(raw)==f['linked_sha256']
  cursor=f['end']
 assert cursor==END
 splits=(R/'config/GVJE08/splits.txt').read_text()
 assert re.search(r'^'+UNIT+r':\n\s*\.text\s+start:0x80129E1C end:0x8013C228',splits,re.M)
 existing=set(re.findall(r'^([^\s#][^:]*):$',splits,re.M));names=[];counts=[];cursor=START
 for s in q['segments']:
  lo,hi=int(s['start'],16),int(s['end'],16)
  assert lo==cursor and lo in {f['address'] for f in fs} and hi in {f['address'] for f in fs}|{END} and lo<hi<=END
  assert s['unit'] not in names and (s['unit'] not in existing or s['unit']==UNIT)
  assert re.fullmatch(r'[A-Za-z0-9_/-]+',s['unit'])
  if s['unit']!=UNIT:
   assert not (R/'src'/(s['unit']+'.c')).exists() and not (R/'src'/(s['unit']+'.cpp')).exists()
   assert not (R/'asm/nonmatchings'/s['unit']).exists()
  members=[f for f in fs if lo<=f['address']<hi]
  assert members and sum(f['size'] for f in members)==hi-lo and all(f['end']<=hi for f in members)
  if s['factory_ready']:
   assert s['category']=='game_c' and s['confidence'] in ('medium','high') and not s['unit'].startswith('unknown/')
   assert any(f['name']==s['probe_function'] and f['size']>=32 for f in members)
  assert s['evidence'] and s['reason']
  names.append(s['unit']);cursor=hi;counts.append(dict(unit=s['unit'],start=s['start'],end=s['end'],functions=len(members),bytes=hi-lo,factory_ready=s['factory_ready']))
 assert cursor==END
 fragment=(P/'proposal.splits.txt').read_text();assert not re.search(r'\.(?:rodata|data|bss|sdata|sbss)',fragment)
 entries=re.findall(r'^([^\s#][^:]*):\n\s*\.text\s+start:(0x[\dA-Fa-f]+)\s+end:(0x[\dA-Fa-f]+)',fragment,re.M)
 assert entries==[(s['unit'],s['start'],s['end']) for s in q['segments']]
 compiler=json.loads((R/'config/GVJE08/compiler.json').read_text());assert compiler['compiler']=='prodg' and compiler['version']=='3.9.3' and compiler['flags']==['-c','-O3']
 probes=json.loads((P/'probe-summary.json').read_text())['probes'];checks=[]
 for probe in probes:
  fn=probe['function'];directory=(R/probe['experiment_path']).parent;saved=P/'probes'/fn
  rec=json.loads((directory/'result.json').read_text());assert rec==json.loads((saved/'result.json').read_text())
  assert rec['unit']==UNIT and rec['function']==fn and rec['status']=='match' and rec['mismatched_bytes']==0
  assert rec['compiler']=='prodg' and rec['compiler_version']=='3.9.3' and rec['flags']==['-c','-O3']
  f=next(f for f in fs if f['name']==fn);assert f['size']==rec['expected_size']==rec['actual_size']==probe['bytes']>=32
  b=(directory/'expected.bin').read_bytes();assert b==(directory/'actual.bin').read_bytes()==mem(f['address'],f['size'])
  assert H(b)==rec['target_sha256']==rec['actual_sha256']
  for filename,sha in rec['files'].items():
   assert H((directory/filename).read_bytes())==sha and H((saved/filename).read_bytes())==sha and H((R/'scratch'/UNIT/filename).read_bytes())==sha
  for filename,sha in rec['inputs'].items():assert H((R/filename).read_bytes())==sha,filename
  assert not re.search(r'\b(?:asm|__asm|__attribute__|register)\b',(saved/(fn+'.c')).read_text())
  checks.append(dict(function=fn,bytes=f['size'],exact=True,experiment=probe['experiment_path']))
 assert len(checks)==5 and sum(c['bytes'] for c in checks)==848
 assert {s['probe_function'] for s in q['segments'] if s['factory_ready']}<={c['function'] for c in checks}
 related=json.loads((A/'related-byte-validation.json').read_text())
 for f in related:assert H(mem(int(f['address'],16),f['bytes']))==f['sha256']
 # Also verify explicitly saved neighbor/math/engine bodies added after relations.py.
 extra=[]
 for path in (A/'functions').glob('*.s'):
  s=path.read_text();matches=list(re.finditer(r'/\* ([\dA-Fa-f]{8}) \S+  ([\dA-Fa-f ]+) \*/',s))
  if not matches:continue
  raw=b''.join(bytes.fromhex(m[2]) for m in matches);address=int(matches[0][1],16)
  assert raw==mem(address,len(raw)),path
  extra.append(path.stem)
 roles=json.loads((A/'responsibility-map.json').read_text());assert len(roles)==172 and {f['function'] for f in roles}=={f['name'] for f in fs}
 reach=json.loads((A/'event-reachability.json').read_text());assert reach['reachable_from_registry']==157 and len(reach['unexplained_functions'])==15
 assert all(next(f for f in fs if f['name']==n)['address']<0x8012A98C for n in reach['unexplained_functions'])
 for f in roles:
  s=next(s for s in q['segments'] if int(s['start'],16)<=int(f['start'],16)<int(s['end'],16))
  assert f['unit']==s['unit'] and f['factory_ready']==s['factory_ready'] and f['observations']
  if int(f['start'],16)>=0x8012A98C:assert len(f['event_selectors'])==1
 assert [int(r['selector'],16) for r in reach['roots']]==list(range(1,0x27))
 assert len(json.loads((A/'dispatch-evidence.json').read_text()))==27
 assert len(json.loads((A/'string-inventory.json').read_text()))==2
 before=json.loads((A/'canonical-snapshot.json').read_text());changes=[f for f,sha in before['tracked_hashes'].items() if H((R/f).read_bytes())!=sha];assert not changes,changes
 # Official pure plan validator; no scope()/Queue, application, promotion or builds.
 sys.path.insert(0,str(R));from harness.regions import validate_plan
 validated=validate_plan(R,q,dict(unit=UNIT,section='.text',start=START,end=END));assert len(validated)==2
 result=dict(status='pass',schema='harness/schemas/region-result.json',official_validate_plan='pass',functions=172,bytes=74764,exact_original_dol_coverage=True,dol_sha1=hashlib.sha1(dol).hexdigest(),segments=counts,unique_new_units=True,text_only=True,compiler_pin_unchanged=True,exact_probes=checks,total_exact_probe_bytes=848,probe_sources_headers_notes_and_oracle_inputs_preserved=True,related_bodies_validated=len(related),saved_assembly_files_validated=len(extra),event_bank_functions_associated_once=148,global_dispatch_sites_explained=27,tracked_files_unchanged_since_snapshot=len(before['tracked_hashes']),full_native_build='Not run; independent harness review/application owns full DOL checks',applied=False)
 (P/'verification.json').write_text(json.dumps(result,indent=2)+'\n');(A/'plan-validation.json').write_text(json.dumps(result,indent=2)+'\n')
 print(json.dumps(result,indent=2))
if __name__=='__main__':main()
