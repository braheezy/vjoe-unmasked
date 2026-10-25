"""Read-only validation of text proposal, current probes and original-DOL evidence."""
from pathlib import Path
import json,re,hashlib,struct
P=Path(__file__).resolve().parent;R=P.parents[2];A=P/'artifacts'
UNIT='unknown/game_or_lib_1_2_0';START=0x80180030;END=0x8018F740
sha=lambda b:hashlib.sha256(b).hexdigest()
plan=json.loads((P/'proposal.json').read_text());schema=json.loads((R/'harness/schemas/region-result.json').read_text())
try:
 import jsonschema
 jsonschema.validate(plan,schema);schema_method='jsonschema'
except ImportError:
 def check(o,s):
  typ=s.get('type')
  if typ=='object':
   assert isinstance(o,dict) and all(k in o for k in s.get('required',[]))
   if s.get('additionalProperties') is False:assert set(o)<=set(s['properties'])
   for k,v in o.items():check(v,s['properties'][k])
  elif typ=='array':
   assert isinstance(o,list)
   for v in o:check(v,s['items'])
  elif typ=='string':assert isinstance(o,str)
  elif typ=='boolean':assert isinstance(o,bool)
  if 'enum' in s:assert o in s['enum']
 check(plan,schema);schema_method='equivalent required/type/enum validator'
assert plan['unit']==UNIT and plan['summary'].strip()
inv=json.loads((A/'inventory.json').read_text());names={f['name']:f for f in inv};assert len(inv)==136
canonical=[]
for line in (R/'config/GVJE08/symbols.txt').read_text().splitlines():
 m=re.match(r'^(\S+) = \.text:0x([0-9A-Fa-f]+);.*\btype:function\b.*\bsize:0x([0-9A-Fa-f]+)',line)
 if m and START<=int(m[2],16)<END:canonical.append((m[1],int(m[2],16),int(m[3],16)))
assert sorted(canonical,key=lambda f:f[1])==[(f['name'],f['address'],f['size']) for f in inv]
cursor=START
for f in inv:assert f['address']==cursor;cursor=f['end']
assert cursor==END and sum(f['size'] for f in inv)==63248
starts={f['address'] for f in inv}|{END};splits=(R/'config/GVJE08/splits.txt').read_text()
existing=set(re.findall(r'^([^\s#][^:]*):\s*$',splits,re.M))
block=re.search(r'^'+re.escape(UNIT)+r':\s*\n\s*\.text\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)',splits,re.M)
assert block and tuple(int(x,16) for x in block.groups())==(START,END)
counts=[];new=set();cursor=START
for s in plan['segments']:
 lo,hi=int(s['start'],16),int(s['end'],16)
 assert lo==cursor and lo in starts and hi in starts and lo<hi<=END
 assert s['unit'] not in new|existing
 assert re.fullmatch(r'[A-Za-z0-9_./-]+',s['unit']) and '..' not in s['unit']
 assert not (R/'src'/(s['unit']+'.c')).exists() and not (R/'src'/(s['unit']+'.cpp')).exists()
 assert not (R/'asm/nonmatchings'/s['unit']).exists()
 fs=[f for f in inv if lo<=f['address']<hi]
 assert sum(f['size'] for f in fs)==hi-lo and all(f['end']<=hi for f in fs)
 assert s['factory_ready'] and s['category']=='game_c' and s['confidence'] in ('medium','high')
 assert s['probe_function'] in {f['name'] for f in fs} and names[s['probe_function']]['size']>=32
 assert s['evidence'] and s['reason']
 new.add(s['unit']);cursor=hi;counts.append(dict(unit=s['unit'],start=s['start'],end=s['end'],functions=len(fs),bytes=hi-lo))
assert cursor==END and len(counts)==2
fragment=(P/'proposal.splits.txt').read_text()
assert not re.search(r'\.(?:rodata|data|bss|sdata|sbss)',fragment)
entries=re.findall(r'^([^\s#][^:]*):\n\s*\.text\s+start:(0x[0-9A-Fa-f]+)\s+end:(0x[0-9A-Fa-f]+)',fragment,re.M)
assert entries==[(s['unit'],s['start'],s['end']) for s in plan['segments']]
config=json.loads((R/'config/GVJE08/compiler.json').read_text())
assert (config['compiler'],config['version'],config['flags'])==('prodg','3.9.3',['-c','-O3'])
dol=(R/'out/P-GVJE/sys/main.dol').read_bytes();assert hashlib.sha1(dol).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
h=struct.unpack('>64I',dol[:256])
def mem(a,n):
 for i in range(18):
  base,size,off=h[i+18],h[i+36],h[i]
  if base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
 raise ValueError(hex(a))
