"""Bounded leaf candidates, admitted only by ordinary exact checks and review."""
import re
import subprocess
import sys

from tools.list_decomp_candidates import asm_instructions


def candidate(name, instructions):
    if instructions == ["blr"]:
        return f"void {name}(void) {{\n}}\n"
    if len(instructions) != 2 or instructions[-1] != "blr":
        return None
    constant = re.fullmatch(r"li r3, (-?(?:0x[0-9a-fA-F]+|\d+))", instructions[0])
    if constant:
        value = int(constant[1], 16 if "0x" in constant[1] else 10)
        if -32768 <= value <= 32767:
            return f"int {name}(void) {{\n    return {value};\n}}\n"
    load = re.fullmatch(r"(lwz|lbz|lhz|lha) r3, (0x[0-9a-fA-F]+|\d+)\(r3\)", instructions[0])
    if load:
        kind = {"lwz": "unsigned int", "lbz": "unsigned char", "lhz": "unsigned short", "lha": "short"}[load[1]]
        offset = int(load[2], 16 if "0x" in load[2] else 10)
        if offset <= 32767:
            return (f"{kind} {name}(unsigned char *object) {{\n"
                    f"    return *({kind} *)(object + {offset});\n}}\n")
    return None


def try_template(root, workspace, row):
    if row["compiler"] not in {"prodg", "mwcc"}:
        return None
    unit, name = row["unit"], row["function"]
    scratch = workspace / "scratch" / unit / f"{name}.c"
    if scratch.exists():
        return None  # Never overwrite a restored experiment.
    instructions = asm_instructions(workspace / "asm/nonmatchings" / unit / f"{name}.s")
    # SDK no-op APIs can still take unused float/integer parameters. The body
    # alone cannot establish their signature; let the worker inspect callers.
    if (row['compiler'] == 'mwcc' or unit.startswith('runtime/')) and instructions == ['blr']:
        return None
    body = candidate(name, instructions)
    if body is None:
        return None
    helper = [sys.executable, "tools/decomp_function.py"]
    log_path = workspace / "scratch" / unit / name / "template.log"
    log_path.parent.mkdir(parents=True, exist_ok=True)
    source = workspace / "src" / f"{unit}.c"
    original = source.read_bytes()
    manifest = workspace / "config/GVJE08/functions.json"
    original_manifest = manifest.read_bytes()
    try:
        with log_path.open("w") as log:
            for operation in ("init", "try", "promote"):
                if operation == "try":
                    scratch.write_text(f'#include "{name}.h"\n\n' + body)
                command = helper + [operation, unit, name]
                if operation != "init":
                    command += ["--version", row["version"]]
                checked = subprocess.run(command, cwd=workspace,
                                         stdout=log, stderr=subprocess.STDOUT, timeout=60)
                if checked.returncode:
                    source.write_bytes(original)
                    manifest.write_bytes(original_manifest)
                    return None
    except (OSError, subprocess.TimeoutExpired):
        source.write_bytes(original)
        manifest.write_bytes(original_manifest)
        return None
    # Source-only submission, just like agent matching. The compiler helper's
    # local manifest update is unnecessary after its source promotion.
    manifest.write_bytes(original_manifest)
    return dict(unit=unit, function=name, status="matched", byte_check="MATCH", failure_kind="none",
                summary="Bounded leaf template passed the ordinary scratch byte check; independent ABI review required.",
                experiments=[str(log_path.relative_to(workspace)),
                             f"scratch/{unit}/{name}/experiments/"], next_experiment="", dependencies=[])


def try_saved_candidate(root, workspace, row):
    """Recheck preserved source before spending another matching-agent session."""
    from pathlib import Path
    import json
    if row['compiler'] not in {'prodg','mwcc'} or row['attempts'] < 2:
        return None
    unit,name=row['unit'],row['function']
    scratch=workspace/'scratch'/unit/f'{name}.c'
    if not scratch.exists():return None
    # A byte-exact candidate can still have a rejected ABI or source scope.
    # Those reviews need an agent correction, not an unchanged resubmission.
    review=root/'build/GVJE08/harness/artifacts'/unit/name/f"attempt-{row['attempts']-1}.review.json"
    if review.exists():
        try:
            if json.loads(review.read_text()).get('approved') is False:return None
        except (OSError,ValueError):
            return None
    source=workspace/'src'/f'{unit}.c';manifest=workspace/'config/GVJE08/functions.json'
    before_source,before_manifest=source.read_bytes(),manifest.read_bytes()
    log=scratch.with_suffix('.recheck.log')
    try:
        with log.open('w') as stream:
            for operation in ('try','promote'):
                result=subprocess.run([sys.executable,'tools/decomp_function.py',operation,unit,name,
                    '--version',row['version']],cwd=workspace,stdout=stream,stderr=subprocess.STDOUT,timeout=120)
                if result.returncode:
                    source.write_bytes(before_source);manifest.write_bytes(before_manifest)
                    return None
            result=subprocess.run([sys.executable,'tools/check_replacement_bytes.py','--unit',unit,'--function',name],
                cwd=workspace,stdout=stream,stderr=subprocess.STDOUT,timeout=120)
            if result.returncode:
                source.write_bytes(before_source);manifest.write_bytes(before_manifest)
                return None
    except (OSError,subprocess.TimeoutExpired):
        source.write_bytes(before_source);manifest.write_bytes(before_manifest)
        return None
    manifest.write_bytes(before_manifest)
    return dict(unit=unit,function=name,status='matched',byte_check='MATCH',failure_kind='none',
        summary='Preserved source passed fresh scratch and promoted-source checks; independent review required.',
        experiments=[str(log.relative_to(workspace)),f'scratch/{unit}/{name}/experiments/'],
        next_experiment='',dependencies=[])
