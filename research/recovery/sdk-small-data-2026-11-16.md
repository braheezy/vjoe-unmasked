# SDK small-data candidate recovery — 2026-11-16

## Repair

`tools/relink.py` now resolves compiler-local constants in `.sdata` and `.sdata2` through the same strict content/ownership checks as `.rodata`. Original constant owners may be in any of these three sections, including another split object. Mapping keys include section and offset. SDAREL16 and SDA21 direct floating-point loads provide width evidence, just as ADDR16_LO loads already did.

This does not ignore relocation bytes or copy original instruction operands. Each relocation-free 4/8-byte compiled literal must identify exactly one address among constants referenced by the original function; checked zero alignment padding and direct-load grouped-symbol bounds still apply. Mutable local state and strings are not admitted by this repair.

For `dolphin/gx/fn_801EDFE4`, compiled symbol `@4` is an eight-byte `.sdata2` literal. The original references `lbl_80339BD8`, and its linked load is `c82da578`: r13 plus displacement -0x5A88 from the existing SDA base 0x8033F660. Therefore this change retains this executable's established r13 relocation behavior; it does not assume `.sdata2` must use r2.

Compiler profiles and original data are unchanged. Candidates were restored only where scratch source/header was absent, then checked using the ordinary `try` command. No matching agent was launched.

## Fresh scratch results

| Function | Outcome |
| --- | --- |
| `dolphin/gx/fn_801EDFE4` | MATCH |
| `dolphin/gx/fn_801EE1D0` | DIFF — remains unpromoted |
| `dolphin/gx/fn_801EBEC4` | MATCH |
| `dolphin/gx/fn_801ED654` | DIFF — remains unpromoted |
| `dolphin/gx/__GXInitGX` | MATCH |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DEB00` | MATCH |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DE724` | DIFF — remains unpromoted |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D7908` | MATCH |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D94BC` | MATCH |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D6924` | MATCH |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DF54C` | DIFF — remains unpromoted |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DC1C4` | DIFF — remains unpromoted |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D74FC` | DIFF — remains unpromoted |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D8FE8` | DIFF — remains unpromoted |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D6438` | DIFF — remains unpromoted |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DC484` | DIFF — remains unpromoted |

Seven of sixteen saved candidates match. Twenty targeted tests pass, including cross-section literal ownership, both SDA21 offset conventions, ambiguity, relocated original data, grouped-width checks, and section-scoped mapping keys.

## Integration

Independent review and full-DOL verification completed. Scratch receipts: `scratch/small-data-recovery.json`; submission records: `scratch/small-data-submissions.json`.

## Full-build regression caught and corrected

The first combined build found an ambiguity in existing `game/player_actions_tail/fn_8010BAB4`: widening the original literal search included identical zero constants reached through different addressing modes. All seven integrations were rolled back automatically; approved patches were preserved.

Mapping now additionally requires original relocation evidence for every compiled addressing mode (absolute ADDR16 versus SDAREL16/SDA21). It does not select addresses from expected instruction operands. Same-mode ambiguities still fail. A regression test covers equal constants in different modes; the affected canonical function freshly matches all 604 bytes, and all seven recovered SDK candidates still match. Final full-build outcome is recorded below when verified.

## Verified outcome

7 functions integrated after independent review, canonical byte checks, and combined full DOL build/diff. SHA1: `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.

- `dolphin/gx/fn_801EDFE4`
- `dolphin/gx/fn_801EBEC4`
- `dolphin/gx/__GXInitGX`
- `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DEB00`
- `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D7908`
- `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D94BC`
- `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D6924`

Resolved tooling blockers: `tooling/relocations/local-sdata2`, `tooling/relocations/mwcc-sdata2-literals`, `tooling/relocations/mwcc-local-sdata2-literals`. Remaining codegen mismatches were not requeued. The broader mwcc-local-sdata2 blocker retains untested linked candidates and is not cleared.

Canonical task counts: {"blocked": 258, "integrated": 4965, "ready": 155, "submitted": 145}.
