"""Read-only plan/input/probe validation and durable compact research receipts.

This does not compile, relink, promote, update a queue or apply text/data splits.
Ordinary decomp_function.py try creates the probe experiments in private scratch.
"""
from pathlib import Path
import hashlib
import json
import re
import sys

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
sys.path.insert(0,str(ROOT))
from harness.regions import validate_plan, functions_in_scope

def sha(p): return hashlib.sha256(p.read_bytes()).hexdigest()
def write(p,o): p.write_text(json.dumps(o,indent=2)+'\n')

plan=json.loads((HERE/'proposal.json').read_text())
bounds=dict(unit='unknown/pre_main_07',section='.text',start=0x800CFE14,end=0x800E0178)
checked=validate_plan(ROOT,plan,bounds)
segments=[dict(s,functions=v["functions"]) for s,v in zip(plan["segments"],checked)]
fs=functions_in_scope(ROOT,bounds)
inv=json.loads((HERE/'artifacts/inventory.json').read_text())
byname={f['name']:f for f in inv}
assert len(fs)==167 and sum(f['size'] for f in fs)==66404
assert [(f['name'],f['address'],f['size']) for f in fs]==[(f['name'],f['address'],f['size']) for f in inv]
cursor=bounds['start']
for f in fs:
    assert f['address']==cursor
    cursor+=f['size']
assert cursor==bounds['end']
fragment=(HERE/'proposal.splits.txt').read_text()
assert re.findall(r'^\s+(\.\S+)\s+',fragment,re.M)==['.text']*len(segments)
for s in segments:
    assert re.search(re.escape(s['unit'])+r':\s+\.text start:'+s['start']+' end:'+s['end'],fragment)

scratch=ROOT/'scratch/unknown/pre_main_07'
probes=[]
histories=[]
for c in sorted(scratch.glob('fn_*.c')):
    fn=c.stem
    assert fn in byname
    results=[json.loads(p.read_text())|{'receipt':p} for p in (scratch/fn/'experiments').glob('*/result.json')]
    latest=max(results,key=lambda r:r['created_at'])
    assert latest['status']=='match', (fn,latest['status'])
    assert latest['compiler']=='prodg' and latest['compiler_version']=='3.9.3' and latest['flags']==['-c','-O3']
    assert latest['expected_size']==latest['actual_size']==byname[fn]['size']>=32
    assert latest['target_sha256']==latest['actual_sha256']==byname[fn]['linked_sha256']
    experiment=latest['receipt'].parent
    assert (experiment/'actual.bin').read_bytes()==(experiment/'expected.bin').read_bytes()
    dst=HERE/'probes'/fn
    dst.mkdir(parents=True,exist_ok=True)
    for suffix in ('.c','.h','.notes.md'):
        src=scratch/(fn+suffix)
        assert latest['files'][src.name]==sha(src), (fn,suffix,'candidate changed after last check')
        (dst/src.name).write_bytes(src.read_bytes())
    saved={k:v for k,v in latest.items() if k!='receipt'}
    saved['scratch_experiment']=str(experiment.relative_to(ROOT))
    write(dst/'result.json',saved)
    probes.append(dict(function=fn,address=f'0x{byname[fn]["address"]:08X}',bytes=byname[fn]['size'],
                       status='match',compiler='prodg',version='3.9.3',flags=latest['flags'],
                       source=str(c.relative_to(ROOT)),header=str(c.with_suffix('.h').relative_to(ROOT)),
                       durable_source=str((dst/c.name).relative_to(ROOT)),
                       experiment=str(experiment.relative_to(ROOT)),target_sha256=latest['target_sha256'],
                       source_sha256=sha(c),header_sha256=sha(c.with_suffix('.h')),
                       primary_for=next((s['unit'] for s in segments if s['probe_function']==fn),None)))
    histories.append(dict(function=fn,attempts=[{k:v for k,v in r.items() if k in ('created_at','status','expected_size','actual_size','mismatched_bytes','error')}|{'experiment':r['receipt'].parent.name} for r in sorted(results,key=lambda r:r['created_at'])]))
for s in segments:
    if s['factory_ready']:
        assert any(p['function']==s['probe_function'] and p['primary_for']==s['unit'] for p in probes)
tools={str(p.relative_to(ROOT)):sha(p) for p in [ROOT/'build/native-tools/wibo',ROOT/'build/tools/compilers/ProDG/3.9.3/ngccc.exe',ROOT/'build/tools/compilers/ProDG/3.9.3/cc1.exe']}
write(HERE/'compiler-probes.json',dict(original_unit=bounds['unit'],compiler='prodg',version='3.9.3',flags=['-c','-O3'],
                                      distinct_exact_functions=len(probes),distinct_exact_bytes=sum(p['bytes'] for p in probes),
                                      primary_exact_bytes=sum(p['bytes'] for p in probes if p['primary_for']),tools=tools,probes=probes))
write(HERE/'artifacts/probe-attempts.json',histories)
original=json.loads((HERE/'artifacts/validation.json').read_text())
assert original['all_assembly_matches_dol'] and original['dol_sha1']=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
coverage=dict(unit=bounds['unit'],start='0x800CFE14',end='0x800E0178',functions=len(fs),bytes=sum(f['size'] for f in fs),
              exact_coverage=True,all_boundaries_at_function_starts=True,canonical_symbol_extents_agree=True,
              harness_validate_plan_passed=True,text_only_fragment=True,data_ownership_changes=False,
              applied=False,full_build_run=False,original_dol_sha1=original['dol_sha1'],
              distinct_exact_probes=len(probes),distinct_exact_bytes=sum(p['bytes'] for p in probes),
              segments=[dict(unit=s['unit'],start=s['start'],end=s['end'],functions=len(s['functions']),
                             bytes=s['end_int']-s['start_int'] if 'end_int' in s else int(s['end'],16)-int(s['start'],16),
                             factory_ready=s['factory_ready'],probe=s['probe_function']) for s in segments])
write(HERE/'coverage.json',coverage)
print(json.dumps(coverage,indent=2))
