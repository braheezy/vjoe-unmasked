#!/usr/bin/env python3
"""Local decomp-permuter sessions for one function; execute inside the Lima VM."""
from __future__ import annotations
import argparse
import datetime as dt
import fcntl
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import platform
import re
import shlex
import shutil
import signal
import struct
import subprocess
import sys
import tempfile
import time
import uuid

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.compiler_config import compiler_settings, compiler_command
from tools.decomp_progress import atomic_json
from tools.relink import (apply_compiled_relocations, read_asm_function_bytes,
    read_asm_text_base, read_function_metadata, read_symbol_addresses,
    read_elf_section_data, extract_c_function, ensure_prodg_config, isolated_mwcc_source)

REPOSITORY = 'https://github.com/simonlindholm/decomp-permuter.git'

def run(command, **kwargs):
    return subprocess.run([str(x) for x in command], check=True, **kwargs)

def tools_home():
    # Canonical build lives on the guest disk, even when used in a worker worktree.
    return Path(os.environ['DECOMP_PERMUTER_HOME']) if os.environ.get('DECOMP_PERMUTER_HOME') else ROOT / 'build/tools/decomp-permuter'

def install():
    home = tools_home()
    home.parent.mkdir(parents=True, exist_ok=True)
    with (home.parent/'decomp-permuter-install.lock').open('a') as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        if (not shutil.which('cpp') or not shutil.which('powerpc-linux-gnu-objdump')
                or importlib.util.find_spec('ensurepip') is None):
            run(['sudo', '-n', 'apt-get', 'update'])
            run(['sudo', '-n', 'apt-get', 'install', '-y', '--no-install-recommends', 'gcc', 'binutils-powerpc-linux-gnu', 'python3-venv'])
        if not (home/'repo/permuter.py').exists():
            run(['git','clone','--depth','1',REPOSITORY,home/'repo'])
        if not (home/'venv/bin/python').exists():
            run([sys.executable,'-m','venv',home/'venv'])
        python = home/'venv/bin/python'
        probe = subprocess.run([str(python),'-c','import toml, Levenshtein'],capture_output=True)
        if probe.returncode:
            run([python,'-m','pip','install','toml','Levenshtein'])
        revision = subprocess.check_output(['git','rev-parse','HEAD'],cwd=home/'repo',text=True).strip()
        atomic_json(home/'installation.json', {'repository':REPOSITORY,'revision':revision})
    return home

def elf_text(path, text, address):
    """One-function PPC ELF for scoring; operands are already materialized."""
    names = b'\0.text\0.shstrtab\0'
    offset = 52
    strings_offset = offset + len(text)
    section_offset = (strings_offset + len(names) + 3) & ~3
    header = struct.pack('>16sHHIIIIIHHHHHH',b'\x7fELF\x01\x02\x01'+b'\0'*9,
        1,20,1,0,0,section_offset,0,52,0,0,40,3,2)
    sections = bytes(40) + struct.pack('>10I',1,1,6,address,offset,len(text),0,0,4,0)
    sections += struct.pack('>10I',7,3,0,0,strings_offset,len(names),0,0,1,0)
    path.write_bytes(header+text+names+bytes(section_offset-strings_offset-len(names))+sections)

def metadata(session):
    return json.loads((session/'session.json').read_text())

def compile_candidate(session, source, output):
    info = metadata(session)
    config = info['compiler']
    compiler = Path(info['compiler_exe'])
    with tempfile.TemporaryDirectory(dir=session/'tmp',prefix='compile-') as name:
        local = Path(name)
        c = local/'candidate.c'
        shutil.copyfile(source,c)
        raw = local/'candidate.o'
        env = dict(os.environ)
        if config['compiler'] == 'prodg':
            env['SN_NGC_PATH'] = str(compiler.parent)
        run([info['wibo'],compiler,*config['flags'],'-o',raw,c],cwd=local,env=env,
            stdout=subprocess.DEVNULL)
        text = bytearray(read_elf_section_data(raw,'.text'))
        apply_compiled_relocations(raw,text,info['symbols'],base_address=info['address'],
            original_object=session/'original.o',original_offset=info['offset'],original_size=info['size'])
        elf_text(output,bytes(text),info['address'])
    return bytes(text)

def preprocess_source(input_file, include_dir, compiler):
    # Apple's cpp wrapper misparses separate -I arguments. Use the compiler
    # driver's preprocessor on macOS and preserve the VM command verbatim.
    cpp = ['cc', '-E'] if sys.platform == 'darwin' else ['cpp']
    preprocessed = subprocess.check_output([*cpp,'-P','-nostdinc','-DPERMUTER',
        '-I',str(include_dir),'-I',str(ROOT/'include'),str(input_file)],text=True)
    # The permuter preserves MWCC's scoped code-generation directives in its AST.
    if compiler == 'mwcc':
        return preprocessed
    return re.sub(r'^\s*#pragma.*$', '', preprocessed, flags=re.MULTILINE)

