#include "include_asm.h"

typedef struct SoundDebugNumericField {
    void *target;
    signed char type;
    unsigned char pad05;
    short minimum;
    short maximum;
    short step;
    short fast_step;
} SoundDebugNumericField;

extern short fn_80126DEC(void *state, SoundDebugNumericField *field, short value);

void fn_80126BCC(void *state, SoundDebugNumericField *field)
{
    if (field->type == 0) {
        *(signed char *)field->target = fn_80126DEC(state, field, *(signed char *)field->target);
    } else if (field->type == 1) {
        *(short *)field->target = fn_80126DEC(state, field, *(short *)field->target);
    } else if (field->type == 8) {
        field->maximum = 3;
        *(signed char *)field->target = fn_80126DEC(state, field, *(signed char *)field->target);
    }
}

void fn_80126C5C(void *context, void *entry)
{
    short value = **(short **)entry;
    short selected;
    if (((unsigned char *)context)[0x28] != 1) {
        selected = value >> 8;
        value &= 0xff;
    } else {
        selected = value & 0xff;
        value &= ~0xff;
    }
    selected = fn_80126DEC(context, entry, selected);
    if (((unsigned char *)context)[0x28] != 1) {
        value |= selected << 8;
    } else {
        value |= selected & 0xff;
    }
    **(short **)entry = value;
}

void fn_80126CEC(void *state, SoundDebugNumericField *field)
{
    unsigned int packed = *(unsigned short *)field->target;
    unsigned short value;
    if (*(unsigned char *)((char *)state + 0x28) == 14) {
        value = packed >> 12;
        packed &= 0xFFF;
    } else {
        value = packed & 0xFFF;
        packed &= 0xF000;
    }
    value = fn_80126DEC(state, field, value);
    if (*(unsigned char *)((char *)state + 0x28) == 14) {
        packed = (unsigned short)((value << 12) | packed);
    } else {
        packed = (unsigned short)(packed | (value & 0xFFF));
    }
    *(unsigned short *)field->target = packed;
}

typedef struct SoundDebugState { unsigned char pad00[0x44]; unsigned int changed_keys; } SoundDebugState;

typedef struct DebugField { unsigned short *target; signed char type; } DebugField;

void fn_80126D80(SoundDebugState *state, DebugField *field) {
    unsigned int mask = field->type == 3 ? 0x2000 : 0;
    unsigned short value = *field->target;
    if (field->type == 4) mask = 0x4000;
    if (field->type == 5) mask = 0x4000;
    if (field->type == 6) mask = 0x100;
    if (field->type == 7) mask = 1;
    if (state->changed_keys & 3) value ^= mask;
    *field->target = value;
}

void fn_80126DE8(void *context, void *entry) {
}

short fn_80126DEC(void *state, SoundDebugNumericField *field, short value)
{
    short step;
    if (*(unsigned int *)((char *)state + 0x38) & 0x20)
        step = field->fast_step;
    else
        step = field->step;
    if (*(unsigned int *)((char *)state + 0x38) & 0x400) {
        if (*(unsigned int *)((char *)state + 0x38) & 1)
            value = field->minimum;
        if (*(unsigned int *)((char *)state + 0x38) & 2)
            value = field->maximum;
        if (*(unsigned int *)((char *)state + 0x38) & 8)
            value = 0;
        if (*(unsigned int *)((char *)state + 0x38) & 4)
            value = 0;
    } else {
        if (*(unsigned int *)((char *)state + 0x44) & 1)
            value -= step;
        if (*(unsigned int *)((char *)state + 0x44) & 2)
            value += step;
    }
    if (value < field->minimum)
        value = field->maximum;
    if (value > field->maximum)
        value = field->minimum;
    return value;
}

typedef struct SoundDebugFloatField {
    float minimum;
    float maximum;
    float step;
    float fast_step;
    float *target[2];
} SoundDebugFloatField;

extern SoundDebugFloatField lbl_8023BCF4[];

extern SoundDebugFloatField lbl_8023BD84[];

extern SoundDebugFloatField lbl_8023BF1C[];

typedef struct SoundDebugFloatState {
    unsigned char pad00[0x30];
    unsigned char dirty[4];
    signed char selection;
} SoundDebugFloatState;

int fn_80126EA4(void *state)
{
    SoundDebugFloatField *field = 0;
    float *target;
    float step;
    float value;
    float original;
    register int selection asm("r11");
    switch (*(short *)((char *)state + 0x2E)) {
    case 1:
        field = &lbl_8023BCF4[((SoundDebugFloatState *)state)->selection];
        break;
    case 2:
        field = &lbl_8023BD84[((SoundDebugFloatState *)state)->selection];
        break;
    case 5:
        field = &lbl_8023BF1C[((SoundDebugFloatState *)state)->selection];
        break;
    }
    if (*(unsigned char *)((char *)state + 3) == 0)
        target = field->target[0];
    else
        target = field->target[1];
    if (*(unsigned int *)((char *)state + 0x38) & 0x20)
        step = field->fast_step;
    else
        step = field->step;
    value = *target;
    original = value;
    if (*(unsigned int *)((char *)state + 0x38) & 0x400) {
        if (*(unsigned int *)((char *)state + 0x38) & 1)
            value = field->minimum;
        if (*(unsigned int *)((char *)state + 0x38) & 2)
            value = field->maximum;
        if (*(unsigned int *)((char *)state + 0x38) & 8)
            value = 0.0f;
        if (*(unsigned int *)((char *)state + 0x38) & 4)
            value = 0.0f;
    } else {
        if (*(unsigned int *)((char *)state + 0x44) & 1)
            value -= step;
        if (*(unsigned int *)((char *)state + 0x44) & 2)
            value += step;
    }
    if (value < field->minimum)
        value = field->maximum;
    if (value > field->maximum)
        value = field->minimum;
    /* Preserve the raw byte until the final signed comparison. */
    selection = (unsigned char)((SoundDebugFloatState *)state)->selection;
    asm("" : "+r"(selection));
    {
        register int selection_copy asm("r0") = (signed char)selection;
        if (selection_copy == 1 && value == 0.0f)
            value = 0.01f;
    }
    if (value == original)
        return 0;
    ((SoundDebugFloatState *)state)->dirty[*(signed char *)((char *)state + 3)] = 0;
    *target = value;
    return 1;
}

typedef struct SoundDebugIntField {
    int minimum;
    int maximum;
    int step;
    int fast_step;
    int *target[2];
} SoundDebugIntField;

extern SoundDebugIntField lbl_8023BDFC[];

extern SoundDebugIntField lbl_8023BE44[];

