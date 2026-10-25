"""Reproduce table, string, boundary, indirect-call and caller observations.

Read original input/assembly only; output is confined to this session's artifacts.
Run analyze.py first. Table roles are reconstructed, not original filenames.
"""
from pathlib import Path
import collections
import hashlib
import json
import re
import struct

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
A = HERE / 'artifacts'
fs = json.loads((A / 'inventory.json').read_text())
graph = json.loads((A / 'call-graph.json').read_text())
byaddr = {f['address']: f for f in graph}
plan = json.loads((HERE / 'proposal.json').read_text())
dol = (ROOT / 'out/P-GVJE/sys/main.dol').read_bytes()
h = struct.unpack('>64I', dol[:256])
sections = [(h[i+18], h[i+36], h[i]) for i in range(18) if h[i+36]]

def mem(a, n):
    for base, size, off in sections:
        if base <= a and a+n <= base+size:
            return dol[off+a-base:off+a-base+n]
    raise ValueError(f'unbacked range {a:08X}+{n:X}')

def dump(name, value):
    (A / name).write_text(json.dumps(value, indent=2) + '\n')

symbols = {}
for line in (ROOT / 'config/GVJE08/symbols.txt').read_text().splitlines():
    m = re.match(r'(\S+) = (\S+):0x([0-9A-Fa-f]+);.*?size:0x([0-9A-Fa-f]+)', line)
    if m:
        symbols[m[1]] = dict(name=m[1], section=m[2], address=int(m[3],16), size=int(m[4],16), declaration=line)

