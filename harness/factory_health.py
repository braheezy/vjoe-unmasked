"""Compact wall-clock factory health, independent of inventory polling."""
from collections import Counter
from datetime import datetime, timezone
import fcntl
import os
from pathlib import Path
from statistics import median
import time

from harness.dashboard_data import read_ledger
from harness.experiments import read_json
from tools.decomp_progress import atomic_json


def timestamp(value):
    try:
        parsed = datetime.fromisoformat(value)
        return parsed.replace(tzinfo=timezone.utc).timestamp() if parsed.tzinfo is None else parsed.timestamp()
    except (ValueError, TypeError, AttributeError):
        return None


def summarize(integrations, attempts, now):
    windows = {}
    for hours in (1, 6, 24):
        seconds = hours * 3600
        start = now - seconds
        rows = [r for r in attempts if start < r['at'] <= now]
        previous = [r for r in attempts if start-seconds < r['at'] <= start]
        landed = [at for at in integrations if start < at <= now]
        counts = Counter(r['outcome'] for r in rows)
        sizes = [r['size'] for r in rows if isinstance(r.get('size'), (int, float)) and r['size'] > 0]
        old_sizes = [r['size'] for r in previous if isinstance(r.get('size'), (int, float)) and r['size'] > 0]
        bins = []
        for index in range(12):
            left, right = start + index*seconds/12, start + (index+1)*seconds/12
            events = [r for r in rows if left < r['at'] <= right]
            kinds = Counter(r['outcome'] for r in events)
            count = sum(left < at <= right for at in landed)
            bins.append(dict(start=left, end=right, integrated=count, per_minute=count/(seconds/12/60),
                             attempts=len(events), infrastructure=kinds['infrastructure'], unmatched=kinds['unmatched']))
        windows[str(hours)] = dict(hours=hours, integrated=len(landed), per_minute=len(landed)/(hours*60),
            previous_per_minute=sum(start-seconds < at <= start for at in integrations)/(hours*60),
            attempts=len(rows), infrastructure=counts['infrastructure'], unmatched=counts['unmatched'],
            infrastructure_percent=100*counts['infrastructure']/len(rows) if rows else None,
            unmatched_percent=100*counts['unmatched']/len(rows) if rows else None,
            median_size=median(sizes) if sizes else None,
            previous_median_size=median(old_sizes) if old_sizes else None,
            estimated_attempt_times=sum(bool(r.get('estimated_time')) for r in rows), bins=bins)
    return dict(generated_at=datetime.fromtimestamp(now, timezone.utc).isoformat(), windows=windows,
                last_integration=datetime.fromtimestamp(max(integrations), timezone.utc).isoformat() if integrations else None)


def health_snapshot(root: Path):
    directory = root/'build/GVJE08/harness/dashboard'
    directory.mkdir(parents=True, exist_ok=True)
    path = directory/'factory-health.json'
    with (directory/'factory-health.lock').open('a+') as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        now = time.time()
        cached = read_json(path)
        if cached and now - (timestamp(cached.get('generated_at')) or 0) < 30:
            return cached
        ledger, _, _ = read_ledger(root)
        # Canonical integrated rows are published only after the full-game gate.
        # Initial inventory imports with zero attempts have no integration clock.
        integrations = [at for r in ledger.values() if r.get('status') == 'integrated'
                        and r.get('attempts', 0) > 0 and (at := timestamp(r.get('updated_at'))) is not None]
        index_path = directory/'factory-health-receipts.json'
        old = read_json(index_path)
        index, attempts = {}, {}
        aliases = read_json(root/'config/GVJE08/symbol_aliases.json')
        names = {}
        for unit, function in ledger:
            names.setdefault(function, []).append(unit)
        for base, dirs, files in os.walk(root/'build/GVJE08/harness/artifacts', followlinks=False):
            dirs[:] = [d for d in dirs if not d.endswith('.checkpoint')]
            for name in files:
                if not (name.startswith('attempt-') and name.endswith('.result.json')):
                    continue
                file = Path(base)/name
                try:
                    stat = file.stat()
                    identity = str(file.relative_to(root))
                    signature = [stat.st_mtime_ns, stat.st_size]
                    saved = old.get(identity, {})
                    if saved.get('signature') == signature:
                        row = saved['row']
                    else:
                        result = read_json(file)
                        if result.get('status') not in ('matched', 'blocked') or not result.get('function') or not result.get('unit'):
                            continue
                        at = timestamp(result.get('recorded_at'))
                        matched = result['status'] == 'matched' and result.get('byte_check') == 'MATCH'
                        row = dict(unit=result['unit'], function=result['function'], attempt=name.split('.')[0],
                            at=at if at is not None else stat.st_mtime, estimated_time=at is None,
                            size=result.get('function_size'), outcome='matched' if matched else
                            'infrastructure' if result.get('failure_kind') == 'infrastructure' else 'unmatched')
                    index[identity] = dict(signature=signature, row=row)
                    function, seen = row['function'], set()
                    while function in aliases and function not in seen:
                        seen.add(function); function = aliases[function]
                    unit = names[function][0] if len(names.get(function, [])) == 1 else row['unit']
                    key = unit, function, row['attempt']
                    row = {**row, 'size':row['size'] or ledger.get((unit,function), {}).get('size')}
                    if key not in attempts or file.parent.name == function:
                        attempts[key] = row
                except (OSError, ValueError, KeyError):
                    continue
        value = summarize(integrations, list(attempts.values()), now)
        value['pending_verification'] = sum(r['status'] == 'submitted' for r in ledger.values())
        atomic_json(index_path, index)
        atomic_json(path, value)
        return value
