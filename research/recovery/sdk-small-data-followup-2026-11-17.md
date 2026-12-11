# Remaining small-data blocker audit

Closed `tooling/relocations/mwcc-local-sdata2` after verifying every affected candidate reaches ordinary exact comparison. No new functions integrated and no compiler/tooling/source changes made. The previous repair passed full original-DOL verification.

## dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D73F8

```
experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D73F8/experiments/e56f62fb66c64526a1f4c845d3c93d7b/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D73F8
expected size: 0x104
compiled size: 0xFC
DIFF
```

## dolphin/gx/fn_801EBC08

```
experiment: scratch/dolphin/gx/fn_801EBC08/experiments/ede761b085f34624b6e2499399997006/result.json
dolphin/gx.fn_801EBC08
expected size: 0x274
compiled size: 0x274
DIFF
mismatched bytes: 11
  +0x000B: expected A0, got 98
  +0x000F: expected 40, got 48
  +0x00DB: expected 3C, got 44
  +0x00E7: expected 38, got 40
  +0x00F3: expected 38, got 40
  +0x0107: expected 30, got 38
  +0x010B: expected 34, got 3C
  +0x0157: expected FE, got 7E
  +0x0263: expected 64, got 6C
  +0x0267: expected 40, got 48
  +0x026B: expected 60, got 68
```

## dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D6CC0

```
experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D6CC0/experiments/ac3a075aaabe4c8eb7eac13a9255cce4/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D6CC0
expected size: 0x50C
compiled size: 0x4D4
DIFF
```

All three remain blocked on code generation. Existing candidate history is preserved; no automatic retry was queued.
