"""Read-only input checks; write receipts only beside this region report."""
import hashlib
import json
from pathlib import Path
import re
import struct
import sys

sys.dont_write_bytecode = True
SESSION = Path(__file__).resolve().parent
ROOT = SESSION.parents[2]
sys.path.insert(0, str(ROOT))
from harness.regions import validate_plan

OUT = SESSION / 'artifacts'
START, END = 0x801AA000, 0x801B02AC
def save(name, data):
    (OUT / name).write_text(json.dumps(data, indent=2) + '\n')
def sha(data):
    return hashlib.sha256(data).hexdigest()

dol = (ROOT / 'out/P-GVJE/sys/main.dol').read_bytes()
h = struct.unpack('>64I', dol[:256])
sections = [(h[i+18], h[i+36], h[i]) for i in range(18) if h[i+36]]
def mem(a, n):
    for base, size, off in sections:
        if base <= a and a+n <= base+size:
            return dol[off+a-base:off+a-base+n]
    raise ValueError(hex(a))

plan = json.loads((SESSION / 'proposal.json').read_text())
validated = validate_plan(ROOT, plan, dict(unit=plan['unit'], section='.text', start=START, end=END))
inventory = json.loads((OUT / 'inventory.json').read_text())
assert [(f['name'], f['address'], f['size']) for f in inventory] == [
    (f['name'], f['address'], f['size']) for s in validated for f in s['functions']]
cursor = START
for f in inventory:
    assert f['address'] == cursor
    raw = b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
    assert raw == mem(cursor, f['size'])
    cursor += f['size']
assert cursor == END

split_lines = (SESSION / 'proposal.splits.txt').read_text().splitlines()
owners, name = [], None
for line in split_lines:
    if line and not line.startswith(('#', '\t', ' ')):
        name = line.rstrip(':')
    m = re.search(r'\.text start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', line)
    if m:
        owners.append((name, int(m[1], 16), int(m[2], 16)))
assert owners == [(s['unit'], s['start'], s['end']) for s in validated]
assert not any(re.search(r'\.(?:rodata|data|bss|sdata|sbss)', line) for line in split_lines if not line.startswith('#'))
save('plan-validation.json', dict(
    validator='harness.regions.validate_plan; supplied bounds; no queue, promotion or scope() calls',
    exact_coverage=True, no_bisected_functions=True, unique_unused_unit_names=True,
    split_fragment_matches=True, text_only=True, functions=len(inventory), bytes=END-START,
    admitted_functions=sum(len(s['functions']) for s in validated if s['factory_ready']),
    admitted_bytes=sum(s['end']-s['start'] for s in validated if s['factory_ready']),
    segments=[dict(unit=s['unit'], start=hex(s['start']), end=hex(s['end']),
                   functions=len(s['functions']), bytes=s['end']-s['start'], ready=s['factory_ready']) for s in validated]))

experiments = {
    'fn_801AA000': '043fb772b6054079882c51d1762f2f7c',
    'fn_801AC350': '1a06ed4aa2a54fdea12c6290d411b0a9',
    'fn_801AE3D8': '376644a990a24213bd8f3c402fc4654f',
}
config = json.loads((ROOT / 'config/GVJE08/compiler.json').read_text())
assert config['compiler'] == 'prodg' and config['version'] == '3.9.3' and config['flags'] == ['-c', '-O3']
probes = []
for name, experiment in experiments.items():
    scratch = ROOT / 'scratch/unknown/game_or_lib_2_1'
    snapshot = scratch / name / 'experiments' / experiment
    result = json.loads((snapshot / 'result.json').read_text())
    f = next(f for f in inventory if f['name'] == name)
    expected, actual = (snapshot / 'expected.bin').read_bytes(), (snapshot / 'actual.bin').read_bytes()
    assert expected == actual == mem(f['address'], f['size'])
    assert result['status'] == 'match' and result['mismatched_bytes'] == 0 and f['size'] >= 32
    assert result['compiler'] == 'prodg' and result['compiler_version'] == '3.9.3' and result['flags'] == ['-c', '-O3']
    assert result['target_sha256'] == result['actual_sha256'] == sha(expected)
    for filename, digest in result['files'].items():
        data = (scratch / filename).read_bytes()
        assert data == (snapshot / filename).read_bytes() == (SESSION / 'probes' / name / filename).read_bytes()
        assert sha(data) == digest
    for filename, digest in result['inputs'].items():
        assert sha((ROOT / filename).read_bytes()) == digest, filename
    assert json.loads((SESSION / 'probes' / name / 'result.json').read_text()) == result
    probes.append(dict(function=name, experiment=experiment, bytes=f['size'], sha256=sha(expected),
                      expected_equals_actual_equals_original_dol=True,
                      current_scratch_and_durable_sources_equal_snapshot=True,
                      tool_config_symbol_object_input_hashes_unchanged=True))
save('probe-validation.json', dict(dol_sha1=hashlib.sha1(dol).hexdigest(),
                                  compiler='ProDG 3.9.3 -c -O3', probes=probes))

related = []
for path in sorted(OUT.glob('*.txt')):
    lines = path.read_text().splitlines()
    if not lines or not lines[0].startswith('.fn '):
        continue
    instructions = []
    for line in lines:
        m = re.match(r'/\* ([0-9A-Fa-f]{8}) \S+  ([0-9A-Fa-f ]+) \*/', line)
        if m:
            instructions.append((int(m[1], 16), bytes.fromhex(m[2])))
    if not instructions:
        continue
    raw = b''.join(b for a, b in instructions)
    a = instructions[0][0]
    assert all(pc == a+4*i for i, (pc, _) in enumerate(instructions))
    assert raw == mem(a, len(raw)), path
    related.append(dict(function=path.stem, address=hex(a), bytes=len(raw), sha256=sha(raw)))
save('saved-body-validation.json', dict(dol_sha1=hashlib.sha1(dol).hexdigest(),
    functions=len(related), all_match_original=True, bodies=related))

roles = json.loads((OUT / 'callback-roles.json').read_text())
structure = []
for f in inventory:
    ins = f['instructions']
    structure.append(dict(function=f['name'], address=hex(f['address']), bytes=f['size'],
        callback_roles=roles[f['name']],
        indirect_calls=[hex(i['pc']) for i in ins if i['instruction'].split()[0] in ('bctrl','blrl')],
        quantized_instructions=[dict(address=hex(i['pc']), instruction=i['instruction']) for i in ins
            if i['instruction'].startswith(('psq_', 'ps_')) or 'GQR' in i['instruction']],
        floats=sum(i['instruction'].split()[0].startswith(('f', 'lf', 'stf')) for i in ins)))
save('language-structure.json', dict(
    observation='Flat indexed callback tables plus game state; no indirect calls in scope. Absence alone does not prove C.',
    callback_functions=sum(bool(roles[f['name']]) for f in inventory),
    initialized_pointer_slots=sum(len(roles[f['name']]) for f in inventory), functions=structure))

tables = json.loads((OUT / 'entity-layout-tables.json').read_text())
for t in tables:
    if int(t['address'], 16) >= 0x8020E02C:
        t['interpretation'] = 'three-component actor parameter selector; tint/color hypothesis'
save('entity-layout-tables.json', tables)
print(json.dumps(dict(plan_valid=True, exact_probes=len(probes), saved_original_bodies=len(related),
                     ready_functions=sum(len(s['functions']) for s in validated if s['factory_ready']))))
