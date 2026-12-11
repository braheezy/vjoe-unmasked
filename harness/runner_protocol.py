"""Portable source snapshots and bounded archives for LAN runners (protocol 1)."""
from __future__ import annotations

import hashlib
import json
import shutil
import subprocess
import tarfile
import tempfile
from pathlib import Path, PurePosixPath

PROTOCOL = 1
MAX_ARCHIVE = 512 * 1024 * 1024
MAX_EXPANDED = 2 * 1024 * 1024 * 1024
EXPECTED_DOL = 'd146bb1d3ee33a3350a5c22117f64b65cd19296d'


def sha(path):
    digest = hashlib.sha256()
    with Path(path).open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(chunk)
    return digest.hexdigest()


def git(root, *args, **kwargs):
    return subprocess.check_output(['git', *args], cwd=root, **kwargs)


def unpack(archive, destination):
    """Only regular files/directories; never links, devices or escaping paths."""
    destination = Path(destination)
    destination.mkdir(parents=True, exist_ok=True)
    with tarfile.open(archive, 'r:gz') as tar:
        total, seen = 0, set()
        for member in tar:
            path = PurePosixPath(member.name)
            if (path.is_absolute() or '..' in path.parts or '\\' in member.name
                    or not path.parts or member.name in seen
                    or not (member.isfile() or member.isdir())):
                raise ValueError('Unsafe runner archive member')
            seen.add(member.name)
            total += member.size
            if total > MAX_EXPANDED or len(seen) > 100000:
                raise ValueError('Runner archive exceeds extraction limits')
            target = destination.joinpath(*path.parts)
            if not target.resolve().is_relative_to(destination.resolve()):
                raise ValueError('Runner archive escapes destination')
            if member.isdir():
                target.mkdir(parents=True, exist_ok=True)
            else:
                target.parent.mkdir(parents=True, exist_ok=True)
                with tar.extractfile(member) as source, target.open('wb') as output:
                    shutil.copyfileobj(source, output)
                target.chmod(0o755 if member.mode & 0o111 else 0o644)


def pack(directory, archive):
    archive=Path(archive)
    temporary=archive.with_name(archive.name+'.packing')
    try:
        with tarfile.open(temporary, 'w:gz', compresslevel=1) as tar:
            for path in sorted(Path(directory).rglob('*')):
                if path.is_symlink():
                    raise ValueError(f'Runner archive contains a symlink: {path}')
                if path.is_file():
                    tar.add(path, arcname=path.relative_to(directory).as_posix(), recursive=False)
        if temporary.stat().st_size > MAX_ARCHIVE:
            raise ValueError('Runner archive exceeds transfer limit')
        temporary.replace(archive)
    finally:
        temporary.unlink(missing_ok=True)


def snapshot(root, destination, job):
    """Caller holds source lock. Git objects/index/history are only read here."""
    destination.mkdir(parents=True)
    head = git(root, 'rev-parse', 'HEAD').decode().strip()
    git(root, 'bundle', 'create', str(destination/'repository.bundle'), 'HEAD')
    names = git(root, 'ls-files', '-z', '--cached', '--others', '--exclude-standard').split(b'\0')
    files = []
    task_unit = (job.get('task') or {}).get('unit')
    for raw in sorted(set(names)):
        if not raw:
            continue
        name = raw.decode()
        path = PurePosixPath(name)
        # Exclude private/generated paths from the working-tree overlay.
        # The Git bundle still carries history: enrolled machines are trusted.
        if any(part.startswith('.env') and part != '.env.example' for part in path.parts):
            continue
        if path.parts[0] in {'.git', 'build', 'out', 'orig', 'scratch', 'commit-plans',
                              'runner-local', '.env', '.aws', '.ssh'} or name.endswith('.iso'):
            continue
        if path.parts[0] == '.codex' and path.parts[1:2] != ('agents',):
            continue
        # Each job needs its unit's original assembly, not thousands of other
        # functions' scaffold files. Shared sources, headers and config remain.
        if task_unit and path.parts[:2] == ('asm', 'nonmatchings'):
            if path.parent.as_posix() != 'asm/nonmatchings/' + task_unit:
                continue
        if path.parts[:2] == ('research', 'regions') and 'artifacts' in path.parts:
            continue
        source = root/name
        if not source.exists():
            continue
        if source.is_symlink() or not source.resolve().is_relative_to(root.resolve()):
            raise ValueError(f'Snapshot needs a regular project file: {name}')
        target = destination/'project'/name
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
        files.append(name)
    if git(root, 'rev-parse', 'HEAD').decode().strip() != head:
        raise ValueError('HEAD changed during runner snapshot; retry after Git activity finishes')
    (destination/'job.json').write_text(json.dumps({**job, 'protocol': PROTOCOL,
        'head': head, 'files': files}, indent=2)+'\n')


