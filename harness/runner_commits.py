"""Opt-in verified commit exports, produced only in a runner-owned clone."""
from __future__ import annotations

import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import uuid

from harness.runner_protocol import EXPECTED_DOL, git, pack, provision, sha, snapshot
from harness.runner_broker import Store, home
from tools.decomp_progress import atomic_json


def enqueue(root, name, email):
    from harness.decompctl import Queue, coordinator_lock, default_db
    from harness.source_lock import source_lock
    from tools.function_manifest import load_function_replacements
    if not name.strip() or not email.strip() or any(c in name+email for c in '\r\n\0'):
        raise ValueError('Supply your Git author name and email explicitly')
    with coordinator_lock(root), source_lock(root):
        if git(root,'diff','--cached','--name-only').strip():
            raise ValueError('Finish existing staged work before preparing an export')
        manifest='config/GVJE08/functions.json'
        before=json.loads(git(root,'show','HEAD:'+manifest))
        after=json.loads((root/manifest).read_text())
        changes=[]
        for unit,data in before.items():
            for function,value in data['functions'].items():
                if after.get(unit,{}).get('functions',{}).get(function)!=value:
                    raise ValueError('Commit export only supports newly integrated functions; use the commit-plan skill for other edits')
        for replacement in load_function_replacements(root/manifest):
            if replacement.name not in before.get(replacement.unit,{}).get('functions',{}):
                changes.append((replacement.unit,replacement.name))
        if not changes: raise ValueError('No new replacements to export')
        expected={'src/'+unit+'.c' for unit,_ in changes}|{manifest}
        modified={n.decode() for n in git(root,'diff','HEAD','--name-only','-z').split(b'\0') if n}
        untracked={n.decode() for n in git(root,'ls-files','--others','--exclude-standard','-z').split(b'\0') if n}
        if modified!=expected or untracked:
            raise ValueError('Commit tooling/research/other edits first with the commit-plan skill; this export requires only reviewed function changes')
        identifier=uuid.uuid4().hex
        directory=home(root)/'jobs'/identifier
        directory.mkdir(parents=True)
        queue=Queue(default_db(root))
        try:
            rows=[dict(queue.get(unit,function)) for unit,function in changes]
            # Queue sync refreshes updated_at, so it is not an integration clock.
            # Manifest insertion order preserves each unit's promotion sequence.
            for row in rows:
                if row['status']!='integrated' or row['review_status']!='approved' or not row['review_path']:
                    raise ValueError(f"Missing approved integration: {row['unit']}/{row['function']}")
            job={'id':identifier,'kind':'commit','author':{'name':name,'email':email},
                 'expected':{p:sha(root/p) for p in sorted(expected)},'tasks':rows}
            snapshot(root,directory/'package',job)
            for number,row in enumerate(rows):
                artifact=Path(row['artifact_path'])
                target=directory/'package/evidence'/str(number)
                target.mkdir(parents=True)
                shutil.copyfile(artifact,target/'candidate.patch')
                shutil.copyfile(row['review_path'],target/'review.json')
                metadata=artifact.with_name(artifact.name.removesuffix('.patch')+'.base.json')
                record=json.loads(metadata.read_text())
                (target/'base.c').write_bytes(git(root,'cat-file','blob',record['blob']))
                atomic_json(target/'base.json',record)
        finally: queue.close()
        pack(directory/'package',directory/'input.tar.gz')
        store=Store(root)
        try: store.enqueue(identifier,'commit',directory/'input.tar.gz')
        finally: store.close()
        return identifier


