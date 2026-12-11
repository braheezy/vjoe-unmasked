"""Reuse saved SDK evidence and C, without scanning or an adaptation agent."""
from __future__ import annotations

import copy
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import time

from harness.blockers import write_changes, copy_private_build_inputs
from harness.donor_sources import compile_flags, donor_units, verified_snapshot, digest
from harness.experiments import read_json, event_usage
from tools.compiler_config import compiler_command, compiler_settings
from tools.decomp_function import extract_function_text, replace_include_asm
from tools.relink import c_declarations, extract_c_function
from tools.decomp_progress import atomic_json
from tools.make_include_asm_unit import extract_functions

MANIFEST = Path('config/GVJE08/functions.json')
RUN_ID = re.compile(r'[a-f0-9]{32}')
EXPECTED_DOL = 'd146bb1d3ee33a3350a5c22117f64b65cd19296d'


def saved_scan(root, run_id):
    if not isinstance(run_id, str) or not RUN_ID.fullmatch(run_id):
        raise ValueError('Choose a saved SDK scan')
    directory = root/'build/GVJE08/harness/dashboard/runs'/run_id
    record, report = read_json(directory/'run.json'), read_json(directory/'scan.json')
    if record.get('kind') != 'donor' or record.get('status') not in {'completed', 'failed', 'stopped', 'interrupted'}:
        raise ValueError('SDK evidence must come from a finished session')
    if report.get('original_dol_sha1') != EXPECTED_DOL:
        raise ValueError('SDK scan does not identify the original executable')
    if not isinstance(report.get('candidates'), list):
        raise ValueError('The saved session has no compiler scan')
    identities = record.get('options', {}).get('donor_snapshots', {})
    if not identities:
        raise ValueError('The saved scan has no donor snapshots')
    donors = {name: verified_snapshot(root, identity) for name, identity in identities.items()}
    return directory, report, donors


def preparations(root, report, donors, unit=None):
    """Only pinned-profile exact C or preserved adaptations enter cheap checks."""
    registered = read_json(root/MANIFEST)
    aliases = read_json(root/'config/GVJE08/symbol_aliases.json')
    supported = set(donor_units(root))
    previous = []
    runs = root/'build/GVJE08/harness/dashboard/runs'
    for path in sorted(runs.glob('*/import.json'), key=lambda p:p.stat().st_mtime, reverse=True):
        record = read_json(path.parent/'run.json')
        if record.get('kind') != 'donor' or record.get('status') not in {'completed', 'failed', 'stopped', 'interrupted'}:
            continue
        context = read_json(path.parent/'context.json')
        for item in read_json(path).get('imports', []):
            donor = item.get('donor')
            if donor not in donors:
                continue
            provenance = context.get('provenance', {}).get(donor, {})
            if provenance.get('snapshot') != donors[donor][1]['id']:
                continue
            sources = [path.parent/folder/'src'/f'{item["unit"]}.c' for folder in ('proposed','checks','workspace')]
            sources.append(path.parent/'experiments'/f'{item["function"]}.c')
            source = next((p for p in sources if p.is_file() and p.resolve().is_relative_to(path.parent.resolve())), None)
            if source is not None:
                previous.append((item, source))
    selected, deferred = [], []
    for row in report['candidates']:
        target = row['target']; u, name = target['unit'], target['name']
        if unit and u != unit:
            continue
        if aliases.get(name,name) in registered.get(u, {}).get('functions', {}):
            continue
        if row.get('identity_ambiguous', True):
            if row.get('exact'):
                deferred.append(dict(unit=u,function=name,reason='Donor identity is ambiguous; C and evidence preserved'))
            continue
        if u not in supported:
            if row.get('exact'):
                deferred.append(dict(unit=u, function=name, reason='No assigned SDK compiler profile'))
            continue
        choices = [row, *row.get('alternatives', [])]
        choices = [c for c in choices if c.get('c_source') and not c.get('assembly_helpers')
                   and c.get('donor') in donors and c.get('snapshot') == donors[c['donor']][1]['id']]
        saved = next(((item, source, c) for item, source in previous for c in choices
                      if (item['unit'], item['function'], item['donor'], item['source'], item['donor_name']) ==
                      (u, name, c['donor'], c['source'], c['donor_name'])), None)
        settings = compiler_settings(u)
        exact = next((c for c in choices if c.get('exact') and
                      c.get('discovery_compiler', settings).get('version') == settings['version'] and
                      c.get('discovery_compiler', settings).get('compiler') == settings['compiler']), None)
        if saved:
            item, source, evidence = saved
            selected.append(dict(candidate=dict(evidence, target=target, identity_ambiguous=row.get('identity_ambiguous', True)),
                                 saved_source=str(source), previous=dict(item)))
        elif exact:
            selected.append(dict(candidate=dict(exact, target=target, identity_ambiguous=row.get('identity_ambiguous', True))))
    return selected, deferred


