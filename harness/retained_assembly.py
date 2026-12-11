"""Explicit, reversible decisions to retain original assembly, never C coverage."""
import hashlib
import json
from pathlib import Path
from tools.decomp_progress import atomic_json


def registry_path(root):
    return Path(root) / 'config/GVJE08/retained_assembly.json'


def load(root):
    path = registry_path(root)
    return json.loads(path.read_text()) if path.exists() else {}


def assembly_path(root, unit, function):
    if not isinstance(unit, str) or not isinstance(function, str) or not unit or not function:
        raise ValueError('Unit and function are required')
    if Path(unit).is_absolute() or '..' in Path(unit).parts or '/' in function or '\\' in function or function in ('.', '..'):
        raise ValueError('Invalid function path')
    base = Path(root) / 'asm/nonmatchings'
    path = base / unit / (function + '.s')
    if not path.resolve().is_relative_to(base.resolve()):
        raise ValueError('Assembly listing must be inside the project')
    return path


def valid_record(root, unit, function, registry=None):
    record = (load(root) if registry is None else registry).get(unit, {}).get(function)
    if not record:
        return None
    path = assembly_path(root, unit, function)
    if path.is_file() and hashlib.sha256(path.read_bytes()).hexdigest() == record.get('assembly_sha256'):
        return record
    return None


def change(root, queue, *, unit, function, reason='', evidence='', reopen=False):
    """Caller holds the canonical source lock. Never alters source or attempt history."""
    from harness.decompctl import utc_now
    from harness.runtime_policy import assembly_only_reason
    from tools.function_manifest import load_function_replacements
    path = assembly_path(root, unit, function)
    if not path.is_file():
        raise ValueError('Original assembly listing is required')
    if any(r.unit == unit and r.name == function for r in load_function_replacements(Path(root)/'config/GVJE08/functions.json')):
        raise ValueError('This function already has a C replacement')
    registry = load(root)
    with queue.connection:
        queue.connection.execute('BEGIN IMMEDIATE')
        row = queue.connection.execute('SELECT * FROM tasks WHERE unit=? AND function=?',(unit,function)).fetchone()
        if row and (row['status'] in ('claimed','submitted') or row['focused_run_id']):
            raise ValueError('This function has active or submitted work; finish that work first')
        if reopen:
            if function not in registry.get(unit, {}):
                raise ValueError('This function has no retained-assembly decision')
            del registry[unit][function]
            if not registry[unit]: del registry[unit]
            status = 'blocked' if assembly_only_reason(unit,function) else 'ready'
        else:
            if not isinstance(reason,str) or not reason.strip() or not isinstance(evidence,str) or not evidence.strip():
                raise ValueError('A reason and supporting evidence are required')
            registry.setdefault(unit,{})[function] = dict(reason=reason.strip(),evidence=evidence.strip(),accepted_at=utc_now(),assembly_sha256=hashlib.sha256(path.read_bytes()).hexdigest())
            status = 'retained_asm'
        # Registry is the durable authority; sync reconciles a crash before the DB commit.
        atomic_json(registry_path(root),registry)
        if row:
            if assembly_only_reason(unit,function):
                queue.connection.execute("UPDATE tasks SET compiler='unclassified',version='' WHERE unit=? AND function=?",(unit,function))
            queue.connection.execute('UPDATE tasks SET status=?, owner=NULL, claimed_at=NULL, updated_at=? WHERE unit=? AND function=?',(status,utc_now(),unit,function))
    return {'message': 'Assembly decision reopened; original history preserved' if reopen else 'Accepted as retained assembly; C coverage is unchanged'}


def reconcile(queue, root):
    """Recover file/ledger interruptions before canonical work can be claimed."""
    from harness.decompctl import utc_now
    # Queue connections are opened for routine polling and publication. Hashing
    # the assembly listings on the shared mount must not monopolize SQLite's
    # single writer when all ledger entries already agree with the registry.
    registry = load(root)
    query = "SELECT unit,function,status FROM tasks WHERE status NOT IN ('claimed','submitted','integrated')"
    rows = queue.connection.execute(query).fetchall()
    if all(bool(valid_record(root, row['unit'], row['function'], registry))
           == (row['status'] == 'retained_asm') for row in rows):
        return
    # Re-read under the writer lock before repairing an actual discrepancy.
    with queue.connection:
        queue.connection.execute('BEGIN IMMEDIATE')
        registry = load(root)
        rows = queue.connection.execute("SELECT unit,function,status FROM tasks WHERE status NOT IN ('claimed','submitted','integrated')").fetchall()
        for row in rows:
            accepted = valid_record(root,row['unit'],row['function'],registry)
            if accepted and row['status'] != 'retained_asm':
                queue.connection.execute("UPDATE tasks SET status='retained_asm',updated_at=? WHERE unit=? AND function=?",(utc_now(),row['unit'],row['function']))
            elif not accepted and row['status'] == 'retained_asm':
                queue.connection.execute("UPDATE tasks SET status='blocked',last_failure=?,updated_at=? WHERE unit=? AND function=?",('Retained assembly decision needs review: listing changed or acceptance removed',utc_now(),row['unit'],row['function']))