def publish(root, package, output, inputs, cache):
    from harness.decompctl import Queue, default_db, integrate, validate_review
    job=json.loads((package/'job.json').read_text())
    # Container path and independent .git are deliberate boundaries. No Git
    # commits are ever performed by the broker/coordinator or host dashboard.
    if (os.environ.get('RUNNER_KIND')!='commit' or not root.resolve().is_relative_to(Path('/state/jobs'))
            or not (root/'.git').is_dir() or (root/'.git').is_symlink()):
        raise ValueError('Commits require the opt-in integration container and its independent clone')
    provision(root,inputs,cache)
    expected=job['expected']
    for path,digest in expected.items():
        if sha(root/path)!=digest: raise ValueError('Export source snapshot changed')
        # Reconstruct from the committed base and the reviewed patches; do not
        # commit arbitrary dirty source just because the aggregate DOL matches.
        (root/path).write_bytes(git(root,'show',job['head']+':'+path))
    subprocess.run(['python3','configure.py'],cwd=root,check=True)
    subprocess.run(['ninja','-f','build/build.ninja','split'],cwd=root,check=True)
    queue=Queue(default_db(root))
    try:
        queue.sync(root)
        for number,row in enumerate(job['tasks']):
            evidence=package/'evidence'/str(number)
            review=validate_review(json.loads((evidence/'review.json').read_text()),unit=row['unit'],function=row['function'])
            if not review['approved']: raise ValueError('Export includes an unapproved patch')
            metadata=json.loads((evidence/'base.json').read_text())
            blob=git(root,'hash-object','-w','--stdin',input=(evidence/'base.c').read_bytes()).decode().strip()
            if blob!=metadata['blob'] or metadata['source']!='src/'+row['unit']+'.c':
                raise ValueError('Reviewed patch baseline mismatch')
            shutil.copyfile(evidence/'base.json',evidence/'candidate.base.json')
            queue.update_result(unit=row['unit'],function=row['function'],status='submitted',artifact_path=evidence/'candidate.patch')
            queue.update_review(unit=row['unit'],function=row['function'],status='approved',review_path=evidence/'review.json')
            integrate(argparse.Namespace(unit=row['unit'],function=row['function'],artifact=None,
                require_review=True,byte_check=True,dry_run=False),root,queue)
        manifest='config/GVJE08/functions.json'
        original_manifest=package/'project'/manifest
        if json.loads((root/manifest).read_text())!=json.loads(original_manifest.read_text()):
            raise ValueError('Reconstructed manifest differs from the verified snapshot')
        # Preserve canonical ordering after independently reconstructing entries.
        shutil.copyfile(original_manifest,root/manifest)
        for path,digest in expected.items():
            if sha(root/path)!=digest: raise ValueError(f'Reviewed patches do not reproduce canonical contents: {path}')
        subprocess.run(['python3','tools/build.py','replacement-bytes'],cwd=root,check=True)
        subprocess.run(['python3','tools/build.py','build'],cwd=root,check=True)
        actual=hashlib.sha1((root/'build/GVJE08/main.dol').read_bytes()).hexdigest()
        if actual!=EXPECTED_DOL: raise ValueError('Final DOL checksum mismatch')
        for path,digest in expected.items():
            if sha(root/path)!=digest: raise ValueError('Source changed during verification')
        modified={n.decode() for n in git(root,'diff','HEAD','--name-only','-z').split(b'\0') if n}
        if modified!=set(expected): raise ValueError('Unexpected changes in integration checkout')
        branch='factory-export/'+job['id']
        git(root,'switch','-c',branch)
        git(root,'add','--',*sorted(expected))
        units=sorted({row['unit'] for row in job['tasks']})
        subject=f"Match {len(job['tasks'])} functions"+(f' in {units[0]}' if len(units)==1 else '')
        author=job['author']
        env={**os.environ,'GIT_AUTHOR_NAME':author['name'],'GIT_AUTHOR_EMAIL':author['email'],
             'GIT_COMMITTER_NAME':author['name'],'GIT_COMMITTER_EMAIL':author['email']}
        git(root,'commit','-m',subject,env=env)
        commit=git(root,'rev-parse','HEAD').decode().strip()
        git(root,'bundle','create',str(output/'changes.bundle'),branch,'^'+job['head'])
        atomic_json(output/'result.json',{'job':job['id'],'kind':'commit','base':job['head'],
            'commit':commit,'ref':'refs/heads/'+branch,'author':author,'subject':subject,
            'bundle_sha256':sha(output/'changes.bundle'),'files':expected,
            'verification':{'review':'approved','replacement_bytes':'passed','dol_sha1':actual}})
    finally: queue.close()


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[1])
    parser.add_argument('--author-name',required=True)
    parser.add_argument('--author-email',required=True)
    args=parser.parse_args()
    from harness.decompctl import in_build_vm
    if not in_build_vm(): parser.error('Queue commit exports inside the coordinator VM')
    print('Queued verified commit export: '+enqueue(args.root.resolve(),args.author_name,args.author_email))


if __name__=='__main__': main()
