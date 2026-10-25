"""Restore absent exact scratch sources from this session's durable probe archive.
Different current work is rejected; existing experiments are never overwritten.
"""
from pathlib import Path
import json,hashlib
P=Path(__file__).resolve().parent;R=P.parents[2]
manifest=json.loads((P/'compiler-probes.json').read_text())
for row in manifest['probes']:
 name=row['function'];archive=P/'probes'/name
 for suffix in ('.c','.h','.notes.md'):
  source=archive/(name+suffix);target=R/'scratch/unknown/pre_main_03_1'/(name+suffix)
  if target.exists() and target.read_bytes()!=source.read_bytes():raise SystemExit(f'Refusing to overwrite different scratch work: {target}')
  if not target.exists():target.parent.mkdir(parents=True,exist_ok=True);target.write_bytes(source.read_bytes())
 for suffix,key in (('.c','source_sha256'),('.h','header_sha256')):
  assert hashlib.sha256((archive/(name+suffix)).read_bytes()).hexdigest()==row[key]
print('Seven qualifying scratch sources/headers/notes are present and equal to the archived exact candidates.')
