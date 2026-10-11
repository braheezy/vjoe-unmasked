"""Read-only validation of research, ownership coverage and exact probe evidence."""
from pathlib import Path
import hashlib,json,re,struct
P=Path(__file__).resolve().parent
R=P.parents[2]
START,END=0x80152B30,0x80161128
UNIT='unknown/game_or_lib_0_1_2'
H=lambda b:hashlib.sha256(b).hexdigest()
q=json.loads((P/'proposal.json').read_text())
schema=json.loads((R/'harness/schemas/region-result.json').read_text())
def check(obj,s):
 t=s.get('type')
 if t=='object':
  assert isinstance(obj,dict)
  assert all(k in obj for k in s.get('required',[]))
  if s.get('additionalProperties') is False:assert set(obj)<=set(s['properties'])
  for k,v in obj.items():check(v,s['properties'][k])
 elif t=='array':
  assert isinstance(obj,list)
  for v in obj:check(v,s['items'])
 elif t=='string':assert isinstance(obj,str)
 elif t=='boolean':assert isinstance(obj,bool)
 if 'enum' in s:assert obj in s['enum']
check(q,schema)
assert q['unit']==UNIT and q['summary']
fns=json.loads((P/'artifacts/inventory.json').read_text());assert len(fns)==125
symbols=(R/'config/GVJE08/symbols.txt').read_text()
master=[]
for l in symbols.splitlines():
 m=re.match(r'(\S+) = \.text:0x([0-9A-Fa-f]+);.*type:function.*size:0x([0-9A-Fa-f]+)',l)
 if m and START<=int(m[2],16)<END:master.append((m[1],int(m[2],16),int(m[3],16)))
assert sorted(master,key=lambda f:f[1])==[(f['name'],f['address'],f['size']) for f in fns]
dol=(R/'out/P-GVJE/sys/main.dol').read_bytes()
assert hashlib.sha1(dol).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
h=struct.unpack('>64I',dol[:256])
def mem(a,n):
 for i in range(18):
  b,z,o=h[i+18],h[i+36],h[i]
  if b<=a and a+n<=b+z:return dol[o+a-b:o+a-b+n]
 raise ValueError(hex(a))
cursor=START
for f in fns:
 assert f['address']==cursor
 b=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
 assert len(b)==f['size'] and b==mem(f['address'],f['size']) and H(b)==f['linked_sha256']
 cursor=f['end']
assert cursor==END
splits=(R/'config/GVJE08/splits.txt').read_text();existing=set(re.findall(r'^([^\s#][^:]*):$',splits,re.M));starts={f['address'] for f in fns}|{END};cursor=START;counts=[];names=[]
for s in q['segments']:
 lo,hi=int(s['start'],16),int(s['end'],16)
 assert lo==cursor and lo in starts and hi in starts and lo<hi<=END
 assert re.fullmatch(r'[A-Za-z0-9_/-]+',s['unit']) and s['unit'] not in names
 assert s['unit'] not in existing or s['unit']==UNIT
 if s['unit']!=UNIT:
  assert not (R/'src'/(s['unit']+'.c')).exists() and not (R/'src'/(s['unit']+'.cpp')).exists()
  assert not (R/'asm/nonmatchings'/s['unit']).exists()
 fs=[f for f in fns if lo<=f['address']<hi]
 assert fs and sum(f['size'] for f in fs)==hi-lo and all(f['end']<=hi for f in fs)
 if s['factory_ready']:
  assert s['category']=='game_c' and s['confidence'] in ('medium','high') and not s['unit'].startswith('unknown/')
  assert s['probe_function'] in {f['name'] for f in fs}
  assert next(f['size'] for f in fs if f['name']==s['probe_function'])>=32
 assert s['evidence'] and s['reason']
 names.append(s['unit']);cursor=hi;counts.append(dict(unit=s['unit'],functions=len(fs),bytes=hi-lo,factory_ready=s['factory_ready']))