def check_workspace(root, workspace, units):
    """Small scratch gate: no full checkout, original-object writes, or downloads."""
    workspace.mkdir(parents=True, exist_ok=False)
    for name in ('tools', 'harness', 'include'):
        (workspace/name).symlink_to(root/name, target_is_directory=True)
    for name in ('tools', 'native-tools'):
        path = workspace/'build'/name; path.parent.mkdir(parents=True, exist_ok=True)
        path.symlink_to(root/'build'/name, target_is_directory=True)
    config = workspace/'config/GVJE08'; config.mkdir(parents=True)
    for source in (root/'config/GVJE08').iterdir():
        if source.is_file():
            shutil.copy2(source, config/source.name)
    # Keep the original assembly/objects stable if a different session later
    # regenerates shared split inputs. No old C outputs or caches are copied.
    copy_private_build_inputs(root,workspace)
    for unit in units:
        source = root/'src'/f'{unit}.c'
        target = workspace/'src'/f'{unit}.c'; target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(source.read_text() if source.exists() else '#include "include_asm.h"\n')


def add_definition(source, name, code):
    """Use the same declaration/body promotion shape as normal function work."""
    temporary = source.with_suffix('.candidate.c')
    temporary.write_text(code)
    try:
        body = extract_function_text(temporary, name)
    finally:
        temporary.unlink()
    normalize = lambda declaration:' '.join(declaration.split())
    existing = {normalize(d) for d in c_declarations(source.read_text())}
    declarations = []
    for declaration in c_declarations(code):
        if normalize(declaration) not in existing:
            declarations.append(declaration)
            existing.add(normalize(declaration))
    text = source.read_text()
    definition = '\n'.join(declarations)+('\n\n' if declarations else '')+body
    if re.search(r'^\s*INCLUDE_ASM\('+re.escape(name)+r'\)', text, re.M):
        replace_include_asm(source, name, definition)
    else:
        source.write_text(text.rstrip()+'\n\n'+definition)


def resolved_callee_names(root, candidate):
    """Bind only scan-anchored callees to current canonical function symbols."""
    if not candidate.get('resolved_calls'):
        return {}
    path=root/'config/GVJE08/symbols.txt'
    canonical={int(m[2],16):m[1] for m in re.finditer(
        r'^(\w+)\s*=\s*\.text:0x([0-9A-Fa-f]+);[^\n]*type:function',path.read_text(),re.M)}
    names={}; addresses={}
    for call in candidate.get('resolved_calls',[]):
        symbol,address=call['symbol'],call['address']
        if address not in canonical:
            raise ValueError(f'Anchored callee has no canonical function: {symbol} at {address:#x}')
        if symbol in addresses and addresses[symbol]!=address:
            raise ValueError('Conflicting anchored callee: '+symbol)
        addresses[symbol]=address;names[symbol]=canonical[address]
    return names


