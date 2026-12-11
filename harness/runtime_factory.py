"""Admit the researched mixed runtime container to ordinary exact-match work.

Run inside the VM: python3 -m harness.runtime_factory --apply
This is an ownership/admission transaction, never a C promotion.
"""
from pathlib import Path
import argparse
import hashlib
import json
import re

from harness.sdk_factory import assembly_requirements
from tools.make_include_asm_unit import extract_functions

REPORT = 'research/regions/runtime_msl-2b04b425/report.md'


def exclusions(lines):
    special = assembly_requirements(lines)
    if special:
        return 'Hardware/assembly adapter required: ' + ', '.join(special)
    text = '\n'.join(lines)
    # A C callee must preserve every nonvolatile GPR it uses. Monitor routines
    # sometimes consume a fixed r31 context supplied by exception assembly.
    for register in range(14, 32):
        if not re.search(r'\br'+str(register)+r'\b',text):
            continue
        saved = re.search(r'\bstw\s+r'+str(register)+r',',text)
        saved_multiple = any(int(m[1]) <= register for m in re.finditer(r'\bstmw\s+r(\d+),',text))
        if not saved and not saved_multiple:
            return f'Nonstandard callee register contract: r{register} without preservation'
    if any(re.match(r'\s*\.(?:long|4byte|byte)\b',line) for line in lines):
        return 'Raw executable words require assembly/extent review'
    return None


def execute(root):
    from harness.decompctl import Queue, coordinator_lock, default_db
    from harness.source_lock import source_lock
    from harness.regions import scope, validate_plan, split_text, build
    from tools.decomp_progress import atomic_json
    directory=root/'research/runtime/factory'
    directory.mkdir(parents=True,exist_ok=True)
    receipt=directory/'admission.json'
    with coordinator_lock(root,wait=True), source_lock(root):
        if receipt.exists():
            return json.loads(receipt.read_text())
        q=Queue(default_db(root))
        try:
            if q.connection.execute('SELECT 1 FROM tasks WHERE unit=? LIMIT 1',('runtime/msl',)).fetchone():
                raise ValueError('Existing runtime task history requires an explicit migration')
        finally:q.close()
        bounds=scope(root,'runtime/msl')
        proposal=json.loads((root/'research/regions/runtime_msl-2b04b425/proposal.json').read_text())
        segments=validate_plan(root,proposal,bounds)
        paths=[Path('config/GVJE08/splits.txt'),Path('config/GVJE08/compiler.json')]
        before={p:(root/p).read_bytes() for p in paths}
        config=json.loads(before[paths[1]])
        config.setdefault('profiles',{})['sn-runtime-c']={
            'compiler':'prodg','version':'3.9.3','flags':['-c','-O3'],
            'scope':'SN/Newlib/fdlibm-looking runtime C; initial matching hypothesis',
            'decision':'Working profile, not a proved historical compiler version. Exact checks and independent ABI review are mandatory; concrete systematic mismatches require a profile investigation, not relaxed matching.',
            'evidence':REPORT}
        config.setdefault('units',{})
        modules=[];created=[]
        original_functions=extract_functions(root/'build/GVJE08/asm/runtime/msl.s')
        try:
            for segment in segments:
                unit=segment['unit']
                if (root/'src'/(unit+'.c')).exists() or (root/'asm/nonmatchings'/unit).exists():
                    raise ValueError('Refusing to overwrite existing unit '+unit)
                config['units'][unit]=('game-c' if segment['category']=='game_c' else
                    'dolphin-sdk' if segment['category']=='sdk' else 'sn-runtime-c')
            (root/paths[0]).write_text(split_text(before[paths[0]].decode(),bounds,segments,REPORT))
            (root/paths[1]).write_text(json.dumps(config,indent=2)+'\n')
            build(root,'split')
            ownership=set()
            for segment in segments:
                unit=segment['unit'];functions=extract_functions(root/'build/GVJE08/asm'/(unit+'.s'))
                wanted={f['name'] for f in segment['functions']}
                if not wanted.issubset(functions) or any(not name.startswith('gap_') for name in set(functions)-wanted):
                    raise ValueError('Function ownership changed: '+unit)
                ownership.update(functions)
                text='#include "include_asm.h"\n';admitted=[];excluded=[]
                for name,lines in functions.items():
                    from harness.runtime_policy import assembly_only_reason
                    reason=(assembly_only_reason(unit,name) or ('Executable/alignment gap retained as original assembly' if name.startswith('gap_') else exclusions(lines)))
                    if reason:
                        excluded.append(dict(function=name,reason=reason));continue
                    snippet=Path('asm/nonmatchings')/unit/(name+'.s')
                    target=root/snippet;target.parent.mkdir(parents=True,exist_ok=True)
                    created.append(snippet);target.write_text('\n'.join(lines)+'\n')
                    text+=f'\nINCLUDE_ASM({name})\n{{\n#include "{snippet.as_posix()}"\n}}\n'
                    admitted.append(name)
                if admitted:
                    source=Path('src')/(unit+'.c');created.append(source)
                    (root/source).parent.mkdir(parents=True,exist_ok=True);(root/source).write_text(text)
                modules.append(dict(unit=unit,profile=config['units'][unit],admitted=admitted,excluded=excluded))
            if ownership!=set(original_functions):raise ValueError('Split lost original functions')
            build(root,'function-check','diff')
            q=Queue(default_db(root))
            try:
                for m in modules:
                    q.sync(root,m['unit'])
                    with q.connection:
                        q.connection.execute(
                            "UPDATE tasks SET next_experiment=? WHERE unit=? AND status=?",
                            (f"Read {REPORT} and research/runtime/factory/README.md first. Preserve caller ABI. This lane uses {m['profile']}; exact checks and independent review are mandatory.", m['unit'], 'ready'))
            finally:q.close()
            report=dict(original_unit='runtime/msl',report=REPORT,modules=modules,
                admitted=sum(len(m['admitted']) for m in modules),
                excluded=sum(len(m['excluded']) for m in modules),
                dol_sha1=hashlib.sha1((root/'build/GVJE08/main.dol').read_bytes()).hexdigest())
            atomic_json(receipt,report)
            for p,data in before.items():
                target=directory/'before'/p;target.parent.mkdir(parents=True,exist_ok=True);target.write_bytes(data)
            return report
        except Exception:
            for p,data in before.items():(root/p).write_bytes(data)
            for p in created:(root/p).unlink(missing_ok=True)
            build(root,'split')
            raise


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--apply',action='store_true',required=True)
    args=parser.parse_args()
    from harness.decompctl import in_build_vm
    if not in_build_vm():parser.error('Run inside the project VM')
    result=execute(Path.cwd())
    print(json.dumps(result,indent=2))

if __name__=='__main__':main()
