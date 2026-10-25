"""Write the reviewed research recommendation, never canonical split inputs."""
from pathlib import Path
import json
OUT=Path(__file__).resolve().parent
plan={
 'unit':'unknown/pre_main_06',
 'summary':'Propose three reconstructed game C units covering all 227 functions / 64,432 bytes. Ten exact ProDG 3.9.3 -O3 probes cover 1,292 bytes; primary probes are 260, 196 and 180 bytes. Static actor/ESP tables, custom text state and substantial handlers support admission for independent review. Report: research/regions/unknown_pre_main_06-92a803b8/report.md. Text-only proposal; no splits applied or full build run.',
 'segments':[
  {
   'unit':'game/actor_controllers_db_fa_tail','start':'0x800C0264','end':'0x800C2610',
   'category':'game_c','confidence':'medium','factory_ready':True,'probe_function':'fn_800C0EBC',
   'evidence':[
    '0x800C0EBC: exact 260-byte update/gate/static-dispatch/contact C probe, ProDG 3.9.3 -c -O3; receipt fd6f9140de6640a3b3704326020a9c4d. Five supporting probes cover DB/DC/F9/FA/default paths (496 more bytes). See compiler-probes.json.',
    'Registry pairs 0x8021D6A0/0x8021D6A8/0x8021D6B0/0x8021D790/0x8021D798 identify DB/DC/DD/F9/FA; tables 0x8021F264/0x8021F4C4/0x8021F4E0/0x8021F5E8/0x8021F5F8 and shared default table 0x8021F614 explain all scoped actor families.',
    '0x800C0560 (1844 bytes), 0x800C1288 (952) and 0x800C1B68 (1988) implement procedural contact sweeps, staged spawning, target-relative motion and geometry history. All six actor indirect calls use fixed state arrays.',
    'Left-edge 0x800C0264 is DB major entry 2 at 0x8021F26C, dispatched by preceding 0x800BF258 at 0x800BF2BC. Final actor wrapper 0x800C25F0 ends at 0x800C2610, where variadic debug text begins.'
   ],
   'reason':'48 functions aggregate a DB controller tail, DC/DD/F9/FA and shared default actor callbacks. Six exact C probes and substantial handler/table inspection support the pinned game C lane. Reconstructed name, not an original filename; recover preceding DB extent, asset identities, full actor/model types and spawn ABI before refinement.'
  },
  {
   'unit':'game/debug_text_format_queue','start':'0x800C2610','end':'0x800C3358',
   'category':'game_c','confidence':'medium','factory_ready':True,'probe_function':'fn_800C3294',
   'evidence':[
    '0x800C3294: exact 196-byte C probe with 128-slot bank search, seven-byte header, text/NUL copy and global allocation cursor, ProDG 3.9.3 -c -O3; receipt def082f0893f49248be68a57bad0a09a.',
    '0x800C2610/0x800C26B8 are game text variadic wrappers; formatter 0x800C2790 (1860 bytes) supports custom %v four-float output at 0x800C2DF4..0x800C2E18; 0x800C2ED4 (704 bytes) handles decimal float formatting. Digit strings 0x8021F630/0x8021F641 have actual code xrefs.',
    'Game font initializer 0x800C3194 is called at 0x800E1A34; text state 0x80263680, bank 0x8026468D, queue 0x80264710 and cursor 0x80338184 establish a custom service. ESP diagnostics call its wrapper at 0x800C4AB4.',
    '0x800C3294 returns at 0x800C3354. Right boundary 0x800C3358 begins the ESP animation-id predicate used by following effect pool/helpers.'
   ],
   'reason':'Seven functions form a custom game debug text formatter/queue/font-setup service. Exact nontrivial C codegen, its own protocol/state and game callers support admission; no SDK/MSL/middleware implementation identity is established. Recover aggregate-based draw/flush/reset consumers, full font descriptors and variadic declarations during matching; original filename remains unknown.'
  },
  {
   'unit':'game/esp_effects_front','start':'0x800C3358','end':'0x800CFE14',
   'category':'game_c','confidence':'medium','factory_ready':True,'probe_function':'fn_800C5C84',
   'evidence':[
    '0x800C5C84: exact 180-byte C substate-dispatch/lifetime/alpha-and-color-removal probe, ProDG 3.9.3 -c -O3; receipt 0b7f854bfc7e42ebae5f3ffea1e53e4f. Supporting cleanup 0x800C53F8 (56 bytes) and late visibility/fade 0x800CEB24 (104) also match.',
    '0x800C4A34 references ESP_NO_DATA / ESP_NO_ANM at 0x80200800/0x8020082C; 0x800C4C4C and allocation wrappers reference ESP/ANM diagnostics at 0x80200854/0x80200890. Game-specific 0x388-byte pool, +0xC9 type and +0x110 draw callback join rendering, animation, allocation and effects.',
    '0x800C46C4 dispatches 53-entry static type table 0x80220F40 at 0x800C4794. All 35 effect indirect sites are fixed arrays or their local copies. Large inspected bodies include 0x800C3C08, 0x800C5940, 0x800C95D0, 0x800CA86C, 0x800CC1F0, 0x800CE1B4 and 0x800CF8E0.',
    'Type 40 is scoped 0x800CF8E0; type 41 at table word 0x80220FE4 is next-container 0x800CFE14. This is an ESP front, not a recovered original file. GX/MSL/pool callees outside scope retain their ownership/classification.'
   ],
   'reason':'172 functions form the front of a coherent procedural game ESP system: resource/render/animation services, visual/pickup callbacks and numeric overlays. Three exact C probes across the group plus substantial gameplay/render/state inspection support admission. Recover the full effect/animation/GX ABI and later types before refinement. Texture traversal and color-packing candidate probes remain unmatched and are excluded from admission evidence; no compiler change or external-library admission is proposed.'
  }
 ]}
(OUT/'proposal.json').write_text(json.dumps(plan,indent=2)+'\n')
(OUT/'proposal.splits.txt').write_text('# Proposed text ownership only; data ownership remains unchanged.\n# See research/regions/unknown_pre_main_06-92a803b8/report.md.\n\n'+''.join(f"{x['unit']}:\n\t.text       start:{x['start']} end:{x['end']}\n\n" for x in plan['segments']))