def checkout(package, root):
    """Create an independent clone; never mount or reuse the coordinator .git."""
    job = json.loads((package/'job.json').read_text())
    if job['protocol'] != PROTOCOL:
        raise ValueError('Unsupported runner protocol')
    subprocess.run(['git', 'clone', '--no-checkout', str(package/'repository.bundle'), str(root)], check=True)
    git(root, 'checkout', '--detach', job['head'])
    allowed = set(job['files'])
    for raw in git(root, 'ls-files', '-z').split(b'\0'):
        if raw and raw.decode() not in allowed:
            (root/raw.decode()).unlink(missing_ok=True)
    shutil.copytree(package/'project', root, dirs_exist_ok=True)
    return job


def provision(root, inputs, cache):
    """Private game input, job-local compiler configs, shared immutable downloads."""
    dol = inputs/'main.dol'
    if not dol.is_file() or hashlib.sha1(dol.read_bytes()).hexdigest() != EXPECTED_DOL:
        raise ValueError('Provision the original GVJE08 main.dol in the runner inputs directory')
    target = root/'out/P-GVJE/sys/main.dol'
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(dol, target)
    for name in ('native-tools', 'tools/compilers'):
        source = inputs/name
        if not source.exists():
            source = cache/name
        if source.exists():
            shutil.copytree(source, root/'build'/name, dirs_exist_ok=True)


def short_compiler_directory(root, state):
    """ProDG NgcAs crashes when its physical executable path is too long.

    Keep mutable compiler configurations job-private; do not share the tool cache.
    Older job provisioners follow this directory symlink when copying tools.
    """
    target = root/'build/tools/compilers'
    target.parent.mkdir(parents=True, exist_ok=True)
    if target.exists() or target.is_symlink():
        return target.resolve()
    parent = state/'t'
    parent.mkdir(parents=True, exist_ok=True)
    directory = Path(tempfile.mkdtemp(prefix='c-',dir=parent))
    if len(str(directory/'ProDG/3.9.3/NgcAs.exe')) >= 80:
        directory.rmdir()
        raise ValueError('Runner state path is too long for the ProDG assembler; use /state')
    target.symlink_to(directory, target_is_directory=True)
    return directory


def compiler_probe(root, unit, function="factory_runner_compiler_probe"):
    """Require a real object before spending an agent turn on a new runner job."""
    from tools.compiler_config import compiler_settings
    from tools.relink import compile_c_function, read_elf_section_data
    settings = compiler_settings(unit, function=function)
    directory = root/'scratch/runner-preflight'
    directory.mkdir(parents=True, exist_ok=True)
    source = directory/'probe.c'
    if not function.isascii() or not function.isidentifier():
        raise ValueError('Invalid function name for runner compiler probe')
    source.write_text(f'int {function}(int value) {{ return value + 1; }}\n')
    output = directory/'probe.o'
    compile_c_function(Path('build/native-tools/wibo'),Path('build/tools/compilers'),
        source,function,settings['version'],output,
        unit=unit,compiler=settings['compiler'])
    if not output.is_file() or not read_elf_section_data(output,'.text'):
        raise ValueError('Runner compiler preflight produced no executable code')
