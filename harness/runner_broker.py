"""Persistent, authenticated pull transport. Only the coordinator assigns tasks."""
from __future__ import annotations

import argparse
import hashlib
import hmac
import json
import os
import re
import secrets
import shutil
import sqlite3
import ssl
import time
import uuid
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

from harness.runner_protocol import MAX_ARCHIVE, PROTOCOL, sha, unpack
from tools.decomp_progress import atomic_json

LEASE_SECONDS = 180


def home(root):
    return root/'build/GVJE08/harness/remote'


class Store:
    def __init__(self, root):
        self.root = root
        self.home = home(root)
        self.home.mkdir(parents=True, exist_ok=True)
        self.db = sqlite3.connect(self.home/'runners.sqlite3', timeout=30)
        self.db.row_factory = sqlite3.Row
        self.db.execute('PRAGMA busy_timeout=30000')
        self.db.executescript('''
          CREATE TABLE IF NOT EXISTS runners (
            id TEXT PRIMARY KEY, seen REAL NOT NULL, capacity INTEGER NOT NULL, kind TEXT NOT NULL);
          CREATE TABLE IF NOT EXISTS runner_limits (
            id TEXT PRIMARY KEY, capacity INTEGER NOT NULL);
          CREATE TABLE IF NOT EXISTS runner_storage (
            id TEXT PRIMARY KEY, health TEXT NOT NULL);
          CREATE TABLE IF NOT EXISTS jobs (
            id TEXT PRIMARY KEY, kind TEXT NOT NULL, state TEXT NOT NULL, created REAL NOT NULL,
            runner TEXT, lease TEXT, expires REAL, heartbeat REAL, input_sha TEXT NOT NULL,
            result_sha TEXT, message TEXT);
          CREATE TABLE IF NOT EXISTS admissions (
            job TEXT NOT NULL, id TEXT NOT NULL, request TEXT NOT NULL, response TEXT,
            created REAL NOT NULL, PRIMARY KEY(job,id));
        ''')

    def admission(self, identifier, lease, request):
        self.authorize_job(identifier, lease)
        if (not re.fullmatch('[a-f0-9]{32}', request.get('id', ''))
                or request.get('op') not in {'wait', 'failed'}):
            raise ValueError('Invalid agent admission request')
        serialized = json.dumps(request, sort_keys=True)
        with self.db:
            self.db.execute('INSERT OR IGNORE INTO admissions VALUES (?,?,?,NULL,?)',
                            (identifier, request['id'], serialized, time.time()))
        row = self.db.execute('SELECT * FROM admissions WHERE job=? AND id=?',
                              (identifier, request['id'])).fetchone()
        if row['request'] != serialized:
            raise ValueError('Admission request changed during retry')
        return json.loads(row['response']) if row['response'] else {'pending': True}

    def service_admission(self, identifier, cooldown):
        row = self.db.execute('SELECT * FROM admissions WHERE job=? AND response IS NULL ORDER BY created LIMIT 1',
                              (identifier,)).fetchone()
        if not row:
            return
        request = json.loads(row['request'])
        try:
            if request['op'] == 'wait':
                value = cooldown.wait()
            else:
                if request.get('kind') not in {'quota', 'rate_limit', 'provider_unavailable'}:
                    raise ValueError('Unknown provider failure')
                value = cooldown.failed(request['kind'], str(request['message'])[:1200], int(request['generation']))
            response = {'value': value}
        except (OSError, ValueError, KeyError) as error:
            response = {'error': str(error)}
        with self.db:
            self.db.execute('UPDATE admissions SET response=? WHERE job=? AND id=?',
                            (json.dumps(response), identifier, row['id']))

    def close(self):
        self.db.close()

    def enqueue(self, identifier, kind, archive):
        with self.db:
            self.db.execute('INSERT INTO jobs (id,kind,state,created,input_sha) VALUES (?,?,?,?,?)',
                            (identifier,kind,'queued',time.time(),sha(archive)))

    def get(self, identifier):
        row = self.db.execute('SELECT * FROM jobs WHERE id=?',(identifier,)).fetchone()
        if row is None:
            raise ValueError('Unknown runner job')
        return dict(row)

    def cancel(self, identifier, message):
        with self.db:
            self.db.execute("UPDATE jobs SET state='cancelled',message=? WHERE id=? AND state IN ('queued','leased')",
                            (message, identifier))

    def expire(self):
        # Expired attempts are fenced, never reassigned with the same lease.
        with self.db:
            self.db.execute("UPDATE jobs SET state='expired',message='Runner heartbeat expired; evidence retained on runner' WHERE state='leased' AND expires < ?",(time.time(),))

    def capacity(self, runner, default):
        row = self.db.execute('SELECT capacity FROM runner_limits WHERE id=?', (runner,)).fetchone()
        return row['capacity'] if row else default

    def poll(self, runner, capacity, kind, running=0, storage=None):
        self.expire()
        self.db.execute('BEGIN IMMEDIATE')
        try:
            self.db.execute('INSERT INTO runners VALUES (?,?,?,?) ON CONFLICT(id) DO UPDATE SET seen=excluded.seen,capacity=excluded.capacity,kind=excluded.kind',
                            (runner,time.time(),capacity,kind))
            capacity = self.capacity(runner, capacity)
            if storage is not None:
                self.db.execute('INSERT OR REPLACE INTO runner_storage VALUES (?,?)',
                                (runner,json.dumps(storage)))
                if not storage.get('ok', False):
                    capacity = 0
            active = self.db.execute("SELECT count(*) FROM jobs WHERE runner=? AND state='leased'",(runner,)).fetchone()[0]
            row = None if max(active, running) >= capacity else self.db.execute(
                "SELECT * FROM jobs WHERE state='queued' AND kind=? ORDER BY created LIMIT 1",(kind,)).fetchone()
            if row:
                self.db.execute("UPDATE jobs SET state='leased',runner=?,lease=?,expires=?,heartbeat=? WHERE id=?",
                    (runner,secrets.token_urlsafe(32),time.time()+LEASE_SECONDS,time.time(),row['id']))
            self.db.commit()
        except Exception:
            self.db.rollback()
            raise
        return self.get(row['id']) if row else None

    def authorize_job(self, identifier, lease, states=('leased',)):
        row = self.get(identifier)
        if (row['state'] not in states or not hmac.compare_digest(row['lease'] or '',lease)
                or (row['state']=='leased' and row['expires'] < time.time())):
            raise ValueError('Lease expired or cancelled; retain local results for inspection')
        return row

    def heartbeat(self, identifier, lease, message):
        self.db.execute('BEGIN IMMEDIATE')
        try:
            row = self.authorize_job(identifier,lease,('leased','returned','accepted'))
            self.db.execute('UPDATE jobs SET heartbeat=?,expires=?,message=? WHERE id=?',
                            (time.time(),time.time()+LEASE_SECONDS,message[:2000],identifier))
            self.db.execute('UPDATE runners SET seen=? WHERE id=?',(time.time(),row['runner']))
            self.db.commit()
        except Exception:
            self.db.rollback()
            raise
        return row['state']

    def accept_upload(self, identifier, lease, temporary):
        digest = sha(temporary)
        self.db.execute('BEGIN IMMEDIATE')
        try:
            row = self.authorize_job(identifier,lease,('leased','returned','accepted'))
            if row['state'] in {'returned','accepted'}:
                if row['result_sha'] != digest:
                    raise ValueError('Result already delivered with different contents')
            else:
                temporary.replace(self.home/'jobs'/identifier/'result.tar.gz')
                self.db.execute("UPDATE jobs SET state='returned',result_sha=? WHERE id=?",(digest,identifier))
            self.db.commit()
        except Exception:
            self.db.rollback()
            raise
        return digest


