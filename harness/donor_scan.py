"""Compile donor SDK C once, then find exact or relocation-only candidates."""
from __future__ import annotations

from collections import defaultdict
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess
import sys

from harness.donor_sources import digest, compile_flags, source_files, assembly_helpers
from harness.experiments import read_json
from tools.compiler_config import compiler_settings, compiler_command
from tools.decomp_progress import atomic_json
from tools.function_manifest import load_function_replacements
from tools.check_replacements import c_code_text
from tools.relink import (read_elf_sections, read_elf_symbols, read_elf_section_data,
                          read_elf_relocations, read_function_metadata, read_asm_text_base,
                          ASM_INSTRUCTION_RE, FUNCTION_RE)


class ScanStopped(Exception):
    pass


def c_definition(text, name):
    """Conservative filter: never count donor handwritten assembly as C."""
    clean = c_code_text(text)
    clean = re.sub(r'\(\s*'+re.escape(name)+r'\s*\)\s*\(',' '+name+'(',clean)
    match = re.search(r'(?m)^[ \t]*[^\n;{}]*\b' + re.escape(name) + r'\s*\([^;{}]*\)\s*(?:[A-Za-z_][^;{}]*;\s*)*\{', clean)
    if not match:
        return False
    depth = 1
    end = match.end()
    while depth and end < len(clean):
        depth += (clean[end] == '{') - (clean[end] == '}')
        end += 1
    return not depth and not re.search(r'\b(?:asm|__asm|__asm__)\b', clean[match.start():end], re.I)


def preprocessed_source(root, source, output, flags, wibo, executable):
    """Classify the actual selected C branch, with verified preprocessing cache."""
    path=output.with_suffix('.preprocessed.c');receipt=read_json(output.with_suffix('.json'))
    if path.is_file() and receipt.get('preprocessed_sha256')==digest(path.read_bytes()):
        return path.read_text()
    command=[str(wibo),str(executable),*[f for f in flags if f!='-c'],'-E',str(source)]
    result=subprocess.run(command,cwd=root,capture_output=True,text=True,timeout=90)
    path.with_suffix('.log').write_text(result.stderr)
    if result.returncode or not result.stdout.strip():raise ValueError('Runtime preprocessing failed: '+result.stderr[-1000:])
    path.write_text(result.stdout)
    atomic_json(output.with_suffix('.json'),dict(receipt,preprocessed_sha256=digest(path.read_bytes())))
    return result.stdout


def normalized(code, relocs, start):
    out = bytearray(code)
    for r in relocs:
        off, kind = r['offset'] - start, r['type']
        size = 2 if kind in (3, 4, 5, 6, 32) else 4
        if off < 0 or off + size > len(out):
            raise ValueError('Relocation outside function')
        if kind == 1:
            out[off:off+4] = b'\0' * 4
        elif kind in (3, 4, 5, 6, 32):
            out[off:off+2] = b'\0' * 2
        elif kind in (10, 109):
            mask = 0x03fffffc if kind == 10 else 0x001fffff
            out[off:off+4] = (int.from_bytes(out[off:off+4], 'big') & ~mask).to_bytes(4, 'big')
        else:
            raise ValueError(f'Unsupported relocation {kind}')
    return out


