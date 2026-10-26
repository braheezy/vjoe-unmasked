"""Generate the text-only research proposal; never apply canonical changes."""
from pathlib import Path
import json
P=Path(__file__).resolve().parent
UNIT='unknown/game_or_lib_0_1_1'
def main():
    proof=json.loads((P/'probe-summary.json').read_text())
    assert proof['exact_bytes']==1220 and proof['probe_count']==5
    plan=dict(unit=UNIT,summary='Prepared report.md, function-map.md, proposal.json and proposal.splits.txt under research/regions/unknown_game_or_lib_0_1_1-98af5546/. One reconstructed game-event bank covers all 31 functions and 15,740 bytes. Five fresh exact ProDG 3.9.3 -O3 probes total 1,220 bytes. Both edges are explicitly partial event sequences. Proposed admission awaits independent review and harness application.',segments=[dict(
        unit='game/stage_scene_events_054_05e',start='0x8014EDB4',end='0x80152B30',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_801500D0',
        evidence=[
            'Registry 0x802495CC: nine scoped roots at 0x80249720..0x80249744 for selectors 0x55..0x5c and 0x5e. Their direct/static closure plus outside event 0x54 explains all 31 functions; selector 0x5d is outside this scope.',
            'Outside event 0x54 controller 0x8014E988 loads table 0x80240B5C at 0x8014E9C0/0x8014E9C4; slot 0x80240B60 points to scoped 4,432-byte phase 0x8014EDB4, which calls helper 0x8014FF04 at 0x8014F720.',
            'Primary fn_801500D0 exactly matches 236 linked bytes with pinned ProDG 3.9.3 -O3: sparse states, waits, context +0xC5C flag, two actor releases and event reset. Corroborating exact probes: fn_8014FF04 460 bytes, fn_801513AC 160, fn_801517DC 112, fn_80151974 252.',
            'Large handlers 0x8014EDB4, 0x80150A70, 0x8015158C, 0x80151A70 and 0x801523A4 use procedural actor/effect/camera/audio/pool orchestration. All six scoped indirect calls load fixed global state tables; no inspected C++/runtime/SDK/middleware implementation requires an unsupported remainder.',
            'Right controller 0x80152800 calls outside helper 0x80153DAC at 0x80152820 and selects table 0x80240C84; slots 0x80240C88/0x80240C90 lead outside to 0x80152B30/0x80153A54. Data ownership remains unchanged.'
        ],reason='One coarse procedural gameplay-event bank with five substantial exact ordinary C probes and complete function/table inspection supports proposed admission to the pinned game C lane. The name is a reconstructed selector-envelope responsibility, not a recovered filename; event 0x54 begins before this scope and event 0x5e ends after it. No finer original-file boundary is established. Original scene/resource identities and complete shared types remain research work; independent review and full-DOL harness application are pending.'
    )])
    (P/'proposal.json').write_text(json.dumps(plan,indent=2)+'\n')
    (P/'proposal.splits.txt').write_text('# Proposed .text ownership only; not applied. Data ownership retained.\n# See report.md: partial events 0x54 / 0x5e; selector 0x5d is outside this range.\ngame/stage_scene_events_054_05e:\n\t.text       start:0x8014EDB4 end:0x80152B30\n')
    print('Wrote one-segment, text-only proposal')
if __name__=='__main__':main()
