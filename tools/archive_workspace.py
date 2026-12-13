"""Stream GNU tar snapshots to private storage and verify them against the source."""
import hashlib
import os
from pathlib import Path
import subprocess


def sha256(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


def archive(root, paths, output):
    """Return only after a second source traversal matches every archived byte."""
    names = sorted(str(p.relative_to(root)) for p in paths)
    if not names or any('..' in Path(name).parts or name == '.' for name in names):
        raise ValueError('Expected paths strictly inside the archive root')
    if output.exists() or output.is_symlink():
        raise FileExistsError(output)
    inputs = b''.join(os.fsencode(name) + b'\0' for name in names)
    tar = ['tar', '--create', '--format=gnu', '--sort=name', '--null', '--files-from=-']
    partial = output.with_suffix('.partial')
    with partial.open('xb') as dest:
        subprocess.run(tar + ['-I', 'zstd -q -1 -T2'], cwd=root, input=inputs,
                       stdout=dest, check=True)
        os.fsync(dest.fileno())
    print('Checking', output.name, partial.stat().st_size, flush=True)
    # GNU tar's ordinary comparison doesn't catch newly created files. Compare
    # a deterministic second tar stream, including names, metadata and links.
    with subprocess.Popen(['zstd', '-qd', '-c', partial], stdout=subprocess.PIPE) as unpack:
        with subprocess.Popen(tar, cwd=root, stdin=subprocess.PIPE, stdout=subprocess.PIPE) as fresh:
            with subprocess.Popen(['cmp', '-', '/dev/fd/%d' % unpack.stdout.fileno()],
                                  stdin=fresh.stdout, pass_fds=(unpack.stdout.fileno(),)) as cmp:
                fresh.stdout.close()
                unpack.stdout.close()
                fresh.stdin.write(inputs)
                fresh.stdin.close()
                if cmp.wait() or fresh.wait() or unpack.wait():
                    raise ValueError(f'Archive mismatch or source changed: {partial}')
    digest = sha256(partial)
    partial.rename(output)
    with output.with_suffix('.sha256').open('x') as receipt:
        receipt.write(f'{digest}  {output.name}\n')
    print('Verified', output.name, digest, flush=True)

