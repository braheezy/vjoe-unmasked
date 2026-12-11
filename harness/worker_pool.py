"""Machine capacity is shared across batches; batch budgets remain independent."""
from __future__ import annotations

from pathlib import Path
import json

MAX_MATCHING = 256


def local_capacity(root: Path, default: int = 2) -> int:
    path = root / 'build/GVJE08/harness/worker-pool.json'
    if not path.exists():
        return default
    value = json.loads(path.read_text())['local_workers']
    if isinstance(value, bool) or not isinstance(value, int) or not 0 <= value <= 4:
        raise ValueError('Invalid Lima worker capacity')
    return value


def capacity(root: Path, *, local_default: int, remote_limit: int,
             shared: bool = False, runners: list | None = None) -> tuple[int, int]:
    local = local_capacity(root, local_default) if shared else local_default
    if remote_limit == 0 and not shared:
        return local, 0
    if runners is None:
        from harness.runner_broker import describe
        runners = describe(root)['runners']
    remote = sum(r.get('effective_capacity', r['capacity']) for r in runners
                 if r['online'] and r['kind'] == 'match')
    if not shared and remote_limit >= 0:
        remote = min(remote, remote_limit)
    return local, min(remote, MAX_MATCHING - local)
