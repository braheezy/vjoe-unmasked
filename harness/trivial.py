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
    if row["compiler"] != "prodg":
        return None
    unit, name = row["unit"], row["function"]
    scratch = workspace / "scratch" / unit / f"{name}.c"
    if scratch.exists():
        return None  # Never overwrite a restored experiment.
    body = candidate(name, asm_instructions(workspace / "asm/nonmatchings" / unit / f"{name}.s"))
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