def describe(root):
    directory = home(root)
    if not (directory/'runners.sqlite3').exists():
        from harness.worker_pool import local_capacity
        return {'runners':[], 'jobs':[], 'local_workers':local_capacity(root)}
    with sqlite3.connect(f'file:{directory}/runners.sqlite3?mode=ro', uri=True, timeout=2) as db:
        db.row_factory=sqlite3.Row
        runners=[dict(r) for r in db.execute('SELECT * FROM runners ORDER BY id')]
        tables = {r[0] for r in db.execute("SELECT name FROM sqlite_master WHERE type='table'")}
        limits = dict(db.execute('SELECT id,capacity FROM runner_limits')) if 'runner_limits' in tables else {}
        health = dict(db.execute('SELECT id,health FROM runner_storage')) if 'runner_storage' in tables else {}
        jobs=[dict(r) for r in db.execute('SELECT id,kind,state,runner,heartbeat,message FROM jobs ORDER BY created DESC LIMIT 50')]
        active = dict(db.execute("SELECT runner,count(*) FROM jobs WHERE state='leased' AND expires>? GROUP BY runner", (time.time(),)))
    for runner in runners:
        runner['online']=time.time()-runner['seen'] < LEASE_SECONDS
        runner['active']=active.get(runner['id'], 0)
        runner['effective_capacity']=limits.get(runner['id'], runner['capacity'])
        runner['storage'] = json.loads(health[runner['id']]) if runner['id'] in health else None
        if runner['storage'] and not runner['storage'].get('ok', False):
            runner['effective_capacity'] = 0
    from harness.worker_pool import local_capacity
    from harness.machine_slots import activity
    reserved = activity(root)
    preparing = max(0, reserved['remote']-sum(r['active'] for r in runners if r['kind']=='match'))
    return {'runners':runners,'jobs':jobs,'local_workers':local_capacity(root),
            'reserved':reserved,'preparing_remote':preparing}


