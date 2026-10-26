#!/usr/bin/env python3
"""Host helpers for optional LAN runners; never stage, commit, or restart a batch."""
import argparse
import hashlib
import os
from pathlib import Path
import re
import shlex
import subprocess
import sys

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT))
from tools.vm import ssh_config

TOKEN='/work/build/GVJE08/harness/remote/runner.token'


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('action',choices=['prepare','serve','tunnel','status','export','collect'])
    parser.add_argument('--vm',default='vjoe-factory')
    parser.add_argument('--bind',default='127.0.0.1',help='Host interface for tunnel; use your LAN IP to allow a second machine')
    parser.add_argument('--port',type=int,default=8766)
    parser.add_argument('--job')
    parser.add_argument('--author-name')
    parser.add_argument('--author-email')
    args=parser.parse_args()
    if not 1<=args.port<=65535: parser.error('Invalid port')
    ssh=['ssh','-F',str(ssh_config(args.vm,require_running=True)),
         '-o','BatchMode=yes','-o','ServerAliveInterval=15','-o','ServerAliveCountMax=3']
    destination='lima-'+args.vm
    def remote(command,**kwargs):
        return subprocess.run(ssh+[destination,'cd /work && '+shlex.join(command)],check=True,**kwargs)
    broker=['python3','-m','harness.runner_broker']
    local=ROOT/'runner-local'
    if args.action=='prepare':
        remote(broker+['--token-file',TOKEN,'--create-token'])
        local.mkdir(exist_ok=True,mode=0o700)
        local.chmod(0o700)
        token=remote(['cat',TOKEN],capture_output=True).stdout
        with os.fdopen(os.open(local/'runner.token',os.O_WRONLY|os.O_CREAT|os.O_TRUNC,0o600),'wb') as stream:
            stream.write(token)
        (local/'runner.token').chmod(0o600)
        (local/'inputs').mkdir(exist_ok=True)
        data=remote(['cat','out/P-GVJE/sys/main.dol'],capture_output=True).stdout
        if hashlib.sha1(data).hexdigest()!='d146bb1d3ee33a3350a5c22117f64b65cd19296d':
            raise ValueError('Original DOL checksum mismatch')
        (local/'inputs/main.dol').write_bytes(data)
        print('Prepared runner-local/runner.token and runner-local/inputs/main.dol. Copy privately to the second machine.')
    elif args.action=='serve':
        remote(broker+['--token-file',TOKEN,'--port',str(args.port)])
    elif args.action=='tunnel':
        if not re.fullmatch(r'[a-zA-Z0-9.:-]+',args.bind): parser.error('Invalid bind address')
        subprocess.run(ssh+['-N','-o','ExitOnForwardFailure=yes','-L',
            f'{args.bind}:{args.port}:127.0.0.1:{args.port}',destination],check=True)
    elif args.action=='status':
        remote(broker+['--status'])
    elif args.action=='export':
        if not args.author_name or not args.author_email:
            parser.error('Supply --author-name and --author-email explicitly')
        remote(['python3','-m','harness.runner_commits','--author-name',args.author_name,'--author-email',args.author_email])
    elif args.action=='collect':
        if not args.job or not re.fullmatch('[a-f0-9]{32}',args.job): parser.error('Supply --job ID')
        remote(broker+['--collect',args.job,'--output','/work/runner-local/exports/'+args.job])


if __name__=='__main__':
    try: main()
    except (ValueError,OSError,subprocess.CalledProcessError) as error:
        raise SystemExit(f'factory-runner: {error}')
