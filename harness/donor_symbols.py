"""Deterministic SDK symbol renames after donor identity and bytes are reviewed."""
from __future__ import annotations

from collections import Counter
import json
from pathlib import Path
import re

from harness.experiments import read_json
from tools.check_replacements import c_function_names, include_asm_names

SYMBOLS = Path('config/GVJE08/symbols.txt')
ALIASES = SYMBOLS.with_name('symbol_aliases.json')
MANIFEST = SYMBOLS.with_name('functions.json')
PLACEHOLDER = re.compile(r'(?:fn|func)_[0-9A-Fa-f]{8}')
IDENTIFIER = re.compile(r'[A-Za-z_]\w*')


def require_targets_idle(queue, imports):
    """Only overlapping targets block publication; unrelated checkouts are private."""
    from harness.decompctl import CoordinatorBusy
    for item in imports:
        name = item.get('function', item.get('old'))
        row = queue.connection.execute(
            "SELECT status,focused_run_id FROM tasks WHERE unit=? AND function=?",
            (item['unit'], name)).fetchone()
        if row and (row['status'] in {'claimed','submitted'} or row['focused_run_id']):
            raise CoordinatorBusy(f"Target has active work: {item['unit']}/{name}")


def plan(root, imports, *, include_generated=True):
    """Return file edits, supported identities and explicit reasons for skipped names."""
    text = (root/SYMBOLS).read_text()
    symbols = {m[1]:int(m[2], 16) for m in re.finditer(r'^(\w+)\s*=\s*\.\w+:0x([0-9A-Fa-f]+);', text, re.M)}
    aliases = read_json(root/ALIASES)
    manifest = read_json(root/MANIFEST)
    definitions = set()
    for path in (root/'src').rglob('*.c'):
        definitions.update(c_function_names(path))
        definitions.update(include_asm_names(path))
    counts = Counter(i['donor_name'] for i in imports)
    renames, skipped = [], []
    for item in imports:
        unit, old, name = item['unit'], item['function'], item['donor_name']
        reason = None
        if old == name or aliases.get(old) == name:
            continue
        if not PLACEHOLDER.fullmatch(old):
            reason = 'Existing descriptive name retained'
        elif not IDENTIFIER.fullmatch(name):
            reason = 'Donor name is not a C identifier'
        elif item.get('identity_ambiguous') or counts[name] != 1:
            reason = 'Multiple donor identities or target addresses share this name'
        elif name in symbols or name in definitions or name in aliases:
            reason = 'Donor name already exists in this project'
        if reason:
            skipped.append(dict(unit=unit, function=old, donor_name=name, reason=reason))
            continue
        if old not in symbols or old not in manifest.get(unit, {}).get('functions', {}):
            raise ValueError(f'Rename requires an integrated, mapped function: {unit}/{old}')
        if symbols[old] != int(old.rsplit('_', 1)[1], 16):
            raise ValueError(f'Address-based symbol has an unexpected address: {old}')
        renames.append(dict(unit=unit, old=old, name=name, address=f'0x{symbols[old]:08X}', source=item['source']))
    if not renames:
        return {}, renames, skipped
    names = {r['old']:r['name'] for r in renames}
    token = re.compile(r'\b(?:'+ '|'.join(map(re.escape, names)) + r')\b')
    def replace(data):
        return token.sub(lambda m:names[m[0]], data.decode()).encode()
    changes = {SYMBOLS:replace(text.encode())}
    for old, current in list(aliases.items()):
        aliases[old] = names.get(current, current)
    aliases.update(names)
    changes[ALIASES] = (json.dumps(aliases, indent=2)+'\n').encode()
    for rename in renames:
        functions = manifest[rename['unit']]['functions']
        functions[rename['name']] = functions.pop(rename['old'])
    changes[MANIFEST] = (json.dumps(manifest, indent=2)+'\n').encode()
    for base, suffixes in [('src', {'.c', '.cpp', '.h'}), ('include', {'.h', '.inc'}), ('asm', {'.s', '.inc'})]:
        for path in (root/base).rglob('*'):
            if not include_generated and path.is_relative_to(root/'asm/generated'):
                continue
            if not path.is_file() or path.suffix not in suffixes:
                continue
            if path.is_symlink():
                raise ValueError(f'Cannot rename symbols through a symlink: {path}')
            relative = path.relative_to(root)
            original = path.read_bytes()
            renamed = replace(original)
            destination = relative
            if base == 'asm' and path.stem in names:
                destination = relative.with_name(names[path.stem]+path.suffix)
                if (root/destination).exists():
                    raise ValueError(f'Renamed assembly snippet already exists: {destination}')
                changes[relative] = None
            if renamed != original or destination != relative:
                changes[destination] = renamed
    return changes, renames, skipped


def validate_queue(queue, renames):
    for item in renames:
        rows = queue.connection.execute('SELECT function FROM tasks WHERE unit=? AND function IN (?, ?)',
                                        (item['unit'], item['old'], item['name'])).fetchall()
        if len(rows) > 1:
            raise ValueError(f'Cannot merge two task histories: {item["unit"]}/{item["name"]}')


def migrate_queue(queue, renames):
    """Idempotently preserve task fields and blocker links under the new identity."""
    with queue.connection:
        validate_queue(queue, renames)
        for item in renames:
            unit, old, name = item['unit'], item['old'], item['name']
            previous = queue.connection.execute('SELECT 1 FROM tasks WHERE unit=? AND function=?', (unit, old)).fetchone()
            if previous:
                if queue.connection.execute('SELECT 1 FROM tasks WHERE unit=? AND function=?', (unit, name)).fetchone():
                    raise ValueError(f'Cannot merge two task histories: {unit}/{name}')
                queue.connection.execute('UPDATE tasks SET function=? WHERE unit=? AND function=?', (name, unit, old))
            queue.connection.execute('INSERT OR IGNORE INTO task_blockers SELECT unit, ?, blocker_key FROM task_blockers WHERE unit=? AND function=?', (name, unit, old))
            queue.connection.execute('DELETE FROM task_blockers WHERE unit=? AND function=?', (unit, old))
