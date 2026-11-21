#include "include_asm.h"

typedef struct StageLifecycleEntry {
    short count;
    unsigned char padding[2];
    void (**callbacks)(int);
} StageLifecycleEntry;

extern unsigned char *lbl_803381B0;
extern StageLifecycleEntry *lbl_80223090[];

void fn_800D7E1C(void)
{
    StageLifecycleEntry *entries = lbl_80223090[*(signed char *)(lbl_803381B0 + 0xC8C)];
    short i;
    int count;
    unsigned char *context;

    lbl_803381B0[0xC94] = ((unsigned char *)&entries[*(signed char *)(lbl_803381B0 + 0xC8D)])[1];
    context = lbl_803381B0;
    *(unsigned int *)(context + 0xA70) &= ~0x100000;
    count = entries[*(signed char *)(context + 0xC8D)].count;
    if (count) {
        i = 0;
        if (i < count) do {
            if (entries[*(signed char *)(lbl_803381B0 + 0xC8D)].callbacks) {
                entries[*(signed char *)(lbl_803381B0 + 0xC8D)].callbacks[i]((signed char)i);
                *(unsigned int *)(lbl_803381B0 + 0xA70) |= 0x100000;
            }
            i++;
        } while (i < entries[*(signed char *)(lbl_803381B0 + 0xC8D)].count);
    }
}

typedef unsigned char u8;

typedef struct Waypoint {
    u8 padding[0x14];
    u8 flag0;
    u8 flag1;
    u8 tail[6];
} Waypoint;

typedef struct Route {
    int flags;
    int count;
    Waypoint *points;
    int sample_count;
    void *samples;
} Route;

struct StageDataBlock;
extern unsigned char *lbl_803381B0;
extern void fn_80006DD8(void *samples);
extern struct StageDataBlock *fn_800D8108(void);
extern struct StageDataBlock *lbl_8026E910[];

void fn_800D7F10(int slot)
{
    Route *route = *(Route **)(lbl_803381B0 + 0xC90);
    short i = 0;

    route->points = (Waypoint *)((u8 *)route + 0x14);
    while (i < route->count) {
        route->points[i].flag1 = 0;
        route->points[i].flag0 = 0;
        i++;
    }
    fn_80006DD8(route->samples);
    lbl_8026E910[slot] = fn_800D8108();
}

void fn_800D7FA8(int slot)
{
    Route *route = *(Route **)(lbl_803381B0 + 0xC90);
    short i = 0;

    route->points = (Waypoint *)((u8 *)route + 0x14);
    while (i < route->count) {
        route->points[i].flag1 = 0;
        route->points[i].flag0 = 0;
        i++;
    }
    route->points[14].flag1 = 1;
    fn_80006DD8(route->samples);
    lbl_8026E910[slot] = fn_800D8108();
}

extern void fn_80007034(void *samples, int start, int end);

void fn_800D804C(int slot)
{
    Route *route = *(Route **)(lbl_803381B0 + 0xC90);
    short i = 0;

    route->points = (Waypoint *)((u8 *)route + 0x14);
    while (i < route->count) {
        route->points[i].flag1 = 0;
        route->points[i].flag0 = 0;
        i++;
    }
    route->points[7].flag0 = 1;
    route->points[7].flag1 = 1;
    route->points[15].flag1 = 1;
    fn_80007034(route->samples, 16, 7);
    lbl_8026E910[slot] = fn_800D8108();
}

struct StageDataBlock *fn_800D8108(void)
{
    extern void *fn_800E2DF8(int flags, int size);
    extern void func_801B89C8();
    extern void func_801BEF58(void *data, unsigned int size);
    Route *route = *(Route **)(lbl_803381B0 + 0xC90);
    struct StageDataBlock *block;
    int first_size = route->count * 0x1C;
    int total_size = first_size + route->sample_count * 0x10;

    route->points = (Waypoint *)((u8 *)route + 0x14);
    block = fn_800E2DF8(0x400, (total_size + 0x27) & ~0x1F);
    if (block) {
        **(int **)((u8 *)block + 0xC) = route->count;
        func_801B89C8((u8 *)*(int **)((u8 *)block + 0xC) + 4,
                     route->points, first_size);
        *(int *)((u8 *)*(int **)((u8 *)block + 0xC) + first_size + 4) = route->sample_count;
        func_801B89C8((u8 *)*(int **)((u8 *)block + 0xC) + first_size + 8,
                     route->samples, route->sample_count * 0x10);
        func_801BEF58(*(int **)((u8 *)block + 0xC), total_size + 8);
    }
    return block;
}

typedef struct StageDataBlock {
    unsigned char padding[0xC];
    int *data;
} StageDataBlock;

typedef struct StageDataState {
    int unknown;
    int first_count;
    int *first_data;
    int second_count;
    int *second_data;
} StageDataState;

extern unsigned char *lbl_803381B0;

extern StageDataBlock *lbl_8026E910[];

void fn_800D81CC(int index)
{
    StageDataBlock *block = lbl_8026E910[index];
    StageDataState *state = *(StageDataState **)(lbl_803381B0 + 0xC90);
    int offset;

    state->first_count = block->data[0];
    offset = state->first_count * 0x1C;
    state->second_count = *(int *)((unsigned char *)block->data + offset + 4);
    state->first_data = block->data + 1;
    state->second_data = (int *)((unsigned char *)block->data + offset + 8);
}

int fn_800D8224(void *object)
{
    int result = 0;
    unsigned char code;
    unsigned char *actor = object;
    if (actor[0x97] == 1) {
        signed char character = *(signed char *)(lbl_803381B0 + 0x160);
        result = character == 6;
        if (character == 7) result = 2;
        if (character == 8) result = 3;
    }
    if (actor[0x97] == 3) {
        code = actor[0x94];
        if ((unsigned char)code == 4) result = 4;
        if ((unsigned char)code == 0xA9) result = 4;
        if ((unsigned char)code == 6) result = 5;
        if ((unsigned char)code == 7) result = 6;
        if ((unsigned char)code == 0x84) result = 7;
        if ((unsigned char)code == 0xDE) result = 8;
        if ((unsigned char)code == 0xDF) result = 9;
        if ((unsigned char)code == 0xE2) result = 7;
        if ((unsigned char)code == 0xE3) result = 8;
        if ((unsigned char)code == 0xE6) result = 10;
        if (actor[0x94] == 0xE7) result = 11;
        if (actor[0x94] == 0xE8) result = 1;
    }
    return result;
}

typedef struct Cue {
    unsigned short duration;
    unsigned char unused;
    unsigned char code;
} Cue;

typedef struct CueState {
    int flags;
    Cue* cursor;
    int countdown;
} CueState;

