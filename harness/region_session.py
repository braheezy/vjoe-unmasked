"""Standalone region research followed by reviewed, guarded factory preparation."""
from __future__ import annotations

import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import time

from harness.agent_roles import role_arguments
from harness.decompctl import (Queue,default_db,coordinator_lock,create_worker_workspace,
                               run_agent_process,ensure_worker_cli,utc_now,in_build_vm)
from harness.experiments import read_json,event_usage
from harness.regions import scope,functions_in_scope,validate_plan,apply_plan
from harness.source_lock import source_lock
from tools.decomp_progress import atomic_json


def archive_report(root,workspace,directory,slug):
    source=workspace/'research/regions'/slug
    if not source.is_dir() or source.is_symlink():
        return None
    destination=root/'research/regions'/slug
    with source_lock(root):
        for path in source.glob('**/*'):
            if path.is_file() and not path.is_symlink() and path.resolve().is_relative_to(source.resolve()):
                relative=path.relative_to(source)
                target=destination/relative
                target.parent.mkdir(parents=True,exist_ok=True)
                shutil.copy2(path,target)
        report=destination/'report.md'
        if report.is_file():
            index=root/'docs/research.md'
            link=f'[{slug}]({os.path.relpath(report, index.parent)})'
            current=index.read_text()
            if link not in current:
                index.write_text(current+f'\n- Region preparation session: {link}.\n')
            return report.relative_to(root).as_posix()
    return None


def overlapping_work(queue,bounds,plan):
    """Private workers outside the edited owners do not block admission."""
    owners=sorted({bounds['unit']} | {s['unit'] for s in plan['segments']})
    return queue.connection.execute(
        "SELECT 1 FROM tasks WHERE status IN ('claimed','submitted') AND unit IN ("+
        ','.join('?' for _ in owners)+") LIMIT 1", owners).fetchone() is not None