typedef struct SoundDebugIntState {
    unsigned char pad00[0x30];
    unsigned char dirty[4];
} SoundDebugIntState;

int fn_8012702C(void *state)
{
    SoundDebugIntField *field;
    int *target;
    int step;
    int value;
    int original;
    if (*(short *)((char *)state + 0x2E) == 3)
        field = &lbl_8023BDFC[*(signed char *)((char *)state + 0x34)];
    else
        field = &lbl_8023BE44[*(signed char *)((char *)state + 0x34)];
    if (*(unsigned char *)((char *)state + 3) == 0)
        target = field->target[0];
    else
        target = field->target[1];
    if (*(unsigned int *)((char *)state + 0x38) & 0x20)
        step = field->fast_step;
    else
        step = field->step;
    value = *target;
    original = value;
    if (*(unsigned int *)((char *)state + 0x38) & 0x400) {
        if (*(unsigned int *)((char *)state + 0x38) & 1)
            value = field->minimum;
        if (*(unsigned int *)((char *)state + 0x38) & 2)
            value = field->maximum;
        if (*(unsigned int *)((char *)state + 0x38) & 8)
            value = 0;
        if (*(unsigned int *)((char *)state + 0x38) & 4)
            value = 0;
    } else {
        if (*(unsigned int *)((char *)state + 0x44) & 1)
            value -= step;
        if (*(unsigned int *)((char *)state + 0x44) & 2)
            value += step;
    }
    if (value < field->minimum)
        value = field->maximum;
    if (value > field->maximum)
        value = field->minimum;
    if (value == original)
        return 0;
    ((SoundDebugIntState *)state)->dirty[*(signed char *)((char *)state + 3)] = 0;
    *target = value;
    return 1;
}

typedef struct SoundLinkBank {
    unsigned int word0;
    unsigned char *entries;
    void *data;
    unsigned char unknown[0x14];
} SoundLinkBank;

extern SoundLinkBank lbl_802DDEB4[];

extern unsigned char lbl_8030B220[];

extern void fn_80127278(void *state, void *entry);

extern void fn_8012733C(void *bank, void *entry, int x, int y);

extern void fn_80127874(void *bank, void *entry, int x, int y);

extern void fn_80128944(void *state, void *bank, void *entry);

extern void fn_80128218(void *state, int x, int y);

extern void fn_801283A4(void);

typedef struct SoundDebugDispatchState {
    unsigned char pad00;
    signed char bank_selection;
    signed char mode;
    unsigned char pad03[2];
    unsigned char page;
    unsigned char voice_page;
    unsigned char pad07[0xD];
    short banks[6];
    short entry_selection;
} SoundDebugDispatchState;

void fn_80127150(void)
{
    SoundDebugDispatchState *state = (SoundDebugDispatchState *)lbl_8030B220;
    SoundLinkBank *bank = &lbl_802DDEB4[state->banks[state->bank_selection]];
    unsigned char *entry = bank->entries;
    entry += state->entry_selection * 24;
    switch (state->mode) {
    case 0:
        fn_80127278(state, entry);
        break;
    case 1:
    case 2:
        fn_80127278(state, entry);
        if (state->page == 0) {
            fn_8012733C(bank, entry, 184, 84);
            fn_80128218(state, 24, 84);
        } else {
            fn_80128944(state, bank, entry);
        }
        break;
    case 3:
        if (state->voice_page == 0) {
            fn_80127278(state, entry);
            fn_80127874(bank, entry, 184, 84);
            fn_80128218(state, 24, 84);
        } else {
            fn_801283A4();
        }
        break;
    }
}

extern void fn_800C2610(int x, int y, unsigned int style, unsigned char bank, const char *format, ...);
extern const char *lbl_8023BFD8[];
extern const char lbl_802055D4[];
extern const char lbl_802055E8[];
extern const char lbl_802055FC[];

void fn_80127278(void *state, void *entry)
{
    fn_800C2610(24, 84, 0, 1, lbl_8023BFD8[*(signed char *)((char *)state + 2)]);
    fn_800C2610(24, 112, 0, 1, lbl_802055D4, *(unsigned short *)entry);
    fn_800C2610(24, 126, 0, 1, lbl_802055E8, *(unsigned short *)((char *)entry + 0x16));
    fn_800C2610(24, 140, 0, 1, lbl_802055FC, *(unsigned short *)((char *)entry + 0xE));
}

extern int fn_80125FB0(int value);

extern int fn_80125F9C(int index);

extern const char lbl_80205610[];

extern const char lbl_80205620[];

extern const char lbl_80205630[];

extern const char lbl_80205640[];

extern const char lbl_80205650[];

extern const char lbl_80205664[];

extern const char lbl_80205678[];

extern const char lbl_80205688[];

extern const char lbl_8020569C[];

extern const char lbl_802056B0[];

extern const char lbl_802056C0[];

extern const char lbl_802056D0[];

extern const char lbl_802056E0[];

extern const char lbl_802056F0[];

extern const char lbl_80205700[];

extern const char lbl_80205710[];

extern const char lbl_80205720[];

extern const char lbl_80205730[];

extern const char lbl_80205740[];

extern const char lbl_80205754[];

extern const char lbl_80205768[];

extern const char lbl_8020577C[];

extern const char lbl_80205790[];

extern const char lbl_802057A0[];

extern const char lbl_802057B0[];

extern const char lbl_802057C0[];

extern const char lbl_802057D0[];

extern const char lbl_802057E0[];

