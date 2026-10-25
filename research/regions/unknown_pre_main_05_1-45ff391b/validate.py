"""Read-only proposal/probe checks; no scope(), queues, application or build."""
from pathlib import Path
import sys,json,struct,re,hashlib
ROOT=Path(__file__).resolve().parents[3];S=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT))
from harness.regions import validate_plan,functions_in_scope
plan=json.loads((S/'proposal.json').read_text());bounds=dict(unit='unknown/pre_main_05_1',section='.text',start=0x800AB2D0,end=0x800B1524)
assert set(plan)=={'unit','summary','segments'}
for segment in plan['segments']:
 assert set(segment)=={'unit','start','end','category','confidence','factory_ready','probe_function','evidence','reason'}
 assert all(isinstance(segment[k],str) for k in ['unit','start','end','category','confidence','probe_function','reason'])
 assert all(isinstance(e,str) for e in segment['evidence'])
validated=validate_plan(ROOT,plan,bounds)
original=functions_in_scope(ROOT,bounds);inventory=json.loads((S/'artifacts/inventory.json').read_text());assert [(f['name'],f['address'],f['size']) for f in original]==[(f['name'],f['address'],f['size']) for f in inventory]
assert len(original)==51 and sum(f['size'] for f in original)==25172
cursor=bounds['start']
for f in original:assert f['address']==cursor;cursor+=f['size']
assert cursor==bounds['end']
# Fragment is a text-only declaration with exactly the same ordered ownership.
fragment=(S/'proposal.splits.txt').read_text();matches=re.findall(r'^(\S+):\s*\n\s+\.text\s+start:(0x[0-9A-F]+)\s+end:(0x[0-9A-F]+)\s*$',fragment,re.M)
assert matches==[(s['unit'],s['start'],s['end']) for s in plan['segments']]
assert not re.search(r'\.(?:data|rodata|sdata|sdata2|bss|sbss|sbss2)\b',fragment)
# Reject non-standard JSON numerical values in every research JSON artifact.
for p in S.rglob('*.json'):
 json.loads(p.read_text(),parse_constant=lambda v:(_ for _ in ()).throw(ValueError((p,v))))
# All archived exact probes use ordinary C source and match original linked bytes.
dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes();h=struct.unpack('>64I',dol[:256]);secs=[(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
def mem(a,n):
 for base,size,off in secs:
  if base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
 raise ValueError(hex(a))
sha=lambda b:hashlib.sha256(b).hexdigest()
assert hashlib.sha1(dol).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
byname={f['name']:f for f in original};index=json.loads((S/'artifacts/compiler-probes.json').read_text());exact=[]
for p in index:
 if p['status']!='exact':continue
 dest=S/p['archive'];record=json.loads((dest/'result.json').read_text());f=byname[p['function']]
 exp=(ROOT/p['receipt']).parent
 expected=(exp/'expected.bin').read_bytes();actual=(exp/'actual.bin').read_bytes()
 assert actual==expected==mem(f['address'],f['size']) and len(actual)==f['size']>=32
 assert p['bytes']==len(actual) and p['sha256']==sha(actual)==record['target_sha256']==record['actual_sha256']
 assert record['status']=='match' and record['compiler']=='prodg' and record['compiler_version']=='3.9.3' and record['flags']==['-c','-O3']
 scratch=ROOT/'scratch/unknown/pre_main_05_1';exp=(ROOT/p['receipt']).parent
 for suffix in ['.c','.h']:
  file=p['function']+suffix;assert (scratch/file).read_bytes()==(dest/file).read_bytes()==(exp/file).read_bytes()
  assert sha((dest/file).read_bytes())==record['files'][file]
  assert not re.search(r'\b(?:asm|__asm|INCLUDE_ASM)\b',(dest/file).read_text())
 exact.append(p)
assert len(exact)==5 and sum(p['bytes'] for p in exact)==772
primary=[]
for s in validated:
 p=next(p for p in exact if p['function']==s['probe_function'])
 # Current input/tool/config hashes match the successful primary receipts.
 record=json.loads((S/p['archive']/'result.json').read_text())
 for rel,digest in record['inputs'].items():assert sha((ROOT/rel).read_bytes())==digest,rel
 primary.append(dict(unit=s['unit'],function=p['function'],bytes=p['bytes'],receipt=p['receipt'],archive=p['archive'],zero_differences=True))
assert sum(p['bytes'] for p in primary)==580
# Complete annotated map and internally reconstructed families have equal coverage.
annotated=json.loads((S/'artifacts/annotated-function-map.json').read_text());assert len(annotated)==51
assert [(r['function'],int(r['start'],16),r['size']) for r in annotated]==[(f['name'],f['address'],f['size']) for f in original]
# Every local Markdown link resolves; ignore compiler punctuation/code strings.
(S/'artifacts/proposal-validation.json').write_text('{"status":"checking"}\n')
missing=[]
for md in [S/'report.md',S/'function-map.md']:
 for link in re.findall(r'\]\(([^)]+)\)',md.read_text()):
  if not link.startswith(('http:','https:','#')) and not (md.parent/link).exists():missing.append((md.name,link))
assert not missing,missing
result=dict(status='pass',method='harness.regions.validate_plan plus independent DOL/archive/source/hash checks',region=bounds,functions=51,original_bytes=25172,ordered_exact_coverage=True,function_extents_agree_with_symbols=True,unique_new_units=True,text_only_fragment_agrees=True,exact_probes=len(exact),exact_probe_bytes=sum(p['bytes'] for p in exact),all_exact_probes_equal_original_dol=True,primary_probe_bytes=580,primary_probes=primary,current_primary_oracle_and_config_hashes_agree=True,all_json_strict=True,report_local_links_resolve=True,proposal_applied=False,full_build_run=False,segments=[dict(unit=s['unit'],start=f"0x{s['start']:08X}",end=f"0x{s['end']:08X}",functions=len(s['functions']),bytes=s['end']-s['start'],factory_ready=s['factory_ready']) for s in validated])
(S/'artifacts/proposal-validation.json').write_text(json.dumps(result,indent=2)+'\n')
(S/'coverage.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result,indent=2))