void fn_800D8414(CueState* state, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        if (state->countdown <= 0) {
            state->countdown = state->cursor->duration;
            if (state->countdown) {
                state->cursor++;
            } else {
                state->flags = 0;
            }
        }
        state->countdown--;
    }
}

typedef struct StageCueActor {
    unsigned char padding0[0x2AC];
    unsigned char field_2ac;
    unsigned char field_2ad;
    unsigned char padding1[6];
    unsigned char field_2b4;
    unsigned char field_2b5;
    unsigned char padding2[9];
    unsigned char field_2bf;
    unsigned char padding3[0xF90 - 0x2C0];
    CueState first;
    CueState second;
} StageCueActor;

extern int fn_800D8224(void *object);
extern unsigned char lbl_802230B8[][28][2];

void fn_800D8318(StageCueActor *actor, CueState *state)
{
    if (state->flags & 1) {
        if (state->countdown <= 0) {
            state->countdown = state->cursor->duration;
            if (state->countdown) {
                unsigned char kind = fn_800D8224(actor);
                int code = state->cursor->code;

                if (state->countdown > 4) {
                    if (state->flags < 0) {
                        actor->field_2b5 = lbl_802230B8[kind][code][0];
                        actor->field_2ad = lbl_802230B8[kind][code][1];
                    } else {
                        actor->field_2b4 = lbl_802230B8[kind][code][0];
                        actor->field_2ac = lbl_802230B8[kind][code][1];
                    }
                }
                actor->field_2bf = 2;
                state->cursor++;
            } else {
                state->flags = 0;
            }
        }
        state->countdown--;
    }
}

void fn_800D8464(StageCueActor *actor, int *data)
{
    actor->first.flags |= 0x80000001;
    actor->first.countdown = 0;
    actor->first.cursor = (Cue *)(data + 1);
    actor->second.cursor = (Cue *)(data[0] + (unsigned int)actor->first.cursor);
    actor->second.countdown = 0;
    actor->second.flags |= 0x40000001;
    actor->field_2b5 = 0;
    actor->field_2ad = 0;
    actor->field_2b4 = 0;
    actor->field_2ac = 0;
    actor->field_2bf = 2;
}

extern void fn_800D8318(StageCueActor *actor, CueState *state);

void fn_800D84C0(StageCueActor *actor)
{
    if (actor && (*(unsigned int *)((unsigned char *)actor + 0x8C) & 1)) {
        if (actor->first.flags & 1)
            fn_800D8318(actor, &actor->first);
        if (actor->second.flags & 1)
            fn_800D8318(actor, &actor->second);
    }
}

extern void fn_800D8414(CueState *state, int count);

void fn_800D8528(StageCueActor *actor, int count)
{
    if (actor && (*(int *)((unsigned char *)actor + 0x8C) & 1)) {
        if (actor->first.flags & 1)
            fn_800D8414(&actor->first, count);
        if (actor->second.flags & 1)
            fn_800D8414(&actor->second, count);
    }
}

void fn_800D8590(void)
{
    extern int fn_800EA898(void **output, int required, int excluded);
    extern void fn_800D84C0(StageCueActor *actor);
    void *objects[256];
    short i;
    int count;
    unsigned char *object;

    count = fn_800EA898(objects, 1, 0);
    for (i = 0; i < count; i++) {
        object = objects[i];
        if (object[0x97] == 1)
            fn_800D84C0((StageCueActor *)object);
        if (object[0x97] == 3)
            fn_800D84C0((StageCueActor *)object);
    }
}

void fn_800D8618(void)
{
    extern int fn_800EA898(void **output, int required, int excluded);
    void *objects[256];
    short i;
    int count;
    unsigned char *object;

    count = fn_800EA898(objects, 1, 0);
    for (i = 0; i < count; i++) {
        object = objects[i];
        if (object[0x97] == 1 || object[0x97] == 3) {
            *(int *)(object + 0xF90) = 0;
            *(int *)(object + 0xF9C) = 0;
        }
    }
}

void fn_800D868C(void)
{
    extern unsigned char *lbl_803381B0;
    typedef struct PauseVector { float x, y, z; } PauseVector;
    extern const PauseVector lbl_80201718, lbl_80201724;
    extern unsigned char lbl_80338194;
    extern unsigned char *lbl_80338198;
    extern short lbl_8033819C;
    extern unsigned int lbl_803381B4;
    extern unsigned int lbl_8026E940[];
    extern int fn_80125F40(int channel);
    extern void fn_80125EE4(int mask, int value);
    extern void fn_80125EA4(void);
    extern void fn_801209EC(void);
    extern void fn_80120A2C(void);
    extern int fn_800E28FC(int flags, unsigned int start, unsigned int end, unsigned int duration, unsigned int depth);
    extern void fn_801D03F4(int channel, int mode);
    extern int fn_80129DC8(int bus, unsigned int sound);
    extern void fn_800D88E4(void);
    extern void fn_800D8B60(void);
    extern void fn_800E3330(int frames);

    lbl_80338194 = 5;
    for (;;) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) || (lbl_803381B4 & 0x400))
            lbl_80338194 = 5;
        else if (lbl_80338194)
            lbl_80338194--;
        if (!lbl_80338194 && !(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) && !(lbl_803381B4 & 0x400)) {
            if (lbl_8026E940[6] & 0x1000) {
                if (!lbl_803381B0[0x5246C]) {
                    PauseVector vector = lbl_80201718;
                    lbl_803381B0[0x5246C] = 1;
                    if (lbl_80338198)
                        *(PauseVector *)(lbl_80338198 + 0x40) = vector;
                    lbl_8033819C = fn_80125F40(1);
                    fn_80125EE4(1, lbl_8033819C / 4);
                    fn_80125EA4();
                    fn_801209EC();
                    fn_800E28FC(1, 0, 128, 1, 0);
                    fn_801D03F4(0, 0);
                    if (*(signed char *)(lbl_803381B0 + 0xC8C) == 0 ||
                        *(signed char *)(lbl_803381B0 + 0xC8C) == 3 ||
                        *(signed char *)(lbl_803381B0 + 0xC8C) == 4)
                        fn_80129DC8(1, 14);
                    else if (*(signed char *)(lbl_803381B0 + 0xC8C) == 6)
                        fn_80129DC8(1, 8);
                    else
                        fn_80129DC8(1, 0);
                    goto frame;
                } else {
                    PauseVector vector = lbl_80201724;
                    unsigned char *actor = lbl_80338198;
                    if (actor) {
                        *(unsigned int *)(actor + 0x22C) |= 0x40000;
                        *(PauseVector *)(actor + 0x40) = vector;
                    }
                    fn_800E28FC(1, 255, 0, 1, 0);
                    fn_80125EE4(1, lbl_8033819C);
                    fn_80125EA4();
                    fn_80120A2C();
                    lbl_803381B0[0x5246C] = 0;
                }
            } else if (lbl_803381B0[0x5246C]) {
                goto frame;
            }
        }
        fn_800D88E4();
        fn_800D8B60();
