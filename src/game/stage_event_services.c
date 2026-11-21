#include "include_asm.h"

void fn_80188D68(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 2, 0);
}

void fn_80188D90(void *object)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020CCA0[];
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *actor = object;
    unsigned char *player = lbl_802C6280;

    switch (actor[0x92]) {
    case 0:
        if (*(float *)(player + 0x2D4) != *(float *)(player + 0x188))
            fn_800F93A4(player, 5, 0, 0, 10);
        else
            fn_800F93A4(player, 0x82, 0, 1, 15);
        actor[0x92]++;
        break;
    case 1:
        *(float *)(player + 0x7EC) += lbl_8020CCA0[0];
        if (*(float *)(player + 0x2D4) == *(float *)(player + 0x188)) {
            fn_800F93A4(player, 0x82, 0, 1, 5);
            fn_800FE8C0(actor, actor[0x90], ++actor[0x91]);
        }
        break;
    }
}

int fn_80188E78(void *object, int index)
{
    struct EventCamera {
        int type;
        float start[6];
        float end[6];
        float extent, distance, angle;
    };
    extern struct EventCamera lbl_802493AC[];
    extern int lbl_8024956C[];
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020CCA8[];
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_80005078(float, float, float, float, float, float);
    extern void *fn_8019D610(void *, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void fn_8019C7CC(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80192A6C(void);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *actor = object;
    unsigned char *player = lbl_802C6280;
    unsigned char *camera = *(unsigned char **)(lbl_803381B0 + 0x18);
    struct EventCamera *entry = &lbl_802493AC[index];
    unsigned char *first = *(unsigned char **)(actor + 0xD8);
    unsigned char *second = *(unsigned char **)(actor + 0xDC);
#define U(p, o) (*(unsigned int *)((p) + (o)))
#define F(p, o) (*(float *)((p) + (o)))
#define T (*(short *)(actor + 0xA2))
    switch (actor[0x92]) {
    case 0: {
        unsigned char *context;
        if (index != 6) {
            fn_8018A344(1, 3);
            fn_8009FEC0(0xDC, 4, 6);
            fn_8009FEC0(1, 4, 6);
            fn_8009FEC0(0x6E, 4, 6);
        }
        first = fn_800F47C8(-1, 0x40007, 0xDC, 0, 0.0f, 255,
            0.0f, 0.0f, 0.0f, 0x202, 0);
        *(unsigned char **)(actor + 0xD8) = first;
        if (entry->type) {
            fn_800050EC(0, 0, 0);
            if (entry->type == 1)
                fn_80004FF8(entry->start[0], entry->start[1], entry->start[2], entry->start[3], entry->start[4], entry->start[5]);
            else
                fn_80005078(entry->start[0], entry->start[1], entry->start[2], entry->start[3], entry->start[4], entry->start[5]);
            F(lbl_803381B0, 0x1AF8) = F(fn_8019D610(*(void **)(player + 0x84), 4), 0xA4);
        }
        F(player, 0x2EC) = F(player, 0x194) = entry->angle;
        fn_800F93A4(player, 0x82, 0, 1, 0);
        context = lbl_803381B0;
        U(player, 0x17C) &= ~0x01000000U;
        U(player, 0x17C) &= ~0x00400000U;
        U(player, 0x17C) |= 0x00800000U;
        U(player, 0x17C) &= ~0x00200000U;
        U(player, 0x17C) &= ~0x00080000U;
        U(player, 0x17C) |= 0x00100000U;
        U(first, 0x17C) &= ~0x08000000U;
        U(context, 0xA98) |= 0x100;
        T = 0;
        F(camera, 0x18) = entry->distance;
        if ((U(context, 0xC8C) & 0xFFFF0000U) == 0x20000U) {
            fn_8009FEC0(0x48, 3, 6);
            fn_8009FEC0(0x49, 3, 6);
        }
        if (lbl_8024956C[*(signed char *)(lbl_803381B0 + 0xC8C)] != -1)
            fn_8012A478();
        actor[0x92]++;
        break;
    }
    case 1:
        if (lbl_8024956C[*(signed char *)(lbl_803381B0 + 0xC8C)] != -1) {
            if (!fn_8012A4B0()) break;
            fn_8012A368(lbl_8024956C[*(signed char *)(lbl_803381B0 + 0xC8C)]);
        }
        actor[0x92]++;
        break;
    case 2:
        F(camera, 0x18) = entry->distance;
        if (entry->type) {
            fn_800050EC(0, 0, 0);
            if (entry->type == 1)
                fn_80004FF8(entry->start[0], entry->start[1], entry->start[2], entry->start[3], entry->start[4], entry->start[5]);
            else
                fn_80005078(entry->start[0], entry->start[1], entry->start[2], entry->start[3], entry->start[4], entry->start[5]);
            F(lbl_803381B0, 0x1AF8) = F(fn_8019D610(*(void **)(player + 0x84), 4), 0xA4);
        }
        if (++T > 5) actor[0x92]++;
        break;
    case 3:
        if (entry->type) {
            fn_800050EC(0, 0, 1);
            if (entry->type == 1)
                fn_80004FF8(entry->end[0], entry->end[1], entry->end[2], entry->end[3], entry->end[4], entry->end[5]);
            else
                fn_80005078(entry->end[0], entry->end[1], entry->end[2], entry->end[3], entry->end[4], entry->end[5]);
            {
                unsigned char *node = fn_8019D610(*(void **)(player + 0x84), 4);
                unsigned char *context = lbl_803381B0;
                F(context, 0x1AF8) = F(node, 0xA4);
                U(context, 0xA78) |= 0x08000000;
                F(context, 0x1BFC) = entry->extent;
                F(context, 0x1C00) = entry->extent;
            }
        }
        if (++T > 15) actor[0x92]++;
        break;
    case 4:
        U(lbl_803381B0, 0xA98) &= ~0x100U;
        *(void **)(actor + 0xDC) = 0;
        fn_8019C7CC(second);
        if (entry->type) {
            fn_800050EC(0, 0, 1);
            if (entry->type == 1)
                fn_80004FF8(entry->end[0], entry->end[1], entry->end[2], entry->end[3], entry->end[4], entry->end[5]);
            else
                fn_80005078(entry->end[0], entry->end[1], entry->end[2], entry->end[3], entry->end[4], entry->end[5]);
            {
                unsigned char *node = fn_8019D610(*(void **)(player + 0x84), 4);
                unsigned char *context = lbl_803381B0;
                F(context, 0x1AF8) = F(node, 0xA4);
                U(context, 0xA78) |= 0x08000000;
                F(context, 0x1BFC) = entry->extent;
                F(context, 0x1C00) = entry->extent;
            }
        }
        do {
            fn_800F93A4(player, 0x87, 0, 0, 0);
            fn_800E348C(first, 0, 0, 0, 0);
        } while (0);
        actor[0x92]++;
        break;
    case 5:
        if (entry->type)
            F(lbl_803381B0, 0x1AF8) = F(fn_8019D610(*(void **)(player + 0x84), 4), 0xA4);
        fn_800E36CC(first);
        if ((U(player, 0x174) & 0x10000) && (U(first, 0x174) & 0x10000)) {
            if (!*(void **)(actor + 0xDC)) {
                second = fn_800F47C8(-1, 7, 1, 1, 0.0f, 255,
                    0.0f, 0.0f, 0.0f, 0x202, player[0x794]);
                *(void **)(actor + 0xDC) = second;
                if (second) {
                    if (fn_80192A6C()) U(second, 0x8C) &= ~4U;
                    U(second, 0x8C) |= 0x10;
                    second[0x277] = 1;
                    fn_800EA618(second + 0x250, player, 4);
                }
            }
            T = 0;
            actor[0x92]++;
        }
        break;
    case 6:
        if (++T > 15) actor[0x92]++;
        break;
    case 7:
        if ((second[0x277] += 0x24) > 0xDB) {
            T = 0;
            actor[0x92]++;
        }
        break;
    case 8:
        if (++T > 5) return 1;
        break;
    }
    return 0;
#undef U
#undef F
#undef T
}

void fn_801894D8(int enabled)
{
    extern int fn_80192A6C(void);
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    unsigned char *player = lbl_802C6280;

    if (fn_80192A6C() || player[0x94] == 4) {
        *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x800U;
    } else if (enabled) {
        *(unsigned int *)(player + 0x17C) &= ~0x20000000U;
        *(unsigned int *)(player + 0x17C) |= 0x50000000U;
        *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x800U;
    } else {
        *(unsigned int *)(player + 0x17C) &= ~0x10000000U;
        *(unsigned int *)(player + 0x17C) |= 0x20000000U;
        *(unsigned int *)(player + 0x17C) &= ~0x40000000U;
        *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x800U;
    }
}

void fn_80189580(void *object, int flag, int variant)
{
    struct Context {
        unsigned char *player;
        unsigned char pad4[0xA80 - 4];
        unsigned int flagsA80;
        unsigned char padA84[8];
        unsigned int flagsA8C;
        unsigned char padA90[0xC5C - 0xA90];
        unsigned int bits[12];
        unsigned int mode;
    };
    struct Positions { float v[3][3]; };
    struct Angles { float v[3]; };
    extern const struct Positions lbl_8020CCAC;
    extern const struct Angles lbl_8020CCD0;
    extern const float lbl_8020CCDC[];
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_8009F65C(int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018B6EC(void *, int);
    extern void *fn_8009F844(int);
    extern void fn_8009FC80(void);
    extern void fn_8018A744(void *, int);
    extern void *fn_8009F8A4(int, int);
    extern void fn_8019CF9C(void *);
    unsigned char *player = lbl_802C6280;
    struct Positions positions = lbl_8020CCAC;
    struct Angles angles = lbl_8020CCD0;
    unsigned char *actor = object;
    int selected = 0;
    unsigned char *other;
    unsigned int mode;
    unsigned int player_flags;
    register unsigned char *context asm("r9");

    switch (actor[0x93]) {
    case 0:
        if (*(float *)(player + 0x2D4) != *(float *)(player + 0x188))
            fn_800F93A4(player, 5, 0, 0, 10);
        else
            fn_800F93A4(player, 0, 0, 1, 15);
        actor[0x93]++;
        break;
    case 1:
        *(float *)(player + 0x7EC) += lbl_8020CCDC[0];
        if (*(float *)(player + 0x2D4) == *(float *)(player + 0x188)) {
            fn_800F93A4(player, 0, 0, 1, 5);
            actor[0x93]++;
        }
        break;
    }
    switch (actor[0x92]) {
    case 0:
        fn_8018A344(1, 0);
        ((struct Context *)lbl_803381B0)->flagsA8C |= 0x02000000;
        fn_8009FEC0(6, 3, 6);
        *(int *)(actor + 0x198) = fn_800E28FC(0x04000000, 0, 255, 30, 0);
        context = lbl_803381B0;
        player_flags = *(unsigned int *)(player + 0x2C4);
        goto set_flags;
    case 1:
        if (fn_800E2A20(*(int *)(actor + 0x198))) {
            fn_8009F65C(1);
            fn_800E2A5C(*(int *)(actor + 0x198));
            ((struct Context *)lbl_803381B0)->flagsA80 |= 0x8000;
            other = fn_8009F3C4(-1, 0x8006B707, 6, variant, angles.v[variant], 255,
                positions.v[variant][0], positions.v[variant][1], positions.v[variant][2], 0x100211, 255, 0);
            if (other)
                fn_8018B6EC(other, 0);
            actor[0x92]++;
        }
        break;
    case 2:
        other = fn_8009F844(6);
        if (other && !(*(unsigned int *)(other + 0x790) & 0x10)) {
            if (flag != -1)
                ((struct Context *)lbl_803381B0)->bits[flag >> 5] |= 0x80000000U >> (flag & 31);
            ((struct Context *)lbl_803381B0)->flagsA80 &= ~0x8000U;
            ((struct Context *)lbl_803381B0)->flagsA80 &= ~0x80000U;
            *(int *)(actor + 0x198) = fn_800E28FC(0x04000000, 255, 0, 30, 0);
            fn_8009FC80();
            actor[0x92]++;
        }
        break;
    case 3:
        fn_8018A744(actor, 0);
        player_flags = *(unsigned int *)(player + 0x2C4);
        context = lbl_803381B0;
set_flags:
        *(unsigned int *)(player + 0x2C4) = player_flags | 0x40000;
        *(unsigned int *)(*(unsigned char **)context + 0x2C4) |= 0x40000;
        actor[0x92]++;
        break;
    case 4:
        if (fn_800E2A20(*(int *)(actor + 0x198))) {
            mode = ((struct Context *)lbl_803381B0)->mode & 0xFFFF0000U;
            if (mode == 0) selected = 0;
            if (mode == 0x10000) selected = 1;
            if (mode == 0x1000000) selected = 2;
            other = fn_8009F8A4(6, selected);
            if (other) {
                *(unsigned int *)(other + 0x2C4) &= ~0x40000U;
                *(unsigned int *)(other + 0x8C) &= ~0x80000000U;
            }
            *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
            *(unsigned int *)(*(unsigned char **)lbl_803381B0 + 0x2C4) &= ~0x40000U;
            fn_800E2A5C(*(int *)(actor + 0x198));
            fn_8019CF9C(actor);
        }
        break;
    }
}

void fn_8018996C(void *object, int index)
{
    extern int fn_800D8224(void *);
    extern unsigned char lbl_802230B8[][28][2];
    unsigned char *actor = object;
    unsigned char category = fn_800D8224(object);

    actor[0x2B4] = lbl_802230B8[category][index][0];
    actor[0x2AC] = lbl_802230B8[category][index][1];
    actor[0x2BF] = 1;
}

void fn_801899D0(void)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_8018996C(void *, int);
    unsigned char *state = lbl_802C6280;

    fn_8018996C(state, 11);
    state[0x2BF] = 0;
}

void fn_80189A10(void *object)
{
    struct State {
        unsigned char category;
        unsigned char pad1;
        short index;
        float timer;
        float interval;
    };
    struct Sequence {
        unsigned char (*entries)[2];
        short count;
        short pad6;
    };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern struct Sequence lbl_802495B4[];
    extern const float lbl_8020CCE0[];
    extern const float lbl_8020CCE4[];
    extern void fn_8018996C(void *, int);
    extern float fn_8019D6A4(void);
    struct State *state = object;

    unsigned char *player = lbl_802C6280;
    struct Sequence *sequence = &lbl_802495B4[state->category];

    state->timer -= *(float *)(lbl_803381B0 + 0x52484);
    if (state->timer < lbl_8020CCE0[0]) {
        if (++state->index >= sequence->count)
            state->index = 0;
        fn_8018996C(player, sequence->entries[state->index][1]);
        state->timer = fn_8019D6A4() * state->interval + state->interval * lbl_8020CCE4[0];
    }
}

void fn_80189AD4(void)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_8018996C(void *, int);
    unsigned char *state = lbl_802C6280;

    fn_8018996C(state, 14);
    state[0x2BF] = 0;
}

void fn_80189B14(void)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8018996C(void *, int);
    extern int fn_8019D630(void);
    unsigned char *player = lbl_802C6280;

    if (--*(int *)(lbl_803381B0 + 0x524AC) < 0) {
        fn_8018996C(player, 15);
        *(int *)(lbl_803381B0 + 0x524AC) = (unsigned char)(fn_8019D630() % 5U) + 3;
        fn_8018996C(player, 14);
        *(int *)(lbl_803381B0 + 0x524AC) = (unsigned char)(fn_8019D630() % 60U) + 10;
    }
}

