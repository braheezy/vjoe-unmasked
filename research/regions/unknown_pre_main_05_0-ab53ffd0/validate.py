"""Read-only plan/input/probe checks. Writes only session coverage receipt."""
from pathlib import Path
import sys,json,re,hashlib,struct
S=Path(__file__).resolve().parent
ROOT=S.parents[2]
sys.path.insert(0,str(ROOT))
from harness.regions import validate_plan,functions_in_scope
sha=lambda b:hashlib.sha256(b).hexdigest()
bounds=dict(unit='unknown/pre_main_05_0',section='.text',start=0x8009A538,end=0x800AB2D0)
plan=json.loads((S/'proposal.json').read_text())
assert set(plan)=={'unit','summary','segments'}
for s in plan['segments']:
 assert set(s)=={'unit','start','end','category','confidence','factory_ready','probe_function','evidence','reason'}
 assert all(isinstance(s[k],str) and s[k] for k in ('unit','start','end','category','confidence','reason'))
 assert isinstance(s['probe_function'],str) and isinstance(s['factory_ready'],bool)
 assert isinstance(s['evidence'],list) and all(isinstance(x,str) and x for x in s['evidence'])
validated=validate_plan(ROOT,plan,bounds) # Does not call scope(), Queue or application.
functions=functions_in_scope(ROOT,bounds)
inventory=json.loads((S/'artifacts/inventory.json').read_text())
assert [(f['name'],f['address'],f['size']) for f in functions]==[(f['name'],f['address'],f['size']) for f in inventory]
assert len(functions)==237 and sum(f['size'] for f in functions)==69016
cursor=bounds['start']
for f in functions:
 assert f['address']==cursor
 cursor+=f['size']
assert cursor==bounds['end']
fragment=(S/'proposal.splits.txt').read_text()
entries=re.findall(r'^(\S+):\s*\n\s+\.text\s+start:(0x[0-9A-F]+)\s+end:(0x[0-9A-F]+)\s*$',fragment,re.M)
assert entries==[(s['unit'],s['start'],s['end']) for s in plan['segments']]
assert not re.search(r'\.(?:rodata|data|bss|sdata|sdata2|sbss|sbss2)\b',fragment)
for s in plan['segments']:
 assert not (ROOT/'src'/(s['unit']+'.c')).exists()
 assert not (ROOT/'asm/nonmatchings'/s['unit']).exists()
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
byname={f['name']:f for f in functions};probes=json.loads((S/'compiler-probes.json').read_text())
exact=[]
for p in probes['probes']:
 dest=S/'probes'/p['function'];record=json.loads((dest/'result.json').read_text());original=json.loads((ROOT/p['receipt']).read_text());exp=(ROOT/p['receipt']).parent;f=byname[p['function']]
 assert record==dict(original,receipt=p['receipt'])
 assert original['compiler']=='prodg' and original['compiler_version']=='3.9.3' and original['flags']==['-c','-O3']
 for suffix in ('.c','.h'):
  n=p['function']+suffix;current=(ROOT/'scratch/unknown/pre_main_05_0'/n).read_bytes()
  assert current==(dest/n).read_bytes()==(exp/n).read_bytes()
  assert sha(current)==original['files'][n]
  assert not re.search(r'\b(?:asm|__asm|INCLUDE_ASM)\b',current.decode())
 expected=(exp/'expected.bin').read_bytes();actual=(exp/'actual.bin').read_bytes()
 assert expected==mem(f['address'],f['size'])
 assert sha(expected)==p['linked_sha256']==original['target_sha256']
 assert original['status']=='match' and actual==expected and len(actual)>=32 and original['mismatched_bytes']==0
 assert original['actual_sha256']==original['target_sha256']
 for rel,digest in original['inputs'].items():assert sha((ROOT/rel).read_bytes())==digest,rel
 exact.append(p)