assert cursor==END
fragment=(P/'proposal.splits.txt').read_text()
assert not re.search(r'\.(?:rodata|data|bss|sdata|sbss)',fragment)
entries=re.findall(r'^([^\s#][^:]*):\n\s*\.text\s+start:(0x[0-9A-Fa-f]+)\s+end:(0x[0-9A-Fa-f]+)',fragment,re.M)
assert entries==[(s['unit'],s['start'],s['end']) for s in q['segments']]
compiler=json.loads((R/'config/GVJE08/compiler.json').read_text())
assert compiler['compiler']=='prodg' and compiler['version']=='3.9.3' and compiler['flags']==['-c','-O3']
checks=[]
for probe in json.loads((P/'artifacts/compiler-probes.json').read_text()):
 fn=probe['function'];e=R/Path(probe['experiment_path']).parent;d=P/'probes'/fn
 receipt=json.loads((e/'result.json').read_text());assert receipt==json.loads((d/'result.json').read_text())
 assert receipt['unit']==UNIT and receipt['function']==fn and receipt['status']=='match' and receipt['mismatched_bytes']==0
 assert receipt['compiler']=='prodg' and receipt['compiler_version']=='3.9.3' and receipt['flags']==['-c','-O3']
 f=next(f for f in fns if f['name']==fn);assert f['size']==receipt['expected_size']==receipt['actual_size']>=32
 b=(d/'expected.bin').read_bytes();assert b==(d/'actual.bin').read_bytes()==mem(f['address'],f['size'])
 assert H(b)==receipt['target_sha256']==receipt['actual_sha256']
 for suffix in ['.c','.h']:
  src=(R/'scratch'/UNIT/(fn+suffix)).read_bytes();assert src==(d/(fn+suffix)).read_bytes() and H(src)==receipt['files'][fn+suffix]
 for file,sha in receipt['files'].items():assert H((e/file).read_bytes())==sha
 for file,sha in receipt['inputs'].items():assert H((R/file).read_bytes())==sha,file
 checks.append(dict(function=fn,bytes=f['size'],exact=True,experiment=probe['experiment_path']))
assert {s['probe_function'] for s in q['segments'] if s['factory_ready']}<={c['function'] for c in checks}
for f in json.loads((P/'artifacts/related-byte-validation.json').read_text()):assert H(mem(int(f['address'],16),f['bytes']))==f['sha256']
roles=json.loads((P/'artifacts/responsibility-map.json').read_text());assert len(roles)==125 and {f['function'] for f in roles}=={f['name'] for f in fns}
for f in roles:
 s=next(s for s in q['segments'] if int(s['start'],16)<=int(f['start'],16)<int(s['end'],16));assert f['unit']==s['unit'] and f['category']==s['category'] and f['factory_ready']==s['factory_ready']
reach=json.loads((P/'artifacts/event-reachability.json').read_text());assert reach['reachable_from_registry_or_proved_05e_tail']==125 and not reach['unexplained_functions']
changes=[]
for f,sha in json.loads((P/'artifacts/canonical-snapshot.json').read_text()).items():
 if H((R/f).read_bytes())!=sha:changes.append(f)
assert not changes,changes
result=dict(status='pass',schema_validation='local schema-equivalent required/type/enum/additional-property checks',start=f'0x{START:08X}',end=f'0x{END:08X}',functions=len(fns),bytes=END-START,segments=counts,primary_probes_valid=True,all_probe_sources_headers_and_oracle_hashes_valid=True,probes=checks,all_scoped_instructions_equal_original_dol=True,all_related_byte_checks_valid=True,event_relationships_account_for_all_functions=True,text_only=True,unique_new_names=True,inherited_tracked_files_preserved=True,full_build='Not run; independent harness application owns full native DOL checks')
(P/'artifacts/plan-validation.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result,indent=2))
