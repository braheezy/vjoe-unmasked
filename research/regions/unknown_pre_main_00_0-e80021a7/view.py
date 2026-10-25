"""Read original scoped assembly; print selected original function bodies."""
from pathlib import Path
import re,sys,json
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
def main():
 args=sys.argv[1:]
 name_set={('fn_'+a.upper().replace('0X','')) if not a.startswith('fn_') else a for a in args if not a.startswith('--')}
 compact='--compact' in args
 fns=json.loads((HERE/'artifacts/inventory.json').read_text())
 for f in fns:
  if name_set and f['name'] not in name_set: continue
  print(f"\n# {f['name']}: {f['size']} bytes; end 0x{f['end']:08X}")
  for i in f['instructions']:
   ins=i['instruction']
   if compact and not (re.match(r'(bl|blrl|bctrl|mtlr)\b',ins) or '@' in ins or re.search(r'0x[0-9a-f]{2,}',ins) or ins.startswith(('lbz','lhz','lha','stb','sth','cmplwi','cmpwi'))): continue
   print(f"{i['pc']:08X} {ins}")
if __name__=='__main__': main()
