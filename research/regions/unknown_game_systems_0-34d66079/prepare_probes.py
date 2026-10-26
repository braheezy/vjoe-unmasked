"""Restore saved research candidates into standalone scratch; do not promote.
Run archive_probes.py to preserve newly checked candidates, not this helper.
"""
from pathlib import Path
import json,shutil
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[2]
for q in json.loads((HERE/'compiler-probes.json').read_text())['probes']:
 for source,target in [(HERE/q['source'],ROOT/q['scratch_source']),(HERE/q['header'],ROOT/q['scratch_header'])]:
  target.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(source,target)
 notes=source.with_suffix('.notes.md')
 # Notes live beside the C candidate, not necessarily beside the last loop's header.
 notes=(HERE/q['source']).with_suffix('.notes.md')
 if notes.exists():shutil.copyfile(notes,(ROOT/q['scratch_source']).with_suffix('.notes.md'))
print('Restored standalone probe text only; use tools/decomp_function.py try for fresh checks.')
