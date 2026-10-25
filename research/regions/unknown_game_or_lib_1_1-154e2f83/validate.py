# Adapted from ../unknown_game_or_lib_1_1-a83df1d0/validate.py; regenerated against current original inputs.
"""Read-only admission/coverage validation; writes only the session's compact receipt."""
from pathlib import Path
import hashlib,json,re,struct,sys
HERE=Path(__file__).resolve().parent; ROOT=HERE.parents[2]
sys.path.insert(0,str(ROOT))
from harness.regions import validate_plan,functions_in_scope
from tools.compiler_config import compiler_settings
UNIT='unknown/game_or_lib_1_1'; START,END=0x8017B1BC,0x80180030
bounds=dict(unit=UNIT,section='.text',start=START,end=END)
plan=json.loads((HERE/'proposal.json').read_text());segments=validate_plan(ROOT,plan,bounds)
functions=functions_in_scope(ROOT,bounds)
assert len(functions)==15 and sum(f['size'] for f in functions)==END-START
cursor=START
for f in functions:assert f['address']==cursor;cursor+=f['size']
assert cursor==END
assert all(s['category']=='game_c' and s['factory_ready'] for s in segments)
# Ensure proposed text lines exactly agree; no data ownership is supplied.
fragment=(HERE/'proposal.splits.txt').read_text()
assert len(re.findall(r'^\s*\.text\s',fragment,re.M))==len(segments)
assert not re.search(r'^\s*\.(?!text\b)\w+\s',fragment,re.M)
for s in segments:
 pattern=r'^'+re.escape(s['unit'])+r':\s*\n\s+\.text\s+start:0x'+f"{s['start']:08X}"+r'\s+end:0x'+f"{s['end']:08X}"+r'\s*$'
 assert re.search(pattern,fragment,re.M),s['unit']
 assert not (ROOT/'src'/(s['unit']+'.c')).exists()
 assert not (ROOT/'asm/nonmatchings'/s['unit']).exists()
