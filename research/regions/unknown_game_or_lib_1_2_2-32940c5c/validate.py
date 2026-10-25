"""Read-only canonical checks; write compact receipts in this session only."""
from pathlib import Path
import sys,json,re,hashlib,struct
P=Path(__file__).resolve().parent
R=P.parents[2]
sys.path.insert(0,str(R))
from harness.regions import validate_plan

def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()

def main():
    plan=json.loads((P/'proposal.json').read_text())
    bounds=dict(unit='unknown/game_or_lib_1_2_2',section='.text',start=0x80193110,end=0x801A3D84)
    checked=validate_plan(R,plan,bounds)
    fs=json.loads((P/'artifacts/inventory.json').read_text())
    by={f['name']:f for f in fs}
    dol=(R/'out/P-GVJE/sys/main.dol').read_bytes()
    assert hashlib.sha1(dol).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
    h=struct.unpack('>64I',dol[:256])
    def mem(a,n):
        for i in range(18):
            if h[i+18]<=a and a+n<=h[i+18]+h[i+36]:return dol[h[i]+a-h[i+18]:h[i]+a-h[i+18]+n]
        raise ValueError(hex(a))
    cursor=bounds['start']
    for f in fs:
        assert f['address']==cursor
        raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
        assert len(raw)==f['size'] and raw==mem(f['address'],f['size'])
        cursor=f['end']
    assert cursor==bounds['end'] and len(fs)==122
    # Validate every body retained as related original assembly, including SDK
    # callees and both neighboring boundaries, without trusting inherited labels.
    original=0
    for block in re.findall(r'\.fn ([\s\S]*?)\.endfn [^\n]+',(P/'artifacts/related.s').read_text()):
        ins=re.findall(r'/\* ([0-9A-Fa-f]{8}) \S+  ([0-9A-Fa-f ]+) \*/',block)
        if not ins:continue
        address=int(ins[0][0],16)
        raw=b''.join(bytes.fromhex(raw) for _,raw in ins)
        assert raw==mem(address,len(raw))
        original+=1
    fragment=[]
    owner=None
    for line in (P/'proposal.splits.txt').read_text().splitlines():
        if line and not line[0].isspace() and line.endswith(':'):owner=line[:-1]
        m=re.match(r'\s+\.text\s+start:(0x[0-9A-Fa-f]+) end:(0x[0-9A-Fa-f]+)',line)
        if m:fragment.append((owner,int(m[1],16),int(m[2],16)))
        assert not re.match(r'\s+\.(rodata|data|bss|sdata|sbss)',line)
    assert fragment==[(s['unit'],s['start'],s['end']) for s in checked]
    proofs=json.loads((P/'compiler-probes.json').read_text())
    for proof in proofs:
        n=proof['function']
        r=json.loads((P/'probes'/n/'result.json').read_text())
        assert r['status']=='match' and r['mismatched_bytes']==0
        assert r['compiler']=='prodg' and r['compiler_version']=='3.9.3' and r['flags']==['-c','-O3']
        assert r['actual_size']==r['expected_size']==by[n]['size']
        for ext in ('.c','.h'):
            assert sha(R/'scratch'/bounds['unit']/(n+ext))==r['files'][n+ext]
            assert sha(P/'probes'/n/(n+ext))==r['files'][n+ext]
        for path,digest in r['inputs'].items():assert sha(R/path)==digest,path
        original_bytes=mem(by[n]['address'],by[n]['size'])
        assert hashlib.sha256(original_bytes).hexdigest()==r['target_sha256']==r['actual_sha256']
        assert (P/'artifacts/probes'/n/'expected.bin').read_bytes()==original_bytes
        assert (P/'artifacts/probes'/n/'actual.bin').read_bytes()==original_bytes
    for s in checked:
        if s['factory_ready']:assert s['probe_function'] in {r['function'] for r in proofs}
    result=dict(status='passed',unit=bounds['unit'],start=hex(bounds['start']),end=hex(bounds['end']),
        functions=len(fs),bytes=cursor-bounds['start'],segments=len(checked),
        exact_coverage=True,original_instruction_bytes_verified=True,related_bodies_verified=original,
        harness_validate_plan='passed',text_only_fragment='passed',unchanged_probe_inputs=True,
        exact_probes=len(proofs),exact_probe_bytes=sum(r['bytes'] for r in proofs),
        original_dol_sha1=hashlib.sha1(dol).hexdigest(),full_dol_relink='not run; harness application owns this check',
        segment_counts=[dict(unit=s['unit'],functions=len(s['functions']),bytes=s['end']-s['start']) for s in checked])
    (P/'coverage.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps(result,indent=2))

if __name__=='__main__':main()
