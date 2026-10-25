"""Reproduce tables, language survey and data/closure evidence; no canonical writes."""
from pathlib import Path
import json, struct, re, hashlib, collections

P = Path(__file__).resolve().parent
R = P.parents[2]
A = P / 'artifacts'
FS = json.loads((A / 'inventory.json').read_text())
BY = {f['name']: f for f in FS}
DOL = (R / 'out/P-GVJE/sys/main.dol').read_bytes()
H = struct.unpack('>64I', DOL[:256])

def mem(a, n):
    for i in range(18):
        if H[i+18] <= a and a+n <= H[i+18]+H[i+36]:
            return DOL[H[i]+a-H[i+18]:H[i]+a-H[i+18]+n]
    raise ValueError(hex(a))

def dump(name, obj):
    (A / name).write_text(json.dumps(obj, indent=2) + '\n')

def table(a, n):
    return [dict(entry=hex(a+4*i), target=hex(v),
                 function=next((f['name'] for f in FS if f['address']==v), None))
            for i, v in enumerate(struct.unpack('>'+str(n)+'I', mem(a, n*4)))]

def closure(roots, additional=None):
    seen=set()
    todo=list(roots)
    while todo:
        n=todo.pop()
        if n in seen or n not in BY:
            continue
        seen.add(n)
        todo += [c['target'] for c in BY[n]['calls']]
        todo += (additional or {}).get(n, [])
        # Explicitly materialized function addresses are callback dependencies.
        todo += [r['symbol'] for r in BY[n]['references'] if r['symbol'] in BY]
    return sorted(seen, key=lambda n: BY[n]['address'])

