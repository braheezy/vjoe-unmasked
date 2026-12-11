"""Compose-friendly LAN runner. Outbound polling; no host checkout or Docker socket."""
from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor
import fcntl
import json
import os
from pathlib import Path
import signal
import ssl
import subprocess
import threading
import time
import urllib.error
import urllib.request

from harness.runner_protocol import MAX_ARCHIVE, PROTOCOL, checkout, pack, sha, unpack
from tools.decomp_progress import atomic_json


class Client:
    def __init__(self,url,token_file,ca=None):
        if not url.startswith(('http://','https://')):
            raise ValueError('Coordinator URL must use HTTP or HTTPS')
        self.url=url.rstrip('/')
        self.token_file=token_file
        self.context=ssl.create_default_context(cafile=ca)

    def request(self,path,body=None,lease=None,download=None,upload=None):
        headers={'Authorization':'Bearer '+self.token_file.read_text().strip()}
        if lease: headers['X-Runner-Lease']=lease
        data=None
        if body is not None:
            data=json.dumps(body).encode(); headers['Content-Type']='application/json'
        if upload:
            data=upload.read_bytes(); headers['Content-Type']='application/gzip'
            if len(data)>MAX_ARCHIVE: raise ValueError('Result archive exceeds upload limit')
        request=urllib.request.Request(self.url+path,data=data,headers=headers)
        with urllib.request.urlopen(request,context=self.context,timeout=120) as response:
            if download:
                count=0
                with download.open('wb') as output:
                    while chunk:=response.read(1024*1024):
                        count+=len(chunk)
                        if count>MAX_ARCHIVE: raise ValueError('Input archive exceeds download limit')
                        output.write(chunk)
                return
            return json.load(response)