void fn_80189BDC(void)
{
    extern int fn_8012A4B0(void);
    extern void fn_8012A260(int);
    extern unsigned char *lbl_803381B0;

    fn_8012A4B0();
    fn_8012A260(0);
    fn_8012A260(1);
    lbl_803381B0[0xC97] = 1;
    lbl_803381B0[0x159]++;
}

void fn_80189C28(unsigned char *data)
{
    struct Record { signed char bytes[0x208]; };
    struct Entry { unsigned int id, flags, data, value; };
    struct List { int count; struct Entry *entries; };
    struct Context {
        unsigned char pad0[0x20];
        struct Record *records;
        unsigned char pad24[0x30];
        int count;
    };
    extern unsigned char *lbl_803381B0;
    extern void *memset_like();
    extern void *fn_8019CEA4(void *);
    struct List *list = (struct List *)data;
    struct Record *record;
    struct Entry *entry;
    short i;

    memset_like(((struct Context *)lbl_803381B0)->records, 0, 0x4100);
    for (record = ((struct Context *)lbl_803381B0)->records;
         record < ((struct Context *)lbl_803381B0)->records + ((struct Context *)lbl_803381B0)->count;
         record++)
        record->bytes[0xCF] = -1;
    *(unsigned int *)(lbl_803381B0 + 0x104) &= ~0x8000U;
    entry = list->entries;
    for (i = 0; i < list->count; i++, entry++) {
        if (entry->flags & 0x20)
            *(unsigned int *)(lbl_803381B0 + 0xA70) |= 0x04000000;
        fn_8019CEA4(entry);
    }
}

void fn_80189D1C(int mode)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_80189EAC(void);
    extern void fn_801920F4(void);
    extern void fn_80189FC4(void);
    extern void fn_8018A190(void);
    extern void fn_80189D78(void);
    extern void fn_801123EC(void);

    if (mode == 1)
        return;
    if (*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x20)
        return;
    fn_80189EAC();
    fn_801920F4();
    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x200)
        fn_80189FC4();
    fn_8018A190();
    fn_80189D78();
    fn_801123EC();
}

void fn_80189D78(void)
{
    struct Record {
        unsigned char pad0[0x8C];
        unsigned int flags;
        unsigned char pad90[0x170];
        int id;
        unsigned int field204;
    };
    struct Context {
        unsigned char pad0[0x20];
        struct Record *records;
        unsigned char pad24[0x30];
        int count;
    };
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_802495CC[])(void *);
    struct Record *record;

    for (record = ((struct Context *)lbl_803381B0)->records;
         record < ((struct Context *)lbl_803381B0)->records + ((struct Context *)lbl_803381B0)->count;
         record++) {
        if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x04000000) {
            if ((record->flags & 0x23) == 0x23)
                lbl_802495CC[record->id](record);
        } else {
            if ((record->flags & 3) == 3)
                lbl_802495CC[record->id](record);
        }
    }
}

int fn_80189E50(int index, float *position)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800DE5C4(float *, void *, float *, float *, float *);
    unsigned char *record = *(unsigned char **)(lbl_803381B0 + 0x1DDC) + index * 0x60;

    int result;

    if (*(int *)record)
        result = fn_800DE5C4(position, *(void **)(record + 0x2C),
                          (float *)(record + 4), (float *)(record + 0x10),
                          (float *)(record + 0x1C));
    else
        result = 0;
    return result;
}

void fn_80189EAC(void)
{
    struct Record {
        unsigned int flags;
        float translation[3];
        float rotation[3];
        float bounds[3];
        unsigned char pad28[4];
        void *parent;
        unsigned char pad30[0x30];
    };
    struct Context {
        unsigned char pad0[0xAB0];
        unsigned int current[2];
        unsigned int previous[2];
        unsigned int blocked[2];
    };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern int fn_800DE5C4(float *, void *, float *, float *, float *);
    void *table;
    short count;
    struct Record *record;
    short i;
    unsigned char *player = lbl_802C6280;

    ((struct Context *)lbl_803381B0)->previous[0] = ((struct Context *)lbl_803381B0)->current[0];
    ((struct Context *)lbl_803381B0)->previous[1] = ((struct Context *)lbl_803381B0)->current[1];
    fn_800DDBAC(7, player, &table, &count);
    for (i = 0, record = table; record < (struct Record *)table + count; i++, record++) {
        if (record->flags & 1) {
            if (((struct Context *)lbl_803381B0)->blocked[i >> 5] & (0x80000000U >> (i & 31)))
                ((struct Context *)lbl_803381B0)->current[i >> 5] &= ~(0x80000000U >> (i & 31));
            else if (fn_800DE5C4((float *)(player + 0x19C), record->parent, record->translation, record->rotation, record->bounds))
                ((struct Context *)lbl_803381B0)->current[i >> 5] |= 0x80000000U >> (i & 31);
            else
                ((struct Context *)lbl_803381B0)->current[i >> 5] &= ~(0x80000000U >> (i & 31));
        }
    }
}

void fn_80189FC4(void)
{
    struct Record {
        unsigned int flags;
        float translation[3];
        float rotation[3];
        float bounds[3];
        unsigned char pad28[4];
        void *parent;
        unsigned char pad30[0x30];
    };
    struct Actor {
        unsigned char pad0[0x97];
        unsigned char state;
        unsigned char pad98[0xAE4];
        unsigned int current[2];
        unsigned int previous[2];
    };
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern int fn_800EA708(void **, int, int);
    extern int fn_800DE5C4(float *, void *, float *, float *, float *);
    void *objects[256];
    void *table;
    short available;
    int count;
    short i, j;
    struct Actor *actor;
    struct Record *record;
    unsigned int *bits;
    unsigned int current0, current1;

    fn_800DDBAC(7, 0, &table, &available);
    count = fn_800EA708(objects, 3, 0x80);
    for (i = 0; i < count; i++) {
        actor = objects[i];
        if (actor->state == 1 || actor->state == 3) {
            bits = actor->current;
            current0 = bits[0];
            current1 = bits[1];
            actor->previous[0] = current0;
            actor->previous[1] = current1;

            for (j = 0, record = table; record < (struct Record *)table + available; j++, record++) {
                if (record->flags & 1) {
                    if (fn_800DE5C4((float *)((unsigned char *)actor + 0x19C), record->parent,
                                   record->translation, record->rotation, record->bounds))
                        actor->current[j >> 5] |= 0x80000000U >> (j & 31);
                    else
                        actor->current[j >> 5] &= ~(0x80000000U >> (j & 31));
                }
            }
        }
    }
}

int fn_8018A114(float *position, int index)
{
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern int fn_800DE5C4(float *, void *, float *, float *, float *);
    short count;
    void *table;
    unsigned char *record;
    int result;

    fn_800DDBAC(7, 0, &table, &count);
    record = (unsigned char *)table + index * 0x60;
    if (!(*(unsigned int *)record & 1))
        result = 0;
    else
        result = (unsigned char)fn_800DE5C4(position, *(void **)(record + 0x2C),
                                       (float *)(record + 4), (float *)(record + 0x10),
                                       (float *)(record + 0x1C));
    return result;
}

void fn_8018A190(void)
{
    struct Record {
        unsigned char pad0[0x8C];
        unsigned int flags;
        unsigned char pad90[0x3F];
        signed char condition;
        unsigned char padD0[0x138];
    };
    struct Context {
        unsigned char pad0[0x20];
        struct Record *records;
        unsigned char pad24[0x30];
        int count;
        unsigned char pad58[0xA58];
        unsigned int conditions[4];
    };
    extern unsigned char *lbl_803381B0;
    struct Record *record;

    for (record = ((struct Context *)lbl_803381B0)->records;
         record < ((struct Context *)lbl_803381B0)->records + ((struct Context *)lbl_803381B0)->count;
         record++) {
        if (record->condition != -1 &&
            (((struct Context *)lbl_803381B0)->conditions[record->condition >> 5] &
             (0x80000000U >> (record->condition & 31))))
            record->flags = 3;
    }
}

void fn_8018A220(int stage, int entry, int has_position, float x, float y, float z)
{
    extern unsigned int lbl_803381B4;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8012A260(int);
    extern void fn_800E3330(int);
    extern int fn_800E2A20(unsigned int);
    unsigned char *player = lbl_802C6280;
    unsigned int *flags = &lbl_803381B4;

    player[0x90] = 6;
    *flags |= 0x400;
    *(unsigned int *)(player + 0x7A8) |= 0x20;
    *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02000000;
    lbl_803381B0[0x1DF3] = fn_800E28FC(1, 0, 255, 20, 0);
    fn_8012A260(0);
    while (!fn_800E2A20(lbl_803381B0[0x1DF3]))
        fn_800E3330(1);
    lbl_803381B0[0xC97] = 1;
    lbl_803381B0[0x158] = stage;
    lbl_803381B0[0x159] = entry;
    if (stage != 8) {
        if (has_position) {
            unsigned char *state = lbl_803381B0;
            *(float *)(state + 0x14C) = x;
            *(float *)(state + 0x150) = y;
            *(float *)(state + 0x154) = z;
            state[0x15C] = 1;
        } else {
            lbl_803381B0[0x15C] = 0;
        }
    }
}

