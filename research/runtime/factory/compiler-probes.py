from pathlib import Path
import subprocess,os,json
from tools.relink import read_elf_section_data,read_asm_function_bytes
root=Path.cwd();out=root/'scratch/runtime-admission';results=[]
for name,code in [('func_801B7E04','float func_801B7E04(float x,float y) { union {float f; unsigned int i;} u; unsigned int a,b; u.f=x;a=u.i;u.f=y;b=u.i;u.i=(a&0x7fffffff)|(b&0x80000000);return u.f;}'),('func_801B8CF4','void func_801B8CF4(unsigned char *s) { int i=0,j; while(s[i])i++;j=0;i--;while(j<i){unsigned char c=s[i];s[i]=s[j];s[j]=c;j++;i--;} }')]:
 src=out/(name+'.c');src.write_text(code)
 for version in ['3.5','3.7','3.9.3']:
  obj=out/(name+'-'+version+'.o');env=dict(os.environ,SN_NGC_PATH='build/tools/compilers/ProDG/'+version)
  p=subprocess.run(['build/native-tools/wibo',env['SN_NGC_PATH']+'/ngccc.exe','-c','-O3','-o',str(obj.relative_to(root)),str(src.relative_to(root))],env=env,capture_output=True,text=True)
  if p.returncode:results.append(dict(function=name,version=version,error=p.stdout+p.stderr));continue
  actual=read_elf_section_data(obj,'.text');expected=read_asm_function_bytes(Path('build/GVJE08/asm/runtime/msl.s'),name)
  results.append(dict(function=name,version=version,size=len(actual),expected=len(expected),diff=sum(a!=b for a,b in zip(actual,expected))+abs(len(actual)-len(expected)),match=actual==expected))
(out/'probes.json').write_text(json.dumps(results,indent=2));print(json.dumps(results,indent=2))
