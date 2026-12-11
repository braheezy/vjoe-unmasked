# November 19 submission closeout

24 integrated after canonical module checks and original DOL SHA-1 verification. 12 remain blocked. Saved patches and review history remain in the queue artifacts.

## Integrated

- dolphin/gx/fn_801EA360
- dolphin/gx/fn_801EA4E4
- dolphin/gx/fn_801EA5B0
- dolphin/gx/fn_801EC4F4
- dolphin/gx/fn_801ED9C4
- dolphin/gx/fn_801ED9F0
- dolphin/os_exi/fn_801C2DF4
- dolphin/os_exi/fn_801C3474
- dolphin/os_exi/fn_801C4FE0
- dolphin/os_exi/fn_801C52F0
- dolphin/os_exi/fn_801C5464
- dolphin/si_dvd/fn_801C7708
- dolphin/si_dvd/fn_801C7810
- dolphin/si_dvd/fn_801C996C
- dolphin/si_dvd/fn_801CA340
- dolphin/si_dvd/fn_801CC154
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D03F4
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DAFA0
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DCB58
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DE878
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DF808
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801E05E0
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801E08AC
- game/actor_controllers_ad_be/fn_800B6460

The DVD defaultOptionalCommandChecker at 0x801C996C uses the one-argument low-level callback type in both MKDD and TWW. The local dolphin_si_dvd region map identifies it by pointer use, immediately before DVDInit.

## Blocked

- dolphin/gx/fn_801EA374 — DIFF  dolphin/gx.fn_801EA374 expected=0x14 compiled=0x18
- dolphin/gx/fn_801EA448 — DIFF  dolphin/gx.fn_801EA448 expected=0x14 compiled=0x1C
- dolphin/gx/fn_801EC4E0 — identifier 'gx' redeclared
- dolphin/gx/fn_801EDA1C — DIFF  dolphin/gx.fn_801EDA1C expected=0x34 compiled=0x40
- dolphin/os_exi/OSRegisterResetFunction — identifier 'ResetFunctionQueue' redeclared
- dolphin/os_exi/fn_801C1800 — identifier 'lbl_80316D90' redeclared
- dolphin/si_dvd/fn_801C7A14 — identifier 'lbl_80317920' redeclared
- dolphin/si_dvd/fn_801C91C0 — identifier 'lbl_8033835C' redeclared
- dolphin/si_dvd/fn_801C9970 — identifier 'lbl_80338380' redeclared
- dolphin/si_dvd/fn_801CA3E8 — redeclared
- dolphin/si_dvd/fn_801CA824 — identifier 'lbl_80318B40' redeclared
- dolphin/si_dvd/fn_801CD148 — (*)(unsigned long))' redeclared
