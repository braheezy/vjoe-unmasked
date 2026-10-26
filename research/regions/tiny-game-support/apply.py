"""Apply three researched ownership names at a normal idle region handoff."""
from pathlib import Path
import hashlib
import json
import os
import re
import sys
import time

ROOT=Path(__file__).resolve().parents[3]
sys.path.insert(0,str(ROOT))
from harness.decompctl import Queue, default_db, coordinator_lock, CoordinatorBusy
from harness.source_lock import source_lock
from harness.regions import build, recover_transaction
from tools.decomp_progress import atomic_json

REGIONS={
    'quantized_vertex_transform':(0x801A5588,0x801A55DC,{'fn_801A5588':8,'fn_801A5590':76}),
    'screen_ripple_fastcast':(0x801AA158,0x801AA610,{'fn_801AA158':1208}),
    'scripted_entity_layout':(0x801AF590,0x801B02AC,{'fn_801AF590':4,'fn_801AF594':3352}),
}
REPORT='research/regions/tiny-game-support/report.md'
EXPECTED='d146bb1d3ee33a3350a5c22117f64b65cd19296d'


def digest(path): return hashlib.sha256(path.read_bytes()).hexdigest()


def inspect(prefix):
    from tools.relink import read_asm_function_bytes
    dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes()
    if hashlib.sha1(dol).hexdigest()!=EXPECTED: raise ValueError('Wrong original DOL')
    import struct
    offsets=struct.unpack_from('>18I',dol,0)
    addresses=struct.unpack_from('>18I',dol,0x48)
    sizes=struct.unpack_from('>18I',dol,0x90)
    records=[]
    for name,(start,end,functions) in REGIONS.items():
        asm=ROOT/'build/GVJE08/asm'/f'{prefix}/{name}.s'
        names=re.findall(r'^\.fn (\S+),',asm.read_text(),re.M)
        if set(names)!=set(functions): raise ValueError('Function ownership differs')
        cursor=start
        for function,size in functions.items():
            data=read_asm_function_bytes(asm,function)
            offset=next(o+cursor-a for o,a,n in zip(offsets,addresses,sizes) if a<=cursor and cursor+size<=a+n)
            if len(data)!=size or data!=dol[offset:offset+size]: raise ValueError('Original instruction bytes differ')
            records.append(dict(unit=f'{prefix}/{name}',function=function,address=hex(cursor),bytes=size,sha256=hashlib.sha256(data).hexdigest()))
            cursor+=size
        if cursor!=end: raise ValueError('Incomplete region coverage')
    return records


def apply(directory):
    path=ROOT/'config/GVJE08/splits.txt'
    original=path.read_bytes()
    text=original.decode()
    before=inspect('unknown')
    q=Queue(default_db(ROOT))
    try:
        if q.connection.execute("SELECT 1 FROM tasks WHERE status='claimed' LIMIT 1").fetchone(): return False
        for name in REGIONS:
            for unit in ('unknown/'+name,'game/'+name):
                if q.connection.execute('SELECT 1 FROM tasks WHERE unit=?',(unit,)).fetchone():
                    raise ValueError('Unexpected existing task history; explicit migration required: '+unit)
                if (ROOT/'src'/f'{unit}.c').exists() or (ROOT/'asm/nonmatchings'/unit).exists():
                    raise ValueError('Unexpected existing scaffold: '+unit)
    finally: q.close()
    for name,(start,end,_) in REGIONS.items():
        old=f'unknown/{name}:\n\t.text       start:0x{start:08X} end:0x{end:08X}'
        if text.count(old)!=1 or f'game/{name}:' in text: raise ValueError('Region bounds/names changed')
        text=text.replace(old,f'# Identified game support; see {REPORT}. Assembly retained.\n'+old.replace('unknown/','game/',1))
    protected={p:digest(ROOT/p) for p in ('config/GVJE08/symbols.txt','config/GVJE08/functions.json','config/GVJE08/compiler.json')}
    print('Building current baseline before ownership-only renames',flush=True)
    build(ROOT,'function-check','diff')
    (directory/'splits.before').write_bytes(original)
    atomic_json(directory/'region-transaction.json',dict(before=hashlib.sha256(original).hexdigest(),
        after=hashlib.sha256(text.encode()).hexdigest(),created={},admitted_units=[]))
    try:
        path.write_text(text)
        build(ROOT,'function-check','diff')
        after=inspect('game')
        if any(digest(ROOT/p)!=d for p,d in protected.items()): raise ValueError('Protected input changed')
        if [dict(r,unit=r['unit'].split('/',1)[1]) for r in before]!=[dict(r,unit=r['unit'].split('/',1)[1]) for r in after]:
            raise ValueError('Renaming changed function contents')
        atomic_json(ROOT/'research/regions/tiny-game-support/validation.json',dict(
            status='applied',functions=after,total_bytes=4648,new_factory_functions=0,
            dol_sha1=hashlib.sha1((ROOT/'build/GVJE08/main.dol').read_bytes()).hexdigest(),
            protected_sha256=protected))
        (directory/'region-transaction.json').unlink()
    except BaseException:
        recover_transaction(ROOT,directory)
        raise
    report=ROOT/REPORT
    report.write_text(report.read_text().replace('Status: prepared; awaiting an idle coordinator boundary.',
        'Status: applied. Native baseline and renamed full DOL comparisons passed; all five function bodies remain byte-identical.'))
    print('Applied all three known game-unit names; 5 functions / 4,648 bytes; full DOL matches.',flush=True)
    return True


def main():
    os.chdir(ROOT)
    directory=ROOT/'build/GVJE08/harness/dashboard/runs/manual-tiny-game-support'
    directory.mkdir(parents=True,exist_ok=True)
    marker=directory/'region-ready.json'
    atomic_json(marker,dict(pid=os.getpid(),reason='User-requested, manually researched ownership-only naming'))
    try:
        while True:
            try:
                with coordinator_lock(ROOT),source_lock(ROOT):
                    if apply(directory): return
            except CoordinatorBusy:
                pass
            time.sleep(1)
    finally: marker.unlink(missing_ok=True)


if __name__=='__main__': main()
