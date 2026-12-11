"""Bounded, content-addressed snapshots of the user's local SDK donor checkout."""
from __future__ import annotations

import hashlib
import json
from pathlib import Path
import re
import tempfile

from tools.decomp_progress import atomic_json

DONORS = {
    'mkdd': dict(name='MKDD', source='libs/dolphin',
                 includes=['include', 'libs/PowerPC_EABI_Support/include']),
    'tww': dict(name='Wind Waker', source='src/dolphin', includes=[
        'include', 'src/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include',
        'src/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common_Embedded/Math/Include',
        'src/PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Include',
        'src/PowerPC_EABI_Support/MSL/MSL_C++/MSL_Common/Include',
        'src/PowerPC_EABI_Support/Runtime/Inc']),
}


def checkout(root, donor):
    source = root.parent / donor
    # Older TWW checkouts contain only a few SDK libraries. Prefer the complete,
    # pinned research snapshot in that case; never mix headers between revisions.
    libraries = ('ai', 'ar', 'base', 'card', 'db', 'dsp', 'dvd', 'exi', 'gx', 'mtx', 'os', 'pad', 'si', 'vi')
    if donor == 'tww' and not all((source / DONORS[donor]['source'] / name).is_dir() for name in libraries):
        research = root / 'scratch/tww-sdk-comparison/upstream'
        if (research / DONORS[donor]['source']).is_dir():
            return research
    return source


def compile_flags(donor, path, settings, source):
    """Donor discovery uses that donor's release settings, not target overrides."""
    from harness.runtime_donors import RUNTIME_ROOTS, runtime_flags
    if source.is_relative_to(path/RUNTIME_ROOTS[donor]):
        return runtime_flags(donor,path,source)
    if donor == 'mkdd':
        flags = [*settings['flags'], '-DBUILD_VERSION=1', '-DVERSION_Release_eu', '-DMATCHING=1']
    elif donor == 'tww':
        flags = ['-c', '-nodefaults', '-proc', 'gekko', '-align', 'powerpc', '-enum', 'int',
                 '-fp', 'hardware', '-Cpp_exceptions', 'off', '-inline', 'auto',
                 '-pragma', 'cats off', '-pragma', 'warn_notinlined off', '-maxerrors', '1',
                 '-nosyspath', '-RTTI', 'off', '-fp_contract', 'on', '-str', 'reuse',
                 '-multibyte', '-DVERSION=2', '-DNDEBUG=1',
                 '-O3,p' if source.name == 'EXIBios.c' else '-O4,p']
        if source.parent.name != 'exi':
            flags += ['-fp_contract', 'off']
        if source.name == 'GXInit.c':
            flags += ['-opt', 'nopeephole']
        flags += ['-i', str(path / 'src')]
    else:
        raise ValueError('Unknown SDK donor')
    for directory in DONORS[donor]['includes']:
        flags += ['-i', str(path / directory)]
    return flags


def source_files(path, donor, family='sdk'):
    if family == 'runtime':
        from harness.runtime_donors import runtime_sources
        yield from runtime_sources(path,donor)
        return
    excluded = {'ip', 'eth', 'gd', 'lg', 'hio', 'odenotstub', 'amcstubs', 'gba'}
    for source in sorted((path / DONORS[donor]['source']).glob('*/*.c')):
        if source.parent.name in excluded or not source.stat().st_size:
            continue
        if donor == 'tww' and source.name in {'i2c.c', 'initphilips.c', 'gpioexi.c', 'GXDraw.c'}:
            continue
        yield source


def assembly_helpers(donor, source, name):
    if donor == 'tww' and source == 'src/dolphin/gx/GXTransform.c':
        return {'GXLoadPosMtxImm': ['WriteMTXPS4x3'],
                'GXLoadNrmMtxImm': ['WriteMTXPS3x3'],
                'GXLoadTexMtxImm': ['WriteMTXPS4x3', 'WriteMTXPS4x2']}.get(name, [])
    return []


def digest(data):
    return hashlib.sha256(data).hexdigest()


def discovery_units(root):
    """SDK ownership establishes discovery scope, independently of compiler admission."""
    return sorted(line[:-1] for line in (root/'config/GVJE08/splits.txt').read_text().splitlines()
                  if line.startswith(('dolphin/','runtime/')) and line.endswith(':'))


def donor_units(root):
    config = json.loads((root / 'config/GVJE08/compiler.json').read_text())
    return sorted(unit for unit, profile in config.get('units', {}).items()
                  if unit.startswith(('dolphin/','runtime/')) and config.get('profiles', {}).get(profile, {}).get('compiler') == 'mwcc')


def describe(root, *, local_checkout=True):
    metadata = dict(name='MKDD + Wind Waker', units=donor_units(root), discovery_units=discovery_units(root))
    # The guest only knows destination units. The checkout lives on the host;
    # resolving ../mkdd from /work would advertise the nonexistent /mkdd.
    if not local_checkout:
        return metadata
    projects = [dict(id=key, name=value['name'], path=str(checkout(root, key)),
                     available=(checkout(root, key) / value['source']).is_dir())
                for key, value in DONORS.items()]
    return dict(metadata, projects=projects, available=any(p['available'] for p in projects))


def snapshot(root, donor='mkdd', family='sdk'):
    definition = DONORS[donor]
    source = checkout(root, donor)
    if not (source / definition['source']).is_dir():
        raise ValueError(f'{definition["name"]} checkout not found at {source}')
    files = {}
    from harness.runtime_donors import RUNTIME_ROOTS
    for name in [RUNTIME_ROOTS[donor] if family=='runtime' else definition['source'], *definition['includes']]:
        directory = source / name
        if not directory.is_dir():
            raise ValueError(f'{definition["name"]} is missing {name}')
        for path in directory.rglob('*'):
            if path.is_symlink():
                raise ValueError(f'Donor snapshots require regular files: {path}')
            if path.is_file() and path.suffix in {'.c', '.h', '.inc', '.cp', '.cpp'}:
                if not path.resolve().is_relative_to(source.resolve()):
                    raise ValueError('Donor file escapes checkout')
                files[path.relative_to(source).as_posix()] = path.read_bytes()
    license_path = source / 'LICENSE'
    if license_path.is_symlink() or not license_path.resolve().is_relative_to(source.resolve()):
        raise ValueError('Donor license escapes checkout')
    files['LICENSE'] = license_path.read_bytes()
    # Keep build configuration and the pinned archive revision with the source.
    for name in ('configure.py', '.sdk-donor-revision.json'):
        path = source / name
        if path.is_file() and not path.is_symlink():
            files[name] = path.read_bytes()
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
            atomic_json(staged / 'snapshot.json', dict(id=identity, donor=donor, source=str(source), files=hashes))
            try:
                staged.rename(destination)
            except FileExistsError:
                pass
    return identity


def snapshots(root, family='sdk'):
    selected = {p['id']: snapshot(root, p['id'],family) for p in describe(root)['projects'] if p['available']}
    if not selected:
        raise ValueError('No SDK donor checkout found. Use ../mkdd and/or ../tww.')
    return selected


def verified_snapshot(root, identity):
    if not isinstance(identity, str) or not re.fullmatch('[a-f0-9]{64}', identity):
        raise ValueError('Invalid donor snapshot')
    path = root / 'scratch/donor-snapshots' / identity
    if path.is_symlink():
        raise ValueError('Donor snapshot cannot be a symlink')
    manifest = json.loads((path / 'snapshot.json').read_text())
    if manifest.get('donor') not in DONORS:
        raise ValueError('Unknown SDK donor snapshot')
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