void fn_8018A344(int mode, int transition)
{
    struct Context {
        unsigned char pad0[0xE0];
        short fieldE0, fieldE2, fieldE4, fieldE6;
        unsigned char padE8[0xC];
        unsigned int flagsF4;
        unsigned char padF8[0x978];
        unsigned int flagsA70, flagsA74;
        unsigned char padA78[8];
        unsigned int flagsA80;
        unsigned char padA84[0x208];
        unsigned int modeC8C;
        unsigned char padC90[0x126C];
        short field1EFC;
    };
    struct PlayerFlags { unsigned char pad[0x7A8]; unsigned int flags; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned int lbl_8026E940[];
    extern void fn_801D03F4(int, int);
    extern void fn_800D7464(void);
    extern void fn_800FC5E0(int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80003480(void);
    extern void fn_800E0744(int);
    extern void fn_801A936C(void);
    extern void fn_80003568(void);
    extern int fn_801208B0(int);
    extern void fn_800FD890(void *);
    extern void fn_8018DD1C(void *);
    extern int fn_800F93F8(int);
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8010F614(void *, int, int, int);
    extern void fn_801899D0(void);
    extern void fn_8018A634(void *, int);
    extern void fn_8009FC80(void);
    extern void fn_8009FF1C(void);
    extern void fn_800A0094(int, unsigned int);
    unsigned char *player = lbl_802C6280;
    unsigned int *input = lbl_8026E940;
    unsigned char *effect;

    *(int *)(lbl_803381B0 + 0x5242C) = 0;
    fn_801D03F4(0, 0);
    fn_800D7464();
    fn_800FC5E0(1);
    ((struct Context *)lbl_803381B0)->flagsA70 |= 0x08000000;
    if (!(((struct Context *)lbl_803381B0)->flagsA70 & 0x40)) {
        fn_800050EC(0, 3, 1);
        fn_80003480();
    }
    fn_800E0744(0);
    fn_801A936C();
    fn_80003568();
    *(int *)(player + 0x110C) = 0;
    fn_801208B0(*(int *)(player + 0x7FC));
    *(int *)(player + 0x7FC) = 0;
    fn_800FD890(player);
    fn_8018DD1C(player);
    if (player[0x830] == 0x80) {
        ((struct Context *)lbl_803381B0)->flagsA74 |= 0x00800000;
        ((struct Context *)lbl_803381B0)->field1EFC = *(short *)(player + 0x111A);
    }
    if (!(((struct Context *)lbl_803381B0)->flagsA70 & 0x4000)) {
        ((struct Context *)lbl_803381B0)->fieldE0 = ((struct Context *)lbl_803381B0)->fieldE2;
        if (((struct Context *)lbl_803381B0)->fieldE2 + *(short *)(player + 0x112A) >= 1500)
            *(short *)(player + 0x112A) = 1500 - ((struct Context *)lbl_803381B0)->fieldE2;
        if (*(short *)(player + 0x112A) < 0)
            *(short *)(player + 0x112A) = 0;
    }
    if (((struct Context *)lbl_803381B0)->fieldE4 <= 0 && (((struct Context *)lbl_803381B0)->flagsF4 & 0x4000)) {
        ((struct Context *)lbl_803381B0)->flagsF4 &= ~0x4000U;
        if (((struct Context *)lbl_803381B0)->fieldE4 < 0)
            ((struct Context *)lbl_803381B0)->fieldE4 = 0;
        while (((struct Context *)lbl_803381B0)->fieldE4 < ((struct Context *)lbl_803381B0)->fieldE6)
            fn_800F93F8(1);
        effect = *(unsigned char **)(player + 0x108C);
        if (effect && fn_800C3358(effect, 0x4B)) {
            effect[0xC9] = 1;
            effect[0xA4] = 1;
        }
        *(void **)(player + 0x108C) = 0;
    }
    if ((((struct Context *)lbl_803381B0)->modeC8C & 0xFFFF0000U) != 0x02000000)
        fn_8010F614(player, 0, 0, 0);
    fn_801899D0();
    if (mode == 2)
        fn_8018A634(player, 2);
    if (mode == 1)
        fn_8018A634(player, 1);
    if (mode == 3) {
        ((struct PlayerFlags *)lbl_802C6280)->flags |= 0x20;
        ((struct Context *)lbl_803381B0)->flagsA80 |= 0x02000000;
    }
    fn_8009FC80();
    fn_8009FF1C();
    if (transition == 3) {
        ((struct Context *)lbl_803381B0)->flagsA70 |= 0x88;
        fn_800A0094(14, 6);
    }
    input[5] &= ~0x60U;
    input[4] &= ~0x60U;
    input[7] &= ~0x60U;
    input[8] &= ~0x60U;
    input[6] &= ~0x60U;
    {
        unsigned int masked5 = input[5] & ~0x200U;
        unsigned int masked4 = input[4] & ~0x200U;
        unsigned int masked7 = input[7] & ~0x200U;
        unsigned int masked8 = input[8] & ~0x200U;
        unsigned int masked6 = input[6] & ~0x200U;
        input[6] = masked6;
        input[5] = masked5;
        input[4] = masked4;
        input[7] = masked7;
        input[8] = masked8;
    }
    ((unsigned char *)input)[4] = 0;
    ((unsigned char *)input)[7] = 0;
    ((unsigned char *)input)[3] = 0;
    ((unsigned char *)input)[5] = 0;
    lbl_803381B0[0x5244E] = 0;
}

void fn_8018A634(void *object, int mode)
{
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *actor = object;

    if (mode == 1)
        fn_800FE8D8(actor, 6, 0, 0, 0);
    actor[0x830] = 0xFF;
    *(unsigned int *)(actor + 0x8C) |= 0x00800000;
    *(unsigned int *)(actor + 0x7A8) &= ~1U;
    actor[0x2BF] = 0;
}

void fn_8018A6A0(void *object, int mode, float x, float y, float z, float angle, float scale)
{
    extern void fn_8018A634(void *, int);
    unsigned char *actor = object;

    fn_8018A634(actor, mode);
    *(float *)(actor + 0x60) = x;
    *(float *)(actor + 0x68) = z;
    *(float *)(actor + 0x70) = angle;
    *(float *)(actor + 0x2D4) = *(float *)(actor + 0x64) = y;
    *(unsigned int *)(actor + 0x8C) = (*(unsigned int *)(actor + 0x8C) & ~0x40000U) | 0x40;
    *(unsigned int *)(actor + 0x7A8) |= 0x20;
    *(float *)(actor + 0x80) = scale;
    *(float *)(actor + 0x7C) = scale;
    *(float *)(actor + 0x78) = scale;
}

void fn_8018A744(void *event, int flags)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020CCF0[], lbl_8020CCF4[];
    extern void fn_8018AA64(void *, int);
    extern void fn_8018996C(void *, int);
    extern void *fn_8019D610(void *, int);
    extern void fn_801921D0(void);
    extern void fn_800C562C(void);
    extern void fn_8019CAC0(void *);
    extern void fn_8012A620(void);
    extern void fn_800FC5E0(int);
    extern void fn_8009FC80(void);
    extern void fn_8009FF1C(void);
    extern void fn_800E0744(int);
    extern void fn_8018A990(int);
    extern void fn_800D8618(void);
    unsigned char *player = lbl_802C6280;
    unsigned int *state = (unsigned int *)(lbl_803381B0 + 0xDF20);
    unsigned char *context;
    unsigned char *cleanup;
    unsigned char *final;
    int mode;

    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x8000)
        return;
    fn_8018AA64(player, player[0x90] == 6);
    fn_8018996C(player, 11);
    context = lbl_803381B0;
    *(unsigned int *)(player + 0x168) = *(unsigned int *)(*(unsigned char **)(context + 0x5AC) + 0xC);
    *(unsigned int *)(context + 0xA80) &= ~0x80000U;
    *(unsigned int *)(context + 0xA80) &= ~0x2000000U;
    if (*(unsigned int *)(context + 0xA74) & 0x800000) {
        float timer = (float)*(short *)(context + 0x1EFC) + lbl_8020CCF0[0];
        *(unsigned int *)(player + 0x7A8) |= 0x10000000;
        *(short *)(player + 0x111A) = timer;
    }
    if (lbl_803381B0[0xC8C] != 2 && lbl_803381B0[0xC8D] == 0) {
        if (*(int *)(player + 0x17C) < 0) {
            *(unsigned int *)(player + 0x17C) &= ~0xC00000U;
            *(unsigned int *)(player + 0x17C) |= 0x1200000;
            *(unsigned int *)(player + 0x17C) &= ~0x180000U;
        } else {
            *(unsigned int *)(player + 0x17C) |= 0x10000;
            *(unsigned int *)(player + 0x17C) &= ~0xC000U;
            *(unsigned int *)(player + 0x17C) |= 0x2000;
            *(unsigned int *)(player + 0x17C) &= ~0x1800U;
        }
    }
    *(unsigned char **)(player + 0x2CC) = (unsigned char *)fn_8019D610(*(void **)(player + 0x84), 0) + 0xA0;
    fn_801921D0();
    fn_800C562C();
    fn_8019CAC0(*(void **)(lbl_803381B0 + 0x52488));
    *(void **)(lbl_803381B0 + 0x52488) = 0;
    if (!(flags & 4))
        fn_8012A620();
    cleanup = lbl_803381B0;
    *(unsigned int *)(cleanup + 0xA80) &= 0xFE183DBF;
    *(unsigned int *)(cleanup + 0xA70) &= 0xF7F7D753;
    *(unsigned int *)(cleanup + 0xA74) &= 0x3D7FFFFF;
    fn_800FC5E0(0);
    final = lbl_803381B0;
    *(unsigned int *)(final + 0xA98) &= ~0x100U;
    *(unsigned int *)(final + 0xA98) &= ~0xC00000U;
    *state &= ~1U;
    *(float *)(final + 0x52478) = lbl_8020CCF4[0];
    *(unsigned int *)(final + 0xA8C) &= ~0x2000000U;
    *(unsigned int *)(final + 0xA8C) &= ~0x10000U;
    *(unsigned int *)(final + 0xAA4) &= ~0x40000000U;
    fn_8009FC80();
    fn_8009FF1C();
    fn_800E0744(0);
    mode = 0;
    if (flags & 1)
        mode = 1;
    if (flags & 2)
        mode = 2;
    fn_8018A990(mode);
    fn_800D8618();
}

void fn_8018A990(int mode)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020CCF8[];
    extern void fn_800037C8(void);
    extern void fn_80003B90(void);
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern void fn_80003FEC(void);
    extern void fn_80005108(int, int);
    unsigned char *state;

    if (mode == 2)
        return;
    state = lbl_803381B0;
    *(unsigned int *)(state + 0xA70) &= ~0x40U;
    *(unsigned int *)(state + 0xA78) &= 0xE5BFFFFFU;
    *(float *)(state + 0x1BFC) = lbl_8020CCF8[0];
    *(float *)(state + 0x1C00) = lbl_8020CCF8[0];
    fn_800037C8();
    fn_80003B90();
    *(unsigned int *)(lbl_803381B0 + 0xA78) |= 0x10000;
    fn_80003480();
    if (mode == 0)
        fn_800050EC(0, 2, 0);
    else if (mode == 1)
        fn_800050EC(0, 2, 1);
    fn_80003FEC();
    fn_80005108(0, 1);
    *(unsigned int *)(lbl_803381B0 + 0xA78) &= ~0x10000U;
}

void fn_8018AA64(void *object, int mode)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020CCFC[];
    extern const float lbl_8020CD00[];
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *actor = object;

    if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x8000) && actor[0x97] == 1)
        return;
    *(unsigned int *)(actor + 0x8C) = (*(unsigned int *)(actor + 0x8C) | 0x4B006) & ~0x00800000U;
    *(unsigned int *)(actor + 0x7A8) = (*(unsigned int *)(actor + 0x7A8) | 1) & ~0x30U;
    *(unsigned int *)(actor + 0x178) &= ~0x02000000U;
    *(float *)(actor + 0x190) = lbl_8020CCFC[0];
    actor[0x830] = 0;
    *(float *)(actor + 0x104) = lbl_8020CD00[0];
    *(short *)(actor + 0x2C8) = 0;
    *(unsigned int *)(actor + 0x2C4) &= ~0x40000U;
    if (mode == 1)
        fn_800FE8D8(actor, 1, 0, 0, 0);
    if (mode == 2)
        fn_800FE8D8(actor, 3, 0, 0, 0);
}

void fn_8018AB50(void *object, int mode, float x, float y, float z)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020CD04[];
    extern void fn_8018AA64(void *, int);
    extern void fn_80006A60(int, float, float *, float *, float *);
    unsigned char *actor = object;
    float position[4], rotation[4], direction[4];

    if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x8000) && actor[0x97] == 1)
        return;
    fn_8018AA64(actor, mode);
    *(float *)(actor + 0x64) = x;
    *(float *)(actor + 0x1F4) = x;
    *(float *)(actor + 0x188) = x;
    *(float *)(actor + 0x1A0) = x;
    *(float *)(actor + 0x2D4) = x;
    *(float *)(actor + 0x68) = y;
    *(float *)(actor + 0x1F8) = y;
    *(float *)(actor + 0x18C) = y;
    *(float *)(actor + 0x1A4) = y;
    *(float *)(actor + 0x70) = z;
    *(float *)(actor + 0x200) = z;
    *(float *)(actor + 0x194) = z;
    *(float *)(actor + 0x1AC) = z;
    *(float *)(actor + 0x60) = lbl_8020CD04[0];
    *(float *)(actor + 0x1F0) = lbl_8020CD04[0];
    *(float *)(actor + 0x184) = lbl_8020CD04[0];
    *(float *)(actor + 0x19C) = lbl_8020CD04[0];
    *(float *)(actor + 0x6C) = lbl_8020CD04[0];
    *(float *)(actor + 0x1FC) = lbl_8020CD04[0];
    *(float *)(actor + 0x190) = lbl_8020CD04[0];
    *(float *)(actor + 0x1A8) = lbl_8020CD04[0];
    *(float *)(actor + 0x74) = lbl_8020CD04[0];
    *(float *)(actor + 0x204) = lbl_8020CD04[0];
    *(float *)(actor + 0x198) = lbl_8020CD04[0];
    *(float *)(actor + 0x1B0) = lbl_8020CD04[0];
    fn_80006A60((signed char)actor[0x794], y, position, rotation, direction);
    *(float *)(actor + 0x214) = rotation[1];
}

int fn_8018AC50(void *object, void *position, void *rotation)
{
    struct Vector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned int lbl_8026E954[];
    extern int lbl_8026E958[];
    extern void fn_800E2A84(void);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned char *actor = object;
    unsigned char *player = lbl_802C6280;
    unsigned int buttons;
    int pressed = 0;

    if (*(unsigned int *)(lbl_803381B0 + 0x574) & 0x10)
        buttons = lbl_8026E954[0];
    else
        buttons = lbl_8026E958[0];
    if (buttons & 0x10)
        pressed = 1;
    if (actor[0x90] && pressed) {
        fn_800E2A84();
        fn_800E28FC(0x14000000, 255, 0, 20, 0);
        if (position) {
            *(struct Vector *)(player + 0x60) = *(struct Vector *)position;
            *(struct Vector *)(player + 0x1F0) = *(struct Vector *)(player + 0x60);
            *(struct Vector *)(player + 0x184) = *(struct Vector *)(player + 0x1F0);
            *(float *)(player + 0x2D4) = *(float *)(player + 0x188);
        }
        if (rotation) {
            *(struct Vector *)(player + 0x6C) = *(struct Vector *)rotation;
            *(struct Vector *)(player + 0x1FC) = *(struct Vector *)(player + 0x6C);
            *(struct Vector *)(player + 0x190) = *(struct Vector *)(player + 0x1FC);
            *(float *)(player + 0x2EC) = *(float *)(player + 0x194);
        }
        *(unsigned int *)(lbl_803381B0 + 0xA70) |= 4;
        return 1;
    }
    return 0;
}

int fn_8018ADAC(void *object, int state)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_8026E954[];
    extern int lbl_8026E958[];
    extern void fn_801A936C(void);
    extern void fn_800E2A84(void);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8012A620(void);
    unsigned char *actor = object;
    unsigned int buttons;
    int pressed = 0;

    if (*(unsigned int *)(lbl_803381B0 + 0x574) & 0x10)
        buttons = lbl_8026E954[0];
    else
        buttons = lbl_8026E958[0];
    if (buttons & 0x10)
        pressed = 1;
    if (actor[0x90] > state && actor[0x90] < 100 && pressed) {
        fn_801A936C();
        fn_800E2A84();
        *(int *)(actor + 0x198) = fn_800E28FC(0x44000000, 255, 255, 20, 0);
        fn_8012A620();
        *(unsigned int *)(lbl_803381B0 + 0xA70) |= 4;
        actor[0x90] = 100;
        actor[0x91] = 0;
        actor[0x92] = 0;
        actor[0x93] = 0;
        return 1;
    }
    return 0;
}

int fn_8018AE80(void *object, int state, int substate)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_8026E954[];
    extern int lbl_8026E958[];
    extern void fn_801A936C(void);
    extern void fn_800E2A84(void);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8012A620(void);
    unsigned char *actor = object;
    unsigned int buttons;
    int pressed = 0;

    if (*(unsigned int *)(lbl_803381B0 + 0x574) & 0x10)
        buttons = lbl_8026E954[0];
    else
        buttons = lbl_8026E958[0];
    if (buttons & 0x10)
        pressed = 1;
    if ((actor[0x91] > state + 1 || (actor[0x91] > state && actor[0x92] > substate)) && actor[0x91] < 100 && pressed) {
        fn_801A936C();
        fn_800E2A84();
        *(int *)(actor + 0x198) = fn_800E28FC(0x44000000, 255, 255, 20, 0);
        fn_8012A620();
        *(unsigned int *)(lbl_803381B0 + 0xA70) |= 4;
        actor[0x91] = 100;
        actor[0x92] = 0;
        actor[0x93] = 0;
    }
    return 1;
}

