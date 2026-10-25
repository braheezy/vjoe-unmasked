"""Read-only coverage/probe validation. No scope(), application, queue or build calls."""
from pathlib import Path
import sys,re,json,hashlib,struct
S=Path(__file__).resolve().parent; ROOT=S.parents[2]
sys.path.insert(0,str(ROOT))
from harness.regions import validate_plan,functions_in_scope
sha=lambda b:hashlib.sha256(b).hexdigest()
bounds=dict(unit='unknown/pre_main_04_1',section='.text',start=0x8008CB18,end=0x8009A538)
plan=json.loads((S/'proposal.json').read_text())
assert set(plan)=={'unit','summary','segments'}
for s in plan['segments']:
 assert set(s)=={'unit','start','end','category','confidence','factory_ready','probe_function','evidence','reason'}
 assert all(isinstance(s[k],str) for k in ['unit','start','end','category','confidence','probe_function','reason'])
 assert isinstance(s['factory_ready'],bool) and all(isinstance(x,str) for x in s['evidence'])
validated=validate_plan(ROOT,plan,bounds)
functions=functions_in_scope(ROOT,bounds);inventory=json.loads((S/'artifacts/inventory.json').read_text())
assert [(f['name'],f['address'],f['size']) for f in functions]==[(f['name'],f['address'],f['size']) for f in inventory]
assert len(functions)==209 and sum(f['size'] for f in functions)==55840
cursor=bounds['start']
for f in functions:assert f['address']==cursor;cursor+=f['size']
assert cursor==bounds['end']
fragment=(S/'proposal.splits.txt').read_text()
entries=re.findall(r'^(\S+):\s*\n\s+\.text\s+start:(0x[0-9A-F]+)\s+end:(0x[0-9A-F]+)\s*$',fragment,re.M)
assert entries==[(s['unit'],s['start'],s['end']) for s in plan['segments']]
assert not re.search(r'\.(?:rodata|data|bss|sdata|sdata2|sbss|sbss2)\b',fragment)
for path in S.rglob('*.json'):
 json.loads(path.read_text(),parse_constant=lambda c:(_ for _ in ()).throw(ValueError((path,c))))
dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes();h=struct.unpack('>64I',dol[:256]);sections=[(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
assert hashlib.sha1(dol).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
def mem(a,n):
 for base,size,off in sections:
  if base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
 raise ValueError(hex(a))
for f in inventory:
 raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
 assert raw==mem(f['address'],f['size']) and sha(raw)==f['linked_sha256']
byname={f['name']:f for f in functions};probes=json.loads((S/'compiler-probes.json').read_text());exact=[]
for p in probes:
 dest=S/p['archive'];record=json.loads((dest/'result.json').read_text());exp=(ROOT/p['receipt']).parent;f=byname[p['function']]
 assert record['compiler']=='prodg' and record['compiler_version']=='3.9.3' and record['flags']==['-c','-O3']
 assert record==json.loads((ROOT/p['receipt']).read_text())
 for suffix in ['.c','.h']:
  name=p['function']+suffix
  current=(ROOT/'scratch/unknown/pre_main_04_1'/name).read_bytes()
  assert current==(dest/name).read_bytes()==(exp/name).read_bytes()
  assert sha(current)==record['files'][name]
  assert not re.search(r'\b(?:asm|__asm|INCLUDE_ASM)\b',current.decode())
 expected=(exp/'expected.bin').read_bytes();actual=(exp/'actual.bin').read_bytes()
 assert expected==mem(f['address'],f['size']) and sha(expected)==p['target_sha256']==record['target_sha256']
 assert sha(actual)==p['actual_sha256']==record['actual_sha256']
 assert len(expected)==p['expected_bytes'] and len(actual)==p['actual_bytes']
 if p['status']=='exact':
  assert record['status']=='match' and actual==expected and len(actual)>=32 and record['mismatched_bytes']==0
  for rel,digest in record['inputs'].items():assert sha((ROOT/rel).read_bytes())==digest,rel
  exact.append(p)
 else:assert record['status']=='diff' and actual!=expected
assert len(exact)==9 and sum(p['expected_bytes'] for p in exact)==1632
primary=[]
for s in validated:
 if not s['factory_ready']:continue
 p=next(p for p in exact if p['function']==s['probe_function'])
 assert s['start']<=byname[p['function']]['address']<s['end']
 primary.append(dict(unit=s['unit'],function=p['function'],bytes=p['expected_bytes'],receipt=p['receipt'],archive=p['archive'],zero_differences=True))
assert len(primary)==5 and sum(p['bytes'] for p in primary)==932
rows=json.loads((S/'artifacts/annotated-function-map.json').read_text());assert len(rows)==209
assert [(r['function'],int(r['start'],16),int(r['end'],16),r['size']) for r in rows]==[(f['name'],f['address'],f['address']+f['size'],f['size']) for f in functions]
for r in rows:
 s=next(s for s in validated if s['start']<=int(r['start'],16)<s['end'])
 assert r['unit']==s['unit'] and r['role']
families=json.loads((S/'artifacts/families.json').read_text());assert len(families)==22 and sum(r['functions'] for r in families)==209
assert sum(r['bytes'] for r in families)==55840
windows=json.loads((S/'artifacts/indirect-sites.json').read_text());assert len(windows)==30
for w in windows:assert any('@' in i['instruction'] for i in w['preceding_instructions']),w
assert not json.loads((S/'artifacts/scoped-string-xrefs.json').read_text())
# Create the destination before verifying local report links to it.
(S/'coverage.json').write_text('{"status":"checking"}\n')
missing=[]
for md in [S/'report.md',S/'function-map.md',S/'families.md']:
 for link in re.findall(r'\]\(([^)]+)\)',md.read_text()):
  if not link.startswith(('http:','https:','#')) and not (md.parent/link).exists():missing.append((md.name,link))
assert not missing,missing
coverage=dict(status='pass',method='harness.regions.validate_plan plus authoritative symbol, original DOL, archived source/header and exact experiment receipt checks',scope=dict(unit=bounds['unit'],section='.text',start=f"0x{bounds['start']:08X}",end=f"0x{bounds['end']:08X}"),functions=209,bytes=55840,exact_ascending_coverage=True,all_original_bodies_equal_dol=True,symbol_extents_agree=True,unique_new_names=True,text_only_fragment_agrees=True,complete_function_map=True,families=22,static_indirect_sites=30,exact_probes=len(exact),exact_probe_bytes=1632,primary_probe_bytes=932,primary_probes=primary,current_scratch_equals_archives=True,current_oracle_compiler_object_hashes_agree=True,all_json_strict=True,all_local_report_links_resolve=True,unmatched_probes=[dict(function=p['function'],expected=p['expected_bytes'],actual=p['actual_bytes'],archive=p['archive']) for p in probes if p['status']!='exact'],proposal_applied=False,full_build_run=False,segments=[dict(unit=s['unit'],start=f"0x{s['start']:08X}",end=f"0x{s['end']:08X}",functions=len(s['functions']),bytes=s['end']-s['start'],factory_ready=s['factory_ready']) for s in validated])
(S/'coverage.json').write_text(json.dumps(coverage,indent=2)+'\n')
print(json.dumps(coverage,indent=2))