frame:
        fn_800E3330(1);
    }
}

void fn_800D88E4(void)
{
    extern unsigned int lbl_8026E940[];
    extern unsigned int lbl_803381B4;
    unsigned int value, global_test;
    unsigned int word0;
    unsigned int word1;
    unsigned int word2;
    register unsigned int word3 asm("r5");
    unsigned int word4;
    int context_flags;
    word0 = lbl_8026E940[4];
    word1 = lbl_8026E940[5];
    word2 = lbl_8026E940[6];
    word3 = lbl_8026E940[7];
    word4 = lbl_8026E940[8];

    if (lbl_803381B0[0xC8C] == 8)
        return;
    global_test = lbl_803381B4 & 0x40000;
    if (global_test)
        return;
    context_flags = *(unsigned int *)(lbl_803381B0 + 0xA70);
    if (context_flags & 0x4000)
        return;
    if (lbl_803381B4 & 0x20000) {
        lbl_8026E940[4] = word0 & ~0xB00;
        if (word0 & 0x100)
            lbl_8026E940[4] |= 0x800;
        value = lbl_8026E940[4];
        if (word0 & 0x200)
            lbl_8026E940[4] = value | 0x100;
        value = lbl_8026E940[4];
        if (word0 & 0x800)
            lbl_8026E940[4] = value | 0x200;
        lbl_8026E940[5] = word1 & ~0xB00;
        if (word1 & 0x100)
            lbl_8026E940[5] |= 0x800;
        value = lbl_8026E940[5];
        if (word1 & 0x200)
            lbl_8026E940[5] = value | 0x100;
        value = lbl_8026E940[5];
        if (word1 & 0x800)
            lbl_8026E940[5] = value | 0x200;
        lbl_8026E940[6] = word2 & ~0xB00;
        if (word2 & 0x100)
            lbl_8026E940[6] |= 0x800;
        value = lbl_8026E940[6];
        if (word2 & 0x200)
            lbl_8026E940[6] = value | 0x100;
        value = lbl_8026E940[6];
        if (word2 & 0x800)
            lbl_8026E940[6] = value | 0x200;
        lbl_8026E940[7] = word3 & ~0xB00;
        if (word3 & 0x100)
            lbl_8026E940[7] |= 0x800;
        value = lbl_8026E940[7];
        if (word3 & 0x200)
            lbl_8026E940[7] = value | 0x100;
        value = lbl_8026E940[7];
        if (word3 & 0x800)
            lbl_8026E940[7] = value | 0x200;
        lbl_8026E940[8] = word4 & ~0xB00;
        if (word4 & 0x100)
            lbl_8026E940[8] |= 0x800;
        value = lbl_8026E940[8];
        if (word4 & 0x200)
            lbl_8026E940[8] = value | 0x100;
        value = lbl_8026E940[8];
        if (word4 & 0x800)
            lbl_8026E940[8] = value | 0x200;
    } else {
        lbl_8026E940[4] = word0 & ~0x900;
        if (word0 & 0x100)
            lbl_8026E940[4] |= 0x800;
        value = lbl_8026E940[4];
        if (word0 & 0x800)
            lbl_8026E940[4] = value | 0x100;
        lbl_8026E940[5] = word1 & ~0x900;
        if (word1 & 0x100)
            lbl_8026E940[5] |= 0x800;
        value = lbl_8026E940[5];
        if (word1 & 0x800)
            lbl_8026E940[5] = value | 0x100;
        lbl_8026E940[6] = word2 & ~0x900;
        if (word2 & 0x100)
            lbl_8026E940[6] |= 0x800;
        value = lbl_8026E940[6];
        if (word2 & 0x800)
            lbl_8026E940[6] = value | 0x100;
        lbl_8026E940[7] = word3 & ~0x900;
        if (word3 & 0x100)
            lbl_8026E940[7] |= 0x800;
        value = lbl_8026E940[7];
        if (word3 & 0x800)
            lbl_8026E940[7] = value | 0x100;
        lbl_8026E940[8] = word4 & ~0x900;
        if (word4 & 0x100)
            lbl_8026E940[8] |= 0x800;
        value = lbl_8026E940[8];
        if (word4 & 0x800)
            lbl_8026E940[8] = value | 0x100;
    }
}

extern unsigned char *lbl_803381B0;
extern void (*lbl_80223358[])(void);

void fn_800D8B60(void)
{
    lbl_80223358[lbl_803381B0[0xC1]]();
}

void fn_800D8B9C(void)
{
    extern unsigned int lbl_803381B4;
    extern void fn_800D74AC(void);
    extern void fn_8011A03C(void);
    extern int fn_80120964(void);
    extern void fn_8011A15C(void);
    extern void fn_800D94E0(void);
    struct StageInitialDefaults {
        unsigned char padding[0xDC];
        int field_dc;
        short field_e0, field_e2, field_e4, field_e6;
        unsigned char field_e8;
    };
    struct StageInitialDefaults *defaults;
    unsigned char *context = lbl_803381B0;
    if (context[0xF1] == 0) {
        *(short *)(context + 0xE4) = *(short *)(context + 0xE6) = 10;
    } else {
        *(short *)(context + 0xE4) = *(short *)(context + 0xE6) = 5;
    }
    defaults = (struct StageInitialDefaults *)lbl_803381B0;
    defaults->field_e8 = 3;
    defaults->field_e2 = 500;
    defaults->field_dc = 0;
    defaults->field_e0 = 500;
    lbl_803381B0[0xEB] = 10;
    lbl_803381B0[0xEC] = 3;
    lbl_803381B0[0xED] = 3;
    context = lbl_803381B0;
    *(int *)(context + 0xF4) = 103;
    if (context[0xF1] == 0)
        *(short *)(context + 0xF2) = 4;
    else
        *(short *)(context + 0xF2) = 2;
    lbl_803381B0[0x158] = 0;
    lbl_803381B0[0x159] = 4;
    *(signed char *)(lbl_803381B0 + 0xC8C) = -1;
    fn_800D74AC();
    if (lbl_803381B4 & 0x800000) {
        int stage;
        fn_8011A03C();
        stage = *(unsigned short *)(lbl_803381B0 + 0x15A);
        if (stage == 0) {
            lbl_803381B0[0x158] = 0;
            lbl_803381B0[0x159] = stage;
        } else if (stage == 4 && *(signed char *)(lbl_803381B0 + 0xF1) == 0) {
            lbl_803381B0[0x158] = 0;
            lbl_803381B0[0x159] = stage;
        } else {
            unsigned int *flags = &lbl_803381B4;
            lbl_803381B0[0x158] = 8;
            lbl_803381B0[0x159] = 0;
            *flags |= 0x100000;
        }
    }
    fn_80120964();
    fn_8011A15C();
    fn_800D94E0();
    lbl_803381B0[0xC1] = 1;
}