void fn_8012733C(void *bank, void *entry, int x, int y)
{
    unsigned char *data = *(unsigned char **)((char *)bank + 8);
    unsigned int id = *(unsigned short *)entry;
    unsigned char *table = data + *(unsigned int *)(data + 4);
    unsigned char *record = data + *(unsigned int *)(data + 8);
    unsigned char *sample = data + *(unsigned int *)(data + 12);
    int value, index, level;

    record += *(unsigned short *)(table + ((id >> 8) << 8) + ((id & 255) << 1)) * 24;
    sample += *(int *)(record + 16) * 80;
    fn_800C2610(x, y, 0, 1, lbl_80205610, id >> 8);
    fn_800C2610(x, y + 14, 0, 1, lbl_80205620, *(unsigned char *)((char *)entry + 1));
    fn_800C2610(x, y + 28, 0, 1, lbl_80205630, *(signed char *)((char *)entry + 2));
    fn_800C2610(x, y + 42, 0, 1, lbl_80205640, *(signed char *)((char *)entry + 3));
    if (*(unsigned short *)((char *)entry + 22) & 0x2000)
        fn_800C2610(x, y + 56, 0, 1, lbl_80205650);
    else
        fn_800C2610(x, y + 56, 0, 1, lbl_80205664);
    fn_800C2610(x, y + 70, 0, 1, lbl_80205678, *(signed char *)((char *)entry + 4));
    if (*(unsigned short *)((char *)entry + 22) & 0x4000)
        fn_800C2610(x, y + 84, 0, 1, lbl_80205688);
    else
        fn_800C2610(x, y + 84, 0, 1, lbl_8020569C);
    fn_800C2610(x, y + 98, 0, 1, lbl_802056B0, *(signed char *)((char *)entry + 7));
    fn_800C2610(x, y + 112, 0, 1, lbl_802056C0, *(signed char *)((char *)entry + 8));
    fn_800C2610(x, y + 126, 0, 1, lbl_802056D0, *(signed char *)((char *)entry + 5));
    fn_800C2610(x, y + 140, 0, 1, lbl_802056E0, *(signed char *)((char *)entry + 9));
    fn_800C2610(x, y + 154, 0, 1, lbl_802056F0, *(signed char *)((char *)entry + 6));
    fn_800C2610(x, y + 168, 0, 1, lbl_80205700, *(short *)((char *)entry + 10));
    fn_800C2610(x, y + 182, 0, 1, lbl_80205710, *(short *)((char *)entry + 12));
    x += 168;
    fn_800C2610(x, y, 0, 1, lbl_80205720, *(unsigned short *)((char *)entry + 14) >> 12);
    fn_800C2610(x, y + 14, 0, 1, lbl_80205730, *(unsigned short *)((char *)entry + 14) & 0xFFF);
    if (*(unsigned char *)((char *)entry + 16) == 0)
        fn_800C2610(x, y + 28, 0, 1, lbl_80205740);
    if (*(unsigned char *)((char *)entry + 16) == 1)
        fn_800C2610(x, y + 28, 0, 1, lbl_80205754);
    if (*(unsigned char *)((char *)entry + 16) == 2)
        fn_800C2610(x, y + 28, 0, 1, lbl_80205768);
    if (*(unsigned char *)((char *)entry + 16) == 3)
        fn_800C2610(x, y + 28, 0, 1, lbl_8020577C);
    fn_800C2610(x, y + 42, 0, 1, lbl_80205790, *(signed char *)((char *)entry + 17));
    fn_800C2610(x, y + 56, 0, 1, lbl_802057A0, *(signed char *)((char *)entry + 18));
    value = *(int *)(record + 4) / 65536;
    index = *(signed char *)((char *)entry + 6) < 0
        ? fn_80125FB0(value) : *(signed char *)((char *)entry + 6);
    level = fn_80125F9C(index);
    fn_800C2610(24, y + 84, 0, 1, lbl_802057B0, value);
    fn_800C2610(24, y + 98, 0, 1, lbl_802057C0, index);
    fn_800C2610(24, y + 112, 0, 1, lbl_802057D0, level);
    fn_800C2610(24, y + 140, 0, 1, lbl_802057E0, *(int *)(sample + 76));
}

extern void *fn_80123764(unsigned int handle);

extern void fn_80127B5C(void *state);

extern unsigned int lbl_8030B230 __attribute__((section(".bss")));

extern unsigned char lbl_802DE2F4[];

extern const char lbl_802057F0[];

extern const char lbl_802056E0[];

extern const char lbl_802056F0[];

extern const char lbl_80205630[];

extern const char lbl_80205640[];

extern const char lbl_80205688[];

extern const char lbl_8020569C[];

extern const char lbl_80205800[];

extern const char lbl_80205814[];

extern const char lbl_80205828[];

extern const char lbl_80205838[];

extern const char lbl_80205848[];

extern const char lbl_80205858[];

extern const char lbl_80205868[];

extern const char lbl_80205878[];

extern const char lbl_80205888[];

extern const char lbl_80205898[];

void fn_80127874(void *context, void *entry, int x, int y)
{
    void *player;

    fn_800C2610(x, y, 0, 1, lbl_802057F0, *(unsigned short *)entry >> 8);
    fn_800C2610(x, y + 14, 0, 1, lbl_802056E0, *(signed char *)((char *)entry + 9));
    fn_800C2610(x, y + 28, 0, 1, lbl_802056F0, *(signed char *)((char *)entry + 6));
    fn_800C2610(x, y + 42, 0, 1, lbl_80205630, *(signed char *)((char *)entry + 2));
    fn_800C2610(x, y + 56, 0, 1, lbl_80205640, *(signed char *)((char *)entry + 3));
    if (*(unsigned short *)((char *)entry + 0x16) & 0x4000)
        fn_800C2610(x, y + 70, 0, 1, lbl_80205688);
    else
        fn_800C2610(x, y + 70, 0, 1, lbl_8020569C);
    if (*(unsigned short *)((char *)entry + 0x16) & 0x100)
        fn_800C2610(x, y + 84, 0, 1, lbl_80205800);
    else
        fn_800C2610(x, y + 84, 0, 1, lbl_80205814);

    player = fn_80123764(lbl_8030B230);
    if (player == 0)
        player = lbl_802DE2F4;

    fn_800C2610(24, y + 84, 0, 1, lbl_80205828, *(unsigned short *)player);
    fn_800C2610(24, y + 98, 0, 1, lbl_80205838, *(short *)((char *)player + 0x2));
    fn_800C2610(24, y + 126, 0, 1, lbl_80205848, *(int *)((char *)player + 0x3170));
    fn_800C2610(24, y + 140, 0, 1, lbl_80205858, *(int *)((char *)player + 0x3174));
    fn_800C2610(24, y + 154, 0, 1, lbl_80205868, *(int *)((char *)player + 0x3178));
    fn_800C2610(24, y + 168, 0, 1, lbl_80205878, *(int *)((char *)player + 0x317c));
    fn_800C2610(24, y + 182, 0, 1, lbl_80205888, *(int *)((char *)player + 0x3180));
    fn_800C2610(24, y + 196, 0, 1, lbl_80205898, *(int *)((char *)player + 0x3184));
    fn_80127B5C(player);
}

extern void fn_800C2610(int x, int y, unsigned int style, unsigned char bank, const char *format, ...);
extern const char lbl_802058A8[];
extern const char lbl_802058B4[];
extern const char lbl_802058C0[];
extern const char lbl_802058CC[];

void fn_80127B5C(void *state)
{
    fn_800C2610(208, 364, 0, 1, lbl_802058A8, *(short *)((char *)state + 0x14));
    fn_800C2610(208, 378, 0, 1, lbl_802058B4, *(short *)((char *)state + 0x16));
    fn_800C2610(208, 406, 0, 1, lbl_802058C0, *(short *)((char *)state + 0x22));
    fn_800C2610(208, 420, 0, 1, lbl_802058CC, *(short *)((char *)state + 0x20));
}