int fn_8018AF60(void *object, int flags)
{
    extern int fn_8012A4B0(void);
    extern void fn_800E2A5C(int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned char *actor = object;

    if (!(flags & 4) && !fn_8012A4B0())
        return 1;
    if (*(int *)(actor + 0x198))
        fn_800E2A5C(*(int *)(actor + 0x198));
    *(int *)(actor + 0x198) = 0;
    if (!(flags & 8))
        fn_800E28FC(0x14000000, 255, 0, 20, 0);
    return 0;
}

int fn_8018AFE0(void *object)
{
    unsigned char *actor = object;

    if (actor[0x97] == 3 && *(int *)(actor + 0x7A8) < 0)
        return 0;
    if (*(unsigned int *)(actor + 0x790) & 0x01000000) {
        if (*(unsigned int *)(actor + 0x8C) & 0x80)
            return 1;
    }
    return 0;
}

void fn_8018B024(void)
{
    struct Enemy {
        unsigned char pad0[0x8C];
        unsigned int flags;
        unsigned char pad90[0xE4];
        unsigned int flags174;
        unsigned char pad178[0xD8];
        void *owner;
        unsigned char pad254[0x7C];
        unsigned int condition;
        unsigned char pad2D4[0x4BC];
        unsigned int flags790;
        unsigned char pad794[0x14];
        unsigned int flags7A8;
        unsigned char pad7AC[0xAC4];
    };
    struct Object {
        unsigned char pad0[0x8C];
        unsigned int flags;
        unsigned char pad90[0xE4];
        unsigned int flags174;
        unsigned char pad178[0xD8];
        void *owner;
        unsigned char pad254[0x7C];
        unsigned int condition;
        unsigned char pad2D4[0x7B4];
    };
    struct Context {
        unsigned char pad0[4];
        struct Enemy *enemies;
        struct Object *objects;
        unsigned char padC[0x2C];
        int enemyCount;
        int objectCount;
        unsigned char pad40[0xAB0];
        unsigned int conditions[0];
    };
    extern unsigned char *lbl_803381B0;
    extern void fn_8019C7CC(void *);
    struct Enemy *enemy;
    struct Object *object;

    for (enemy = ((struct Context *)lbl_803381B0)->enemies;
         enemy < ((struct Context *)lbl_803381B0)->enemies + ((struct Context *)lbl_803381B0)->enemyCount;
         enemy++) {
        if ((enemy->flags & 1) && enemy->condition != 255 &&
            (((struct Context *)lbl_803381B0)->conditions[enemy->condition >> 5] & (0x80000000U >> (enemy->condition & 31))) &&
            !(enemy->flags790 & 0x4000) && !enemy->owner) {
            enemy->flags7A8 |= 0x80000000U;
            enemy->flags174 |= 0x00400000;
        }
    }
    for (object = ((struct Context *)lbl_803381B0)->objects;
         object < ((struct Context *)lbl_803381B0)->objects + ((struct Context *)lbl_803381B0)->objectCount;
         object++) {
        if ((object->flags & 1) &&
            (((struct Context *)lbl_803381B0)->conditions[object->condition >> 5] & (0x80000000U >> (object->condition & 31))) &&
            !object->owner) {
            object->flags174 |= 0x00400000;
            fn_8019C7CC(object);
        }
    }
}

void fn_8018B180(unsigned int mask, int enabled)
{
    extern unsigned char *lbl_803381B0;
    struct Context {
        unsigned char padding[0xAF0];
        unsigned int flags[1];
    };
    struct Context *context;
    signed char i;
    unsigned int bit;

    if (mask == 0xFF)
        return;
    context = (struct Context *)lbl_803381B0;
    for (i = 0; i < 32; i++) {
        bit = 1U << i;
        if (mask & bit) {
            if (enabled)
                context->flags[i >> 5] |= 0x80000000U >> (i & 31);
            else
                context->flags[i >> 5] &= ~(0x80000000U >> (i & 31));
        }
    }
}

void fn_8018B200(void)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020CD08[];
    unsigned char *player = lbl_802C6280;
    unsigned int mode;
    unsigned char *context = lbl_803381B0;

    *(unsigned int *)(context + 0xA88) = 0;
    mode = *(unsigned int *)(context + 0xA70) & 0x08010000;
    if (mode == 0x08000000) {
        *(unsigned int *)(context + 0xA98) &= ~0x01C00000U;
        *(float *)(context + 0x52478) = lbl_8020CD08[0];
        if (!(*(unsigned int *)(context + 0xA8C) & 0x20000)) {
            context[0x5244E] = 0;
            lbl_803381B0[0x5244D] = 1;
        }
    } else if (mode == 0x10000) {
        *(unsigned int *)(player + 0x7A8) |= 1;
    }
    {
        unsigned char *state = lbl_803381B0;
        if (*(unsigned int *)(state + 0xA70) & 0x08000000) {
            *(unsigned int *)(state + 0xA70) |= 0x10000;
            if (*(unsigned int *)(state + 0xA70) & 0x10)
                *(unsigned int *)(player + 0x178) |= 0x10000;
            else
                *(unsigned int *)(player + 0x178) &= ~0x10000U;
        } else {
            *(unsigned int *)(state + 0xA70) &= ~0x10000U;
        }
    }
    if (*(unsigned int *)(lbl_803381B0 + 0x104) & 0x8000)
        *(unsigned int *)(lbl_803381B0 + 0xA88) |= 0xC0000000U;
}

void fn_8018B2E8(int code, int duration)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_803381B8;
    extern void fn_8019CAC0(void *);
    extern void *fn_800C5228(int, int, float *, int);
    struct Position { float x, y, z; };
    extern const struct Position lbl_8020CD0C;
    struct Position position = lbl_8020CD0C;
    unsigned char *effect;

    if (!lbl_803381B8 && !lbl_803381B0[0x160])
        return;
    if (*(unsigned int *)(lbl_803381B0 + 0x574) & 0x100000)
        return;
    effect = *(unsigned char **)(lbl_803381B0 + 0x52488);
    if (effect && (unsigned int)(*(unsigned short *)(effect + 0x222) - 0x400) <= 0x8F)
        fn_8019CAC0(effect);
    effect = fn_800C5228(code, 0, (float *)&position, 3);
    if (effect) {
        unsigned char *context = lbl_803381B0;
        *(float *)(effect + 0x228) = duration;
        *(unsigned char **)(context + 0x52488) = effect;
        *(unsigned int *)(effect + 0x22C) |= 0x40000;
    }
}

void fn_8018B3E4(int code, int duration, int x, int y)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CAC0(void *);
    extern void *fn_800C5228(int, int, float *, int);
    struct Position { float x, y, z; };
    extern const struct Position lbl_8020CD20;
    struct Position position = lbl_8020CD20;
    unsigned char *effect;

    if (*(unsigned int *)(lbl_803381B0 + 0x574) & 0x100000)
        return;
    position.x += x;
    position.y += y;
    fn_8019CAC0(*(void **)(lbl_803381B0 + 0x52488));
    effect = fn_800C5228(code, 0, (float *)&position, 3);
    if (effect) {
        unsigned char *context = lbl_803381B0;
        *(float *)(effect + 0x228) = duration;
        *(unsigned char **)(context + 0x52488) = effect;
        *(unsigned int *)(effect + 0x22C) |= 0x40000;
    }
}

void fn_8018B500(int id, int mode, int enabled)
{
    struct Record {
        unsigned char pad0[0x8C];
        unsigned int flags;
        unsigned char pad90[0x170];
        int id;
        unsigned int field204;
    };
    struct Context {
        unsigned char pad0[0x20];
        struct Record *records;
        unsigned char pad24[0x30];
        int count;
    };
    extern unsigned char *lbl_803381B0;
    struct Record *record;

    for (record = ((struct Context *)lbl_803381B0)->records;
         record < ((struct Context *)lbl_803381B0)->records + ((struct Context *)lbl_803381B0)->count;
         record++) {
        if (record->id == id) {
            if (enabled)
                record->flags |= 3;
            else
                record->flags &= ~3U;
        }
    }
}

int fn_8018B57C(void *object, int mode)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8010F614(void *, int, int, int);
    unsigned char *actor = object;

    if (actor[0x94] == 4)
        return 0;
    if (*(short *)(lbl_803381B0 + 0xE0) > 499 && !actor[0x10E4]) {
        actor[0x10E4] = 1;
        if (actor[0x95] != 2)
            fn_8010F614(actor, 0, 0, 0);
        *(unsigned int *)(lbl_803381B0 + 0xA98) &= ~0x8000U;
        actor[0x10E9] = 1;
        return 1;
    } else if (*(short *)(lbl_803381B0 + 0xE0) <= 0 && actor[0x10E4]) {
        actor[0x10E4] = 0;
        if (actor[0x95] != 2)
            fn_8010F614(actor, 0, 0, 0);
        *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x8000U;
        actor[0x10E9] = 0;
        return 1;
    }
    return 0;
}

int fn_8018B66C(int character)
{
    extern unsigned char *lbl_803381B0;

    switch (character) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xD4) & 0x10000)
            return 1;
        break;
    case 6:
        if (*(unsigned int *)(lbl_803381B0 + 0xD4) & 0x20000)
            return 1;
        break;
    case 7:
        if (*(unsigned int *)(lbl_803381B0 + 0xD4) & 0x80000)
            return 1;
        break;
    case 8:
        if (*(unsigned int *)(lbl_803381B0 + 0xD4) & 0x40000)
            return 1;
        break;
    }
    return 0;
}

void fn_8018B6EC(void *object, int index)
{
    extern unsigned char lbl_80249A44[][0x28];
    extern int fn_8019D630(void);
    extern const float lbl_8020CD38[];
    extern const float lbl_8020CD3C[];
    extern const float lbl_8020CD40[];
    unsigned char *actor = object;
    unsigned char *entry = lbl_80249A44[index];

    if (*(unsigned int *)(actor + 0x790) & 0x10) {
        actor[0x105E] = index;
        *(float *)(actor + 0x184) += *(float *)(entry + 4);
        *(float *)(actor + 0x188) += *(float *)(entry + 8);
        *(float *)(actor + 0x18C) += *(float *)(entry + 12);
        if (index == 6) {
            if (fn_8019D630() & 1) {
                *(float *)(actor + 0x184) += lbl_8020CD38[0];
                *(float *)(actor + 0x18C) += lbl_8020CD3C[0];
                *(short *)(actor + 0xA2) = 0;
            } else {
                *(float *)(actor + 0x184) += lbl_8020CD40[0];
                *(float *)(actor + 0x18C) -= lbl_8020CD3C[0];
                *(short *)(actor + 0xA2) = 1;
            }
        }
    }
    *(float *)(actor + 0x2D4) = *(float *)(actor + 0x188);
}

void fn_8018B7DC(void *object, int flags)
{
    extern unsigned char lbl_802C6280[];
    unsigned char *actor = object;
    unsigned char *player = lbl_802C6280;

    if (flags & 1) {
        *(float *)(actor + 0x184) += *(float *)(player + 0x184);
        *(float *)(actor + 0x188) += *(float *)(player + 0x2D4);
        *(float *)(actor + 0x18C) += *(float *)(player + 0x18C);
    }
    *(float *)(actor + 0x2D4) = *(float *)(actor + 0x188);
}

void fn_8018B828(void *actor, unsigned short *event)
{
    extern void fn_8018B6EC(void *, int);
    extern void fn_8018B7DC(void *, int);

    fn_8018B6EC(actor, event[3]);
    fn_8018B7DC(actor, event[4]);
}

void fn_8018B868(void *object)
{
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_80249A44[][0x28];
    extern void (*lbl_80249C74[])(void *);
    unsigned char *actor = object;
    unsigned char *effect;

    if (*(unsigned int *)(actor + 0x790) & 0x10) {
        if (actor[0x90] != 6 && actor[0x90] != 0)
            fn_800FE8C0(actor, 6, 0);
        *(unsigned int *)(actor + 0x7A8) |= 0x10;
        *(unsigned int *)(actor + 0x7A8) &= ~1U;
        *(unsigned int *)(actor + 0x8C) &= ~0x9000U;
        *(unsigned int *)(actor + 0x8C) |= 0x10100000;
        effect = *(unsigned char **)(actor + 0x774);
        if (effect)
            *(unsigned int *)(effect + 0xD0) |= 0x1000;
        lbl_80249C74[lbl_80249A44[actor[0x105E]][0]](actor);
    }
}

void fn_8018B92C(void *object)
{
    struct Vector { float x, y, z; };
    struct ActorFlags { unsigned char pad[0x8C]; unsigned int flags; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020CD44[], lbl_8020CD48[];
    extern void *memset_like();
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *actor = object;
    unsigned char *player = lbl_802C6280;
    unsigned char *effect;
    struct Vector zero;
    struct Vector *vector = &zero;
    float facing;

    memset_like(vector, 0, sizeof(zero));
    *(unsigned int *)(actor + 0x7A8) &= ~0x11U;
    if (actor[0x105E] != 11 && actor[0x105E] != 12)
        *(unsigned int *)(actor + 0x7A8) |= 1;
    ((struct ActorFlags *)actor)->flags |= 0xB000;
    ((struct ActorFlags *)actor)->flags &= ~0x10100000U;
    if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000010)) {
        effect = *(unsigned char **)(actor + 0x774);
        if (effect)
            *(unsigned int *)(effect + 0xD0) &= ~0x1000U;
    }
    *(short *)(actor + 0x9E) = 0;
    *(short *)(actor + 0xA0) = 0;
    *(short *)(actor + 0xA2) = 0;
    *(struct Vector *)(actor + 0x7C4) = zero;
    fn_800FE8C0(actor, 1, 1);
    *(unsigned int *)(actor + 0x790) &= ~0x10U;
    if (*(float *)(actor + 0x18C) > *(float *)(player + 0x18C))
        facing = lbl_8020CD44[0];
    else
        facing = lbl_8020CD48[0];
    do {
        *(float *)(actor + 0x1DC) = facing;
        *(float *)(actor + 0x194) = facing;
        *(float *)(actor + 0x2EC) = facing;
    } while (0);
    if (actor[0x94] == 11) {
        fn_800FE8C0(actor, 1, 0);
        actor[0x93] = 3;
    }
    if (actor[0x94] == 8)
        fn_800FE8D8(actor, 1, 12, 2, 0);
}

void fn_8018BAA4(void *object)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8004D6D4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    unsigned char *actor = object;

    switch (actor[0x94]) {
    case 0:
    case 8:
    case 9:
    case 10:
    case 15:
    case 76:
    case 129:
    case 194:
    case 195:
        switch (actor[0x105E]) {
        case 0:
        case 1:
        case 11:
        case 12:
            fn_800E348C(actor, 22, 0, 1, 0);
            break;
        case 2:
        case 3:
        case 8:
        case 9:
            fn_800E348C(actor, 3, 0, 0, 0);
            break;
        }
        *(short *)(actor + 0x9E) = 0;
        break;
    case 6:
    case 12:
        switch (actor[0x105E]) {
        case 0:
        case 1:
        case 11:
        case 12:
            fn_8004D6D4(actor, 4, 0, 0, 0);
            break;
        case 2:
        case 3:
        case 8:
        case 9:
            fn_8004D6D4(actor, 4, 0, 0, 0);
            break;
        }
        *(short *)(actor + 0x9E) = 0;
        break;
    case 11:
        switch (actor[0x105E]) {
        case 0:
        case 1:
        case 11:
        case 12:
            fn_800E348C(actor, 3, 0, 0, 0);
            break;
        case 2:
        case 3:
        case 8:
        case 9:
            fn_800E348C(actor, 3, 0, 0, 0);
            break;
        }
        *(short *)(actor + 0x9E) = 1;
        return;
    case 13:
        switch (actor[0x105E]) {
        case 0:
        case 1:
        case 11:
        case 12:
            fn_800E348C(actor, 2, 0, 0, 0);
            break;
        case 2:
        case 3:
        case 8:
        case 9:
            fn_800E348C(actor, 2, 0, 0, 0);
            break;
        }
        *(short *)(actor + 0x9E) = 1;
        return;
    default:
        *(short *)(actor + 0x9E) = 0;
        break;
    }
}

