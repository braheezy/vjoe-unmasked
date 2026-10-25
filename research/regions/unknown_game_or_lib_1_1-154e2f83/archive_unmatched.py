"""Preserve DF94 source-search evidence without archiving compiler binaries."""
from pathlib import Path
import hashlib
import json
import shutil

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
NAME = 'fn_8017DF94'
SCRATCH = ROOT / 'scratch/unknown/game_or_lib_1_1'
OUT = HERE / 'unmatched-probes' / NAME
OUT.mkdir(parents=True, exist_ok=True)
for suffix in ('.c', '.h', '.notes.md'):
    shutil.copyfile(SCRATCH / (NAME + suffix), OUT / (NAME + suffix))

rows = []
current = []
for receipt in sorted((SCRATCH / NAME / 'experiments').glob('*/result.json')):
    r = json.loads(receipt.read_text())
    saved = OUT / 'experiments' / receipt.parent.name
    saved.mkdir(parents=True, exist_ok=True)
    for file in r['files']:
        shutil.copyfile(receipt.parent / file, saved / file)
    shutil.copyfile(receipt, saved / 'result.json')
    rows.append(dict(experiment=receipt.parent.name, status=r['status'],
        expected_size=r.get('expected_size'), actual_size=r.get('actual_size'),
        mismatched_bytes=r.get('mismatched_bytes'), error=r.get('error'),
        receipt=str((saved / 'result.json').relative_to(HERE))))
    if all(hashlib.sha256((SCRATCH / f).read_bytes()).hexdigest() == digest
           for f, digest in r['files'].items()):
        current.append((r['created_at'], receipt, r))
assert current, 'Current source/header/notes need a fresh comparison receipt'
_, receipt, r = max(current)
assert r['status'] == 'diff' and r['actual_size'] == 304
assert r['mismatched_bytes'] == 123
shutil.copyfile(receipt, OUT / 'result.json')
summary = dict(function=NAME, admission_evidence=False,
    compiler='prodg', version='3.9.3', flags=['-c', '-O3'],
    current_experiment=receipt.parent.name, current_status=r['status'],
    expected_size=r['expected_size'], actual_size=r['actual_size'],
    mismatched_bytes=r['mismatched_bytes'], experiments=rows,
    limit='No candidate matched. Same-size >= ternary has different comparison '
          'handling and has no replacement or admission status.')
(OUT / 'summary.json').write_text(json.dumps(summary, indent=2) + '\n')
print(json.dumps(dict(function=NAME, experiments=len(rows),
    current_status=r['status'], mismatched_bytes=r['mismatched_bytes'])))