typedef struct SoundDebugVoiceEntry {
    unsigned short active;
    unsigned char pad02[7];
    signed char type;
    unsigned char pad0A[0x142];
} SoundDebugVoiceEntry;

extern SoundDebugVoiceEntry lbl_802EACE4[];

extern void *fn_80125A48(unsigned int handle);

extern void fn_80128218(void *state, int x, int y);

extern void fn_801282E4(void *state, int x, int y);

extern unsigned char lbl_8030B220[];

extern unsigned int lbl_802D95D4[];

typedef struct SoundSupportBank {
    unsigned int word0;
    unsigned char *entries;
    void *data;
    unsigned int wordC;
} SoundSupportBank;

extern SoundSupportBank lbl_802DE2B4[4];

extern const char lbl_802058D8[];

extern const char lbl_802058F0[];

extern const char lbl_80205904[];

extern const char lbl_8020591C[];

extern const char lbl_80205934[];

extern const char lbl_8020594C[];

extern const char lbl_80205964[];

extern const char lbl_80205974[];

extern const char lbl_80205984[];

extern const char lbl_80205994[];

extern const char lbl_802059A4[];

extern const char lbl_802059B4[];

extern const char lbl_802059C4[];

extern const char lbl_802059D4[];

extern const char lbl_802059E4[];

extern const char lbl_802059F4[];

extern const char lbl_80205A08[];

extern const char lbl_80205A1C[];

extern const char lbl_80205A2C[];

extern const char lbl_80205A3C[];

extern const char lbl_80205A4C[];

extern const char lbl_80205A60[];

typedef struct SoundDebugBankEntry {
    short id;
    unsigned char rest[14];
} SoundDebugBankEntry;

void fn_80127C14(void)
{
    unsigned char *state = lbl_8030B220;
    short *banks = (short *)(state + 0x14);
    SoundSupportBank *bank = &lbl_802DE2B4[banks[*(signed char *)(state + 1)]];
    SoundDebugBankEntry *entry = (SoundDebugBankEntry *)bank->entries;
    unsigned char *data = bank->data;
    unsigned char *record;
    void *voice;
    int x = 24;
    int y = 84;

    entry += *(short *)(state + 0x20);
    record = data + ((int *)data)[entry->id];

    fn_80128218(state, x, y);
    voice = fn_80125A48(*(unsigned int *)(state + 0x10));
    if (voice == 0)
        voice = lbl_802EACE4;

    fn_800C2610(x, y, 0, 1, lbl_802058D8, *(unsigned short *)((char *)voice + 0x0), lbl_802D95D4[0]);
    fn_800C2610(x, y + 14, 0, 1, lbl_802058F0,
                *(signed char *)((char *)voice + 0x9),
                *(signed char *)((char *)voice + 0xA));
    fn_800C2610(x, y + 28, 0, 1, lbl_80205904,
                *(unsigned char *)((char *)voice + 0x24),
                *(int *)((char *)voice + 0x18),
                *(signed char *)((char *)voice + 0x97));
    fn_800C2610(x, y + 42, 0, 1, lbl_8020591C,
                *(signed char *)((char *)voice + 0x98),
                *(signed char *)((char *)voice + 0x99),
                *(signed char *)((char *)voice + 0x9A));
    fn_800C2610(x, y + 56, 0, 1, lbl_80205934,
                *(signed char *)((char *)voice + 0x9D),
                *(signed char *)((char *)voice + 0x9E),
                *(signed char *)((char *)voice + 0x9F));
    fn_800C2610(x, y + 70, 0, 1, lbl_8020594C,
                *(short *)((char *)voice + 0x90),
                *(short *)((char *)voice + 0x92),
                *(short *)((char *)voice + 0x94));
    fn_800C2610(x, y + 98, 0, 1, lbl_80205964, *(int *)((char *)voice + 0x88));
    fn_800C2610(x, y + 112, 0, 1, lbl_80205974, *(int *)((char *)voice + 0x8C));
    fn_800C2610(x, y + 140, 0, 1, lbl_80205984, *(int *)((char *)voice + 0x7C));
    fn_800C2610(x, y + 154, 0, 1, lbl_80205994, *(int *)((char *)voice + 0x80));
    fn_800C2610(x, y + 168, 0, 1, lbl_802059A4, *(int *)((char *)voice + 0x84));
    fn_800C2610(x, y + 196, 0, 1, lbl_802059B4, *(int *)((char *)voice + 0x5C));
    fn_800C2610(x, y + 210, 0, 1, lbl_802059C4, *(int *)((char *)voice + 0x58));

    x += 184;

    fn_800C2610(x, y, 0, 1, lbl_802059D4, *(short *)((char *)entry + 0x0));
    fn_800C2610(x, y + 14, 0, 1, lbl_802056E0, *(signed char *)((char *)entry + 0x6));
    fn_800C2610(x, y + 28, 0, 1, lbl_802056F0, *(signed char *)((char *)entry + 0x4));
    fn_800C2610(x, y + 42, 0, 1, lbl_802059E4, *(signed char *)((char *)entry + 0x3));
    if (*(unsigned short *)((char *)entry + 0xC) & 1)
        fn_800C2610(x, y + 56, 0, 1, lbl_802059F4);
    else
        fn_800C2610(x, y + 56, 0, 1, lbl_80205A08);
    fn_800C2610(x, y + 70, 0, 1, lbl_80205630, *(signed char *)((char *)entry + 0x2));
    fn_800C2610(x, y + 84, 0, 1, lbl_80205A1C, *(signed char *)((char *)entry + 0xA));
    fn_800C2610(x, y + 98, 0, 1, lbl_802056B0, *(signed char *)((char *)entry + 0x8));
    fn_800C2610(x, y + 112, 0, 1, lbl_802056C0, *(signed char *)((char *)entry + 0x9));
    fn_800C2610(x, y + 126, 0, 1, lbl_80205A2C, *(signed char *)((char *)entry + 0x7));
    fn_800C2610(x, y + 140, 0, 1, lbl_802056D0, *(signed char *)((char *)entry + 0x5));
    fn_800C2610(x, y + 154, 0, 1, lbl_80205790, *(signed char *)((char *)entry + 0xE));
    fn_800C2610(x, y + 168, 0, 1, lbl_802057A0, *(signed char *)((char *)entry + 0xF));
    fn_800C2610(x, y + 196, 0, 1, lbl_80205A3C, *(int *)((char *)record + 0xC));
    if (*(unsigned int *)record & 4)
        fn_800C2610(x, y + 210, 0, 1, lbl_80205A4C);
    else
        fn_800C2610(x, y + 210, 0, 1, lbl_80205A60);

    fn_801282E4(state, x, y);
    fn_800C2610(x, y + 280, 0, 1, lbl_802058A8, *(short *)((char *)voice + 0x44));
    fn_800C2610(x, y + 294, 0, 1, lbl_802058B4, *(short *)((char *)voice + 0x46));
    fn_800C2610(x, y + 322, 0, 1, lbl_802058C0, *(short *)((char *)voice + 0x4E));
    fn_800C2610(x, y + 336, 0, 1, lbl_802058CC, *(short *)((char *)voice + 0x4C));
}