def setup(args):
    home = install()
    if not re.fullmatch(r'[A-Za-z0-9_/-]+',args.unit) or '..' in args.unit.split('/'):
        raise ValueError('Invalid source unit')
    if not re.fullmatch(r'[A-Za-z_]\w*',args.function): raise ValueError('Invalid function')
    if not re.fullmatch(r'[A-Za-z0-9_-]+',args.label): raise ValueError('Invalid session label')
    assembly = ROOT/'build/GVJE08/asm'/f'{args.unit}.s'
    original = ROOT/'build/GVJE08/obj'/f'{args.unit}.o'
    function = read_function_metadata(assembly)[args.function]
    session = (ROOT/'build/GVJE08/permuter'/args.unit/args.function/(args.label+'-'+uuid.uuid4().hex[:8])).resolve()
    session.mkdir(parents=True)
    (session/'tmp').mkdir()
    config = compiler_settings(args.unit, function=args.function)
    executable, _ = compiler_command(ROOT/'build/tools/compilers', config)
    if config['compiler'] == 'prodg':
        ensure_prodg_config(executable.parent)
    source = (args.source or ROOT/'scratch'/args.unit/(args.function+'.c')).resolve()
    if not source.is_file(): raise ValueError(f'No candidate at {source}; restore scratch or pass --source')
    # Extract a single function from canonical C; scratch retains its includes.
    text = extract_c_function(source,args.function) if source == ROOT/'src'/f'{args.unit}.c' else source.read_text()
    if config['compiler'] == 'mwcc':
        text = isolated_mwcc_source(text)
    (session/'input.c').write_text(text)
    preprocessed = preprocess_source(session/'input.c', source.parent, config['compiler'])
    (session/'base.c').write_text(preprocessed)
    (session/'original-base.c').write_text(preprocessed)
    shutil.copyfile(original,session/'original.o')
    address = read_asm_text_base(assembly)+function['offset']
    target = read_asm_function_bytes(assembly,args.function)
    (session/'expected.bin').write_bytes(target)
    elf_text(session/'target.o',target,address)
    info = {'unit':args.unit,'function':args.function,'source':str(source),'root':str(ROOT),
        'compiler':config,'compiler_exe':str(executable.resolve()),
        'wibo':str((ROOT/'build/native-tools/wibo').resolve()),'symbols':read_symbol_addresses(ROOT/'config/GVJE08/symbols.txt'),
        'address':address,'offset':function['offset'],'size':function['size'],
        'permuter_revision':json.loads((home/'installation.json').read_text())['revision']}
    atomic_json(session/'session.json',info)
    # Factory worktrees are disposable. A guest-local session must remain usable
    # after its worker checkout is removed; the stable adapter reads saved inputs.
    helper = Path('/work/tools/permute_function.py')
    if not helper.exists(): helper = Path(__file__).resolve()
    command = shlex.join([sys.executable,str(helper),'_compile',str(session)])
    (session/'compile.sh').write_text('#!/bin/bash\nset -eu\nexec '+command+' "$1" "$3"\n')
    (session/'compile.sh').chmod(0o755)
    weights = 'mwcc' if config['compiler'] == 'mwcc' else 'gcc'
    (session/'settings.toml').write_text(f'func_name = {json.dumps(args.function)}\ncompiler_type = "{weights}"\nobjdump_command = "powerpc-linux-gnu-objdump -drz"\n\n[weight_overrides]\n')
    print(json.dumps({'session':str(session),'base':str(session/'base.c'),
        'run':f'python3 tools/permute_function.py run {shlex.quote(str(session))} --seconds 60',
        'report':f'python3 tools/permute_function.py report {shlex.quote(str(session))}'},indent=2))

def report(session):
    candidates = []
    for path in session.glob('runs/*/output-*/score.txt'):
        try: score = int(path.read_text().strip())
        except ValueError: continue
        candidates.append({'score':score,'source':str(path.parent/'source.c'),'diff':str(path.parent/'diff.txt')})
    candidates.sort(key=lambda c:(c['score'],c['source']))
    runs = []
    for path in sorted(session.glob('runs/*/run.json')):
        runs.append(json.loads(path.read_text()))
    result = {'session':str(session),'runs':runs[-5:],'best_candidates':candidates[:5],
        'note':'Lower score is better. Score zero still requires the exact check command.'}
    atomic_json(session/'report.json',result)
    print(json.dumps(result,indent=2))

