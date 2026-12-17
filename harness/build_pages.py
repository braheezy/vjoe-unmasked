"""Build the public dashboard from tracked GVJE08 metadata only."""
import json
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from harness.pages_history import PLACEHOLDER, history
from tools.relink import _source_index, extract_c_function

CONFIG = ROOT / 'config/GVJE08'
OUTPUT = ROOT / 'build/pages'


def inventory():
    compiled = json.loads((CONFIG / 'functions.json').read_text())
    retained = json.loads((CONFIG / 'retained_assembly.json').read_text())
    owners = {}
    for groups, status in [(compiled, 'integrated'), (retained, 'retained_asm')]:
        for unit, group in groups.items():
            for name in group['functions'] if groups is compiled else group:
                if name in owners:
                    raise ValueError(f'Duplicate function {name}')
                owners[name] = unit, status

    rows = []
    for line in (CONFIG / 'symbols.txt').read_text().splitlines():
        if 'type:function' not in line or 'size:' not in line:
            continue
        name, location = line.split(' = ', 1)
        address = int(location.split(';')[0].split(':')[1], 16)
        size = int(location.split('size:')[1].split()[0], 0)
        unit, status = owners.pop(name)
        named = not PLACEHOLDER.fullmatch(name)
        rows.append(dict(name=name, address=address, size=size, unit=unit,
                         status=status, named=named))
    if owners or not rows:
        raise ValueError(f'Incomplete symbol inventory, {len(owners)} unmatched entries')
    return rows


def public_html():
    # Reuse the local batch fields without shipping a form or a submit route.
    factory = (ROOT / 'harness/web/index.html').read_text()
    fields = factory.split('<fieldset id="run-fields">', 1)[1].split('</fieldset>', 1)[0]
    template = (ROOT / 'harness/pages/index.html').read_text()
    return template.replace('<!-- batch fields -->', fields)


def export_source():
    """Bundle registered definitions by unit, excluding private attempts and listings."""
    compiled = json.loads((CONFIG / 'functions.json').read_text())
    for unit, group in compiled.items():
        output = (OUTPUT / 'source' / (unit + '.json')).resolve()
        output.relative_to((OUTPUT / 'source').resolve())
        output.parent.mkdir(parents=True, exist_ok=True)
        bundle = {}
        files = {}
        for name, entry in group['functions'].items():
            path = (ROOT / entry['source']).resolve()
            path.relative_to(ROOT / 'src')
            if path not in files:
                files[path] = path.read_text()
            text = files[path]
            lines, definitions, _, _ = _source_index(text)
            start = definitions[name]
            # The relinker prefixes declarations and compiler context. Display
            # just the definition, with a link back to its full context.
            code = extract_c_function(path, name, source_text=text)
            body = code[code.rindex('\n' + lines[start] + '\n') + 1:]
            bundle[name] = dict(path=entry['source'], line=start + 1, code=body)
        output.write_text(json.dumps(bundle, separators=(',', ':')))


if __name__ == '__main__':
    rows = inventory()
    OUTPUT.mkdir(parents=True, exist_ok=True)
    export_source()
    (OUTPUT / 'index.html').write_text(public_html())
    spans = re.findall(r'\s+\.(?:text|init)\s+start:(0x\w+)\s+end:(0x\w+)', (CONFIG / 'splits.txt').read_text())
    total = sum(int(end, 16) - int(start, 16) for start, end in spans)
    (OUTPUT / 'history.json').write_text(json.dumps(dict(code_bytes=total, points=history(ROOT))))
    for folder, files in [('web', ['layout.js', 'observatory.js', 'style.css', 'favicon.svg']),
                          ('pages', ['pages.js', 'history.js', 'pages.css'])]:
        for file in files:
            shutil.copyfile(ROOT / 'harness' / folder / file, OUTPUT / file)
    (OUTPUT / 'functions.json').write_text(json.dumps(rows, separators=(',', ':')))
    print(f"{sum(row['named'] for row in rows)} named / {len(rows)} functions")
