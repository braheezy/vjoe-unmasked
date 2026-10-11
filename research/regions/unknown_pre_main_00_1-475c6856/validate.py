"""Read-only proposal validation; write this session's verification receipt."""
from pathlib import Path
import hashlib
import json
import re

import jsonschema
from harness.regions import validate_plan
from tools.split_dol import load_split_units

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]

def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def main():
    plan = json.loads((HERE/'proposal.json').read_text())
    schema = json.loads((ROOT/'harness/schemas/region-result.json').read_text())
    jsonschema.Draft202012Validator(schema).validate(plan)
    bounds = dict(unit='unknown/pre_main_00_1', section='.text',
                  start=0x80012E44, end=0x800200EC)
    # Deliberately do not call scope(), which would open the task queue.
    validated = validate_plan(ROOT, plan, bounds)
    inventory = json.loads((HERE/'artifacts/inventory.json').read_text())
    compiler = json.loads((ROOT/'config/GVJE08/compiler.json').read_text())
    assert compiler['compiler'] == 'prodg' and compiler['version'] == '3.9.3'
    assert compiler['flags'] == ['-c', '-O3']
    fragments = load_split_units(HERE/'proposal.splits.txt')
    assert set(fragments) == {segment['unit'] for segment in validated}
    fragment_text = (HERE/'proposal.splits.txt').read_text()
    assert re.findall(r'^\s+(\.\S+)\s+start:', fragment_text, re.M) == ['.text'] * len(validated)
    dol_sha1 = hashlib.sha1((ROOT/'out/P-GVJE/sys/main.dol').read_bytes()).hexdigest()
    assert dol_sha1 == 'd146bb1d3ee33a3350a5c22117f64b65cd19296d'
    receipts = json.loads((HERE/'artifacts/compiler-probes.json').read_text())
    groups = []
    for segment in validated:
        unit, a, b = segment['unit'], segment['start'], segment['end']
        text = (HERE/'proposal.splits.txt').read_text().split(unit+':')[1].split('\n\n')[0]
        match = re.search(r'\.text\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)', text)
        assert match and (int(match[1],16),int(match[2],16)) == (a,b)
        cursor = a
        for f in segment['functions']:
            assert f['address'] == cursor
            original = next(i for i in inventory if i['name'] == f['name'])
            assert (original['address'],original['size']) == (f['address'],f['size'])
            cursor += f['size']
        assert cursor == b
        proof = next(p for p in receipts if p['function'] == segment['probe_function'])
        result = json.loads((ROOT/proof['receipt']).read_text())
        path = HERE/'probes'/proof['function']
        expected, actual = (path/'expected.bin').read_bytes(), (path/'actual.bin').read_bytes()
        assert result['status'] == 'match' and result['mismatched_bytes'] == 0
        assert result['compiler'] == compiler['compiler']
        assert result['compiler_version'] == compiler['version'] and result['flags'] == compiler['flags']
        assert a <= int(proof['address'],16) < b and expected == actual and len(actual) >= 32
        for suffix in ('.c', '.h', '.notes.md'):
            filename = proof['function']+suffix
            assert digest(ROOT/'scratch/unknown/pre_main_00_1'/filename) == result['files'][filename]
            assert digest(path/filename) == result['files'][filename]
        groups.append(dict(unit=unit,start=f'0x{a:08X}',end=f'0x{b:08X}',
                           functions=len(segment['functions']),bytes=b-a,
                           factory_ready=segment['factory_ready'],probe=proof['function'],
                           probe_bytes=len(actual),probe_receipt=proof['receipt']))
    assert sum(g['functions'] for g in groups) == 61
    assert sum(g['bytes'] for g in groups) == 53928
    # Verify report's local Markdown file links resolve; directories are valid.
    report = (HERE/'report.md').read_text()
    for link in re.findall(r'\]\(([^)]+)\)', report):
        if '://' not in link: assert (HERE/link.split('#')[0]).exists(), link
    saved = dict(schema_valid=True,harness_validate_plan_passed=True,
                 names_unique_and_not_preexisting=True,exact_function_coverage=True,
                 split_fragment_agrees_with_proposal=True,text_only=True,
                 primary_probes_exact_and_current=True,compiler_pin_unchanged=True,
                 original_dol_sha1=dol_sha1,
                 splits_applied=False,full_build_run=False,queue_opened=False,
                 segments=groups,proposal_sha256=digest(HERE/'proposal.json'),
                 split_fragment_sha256=digest(HERE/'proposal.splits.txt'),
                 compiler_config_sha256=digest(ROOT/'config/GVJE08/compiler.json'))
    (HERE/'artifacts/plan-validation.json').write_text(json.dumps(saved,indent=2)+'\n')
    print(json.dumps(saved,indent=2))

if __name__ == '__main__': main()
