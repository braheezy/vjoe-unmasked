"""Read-only plan/original/probe validation. Writes only this session's receipt."""
from pathlib import Path
import hashlib,json,re,struct,sys
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
sys.path.insert(0,str(ROOT))
import jsonschema
from harness.regions import validate_plan

def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
 plan=json.loads((HERE/'proposal.json').read_text())
 schema=json.loads((ROOT/'harness/schemas/region-result.json').read_text())
 jsonschema.Draft202012Validator(schema).validate(plan)
 bounds=dict(unit='unknown/pre_main_00_0',section='.text',start=0x80003480,end=0x80012E44)
 # validate_plan reads config/symbols only. Never call scope(), Queue or application helpers.
 validated=validate_plan(ROOT,plan,bounds)
 inventory=json.loads((HERE/'artifacts/inventory.json').read_text())
 annotated=json.loads((HERE/'artifacts/functions-annotated.json').read_text())
 assert len(inventory)==len(annotated)==149
 dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes();h=struct.unpack('>64I',dol[:256])
 dol_sha1=hashlib.sha1(dol).hexdigest();assert dol_sha1=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
 sections=[(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
 def mem(a,n):
  for base,size,off in sections:
   if base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
  raise ValueError(hex(a))
 cursor=bounds['start']
 for f in inventory:
  assert f['address']==cursor
  raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
  assert len(raw)==f['size'] and raw==mem(f['address'],f['size'])
  assert hashlib.sha256(raw).hexdigest()==f['linked_sha256']
  cursor=f['end']
 assert cursor==bounds['end'] and sum(f['size'] for f in inventory)==63940
 compiler=json.loads((ROOT/'config/GVJE08/compiler.json').read_text())
 assert (compiler['compiler'],compiler['version'],compiler['flags'])==('prodg','3.9.3',['-c','-O3'])
 fragment=(HERE/'proposal.splits.txt').read_text()
 entries=re.findall(r'^([A-Za-z0-9_/-]+):\s*\n\s+\.text\s+start:0x([\da-fA-F]+)\s+end:0x([\da-fA-F]+)',fragment,re.M)
 assert entries==[(s['unit'],s['start'][2:],s['end'][2:]) for s in plan['segments']]
 assert re.findall(r'^\s+(\.\S+)\s+start:',fragment,re.M)==['.text']*len(validated)
 proofs=json.loads((HERE/'compiler-probes.json').read_text());assert len(proofs)==11
 for proof in proofs:
  name=proof['function'];path=ROOT/proof['receipt'];r=json.loads(path.read_text())
  assert r['status']=='match' and r['mismatched_bytes']==0
  assert (r['compiler'],r['compiler_version'],r['flags'])==('prodg','3.9.3',['-c','-O3'])
  expected=(path.parent/'expected.bin').read_bytes();actual=(path.parent/'actual.bin').read_bytes()
  assert expected==actual==mem(int(proof['address'],16),proof['bytes'])
  assert len(actual)>=32 and hashlib.sha256(actual).hexdigest()==proof['sha256']
  archived=HERE/'probes'/name
  assert json.loads((archived/'result.json').read_text())==r
  for filename,sha in r['files'].items():
   assert digest(ROOT/'scratch/unknown/pre_main_00_0'/filename)==sha
   assert digest(archived/filename)==sha
  for filename,sha in r['inputs'].items():assert digest(ROOT/filename)==sha,(name,filename)
  source=(archived/(name+'.c')).read_text();header=(archived/(name+'.h')).read_text()
  assert not re.search(r'\b(?:__asm__|asm)\s*\(',source+header)
 assert sum(p['bytes'] for p in proofs)==1520
 groups=[]
 for s in validated:
  unit,a,b=s['unit'],s['start'],s['end'];cursor=a
  for f in s['functions']:
   assert f['address']==cursor;cursor+=f['size']
   original=next(i for i in inventory if i['name']==f['name'])
   assert (original['address'],original['size'])==(f['address'],f['size'])
   note=next(i for i in annotated if i['function']==f['name']);assert note['unit']==unit and note['responsibility']
  assert cursor==b
  proof=next(p for p in proofs if p['function']==s['probe_function'])
  assert a<=int(proof['address'],16)<b and s['factory_ready'] and s['category']=='game_c'
  assert not (ROOT/'src'/(unit+'.c')).exists()
  assert not (ROOT/'asm/nonmatchings'/unit).exists()
  groups.append(dict(unit=unit,start=f'0x{a:08X}',end=f'0x{b:08X}',functions=len(s['functions']),bytes=b-a,category=s['category'],factory_ready=True,probe=s['probe_function'],probe_bytes=proof['bytes'],probe_receipt=proof['receipt']))
 assert [g['functions'] for g in groups]==[41,32,11,34,31]
 baseline=json.loads((HERE/'artifacts/canonical-baseline.json').read_text())
 changes=[p for p,sha in baseline.items() if not (ROOT/p).exists() or digest(ROOT/p)!=sha]
 assert not changes,changes
 table_relocations=json.loads((HERE/'artifacts/table-relocations.json').read_text())
 primitive_relocations=json.loads((HERE/'artifacts/primitive-table-relocations.json').read_text())
 byname={f['name']:f['address'] for f in inventory}
 for r in table_relocations+primitive_relocations:
  if r['symbol_name'] in byname:
   assert r['type']==1 and r['addend']==0
   assert struct.unpack('>I',mem(int(r['address'],16),4))[0]==byname[r['symbol_name']]
 assert len(primitive_relocations)==4
 report=(HERE/'report.md').read_text()
 receipt=HERE/'artifacts/plan-validation.json'
 local_links=0
 for link in re.findall(r'\]\(([^)]+)\)',report):
  if '://' in link:continue
  target=(HERE/link.split('#')[0]).resolve()
  if target!=receipt.resolve():assert target.exists(),link
  local_links+=1
 saved=dict(schema_valid=True,harness_validate_plan_passed=True,exact_function_coverage=True,
  functions=149,bytes=63940,all_original_assembly_bytes_match_dol=True,
  names_unique_and_not_preexisting=True,text_only_fragment_agrees=True,
  current_exact_probes=11,current_exact_compiled_bytes=1520,
  all_current_c_header_notes_and_oracle_hashes_valid=True,primary_probes_exact_and_in_range=True,
  no_inline_assembly_in_selected_probes=True,compiler_pin_unchanged=True,
  tracked_files_checked=len(baseline),tracked_files_changed_outside_session=changes,
  table_relocations_checked=True,local_report_links_checked=local_links,
  original_dol_sha1=dol_sha1,splits_applied=False,probes_promoted=False,
  full_native_build_run=False,queue_opened=False,journal_entry_added=False,
  segments=groups,proposal_sha256=digest(HERE/'proposal.json'),
  split_fragment_sha256=digest(HERE/'proposal.splits.txt'),
  report_sha256=digest(HERE/'report.md'),compiler_config_sha256=digest(ROOT/'config/GVJE08/compiler.json'))
 receipt.write_text(json.dumps(saved,indent=2)+'\n')
 print(json.dumps(saved,indent=2))
if __name__=='__main__':main()