extern const char lbl_80205A74[];
extern const char lbl_80205A78[];

void fn_80128218(void *state, int x, int y)
{
    unsigned int flags;
    int row;
    int column;
    if (*(unsigned char *)((char *)state + 1) == 1)
        flags = *(unsigned short *)((char *)state + 0x5E);
    else
        flags = *(unsigned short *)((char *)state + 0x6C);
    if (flags & 0x8000)
        return;
    row = *(signed char *)((char *)state + 0x28);
    if (row > 13) {
        row -= 14;
        column = 39;
    } else {
        column = 18;
    }
    if (*(unsigned char *)((char *)state + 1) == 1)
        column += 3;
    x += column * 8;
    y += row * 14;
    fn_800C2610(x, y, 4, 1, lbl_80205A74);
    fn_800C2610(x + 160, y, 4, 1, lbl_80205A78);
}

extern SoundDebugVoiceEntry lbl_802EACE4[];

extern const char *lbl_8023BFE8[];

extern unsigned char lbl_80337848[24] __attribute__((section(".sdata")));

extern const char lbl_80205AB4[];

extern const char lbl_80205AC4[];

void fn_801282E4(void *state, int x, int y)
{
    int i;
    x += 0xA8;
    for (i = 0; i < 4; y += 14, i++) {
        if (lbl_802EACE4[i].active == 0) {
            fn_800C2610(x, y, 7, 1, lbl_80205AB4, i);
        } else {
            fn_800C2610(x, y, lbl_80337848[lbl_802EACE4[i].type], 1,
                       lbl_80205AC4, i, lbl_8023BFE8[lbl_802EACE4[i].type]);
        }
    }
}

extern void fn_800C26B8(int width, int height, int x, int y, unsigned int style, unsigned char bank, const char *format, ...);

extern unsigned char * const lbl_80205B94[];

extern const char lbl_80205AD0[];

extern const char lbl_80205ADC[];

extern const char lbl_80205AE8[];

extern const char lbl_80205AF4[];

extern const char lbl_80205B00[];

extern const char lbl_80205B0C[];

extern const char lbl_80205B18[];

extern const char lbl_80205B24[];

extern const char lbl_80205B30[];

extern const char lbl_80205B3C[];

extern const char lbl_80205B48[];

extern const char lbl_80205B54[];

extern const char lbl_80205B60[];

extern const char lbl_80205B6C[];

extern const char lbl_80205B78[];

extern const char lbl_80205B84[];

extern const char lbl_80205B8C[];

extern const char lbl_80205B90[];

typedef struct SoundDebugChannelPlayer {
    unsigned char pad[0x319A];
    unsigned char field0[16];
    signed char field1[16];
    signed char field2[16];
    signed char field3[16];
    signed char field4[16];
    signed char field5[16];
    unsigned char field6[16];
    unsigned char field7[16];
    signed char field8[16];
    signed char field9[16];
    signed char field10[16];
    signed char field11[16];
    signed char field12[16];
    signed char field13[16];
} SoundDebugChannelPlayer;

void fn_801283A4(void)
{
    SoundDebugChannelPlayer *player = fn_80123764(lbl_8030B230);
    int i, j, x, y, count, row168;
    register unsigned char *voice asm("r9");
    unsigned char *volatile flags;
    signed char *volatile data1;
    if (player == 0)
        player = (SoundDebugChannelPlayer *)lbl_802DE2F4;
    fn_800C2610(24, 84, 0, 1, lbl_80205AD0);
    fn_800C2610(24, 98, 0, 1, lbl_80205ADC);
    fn_800C2610(24, 112, 0, 1, lbl_80205AE8);
    fn_800C2610(24, 126, 0, 1, lbl_80205AF4);
    /* Keep the two spilled array bases in their original stack slots. */
    {
        register unsigned char *value asm("r9") = player->field0;
        flags = value;
    }
    fn_800C2610(24, 140, 0, 1, lbl_80205B00);
    {
        register signed char *value asm("r9") = player->field1;
        data1 = value;
    }
    fn_800C2610(24, 154, 0, 1, lbl_80205B0C);
    fn_800C2610(24, 168, 0, 1, lbl_80205B18);
    fn_800C2610(24, 182, 0, 1, lbl_80205B24);
    fn_800C2610(24, 196, 0, 1, lbl_80205B30);
    fn_800C2610(24, 210, 0, 1, lbl_80205B3C);
    fn_800C2610(24, 224, 0, 1, lbl_80205B48);
    fn_800C2610(24, 238, 0, 1, lbl_80205B54);
    fn_800C2610(24, 252, 0, 1, lbl_80205B60);
    fn_800C2610(24, 266, 0, 1, lbl_80205B6C);
    fn_800C2610(24, 280, 0, 1, lbl_80205B78);
    for (i = 0; i < 16; i++) {
        x = i * 24 + 112;
        y = 84;
        fn_800C26B8(6, 13, x, y, 0, 1, lbl_80205B84, i + 1);
        {
            register int raw asm("r0") = flags[i];
            register int bits asm("r11");
            bits = raw & 1;
            if (bits) {
                asm("" : : "r"(bits));
                fn_800C26B8(6, 13, x, y, 4, 1, lbl_80205B8C);
            }
        }
        {
register int n asm("r0") = 64;
            register int base_y asm("r9") = 84;
            register unsigned char *const *table asm("r11");
            asm("" : "+r"(base_y));
            asm("lis %0,%1@ha" : "=b"(table) : "i"(lbl_80205B94));
            row168 = base_y + 84;
            asm("addi %0,%0,%1@l" : "+b"(table) : "i"(lbl_80205B94));
            asm("" : "+r"(table) : "m"(table[0]), "r"(n), "r"(row168));
            voice = table[0];
        }
        count = 0;
        for (j = 0; j < 64; j++, voice += 32) {
            if (*(unsigned short *)voice != 0 && voice[10] == 2 && *(signed char *)(voice + 30) == i)
                count++;
        }
        fn_800C26B8(6, 13, x, y + 14, 0, 1, lbl_80205B90, count);
        {
            register signed char *p asm("r0") = data1;
            fn_800C26B8(6, 13, x, y + 28, 0, 1, lbl_80205B90, p[i]);
        }
        fn_800C26B8(6, 13, x, y + 42, 0, 1, lbl_80205B90, player->field2[i] + 1);
        fn_800C26B8(6, 13, x, y + 56, 0, 1, lbl_80205B90, player->field3[i]);
        fn_800C26B8(6, 13, x, y + 70, 0, 1, lbl_80205B90, player->field4[i]);
        fn_800C26B8(6, 13, x, row168, 0, 1, lbl_80205B90, player->field5[i]);
        fn_800C26B8(6, 13, x, y + 98, 0, 1, lbl_80205B90, player->field6[i]);
        fn_800C26B8(6, 13, x, y + 112, 0, 1, lbl_80205B90, player->field7[i]);
        fn_800C26B8(6, 13, x, y + 126, 0, 1, lbl_80205B90, player->field8[i]);
        fn_800C26B8(6, 13, x, y + 140, 0, 1, lbl_80205B90, player->field9[i]);
        fn_800C26B8(6, 13, x, y + 154, 0, 1, lbl_80205B90, player->field10[i]);
        fn_800C26B8(6, 13, x, y + 168, 0, 1, lbl_80205B90, player->field11[i]);
        fn_800C26B8(6, 13, x, y + 182, 0, 1, lbl_80205B90, player->field12[i]);
        fn_800C26B8(6, 13, x, y + 196, 0, 1, lbl_80205B90, player->field13[i]);
    }
    fn_80127B5C(player);
}

