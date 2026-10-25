"""Preserve current probes and ordinary oracle receipts; never promote anything."""
from pathlib import Path
import json,hashlib,shutil
ROOT=Path(__file__).resolve().parents[3]
OUT=Path(__file__).resolve().parent
SCRATCH=ROOT/'scratch/unknown/pre_main_05_2'
sha=lambda b:hashlib.sha256(b).hexdigest()
proofs=[]
for source in sorted(SCRATCH.glob('fn_*.c')):
    n=source.stem;header=SCRATCH/(n+'.h')
    candidates=[]
    for path in (SCRATCH/n/'experiments').glob('*/result.json'):
        r=json.loads(path.read_text())
        if all(r['files'].get(n+s)==sha((SCRATCH/(n+s)).read_bytes()) for s in ('.c','.h')):
            candidates.append((r['created_at'],path,r))
    assert candidates,n
    _,receipt,r=max(candidates)
    exact=r['status']=='match'
    archive=OUT/('probes' if exact else 'unmatched-probes')/n
    archive.mkdir(parents=True,exist_ok=True)
    for suffix in ('.c','.h'):
        assert (receipt.parent/(n+suffix)).read_bytes()==(SCRATCH/(n+suffix)).read_bytes()
        shutil.copy2(SCRATCH/(n+suffix),archive/(n+suffix))
    note=SCRATCH/(n+'.notes.md')
    text=note.read_text().split('\n## Final region receipt')[0] if note.exists() else f'# {n}\n'
    text+='\n## Final region receipt\n\n'
    text+=f"Ordinary `try unknown/pre_main_05_2 {n}`: **{r['status']}**; expected {r['expected_size']} bytes, actual {r['actual_size']} bytes, {r['mismatched_bytes']} differing bytes. ProDG 3.9.3 `-c -O3`. Receipt: `{receipt.relative_to(ROOT)}`. No promotion.\n"
    text+='\nC/header files are the exact saved experiment inputs. Notes are post-experiment research documentation, not compiler inputs. Field names/layouts are reconstructed. External callee classifications are outside scope.\n'
    note.write_text(text);(archive/(n+'.notes.md')).write_text(text)
    shutil.copy2(receipt,archive/'result.json')
    if exact:
        expected=(receipt.parent/'expected.bin').read_bytes();actual=(receipt.parent/'actual.bin').read_bytes()
        assert expected==actual and len(actual)>=32 and sha(actual)==r['actual_sha256']==r['target_sha256']
    proofs.append(dict(function=n,status='exact' if exact else 'diff',bytes=r['expected_size'],actual_size=r['actual_size'],mismatched_bytes=r['mismatched_bytes'],sha256=r['actual_sha256'],target_sha256=r['target_sha256'],source_sha256=sha(source.read_bytes()),header_sha256=sha(header.read_bytes()),receipt=str(receipt.relative_to(ROOT)),archive=str(archive.relative_to(OUT))))
(OUT/'compiler-probes.json').write_text(json.dumps(proofs,indent=2)+'\n')
print(json.dumps(dict(exact=sum(p['status']=='exact' for p in proofs),exact_bytes=sum(p['bytes'] for p in proofs if p['status']=='exact'),diff=[p['function'] for p in proofs if p['status']!='exact'])))