assert len(exact)==13==probes['exact_probe_count']
assert sum(p['expected_size'] for p in exact)==2704==probes['exact_probe_bytes']
primary=[]
for s in validated:
 assert s['factory_ready'] and s['category']=='game_c'
 p=next(p for p in exact if p['function']==s['probe_function'])
 assert s['start']<=byname[p['function']]['address']<s['end']
 primary.append(dict(unit=s['unit'],function=p['function'],bytes=p['expected_size'],receipt=p['receipt'],zero_differences=True))
assert len(primary)==4 and sum(p['bytes'] for p in primary)==1180
rows=json.loads((S/'artifacts/annotated-function-map.json').read_text())
assert [(r['function'],int(r['start'],16),int(r['end'],16),r['size']) for r in rows]==[(f['name'],f['address'],f['address']+f['size'],f['size']) for f in functions]
for r in rows:
 s=next(s for s in validated if s['start']<=int(r['start'],16)<s['end'])
 assert r['unit']==s['unit'] and r['responsibility']
families=json.loads((S/'artifacts/families.json').read_text());assert len(families)==12 and sum(r['functions'] for r in families)==237
assert sum(r['bytes'] for r in families)==69016
indirect=json.loads((S/'artifacts/indirect-sites.json').read_text());assert len(indirect)==33
passed={('fn_800A22D0','0x800a2348'),('fn_800A22D0','0x800a235c'),('fn_800A457C','0x800a45cc')}
registry={('fn_8009F5E4','0x8009f618'),('fn_8009F984','0x8009fa2c'),('fn_8009F984','0x8009fa44'),('fn_8009FB28','0x8009fb80')}
assert passed|registry <= {(i['function'],i['pc']) for i in indirect}
for i in indirect:
 if (i['function'],i['pc']) not in passed|registry:assert any('@' in j['instruction'] for j in i['preceding_instructions']),i
assert not any(i['instruction']=='bctr' for f in inventory for i in f['instructions'])
assert not json.loads((S/'artifacts/scoped-string-xrefs.json').read_text())
ptrs=json.loads((S/'artifacts/function-pointer-xrefs.json').read_text());assert len(ptrs)==209 and sum(p['function'] is not None for p in ptrs)==207
protected=json.loads((S/'scope-guard.json').read_text())['files']
for rel,digest in protected.items():assert sha((ROOT/rel).read_bytes())==digest,('protected input changed',rel)
(S/'coverage.json').write_text('{"status":"checking"}\n')
missing=[]
for md in (S/'report.md',S/'function-map.md',S/'families.md'):
 for link in re.findall(r'\]\(([^)]+)\)',md.read_text()):
  if not link.startswith(('http:','https:','#')) and not (md.parent/link.split('#')[0]).exists():missing.append((md.name,link))
assert not missing,missing
coverage=dict(status='pass',method='read-only harness.regions.validate_plan plus complete symbol/DOL/input/receipt checks',scope=dict(unit=bounds['unit'],section='.text',start='0x8009A538',end='0x800AB2D0'),functions=237,bytes=69016,exact_ascending_coverage=True,all_original_bodies_equal_dol=True,symbol_extents_agree=True,unique_unused_unit_names=True,text_only_fragment_agrees=True,complete_function_map=True,families=12,static_indirect_sites=33,indirect_disposition=dict(fixed_state_arrays=26,global_registry=4,explicit_callback_argument=3,unexplained=0),function_start_data_words=207,unproven_interior_data_words=2,exact_probes=13,exact_probe_bytes=2704,primary_probe_bytes=1180,primary_probes=primary,current_scratch_equals_archives=True,current_oracle_compiler_object_hashes_agree=True,protected_input_hashes_unchanged=True,all_json_strict=True,all_local_report_links_resolve=True,proposal_applied=False,full_build_run=False,journal_entry_added=False,dol_sha1=hashlib.sha1(dol).hexdigest(),segments=[dict(unit=s['unit'],start=f"0x{s['start']:08X}",end=f"0x{s['end']:08X}",functions=len(s['functions']),bytes=s['end']-s['start'],factory_ready=s['factory_ready']) for s in validated])
(S/'coverage.json').write_text(json.dumps(coverage,indent=2)+'\n')
print(json.dumps(coverage,indent=2))
