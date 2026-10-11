# Complete function map

Every original function is included once, in address order. Labels describe observed registry/table roles and reconstructed responsibilities; they are not recovered function names or applied symbol edits. State indices are decimal; registry selectors are hexadecimal. Major/action tables are initialized global arrays, except the local-copy action array at 0x801FDBE8.

| Function | End exclusive | Bytes | Family | Observed table/callback roles | Functional observation |
|---|---|---:|---|---|---|
| `fn_800800A8` | `0x80080BF4` | 2892 | common action 35/support | common action[35] @ 0x802140E8 | Common action 35: animation, target-relative movement and substage 0..12 effects. |
| `fn_80080BF4` | `0x80080DB4` | 448 | common action 35/support | Direct-call helper/common action | Transform an offset, spawn an actor, install parent link and motion fields. |
| `fn_80080DB4` | `0x80080E3C` | 136 | common action 35/support | Direct-call helper/common action | Conditional attached effect 0x128: position, flags and float configuration; exact C. |
| `fn_80080E3C` | `0x800811B0` | 884 | common action 35/support | Direct-call helper/common action | Kind-dependent actor/effect spawns, sound and links; shared by earlier actions. |
| `fn_800811B0` | `0x8008131C` | 364 | common action 35/support | Direct-call helper/common action | Target/terrain-relative motion thresholds choose the next state; earlier callers. |
| `fn_8008131C` | `0x800813E4` | 200 | 4D/4E/4F | registry update selector 0x4d; registry update selector 0x4e; registry update selector 0x4f | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800813E4` | `0x800813E8` | 4 | 4D/4E/4F | registry secondary/response selector 0x4d; registry secondary/response selector 0x4e; registry secondary/response selector 0x4f | Empty callback/state slot (blr only). |
| `fn_800813E8` | `0x80081484` | 156 | 4D/4E/4F | major[0] @ 0x8021AE54 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80081484` | `0x800815E0` | 348 | 4D/4E/4F | major[1] @ 0x8021AE58 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800815E0` | `0x80081628` | 72 | 4D/4E/4F | major[2] @ 0x8021AE5C | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80081628` | `0x8008162C` | 4 | 4D/4E/4F | major[3] @ 0x8021AE60 | Empty callback/state slot (blr only). |
| `fn_8008162C` | `0x80081630` | 4 | 4D/4E/4F | major[4] @ 0x8021AE64; major[5] @ 0x8021AE68; major[6] @ 0x8021AE6C | Empty callback/state slot (blr only). |
| `fn_80081630` | `0x80081734` | 260 | 51 | registry update selector 0x51 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80081734` | `0x80081738` | 4 | 51 | registry secondary/response selector 0x51 | Empty callback/state slot (blr only). |
| `fn_80081738` | `0x800817D0` | 152 | 51 | major[0] @ 0x8021AF50 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800817D0` | `0x800817D4` | 4 | 51 | major[1] @ 0x8021AF54 | Empty callback/state slot (blr only). |
| `fn_800817D4` | `0x80081838` | 100 | 51 | major[2] @ 0x8021AF58 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80081838` | `0x8008183C` | 4 | 51 | major[3] @ 0x8021AF5C | Empty callback/state slot (blr only). |
| `fn_8008183C` | `0x80081840` | 4 | 51 | major[4] @ 0x8021AF60; major[5] @ 0x8021AF64; major[6] @ 0x8021AF68 | Empty callback/state slot (blr only). |
| `fn_80081840` | `0x800819E0` | 416 | 54 | registry update selector 0x54 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800819E0` | `0x800819E4` | 4 | 54 | registry secondary/response selector 0x54 | Empty callback/state slot (blr only). |
| `fn_800819E4` | `0x80081ADC` | 248 | 54 | major[0] @ 0x8021AF6C | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80081ADC` | `0x80081C74` | 408 | 54 | major[1] @ 0x8021AF70 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80081C74` | `0x80081FAC` | 824 | 54 | action[0] @ 0x8021AF88 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80081FAC` | `0x8008269C` | 1776 | 54 | action[1] @ 0x8021AF8C | Substaged animation, rotation and movement sequence. |
| `fn_8008269C` | `0x80082DB4` | 1816 | 54 | action[2] @ 0x8021AF90 | Substaged rotation/movement with sound/effect calls. |
| `fn_80082DB4` | `0x800833C0` | 1548 | 54 | action[3] @ 0x8021AF94 | Timed animation/motion continuation and state changes. |
| `fn_800833C0` | `0x800833E0` | 32 | 54 | major[2] @ 0x8021AF74 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800833E0` | `0x800838FC` | 1308 | 54 | Direct-call helper/common action | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800838FC` | `0x80083934` | 56 | 54 | major[3] @ 0x8021AF78 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80083934` | `0x80083AA4` | 368 | 54 | action[0] @ 0x8021AF98 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80083AA4` | `0x80083BD4` | 304 | 54 | action[1] @ 0x8021AF9C | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80083BD4` | `0x80083BD8` | 4 | 54 | major[4] @ 0x8021AF7C | Empty callback/state slot (blr only). |
| `fn_80083BD8` | `0x80083BDC` | 4 | 54 | major[5] @ 0x8021AF80 | Empty callback/state slot (blr only). |
| `fn_80083BDC` | `0x80083BE0` | 4 | 54 | major[6] @ 0x8021AF84 | Empty callback/state slot (blr only). |
| `fn_80083BE0` | `0x80083CE0` | 256 | 55 | registry update selector 0x55 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80083CE0` | `0x80083D50` | 112 | 55 | registry secondary/response selector 0x55 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80083D50` | `0x80083DC8` | 120 | 55 | major[0] @ 0x8021B080 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80083DC8` | `0x80083E00` | 56 | 55 | major[1] @ 0x8021B084 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80083E00` | `0x80083EF8` | 248 | 55 | action[0] @ 0x8021B09C | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80083EF8` | `0x800840D4` | 476 | 55 | action[1] @ 0x8021B0A0 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800840D4` | `0x80084194` | 192 | 55 | major[2] @ 0x8021B088 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80084194` | `0x800843D0` | 572 | 55 | action[0] @ 0x8021B0A4; action[2] @ 0x8021B0AC; action[3] @ 0x8021B0B0; action[4] @ 0x8021B0B4 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800843D0` | `0x80084634` | 612 | 55 | action[5] @ 0x8021B0B8; action[6] @ 0x8021B0BC | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80084634` | `0x80084890` | 604 | 55 | action[1] @ 0x8021B0A8 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80084890` | `0x800848F0` | 96 | 55 | Direct-call helper/common action | Conditional attached effect helper for controller 55. |
| `fn_800848F0` | `0x80084B60` | 624 | 55 | major[3] @ 0x8021B08C | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80084B60` | `0x80084B64` | 4 | 55 | major[4] @ 0x8021B090 | Empty callback/state slot (blr only). |
| `fn_80084B64` | `0x80084B68` | 4 | 55 | major[5] @ 0x8021B094 | Empty callback/state slot (blr only). |
| `fn_80084B68` | `0x80084B6C` | 4 | 55 | major[6] @ 0x8021B098 | Empty callback/state slot (blr only). |
| `fn_80084B6C` | `0x80084C3C` | 208 | 58 | registry update selector 0x58 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80084C3C` | `0x80084C40` | 4 | 58 | registry secondary/response selector 0x58 | Empty callback/state slot (blr only). |
| `fn_80084C40` | `0x80084C98` | 88 | 58 | major[0] @ 0x8021B168 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80084C98` | `0x80085044` | 940 | 58 | major[1] @ 0x8021B16C | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80085044` | `0x80085048` | 4 | 58 | major[2] @ 0x8021B170 | Empty callback/state slot (blr only). |
| `fn_80085048` | `0x80085058` | 16 | 58 | major[3] @ 0x8021B174 | State callback clears a flag bit; inspect retained instructions for exact field. |
| `fn_80085058` | `0x8008505C` | 4 | 58 | major[4] @ 0x8021B178 | Empty callback/state slot (blr only). |
| `fn_8008505C` | `0x80085060` | 4 | 58 | major[5] @ 0x8021B17C | Empty callback/state slot (blr only). |
| `fn_80085060` | `0x80085064` | 4 | 58 | major[6] @ 0x8021B180 | Empty callback/state slot (blr only). |
| `fn_80085064` | `0x8008525C` | 504 | 5B | registry update selector 0x5b | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_8008525C` | `0x800852EC` | 144 | 5B | major[0] @ 0x8021B264 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800852EC` | `0x80085334` | 72 | 5B | major[1] @ 0x8021B268 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80085334` | `0x80085580` | 588 | 5B | major[2] @ 0x8021B26C | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80085580` | `0x8008561C` | 156 | 5B | major[3] @ 0x8021B270 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_8008561C` | `0x80085620` | 4 | 5B | major[4] @ 0x8021B274; major[5] @ 0x8021B278; major[6] @ 0x8021B27C | Empty callback/state slot (blr only). |
| `fn_80085620` | `0x800856DC` | 188 | 5D/5F | registry update selector 0x5d; registry update selector 0x5f | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800856DC` | `0x800856E0` | 4 | 5D/5F | registry secondary/response selector 0x5d; registry secondary/response selector 0x5f | Empty callback/state slot (blr only). |
| `fn_800856E0` | `0x80085854` | 372 | 5D/5F | major[0] @ 0x8021B6A8 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80085854` | `0x8008626C` | 2584 | 5D/5F | major[1] @ 0x8021B6AC | Multi-substage effects, audio/light handles and context-record tests. |
| `fn_8008626C` | `0x800862E4` | 120 | 5D/5F | Direct-call helper/common action | Cleanup of controller-specific handles. |
| `fn_800862E4` | `0x8008632C` | 72 | 5D/5F | major[2] @ 0x8021B6B0 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_8008632C` | `0x80086330` | 4 | 5D/5F | major[3] @ 0x8021B6B4 | Empty callback/state slot (blr only). |
| `fn_80086330` | `0x80086334` | 4 | 5D/5F | major[4] @ 0x8021B6B8; major[5] @ 0x8021B6BC; major[6] @ 0x8021B6C0 | Empty callback/state slot (blr only). |
| `fn_80086334` | `0x80086404` | 208 | 5E | registry update selector 0x5e | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80086404` | `0x80086408` | 4 | 5E | registry secondary/response selector 0x5e | Empty callback/state slot (blr only). |
| `fn_80086408` | `0x80086488` | 128 | 5E | major[0] @ 0x8021B6C4 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80086488` | `0x800864C0` | 56 | 5E | major[1] @ 0x8021B6C8 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800864C0` | `0x80086570` | 176 | 5E | action[0] @ 0x8021B6E0 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80086570` | `0x80086730` | 448 | 5E | action[1] @ 0x8021B6E4 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80086730` | `0x80086D64` | 1588 | 5E | action[2] @ 0x8021B6E8 | Effect spawning and event-trigger continuation. |
| `fn_80086D64` | `0x80086D68` | 4 | 5E | major[2] @ 0x8021B6CC | Empty callback/state slot (blr only). |
| `fn_80086D68` | `0x80086E20` | 184 | 5E | major[3] @ 0x8021B6D0 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80086E20` | `0x80086E24` | 4 | 5E | major[4] @ 0x8021B6D4 | Empty callback/state slot (blr only). |
| `fn_80086E24` | `0x80086E28` | 4 | 5E | major[5] @ 0x8021B6D8 | Empty callback/state slot (blr only). |
| `fn_80086E28` | `0x80086E2C` | 4 | 5E | major[6] @ 0x8021B6DC | Empty callback/state slot (blr only). |
| `fn_80086E2C` | `0x80086FA4` | 376 | 60 | registry update selector 0x60 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80086FA4` | `0x80086FE4` | 64 | 60 | registry secondary/response selector 0x60 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80086FE4` | `0x80087188` | 420 | 60 | major[0] @ 0x8021B75C | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80087188` | `0x80087764` | 1500 | 60 | major[1] @ 0x8021B760 | Timed model/audio phases with stored audio/effect handles. |
| `fn_80087764` | `0x800879B8` | 596 | 60 | major[2] @ 0x8021B764 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800879B8` | `0x800879BC` | 4 | 60 | major[3] @ 0x8021B768 | Empty callback/state slot (blr only). |
| `fn_800879BC` | `0x800879C0` | 4 | 60 | major[4] @ 0x8021B76C; major[5] @ 0x8021B770; major[6] @ 0x8021B774 | Empty callback/state slot (blr only). |
| `fn_800879C0` | `0x80087ADC` | 284 | 61 | registry update selector 0x61 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80087ADC` | `0x80087B50` | 116 | 61 | registry secondary/response selector 0x61 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80087B50` | `0x80087CE4` | 404 | 61 | major[0] @ 0x8021B9A8 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80087CE4` | `0x80087F1C` | 568 | 61 | action[0] @ 0x8021B9C4 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80087F1C` | `0x8008805C` | 320 | 61 | action[1] @ 0x8021B9C8 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_8008805C` | `0x800881EC` | 400 | 61 | action[2] @ 0x8021B9CC | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800881EC` | `0x80088224` | 56 | 61 | major[1] @ 0x8021B9AC | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80088224` | `0x800882B0` | 140 | 61 | major[2] @ 0x8021B9B0 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800882B0` | `0x80088454` | 420 | 61 | major[3] @ 0x8021B9B4 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80088454` | `0x80088458` | 4 | 61 | major[4] @ 0x8021B9B8; major[5] @ 0x8021B9BC | Empty callback/state slot (blr only). |
| `fn_80088458` | `0x8008845C` | 4 | 61 | major[6] @ 0x8021B9C0 | Empty callback/state slot (blr only). |
| `fn_8008845C` | `0x80088610` | 436 | 61 | Direct-call helper/common action | Articulated model matrix/vector transform helper. |
| `fn_80088610` | `0x80088708` | 248 | 62 | registry update selector 0x62 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80088708` | `0x8008870C` | 4 | 62 | registry secondary/response selector 0x62 | Empty callback/state slot (blr only). |
| `fn_8008870C` | `0x80088788` | 124 | 62 | major[0] @ 0x8021B9D0 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80088788` | `0x800887C0` | 56 | 62 | major[1] @ 0x8021B9D4 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800887C0` | `0x80088BB4` | 1012 | 62 | action[0] @ 0x8021B9EC | Movement/rotation action with timer and substage transitions. |
| `fn_80088BB4` | `0x8008908C` | 1240 | 62 | action[1] @ 0x8021B9F0 | Movement/rotation action with interpolation and effects. |
| `fn_8008908C` | `0x80089408` | 892 | 62 | action[2] @ 0x8021B9F4 | Movement/rotation action continuation. |
| `fn_80089408` | `0x80089624` | 540 | 62 | action[3] @ 0x8021B9F8 | Timed movement action continuation. |
| `fn_80089624` | `0x80089688` | 100 | 62 | major[2] @ 0x8021B9D8 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80089688` | `0x800896B8` | 48 | 62 | major[3] @ 0x8021B9DC | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_800896B8` | `0x800896BC` | 4 | 62 | major[4] @ 0x8021B9E0 | Empty callback/state slot (blr only). |
| `fn_800896BC` | `0x800896C0` | 4 | 62 | major[5] @ 0x8021B9E4 | Empty callback/state slot (blr only). |
| `fn_800896C0` | `0x800896C4` | 4 | 62 | major[6] @ 0x8021B9E8 | Empty callback/state slot (blr only). |
| `fn_800896C4` | `0x8008971C` | 88 | 63 | registry update selector 0x63 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_8008971C` | `0x80089720` | 4 | 63 | registry secondary/response selector 0x63 | Empty callback/state slot (blr only). |
| `fn_80089720` | `0x80089748` | 40 | 63 | major[0] @ 0x8021BB4C | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80089748` | `0x80089780` | 56 | 63 | major[1] @ 0x8021BB50 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80089780` | `0x800898B4` | 308 | 63 | action[0] @ 0x8021BB68 | Wrapped phase and trigonometric displacement. |
| `fn_800898B4` | `0x800899E8` | 308 | 63 | action[1] @ 0x8021BB6C | Wrapped phase and trigonometric displacement. |
| `fn_800899E8` | `0x800899EC` | 4 | 63 | action[2] @ 0x8021BB70 | Empty callback/state slot (blr only). |
| `fn_800899EC` | `0x800899F0` | 4 | 63 | major[2] @ 0x8021BB54 | Empty callback/state slot (blr only). |
| `fn_800899F0` | `0x80089A00` | 16 | 63 | major[3] @ 0x8021BB58 | State callback clears a flag bit; inspect retained instructions for exact field. |
| `fn_80089A00` | `0x80089A04` | 4 | 63 | major[4] @ 0x8021BB5C | Empty callback/state slot (blr only). |
| `fn_80089A04` | `0x80089A08` | 4 | 63 | major[5] @ 0x8021BB60 | Empty callback/state slot (blr only). |
| `fn_80089A08` | `0x80089A0C` | 4 | 63 | major[6] @ 0x8021BB64 | Empty callback/state slot (blr only). |
| `fn_80089A0C` | `0x80089A64` | 88 | 6C/6D | registry update selector 0x6c; registry update selector 0x6d | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80089A64` | `0x80089A68` | 4 | 6C/6D | registry secondary/response selector 0x6c; registry secondary/response selector 0x6d | Empty callback/state slot (blr only). |
| `fn_80089A68` | `0x80089A90` | 40 | 6C/6D | major[0] @ 0x8021BB74 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80089A90` | `0x80089C18` | 392 | 6C/6D | major[1] @ 0x8021BB78 | Wrapped rotation and linked-state fade behavior. |
| `fn_80089C18` | `0x80089C1C` | 4 | 6C/6D | major[2] @ 0x8021BB7C | Empty callback/state slot (blr only). |
| `fn_80089C1C` | `0x80089C2C` | 16 | 6C/6D | major[3] @ 0x8021BB80 | State callback clears a flag bit; inspect retained instructions for exact field. |
| `fn_80089C2C` | `0x80089C30` | 4 | 6C/6D | major[4] @ 0x8021BB84 | Empty callback/state slot (blr only). |
| `fn_80089C30` | `0x80089C34` | 4 | 6C/6D | major[5] @ 0x8021BB88 | Empty callback/state slot (blr only). |
| `fn_80089C34` | `0x80089C38` | 4 | 6C/6D | major[6] @ 0x8021BB8C | Empty callback/state slot (blr only). |
| `fn_80089C38` | `0x80089C9C` | 100 | 6E | registry update selector 0x6e | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80089C9C` | `0x80089CA0` | 4 | 6E | registry secondary/response selector 0x6e | Empty callback/state slot (blr only). |
| `fn_80089CA0` | `0x80089DB4` | 276 | 6E | major[0] @ 0x8021BB90 | Template, subtype, sound, effect and state initialization; exact C. |
| `fn_80089DB4` | `0x80089DEC` | 56 | 6E | major[1] @ 0x8021BB94 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_80089DEC` | `0x80089E98` | 172 | 6E | action[0] @ 0x8021BBAC | Linked actor state check and scalar fading; exact C. |
| `fn_80089E98` | `0x8008A2D0` | 1080 | 6E | action[1] @ 0x8021BBB0 | Substage 0..8 motion and spawned actor/effect sequence. |
| `fn_8008A2D0` | `0x8008A56C` | 668 | 6E | action[2] @ 0x8021BBB4 | Interpolation/fade continuation. |
| `fn_8008A56C` | `0x8008A570` | 4 | 6E | major[2] @ 0x8021BB98 | Empty callback/state slot (blr only). |
| `fn_8008A570` | `0x8008A580` | 16 | 6E | major[3] @ 0x8021BB9C | State callback clears a flag bit; inspect retained instructions for exact field. |
| `fn_8008A580` | `0x8008A584` | 4 | 6E | major[4] @ 0x8021BBA0 | Empty callback/state slot (blr only). |
| `fn_8008A584` | `0x8008A588` | 4 | 6E | major[5] @ 0x8021BBA4 | Empty callback/state slot (blr only). |
| `fn_8008A588` | `0x8008A58C` | 4 | 6E | major[6] @ 0x8021BBA8 | Empty callback/state slot (blr only). |
| `fn_8008A58C` | `0x8008A650` | 196 | 74 | registry update selector 0x74 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_8008A650` | `0x8008A654` | 4 | 74 | registry secondary/response selector 0x74 | Empty callback/state slot (blr only). |
| `fn_8008A654` | `0x8008A758` | 260 | 74 | major[0] @ 0x8021BC98 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_8008A758` | `0x8008AAA8` | 848 | 74 | action[0] @ 0x8021BCB4 | Spawned actor links, proximity checks and context bit-grid state. |
| `fn_8008AAA8` | `0x8008ABD0` | 296 | 74 | action[1] @ 0x8021BCB8 | Timed linked-model flags and map-bit updates. |
| `fn_8008ABD0` | `0x8008ACEC` | 284 | 74 | action[2] @ 0x8021BCBC | Timed linked-model flags and map-bit updates. |
| `fn_8008ACEC` | `0x8008AD74` | 136 | 74 | major[1] @ 0x8021BC9C | Action dispatch followed by vector delta to linked transform; exact C. |
| `fn_8008AD74` | `0x8008ADBC` | 72 | 74 | major[2] @ 0x8021BCA0 | Reset marker and major/action state after controller service call. |
| `fn_8008ADBC` | `0x8008ADC0` | 4 | 74 | major[3] @ 0x8021BCA4 | Empty callback/state slot (blr only). |
| `fn_8008ADC0` | `0x8008ADC4` | 4 | 74 | major[4] @ 0x8021BCA8; major[5] @ 0x8021BCAC; major[6] @ 0x8021BCB0 | Empty callback/state slot (blr only). |
| `fn_8008ADC4` | `0x8008AF00` | 316 | 75/90/9E | registry update selector 0x75; registry update selector 0x90; registry update selector 0x9e | 75/90/9E update: time gating, gravity clamp and major dispatch. |
| `fn_8008AF00` | `0x8008AF80` | 128 | 75/90/9E | major[0] @ 0x8021BD30 | Subtype-sensitive template/flags/health/float initialization; exact C. |
| `fn_8008AF80` | `0x8008B094` | 276 | 75/90/9E | major[1] @ 0x8021BD34 | Copy seven-entry static action array to stack and dispatch; kind-90 angle clamp. |
| `fn_8008B094` | `0x8008B368` | 724 | 75/90/9E | action[0] @ 0x801FDBE8 | Discover tracked actor; set links/flags and initial position. |
| `fn_8008B368` | `0x8008B444` | 220 | 75/90/9E | action[1] @ 0x801FDBEC | Follow tracked actor position; transform offset and test timer. |
| `fn_8008B444` | `0x8008B6A8` | 612 | 75/90/9E | action[2] @ 0x801FDBF0 | Coordinate linked-motion/contact helpers and action transitions. |
| `fn_8008B6A8` | `0x8008B7C8` | 288 | 75/90/9E | Direct-call helper/common action | Validate/reset tracked actor, pose and kind-dependent state. |
| `fn_8008B7C8` | `0x8008BAA4` | 732 | 75/90/9E | Direct-call helper/common action | Target-relative position/model transforms, angle clamp and terrain correction. |
| `fn_8008BAA4` | `0x8008BC4C` | 424 | 75/90/9E | action[3] @ 0x801FDBF4 | Follow prospective actor/model, interpolate scale and transition. |
| `fn_8008BC4C` | `0x8008BCF4` | 168 | 75/90/9E | action[4] @ 0x801FDBF8 | Ground/contact wait with vertical motion and substage change. |
| `fn_8008BCF4` | `0x8008BD1C` | 40 | 75/90/9E | major[2] @ 0x8021BD38 | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_8008BD1C` | `0x8008BDB8` | 156 | 75/90/9E | major[3] @ 0x8021BD3C | Procedural actor callback/state body; table membership above is observed, asset identity unresolved. |
| `fn_8008BDB8` | `0x8008BDBC` | 4 | 75/90/9E | major[4] @ 0x8021BD40; major[5] @ 0x8021BD44; major[6] @ 0x8021BD48 | Empty callback/state slot (blr only). |
| `fn_8008BDBC` | `0x8008BE04` | 72 | 75/90/9E | Direct-call helper/common action | Install linked actor, copied identifier and state. |
| `fn_8008BE04` | `0x8008BE94` | 144 | 75/90/9E | Direct-call helper/common action | Model matrix -> vector transform -> conditional effect 0x22C; exact C. |
| `fn_8008BE94` | `0x8008BF4C` | 184 | 75/90/9E | Direct-call helper/common action | Rotate vector offset and add to input position; also used outside region. |
| `fn_8008BF4C` | `0x8008C05C` | 272 | 75/90/9E | action[6] @ 0x801FDC00 | Matrix/length-based target-follow test and prospective link assignment. |
| `fn_8008C05C` | `0x8008C204` | 424 | 75/90/9E | action[5] @ 0x801FDBFC | Context-gated interpolation with substages. |
| `fn_8008C204` | `0x8008C3EC` | 488 | 75/90/9E | Direct-call helper/common action | Contact/proximity queries coordinate prospective and tracked actor links. |
| `fn_8008C3EC` | `0x8008C4E4` | 248 | 76 (front) | registry update selector 0x76 | 76 update: time/major dispatch and common template/physics service. |
| `fn_8008C4E4` | `0x8008C7F8` | 788 | 76 (front) | registry secondary/response selector 0x76 | 76 response: health/contact/recoil flags, scale/angle and state changes. |
| `fn_8008C7F8` | `0x8008C8BC` | 196 | 76 (front) | major[0] @ 0x8021BD4C | 76 initializer: template/model scalar/health/vector/scale/state; exact C. |
| `fn_8008C8BC` | `0x8008C908` | 76 | 76 (front) | major[1] @ 0x8021BD50 | Flag-gated action dispatch; exact C. |
| `fn_8008C908` | `0x8008CB18` | 528 | 76 (front) | action[0] @ 0x8021BD68 | Timed/trigonometric motion, gravity and terrain alignment; continues outside scope. |