extern void fn_80128D38(void *context, void *bank, void *entry);

extern void fn_80128DEC(void *context);

extern const char lbl_80205B98[];

extern const char lbl_80205BA8[];

extern const char lbl_80205BB8[];

extern const char lbl_80205BC8[];

extern const char lbl_80205BD8[];

extern const char lbl_80205BE8[];

extern const char lbl_80205BF8[];

extern const char lbl_80205C0C[];

extern const char lbl_80205C1C[];

extern const char lbl_80205C30[];

extern const char lbl_80205C44[];

extern const char lbl_80205C50[];

extern const char lbl_80205C64[];

extern const char lbl_80205C78[];

extern const char lbl_80205C8C[];

extern const char lbl_80205CA0[];

extern const char lbl_80205CB4[];

extern const char lbl_80205CC8[];

extern const char lbl_80205CDC[];

extern const char lbl_80205CEC[];

extern const char lbl_80205D00[];

extern const char lbl_80205D1C[];

extern const char lbl_80205D38[];

void fn_80128944(void *context, void *bank, void *entry)
{
    unsigned int pcm_samples;
    unsigned int adpcm_samples;

    fn_80128D38(context, bank, entry);
    fn_800C2610(24, 168, 0, 1, lbl_80205B98);
    fn_800C2610(24, 182, 0, 1, lbl_80205BA8, *(unsigned int *)((char *)*(void **)((char *)context + 0x744) + 16));
    fn_800C2610(24, 196, 0, 1, lbl_80205BB8, *(unsigned int *)((char *)*(void **)((char *)context + 0x744) + 20));
    fn_800C2610(24, 210, 0, 1, lbl_80205BC8, *(unsigned char *)((char *)*(void **)((char *)context + 0x744) + 0));
    fn_800C2610(24, 224, 0, 1, lbl_80205BD8, *(unsigned char *)((char *)*(void **)((char *)context + 0x744) + 1));
    fn_800C2610(24, 238, 0, 1, lbl_80205BE8, *(short *)((char *)*(void **)((char *)context + 0x744) + 2));
    fn_800C2610(24, 252, 0, 1, lbl_80205BF8, *(unsigned int *)((char *)*(void **)((char *)context + 0x744) + 4));
    fn_800C2610(24, 266, 0, 1, lbl_80205C0C, *(short *)((char *)*(void **)((char *)context + 0x744) + 4));
    fn_800C2610(24, 280, 0, 1, lbl_80205C1C, *(unsigned int *)((char *)*(void **)((char *)context + 0x744) + 8));
    fn_800C2610(24, 294, 0, 1, lbl_80205C30, *(unsigned int *)((char *)*(void **)((char *)context + 0x744) + 12));
    fn_800C2610(184, 84, 0, 1, lbl_80205C44);
    fn_800C2610(184, 98, 0, 1, lbl_80205C50, *(unsigned int *)((char *)*(void **)((char *)context + 0x748) + 24));
    fn_800C2610(184, 112, 0, 1, lbl_80205C64, *(unsigned int *)((char *)*(void **)((char *)context + 0x748) + 28));
    fn_800C2610(184, 126, 0, 1, lbl_80205C78, *(unsigned int *)((char *)*(void **)((char *)context + 0x748) + 32));
    fn_800C2610(184, 140, 0, 1, lbl_80205C8C, *(unsigned int *)((char *)*(void **)((char *)context + 0x748) + 36));
    fn_800C2610(184, 154, 0, 1, lbl_80205CA0, *(unsigned int *)((char *)*(void **)((char *)context + 0x748) + 40));
    fn_800C2610(184, 168, 0, 1, lbl_80205CB4, *(unsigned int *)((char *)*(void **)((char *)context + 0x748) + 44));
    fn_800C2610(184, 182, 0, 1, lbl_80205CC8, *(unsigned int *)((char *)*(void **)((char *)context + 0x748) + 76));

    pcm_samples = *(unsigned int *)((char *)*(void **)((char *)context + 0x74C) + 4) / 2;
    adpcm_samples =
        ((*(unsigned int *)((char *)*(void **)((char *)context + 0x74C) + 8) / 14) * 16
         + *(unsigned int *)((char *)*(void **)((char *)context + 0x74C) + 8) % 14) / 2;
    fn_800C2610(216, 238, 0, 1, lbl_80205CDC);
    fn_800C2610(216, 252, 0, 1, lbl_80205CEC, *(unsigned short *)((char *)*(void **)((char *)context + 0x74C) + 2));
    fn_800C2610(216, 266, 0, 1, lbl_80205D00, pcm_samples, *(unsigned int *)((char *)*(void **)((char *)context + 0x74C) + 4));
    fn_800C2610(216, 280, 0, 1, lbl_80205D1C, adpcm_samples, *(unsigned int *)((char *)*(void **)((char *)context + 0x74C) + 8));
    fn_800C2610(216, 294, 0, 1, lbl_80205D38, *(unsigned short *)((char *)*(void **)((char *)context + 0x74C) + 12));
    fn_80128DEC(context);
}

