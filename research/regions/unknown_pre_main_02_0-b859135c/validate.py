"""Read-only plan/original-input/probe checks; writes only this report's receipt."""
from pathlib import Path
import json,hashlib,re,sys,struct
O=Path(__file__).resolve().parent;R=O.parents[2]
sys.path.insert(0,str(R))
from harness.regions import validate_plan
plan=json.loads((O/'proposal.json').read_text());bounds=dict(unit='unknown/pre_main_02_0',section='.text',start=0x80040494,end=0x8004F998)
segments=validate_plan(R,plan,bounds)
fs=json.loads((O/'artifacts/inventory.json').read_text());cur=bounds['start'];names=set()
D=(R/'out/P-GVJE/sys/main.dol').read_bytes();h=struct.unpack('>64I',D[:256])
def mem(a,n):
 for i in range(18):
  if h[i+18]<=a and a+n<=h[i+18]+h[i+36]:return D[h[i]+a-h[i+18]:h[i]+a-h[i+18]+n]
 raise ValueError(hex(a))
for f in fs:
 assert f['address']==cur and f['name'] not in names
 raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
 assert raw==mem(cur,f['size']) and len(raw)==f['size']
 names.add(f['name']);cur=f['end']
assert cur==bounds['end'] and len(fs)==101
checked=json.loads((O/'compiler-probes.json').read_text())
for p in checked['probes']:
 result=json.loads((O/p['saved_receipt']).read_text());assert result['status']=='match' and result['mismatched_bytes']==0
 assert (result['compiler'],result['compiler_version'],result['flags'])==('prodg','3.9.3',['-c','-O3'])
 f=next(f for f in fs if f['name']==p['function']);sha=hashlib.sha256(mem(f['address'],f['size'])).hexdigest()
 assert sha==result['target_sha256']==result['actual_sha256']==p['sha256']
 for name,sha in p['files'].items():
  assert hashlib.sha256((O/'probes'/p['function']/name).read_bytes()).hexdigest()==sha
  assert hashlib.sha256((R/'scratch/unknown/pre_main_02_0'/name).read_bytes()).hexdigest()==sha
 for rel,sha in p['inputs'].items():assert hashlib.sha256((R/rel).read_bytes()).hexdigest()==sha,(rel,'changed since exact probe')
 assert result['actual_size']==result['expected_size']==f['size']>=32
for s in segments:
 assert s['probe_function'] in {p['function'] for p in checked['probes']}
 assert not (R/'src'/(s['unit']+'.c')).exists()
 assert not (R/'asm/nonmatchings'/s['unit']).exists()
 assert all(a['address']==b['address'] and a['size']==b['size'] and a['name']==b['name'] for a,b in zip(s['functions'],[f for f in fs if s['start']<=f['address']<s['end']]))
# The fragment is text only and agrees with the structured plan.
fragment=(O/'proposal.splits.txt').read_text();found=re.findall(r'^(\S+):\n\s+\.text\s+start:(0x[0-9A-F]+)\s+end:(0x[0-9A-F]+)',fragment,re.M)
assert found==[(s['unit'],s['start'],s['end']) for s in plan['segments']]
assert not re.search(r'^\s+\.(?!text\b)',fragment,re.M)
summary=dict(unit=plan['unit'],start='0x80040494',end='0x8004F998',functions=len(fs),bytes=bounds['end']-bounds['start'],exact_coverage=True,all_original_assembly_bytes_match_dol=True,dol_sha1=hashlib.sha1(D).hexdigest(),proposal_validation='harness.regions.validate_plan passed',unique_names=True,data_ownership_changes=False,exact_probes=checked['exact_probes'],exact_probe_bytes=checked['exact_bytes'],current_source_header_notes_and_input_hashes_verified=True,segments=[dict(unit=s['unit'],start=f'0x{s["start"]:08X}',end=f'0x{s["end"]:08X}',functions=len(s['functions']),bytes=s['end']-s['start'],factory_ready=s['factory_ready'],probe=s['probe_function']) for s in segments],applied=False,full_build_performed=False)
(O/'coverage.json').write_text(json.dumps(summary,indent=2)+'\n');print(json.dumps(summary,indent=2))
