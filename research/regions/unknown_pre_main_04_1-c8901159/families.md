# Observed controller families

These subdivisions explain all functions but are not proposed original source files. Hexadecimal selector labels follow static registry/state membership; missing selectors are handled elsewhere.

| Family | Start | End | Functions | Bytes | Major table | Responsibility |
|---|---|---|---:|---:|---|---|
| 76 tail | `0x8008CB18` | `0x8008DEA0` | 13 | 5000 | `0x8021BD4C` | Staged motion, ground/action dispatch, trigonometric movement and terminal response. |
| 77 | `0x8008DEA0` | `0x8008E1DC` | 9 | 828 | `0x8021BE6C` | Context-triggered linked-actor terminal sequence and effects. |
| 78 | `0x8008E1DC` | `0x8008E504` | 7 | 808 | `0x8021BE88` | Timed movement/effects and cycling bit selection. |
| 79 | `0x8008E504` | `0x8008E820` | 7 | 796 | `0x8021BEA4` | Scripted translation, randomized rotation and angular clamp. |
| 7A | `0x8008E820` | `0x8008E924` | 6 | 260 | `0x8021BF30` | Contact timer gates two template registrations. |
| 7B | `0x8008E924` | `0x80090180` | 9 | 6236 | `0x8021C058` | Linked actor initialization, cyclic rotation, breakup effects and model offsets. |
| 7D | `0x80090180` | `0x80090938` | 7 | 1976 | `0x8021C0E4` | Subtype-dependent linked actor spawn, contact/health and fragment cleanup. |
| 7E | `0x80090938` | `0x80093534` | 19 | 11260 | `0x8021C100` | Animation, gravity/bounce, linked motion, responses and attached effect. |
| 7F | `0x80093534` | `0x80093E44` | 10 | 2320 | `0x8021C2D0` | Contact/health, aiming/interpolation, spawning and terminal effects. |
| 80 | `0x80093E44` | `0x800944DC` | 7 | 1688 | `0x8021C3D4` | Gravity/bounce, contact displacement and staged return motion. |
| 82 | `0x800944DC` | `0x80094A4C` | 9 | 1392 | `0x8021C454` | Model-bound timed interpolation and effect position updates. |
| 84/DE/DF/E2/E3/E6/E7/E8 | `0x80094A4C` | `0x80094D90` | 8 | 836 | `0x8021C470` | Shared animation controller with linked child/model setup. |
| 85 | `0x80094D90` | `0x80094F44` | 8 | 436 | `0x8021C48C` | Compact animation controller and state transitions. |
| 86 | `0x80094F44` | `0x8009594C` | 7 | 2568 | `0x8021C4E0` | Cyclic swept geometry, two allocations, 32-vector history, audio/effects. |
| 88 | `0x8009594C` | `0x800960C8` | 9 | 1916 | `0x8021C4FC` | Subtype flags/contact state and randomized terminal visual sequence. |
| 89 | `0x800960C8` | `0x800976D0` | 20 | 5640 | `0x8021C6A8` | Three linked child sequences, common-result test, outcomes and spawned actors. |
| 8A/A6/B7 | `0x800976D0` | `0x800986C4` | 7 | 4084 | `0x8021C7B8` | Target/context-dependent vertical/sideways motion, audio, bounds and effects. |
| 8B | `0x800986C4` | `0x80098A4C` | 12 | 904 | `0x8021C7D4` | Linked alpha fade, timed visibility/flag changes and removal. |
| 8D | `0x80098A4C` | `0x800995CC` | 11 | 2944 | `0x8021C7F8` | Gravity, contact/health response, staged bounce/scale and death effects. |
| 8E | `0x800995CC` | `0x800998E0` | 7 | 788 | `0x8021C8C4` | Model/vector initialization and target-relative transform/contact. |
| 8F + shared 90 response | `0x800998E0` | `0x80099F94` | 11 | 1716 | `0x8021C918` | Linked geometry lowering, timed hold and raising; shared contact flag response. |
| 91/96/B9 front | `0x80099F94` | `0x8009A538` | 6 | 1444 | `0x8021C944` | Contact/health, subtype initialization, attached effects and out-of-range actions. |
