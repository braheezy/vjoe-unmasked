"""Bounded, content-addressed snapshots of the user's local SDK donor checkout."""
from __future__ import annotations

import hashlib
import json
from pathlib import Path
import re
import tempfile

from tools.decomp_progress import atomic_json


def digest(data):
    return hashlib.sha256(data).hexdigest()


def donor_units(root):
    config = json.loads((root / 'config/GVJE08/compiler.json').read_text())
    return sorted(unit for unit, profile in config.get('units', {}).items()
                  if unit.startswith('dolphin/') and config.get('profiles', {}).get(profile, {}).get('compiler') == 'mwcc')


def describe(root, *, local_checkout=True):
    metadata = dict(name='MKDD', units=donor_units(root))
    # The guest only knows destination units. The checkout lives on the host;
    # resolving ../mkdd from /work would advertise the nonexistent /mkdd.
    if not local_checkout:
        return metadata
    source = root.parent / 'mkdd'
    return dict(metadata, path=str(source), available=(source / 'libs/dolphin').is_dir())


def snapshot(root):
    source = root.parent / 'mkdd'
    if not (source / 'libs/dolphin').is_dir():
        raise ValueError(f'MKDD checkout not found at {source}')
    files = {}
    for name in ('include', 'libs/dolphin', 'libs/PowerPC_EABI_Support/include'):
        directory = source / name
        if not directory.is_dir():
            raise ValueError(f'MKDD is missing {name}')
        for path in directory.rglob('*'):
            if path.is_symlink():
                raise ValueError(f'Donor snapshots require regular files: {path}')
            if path.is_file() and path.suffix in {'.c', '.h', '.inc'}:
                if not path.resolve().is_relative_to(source.resolve()):
                    raise ValueError('Donor file escapes checkout')
                files[path.relative_to(source).as_posix()] = path.read_bytes()
    license_path = source / 'LICENSE'
    if license_path.is_symlink() or not license_path.resolve().is_relative_to(source.resolve()):
        raise ValueError('Donor license escapes checkout')
    files['LICENSE'] = license_path.read_bytes()
    if sum(map(len, files.values())) > 30_000_000:
        raise ValueError('SDK donor snapshot exceeds 30 MB')
    hashes = {name: digest(data) for name, data in sorted(files.items())}
    identity = digest(json.dumps(hashes, sort_keys=True).encode())
    parent = root / 'scratch/donor-snapshots'
    parent.mkdir(parents=True, exist_ok=True)
    destination = parent / identity
    if not destination.exists():
        with tempfile.TemporaryDirectory(dir=parent) as temporary:
            staged = Path(temporary) / 'snapshot'
            staged.mkdir()
            for name, data in files.items():
                path = staged / name
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(data)
            atomic_json(staged / 'snapshot.json', dict(id=identity, donor='mkdd', source=str(source), files=hashes))
            try:
                staged.rename(destination)
            except FileExistsError:
                pass
    return identity


def verified_snapshot(root, identity):
    if not isinstance(identity, str) or not re.fullmatch('[a-f0-9]{64}', identity):
        raise ValueError('Invalid donor snapshot')
    path = root / 'scratch/donor-snapshots' / identity
    if path.is_symlink():
        raise ValueError('Donor snapshot cannot be a symlink')
    manifest = json.loads((path / 'snapshot.json').read_text())
    hashes = manifest['files']
    if digest(json.dumps(hashes, sort_keys=True).encode()) != identity:
        raise ValueError('Donor snapshot manifest changed')
    for name, expected in hashes.items():
        candidate = path / name
        if candidate.is_symlink() or not candidate.resolve().is_relative_to(path.resolve()):
            raise ValueError('Donor snapshot path escapes its directory')
        if digest(candidate.read_bytes()) != expected:
            raise ValueError(f'Donor snapshot changed: {name}')
    return path, manifest
