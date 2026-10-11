"""Validate this text-only plan and receipts against unchanged original inputs."""
from pathlib import Path
import hashlib, json, re, struct, subprocess

P=Path(__file__).resolve().parent
R=P.parents[2]
UNIT='unknown/game_or_lib_1_2_1'
START,END=0x8018F740,0x80193110
hashbytes=lambda b:hashlib.sha256(b).hexdigest()
q=json.loads((P/'proposal.json').read_text())
schema=json.loads((R/'harness/schemas/region-result.json').read_text())
try:
 import jsonschema
 jsonschema.validate(q,schema)
 schema_validation='jsonschema'
except ImportError:
 def check(obj,s):
  if s.get('type')=='object':
   assert isinstance(obj,dict)
   assert all(k in obj for k in s.get('required',[]))
   if s.get('additionalProperties') is False:assert set(obj)<=set(s['properties'])
   for k,v in obj.items():check(v,s['properties'][k])
  elif s.get('type')=='array':
   assert isinstance(obj,list)
   for v in obj:check(v,s['items'])
  elif s.get('type')=='string':assert isinstance(obj,str)
  elif s.get('type')=='boolean':assert isinstance(obj,bool)
  if 'enum' in s:assert obj in s['enum']
 check(q,schema);schema_validation='local equivalent type/required/enum check'
assert q['unit']==UNIT
inv=json.loads((P/'artifacts/inventory.json').read_text())
name_map={f['name']:f for f in inv}
assert len(inv)==34
cursor=START
for f in inv:
 assert f['address']==cursor
 cursor=f['end']
assert cursor==END
starts={f['address'] for f in inv}
splits=(R/'config/GVJE08/splits.txt').read_text()
existing=set(re.findall(r'^([^\s#][^:]*):$',splits,re.M))
new=[];counts=[];cursor=START
for s in q['segments']:
 lo,hi=int(s['start'],16),int(s['end'],16)
 assert lo==cursor and lo in starts and lo<hi<=END
 assert hi in starts or hi==END
 assert s['unit'] not in existing and s['unit'] not in new
 assert not (R/'src'/f"{s['unit']}.c").exists()
 assert not (R/'src'/f"{s['unit']}.cpp").exists()
 new.append(s['unit']);cursor=hi
 fs=[f for f in inv if lo<=f['address']<hi]
 assert sum(f['size'] for f in fs)==hi-lo
 counts.append({'unit':s['unit'],'functions':len(fs),'bytes':hi-lo})
 assert s['factory_ready'] and s['category']=='game_c'
 assert s['probe_function'] in {f['name'] for f in fs}
 assert name_map[s['probe_function']]['size']>=32
 assert s['evidence'] and s['reason']
assert cursor==END
fragment=(P/'proposal.splits.txt').read_text()
assert not re.search(r'\.(?:rodata|data|bss|sdata|sbss)',fragment)
entries=re.findall(r'^([^\s#][^:]*):\n\s*\.text\s+start:(0x[\dA-Fa-f]+)\s+end:(0x[\dA-Fa-f]+)',fragment,re.M)
assert entries==[(s['unit'],s['start'],s['end']) for s in q['segments']]
compiler=json.loads((R/'config/GVJE08/compiler.json').read_text())
assert compiler['compiler']=='prodg' and compiler['version']=='3.9.3' and compiler['flags']==['-c','-O3']
dol=(R/'out/P-GVJE/sys/main.dol').read_bytes()
assert hashlib.sha1(dol).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
h=struct.unpack('>64I',dol[:256])
def mem(addr,n):
 for i in range(18):
  base,size,off=h[i+18],h[i+36],h[i]
  if base<=addr and addr+n<=base+size:return dol[off+addr-base:off+addr-base+n]
 raise ValueError(hex(addr))
for f in inv:
 raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
 assert len(raw)==f['size'] and raw==mem(f['address'],f['size'])
 assert hashbytes(raw)==f['linked_sha256']
checks=[]
for probe in json.loads((P/'artifacts/compiler-probes.json').read_text()):
 fn=probe['function'];d=P/'probes'/fn;e=R/Path(probe['experiment_path']).parent
 receipt=json.loads((e/'result.json').read_text())
 assert receipt==json.loads((d/'result.json').read_text())
 assert receipt['status']=='match' and receipt['mismatched_bytes']==0
 assert receipt['compiler']=='prodg' and receipt['compiler_version']=='3.9.3' and receipt['flags']==['-c','-O3']
 f=name_map[fn]
 assert receipt['expected_size']==receipt['actual_size']==f['size']>=32
 expected=(d/'expected.bin').read_bytes();actual=(d/'actual.bin').read_bytes()
 assert expected==actual==mem(f['address'],f['size'])
 assert hashbytes(expected)==receipt['target_sha256']==receipt['actual_sha256']
 for suffix in ['.c','.h']:
  assert hashbytes((d/(fn+suffix)).read_bytes())==receipt['files'][fn+suffix]
  assert (R/'scratch'/UNIT/(fn+suffix)).read_bytes()==(d/(fn+suffix)).read_bytes()
 # Check the archived original notes too; current explanatory notes may be expanded after the check.
 for filename,hashvalue in receipt['files'].items():assert hashbytes((e/filename).read_bytes())==hashvalue
 for path,hashvalue in receipt['inputs'].items():assert hashbytes((R/path).read_bytes())==hashvalue
 checks.append({'function':fn,'bytes':f['size'],'exact':True,'experiment':probe['experiment_path']})
assert set(s['probe_function'] for s in q['segments'])<={c['function'] for c in checks}
for f in json.loads((P/'artifacts/related-byte-validation.json').read_text()):
 assert hashbytes(mem(int(f['address'],16),f['bytes']))==f['sha256']
assert len(json.loads((P/'artifacts/responsibility-map.json').read_text()))==34
changes=subprocess.check_output(['git','diff','--name-only','HEAD','--'],cwd=R,text=True).splitlines()
assert all(x.startswith('research/regions/unknown_game_or_lib_1_2_1-62dccd43/') or x.startswith('scratch/unknown/game_or_lib_1_2_1/') for x in changes),changes
result={'status':'pass','schema_validation':schema_validation,'coverage_start':f'0x{START:08X}','coverage_end':f'0x{END:08X}','functions':len(inv),'bytes':END-START,'segments':counts,'unique_new_names':True,'text_only':True,'all_scoped_assembly_equals_original_dol':True,'probes':checks,'current_sources_headers_and_oracle_hashes_valid':True,'outside_scope_tracked_changes':[],'full_build':'not run; reserved for independently reviewed harness application'}
(P/'artifacts/plan-validation.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result,indent=2))