void fn_8018BD1C(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80249A44[][0x28];
    extern const float lbl_8020CD4C[], lbl_8020CD50[], lbl_8020CD54[];
    extern const float lbl_8020CD58[], lbl_8020CD5C[], lbl_8020CD60[], lbl_8020CD64[];
    extern void fn_8018BAA4(void *);
    extern void fn_8018B92C(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8004D6D4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    unsigned char *actor = object;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *entry = lbl_80249A44[actor[0x105E]];

    switch (actor[0x92]) {
    case 0:
        if (!(actor[0x105E] & 1))
            *(float *)(actor + 0x70) = lbl_8020CD4C[0];
        else
            *(float *)(actor + 0x70) = lbl_8020CD50[0];
        *(unsigned int *)(actor + 0x8C) &= ~0x2000U;
        fn_8018BAA4(actor);
        actor[0x7E7] = 1;
        *(float *)(actor + 0x7EC) = *(float *)(entry + 0x18);
        *(unsigned int *)(actor + 0x7E8) = 0x80000100;
        actor[0x92]++;
        break;
    case 1:
        *(unsigned int *)(actor + 0x7A8) |= 0x10;
        if (!(actor[0x105E] & 1))
            *(float *)(actor + 0x60) += *(float *)(entry + 0x14) * dt;
        else
            *(float *)(actor + 0x60) -= *(float *)(entry + 0x14) * dt;
        if (*(float *)(actor + 0x7EC) > lbl_8020CD54[0]) {
            *(float *)(actor + 0x7EC) += dt * lbl_8020CD58[0];
            *(float *)(actor + 0x2D4) = *(float *)(actor + 0x64) - lbl_8020CD5C[0];
        } else {
            *(float *)(actor + 0x7EC) += dt * lbl_8020CD58[0];
            if (!actor[0x93]) {
                switch (actor[0x94]) {
                case 0:
                case 8:
                case 9:
                case 10:
                case 15:
                case 76:
                case 129:
                case 194:
                case 195:
                    fn_800E348C(actor, 4, 0, 0, 8);
                    break;
                case 6:
                case 12:
                    fn_8004D6D4(actor, 5, 0, 0, 8);
                    break;
                case 13:
                    fn_800E348C(actor, 3, 0, 0, 8);
                    /* Fall through: type 13 also selects action 4. */
                case 11:
                    fn_800E348C(actor, 4, 0, 0, 0);
                    break;
                }
                actor[0x93] = 1;
            }
            *(unsigned int *)(actor + 0x8C) |= 0x2000;
            if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4)) {
                actor[0x92]++;
                switch (actor[0x94]) {
                case 0:
                case 8:
                case 9:
                case 10:
                case 15:
                case 76:
                case 129:
                case 194:
                case 195:
                    fn_800E348C(actor, 2, 0, 1, 4);
                    break;
                case 6:
                case 12:
                    fn_8004D6D4(actor, 2, 0, 1, 4);
                    break;
                case 13:
                    fn_800E348C(actor, 1, 0, 1, 4);
                    break;
                case 11:
                    fn_800E348C(actor, 1, 0, 0, 0);
                    break;
                }
            }
        }
        if (actor[0x105E] != 11 && actor[0x105E] != 12) {
            if (*(float *)(actor + 0x60) < lbl_8020CD60[0] && *(float *)(actor + 0x60) > lbl_8020CD64[0])
                fn_8018B92C(actor);
        }
        break;
    case 2:
        if (!(actor[0x105E] & 1))
            *(float *)(actor + 0x60) += *(float *)(entry + 0x10) * dt;
        else
            *(float *)(actor + 0x60) -= *(float *)(entry + 0x10) * dt;
        if (actor[0x105E] != 11 && actor[0x105E] != 12) {
            if (*(float *)(actor + 0x60) < lbl_8020CD60[0] && *(float *)(actor + 0x60) > lbl_8020CD64[0])
                fn_8018B92C(actor);
        } else {
            if (*(float *)(actor + 0x64) == *(float *)(actor + 0x2D4))
                fn_8018B92C(actor);
        }
        break;
    }
    if (*(short *)(actor + 0x9E))
        fn_800E36CC(actor);
}

void fn_8018C108(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80249A44[][0x28];
    extern const float lbl_8020CD68[], lbl_8020CD6C[], lbl_8020CD70[], lbl_8020CD74[];
    extern const float lbl_8020CD78[], lbl_8020CD7C[], lbl_8020CD80[], lbl_8020CD84[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8004D6D4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80189E50(int, float *);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_8018B92C(void *);
    unsigned char *actor = object;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *entry = lbl_80249A44[actor[0x105E]];

    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0x8C) &= ~0x8000U;
        switch (actor[0x94]) {
        case 0:
        case 8:
        case 9:
        case 10:
        case 15:
        case 76:
        case 129:
        case 194:
        case 195:
            fn_800E348C(actor, 2, 0, 1, 0);
            break;
        case 6:
        case 12:
            fn_8004D6D4(actor, 2, 0, 1, 0);
            break;
        }
        if (*(short *)(actor + 0xA2) == 1)
            *(float *)(actor + 0x70) = lbl_8020CD68[0];
        if (*(short *)(actor + 0xA2) == 0)
            *(float *)(actor + 0x70) = lbl_8020CD6C[0];
        actor[0x92]++;
        break;
    case 1:
        if (!fn_80189E50(*(short *)(actor + 0xA0), (float *)(actor + 0x19C))) {
            if (*(short *)(actor + 0xA2) == 1)
                *(float *)(actor + 0x68) += dt * lbl_8020CD70[0];
            if (*(short *)(actor + 0xA2) == 0)
                *(float *)(actor + 0x68) -= dt * lbl_8020CD70[0];
        } else {
            actor[0x92]++;
            __builtin_memcpy(actor + 0x7C4, actor + 0x60, 12);
            actor[0x7E7] = 1;
            *(float *)(actor + 0x7C4) -= lbl_8020CD74[0];
            *(float *)(actor + 0x7EC) = *(float *)(entry + 0x18);
            *(unsigned int *)(actor + 0x7E8) = 0x80000100;
            switch (actor[0x94]) {
            case 0:
            case 8:
            case 9:
            case 10:
            case 15:
            case 76:
            case 129:
            case 194:
            case 195:
                fn_800E348C(actor, 3, 0, 0, 4);
                break;
            case 12:
                fn_8004D6D4(actor, 4, 0, 0, 4);
                break;
            }
        }
        break;
    case 2:
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, actor + 0x7C4,
            *(float *)(actor + 0x70), dt * lbl_8020CD78[0]);
        if (*(float *)(actor + 0x7EC) > lbl_8020CD68[0]) {
            *(float *)(actor + 0x7EC) += dt * lbl_8020CD7C[0];
        } else {
            if (!actor[0x93]) {
                switch (actor[0x94]) {
                case 0:
                case 8:
                case 9:
                case 10:
                case 15:
                case 76:
                case 129:
                case 194:
                case 195:
                    fn_800E348C(actor, 4, 0, 0, 8);
                    break;
                case 6:
                case 12:
                    fn_8004D6D4(actor, 5, 0, 0, 8);
                    break;
                }
                actor[0x93] = 1;
            }
            *(float *)(actor + 0x7EC) += dt * lbl_8020CD7C[0];
        }
        *(float *)(actor + 0x60) -= *(float *)(entry + 0x10) * dt;
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4)) {
            actor[0x92]++;
            switch (actor[0x94]) {
            case 0:
            case 8:
            case 9:
            case 10:
            case 15:
            case 76:
            case 129:
            case 194:
            case 195:
                fn_800E348C(actor, 2, 0, 1, 4);
                break;
            case 12:
                fn_8004D6D4(actor, 2, 0, 1, 4);
                break;
            }
        }
        if (*(float *)(actor + 0x60) < lbl_8020CD80[0] && *(float *)(actor + 0x60) > lbl_8020CD84[0])
            fn_8018B92C(actor);
        break;
    case 3:
        *(unsigned int *)(actor + 0x7A8) |= 0x10;
        *(unsigned int *)(actor + 0x8C) |= 0x8000;
        *(float *)(actor + 0x60) -= *(float *)(entry + 0x10) * dt;
        if (*(float *)(actor + 0x60) < lbl_8020CD80[0] && *(float *)(actor + 0x60) > lbl_8020CD84[0])
            fn_8018B92C(actor);
        break;
    }
    if (*(short *)(actor + 0x9E))
        fn_800E36CC(actor);
}

void fn_8018C62C(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80249A44[][0x28];
    extern const float lbl_8020CD88[], lbl_8020CD8C[], lbl_8020CD90[], lbl_8020CD94[];
    extern const float lbl_8020CD98[], lbl_8020CD9C[], lbl_8020CDA0[], lbl_8020CDA4[];
    extern const float lbl_8020CDA8[], lbl_8020CDAC[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8004D6D4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8018B92C(void *);
    unsigned char *actor = object;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *entry = lbl_80249A44[actor[0x105E]];
    float limit;

    if (actor[0x105E] == 13)
        limit = lbl_8020CD88[0];
    else
        limit = lbl_8020CD8C[0];
    switch (actor[0x92]) {
    case 0:
        switch (actor[0x94]) {
        case 0: case 8: case 9: case 10: case 15: case 76: case 129: case 194: case 195:
            fn_800E348C(actor, 2, 0, 1, 0);
            break;
        case 6: case 12:
            fn_8004D6D4(actor, 2, 0, 1, 0);
            break;
        }
        *(float *)(actor + 0x70) = lbl_8020CD90[0];
        *(unsigned int *)(actor + 0x7A8) |= 0x10;
        *(unsigned int *)(actor + 0x8C) &= ~0x2000U;
        *(float *)(actor + 0x2D4) = *(float *)(actor + 0x64) - lbl_8020CD94[0];
        actor[0x92]++;
        break;
    case 1:
        *(float *)(actor + 0x60) -= *(float *)(entry + 0x10) * dt;
        if (*(float *)(actor + 0x60) <= limit) {
            *(float *)(actor + 0x60) = limit;
            switch (actor[0x94]) {
            case 0: case 8: case 9: case 10: case 15: case 76: case 129: case 194: case 195:
                fn_800E348C(actor, 3, 0, 16, 4);
                break;
            case 6: case 12:
                fn_8004D6D4(actor, 4, 0, 16, 4);
                break;
            }
            actor[0x7E7] = 1;
            *(unsigned int *)(actor + 0x7E8) = 0x80000100;
            *(float *)(actor + 0x7EC) = lbl_8020CD98[0];
            *(unsigned int *)(actor + 0x8C) |= 0x2000;
            actor[0x92]++;
        }
        break;
    case 2:
        *(float *)(actor + 0x60) -= *(float *)(entry + 0x14) * dt;
        if (*(float *)(actor + 0x60) <= lbl_8020CD9C[0])
            *(float *)(actor + 0x60) = lbl_8020CD9C[0];
        if (*(float *)(actor + 0x7EC) > lbl_8020CD9C[0])
            *(float *)(actor + 0x7EC) += dt * lbl_8020CDA0[0];
        else
            *(float *)(actor + 0x7EC) += dt * lbl_8020CDA4[0];
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4) && !actor[0x7E7]) {
            switch (actor[0x94]) {
            case 0: case 8: case 9: case 10: case 15: case 76: case 129: case 194: case 195:
                fn_800E348C(actor, 2, 0, 1, 0);
                break;
            case 6: case 12:
                fn_8004D6D4(actor, 2, 0, 1, 0);
                break;
            }
            actor[0x92]++;
            if (*(float *)(actor + 0x60) < lbl_8020CDA8[0] && *(float *)(actor + 0x60) > lbl_8020CDAC[0])
                fn_8018B92C(actor);
        }
        break;
    case 3:
        *(float *)(actor + 0x60) -= *(float *)(entry + 0x10) * dt;
        if (*(float *)(actor + 0x60) < lbl_8020CDA8[0] && *(float *)(actor + 0x60) > lbl_8020CDAC[0])
            fn_8018B92C(actor);
        break;
    }
}

void fn_8018CA28(void *object, int index, unsigned short *event, void *data, int mode)
{
    struct List {
        short unused;
        short count;
        unsigned char (*entries)[0x2C];
    };
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020CDB0[];
    extern void *fn_8009F350(void *);
    extern void *fn_800F4758(void *);
    extern void fn_8018B828(void *, unsigned short *);
    short count = ((struct List *)data)->count;
    unsigned char (*entry)[0x2C] = ((struct List *)data)->entries;
    unsigned char *actor;
    short i;

    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x04000000)
        return;
    for (i = 0; i < count; i++, entry++) {
        if (mode == 0) {
            actor = fn_8009F350(entry);
            if (actor) {
                if (*(float *)(*entry + 0x18) != lbl_8020CDB0[0]) {
                    *(unsigned int *)(actor + 0x7A8) &= ~1U;
                    *(float *)(actor + 0x60) = *(float *)(*entry + 0x18);
                }
                *(float *)(actor + 0x2D4) = *(float *)(*entry + 0x1C);
                actor[0x105E] = ((unsigned char *)event)[7];
                fn_8018B828(actor, event);
            }
        }
        if (mode == 1)
            fn_800F4758(entry);
    }
    *((unsigned int *)object + (index >> 5) + 0x35) |= 0x80000000U >> (index & 31);
}