void fn_80128D38(void *context, void *resource, void *selection)
{
    unsigned int value;
    unsigned short *indices;
    char *base = *(char **)((char *)resource + 8);
    *(char **)((char *)context + 0x73c) = base;
    *(char **)((char *)context + 0x740) = *(char **)((char *)resource + 8) + *(unsigned int *)(base + 4);
    indices = (unsigned short *)(*(char **)((char *)context + 0x740) + (*(unsigned short *)selection & 0xff00));
    *(unsigned short **)((char *)context + 0x740) = indices;
    *(char **)((char *)context + 0x744) = *(char **)((char *)resource + 8) + *(unsigned int *)(base + 8);
    value = *((unsigned char *)selection + 1) * 2;
    *(char **)((char *)context + 0x744) += *(unsigned short *)((char *)indices + value) * 0x18;
    *(char **)((char *)context + 0x748) = *(char **)((char *)resource + 8) + *(unsigned int *)(base + 0xc);
    *(char **)((char *)context + 0x748) += *(unsigned int *)(*(char **)((char *)context + 0x744) + 0x10) * 0x50;
    *(char **)((char *)context + 0x74c) = *(char **)((char *)resource + 8) + *(unsigned int *)(base + 0x10);
    *(char **)((char *)context + 0x74c) += *(unsigned int *)(*(char **)((char *)context + 0x744) + 0x14) * 0x10;
    value = (unsigned int)(*(char **)((char *)resource + 8) + *(unsigned int *)(base + 0x14));
    *(char **)((char *)context + 0x750) = (char *)value;
    value += *(unsigned short *)(*(char **)((char *)context + 0x74c) + 0xc) * 0x2e;
    *(char **)((char *)context + 0x750) = (char *)value;
}

extern void fn_80128F6C(void *context);

extern unsigned char lbl_802DBFB4[];

extern const char lbl_80205D48[];

extern const char lbl_80205D54[];

extern const char lbl_80205D64[];

extern const char lbl_80205D74[];

extern const char lbl_80205D84[];

extern const char lbl_80205D98[];

extern const char lbl_80205DAC[];

extern const char lbl_80205DC0[];

extern const char lbl_80205DD4[];

void fn_80128DEC(void *context)
{
    void *state;

    fn_80128F6C(context);
    state = *(void **)((char *)context + 0x754);
    if (state == 0)
        state = lbl_802DBFB4;

    fn_800C2610(376, 84, 0, 1, lbl_80205D48);
    fn_800C2610(376, 98, 0, 1, lbl_80205D54, *(short *)((char *)state + 0x6E));
    fn_800C2610(376, 112, 0, 1, lbl_80205D64, *(int *)((char *)state + 0x60));
    fn_800C2610(376, 126, 0, 1, lbl_80205D74, *(int *)((char *)state + 0x64));
    fn_800C2610(376, 140, 0, 1, lbl_80205D84, *(short *)((char *)state + 0x68));
    fn_800C2610(376, 154, 0, 1, lbl_80205D98, *(short *)((char *)state + 0x6A));
    fn_800C2610(376, 168, 0, 1, lbl_80205DAC, *(short *)((char *)state + 0x6C));
    fn_800C2610(376, 182, 0, 1, lbl_80205DC0, *(short *)((char *)state + 0x58));
    fn_800C2610(376, 196, 0, 1, lbl_80205DD4, *(short *)((char *)state + 0x5A));
}

extern void *fn_8012658C(unsigned int handle);

void fn_80128F6C(void *context)
{
    unsigned int handle = *(unsigned int *)((char *)context + 0x10);
    void *entry;
    void *state;

    if (handle != 0) {
        entry = fn_8012658C(handle);
        if (entry != 0) {
            state = *(void **)((char *)entry + 0x14);
            if (state != 0)
                *(void **)((char *)context + 0x754) = state;
        }
    }
}

typedef struct AuxEffectState {
    unsigned short flags;
    short bus;
    short effect;
    unsigned short pad;
    unsigned int allocation_size;
    unsigned char work[0x6A8 - 12];
} AuxEffectState;

extern AuxEffectState lbl_802D9664[2];

extern unsigned char lbl_8030B220[];

extern const char *lbl_80337860[] __attribute__((section(".sdata")));

extern const char *lbl_8023C030[];

extern void (*lbl_8023C048[])(void *, void *, int, int);

extern const char lbl_80206038[], lbl_80206044[], lbl_80206068[], lbl_80206074[];

extern const char lbl_80205EB4[], lbl_80205EB8[];

extern const char lbl_80206080[], lbl_80206098[], lbl_802060B0[], lbl_802060C8[];

void fn_80128FBC(void)
{
    unsigned char *state = lbl_8030B220;
    AuxEffectState *effect = &lbl_802D9664[*(signed char *)(state + 3)];
    signed char *status = (signed char *)state + 0x30;
    int style;

    fn_800C2610(24, 84, 0, 1, lbl_80337860[*(signed char *)(state + 3)]);
    style = 0;
    if (status[*(signed char *)(state + 3)] > 0)
        style = 4;
    fn_800C2610(24, 112, style, 1, lbl_8023C030[*(short *)(state + 0x2E)]);
    if (*(short *)(state + 0x2E) != 0) {
        switch (status[*(signed char *)(state + 3)]) {
        case 1:
            fn_800C2610(24, 140, 4, 1, lbl_80206038);
            fn_800C2610(24, 266, 0, 1, lbl_80206044, effect->allocation_size, effect->allocation_size);
            break;
        case 0:
            if (*(unsigned int *)(state + 8) & 0x10)
                fn_800C2610(24, 140, 0, 1, lbl_80206068);
            break;
        case -1:
            fn_800C2610(24, 140, 7, 1, lbl_80206074);
            break;
        }
        fn_800C2610(128, *(signed char *)(state + 0x34) * 14 + 84, 4, 1, lbl_80205EB4);
        fn_800C2610(472, *(signed char *)(state + 0x34) * 14 + 84, 4, 1, lbl_80205EB8);
        lbl_8023C048[*(short *)(state + 0x2E)](state, effect, 144, 84);
        if (state[1] == 0) {
            fn_800C2610(144, 224, 0, 1, lbl_80206080, *(signed char *)(state + 0x4F));
            fn_800C2610(144, 238, 0, 1, lbl_80206098, *(signed char *)(state + 0x50));
        } else {
            fn_800C2610(144, 224, 0, 1, lbl_802060B0, *(signed char *)(state + 0x68));
            fn_800C2610(144, 238, 0, 1, lbl_802060C8, *(signed char *)(state + 0x69));
        }
    }
}

