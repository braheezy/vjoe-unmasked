"""Preserve compact exact-probe proofs and verify the proposal without applying it."""
from pathlib import Path
import hashlib
import json
import sys

ROOT = Path(__file__).resolve().parents[3]
SESSION = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT))
from harness.regions import validate_plan
from tools.relink import c_declarations, read_elf_relocations


def main():
    proofs = []
    for function, experiment in [
        ("fn_801AF594", "50ef25b675ee455196ad401f0ad5c689"),
        ("fn_801AF590", "fc0a74f87b2c4f628c29f9e40f5386ca"),
    ]:
        scratch = ROOT / "scratch/game/scripted_entity_layout"
        directory = scratch / function / "experiments" / experiment
        record = json.loads((directory / "result.json").read_text())
        assert record["status"] == "match" and record["mismatched_bytes"] == 0
        expected, actual = [(directory / name).read_bytes() for name in ("expected.bin", "actual.bin")]
        assert expected == actual
        assert hashlib.sha256(expected).hexdigest() == record["target_sha256"]
        assert record["compiler"] == "prodg" and record["compiler_version"] == "3.9.3"
        assert record["flags"] == ["-c", "-O3"]
        for relative, digest in record["inputs"].items():
            assert hashlib.sha256((ROOT / relative).read_bytes()).hexdigest() == digest, relative
        (SESSION / "probes").mkdir(exist_ok=True)
        files = {}
        for suffix in (".c", ".h"):
            name = function + suffix
            content = (scratch / name).read_bytes()
            assert hashlib.sha256(content).hexdigest() == record["files"][name]
            (SESSION / "probes" / name).write_bytes(content)
            files["probes/" + name] = hashlib.sha256(content).hexdigest()
        aliases = []
        if function == "fn_801AF594":
            header = (scratch / (function + ".h")).read_text()
            assert any('alias("memset_like")' in text for text in c_declarations(header))
            aliases = [r for r in read_elf_relocations(directory / (function + ".o"), ".rela.text")
                       if r["symbol_name"] == "memset_like"]
            assert len(aliases) == 2 and {r["offset"] for r in aliases} == {0x40, 0x58}
        proofs.append(dict(function=function, unit=record["unit"],
                           compiler=record["compiler"], version=record["compiler_version"],
                           flags=record["flags"], status=record["status"],
                           expected_size=len(expected), actual_size=len(actual), mismatched_bytes=0,
                           expected_sha256=record["target_sha256"], actual_sha256=record["actual_sha256"],
                           experiment=str(directory.relative_to(ROOT)), files=files,
                           memset_alias_relocations=aliases, protected_inputs=record["inputs"]))
    plan = json.loads((SESSION / "proposal.json").read_text())
    bounds = dict(unit="game/scripted_entity_layout", section=".text", start=0x801AF590, end=0x801B02AC)
    segments = validate_plan(ROOT, plan, bounds)
    assert len(segments) == 1 and len(segments[0]["functions"]) == 2
    assert segments[0]["factory_ready"] and segments[0]["probe_function"] == "fn_801AF594"
    assert not (ROOT / "src/game/scripted_entity_layout.c").exists()
    assert not (ROOT / "asm/nonmatchings/game/scripted_entity_layout").exists()
    coverage = json.loads((SESSION / "artifacts/coverage.json").read_text())
    assert coverage["exact_coverage"] and coverage["all_inspected_assembly_matches_original_dol"]
    original_hashes = {f["name"]: f["sha256"] for f in coverage["inspected_functions"]}
    assert all(p["expected_sha256"] == original_hashes[p["function"]] for p in proofs)
    proof = dict(unit=bounds["unit"], start="0x801AF590", end="0x801B02AC",
                 dol_sha1=coverage["dol_sha1"], proposal_validation="PASS",
                 functions=2, bytes=3356, exact_probe_bytes=3356,
                 qualifying_probe="fn_801AF594", probes=proofs,
                 applied=False, source_promoted=False, full_dol_build_run=False,
                 limits="Research proofs only. Independent reviewer and harness recompilation, idle ownership/history checks, scaffolding and full DOL verification are still required.")
    (SESSION / "proof.json").write_text(json.dumps(proof, indent=2) + "\n")
    print(json.dumps({key: proof[key] for key in ("proposal_validation", "functions", "bytes", "exact_probe_bytes", "qualifying_probe", "applied")}, indent=2))


if __name__ == "__main__":
    main()
