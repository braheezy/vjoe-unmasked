"""Research probe: run inside the Lima VM at /work; see README.md.

Writes only scratch/mkdd-sdk-comparison. No canonical replacements.
"""
import json,subprocess,sys,time
from pathlib import Path
base=Path('/work/scratch/mkdd-sdk-comparison');src=base/'upstream'
flags=['-nodefaults','-proc','gekko','-align','powerpc','-enum','int','-fp','hardware','-Cpp_exceptions','off','-inline','auto','-pragma','cats off','-pragma','warn_notinlined off','-use_lmw_stmw','on','-common','on','-maxerrors','1','-nosyspath','-RTTI','off','-fp_contract','on','-multibyte','-i',str(src/'include'),'-i',str(src/'libs/PowerPC_EABI_Support/include'),'-DBUILD_VERSION=1','-DVERSION_Release_eu','-DMATCHING=1','-lang=c','-fp','fmadd','-fp_contract','off','-char','signed','-str','reuse','-common','off','-O4,p']
files=[Path(p) for p in sys.argv[1:]] or sorted((src/'libs/dolphin').glob('*/*.c'))
results=[]
for i,p in enumerate(files):
 if not p.is_absolute():p=src/p
 if p.stat().st_size==0:continue
 if p.parent.name in ('ip','eth','gd','lg','hio','odenotstub','amcstubs'):continue
 rel=p.relative_to(src/'libs');obj=base/'objects'/rel.with_suffix('.o');obj.parent.mkdir(parents=True,exist_ok=True)
 cmd=['/work/build/native-tools/wibo','/work/build/tools/compilers/GC/1.2.5n/mwcceppc.exe',*flags,'-c',str(p),'-o',str(obj)]
 r=subprocess.run(cmd,cwd=src,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 obj.with_suffix('.log').write_text(r.stdout)
 results.append(dict(source=str(rel),object=str(obj),exit_code=r.returncode,command=cmd))
 print(i,p.name,'OK' if r.returncode==0 else r.stdout[-800:],flush=True)
(base/'compile-results.json').write_text(json.dumps(results,indent=2))
