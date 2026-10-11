"""Preserve ordinary C probes and exact comparison receipts in the research report."""
from pathlib import Path
import json, hashlib, shutil
session=Path(__file__).resolve().parent
root=session.parents[2]
scratch=root/'scratch/unknown/game_or_lib_0_0_0'
selected={
 'fn_8012587C':'7a2fac78026f47e2983c3f6f711cb998',
 'fn_801265D4':'a7afa3206e174898bc172f1af53a2f2d',
 'fn_80126D80':'ad40403b68974de680201312554973e5',
 'fn_8012927C':'3c3b7d187a2546e99da5fd165ed4d02b',
 'fn_801298D8':'28cc8d57a74f4958b340a864b291d39e',
 'fn_80129DC8':'3310776d956b4fb6bb3366ac1c4a4825',
}
primary={'fn_8012587C','fn_8012927C','fn_801298D8'}
index=[]
for function,experiment in selected.items():
 source=scratch/function/'experiments'/experiment
 receipt=json.loads((source/'result.json').read_text())
 assert receipt['status']=='match' and receipt['mismatched_bytes']==0
 for suffix in ('.c','.h'):
  path=scratch/(function+suffix)
  assert hashlib.sha256(path.read_bytes()).hexdigest()==receipt['files'][path.name]
 assert (source/'expected.bin').read_bytes()==(source/'actual.bin').read_bytes()
 assert hashlib.sha256((source/'expected.bin').read_bytes()).hexdigest()==receipt['target_sha256']
 with (scratch/(function+'.notes.md')).open('a') as file:
  text=f"\nPinned comparison: MATCH, {receipt['expected_size']} expected/actual bytes, zero differences. Experiment {experiment}; expected/actual SHA256 {receipt['target_sha256']}.\n"
  # Re-running archiving should not duplicate this appendix.
  if experiment not in (scratch/(function+'.notes.md')).read_text():file.write(text)
 destination=session/'probes'/function
 destination.mkdir(parents=True,exist_ok=True)
 for path in source.iterdir():
  if path.is_file():shutil.copy2(path,destination/path.name)
 shutil.copy2(scratch/(function+'.notes.md'),destination/(function+'.notes.md'))
 index.append(dict(function=function,primary_admission_probe=function in primary,experiment=experiment,status='MATCH',compiler=receipt['compiler'],version=receipt['compiler_version'],flags=receipt['flags'],expected_size=receipt['expected_size'],actual_size=receipt['actual_size'],mismatched_bytes=0,expected_actual_sha256=receipt['target_sha256'],source=str((scratch/(function+'.c')).relative_to(root)),header=str((scratch/(function+'.h')).relative_to(root)),archived_receipt=str((destination/'result.json').relative_to(session)),source_header_snapshot_identical=True))
# All attempt receipts (including source-shape failures) remain reviewable. Never claim them as matches.
experiments=[]
for path in sorted(scratch.glob('*/experiments/*/result.json')):
 r=json.loads(path.read_text())
 experiments.append(dict(function=r['function'],experiment=path.parent.name,created_at=r['created_at'],status=r['status'],expected_size=r.get('expected_size'),actual_size=r.get('actual_size'),mismatched_bytes=r.get('mismatched_bytes')))
for function in ('fn_80124870','fn_80125648','fn_80126248'):
 destination=session/'unmatched-probes'/function
 destination.mkdir(parents=True,exist_ok=True)
 for suffix in ('.c','.h','.notes.md'):
  path=scratch/(function+suffix)
  if path.exists():shutil.copy2(path,destination/path.name)
 for source in sorted((scratch/function/'experiments').glob('*')):
  if source.is_dir():shutil.copytree(source,destination/'experiments'/source.name,dirs_exist_ok=True)
(session/'artifacts/compiler-probes.json').write_text(json.dumps(dict(matches=index,all_experiments=experiments),indent=2)+'\n')
print(json.dumps(dict(exact_probes=len(index),primary_probes=sorted(primary),attempts=len(experiments))))
