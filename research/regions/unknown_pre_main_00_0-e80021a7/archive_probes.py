"""Archive current exact C/header/notes and compact receipts; raw outputs stay local."""
from pathlib import Path
import hashlib,json,shutil,subprocess
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
ORIGINAL='unknown/pre_main_00_0'
NAMES=['fn_800036E8','fn_80006D98','fn_8000783C','fn_80008AAC','fn_80009080','fn_8000A3F0','fn_8000AE3C','fn_8000B844','fn_80011488','fn_80012724','fn_8000C14C']
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
 inventory=json.loads((HERE/'artifacts/inventory.json').read_text())
 proofs=[]
 for name in NAMES:
  scratch=ROOT/'scratch'/ORIGINAL
  experiments=[]
  for path in (scratch/name/'experiments').glob('*/result.json'):
   r=json.loads(path.read_text())
   if r['status']!='match':continue
   if all(digest(scratch/f)==h for f,h in r['files'].items()):experiments.append((r['created_at'],path,r))
  _,path,r=max(experiments,key=lambda t:t[0])
  assert r['compiler']=='prodg' and r['compiler_version']=='3.9.3' and r['flags']==['-c','-O3']
  for f,h in r['inputs'].items():assert digest(ROOT/f)==h,(name,f)
  expected=(path.parent/'expected.bin').read_bytes();actual=(path.parent/'actual.bin').read_bytes()
  f=next(f for f in inventory if f['name']==name)
  assert expected==actual and len(actual)==f['size']>=32
  assert hashlib.sha256(actual).hexdigest()==f['linked_sha256']==r['actual_sha256']
  archive=HERE/'probes'/name;archive.mkdir(parents=True,exist_ok=True)
  for suffix in ['.c','.h','.notes.md']:
   src=scratch/(name+suffix)
   assert digest(src)==r['files'][src.name]
   shutil.copy2(src,archive/src.name)
  shutil.copy2(path,archive/'result.json')
  generated=HERE/'artifacts/probes'/name;generated.mkdir(parents=True,exist_ok=True)
  shutil.copy2(path.parent/'expected.bin',generated/'expected.bin')
  shutil.copy2(path.parent/'actual.bin',generated/'actual.bin')
  cmd=['powerpc-linux-gnu-objdump','-D','-b','binary','-m','powerpc','-EB',f'--adjust-vma={f["address"]}',str(generated/'actual.bin')]
  (generated/'relocated-disassembly.txt').write_text(subprocess.check_output(cmd,text=True))
  proofs.append(dict(function=name,address=f'0x{f["address"]:08X}',bytes=len(actual),status='match',compiler='prodg',version='3.9.3',flags=['-c','-O3'],sha256=f['linked_sha256'],receipt=path.relative_to(ROOT).as_posix(),archived_receipt=(archive/'result.json').relative_to(HERE).as_posix(),source_hashes=r['files'],created_at=r['created_at']))
 (HERE/'compiler-probes.json').write_text(json.dumps(proofs,indent=2)+'\n')
 history=[]
 for path in sorted((ROOT/'scratch'/ORIGINAL).glob('*/experiments/*/result.json')):
  r=json.loads(path.read_text());keys=['function','compiler','compiler_version','flags','created_at','status','expected_size','actual_size','mismatched_bytes','error']
  history.append(dict(receipt=path.relative_to(ROOT).as_posix(),**{k:r[k] for k in keys if k in r}))
 (HERE/'artifacts/probe-history.json').write_text(json.dumps(history,indent=2)+'\n')
 compiler=ROOT/'build/tools/compilers/ProDG/3.9.3/ngccc.exe'
 (HERE/'artifacts/compiler-inputs.json').write_text(json.dumps(dict(compiler_config_sha256=digest(ROOT/'config/GVJE08/compiler.json'),compiler_path=compiler.relative_to(ROOT).as_posix(),compiler_executable_sha256=digest(compiler),oracle_tools={f:digest(ROOT/f) for f in ['tools/decomp_function.py','tools/relink.py','tools/compiler_config.py']},original_object_sha256=digest(ROOT/'build/GVJE08/obj/unknown/pre_main_00_0.o')),indent=2)+'\n')
 plan=json.loads((HERE/'proposal.json').read_text())
 plan['summary']='Mapped all 149 functions / 63,940 bytes into five reconstructed game-service groups. Eleven fresh ordinary ProDG 3.9.3 -O3 probes match 1,520 bytes exactly; every segment has a substantial primary probe. Report, complete function map, compiler receipts and text-only split proposal are saved under research/regions/unknown_pre_main_00_0-e80021a7/. Proposed admission awaits independent review; canonical files and data ownership are unchanged.'
 plan['segments'][0]['probe_function']='fn_800036E8'
 plan['segments'][0]['evidence'][2]='0x800036E8: exact 204-byte camera clip stepper with frame indexing, six-float call, degrees-to-radians arithmetic and sequence end branch; corroborated by exact 64-byte 0x80006D98 and 132-byte 0x8000783C probes.'
 plan['segments'][0]['reason']=plan['segments'][0]['reason'].replace('two independent exact float/branch probes','three independent exact sequence/float/branch probes')
 plan['segments'][3]['evidence'][1]='0x8000B298 and 0x8000B424 dispatch static transfer-backend/request-stage tables at 0x8020E700 and 0x8020E708. 0x8000C0BC reads disc-error text pointers from 0x80213FD8; 0x8000C0F8 calls the glyph helper; 0x8000B9D8 invokes message rendering.'
 for segment in plan['segments']:
  proof=next(p for p in proofs if p['function']==segment['probe_function'])
  segment['evidence']=[s for s in segment['evidence'] if not s.startswith('Pinned ProDG 3.9.3 -c -O3 primary proof:')]
  if segment['unit']=='game/disc_loader_and_loading_display':
   segment['reason']=segment['reason'].replace('Two exact pinned C probes support admission.', 'Three exact pinned C probes, including the shared glyph helper, support admission.')
   glyph='0x8000C14C: supplementary exact 92-byte glyph-image helper with an advanced-text-pointer return, confirming pinned C codegen in the shared font portion; see research/regions/unknown_pre_main_00_0-e80021a7/probes/fn_8000C14C/result.json.'
   if glyph not in segment['evidence']:segment['evidence'].append(glyph)
  # Replace old scratch experiment paths with the final current receipt.
  segment['evidence']=[__import__('re').sub(r'scratch/unknown/pre_main_00_0/'+proof['function']+r'/experiments/[0-9a-f]+/result.json',proof['receipt'],s) for s in segment['evidence']]
  segment['evidence'].append(f"Pinned ProDG 3.9.3 -c -O3 primary proof: {proof['bytes']} exact relocated bytes; {proof['receipt']}; archived C/header/notes and receipt: research/regions/unknown_pre_main_00_0-e80021a7/probes/{proof['function']}/.")
 (HERE/'proposal.json').write_text(json.dumps(plan,indent=2)+'\n')
 print(json.dumps(dict(exact_probes=len(proofs),exact_bytes=sum(p['bytes'] for p in proofs),experiments=len(history))))
if __name__=='__main__':main()
