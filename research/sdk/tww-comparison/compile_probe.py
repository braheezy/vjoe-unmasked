"""Compile pinned TWW release SDK sources in /work without changing the build.

Download the revision in provenance.json into scratch/tww-sdk-comparison/upstream.
Run with the VM's Python from /work. Outputs and logs stay in scratch.
"""
import hashlib
import json
from pathlib import Path
import subprocess
import time

BASE = Path('/work/scratch/tww-sdk-comparison')
SOURCE = BASE / 'upstream'
FLAGS = ['-nodefaults', '-proc', 'gekko', '-align', 'powerpc', '-enum', 'int',
         '-fp', 'hardware', '-Cpp_exceptions', 'off', '-inline', 'auto',
         '-pragma', 'cats off', '-pragma', 'warn_notinlined off', '-maxerrors', '1',
         '-nosyspath', '-RTTI', 'off', '-fp_contract', 'on', '-str', 'reuse',
         '-multibyte', '-DVERSION=2', '-DNDEBUG=1']
for directory in ['include', 'build/GZLE01/include', 'assets/GZLE01', 'src',
                  'src/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include',
                  'src/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common_Embedded/Math/Include',
                  'src/PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Include',
                  'src/PowerPC_EABI_Support/MSL/MSL_C++/MSL_Common/Include',
                  'src/PowerPC_EABI_Support/Runtime/Inc',
                  'src/PowerPC_EABI_Support/MetroTRK']:
    FLAGS += ['-i', str(SOURCE / directory)]

def main():
    started = time.monotonic()
    results = []
    for path in sorted((SOURCE / 'src/dolphin').glob('*/*.c')):
        # Exclude upstream debug-only VI/GX files and optional GBA/GD/HIO libraries.
        if path.parent.name in {'gba', 'gd', 'hio'} or path.name in {
                'i2c.c', 'initphilips.c', 'gpioexi.c', 'GXDraw.c'}:
            continue
        relative = path.relative_to(SOURCE / 'src')
        obj = BASE / 'objects' / relative.with_suffix('.o')
        obj.parent.mkdir(parents=True, exist_ok=True)
        flags = FLAGS + (['-O3,p'] if path.name == 'EXIBios.c' else ['-O4,p'])
        if path.parent.name != 'exi':
            flags += ['-fp_contract', 'off']
        if path.name == 'GXInit.c':
            flags += ['-opt', 'nopeephole']
        command = ['/work/build/native-tools/wibo',
                   '/work/build/tools/compilers/GC/1.2.5n/mwcceppc.exe',
                   *flags, '-c', str(path), '-o', str(obj)]
        obj.unlink(missing_ok=True)
        begin = time.monotonic()
        run = subprocess.run(command, cwd=SOURCE, stdout=subprocess.PIPE,
                             stderr=subprocess.STDOUT, text=True)
        obj.with_suffix('.log').write_text(run.stdout)
        results.append(dict(source=str(relative), exit_code=run.returncode,
                            seconds=round(time.monotonic()-begin, 3), command=command,
                            source_sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
        print(relative, 'OK' if run.returncode == 0 else run.stdout[-1000:], flush=True)
    (BASE / 'compile-results.json').write_text(json.dumps({
        'seconds': round(time.monotonic()-started, 3), 'files': results}, indent=2)+'\n')

if __name__ == '__main__':
    main()