void fn_8018CB38(void *object, int index, unsigned short *event, void *data, int mode)
{
    struct List {
        short unused;
        short count;
        unsigned char (*entries)[0x2C];
    };
    /* Byte condition indices address words 0..7 starting at context +0xAB0. */
    struct Context {
        unsigned char pad[0xAB0];
        unsigned int conditions[8];
    };
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020CDB4[];
    extern void *fn_8009F350(void *);
    extern void *fn_800F4758(void *);
    extern void fn_800A016C(void *);
    extern void fn_8018B828(void *, unsigned short *);
    short count = ((struct List *)data)->count;
    unsigned char (*entry)[0x2C] = ((struct List *)data)->entries;
    unsigned char *actor;
    short active = 0;
    short i;

    if (event[4] & 0x100) {
        actor = *(unsigned char **)(lbl_803381B0 + 0xC78);
        for (; actor; actor = *(unsigned char **)(actor + 0x784)) {
            if (actor[0x94] == *(int *)(*entry + 8) &&
                (*(unsigned int *)(actor + 0x790) & 0x100))
                active++;
        }
        if (active + count > ((unsigned char *)event)[2])
            return;
    }
    if (!(((struct Context *)lbl_803381B0)->conditions[((unsigned char *)event)[0] >> 5] &
          (0x80000000U >> (((unsigned char *)event)[0] & 31))))
        return;
    for (i = 0; i < count; i++, entry++) {
        switch (mode) {
        case 0:
            actor = fn_8009F350(entry);
            if (actor) {
                if (*(float *)(*entry + 0x18) != lbl_8020CDB4[0]) {
                    *(unsigned int *)(actor + 0x7A8) &= ~1U;
                    *(float *)(actor + 0x60) = *(float *)(*entry + 0x18);
                }
                if (event[4] & 0x200) {
                    if (++*(short *)((unsigned char *)object + 0xA2) ==
                        (signed char)((unsigned char *)event)[3]) {
                        *(unsigned int *)(actor + 0x790) |= 0x2000;
                        fn_800A016C(actor);
                    }
                }
                *(float *)(actor + 0x2D4) = *(float *)(*entry + 0x1C);
                actor[0x105E] = ((unsigned char *)event)[7];
                fn_8018B828(actor, event);
            }
            break;
        case 1:
            fn_800F4758(entry);
            break;
        }
    }
    *((unsigned int *)object + (index >> 5) + 0x35) |= 0x80000000U >> (index & 31);
}

void fn_8018CD04(void *object, int index, unsigned short *event, void *data, int mode)
{
    struct List {
        unsigned int count;
        unsigned char (*entries)[0x2C];
    };
    struct Context {
        unsigned char pad[0xAB0];
        unsigned int conditions[8];
    };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020CDB8[];
    extern const float lbl_8020CDBC[];
    extern const float lbl_8020CDC0[];
    extern const float lbl_8020CDC4[];
    extern const float lbl_8020CDC8[];
    extern int fn_800D7698(int);
    extern int fn_8019D630(void);
    extern void *fn_8009F350(void *);
    extern void fn_8018B828(void *, unsigned short *);

    unsigned char *actor = object;
    unsigned char *player = lbl_802C6280;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char (*entries)[0x2C] = ((struct List *)data)->entries;
    int limit = ((signed char *)event)[3];
    unsigned int count = ((struct List *)data)->count;
    register int selected asm("r29") = 0;
    int active = 0;
    unsigned char *other = *(unsigned char **)(lbl_803381B0 + 0xC78);
    register unsigned int zero asm("r3") = 0;
    int trigger = 0;
    unsigned int conditions = 0;
    int start = 0;
    short *counts;
    register short *countbase asm("r9");
    short total;
    int allowed;
    unsigned char *spawned;
    float x;
    float y;

    /* Keep the entry pointers live through the argument saves. */
    asm("" : "+r"(actor) : "m"(*(float *)(lbl_803381B0 + 0x52484)));
    asm("" : "+r"(index) : "m"(*(float *)(lbl_803381B0 + 0x52484)), "r"(entries));

    if (!((struct List *)data)->count)
        return;
    if (limit == -1)
        limit = 127;

    countbase = (short *)(actor + 0x1A0);
    total = countbase[((signed char *)event)[1]];
    counts = countbase;
    if (((struct Context *)lbl_803381B0)->conditions[((unsigned char *)event)[0] >> 5] &
        (0x80000000U >> (((unsigned char *)event)[0] & 31)))
        conditions = 1;

    if (event[4] & 6) {
        selected = 0;
        if (zero < count) {
            register unsigned int loop_count asm("r11") = count;
            do {
                y = *(float *)(entries[selected] + 0x20) - *(float *)(player + 0x18C);
                if (y < lbl_8020CDB8[0] && y > lbl_8020CDBC[0]) {
                    x = *(float *)(entries[selected] + 0x1C) - *(float *)(player + 0x188);
                    if (x < lbl_8020CDC0[0] && x > lbl_8020CDC4[0]) {
                        conditions |= 2;
                        break;
                    }
                }
                {
                    register int step asm("r0") = selected + 1;
                    selected = (short)step;
                }
            } while (selected < loop_count);
        }
    }
    if (event[4] & 0x80) {
        if (event[4] & 8)
            start = counts[((signed char *)event)[1]];
        for (selected = start; selected < ((struct List *)data)->count;) {
            y = *(float *)(entries[selected] + 0x20) - *(float *)(player + 0x18C);
            if (y < lbl_8020CDB8[0] && y > lbl_8020CDC8[0]) {
                x = *(float *)(entries[selected] + 0x1C) - *(float *)(player + 0x188);
                if (x < lbl_8020CDC0[0] && x > lbl_8020CDC4[0]) {
                    conditions |= 4;
                    break;
                }
            }
            {
                register int step asm("r0") = selected + 1;
                selected = (short)step;
            }
        }
    }

    if (event[4] & 2) {
        if (conditions & 1) {
            if (conditions & 2)
                trigger = 1;
        }
    } else if (event[4] & 4) {
        if (conditions & 2)
            trigger = 1;
    } else if (event[4] & 0x80) {
        if (conditions & 4)
            trigger = 1;
    } else if (conditions & 1) {
        trigger = 1;
    }
    if (!trigger)
        return;

    *(float *)(actor + 0xA4) -= dt;
    if (*(float *)(actor + 0xA4) < lbl_8020CDC8[0]) {
        *(float *)(actor + 0xA4) = event[2];
        allowed = 0;
        if (event[4] & 0x1000) {
            for (; other; other = *(unsigned char **)(other + 0x784)) {
                if (*(unsigned int *)(other + 0x790) & 0x100) {
                    register int step asm("r0") = active + 1;
                    active = (short)step;
                }
            }
        } else {
            int entry_type;
            if (other)
                entry_type = *(int *)(*entries + 8);
            for (; other; other = *(unsigned char **)(other + 0x784)) {
                if (other[0x94] == entry_type && (*(unsigned int *)(other + 0x790) & 0x100)) {
                    if (!(event[4] & 0x400) || other[0x95] == *(int *)(*entries + 0xC)) {
                        register int step asm("r0") = active + 1;
                        active = (short)step;
                    }
                }
            }
        }
        if (event[4] & 0x20) {
            if (active < ((unsigned char *)event)[2] && active < fn_800D7698(1))
                allowed = 1;
        } else if (active < ((unsigned char *)event)[2] && total < limit) {
            allowed = 1;
        }
        if (allowed) {
            if (event[4] & 8) {
                if (!(event[4] & 0x80))
                    selected = counts[((signed char *)event)[1]];
            } else if (!(event[4] & 0x86)) {
                selected = (short)((unsigned int)fn_8019D630() % ((struct List *)data)->count);
            }
            if (event[4] & 0x10) {
                if (total - limit == 1 || fn_800D7698(1) - active == 1) {
                    register int last asm("r9") = ((unsigned short *)data)[1] - 1;
                    selected = (short)last;
                }
            }
            spawned = fn_8009F350(entries[selected]);
            if (spawned) {
                *(float *)(actor + 0xA4) = event[2];
                fn_8018B828(spawned, event);
                counts[((signed char *)event)[1]]++;
            }
        }
    }

    if (counts[((signed char *)event)[1]] >= limit)
        *((unsigned int *)actor + (index >> 5) + 0x35) |= 0x80000000U >> (index & 31);
    if (event[4] & 0x20) {
        if ((signed char)actor[0x19C] > 0 && (signed char)lbl_803381B0[0xAF4] == -1)
            *((unsigned int *)actor + (index >> 5) + 0x35) |= 0x80000000U >> (index & 31);
        actor[0x19C] = lbl_803381B0[0xAF4];
    }
}

void fn_8018D1FC(void *object, int count, void *conditions, void *events, int mode)
{
    typedef void (*Handler)(void *, int, unsigned short *, void *, int);
    struct Context {
        unsigned char pad0[0xF1];
        signed char difficulty;
        unsigned char padF2[0x52];
        unsigned int conditions[8];
        unsigned char pad164[0x92C];
        unsigned int special[8];
    };
    struct Handlers { Handler entries[3]; };
    struct Condition {
        unsigned char unused[8];
        unsigned short flags;
        unsigned char kind;
        unsigned char condition;
    };
    extern unsigned char *lbl_803381B0;
    extern const struct Handlers lbl_8020CDD8;
    struct Handlers handlers = lbl_8020CDD8;
    unsigned char *actor = object;
    struct Condition *entry;
    void *data;
    short i, j;
    /* Accumulate across entries, as in the original event processor. */
    unsigned char active = 0;

    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x01000000)
        return;
    for (i = 0; i < count; i++) {
        data = (unsigned char *)events + i * 8;
        entry = (struct Condition *)conditions + i;
        if (entry->kind && (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000))
            continue;
        if (((unsigned int *)(actor + 0xD4))[i >> 5] & (0x80000000U >> (i & 31)))
            continue;
        if (entry->flags & 0x800) {
            if (!(((struct Context *)lbl_803381B0)->special[entry->condition >> 5] &
                  (0x80000000U >> (entry->condition & 31))))
                continue;
        } else if (entry->flags & 0x40) {
            for (j = 0; j < 8; j++) {
                if ((entry->condition >> j) & 1) {
                    if (((unsigned int *)(actor + 0xD4))[j >> 5] & (0x80000000U >> (j & 31)))
                        active |= 1 << j;
                }
            }
            if (entry->condition != active)
                continue;
        } else {
            if (entry->condition) {
                if (!(((struct Context *)lbl_803381B0)->conditions[entry->condition >> 5] &
                      (0x80000000U >> (entry->condition & 31))))
                    continue;
            }
        }
        if (entry->flags & 0xE000) {
            if (((struct Context *)lbl_803381B0)->difficulty == 1) {
                if (!(entry->flags & 0x4000))
                    continue;
            } else if (((struct Context *)lbl_803381B0)->difficulty == 2 ||
                       ((struct Context *)lbl_803381B0)->difficulty == 3) {
                if (!(entry->flags & 0x8000))
                    continue;
            } else if (((struct Context *)lbl_803381B0)->difficulty == 0) {
                if (!(entry->flags & 0x2000))
                    continue;
            }
        }
        handlers.entries[entry->kind](object, i, (unsigned short *)entry, data, mode);
    }
}

short fn_8018D420(short kind)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *actor;
    short count;

    if (!*(unsigned char **)(lbl_803381B0 + 0xC78))
        return -1;
    actor = *(unsigned char **)(lbl_803381B0 + 0xC78);
    count = 0;
    do {
        if (actor[0x94] == kind && (*(unsigned int *)(actor + 0x790) & 0x100))
            count++;
        actor = *(unsigned char **)(actor + 0x784);
    } while (actor);
    return count;
}

float fn_8018D474(int count, int duration, float end, float start)
{
    if (duration) {
        if (count > duration)
            count = duration;
        end -= start;
        end *= (float)count;
        end /= (float)duration;
        end += start;
    }
    return end;
}

void fn_8018D4E4(void *object, float *position)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020CDF0[];
    extern const float lbl_8020CDF4[];
    unsigned char *actor = object;
    unsigned char *spawned;

    if (*(unsigned int *)(actor + 0x790) & 0x10000) {
        if (!(*(unsigned int *)(actor + 0x174) & 0x400000)) {
            spawned = fn_8009F3C4(0, 0x6B707, 0x90, 0, lbl_8020CDF0[0], 255,
                                  position[0], position[1], position[2], 0x8202,
                                  actor[0x831], actor[0x794]);
            if (spawned) {
                *(float *)(spawned + 0x7EC) = lbl_8020CDF4[0];
                fn_800FE8C0(spawned, 1, 6);
            }
        }
        *(unsigned int *)(lbl_803381B0 + 0xA70) &= ~0x01000000U;
    }
    if (*(unsigned int *)(actor + 0x790) & 0x04000000) {
        spawned = fn_8009F3C4(0, 0x6B707, 0x75, 0, lbl_8020CDF0[0], 255,
                              position[0], position[1], position[2], 0x1202,
                              actor[0x831], actor[0x794]);
        if (spawned)
            *(float *)(spawned + 0x7EC) = lbl_8020CDF4[0];
        *(unsigned int *)(lbl_803381B0 + 0xA70) &= ~0x01000000U;
    }
}

void fn_8018D608(void *object, float *position)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern const float lbl_8020CDF8[];
    extern const float lbl_8020CDFC[];
    unsigned char *actor = object;
    unsigned char *spawned;
    int owner, variant;

    if (actor) {
        variant = actor[0x831];
        owner = actor[0x794];
    } else {
        variant = 255;
        owner = 0;
    }
    spawned = fn_8009F3C4(0, 0x6B707, 0x75, 1, lbl_8020CDF8[0], 255,
                          position[0], position[1], position[2], 0x1202, variant, owner);
    if (spawned)
        *(float *)(spawned + 0x7EC) = lbl_8020CDFC[0];
}

void fn_8018D690(void *object, int kind, int id, float *position,
                 void *first, void *second, float value, int a, int b)
{
    struct Triple { float x, y, z; };
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern const float lbl_8020CE00[];
    extern const float lbl_8020CE04[];
    unsigned char *actor = object;
    unsigned char *spawned;

    spawned = fn_8009F3C4(kind, 0x6B007, id, 0, lbl_8020CE00[0], 255,
                          position[0], position[1], position[2], 0x202,
                          actor[0x831], actor[0x794]);
    if (spawned) {
        *(struct Triple *)(spawned + 0x7AC) = *(struct Triple *)first;
        *(struct Triple *)(spawned + 0x7B8) = *(struct Triple *)second;
        *(float *)(spawned + 0xA4) = value;
        *(short *)(spawned + 0x9C) = a;
        *(short *)(spawned + 0x9E) = b;
        *(float *)(spawned + 0x7EC) = lbl_8020CE04[0];
    }
}

void fn_8018D764(float radius, int index)
{
    struct Actor {
        unsigned char bytes[0x1270];
    };
    struct Context {
        unsigned char pad0[4];
        struct Actor *actors;
        unsigned char pad8[0x30];
        unsigned int count;
    };
    extern unsigned char *lbl_803381B0;
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern int fn_8018A114(float *, int);
    unsigned char *source;
    unsigned char *actor;
    short i;

    for (i = 0; i < ((struct Context *)lbl_803381B0)->count; i++) {
        source = ((struct Context *)lbl_803381B0)->actors[i].bytes;
        if ((*(unsigned int *)(source + 0x8C) & 3) == 3 &&
            (*(unsigned int *)(source + 0x178) & 0x4000))
            break;
    }
    if (i < ((struct Context *)lbl_803381B0)->count) {
        for (i = 0; i < ((struct Context *)lbl_803381B0)->count; i++) {
            actor = ((struct Context *)lbl_803381B0)->actors[i].bytes;
            if ((*(unsigned int *)(actor + 0x8C) & 3) == 3 &&
                (*(unsigned int *)(actor + 0x178) & 0x8000)) {
                if (func_801B5900(fn_800E90A4((float *)(source + 0x184),
                                             (float *)(actor + 0x184))) < radius) {
                    if (fn_8018A114((float *)(actor + 0x19C), index))
                        *(unsigned int *)(actor + 0x174) |= 0x100;
                }
            }
        }
    }
}