def search(args):
    session = args.session.resolve()
    home = tools_home()
    if args.seconds <= 0 or args.jobs < 1: raise ValueError('seconds and jobs must be positive')
    # One active search per session; each run preserves its own hypothesis/input/output.
    with (session/'search.lock').open('a') as lock:
        fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
        directory = session/'runs'/ (dt.datetime.now(dt.timezone.utc).strftime('%Y%m%dT%H%M%S')+'-'+uuid.uuid4().hex[:6])
        directory.mkdir(parents=True)
        for name in ('base.c','settings.toml','compile.sh','target.o'):
            shutil.copy2(session/name,directory/name)
        record = {'hypothesis':args.hypothesis,'seconds_limit':args.seconds,'jobs':args.jobs,
            'base_sha256':hashlib.sha256((directory/'base.c').read_bytes()).hexdigest(),
            'settings_sha256':hashlib.sha256((directory/'settings.toml').read_bytes()).hexdigest(),
            'seed':args.seed,'debug':args.debug,'permuter_revision':metadata(session)['permuter_revision'],
            'log':str(directory/'run.log'),'state':'running'}
        atomic_json(directory/'run.json',record)
        command = [home/'venv/bin/python','-u',home/'repo/permuter.py',directory,
            '-j',str(args.jobs),'--best-only','--stop-on-zero','--stack-diffs','--no-ignore-branch-targets','--show-timings']
        if args.seed: command += ['--seed',args.seed]
        if args.debug: command += ['--debug']
        start = time.monotonic()
        with (directory/'run.log').open('w') as log:
            env = dict(os.environ,TMPDIR=str(session/'tmp'))
            process = subprocess.Popen([str(x) for x in command],cwd=directory,env=env,
                stdout=log,stderr=subprocess.STDOUT,start_new_session=True)
            try:
                process.wait(timeout=args.seconds)
                record['state'] = 'finished' if process.returncode == 0 else 'failed'
            except (subprocess.TimeoutExpired,KeyboardInterrupt) as error:
                record['state'] = 'time_limit' if isinstance(error,subprocess.TimeoutExpired) else 'interrupted'
                os.killpg(process.pid,signal.SIGINT)
                try: process.wait(timeout=3)
                except subprocess.TimeoutExpired:
                    os.killpg(process.pid,signal.SIGKILL); process.wait()
            finally:
                record.update(exit_code=process.returncode,elapsed_seconds=round(time.monotonic()-start,2))
                text = re.sub(r'\x1b\[[0-9;]*[A-Za-z]', '', (directory/'run.log').read_text())
                baseline = re.findall(r'base score = (\d+)',text)
                progress = re.findall(r'iteration (\d+), (\d+) errors',text)
                scores = [int(p.read_text().strip()) for p in directory.glob('output-*/score.txt')]
                record.update(baseline_score=int(baseline[-1]) if baseline else None,
                    best_score=min(scores) if scores else (int(baseline[-1]) if baseline else None),
                    iterations=int(progress[-1][0]) if progress else 0,
                    compiler_errors=int(progress[-1][1]) if progress else 0)
                atomic_json(directory/'run.json',record)
        report(session)
        if record['state']=='failed':
            print((directory/'run.log').read_text()[-6000:],file=sys.stderr)
            return 1
    return 0

def check(args):
    session = args.session.resolve()
    source = (args.source or session/'base.c').resolve()
    with tempfile.TemporaryDirectory(dir=session/'tmp') as name:
        actual = compile_candidate(session,source,Path(name)/'check.o')
    expected = (session/'expected.bin').read_bytes()
    offsets = [i for i,(a,b) in enumerate(zip(expected,actual)) if a!=b]
    result = {'status':'MATCH' if actual==expected else 'DIFF','source':str(source),
        'expected_size':len(expected),'actual_size':len(actual),
        'mismatched_bytes':len(offsets)+abs(len(expected)-len(actual)),
        'source_sha256':hashlib.sha256(source.read_bytes()).hexdigest(),
        'target_sha256':hashlib.sha256(expected).hexdigest(),'actual_sha256':hashlib.sha256(actual).hexdigest(),
        'differences':[{'offset':i,'expected':expected[i],'actual':actual[i]} for i in offsets[:32]]}
    atomic_json(session/'last-check.json',result)
    print(json.dumps(result,indent=2))
    return 0 if actual==expected else 1

def main():
    if platform.system()!='Linux' or platform.machine()!='x86_64':
        raise ValueError('Run inside the project Lima VM: python3 tools/vm.py exec -- python3 tools/permute_function.py ...')
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest='action',required=True)
    sub.add_parser('install')
    p = sub.add_parser('setup'); p.add_argument('unit'); p.add_argument('function')
    p.add_argument('--source',type=Path); p.add_argument('--label',default='experiment')
    p = sub.add_parser('run'); p.add_argument('session',type=Path)
    p.add_argument('--seconds',type=int,default=60); p.add_argument('--jobs',type=int,default=1)
    p.add_argument('--hypothesis',default=''); p.add_argument('--seed'); p.add_argument('--debug',action='store_true')
    p = sub.add_parser('report'); p.add_argument('session',type=Path)
    p = sub.add_parser('check'); p.add_argument('session',type=Path); p.add_argument('--source',type=Path)
    p = sub.add_parser('_compile'); p.add_argument('session',type=Path); p.add_argument('source',type=Path); p.add_argument('output',type=Path)
    args = parser.parse_args()
    os.chdir(ROOT)
    if args.action=='install': install()
    elif args.action=='setup': setup(args)
    elif args.action=='run': return search(args)
    elif args.action=='report': report(args.session.resolve())
    elif args.action=='check': return check(args)
    elif args.action=='_compile': compile_candidate(args.session.resolve(),args.source.resolve(),args.output.resolve())
    return 0

if __name__=='__main__':
    try: sys.exit(main())
    except (ValueError,OSError,subprocess.CalledProcessError) as error:
        print(f'permute_function: {error}',file=sys.stderr); sys.exit(2)