def execute(client,job,directory,args,stopping):
    directory.mkdir(parents=True,exist_ok=True)
    atomic_json(directory/'assignment.json',job)
    lease=job['lease']; prefix=f"/v1/jobs/{job['id']}"
    process=None
    heartbeat_done=threading.Event()
    lease_lost=threading.Event()
    def heartbeat():
        disconnected=None
        while not heartbeat_done.is_set():
            try:
                client.request(prefix+'/heartbeat', {'message':'Executing '+job['kind']+' job'}, lease=lease)
                disconnected=None
            except urllib.error.HTTPError as error:
                if error.code in {401,409}:
                    lease_lost.set(); return
                disconnected=disconnected or time.monotonic()
            except (OSError,ValueError):
                disconnected=disconnected or time.monotonic()
            if disconnected and time.monotonic()-disconnected>90:
                lease_lost.set(); return
            heartbeat_done.wait(10)
    monitor=threading.Thread(target=heartbeat,daemon=True)
    monitor.start()
    try:
        # Re-deliver completed output after a dropped acknowledgement/restart.
        if not (directory/'result.tar.gz').exists():
            if (directory/'started.json').exists():
                # Do not silently rerun an agent and spend another attempt.
                # Original checkout and scratch stay intact for investigation.
                output=directory/'output'
                output.mkdir(exist_ok=True)
                if not (output/'result.json').exists():
                    atomic_json(output/'result.json',{'job':job['id'],
                        'error':'Runner restarted during this attempt; workspace and scratch retained on runner'})
            else:
                client.request(prefix+'/input',lease=lease,download=directory/'input.tar.gz')
                if sha(directory/'input.tar.gz')!=job['input_sha']:
                    raise ValueError('Source snapshot checksum mismatch')
                unpack(directory/'input.tar.gz',directory/'package')
                metadata=checkout(directory/'package',directory/'work')
                if metadata['id']!=job['id'] or metadata['kind']!=job['kind']:
                    raise ValueError('Snapshot assignment mismatch')
                if job['kind']=='match':
                    from harness.runner_protocol import short_compiler_directory
                    compiler_root=short_compiler_directory(directory/'work',args.state)
                    atomic_json(directory/'compiler-root.json',{'path':str(compiler_root)})
                    with (directory/'preflight.log').open('w') as preflight:
                        subprocess.run(['python3','/opt/factory/runner/preflight.py',
                            '--root',str(directory/'work'),'--inputs',str(args.inputs),
                            '--cache',str(args.state/'cache'),'--unit',metadata['task']['unit']],
                            cwd=directory/'work',stdout=preflight,stderr=subprocess.STDOUT,check=True)
                atomic_json(directory/'started.json',{'at':time.time()})
                command=['python3','-u','-m','harness.runner_job','--package',str(directory/'package'),
                         '--output',str(directory/'output'),'--inputs',str(args.inputs),'--cache',str(args.state/'cache')]
                with (directory/'job.log').open('ab') as log:
                    if lease_lost.is_set() or stopping.is_set():
                        raise RuntimeError('Job stopped before execution; local input retained')
                    environment={**os.environ, 'FACTORY_COORDINATOR':client.url,
                        'FACTORY_TOKEN_FILE':str(client.token_file), 'FACTORY_JOB_ID':job['id'],
                        'FACTORY_JOB_LEASE':lease, 'RUNNER_KIND':job['kind']}
                    if args.ca: environment['RUNNER_CA']=args.ca
                    process=subprocess.Popen(command,cwd=directory/'work',stdout=log,stderr=subprocess.STDOUT,
                                             start_new_session=True,env=environment)
                    while process.poll() is None:
                        if lease_lost.is_set():
                            raise RuntimeError('Job lease lost; stopping and retaining workspace')
                        if stopping.wait(1):
                            raise RuntimeError('Runner stopped; local work retained')
                output=directory/'output'
                if not (output/'result.json').exists():
                    output.mkdir(exist_ok=True)
                    atomic_json(output/'result.json',{'job':job['id'],'error':f'Runner job exited {process.returncode}; inspect job.log'})
            log_path=directory/'job.log'
            if log_path.exists():
                with log_path.open('rb') as log:
                    log.seek(max(0,log_path.stat().st_size-256000))
                    (output/'job.log').write_bytes(log.read())
            pack(output,directory/'result.tar.gz')
        while not stopping.is_set():
            if lease_lost.is_set():
                raise RuntimeError('Late result fenced; archive retained for inspection')
            try:
                client.request(prefix+'/result',lease=lease,upload=directory/'result.tar.gz')
                atomic_json(directory/'delivered.json',{'at':time.time(),'sha256':sha(directory/'result.tar.gz')})
                return
            except urllib.error.HTTPError as error:
                if error.code in {401,409}: raise RuntimeError('Late result fenced; archive retained for inspection') from error
            except OSError: pass
            stopping.wait(10)
    except Exception as error:
        atomic_json(directory/'interrupted.json',{'at':time.time(),'error':str(error)})
        print(f"Runner job {job['id']}: {error}",flush=True)
    finally:
        heartbeat_done.set()
        monitor.join(timeout=2)
        if process and process.poll() is None:
            try: os.killpg(process.pid,signal.SIGTERM)
            except ProcessLookupError: pass
            try: process.wait(timeout=20)
            except subprocess.TimeoutExpired:
                try: os.killpg(process.pid,signal.SIGKILL)
                except ProcessLookupError: pass
                process.wait()


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--coordinator',default=os.environ.get('FACTORY_COORDINATOR'))
    parser.add_argument('--token-file',type=Path,default=Path(os.environ.get('FACTORY_TOKEN_FILE','/run/secrets/runner_token')))
    parser.add_argument('--name',default=os.environ.get('RUNNER_NAME','lan-runner'))
    parser.add_argument('--slots',type=int,default=int(os.environ.get('RUNNER_SLOTS','2')))
    parser.add_argument('--kind',choices=['match','commit'],default=os.environ.get('RUNNER_KIND','match'))
    parser.add_argument('--state',type=Path,default=Path('/state'))
    parser.add_argument('--inputs',type=Path,default=Path('/inputs'))
    parser.add_argument('--ca',default=os.environ.get('RUNNER_CA'))
    args=parser.parse_args()
    if not args.coordinator or not 1<=args.slots<=32: parser.error('Set coordinator URL and 1–32 slots')
    args.state=args.state.resolve(); args.inputs=args.inputs.resolve()
    args.state.mkdir(parents=True,exist_ok=True)
    lock=(args.state/'runner.lock').open('a+')
    fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
    stopping=threading.Event()
    for sig in (signal.SIGTERM,signal.SIGINT): signal.signal(sig,lambda *_:stopping.set())
    from harness.runner_protocol import EXPECTED_DOL
    import hashlib
    if hashlib.sha1((args.inputs/'main.dol').read_bytes()).hexdigest()!=EXPECTED_DOL:
        parser.error('Runner needs the original GVJE08 main.dol in /inputs')
    if args.kind=='match':
        subprocess.run(['codex','login','status'],check=True)
    client=Client(args.coordinator,args.token_file,args.ca)
    from harness.storage_health import storage_health
    last_storage_reason = None
    next_cleanup = 0
    cleanup_thread = None
    def cleanup():
        from harness.runner_housekeeping import prune_delivered
        try:
            cleaned=prune_delivered(args.state)
            if cleaned:print(f'Runner storage: reclaimed {cleaned} acknowledged job workspaces; results retained',flush=True)
        except OSError as error:
            print(f'Runner cleanup deferred: {error}',flush=True)
    with ThreadPoolExecutor(max_workers=32) as pool:
        futures=[]
        for assignment in sorted((args.state/'jobs').glob('*/assignment.json')):
            if not (assignment.parent/'delivered.json').exists() and not (assignment.parent/'interrupted.json').exists():
                futures.append(pool.submit(execute,client,json.loads(assignment.read_text()),assignment.parent,args,stopping))
        while not stopping.is_set():
            futures=[f for f in futures if not f.done()]
            try:
                if time.monotonic() >= next_cleanup and (cleanup_thread is None or not cleanup_thread.is_alive()):
                    # Deleting large old checkouts must not block registration,
                    # capacity updates or keepalive polling.
                    cleanup_thread=threading.Thread(target=cleanup,daemon=True)
                    cleanup_thread.start()
                    next_cleanup=time.monotonic()+3600
                # Poll while busy/paused too, so machine limits can change live.
                # The broker grants work only below this machine's current limit.
                response=client.request('/v1/poll',{'runner':args.name,'capacity':args.slots,
                                                  'kind':args.kind,'running':len(futures),
                                                  'storage':storage_health(args.state)})
                reason = response.get('storage_pause')
                if reason != last_storage_reason:
                    print('Runner storage: '+(reason or 'headroom restored; accepting work'), flush=True)
                    last_storage_reason = reason
                if response['protocol']!=PROTOCOL: raise ValueError('Coordinator protocol differs')
                job=response['job']
                if job:
                    futures.append(pool.submit(execute,client,job,args.state/'jobs'/job['id'],args,stopping))
            except (OSError,ValueError) as error:
                print(f'Runner connection: {error}; retrying',flush=True)
            stopping.wait(5)


if __name__=='__main__': main()
