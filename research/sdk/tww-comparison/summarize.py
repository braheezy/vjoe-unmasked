"""Summarize the scratch comparison; no canonical changes or imported functions."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
BASE = ROOT / 'scratch/tww-sdk-comparison'
comparison = json.loads((BASE / 'comparison.json').read_text())
rows = comparison['rows']
mkdd = [json.loads(line) for line in
        (ROOT / 'research/sdk/mkdd-comparison/functions.jsonl').read_text().splitlines()]

def addresses(records, exact=False):
    return {r['candidates'][0]['address'] for r in records
            if len(r['candidates']) == 1 and (not exact or r.get('exact_check'))}

mkdd_exact = addresses(mkdd, exact=True)
mkdd_unique = addresses(mkdd)
summary = dict(original_functions=comparison['original_functions'],
               compiled_functions=len(rows), components={})
for name, records in [('total', rows), ('c_definitions', [r for r in rows if r['c_source']]),
                      ('c_without_known_asm_helpers', [r for r in rows if r['c_source']
                                                      and not r['inline_assembly_helpers']])]:
    exact = addresses(records, exact=True)
    unique = addresses(records)
    summary[name] = dict(exact_locations=len(exact),
        exact_bytes=sum(next(r['size'] for r in records if r.get('exact_check') and
                            r['candidates'][0]['address'] == a) for a in exact),
        pattern_only_locations=len(unique-exact),
        new_exact_vs_mkdd=len(exact-mkdd_exact),
        new_unique_vs_mkdd=len(unique-mkdd_unique),
        ambiguous_records=sum(len(r['candidates']) > 1 for r in records),
        no_match_records=sum(not r['candidates'] for r in records))
for group in sorted({r['source'].split('/')[1] for r in rows}):
    rr = [r for r in rows if r['source'].split('/')[1] == group]
    cc = [r for r in rr if r['c_source']]
    summary['components'][group] = dict(compiled=len(rr),
        exact=len(addresses(rr, True)), c_exact=len(addresses(cc, True)),
        c_pattern_only=len(addresses(cc)-addresses(cc, True)),
        c_new_exact_vs_mkdd=len(addresses(cc, True)-mkdd_exact),
        c_new_unique_vs_mkdd=len(addresses(cc)-mkdd_unique))
summary['new_exact_c_examples'] = [
    dict(name=r['name'], source=r['source'], address=r['candidates'][0]['address'],
         size=r['size'], check=r['exact_check'], inline_assembly_helpers=r['inline_assembly_helpers'])
    for r in sorted(rows, key=lambda r: -r['size'])
    if r['c_source'] and r.get('exact_check') and
    r['candidates'][0]['address'] not in mkdd_exact]
(BASE / 'summary.json').write_text(json.dumps(summary, indent=2)+'\n')
print(json.dumps(summary, indent=2))
