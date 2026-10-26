"""Original-input evidence; writes only this session's generated artifacts.

Symbolic references identify address-construction PCs, not exhaustive dynamic
xrefs. Data words are associations, not proof of invocation. Indirect sites are
preserved separately so a reviewer can check their actual consumers.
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
START, END = 0x80108C50, 0x8011C894

def main():
    fs = json.loads((A/'inventory.json').read_text())
    graph = json.loads((A/'call-graph.json').read_text())
    by = {f['address']: f for f in graph}
    scoped = {f['address']: f for f in fs}
    dol = (ROOT/'out/P-GVJE/sys/main.dol').read_bytes()
    h = struct.unpack('>64I', dol[:256])
    sections = [(h[i+18], h[i+36], h[i]) for i in range(18) if h[i+36]]
    def mem(address, size):
        for base, length, offset in sections:
            if base <= address and address + size <= base + length:
                return dol[offset+address-base:offset+address-base+size]
        raise ValueError((hex(address), size))
    def dump(name, obj):
        (A/name).write_text(json.dumps(obj, indent=2)+'\n')
    symbols = {}
    for line in (ROOT/'config/GVJE08/symbols.txt').read_text().splitlines():
        m = re.match(r'(\S+) = (\S+):0x([0-9A-Fa-f]+);.*?size:0x([0-9A-Fa-f]+)', line)
        if m:
            symbols[int(m[3],16)] = dict(name=m[1], section=m[2], address=int(m[3],16), size=int(m[4],16), declaration=line)
    users = collections.defaultdict(list)
    for f in graph:
        for r in f['references']:
            users[r['address']].append(dict(function=f['name'], unit=f['unit'], pc=f'0x{r["pc"]:08X}', instruction=r['instruction'], scoped=f['address'] in scoped))
    refset = {r['address'] for f in fs for r in f['references']}
    tables = []
    table_addresses = {0x802268E8, 0x80226908, 0x80226998, 0x80226A28, 0x80226A4C, 0x80227620, 0x8022762C, 0x80227640, 0x8022767C, 0x8023AC74, 0x8023AD8C, 0x8023AEA4, 0x8023AFBC, 0x8023AFC4, 0x8023AFCC, 0x8023B7C4, 0x80204A48}
    for address in sorted(refset | table_addresses):
        s = symbols.get(address)
        if not s or s['section'] not in ('.data', '.rodata', '.sdata'):
            continue
        raw = mem(address, s['size'])
        words = struct.unpack('>'+str(len(raw)//4)+'I', raw[:len(raw)//4*4])
        entries = [dict(index=i, slot=f'0x{address+i*4:08X}', target=f'0x{v:08X}', function=by[v]['name'], scoped=v in scoped) for i,v in enumerate(words) if v in by]
        if entries or address in table_addresses:
            tables.append(dict(address=f'0x{address:08X}', size=s['size'], section=s['section'], function_entries=entries, words=[f'0x{v:08X}' for v in words], users=users[address]))
    dump('tables.json', tables)
    strings = []
    for address, s in sorted(symbols.items()):
        if 'data:string' not in s['declaration']:
            continue
        raw = mem(address, s['size'])
        value = raw.split(b'\0')[0].decode('ascii', errors='replace')
        direct = users[address]
        chains = []
        for table in tables:
            for i, word in enumerate(table['words']):
                if int(word,16) == address:
                    chains.append(dict(table=table['address'], slot=f'0x{int(table["address"],16)+i*4:08X}', users=table['users']))
        if any(u['scoped'] for u in direct) or chains or 'redhot/prog/' in value:
            strings.append(dict(address=f'0x{address:08X}', text=value, direct_users=direct, data_pointer_chains=chains))
    dump('string-xrefs.json', strings)
    indirect = []
    for f in fs:
        for i, ins in enumerate(f['instructions']):
            if ins['instruction'] in ('blrl', 'bctrl'):
                # One dispatcher's table is loaded much earlier than its call.
                window = f['instructions'][max(0,i-32):i+1]
                indirect.append(dict(function=f['name'], pc=f'0x{ins["pc"]:08X}', window=[dict(pc=f'0x{x["pc"]:08X}', instruction=x['instruction']) for x in window], all_function_references=sorted({f'0x{r["address"]:08X}' for r in f['references']})))
    dump('indirect-call-audit.json', indirect)
    pairs = []
    for i, (a,b) in enumerate(zip(struct.unpack('>36I',mem(0x80226908,144)),struct.unpack('>36I',mem(0x80226998,144)))):
        pairs.append(dict(index=f'0x{i:02X}', selector=f'0x{a:08X}', selector_name=by.get(a,{}).get('name'), runner=f'0x{b:08X}', runner_name=by.get(b,{}).get('name'), selector_scoped=a in scoped, runner_scoped=b in scoped))
    dump('player-action-pairs.json', pairs)
    stage = []
    for i, (a,b,c) in enumerate(zip(*(struct.unpack('>70I',mem(t,280)) for t in (0x8023AC74,0x8023AD8C,0x8023AEA4)))):
        stage.append(dict(stage=i//7, room=i%7, setup_callback=f'0x{a:08X}', setup_name=by.get(a,{}).get('name'), event_descriptor=f'0x{b:08X}', resource_descriptor=f'0x{c:08X}'))
    dump('stage-registry.json', stage)
    resources = []
    for row in stage:
        address = int(row['resource_descriptor'],16)
        if not address:
            continue
        raw = mem(address,44)
        words = struct.unpack('>11I',raw)
        name = None
        if words[6]:
            name = mem(words[6],64).split(b'\0')[0].decode('ascii',errors='replace')
        resources.append(dict(stage=row['stage'], room=row['room'], descriptor=row['resource_descriptor'], actor_count=words[0], actor_source=f'0x{words[1]:08X}', om_count=words[2], om_source=f'0x{words[3]:08X}', third_count=words[4], third_source=f'0x{words[5]:08X}', path_pointer=f'0x{words[6]:08X}', path=name, words=[f'0x{v:08X}' for v in words]))
    dump('stage-resources.json', resources)
    # Explicit string-like arrays passed through stack copies, not necessarily
    # tagged data:string by dtk. This list is evidence-led, not an ASCII sweep.
    text_arrays = []
    for address in (0x80204218,0x8020421C,0x80204224,0x8020422C,0x80204234,0x8020423C):
        s = symbols[address]
        raw = mem(address,s['size'])
        text_arrays.append(dict(address=f'0x{address:08X}',size=s['size'],bytes=raw.hex(),ascii=raw.decode('ascii',errors='replace'),users=users[address]))
    dump('copied-text-arrays.json',text_arrays)
    external = [0x80108AD4,0x8011C894,0x800D8D60,0x800D94E0,0x80183AD4,0x80191928,0x801881A8,0x801A0CB8,0x80009384,0x80009728,0x80009194,0x80129D10,0x801E4E8C,0x801E5044,0x801C41E0,0x801C43E4,0x800FE8C0]
    cache = {}
    receipts = []
    out = A/'external'; out.mkdir(exist_ok=True)
    for address in external:
        f = by[address]
        if f['unit'] not in cache:
            cache[f['unit']] = (ROOT/'build/GVJE08/asm'/(f['unit']+'.s')).read_text()
        m = re.search(r'^\.fn '+re.escape(f['name'])+r',.*?^\.endfn '+re.escape(f['name'])+r'\s*$', cache[f['unit']], re.M|re.S)
        if not m:
            raise ValueError(f['name'])
        raw = b''.join(bytes.fromhex(x) for x in re.findall(r'/\* [\dA-Fa-f]{8} \S+  ([\dA-Fa-f ]+) \*/',m[0]))
        assert raw == mem(address, f['size'])
        (out/(f['name']+'.s')).write_text(m[0]+'\n')
        receipts.append(dict(function=f['name'], address=f'0x{address:08X}', unit=f['unit'], size=f['size'], sha256=hashlib.sha256(raw).hexdigest()))
    dump('external-functions.json', receipts)
    plan = json.loads((HERE/'proposal.json').read_text())
    def owner(a):
        return next((s['unit'] for s in plan['segments'] if int(s['start'],16)<=a<int(s['end'],16)),None)
    cross = [dict(caller=f['name'], unit=f['unit'], pc=f'0x{c["pc"]:08X}', callee=c['target'], address=f'0x{c["address"]:08X}', source_group=owner(f['address']), target_group=owner(c['address'])) for f in graph for c in f['calls'] if (owner(f['address']) or owner(c['address'])) and owner(f['address'])!=owner(c['address'])]
    dump('cross-boundary-calls.json', cross)
    survey = []
    for s in plan['segments']:
        members = [f for f in fs if owner(f['address'])==s['unit']]
        lr = [f for f in members if any(i['instruction'].startswith('mflr') for i in f['instructions'])]
        survey.append(dict(unit=s['unit'], functions=len(members), bytes=sum(f['size'] for f in members), lr_saving_entries=len(lr), stack_first=sum(f['instructions'][0]['instruction'].startswith('stwu') for f in lr), indirect_calls=sum(i['instruction'] in ('blrl','bctrl') for f in members for i in f['instructions']), frames=sorted({i['instruction'] for f in members for i in f['instructions'] if i['instruction'].startswith('stwu')})))
    dump('classification-survey.json',survey)
    opcodes=collections.Counter(i['instruction'].split()[0] for f in fs for i in f['instructions'])
    dump('language-audit.json',dict(lr_saving_functions=sum(s['lr_saving_entries'] for s in survey),stack_first_lr_saving_functions=sum(s['stack_first'] for s in survey),mtlr_instructions=opcodes['mtlr'],blrl_instructions=opcodes['blrl'],bctr_instructions=opcodes['bctr'],bctrl_instructions=opcodes['bctrl'],paired_single_opcodes={k:v for k,v in opcodes.items() if k.startswith('ps_')},opcode_counts=opcodes))
    print(json.dumps(dict(tables=len(tables),indirects=len(indirect),strict_scoped_strings=sum(any(u['scoped'] for u in x['direct_users']) for x in strings),stage_slots=len(stage),external_bodies=len(receipts))))

if __name__ == '__main__':
    main()
