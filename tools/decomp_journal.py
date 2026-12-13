#!/usr/bin/env python3
"""Read or append reusable findings in the primary checkout's shared journal."""
from __future__ import annotations

import argparse
from datetime import datetime, timezone
import fcntl
import hashlib
import json
import os
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FIELDS = ('title', 'applies_to', 'finding', 'evidence', 'limits')


def journal_path(root: Path = ROOT) -> Path:
    primary = root
    git = root/'.git'
    if git.is_file():
        prefix, directory = git.read_text().strip().split(':', 1)
        if prefix != 'gitdir':
            raise ValueError('Unrecognized worktree Git directory')
        gitdir = (root/directory.strip()).resolve()
        common = gitdir/'commondir'
        if not common.is_file():
            raise ValueError('Cannot locate the primary checkout from this worktree')
        primary = (gitdir/common.read_text().strip()).resolve().parent
    path = primary/'docs/DECOMP_JOURNAL.md'
    if not path.is_file() or path.is_symlink() or path.parent.is_symlink():
        raise ValueError(f'Canonical shared journal missing: {path}')
    return path


def add_entry(path: Path, entry: dict) -> bool:
    if not isinstance(entry, dict) or set(entry) != set(FIELDS):
        raise ValueError('Entry must contain exactly: '+', '.join(FIELDS))
    if any(not isinstance(entry[k], str) or not entry[k].strip() for k in FIELDS):
        raise ValueError('Every entry field must be nonempty text')
    entry = {k:entry[k].strip() for k in FIELDS}
    if '\n' in entry['title'] or len(entry['title']) > 120:
        raise ValueError('Title must be one line of at most 120 characters')
    if sum(len(v) for v in entry.values()) > 12000:
        raise ValueError('Keep the reusable finding below 12,000 characters')
    digest = hashlib.sha256(json.dumps(entry,sort_keys=True).encode()).hexdigest()
    marker = f'<!-- finding: {digest} -->'
    date = datetime.now(timezone.utc).date().isoformat()
    content = f'\n\n{marker}\n## {date} — {entry["title"]}\n\n'
    for key, label in [('applies_to','Applies to'),('finding','Finding'),
                       ('evidence','Evidence'),('limits','Limits')]:
        content += f'**{label}:** {entry[key]}\n\n'
    with path.open('a+', encoding='utf-8') as stream:
        fcntl.flock(stream, fcntl.LOCK_EX)
        stream.seek(0)
        if marker in stream.read():
            return False
        stream.seek(0, os.SEEK_END)
        stream.write(content.rstrip()+'\n')
        stream.flush()
        os.fsync(stream.fileno())
    return True


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    actions = parser.add_subparsers(dest='action',required=True)
    actions.add_parser('show',help='Read the latest canonical journal')
    add = actions.add_parser('add',help='Append one evidence-backed reusable finding')
    add.add_argument('--entry-json',type=Path,required=True)
    args = parser.parse_args()
    try:
        path = journal_path()
        if args.action == 'show':
            with path.open(encoding='utf-8') as stream:
                fcntl.flock(stream,fcntl.LOCK_SH)
                print(stream.read(),end='')
        else:
            entry = json.loads(args.entry_json.read_text())
            added = add_entry(path,entry)
            if added and os.environ.get('FACTORY_JOURNAL_OUTBOX'):
                with Path(os.environ['FACTORY_JOURNAL_OUTBOX']).open('a') as outbox:
                    fcntl.flock(outbox, fcntl.LOCK_EX)
                    outbox.write(json.dumps(entry)+'\n')
                    outbox.flush()
                    os.fsync(outbox.fileno())
            print(('Added finding to ' if added else 'Identical finding already recorded in ')+str(path))
    except (OSError, ValueError) as error:
        parser.exit(1,f'decomp-journal: {error}\n')


if __name__ == '__main__':
    main()
