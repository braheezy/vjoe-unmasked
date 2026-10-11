# First Dolphin SDK C imports

Five functions (1,212 instruction bytes) are now registered C replacements.

| Previous symbol | Current SDK symbol | Size | Upstream file |
| --- | --- | ---: | --- |
| `fn_801C15C0` | `OSInitMessageQueue` | 96 | `libs/dolphin/os/OSMessage.c` |
| `fn_801C2F4C` | `OSInitThreadQueue` | 16 | `libs/dolphin/os/OSThread.c` |
| `fn_801CF168` | `ClampStick` | 304 | `libs/dolphin/pad/Padclamp.c` |
| `fn_801E1F28` | `__CARDCheckSum` | 432 | `libs/dolphin/card/CARDCheck.c` |
| `fn_801E55EC` | `bitrev` | 364 | `libs/dolphin/card/CARDUnlock.c` |

Source is in `src/dolphin/os_exi.c` and
`src/dolphin/vi_pad_ai_ar_ax_dsp_card.c`. The verified SDK names are now canonical
in `config/GVJE08/symbols.txt`; addresses and split ownership are preserved.
Only these five functions were scaffolded/imported;
the rest of each coarse SDK unit remains original assembly.

## Provenance and adaptations

Donor: [doldecomp/mkdd at 1d2918ca577817ba431baddb78dda24831e0e0bb](https://github.com/doldecomp/mkdd/tree/1d2918ca577817ba431baddb78dda24831e0e0bb),
whose repository license is CC0-1.0. Each source function records its upstream
file. Needed scalar and message/thread-queue types were retained locally.
Adaptations include removal of `static` from standalone replacements and spelling
`NULL` as `0`. Initial imports used address-based names; the subsequent rename
restores the upstream names, including the two originally static helpers.

`OSInitMessageQueue` calls the independently verified `OSInitThreadQueue`.
Normal relocation handling
resolves both calls through the checked-in symbol map. No address masking or
original instruction substitution is involved.

## Compiler routing

`config/GVJE08/compiler.json` retains the ProDG game C defaults and adds:

- A `dolphin-sdk` profile: CodeWarrior `GC/1.2.5n`, `-O4,p`, and the complete
  SDK options verified during the donor comparison.
- Explicit `units` assignments for these two SDK containers. Unassigned
  Dolphin/runtime units remain unclassified. The assigned profile is a starting
  configuration for further work, not proof about every function in a container.

The profile is used by scratch `try`, objdiff compilation, promotion,
replacement validation/byte checks, compiler cache keys, relinking, and permuter
setup. Compiler/version and flags are preserved in experiment receipts.
The permuter uses `mwcc` mutation weights for CodeWarrior sessions.

Factory dispatch defaults to supported compilers automatically. Task context
contains the selected profile and flags; dedicated runs, user submissions, and
shared blocker verification accept both families. Unsupported C++/library units
stay outside dispatch. The dashboard displays both configurations.

Example inside the VM (no compiler override needed):

```sh
python3 tools/check_replacement_bytes.py --unit dolphin/os_exi
python3 tools/build.py build
```

## Verification

- All five functions passed fresh scratch and promoted-source exact comparisons.
- The complete build validated 441 replacements: 436 ProDG plus five CodeWarrior.
- The mixed-compiler relink reused 436 cached ProDG objects and compiled five
  SDK objects. The native DOL diff passed.
- Linked and original DOL SHA-1:
  `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.
- A new CodeWarrior permuter setup compiled the canonical `OSInitMessageQueue`
  source, resolved both calls, and returned `MATCH` for all 96 bytes. No random
  search was needed.
- A fresh dashboard snapshot reported all five SDK functions as integrated with
  compiler `mwcc`, alongside the existing ProDG configuration.

`import-receipt.json` records source hashes, compiler settings, exact function
hashes, and the full-DOL hashes at import time, before the symbol rename.
`symbol-renames.json` records the later rename and its fresh verification.
Source declarations/callers, manifest keys, snippets, and integrated queue entries
use the canonical names. Historical candidate references resolve through
`config/GVJE08/symbol_aliases.json`, without duplicate dtk symbols.
No automated agent batch was launched for this
import. Existing dashboard server processes need a restart to load backend changes.

The adapter still rejects unresolved data ownership and unsupported relocation
forms; further SDK imports must satisfy the same exact/full-DOL checks.
