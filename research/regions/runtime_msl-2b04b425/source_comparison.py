#!/usr/bin/env python3
"""Read existing donor sources and compact prior receipts; never compile.
Emits a small durable source-comparison receipt plus local supporting tables.
"""
from pathlib import Path
import json,re,struct,hashlib
ROOT=Path(__file__).resolve().parents[3]
HERE=Path(__file__).resolve().parent
DONOR=Path('/work/scratch/mkdd-sdk-comparison/upstream')
MATH=DONOR/'libs/PowerPC_EABI_Support/src/MSL_C/MSL_Common_Embedded/Math/Double_precision'

def run():
 data=json.loads((HERE/'artifacts/data.json').read_text())
 fs=json.loads((HERE/'artifacts/functions.json').read_text());byname={f['name']:f for f in fs}
 rows=[]
 for filename,target,names in [
  ('e_asin.c','func_801B40E4',['pS0','pS1','pS2','pS3','pS4','pS5','qS1','qS2','qS3','qS4','pio2_hi','pio2_lo','pio4_hi']),
  ('k_cos.c','func_801B5F4C',['C1','C2','C3','C4','C5','C6']),
  ('k_sin.c','func_801B6040',['S1','S2','S3','S4','S5','S6']),
  ('e_rem_pio2.c','func_801B60EC',['invpio2','pio2_1','pio2_1t','pio2_2','pio2_2t','pio2_3','pio2_3t'])]:
  p=MATH/filename;src=p.read_text();refs={r['symbol'] for r in byname[target]['refs'] if r['symbol'] in data}
  found=[]
  for name in names:
   m=re.search(r'\b'+name+r'\s*=\s*([+-]?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?)',src)
   if not m:raise ValueError((filename,name))
   bits=struct.pack('>d',float(m[1])).hex()
   matches=[{'symbol':n,'address':data[n]['address'],'references':[r['pc'] for r in byname[target]['refs'] if r['symbol']==n]} for n in refs if data[n]['hex32'].startswith(bits)]
   found.append({'source_name':name,'source_literal':m[1],'bits':bits,'target_refs':matches})
  rows.append({'donor':str(p.relative_to(DONOR)),'donor_sha256':hashlib.sha256(p.read_bytes()).hexdigest(),'target':target,'all_selected_coefficients_present':all(x['target_refs'] for x in found),'coefficients':found,'limits':'Constant and algorithm correspondence only; no donor compiler equality. Shared fdlibm ancestry does not identify MSL, newlib release, or original filename.'})
 ppc=[];recordpath=ROOT/'research/sdk/mkdd-comparison/functions.jsonl'
 for l in recordpath.read_text().splitlines():
  r=json.loads(l)
  matches=[c for c in r.get('candidates',[]) if c.get('unit')=='runtime/msl']
  if len(matches)!=1 or r.get('source')!='dolphin/base/PPCArch.c' or r.get('size',0)<=4:continue
  c=matches[0];f=byname[c['name']]
  assert c['original_sha256']==f['sha256']
  ppc.append({'identity':r['name'],'address':c['address'],'size':r['size'],'original_sha256':f['sha256'],'raw_exact':c.get('raw_exact',False),'check':r.get('exact_check'),'source':r['source']})
 extra=[]
 for relative in ['libs/dolphin/base/PPCArch.c','libs/dolphin/os/OS.c','libs/PowerPC_EABI_Support/src/Runtime/__va_arg.c']:
  p=DONOR/relative;extra.append({'path':relative,'sha256':hashlib.sha256(p.read_bytes()).hexdigest()})
 receipt={'upstream':'https://github.com/doldecomp/mkdd/tree/1d2918ca577817ba431baddb78dda24831e0e0bb','local_root':str(DONOR),'provenance':'Existing pinned donor snapshot; no source/tool downloads or fresh library compilation. See research/sdk/mkdd-comparison/provenance.json.','math_comparisons':rows,'ppc_prior_exact_rechecked_against_original':ppc,'other_inspected_sources':extra,'abi_va_arg_difference':'Original 0x801B3188 adds a type==4 path aligning stack storage to 16 bytes; this local donor __va_arg.c has no such branch. No exact source identity claimed.','os_semantic_comparisons':{'0x801BD72C':'__OSFPRInit (scalar/paired register initialization)','0x801BD854':'OSGetConsoleType (BootInfo->consoleType/default Arthur)','0x801BD87C':'ClearArena (preserve reboot-saved arena span)','0x801BD9A4':'InquiryCallback (deviceCode OR 0x8000 or 1 at low-memory device-code slot)'},'os_limits':'Structural source correspondence; no fresh compile or full-byte proof for these OS functions. Prior InquiryCallback is only a relocation-pattern candidate.'}
 (HERE/'source-comparison.json').write_text(json.dumps(receipt,indent=2)+'\n')
 print('math coefficients',[(r['target'],len(r['coefficients']),r['all_selected_coefficients_present']) for r in rows]);print('PPC previous exact functions rechecked',len(ppc))
if __name__=='__main__':run()