int fn_8018D884(void *object)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *actor = object;

    if (!(*(unsigned int *)(actor + 0x178) & 0x10000)) {
        if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000)
            return 1;
        if (actor[0x90] == 6)
            return 1;
    }
    return 0;
}

void fn_8018D8C0(void *object, int index)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8018A114(float *, int);
    extern void fn_8018D940(void *, int, int);
    unsigned char *actor = object;
    int trigger = 0;

    if (index == -1) {
        if (*(float *)(actor + 0x1A0) <= *(float *)(lbl_803381B0 + 0x52424))
            trigger = 1;
    } else {
        if (fn_8018A114((float *)(actor + 0x19C), index))
            trigger = 1;
    }
    if (trigger)
        fn_8018D940(actor, 2, 0);
}

void fn_8018D940(void *object, int mode, int index)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020CE08[];
    extern const float lbl_8020CE0C[];
    extern void fn_8018E1F4(void *, int);
    extern void fn_8018DAB8(void *, int, int);
    unsigned char *actor = object;
    unsigned char *player = lbl_802C6280;

    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000)
        return;
    if (actor[0x97] == 1 && *(int *)(player + 0x110C) > 0)
        return;
    if (*(float *)(actor + 0x998) <= lbl_8020CE08[0]) {
        *(float *)(actor + 0x998) = lbl_8020CE0C[0];
        if (mode == 1)
            fn_8018E1F4(actor, 1);
        if (mode == 2)
            fn_8018E1F4(actor, 2);
    }
    fn_8018DAB8(actor, mode, index);
}

void fn_8018D9FC(void *object, int mode, int kind)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020CE10[];
    extern const float lbl_8020CE14[];
    extern void fn_8018E1F4(void *, int);
    extern void fn_8018DAB8(void *, int, int);
    unsigned char *actor = object;
    unsigned char *player = lbl_802C6280;

    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000)
        return;
    if (actor[0x97] == 1 && *(int *)(player + 0x110C) > 0)
        return;
    if (*(float *)(actor + 0x998) <= lbl_8020CE10[0]) {
        *(float *)(actor + 0x998) = lbl_8020CE14[0];
        if (mode == 1)
            fn_8018E1F4(actor, 1);
        if (mode == 2)
            fn_8018E1F4(actor, 2);
    }
    fn_8018DAB8(actor, mode, kind);
}

void fn_8018DAB8(void *object, int mode, int index)
{
    struct EffectIds { int ids[2]; };
    extern const int lbl_8020CE18[];
    extern const float lbl_8020CE20[], lbl_8020CE24[], lbl_8020CE28[], lbl_8020CE2C[];
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_80129D10(int, int);
    struct EffectIds effects = *(const struct EffectIds *)lbl_8020CE18;
    unsigned char *actor = object;
    void *effect;

    if (actor[0x97] == 1 ||
        (*(unsigned int *)(actor + 0x94) & 0xFF0000FFU) == 0x04000003U ||
        (*(unsigned int *)(actor + 0x94) & 0xFF0000FFU) == 0xB5000003U ||
        (*(unsigned int *)(actor + 0x94) & 0xFF0000FFU) == 0xA9000003U) {
        if (!(*(unsigned int *)(actor + 0x178) & 0x100)) {
            *(unsigned int *)(actor + 0x178) |= 0x100;
            *(unsigned int *)(actor + 0x7A8) |= 0x200;
            effect = fn_800C503C(effects.ids[index], 0, *(void **)(actor + 0x84), 2);
            if (effect) {
                *(void **)(actor + 0x934) = effect;
                fn_800C52FC(effect, 0x8000, 0xF8, 12, lbl_8020CE20[0], 0, lbl_8020CE24[0], lbl_8020CE28[0], lbl_8020CE28[0]);
            }
            effect = fn_800C503C(effects.ids[index], 0, *(void **)(actor + 0x84), 11);
            if (effect) {
                *(void **)(actor + 0x938) = effect;
                fn_800C52FC(effect, 0x8000, 0xF8, 12, lbl_8020CE20[0], 0, lbl_8020CE2C[0], lbl_8020CE28[0], lbl_8020CE28[0]);
            }
            effect = fn_800C503C(effects.ids[index], 0, *(void **)(actor + 0x84), 7);
            if (effect) {
                *(void **)(actor + 0x93C) = effect;
                fn_800C52FC(effect, 0x8000, 0xF8, 12, lbl_8020CE20[0], 0, lbl_8020CE2C[0], lbl_8020CE28[0], lbl_8020CE28[0]);
            }
            fn_80129D10(0, 0x70);
            *(int *)(actor + 0xB6C) = fn_80129D10(0, 0x30);
            *(float *)(actor + 0x990) = lbl_8020CE28[0];
            *(float *)(actor + 0x994) = lbl_8020CE28[0];
        }
        *(float *)(actor + 0x98C) = lbl_8020CE28[0];
    }
}

void fn_8018DCA4(void *object, int index)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8018A114(float *, int);
    extern void fn_8018DD1C(void *);
    unsigned char *actor = object;
    int trigger = 0;

    if (index == -1) {
        if (*(float *)(actor + 0x1A0) <= *(float *)(lbl_803381B0 + 0x52424))
            trigger = 1;
    } else {
        if (fn_8018A114((float *)(actor + 0x19C), index))
            trigger = 1;
    }
    if (trigger)
        fn_8018DD1C(actor);
}

void fn_8018DD1C(void *object)
{
    extern int fn_80129D10(int, int);
    extern int fn_801208B0(int handle);
    extern void fn_800C53F8(void *actor);
    extern const float lbl_8020CE30[];
    extern const float lbl_8020CE34[];
    unsigned char *actor = object;

    if (*(unsigned int *)(actor + 0x178) & 0x100) {
        *(unsigned int *)(actor + 0x178) &= ~0x100U;
        *(float *)(actor + 0x998) = lbl_8020CE30[0];
        fn_80129D10(0, 0x52);
        fn_801208B0(*(int *)(actor + 0xB6C));
        fn_800C53F8(actor);
        *(float *)(actor + 0x980) = lbl_8020CE34[0];
    }
}

void fn_8018DD8C(void)
{
    extern int fn_800EA708(void **, int, int);
    extern void fn_8018DE0C(void *);
    void *objects[256];
    int count;
    short i;

    count = fn_800EA708(objects, 0x22003, 0x100080);
    for (i = 0; i < count; i++) {
        unsigned char *actor = objects[i];
        if (actor[0x97] == 1 || actor[0x97] == 3)
            fn_8018DE0C(actor);
    }
}

void fn_8018DE0C(void *object)
{
    struct Actor {
        unsigned char pad0[0x84];
        unsigned char *position;
        unsigned char pad88[0x97 - 0x88];
        unsigned char kind;
        unsigned char pad98[0x178 - 0x98];
        unsigned int flags;
        unsigned char pad17C[0x934 - 0x17C];
        unsigned char *effect;
        unsigned char pad938[0x980 - 0x938];
        float remain;
        unsigned char pad984[8];
        float timer1, timer2, timer3, cooldown;
        unsigned char pad99C[0xB6C - 0x99C];
        int sound;
    };
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020CE38[], lbl_8020CE3C[], lbl_8020CE40[];
    extern const float lbl_8020CE44[], lbl_8020CE48[], lbl_8020CE58[];
    extern int fn_8019D984(void);
    extern void fn_8018DD1C(void *);
    extern int fn_80129D10(int, int);
    extern void fn_8018E1F4(void *, int);
    extern void fn_8018E070(void *, int);
    extern void fn_8018E12C(void *);
    struct Actor *actor = object;
    float delta = *(float *)(lbl_803381B0 + 0x52478);
    int variant;
    unsigned char *effect;

    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000)
        return;
    actor->cooldown -= delta;
    if (actor->cooldown <= lbl_8020CE38[0])
        actor->cooldown = lbl_8020CE38[0];
    if (actor->flags & 0x100) {
        if (actor->kind == 1) {
            if (fn_8019D984() == 1) {
                actor->timer1 += delta;
                if (actor->timer1 >= lbl_8020CE3C[0]) {
                    actor->timer1 = lbl_8020CE38[0];
                    fn_8018DD1C(actor);
                }
            } else {
                actor->timer1 = lbl_8020CE38[0];
            }
        }
        actor->timer2 += delta;
        if (actor->timer2 >= lbl_8020CE40[0]) {
            actor->timer2 = lbl_8020CE38[0];
            actor->sound = fn_80129D10(0, 0x30);
        }
        actor->timer3 += delta;
        if (actor->timer3 >= lbl_8020CE44[0]) {
            fn_8018E1F4(actor, 1);
            fn_8018DD1C(actor);
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xB4) %
            (unsigned int)(lbl_8020CE48[0] / *(float *)(lbl_803381B0 + 0x52478)) == 0) {
            variant = 0;
            effect = actor->effect;
            if (effect) {
                variant = 1;
                if (*(unsigned short *)(effect + 0x222) == 0x105)
                    variant = 0;
            }
            fn_8018E070(actor->position + 0xA0, variant);
        }
    }
    if (actor->remain >= lbl_8020CE58[0]) {
        actor->remain -= delta;
        if (*(unsigned int *)(lbl_803381B0 + 0xB4) %
            (unsigned int)(lbl_8020CE48[0] / *(float *)(lbl_803381B0 + 0x52478)) == 0)
            fn_8018E12C(actor->position + 0xA0);
    }
}

void fn_8018E070(void *position, int variant)
{
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_8019D630(void);
    int ids[2] = {0x126, 0x129};
    unsigned char *effect = fn_800C513C(ids[variant], 0, position);

    if (effect) {
        fn_800C52FC(effect, 0x8000, 240, 5, 0.97f, 5, 1.5f, 0.02f, 0.0f);
        *(float *)(effect + 0x5C) = 4.0f;
        if (fn_8019D630() & 1)
            *(unsigned int *)(effect + 0xD0) |= 4;
    }
}

void fn_8018E12C(void *position)
{
    struct Position { float x, y, z; };
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_8019D630(void);
    struct Position point = *(struct Position *)position;
    unsigned char *effect;

    point.y += 50.0f;
    effect = fn_800C513C(0x128, 0, &point);
    if (effect) {
        fn_800C52FC(effect, 0, 240, 5, 0.96f, 0, 2.0f, 0.04f, 0.0f);
        *(float *)(effect + 0x5C) = 4.0f;
        if (fn_8019D630() & 1)
            *(unsigned int *)(effect + 0xD0) |= 4;
    }
}

void fn_8018E1F4(void *object, int mode)
{
    struct Position { float x, y, z; };
    struct Template {
        unsigned int flags;
        struct Position position;
        unsigned int data[10];
    };
    extern const struct Template lbl_8020CE90, lbl_8020CEC8, lbl_8020CF00;
    extern void *fn_8009F844(int);
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_800DDB4C(void *, void *);
    struct Template selected;
    struct Template first = lbl_8020CE90;
    struct Template second = lbl_8020CEC8;
    struct Template third = lbl_8020CF00;
    unsigned char *actor = object;
    void *other = fn_8009F844(0xC5);
    unsigned char *result;

    if (other && mode) {
        if (mode == 1)
            selected = first;
        if (mode == 2)
            selected = second;
        if (mode == 3)
            selected = third;
        selected.position = *(struct Position *)(*(unsigned char **)(actor + 0x84) + 0xA0);
        if (actor[0x97] == 1) {
            result = fn_800DD9A0(other, &selected);
            if (result)
                *(void **)(result + 0x34) = actor;
        }
        if (actor[0x97] == 3) {
            result = fn_800DDB4C(other, &selected);
            if (result)
                *(void **)(result + 0x34) = actor;
        }
    }
}

void fn_8018E4FC(int index, int mode)
{
    extern int fn_800EA708(void **, int, int);
    extern int fn_8018A114(float *, int);
    void *objects[256];
    int count;
    short i;

    count = fn_800EA708(objects, 0x22003, 0x20000080);
    for (i = 0; i < count; i++) {
        unsigned char *actor = objects[i];
        if (actor[0x97] == 1 || actor[0x97] == 3) {
            if (fn_8018A114((float *)(actor + 0x19C), index)) {
                if (mode == 0)
                    *(unsigned int *)(actor + 0x174) |= 0x200;
                else
                    *(unsigned int *)(actor + 0x174) |= 0x400;
            }
        }
    }
}

void fn_8018E5C4(int kind, int index, int flags)
{
    extern int fn_800EA708(void **, int, int);
    extern void fn_8018E65C(void *, int, int, int);
    void *objects[256];
    int count;
    short i;

    count = fn_800EA708(objects, 0x22003, 0x20000080);
    for (i = 0; i < count; i++) {
        unsigned char *actor = objects[i];
        if (actor[0x97] == 1 || actor[0x97] == 3)
            fn_8018E65C(actor, kind, index, flags);
    }
}