extern int fn_800D9A08(void);
extern void fn_800D8D60(int mode);
extern void fn_800D9044(int mode);

void fn_800D8CF0(void)
{
    if (fn_800D9A08() == 0) {
        if (*(int *)(lbl_803381B0 + 0xDC) != -1 &&
            lbl_803381B0[0xC8C] != 8)
            ++*(int *)(lbl_803381B0 + 0xDC);
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x200000))
            fn_800D8D60(0);
        else
            fn_800D9044(0);
    }
}

void fn_800D8D60(int mode)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned int lbl_8026E940[];
    extern int fn_801126EC(void);
    extern void fn_80005DB0(int mode);
    extern void fn_801A86EC(void *data);
    extern void fn_8018B200(void);
    extern void fn_80189D1C(int mode);
    extern void fn_800D74F0(void);
    extern void fn_800E2AB4(void);
    extern void fn_8018DD8C(void);
    extern void fn_800D8590(void);
    extern void fn_8018B024(void);
    extern void fn_800FC6E8(void *data);
    extern void fn_800FBEAC(void *data);
    extern void fn_800D907C(int mode);
    extern void fn_800E6F30(int enable, int mode);
    extern void fn_8010D424(int mode);
    extern void fn_800FDAE8(void *data);
    extern void fn_800A3898(void);
    extern void fn_8009F984(int mode);
    extern void fn_8009FB28(int mode);
    extern void fn_800A3350(void);
    extern void fn_800F4AF0(void);
    extern void fn_800C46C4(void);
    extern void fn_80007738(void);
    extern void fn_800D90E8(int mode);
    extern void fn_800DA3EC(void);
    extern void fn_800036E8(void);
    extern void fn_80003FEC(void);
    extern void fn_800DAB60(void);
    extern void fn_8011C268(void);
    extern void fn_800D9234(void);
    extern void fn_800E0178(void);
    extern void fn_800E7014(void);
    extern void fn_80192D40(void);
    extern void fn_8012A668(void);
    extern void fn_801A910C(void);
    extern void fn_800A3BF0(void);
    extern void fn_800DA38C(void);
    extern void fn_800E23A0(int mode);
    extern void fn_800DD43C(void);
    unsigned int saved_input;
    unsigned char *data = lbl_802C6280;

    if (!(*(unsigned int *)(lbl_803381B0 + 0x574) & 0x20000) &&
        mode != 1 && fn_801126EC())
        return;
    fn_80005DB0(2);
    fn_801A86EC(data + 0x60);
    fn_8018B200();
    if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x4000000)) {
        fn_80189D1C(mode);
        fn_800D74F0();
        fn_800E2AB4();
        fn_8018DD8C();
        fn_800D8590();
    }
    fn_8018B024();
    fn_80005DB0(0);
    if (mode == 0) {
        fn_800FC6E8(lbl_802C6280);
        fn_800FBEAC(lbl_802C6280);
    }
    fn_800D907C(mode);
    if (*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000000) {
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x80)) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x80;
            fn_800E6F30(0, 0);
        }
    } else {
        *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x80;
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000000)) {
        fn_8010D424(0);
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x8000000) {
            saved_input = lbl_8026E940[6];
            lbl_8026E940[6] = 0;
            if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x8000000)) {
                fn_8010D424(1);
                fn_8010D424(1);
            }
            lbl_8026E940[6] = saved_input;
        }
    }
    fn_800FDAE8(lbl_802C6280);
    if (*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x800000) {
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 4)) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 4;
            fn_800E6F30(0, 1);
        }
    } else {
        *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~4;
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x800000)) {
        fn_800A3898();
        fn_8009F984((signed char)mode);
        fn_800E6F30(0, 1);
    } else {
        fn_8009FB28((signed char)mode);
    }
    fn_800A3350();
    if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x400000))
        fn_800F4AF0();
    if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x100000))
        fn_800C46C4();
    fn_80007738();
    fn_80005DB0(1);
    fn_800D90E8(mode);
    if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x40000000))
        fn_800DA3EC();
    fn_800036E8();
    if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x20000000))
        fn_80003FEC();
    fn_800DAB60();
    if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x200000))
        fn_8011C268();
    fn_800D9234();
    if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000000)) {
        fn_800E6F30(0, 0);
        if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x8000000) &&
            !(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x8000000)) {
            fn_800E6F30(1, 0);
            fn_800E6F30(1, 0);
        }
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x800000))
        fn_800E6F30(0, 1);
    fn_800E0178();
    fn_800E7014();
    fn_80192D40();
    fn_8012A668();
    fn_801A910C();
    fn_800A3BF0();
    fn_800DA38C();
    fn_800E23A0(1);
    fn_800DD43C();
}

extern void fn_80189D1C(int mode);

extern void fn_80005DB0(int mode);

extern void fn_800C46C4(void);

extern void fn_80003FEC(void);

void fn_800D9044(int mode)
{
    fn_80189D1C(mode);
    fn_80005DB0(0);
    fn_800C46C4();
    fn_80005DB0(1);
    fn_80003FEC();
}

void fn_800D907C(int mode)
{
    extern int fn_800EA708(void **output, int required, int excluded);
    void *objects[256];
    short i;
    int count;
    unsigned char *object;

    count = fn_800EA708(objects, 3, 0);
    for (i = 0; i < count; i++) {
        object = objects[i];
        if (object[0x15B] == 0)
            *(unsigned int *)(object + 0x8C) &= ~0x800;
    }
}

typedef struct StageLifecycleVector { float x, y, z; } StageLifecycleVector;

void fn_800D90E8(int mode)
{
    extern int fn_800EA708(void **output, int required, int excluded);
    extern void fn_800DD4C4(void *actor);
    extern void fn_801A5A78(void *actor);
    extern void fn_8018EC18(void *actor);
    void *objects[256];
    short i;
    int count;
    unsigned char *object;
    unsigned char *linked;

    count = fn_800EA708(objects, 3, 0);
    for (i = 0; i < count; i++) {
        object = objects[i];
        fn_800DD4C4(object);
        fn_801A5A78(object);
        fn_8018EC18(object);
        if (mode == 1) {
            *(StageLifecycleVector *)(object + 0x25C) = *(StageLifecycleVector *)(object + 0x60);
            *(StageLifecycleVector *)(object + 0x1C0) = *(StageLifecycleVector *)(object + 0x25C);
            *(StageLifecycleVector *)(object + 0x6C) = *(StageLifecycleVector *)(object + 0x208);
            *(StageLifecycleVector *)(object + 0x1A8) = *(StageLifecycleVector *)(object + 0x6C);
        }
        if (*(unsigned int *)(object + 0x178) & 0x20000) {
            linked = *(unsigned char **)(object + 0x250);
            if (linked) {
                if (*(unsigned int *)(linked + 0x8C) & 0x10)
                    *(unsigned int *)(object + 0x8C) |= 0x10;
                else
                    *(unsigned int *)(object + 0x8C) &= ~0x10;
                *(int *)(object + 0x274) = *(int *)(linked + 0x274);
            }
        }
        *(unsigned int *)(object + 0x174) &= 0xFFFF0000;
    }
}

