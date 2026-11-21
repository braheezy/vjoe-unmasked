#!/usr/bin/env python3
"""Diagnostic ProDG compilation against original runtime/msl bytes.
The required ordinary `try runtime/msl ...` currently refuses the unassigned
library container BEFORE compiling. This script is additional research only:
it selects the unchanged game-C configuration explicitly as a hypothesis for
observed game functions, uses existing relocation/original-byte routines, and
writes only scratch and this report. Its results DO NOT make a factory proof.
"""
from pathlib import Path
import sys,hashlib,json,subprocess,os,shutil
ROOT=Path(__file__).resolve().parents[3]
sys.path.insert(0,str(ROOT))
from tools.compiler_config import game_c_compiler,compiler_command
from tools.relink import read_asm_function_bytes,read_function_metadata,read_asm_text_base,read_elf_section_data,apply_compiled_relocations,read_symbol_addresses

def run(name='func_801B02C4'):
 os.chdir(ROOT)
 src=Path('scratch/runtime/msl')/(name+'.c')
 out=Path('scratch/runtime/msl')/name/'diagnostic'
 out.mkdir(parents=True,exist_ok=True)
 settings=game_c_compiler()
 exe,env=compiler_command(Path('build/tools/compilers'),settings)
 # Never call tool setup or modify installed tools.
 assert (exe.parent/'sn.ini').read_text()=='assembler_name=ngcasm.exe\nopt_assembler_name=ngcasm.exe\n'
 cmd=[str(Path('build/native-tools/wibo')),str(exe),*settings['flags'],'-o',str(out/(name+'.o')),str(src)]
 res=subprocess.run(cmd,env={**os.environ,**env},text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
 (out/'compile.log').write_text(res.stdout)
 rec={'function':name,'original_unit':'runtime/msl','status':'error','purpose':'diagnostic only; ordinary original-unit profile gate still blocks admission','compiler':settings['compiler'],'version':settings['version'],'flags':settings['flags'],'command':cmd,'source_sha256':hashlib.sha256(src.read_bytes()).hexdigest(),'header_sha256':hashlib.sha256(src.with_suffix('.h').read_bytes()).hexdigest(),'compiler_sha256':hashlib.sha256(exe.read_bytes()).hexdigest(),'returncode':res.returncode}
 if res.returncode==0:
  asm=Path('build/GVJE08/asm/runtime/msl.s');obj=out/(name+'.o');orig=Path('build/GVJE08/obj/runtime/msl.o')
  m=read_function_metadata(asm)[name]
  actual=bytearray(read_elf_section_data(obj,'.text'))
  try:
   apply_compiled_relocations(obj,actual,read_symbol_addresses(Path('config/GVJE08/symbols.txt')),base_address=read_asm_text_base(asm)+m['offset'],original_object=orig,original_offset=m['offset'],original_size=m['size'])
   expected=read_asm_function_bytes(asm,name)
   (out/'expected.bin').write_bytes(expected);(out/'actual.bin').write_bytes(actual)
   rec.update(status='match' if actual==expected else 'diff',expected_size=len(expected),actual_size=len(actual),mismatched_bytes=sum(a!=b for a,b in zip(actual,expected))+abs(len(actual)-len(expected)),expected_sha256=hashlib.sha256(expected).hexdigest(),actual_sha256=hashlib.sha256(actual).hexdigest(),original_object_sha256=hashlib.sha256(orig.read_bytes()).hexdigest(),differences=[{'offset':i,'expected':a,'actual':b} for i,(a,b) in enumerate(zip(expected,actual)) if a!=b][:64])
  except ValueError as e:rec['error']=str(e)
 (out/'result.json').write_text(json.dumps(rec,indent=2)+'\n')
 print(json.dumps(rec,indent=2))
if __name__=='__main__':run(sys.argv[1] if len(sys.argv)>1 else 'func_801B02C4')
