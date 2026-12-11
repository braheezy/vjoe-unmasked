# SDK jump-table recovery — 2026-11-16

The ordinary relocation checker rejected compiler-local `.data` tables even
when preserved diagnostic experiments reported exact instruction and table bytes.
`tools/relink.py` now maps a compiled table only to a uniquely addressed original
table referenced by the assigned original function. Every table slot must have
an ADDR32 relocation to an aligned address inside that function. The complete
ordered target sequence and table extent must agree; compiled function size must
also agree. Original table storage is retained. No instruction bytes are masked,
no target is inferred from expected instruction operands, and no new data is
installed.

The adapter currently handles tables owned by the same original split object.
External table ownership, static BSS, string pools and small-data literal pools
remain separate work. Different-size candidates remain rejected.

## Preserved candidate rechecks

No matching agents were used. Scratch/header candidates were restored only when
absent, from the canonical task checkpoint. Receipts remain in the scratch
experiment directories; scratch equality alone is not canonical integration.

| Unit | Function | Ordinary check |
|---|---|---|
| dolphin/vi_pad_ai_ar_ax_dsp_card | fn_801CF0C4 | MATCH |
| dolphin/vi_pad_ai_ar_ax_dsp_card | fn_801CD8BC | MATCH |
| dolphin/gx | fn_801EBB40 | MATCH |
| dolphin/si_dvd | fn_801CBF40 | MATCH |
| dolphin/gx | fn_801EB9E4 | MATCH |
| dolphin/vi_pad_ai_ar_ax_dsp_card | fn_801DDC70 | error: Local jump tables require matching function extent |
| dolphin/gx | fn_801EB444 | error: Local jump tables require matching function extent |
| dolphin/gx | fn_801EECF4 | error: Local jump tables require matching function extent |
| dolphin/gx | fn_801E8F6C | MATCH |
| dolphin/vi_pad_ai_ar_ax_dsp_card | fn_801DC1C4 | error: Unknown SDA21 symbol @29 |
| dolphin/vi_pad_ai_ar_ax_dsp_card | fn_801DC484 | error: Unknown SDA21 symbol @49 |
| dolphin/si_dvd | fn_801CAC00 | MATCH |
| dolphin/gx | fn_801E8730 | MATCH |
| dolphin/gx | fn_801E9158 | error: Local jump tables require matching function extent |
| dolphin/gx | fn_801E8A80 | error: Local jump tables require matching function extent |
| dolphin/gx | fn_801E94B0 | error: Local jump tables require matching function extent |
| dolphin/gx | fn_801EE4AC | MATCH |

Nine exact candidates are being processed through the existing submission path: fresh scratch check, promoted-source check, independent review, serialized integration and full-DOL verification. Final integration outcomes are recorded below.

## Other triage findings

Seven open compiler configuration/path blockers linked only to already integrated
functions were resolved in the ledger. The remaining ProDG output-path blocker
for `game/screen_effects_tail/fn_801AE72C` no longer reproduces: a fresh ordinary
check compiles and relocates successfully, but still differs in 173 bytes.
Its obsolete setup blocker was resolved while its task remains blocked on code generation; no matching attempt was launched. It must not be represented as an exact match.

Of 60 blocked `runtime/debug_monitor_support` entries, 24 are deliberately
preserved runtime-patched trap/return slots and 10 are compiler ABI-support
assembly entries. These 34 need an explicit assembly/runtime completion path,
not another C matching batch. Other runtime/compiler hypotheses remain unproved;
no compiler profile or unit boundary was changed in this pass.

## Promotion repairs

`fn_801E8F6C` passed scratch matching but failed promotion because preprocessing
removed comments from otherwise identical `_GXColor` definitions. Promotion now
compares declaration token sequences rather than whitespace-normalized source
strings. Comments and formatting do not create duplicate declarations; literal
contents, operators, member order and type tokens remain significant. The
repaired promoted source matches all 436 bytes. Tests cover both the duplicate
case and semantic distinctions that must never be merged.

`fn_801CAC00` introduced a `volatile int` declaration conflicting with the
existing canonical `int lbl_8033838C` declaration in another DVD function. The
private candidate now uses the canonical declaration and still matches all 800
bytes in both scratch and promoted checks. This is a specific reconciliation,
not a general rule to remove volatile qualifiers.

Detached dashboard runners now establish the guest `.local/bin` tool path, just
as VM RPC already did. Direct SSH recovery launches previously failed to locate
Codex at review time. Existing matched patches are reused for these reviews.

## Verified outcome

9 recovered functions integrated after independent reviews, canonical byte checks, and a passing combined full DOL build/diff. SHA1: `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. Sixteen targeted regression tests passed.

- `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801CF0C4`
- `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801CD8BC`
- `dolphin/gx/fn_801EBB40`
- `dolphin/si_dvd/fn_801CBF40`
- `dolphin/gx/fn_801EB9E4`
- `dolphin/gx/fn_801E8F6C`
- `dolphin/si_dvd/fn_801CAC00`
- `dolphin/gx/fn_801E8730`
- `dolphin/gx/fn_801EE4AC`

Additional resolved blocker keys after integration: `tooling/mwcc-local-jump-tables`, `tooling/relocations/mwcc-local-data-jump-tables`.
