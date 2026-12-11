"""Process-fenced matching reservations shared by concurrent batch sessions."""
from __future__ import annotations
from pathlib import Path
import os
import sqlite3
import time
import uuid

from harness.worker_pool import capacity


def identity(pid):
    try:
        path = Path(f'/proc/{pid}/stat')
        if Path('/proc').exists():
            fields = path.read_text().rsplit(')', 1)[1].split()
            return None if fields[0] == 'Z' else fields[19]
        os.kill(pid, 0)
        return str(pid)
    except (OSError, IndexError):
        return None


class Slots:
    def __init__(self, root):
        self.root = root
        self.client = uuid.uuid4().hex
        path = root/'build/GVJE08/harness/machine-slots.sqlite3'
        path.parent.mkdir(parents=True, exist_ok=True)
        self.db = sqlite3.connect(path, timeout=10)
        self.db.row_factory = sqlite3.Row
        self.db.execute('CREATE TABLE IF NOT EXISTS slots '
                        '(owner TEXT PRIMARY KEY, kind TEXT NOT NULL, pid INTEGER NOT NULL, identity TEXT NOT NULL)')

        self.db.execute('CREATE TABLE IF NOT EXISTS waiters '
                        '(client TEXT PRIMARY KEY, pid INTEGER NOT NULL, identity TEXT NOT NULL, '
                        'since REAL NOT NULL, seen REAL NOT NULL, local INTEGER NOT NULL, remote INTEGER NOT NULL)')

    def close(self):
        with self.db:
            self.db.execute('DELETE FROM waiters WHERE client=?',(self.client,))
        self.db.close()

    def acquire(self, owner, *, legacy_local=0, allowed_kinds=("local", "remote")):
        local, remote = capacity(self.root, local_default=2, remote_limit=-1, shared=True)
        self.db.execute('BEGIN IMMEDIATE')
        try:
            for row in self.db.execute('SELECT * FROM slots').fetchall():
                if identity(row['pid']) != row['identity']:
                    self.db.execute('DELETE FROM slots WHERE owner=?', (row['owner'],))
            now=time.time()
            for row in self.db.execute('SELECT * FROM waiters').fetchall():
                if now-row['seen']>30 or identity(row['pid'])!=row['identity']:
                    self.db.execute('DELETE FROM waiters WHERE client=?',(row['client'],))
            self.db.execute('INSERT INTO waiters VALUES (?,?,?,?,?,?,?) ON CONFLICT(client) '
                'DO UPDATE SET seen=excluded.seen,local=excluded.local,remote=excluded.remote',
                (self.client,os.getpid(),identity(os.getpid()),now,now,
                 int('local' in allowed_kinds),int('remote' in allowed_kinds)))
            counts = dict(self.db.execute('SELECT kind,count(*) FROM slots GROUP BY kind'))
            kind = ('local' if 'local' in allowed_kinds and counts.get('local', 0)+legacy_local < local else
                    'remote' if 'remote' in allowed_kinds and counts.get('remote', 0) < remote else None)
            if kind:
                first=self.db.execute('SELECT client FROM waiters WHERE '+kind+'=1 ORDER BY since,client LIMIT 1').fetchone()
                if first['client']!=self.client:
                    kind=None
            if kind:
                self.db.execute('DELETE FROM waiters WHERE client=?',(self.client,))
                self.db.execute('INSERT INTO slots VALUES (?,?,?,?)',
                                (owner, kind, os.getpid(), identity(os.getpid())))
            self.db.commit()
            return kind
        except BaseException:
            self.db.rollback()
            raise

    def release(self, owner):
        with self.db:
            self.db.execute('DELETE FROM slots WHERE owner=?', (owner,))


def activity(root):
    path = root/'build/GVJE08/harness/machine-slots.sqlite3'
    if not path.exists():
        return {'local':0,'remote':0}
    with sqlite3.connect(path.resolve().as_uri()+'?mode=ro',uri=True,timeout=2) as db:
        rows=db.execute('SELECT kind,pid,identity FROM slots').fetchall()
    return {kind:sum(k==kind and identity(pid)==token for k,pid,token in rows)
            for kind in ('local','remote')}
