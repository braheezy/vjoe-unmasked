"""Read-only harness/byte/evidence validation; write only the local receipt."""
from pathlib import Path
import collections,hashlib,json,re,sys
P=Path(__file__).resolve().parent
R=P.parents[2]
sys.path.insert(0,str(R))
from harness.regions import validate_plan, functions_in_scope
from tools.decomp_function import read_asm_function_bytes
from analyze import START,END
from archive_probes import NAMES

def digest(data):return hashlib.sha256(data).hexdigest()
def main():
    bounds=dict(unit='unknown/game_or_lib_0_1_1',section='.text',start=START,end=END)
    plan=json.loads((P/'proposal.json').read_text())
    assert set(plan)=={'unit','summary','segments'}
    assert isinstance(plan['unit'],str) and isinstance(plan['summary'],str)
    fields={'unit','start','end','category','confidence','factory_ready','probe_function','evidence','reason'}
    for s in plan['segments']:
        assert set(s)==fields
        assert isinstance(s['factory_ready'],bool)
        assert all(isinstance(s[k],str) for k in fields-{'evidence','factory_ready'})
        assert s['evidence'] and all(isinstance(v,str) and v for v in s['evidence'])
        assert re.fullmatch(r'0x[0-9A-Fa-f]{8}',s['start']) and re.fullmatch(r'0x[0-9A-Fa-f]{8}',s['end'])
    segments=validate_plan(R,plan,bounds)
    fs=json.loads((P/'artifacts/inventory.json').read_text())
    symbols=functions_in_scope(R,bounds)
    assert [(f['name'],f['address'],f['size']) for f in fs]==[(f['name'],f['address'],f['size']) for f in symbols]
    assert len(fs)==31 and sum(f['size'] for f in fs)==15740
    dol=(R/'out/P-GVJE/sys/main.dol').read_bytes()
    assert hashlib.sha1(dol).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
    import struct
    h=struct.unpack('>64I',dol[:256])
    def mem(a,n):
        for i in range(18):
            b,z,o=h[18+i],h[36+i],h[i]
            if z and b<=a and a+n<=b+z:return dol[o+a-b:o+a-b+n]
        return None
    cursor=START
    for f in fs:
        assert f['address']==cursor and f['end']==cursor+f['size']
        raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
        assert len(raw)==f['size'] and raw==mem(cursor,f['size'])
        assert digest(raw)==f['linked_sha256']
        assert raw==read_asm_function_bytes(R/'build/GVJE08/asm/unknown/game_or_lib_0_1_1.s',f['name'])
        cursor=f['end']
    assert cursor==END
    fragment=(P/'proposal.splits.txt').read_text()
    assert len(re.findall(r'^\s+\.text\b',fragment,re.M))==len(segments)
    assert not re.search(r'^\s+\.(?!text\b)\w+\s+start:',fragment,re.M)
    for s in segments:
        assert re.search(r'^'+re.escape(s['unit'])+r':\n\s+\.text\s+start:0x'+f"{s['start']:08X}"+r' end:0x'+f"{s['end']:08X}"+r'\s*$',fragment,re.M)
        assert not (R/'src'/(s['unit']+'.c')).exists()
        assert not (R/'asm/nonmatchings'/s['unit']).exists()
    expected_scope='unknown/game_or_lib_0_1_1:\n\t.text       start:0x8014EDB4 end:0x80152B30'
    assert expected_scope in (R/'config/GVJE08/splits.txt').read_text()
    proof=json.loads((P/'probe-summary.json').read_text())
    assert {p['function'] for p in proof['probes']}==set(NAMES)
    assert proof['exact_bytes']==1220 and proof['probe_count']==5
    for p in proof['probes']:
        receipt=json.loads((P/p['archived_receipt']).read_text())
        original=R/p['experiment'];exp=original.parent;n=p['function']
        assert receipt==json.loads(original.read_text())
        assert receipt['status']=='match' and receipt['mismatched_bytes']==0
        assert receipt['compiler']=='prodg' and receipt['compiler_version']=='3.9.3' and receipt['flags']==['-c','-O3']
        expected=(exp/'expected.bin').read_bytes();actual=(exp/'actual.bin').read_bytes()
        assert expected==actual==mem(int(n[3:],16),p['bytes'])
        assert digest(expected)==receipt['target_sha256']==receipt['actual_sha256']==p['expected_sha256']==p['actual_sha256']
        assert len(expected)==receipt['expected_size']==receipt['actual_size']==p['bytes']>=32
        assert any(f['name']==n and f['size']==len(expected) for f in fs)
        for suffix in ['.c','.h','.notes.md']:
            current=R/'scratch'/bounds['unit']/(n+suffix)
            assert current.read_bytes()==(P/'probes'/n/current.name).read_bytes()==(exp/current.name).read_bytes()
            assert digest(current.read_bytes())==receipt['files'][current.name]
        for rel,sha in receipt['inputs'].items():assert digest((R/rel).read_bytes())==sha,rel
    assert all(s['probe_function'] in NAMES for s in segments if s['factory_ready'])
    closure=json.loads((P/'artifacts/complete-event-closure.json').read_text())
    assert not closure['summary']['unexplained_functions']
    assert set(closure['memberships'])=={f['name'] for f in fs}
    assert all(closure['memberships'][f['name']] for f in fs)
    # Verify each preserved graph edge against original instruction or pointer.
    all_f=json.loads((P/'artifacts/all-functions.json').read_text())
    by_name={f['name']:f for f in all_f if not f['name'].startswith('gap_')}
    for name,edges in closure['edges'].items():
        f=by_name[name]
        for e in edges:
            site=int(e['pc'],16);target=by_name[e['target']]['address']
            if e['kind']=='table':assert mem(site,4)==struct.pack('>I',target)
            else:assert any(c['pc']==site and c['target']==e['target'] for c in f['calls'])
    for root in closure['roots']:
        assert mem(int(root['address'],16),4)==struct.pack('>I',int(root['target_address'],16))
        assert int(root['address'],16)==0x802495CC+4*int(root['selector'],16)
    related=json.loads((P/'artifacts/related-byte-validation.json').read_text())
    for f in related:
        assert digest(mem(int(f['address'],16),f['bytes']))==f['sha256']
    mapped=json.loads((P/'artifacts/responsibility-map.json').read_text())
    assert len(mapped)==31 and {f['function'] for f in mapped}=={f['name'] for f in fs}
    for m in mapped:
        f=by_name[m['function']]
        assert all(any(i['pc']==int(pc,16) for i in f['instructions']) for pc in m['evidence_pcs'])
    baseline=json.loads((P/'artifacts/baseline.json').read_text())
    changed=[n for n,sha in baseline.items() if not (R/n).is_file() or digest((R/n).read_bytes())!=sha]
    assert not changed,changed
    settings=json.loads((R/'config/GVJE08/compiler.json').read_text())
    assert settings['compiler']=='prodg' and settings['version']=='3.9.3' and settings['flags']==['-c','-O3']
    receipt=dict(status='passed',functions=len(fs),bytes=END-START,segments=len(segments),factory_ready_functions=sum(len(s['functions']) for s in segments if s['factory_ready']),exact_probes=proof['probe_count'],exact_probe_bytes=proof['exact_bytes'],related_byte_checks=len(related),all_event_memberships_explained=True,canonical_tracked_hashes_unchanged=len(baseline),compiler_pin_unchanged=True,harness_validate_plan='passed',text_only_fragment='passed',full_native_dol_build='not run; proposal unapplied')
    (P/'artifacts/plan-validation.json').write_text(json.dumps(receipt,indent=2)+'\n')
    print(json.dumps(receipt,indent=2))
if __name__=='__main__':main()
