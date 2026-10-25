"""Validate ownership, original bytes, C probe receipts and edit confinement."""
from pathlib import Path
import hashlib, json, re, struct

P=Path(__file__).resolve().parent
R=P.parents[2]
A=P/'artifacts'
START,END=0x8013C228,0x8014EDB4
UNIT='unknown/game_or_lib_0_1_0'
H=lambda b:hashlib.sha256(b).hexdigest()

def check_schema(value,schema):
    t=schema.get('type')
    if t=='object':
        assert isinstance(value,dict)
        assert set(schema.get('required',[]))<=set(value)
        if schema.get('additionalProperties') is False: assert set(value)<=set(schema['properties'])
        for k,v in value.items(): check_schema(v,schema['properties'][k])
    elif t=='array':
        assert isinstance(value,list)
        for v in value: check_schema(v,schema['items'])
    elif t=='string':assert isinstance(value,str)
    elif t=='boolean':assert type(value) is bool
    if 'enum' in schema:assert value in schema['enum']

def main():
    q=json.loads((P/'proposal.json').read_text())
    check_schema(q,json.loads((R/'harness/schemas/region-result.json').read_text()))
    assert q['unit']==UNIT and q['summary']
    fns=json.loads((A/'inventory.json').read_text());assert len(fns)==151
    master=[]
    for line in (R/'config/GVJE08/symbols.txt').read_text().splitlines():
        m=re.match(r'(\S+) = \.text:0x([\dA-Fa-f]+);.*type:function.*size:0x([\dA-Fa-f]+)',line)
        if m and START<=int(m[2],16)<END:master.append((m[1],int(m[2],16),int(m[3],16)))
    assert sorted(master,key=lambda f:f[1])==[(f['name'],f['address'],f['size']) for f in fns]
    dol=(R/'out/P-GVJE/sys/main.dol').read_bytes()
    assert hashlib.sha1(dol).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
    h=struct.unpack('>64I',dol[:256])
    def mem(a,n):
        for i in range(18):
            b,z,o=h[i+18],h[i+36],h[i]
            if b<=a and a+n<=b+z:return dol[o+a-b:o+a-b+n]
        raise ValueError(hex(a))
    cursor=START
    for f in fns:
        assert f['address']==cursor
        raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
        assert len(raw)==f['size'] and raw==mem(f['address'],f['size']) and H(raw)==f['linked_sha256']
        cursor=f['end']
    assert cursor==END
    splits=(R/'config/GVJE08/splits.txt').read_text()
    existing=set(re.findall(r'^([^\s#][^:]*):$',splits,re.M))
    assert re.search(r'^'+re.escape(UNIT)+r':\n\s*\.text\s+start:0x8013C228 end:0x8014EDB4',splits,re.M)
    starts={f['address'] for f in fns}|{END};cursor=START;names=[];counts=[]
    for s in q['segments']:
        lo,hi=int(s['start'],16),int(s['end'],16)
        assert lo==cursor and lo in starts and hi in starts and lo<hi<=END
        assert re.fullmatch(r'[A-Za-z0-9_/-]+',s['unit']) and s['unit'] not in names
        assert s['unit'] not in existing or s['unit']==UNIT
        if s['unit']!=UNIT:
            assert not (R/'src'/(s['unit']+'.c')).exists()
            assert not (R/'src'/(s['unit']+'.cpp')).exists()
            assert not (R/'asm/nonmatchings'/s['unit']).exists()
        fs=[f for f in fns if lo<=f['address']<hi]
        assert fs and sum(f['size'] for f in fs)==hi-lo and all(f['end']<=hi for f in fs)
        assert s['evidence'] and s['reason']
        if s['factory_ready']:
            assert s['category']=='game_c' and s['confidence'] in ('medium','high') and not s['unit'].startswith('unknown/')
            assert any(f['name']==s['probe_function'] and f['size']>=32 for f in fs)
        names.append(s['unit']);cursor=hi
        counts.append(dict(unit=s['unit'],functions=len(fs),bytes=hi-lo,factory_ready=s['factory_ready']))
    assert cursor==END
    fragment=(P/'proposal.splits.txt').read_text()
    assert not re.search(r'\.(?:rodata|data|bss|sdata|sbss)',fragment)
    entries=re.findall(r'^([^\s#][^:]*):\n\s*\.text\s+start:(0x[\dA-Fa-f]+)\s+end:(0x[\dA-Fa-f]+)',fragment,re.M)
    assert entries==[(s['unit'],s['start'],s['end']) for s in q['segments']]
    compiler=json.loads((R/'config/GVJE08/compiler.json').read_text())
    assert compiler['compiler']=='prodg' and compiler['version']=='3.9.3' and compiler['flags']==['-c','-O3']
    probes=json.loads((P/'probe-summary.json').read_text())['probes'];checks=[]
    for probe in probes:
        fn=probe['function'];e=(R/probe['experiment_path']).parent;d=P/'probes'/fn
        receipt=json.loads((e/'result.json').read_text())
        assert receipt==json.loads((d/'result.json').read_text())
        assert receipt['unit']==UNIT and receipt['function']==fn and receipt['status']=='match' and receipt['mismatched_bytes']==0
        assert receipt['compiler']=='prodg' and receipt['compiler_version']=='3.9.3' and receipt['flags']==['-c','-O3']
        f=next(f for f in fns if f['name']==fn)
        assert f['size']==receipt['expected_size']==receipt['actual_size']==probe['bytes']>=32
        b=(e/'expected.bin').read_bytes()
        assert b==(e/'actual.bin').read_bytes()==mem(f['address'],f['size'])
        assert H(b)==receipt['target_sha256']==receipt['actual_sha256']
        for filename,sha in receipt['files'].items():
            assert H((e/filename).read_bytes())==sha
            assert H((d/filename).read_bytes())==sha
            assert H((R/'scratch'/UNIT/filename).read_bytes())==sha
        for filename,sha in receipt['inputs'].items():assert H((R/filename).read_bytes())==sha,filename
        source=(d/(fn+'.c')).read_text()
        assert not re.search(r'\b(?:asm|__asm|__attribute__|register)\b',source)
        checks.append(dict(function=fn,bytes=f['size'],exact=True,experiment=probe['experiment_path']))
    assert len(checks)==5 and sum(c['bytes'] for c in checks)==1396
    assert {s['probe_function'] for s in q['segments'] if s['factory_ready']}<={c['function'] for c in checks}
    related=json.loads((A/'related-byte-validation.json').read_text())
    for f in related:assert H(mem(int(f['address'],16),f['bytes']))==f['sha256']
    roles=json.loads((A/'responsibility-map.json').read_text())
    assert len(roles)==151 and {f['function'] for f in roles}=={f['name'] for f in fns}
    for f in roles:
        s=next(s for s in q['segments'] if int(s['start'],16)<=int(f['start'],16)<int(s['end'],16))
        assert f['unit']==s['unit'] and f['category']==s['category'] and f['factory_ready']==s['factory_ready']
        assert f['observations'] and f['event_selectors']
    reach=json.loads((A/'event-reachability.json').read_text())
    assert reach['reachable_from_registry']==151 and not reach['unexplained_functions']
    assert [int(r['selector'],16) for r in reach['roots']]==list(range(0x27,0x55))
    assert len(reach['roots'][0]['closure'])==8
    part={f['function']:f['unit'] for f in roles}
    assert not [(n,t) for n,edges in reach['edges'].items() for t in edges['direct']+edges['static'] if part[n]!=part[t]]
    tables=json.loads((A/'tables.json').read_text())
    indirect=json.loads((A/'indirect-sites.json').read_text())
    assert len(tables)==len(indirect)==29
    for site in indirect:
        assert any(any(x['function']==site['function'] for x in t['xrefs']) for t in tables)
    assert json.loads((A/'string-inventory.json').read_text())==[]
    before=json.loads((A/'canonical-snapshot.json').read_text())
    changes=[f for f,sha in before['tracked_hashes'].items() if H((R/f).read_bytes())!=sha]
    assert not changes,changes
    result=dict(status='pass',schema_validation='Local required/type/enum/additional-property checks against harness schema',
        start=hex(START),end=hex(END),functions=len(fns),bytes=END-START,segments=counts,
        exact_coverage=True,all_scoped_instructions_equal_original_dol=True,related_bodies_validated=len(related),
        compiler_pin_unchanged=True,probes=checks,total_exact_probe_bytes=1396,
        probe_sources_headers_notes_and_oracle_hashes_valid=True,all_functions_explained_by_event_closure=True,
        unique_new_unit_names=True,text_only=True,inherited_tracked_files_preserved=len(before['tracked_hashes']),
        full_build='Not run: independent harness review/application owns native DOL checks')
    (A/'plan-validation.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps(result,indent=2))

if __name__=='__main__':main()
