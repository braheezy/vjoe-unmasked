"""Reclaim reproducible inputs only after a durable acknowledged result exists."""
import json
from pathlib import Path
import shutil
import time

from harness.runner_protocol import sha


def prune_delivered(state, *, now=None, retention_seconds=86400, max_jobs=20):
    cutoff=(time.time() if now is None else now)-retention_seconds
    cleaned=0
    for directory in (Path(state)/'jobs').glob('*'):
        if directory.is_symlink() or not directory.is_dir():continue
        marker=directory/'delivered.json';result=directory/'result.tar.gz'
        targets=[directory/name for name in ('work','package','input.tar.gz')]
        if not any(p.exists() for p in targets):continue
        try:
            if marker.is_symlink() or result.is_symlink() or marker.stat().st_mtime>cutoff:continue
            receipt=json.loads(marker.read_text())
            if receipt.get('sha256')!=sha(result):continue
        except (OSError,ValueError):continue
        for path in targets:
            if path.is_symlink():continue
            if path.is_dir():shutil.rmtree(path)
            elif path.is_file():path.unlink()
        cleaned+=1
        if cleaned >= max_jobs:break
    return cleaned
