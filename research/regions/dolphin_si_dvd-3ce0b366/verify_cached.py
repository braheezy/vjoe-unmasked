#!/usr/bin/env python3
"""Strict cached SDK checks, independent of masked discovery verdicts.

Never compiles or modifies an input. Expected call destinations are established
by complete raw equality of the donor OS leaf implementations. REL24 operands
are then computed from those destinations; original caller operands are unused.
"""
import hashlib
import json
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0,str(ROOT))
from tools.relink import read_elf_sections, read_elf_symbols, read_elf_relocations

H = lambda b:hashlib.sha256(b).hexdigest()
X = lambda a:f'0x{a:08X}'
dol = (ROOT/'out/P-GVJE/sys/main.dol').read_bytes()
assert hashlib.sha1(dol).hexdigest() == 'd146bb1d3ee33a3350a5c22117f64b65cd19296d'
def original(a,n):
    for i in range(7):
        off,base,size = (struct.unpack_from('>I',dol,k+4*i)[0] for k in (0,0x48,0x90))
        if base <= a and a+n <= base+size:
            return dol[off+a-base:off+a-base+n]
    raise ValueError(X(a))

records = []
for donor, base, srcdir in [('mkdd',Path('/work/scratch/mkdd-sdk-comparison'),'libs'),('tww',Path('/work/scratch/tww-sdk-comparison'),'src')]:
    compile_rows = json.loads((base/'compile-results.json').read_text())
    if isinstance(compile_rows,dict):
        compile_rows = compile_rows['files']
    compile_rows = {r['source']:r for r in compile_rows}
    provenance = json.loads((ROOT/f'research/sdk/{donor}-comparison/provenance.json').read_text())
    if donor == 'mkdd':
        hash_rows = {r['source']:r for r in provenance['files']}
    else:
        hash_rows = {r['source']:r for r in map(json.loads,(ROOT/'research/sdk/tww-comparison/compile-receipts.jsonl').read_text().splitlines())}
    cache = {}
    def load(source, name):
        p = base/'objects'/Path(source).with_suffix('.o')
        if source not in cache:
            b = p.read_bytes()
            sec = read_elf_sections(b,p)
            text = b[sec['.text']['offset']:sec['.text']['offset']+sec['.text']['size']]
            syms = {s['name']:s for s in read_elf_symbols(p,b,sec) if s['section']=='.text' and s['type']==2}
            rels = read_elf_relocations(p,'.rela.text')
            sp = base/'upstream'/srcdir/source
            sr = hash_rows[source]
            assert H(b) == sr['object_sha256'],p
            assert H(sp.read_bytes()) == sr['source_sha256'],sp
            assert compile_rows[source]['exit_code'] == 0
            cache[source] = (text,syms,rels,dict(source_sha256=H(sp.read_bytes()),object_sha256=H(b),source=source,compile_command=compile_rows[source]['command']))
        text,syms,rels,meta = cache[source]
        s = syms[name]
        return text[s['value']:s['value']+s['size']], [r for r in rels if s['value']<=r['offset']<s['value']+s['size']],s['value'],meta
    targets = {}
    anchors = []
    for n,a in [('OSDisableInterrupts',0x801C0D3C),('OSRestoreInterrupts',0x801C0D64)]:
        b,rels,start,meta = load('dolphin/os/OSInterrupt.c',n)
        assert not rels and b == original(a,len(b)),n
        targets[n] = a
        anchors.append(dict(function=n,address=X(a),size=len(b),sha256=H(b),check='raw exact, zero relocations'))
    for source,n,a in [('dolphin/dvd/dvd.c','DVDGetCommandBlockStatus',0x801CB9A8),('dolphin/dvd/dvdqueue.c','__DVDDequeueWaitingQueue',0x801CC2EC)]:
        b,rels,start,meta = load(source,n)
        out = bytearray(b)
        resolved = []
        for r in rels:
            assert r['type'] == 10 and r['symbol_name'] in targets,r
            off = r['offset']-start
            dest = targets[r['symbol_name']] + r['addend']
            delta = dest-(a+off)
            assert delta%4 == 0 and -(1<<25)<=delta<(1<<25)
            word = int.from_bytes(out[off:off+4],'big')
            out[off:off+4] = ((word & ~0x03FFFFFC)|(delta & 0x03FFFFFC)).to_bytes(4,'big')
            resolved.append(dict(offset=off,symbol=r['symbol_name'],destination=X(dest),type='REL24'))
        assert out == original(a,len(out)),n
        records.append(dict(donor=donor,function=n,address=X(a),size=len(out),sha256=H(out),check='Every byte exact after independently anchored REL24 relocation',compiler=provenance['compiler'],source_and_object_hashes_verified_against_saved_receipt=True,anchors=anchors,relocations=resolved,**meta))

result = dict(method='Fresh strict cached-object recheck, no recompile or standalone source adaptation',original_dol_sha1=hashlib.sha1(dol).hexdigest(),records=records,distinct_functions=2,distinct_bytes=172,game_c_admission=False,limitations=['SDK C evidence; not ProDG game C evidence.','Release variants are supported configurations, not uniquely identified historical compiler versions.','Cached translation-unit equality does not replace a fresh standalone/import check or full-DOL verification.'])
(HERE/'compiler-evidence.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps({k:v for k,v in result.items() if k!='records'},indent=2))
