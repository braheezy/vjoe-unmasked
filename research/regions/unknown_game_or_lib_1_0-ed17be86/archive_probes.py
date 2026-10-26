"""Preserve selected exact scratch snapshots and compact provenance receipts."""
from pathlib import Path
import json,hashlib,shutil
P=Path(__file__).resolve().parent;R=P.parents[2];scratch=R/'scratch/unknown/game_or_lib_1_0';probes=[]
SELECT=[('fn_80161938','e27521b0dde24c6dab6b3c6997eeee7c'),('fn_80169848','6191078982cc40bf9b1211674a559095'),('fn_8016F14C','d9675c2db3df480aa92adcab87d1fe52'),('fn_80179E30','25395aaad446444b9af5012d173411b3')]
for fn,eid in SELECT:
 d=P/'probes'/fn;d.mkdir(parents=True,exist_ok=True);e=scratch/fn/'experiments'/eid;result=json.loads((e/'result.json').read_text());assert result['status']=='match' and result['mismatched_bytes']==0
 for ext in ['c','h','notes.md']:
  name=fn+'.'+ext;assert (scratch/name).read_bytes()==(e/name).read_bytes();shutil.copyfile(e/name,d/name)
 shutil.copyfile(e/'result.json',d/'result.json');expected=(e/'expected.bin').read_bytes();actual=(e/'actual.bin').read_bytes();assert actual==expected and len(actual)>=32
 probes.append(dict(function=fn,bytes=len(actual),experiment=eid,scratch=str((scratch/(fn+'.c')).relative_to(R)),header=str((scratch/(fn+'.h')).relative_to(R)),result=str((d/'result.json').relative_to(R)),source_sha256=hashlib.sha256((d/(fn+'.c')).read_bytes()).hexdigest(),header_sha256=hashlib.sha256((d/(fn+'.h')).read_bytes()).hexdigest(),original_linked_sha256=hashlib.sha256(expected).hexdigest(),compiled_relocated_sha256=hashlib.sha256(actual).hexdigest(),status='match',mismatched_bytes=0))
tools=['build/native-tools/wibo']+[f'build/tools/compilers/ProDG/3.9.3/{n}' for n in ['ngccc.exe','cc1.exe','CPP.exe','NgcAs.exe']]
receipt=dict(compiler='prodg',version='3.9.3',flags=['-c','-O3'],total_exact_bytes=sum(r['bytes'] for r in probes),primary_probe='fn_80169848',probes=probes,tools=[dict(path=t,sha256=hashlib.sha256((R/t).read_bytes()).hexdigest()) for t in tools],limits='C compatibility and exact relocated bytes for four functions; no unique historical compiler/source-language identification, no promotion or full-DOL build.')
(P/'compiler-evidence.json').write_text(json.dumps(receipt,indent=2)+'\n');print('Archived',len(probes),'exact probes;',receipt['total_exact_bytes'],'bytes')
