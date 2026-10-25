"""Read-only plan/probe/input verification. Writes only this session's receipts."""
from pathlib import Path
import json,re,struct,hashlib,sys
ROOT=Path(__file__).resolve().parents[3]
OUT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT))
from harness.regions import validate_plan
sha=lambda data:hashlib.sha256(data).hexdigest()
plan=json.loads((OUT/'proposal.json').read_text())
bounds=dict(unit='unknown/pre_main_05_2',section='.text',start=0x800B1524,end=0x800C0264)
segments=validate_plan(ROOT,plan,bounds)
functions=json.loads((OUT/'artifacts/inventory.json').read_text())
canonical=[f for s in segments for f in s['functions']]
assert [(f['name'],f['address'],f['size']) for f in functions]==[(f['name'],f['address'],f['size']) for f in canonical]
assert len(functions)==191 and sum(f['size'] for f in functions)==60736
cursor=bounds['start']
for f in functions:
 assert f['address']==cursor
 cursor=f['end']
assert cursor==bounds['end']
# Validate fragment as text ownership only, and compare it to every proposal interval.
fragment=(OUT/'proposal.splits.txt').read_text()
assert not re.search(r'^\s+\.(?:rodata|data|bss|sdata|sbss|sdata2)\b',fragment,re.M)
items=re.findall(r'^(\S+):\n\s+\.text\s+start:(0x[0-9A-F]+) end:(0x[0-9A-F]+)',fragment,re.M)
assert items==[(s['unit'],s['start'],s['end']) for s in plan['segments']]
maprows=json.loads((OUT/'artifacts/annotated-function-map.json').read_text())
assert len(maprows)==191
for f,m in zip(functions,maprows):
 assert m['name']==f['name'] and int(m['start'],16)==f['address'] and int(m['end'],16)==f['end'] and m['bytes']==f['size']
 owner=next(s for s in segments if s['start']<=f['address']<s['end'])
 assert m['unit']==owner['unit']
 assert not (ROOT/'src'/(owner['unit']+'.c')).exists()
 assert not (ROOT/'asm/nonmatchings'/owner['unit']).exists()
# Check current selected compiler without invoking downloads/builds/tool changes.
config=json.loads((ROOT/'config/GVJE08/compiler.json').read_text())
assert config['compiler']=='prodg' and config['version']=='3.9.3' and config['flags']==['-c','-O3']
dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes()
assert hashlib.sha1(dol).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
h=struct.unpack('>64I',dol[:256]);spans=[(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
def mem(a,n):
 for base,size,off in spans:
  if base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
 raise ValueError(hex(a))
for f in functions:
 body=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
 assert body==mem(f['address'],f['size']) and len(body)==f['size']
proofs=json.loads((OUT/'compiler-probes.json').read_text())
verified=[]
for p in proofs:
 if p['status']!='exact':continue
 name=p['function'];recpath=ROOT/p['receipt'];rec=json.loads(recpath.read_text());exp=recpath.parent
 for rel,digest in rec['inputs'].items():
  assert sha((ROOT/rel).read_bytes())==digest,(name,rel,'input changed')
 assert rec['status']=='match' and rec['compiler']=='prodg' and rec['compiler_version']=='3.9.3' and rec['flags']==['-c','-O3']
 original=next(f for f in functions if f['name']==name)
 expected=(exp/'expected.bin').read_bytes();actual=(exp/'actual.bin').read_bytes()
 assert expected==actual==mem(original['address'],original['size'])
 assert len(actual)==p['bytes']>=32 and sha(actual)==p['sha256']
 for suffix,key in [('.c','source_sha256'),('.h','header_sha256')]:
  current=(ROOT/'scratch/unknown/pre_main_05_2'/(name+suffix)).read_bytes()
  saved=(exp/(name+suffix)).read_bytes()
  archived=(OUT/p['archive']/(name+suffix)).read_bytes()
  assert current==saved==archived and sha(current)==p[key]
 assert json.loads((OUT/p['archive']/'result.json').read_text())==rec
 verified.append(dict(function=name,bytes=len(actual),linked_sha256=sha(actual),source_sha256=p['source_sha256'],header_sha256=p['header_sha256'],receipt=p['receipt']))
for s in segments:
 assert any(p['function']==s['probe_function'] and p['bytes']>=32 for p in verified)
assert len(verified)==11 and sum(p['bytes'] for p in verified)==2100
result=dict(status='passed',unit=bounds['unit'],section='.text',start='0x800B1524',end='0x800C0264',functions=191,bytes=60736,exact_original_coverage=True,all_assembly_equals_original_dol=True,all_symbol_extents_equal_inventory=True,proposal_fragment_map_agree=True,unique_unused_unit_names=True,dol_sha1=hashlib.sha1(dol).hexdigest(),compiler=dict(compiler='prodg',version='3.9.3',flags=['-c','-O3']),segments=[dict(unit=s['unit'],start=f"0x{s['start']:08X}",end=f"0x{s['end']:08X}",functions=len(s['functions']),bytes=s['end']-s['start'],primary_probe=s['probe_function']) for s in segments],exact_probe_count=len(verified),exact_probe_bytes=sum(p['bytes'] for p in verified),probes=verified,unmatched_excluded=[p['function'] for p in proofs if p['status']!='exact'],application='not applied; independent harness review, recompilation and full DOL comparison required',full_build='not run',journal_entry_added=False)
(OUT/'coverage.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps({k:v for k,v in result.items() if k not in ['probes']},indent=2))
