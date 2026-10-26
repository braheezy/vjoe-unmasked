"""Read-only plan/probe/original verification; no builds, queue or application."""
from pathlib import Path
import sys,json,re,hashlib,struct
P=Path(__file__).resolve().parent;R=P.parents[2];sys.path.insert(0,str(R))
from harness.regions import validate_plan

def sha(b):return hashlib.sha256(b).hexdigest()
plan=json.loads((P/'proposal.json').read_text());bounds=dict(unit='unknown/game_or_lib_1_0',section='.text',start=0x80161128,end=0x8017b1bc)
segments=validate_plan(R,plan,bounds)
F=json.loads((P/'artifacts/inventory.json').read_text());M=json.loads((P/'artifacts/responsibility-map.json').read_text());ce=json.loads((P/'compiler-evidence.json').read_text())
assert ce['compiler']=='prodg' and ce['version']=='3.9.3' and ce['flags']==['-c','-O3']
D=(R/'out/P-GVJE/sys/main.dol').read_bytes();H=struct.unpack('>64I',D[:256]);sections=[(H[i+18],H[i+36],H[i]) for i in range(18) if H[i+36]]
assert hashlib.sha1(D).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
def mem(a,n):
 for base,size,offset in sections:
  if base<=a and a+n<=base+size:return D[offset+a-base:offset+a-base+n]
 raise ValueError(hex(a))
cursor=bounds['start'];byname={f['name']:f for f in F}
for f,m in zip(F,M):
 assert f['address']==cursor and f['name']==m['function'] and f['size']==m['bytes']
 raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions']);assert raw==mem(f['address'],f['size']) and sha(raw)==f['linked_sha256']
 assert int(m['start'],16)==f['address'] and int(m['end'],16)==f['end'];cursor=f['end']
assert len(F)==len(M)==165 and cursor==bounds['end']
fragment=(P/'proposal.splits.txt').read_text();actual=[];unit=None
for l in fragment.splitlines():
 if l.startswith('#'):continue
 match=re.match(r'(\S+):$',l)
 if match:unit=match[1]
 if l.startswith('\t.'):
  match=re.fullmatch(r'\t\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)',l);assert match
  actual.append((unit,int(match[1],16),int(match[2],16)))
assert actual==[(s['unit'],s['start'],s['end']) for s in segments]
proofs=[]
for item in ce['probes']:
 fn=item['function'];archive=P/'probes'/fn;receipt=json.loads((archive/'result.json').read_text());scratch=R/'scratch/unknown/game_or_lib_1_0';experiment=scratch/fn/'experiments'/item['experiment']
 assert receipt['status']=='match' and receipt['mismatched_bytes']==0 and receipt['expected_size']==receipt['actual_size']==byname[fn]['size']>=32
 assert receipt['compiler']=='prodg' and receipt['compiler_version']=='3.9.3' and receipt['flags']==['-c','-O3']
 for ext in ['c','h','notes.md']:
  name=fn+'.'+ext;raw=(scratch/name).read_bytes();assert raw==(archive/name).read_bytes()==(experiment/name).read_bytes() and sha(raw)==receipt['files'][name]
 for name,expected in receipt['inputs'].items():assert sha((R/name).read_bytes())==expected,name
 expected=(experiment/'expected.bin').read_bytes();actual=(experiment/'actual.bin').read_bytes();f=byname[fn]
 assert expected==actual==mem(f['address'],f['size']) and sha(actual)==receipt['actual_sha256']==receipt['target_sha256']
 proofs.append(dict(function=fn,bytes=f['size'],experiment=item['experiment'],status='match',source_and_header_current=True,oracle_inputs_unchanged=True,original_dol_equal=True))
for s in segments:
 assert any(f['name']==s['probe_function'] for f in s['functions'])
 assert any(p['function']==s['probe_function'] for p in proofs)
reach=json.loads((P/'artifacts/event-reachability.json').read_text());assert reach['covered']==len(F) and reach['unexplained']==[]
result=dict(valid=True,unit=bounds['unit'],start=hex(bounds['start']),end=hex(bounds['end']),functions=len(F),bytes=sum(f['size'] for f in F),exact_coverage=True,split_fragment_matches=True,data_changes_proposed=False,unique_new_unit_names=True,registry_roots=reach['root_count'],closure_functions=reach['covered'],probe_exact_bytes=sum(p['bytes'] for p in proofs),probes=proofs,dol_sha1=hashlib.sha1(D).hexdigest(),full_dol_build='Not run: standalone research; harness application owns baseline/changed builds.',canonical_edits='None performed by this session; current scratch oracle inputs match their recorded hashes.')
(P/'validation.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result,indent=2))