def prepare_code(root, entry, donors, directory, symbol_names):
    c = entry['candidate']; name = c['target']['name']
    if entry.get('saved_source'):
        path = Path(entry['saved_source'])
        return extract_c_function(path, name), dict(entry['previous'], recovered_from=str(path),
                                                    recovered_source_sha256=digest(path.read_bytes()))
    donor, _ = donors[c['donor']]
    source = donor/c['source']
    if not source.resolve().is_relative_to(donor.resolve()):
        raise ValueError('Donor source escapes its snapshot')
    settings = compiler_settings(c['target']['unit'])
    executable, _ = compiler_command(root/'build/tools/compilers', settings)
    flags = [f for f in compile_flags(c['donor'], donor, settings, source) if f != '-c']
    result = subprocess.run([str(root/'build/native-tools/wibo'), str(executable), *flags, '-E', str(source)],
                            capture_output=True, text=True, timeout=90, cwd=root)
    (directory/f'{name}.preprocess.log').write_text(result.stderr)
    if result.returncode:
        raise ValueError('Donor preprocessing failed; see saved diagnostics')
    code = extract_c_function(source, c['donor_name'], source_text=absolute_externs(result.stdout))
    code = isolated_context(code, c['donor_name'], name)
    # Hardware addresses already expanded by the actual donor headers. Only
    # established function identities are substituted; unknown data stays unknown.
    names = dict(symbol_names)
    names.update(resolved_callee_names(root,c))
    names[c['donor_name']] = name
    token = re.compile(r'\b(?:'+'|'.join(map(re.escape, names))+r')\b')
    code = token.sub(lambda m:names[m[0]], code)
    code = re.sub(r'(?m)^\s*static\s+(?:inline\s+)?', '', code)
    if re.search(r'\b(?:asm|__asm|__asm__)\b', code):
        raise ValueError('Context includes handwritten assembly; dedicated adaptation required')
    return code, dict(unit=c['target']['unit'], function=name, donor=c['donor'], source=c['source'],
                      donor_name=c['donor_name'], adaptation='Mechanically preprocessed original donor headers; no AI adaptation')


def absolute_externs(text):
    """Retain actual donor hardware declarations in standalone C context."""
    from tools.check_replacements import c_code_text
    depth=0;result=[]
    for line,code in zip(text.splitlines(),c_code_text(text).splitlines()):
        if (not depth and not code.lstrip().startswith('extern ') and
                re.fullmatch(r'\s*[A-Za-z_][\w\s*]*\b\w+\s*(?:\[[^]]*\])?\s*:\s*0[xX][0-9a-fA-F]+\s*;\s*',code)):
            line='extern '+line.lstrip()
        result.append(line)
        depth+=code.count('{')-code.count('}')
    return '\n'.join(result)+'\n'