def collect(root, identifier, destination):
    if not re.fullmatch('[a-f0-9]{32}', identifier):
        raise ValueError('Invalid job identifier')
    store=Store(root)
    try:
        row=store.get(identifier)
        if row['kind']!='commit' or row['state'] not in {'returned','accepted'}:
            raise ValueError('Commit export has not returned yet')
        archive=store.home/'jobs'/identifier/'result.tar.gz'
        if sha(archive)!=row['result_sha']:
            raise ValueError('Result archive checksum mismatch')
        received=store.home/'jobs'/identifier/'collected'
        if not received.exists(): unpack(archive,received)
        record=json.loads((received/'result.json').read_text())
        if record.get('error'): raise ValueError(record['error'])
        if (record.get('job')!=identifier or record.get('kind')!='commit'
                or sha(received/'changes.bundle')!=record['bundle_sha256']):
            raise ValueError('Invalid commit export receipt')
        destination.mkdir(parents=True,exist_ok=True)
        for name in ('result.json','changes.bundle'):
            target=destination/name
            if target.exists() and sha(target)!=sha(received/name):
                raise ValueError(f'Export destination already contains different {name}')
            shutil.copyfile(received/name,target)
        with store.db:
            store.db.execute("UPDATE jobs SET state='accepted' WHERE id=?",(identifier,))
        print(f'Export saved to {destination}. Preview with tools/apply-factory-results.sh.')
    finally: store.close()