void fn_800D9234(void)
{
    extern int fn_800EA708(void **output, int required, int excluded);
    extern void fn_801A5A78(void *actor);
    void *objects[256];
    short i;
    int count;
    unsigned char *object;

    count = fn_800EA708(objects, 3, 0);
    for (i = 0; i < count; i++) {
        unsigned char *actor = objects[i];
        if (*(unsigned char **)(actor + 0x254) == lbl_803381B0 + 0x4E1BC)
            fn_801A5A78(actor);
    }
    for (i = 0; i < count; i++) {
        unsigned char *actor = objects[i];
        if (*(unsigned char **)(actor + 0x254) != lbl_803381B0 + 0x4E1BC)
            fn_801A5A78(actor);
    }
    if (*(int *)(lbl_803381B0 + 0xA70) < 0) {
        for (object = *(unsigned char **)(lbl_803381B0 + 0xC);
             object < *(unsigned char **)(lbl_803381B0 + 0xC) + *(int *)(lbl_803381B0 + 0x40) * 0x7C8;
             object += 0x7C8) {
            if ((*(unsigned int *)(object + 0x8C) & 3) == 3)
                fn_801A5A78(object);
        }
    }
}

int fn_800D9354(void)
{
    extern unsigned int lbl_803381B4;
    switch (*(signed char *)(lbl_803381B0 + 0x158)) {
    case 0:
        if (lbl_803381B0[0xC8C] == 6 && lbl_803381B0[0xC8D] == 4 &&
            lbl_803381B0[0x159] == 4)
            return 1;
        if (lbl_803381B0[0x159] == 2) {
            unsigned int *flags = &lbl_803381B4;
            *flags |= 0x100000;
        }
        if (lbl_803381B0[0xC8D] != 4)
            return 1;
        break;
    case 1:
    case 2:
    case 4:
        if (lbl_803381B0[0x159] == 2) {
            unsigned int *flags = &lbl_803381B4;
            *flags |= 0x100000;
        }
        return 1;
    case 3:
        if (lbl_803381B0[0xC8C] != 3)
            return 1;
        if (lbl_803381B0[0xC8D] == 1 && lbl_803381B0[0x159] == 3 &&
            !(*(unsigned int *)(lbl_803381B0 + 0x128) & 4)) {
            *(unsigned int *)(lbl_803381B0 + 0x128) |= 4;
            return 1;
        }
        if (lbl_803381B0[0xC8D] == 0 && lbl_803381B0[0x159] == 2) {
            unsigned int *flags = &lbl_803381B4;
            *flags |= 0x100000;
            return 1;
        }
        break;
    case 5:
        if (lbl_803381B0[0xC8C] != 5)
            return 1;
        if (lbl_803381B0[0xC8D] == 4 && lbl_803381B0[0x159] == 5) {
            unsigned int *flags = &lbl_803381B4;
            *flags |= 0x100000;
            return 1;
        }
        break;
    case 6:
        if (lbl_803381B0[0xC8C] != 6)
            return 1;
        if (lbl_803381B0[0xC8D] == 0 && lbl_803381B0[0x159] == 3)
            return 1;
        if (lbl_803381B0[0xC8D] == 3 && lbl_803381B0[0x159] == 2) {
            unsigned int *flags = &lbl_803381B4;
            *flags |= 0x100000;
            return 1;
        }
        break;
    }
    return 0;
}

