"""Read-only proposal/probe validation; writes only this session's receipt."""
from pathlib import Path
import sys,json,re,hashlib
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
sys.path.insert(0,str(ROOT))
import jsonschema
from harness.regions import validate_plan
from tools.split_dol import load_split_units

def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
    plan=json.loads((HERE/'proposal.json').read_text())
    schema=json.loads((ROOT/'harness/schemas/region-result.json').read_text())
    jsonschema.Draft202012Validator(schema).validate(plan)
    bounds=dict(unit='unknown/pre_main_01_0',section='.text',start=0x800200EC,end=0x800300D4)
    # Do not call scope(): that would open the shared factory queue.
    segments=validate_plan(ROOT,plan,bounds)
    inventory=json.loads((HERE/'artifacts/inventory.json').read_text())
    proofs=json.loads((HERE/'compiler-probes.json').read_text())
    compiler=json.loads((ROOT/'config/GVJE08/compiler.json').read_text())
    assert compiler['compiler']=='prodg' and compiler['version']=='3.9.3' and compiler['flags']==['-c','-O3']
    assert set(load_split_units(HERE/'proposal.splits.txt'))=={s['unit'] for s in segments}
    frag=(HERE/'proposal.splits.txt').read_text()
    assert re.findall(r'^\s+(\.\S+)\s+start:',frag,re.M)==['.text']*len(segments)
    groups=[]
    for s in segments:
        cursor=s['start']
        for f in s['functions']:
            assert f['address']==cursor
            source=next(i for i in inventory if i['name']==f['name'])
            assert (source['address'],source['size'])==(f['address'],f['size'])
            cursor+=f['size']
        assert cursor==s['end']
        m=re.search(re.escape(s['unit'])+r':\s+\.text\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)',frag)
        assert m and (int(m[1],16),int(m[2],16))==(s['start'],s['end'])
        proof=next(p for p in proofs if p['function']==s['probe_function'])
        result_path=ROOT/proof['receipt'];run=result_path.parent
        r=json.loads(result_path.read_text());expected=(run/'expected.bin').read_bytes();actual=(run/'actual.bin').read_bytes()
        original=next(i for i in inventory if i['name']==s['probe_function'])
        assert s['start']<=original['address']<s['end']
        assert r['status']=='match' and r['mismatched_bytes']==0 and actual==expected and len(actual)>=32
        assert hashlib.sha256(actual).hexdigest()==original['linked_sha256']==proof['sha256']
        assert r['compiler']=='prodg' and r['compiler_version']=='3.9.3' and r['flags']==['-c','-O3']
        for suffix in ('.c','.h','.notes.md'):
            n=s['probe_function']+suffix
            assert sha(ROOT/'scratch'/bounds['unit']/n)==sha(HERE/'probes'/s['probe_function']/n)==r['files'][n]
        assert sha(HERE/'probes'/s['probe_function']/'result.json')==sha(result_path)
        groups.append(dict(unit=s['unit'],start=f"0x{s['start']:08X}",end=f"0x{s['end']:08X}",functions=len(s['functions']),bytes=s['end']-s['start'],factory_ready=s['factory_ready'],probe=s['probe_function'],probe_bytes=len(actual),receipt=proof['receipt']))
    assert sum(g['functions'] for g in groups)==97 and sum(g['bytes'] for g in groups)==65512
    assert len(json.loads((HERE/'artifacts/functions-annotated.json').read_text()))==97
    dol_sha1=hashlib.sha1((ROOT/'out/P-GVJE/sys/main.dol').read_bytes()).hexdigest()
    assert dol_sha1=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
    original_checks=json.loads((HERE/'artifacts/validation.json').read_text())
    assert original_checks['all_assembly_matches_dol'] and original_checks['exact_coverage']
    result=dict(schema_valid=True,harness_validate_plan_passed=True,exact_function_coverage=True,
      names_unique_and_not_preexisting=True,split_fragment_matches=True,text_only=True,
      original_assembly_bytes_verified=65512,original_dol_sha1=dol_sha1,
      exact_probe_count=len(proofs),exact_compiled_bytes=sum(p['bytes'] for p in proofs),
      primary_probes_exact_and_current=True,compiler_settings=['prodg','3.9.3','-c','-O3'],
      splits_applied=False,full_build_run=False,queue_opened=False,journal_appended=False,
      proposal_sha256=sha(HERE/'proposal.json'),split_fragment_sha256=sha(HERE/'proposal.splits.txt'),
      compiler_config_sha256=sha(ROOT/'config/GVJE08/compiler.json'),segments=groups)
    (HERE/'validation.json').write_text(json.dumps(result,indent=2)+'\n')
    for link in re.findall(r'\]\(([^)]+)\)',(HERE/'report.md').read_text()):
        if '://' not in link:assert (HERE/link.split('#')[0]).exists(),link
    print(json.dumps(result,indent=2))
if __name__=='__main__':main()
