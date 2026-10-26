"""Display instruction-aligned probe differences; do not mask comparison bytes."""
from pathlib import Path
import subprocess,difflib,json,sys,re
S=Path('scratch/unknown/game_systems_0')
f=sys.argv[1];ex=sorted((S/f/'experiments').glob('*/result.json'),key=lambda p:p.stat().st_mtime)[-1].parent
print(ex)
def dis(n):
 s=subprocess.check_output(['powerpc-linux-gnu-objdump','-D','-b','binary','-m','powerpc:common','-EB',str(ex/(n+'.bin'))],text=True)
 return [' '.join(l.split('\t')[2:]).strip() for l in s.splitlines() if re.match(r'^\s+[\da-f]+:\s',l)]
a,b=dis('expected'),dis('actual');print('\n'.join(difflib.unified_diff(a,b,fromfile='expected instructions',tofile='actual instructions',n=5)))
