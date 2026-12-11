"""Mechanical SDK discovery; never assigns profiles or launches an AI agent."""
from collections import defaultdict
from pathlib import Path
import time

from harness.donor_scan import scan, ScanStopped
from harness.donor_sources import discovery_units
from tools.compiler_config import configuration
from tools.decomp_progress import atomic_json
from harness.experiments import read_json


def wait_for_storage(root, directory, stop):
    """Retain completed recipes and resume when storage headroom returns."""
    from harness.storage_health import storage_health
    from harness.decompctl import utc_now
    announced = False
    while True:
        if stop.exists():
            raise ScanStopped()
        storage = storage_health(root/'build')
        if storage['ok']:
            return
        atomic_json(directory/'pipeline.json', dict(stage='waiting for storage',
            updated_at=utc_now(), storage=storage))
        if not announced:
            print('Discovery paused for storage: '+storage['reason']+
                  '. Saved recipes are retained; resuming automatically after cleanup.', flush=True)
            announced = True
        # Short waits keep cancellation responsive without restarting the scan.
        time.sleep(5)


def scan_activity(root, directory, donor_count, family='sdk'):
    """Cheap live counters, including scans launched before progress reporting."""
    versions = sum((root/'build/tools/compilers/GC'/v/'mwcceppc.exe').is_file()
                   for v in (('1.2.5n','1.3','1.3.2','2.6') if family=='runtime' else ('1.2.5n','1.3.2')))
    return dict(completed_recipes=sum(1 for _ in (directory/'hypotheses').glob('*/scan.json')),
                total_recipes=versions*3*donor_count)


def summarize(candidates, units):
    rows = []
    for unit in units:
        selected = [c for c in candidates if c['target']['unit'] == unit]
        exact = [c for c in selected if c.get('exact') and not c['identity_ambiguous']]
        rows.append(dict(unit=unit, candidates=len(selected), exact_functions=len(exact),
                         exact_bytes=sum(c['size'] for c in exact),
                         relocation_candidates=sum(not c.get('exact', False) and not c['identity_ambiguous'] for c in selected),
                         ambiguous_identities=sum(c['identity_ambiguous'] for c in selected)))
    return rows


def progress(directory, units):
    """Show completed mechanical recipes without waiting for the entire matrix."""
    reports, grouped = {}, defaultdict(list)
    for path in sorted((directory/'hypotheses').glob('*/scan.json')):
        report = read_json(path)
        if 'candidates' not in report:
            continue
        reports[path.parent.name] = dict(compiler=report['compiler'],
            modules=summarize(report['candidates'],units),compiled_files=report['compiled_files'],
            failed_files=report.get('failed_files',[]))
        for candidate in report['candidates']:
            grouped[candidate['target']['unit'],candidate['target']['address']].append(candidate)
    candidates = []
    for choices in grouped.values():
        choices.sort(key=lambda c:not c.get('exact',False))
        candidates.append(dict(choices[0],identity_ambiguous=any(c['identity_ambiguous'] for c in choices)
            or len({c['donor_name'] for c in choices})!=1))
    return dict(discovery_only=True,partial=True,completed_hypotheses=len(reports),
                hypotheses=reports,modules=summarize(candidates,units),
                compiled_files=sum(r['compiled_files'] for r in reports.values()))


def discover(root, donors, directory, stop, units=None):
    units = units or [u for u in discovery_units(root) if u.startswith('dolphin/')]
    family = 'runtime' if all(u.startswith('runtime/') for u in units) else 'sdk'
    if not units or not set(units) <= set(discovery_units(root)):
        raise ValueError('Select SDK modules identified in splits.txt')
    # Exploratory hypotheses only. These do not change the selected compilers.
    base = configuration()['profiles']['dolphin-sdk']
    if family=='runtime':base=dict(compiler='mwcc',flags=['-c'],scope='Runtime/MSL donor recipes; discovery only')
    reports, grouped, missing = {}, defaultdict(list), []
    for version in (('1.2.5n','1.3','1.3.2','2.6') if family=='runtime' else ('1.2.5n','1.3.2')):
        executable = root/'build/tools/compilers/GC'/version/'mwcceppc.exe'
        if not executable.is_file():
            missing.append(version)
            continue
        for optimization in (None, '-O3,p', '-O4,p'):
            for donor, (source, manifest) in donors.items():
                if stop.exists():
                    raise ScanStopped()
                wait_for_storage(root, directory, stop)
                label = f'{donor}-{version}-{optimization or "release"}'
                from harness.decompctl import utc_now
                atomic_json(directory/'pipeline.json',dict(stage='comparing runtime libraries' if family=='runtime' else 'comparing SDK libraries',updated_at=utc_now(),
                    sdk_scan=dict(**scan_activity(root,directory,len(donors),family),donor=donor,
                                  compiler=version,optimization=optimization or 'donor release')))
                print(('Runtime/MSL' if family=='runtime' else 'SDK')+' discovery hypothesis: '+label, flush=True)
                report = scan(root, source, manifest, units, directory/'hypotheses'/label, stop,
                              cache_root=root, settings=dict(base, version=version), optimization=optimization)
                reports[label] = {k:v for k,v in report.items() if k != 'candidates'}
                reports[label]['modules'] = summarize(report['candidates'], units)
                for candidate in report['candidates']:
                    grouped[candidate['target']['unit'], candidate['target']['address']].append(candidate)
    candidates = []
    for choices in grouped.values():
        choices.sort(key=lambda c:(not c.get('exact', False), c['donor'], c['source']))
        # Compiler/flag alternatives are retained without counting a target twice.
        identities = {c['donor_name'] for c in choices}
        candidates.append(dict(choices[0], alternatives=choices[1:],
                               identity_ambiguous=len(identities) != 1 or any(c['identity_ambiguous'] for c in choices)))
    candidates.sort(key=lambda c:(not c.get('exact', False), -c['size'], c['target']['address']))
    hashes = {r['original_dol_sha1'] for r in reports.values()}
    if len(hashes) != 1:
        raise ValueError('SDK hypotheses must use the same original executable')
    result = dict(discovery_only=True, library_family=family, units=units, hypotheses=reports, candidates=candidates,
                  modules=summarize(candidates, units), missing_compilers=missing,
                  compiled_files=sum(r['compiled_files'] for r in reports.values()),
                  exact_candidates=sum(bool(c.get('exact')) for c in candidates),
                  failed_files=[dict(f,hypothesis=k) for k,r in reports.items() for f in r['failed_files']],
                  original_dol_sha1=hashes.pop(),
                  note='Exact donor bytes are discovery evidence, not integrated C. Relocation candidates and identities require verification. Compiler assignments remain unchanged.')
    atomic_json(directory/'scan.json',result)
    return result
