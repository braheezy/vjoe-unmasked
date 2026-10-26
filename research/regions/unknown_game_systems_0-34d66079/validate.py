"""Read-only proposal/coverage/probe validation; save compact documentation receipt."""
from pathlib import Path
import json,re,hashlib,sys
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[2];sys.path.insert(0,str(ROOT))
from harness.regions import validate_plan,split_text,functions_in_scope
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((HERE/'proposal.json').read_text());bounds=dict(unit='unknown/game_systems_0',section='.text',start=0x800F01F4,end=0x80108C50)
try:
 import jsonschema
 jsonschema.validate(plan,json.loads((ROOT/'harness/schemas/region-result.json').read_text()));schema='jsonschema checked'
except ImportError:
 allowed={'unit','start','end','category','confidence','factory_ready','probe_function','evidence','reason'}
 assert set(plan)=={'unit','summary','segments'}
 assert all(set(s)==allowed for s in plan['segments']);schema='strict keys and harness validation checked; jsonschema unavailable'
segments=validate_plan(ROOT,plan,bounds)
fs=json.loads((HERE/'artifacts/inventory.json').read_text());canonical=functions_in_scope(ROOT,bounds)
assert [(f['name'],f['address'],f['size']) for f in fs]==[(f['name'],f['address'],f['size']) for f in canonical]
assert len(fs)==348 and sum(f['size'] for f in fs)==100956
by={f['name']:f for f in fs};cursor=bounds['start'];raw=bytearray()
for f in fs:
 assert f['address']==cursor;cursor=f['end'];data=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
 assert len(data)==f['size'] and hashlib.sha256(data).hexdigest()==f['linked_sha256'];raw+=data
assert cursor==bounds['end']
original=(ROOT/'config/GVJE08/splits.txt').read_text();preview=split_text(original,bounds,segments,(HERE/'report.md').relative_to(ROOT))
data_lines=lambda s:re.findall(r'^\s+\.(?!text\b)\w+\s+start:[^\n]+',s,re.M)
assert data_lines(preview)==data_lines(original)
frag=(HERE/'proposal.splits.txt').read_text();assert not re.search(r'^\s+\.(?!text\b)\w+',frag,re.M)
for s in plan['segments']:
 assert s['unit']+':' in frag and f"start:{s['start']} end:{s['end']}" in frag
probes=json.loads((HERE/'compiler-probes.json').read_text());exact=[]
for q in probes['probes']:
 c=HERE/q['source'];h=HERE/q['header'];r=json.loads((HERE/q['receipt']).read_text())
 assert sha(c)==q['source_sha256'] and sha(h)==q['header_sha256']
 assert sha(ROOT/q['scratch_source'])==sha(c) and sha(ROOT/q['scratch_header'])==sha(h)
 if not q['exact_current_candidate']:continue
 assert r['status']=='match' and r['mismatched_bytes']==0 and r['actual_size']==r['expected_size']==by[q['function']]['size']
 assert r['files'][c.name]==sha(c) and r['files'][h.name]==sha(h)
 assert r['target_sha256']==r['actual_sha256']==by[q['function']]['linked_sha256']
 assert (r['compiler'],r['compiler_version'],r['flags'])==('prodg','3.9.3',['-c','-O3'])
 # Compiler config and oracle inputs have stayed fixed since this exact check.
 for relative,digest in r['inputs'].items():assert sha(ROOT/relative)==digest,relative
 exact.append(q)
assert len(exact)==11 and sum(q['expected_size'] for q in exact)==1348
for s in plan['segments']:
 if s['factory_ready']:assert any(q['function']==s['probe_function'] and q['expected_size']>=32 for q in exact)
dol_sha1=hashlib.sha1((ROOT/'out/P-GVJE/sys/main.dol').read_bytes()).hexdigest();assert dol_sha1=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
base=json.loads((HERE/'artifacts/validation.json').read_text());assert base['all_assembly_matches_dol'] and base['exact_coverage']
result=dict(status='passed',schema=schema,scope=bounds,functions=len(fs),bytes=len(raw),region_linked_sha256=hashlib.sha256(raw).hexdigest(),original_dol_sha1=dol_sha1,canonical_function_extents_agree=True,all_scoped_original_assembly_equals_dol=True,harness_validate_plan=True,data_ownership_unchanged_in_memory_preview=True,text_only_fragment=True,exact_current_probes=len(exact),exact_probe_bytes=sum(q['expected_size'] for q in exact),primary_probes={s['unit']:s['probe_function'] for s in plan['segments']},proposal_sha256=sha(HERE/'proposal.json'),fragment_sha256=sha(HERE/'proposal.splits.txt'),full_build_run=False,ownership_applied=False)
(HERE/'coverage.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result))