def scan(root, donor, manifest, units, directory, stop, *, cache_root=None, settings=None, optimization=None):
    donor_id = manifest['donor']
    directory.mkdir(parents=True, exist_ok=True)
    discovery = settings is not None
    family = 'runtime' if all(u.startswith('runtime/') for u in units) else 'sdk'
    settings = dict(settings) if discovery else compiler_settings(units[0])
    if not discovery and any(compiler_settings(u) != settings for u in units):
        raise ValueError('A donor scan requires one shared compiler profile')
    executable, _ = compiler_command(root / 'build/tools/compilers', settings)
    wibo = root / 'build/native-tools/wibo'
    tool_hashes = {p.name: digest(p.read_bytes()) for p in executable.parent.iterdir() if p.is_file()}
    recipes = {str(s.relative_to(donor)): compile_flags(donor_id, donor, settings, s)
               for s in source_files(donor, donor_id, family)}
    if optimization:
        recipes = {name: [*flags,optimization] if family=='runtime' else [optimization if flag.startswith('-O') else flag for flag in flags]
                   for name, flags in recipes.items()}
    key = digest(json.dumps(dict(snapshot=manifest['id'], donor=donor_id, recipes=recipes,
                                 tools=tool_hashes, wibo=digest(wibo.read_bytes())), sort_keys=True).encode())
    cache = (cache_root or root) / 'build/GVJE08/harness/donor-cache' / key
    objects = []
    failed = []
    for source in source_files(donor, donor_id, family):
        if stop.exists():
            raise ScanStopped()
        relative = source.relative_to(donor)
        output = cache / relative.with_suffix('.o')
        output.parent.mkdir(parents=True, exist_ok=True)
        receipt = read_json(output.with_suffix('.json'))
        reused = output.exists() and receipt.get('object_sha256') == digest(output.read_bytes())
        if not reused:
            output.unlink(missing_ok=True)
            command = [str(wibo), str(executable), *recipes[str(relative)],
                       str(source), '-o', str(output)]
            try:
                result = subprocess.run(command, cwd=donor, capture_output=True, text=True, timeout=90)
                output.with_suffix('.log').write_text(result.stdout + result.stderr)
                if result.returncode or not output.is_file():
                    raise ValueError(f'Compiler exit {result.returncode}')
            except (ValueError, subprocess.TimeoutExpired) as error:
                failed.append(dict(source=str(relative), error=str(error), log=str(output.with_suffix('.log'))))
                continue
            atomic_json(output.with_suffix('.json'), dict(object_sha256=digest(output.read_bytes()), command=command))
        objects.append((source, output))
        print(f'Donor compile ({donor_id}): {relative} ({"cached" if reused else "compiled"})', flush=True)

    dol = (root/'out/P-GVJE/sys/main.dol').read_bytes()
    if not objects:
        result=dict(donor=donor_id,snapshot=manifest['id'],compiler=settings,compiled_files=0,
                    failed_files=failed,candidates=[],exact_candidates=0,ambiguous=0,assembly_skipped=0,compiled_c_functions=0,
                    original_dol_sha1=hashlib.sha1(dol).hexdigest())
        atomic_json(directory/'scan.json',result)
        return result
    segments = [(struct.unpack_from('>I', dol, 0x48+4*i)[0], struct.unpack_from('>I', dol, 4*i)[0],
                 struct.unpack_from('>I', dol, 0x90+4*i)[0]) for i in range(7)]
    originals = defaultdict(list)
    # Search the whole SDK/runtime scope, not just the selected unit, to reject
    # stubs which look unique only because the user narrowed the destination.
    for path in sorted((root/'build/GVJE08/asm').rglob('*.s')):
        if path.parent.name not in {'dolphin','runtime'}:
            continue
        metadata=read_function_metadata(path)
        if path.parent.name=='runtime' and not metadata:
            # Startup .init assembly is outside the C/.text import path.
            continue
        unit = path.relative_to(root/'build/GVJE08/asm').with_suffix('').as_posix()
        base = read_asm_text_base(path)
        bodies, current = {}, None
        for line in path.read_text().splitlines():
            function = FUNCTION_RE.match(line)
            if function:
                current = function[1]
                bodies[current] = bytearray()
            elif line.startswith('.endfn'):
                current = None
            elif current is not None:
                instruction = ASM_INSTRUCTION_RE.search(line)
                if instruction:
                    bodies[current].extend(bytes.fromhex(instruction[2]))
        for name, info in metadata.items():
            if stop.exists():
                raise ScanStopped()
            address, size = base + info['offset'], info['size']
            code = bytes(bodies.get(name, b''))
            segment = next((s for s in segments if s[0] <= address and address+size <= s[0]+s[2]), None)
            if not segment or len(code) != size or code != dol[segment[1]+address-segment[0]:segment[1]+address-segment[0]+size]:
                raise ValueError(f'Original assembly differs from original DOL: {unit}/{name}')
            if size:
                originals[size].append(dict(unit=unit, name=name, address=address, code=code))
    source_texts = {}
    if family=='runtime':
        prepared=[]
        for source,output in objects:
            try:
                source_texts[source]=preprocessed_source(root,source,output,recipes[source.relative_to(donor).as_posix()],wibo,executable)
                prepared.append((source,output))
            except (ValueError,subprocess.TimeoutExpired) as error:
                failed.append(dict(source=source.relative_to(donor).as_posix(),error=str(error),stage='runtime preprocessing'))
        objects=prepared
    else:
        source_texts={source:source.read_text() for source,_ in objects}
    rows, compiled = [], {}
    for source, output in objects:
        if stop.exists():
            raise ScanStopped()
        data = output.read_bytes()
        sections = read_elf_sections(data, output)
        if '.text' not in sections:
            continue
        text = read_elf_section_data(output, '.text')
        relocations = read_elf_relocations(output, '.rela.text')
        for symbol in read_elf_symbols(output, data, sections):
            if symbol['type'] != 2 or symbol['section'] != '.text' or not symbol['size']:
                continue
            start, size = symbol['value'], symbol['size']
            code = text[start:start+size]
            relocs = [r for r in relocations if start <= r['offset'] < start+size]
            row = dict(source=source.relative_to(donor).as_posix(), donor=donor_id,
                       donor_root=str(donor), snapshot=manifest['id'], donor_name=symbol['name'], size=size,
                       discovery_compiler=dict(settings, optimization=optimization or 'donor-release'),
                       effective_flags=recipes[source.relative_to(donor).as_posix()],
                       c_source=c_definition(source_texts[source], symbol['name']), relocations=len(relocs),
                       compiled_sha256=digest(code), candidates=[])
            row['assembly_helpers'] = assembly_helpers(donor_id, row['source'], row['donor_name'])
            try:
                shape = normalized(code, relocs, start)
                for original in originals[size]:
                    if normalized(original['code'], relocs, start) == shape:
                        row['candidates'].append({k:v for k,v in original.items() if k != 'code'})
            except ValueError:
                continue
            index = len(rows)
            rows.append(row)
            compiled[index] = (code, relocs, start)
    verified = {}
    for index, row in enumerate(rows):
        if len(row['candidates']) == 1 and not row['relocations']:
            row['exact'] = True
            verified[index] = row['candidates'][0]['address']
    changed = True
    while changed:
        changed = False
        by_name, by_source = defaultdict(set), {}
        for index, address in verified.items():
            row = rows[index]
            by_name[row['donor_name']].add(address)
            by_source[row['source'], row['donor_name']] = address
        for index, row in enumerate(rows):
            if index in verified or len(row['candidates']) != 1:
                continue
            code, relocs, start = compiled[index]
            if not relocs or any(r['type'] != 10 for r in relocs):
                continue
            target = row['candidates'][0]
            out, calls = bytearray(code), []
            for r in relocs:
                name = r['symbol_name']
                destination = by_source.get((row['source'], name))
                if destination is None and len(by_name[name]) == 1:
                    destination = next(iter(by_name[name]))
                if destination is None:
                    break
                offset = r['offset'] - start
                delta = destination + r['addend'] - (target['address'] + offset)
                if delta % 4 or not -(1 << 25) <= delta < (1 << 25):
                    break
                word = int.from_bytes(out[offset:offset+4], 'big')
                out[offset:offset+4] = ((word & ~0x03fffffc) | (delta & 0x03fffffc)).to_bytes(4, 'big')
                calls.append(dict(symbol=name, address=destination))
            else:
                original = next(o for o in originals[row['size']] if o['address'] == target['address'])
                if out == original['code']:
                    verified[index] = target['address']
                    row.update(exact=True, resolved_calls=calls)
                    changed = True
    registered = {(r.unit, r.name) for r in load_function_replacements(root/'config/GVJE08/functions.json')}
    identities = {}
    for row in rows:
        if row['c_source']:
            for target in row['candidates']:
                identities.setdefault((target['unit'], target['name']), set()).add(row['donor_name'])
    candidates, seen = [], set()
    for row in sorted(rows, key=lambda r:(not r.get('exact'), -r['size'], r['donor_name'])):
        if not row['c_source'] or row['assembly_helpers'] or len(row['candidates']) != 1:
            continue
        target = row['candidates'][0]
        key = target['unit'], target['name']
        if target['unit'] not in units or key in registered or key in seen:
            continue
        candidates.append({**row, 'target': target, 'identity_ambiguous': len(identities[key]) != 1})
        seen.add(key)
    result = dict(donor=donor_id, snapshot=manifest['id'], compiler=settings,
                  compiled_files=len(objects), failed_files=failed,
                  compiled_c_functions=sum(r['c_source'] and not r['assembly_helpers'] for r in rows),
                  candidates=candidates, exact_candidates=sum(bool(c.get('exact')) for c in candidates),
                  ambiguous=sum(len(r['candidates']) > 1 for r in rows),
                  assembly_skipped=sum((not r['c_source'] or bool(r['assembly_helpers'])) and bool(r['candidates']) for r in rows),
                  original_dol_sha1=hashlib.sha1(dol).hexdigest())
    atomic_json(directory/'scan.json', result)
    print(f'Donor scan: {len(candidates)} unique unintegrated C candidates; {result["exact_candidates"]} exact before adaptation.', flush=True)
    return result