void fn_800D94E0(void)
{
    extern void fn_801D03F4(int, int);
    extern void *memset_like();
    extern short lbl_802C73AA[];
    extern unsigned char lbl_802C6280[];
    extern unsigned int lbl_803381B4;
    extern unsigned char *lbl_80338198;
    extern const StageLifecycleVector lbl_80201724;
    extern const float lbl_80201730[];
    extern int fn_800D9354(void);
    extern void fn_800D9AB4(void), fn_800DA2FC(int), fn_800D9B70(void);
    extern void fn_801C8398(void *);
    extern void fn_800E2328(void);
    extern void *fn_8019CB30(void);
    extern void fn_800E0E7C(int);
    extern void fn_800E1090(void), fn_800E1384(void), fn_800E13E0(void);
    extern void fn_8000BD5C(void), fn_800E1528(void), fn_800E165C(void);
    extern void fn_800E1660(void), fn_800E1664(void), fn_800E2E40(void);
    extern void fn_801A8DE0(void), fn_8011B954(void), fn_800E06F8(void);
    extern void fn_800D7E1C(void), fn_80118124(void), fn_8010D1BC(void), fn_8010D1C0(void);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_800F9C20(void *, int);
    extern void fn_800035B0(void), fn_801181B4(void);
    register unsigned char *first asm("r30") = lbl_803381B0 + 0x164;
    register unsigned char *second asm("r31") = lbl_803381B0 + 0x36C;
    short saved = 0;
    short mode = 0;
    short i;

#define W(base, offset) (*(int *)((base) + (offset)))
#define H(base, offset) (*(unsigned short *)((base) + (offset)))
#define B(offset) (lbl_803381B0[(offset)])

    {
        unsigned char *p = lbl_803381B0;
        W(p, 0xF4) = (W(p, 0xF4) | 7) & 0x7FFFFFFF;
        W(p, 0x5242C) = 0;
    }
    fn_801D03F4(0, 0);
    if (W(lbl_803381B0, 0xA70) & 0x8000)
        mode = 2;
    else
        saved = lbl_802C73AA[0];
    if (B(0xC8C) != B(0x158))
        mode = 1;
    memset_like(first, 0, 0x208);
    memset_like(second, 0, 0x208);
    if ((W(lbl_803381B0, 0xC8C) & 0xFFFF0000) != (W(lbl_803381B0, 0x158) & 0xFFFF0000)) {
        unsigned char *p;
        *(signed char *)(lbl_803381B0 + 0x57C) = -1;
        p = lbl_803381B0;
        W(p, 0xAF0) = 0;
        W(p, 0x148) = 0;
        W(p, 0x144) = 0;
        if ((signed char)p[0xC8C] != -1) {
            if (p[0x158] != 8) {
                if ((W(p, 0xA70) & 0x20000) || (W(p, 0x574) & 0x10000)) {
                    W(p, 0xA70) &= ~0x20000;
                    W(p, 0x574) &= ~0x10000;
                } else {
                    if (fn_800D9354()) {
                        B(0x15A) = B(0x158);
                        B(0x15B) = B(0x159);
                        B(0x158) = 8;
                        B(0x159) = 0;
                    } else {
                        B(0x15A) = B(0x158);
                        B(0x15B) = B(0x159);
                    }
                }
            } else if ((signed char)p[0x159] == -1) {
                p[0x158] = p[0x15A];
                B(0x159) = B(0x15B);
            }
        }
    }
    {
        unsigned char *p = lbl_803381B0;
        if (p[0x15E] != p[0x15D]) {
            if (W(p, 0x59C)) {
                W(p, 0x580) = W(p, 0x59C);
                W(p, 0x584) = W(p, 0x5A0);
            }
            {
                unsigned char *clear = lbl_803381B0;
                W(clear, 0x59C) = 0;
                W(clear, 0x5A0) = 0;
                W(clear, 0x594) = 0;
                W(clear, 0x598) = 0;
                W(clear, 0xA48) = 0;
                W(clear, 0xA4C) = 0;
            }
        }
    }
    if (B(0xC8C) != B(0x158)) {
        fn_800D9AB4();
        fn_800DA2FC((signed char)B(0x158));
    }
    {
        unsigned char *p = lbl_803381B0;
        if (p[0xC8D] != p[0x159] && W(p, 0xA48)) {
            W(p, 0x580) = W(p, 0xA48);
            W(p, 0x584) = W(p, 0xA4C);
            W(p, 0xA48) = 0;
            W(p, 0xA4C) = 0;
        }
    }
    fn_800D9B70();
    B(0xC8C) = B(0x158);
    B(0xC8D) = B(0x159);
    B(0x52453) = 1;
    B(0x52452) = 0;
    B(0x5244E) = 0;
    fn_801C8398(lbl_803381B0 + 0x4E1BC);
    B(0x1DD0) = 128;
    B(0x1DD1) = 128;
    B(0x1DD2) = 128;
    B(0x1DD3) = 128;
    *(float *)(lbl_803381B0 + 0x52428) = lbl_80201730[0];
    fn_800E2328();
    *(void **)(lbl_803381B0 + 0x4E10C) = fn_8019CB30();
    *(void **)(lbl_803381B0 + 0x4E110) = fn_8019CB30();
    *(void **)(lbl_803381B0 + 0x4E114) = fn_8019CB30();
    *(void **)(lbl_803381B0 + 0x4E118) = fn_8019CB30();
    *(void **)(lbl_803381B0 + 0x4E11C) = fn_8019CB30();
    *(void **)(lbl_803381B0 + 0x4E120) = fn_8019CB30();
    for (i = 0; i < 21; i++) {
        struct ResourceState { unsigned char pad[0x4E124]; void *slots[21]; };
        ((struct ResourceState *)lbl_803381B0)->slots[i] = fn_8019CB30();
    }
    fn_800E0E7C(0);
    fn_800E1090();
    fn_800E1384();
    fn_800E13E0();
    fn_8000BD5C();
    fn_800E1528();
    fn_800E165C();
    fn_800E1660();
    fn_800E1664();
    fn_800E2E40();
    fn_801A8DE0();
    fn_8011B954();
    fn_800E06F8();
    fn_800D7E1C();
    fn_80118124();
    fn_8010D1BC();
    fn_8010D1C0();
    {
        StageLifecycleVector position = lbl_80201724;
        lbl_80338198 = fn_800C5228(0x1E9, 0, &position.x, 1);
    }
    switch (mode) {
    case 1:
        if (lbl_803381B4 & 0x800000)
            lbl_803381B4 &= ~0x800000;
        else
            H(lbl_803381B0, 0xE4) = H(lbl_803381B0, 0xE6);
        /* Fall through: both paths initialize the player. */
    case 0:
        {
            struct PlayerSave { unsigned char pad[0x112A]; short value; };
            fn_800F9C20(lbl_802C6280, 0);
            H(lbl_803381B0, 0xE0) = H(lbl_803381B0, 0xE2);
            ((struct PlayerSave *)lbl_802C6280)->value = saved;
        }
        break;
    case 2:
        {
            unsigned int *dst = (unsigned int *)(lbl_803381B0 + 0xAF0);
            unsigned int *src = (unsigned int *)(lbl_803381B0 + 0x148);
            for (i = 0; i < 1; i++)
                dst[i] = src[i];
        }
        {
            unsigned char *p = lbl_803381B0;
            W(p, 0xA70) |= 0x8000;
            W(p, 0xA70) |= 0x8000000;
            W(p, 0xA80) |= 0xC000;
            W(p, 0xA80) |= 0xF0000;
            H(p, 0xE4) = H(p, 0xE6);
            H(p, 0xE0) = H(p, 0xE2);
        }
        break;
    }
    fn_800035B0();
    fn_800D8D60(1);
    fn_800035B0();
    fn_801181B4();
    {
        unsigned int *flags = &lbl_803381B4;
        *flags &= ~0x400;
    }
    B(0xD8) = B(0xC8C);
    B(0xD9) = B(0xC8D);
#undef W
#undef H
#undef B
}

extern void fn_8012A478(void);
extern void fn_8012A260(int channel);
extern int fn_8012A4B0(void);
extern int fn_80120964(void);
extern void fn_800D9CDC(void);
extern void fn_800D94E0(void);

int fn_800D9A08(void)
{
    switch (*(signed char *)(lbl_803381B0 + 0xC97)) {
    case 1:
        fn_8012A478();
        fn_8012A260(0);
        fn_8012A260(1);
        lbl_803381B0[0xC97] = 2;
        return 1;
    case 2:
        if (!fn_8012A4B0())
            return 1;
        lbl_803381B0[0xC97] = 0;
        fn_80120964();
        fn_800D9CDC();
        fn_800D94E0();
        return 1;
    case 0:
    default:
        lbl_803381B0[0xC97] = 0;
        return 0;
    }
}

void fn_800D9AB4(void)
{
    extern void *memset_like(void *, int, unsigned int);
    extern void fn_8011A244(void);

    unsigned char *context;

    memset_like(lbl_803381B0 + 0xA48, 0, 0x28);
    if (lbl_803381B0[0x158] != 8 &&
        (lbl_803381B0[0x159] == 0 ||
         (*(int *)(lbl_803381B0 + 0x158) & 0xFFFF0000) == 0x40000 ||
         (*(int *)(lbl_803381B0 + 0x158) & 0xFFFF0000) == 0x5010000)) {
        unsigned char *reset_context;
        memset_like(lbl_803381B0 + 0x780, 0, 0x2C8);
        reset_context = lbl_803381B0;
        *(int *)(reset_context + 0x9CC) = -1;
        *(int *)(reset_context + 0x9D4) = -1;
        fn_8011A244();
    }
    context = lbl_803381B0;
    if (*(int *)(context + 0x594)) {
        *(int *)(context + 0x580) = *(int *)(context + 0x594);
        *(int *)(context + 0x584) = *(int *)(context + 0x598);
        *(int *)(context + 0x594) = 0;
        *(int *)(context + 0x598) = 0;
    }
}

