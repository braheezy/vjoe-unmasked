"""Preview multiple naming proposals together, then publish one reviewed batch."""
from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys
import uuid

from harness import donor_symbols as symbols
from harness.decompctl import Queue, coordinator_lock, default_db, in_build_vm, utc_now
from harness.donor_session import EXPECTED_DOL, publish
from harness.source_lock import source_lock
from tools.check_replacement_bytes import check_replacement
from tools.check_replacements import c_code_text
from tools.function_manifest import load_function_replacements


C_KEYWORDS = set("""
asm auto break case char const continue default do double else enum extern float for
goto if inline int long register restrict return short signed sizeof static struct
switch typedef union unsigned void volatile while
""".split())


def prepare(root, proposals):
    replacements = {r.name: r for r in load_function_replacements(root / symbols.MANIFEST)}
    evidence = {}
    imports = []
    for row in proposals:
        old, name = row['old'], row['name']
        if old in evidence or old not in replacements:
            raise ValueError(f'Duplicate or unknown function: {old}')
        if name in C_KEYWORDS or not re.fullmatch('[a-z][a-zA-Z0-9]*', name) or not row['evidence'].strip():
            raise ValueError(f'Expected a lower camel case function name and evidence: {old}')
        r = replacements[old]
        evidence[old] = row['evidence']
        imports.append(dict(unit=r.unit, function=old, donor_name=name, source=str(r.source)))
    if not imports:
        raise ValueError('Empty batch')
    # The SDK planner assumes optional aliases. Never replace a broken map.
    aliases = json.loads((root / symbols.ALIASES).read_text())
    if not isinstance(aliases, dict) or evidence.keys() & aliases.keys():
        raise ValueError('Invalid or conflicting alias map')
    token = re.compile(r'\b(?:' + '|'.join(map(re.escape, evidence)) + r')\b')
    if token.search((root / 'config/GVJE08/compiler.json').read_text()):
        raise ValueError('Resolve per-function compiler overrides before renaming')
    changes, renames, skipped = symbols.plan(root, imports, include_generated=False)
    if skipped or len(renames) != len(imports):
        raise ValueError(f'Cannot apply the entire batch: {skipped}')
    names = {r['old']: r['name'] for r in renames}
    destinations = re.compile(r'\b(?:' + '|'.join(names.values()) + r')\b')
    for path in changes:
        if path.suffix in {'.c', '.cpp', '.h', '.inc'} and (root / path).exists():
            collision = destinations.search(c_code_text((root / path).read_text()))
            if collision:
                raise ValueError(f'Name already in use in {path}: {collision[0]}')
    for r in renames:
        r['evidence'] = evidence[r['old']]
        source = Path(r['source'])
        if source not in changes or r['name'].encode() not in changes[source]:
            raise ValueError(f"Missing definition: {r['old']}")
    affected = set(names)
    listings = root / 'asm/generated'
    for r in replacements.values():
        path = listings / r.unit / (r.name + '.s')
        if not path.is_file():
            raise ValueError(f'Missing {path}. Run task vm-build first')
        if token.search(path.read_text()):
            affected.add(r.name)
    retained = json.loads((root / 'config/GVJE08/retained_assembly.json').read_text())
    for unit, rows in retained.items():
        for name in rows:
            if token.search((listings / unit / (name + '.s')).read_text()):
                raise ValueError(f'Retained listing references the batch: {unit}/{name}')
    checks = sorted(names.get(old, old) for old in affected)
    return changes, dict(kind='function-renames', renames=renames, checks=checks,
                         files=sorted(map(str, changes)))


def verify_batch(root, receipt):
    # Same invocation as task vm-build, once regardless of proposal count.
    subprocess.run([sys.executable, 'tools/build.py', 'build'], cwd=root, check=True)
    dol = (root / 'build/GVJE08/main.dol').read_bytes()
    if dol != (root / 'out/P-GVJE/sys/main.dol').read_bytes() or hashlib.sha1(dol).hexdigest() != EXPECTED_DOL:
        raise ValueError('Rebuilt executable differs from retail')
    replacements = {r.name: r for r in load_function_replacements(root / symbols.MANIFEST)}
    context = {}
    for name in receipt['checks']:
        if not check_replacement(replacements[name], context):
            raise ValueError(f'Replacement mismatch: {name}')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('files', type=Path, nargs='+', help='JSON arrays of old, name and evidence')
    parser.add_argument('--apply', action='store_true', help='publish in the project VM')
    args = parser.parse_args()
    root = Path.cwd()
    proposals = [row for path in args.files for row in json.loads(path.read_text())]
    if not args.apply:
        _, receipt = prepare(root, proposals)
        print(json.dumps(receipt, indent=2))
        return
    if not in_build_vm():
        parser.error('Apply via task vm-exec -- python3 -m harness.naming --apply ...')
    with coordinator_lock(root), source_lock(root):
        changes, receipt = prepare(root, proposals)
        queue = Queue(default_db(root))
        try:
            symbols.require_targets_idle(queue, receipt['renames'])
        finally:
            queue.close()
        directory = root / 'build/GVJE08/harness/dashboard/runs' / uuid.uuid4().hex
        receipt.update(created_at=utc_now(), run_id=directory.name, dol_sha1=EXPECTED_DOL)
        units = sorted({r['unit'] for r in receipt['renames']})
        publish(root, directory, changes, units, receipt, verifier=verify_batch)
        print(f'Verified {len(receipt["checks"])} functions. See research/naming/verified/{directory.name}.json')


if __name__ == '__main__':
    main()