extern const char lbl_802060E0[];

extern const char lbl_80206108[];

extern const char lbl_80206130[];

extern const char lbl_80206158[];

extern const char lbl_80206180[];

extern const char lbl_802061A8[];

void fn_8012927C(void *context, void *state, int x, int y)
{
    fn_800C2610(x, y, 0, 1, lbl_802060E0, *(float *)((char *)state + 0x1E4));
    fn_800C2610(x, y + 14, 0, 1, lbl_80206108, *(float *)((char *)state + 0x1DC));
    fn_800C2610(x, y + 28, 0, 1, lbl_80206130, *(float *)((char *)state + 0x1D4));
    fn_800C2610(x, y + 42, 0, 1, lbl_80206158, *(float *)((char *)state + 0x1E0));
    fn_800C2610(x, y + 56, 0, 1, lbl_80206180, *(float *)((char *)state + 0x1E8));
    fn_800C2610(x, y + 70, 0, 1, lbl_802061A8, *(float *)((char *)state + 0x1D8));
}

extern const char lbl_802060E0[];
extern const char lbl_80206108[];
extern const char lbl_80206130[];
extern const char lbl_80206158[];
extern const char lbl_802061A8[];

void fn_80129384(void *context, void *state, int x, int y)
{
    fn_800C2610(x, y, 0, 1, lbl_802060E0, *(float *)((char *)state + 0x33C));
    fn_800C2610(x, y + 14, 0, 1, lbl_80206108, *(float *)((char *)state + 0x334));
    fn_800C2610(x, y + 28, 0, 1, lbl_80206130, *(float *)((char *)state + 0x32C));
    fn_800C2610(x, y + 42, 0, 1, lbl_80206158, *(float *)((char *)state + 0x338));
    fn_800C2610(x, y + 56, 0, 1, lbl_802061A8, *(float *)((char *)state + 0x330));
}

extern void fn_800C2610(int x, int y, unsigned int style, unsigned char bank, const char *format, ...);
extern const char lbl_802061D0[];
extern const char lbl_802061F4[];
extern const char lbl_80206218[];

void fn_80129468(void *context, void *state, int x, int y)
{
    fn_800C2610(x, y, 0, 1, lbl_802061D0, *(int *)((char *)state + 0x3D0));
    fn_800C2610(x, y + 14, 0, 1, lbl_802061F4, *(int *)((char *)state + 0x3D4));
    fn_800C2610(x, y + 28, 0, 1, lbl_80206218, *(int *)((char *)state + 0x3D8));
}

extern const char lbl_8020623C[];
extern const char lbl_80206260[];
extern const char lbl_80206284[];
extern const char lbl_802062A8[];
extern const char lbl_802062CC[];
extern const char lbl_802062F0[];
extern const char lbl_80206314[];
extern const char lbl_80206338[];
extern const char lbl_8020635C[];

void fn_80129504(void *context, void *state, int x, int y)
{
    fn_800C2610(x, y, 0, 1, lbl_8020623C, *(int *)((char *)state + 0x418));
    fn_800C2610(x, y + 14, 0, 1, lbl_80206260, *(int *)((char *)state + 0x41C));
    fn_800C2610(x, y + 28, 0, 1, lbl_80206284, *(int *)((char *)state + 0x420));
    fn_800C2610(x, y + 42, 0, 1, lbl_802062A8, *(int *)((char *)state + 0x424));
    fn_800C2610(x, y + 56, 0, 1, lbl_802062CC, *(int *)((char *)state + 0x428));
    fn_800C2610(x, y + 70, 0, 1, lbl_802062F0, *(int *)((char *)state + 0x42C));
    fn_800C2610(x, y + 84, 0, 1, lbl_80206314, *(int *)((char *)state + 0x430));
    fn_800C2610(x, y + 98, 0, 1, lbl_80206338, *(int *)((char *)state + 0x434));
    fn_800C2610(x, y + 112, 0, 1, lbl_8020635C, *(int *)((char *)state + 0x438));
}

extern const char lbl_802060E0[];
extern const char lbl_80206108[];
extern const char lbl_80206130[];
extern const char lbl_80206158[];
extern const char lbl_802061A8[];

void fn_80129678(void *context, void *state, int x, int y)
{
    fn_800C2610(x, y, 0, 1, lbl_802060E0, *(float *)((char *)state + 0x6A4));
    fn_800C2610(x, y + 14, 0, 1, lbl_80206108, *(float *)((char *)state + 0x69C));
    fn_800C2610(x, y + 28, 0, 1, lbl_80206130, *(float *)((char *)state + 0x694));
    fn_800C2610(x, y + 42, 0, 1, lbl_80206158, *(float *)((char *)state + 0x6A0));
    fn_800C2610(x, y + 56, 0, 1, lbl_802061A8, *(float *)((char *)state + 0x698));
}

extern unsigned char lbl_8030B220[];

extern unsigned char lbl_802D95C0[];

extern const char lbl_80205EB4[];

extern const char lbl_80205EB8[];

extern const char lbl_80206380[];

extern const char lbl_80206398[];

extern const char lbl_802063B0[];

extern const char lbl_802063C8[];

extern const char lbl_802063E0[];

extern const char lbl_802063F8[];

void fn_8012975C(void)
{
    unsigned char *state = lbl_8030B220;
    unsigned char *control = lbl_802D95C0;

    fn_800C2610(168, *(signed char *)(state + 0x35) * 14 + 84, 4, 1, lbl_80205EB4);
    fn_800C2610(352, *(signed char *)(state + 0x35) * 14 + 84, 4, 1, lbl_80205EB8);
    fn_800C2610(184, 84, 0, 1, lbl_80206380, *(short *)(control + 0x2E) >> 8);
    fn_800C2610(184, 98, 0, 1, lbl_80206398, *(short *)(control + 0x30) >> 8);
    fn_800C2610(184, 112, 0, 1, lbl_802063B0, *(short *)(control + 0x32) >> 8);
    fn_800C2610(184, 126, 0, 1, lbl_802063C8, *(short *)(control + 0x34) >> 8);
    fn_800C2610(184, 140, 0, 1, lbl_802063E0, *(short *)(control + 0x36) >> 8);
    fn_800C2610(184, 154, 0, 1, lbl_802063F8, *(short *)(control + 0x38) >> 8);
}
