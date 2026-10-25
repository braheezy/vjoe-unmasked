"""Read-only schema, coverage, oracle-input, probe and table checks; local receipts only."""
from pathlib import Path
import hashlib, json, re, struct, sys
O=Path(__file__).resolve().parent
R=O.parents[2]
sys.path.insert(0,str(R))
from harness.regions import validate_plan

def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()

def main():
    bounds=dict(unit='unknown/pre_main_01_1',section='.text',start=0x800300D4,end=0x80040494)
    plan=json.loads((O/'proposal.json').read_text())
    segments=validate_plan(R,plan,bounds)
    fs=json.loads((O/'artifacts/inventory.json').read_text())
    D=(R/'out/P-GVJE/sys/main.dol').read_bytes()
    assert hashlib.sha1(D).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
    h=struct.unpack('>64I',D[:256])
    def mem(a,n):
        for i in range(18):
            if h[i+18]<=a and a+n<=h[i+18]+h[i+36]:return D[h[i]+a-h[i+18]:h[i]+a-h[i+18]+n]
        raise ValueError(hex(a))
    cursor=bounds['start'];names=set()
    for f in fs:
        assert f['address']==cursor and f['name'] not in names
        raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
        assert raw==mem(cursor,f['size']) and len(raw)==f['size']
        assert hashlib.sha256(raw).hexdigest()==f['linked_sha256']
        names.add(f['name']);cursor=f['end']
    assert len(fs)==118 and cursor==bounds['end']
    checked=json.loads((O/'compiler-probes.json').read_text())
    scratch=R/'scratch/unknown/pre_main_01_1'
    for p in checked['probes']:
        result=json.loads((O/p['saved_receipt']).read_text())
        assert result['status']=='match' and result['mismatched_bytes']==0
        assert (result['compiler'],result['compiler_version'],result['flags'])==('prodg','3.9.3',['-c','-O3'])
        f=next(f for f in fs if f['name']==p['function'])
        assert hashlib.sha256(mem(f['address'],f['size'])).hexdigest()==result['actual_sha256']==result['target_sha256']==p['sha256']
        assert result['actual_size']==result['expected_size']==f['size']>=32
        for file,digest in p['files'].items():
            assert sha(O/'probes'/p['function']/file)==sha(scratch/file)==digest
        for file,digest in p['inputs'].items():assert sha(R/file)==digest,(file,'changed since exact check')
        text=(scratch/(p['function']+'.c')).read_text()
        assert not re.search(r'\b(?:asm|__asm|INCLUDE_ASM)\s*\(',text)
    proven={p['function'] for p in checked['probes']}
    for s in segments:
        if s['factory_ready']:assert s['probe_function'] in proven
        assert not (R/'src'/(s['unit']+'.c')).exists()
        assert not (R/'asm/nonmatchings'/s['unit']).exists()
        body=[f for f in fs if s['start']<=f['address']<s['end']]
        assert [(f['name'],f['address'],f['size']) for f in s['functions']]==[(f['name'],f['address'],f['size']) for f in body]
    fragment=(O/'proposal.splits.txt').read_text()
    found=re.findall(r'^(\S+):\n\s+\.text\s+start:(0x[0-9A-F]+)\s+end:(0x[0-9A-F]+)',fragment,re.M)
    assert found==[(s['unit'],s['start'],s['end']) for s in plan['segments']]
    assert not re.search(r'^\s+\.(?!text\b)',fragment,re.M)
    graph=json.loads((O/'artifacts/call-graph.json').read_text())
    byname={f['name']:f for f in graph}
    byaddr={f['address']:f for f in graph}
    for t in json.loads((O/'artifacts/tables.json').read_text()):
        a=int(t['address'],16)
        for e in t['entries']:
            v=struct.unpack('>I',mem(a+4*e['index'],4))[0]
            assert v==int(e['target'],16) and byaddr[v]['name']==e['function']
        if t['consumer_pc']:
            pc=int(t['consumer_pc'],16)
            assert mem(pc,4)==bytes.fromhex('4E800021'),(t['role'],hex(pc),'not blrl')
    for p in json.loads((O/'artifacts/neighbor-receipts.json').read_text()):
        f=byname[p['function']]
        assert hashlib.sha256(mem(f['address'],f['size'])).hexdigest()==p['sha256']
    membership=json.loads((O/'artifacts/membership.json').read_text())
    assert set(membership['witnesses'])==names
    assert all(s['all_members_have_observed_table_registry_or_call_path'] for s in membership['segments'])
    toolhashes={str(p.relative_to(R)):sha(p) for p in sorted((R/'build/tools/compilers/ProDG/3.9.3').glob('*.exe'))}
    toolhashes['build/native-tools/wibo']=sha(R/'build/native-tools/wibo')
    receipt=dict(unit=plan['unit'],start='0x800300D4',end='0x80040494',functions=len(fs),bytes=bounds['end']-bounds['start'],
        exact_coverage=True,all_original_assembly_bytes_match_dol=True,dol_sha1=hashlib.sha1(D).hexdigest(),
        proposal_validation='harness.regions.validate_plan passed',unique_new_unit_names=True,
        every_function_has_observed_membership_witness=True,table_consumers_and_words_checked=True,
        exact_probes=checked['exact_probes'],exact_probe_bytes=checked['exact_bytes'],
        current_source_header_notes_and_oracle_input_hashes_verified=True,toolchain_sha256=toolhashes,
        segments=[dict(unit=s['unit'],start=f'0x{s["start"]:08X}',end=f'0x{s["end"]:08X}',functions=len(s['functions']),
            bytes=s['end']-s['start'],factory_ready=s['factory_ready'],probe=s['probe_function']) for s in segments],
        data_ownership_changes=False,applied=False,full_build_performed=False)
    (O/'coverage.json').write_text(json.dumps(receipt,indent=2)+'\n')
    print(json.dumps(receipt,indent=2))

if __name__=='__main__':main()