def isolated_context(code, donor_name, target_name):
    """Keep donor type semantics without colliding with an earlier donor's names."""
    from tools.check_replacements import c_code_text
    with tempfile.TemporaryDirectory() as temporary:
        source=Path(temporary)/'donor.c';source.write_text(code)
        body=extract_function_text(source,donor_name)
    used=set(re.findall(r'\b[A-Za-z_]\w*\b',c_code_text(body)))
    rows=[]
    for declaration in c_declarations(code):
        clean=c_code_text(declaration).strip()
        defined=set(); types=set()
        if clean.startswith('extern '):
            pointer=re.search(r'\(\s*\*\s*(\w+)\s*\)',clean)
            function=re.search(r'\b(\w+)\s*\(',clean)
            variable=re.search(r'\b(\w+)\s*(?:\[[^]]*\])?\s*(?::[^;]*)?;\s*$',clean)
            named=pointer or function or variable
            if named: defined.add(named[1])
            if named and re.search(r':\s*0[xX][0-9a-fA-F]+\s*;',clean):
                types.add(named[1])
        else:
            types.update(re.findall(r'\b(?:struct|enum|union)\s+(\w+)',clean))
            if clean.startswith('typedef '):
                pointer=re.search(r'\(\s*\*\s*(\w+)\s*\)',clean)
                if pointer:
                    types.add(pointer[1])
                else:
                    tail=clean.rsplit('}',1)[-1] if '}' in clean else clean
                    for part in tail.rstrip(';').split(','):
                        alias=re.search(r'\b(\w+)\s*(?:\[[^]]*\])?\s*$',part)
                        if alias:types.add(alias[1])
            if re.search(r'\benum\b[^;{]*\{',clean):
                values=clean.split('{',1)[1].rsplit('}',1)[0]
                types.update(re.findall(r'(?:^|,)\s*(\w+)',values))
            defined.update(types)
        rows.append((declaration,defined,types,set(re.findall(r'\b[A-Za-z_]\w*\b',clean))))
    # Pull only transitive type/context dependencies, not every SDK header.
    selected=set()
    while True:
        new={i for i,(_,defined,_,_) in enumerate(rows) if defined & used}-selected
        if not new:break
        selected.update(new)
        for i in new:used.update(rows[i][3])
    declarations=[row[0] for i,row in enumerate(rows) if i in selected]
    types=set().union(*(row[2] for i,row in enumerate(rows) if i in selected))
    text='\n'.join(declarations)+'\n\n'+body
    if types:
        token=re.compile(r'\b(?:'+'|'.join(map(re.escape,types))+r')\b')
        text=token.sub(lambda m:'sdk_'+target_name+'_'+m[0],text)
    return text


def byte_gate(workspace, unit, name, log):
    result = subprocess.run([sys.executable, 'tools/check_replacement_bytes.py', '--unit', unit, '--function', name],
                            cwd=workspace, capture_output=True, text=True, timeout=120)
    log.write_text(result.stdout+result.stderr)
    if result.returncode:
        raise ValueError((result.stdout+result.stderr).strip()[-2000:] or 'Byte check failed')


