"""Validate coverage/proposal/probe evidence read-only; never apply a region plan."""
from pathlib import Path
import json,hashlib,re,struct,sys
P=Path(__file__).resolve().parent;R=P.parents[2];A=P/'artifacts';sys.path.insert(0,str(R))
from harness.regions import validate_plan,functions_in_scope
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((P/'proposal.json').read_text());bounds=dict(unit='unknown/pre_main_02_1',section='.text',start=0x8004F998,end=0x80060094)
segments=validate_plan(R,plan,bounds);fs=json.loads((A/'inventory.json').read_text());symbols=functions_in_scope(R,bounds)
assert [(f['name'],f['address'],f['size']) for f in fs]==[(f['name'],f['address'],f['size']) for f in symbols]
D=(R/'out/P-GVJE/sys/main.dol').read_bytes();assert hashlib.sha1(D).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d';h=struct.unpack('>64I',D[:256])
def mem(a,n):
 for i in range(18):
  base,size,off=h[i+18],h[i+36],h[i]
  if base<=a and a+n<=base+size:return D[off+a-base:off+a-base+n]
 raise ValueError(hex(a))
cursor=bounds['start']
for f in fs:
 assert f['address']==cursor
 raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions']);assert len(raw)==f['size'] and raw==mem(f['address'],f['size'])
 assert hashlib.sha256(raw).hexdigest()==f['linked_sha256'];cursor=f['end']
assert cursor==bounds['end'] and sum(f['size'] for f in fs)==67324 and len(fs)==142
probes=json.loads((P/'compiler-probes.json').read_text());S=R/'scratch/unknown/pre_main_02_1';primary={s['probe_function'] for s in segments if s['factory_ready']}
for p in probes['probes']:
 name=p['function'];ex=R/p['experiment'];saved=P/p['saved_directory'];r=json.loads(ex.read_text());original=next(f for f in fs if f['name']==name)
 assert r==json.loads((saved/'result.json').read_text())
 assert r['status']=='match' and r['mismatched_bytes']==0 and r['actual_size']==r['expected_size']==original['size']>=32
 assert r['compiler']=='prodg' and r['compiler_version']=='3.9.3' and r['flags']==['-c','-O3']
 expected=mem(original['address'],original['size']);actual=(ex.parent/'actual.bin').read_bytes()
 assert expected==actual==(ex.parent/'expected.bin').read_bytes()
 assert hashlib.sha256(expected).hexdigest()==r['target_sha256']==r['actual_sha256']==p['sha256']
 for f,hash_ in r['files'].items():assert sha(S/f)==sha(saved/f)==hash_,(name,f)
 for f,hash_ in r['inputs'].items():assert sha(R/f)==hash_,(name,f)
 assert not re.search(r'\b(?:asm|__asm__|volatile)\b',(S/(name+'.c')).read_text())
assert primary<={p['function'] for p in probes['probes']}
assert probes['exact_probes']==len(probes['probes'])==11 and probes['exact_bytes']==sum(p['actual_size'] for p in probes['probes'])==1940
fragment=(P/'proposal.splits.txt').read_text();blocks=re.findall(r'^(\S+):\s*\n\s+\.text\s+start:(0x[0-9A-Fa-f]+)\s+end:(0x[0-9A-Fa-f]+)',fragment,re.M)
assert blocks==[(s['unit'],f'0x{s["start"]:08X}',f'0x{s["end"]:08X}') for s in segments]
assert not re.search(r'^\s+\.(?!text\b)\w+\s',fragment,re.M)
# Check all annotated functions against proposal ownership, without a queue read/write.
annotated=json.loads((A/'annotated-function-map.json').read_text());assert len(annotated)==len(fs)
for f in annotated:
 owner=next(s['unit'] for s in segments if s['start']<=int(f['address'],16)<s['end']);assert owner==f['segment']
 assert f['role']
ind=json.loads((A/'indirect-resolution.json').read_text());assert len(ind)==19
assert json.loads((A/'cross-segment-calls.json').read_text())==[]
summary=dict(status='passed',harness_validate_plan='passed',unit=plan['unit'],start='0x8004F998',end='0x80060094',segments=len(segments),functions=len(fs),bytes=67324,exact_coverage=True,no_bisected_functions=True,unique_new_names=True,all_original_bytes_checked=True,dol_sha1=hashlib.sha1(D).hexdigest(),probes=11,primary_probes=len(primary),exact_probe_bytes=1940,current_and_archived_probe_sources_equal=True,probe_oracle_inputs_unchanged=True,split_fragment_matches_json=True,all_indirect_calls_resolved=19,cross_segment_direct_calls=0,data_ownership_changes=False,canonical_edits=False,builds_run=False,applied=False)
(P/'coverage.json').write_text(json.dumps(summary,indent=2)+'\n');print(json.dumps(summary,indent=2))