class Handler(BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass  # Authorization and lease tokens must never enter access logs.

    def do_GET(self):
        self.handle_request()

    def do_POST(self):
        self.handle_request()

    def reply(self, value, status=200):
        data=json.dumps(value).encode()
        self.send_response(status)
        self.send_header('Content-Type','application/json')
        self.send_header('Content-Length',str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def handle_request(self):
        self.connection.settimeout(120)
        supplied=self.headers.get('Authorization','').removeprefix('Bearer ')
        if not hmac.compare_digest(supplied,self.server.token):
            self.reply({'error':'Unauthorized'},401)
            return
        store=Store(self.server.root)
        temporary=None
        try:
            if self.command=='GET' and self.path=='/v1/status':
                self.reply(describe(self.server.root)); return
            match=re.fullmatch(r'/v1/jobs/([a-f0-9]{32})/(input|heartbeat|result|admission)',self.path)
            if match:
                identifier,action=match.groups()
                lease=self.headers.get('X-Runner-Lease','')
                store.authorize_job(identifier,lease,('leased','returned','accepted'))
                directory=store.home/'jobs'/identifier
                if action=='input' and self.command=='GET':
                    path=directory/'input.tar.gz'
                    self.send_response(200)
                    self.send_header('Content-Length',str(path.stat().st_size))
                    self.end_headers()
                    with path.open('rb') as stream: shutil.copyfileobj(stream,self.wfile)
                    return
                if action=='result' and self.command=='POST':
                    length=int(self.headers.get('Content-Length','-1'))
                    if not 0 < length <= MAX_ARCHIVE: raise ValueError('Invalid archive size')
                    temporary=directory/(uuid.uuid4().hex+'.upload')
                    with temporary.open('wb') as stream:
                        remaining=length
                        while remaining:
                            data=self.rfile.read(min(1024*1024,remaining))
                            if not data: raise ValueError('Incomplete upload')
                            stream.write(data); remaining-=len(data)
                    self.reply({'sha256':store.accept_upload(identifier,lease,temporary)}); return
            length=int(self.headers.get('Content-Length','0'))
            if not 0 < length <= 16384: raise ValueError('Invalid request size')
            body=json.loads(self.rfile.read(length))
            if self.command=='POST' and self.path=='/v1/poll':
                runner=body['runner']; capacity=int(body['capacity']); kind=body.get('kind','match')
                if not re.fullmatch(r'[a-zA-Z0-9_-]{1,80}',runner) or not 1<=capacity<=32 or kind not in {'match','commit'}:
                    raise ValueError('Invalid runner registration')
                running = body.get('running', 0)
                if isinstance(running, bool) or not isinstance(running, int) or not 0 <= running <= 32:
                    raise ValueError('Invalid runner occupancy')
                storage = body.get('storage')
                job = store.poll(runner, capacity, kind, running=running, storage=storage)
                self.reply({'protocol':PROTOCOL,'job':job,'capacity':store.capacity(runner, capacity),
                            'storage_pause':storage.get('reason', 'Insufficient storage')
                            if storage and not storage.get('ok', False) else None})
            elif match and action=='heartbeat' and self.command=='POST':
                self.reply({'state':store.heartbeat(identifier,lease,str(body.get('message','')))})
            elif match and action=='admission' and self.command=='POST':
                self.reply(store.admission(identifier, lease, body))
            else: self.reply({'error':'Unknown endpoint'},404)
        except (ValueError,KeyError,TypeError) as error:
            self.reply({'error':str(error)},409)
        except Exception:
            self.reply({'error':'Broker could not complete this request; retry'},503)
        finally:
            if temporary: temporary.unlink(missing_ok=True)
            store.close()


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[1])
    parser.add_argument('--host',default='127.0.0.1')
    parser.add_argument('--port',type=int,default=8766)
    parser.add_argument('--token-file',type=Path)
    parser.add_argument('--cert',type=Path)
    parser.add_argument('--key',type=Path)
    parser.add_argument('--create-token',action='store_true')
    parser.add_argument('--collect',metavar='JOB_ID')
    parser.add_argument('--output',type=Path)
    parser.add_argument('--status',action='store_true')
    args=parser.parse_args()
    if args.status:
        print(json.dumps(describe(args.root.resolve()),indent=2)); return
    if args.collect:
        if not args.output: parser.error('--collect requires --output')
        collect(args.root.resolve(),args.collect,args.output.resolve()); return
    if not args.token_file: parser.error('--token-file is required to serve or enroll')
    if args.create_token:
        args.token_file.parent.mkdir(parents=True,exist_ok=True)
        if args.token_file.exists():
            if len(args.token_file.read_text().strip())<32: parser.error('Existing enrollment token is invalid')
            print('Existing enrollment token retained'); return
        with os.fdopen(os.open(args.token_file,os.O_WRONLY|os.O_CREAT|os.O_EXCL,0o600),'w') as stream:
            stream.write(secrets.token_urlsafe(48)+'\n')
        print(f'Enrollment token saved to {args.token_file}'); return
    from harness.decompctl import in_build_vm
    if not in_build_vm(): parser.error('Run the broker beside the coordinator in the Linux build environment')
    server=ThreadingHTTPServer((args.host,args.port),Handler)
    server.root=args.root.resolve()
    server.token=args.token_file.read_text().strip()
    if len(server.token)<32: parser.error('Enrollment token must contain at least 32 characters')
    if args.cert:
        context=ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
        context.load_cert_chain(args.cert,args.key)
        server.socket=context.wrap_socket(server.socket,server_side=True)
    print(f'Runner broker listening on {args.host}:{args.port}',flush=True)
    server.serve_forever()


if __name__=='__main__': main()
