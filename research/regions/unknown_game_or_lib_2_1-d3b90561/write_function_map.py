"""Save reconstructed labels; never edit canonical symbols or factory tasks."""
from pathlib import Path
import json

SESSION = Path(__file__).resolve().parent
OUT = SESSION / 'artifacts'
inventory = json.loads((OUT / 'inventory.json').read_text())
roles = json.loads((OUT / 'callback-roles.json').read_text())
plan = json.loads((SESSION / 'proposal.json').read_text())
descriptions = {
 'fn_801AA000': ('screen_capture_offset_filter', 'Format-1 capture; background and two offset compositor/quad passes; exact 208-byte probe.'),
 'fn_801AA0D0': ('screen_capture_single_filter', 'Format-4 capture and full-screen composition using the same state/helpers.'),
 'fn_801AA158': ('screen_ripple_grid_update', '64x64 ping-pong float sweep and tiled two-channel output; GQR2..5 / psq_st cast unresolved.'),
 'fn_801AA610': ('screen_ripple_field_draw', 'Draw partner consumes 64x64 field at +0x21A0 through capture/composition.'),
 'fn_801AA6A4': ('screen_projected_record_update', 'Projected emitter; PRNG/angle/matrix and fade updates for 0x4C record pools.'),
 'fn_801AABAC': ('screen_projected_record_draw', 'Primary +0x181A4 pool; six-vertex transformed strips plus captured-screen overlays.'),
 'fn_801AB364': ('screen_secondary_record_draw', 'Secondary +0x395A4 pool; transformed four-vertex strips.'),
 'fn_801AB704': ('screen_horizontal_record_update', 'Three pools +0x1CDA4/+0x219A4/+0x265A4; motion/PRNG respawn and mode counters.'),
 'fn_801ABBA4': ('screen_horizontal_streak_draw', 'Primary horizontal six-vertex streaks and mode-sensitive full-screen overlay.'),
 'fn_801ABF58': ('screen_horizontal_layers_draw', 'Secondary/tertiary record pools emit four-vertex strips.'),
 'fn_801AC350': ('screen_mesh_phase_update', 'Effect-edge reset, PRNG/timer/toggle and short phase increments; exact 236-byte probe.'),
 'fn_801AC43C': ('screen_periodic_mesh_draw', '10x10 screen mesh, periodic lookup 0x8024A5DC, clamped screen edges, offset-capture helper.'),
 'fn_801AC8E0': ('screen_matrix_filter_draw', 'Texture matrix composed from scale/translation/rotation; full-screen capture passes.'),
 'fn_801ACA14': ('screen_timed_wedge_draw', 'Timed rotated 36-wedge overlay and offset capture passes; requested bit cleared at expiry.'),
 'fn_801AD03C': ('screen_four_offset_draw', '36-byte wrapper calls shared offset composition with count 4; not a compiler probe.'),
 'fn_801AD060': ('screen_offset_capture_compose', 'Direct helper for one-to-four offset captured-screen quad passes; five scoped call sites.'),
 'fn_801AD170': ('screen_angular_field_draw', '16x16 angle-driven two-channel field at +0x41A0 and captured-screen composition.'),
 'fn_801AD494': ('screen_timed_row_jitter_draw', '60-frame timer, PRNG row offsets and line submissions; expiry clears requested bit.'),
 'fn_801AD708': ('screen_timed_band_draw', '20-frame timer, seven short phase values and periodic-lookup horizontal bands.'),
 'fn_801ADA18': ('screen_history_gate_draw', '60-frame short cycle, capture flag +0xCE and history-texture quad.'),
 'fn_801ADAB4': ('screen_overlay_state_update', 'Direct shared update: PRNG jitter, IDs 0x8130..39, four diagonal records and pulse/corner fields.'),
 'fn_801ADFEC': ('screen_overlay_capture_draw', 'Direct shared draw: mode selects capture format, diagonal records and corner parameters.'),
 'fn_801AE348': ('screen_overlay_mode0_update', '36-byte wrapper supplies shared updater mode 0.'),
 'fn_801AE36C': ('screen_overlay_mode0_draw', '36-byte wrapper supplies shared drawer mode 0.'),
 'fn_801AE390': ('screen_overlay_mode1_update', '36-byte wrapper supplies shared updater mode 1.'),
 'fn_801AE3B4': ('screen_overlay_mode1_draw', '36-byte wrapper supplies shared drawer mode 1.'),
 'fn_801AE3D8': ('screen_scroll_phase_update', 'Four wrapped float phases, context-float delta/divisions and timer clamp; exact 312-byte probe.'),
 'fn_801AE510': ('screen_scroll_layers_draw', 'Active type-48 context records with 0xA88 stride; two texture-matrix passes.'),
 'fn_801AE72C': ('screen_timed_projected_records_draw', 'Timed 60-record +0x2FDA4 pool; angle/matrix/color initialization and two strips per record.'),
 'fn_801AF0F8': ('screen_phase_capture_draw', 'Captured screen with global phase 0x80337878 and texture-matrix composition.'),
 'fn_801AF274': ('screen_two_phase_field_update', '16x16 two-channel field +0xA1A0, two short angles with differing increments and trig conversion.'),
 'fn_801AF4E4': ('screen_two_phase_field_draw', 'Field composition, state-derived packed color and shared three-offset capture helper.'),
 'fn_801AF590': ('scripted_entity_layout_hook', 'Four-byte empty hook; external caller invokes it next to the following layout routine.'),
 'fn_801AF594': ('scripted_entity_layout_setup', 'Selector-indexed resource/position/actor-parameter arrays, audio request and game entity spawns.'),
}
assert set(descriptions) == {f['name'] for f in inventory}
rows = ['| Symbol and original body | Inclusive start–exclusive end | Bytes | Roles | Reconstructed label and observed responsibility |',
        '|---|---|---:|---|---|']