def scan_projects(root, donors, units, directory, stop, *, cache_root=None):
    """Scan each donor, then shortlist each target once with its alternatives."""
    reports = {}
    for key, (path, manifest) in donors.items():
        if manifest['donor'] != key:
            raise ValueError('SDK donor identity differs from snapshot')
        reports[key] = scan(root, path, manifest, units, directory/'scans'/key, stop, cache_root=cache_root)
    grouped = defaultdict(list)
    for report in reports.values():
        for candidate in report['candidates']:
            grouped[candidate['target']['unit'], candidate['target']['name']].append(candidate)
    candidates = []
    for choices in grouped.values():
        choices.sort(key=lambda c: (not c.get('exact'), c['donor'], c['source']))
        ambiguous = any(c['identity_ambiguous'] for c in choices) or len({c['donor_name'] for c in choices}) != 1
        candidates.append({**choices[0], 'identity_ambiguous': ambiguous, 'alternatives': choices[1:]})
    candidates.sort(key=lambda c: (not c.get('exact'), -c['size'], c['donor_name']))
    hashes = {r['original_dol_sha1'] for r in reports.values()}
    if len(hashes) != 1:
        raise ValueError('Donor scans did not use the same original DOL')
    result = dict(donors={k:{**{field:value for field,value in r.items() if field != 'candidates'},
                            'candidate_count': len(r['candidates'])}
                         for k,r in reports.items()}, candidates=candidates,
                  compiled_files=sum(r['compiled_files'] for r in reports.values()),
                  failed_files=[dict(f, donor=k) for k,r in reports.items() for f in r['failed_files']],
                  exact_candidates=sum(bool(c.get('exact')) for c in candidates),
                  original_dol_sha1=hashes.pop())
    atomic_json(directory/'scan.json', result)
    print(f'Combined SDK scan: {len(candidates)} distinct targets; {result["exact_candidates"]} exact; donors: {", ".join(reports)}.', flush=True)
    return result
