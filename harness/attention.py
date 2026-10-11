"""Derive dashboard attention from saved attempts without changing queue state."""
from pathlib import Path
import re

from harness.experiments import attempt_history, read_json


def legacy_attempt_kinds(root: Path, targets: set[tuple[str, str]]) -> dict:
    """Old receipts lacked an origin; recover it from coordinator dispatch logs."""
    kinds = {}
    dispatch = re.compile(r'Running (\S+) in [^\s]+?-attempt(\d+)(?=Running|\s|$)')
    wanted = {f'{unit}/{name}': (unit, name) for unit, name in targets}
    for path in (root / 'build/GVJE08/harness/dashboard/runs').glob('*/run.json'):
        record = read_json(path)
        kind = {'factory':'factory', 'focused':'dedicated', 'submission':'submission'}.get(record.get('kind'))
        if kind is None:
            continue
        try:
            with path.with_name('output.log').open(errors='replace') as log:
                for line in log:
                    for match in dispatch.finditer(line):
                        if match[1] in wanted:
                            kinds[(*wanted[match[1]], int(match[2]))] = kind
        except OSError:
            continue
    return kinds


def attention_summary(history: list[dict], *, unit: str, name: str, legacy: dict,
                      registered: bool = False, best_mismatched_bytes=None) -> dict:
    normal = dedicated = infrastructure = 0
    for attempt in history:
        kind = attempt.get('attempt_kind') or ('dedicated' if attempt.get('shared_session') else
                                               legacy.get((unit, name, attempt['attempt'])))
        if kind == 'factory':
            normal += 1
        elif kind == 'dedicated':
            if attempt.get('failure_kind') == 'infrastructure':
                infrastructure += 1
            elif normal:
                dedicated += 1
    latest = history[-1] if history else {}
    matched = latest.get('status') == 'matched' and latest.get('byte_check') == 'MATCH'
    return dict(normal_attempts=normal, dedicated_attempts=dedicated,
                dedicated_infrastructure_failures=infrastructure,
                needs_deeper_work=bool(normal and dedicated >= 3 and not registered
                                      and not matched and best_mismatched_bytes != 0))


def attention_by_task(root: Path, ledger: dict, replacements) -> dict:
    targets = {key for key, row in ledger.items() if key not in replacements and row.get('attempts', 0) >= 4}
    if not targets:
        return {}
    histories = {key: attempt_history(root, *key) for key in targets}
    legacy = legacy_attempt_kinds(root, targets) if any(
        not a.get('attempt_kind') and not a.get('shared_session')
        for history in histories.values() for a in history) else {}
    return {key: attention_summary(history, unit=key[0], name=key[1], legacy=legacy,
                                  best_mismatched_bytes=ledger[key].get('best_mismatched_bytes'))
            for key, history in histories.items()}