void fn_8018E65C(void *object, int kind, int index, int flags)
{
    struct EffectTable { short ids[4][3]; };
    struct SoundTable { unsigned short ids[4][3]; };
    struct Position { float x, y, z; };
    extern const struct EffectTable lbl_8020CF38[];
    extern const struct SoundTable lbl_8020CF50[];
    extern unsigned char *lbl_803381B0;
    extern int fn_8018A114(float *, int);
    extern float fn_800DFDBC(int);
    extern void fn_8018F08C(int, void *, float, int);
    extern void fn_8018F10C(int, void *, float, unsigned int, unsigned int, int, float);
    extern void fn_8018F408(int, void *, float, unsigned int, int);
    extern void fn_8018F4B8(int, void *, float, float, unsigned int, float);
    extern int fn_80129D10(int, int);
    struct Position position;
    struct EffectTable effects = lbl_8020CF38[0];
    struct SoundTable sounds = lbl_8020CF50[0];
    unsigned char *actor = object;
    float height;
    int crossing;
#define F(off) (*(float *)(actor + (off)))
#define U(off) (*(unsigned int *)(actor + (off)))
    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000)
        return;
    if (!(U(0x178) & 0x40000))
        return;
    height = -30000.0f;
    if (index != -1) {
        if (fn_8018A114((float *)(actor + 0x19C), index))
            height = fn_800DFDBC(index);
    } else {
        height = *(float *)(lbl_803381B0 + 0x52424);
    }
    if (F(0x2F4) <= height)
        F(0x2F4) = height;
    if (flags & 4)
        *(float *)(lbl_803381B0 + 0x52424) = F(0x2F4);
    crossing = 0;
    position.x = F(0x19C);
    position.y = F(0x2F4);
    position.z = F(0x1A4);
    if (F(0x1A0) != F(0x1C4)) {
        if (F(0x2F4) >= F(0x1A0) && F(0x2F4) <= F(0x1C4) &&
            (index == -1 || fn_8018A114((float *)(actor + 0x19C), index))) {
            position.x = F(0x19C);
            position.y = F(0x2F4);
            position.z = F(0x1A4);
            crossing = 1;
        }
        if (F(0x2F0) <= F(0x1A0) && F(0x2F0) >= F(0x1C4) &&
            (index == -1 || fn_8018A114((float *)(actor + 0x1C0), index))) {
            position.x = F(0x19C);
            position.y = F(0x2F0);
            position.z = F(0x1A4);
            crossing = 2;
        }
        if (crossing) {
            if (U(0x8C) & 0x100000) {
                fn_8018F10C(effects.ids[kind][1], &position, 0.8f, 0xB0, 2, 15, 1.0f);
            } else {
                fn_8018F08C(effects.ids[kind][0], &position, 1.0f, 0xB0);
                fn_8018F10C(effects.ids[kind][1], &position, 0.8f, 0xB0, 4, 15, 1.0f);
                if (!(flags & 1)) {
                    fn_8018F408(effects.ids[kind][2], &position, 0.09f, 0xB0, 0);
                    fn_8018F408(effects.ids[kind][2], &position, 0.2f, 0xB0, 0);
                }
            }
            if (crossing == 1)
                fn_80129D10(0, sounds.ids[kind][0]);
            else
                fn_80129D10(0, sounds.ids[kind][1]);
            F(0x978) = 0.0f;
            F(0x974) = 0.0f;
        }
    }
    if (F(0x1A0) > F(0x2F4))
        return;
    U(0x174) |= 0x40;
    if (U(0x8C) & 0x100000)
        return;
    if (F(0x1A0) <= F(0x2F4) - 100.0f) {
        if (flags & 2) {
            F(0x974) -= *(float *)(lbl_803381B0 + 0x52478);
            if (F(0x974) <= 0.0f) {
                F(0x974) = 30.0f;
                fn_8018F10C(effects.ids[kind][1], &position, 0.6f, 0xB0, 4, 15, 1.0f);
                if (!(flags & 1))
                    fn_8018F408(effects.ids[kind][2], &position, 0.2f, 0xB0, 0);
                fn_80129D10(0, sounds.ids[kind][2]);
            }
        } else if (!(U(0x178) & 0x100000) && kind != 3) {
            F(0x97C) -= *(float *)(lbl_803381B0 + 0x52478);
            if (F(0x97C) <= 0.0f) {
                F(0x97C) = 120.0f;
                fn_8018F4B8(0, *(unsigned char **)(actor + 0x84) + 0xA0,
                    2.0f, 0.02f, 0xF8, F(0x2F4));
            }
        }
        U(0x174) |= 0x80;
    } else {
        if (F(0x18C) != F(0x1BC) || (U(0x174) & 0x20)) {
            F(0x974) -= *(float *)(lbl_803381B0 + 0x52478);
            if (F(0x974) <= 0.0f) {
                F(0x974) = 30.0f;
                fn_8018F10C(effects.ids[kind][1], &position, 0.6f, 0xB0, 4, 15, 1.0f);
                if (!(flags & 1))
                    fn_8018F408(effects.ids[kind][2], &position, 0.2f, 0xB0, 0);
                fn_80129D10(0, sounds.ids[kind][2]);
            }
        } else {
            F(0x974) = 0.0f;
        }
        F(0x978) -= *(float *)(lbl_803381B0 + 0x52478);
        if (F(0x978) <= 0.0f) {
            F(0x978) = 50.0f;
            fn_8018F408(effects.ids[kind][2], &position, 0.05f, 0xB0, 0);
        }
    }
#undef F
#undef U
}

void fn_8018EC18(void *object)
{
    unsigned char *actor = object;

    *(float *)(actor + 0x2F0) = *(float *)(actor + 0x2F4);
    *(float *)(actor + 0x2F4) = -30000.0f;
    if (!(*(unsigned int *)(actor + 0x174) & 0x40)) {
        if (actor[0x97] == 1 || actor[0x97] == 3)
            *(float *)(actor + 0x974) = 0.0f;
    }
}

void fn_8018EC5C(int arg0, int arg1)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8018ECA4(void *, int, int);
    unsigned char *state = lbl_802C6280;

    if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000))
        fn_8018ECA4(state, arg0, arg1);
}

void fn_8018ECA4(void *object, int arg0, int arg1)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020CFA8[], lbl_8020CFAC[], lbl_8020CFB0[];
    extern int fn_801208B0(int);
    extern int fn_80129D10(int, int);
    extern void fn_8018E1F4(void *, int);
    extern void fn_8018EDEC(int, int, void *);
    unsigned char *actor = object;
    float position[3];
    float height = *(float *)(lbl_803381B0 + 0x52424);
    float delta = *(float *)(lbl_803381B0 + 0x52478);
    int special = 0;

    position[0] = *(float *)(actor + 0x19C);
    position[1] = height;
    position[2] = *(float *)(actor + 0x1A4);
    if (actor[0x97] == 1)
        if ((*(unsigned int *)(actor + 0x90) & 0xFFFF0000U) == 0x01060000U)
            special = 1;
    if (*(float *)(actor + 0x1A0) > height || special == 1) {
        *(float *)(actor + 0x984) = lbl_8020CFA8[0];
        *(float *)(actor + 0x988) = lbl_8020CFA8[0];
        if (*(int *)(actor + 0xB70)) {
            fn_801208B0(*(int *)(actor + 0xB70));
            *(int *)(actor + 0xB70) = 0;
        }
    } else {
        if (!*(int *)(actor + 0xB70))
            *(int *)(actor + 0xB70) = fn_80129D10(1, 0x18);
        *(float *)(actor + 0x988) += delta;
        if (*(float *)(actor + 0x988) >= lbl_8020CFAC[0]) {
            *(float *)(actor + 0x988) = lbl_8020CFAC[0];
            fn_8018E1F4(actor, 3);
        }
        *(float *)(actor + 0x984) -= delta;
        if (*(float *)(actor + 0x984) <= lbl_8020CFA8[0]) {
            *(float *)(actor + 0x984) = lbl_8020CFB0[0];
            fn_8018EDEC(0x8239, 0x823A, position);
        }
    }
}

void fn_8018EDEC(int id, int alternate, void *position)
{
    extern int fn_8019D630(void);
    extern unsigned char *lbl_803381B0;
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern float fn_800E92EC(void *, void *);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern void fn_801C8CA8(float *, float *, float);
    float direction[3];
    float matrix[12];
    float view[3];
    float angle = (fn_8019D630() * 2) % 360;
    unsigned char *effect;
    int selected = id;

    direction[0] = 0.0f;
    direction[1] = 0.0f;
    direction[2] = 1.0f;
    fn_801C85D8(matrix, 'y', angle * 3.1415927f / 180.0f);
    fn_801C8A50(matrix, direction, direction);
    fn_801C8C84(position, (float *)(lbl_803381B0 + 0x19E8), view);
    fn_800EA3D0(view, view);
    fn_800EA3D0(direction, direction);
    if (fn_800E92EC(view, direction) < 0.7853982f &&
        fn_800E92EC(view, direction) > -0.7853982f)
        selected = alternate;
    if (fn_800E92EC(view, direction) > 2.3561945f)
        selected = alternate;
    if (fn_800E92EC(view, direction) < -2.3561945f)
        selected = alternate;
    effect = fn_800C513C(selected, 0, position);
    if (effect) {
        fn_800C52FC(effect, 0, 254, 5, 0.9f, 5, 2.0f, -0.03f, 0.0f);
        fn_801C8CA8(direction, direction, 1.0f);
        *(float *)(effect + 0x58) = direction[0];
        *(float *)(effect + 0x60) = direction[2];
        *(float *)(effect + 0x64) = -(*(float *)(effect + 0x58) / 24.0f);
        *(float *)(effect + 0x6C) = -(*(float *)(effect + 0x60) / 24.0f);
        fn_8019D630();
        *(float *)(effect + 0x5C) = 5.0f;
        fn_801C8CA8((float *)(effect + 0x58), direction, 25.0f);
        *(float *)(effect + 0x40) += direction[0];
        *(float *)(effect + 0x48) += direction[2];
        *(float *)(effect + 0x44) -= 40.0f;
        fn_800EA3D0(direction, direction);
        if (fn_800E92EC(view, direction) < 0.0f)
            *(unsigned int *)(effect + 0xD0) |= 4;
    }
}

void fn_8018F08C(int id, void *position, float scale, int value)
{
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern const float lbl_8020CFFC[];
    extern const float lbl_8020D000[];
    void *effect;

    if (id) {
        effect = fn_800C513C(id, 0, position);
        if (effect)
            fn_800C52FC(effect, 0x8000, value, 12, lbl_8020CFFC[0], 0, scale + scale, lbl_8020D000[0], lbl_8020D000[0]);
    }
}

void fn_8018F10C(int id, void *position, float scale, unsigned int value,
                 unsigned int count, int distance, float gravity)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern float fn_800E92EC(void *, void *);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_8019D630(void);
    extern unsigned int fn_8019D66C(void);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    float direction[3];
    float matrix[12];
    float view[3];
    short i;
    unsigned char *effect;
    float speed;
    float angle;

    if (id) {
        fn_801C8C84(position, (float *)(lbl_803381B0 + 0x19E8), view);
        fn_800EA3D0(view, view);
        for (i = 0; (unsigned int)i < count * 2; i++) {
            effect = fn_800C513C(id, 0, position);
            if (effect) {
                fn_800C52FC(effect, 0x8000, value, 5, 1.0f, 5, scale + scale, 0.0f, 0.0f);
                *(float *)(effect + 0x70) = gravity * -0.29999998f;
                if ((unsigned int)i >= count) {
                    fn_8019D630();
                    speed = 4.0f;
                } else {
                    fn_8019D630();
                    speed = 2.0f;
                }
                speed *= scale;
                direction[0] = 0.0f;
                direction[1] = 0.0f;
                direction[2] = 1.0f;
                angle = (i * 360U / count) * 3.1415927f / 180.0f +
                        ((unsigned int)(short)fn_8019D66C() % ((360U / count) / 2)) * 3.1415927f / 180.0f;
                fn_801C85D8(matrix, 'y', angle);
                fn_801C8A50(matrix, direction, direction);
                fn_801C8CA8(direction, direction, speed);
                *(float *)(effect + 0x58) = direction[0];
                *(float *)(effect + 0x60) = direction[2];
                if ((unsigned int)i >= count)
                    speed = (fn_8019D630() & 1) + 4;
                else
                    speed = (fn_8019D630() & 1) + 2;
                speed *= scale;
                *(float *)(effect + 0x5C) = speed;
                fn_801C8CA8((float *)(effect + 0x58), direction, (float)distance);
                *(float *)(effect + 0x40) += direction[0];
                *(float *)(effect + 0x48) += direction[2];
                fn_800EA3D0(direction, direction);
                if (fn_800E92EC(view, direction) > 0.0f)
                    *(unsigned int *)(effect + 0xD0) |= 4;
            }
        }
    }
}

void fn_8018F408(int id, void *position, float scale, unsigned int value, int flags)
{
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern const float lbl_8020D030[];
    extern const float lbl_8020D034[];
    extern const float lbl_8020D038[];
    extern const float lbl_8020D03C[];
    unsigned char *effect;

    if (id) {
        effect = fn_800C513C(id, 0, position);
        if (effect) {
            fn_800C52FC(effect, 0, value, 255, lbl_8020D030[0], 0, lbl_8020D034[0], scale, lbl_8020D038[0]);
            *(unsigned int *)(effect + 0xD0) |= 0x80;
            if (flags & 1)
                *(unsigned int *)(effect + 0xD0) |= 0x400000;
            *(float *)(effect + 0x74) = lbl_8020D03C[0];
        }
    }
}

void fn_8018F4B8(int unused, void *position, float scale, float speed,
                unsigned int value, float height)
{
    struct EffectIds { int ids[3]; };
    struct SoundIds { int ids[5]; };
    extern const struct EffectIds lbl_8020D040;
    extern const struct SoundIds lbl_8020D04C;
    extern const float lbl_8020D060[], lbl_8020D064[], lbl_8020D068[];
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_8019D630(void);
    extern int fn_80129D10(int, int);
    struct EffectIds effects = lbl_8020D040;
    struct SoundIds sounds = lbl_8020D04C;
    unsigned char *effect;
    unsigned char *extra;

    effect = fn_800C513C(effects.ids[(unsigned char)(fn_8019D630() % 3U)], 0, position);
    if (effect) {
        fn_800C52FC(effect, 0, value, 255, lbl_8020D060[0], 0, scale, speed, lbl_8020D064[0]);
        *(float *)(effect + 0x5C) = lbl_8020D068[0];
        if (fn_8019D630() & 1)
            *(unsigned int *)(effect + 0xD0) |= 4;
        extra = effect + 0x114;
        *(unsigned int *)(extra + 4) |= 3;
        *(float *)(extra + 8) = height;
    }
    fn_80129D10(1, (unsigned short)sounds.ids[(unsigned char)(fn_8019D630() % 5U)]);
}

int fn_8018F640(void *object, int flag, int value, int mode, int finish,
                float x, float y, float angle)
{
    struct Context {
        unsigned char pad0[0x144];
        unsigned int flags[1];
    };
    extern unsigned char *lbl_803381B0;
    extern int fn_8018F740(void *, int, int, int, float, float, float);
    extern int fn_80190690(void *);
    extern int fn_801908C8(void *, int);
    unsigned char *actor = object;

    if (flag != -1 &&
        (((struct Context *)lbl_803381B0)->flags[flag >> 5] &
         (0x80000000U >> (flag & 31))))
        return 1;
    switch (actor[0x91]) {
    case 0:
        if (fn_8018F740(actor, flag, value, mode, x, y, angle)) {
            actor[0x92] = 0;
            actor[0x91]++;
        }
        break;
    case 1:
        if (fn_80190690(actor)) {
            actor[0x92] = 0;
            actor[0x91]++;
        }
        break;
    case 2:
        if (fn_801908C8(actor, finish)) {
            actor[0x92] = 0;
            actor[0x91]++;
            return 1;
        }
        break;
    }
    return 0;
}
