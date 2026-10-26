#!/usr/bin/env python3
"""User-run import of a verified runner bundle. Preview unless --execute is given."""
from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess


def git(*args, **kwargs):
    return subprocess.check_output(['git',*args],**kwargs)


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('export',type=Path,help='directory containing result.json and changes.bundle')
    parser.add_argument('--execute',action='store_true')
    args=parser.parse_args()
    record=json.loads((args.export/'result.json').read_text())
    bundle=(args.export/'changes.bundle').resolve()
    if (record.get('kind')!='commit' or record.get('verification')!={'review':'approved',
            'replacement_bytes':'passed','dol_sha1':'d146bb1d3ee33a3350a5c22117f64b65cd19296d'}
            or hashlib.sha256(bundle.read_bytes()).hexdigest()!=record['bundle_sha256']):
        raise ValueError('Export verification receipt or bundle checksum is invalid')
    for key in ('base','commit'):
        if not re.fullmatch('[0-9a-f]{40}',record[key]): raise ValueError('Invalid commit identity')
    if (not re.fullmatch('[0-9a-f]{32}',record['job'])
            or record['ref']!='refs/heads/factory-export/'+record['job']):
        raise ValueError('Invalid export ref')
    for path,digest in record['files'].items():
        if (Path(path).is_absolute() or '..' in Path(path).parts
                or not (path=='config/GVJE08/functions.json' or re.fullmatch(r'src/[\w/-]+\.c',path))
                or not re.fullmatch('[0-9a-f]{64}',digest)):
            raise ValueError('Invalid export file')
    branch=git('symbolic-ref','--quiet','HEAD').decode().strip()
    head=git('rev-parse','HEAD').decode().strip()
    if head==record['commit']:
        print('This export is already applied.'); return
    if head!=record['base']:
        raise ValueError('Local branch diverged from the export base. Reconcile or prepare a new export; nothing was reset.')
    git('bundle','verify',str(bundle))
    heads=git('bundle','list-heads',str(bundle)).decode().splitlines()
    if heads!=[record['commit']+' '+record['ref']]: raise ValueError('Unexpected bundle refs')
    print(f"{branch}: {record['base'][:12]} → {record['commit'][:12]}\n{record['subject']}\nAuthor: {record['author']['name']} <{record['author']['email']}>")
    if not args.execute:
        print('Preview only. Run with --execute to import.'); return
    # Fetch into an explicit import ref, without touching the branch/worktree.
    target='refs/factory-imports/'+record['job']
    git('fetch','--no-tags',str(bundle),record['ref']+':'+target)
    tip=record['commit']
    if git('rev-list','--parents','-n','1',tip).decode().strip()!=tip+' '+record['base']:
        raise ValueError('Export must be one commit directly on its recorded base')
    changed={v.decode() for v in git('diff-tree','--no-commit-id','--name-only','-r','-z',record['base'],tip).split(b'\0') if v}
    if changed!=set(record['files']): raise ValueError('Bundle paths differ from the export receipt')
    for path,digest in record['files'].items():
        if (hashlib.sha256(git('show',tip+':'+path)).hexdigest()!=digest
                or not git('ls-tree',tip,'--',path).startswith(b'100644 blob ')):
            raise ValueError('Bundle file differs from the verification receipt')
    if git('status','--porcelain','--untracked-files=normal').strip()==b'':
        git('merge','--ff-only',tip)
    else:
        # The existing factory may already have applied these exact source edits
        # to the shared host checkout. Adopt their commit without rewriting files.
        dirty={v.decode() for v in git('diff','HEAD','--name-only','-z').split(b'\0') if v}
        untracked=git('ls-files','--others','--exclude-standard','-z').strip(b'\0')
        if dirty!=changed or untracked:
            raise ValueError('Working tree contains other changes. Commit/reconcile them before importing.')
        for path,digest in record['files'].items():
            if hashlib.sha256(Path(path).read_bytes()).hexdigest()!=digest:
                raise ValueError(f'Working source differs from the verified export: {path}')
            if git('hash-object','--',path).decode().strip()!=git('rev-parse',tip+':'+path).decode().strip():
                raise ValueError('Working source differs from bundle tree')
        staged=git('diff','--cached','--name-only').strip()
        if staged:
            # Resume only exact staging left by a prior interrupted import.
            if subprocess.run(['git','diff','--cached','--quiet',tip]).returncode:
                raise ValueError('Index contains unrelated staged changes')
        else:
            git('add','--',*sorted(changed))
        if subprocess.run(['git','diff','--cached','--quiet',tip]).returncode:
            raise ValueError('Staged tree does not equal the verified commit; inspect before resuming')
        git('update-ref',branch,tip,record['base'])
    print('Verified factory commits imported; no push performed.')


if __name__=='__main__':
    try: main()
    except (ValueError,OSError,KeyError,subprocess.CalledProcessError) as error:
        raise SystemExit(f'factory-import: {error}')
