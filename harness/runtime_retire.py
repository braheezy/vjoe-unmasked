"""Repair researched assembly-only entries accidentally admitted to the C queue."""
from pathlib import Path
import json
import re
import time
from harness.runtime_policy import assembly_only_reason
from harness.decompctl import Queue,default_db,coordinator_lock,utc_now
from harness.source_lock import source_lock
from harness.regions import build
from tools.relink import _source_index
from tools.decomp_progress import atomic_json


def execute(root):
    q=Queue(default_db(root))
    rows=[dict(r) for r in q.connection.execute('SELECT * FROM tasks')
          if assembly_only_reason(r['unit'],r['function'])]
    with q.connection:
        for r in rows:
            q.connection.execute('UPDATE tasks SET compiler=?,version=? WHERE unit=? AND function=?',
                ('unclassified','',r['unit'],r['function']))
    q.close()
    # Let the affected batch save work and finish its current verification before
    # removing its placeholder replacements. Do not interrupt unrelated research.
    run=root/'build/GVJE08/harness/dashboard/runs/1b140faf80634502be6bfa119da46b88/run.json'
    while run.exists() and json.loads(run.read_text()).get('status') in {'running','queued'}:
        time.sleep(1)
    with coordinator_lock(root,wait=True),source_lock(root):
        source=root/'src/runtime/debug_monitor_support.c'
        manifest=root/'config/GVJE08/functions.json'
        directory=root/'research/runtime/factory/assembly-retirement'
        directory.mkdir(parents=True,exist_ok=True)
        paths=[source,manifest,root/'research/runtime/factory/admission.json']
        before={p:p.read_bytes() for p in paths}
        names={r['function'] for r in rows}
        backup=root/'scratch/runtime-admission/assembly-retirement-before'
        backup.mkdir(parents=True,exist_ok=True)
        for p,data in before.items():
            dest=backup/(p.name+'.before')
            if not dest.exists():dest.write_bytes(data)
        try:
            text=source.read_text()
            for name in names:
                text=re.sub(r'\nINCLUDE_ASM\('+re.escape(name)+r'\)\s*\{\s*#include[^\n]+\n\s*\}', '\n',text)
            lines,definitions,_=_source_index(text)
            spans=[]
            for name in names:
                if name not in definitions:continue
                start=definitions[name];depth=0;opened=False
                for end in range(start,len(lines)):
                    depth+=lines[end].count('{')-lines[end].count('}')
                    opened=opened or '{' in lines[end]
                    if opened and depth==0:break
                else:raise ValueError('Unclosed definition '+name)
                spans.append((start,end+1))
            for start,end in sorted(spans,reverse=True):del lines[start:end]
            source.write_text('\n'.join(lines)+'\n')
            data=json.loads(manifest.read_text());removed=[]
            for name in names:
                if data.get('runtime/debug_monitor_support',{}).get('functions',{}).pop(name,None) is not None:removed.append(name)
            manifest.write_text(json.dumps(data,indent=2)+'\n')
            admission=json.loads(paths[2].read_text())
            for m in admission['modules']:
                if m['unit']!='runtime/debug_monitor_support':continue
                m['admitted']=[n for n in m['admitted'] if n not in names]
                existing={x['function'] for x in m['excluded']}
                for name in sorted(names-existing):m['excluded'].append(dict(function=name,reason=assembly_only_reason(m['unit'],name)))
            admission['admitted']=sum(len(m['admitted']) for m in admission['modules'])
            admission['excluded']=sum(len(m['excluded']) for m in admission['modules'])
            atomic_json(paths[2],admission)
            build(root,'function-check','diff')
        except BaseException:
            for p,data in before.items():p.write_bytes(data)
            raise
        from harness.retained_assembly import valid_record
        q=Queue(default_db(root))
        with q.connection:
            for r in rows:
                q.connection.execute('UPDATE tasks SET status=?,compiler=?,version=?,owner=NULL,claimed_at=NULL,focused_run_id=NULL,last_failure=?,failure_kind=?,updated_at=? WHERE unit=? AND function=?',
                    ('retained_asm' if valid_record(root,r['unit'],r['function']) else 'blocked','unclassified','',assembly_only_reason(r['unit'],r['function']),'tooling',utc_now(),r['unit'],r['function']))
        q.close()
        result=dict(retired=sorted(names),removed_c_replacements=sorted(removed),reason='Research-established self-patching and compiler ABI assembly contracts',remaining_admitted=admission['admitted'])
        atomic_json(directory/'result.json',result)
        print(json.dumps(result,indent=2),flush=True)

if __name__=='__main__':execute(Path.cwd())