for f in inv:
 raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
 assert len(raw)==f['size'] and raw==mem(f['address'],f['size']) and sha(raw)==f['linked_sha256']
probes=[]
for proof in json.loads((P/'compiler-probes.json').read_text()):
 n=proof['function'];ex=R/proof['experiment'];saved=P/'probes'/n
 r=json.loads((ex/'result.json').read_text());assert r==json.loads((saved/'result.json').read_text())
 assert r['status']=='match' and r['mismatched_bytes']==0
 assert (r['compiler'],r['compiler_version'],r['flags'])==('prodg','3.9.3',['-c','-O3'])
 assert r['expected_size']==r['actual_size']==names[n]['size']>=32
 expected=(ex/'expected.bin').read_bytes();actual=(ex/'actual.bin').read_bytes()
 assert expected==actual==mem(names[n]['address'],names[n]['size'])
 assert sha(expected)==r['target_sha256']==r['actual_sha256']
 bins=A/'compiler'/n
 assert expected==(bins/'expected.bin').read_bytes() and actual==(bins/'actual.bin').read_bytes()
 for filename,digest in r['files'].items():
  assert sha((ex/filename).read_bytes())==digest
  assert sha((R/'scratch'/UNIT/filename).read_bytes())==digest
  assert sha((saved/filename).read_bytes())==digest
 for path,digest in r['inputs'].items():assert sha((R/path).read_bytes())==digest,path
 probes.append(dict(function=n,bytes=r['expected_size'],exact=True,experiment=proof['experiment']))
assert len(probes)==4 and sum(p['bytes'] for p in probes)==940
assert {s['probe_function'] for s in plan['segments']}<={p['function'] for p in probes}
related=json.loads((A/'related-byte-validation.json').read_text())
for f in related:assert sha(mem(int(f['address'],16),f['size']))==f['sha256']
relations=json.loads((A/'group-reachability.json').read_text())
assert not relations['first']['unexplained'] and not relations['second']['unexplained']
assert len(relations['first']['reachable'])==53 and len(relations['second']['reachable'])==83
mapping=json.loads((A/'responsibility-map.json').read_text());assert len(mapping)==len(inv)
assert {m['function'] for m in mapping}==set(names)
for row in mapping:
 s=next(s for s in plan['segments'] if int(s['start'],16)<=int(row['start'],16)<int(s['end'],16))
 assert row['unit']==s['unit'] and row['observations'] and row['suggested_name']
for tool in json.loads((P/'tool-provenance.json').read_text())['tools']:assert sha((R/tool['path']).read_bytes())==tool['sha256']
changed=[]
for path,digest in json.loads((A/'tracked-input-baseline.json').read_text()).items():
 p=R/path
 if not p.is_file() or sha(p.read_bytes())!=digest:changed.append(path)
assert not changed,changed
result=dict(status='pass',schema_validation=schema_method,unit=UNIT,start=f'0x{START:08X}',end=f'0x{END:08X}',functions=len(inv),bytes=END-START,segments=counts,exact_function_boundary_coverage=True,unique_new_unit_names=True,text_only=True,data_ownership_retained=True,original_dol_sha1=hashlib.sha1(dol).hexdigest(),all_scoped_bytes_equal_dol=True,related_bodies_checked=len(related),probes=probes,exact_probe_bytes=940,current_probe_sources_headers_notes_and_oracle_hashes_valid=True,all_functions_have_explicit_dispositions=True,unexplained_functions=0,tracked_working_files_changed_after_baseline=changed,inherited_tracked_diff='artifacts/inherited-tracked-diff.txt',canonical_application='not performed',full_native_dol_build='not run; reserved for harness application after independent review')
(P/'coverage.json').write_text(json.dumps(result,indent=2)+'\n');(A/'plan-validation.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result,indent=2))
