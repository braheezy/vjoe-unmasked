"""Read-only validation of proposal, evidence and preservation of protected inputs."""
from pathlib import Path
import sys, json, hashlib, re
session=Path(__file__).resolve().parent
root=session.parents[2]
sys.path.insert(0,str(root))
from harness.regions import validate_plan
plan=json.loads((session/'proposal.json').read_text())
fields={'unit','start','end','category','confidence','factory_ready','probe_function','evidence','reason'}
assert set(plan)=={'unit','summary','segments'}
assert isinstance(plan['summary'],str) and plan['summary']
for s in plan['segments']:
 assert set(s)==fields
 assert all(isinstance(s[k],str) for k in fields-{'factory_ready','evidence'})
 assert isinstance(s['factory_ready'],bool)
 assert isinstance(s['evidence'],list) and all(isinstance(e,str) and e for e in s['evidence'])
bounds=dict(unit='unknown/game_or_lib_0_0_0',section='.text',start=0x8012426C,end=0x80129E1C)
validated=validate_plan(root,plan,bounds)
fragments=(session/'proposal.splits.txt').read_text()
fragment_rows=re.findall(r'^([^#\s][^:]*):\s*\n\s*\.text\s+start:(0x[\dA-Fa-f]+)\s+end:(0x[\dA-Fa-f]+)',fragments,re.M)
assert fragment_rows==[(s['unit'],s['start'],s['end']) for s in plan['segments']]
assert not re.search(r'^\s+\.(?!text\b)\w+',fragments,re.M)
for s in validated:
 assert not (root/'src'/(s['unit']+'.c')).exists()
 assert not (root/'asm/nonmatchings'/s['unit']).exists()
proofs=json.loads((session/'artifacts/compiler-probes.json').read_text())
for proof in proofs['matches']:
 destination=session/'probes'/proof['function']
 receipt=json.loads((destination/'result.json').read_text())
 for name in ('expected.bin','actual.bin'):
  assert hashlib.sha256((destination/name).read_bytes()).hexdigest()==proof['expected_actual_sha256']
 for suffix in ('.c','.h'):
  filename=proof['function']+suffix
  assert hashlib.sha256((root/'scratch/unknown/game_or_lib_0_0_0'/filename).read_bytes()).hexdigest()==receipt['files'][filename]
 assert receipt['status']=='match' and receipt['mismatched_bytes']==0
 assert receipt['compiler']=='prodg' and receipt['compiler_version']=='3.9.3' and receipt['flags']==['-c','-O3']
for s in validated:
 proof=next(p for p in proofs['matches'] if p['function']==s['probe_function'])
 f=next(f for f in s['functions'] if f['name']==proof['function'])
 assert f['size']==proof['expected_size'] and f['size']>=32
# JSON artifacts must parse without non-standard NaN/Infinity tokens.
for path in session.rglob('*.json'):
 json.loads(path.read_text(),parse_constant=lambda value:(_ for _ in ()).throw(ValueError((path,value))))
report=(session/'report.md').read_text()
local_links=re.findall(r'\]\(([^)]+)\)',report)
missing=[target for target in local_links if not target.startswith('https://') and not (session/target).exists()]
assert not missing,missing
before=json.loads((session/'artifacts/protected-files.before.json').read_text())
changed=[path for path,value in before.items() if not (root/path).is_file() or hashlib.sha256((root/path).read_bytes()).hexdigest()!=value]
assert not changed,changed
existing=set()
for directory in ('src','asm/nonmatchings','config','tools','harness'):
 for path in (root/directory).rglob('*'):
  if path.is_file() and '__pycache__' not in path.parts:existing.add(path.relative_to(root).as_posix())
existing.update(['AGENTS.md','research.md','DECOMP_JOURNAL.md'])
assert existing==set(before),dict(added=sorted(existing-set(before)),deleted=sorted(set(before)-existing))
original=root/'out/P-GVJE/sys/main.dol'
assert hashlib.sha1(original.read_bytes()).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
manifest=dict(status='PASS',checks=['region-result schema fields/types','harness.regions.validate_plan: ordered exact coverage and unique units','split fragment agrees and has text only','new unit source/snippet paths absent','six pinned exact binary receipts and current C/H hashes','primary probes >=32 bytes and in their own segments','all local report links resolve','strict JSON artifacts','protected input bytes and file inventory unchanged','original DOL SHA1 unchanged'],segments=[dict(unit=s['unit'],start=f"0x{s['start']:08X}",end=f"0x{s['end']:08X}",functions=len(s['functions']),bytes=s['end']-s['start'],factory_ready=s['factory_ready'],probe_function=s['probe_function']) for s in validated],total_functions=sum(len(s['functions']) for s in validated),total_bytes=sum(s['end']-s['start'] for s in validated),protected_files_checked=len(before),protected_files_changed=changed,exact_matches=len(proofs['matches']),full_native_build_run=False,canonical_application=False,independent_review_pending=True)
(session/'artifacts/plan-validation.json').write_text(json.dumps(manifest,indent=2)+'\n')
print(json.dumps(manifest,indent=2))
