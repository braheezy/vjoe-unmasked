"""Generate a complete annotated inventory; responsibility labels are reconstructed.

This map is coarse behavioral observation, not proposed canonical symbol renaming.
For details/limits consult report.md and original checked instructions.
"""
from pathlib import Path
import collections
import json

HERE=Path(__file__).resolve().parent
A=HERE/'artifacts'
fs=json.loads((A/'inventory.json').read_text())
plan=json.loads((HERE/'proposal.json').read_text())
tables=json.loads((A/'tables.json').read_text())
incoming=collections.Counter(c['address'] for c in json.loads((A/'callers.json').read_text()))
table_entries=collections.defaultdict(list)
for t in tables:
    for e in t['function_entries']:
        table_entries[e['function']].append(f"{t['address']}[{e['index']}] ({e['entry_address']})")

roles='''
800CFE14|ESP type 41: multistage linked actor/effect creation, contact-height query, event/audio and cleanup
800D05D4|Type-41 spatial/event helper: enumerate targets, distance test and stage-event requests
800D06FC|ESP type 42: flags, general tick, clamped halfword timer and five-state array
800D079C|Type-42 state: trigonometric position/scale trajectory and phase counters
800D0A44|Type-42 initialization: animation/render flags, scalar setup and audio
800D0BEC|Type-42 state: trigonometric movement, scale/fade progression and release
800D0E18|Type-42 state: timed effect/audio/camera-shake and release
800D1044|Type-42 state: randomized direction/motion/scalars and release
800D12A8|ESP type 43: attached effect spawning, randomized children, context gates and fade/expansion
800D1690|ESP type 44: general tick, context gate and trigonometric scalar update
800D1760|ESP type 45: fixed substate dispatch, attachment lifetime and alpha/RGB/scale removal tests
800D1824|Type-45 initialization: animation initializer, render flag and substate advance
800D1858|Type-45 state: matrix/vector motion, frame-scaled fade, animation and linked actor action invalidation
800D1B28|ESP type 46: general effect-tick forwarding wrapper
800D1B48|ESP type 47: removal/context gate and fixed four-state dispatch
800D1BE4|Type-47 initialization: animation initializer, render flag and substate advance
800D1C18|Type-47 state: vector motion, stage-coordinate adjustment and animation tick
800D1CF8|Type-47 state: rotation-derived motion using matrix/vector services
800D1E58|Type-47 state: scalar/position arithmetic and stage-counter transitions
800D1F14|ESP type 48: sixteen-position history, trigonometric RGB, attached particle emission and fade
800D2410|ESP type 50: removal flag, fixed substate array and color/threshold helper
800D24C4|Type-50 initialization: animation initializer, render flag and substate advance
800D24F8|Type-50 state: frame-scaled vector motion, damping and animation progression
800D27F0|Type-50 helper: subtype/state-selected color/alpha/scalar ramps
800D2B98|Type-50 state: rotation-derived vector movement
800D2C80|ESP type 51: static state dispatch and scalar/alpha removal checks
800D2D2C|Type-51 initialization: animation, subtype-specific render/scale parameters and state advance
800D2D94|Type-51 state: context-dependent motion/fade, sequential animation IDs and release
800D2F38|ESP type 52: delayed visibility, height threshold, child emission and general tick
800D2FE4|Create/configure a type-52 ESP from integer position and mixed integer/float parameters
800D3120|Type-52 child emission: offset Y, allocate effect 0x128/type 0x34 and configure flags/scalars
800D31B8|View-depth ordering key: subtract eye, dot with view direction, near clamp, integer bucket and bounds
800D3268|Insert a self-data/draw-callback node into the bounded depth bucket linked list
800D32AC|Select drawing passes and external render setup from game flags; consume ordered queue
800D3440|Two-pass queue traversal with flag masks and explicitly installed draw callbacks
800D3580|Reset 1,046 sentinel buckets and link them in descending order, ending at null
800D35EC|ETASK types 0..16: gate and fixed major-state dispatch
800D3634|ETASK completion: progression/active bits, queue ordering, bound actor cleanup and counters
800D395C|ETASK initialization: paired bound actors/contact descriptors, difficulty-indexed settings and active bit
800D3BBC|ETASK action phases: screen transition requests, status/counter effects and completion flags
800D3E98|ETASK effect helper: construct screen effects selected by descriptor/status fields
800D40CC|ETASK effect helper: position/scalar templates and status display effects
800D430C|ETASK status counter: animated tens/ones ESP replacement, difficulty-selected target and completion
800D4840|Map descriptor/type codes to display resource IDs (fixed switch, not decimal extraction)
800D4948|Build task status ESPs using descriptor/resource mapping and position templates
800D4AE8|ETASK types 17..19: gate and alternate fixed major-state dispatch
800D4B30|Alternate ETASK completion: inherited completion handling and linked actor/context updates
800D4CCC|Alternate task action phases: transition/effect requests, timed scalar path and completion display
800D4F44|Alternate ETASK status counter: phased screen-effect creation/replacement and value updates
800D53EC|Construct alternate task status/result screen effects and numeric parameters
800D5664|Inline special ETASK major dispatch through four-entry array
800D569C|Special ETASK init: compute criteria/rating state, set flags and advance major
800D5714|Special ETASK action: wait for remaining tasks, request transition, display criteria/results and clear
800D58F0|Special ETASK action: transition request, timed effect helper and reset
800D59C8|Special ETASK action: audio/transition request, effect helper and reset
800D5A94|Special task display: template-driven ESP creation and layout/scalars
800D5D38|Special task display variant: ESP layout with randomized scalar
800D5FC4|ETASK pool update: 0x120 stride, type dispatch, trigger/progression activation and inline results task
800D61AC|Count active ETASK records using signed-short limit and signed-byte result
800D6204|Find active ETASK with matching type; signed-short index and 0x120-byte stride
800D6264|Compact ETASK order indices above removed index; clamp decremented signed halfword
800D62E0|Initialize inline result/criteria state and stage result service
800D640C|Compute three thresholded criteria, rounded aggregate grade, stage reward lookup and history
800D67D8|Build staged criteria/grade/reward ESP overlay; input/timer completion
800D6CE4|Create/configure a screen-space ESP with mixed integer/float input
800D6DDC|Create numeric screen display from decimal digits and resource/layout parameters
800D71D0|Create another numeric screen display using digit/layout/scale parameters
800D73B8|Adjust result criterion counter for input codes 0/7, set criterion flag and clamp counter to 0..30000
800D741C|Increment run/task counter and current room/task history halfword
800D7464|Snapshot player/task counters through external helpers into inline result state
800D74AC|Reset 4-by-10 bytes of stage/task history to value five
800D74F0|Game-mode-gated forwarding call to ETASK pool update
800D7520|Stage-indexed setup descriptors: reset relevant work, loop 0x4C records and register through external service
800D75D4|Select matching active ETASK types for countdown/deactivation/completion transition
800D7698|Query matching active/flagged ETASK countdown, otherwise minus one
800D7704|Spawn/configure temporary bound actor, contact template and helper allocation for stage task
800D79D8|Release linked bound-actor helper and the actor
800D7A54|Staged scene/task transition: audio readiness, screen ESP, timers/fade and context flag restoration
800D7E1C|Stage/room route-setup registry dispatch through static descriptor and second-level callback arrays
800D7F10|Clear route sample flags, build samples, snapshot route and store handle
800D7FA8|Route setup variant: mark a selected waypoint, build and snapshot route
800D804C|Route setup variant: mark selected waypoints, build with explicit parameters and snapshot route
800D8108|Allocate aligned route snapshot; copy 0x1C waypoint/0x10 sample arrays and flush cache
800D81CC|Restore route counts/pointers from a saved snapshot handle
800D8224|Select actor cue category from actor kind/type and game character code
800D8318|Play timed actor cue records: category lookup, two output channels, cursor and countdown
800D8414|Advance/skip timed cue records by a requested tick count
800D8464|Bind two relative cue streams to actor control state and initialize output bytes
800D84C0|Tick enabled actor cue channels through the cue player
800D8528|Advance actor cue channels by one tick through skip helper
800D8590|Enumerate actors and tick cue channels for eligible kinds
800D8618|Enumerate actors and clear cue state for eligible kinds
800D868C|Persistent gameplay loop: input pause toggle, audio/overlay handling, phase update and frame service
800D88E4|Remap input button bits in five context input words under game/settings gates
800D8B60|Dispatch two gameplay phases using context byte +0xC1 and fixed function array
800D8B9C|Gameplay phase zero: reset task history, game/audio service setup, load stage and advance phase
800D8CF0|Gameplay phase one: transition check, full frame update and partial-update helper
800D8D60|Game frame orchestration: actor/ESP/event/contact/camera/audio/model updates and end-of-frame reset
800D9044|Partial frame update: selected scene/coordinate/effect/camera services
800D907C|Enumerate actor group and run per-record pre-frame helper
800D90E8|Enumerate actor group, clear response state, update model/scene work and selected actor transforms
800D9234|Enumerate actor group, update frame fields/model transforms and game context gates
800D9354|Stage/room transition state and input/context gating
800D94E0|Stage reset/load orchestration: retain/checkpoint state, clear pools, initialize subsystems, route and actors
800D9A08|Stage transition/audio readiness gate, resource release and stage reload
800D9AB4|Conditional checkpoint/stage state reset and saved state transfer
800D9B70|Clear transient game context, player storage, allocated work pools and ESP active bitset
800D9CDC|Traverse active work pools and release actors, effects, models, parts and associated resources
800DA094|Allocate labeled MU/EM/OM/SCR/ESP/PRIM/LIGHT/COLLISION/SCE/PARTS/MODEL/MEMORY/ETASK/TEXOBJ work
800DA2FC|Copy stage scalar table and select initial context +0xB8 value
800DA38C|Game-mode-gated timer updates and saturated stage elapsed-frame count
800DA3EC|Main actor/contact collision update: snapshots, pair tests, floor/ceiling/attached-shape queries and ESP contacts
800DAB60|Post-contact stage: collision bounds, player and linked transform adjustment helpers
800DABA4|Per-frame dynamic contact/player position adjustments and vertical geometry query
800DAD44|Query player contact pool and vertical geometry using shared player state
800DADDC|Route/camera-coordinate contact adjustment with distance and coordinate services
800DAF24|Player/world contact adjustment, transforms and horizontal/vertical geometry queries
800DB128|Actor/player contact result handling, position update and selected context/response fields
800DB468|Build linked-part matrix/vector contact query from actor geometry
800DB65C|Contact geometry helper: select contact pool and construct transformed bounds/normal parameters
800DB794|Dynamic actor-pair contact tests: pool selection, geometry checks, response records and result helper
800DBCE8|Geometric pair helper: contact/actor shape checks and conditional response updates
800DBE2C|Swept horizontal/triangle contact query over 0x54 collision records and 0x48 triangles; nearest result
800DC4DC|Build swept contact broad bounds from vectors, extent and distance
800DC5D8|Vertical/floor collision geometry query over game collision records and triangles
800DCA78|Opposite vertical/ceiling collision geometry query with masks and output fields
800DCE58|Temporary shape/contact descriptor and swept geometry query
800DCFA8|Transform attached contact shape and run horizontal swept geometry query
800DD14C|Transform attached contact shape and run vertical collision query
800DD228|Actor contact/position response: normal, route-coordinate adjustment and model propagation
800DD43C|Toggle double-buffered contact bank and clear two 0x60-byte contact pools
800DD4C4|Reset actor contact-response storage through external clear routine
800DD4F4|Transform active contacts' local positions into world positions
800DD574|Copy active contacts' current world positions to previous positions
800DD5F8|Find/choose contact slot and import shape descriptor/scalars/flags into a 0x60 record
800DD838|Create contact record from explicit descriptor and transform/attachment parameters
800DD9A0|Choose pool, create actor contact, bind attachment matrix, transform and initialize previous position
800DDA94|Convenience wrapper to create actor contact from template/explicit fields
800DDAF0|Convenience wrapper around player/contact reference-position reset
800DDB4C|Reset selected actor-relative vector/state through shared player and external state helper
800DDBAC|Select global/actor/linked contact pool and capacity; missing linked storage returns one
800DDCC4|Distance/extent test for contact geometry input
800DDD14|Point/segment geometry helper with distance, normalization and scaling
800DDE20|Swept finite-radius segment versus triangle: Y slab clipping, projected edges and intersection output
800DE3A8|Matrix/vector contact helper constructing transformed coordinates and normalized/scaled direction
800DE4D4|Matrix/vector contact helper constructing transformed points and normalized direction
800DE5C4|Rotation-matrix construction and transformed contact geometry helper
800DE66C|Point/triangle geometric predicate using distance and normalized directions
800DE9A4|Wrapper selecting fixed geometry parameters for point/triangle predicate
800DEA40|Triangle/segment intersection wrapper combining plane and bounded intersection tests
800DEAA8|Compute triangle plane and test segment intersection
800DEB10|Plane/segment intersection and scalar bounds helper
800DEC64|Projected edge/intersection scalar classification helper
800DECF8|Finite-radius edge/segment contact: projected distances, endpoints and intersection selection
800DEFE4|Projected point/line distance and scalar output helper
800DF13C|Compute normalized triangle normal from vector differences and cross product
800DF1AC|Projected triangle membership/bounds computation with epsilon handling
800DF310|Signed triangle-plane distance via normal and dot product
800DF370|Triangle-normal dot product against segment direction
800DF3D0|Triangle/point side tests using cross/dot products
800DF594|Projected segment-side predicate using line/dot helpers
800DF608|Bounded plane/segment intersection and triangle membership helper
800DF83C|Collision-linked geometry/resource operation using external parts/model services
800DF928|Update active collision record geometry/transforms and broad bounds
800DFDBC|Query active contact's transformed world Y plus extent Y, otherwise zero
800DFE40|Sample up to 32 contacts at 40-unit steps along a segment; template flags and contact registration
800DFFE0|Configure chain/linked-part constraints using length, target vectors, transforms and axis/sign flags
'''
notes={int(line[:8],16):line[9:] for line in roles.strip().splitlines()}
assert set(notes)=={f['address'] for f in fs}, (set(notes)^{f['address'] for f in fs})
rows=[]
for f in fs:
    row={k:v for k,v in f.items() if k not in ('lines','instructions')}
    row.update(proposed_unit=next(s['unit'] for s in plan['segments'] if int(s['start'],16)<=f['address']<int(s['end'],16)),
               reconstructed_role=notes[f['address']],direct_incoming_sites=incoming[f['address']],
               table_entries=table_entries[f['name']], indirect_calls=sum(i['instruction'] in ('blrl','bctrl') for i in f['instructions']))
    rows.append(row)
(A/'functions-annotated.json').write_text(json.dumps(rows,indent=2)+'\n')
with (A/'function-map.md').open('w') as out:
    out.write('# Complete function map\n\nAll roles and unit names are reconstructed observations/interpretations, not recovered symbol names. Ends are exclusive. Full instructions, data and call PCs remain in inventory.json.\n\n')
    for s in plan['segments']:
        out.write(f"## {s['unit']}\n\n| Function | Exclusive end | Bytes | Reconstructed role | Incoming direct sites | Static callback entries |\n|---|---|---:|---|---:|---|\n")
        for r in rows:
            if r['proposed_unit']!=s['unit']: continue
            out.write(f"| {r['name']} | 0x{r['end']:08X} | {r['size']} | {r['reconstructed_role']} | {r['direct_incoming_sites']} | {'; '.join(r['table_entries']) or '—'} |\n")
        out.write('\n')
print(f'Annotated all {len(rows)} functions / {sum(r["size"] for r in rows)} bytes')