settings=compiler_settings(UNIT)
assert settings['compiler']=='prodg' and settings['version']=='3.9.3' and settings['flags']==['-c','-O3']
dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes(); h=struct.unpack('>64I',dol[:256])
sections=[(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
def mem(a,n):
 for base,size,off in sections:
  if base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
 raise ValueError(hex(a))
assert hashlib.sha1(dol).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
inventory=json.loads((HERE/'artifacts/inventory.json').read_text())
assert [(f['name'],f['address'],f['size']) for f in inventory]==[(f['name'],f['address'],f['size']) for f in functions]
for f in inventory:
 raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
 assert raw==mem(f['address'],f['size'])
assert not json.loads((HERE/'artifacts/event-reachability.json').read_text())['unexplained']
related=json.loads((HERE/'artifacts/related-byte-validation.json').read_text())
for f in related:assert hashlib.sha256(mem(int(f['address'],16),f['size'])).hexdigest()==f['sha256']
scoped_names={f['name'] for f in functions}
related_outside=sum(f['function'] not in scoped_names for f in related)
assert len(related)==72 and related_outside==65
proofs=json.loads((HERE/'compiler-probes.json').read_text()); checked=[]
for proof in proofs:
 n=proof['function']; out=HERE/'probes'/n; r=json.loads((out/'result.json').read_text())
 assert r['status']=='match' and r['mismatched_bytes']==0 and r['expected_size']==r['actual_size']>=32
 assert r['compiler']=='prodg' and r['compiler_version']=='3.9.3' and r['flags']==['-c','-O3']
 for file,digest in r['files'].items():
  assert hashlib.sha256((out/file).read_bytes()).hexdigest()==digest
  assert (ROOT/'scratch'/UNIT/file).read_bytes()==(out/file).read_bytes()
 for relative,digest in r['inputs'].items():assert hashlib.sha256((ROOT/relative).read_bytes()).hexdigest()==digest,relative
 f=next(f for f in functions if f['name']==n)
 bins=HERE/'artifacts/compiler'/n
 expected=(bins/'expected.bin').read_bytes(); actual=(bins/'actual.bin').read_bytes()
 assert expected==actual==mem(f['address'],f['size'])
 assert hashlib.sha256(actual).hexdigest()==r['actual_sha256']==r['target_sha256']
 assert proof['size']==f['size'] and proof['experiment']==str(Path(proof['experiment']))
 source=(out/(n+'.c')).read_text();assert not re.search(r'\b(?:asm|__asm__)\b',source)
 checked.append(dict(function=n,bytes=len(actual),status='match',receipt=str((out/'result.json').relative_to(HERE)),sha256=r['actual_sha256']))
for s in segments:assert s['probe_function'] in {p['function'] for p in proofs}
maprows=json.loads((HERE/'artifacts/responsibility-map.json').read_text())
assert [r['function'] for r in maprows]==[f['name'] for f in functions]
assert sum(r['size'] for r in maprows)==END-START
supplement=json.loads((HERE/'artifacts/supplement-summary.json').read_text())
assert supplement['scoped_functions']==15 and supplement['scoped_bytes']==END-START
assert supplement['direct_call_sites']==431 and supplement['distinct_direct_callees']==59
assert supplement['scoped_indirect_call_sites']==0 and not supplement['external_direct_call_sites']
assert len(supplement['callback_entries'])==8
assert supplement['left_neighbor']['function']=='fn_8017B184'
assert supplement['right_neighbor']['function']=='fn_80180030'
assert supplement['timed_tables']==16 and supplement['timed_rows']==39
assert not json.loads((HERE/'artifacts/scoped-string-xrefs.json').read_text())
for item in json.loads((HERE/'artifacts/symbol-data.json').read_text()):
 if item['backed']:assert bytes.fromhex(item['hex'])==mem(item['address'],item['size'])
guard=json.loads((HERE/'artifacts/protected-file-hashes.json').read_text())
changed=[n for n,digest in guard.items() if not (ROOT/n).is_file() or hashlib.sha256((ROOT/n).read_bytes()).hexdigest()!=digest]
assert not changed,changed
unmatched=HERE/'unmatched-probes/fn_8017DF94'
unmatched_result=json.loads((unmatched/'result.json').read_text())
assert unmatched_result['status']=='diff' and unmatched_result['actual_size']==304
assert unmatched_result['mismatched_bytes']==123
for n,digest in unmatched_result['files'].items():
 assert hashlib.sha256((unmatched/n).read_bytes()).hexdigest()==digest
 assert (unmatched/n).read_bytes()==(ROOT/'scratch'/UNIT/n).read_bytes()
result=dict(unit=UNIT,section='.text',start=f'0x{START:08X}',end=f'0x{END:08X}',functions=len(functions),bytes=END-START,exact_function_coverage=True,ascending_function_boundaries=True,unique_new_unit_names=True,text_only_fragment_agrees=True,existing_source_absent=True,all_scoped_bytes_equal_original_dol=True,related_functions=len(related),all_related_bytes_equal_original_dol=True,callback_roots=8,callback_closure_covers_all=True,compiler=dict(compiler='prodg',version='3.9.3',flags=['-c','-O3']),probes=checked,exact_probe_bytes=sum(p['bytes'] for p in checked),current_source_header_notes_and_input_hashes_match_receipts=True,primary_probe='fn_8017FE64',dol_sha1=hashlib.sha1(dol).hexdigest(),canonical_changes_applied=False,full_dol_relink='Not run: reserved for harness application after independent review',validation='passed')
result.update(protected_tracked_files=len(guard),protected_file_changes=changed,
 all_referenced_symbol_data_matches_dol=True,unmatched_probe_retained=True,
 unmatched_probe_admission_credit=False,related_outside_scope=related_outside,
 related_overlapping_scoped_helpers=len(related)-related_outside)
(HERE/'coverage.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result,indent=2))