mapped = []
for f in inventory:
    label, description = descriptions[f['name']]
    segment = next(s for s in plan['segments'] if int(s['start'],16) <= f['address'] < int(s['end'],16))
    role = ', '.join({'update':'U','draw1':'D1','draw2':'D2','draw3':'D3'}[r['pass_name']]+':'+str(r['slot']) for r in roles[f['name']]) or 'direct helper / caller'
    mapped.append(dict(symbol=f['name'], start=f'0x{f["address"]:08X}', end=f'0x{f["end"]:08X}',
        bytes=f['size'], proposed_unit=segment['unit'], category=segment['category'], factory_ready=segment['factory_ready'],
        callback_roles=roles[f['name']], reconstructed_label=label, observed_responsibility=description,
        canonical_rename=False, compiler_evidence='Exact scoped probes plus structure/context; not an individual match claim' if segment['factory_ready'] else 'Unsupported/unproven; retain assembly'))
    rows.append(f'| [{f["name"]}](artifacts/{f["name"]}.txt) | `0x{f["address"]:08X}`–`0x{f["end"]:08X}` | {f["size"]:,} | {role} | `{label}`: {description} |')
(OUT / 'function-map.json').write_text(json.dumps(mapped, indent=2)+'\n')
path = SESSION / 'report.md'
report = path.read_text()
start = '<!-- FUNCTION_MAP -->'
end = '<!-- END_FUNCTION_MAP -->'
a = report.index(start)+len(start)
b = report.index(end, a) if end in report else a
report = report[:a]+'\n\n'+'\n'.join(rows)+'\n\n'+end+report[b+len(end):] if end in report else report[:a]+'\n\n'+'\n'.join(rows)+'\n\n'+end+report[a:]
path.write_text(report)
print(json.dumps(dict(functions=len(mapped), bytes=sum(f['bytes'] for f in mapped), labels='reconstructed only')))