void fn_800D9B70(void)
{
    extern void *memset_like(void *, int, unsigned int);
    extern unsigned char lbl_802C6280[];

    memset_like(lbl_803381B0 + 0xA70, 0, 0x51BA0);
    {
        extern void *memset_like();
        memset_like(lbl_802C6280, 0, 0x2964);
    }
    memset_like(*(void **)(lbl_803381B0 + 0x0), 0,
                *(unsigned int *)(lbl_803381B0 + 0x68));
    memset_like(*(void **)(lbl_803381B0 + 0x4), 0,
                *(unsigned int *)(lbl_803381B0 + 0x6C));
    memset_like(*(void **)(lbl_803381B0 + 0x8), 0,
                *(unsigned int *)(lbl_803381B0 + 0x70));
    memset_like(*(void **)(lbl_803381B0 + 0xC), 0,
                *(unsigned int *)(lbl_803381B0 + 0x74));
    memset_like(*(void **)(lbl_803381B0 + 0x10), 0,
                *(unsigned int *)(lbl_803381B0 + 0x78));
    memset_like(*(void **)(lbl_803381B0 + 0x14), 0,
                *(unsigned int *)(lbl_803381B0 + 0x7C));
    memset_like(*(void **)(lbl_803381B0 + 0x18), 0,
                *(unsigned int *)(lbl_803381B0 + 0x80));
    memset_like(*(void **)(lbl_803381B0 + 0x1C), 0,
                *(unsigned int *)(lbl_803381B0 + 0x84));
    memset_like(*(void **)(lbl_803381B0 + 0x20), 0,
                *(unsigned int *)(lbl_803381B0 + 0x88));
    memset_like(*(void **)(lbl_803381B0 + 0x24), 0,
                *(unsigned int *)(lbl_803381B0 + 0x8C));
    memset_like(*(void **)(lbl_803381B0 + 0x28), 0,
                *(unsigned int *)(lbl_803381B0 + 0x90));
    {
        extern void *memset_like();
        memset_like(lbl_803381B0 + 0x4C2E0, 0, 10);
    }
    memset_like(*(void **)(lbl_803381B0 + 0x2C), 0,
                *(unsigned int *)(lbl_803381B0 + 0x94));
    memset_like(*(void **)(lbl_803381B0 + 0x30), 0,
                *(unsigned int *)(lbl_803381B0 + 0x98));
}

void fn_800D9CDC(void)
{
    struct MainSubBlock;
    extern void fn_8019C444(void *);
    extern void fn_8019C5C0(void *);
    extern void fn_8019C7CC(void *);
    extern void fn_8019C964(void *);
    extern void fn_8019CAC0(void *);
    extern void fn_8019CBF4(void *);
    extern void fn_8019CCCC(void *);
    extern void fn_8019CE70(void *);
    extern void fn_8019CF9C(void *);
    extern void fn_8019C174(void *);
    extern void fn_8019C05C(void *);
    extern void fn_800E3064(struct MainSubBlock *);
    extern void fn_8019D1D4(void *);
    unsigned char *entry;

    for (entry = *(unsigned char **)(lbl_803381B0 + 0x0);
         entry < *(unsigned char **)(lbl_803381B0 + 0x0) +
                 *(unsigned int *)(lbl_803381B0 + 0x34) * 0xFA8;
         entry += 0xFA8) {
        fn_8019C444(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0x4);
         entry < *(unsigned char **)(lbl_803381B0 + 0x4) +
                 *(unsigned int *)(lbl_803381B0 + 0x38) * 0x1270;
         entry += 0x1270) {
        fn_8019C5C0(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0x8);
         entry < *(unsigned char **)(lbl_803381B0 + 0x8) +
                 *(unsigned int *)(lbl_803381B0 + 0x3C) * 0xA88;
         entry += 0xA88) {
        fn_8019C7CC(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0xC);
         entry < *(unsigned char **)(lbl_803381B0 + 0xC) +
                 *(unsigned int *)(lbl_803381B0 + 0x40) * 0x7C8;
         entry += 0x7C8) {
        fn_8019C964(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0x10);
         entry < *(unsigned char **)(lbl_803381B0 + 0x10) +
                 *(unsigned int *)(lbl_803381B0 + 0x44) * 0x388;
         entry += 0x388) {
        fn_8019CAC0(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0x14);
         entry < *(unsigned char **)(lbl_803381B0 + 0x14) +
                 *(unsigned int *)(lbl_803381B0 + 0x48) * 0x74;
         entry += 0x74) {
        fn_8019CBF4(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0x18);
         entry < *(unsigned char **)(lbl_803381B0 + 0x18) +
                 *(unsigned int *)(lbl_803381B0 + 0x4C) * 0x2C;
         entry += 0x2C) {
        fn_8019CCCC(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0x1C);
         entry < *(unsigned char **)(lbl_803381B0 + 0x1C) +
                 *(unsigned int *)(lbl_803381B0 + 0x50) * 0x54;
         entry += 0x54) {
        fn_8019CE70(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0x20);
         entry < *(unsigned char **)(lbl_803381B0 + 0x20) +
                 *(unsigned int *)(lbl_803381B0 + 0x54) * 0x208;
         entry += 0x208) {
        fn_8019CF9C(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0x24);
         entry < *(unsigned char **)(lbl_803381B0 + 0x24) +
                 *(unsigned int *)(lbl_803381B0 + 0x58) * 0x14C;
         entry += 0x14C) {
        fn_8019C174(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0x28);
         entry < *(unsigned char **)(lbl_803381B0 + 0x28) +
                 *(unsigned int *)(lbl_803381B0 + 0x5C) * 0x44;
         entry += 0x44) {
        fn_8019C05C(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0x2C);
         entry < *(unsigned char **)(lbl_803381B0 + 0x2C) +
                 *(unsigned int *)(lbl_803381B0 + 0x60) * 0x18;
         entry += 0x18) {
        fn_800E3064((struct MainSubBlock *)entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0x30);
         entry < *(unsigned char **)(lbl_803381B0 + 0x30) +
                 *(unsigned int *)(lbl_803381B0 + 0x64) * 0x120;
         entry += 0x120) {
        fn_8019D1D4(entry);
    }
}

