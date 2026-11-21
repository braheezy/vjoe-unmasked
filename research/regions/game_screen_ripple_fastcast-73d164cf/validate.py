"""Read-only coverage/receipt validation; writes only this session's receipt."""
from pathlib import Path
import hashlib,json,re,struct,sys
ROOT=Path(__file__).resolve().parents[3]
SESSION=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT))
from harness.regions import validate_plan
from tools.relink import read_asm_function_bytes
plan=json.loads((SESSION/'proposal.json').read_text())
bounds=dict(unit='game/screen_ripple_fastcast',section='.text',start=0x801AA158,end=0x801AA610)
segments=validate_plan(ROOT,plan,bounds)
assert len(segments)==1 and len(segments[0]['functions'])==1
assert segments[0]['functions'][0]==dict(name='fn_801AA158',address=0x801AA158,size=1208)
assert set(plan)=={'unit','summary','segments'}
assert set(plan['segments'][0])=={'unit','start','end','category','confidence','factory_ready','probe_function','evidence','reason'}
fragment=(SESSION/'proposal.splits.txt').read_text()
assert re.search(r'^game/screen_ripple_fastcast:\n\s+\.text\s+start:0x801AA158 end:0x801AA610\s*$',fragment,re.M)
assert len(re.findall(r'^\s*\.[a-z]',fragment,re.M))==1
receipt=json.loads((SESSION/'probes/fn_801AA158/result.json').read_text())
assert receipt['status']=='match' and receipt['expected_size']==receipt['actual_size']==1208
assert receipt['mismatched_bytes']==0 and receipt['differences']==[]
original=read_asm_function_bytes(ROOT/'build/GVJE08/asm/game/screen_ripple_fastcast.s','fn_801AA158')
sha=lambda b:hashlib.sha256(b).hexdigest()
assert sha(original)==receipt['target_sha256']==receipt['actual_sha256']
for name,digest in receipt['files'].items():
    assert sha((SESSION/'probes/fn_801AA158'/name).read_bytes())==digest
    assert sha((ROOT/'scratch/game/screen_ripple_fastcast'/name).read_bytes())==digest
for name,digest in receipt['inputs'].items():assert sha((ROOT/name).read_bytes())==digest
config=json.loads((ROOT/'config/GVJE08/compiler.json').read_text())
assert (config['compiler'],config['version'],config['flags'])==('prodg','3.9.3',['-c','-O3'])
assert not (ROOT/'src/game/screen_ripple_fastcast.c').exists()
assert not (ROOT/'asm/nonmatchings/game/screen_ripple_fastcast').exists()
# Check copied original assembly bodies and interpretation of the clamp/reset values.
raw=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes();h=struct.unpack('>64I',raw[:256])
def mem(a,n):
    for i in range(18):
        if h[i+18]<=a and a+n<=h[i+18]+h[i+36]:return raw[h[i]+a-h[i+18]:h[i]+a-h[i+18]+n]
    raise ValueError(hex(a))
assert mem(bounds['start'],1208)==original
assert struct.unpack('>f',mem(0x8020D7D8,4))[0]==0.0
assert struct.unpack('>f',mem(0x8020DD60,4))[0]==0.0
body_check=json.loads((SESSION/'artifacts/saved-body-validation.json').read_text())
for body in body_check['bodies']:assert sha(mem(int(body['start'],16),body['bytes']))==body['sha256']
assert hashlib.sha1(raw).hexdigest()=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
result=dict(status='PASS',coverage=dict(start='0x801AA158',end='0x801AA610',functions=1,bytes=1208,gaps=0,overlaps=0,bisected_functions=0),plan_valid=True,split_fragment_agrees=True,unrelated_name_collisions=False,data_changes_proposed=False,original_dol_sha1=hashlib.sha1(raw).hexdigest(),saved_original_bodies=len(body_check['bodies']),compiler_probe=dict(status='MATCH',bytes=1208,byte_mismatches=0,sha256=sha(original),preserved_source_and_header_match_receipt=True,input_hashes_unchanged=True),existing_scaffold_absent=True,canonical_edits_applied=False,full_dol_build='NOT_RUN: prohibited in standalone research; required during harness application')
(SESSION/'validation.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result))