def main():
    event_tables={hex(a):table(a,n) for a,n in [(0x8024A520,8),(0x8024A560,8),
        (0x8024A5A0,2),(0x8024A5A8,2),(0x8024A5B0,2),(0x8024A5B8,2),(0x8024A5C0,7)]}
    registry=table(0x802495CC+0x116*4,7)
    for i,row in enumerate(registry): row['selector']=hex(0x116+i)
    table_by_root={'fn_801942C0':'0x8024a560','fn_801953A4':'0x8024a5a0',
        'fn_80195CAC':'0x8024a5a8','fn_80197EB8':'0x8024a5b0',
        'fn_8019910C':'0x8024a5b8','fn_8019A01C':'0x8024a5c0'}
    additional={n:[r['function'] for r in event_tables[t] if r['function']]
                for n,t in table_by_root.items()}
    roots=['fn_80193110']+[r['function'] for r in registry[1:]]
    scene_closure=closure(roots,additional)
    expected=[f['name'] for f in FS if f['address']<0x8019BF80]
    actual_scene=[n for n in scene_closure if BY[n]['address']<0x8019BF80]
    assert actual_scene==expected
    menu_table=table(0x8024A9DC,14)
    menu_closure=closure(['fn_8019D9AC']+[r['function'] for r in menu_table])
    actual_menu=[n for n in menu_closure if BY[n]['address']>=0x8019D9AC]
    expected_menu=[f['name'] for f in FS if f['address']>=0x8019D9AC]
    assert actual_menu==expected_menu
    dump('registration-tables.json',dict(registry_base='0x802495CC',registry=registry,
        event_tables=event_tables,menu_table=menu_table,scene_closure=actual_scene,
        scene_core_dependencies=[n for n in scene_closure if n not in actual_scene],
        menu_closure=actual_menu))
    states=[]
    for f in FS:
        indexed=[]
        for k,i in enumerate(f['instructions']):
            if re.match(r'lbz .*0x(90|91|92|93|cc|ce)\(',i['instruction']):
                indexed.append(dict(pc=hex(i['pc']),instructions=f['instructions'][k:k+12]))
        states.append(dict(function=f['name'],state_load_windows=indexed,
            compares=[i for i in f['instructions'] if i['instruction'].split()[0] in ('cmpwi','cmplwi')],
            calls=f['calls'],indirects=[i for i in f['instructions'] if i['instruction'] in ('blrl','bctrl')]))
    dump('state-survey.json',states)
    callers=json.loads((A/'callers.json').read_text())
    def group(a):return 'events' if a<0x8019BF80 else ('core' if a<0x8019D9AC else 'menus')
    cross=collections.Counter()
    for f in FS:
        for c in f['calls']:
            if c['target'] in BY:cross[group(f['address']),group(c['address'])]+=1
    frames=[]
    indirect=[]
    for f in FS:
        for i in f['instructions']:
            if i['instruction'].startswith('stwu r1,'):
                frames.append(dict(function=f['name'],pc=hex(i['pc']),instruction=i['instruction']))
            if i['instruction'] in ('blrl','bctrl'):
                indirect.append(dict(function=f['name'],pc=hex(i['pc'])))
    special=[dict(function=f['name'],**i) for f in FS for i in f['instructions']
        if re.match(r'(ps_|mtspr|mfspr|mtgqr|mfgqr)',i['instruction'])]
    dump('language-survey.json',dict(functions=len(FS),stack_frames=frames,
        float_functions=[f['name'] for f in FS if any(re.match(r'(lfs|lfd|stfs|stfd) ',i['instruction']) for i in f['instructions'])],
        indirect_calls=indirect,special_instructions=special,
        cross_group_calls=[dict(source=a,target=b,sites=n) for (a,b),n in sorted(cross.items())],
        direct_incoming_sites=len(callers),external_incoming_sites=sum(c['function'] not in BY for c in callers),
        external_callers=len({c['function'] for c in callers if c['function'] not in BY})))
    strings=[]
    # Exact addressed starts avoid dropping short labels and avoid treating
    # printable tails of preceding numeric literals as part of a string.
    addresses={r['address'] for f in FS for r in f['references'] if 0x8020D278<=r['address']<0x8020DC20}
    addresses.update([0x8020DB64,0x8020DB90,0x8020DBA0,0x8020DBCC,0x8020DBD8,0x8020DBE4,0x8020DBF0])
    for a in sorted(addresses):
        s=mem(a,min(160,0x8020DC20-a)).split(b'\0',1)[0]
        if len(s)<3 or not all(32<=x<127 or x in (9,10,13) for x in s):continue
        xrefs=[dict(function=f['name'],**r) for f in FS for r in f['references'] if r['address']==a]
        numeric_only=bool(xrefs) and all(r['instruction'].split()[0] in ('lis','lfs','lfd') for r in xrefs)
        strings.append(dict(address=hex(a),text=s.decode('ascii'),numeric_only=numeric_only,direct_scope_xrefs=xrefs))
    data=mem(0x8020D278,0x8020DC20-0x8020D278)
    runs=[]
    for m in re.finditer(rb'[\x20-\x7e\n\r\t]{5,}\x00',data):
        s=m[0][:-1]
        if not any(65<=x<=90 or 97<=x<=122 for x in s):continue
        a=0x8020D278+m.start()
        runs.append(dict(address=hex(a),text=s.decode('ascii'),
            direct_scope_xrefs=[dict(function=f['name'],**r) for f in FS for r in f['references'] if r['address']==a]))
    dump('string-census.json',strings)
    dump('raw-printable-runs.json',runs)
    character=BY['fn_801A0E98']
    dump('character-selection.json',dict(context='0x803381B0',selection='menu+0x5',
        context_destinations=['+0x15D','+0x160'],mapping=[
            dict(index=0,text='JOE',string='0x8020DA18',label_pc='0x801A0F64',ui_offset='0x12C',code=0,store_pc='0x801A20DC'),
            dict(index=1,text='SILVIA',string='0x8020DA1C',label_pc='0x801A0FB8',ui_offset='0x168',code=6,value_pc='0x801A2174',store_pc='0x801A22AC'),
            dict(index=2,text='ALASTOR',string='0x8020DA24',label_pc='0x801A1004',ui_offset='0x1A4',code=8,value_pc='0x801A2208',store_pc='0x801A22AC'),
            dict(index=3,text='BLUE',string='0x8020DA2C',label_pc='0x801A1054',ui_offset='0x1E0',code=7,value_pc='0x801A22A0',store_pc='0x801A22AC')],
        instructions=[i for i in character['instructions'] if 0x801A0F30<=i['pc']<0x801A1064 or 0x801A2018<=i['pc']<0x801A22B0],
        limits='Menu labels and store mapping identify this game-context character selector; no complete enum, source declaration, asset naming, or different actor-layout +0x160 identity is established.'))
    # Save windows around every call and direct string reference, with true PCs.
    windows=[]
    for f in FS:
        for k,i in enumerate(f['instructions']):
            if i['instruction'].startswith('bl ') or any(r['pc']==i['pc'] for s in strings for r in s['direct_scope_xrefs']):
                windows.append(dict(function=f['name'],pc=hex(i['pc']),instructions=f['instructions'][max(0,k-8):k+4]))
    dump('call-and-string-windows.json',windows)
    print(json.dumps(dict(scene_functions=len(actual_scene),menu_functions=len(actual_menu),
        registration_tables=len(event_tables)+1,strings=len(strings),special_instructions=len(special),
        cross_group_calls=[(a,b,n) for (a,b),n in cross.items()])))

if __name__=='__main__': main()
