"""Bounded equivalent store-order probes; ordinary oracle, pinned compiler."""
from pathlib import Path
import itertools,subprocess,json
p=Path('scratch/unknown/pre_main_05_1'); n='fn_800AC39C';c=p/(n+'.c')
s=c.read_text(); first=s[:s.index('        F(child,0x6c)')];last=s[s.index('        fn_800FE8C0'):];groups=['F(child,0x6c)=-1.5707963705062866f;','F(child,0x80)=F(child,0x7c)=F(child,0x78)=0.3f;','F(child,0x7f0)=3.0f;','F(child,0x2d4)=F(actor,0x2d4);']
best=(99999,s);rows=[]
for order in itertools.permutations(groups):
 candidate=first+'\n'.join('        '+x for x in order)+'\n'+last;c.write_text(candidate)
 r=subprocess.run(['python3','tools/decomp_function.py','try','unknown/pre_main_05_1',n],capture_output=True,text=True)
 records=sorted((p/n/'experiments').glob('*/result.json'),key=lambda x:json.loads(x.read_text())['created_at']);record=json.loads(records[-1].read_text());score=record.get('mismatched_bytes',99999)+abs(record.get('actual_size',0)-184)*10
 rows.append(dict(order=order,score=score,receipt=str(records[-1])))
 if score<best[0]:best=(score,candidate);print('best',score,str(records[-1]),flush=True)
 if record['status']=='match':break
c.write_text(best[1]);Path(__file__).with_name('artifacts').joinpath('store-order-search.json').write_text(json.dumps(rows,indent=2)+'\n')
print('finished',len(rows),'best',best[0],flush=True)
