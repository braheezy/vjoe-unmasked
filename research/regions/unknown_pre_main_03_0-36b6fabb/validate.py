"""Read-only proposal/original-byte/probe validation; never scaffold or build."""
from pathlib import Path
import json,hashlib,re,struct,sys
P=Path(__file__).resolve().parent;R=P.parents[2];A=P/'artifacts'
sys.path.insert(0,str(R))
from harness.regions import validate_plan
plan=json.loads((P/'proposal.json').read_text()); bounds=dict(unit='unknown/pre_main_03_0',section='.text',start=0x80060094,end=0x80070094)
validated=validate_plan(R,plan,bounds)
assert set(plan)=={'unit','summary','segments'}
keys={'unit','start','end','category','confidence','factory_ready','probe_function','evidence','reason'}
assert all(set(s)==keys for s in plan['segments'])
fs=json.loads((A/'inventory.json').read_text());fm={f['name']:f for f in fs}
assert len(fs)==186 and sum(f['size'] for f in fs)==65536
metadata={}
for l in (R/'config/GVJE08/symbols.txt').read_text().splitlines():
 m=re.match(r'^(\S+) = \.text:0x([0-9a-fA-F]+);.*?type:function.*?size:0x([0-9a-fA-F]+)',l)
 if m and bounds['start']<=int(m[2],16)<bounds['end']:metadata[m[1]]=(int(m[2],16),int(m[3],16))
assert len(metadata)==186
for f in fs:assert metadata[f['name']]==(f['address'],f['size'])
dol=(R/'out/P-GVJE/sys/main.dol').read_bytes();h=struct.unpack('>64I',dol[:256])
assert hashlib.sha1(dol).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
def mem(a,n):
 for i in range(18):
  if h[i+18]<=a and a+n<=h[i+18]+h[i+36]:return dol[h[i]+a-h[i+18]:h[i]+a-h[i+18]+n]
 raise AssertionError(hex(a))
cur=bounds['start']
for f in fs:
 assert f['address']==cur
 raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
 assert raw==mem(f['address'],f['size']) and len(raw)==f['size']
 cur=f['end']
assert cur==bounds['end']
proof=json.loads((P/'compiler-probes.json').read_text());byprobe={r['function']:r for r in proof['probes']}
for s in validated:
 assert s['factory_ready'] and s['category']=='game_c'
 assert s['probe_function'] in byprobe
 assert not (R/'src'/(s['unit']+'.c')).exists()
 assert not (R/'asm/nonmatchings'/s['unit']).exists()
for name,receipt in byprobe.items():
 f=fm[name];exp=R/receipt['scratch_result'];record=json.loads(exp.read_text())
 assert record['status']=='match' and record['compiler']=='prodg' and record['compiler_version']=='3.9.3' and record['flags']==['-c','-O3']
 expected=(exp.parent/'expected.bin').read_bytes();actual=(exp.parent/'actual.bin').read_bytes()
 assert expected==actual==mem(f['address'],f['size'])
 for suffix in ('.c','.h'):
  current=R/'scratch/unknown/pre_main_03_0'/(name+suffix); archived=P/'probes'/name/(name+suffix)
  assert current.read_bytes()==archived.read_bytes()
  assert hashlib.sha256(current.read_bytes()).hexdigest()==record['files'][current.name]
 for path,sha in record['inputs'].items():
  assert hashlib.sha256((R/path).read_bytes()).hexdigest()==sha,('oracle/compiler input changed',path)
 assert hashlib.sha256(actual).hexdigest()==receipt['actual_sha256']==receipt['expected_sha256']
fragment=(P/'proposal.splits.txt').read_text()
assert not re.search(r'^\s+\.(?:rodata|data|sdata|bss|sdata2|sbss)\b',fragment,re.M)
pairs=re.findall(r'^(\S+):\n\s+\.text\s+start:(0x[0-9A-F]+)\s+end:(0x[0-9A-F]+)',fragment,re.M)
assert pairs==[(s['unit'],s['start'],s['end']) for s in plan['segments']]
annotated=json.loads((A/'annotated-function-map.json').read_text());assert [x['function'] for x in annotated]==[f['name'] for f in fs]
summary=dict(status='passed',harness_validate_plan='passed',segments=len(validated),functions=len(fs),bytes=sum(f['size'] for f in fs),exact_coverage=True,no_bisected_functions=True,unique_new_names=True,all_original_bytes_checked=True,probes=len(byprobe),exact_probe_bytes=sum(r['bytes'] for r in byprobe.values()),current_and_archived_probe_sources_equal=True,probe_oracle_inputs_unchanged=True,split_fragment_matches_json=True,data_ownership_changes=False,canonical_edits=False,builds_run=False)
(P/'coverage.json').write_text(json.dumps(summary,indent=2)+'\n')
print(json.dumps(summary))