def prepare(root, directory, report, donors, unit, stop, stage):
    entries, deferred = preparations(root, report, donors, unit)
    workspace = directory/'checks'
    units = sorted({e['candidate']['target']['unit'] for e in entries})
    if not entries:
        atomic_json(directory/'import.json', dict(summary='No saved exact C remains eligible', imports=[], deferred=deferred))
        return workspace, {}, {}, [], deferred
    from harness.source_lock import source_lock
    stage('waiting for source snapshot',total=len(entries))
    with source_lock(root):
        stage('preparing SDK byte checks',total=len(entries))
        check_workspace(root, workspace, units)
        baseline = {MANIFEST:(root/MANIFEST).read_bytes()}
        baseline.update({Path('src')/f'{u}.c': (root/'src'/f'{u}.c').read_bytes()
                         if (root/'src'/f'{u}.c').exists() else None for u in units})
    manifest = json.loads(baseline[MANIFEST]); imports=[]
    candidates={e['candidate']['donor_name']:[] for e in entries}
    for e in entries:
        c=e['candidate']
        if c.get('exact') and not c.get('identity_ambiguous'):
            candidates[c['donor_name']].append(c['target']['name'])
    names={k:next(iter(set(v))) for k,v in candidates.items() if len(set(v))==1}
    experiments=directory/'experiments'; experiments.mkdir()
    for index, entry in enumerate(entries):
        if stop.exists():
            break
        c=entry['candidate']; u,name=c['target']['unit'],c['target']['name']
        stage('checking saved SDK C', completed=index, total=len(entries), matched=len(imports), function=name)
        source=workspace/'src'/f'{u}.c'; before=source.read_bytes(); previous=copy.deepcopy(manifest)
        try:
            code,item=prepare_code(root,entry,donors,experiments,names)
            (experiments/f'{name}.c').write_text(code)
            add_definition(source,name,code)
            settings=compiler_settings(u)
            manifest.setdefault(u,{}).setdefault('functions',{})[name]=dict(source=f'src/{u}.c',compiler=settings['compiler'],version=settings['version'])
            atomic_json(workspace/MANIFEST,manifest)
            byte_gate(workspace,u,name,experiments/f'{name}.check.log')
            item.update(snapshot=c['snapshot'], source_sha256=donors[c['donor']][1]['files'][c['source']],
                        identity_ambiguous=c.get('identity_ambiguous',True))
            imports.append(item)
        except (ValueError, OSError, StopIteration, subprocess.TimeoutExpired) as error:
            source.write_bytes(before); manifest=previous; atomic_json(workspace/MANIFEST,manifest)
            deferred.append(dict(unit=u,function=name,reason=str(error)))
        atomic_json(directory/'import.json',dict(summary='Fresh per-function byte checks; group verification pending', imports=imports,deferred=deferred))
    # Catch cross-function declaration changes before asking for a single review.
    affected=sorted({i['unit'] for i in imports})
    for u in affected:
        result=subprocess.run([sys.executable,'tools/check_replacement_bytes.py','--unit',u],cwd=workspace,
                              capture_output=True,text=True,timeout=300)
        (directory/(u.replace('/','-')+'.unit-check.log')).write_text(result.stdout+result.stderr)
        if result.returncode:
            raise ValueError(f'Combined SDK unit check failed for {u}; source and diagnostics preserved')
    proposed={MANIFEST:(workspace/MANIFEST).read_bytes()}
    proposed.update({Path('src')/f'{u}.c':(workspace/'src'/f'{u}.c').read_bytes() for u in affected})
    for item in imports:
        u,name=item['unit'],item['function']
        path=Path('asm/nonmatchings')/u/f'{name}.s'
        if not (root/path).exists():
            proposed[path]= ('\n'.join(extract_functions(root/'build/GVJE08/asm'/f'{u}.s')[name])+'\n').encode()
            baseline[path]=None
    scaffold=[]
    for path,data in proposed.items():
        if path.parts[0]!='asm':continue
        unit=path.parent.relative_to('asm/nonmatchings').as_posix()
        expected=('\n'.join(extract_functions(root/'build/GVJE08/asm'/f'{unit}.s')[path.stem])+'\n').encode()
        if data!=expected or (root/path).exists():
            raise ValueError(f'SDK scaffold must be a new exact original assembly copy: {path}')
        scaffold.append(dict(path=str(path),sha256=digest(data),original_unit=unit,function=path.stem))
    atomic_json(directory/'scaffold.json',dict(files=scaffold))
    write_changes(workspace,{p:d for p,d in proposed.items() if p.parts[0]=='asm'})
    return workspace,baseline,proposed,imports,deferred


def prepared_proposal(directory):
    """Reuse a saved exact proposal only if its original reversible patch agrees."""
    from harness.blockers import code_snapshot
    from harness.decompctl import source_patch
    baseline={}
    for name,expected in read_json(directory/'baseline.json').items():
        path=Path(name)
        if path.is_absolute() or '..' in path.parts:raise ValueError('Unsafe saved baseline path')
        data=(directory/'baseline'/path).read_bytes() if expected is not None else None
        if data is not None and digest(data)!=expected:raise ValueError('Saved baseline changed')
        baseline[path]=data
    report=read_json(directory/'import.json')
    allowed={MANIFEST}
    for item in report['imports']:
        allowed.add(Path('src')/(item['unit']+'.c'))
        allowed.add(Path('asm/nonmatchings')/item['unit']/(item['function']+'.s'))
    proposed=code_snapshot(directory/'proposed')
    if proposed.keys()!=baseline.keys() or proposed.keys()-allowed:
        raise ValueError('Saved proposal scope changed')
    workspace=directory/'checks'
    actual=source_patch(workspace,workspace,paths=proposed,
        before_files={p:d for p,d in baseline.items() if d is not None})
    if actual!=(directory/'import.patch').read_text():raise ValueError('Saved proposal changed since review')
    for path,data in proposed.items():
        if (workspace/path).read_bytes()!=data:raise ValueError('Prepared workspace changed: '+str(path))
    return workspace,baseline,proposed,report['imports'],report.get('deferred',[])


