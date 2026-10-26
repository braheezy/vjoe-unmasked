from pathlib import Path
import json,sys,re
P=Path(__file__).resolve().parent
F=json.loads((P/'artifacts/inventory.json').read_text())
for fn in sys.argv[1:]:
 f=next(f for f in F if f['name']==fn);print('\n'+fn+' '+str(f['size'])+' bytes')
 for i in f['instructions']:
  s=i['instruction'];op=s.split()[0]
  if op in ('bl','blrl','mtlr','stb','sth','cmpwi','cmplwi','cmpw','cmplw','andi.','andis.','oris','ori','lwzx','lhzx','lbzx') or (op in ('lwz','lbz','lha') and re.search(r'0x(?:9[0-3]|[a-f][0-9a-f]|120|124|128|144|158|159|200)\(',s)) or ('lbl_' in s and '8024' in s) or (op=='stfs' and '(r1)' not in s):
   print(f'{i["pc"]:08X}: {s}')