def execute(root,record):
    options,run_id=record['options'],record['id']
    directory=root/'build/GVJE08/harness/dashboard/runs'/run_id
    workspace=directory/'workspace'
    stop=directory/'stop'
    slug=options['unit'].replace('/','_')+'-'+run_id[:8]
    summary=dict(final_check='research only',new_functions=0,new_units=[],unprepared_functions=0)
    stage_name='starting'
    stage_started=time.monotonic()
    stage_seconds={}
    plan=None

    def stage(name,**fields):
        nonlocal stage_name, stage_started
        now=time.monotonic()
        stage_seconds[stage_name]=stage_seconds.get(stage_name,0.0)+now-stage_started
        stage_started=now
        stage_name=name
        summary['timings_seconds']={k:round(v,3) for k,v in stage_seconds.items()}
        atomic_json(directory/'pipeline.json',dict(stage=name,updated_at=utc_now(),
                    timings_seconds=summary['timings_seconds'],**fields))
        print(f'Region preparation · {options["unit"]} · {name}',flush=True)

    def stopped():
        if not stop.exists():
            return False
        summary.update(stopped=True,final_check='proposal preserved')
        return True

    try:
        (directory/'region.pid').write_text(str(os.getpid()))
        if stopped():
            return 0
        ensure_worker_cli('codex')
        stage('researching region')
        with source_lock(root):
            bounds=scope(root,options['unit'])
            functions=functions_in_scope(root,bounds)
            if not functions:
                raise ValueError('No established function boundaries in this region')
            create_worker_workspace(root,{'worktree_path':str(workspace)})
        research=workspace/'research/regions'/slug
        research.mkdir(parents=True,exist_ok=True)
        context=dict(scope=bounds,functions=functions,minutes=options['agent_timeout_seconds']/60,
            report=str(research/'report.md'),proposal=str(research/'proposal.json'),
            split_fragment=str(research/'proposal.splits.txt'),
            skill='.agents/skills/identify-decomp-region/SKILL.md',
            compiler_config=read_json(root/'config/GVJE08/compiler.json'))
        prompt=(root/'harness/prompts/region-researcher.md').read_text().replace('{{REGION_CONTEXT}}',json.dumps(context,indent=2))
        events=directory/'research.events.jsonl'
        result=directory/'research.result.json'
        command=['codex','exec','--json','--ephemeral','-C',str(workspace),
            '--dangerously-bypass-approvals-and-sandbox','--output-schema',
            str(root/'harness/schemas/region-result.json'),'--output-last-message',str(result),
            *role_arguments(root,'region_researcher'),'-']
        with events.open('w') as log:
            try:
                completed=run_agent_process(command,cwd=workspace,input=prompt,text=True,
                    stdout=log,stderr=subprocess.STDOUT,timeout=options['agent_timeout_seconds'],check=False)
                if completed.returncode:
                    print(f'Research agent exited {completed.returncode}; inspecting saved proposal',flush=True)
            except subprocess.TimeoutExpired:
                print('Research time limit reached; inspecting saved proposal and notes',flush=True)
        plan=read_json(result) or read_json(research/'proposal.json')
        if plan:
            atomic_json(research/'proposal.json',plan)
        report=archive_report(root,workspace,directory,slug)
        if report:
            summary['report']=report
        atomic_json(directory/'proposal.json',plan)
        summary['usage']=event_usage(events)
        if stopped():
            return 0
        segments=validate_plan(workspace,plan,bounds)
        if not report:
            raise ValueError('Research must include a durable evidence report')
        summary['unprepared_functions']=sum(len(s['functions']) for s in segments if not s['factory_ready'])
        stage('checking compiler compatibility',planned_functions=sum(len(s['functions']) for s in segments if s['factory_ready']))
        proofs=[]
        for segment in segments:
            if not segment['factory_ready']:
                continue
            name=segment['probe_function']
            candidate=workspace/'scratch'/bounds['unit']/(name+'.c')
            if not candidate.is_file() or candidate.is_symlink() or not candidate.resolve().is_relative_to(workspace.resolve()):
                raise ValueError(f'No preserved compiler probe for {segment["unit"]}: {name}')
            log_path=directory/(name+'.probe.log')
            with log_path.open('w') as log:
                checked=run_agent_process([sys.executable,str(root/'tools/decomp_function.py'),'try',bounds['unit'],name],
                    cwd=workspace,input='',text=True,stdout=log,stderr=subprocess.STDOUT,timeout=300,check=False)
            print(log_path.read_text(),end='',flush=True)
            if checked.returncode:
                raise ValueError(f'Fresh pinned compiler probe failed for {segment["unit"]}; see {log_path.name}')
            proof_dir=research/'probes'/name
            proof_dir.mkdir(parents=True,exist_ok=True)
            for suffix in ('.c','.h','.notes.md'):
                src=workspace/'scratch'/bounds['unit']/(name+suffix)
                if src.is_file() and not src.is_symlink():
                    shutil.copy2(src,proof_dir/src.name)
            shutil.copy2(log_path,proof_dir/'verification.log')
            proofs.append(dict(unit=segment['unit'],function=name,log=str(log_path),status='MATCH'))
        atomic_json(directory/'compiler-proofs.json',{'proofs':proofs})
        archive_report(root,workspace,directory,slug)
        if stopped():
            return 0
        stage('reviewing region proposal')
        review_file=directory/'review.json'
        review_context=dict(scope=bounds,proposal=str(directory/'proposal.json'),report=str(root/report),
                            compiler_proofs=str(directory/'compiler-proofs.json'),workspace=str(workspace))
        review_prompt=(root/'harness/prompts/region-reviewer.md').read_text().replace('{{REVIEW_CONTEXT}}',json.dumps(review_context,indent=2))
        command=['codex','exec','--json','--ephemeral','-C',str(workspace),'-s','read-only',
            '--output-schema',str(root/'harness/schemas/region-review.json'),
            '--output-last-message',str(review_file),*role_arguments(root,'region_reviewer'),'-']
        with (directory/'review.events.jsonl').open('w') as log:
            checked=run_agent_process(command,cwd=workspace,input=review_prompt,text=True,
                stdout=log,stderr=subprocess.STDOUT,timeout=600,check=False)
        review=read_json(review_file)
        if checked.returncode or review.get('unit')!=bounds['unit'] or review.get('approved') is not True:
            summary.update(final_check='proposal preserved',reason=review.get('summary') or 'Independent review did not approve the proposal')
            print(summary['reason'],flush=True)
            return 0
        if stopped():
            return 0
        if not any(segment['factory_ready'] for segment in plan['segments']):
            summary.update(final_check='research only',
                           reason='Research complete; no factory-ready segments proposed')
            return 0
        stage('waiting to prepare factory units')
        atomic_json(directory/'region-ready.json', dict(pid=os.getpid(), ready_at=utc_now()))
        while not stop.exists():
            try:
                with coordinator_lock(root,wait=True),source_lock(root):
                    if stop.exists():break
                    q=Queue(default_db(root))
                    try:
                        # Workers use private snapshots. Only overlapping owners
                        # can conflict with this region/scaffold transaction.
                        q.recover_dead_owners(reason='Recovered interrupted worker before region preparation',root=root)
                        claimed=overlapping_work(q,bounds,plan)
                    finally:
                        q.close()
                    if not claimed:
                        stage('applying splits and preparing functions')
                        summary.update(apply_plan(root,directory,plan,bounds,report))
                        break
            except RuntimeError as error:
                if 'another coordinator owns' not in str(error):
                    raise
            time.sleep(1)
        if stop.exists():
            summary.update(stopped=True,final_check='proposal preserved')
        if summary.get('report'):
            report_path=root/summary['report']
            with source_lock(root):
                current=report_path.read_text()
                report_path.write_text(current+f'\n## Factory preparation\n\n{json.dumps(summary,indent=2)}\n')
        return 0
    except Exception as error:
        if workspace.exists():
            report=archive_report(root,workspace,directory,slug)
            if report:
                summary['report']=report
        summary.update(final_check='failed',failure=dict(task=options['unit'],stage=stage_name,
                                                       message=str(error),diagnostic=str(error)))
        print(f'Region preparation failed: {error}',flush=True)
        return 1
    finally:
        (directory/'region-ready.json').unlink(missing_ok=True)
        stage('finished',new_functions=summary['new_functions'],new_units=summary['new_units'])
        print(json.dumps(summary,indent=2),flush=True)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,required=True)
    parser.add_argument('--run-id',required=True)
    args=parser.parse_args()
    if not in_build_vm():
        parser.error('Region research/preparation runs inside the project VM')
    record=read_json(args.root/'build/GVJE08/harness/dashboard/runs'/args.run_id/'run.json')
    raise SystemExit(execute(args.root,record))
