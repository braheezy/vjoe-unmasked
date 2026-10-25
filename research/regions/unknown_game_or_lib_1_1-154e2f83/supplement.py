"""Derive compact codegen, timed-table and boundary evidence from original inputs.

Run analyze.py and evidence.py first. This generator only writes this session's
research directory. It does not compile, apply splits, or touch canonical inputs.
"""
from pathlib import Path
import collections
import json
import re

HERE = Path(__file__).resolve().parent
ART = HERE / 'artifacts'
functions = json.loads((ART / 'inventory.json').read_text())
graph = json.loads((ART / 'whole-game-graph.json').read_text())
constants = json.loads((ART / 'symbol-data.json').read_text())


def dump(name, value):
    (ART / name).write_text(json.dumps(value, indent=2) + '\n')


census = []
for f in functions:
    frames = []
    for i in f['instructions']:
        m = re.match(r'stwu r1, -0x([0-9a-f]+)\(r1\)', i['instruction'])
        if m:
            frames.append(int(m[1], 16))
    census.append(dict(
        function=f['name'], address=f"0x{f['address']:08X}", size=f['size'],
        stack_frames=frames,
        indirect_calls=[hex(i['pc']) for i in f['instructions']
                        if i['instruction'].startswith(('blrl', 'bctrl'))],
        direct_calls=len(f['calls']),
        float_operations=sum(i['instruction'].split()[0].startswith('f')
                             for i in f['instructions']),
        context_references=sum(r['address'] == 0x803381B0 for r in f['references']),
        shared_actor_references=sum(r['address'] == 0x802C6280 for r in f['references']),
        callees=dict(collections.Counter(c['target'] for c in f['calls']))))
dump('codegen-census.json', census)

tables = []
for c in constants:
    if c['section'] != '.data' or not c.get('u32'):
        continue
    words = [int(w, 16) for w in c['u32']]
    assert len(words) % 3 == 0
    tables.append(dict(address=hex(c['address']), size=c['size'], users=c['users'],
        rows=[dict(start=words[i], duration=words[i+1], resource_id=hex(words[i+2]))
              for i in range(0, len(words), 3)]))
dump('timed-resource-rows.json', tables)

registry = json.loads((ART / 'event-registry.json').read_text())
names = {f['name'] for f in functions}
external = [dict(caller=f['name'], **c) for f in graph for c in f['calls']
            if c['target'] in names and f['name'] not in names]
assert not external
summary = dict(
    assembly_functions_scanned=len(graph), scoped_functions=len(functions),
    scoped_bytes=sum(f['size'] for f in functions),
    direct_call_sites=sum(len(f['calls']) for f in functions),
    distinct_direct_callees=len({c['target'] for f in functions for c in f['calls']}),
    scoped_indirect_call_sites=sum(len(r['indirect_calls']) for r in census),
    floating_bodies=sum(r['float_operations'] > 0 for r in census),
    context_users=sum(bool(r['context_references']) for r in census),
    shared_actor_users=sum(bool(r['shared_actor_references']) for r in census),
    external_direct_call_sites=external,
    callback_entries=[r for r in registry if r['in_scope']],
    left_neighbor=next(r for r in registry if r['function'] == 'fn_8017B184'),
    right_neighbor=next(r for r in registry if r['function'] == 'fn_80180030'),
    timed_tables=len(tables), timed_rows=sum(len(t['rows']) for t in tables),
    limits='Direct-call and aligned file-backed data-pointer census only; '
           'does not exclude dynamically constructed or unaligned pointers. '
           'Float operations and procedural dispatch do not alone prove C.')
dump('supplement-summary.json', summary)
print(json.dumps(summary, indent=2))
