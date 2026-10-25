"""Write the research-only text plan from measured local receipts."""
from pathlib import Path
import json
P=Path(__file__).resolve().parent
probes={p['function']:p for p in json.loads((P/'probe-summary.json').read_text())['probes']}
q=dict(unit='unknown/game_or_lib_0_1_0',
 summary='Propose two reconstructed game C units covering all 151 functions and 76,684 bytes. Five ordinary C probes match 1,396 linked bytes with unchanged ProDG 3.9.3 -O3. All functions are explained by event registry 0x27..0x54 and static/direct callback closure. Event 0x54 continues outside scope. Report and text-only proposal saved under research/regions/unknown_game_or_lib_0_1_0-cec1742f; independent review and harness application remain pending.',
 segments=[dict(unit='game/stage_event_027_sequence',start='0x8013C228',end='0x8013F268',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_8013F024',
 evidence=[
  'Registry slot 0x27 at 0x80249668 points to 0x8013C228; direct-call closure accounts for exactly these eight functions and 12,352 bytes.',
  '0x8013F024 matches all 264 linked bytes with ProDG 3.9.3 -c -O3; receipt '+probes['fn_8013F024']['experiment_path']+'. It combines three-object flag control, float-to-int timing and signed-short state changes.',
  '0x8013ED90 independently matches all 660 bytes; '+probes['fn_8013ED90']['experiment_path']+'.',
  'Large controller 0x8013C228 uses procedural event states, linked actors, camera/audio/effect calls and a 32-entry timed resource table at 0x8023E558; cue helper 0x8013E13C tests context +0x524F8.',
  '0x8013F268 begins separately registered event 0x28 with static phase table 0x8023E6D8. No scoped call/table edge crosses this proposed boundary.'
 ],reason='Reconstructed event 0x27 sequence and complete helper cluster. Substantial exact ordinary C probes and larger-handler evidence support pinned-lane compatibility for independent review. Original filename, scene identity and historical source language are not recovered; data ownership remains unchanged.'),
 dict(unit='game/stage_scene_events_028_054_front',start='0x8013F268',end='0x8014EDB4',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_8014B54C',
 evidence=[
  'Registry 0x802495CC registers 45 roots for selectors 0x28..0x54 here. Static state tables and direct calls account for all 143 functions and 64,332 bytes; event 0x3e is located earlier in text at 0x8013F924.',
  '0x8014B54C matches all 196 bytes with ProDG 3.9.3 -c -O3; receipt '+probes['fn_8014B54C']['experiment_path']+'. It has three phases, linked node flags, helper calls and a shared-context completion mask.',
  'Complementary exact probes: 0x80141DB8 (172-byte timer/state/flags transition) and 0x8014A0CC (104-byte scene/actor setup); compact receipts are in probes/ and probe-summary.json.',
  'Large handlers 0x8013FF2C, 0x801436CC, 0x80145A60, 0x8014A784, 0x8014D098 and 0x8014DAA8 implement procedural actor/environment, camera, resource and spawn phases. All 29 indirect sites use global state tables rather than per-instance virtual tables.',
  'End is an imposed scope cut: event 0x54 table 0x80240B5C contains scoped setup 0x8014E9E8 and cleanup 0x8014EBE0, with active handler 0x8014EDB4 outside. Shared helpers 0x80148914/0x8014CF18 and callback 0x80149430 also have external users.'
 ],reason='Coarse procedural stage scene/environment event group, with complementary exact C probes and supporting large-handler/table evidence. The front suffix records event 0x54 continuation; no original source-file end is claimed. Original scenes/resources/layouts remain unresolved. Admission is proposed for review; application and full-DOL verification belong to the harness, retaining all data owners.')])
(P/'proposal.json').write_text(json.dumps(q,indent=2)+'\n')
(P/'proposal.splits.txt').write_text('# Proposed .text ownership only; original data ownership retained.\n# Reconstructed responsibility names; see report.md. Not applied.\n\n'+''.join(s['unit']+':\n\t.text       start:'+s['start']+' end:'+s['end']+'\n\n' for s in q['segments']))
print('Wrote final two-segment text proposal')
