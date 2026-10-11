#!/usr/bin/env python3
"""Prepare read-only commit plans; execute them only when explicitly requested."""
from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import random
import stat
import subprocess
import sys
import time


ROOT = Path(__file__).resolve().parents[1]


def git(*args, data=None):
    return subprocess.check_output(['git', *args], cwd=ROOT, input=data)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def project_path(name):
    path = Path(name)
    if path.is_absolute() or '..' in path.parts or not path.parts or path.parts[0] == '.git':
        raise ValueError(f'Invalid project path: {name}')
    target = ROOT / path
    if target.is_symlink() or not target.resolve().is_relative_to(ROOT):
        raise ValueError(f'Unsafe project path: {name}')
    return target


def read_file(name):
    path = project_path(name)
    return path.read_bytes() if path.exists() else None


def save_json(path, value):
    temporary = path.with_suffix('.tmp')
    temporary.write_text(json.dumps(value, indent=2) + '\n')
    temporary.replace(path)


def update_index(records):
    """Stage one complete batch atomically; tolerate short-lived Git contention."""
    for attempt in range(16):
        result = subprocess.run(['git', 'update-index', '-z', '--index-info'],
            cwd=ROOT, input=b''.join(records), stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        if result.returncode == 0:
            return
        if b'index.lock' not in result.stderr or b'File exists' not in result.stderr or attempt == 15:
            raise ValueError(result.stderr.decode(errors='replace').strip())
        if attempt == 0:
            print('Git index is busy; waiting up to 30 seconds for its lock…', flush=True)
        time.sleep(2)


def staged_for_next_commit(plan, directory, completed):
    """Accept interrupted staging only when every staged entry is an exact snapshot."""
    staged = git('diff', '--cached', '--name-only', '-z').split(b'\0')
    names = [name.decode() for name in staged if name]
    if not names:
        return []
    if completed >= len(plan['commits']):
        raise ValueError('Unexpected staged changes after the last planned commit.')
    entries = {entry['path']: entry for entry in plan['commits'][completed]['files']}
    excluded = {entry['path']: entry for entry in plan.get('excluded_files', [])}
    index = {}
    for record in git('ls-files', '--stage', '-z', '--', *names).split(b'\0'):
        if record:
            metadata, name = record.split(b'\t', 1)
            mode, blob, stage = metadata.decode().split()
            if stage != '0':
                raise ValueError('Unmerged index entries must be resolved before resuming.')
            index[name.decode()] = (mode, blob)
    for name in names:
        entry = entries.get(name) or excluded.get(name)
        if entry is None:
            raise ValueError(f'Unrelated staged change: {name}. Review it before resuming.')
        if entry['snapshot'] and digest((directory / entry['snapshot']).read_bytes()) != entry['sha256']:
            raise ValueError(f'Snapshot changed: {name}')
        expected = None if entry['snapshot'] is None else (
            plan['files'][name]['mode'] if name in plan['files'] else entry['mode'],
            git('hash-object', '--stdin', data=(directory / entry['snapshot']).read_bytes()).decode().strip())
        if index.get(name) != expected:
            raise ValueError(f'Staged contents differ from the planned snapshot: {name}. Review before resuming.')
    print('Resuming exact partial staging for the next planned commit.', flush=True)
    return [name for name in names if name in excluded]


def prepare(spec_path, directory):
    directory = directory.resolve()
    if directory.parent != ROOT / 'commit-plans':
        raise ValueError('Store plans at commit-plans/<name> inside this checkout.')
    if git('diff', '--cached', '--name-only').strip():
        raise ValueError('The index contains staged changes; handle them before preparing a plan.')
    spec = json.loads(spec_path.read_text())
    selected = [item if isinstance(item, str) else item['path']
                for group in spec['commits'] for item in group['files']]
    ignored = subprocess.run(['git', 'check-ignore', '--stdin', '-z'], cwd=ROOT,
        input=b''.join(name.encode() + b'\0' for name in selected),
        stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    if ignored.returncode not in {0, 1}:
        raise ValueError(ignored.stderr.decode(errors='replace').strip())
    if ignored.stdout:
        raise ValueError('Remove ignored files from the spec: ' + ', '.join(
            name.decode() for name in ignored.stdout.split(b'\0') if name))
    if directory.exists():
        raise ValueError('Choose a new plan directory; existing snapshots are never overwritten.')
    directory.mkdir(parents=True)
    plan = {'head': git('rev-parse', 'HEAD').decode().strip(), 'files': {}, 'commits': []}
    for number, group in enumerate(spec['commits'], 1):
        message = group['message'].strip()
        if not message or '\n' in message:
            raise ValueError('Commit subjects must be nonempty single lines.')
        commit = {'message': message, 'body': group.get('body', '').strip(), 'files': []}
        for item in group['files']:
            item = {'path': item} if isinstance(item, str) else item
            name = item['path']
            current = read_file(name)
            if name not in plan['files']:
                tree = git('ls-tree', 'HEAD', '--', name).decode().strip()
                mode = tree.split()[0] if tree else ('100755' if current is not None and
                    project_path(name).stat().st_mode & stat.S_IXUSR else '100644')
                if mode not in {'100644', '100755'}:
                    raise ValueError(f'Only regular files are supported: {name}')
                plan['files'][name] = {'sha256': digest(current) if current is not None else None, 'mode': mode}
            content = read_file(item['content_path']) if 'content_path' in item else current
            snapshot = f'{number:02d}/{len(commit["files"]):03d}' if content is not None else None
            if snapshot:
                destination = directory / snapshot
                destination.parent.mkdir(exist_ok=True)
                destination.write_bytes(content)
            commit['files'].append({'path': name, 'snapshot': snapshot,
                'sha256': digest(content) if content is not None else None})
        if not commit['files']:
            raise ValueError('Empty commit group.')
        plan['commits'].append(commit)
    # Every intermediate file must end at its captured working-tree contents.
    last = {entry['path']: entry for group in plan['commits'] for entry in group['files']}
    for name, entry in last.items():
        if entry['sha256'] != plan['files'][name]['sha256']:
            raise ValueError(f'Last snapshot does not match the working tree: {name}')
    save_json(directory / 'plan.json', plan)
    (directory / 'run.sh').write_text('#!/bin/sh\nset -eu\nplan_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)\n'
        'repo_dir=$(CDPATH= cd -- "$plan_dir/../.." && pwd)\n'
        'exec python3 "$repo_dir/tools/commit_plan.py" run "$plan_dir" "$@"\n')
    (directory / 'run.sh').chmod(0o755)
    lines = ['# Commit plan', '', f'Base: `{plan["head"]}`', '',
             'Preview: `./run.sh` · Execute: `./run.sh --execute`', '',
             'Run when factory integrations and other source edits are idle.',
             'Execution pauses for a random 3–7 minutes between commits.', '']
    for number, group in enumerate(plan['commits'], 1):
        lines.extend([f'## {number}. {group["message"]}', '', *[f'- `{f["path"]}`' for f in group['files']], ''])
        if group['body']:
            lines.extend([group['body'], ''])
    (directory / 'README.md').write_text('\n'.join(lines))
    print(f'Prepared {len(plan["commits"])} commits in {directory}')


def run(directory, execute):
    plan = json.loads((directory / 'plan.json').read_text())
    state_path = directory / 'progress.json'
    state = json.loads(state_path.read_text()) if state_path.exists() else {'completed': 0, 'head': plan['head']}
    for number, group in enumerate(plan['commits'], 1):
        print(f'{number:2}. {group["message"]} ({len(group["files"])} files)'
              + (' [committed]' if number <= state['completed'] else ''))
    if not execute:
        print('\nPreview only. Pass --execute to stage snapshots and commit.')
        return
    if git('rev-parse', 'HEAD').decode().strip() != state['head']:
        raise ValueError('HEAD changed since preparation/the last planned commit; prepare a fresh plan.')

    def check_files():
        for name, expected in plan['files'].items():
            content = read_file(name)
            if (digest(content) if content is not None else None) != expected['sha256']:
                raise ValueError(f'Working file changed since preparation: {name}. Prepare a fresh plan.')

    # Verify all snapshots before the first Git write.
    for group in plan['commits']:
        for entry in group['files']:
            if entry['snapshot']:
                snapshot = directory / entry['snapshot']
                if not snapshot.resolve().is_relative_to(directory.resolve()) or digest(snapshot.read_bytes()) != entry['sha256']:
                    raise ValueError(f'Snapshot changed: {entry["path"]}')
    check_files()
    if state['completed'] == len(plan['commits']):
        staged_for_next_commit(plan, directory, state['completed'])
    for number in range(state['completed'], len(plan['commits'])):
        check_files()
        if git('rev-parse', 'HEAD').decode().strip() != state['head']:
            raise ValueError('HEAD changed while executing; inspect before continuing.')
        discarded = staged_for_next_commit(plan, directory, number)
        group = plan['commits'][number]
        records = []
        for name in discarded:
            original = git('ls-tree', 'HEAD', '--', name).strip()
            if original:
                metadata, encoded_name = original.split(b'\t', 1)
                mode, _, blob = metadata.split()
                records.append(mode + b' ' + blob + b'\t' + encoded_name + b'\0')
            else:
                records.append(f'0 {"0" * len(state["head"])}\t{name}\0'.encode())
        for entry in group['files']:
            if entry['snapshot'] is None:
                records.append(f'0 {"0" * len(state["head"])}\t{entry["path"]}\0'.encode())
            else:
                blob = git('hash-object', '-w', '--stdin', data=(directory / entry['snapshot']).read_bytes()).decode().strip()
                records.append(f'{plan["files"][entry["path"]]["mode"]} {blob}\t{entry["path"]}\0'.encode())
        update_index(records)
        message = directory / 'message.txt'
        message.write_text(group['message'] + ('\n\n' + group['body'] if group['body'] else '') + '\n')
        subprocess.run(['git', 'commit', '-F', str(message)], cwd=ROOT, check=True)
        state = {'completed': number + 1, 'head': git('rev-parse', 'HEAD').decode().strip()}
        save_json(state_path, state)
        if number + 1 < len(plan['commits']):
            delay = random.randint(180, 420)
            print(f'Waiting {delay // 60}m {delay % 60:02d}s before the next commit…', flush=True)
            time.sleep(delay)
    print('All planned commits completed. Unplanned files remain untouched.')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    create = commands.add_parser('prepare')
    create.add_argument('--spec', type=Path, required=True)
    create.add_argument('--output', type=Path, required=True)
    execute = commands.add_parser('run')
    execute.add_argument('directory', type=Path)
    execute.add_argument('--execute', action='store_true')
    args = parser.parse_args()
    try:
        if args.command == 'prepare':
            prepare(args.spec, args.output)
        else:
            run(args.directory, args.execute)
    except KeyboardInterrupt:
        print('\nStopped. Completed commits are saved; rerun to resume.', file=sys.stderr)
        return 130
    except (ValueError, OSError, subprocess.CalledProcessError) as error:
        print(f'commit-plan: {error}', file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
