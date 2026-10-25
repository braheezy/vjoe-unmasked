"""Preserve the directly traced field-identification clue and installed tool provenance."""
from pathlib import Path
import json,hashlib
P=Path(__file__).resolve().parent; R=P.parents[2];A=P/'artifacts'
fs=json.loads((A/'inventory.json').read_text());byname={f['name']:f for f in fs}
evidence=[]
for name,lo,hi in [('fn_80186AE0',0x801871C4,0x80187330),('fn_8018D1FC',0x8018D390,0x8018D3E0),('fn_80183AD4',0x80183CE0,0x80183DDC)]:
 evidence.append(dict(function=name,start=hex(lo),end=hex(hi),instructions=[i for i in byname[name]['instructions'] if lo<=i['pc']<hi]))
(A/'difficulty-identification.json').write_text(json.dumps(dict(observation='Difficulty menu confirms context+F1 = event selection byte+92 + 1. Enum labels unresolved.',context_pointer='0x803381B0',menu_string='0x8020CB08',string='SELECT DIFFICULTY',store_pc='0x80187320',evidence=evidence),indent=2)+'\n')
paths=['build/native-tools/wibo']+[f'build/tools/compilers/ProDG/3.9.3/{n}' for n in ['ngccc.exe','cc1.exe','CPP.exe','NgcAs.exe']]
(P/'tool-provenance.json').write_text(json.dumps(dict(compiler='prodg',version='3.9.3',flags=['-c','-O3'],tools=[dict(path=p,sha256=hashlib.sha256((R/p).read_bytes()).hexdigest()) for p in paths]),indent=2)+'\n')
print('Preserved menu/store/consumer instruction chain and installed tool hashes.')