def reusable_review(directory, context):
    """Approval is reusable only for the same independently reviewed evidence."""
    review=read_json(directory/'review.json');previous=read_json(directory/'context.json')
    if review.get('approved') is not True:raise ValueError('No approved SDK review to reuse')
    for key in ('imports','provenance','scaffold','original_assembly'):
        if key not in previous or previous[key]!=context[key]:
            raise ValueError('Reviewed SDK context changed: '+key)
    return review


def review_candidates(entries, imports):
    """Review target evidence once, without dumping the compiler matrix into a prompt."""
    wanted={(i['unit'],i['function']) for i in imports}
    keys={'target','donor','snapshot','source','donor_name','size','exact','compiled_sha256','identity_ambiguous'}
    return [{k:v for k,v in entry['candidate'].items() if k in keys} for entry in entries
            if (entry['candidate']['target']['unit'],entry['candidate']['target']['name']) in wanted]


def execute_saved(root, record):
    from harness import donor_session as session
    from harness.decompctl import (CoordinatorBusy, Queue, coordinator_lock, default_db,
                                   ensure_worker_cli, source_patch, utc_now)
    from harness.donor_symbols import require_targets_idle
    from harness.source_lock import source_lock
    directory=root/'build/GVJE08/harness/dashboard/runs'/record['id']
    stop=directory/'stop'; options=record['options']
    summary=dict(imported=0,integrated_this_run=0,final_check='proposal preserved',adaptation_agents=0,
                 saved_scan=options['scan_run_id'])
    stage_name='loading saved SDK evidence'
    last_status=None;last_emitted=0
    def stage(name,**fields):
        nonlocal stage_name,last_status,last_emitted
        stage_name=name
        status=(name,fields)
        if status==last_status and time.monotonic()-last_emitted<30:
            return
        last_status=status;last_emitted=time.monotonic()
        atomic_json(directory/'pipeline.json',dict(stage=name,updated_at=utc_now(),**fields))
        print(f'SDK fast import · {name}'+(' · '+fields['function'] if fields.get('function') else ''),flush=True)
    try:
        if options.get('resume_approved') and not options.get('resume_prepared'):
            raise ValueError('Reusing approval requires the unchanged prepared proposal')
        stage(stage_name)
        _,report,donors=saved_scan(root,options['scan_run_id'])
        atomic_json(directory/'scan.json',report)
        if options.get('resume_prepared'):
            workspace,baseline,proposed,imports,deferred=prepared_proposal(directory)
            for item in imports:
                byte_gate(workspace,item['unit'],item['function'],directory/(item['function']+'.review-recheck.log'))
        else:
            workspace,baseline,proposed,imports,deferred=prepare(root,directory,report,donors,options.get('unit'),stop,stage)
        summary.update(matched=len(imports),deferred=len(deferred))
        if stop.exists() or not imports:
            summary.update(stopped=stop.exists(),reason='No passing functions' if not imports else 'Stopped before review')
            return 0
        for path,data in proposed.items():
            saved=directory/'proposed'/path; saved.parent.mkdir(parents=True,exist_ok=True); saved.write_bytes(data)
        for path,data in baseline.items():
            if data is not None:
                saved=directory/'baseline'/path; saved.parent.mkdir(parents=True,exist_ok=True); saved.write_bytes(data)
        atomic_json(directory/'baseline.json',{str(p):digest(d) if d is not None else None for p,d in baseline.items()})
        (directory/'import.patch').write_text(source_patch(workspace,workspace,paths=proposed,
            before_files={p:d for p,d in baseline.items() if d is not None}))
        provenance={key:dict(snapshot=manifest['id'],source=manifest['source'],license_sha256=manifest['files']['LICENSE'])
                    for key,(_,manifest) in donors.items()}
        context=dict(donors={key:str(path) for key,(path,_) in donors.items()},provenance=provenance,
                     imports=imports,candidates=review_candidates(preparations(root,report,donors,options.get('unit'))[0],imports),
                     patch=str(directory/'import.patch'),workspace=str(workspace),scan=str(directory/'scan.json'),
                     verification='Fresh exact per-function and combined-unit byte checks passed. Full private and canonical DOL checks follow approval.',
                     scaffold=dict(proof=str(directory/'scaffold.json'),
                         policy='New snippets are coordinator-generated exact copies of the existing original split assembly. No existing snippet or original executable is modified.'),
                     original_assembly={u:str(workspace/'build/GVJE08/asm'/f'{u}.s') for u in {i['unit'] for i in imports}},
                     snapshot_manifests={key:str(path/'snapshot.json') for key,(path,_) in donors.items()})
        approved_review=reusable_review(directory,context) if options.get('resume_approved') else None
        if options.get('resume_prepared') and (directory/'context.json').exists():
            shutil.copy2(directory/'context.json',directory/('context.previous-'+str(time.time_ns())+'.json'))
        atomic_json(directory/'context.json',context)
        stage('reviewing verified SDK C',matched=len(imports),deferred=len(deferred))
        ensure_worker_cli('codex')
        if (directory/'review.json').exists():
            stamp=str(time.time_ns())
            for name in ('review.json','review.events.jsonl'):
                path=directory/name
                if path.exists():shutil.copy2(path,path.with_name(path.name+'.previous-'+stamp))
        if approved_review:
            review=approved_review
            summary['review_reused']=True
            stage('reusing approved review of unchanged SDK C',matched=len(imports))
        else:
            review=session.agent(root,workspace,directory,context,review=True,timeout=600)
        summary['usage']=event_usage(directory/'review.events.jsonl')
        if review.get('approved') is not True:
            summary['reason']=review.get('summary') or read_json(directory/'review-failure.json').get('message') or 'Independent review produced no decision; exact C preserved'
            return 0
        settings={u:compiler_settings(u) for u in {i['unit'] for i in imports}}
        stage('waiting to integrate verified SDK C',matched=len(imports),deferred=len(deferred))
        while not stop.exists():
            try:
                with coordinator_lock(root,wait=options.get('fair_integration',False)),source_lock(root):
                    if stop.exists():break
                    q=Queue(default_db(root))
                    try: require_targets_idle(q, imports)
                    finally: q.close()
                    for _,manifest in donors.values(): verified_snapshot(root,manifest['id'])
                    stage('verifying and integrating SDK group',matched=len(imports),deferred=len(deferred))
                    receipt=dict(snapshot=provenance,imports=imports,compiler=settings,dol_sha1=EXPECTED_DOL,
                                 run_id=record['id'],saved_scan=options['scan_run_id'],adaptation_agents=0,created_at=utc_now())
                    session.integrate(root,directory,baseline,proposed,imports,settings,stop,receipt)
                    summary.update(final_check='passed',imported=len(imports),integrated_this_run=len(imports),
                                   renamed=len(receipt.get('renames',[])))
                    break
            except CoordinatorBusy as error:
                stage('waiting for SDK integration lock or overlapping target',matched=len(imports),reason=str(error))
                time.sleep(2)
        if stop.exists(): summary['stopped']=True
        return 0
    except Exception as error:
        summary.update(final_check='failed',failure=dict(task='SDK imports',stage=stage_name,message=str(error)))
        print(f'SDK fast import failed: {error}',flush=True)
        return 1
    finally:
        stage('finished',imported=summary['imported'])
        print(json.dumps(summary,indent=2),flush=True)
