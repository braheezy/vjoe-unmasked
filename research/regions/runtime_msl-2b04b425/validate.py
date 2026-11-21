#!/usr/bin/env python3
"""Read-only proposal/input checks; writes this report's compact receipt only.
Does not call scope(), Queue, build, compiler setup, matching or promotion.
"""
from pathlib import Path
import sys,os,json,re,hashlib,struct
ROOT=Path(__file__).resolve().parents[3]
sys.path.insert(0,str(ROOT))
from harness.regions import validate_plan
from tools.compiler_config import game_c_compiler
HERE=Path(__file__).resolve().parent

def run():
 os.chdir(ROOT)
 bounds={'unit':'runtime/msl','section':'.text','start':0x801b02ac,'end':0x801bd9e0}
 plan=json.loads((HERE/'proposal.json').read_text())
 segments=validate_plan(ROOT,plan,bounds)
 fs=json.loads((HERE/'artifacts/functions.json').read_text());cov=json.loads((HERE/'artifacts/coverage.json').read_text())
 assert sum(len(s['functions']) for s in segments)==len(fs)==211
 assert sum(s['end']-s['start'] for s in segments)==55092
 assert not any(s['factory_ready'] for s in segments)
 assert all(s['probe_function']=='' for s in segments)
 frag=(HERE/'proposal.splits.txt').read_text()
 assert not re.search(r'\.(?:rodata|data|sdata2?|sbss2?|bss)\b',frag)
 observed=re.findall(r'^(\S+):\n\s+\.text\s+start:(0x[0-9A-F]+) end:(0x[0-9A-F]+)',frag,re.M)
 expected=[(s['unit'],hex(s['start']).upper().replace('0X','0x'),hex(s['end']).upper().replace('0X','0x')) for s in segments]
 assert observed==expected
 dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes()
 assert hashlib.sha1(dol).hexdigest()==cov['dol_sha1']=='d146bb1d3ee33a3350a5c22117f64b65cd19296d'
 # Reconstruct the entire scope directly from the DOL, and verify every raw asm word.
 words=[]
 for line in (ROOT/'build/GVJE08/asm/runtime/msl.s').read_text().splitlines():
  m=re.match(r'/\* ([0-9A-F]{8}) [0-9A-F]+  ((?:[0-9A-F]{2} ){3}[0-9A-F]{2}) \*/',line)
  if m:words.append((int(m[1],16),bytes.fromhex(m[2])))
 assert [a for a,b in words]==list(range(bounds['start'],bounds['end'],4))
 for i in range(18):
  off,lo,n=[struct.unpack_from('>I',dol,k+i*4)[0] for k in (0,0x48,0x90)]
  if lo<=bounds['start'] and bounds['end']<=lo+n:
   raw=dol[off+bounds['start']-lo:off+bounds['end']-lo];break
 else:raise ValueError('No DOL section contains scope')
 assert b''.join(b for a,b in words)==raw
 proofdir=HERE/'probes/func_801B02C4';proof=json.loads((proofdir/'diagnostic-result.json').read_text())
 assert proof['status']=='match' and proof['expected_size']==proof['actual_size']==116 and proof['mismatched_bytes']==0
 assert proof['expected_sha256']==proof['actual_sha256']
 for ext,field in [('.c','source_sha256'),('.h','header_sha256')]:
  saved=proofdir/('func_801B02C4'+ext)
  assert hashlib.sha256(saved.read_bytes()).hexdigest()==proof[field]
  assert saved.read_bytes()==(ROOT/'scratch/runtime/msl'/saved.name).read_bytes()
 settings=game_c_compiler()
 assert proof['compiler']==settings['compiler'] and proof['version']==settings['version'] and proof['flags']==settings['flags']==['-c','-O3']
 assert 'no compiler profile assigned' in (proofdir/'required-try.log').read_text()
 index=next(i for i,(a,b) in enumerate(words) if a==0x801b02c4)
 assert hashlib.sha256(b''.join(b for a,b in words[index:index+29])).hexdigest()==proof['expected_sha256']
 src=json.loads((HERE/'source-comparison.json').read_text())
 assert sum(len(c['coefficients']) for c in src['math_comparisons'])==32
 assert all(c['all_selected_coefficients_present'] for c in src['math_comparisons'])
 summary=[]
 for s in segments:
  summary.append({'unit':s['unit'],'start':f"0x{s['start']:08X}",'end':f"0x{s['end']:08X}",'bytes':s['end']-s['start'],'sized_functions':len(s['functions']),'factory_ready':s['factory_ready']})
 protected={}
 for rel in ['config/GVJE08/splits.txt','config/GVJE08/symbols.txt','config/GVJE08/compiler.json','config/GVJE08/functions.json','tools/decomp_function.py','tools/compiler_config.py','tools/relink.py','harness/region_session.py','harness/regions.py']:
  protected[rel]=hashlib.sha256((ROOT/rel).read_bytes()).hexdigest()
 receipt={'scope':bounds,'status':'validated research-only proposal','original_dol_sha1':cov['dol_sha1'],'scope_sha256':hashlib.sha256(raw).hexdigest(),'verified_original_bytes':len(raw),'sized_functions':len(fs),'size_unspecified_function_labels':cov['size_unspecified_function_labels'],'non_function_extent_bytes':sum(x['bytes'] for x in cov['outside_function_extents']),'coverage_contiguous':True,'boundary_and_name_validation':'harness.regions.validate_plan passed; no Queue/scope/application/build invoked','split_fragment_matches_proposal':True,'proposed_data_changes':False,'segments':summary,'factory_ready_functions':0,'identified_game_functions_deferred_by_original_unit_profile_gate':2,'required_probe':{'function':'func_801B02C4','status':'blocked before compilation','command':'python3 tools/decomp_function.py try runtime/msl func_801B02C4','reason':'runtime/msl: no compiler profile assigned; classify this library unit first','log':'probes/func_801B02C4/required-try.log'},'supplemental_diagnostic':{'function':proof['function'],'status':proof['status'],'compiler':proof['compiler'],'version':proof['version'],'flags':proof['flags'],'bytes':116,'sha256':proof['expected_sha256'],'is_ordinary_required_scratch_proof':False,'receipt':'probes/func_801B02C4/diagnostic-result.json'},'source_family_constants_compared':32,'prior_ppc_exact_target_hashes_rechecked':len(src['ppc_prior_exact_rechecked_against_original']),'full_dol_build':'not run (outside research scope)','canonical_edits':'none requested or performed; hashes below record current inputs, not a claim of comparison with Git HEAD','input_sha256':protected}
 (HERE/'verification.json').write_text(json.dumps(receipt,indent=2)+'\n')
 print(json.dumps({k:receipt[k] for k in ['status','verified_original_bytes','sized_functions','non_function_extent_bytes','factory_ready_functions','identified_game_functions_deferred_by_original_unit_profile_gate','segments']},indent=2))
if __name__=='__main__':run()
