"""One-time, resumable SI/DVD admission using existing mechanical SDK evidence."""
from pathlib import Path
import json
import os
import subprocess
import sys
import time
import uuid

from harness.decompctl import coordinator_lock, utc_now
from harness.source_lock import source_lock
from tools.decomp_progress import atomic_json

SCAN='110b1790b27141859ea84d84be027c94'
UNIT='dolphin/si_dvd'


def execute(root):
    proof=root/'research/sdk/si-dvd-admission'
    progress=proof/'progress.json'
    if progress.exists():
        saved=json.loads(progress.read_text());identifier=saved['run_id']
    else:
        identifier=uuid.uuid4().hex
        atomic_json(progress,dict(run_id=identifier,scan_run=SCAN,stage='waiting for compiler-profile admission'))
    directory=root/'build/GVJE08/harness/dashboard/runs'/identifier
    directory.mkdir(parents=True,exist_ok=True)
    if not (directory/'run.json').exists():
        print('Waiting to assign the evidenced SI/DVD SDK profile',flush=True)
        with coordinator_lock(root,wait=True),source_lock(root):
            path=root/'config/GVJE08/compiler.json'
            config=json.loads(path.read_text())
            current=config.setdefault('units',{}).get(UNIT)
            if current not in (None,'dolphin-sdk'):raise ValueError('Existing compiler decision differs; preserve it')
            (proof/'compiler-evidence.json').write_text(json.dumps(dict(
                profile='dolphin-sdk',compiler='mwcc',version='1.2.5n',
                evidence='research/regions/dolphin_si_dvd-3ce0b366/compiler-evidence.json',
                nontrivial_cached_exact_bytes=[76,96],
                decision='Supported SDK C matching recipe; individual exact checks required; no blanket assembly/C assignment.'),indent=2)+'\n')
            config['units'][UNIT]='dolphin-sdk';atomic_json(path,config)
        record=dict(id=identifier,kind='donor',status='queued',created_at=utc_now(),execution='vm',
            boot_id=Path('/proc/sys/kernel/random/boot_id').read_text().strip(),
            options=dict(unit=UNIT,mode='verified_import',scan_run_id=SCAN,max_functions=5,agent_timeout_seconds=600))
        atomic_json(directory/'run.json',record)
        environment=os.environ.copy();environment['PATH']=str(Path.home()/'.local/bin')+os.pathsep+environment.get('PATH','')
        with (directory/'launch.log').open('ab') as log:
            subprocess.Popen([sys.executable,'-u','-m','harness.dashboard_runner','--root',str(root),'--run-id',identifier],cwd=root,env=environment,stdin=subprocess.DEVNULL,stdout=log,stderr=subprocess.STDOUT,start_new_session=True)
    atomic_json(progress,dict(run_id=identifier,scan_run=SCAN,stage='checking and importing saved exact C'))
    while True:
        record=json.loads((directory/'run.json').read_text())
        if record['status'] not in {'queued','running','starting'}:break
        time.sleep(2)
    summary=record.get('summary') or {}
    if summary.get('final_check')!='passed':
        raise RuntimeError('Saved SDK import did not verify; inspect '+str(directory/'output.log'))
    print('Verified imports and names',summary,flush=True)
    # Fresh exact functions are already in the manifest; scaffold only the rest.
    from harness.sdk_factory import main as admit
    original=sys.argv
    try:
        sys.argv=['sdk_factory','--root',str(root),'--unit',UNIT,'--scan-run',SCAN,'--apply']
        admit()
    finally:sys.argv=original
    atomic_json(progress,dict(run_id=identifier,scan_run=SCAN,stage='factory ready',summary=summary))
    print('SI/DVD ordinary C admitted; original ownership and assembly retained.',flush=True)

if __name__=='__main__':execute(Path.cwd())