tables = []
table_names = [
    'lbl_80220F40', 'lbl_802211E4', 'lbl_802211F8', 'lbl_80221204',
    'lbl_80221214', 'lbl_80221220', 'lbl_8022122C', 'lbl_80221238',
    'lbl_80221244', 'lbl_80221254', 'lbl_802212A4', 'lbl_8022136C',
    'lbl_80221394', 'lbl_802213A0', 'lbl_802213B4', 'lbl_802213C8',
    'lbl_802213DC', 'lbl_80222D38', 'lbl_80223090', 'lbl_802230B8',
    'lbl_80223358',
]
for name in table_names:
    s = symbols[name]
    raw = mem(s['address'],s['size'])
    words = struct.unpack('>'+'I'*(len(raw)//4), raw[:len(raw)//4*4])
    entries = []
    for i,v in enumerate(words):
        if v in byaddr:
            entries.append(dict(index=i, entry_address=f'0x{s["address"]+4*i:08X}', function=byaddr[v]['name'], target=f'0x{v:08X}'))
    users = [dict(function=f['name'],unit=f['unit'],pc=f'0x{r["pc"]:08X}',instruction=r['instruction'])
             for f in graph for r in f['references'] if r['address']==s['address']]
    tables.append(dict(symbol=name, address=f'0x{s["address"]:08X}', size=s['size'],
                       hex=raw.hex(), words=[f'0x{x:08X}' for x in words], function_entries=entries, users=users))
dump('tables.json', tables)

# Decode the second-level route callback arrays. Data symbols are not vtables:
# the consumer indexes stage/room and then a per-room static callback array.
routes = []
for i, ptr in enumerate(struct.unpack('>10I', mem(0x80223090,40))):
    s = next(s for s in symbols.values() if s['address']==ptr and s['section']=='.data')
    entries = []
    for j in range(s['size']//8):
        a = ptr+8*j
        count, mode, flags, callbacks = struct.unpack('>hBBI', mem(a,8))
        targets = []
        if callbacks and count>0:
            for k,v in enumerate(struct.unpack('>'+'I'*count,mem(callbacks,count*4))):
                targets.append(dict(index=k, word=f'0x{callbacks+4*k:08X}', target=f'0x{v:08X}',function=byaddr.get(v,{}).get('name')))
        entries.append(dict(index=j, address=f'0x{a:08X}',count=count,mode=mode,flags=flags,callbacks=f'0x{callbacks:08X}',targets=targets))
    routes.append(dict(stage=i,table=f'0x{ptr:08X}',entries=entries))
dump('route-tables.json', routes)

strict_strings = []
for s in symbols.values():
    if 'data:string' not in s['declaration']:
        continue
    users = [dict(function=f['name'],unit=f['unit'],pc=f'0x{r["pc"]:08X}',instruction=r['instruction'])
             for f in graph for r in f['references'] if r['address']==s['address']]
    scoped = [u for u in users if any(f['name']==u['function'] for f in fs)]
    if scoped or 'redhot/prog' in mem(s['address'],s['size']).decode('ascii',errors='replace'):
        strict_strings.append(dict(address=f'0x{s["address"]:08X}',text=mem(s['address'],s['size']).split(b'\0')[0].decode('ascii',errors='replace'),scoped_users=scoped,all_users=users))
dump('string-xrefs.json', strict_strings)

indirects = []
for f in fs:
    for j, ins in enumerate(f['instructions']):
        if ins['instruction'] not in ('blrl','bctrl'):
            continue
        if f['address'] < 0x800D31B8: role='fixed ESP substate array'
        elif f['address']==0x800D3440: role='draw callback at node +4, installed explicitly by queue insertion'
        elif f['address'] < 0x800D7E1C: role='fixed stage-object type/major array'
        elif f['address']==0x800D7E1C: role='fixed stage/room descriptor and second-level route callback array'
        else: role='fixed gameplay-phase array'
        indirects.append(dict(function=f['name'],pc=f'0x{ins["pc"]:08X}',role=role,
                             window=[dict(pc=f'0x{x["pc"]:08X}',instruction=x['instruction']) for x in f['instructions'][max(0,j-12):j+1]]))
dump('indirect-call-audit.json',indirects)

def owner(a):
    return next((s['unit'] for s in plan['segments'] if int(s['start'],16)<=a<int(s['end'],16)),None)
cross = []
for f in graph:
    for call in f['calls']:
        src, dst = owner(f['address']), owner(call['address'])
        if (src or dst) and src!=dst:
            cross.append(dict(caller=f['name'],caller_unit=f['unit'],proposed_caller=src,proposed_callee=dst,
                              pc=f'0x{call["pc"]:08X}',target=call['target'],address=f'0x{call["address"]:08X}'))
dump('cross-boundary-calls.json',cross)

# Function addresses also travel as immediate callback arguments. They do not
# appear in a data-word scan or a direct-call graph (notably the main loop).
scoped_addresses={f['address'] for f in fs}
function_refs=[dict(function=f['name'],unit=f['unit'],pc=f'0x{r["pc"]:08X}',
                    target=byaddr[r['address']]['name'],address=f'0x{r["address"]:08X}',instruction=r['instruction'])
               for f in graph for r in f['references'] if r['address'] in scoped_addresses]
dump('function-address-xrefs.json',function_refs)

# Track the literal r4 label passed to each work allocation, then the context
# field receiving r3. Every instruction here was verified by analyze.py.
allocator=next(f for f in fs if f['address']==0x800DA094)
pool_labels=[]
label=None
for j,ins in enumerate(allocator['instructions']):
    m=re.search(r'^addi r4, [^,]+, (lbl_[0-9A-F]+)@l',ins['instruction'])
    if m:
        label=symbols[m[1]]
        label_pc=ins['pc']
    if ins['instruction']=='bl main_work_alloc':
        assert label is not None
        store=next(i for i in allocator['instructions'][j+1:j+5] if i['instruction'].startswith('stw r3,'))
        offset=int(re.search(r'stw r3, (0x[0-9a-f]+)',store['instruction'])[1],16)
        pool_labels.append(dict(label=mem(label['address'],label['size']).split(b'\0')[0].decode('ascii'),
                                string_address=f'0x{label["address"]:08X}',label_pc=f'0x{label_pc:08X}',
                                call_pc=f'0x{ins["pc"]:08X}',store_pc=f'0x{store["pc"]:08X}',context_offset=f'0x{offset:X}'))
dump('pool-labels.json',pool_labels)

# Preserve external neighboring bodies and important consumers, validating the
# bytes instead of trusting assembly labels or stale historical symbol aliases.
external_addresses = [0x800CF8E0,0x800C46C4,0x800C3370,0x800C503C,0x800C49D4,
                      0x800E0178,0x800E0624,0x800E1758,0x800E2230,0x800E3330,
                      0x800E19F0,0x800E3380,0x80118BC0,0x8019E9A4,
                      0x80006DD8,0x80007034,0x800EA898,0x800EA618,
                      0x8019CFE4,0x8018D1FC,0x801C8C84,0x801C8A50,
                      0x801C8398,0x801D03F4]
foreign = []
cache = {}
for a in external_addresses:
    f = byaddr.get(a)
    if f is None: continue
    unit=f['unit']
    if unit not in cache:
        cache[unit]=(ROOT/'build/GVJE08/asm'/(unit+'.s')).read_text()
    m=re.search(r'^\.fn '+re.escape(f['name'])+r',.*?^\.endfn '+re.escape(f['name'])+r'\s*$',cache[unit],re.M|re.S)
    if m is None: raise ValueError(f['name'])
    body=m[0]
    raw=b''.join(bytes.fromhex(x) for x in re.findall(r'/\* [0-9A-Fa-f]{8} \S+  ([0-9A-Fa-f ]+) \*/',body))
    assert raw==mem(a,f['size'])
    foreign.append(dict(function=f['name'],unit=unit,start=f'0x{a:08X}',size=f['size'],sha256=hashlib.sha256(raw).hexdigest()))
    (A/(f['name']+'.s')).write_text(body+'\n')
dump('external-functions.json',foreign)

summary=dict(functions=len(fs),bytes=sum(f['size'] for f in fs),indirect_calls=len(indirects),
             strict_scoped_strings=sum(bool(s['scoped_users']) for s in strict_strings),
             incoming_calls=sum(not x['proposed_caller'] and bool(x['proposed_callee']) for x in cross),
             intergroup_calls=sum(bool(x['proposed_caller']) and bool(x['proposed_callee']) for x in cross),
             external_original_bodies_checked=len(foreign),function_address_xrefs=len(function_refs),
             labeled_allocations=len(pool_labels))
dump('evidence-summary.json',summary)
print(json.dumps(summary))