void fn_800DA094(void)
{
    extern void *main_work_alloc(unsigned int size, char *name);
    extern char lbl_80201734[], lbl_8020173C[], lbl_80201744[], lbl_8020174C[];
    extern char lbl_80201758[], lbl_80201764[], lbl_80201770[], lbl_8020177C[];
    extern char lbl_8020178C[], lbl_80201798[], lbl_802017A4[], lbl_802017B0[];
    extern char lbl_802017BC[], lbl_802017C8[];
    struct StageWorkPools {
        void *pools[13];
        unsigned int counts[13];
        unsigned int sizes[13];
        void *textures[2];
    };

    ((struct StageWorkPools *)lbl_803381B0)->counts[0] = 0x4;
    ((struct StageWorkPools *)lbl_803381B0)->counts[1] = 0x38;
    ((struct StageWorkPools *)lbl_803381B0)->counts[2] = 0x38;
    ((struct StageWorkPools *)lbl_803381B0)->counts[3] = 0x1E0;
    ((struct StageWorkPools *)lbl_803381B0)->counts[4] = 0x140;
    ((struct StageWorkPools *)lbl_803381B0)->counts[5] = 0x40;
    ((struct StageWorkPools *)lbl_803381B0)->counts[6] = 0x1;
    ((struct StageWorkPools *)lbl_803381B0)->counts[7] = 0x38;
    ((struct StageWorkPools *)lbl_803381B0)->counts[8] = 0x20;
    ((struct StageWorkPools *)lbl_803381B0)->counts[9] = 0x348;
    ((struct StageWorkPools *)lbl_803381B0)->counts[10] = 0x348;
    ((struct StageWorkPools *)lbl_803381B0)->counts[11] = 0x80;
    ((struct StageWorkPools *)lbl_803381B0)->counts[12] = 0x10;
    ((struct StageWorkPools *)lbl_803381B0)->sizes[0] = 0x3EA0;
    ((struct StageWorkPools *)lbl_803381B0)->sizes[1] = 0x40880;
    ((struct StageWorkPools *)lbl_803381B0)->sizes[2] = 0x24DC0;
    ((struct StageWorkPools *)lbl_803381B0)->sizes[3] = 0xE9700;
    ((struct StageWorkPools *)lbl_803381B0)->sizes[4] = 0x46A00;
    ((struct StageWorkPools *)lbl_803381B0)->sizes[5] = 0x1D00;
    ((struct StageWorkPools *)lbl_803381B0)->sizes[6] = 0x40;
    ((struct StageWorkPools *)lbl_803381B0)->sizes[7] = 0x1260;
    ((struct StageWorkPools *)lbl_803381B0)->sizes[8] = 0x4100;
    ((struct StageWorkPools *)lbl_803381B0)->sizes[9] = 0x44160;
    ((struct StageWorkPools *)lbl_803381B0)->sizes[10] = 0xDF20;
    ((struct StageWorkPools *)lbl_803381B0)->sizes[11] = 0xC00;
    ((struct StageWorkPools *)lbl_803381B0)->sizes[12] = 0x1200;
    ((struct StageWorkPools *)lbl_803381B0)->pools[0] = main_work_alloc(
        ((struct StageWorkPools *)lbl_803381B0)->sizes[0], lbl_80201734);
    ((struct StageWorkPools *)lbl_803381B0)->pools[1] = main_work_alloc(
        ((struct StageWorkPools *)lbl_803381B0)->sizes[1], lbl_8020173C);
    ((struct StageWorkPools *)lbl_803381B0)->pools[2] = main_work_alloc(
        ((struct StageWorkPools *)lbl_803381B0)->sizes[2], lbl_80201744);
    ((struct StageWorkPools *)lbl_803381B0)->pools[3] = main_work_alloc(
        ((struct StageWorkPools *)lbl_803381B0)->sizes[3], lbl_8020174C);
    ((struct StageWorkPools *)lbl_803381B0)->pools[4] = main_work_alloc(
        ((struct StageWorkPools *)lbl_803381B0)->sizes[4], lbl_80201758);
    ((struct StageWorkPools *)lbl_803381B0)->pools[5] = main_work_alloc(
        ((struct StageWorkPools *)lbl_803381B0)->sizes[5], lbl_80201764);
    ((struct StageWorkPools *)lbl_803381B0)->pools[6] = main_work_alloc(
        ((struct StageWorkPools *)lbl_803381B0)->sizes[6], lbl_80201770);
    ((struct StageWorkPools *)lbl_803381B0)->pools[7] = main_work_alloc(
        ((struct StageWorkPools *)lbl_803381B0)->sizes[7], lbl_8020177C);
    ((struct StageWorkPools *)lbl_803381B0)->pools[8] = main_work_alloc(
        ((struct StageWorkPools *)lbl_803381B0)->sizes[8], lbl_8020178C);
    ((struct StageWorkPools *)lbl_803381B0)->pools[9] = main_work_alloc(
        ((struct StageWorkPools *)lbl_803381B0)->sizes[9], lbl_80201798);
    ((struct StageWorkPools *)lbl_803381B0)->pools[10] = main_work_alloc(
        ((struct StageWorkPools *)lbl_803381B0)->sizes[10], lbl_802017A4);
    ((struct StageWorkPools *)lbl_803381B0)->pools[11] = main_work_alloc(
        ((struct StageWorkPools *)lbl_803381B0)->sizes[11], lbl_802017B0);
    ((struct StageWorkPools *)lbl_803381B0)->pools[12] = main_work_alloc(
        ((struct StageWorkPools *)lbl_803381B0)->sizes[12], lbl_802017BC);
    ((struct StageWorkPools *)lbl_803381B0)->textures[0] = main_work_alloc(0x4000, lbl_802017C8);
    ((struct StageWorkPools *)lbl_803381B0)->textures[1] = main_work_alloc(0x20800, lbl_802017C8);
}

typedef struct StageTimerValues {
    float values[10];
} StageTimerValues;

extern const StageTimerValues lbl_802017D4;

void fn_800DA2FC(int index)
{
    StageTimerValues timers = lbl_802017D4;
    *(float *)(lbl_803381B0 + 0xB8) = timers.values[index];
}

void fn_800DA38C(void)
{
    unsigned char *context = lbl_803381B0;
    unsigned char *state = context + 0xC20;

    if (*(unsigned int *)(context + 0xA80) & 0x800)
        return;
    if (*(unsigned int *)(context + 0xA70) & 0x08000000)
        return;
    *(float *)(context + 0xB8) -= 1.0f;
    *(float *)(context + 0xC54) -= 1.0f;
    if (++*(unsigned int *)(state + 0x2C) >= 30000)
        *(unsigned int *)(state + 0x2C) = 30000;
}
