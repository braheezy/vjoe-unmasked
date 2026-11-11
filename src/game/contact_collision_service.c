#include "include_asm.h"

void fn_800DA3EC(void)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80201800[], lbl_80201804[];
    extern int fn_800EA898(void **, int, int);
    extern void fn_800DD574(int, void *);
    extern void fn_800DD4F4(int, void *);
    extern void fn_800DB794(void *, void *);
    extern void fn_800DF928(void);
    extern int fn_8018AFE0(void *);
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern int fn_800DBE2C(int, void *, void *, void *, int, void *, void *, void *, int);
    extern int fn_800DC5D8(int, void *, void *, void *, int, void *, void *, void *, int, void *);
    extern int fn_800DCA78(int, void *, void *, void *, int, void *, void *, void *, int, void *);
    extern void fn_800DD228(void *, float *, float *);
    extern int fn_800DCFA8(void *, float *, float *, unsigned int *, int, unsigned int);
    extern void fn_800DD14C(void *, float *, float *, unsigned int *, int);
    extern int fn_800DCE58(float *, float *, float *, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_800DABA4(void);
    extern void fn_800DB128(void);
    void *objects[256];
    float hit_position[3], start[3], end[3], expanded[3], direction[3];
    short contact_count, secondary_count;
    void *table, *secondary;
    float height;
    void *hit_object, *hit_surface;
    float maximum;
    unsigned int *active = (unsigned int *)(lbl_803381B0 + 0x4c2e0);
    int count, enabled;
    short i, j;
    unsigned char *actor, *probe, *surface;

    count = fn_800EA898(objects, 0x8003, 0x80);
    for (i = 0; i < count; i++) {
        actor = objects[i];
        fn_800DD574(4, actor);
        fn_800DD4F4(4, actor);
        {
            struct CollisionGroup { unsigned char pad[0x80]; short count; };
            struct CollisionGroup *group = (struct CollisionGroup *)(actor + 0x6ec);
            group->count = 0;
        }
    }
    for (i = 0; i < count; i++) {
        for (j = 0; j < count; j++) {
            unsigned char *a = objects[i];
            unsigned char *b = objects[j];
            if (a == b)
                continue;
            if ((*(unsigned int *)(a + 0x8c) & 0x02000000) &&
                (*(unsigned int *)(b + 0x8c) & 0x02000000))
                continue;
            fn_800DB794(a, b);
        }
    }
    fn_800DF928();
    count = fn_800EA898(objects, 0x1003, 0);
    for (i = 0; i < count; i++) {
        actor = objects[i];
        if (fn_8018AFE0(actor))
            continue;
        *(unsigned int *)(actor + 0x2f8) = 0;
        fn_800DDBAC(3, actor, &table, &contact_count);
        if (!(*(unsigned int *)table & 1))
            continue;
        if (*(int *)(actor + 0x250))
            continue;
        if (fn_800DBE2C(actor[0x97], actor + 0x60, actor + 0x25c, table,
                0xff000000, hit_position, actor + 0x308, actor + 0x318,
                *(int *)(actor + 0x5e4))) {
            surface = *(void **)(actor + 0x318);
            if (surface)
                *(unsigned int *)(actor + 0x2f8) = *(unsigned int *)surface;
            else
                *(unsigned int *)(actor + 0x2f8) = 0;
            *(unsigned int *)(actor + 0x174) |= 0x20;
            fn_800DD228(actor, hit_position, (float *)(actor + 0x60));
        }
    }
    count = fn_800EA898(objects, 0x01000003, 0x80);
    for (i = 0; i < count; i++) {
        actor = objects[i];
        if (actor[0x97] != 3 && actor[0x97] != 1)
            continue;
        enabled = 0;
        if (actor[0x97] == 3)
            enabled = *(unsigned short *)(actor + 0x98) == lbl_803381B0[0x52451];
        if (actor[0x97] == 1)
            enabled = 1;
        fn_800DDBAC(3, actor, &table, &contact_count);
        if (!(*(unsigned int *)table & 1))
            continue;
        for (j = 0; j < 4; j++) {
            probe = actor + 0xa18 + j * 0x44;
            if ((*(unsigned int *)(probe + 0x30) & 8) || enabled) {
                if (*(unsigned int *)(probe + 0x30) & 1)
                    fn_800DCFA8(actor, (float *)probe, (float *)(probe + 0x34), (unsigned int *)(probe + 0x3c), 1, 4);
                if (*(unsigned int *)(probe + 0x30) & 2)
                    fn_800DD14C(actor, (float *)probe, (float *)(probe + 0x38), (unsigned int *)(probe + 0x40), 1);
                if (*(unsigned int *)(probe + 0x30) & 4)
                    fn_800DCE58((float *)(probe + 0x18), (float *)(probe + 0xc), (float *)(probe + 0x24), 1);
            }
        }
    }
    count = fn_800EA898(objects, 0x2003, 0);
    for (i = 0; i < count; i++) {
        actor = objects[i];
        if (fn_8018AFE0(actor))
            continue;
        *(unsigned int *)(actor + 0x2fc) = 0;
        *(unsigned int *)(actor + 0x300) = 0;
        fn_800DDBAC(3, actor, &table, &contact_count);
        if (!(*(unsigned int *)table & 1))
            continue;
        fn_800DDBAC(4, actor, &secondary, &secondary_count);
        if (!(*(unsigned int *)secondary & 1))
            secondary = 0;
        fn_801C8A50(*(float **)(actor + 0x254), (float *)(actor + 0x60), start);
        fn_801C8A50(*(float **)(actor + 0x254), (float *)(actor + 0x25c), end);
        *(unsigned int *)(actor + 0x310) = *(unsigned int *)(actor + 0x30c);
        *(float *)(actor + 0x2d8) = *(float *)(actor + 0x2d4);
        fn_800DC5D8(actor[0x97], start, end, table, 0xff000000,
                actor + 0x2d4, actor + 0x30c, actor + 0x31c,
                *(int *)(actor + 0x5e4), actor + 0x2dc);
        if ((actor[0x97] == 1 || actor[0x97] == 3) &&
                *(float *)(actor + 0x64) <= *(float *)(actor + 0x2d8) &&
                *(float *)(actor + 0x2d8) > *(float *)(actor + 0x2d4) &&
                (start[0] != end[0] || start[2] != end[2])) {
            fn_801C8C84(start, end, direction);
            direction[1] = lbl_80201800[0];
            fn_800EA3D0(direction, direction);
            fn_801C8CA8(direction, direction, *(float *)((unsigned char *)table + 0x1c));
            fn_801C8C60(start, direction, expanded);
            fn_800DC5D8(actor[0x97], expanded, end, table, 0xff000000,
                &height, &hit_object, &hit_surface, *(int *)(actor + 0x5e4), &maximum);
            if (height > *(float *)(actor + 0x2d8)) {
                *(float *)(actor + 0x2d4) = height;
                *(void **)(actor + 0x30c) = hit_object;
                *(void **)(actor + 0x31c) = hit_surface;
                *(float *)(actor + 0x2dc) = maximum;
            }
        }
        surface = *(void **)(actor + 0x31c);
        if (surface)
            *(unsigned int *)(actor + 0x2fc) = *(unsigned int *)surface;
        else
            *(unsigned int *)(actor + 0x2fc) = 0;
        if (*(int *)(actor + 0x250)) {
            *(float *)(actor + 0x2e0) = lbl_80201804[0];
            *(void **)(actor + 0x314) = 0;
            *(void **)(actor + 0x320) = 0;
            *(int *)(actor + 0x5e4) = 0;
        } else {
            *(float *)(actor + 0x2e4) = *(float *)(actor + 0x2e0);
            fn_800DCA78(actor[0x97], start, end, table, 0xff000000,
                actor + 0x2e0, actor + 0x314, actor + 0x320,
                *(int *)(actor + 0x5e4), secondary);
            surface = *(void **)(actor + 0x320);
            if (surface)
                *(unsigned int *)(actor + 0x300) = *(unsigned int *)surface;
            else
                *(unsigned int *)(actor + 0x300) = 0;
            if (*(float *)(actor + 0x2d4) >= *(float *)(actor + 0x2e0)) {
                if (start[1] > end[1])
                    *(float *)(actor + 0x2d4) = *(float *)(actor + 0x2d8);
                else
                    *(float *)(actor + 0x2e0) = *(float *)(actor + 0x2e4);
                surface = *(void **)(actor + 0x314);
                if (surface && surface[4])
                    *(float *)(actor + 0x2e0) = *(float *)(actor + 0x2e4);
                surface = *(void **)(actor + 0x30c);
                if (surface && surface[4])
                    *(float *)(actor + 0x2d4) = *(float *)(actor + 0x2d8);
            }
        }
    }
    fn_800DABA4();
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); i++) {
        if ((active[i >> 5] >> (i & 31)) & 1) {
            probe = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
            table = probe + 0x300;
            if (*(unsigned int *)table & 1) {
                if (*(unsigned int *)(probe + 0xd0) & 0x20000)
                    fn_800DC5D8(7, probe + 0x40, probe + 0x4c, table, 0xff000000,
                        probe + 0x364, probe + 0x374, probe + 0x380,
                        *(int *)(probe + 0x360), probe + 0x368);
                if (*(unsigned int *)(probe + 0xd0) & 0x40000)
                    fn_800DCA78(7, probe + 0x40, probe + 0x4c, table, 0xff000000,
                        probe + 0x36c, probe + 0x378, probe + 0x384,
                        *(int *)(probe + 0x360), 0);
            }
        }
    }
    fn_800DB128();
}

void fn_800DAB60(void)
{
    extern void fn_800DF928(void);
    extern void fn_800DAD44(void);
    extern void fn_800DAF24(void);
    extern unsigned char *lbl_803381B0;

    fn_800DF928();
    fn_800DAD44();
    if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000) &&
        !(*(unsigned int *)(lbl_803381B0 + 0xa78) & 0x01000000)) {
        fn_800DAF24();
    }
}

void fn_800DABA4(void)
{
    extern int fn_800EA898(void **, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern int fn_800DC5D8(int, void *, void *, void *, int, void *, void *, void *, int, void *);
    void *objects[256];
    float position[3];
    unsigned char record[0x60];
    void *contact;
    unsigned char *surface;
    float hit;
    int count;
    short i;
    unsigned char *actor, *node, *child, *state;
    float angle;

    count = fn_800EA898(objects, 0x2003, 0x80);
    for (i = 0; i < count; i++) {
        actor = objects[i];
        state = *(void **)(actor + 0x31c);
        if (state)
            angle = *(float *)(state + 0x18);
        else
            angle = 0.0f;
        for (node = *(void **)(actor + 0x84); node; node = *(void **)(node + 0x84)) {
            if (*(unsigned int *)(node + 0xc4) & 4) {
                child = *(void **)(*(unsigned char **)(node + 0x84) + 0x84);
                if (angle < 0.1745329350233078f) {
                    *(float *)(child + 0xfc) = *(float *)(actor + 0x2d4);
                } else {
                    *(float *)(record + 4) = 0.0f;
                    *(float *)(record + 8) = 0.0f;
                    *(float *)(record + 0xc) = 0.0f;
                    *(float *)(record + 0x1c) = 0.0f;
                    *(float *)(record + 0x20) = 0.0f;
                    *(float *)(record + 0x24) = 0.0f;
                    fn_800EA618(record + 0x28, 0, 0);
                    position[0] = *(float *)(child + 0xa0);
                    position[1] = -32000.0f;
                    position[2] = *(float *)(child + 0xa8);
                    fn_800DC5D8(3, child + 0xa0, position, record, 0xff000000,
                                child + 0xfc, &contact, &surface, 0, &hit);
                    if (surface && *(float *)(child + 0xfc) > *(float *)(actor + 0x2d4) &&
                        *(float *)(surface + 0x18) > 0.5235987901687622f)
                        *(float *)(child + 0xfc) = *(float *)(actor + 0x2d4);
                }
            }
        }
    }
}

void fn_800DAD44(void)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern int fn_800DC5D8(int, void *, void *, void *, int, void *, void *, void *, int, void *);
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned char *state = context + 0x1988;
    float hit;
    void *table;
    short count;
    unsigned int *entry;

    fn_800DDBAC(3, player, &table, &count);
    fn_800DC5D8(player[0x97], player + 0x60, player + 0x25c, table,
                0xff0000, context + 0x1bd8, context + 0x1c78,
                context + 0x1c7c, 1, &hit);
    entry = *(unsigned int **)(state + 0x2f4);
    if (entry) {
        *(unsigned int *)(state + 0x2ec) = *entry;
    } else {
        *(unsigned int *)(state + 0x2ec) = 0;
    }
}

int fn_800DADDC(int mode, float threshold)
{
    typedef struct { float x, y, z; } ContactPosition;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80201818[];
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern void fn_800034A4(void);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004214(void);
    extern void fn_80005108(int, int);
    extern void fn_800041B8(void);
    unsigned char *context = lbl_803381B0;
    unsigned char *state = context + 0x1988;
    ContactPosition a, b;

    if (*(unsigned int *)(context + 0xa78) & 0x00800000)
        return 0;
    a = *(ContactPosition *)(context + 0x19e8);
    b = *(ContactPosition *)(context + 0x1adc);
    if (mode == 1) {
        if (*(short *)(state + 0x2e8))
            return 0;
        a.y = lbl_80201818[0];
        b.y = lbl_80201818[0];
    }
    if (mode == 2) {
        if (*(short *)(state + 0x2ea))
            return 0;
        a.x = lbl_80201818[0];
        a.z = lbl_80201818[0];
        b.x = lbl_80201818[0];
        b.z = lbl_80201818[0];
    }
    if (func_801B5900(fn_800E90A4((float *)&a, (float *)&b)) > threshold) {
        fn_800034A4();
        fn_800050EC(0, 2, 0);
        fn_80004214();
        fn_80005108(0, 1);
        fn_800041B8();
        if (mode == 1)
            *(short *)(state + 0x2e8) = 20;
        if (mode == 2)
            *(short *)(state + 0x2ea) = 20;
        return 1;
    }
    return 0;
}

void fn_800DAF24(void)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020181C[], lbl_80201820[], lbl_80201824[], lbl_80201828[], lbl_8020182C[];
    extern int fn_800DADDC(int, float);
    extern void fn_800EA618(void *, void *, int);
    extern int fn_800DBE2C(int, void *, void *, void *, int, void *, void *, void *, int);
    extern int fn_800DC5D8(int, void *, void *, void *, int, void *, void *, void *, int, void *);
    extern int fn_800DCA78(int, void *, void *, void *, int, void *, void *, void *, int, void *);
    extern void fn_800041B8(void);
    unsigned char *context = lbl_803381B0;
    unsigned char *state = context + 0x1988;
    unsigned char record[0x60];
    float position[3];
    float hit;
    float lower, upper;

    --*(unsigned short *)(state + 0x2e8);
    if (*(unsigned short *)(state + 0x2e8) & 0x8000)
        *(unsigned short *)(state + 0x2e8) = 0;
    --*(unsigned short *)(state + 0x2ea);
    if (*(unsigned short *)(state + 0x2ea) & 0x8000)
        *(unsigned short *)(state + 0x2ea) = 0;
    if (fn_800DADDC(0, lbl_8020181C[0]))
        return;
    *(float *)(record + 4) = lbl_80201820[0];
    *(float *)(record + 8) = lbl_80201820[0];
    *(float *)(record + 0xc) = lbl_80201820[0];
    *(float *)(record + 0x1c) = lbl_80201824[0];
    *(float *)(record + 0x20) = lbl_80201824[0];
    *(float *)(record + 0x24) = lbl_80201820[0];
    fn_800EA618(record + 0x28, 0, 0);
    if (!(*(unsigned int *)(lbl_803381B0 + 0xa78) & 0x80000)) {
        if (fn_800DBE2C(6, context + 0x19e8, context + 0x1ac4, record,
                         0xff0000, position, context + 0x1c88, context + 0x1c8c, 0)) {
            *(float *)(state + 0x60) = position[0];
            *(float *)(state + 0x68) = position[2];
            if (fn_800DADDC(1, lbl_80201828[0]))
                return;
        }
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0xa78) & 0x40000)) {
        fn_800DC5D8(6, state + 0x60, state + 0x13c, record, 0xff0000,
                    state + 0x258, state + 0x308, state + 0x30c, 0, &hit);
        fn_800DCA78(6, state + 0x60, state + 0x13c, record, 0xff0000,
                    state + 0x25c, state + 0x310, state + 0x314, 0, 0);
        lower = *(float *)(state + 0x258) + lbl_80201824[0];
        upper = *(float *)(state + 0x25c) - lbl_80201824[0];
        if (*(float *)(state + 0x64) < lower) {
            *(float *)(state + 0x64) = lower;
            if (fn_800DADDC(2, lbl_8020182C[0]))
                return;
        }
        if (*(float *)(state + 0x64) > upper) {
            *(float *)(state + 0x64) = upper;
            if (fn_800DADDC(2, lbl_8020182C[0]))
                return;
        }
    }
    fn_800041B8();
}

void fn_800DB128(void)
{
    typedef struct {
        void *first[16];
        void *second[16];
        void *third[16];
        void *fourth[16];
        short first_count;
        short second_count;
    } ContactPairs;
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern int fn_8018D884(void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern int fn_800DDCC4(float *, float *, float, float);
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    float position_a[3], position_b[3];
    short count_a, count_b;
    void *table_a, *table_b;
    unsigned char *a, *b;
    unsigned char *actor_a, *actor_b;
    short i;
    int hit;
    unsigned int mask;
    ContactPairs *pairs;

    fn_800DDBAC(0, 0, &table_a, &count_a);
    fn_800DDBAC(1, 0, &table_b, &count_b);
    for (a = table_a, i = 0; a < (unsigned char *)table_a + count_a * 0x60; a += 0x60, i++) {
        if (!(*(unsigned int *)a & 1))
            break;
    }
    count_a = i;
    for (b = table_b, i = 0; b < (unsigned char *)table_b + count_b * 0x60; b += 0x60, i++) {
        if (!(*(unsigned int *)b & 1))
            break;
    }
    count_b = i;
    for (a = table_a; a < (unsigned char *)table_a + count_a * 0x60; a += 0x60) {
        for (b = table_b; b < (unsigned char *)table_b + count_b * 0x60; b += 0x60) {
            if (!(*(unsigned int *)a & 1))
                continue;
            if (!(*(unsigned int *)b & 1))
                continue;
            mask = *(unsigned int *)(b + 0x58) & 15;
            if (!(*(unsigned int *)(a + 0x38) & mask))
                continue;
            if ((*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000) &&
                !(*(unsigned int *)(*(unsigned char **)(b + 0x28) + 0x178) & 0x10000))
                continue;
            if (!(*(unsigned int *)(a + 0x38) & 0x8000)) {
                unsigned char *owner_a = *(void **)(a + 0x28);
                unsigned char *owner_b = *(void **)(b + 0x28);
                if (owner_a == owner_b)
                    continue;
                if (*(void **)(owner_a + 0x7a4) && *(void **)(owner_a + 0x7a4) == owner_b)
                    continue;
            }
            if ((*(unsigned int *)(a + 0x38) & 0x20000) &&
                (*(unsigned int *)(b + 0x38) & 0x20000))
                continue;
            actor_b = *(void **)(b + 0x28);
            if (!(*(unsigned int *)(actor_b + 0x8c) & 0x20000))
                continue;
            if (fn_8018D884(actor_b))
                continue;
            actor_a = *(void **)(a + 0x28);
            if (!(*(unsigned int *)(actor_a + 0x8c) & 1))
                continue;
            actor_b = *(void **)(b + 0x28);
            if (!(*(unsigned int *)(actor_b + 0x8c) & 1))
                continue;
            fn_801C8A50(*(float **)(a + 0x2c), (float *)(a + 4), position_a);
            fn_801C8A50(*(float **)(b + 0x2c), (float *)(b + 4), position_b);
            if ((*(unsigned int *)(a + 0x5c) & 0x800) && *(void **)(b + 0x28) &&
                *(void **)(a + 0x34) != *(void **)(b + 0x28))
                continue;
            hit = 0;
            if (a[0x3c] == 0 && b[0x3c] == 0)
                hit = fn_800DDCC4(position_a, position_b, *(float *)(a + 0x1c), *(float *)(b + 0x1c));
            if (!hit)
                continue;
            actor_a = *(void **)(a + 0x28);
            if (*(short *)(actor_a + 0x6e8) > 15)
                continue;
            actor_b = *(void **)(b + 0x28);
            if (*(short *)(actor_b + 0x6ea) > 15)
                continue;
            pairs = (ContactPairs *)(actor_a + 0x5e8);
            pairs->first[pairs->first_count] = a;
            pairs->second[pairs->first_count] = b;
            pairs->first_count++;
            actor_b = *(void **)(b + 0x28);
            pairs = (ContactPairs *)(actor_b + 0x5e8);
            pairs->third[pairs->second_count] = b;
            pairs->fourth[pairs->second_count] = a;
            pairs->second_count++;
            if ((*(unsigned int *)(a + 0x38) & 2) && actor_a != lbl_802C6280) {
                pairs = (ContactPairs *)(lbl_802C6280 + 0x5e8);
                pairs->first[pairs->first_count] = a;
                pairs->second[pairs->first_count] = b;
                pairs->first_count++;
            }
        }
    }
}

void fn_800DB468(int kind, void *actor)
{
    typedef struct { float x, y, z; } Position;
    typedef struct { float data[12]; } Matrix;
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern void *fn_8019D610(void *, int);
    extern void fn_800F8B00(float *, void *, float *, float *, float *, int);
    extern unsigned int fn_801C84E0(float *, float *);
    Position position, rotation;
    Matrix matrix;
    short count;
    void *table;
    unsigned char *entry;
    unsigned char *owner;
    float *output;

    fn_800DDBAC(kind, actor, &table, &count);
    output = (float *)0x805c8000;
    owner = *(unsigned char **)((unsigned char *)actor + 0x250);
    for (entry = table; entry < (unsigned char *)table + count * 0x60; entry += 0x60) {
        if (*(unsigned int *)entry & 1) {
            position = *(Position *)(entry + 4);
            rotation = *(Position *)(entry + 0x10);
            matrix = **(Matrix **)(entry + 0x2c);
            if ((*(unsigned int *)(owner + 0x178) & 0x02000000) &&
                *(int *)(entry + 0x30) == -2) {
                matrix = *(Matrix *)fn_8019D610(*(void **)(owner + 0x84), 0);
                position.x += 0.0f;
                position.y -= 50.0f;
                position.z += 0.0f;
            }
            fn_800F8B00(output, &matrix, (float *)&position, (float *)&rotation, 0, 0);
            fn_801C84E0(output, output + 12);
            output += 24;
        }
    }
}

void fn_800DB65C(int kind, void *actor, float *point, float *out)
{
    typedef struct { float x, y, z; } ContactPoint;
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern int fn_800DE3A8(float *, float *, float *, float *, float *, float *);
    extern int fn_800DE4D4(float *, float *, float *, float *, float *);
    void *table;
    short count;
    ContactPoint position;
    float zero1[3];
    float zero2[3];
    unsigned char *record;
    float *matrix;

    fn_800DDBAC(kind, actor, &table, &count);
    matrix = (float *)0x805c8000;
    position = *(ContactPoint *)point;
    for (record = table; record < (unsigned char *)table + count * 0x60; record += 0x60) {
        if (*(unsigned int *)record & 1) {
            switch (*(signed char *)(record + 0x3c)) {
            case 0:
                zero1[0] = 0.0f;
                zero1[1] = 0.0f;
                zero1[2] = 0.0f;
                zero2[0] = 0.0f;
                zero2[1] = 0.0f;
                zero2[2] = 0.0f;
                fn_800DE3A8((float *)&position, matrix, zero1, zero2,
                             (float *)(record + 0x1c), (float *)&position);
                break;
            case 1:
                fn_800DE4D4((float *)&position, matrix, matrix + 12,
                             (float *)(record + 0x1c), (float *)&position);
                break;
            }
            matrix += 24;
        }
    }
    *(ContactPoint *)out = position;
}

void fn_800DB794(void *actor_a, void *actor_b)
{
    typedef struct { float x, y, z; } Position;
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern int fn_800DDD14(float *, float *, float, float, float, float, float *);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800DBCE8(void *, void *, void *, void *, float *, float *);
    typedef struct { unsigned int pad:28; unsigned int mask:4; } ContactMask;
    Position pa, pb, qa, qb, overlap;
    Position da, db, average, wa, wb, sum, ab, ba, old_a, old_b;
    short count_a, count_b;
    void *table_a, *table_b;
    unsigned char *a, *b;
    unsigned char *object_a = actor_a, *object_b = actor_b;
    float total, ma, mb;

    fn_800DDBAC(4, object_a, &table_a, &count_a);
    fn_800DDBAC(4, object_b, &table_b, &count_b);
    for (a = table_a; a < (unsigned char *)table_a + count_a * 0x60; a += 0x60) {
        if (!(*(unsigned int *)a & 1)) continue;
        for (b = table_b; b < (unsigned char *)table_b + count_b * 0x60; b += 0x60) {
            if (!(*(unsigned int *)b & 1)) continue;
            pa = *(Position *)(a + 0x40);
            pb = *(Position *)(b + 0x40);
            if (!(*(unsigned int *)(a + 0x38) & ((ContactMask *)(b + 0x58))->mask)) continue;
            if (!(*(unsigned int *)(b + 0x38) & ((ContactMask *)(a + 0x58))->mask)) continue;
            if (a[0x3c] != 1) continue;
            if (b[0x3c] != 1) continue;
            if (!fn_800DDD14((float *)&pa, (float *)&pb,
                *(float *)(a + 0x1c), *(float *)(a + 0x20),
                *(float *)(b + 0x1c), *(float *)(b + 0x20), (float *)&overlap)) continue;
            pa.y = 0.0f;
            pb.y = 0.0f;
            overlap.y = 0.0f;
            old_a = *(Position *)(object_a + 0x60);
            old_b = *(Position *)(object_b + 0x60);
            ma = fn_800E90EC(a + 0x4c, a + 0x40);
            mb = fn_800E90EC(b + 0x4c, b + 0x40);
            total = ma + mb;
            if (pa.x == pb.x && pa.z == pb.z) {
                ma = 0.5f;
                mb = 0.5f;
                ab.x = 1.0f;
                ab.y = 0.0f;
                ab.z = 1.0f;
                ba.x = -1.0f;
                ba.y = 0.0f;
                ba.z = -1.0f;
            } else if (total <= 0.00000011920928955078125f) {
                ma = 0.5f;
                mb = 0.5f;
                fn_801C8C84((float *)&pa, (float *)&pb, (float *)&ab);
                fn_801C8C84((float *)&pb, (float *)&pa, (float *)&ba);
            } else {
                ma /= total;
                mb /= total;
                fn_801C8C84((float *)&pa, (float *)&pb, (float *)&ab);
                fn_801C8C84((float *)&pb, (float *)&pa, (float *)&ba);
            }
            if ((*(unsigned int *)(object_a + 0x8c) & 0x10000) &&
                !(*(unsigned int *)(object_b + 0x8c) & 0x10000)) {
                mb += ma;
                ma = 0.0f;
                ab.x = 0.0f;
                ab.y = 0.0f;
                ab.z = 0.0f;
            }
            if (!(*(unsigned int *)(object_a + 0x8c) & 0x10000) &&
                (*(unsigned int *)(object_b + 0x8c) & 0x10000)) {
                ma += mb;
                mb = 0.0f;
                ba.x = 0.0f;
                ba.y = 0.0f;
                ba.z = 0.0f;
            }
            total = func_801B5900(overlap.x * overlap.x + overlap.y * overlap.y + overlap.z * overlap.z);
            ab.y = 0.0f;
            ba.y = 0.0f;
            fn_800EA3D0((float *)&ab, (float *)&ab);
            fn_800EA3D0((float *)&ba, (float *)&ba);
            fn_801C8CA8((float *)&ab, (float *)&ab, total * ma);
            fn_801C8CA8((float *)&ba, (float *)&ba, total * mb);
            fn_801C8C60((float *)&pa, (float *)&ab, (float *)&qa);
            fn_801C8C60((float *)&pb, (float *)&ba, (float *)&qb);
            if (!(*(unsigned int *)(object_a + 0x8c) & 0x10000) &&
                !(*(unsigned int *)(object_b + 0x8c) & 0x10000)) {
                float weight_sum;
                fn_801C8C84((float *)&pa, (float *)&qa, (float *)&da);
                fn_801C8C84((float *)&pb, (float *)&qb, (float *)&db);
                fn_801C8CA8((float *)&da, (float *)&wa, *(float *)(object_a + 0x2e8));
                fn_801C8CA8((float *)&db, (float *)&wb, *(float *)(object_b + 0x2e8));
                fn_801C8C60((float *)&wa, (float *)&wb, (float *)&sum);
                weight_sum = *(float *)(object_a + 0x2e8) + *(float *)(object_b + 0x2e8);
                average.x = sum.x / weight_sum;
                average.y = sum.y / weight_sum;
                average.z = sum.z / weight_sum;
                pa.x = qa.x + average.x;
                pa.z = qa.z + average.z;
                pb.x = qb.x + average.x;
                pb.z = qb.z + average.z;
            } else {
                pa = qa;
                pb = qb;
            }
            fn_800DBCE8(object_a, object_b, a, b, (float *)&pa, (float *)&old_a);
            fn_800DBCE8(object_b, object_a, b, a, (float *)&pb, (float *)&old_b);
        }
    }
}

void fn_800DBCE8(void *actor, void *other_actor, void *contact, void *other_contact,
                  float *position, float *previous)
{
    extern float fn_800E9F74(float, int);
    extern void fn_800DD228(void *, float *, float *);
    extern void fn_800DD4F4(int, void *);
    unsigned char *object = actor;
    unsigned char *other = other_actor;
    unsigned char *record = contact;
    typedef struct {
        void *contact[16];
        void *other_contact[16];
        short count;
    } ContactHistory;
    ContactHistory *history;

    *(unsigned int *)(object + 0x174) |= 1;
    switch (other[0x97]) {
    case 1: *(unsigned int *)(object + 0x174) |= 2; break;
    case 3: *(unsigned int *)(object + 0x174) |= 4; break;
    case 4: *(unsigned int *)(object + 0x174) |= 8; break;
    default: *(unsigned int *)(object + 0x174) |= 0x10; break;
    }
    *(float *)(object + 0x60) += position[0] - *(float *)(record + 0x40);
    *(float *)(object + 0x68) += position[2] - *(float *)(record + 0x48);
    *(float *)(object + 0x60) = fn_800E9F74(*(float *)(object + 0x60), 3);
    *(float *)(object + 0x64) = fn_800E9F74(*(float *)(object + 0x64), 3);
    *(float *)(object + 0x68) = fn_800E9F74(*(float *)(object + 0x68), 3);
    fn_800DD228(object, (float *)(object + 0x60), previous);
    history = (ContactHistory *)(object + 0x6ec);
    history->contact[history->count] = contact;
    history->other_contact[history->count] = other_contact;
    if (++history->count > 15)
        history->count = 15;
    fn_800DD4F4(4, object);
}

int fn_800DBE2C(int kind, void *start_arg, void *end_arg, void *contact_arg,
                int mask, void *position_arg, void *object_arg, void *surface_arg,
                int flags)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80201850[], lbl_80201854[], lbl_80201858[], lbl_8020185C[];
    extern const double lbl_80201860[];
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800DC4DC(float *, float *, float *, float *, float *);
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern float fn_800DF310(void *, float *, float *, float *);
    extern float fn_800DF370(float *, float *, float *, float *, float *);
    extern float fn_800DF3D0(float *, float *, float *, float *, float *);
    extern int fn_800DDE20(float *, float *, float, float, float *, float *, float *, float *);
    extern int fn_800DEA40(float *, float *, float *, float *, float *, float *, int);
    extern float fn_800E9F74(float, int);
    Position intersection, best, end, start, center;
    float radius;
    unsigned char *contact = contact_arg;
    unsigned char *object, *mesh, *surface, *vertices;
    unsigned char *actor, *root;
    void *best_object = 0, *best_surface = 0;
    float distance, hit_distance;
    unsigned int material;
    short i, j, priority;

    fn_801C8C60(start_arg, (float *)(contact + 4), (float *)&start);
    fn_801C8C60(end_arg, (float *)(contact + 4), (float *)&end);
    start.y += lbl_80201850[0];
    end.y += lbl_80201850[0];
    fn_800DC4DC((float *)&start, (float *)&end, (float *)contact, (float *)&center, &radius);
    best = *(Position *)start_arg;
    distance = lbl_80201854[0];
    for (i = 0; i < *(int *)(lbl_803381B0 + 0x50); i++) {
        object = *(unsigned char **)(lbl_803381B0 + 0x1c) + i * 0x54;
        if ((*(unsigned int *)object & 0x04000003) != 0x04000003)
            continue;
        if (object[5]) {
            object[4] = object[5];
            continue;
        }
        actor = *(unsigned char **)(object + 8);
        if (actor) {
            if (*(float *)(actor + 0x60) != *(float *)(actor + 0x25c) ||
                *(float *)(actor + 0x64) != *(float *)(actor + 0x260) ||
                *(float *)(actor + 0x68) != *(float *)(actor + 0x264))
                object[4] = 3;
            else
                object[4] = 2;
        } else {
            object[4] = 0;
        }
    }
    for (priority = 3; priority >= 0; priority--) {
        for (i = 0; i < *(int *)(lbl_803381B0 + 0x50); i++) {
            object = *(unsigned char **)(lbl_803381B0 + 0x1c) + i * 0x54;
            if (object[4] != priority)
                continue;
            if (flags & 0x20) {
                i = 0;
                priority = 0;
            }
            object = *(unsigned char **)(lbl_803381B0 + 0x1c) + i * 0x54;
            if ((*(unsigned int *)object & 0x04000003) != 0x04000003)
                continue;
            mesh = object + 0x14;
            vertices = *(unsigned char **)(mesh + 0xc);
            surface = *(unsigned char **)(mesh + 4);
            if (fn_800E90A4((float *)(object + 0x24), (float *)&center) >
                (*(float *)(mesh + 0x1c) + radius) * (*(float *)(mesh + 0x1c) + radius))
                continue;
            if (*(void **)(contact + 0x2c) != lbl_803381B0 + 0x4e1bc &&
                *(void **)(contact + 0x2c) == *(void **)(object + 0xc))
                continue;
            actor = *(unsigned char **)(contact + 0x28);
            if (actor && *(unsigned char **)(actor + 0x7a4)) {
                root = *(unsigned char **)(object + 8);
                if (root) {
                    j = 0;
                    while (*(unsigned char **)(root + 0x250)) {
                        root = *(unsigned char **)(root + 0x250);
                        if (++j > 999)
                            goto owner_chain_done;
                    }
owner_chain_done:
                    if (*(unsigned char **)(actor + 0x7a4) == root)
                        continue;
                }
            }
            for (j = 0; j < *(int *)mesh; j++, surface += 0x48) {
                if (!(flags & 8) && *(float *)(surface + 0x18) < lbl_80201858[0])
                    continue;
                if (!(*(unsigned int *)surface & mask))
                    continue;
                if (fn_800E90A4((float *)(surface + 0x1c), (float *)&center) >
                    (*(float *)(surface + 0x28) + radius) * (*(float *)(surface + 0x28) + radius))
                    continue;
                if (fn_800DF310(&end,
                        (float *)(vertices + *(short *)(surface + 4) * 12),
                        (float *)(vertices + *(short *)(surface + 6) * 12),
                        (float *)(vertices + *(short *)(surface + 8) * 12)) < lbl_8020185C[0])
                    continue;
                if (fn_800DF370((float *)&end, (float *)&start,
                        (float *)(vertices + *(short *)(surface + 4) * 12),
                        (float *)(vertices + *(short *)(surface + 6) * 12),
                        (float *)(vertices + *(short *)(surface + 8) * 12)) > lbl_8020185C[0])
                    continue;
                if (fn_800DF3D0((float *)&end, (float *)&start,
                        (float *)(vertices + *(short *)(surface + 4) * 12),
                        (float *)(vertices + *(short *)(surface + 6) * 12),
                        (float *)(vertices + *(short *)(surface + 8) * 12)) != lbl_8020185C[0])
                    continue;
                material = *(unsigned int *)surface & 0xff00;
                if (material == 0xff00 && kind == 3)
                    continue;
                if (material == 0x7f00 && kind == 1)
                    continue;
                if (material == 0x3f00 && (flags & 0x80))
                    continue;
                if (!(flags & 0x10)) {
                    if (!fn_800DDE20((float *)&end, (float *)&start,
                            *(float *)(contact + 0x1c), *(float *)(contact + 0x20),
                            (float *)(vertices + *(short *)(surface + 4) * 12),
                            (float *)(vertices + *(short *)(surface + 6) * 12),
                            (float *)(vertices + *(short *)(surface + 8) * 12), (float *)&intersection))
                        continue;
                    hit_distance = func_801B5900(fn_800E90A4((float *)&intersection, (float *)&end));
                    if (distance > hit_distance) {
                        best = intersection;
                        distance = hit_distance;
                        best_object = object;
                        best_surface = surface;
                        start = intersection;
                        fn_800DC4DC((float *)&start, (float *)&end, (float *)contact, (float *)&center, &radius);
                    }
                } else {
                    if (!fn_800DEA40((float *)&end, (float *)&start,
                            (float *)(vertices + *(short *)(surface + 4) * 12),
                            (float *)(vertices + *(short *)(surface + 6) * 12),
                            (float *)(vertices + *(short *)(surface + 8) * 12), (float *)&intersection, 0))
                        continue;
                    hit_distance = func_801B5900(fn_800E90A4((float *)&intersection, (float *)&end));
                    if (distance > hit_distance) {
                        best = intersection;
                        distance = hit_distance;
                        best_object = object;
                        best_surface = surface;
                        start = intersection;
                        fn_800DC4DC((float *)&start, (float *)&end, (float *)contact, (float *)&center, &radius);
                    }
                }
            }
            if (flags & 0x20)
                break;
        }
    }
    best.x = fn_800E9F74(best.x, 3);
    best.y = fn_800E9F74(best.y, 3);
    best.z = fn_800E9F74(best.z, 3);
    *(Position *)position_arg = best;
    *(void **)object_arg = best_object;
    *(void **)surface_arg = best_surface;
    if (best_object) {
        if (__builtin_fabs(((Position *)start_arg)->x - best.x) <= lbl_80201860[0] &&
            __builtin_fabs(((Position *)start_arg)->z - best.z) <= lbl_80201860[0])
            return 0;
        return 1;
    }
    return 0;
}

void fn_800DC4DC(float *start, float *end, float *bounds, float *center, float *radius)
{
    extern float func_801B5900(float);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern float fn_800E90A4(float *, float *);
    extern const float lbl_80201868[];
    float direction[3];
    float expanded_start[3];
    float expanded_end[3];
    float extent;

    extent = func_801B5900(bounds[7] * bounds[7] + bounds[8] * bounds[8]);
    fn_801C8C84(start, end, direction);
    fn_800EA3D0(direction, direction);
    fn_801C8CA8(direction, direction, extent);
    fn_801C8C60(start, direction, expanded_start);
    fn_801C8C84(end, direction, expanded_end);
    center[0] = (expanded_start[0] - expanded_end[0]) * lbl_80201868[0] + expanded_end[0];
    center[1] = (expanded_start[1] - expanded_end[1]) * lbl_80201868[0] + expanded_end[1];
    center[2] = (expanded_start[2] - expanded_end[2]) * lbl_80201868[0] + expanded_end[2];
    *radius = func_801B5900(fn_800E90A4(center, expanded_end));
}

int fn_800DC5D8(int kind, void *start_arg, void *end_arg, void *contact_arg,
                int mask, void *height_arg, void *object_arg, void *surface_arg,
                int flags, void *maximum_arg)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern const double lbl_80201870[];
    extern const float lbl_80201878[], lbl_8020187C[], lbl_80201880[];
    extern const float lbl_80201884[], lbl_80201888[], lbl_8020188C[], lbl_80201890[];
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern float fn_800DF310(void *, float *, float *, float *);
    extern int fn_800DEA40(float *, float *, float *, float *, float *, float *, int);
    extern float fn_800E9F74(float, int);
    Position intersection, high, low, copy;
    Position *start = start_arg, *end = end_arg;
    unsigned char *contact = contact_arg;
    unsigned char *object, *mesh, *surface, *vertices;
    unsigned char *owner, *root;
    void *best_object, *best_surface;
    float margin, offset, height, maximum;
    unsigned int material;
    short i, j;

    if (__builtin_fabs(start->y - end->y) > lbl_80201870[0])
        margin = lbl_80201878[0];
    else
        margin = lbl_8020187C[0];
    if (func_801B5900(fn_800E90EC(start, end)) >= lbl_80201880[0])
        margin = lbl_80201878[0];
    if (flags & 0x40)
        margin = lbl_80201878[0];
    high = *start;
    low = *start;
    high.y = lbl_80201884[0];
    low.y = lbl_80201888[0];
    offset = *(float *)(contact + 8) - *(float *)(contact + 0x20);
    margin = (start->y > end->y ? start->y + margin : end->y + margin) + offset;
    copy = *start;
    best_object = 0;
    best_surface = 0;
    height = maximum = lbl_80201888[0];
    for (i = 0; i < *(int *)(lbl_803381B0 + 0x50); i++) {
        if (i > 0 && (flags & 0x20))
            break;
        object = *(unsigned char **)(lbl_803381B0 + 0x1c) + i * 0x54;
        if ((*(unsigned int *)object & 0x04000003) != 0x04000003)
            continue;
        mesh = object + 0x14;
        vertices = *(unsigned char **)(mesh + 0xc);
        surface = *(unsigned char **)(mesh + 4);
        if (*(float *)(mesh + 0x34) > margin)
            continue;
        if (*(float *)(mesh + 0x28) < height)
            continue;
        if (*(void **)(contact + 0x2c) != lbl_803381B0 + 0x4e1bc &&
            *(void **)(contact + 0x2c) == *(void **)(object + 0xc))
            continue;
        owner = *(unsigned char **)(contact + 0x28);
        if (owner && *(unsigned char **)(owner + 0x7a4)) {
            root = *(unsigned char **)(object + 8);
            if (root) {
                j = 0;
                while (*(unsigned char **)(root + 0x250)) {
                    root = *(unsigned char **)(root + 0x250);
                    if (++j > 999)
                        goto owner_chain_done;
                }
owner_chain_done:
                if (*(unsigned char **)(owner + 0x7a4) == root)
                    continue;
            }
        }
        for (j = 0; j < *(int *)mesh; j++, surface += 0x48) {
            if (*(float *)(surface + 0x18) >= lbl_8020188C[0])
                continue;
            if (!(*(unsigned int *)surface & mask))
                continue;
            if (*(float *)(surface + 0x40) > margin)
                continue;
            if (*(float *)(surface + 0x34) < height)
                continue;
            if (fn_800E90EC(surface + 0x1c, &high) >
                *(float *)(surface + 0x2c) * *(float *)(surface + 0x2c))
                continue;
            if (fn_800DF310(&high,
                    (float *)(vertices + *(short *)(surface + 4) * 12),
                    (float *)(vertices + *(short *)(surface + 6) * 12),
                    (float *)(vertices + *(short *)(surface + 8) * 12)) < lbl_80201890[0])
                continue;
            material = *(unsigned int *)surface & 0xff00;
            if (material == 0xff00 && kind == 3)
                continue;
            if (material == 0x7f00 && kind == 1)
                continue;
            if (material == 0x3f00 && (flags & 0x80))
                continue;
            if (!fn_800DEA40((float *)&high, (float *)&low,
                    (float *)(vertices + *(short *)(surface + 4) * 12),
                    (float *)(vertices + *(short *)(surface + 6) * 12),
                    (float *)(vertices + *(short *)(surface + 8) * 12),
                    (float *)&intersection, 0))
                continue;
            if (start->y < end->y && intersection.y > margin)
                continue;
            if (maximum < intersection.y)
                maximum = intersection.y;
            if ((*(unsigned int *)surface & 0xff000000) == 0x7f000000) {
                if (start->y > end->y && !(flags & 1))
                    continue;
                if (flags & 2)
                    continue;
            }
            if (height < intersection.y) {
                height = intersection.y;
                best_object = object;
                best_surface = surface;
            }
        }
    }
    height = fn_800E9F74(height, 3);
    maximum = fn_800E9F74(maximum, 3);
    *(float *)height_arg = height;
    *(float *)maximum_arg = maximum;
    *(void **)object_arg = best_object;
    *(void **)surface_arg = best_surface;
    if (best_object)
        return 1;
    return 0;
}

int fn_800DCA78(int kind, void *start, void *end, void *contact, int mask,
                void *height, void *out_object, void *out_surface, int flags, void *unused)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern float fn_800E90EC(void *, void *);
    extern float fn_800DF310(void *, float *, float *, float *);
    extern int fn_800DEA40(float *, float *, float *, float *, float *, float *, int);
    extern float fn_800E9F74(float, int);
    Position intersection, top, bottom, position;
    unsigned char *record = contact;
    unsigned char *object, *mesh, *surface, *vertices;
    unsigned char *selected_object, *selected_surface;
    unsigned char *actor, *record_actor;
    register unsigned int parent;
    register unsigned int next asm("r9");
    float margin, offset, threshold, best;
    short i, j;
    unsigned int type;
    typedef union { unsigned char *p; unsigned int value; } Ptr;
    Ptr link;

    if (__builtin_fabs(((Position *)start)->y - ((Position *)end)->y) > 25.0)
        margin = 60.0f;
    else
        margin = 25.0f;
    if (flags & 0x40)
        margin = 60.0f;
    top = *(Position *)start;
    bottom = *(Position *)start;
    top.y = 32000.0f;
    bottom.y = -32000.0f;
    offset = *(float *)(record + 8) + *(float *)(record + 0x20);
    threshold = (((Position *)start)->y >= ((Position *)end)->y ?
                 ((Position *)end)->y - margin : ((Position *)start)->y - margin) + offset;
    position = *(Position *)start;
    best = 32000.0f;
    selected_object = 0;
    selected_surface = 0;
    for (i = 0; i < *(int *)(lbl_803381B0 + 0x50); i++) {
        object = *(unsigned char **)(lbl_803381B0 + 0x1c) + i * 0x54;
        if ((*(unsigned int *)object & 0x04000003) != 0x04000003)
            continue;
        mesh = object + 0x14;
        surface = *(unsigned char **)(mesh + 4);
        vertices = *(unsigned char **)(mesh + 0xc);
        if (*(float *)(mesh + 0x34) > best)
            continue;
        if (*(float *)(mesh + 0x28) < threshold)
            continue;
        if (*(void **)(record + 0x2c) != lbl_803381B0 + 0x4e1bc &&
            *(void **)(record + 0x2c) == *(void **)(object + 0xc))
            continue;
        record_actor = *(unsigned char **)(record + 0x28);
        if (record_actor) {
            register unsigned int owner_value asm("r0") =
                *(unsigned int *)(record_actor + 0x7a4);

            parent = owner_value;
            /* Keep the saved owner separate from its null-test value. */
            asm("" : "+r"(parent));
            if (owner_value) {
                link = *(Ptr *)(object + 8);
                actor = link.p;
                if (actor) {
                    link = *(Ptr *)(actor + 0x250);
                    j = 0;
                    /* Separate the loop-test value from the next-actor copy. */
                    while (({
                        register unsigned int test asm("r0") = link.value;
                        next = test;
                        asm("" : "+r"(next));
                        test;
                    }) != 0) {
                        actor = (unsigned char *)next;
                        if (++j > 999)
                            goto chain_end;
                        link = *(Ptr *)(actor + 0x250);
                    }
chain_end:
                    if (parent == (unsigned int)actor)
                        continue;
                }
            }
        }
        for (j = 0; j < *(int *)mesh; j++, surface += 0x48) {
            if (*(float *)(surface + 0x18) >= 1.0471976f)
                continue;
            if (!(*(unsigned int *)surface & mask))
                continue;
            if (*(float *)(surface + 0x34) < threshold)
                continue;
            if (*(float *)(surface + 0x40) > best)
                continue;
            if (fn_800E90EC(surface + 0x1c, &top) >
                *(float *)(surface + 0x2c) * *(float *)(surface + 0x2c))
                continue;
            if (fn_800DF310(&bottom,
                            (float *)(vertices + *(short *)(surface + 4) * 12),
                            (float *)(vertices + *(short *)(surface + 6) * 12),
                            (float *)(vertices + *(short *)(surface + 8) * 12)) < 0.0f)
                continue;
            type = *(unsigned int *)surface & 0xff00;
            if (type == 0xff00 && kind == 3)
                continue;
            if (type == 0x7f00 && kind == 1)
                continue;
            if (type == 0x3f00 && (flags & 0x80))
                continue;
            if (fn_800DEA40((float *)&bottom, (float *)&top,
                            (float *)(vertices + *(short *)(surface + 4) * 12),
                            (float *)(vertices + *(short *)(surface + 6) * 12),
                            (float *)(vertices + *(short *)(surface + 8) * 12),
                            (float *)&intersection, 0)) {
                if (best > intersection.y) {
                    best = intersection.y;
                    selected_object = object;
                    selected_surface = surface;
                }
            }
        }
    }
    *(float *)height = fn_800E9F74(best, 3) - offset;
    *(void **)out_object = selected_object;
    *(void **)out_surface = selected_surface;
    return selected_object != 0;
}

int fn_800DCE58(float *start, float *end, float *out, int mode)
{
    typedef struct { float x, y, z; } ContactPosition;
    typedef struct { unsigned int words[14]; } ContactTemplate;
    typedef struct { unsigned int words[24]; } ContactRecord;
    extern const ContactTemplate lbl_802018B8;
    extern void *memset_like();
    extern void *fn_800DD5F8(void *, void *, int, void *, int);
    extern void fn_800DF928(void);
    extern int fn_800DBE2C(int, void *, void *, void *, int, void *, void *, void *, int);
    ContactPosition result;
    ContactRecord record;
    ContactTemplate data = lbl_802018B8;
    void *hit;
    void *other;
    void *contact;
    int success;

    memset_like(&record, 0, 0x60);
    contact = fn_800DD5F8(0, &record, 1, &data, 3);
    if (mode == 0)
        fn_800DF928();
    if (fn_800DBE2C(3, start, end, contact, 0xff000000, &result, &hit, &other, 0x18) == 0) {
        *(ContactPosition *)out = *(ContactPosition *)start;
        success = 0;
    } else {
        *(ContactPosition *)out = result;
        success = 1;
    }
    return success;
}

int fn_800DCFA8(void *actor, float *offset, float *distance, unsigned int *result, int mode, unsigned int flags)
{
    typedef struct { unsigned int words[24]; } ContactRecord;
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800DF928(void);
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern int fn_800DBE2C(int, void *, void *, void *, int, void *, void *, void *, int);
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    unsigned char *object = actor;
    ContactRecord copy;
    float start[3], hit[3], rotation[12];
    short count;
    void *table;
    void *contact;
    unsigned int *other;

    fn_801C85D8(rotation, 'y', *(float *)(object + 0x1ac));
    fn_801C8A50(rotation, offset, start);
    fn_801C8C60(start, (float *)(object + 0x19c), start);
    if (mode == 0)
        fn_800DF928();
    fn_800DDBAC(3, object, &table, &count);
    if (flags & 4) {
        count = 1;
        copy = *(ContactRecord *)table;
        table = &copy;
        ((float *)&copy)[1] = 0.0f;
        ((float *)&copy)[2] = 0.0f;
        ((float *)&copy)[3] = 0.0f;
        ((float *)&copy)[4] = 0.0f;
        ((float *)&copy)[5] = 0.0f;
        ((float *)&copy)[6] = 0.0f;
        ((float *)&copy)[7] = 0.0f;
        ((float *)&copy)[8] = 0.0f;
        ((float *)&copy)[9] = 0.0f;
    }
    if (fn_800DBE2C(object[0x97], start, (float *)(object + 0x19c), table,
                    0xff000000, hit, &contact, &other, *(int *)(object + 0x5e4)) != 0) {
        *distance = func_801B5900(fn_800E90A4((float *)(object + 0x19c), hit));
        *result = *other;
    } else {
        *distance = 0.0f;
        *result = 0;
        return 0;
    }
    return 1;
}

void fn_800DD14C(void *actor, float *offset, float *out_distance, unsigned int *out_id, int skip_reset)
{
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800DF928(void);
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern int fn_800DC5D8(int, void *, void *, void *, int, void *, void *, void *, int, void *);
    float position[3];
    float rotation[12];
    short count;
    void *table;
    float distance;
    int result;
    unsigned int *entry;
    float hit;

    fn_801C85D8(rotation, 'y', *(float *)((unsigned char *)actor + 0x1ac));
    fn_801C8A50(rotation, offset, position);
    fn_801C8C60(position, (float *)((unsigned char *)actor + 0x19c), position);
    if (!skip_reset)
        fn_800DF928();
    fn_800DDBAC(3, actor, &table, &count);
    fn_800DC5D8(((unsigned char *)actor)[0x97], position, position, table,
                0xff000000, &distance, &result, &entry, 0, &hit);
    *out_distance = distance;
    if (entry)
        *out_id = *entry;
}

void fn_800DD228(void *actor, float *start, float *end)
{
    typedef struct { float x, y, z; } ContactPosition;
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern float func_801B56C8(float, float);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801A5A78(void *);
    extern const float lbl_802018F4[], lbl_802018F8[], lbl_802018FC[], lbl_80201900[], lbl_80201904[], lbl_80201908[];
    unsigned char *object = actor;
    float delta[3];
    float direction[3];
    float matrix[12];
    float rotated[3];
    float angle;

    if ((*(unsigned int *)(object + 0x8c) & 0x40000) &&
        func_801B5900(fn_800E90EC(start, end)) >= lbl_802018F4[0]) {
        fn_800067D0(*(signed char *)(object + 0x794), 0x80000,
                    object + 0x184, 0, 0, 0, 0, direction);
        fn_801C8C84(start, end, delta);
        direction[1] = lbl_802018F8[0];
        delta[1] = lbl_802018F8[0];
        angle = func_801B56C8(direction[0], direction[2]);
        while (angle >= lbl_802018FC[0])
            angle -= lbl_80201900[0];
        while (angle <= lbl_80201904[0])
            angle += lbl_80201900[0];
        fn_801C85D8(matrix, 0x79, -angle);
        fn_801C8A50(matrix, delta, rotated);
        if (rotated[2] >= lbl_802018F8[0])
            *(float *)(object + 0x18c) += rotated[2] + lbl_80201908[0];
        else
            *(float *)(object + 0x18c) += rotated[2] - lbl_80201908[0];
        *(ContactPosition *)(object + 0x1f0) = *(ContactPosition *)(object + 0x184);
        fn_800067D0(*(signed char *)(object + 0x794), 0x80000,
                    object + 0x184, object + 0x190, 0, object + 0x60, object + 0x6c, 0);
    }
    fn_801A5A78(object);
    *(ContactPosition *)(object + 0x19c) = *(ContactPosition *)(object + 0x60);
    *(ContactPosition *)(object + 0x1a8) = *(ContactPosition *)(object + 0x6c);
}

void fn_800DD43C(void)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern void *memset_like(void *, int, int);
    short count0, count1;
    void *table0, *table1;

    if (lbl_803381B0[0x1f00] != 0)
        lbl_803381B0[0x1f00] = 0;
    else
        lbl_803381B0[0x1f00] = 1;
    fn_800DDBAC(0, 0, &table0, &count0);
    fn_800DDBAC(1, 0, &table1, &count1);
    memset_like(table0, 0, count0 * 0x60);
    memset_like(table1, 0, count1 * 0x60);
}

void fn_800DD4C4(void *actor)
{
    extern void *memset_like();
    memset_like((unsigned char *)actor + 0x5e8, 0, 0x104);
}

void fn_800DD4F4(int kind, void *actor)
{
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern void fn_801C8A50(float *, float *, float *);
    void *table;
    short count;
    unsigned char *record;

    fn_800DDBAC(kind, actor, &table, &count);
    for (record = table; record < (unsigned char *)table + count * 0x60; record += 0x60) {
        if (*(unsigned int *)record & 1) {
            fn_801C8A50(*(float **)(record + 0x2c),
                        (float *)(record + 4), (float *)(record + 0x40));
        }
    }
}

void fn_800DD574(int kind, void *actor)
{
    typedef struct { float x, y, z; } ContactPosition;
    extern int fn_800DDBAC(int, void *, void **, short *);
    void *table;
    short count;
    unsigned char *record;

    fn_800DDBAC(kind, actor, &table, &count);
    for (record = table; record < (unsigned char *)table + count * 0x60; record += 0x60) {
        if (*(unsigned int *)record & 1) {
            *(ContactPosition *)(record + 0x4c) = *(ContactPosition *)(record + 0x40);
        }
    }
}

void *fn_800DD5F8(void *actor, void *table, int count, void *data, int kind)
{
    typedef struct { float x, y, z; } ContactPosition;
    extern void *memset_like();
    extern const float lbl_8020190C[];
    unsigned char *object = actor;
    unsigned char *entries = table;
    unsigned char *source = data;
    unsigned char *record;
    float scale[3];
    short i;

    scale[0] = lbl_8020190C[0];
    scale[1] = lbl_8020190C[0];
    scale[2] = lbl_8020190C[0];
    if (object && (*(unsigned int *)(object + 0x178) & 0x2000)) {
        scale[0] = *(float *)(object + 0x78);
        scale[1] = *(float *)(object + 0x7c);
        scale[2] = *(float *)(object + 0x80);
    }
    if (*(int *)source == -1) {
        for (i = 0; i < count; i++) {
            if (!(*(unsigned int *)(entries + i * 0x60) & 1))
                break;
        }
        if (i >= count)
            return 0;
    } else {
        i = *(short *)(source + 2);
    }
    record = entries + i * 0x60;
    memset_like(record, 0, 0x60);
    *(unsigned int *)(entries + i * 0x60) = 1;
    if (kind == 1)
        *(int *)(record + 0x58) = 1;
    else
        *(int *)(record + 0x58) = 2;
    *(unsigned int *)(record + 0x38) = *(unsigned int *)(source + 0x28);
    record[0x3d] = source[0x2d];
    record[0x3c] = source[0x2c];
    *(float *)(record + 4) = *(float *)(source + 4);
    *(float *)(record + 8) = *(float *)(source + 8);
    *(float *)(record + 0xc) = *(float *)(source + 0xc);
    *(float *)(record + 0x10) = *(float *)(source + 0x10);
    *(float *)(record + 0x14) = *(float *)(source + 0x14);
    *(float *)(record + 0x18) = *(float *)(source + 0x18);
    *(unsigned int *)(record + 0x5c) = *(unsigned int *)(source + 0x34);
    switch (*(signed char *)(source + 0x2c)) {
    case 0:
        *(float *)(record + 0x1c) = *(float *)(source + 0x1c) * scale[0];
        *(float *)(record + 0x20) = *(float *)(source + 0x1c) * scale[1];
        *(float *)(record + 0x24) = *(float *)(source + 0x1c) * scale[2];
        break;
    case 1:
        *(float *)(record + 0x1c) = *(float *)(source + 0x1c) * scale[0];
        *(float *)(record + 0x20) = *(float *)(source + 0x20) * scale[1];
        *(float *)(record + 0x24) = *(float *)(source + 0x1c) * scale[2];
        break;
    default:
        *(float *)(record + 0x1c) = *(float *)(source + 0x1c) * scale[0];
        *(float *)(record + 0x20) = *(float *)(source + 0x20) * scale[1];
        *(float *)(record + 0x24) = *(float *)(source + 0x24) * scale[2];
        break;
    }
    record[0x3e] = source[0x2f];
    record[0x3f] = source[0x30];
    *(ContactPosition *)(record + 0x40) = *(ContactPosition *)(record + 4);
    *(ContactPosition *)(record + 0x4c) = *(ContactPosition *)(record + 0x40);
    return record;
}

void *fn_800DD838(void *actor)
{
    typedef struct { float x, y, z; } ContactPosition;
    extern void *memset_like();
    extern void fn_800EA618(void *, void *, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern const float lbl_80201910[];
    extern const float lbl_80201914[];
    unsigned char *object = actor;
    unsigned char *record = object + 0x300;
    ContactPosition *position = (ContactPosition *)(object + 0x340);

    memset_like(record, 0, 0x60);
    *(unsigned int *)record = 1;
    *(unsigned int *)(record + 0x58) = 15;
    *(unsigned int *)(record + 0x38) = 15;
    record[0x3d] = 3;
    record[0x3c] = 1;
    *(float *)(record + 4) =
        *(float *)(object + 0xec) * *(float *)(object + 0x90) *
        *(float *)(object + 0x98) * lbl_80201910[0] -
        *(float *)(object + 0xf8) * *(float *)(object + 0x90) *
        *(float *)(object + 0x98);
    *(float *)(record + 8) =
        -(*(float *)(object + 0xf0) * *(float *)(object + 0x94) *
          *(float *)(object + 0x98)) * lbl_80201910[0] +
        *(float *)(object + 0xfc) * *(float *)(object + 0x94) *
        *(float *)(object + 0x98);
    *(float *)(record + 0xc) = lbl_80201914[0];
    *(float *)(record + 0x10) = lbl_80201914[0];
    *(float *)(record + 0x14) = lbl_80201914[0];
    *(float *)(record + 0x18) = lbl_80201914[0];
    *(float *)(record + 0x1c) =
        *(float *)(object + 0xec) * *(float *)(object + 0x90) *
        *(float *)(object + 0x98) * lbl_80201910[0];
    *(float *)(record + 0x20) =
        *(float *)(object + 0xf0) * *(float *)(object + 0x94) *
        *(float *)(object + 0x98) * lbl_80201910[0];
    *(float *)(record + 0x24) = *(float *)(record + 0x1c);
    record[0x3e] = 0;
    record[0x3f] = 0;
    *(unsigned int *)(record + 0x5c) = 0;
    fn_800EA618(record + 0x28, 0, 0);
    fn_801C8A50(*(float **)(record + 0x2c), (float *)(object + 0x304),
                (float *)position);
    *(ContactPosition *)(object + 0x34c) = *position;
    return record;
}

void *fn_800DD9A0(void *actor, void *data)
{
    typedef struct { float x, y, z; } ContactPosition;
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern void *fn_800DD5F8(void *, void *, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_801C8A50(float *, float *, float *);
    unsigned char *object = actor;
    unsigned char *source = data;
    void *table;
    short count;
    unsigned char *record;

    fn_800DDBAC((signed char)source[0x2d], object, &table, &count);
    if (source[0x2d] == 1 && object[0x15b] != 0)
        return 0;
    record = fn_800DD5F8(object, table, count, source, object[0x97]);
    if (record == 0)
        return 0;
    fn_800EA618(record + 0x28, object, (signed char)source[0x2e]);
    fn_801C8A50(*(float **)(record + 0x2c), (float *)(record + 4),
                (float *)(record + 0x40));
    *(ContactPosition *)(record + 0x4c) = *(ContactPosition *)(record + 0x40);
    if (object[0x97] != 1 && (*(unsigned int *)(record + 0x38) & 2)) {
        *(int *)(record + 0x30) = -2;
        record[0x3e] = 0xff;
    }
    return record;
}

void fn_800DDA94(void *actor, void *entries, int count)
{
    extern void *fn_800DD9A0(void *, void *);
    short i;
    unsigned char *entry = entries;

    for (i = 0; i < count; i++) {
        fn_800DD9A0(actor, entry);
        entry += 0x38;
    }
}

void fn_800DDAF0(void *actor, void *records, int count)
{
    extern void *fn_800DDB4C(void *, void *);
    short i;
    unsigned char *record = records;

    for (i = 0; i < count; i++) {
        fn_800DDB4C(actor, record);
        record += 0x38;
    }
}

void *fn_800DDB4C(void *actor, void *record)
{
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern unsigned char lbl_802C6280[];
    unsigned char *entry = record;
    unsigned char *result;

    result = fn_800FE970(lbl_802C6280, actor, 0, (float *)(entry + 4), *(float *)(entry + 0x1c), *(unsigned int *)(entry + 0x28) & ~1U, *(signed char *)(entry + 0x30));
    *(unsigned int *)(result + 0x5c) = *(unsigned int *)(entry + 0x34);
    return result;
}

int fn_800DDBAC(int kind, void *actor, void **table, short *count)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *object = actor;

    switch (kind) {
    case 0:
        *table = lbl_803381B0 + 0x1f04 + lbl_803381B0[0x1f00] * 0x3000;
        *count = 0x80;
        break;
    case 1:
        *table = lbl_803381B0 + 0x7f04 + lbl_803381B0[0x1f00] * 0x3000;
        *count = 0x80;
        break;
    case 6:
        *table = *(void **)(lbl_803381B0 + 0x1dd8);
        *count = 0x10;
        break;
    case 7:
        *table = *(void **)(lbl_803381B0 + 0x1ddc);
        *count = 0x40;
        break;
    case 3:
        *table = object + 0x584;
        *count = 1;
        break;
    case 4:
        *table = object + 0x344;
        *count = 6;
        break;
    case 5:
        object = *(unsigned char **)(object + 0x770);
        if (object == 0)
            return 1;
        *table = object + 0x60;
        *count = 0x10;
        break;
    case 8:
        *table = *(void **)(lbl_803381B0 + 0x1de0);
        *count = 0x10;
        break;
    }
    return 0;
}

int fn_800DDCC4(float *lhs, float *rhs, float lhs_radius, float rhs_radius)
{
    extern float fn_800E90A4(float *, float *);
    float distance_squared = fn_800E90A4(lhs, rhs);
    float radius = lhs_radius + rhs_radius;
    return distance_squared <= radius * radius;
}

int fn_800DDD14(float *a, float *b, float ar, float ah, float br, float bh, float *out)
{
    extern float func_801B5900(float);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    float delta[3];
    float distance_squared;
    float radius_squared;

    radius_squared = (ah + bh) * (ah + bh);
    delta[0] = 0.0f;
    delta[1] = a[1] - b[1];
    delta[2] = 0.0f;
    distance_squared = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
    if (distance_squared >= radius_squared)
        return 0;
    radius_squared = (ar + br) * (ar + br);
    delta[0] = a[0] - b[0];
    delta[1] = 0.0f;
    delta[2] = a[2] - b[2];
    distance_squared = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
    if (distance_squared >= radius_squared)
        return 0;
    distance_squared = func_801B5900(distance_squared);
    radius_squared = func_801B5900(radius_squared) - distance_squared;
    fn_800EA3D0(delta, delta);
    fn_801C8CA8(delta, delta, radius_squared);
    out[0] = delta[0];
    out[1] = delta[1];
    out[2] = delta[2];
    return 1;
}

int fn_800DDE20(float *start, float *end, float radius, float height,
                float *a, float *b, float *c, float *out)
{
    typedef struct { float x, y, z; } Position;
    extern int fn_800DEAA8(float *, float *, float *, float *, float *, float *, int);
    extern float fn_800E90A4(float *, float *);
    extern void fn_800DF13C(float *, float *, float *, float *);
    extern float fn_800DF594(float *, float *, float *, float *);
    extern int fn_800DECF8(float *, float *, float *, float *, float, float *);
    Position flat_start, flat_end, hit, pa, pb, pc;
    Position points[12], normal;
    float lower, upper, max_y, min_y, dz;
    short count, i, j;
    int mode, result;

    if (start[1] < end[1]) {
        upper = end[1] + height;
        lower = start[1] - height;
    } else {
        upper = start[1] + height;
        lower = end[1] - height;
    }
    max_y = -32000.0f;
    if (max_y < a[1])
        max_y = a[1];
    if (max_y < b[1])
        max_y = b[1];
    if (max_y < c[1])
        max_y = c[1];
    min_y = 32000.0f;
    if (min_y > a[1])
        min_y = a[1];
    if (min_y > b[1])
        min_y = b[1];
    if (min_y > c[1])
        min_y = c[1];
    if (upper < min_y || lower > max_y)
        return 0;

    pa.x = 0.0f;
    pa.z = 0.0f;
    pb.x = 0.0f;
    pb.z = 1.0f;
    pc.x = 1.0f;
    pc.z = 0.0f;
    pa.y = upper;
    pb.y = upper;
    pc.y = upper;
    count = 0;
    if (fn_800DEAA8(a, b, (float *)&pa, (float *)&pb, (float *)&pc,
                    (float *)&points[count], 0) == 1)
        count++;
    if (fn_800DEAA8(b, c, (float *)&pa, (float *)&pb, (float *)&pc,
                    (float *)&points[count], 0) == 1)
        count++;
    if (fn_800DEAA8(c, a, (float *)&pa, (float *)&pb, (float *)&pc,
                    (float *)&points[count], 0) == 1)
        count++;
    pa.y = lower;
    pb.y = lower;
    pc.y = lower;
    if (fn_800DEAA8(a, b, (float *)&pa, (float *)&pb, (float *)&pc,
                    (float *)&points[count], 0) == 1)
        count++;
    if (fn_800DEAA8(b, c, (float *)&pa, (float *)&pb, (float *)&pc,
                    (float *)&points[count], 0) == 1)
        count++;
    if (fn_800DEAA8(c, a, (float *)&pa, (float *)&pb, (float *)&pc,
                    (float *)&points[count], 0) == 1)
        count++;
    if (upper >= a[1] && lower <= a[1])
        points[count++] = *(Position *)a;
    if (upper >= b[1] && lower <= b[1])
        points[count++] = *(Position *)b;
    if (upper >= c[1] && lower <= c[1])
        points[count++] = *(Position *)c;
    for (i = 0; i < count; i++)
        points[i].y = 0.0f;
    flat_start = *(Position *)start;
    flat_start.y = 0.0f;
    flat_end = *(Position *)end;
    flat_end.y = 0.0f;
    mode = 0;
    if (fn_800E90A4(start, end) <= 1.1920928955078125e-7f)
        mode = 1;
    if (fn_800E90A4((float *)&flat_start, (float *)&flat_end) <= 1.1920928955078125e-7f &&
        start[1] != end[1])
        mode = 2;
    if (mode == 2) {
        fn_800DF13C(a, b, c, (float *)&normal);
        flat_end.x = flat_start.x - normal.x;
        flat_end.z = flat_start.z - normal.z;
        mode = 0;
    }
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (mode != 1 &&
                fn_800DF594((float *)&flat_start, (float *)&flat_end,
                            (float *)&points[i], (float *)&points[j]) > 0.0f)
                continue;
            result = fn_800DECF8((float *)&points[i], (float *)&points[j],
                                 (float *)&flat_start, (float *)&flat_end,
                                 radius, (float *)&hit);
            if (result) {
                dz = end[2] - start[2];
                if (__builtin_fabs(dz) <= 1.1920928955078125e-7)
                    dz = 1.0f;
                hit.y = (end[1] - start[1]) / dz * (hit.z - start[2]) + start[1];
                *(Position *)out = hit;
                return result;
            }
        }
    }
    return 0;
}

int fn_800DE3A8(float *point, float *matrix, float *center, float *unused, float *radius, float *out)
{
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    float world[3];
    float delta[3];
    unsigned int distance_squared;

    fn_801C8A50(matrix, center, world);
    fn_801C8C84(point, world, delta);
    distance_squared = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
    if (distance_squared > radius[0] * radius[0])
        return 0;
    fn_800EA3D0(delta, delta);
    out[0] = delta[0] * radius[0] + world[0];
    out[1] = delta[1] * radius[0] + world[1];
    out[2] = delta[2] * radius[0] + world[2];
    return 1;
}

int fn_800DE4D4(float *point, float *matrix, float *inverse, float *bounds, float *out)
{
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern const float lbl_80201948[];
    float local[3];

    fn_801C8A50(inverse, point, local);
    if (local[0] * local[0] + local[2] * local[2] > bounds[0] * bounds[0] ||
        __builtin_fabs(local[0]) > bounds[0] ||
        __builtin_fabs(local[1]) > bounds[1])
        return 0;
    out[0] = local[0];
    out[2] = local[2];
    out[1] = lbl_80201948[0];
    fn_800EA3D0(out, out);
    out[0] *= bounds[0];
    out[1] = local[1];
    out[2] *= bounds[0];
    fn_801C8A50(matrix, out, out);
    return 1;
}

int fn_800DE5C4(float *point, void *parent, float *translation, float *rotation, float *bounds)
{
    extern void fn_800F8B00(float *, void *, float *, float *, float *, int);
    extern unsigned int fn_801C84E0(float *, float *);
    extern void fn_801C8A50(float *, float *, float *);
    float local[3];
    float inverse[12];
    float matrix[12];

    fn_800F8B00(matrix, parent, translation, rotation, 0, 0);
    fn_801C84E0(matrix, inverse);
    fn_801C8A50(inverse, point, local);
    if (__builtin_fabs(local[0]) > bounds[0] ||
        __builtin_fabs(local[1]) > bounds[1] ||
        __builtin_fabs(local[2]) > bounds[2])
        return 0;
    return 1;
}

int fn_800DE66C(float *a, float *b, float *center, float radius1, float radius2,
                float *out1, float *out2, int mode)
{
    typedef struct { float x, y, z; } Position;
    extern void fn_800EA3D0(float *, float *);
    extern float func_801B5900(float);
    extern float fn_800E90A4(float *, float *);
    extern const float lbl_8020199C[], lbl_802019A0[], lbl_802019A4[], lbl_802019A8[], lbl_802019AC[];
    float direction[3];
    float radius, aa, bb, cc, discriminant, t1, t2, distance, distance2;
    float x, y, z;
    float negative;
    short count;
    short second;

    direction[0] = b[0] - a[0];
    direction[1] = b[1] - a[1];
    direction[2] = b[2] - a[2];
    fn_800EA3D0(direction, direction);
    radius = (radius2 + radius1) * (radius2 + radius1);
    x = a[0] - center[0];
    y = a[1] - center[1];
    z = a[2] - center[2];
    aa = direction[0] * direction[0] + direction[1] * direction[1] + direction[2] * direction[2];
    bb = (direction[0] * x + direction[1] * y + direction[2] * z) * 2.0f;
    cc = x * x + y * y + z * z - radius;
    discriminant = bb * bb - aa * lbl_8020199C[0] * cc;
    if (discriminant < lbl_802019A0[0])
        return 0;
    negative = -bb;
    count = 0;
    t1 = (negative - func_801B5900(discriminant)) * lbl_802019A4[0] * aa;
    out1[0] = a[0] + direction[0] * t1;
    out1[1] = a[1] + direction[1] * t1;
    out1[2] = a[2] + direction[2] * t1;
    t2 = (negative + func_801B5900(discriminant)) * lbl_802019A4[0] * aa;
    out2[0] = a[0] + direction[0] * t2;
    out2[1] = a[1] + direction[1] * t2;
    out2[2] = a[2] + direction[2] * t2;
    second = 0;
    if (mode == 0 && (t1 < lbl_802019A0[0] || t1 > lbl_802019A8[0]))
        count++;
    if (mode == 1)
        count++;
    if (mode == 2 && t1 > lbl_802019A8[0])
        count++;
    if (t1 - t2 >= lbl_802019AC[0]) {
        if (mode == 0 && (t2 < lbl_802019A0[0] || t1 > lbl_802019A8[0])) {
            count++;
            second = 1;
        }
        if (mode == 1) {
            count++;
            second = 1;
        }
        if (mode == 2 && t2 > lbl_802019A8[0]) {
            count++;
            second = 1;
        }
    }
    if (count == 1 && second == 1)
        *(Position *)out1 = *(Position *)out2;
    distance = fn_800E90A4(a, out1);
    distance2 = fn_800E90A4(a, out2);
    if (count == 2 && distance > distance2) {
        *(Position *)direction = *(Position *)out2;
        *(Position *)out2 = *(Position *)out1;
        *(Position *)out1 = *(Position *)direction;
    }
    return count;
}

int fn_800DE9A4(float *a, float *b, float *c, float radius1, float radius2,
                float *out1, float *out2, int mode)
{
    extern int fn_800DE66C(float *, float *, float *, float, float, float *, float *, int);
    float flat_a[3];
    float flat_b[3];
    float flat_c[3];
    int result;

    flat_a[0] = a[0];
    flat_a[2] = a[2];
    flat_b[0] = b[0];
    flat_b[2] = b[2];
    flat_c[0] = c[0];
    flat_c[2] = c[2];
    flat_a[1] = 0.0f;
    flat_b[1] = 0.0f;
    flat_c[1] = 0.0f;
    result = fn_800DE66C(flat_a, flat_b, flat_c, radius1, radius2, out1, out2, mode);
    out1[1] = 0.0f;
    out2[1] = 0.0f;
    return result;
}

int fn_800DEA40(float *start, float *end, float *a, float *b, float *c,
                float *intersection, int mode)
{
    extern int fn_800DEAA8(float *, float *, float *, float *, float *, float *, int);
    extern int fn_800DF608(float *, float *, float *, float *);

    if (!fn_800DEAA8(start, end, a, b, c, intersection, mode)) {
        return 0;
    }
    if (!fn_800DF608(intersection, a, b, c)) {
        return 0;
    }
    return 1;
}

int fn_800DEAA8(float *start, float *end, float *a, float *b, float *c,
                float *intersection, int mode)
{
    extern void fn_800DF13C(float *, float *, float *, float *);
    extern int fn_800DEB10(float *, float *, float *, float *, float *, int);
    float normal[3];

    fn_800DF13C(a, b, c, normal);
    return fn_800DEB10(start, end, a, normal, intersection, mode);
}

int fn_800DEB10(float *start, float *end, float *point, float *normal, float *out, int mode)
{
    extern float fn_800E90A4(float *, float *);
    extern void fn_801C8C84(float *, float *, float *);
    extern float fn_801C8D4C(float *, float *);
    float offset[3];
    float direction[3];
    float numerator, denominator, t;

    if (fn_800E90A4(end, start) <= 1.1920928955078125e-7f)
        return 0;
    fn_801C8C84(point, start, offset);
    fn_801C8C84(end, start, direction);
    numerator = fn_801C8D4C(offset, normal);
    denominator = fn_801C8D4C(direction, normal);
    if (__builtin_fabs(denominator) <= 1.1920928955078125e-7)
        return 0;
    t = numerator / denominator;
    if (!mode && (t < 0.0f || t > 1.0f))
        return 0;
    out[0] = direction[0] * t + start[0];
    out[1] = direction[1] * t + start[1];
    out[2] = direction[2] * t + start[2];
    if (t == 0.0f || t == 1.0f)
        return 2;
    return 1;
}

int fn_800DEC64(float *a, float *b, float *c, float *d, float *out)
{
  float cx = c[0];
  float cz = c[2];
  float dz_cd;
  float dx_ab;
  float dz_ca;
  float dz_ab;
  float dx_cd;
  float dx_ca;
  float det;
  float t;
  dx_cd = d[0] - cx;
  dx_ca = cx - a[0];
  dz_cd = d[2] - cz;
  dz_ca = cz - a[2];
  dx_ab = b[0] - a[0];
  dz_ab = b[2] - a[2];
  det = (dx_cd * dz_ab) - (dz_cd * dx_ab);
  if (__builtin_fabs(det) <= 1.1920928955078125e-7)
  {
    return 0;
  }
  {
    t = ((dz_ca * dx_ab) - (dx_ca * dz_ab)) / det;
    out[1] = 0.0f;
    out[0] = (dx_cd * t) + cx;
    out[2] = (dz_cd * t) + cz;
    return 1;
  }
}

int fn_800DECF8(float *a, float *b, float *c, float *d, float radius, float *out)
{
    typedef struct { float x, y, z; } ContactPosition;
    extern float fn_800DEFE4(float *, float *, float *, float *, int);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern int fn_800DEC64(float *, float *, float *, float *, float *);
    extern int fn_800DE9A4(float *, float *, float *, float, float, float *, float *, int);
    extern int fn_800DF1AC(float *, float *, float *, int);
    extern float fn_800E90A4(float *, float *);
    ContactPosition point, closest, offset, aa, bb, original_a, original_b, cc, dd, unused;
    int first, second, result;
    float distance;
    float *end;

    aa = *(ContactPosition *)a;
    bb = *(ContactPosition *)b;
    cc = *(ContactPosition *)c;
    dd = *(ContactPosition *)d;
    aa.y = 0.0f;
    bb.y = 0.0f;
    cc.y = 0.0f;
    dd.y = 0.0f;
    original_a = aa;
    original_b = bb;
    fn_800DEFE4((float *)&cc, (float *)&aa, (float *)&bb, (float *)&closest, 1);
    fn_801C8C84((float *)&closest, (float *)&cc, (float *)&offset);
    fn_800EA3D0((float *)&offset, (float *)&offset);
    fn_801C8CA8((float *)&offset, (float *)&offset, radius);
    fn_801C8C84((float *)&aa, (float *)&offset, (float *)&aa);
    fn_801C8C84((float *)&bb, (float *)&offset, (float *)&bb);
    end = (float *)&dd;
    if (cc.x == dd.x && cc.z == dd.z)
        end = (float *)&closest;
    if (!fn_800DEC64((float *)&aa, (float *)&bb, (float *)&cc, end, (float *)&point)) {
        if (!fn_800DE9A4((float *)&cc, (float *)&dd, (float *)&original_a, 0.0f, radius,
                         (float *)&point, (float *)&unused, 1) &&
            !fn_800DE9A4((float *)&cc, (float *)&dd, (float *)&original_b, 0.0f, radius,
                         (float *)&point, (float *)&unused, 1))
            return 0;
        first = 2;
    } else {
        first = fn_800DF1AC((float *)&aa, (float *)&bb, (float *)&point, 0);
    }
    if (cc.x == dd.x && cc.z == dd.z) {
        distance = fn_800E90A4((float *)&point, (float *)&closest);
        if (distance > fn_800E90A4((float *)&cc, (float *)&closest))
            second = 1;
        else
            second = 0;
    } else {
        second = fn_800DF1AC((float *)&cc, (float *)&dd, (float *)&point, 1);
    }
    do {
        *(ContactPosition *)out = point;
        if (first && second)
            result = first;
        else
            result = 0;
    } while (0);
    return result;
}

float fn_800DEFE4(float *point, float *start, float *end, float *out, int mode)
{
    typedef struct { float x, y, z; } ContactPosition;
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern void fn_801C8C84(float *, float *, float *);
    float direction[3];
    float t;

    if (fn_800E90A4(end, start) <= 1.1920928955078125e-7f) {
        *(ContactPosition *)out = *(ContactPosition *)start;
    } else {
        fn_801C8C84(end, start, direction);
        t = -(direction[0] * (start[0] - point[0]) +
              direction[1] * (start[1] - point[1]) +
              direction[2] * (start[2] - point[2])) /
            (direction[0] * direction[0] + direction[1] * direction[1] +
             direction[2] * direction[2]);
        if (mode == 0 && (t < 0.0f || t > 1.0f))
            return -1.0f;
        if (mode == 2 && t > 1.0f)
            return -1.0f;
        out[0] = direction[0] * t + start[0];
        out[1] = direction[1] * t + start[1];
        out[2] = direction[2] * t + start[2];
    }
    return func_801B5900(fn_800E90A4(out, point));
}

void fn_800DF13C(float *a, float *b, float *c, float *normal)
{
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA4BC(const float *, const float *, float *);
    extern void fn_800EA3D0(float *, float *);
    float ab[3];
    float ac[3];

    fn_801C8C84(b, a, ab);
    fn_801C8C84(c, a, ac);
    fn_800EA4BC(ac, ab, normal);
    fn_800EA3D0(normal, normal);
}

int fn_800DF1AC(float *start, float *end, float *point, int mode)
{
    float dx, dy, dz;
    float tx, ty, tz;

    dx = end[0] - start[0];
    if (__builtin_fabs(dx) <= 0.00000011920928955078125)
        tx = 0.0f;
    else
        tx = (point[0] - start[0]) / dx;
    dy = end[1] - start[1];
    if (__builtin_fabs(dy) <= 0.00000011920928955078125)
        ty = 0.0f;
    else
        ty = (point[1] - start[1]) / dy;
    dz = end[2] - start[2];
    if (__builtin_fabs(dz) <= 0.00000011920928955078125)
        tz = 0.0f;
    else
        tz = (point[2] - start[2]) / dz;

    if (mode == 0) {
        if (tx >= 0.0f && tx <= 1.0f &&
            ty >= 0.0f && ty <= 1.0f &&
            tz >= 0.0f && tz <= 1.0f)
            return 1;
        return 0;
    } else {
        if (tx <= 1.0f && ty <= 1.0f && tz <= 1.0f)
            return 1;
        return 0;
    }
}

float fn_800DF310(void *point, float *a, float *b, float *c)
{
    extern void fn_800DF13C(float *, float *, float *, float *);
    extern void fn_801C8C84(float *, float *, float *);
    extern float fn_801C8D4C(float *, float *);
    float delta[3];
    float normal[3];

    fn_800DF13C(a, b, c, normal);
    fn_801C8C84(point, a, delta);
    return fn_801C8D4C(delta, normal);
}

float fn_800DF370(float *start, float *end, float *a, float *b, float *c)
{
    extern void fn_800DF13C(float *, float *, float *, float *);
    extern void fn_801C8C84(float *, float *, float *);
    extern float fn_801C8D4C(float *, float *);
    float delta[3];
    float normal[3];

    fn_800DF13C(a, b, c, normal);
    fn_801C8C84(end, start, delta);
    return fn_801C8D4C(delta, normal);
}

float fn_800DF3D0(float *start, float *end, float *a, float *b, float *c)
{
    typedef struct { float x, y, z; } ContactPosition;
    extern void fn_801C8C84(float *, float *, float *);
    extern float fn_801C8D4C(float *, float *);
    ContactPosition p, q, x, y, z;
    float direction[3], da[3], db[3], dc[3];
    float u, v, w;

    if (start[0] == end[0] && start[2] == end[2])
        return 0.0f;
    p = *(ContactPosition *)start;
    q = *(ContactPosition *)end;
    x = *(ContactPosition *)a;
    y = *(ContactPosition *)b;
    z = *(ContactPosition *)c;
    p.y = 0.0f;
    q.y = 0.0f;
    x.y = 0.0f;
    y.y = 0.0f;
    z.y = 0.0f;
    fn_801C8C84((float *)&p, (float *)&q, direction);
    fn_801C8C84((float *)&p, (float *)&x, da);
    fn_801C8C84((float *)&p, (float *)&y, db);
    fn_801C8C84((float *)&p, (float *)&z, dc);
    u = fn_801C8D4C(da, direction);
    v = fn_801C8D4C(db, direction);
    w = fn_801C8D4C(dc, direction);
    if (u <= 0.0f && v <= 0.0f && w <= 0.0f)
        return 1.0f;
    return 0.0f;
}

float fn_800DF594(float *start, float *end, float *a, float *b)
{
    extern float fn_800DEFE4(float *, float *, float *, float *, int);
    extern void fn_801C8C84(float *, float *, float *);
    extern float fn_801C8D4C(float *, float *);
    float closest[3];
    float direction[3];
    float offset[3];

    fn_800DEFE4(start, a, b, closest, 1);
    fn_801C8C84(end, start, direction);
    fn_801C8C84(start, closest, offset);
    return fn_801C8D4C(direction, offset);
}

int fn_800DF608(float *point, float *a, float *b, float *c)
{
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern float fn_801C8D4C(float *, float *);
    extern const float lbl_80201A00[];
    float ab[3], ac[3], ap[3];
    float u, v, w;

    if (a[0] == b[0] && a[1] == b[1] && a[2] == b[2])
        return 0;
    if (b[0] == c[0] && b[1] == c[1] && b[2] == c[2])
        return 0;
    if (c[0] == a[0] && c[1] == a[1] && c[2] == a[2])
        return 0;
    fn_801C8C84(b, a, ab);
    fn_801C8C84(c, a, ac);
    fn_801C8C84(point, a, ap);
    fn_800EA3D0(ab, ab);
    fn_800EA3D0(ac, ac);
    fn_800EA3D0(ap, ap);
    u = fn_801C8D4C(ac, ab);
    v = fn_801C8D4C(ap, ab);
    w = fn_801C8D4C(ap, ac);
    if (u - v > lbl_80201A00[0])
        return 0;
    if (u - w > lbl_80201A00[0])
        return 0;
    fn_801C8C84(a, b, ab);
    fn_801C8C84(c, b, ac);
    fn_801C8C84(point, b, ap);
    fn_800EA3D0(ab, ab);
    fn_800EA3D0(ac, ac);
    fn_800EA3D0(ap, ap);
    u = fn_801C8D4C(ac, ab);
    v = fn_801C8D4C(ap, ab);
    w = fn_801C8D4C(ap, ac);
    if (u - v > lbl_80201A00[0])
        return 0;
    if (u - w > lbl_80201A00[0])
        return 0;
    return 1;
}

void *fn_800DF83C(void *data, void *object, int index)
{
    typedef struct { unsigned int words[15]; } ContactData;
    extern void *fn_8019CDCC(void);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *source = data;
    unsigned char *entry = fn_8019CDCC();

    if (entry == 0)
        return 0;
    *(unsigned int *)entry = 0x04000003;
    fn_800EA618(entry + 8, object, index);
    *(void **)(entry + 0x50) = source;
    if (*(int *)(source + 4) >= 0) {
        *(unsigned int *)(source + 4) += (unsigned int)source;
        *(unsigned int *)(source + 0xc) += (unsigned int)source;
    }
    *(ContactData *)(entry + 0x14) = **(ContactData **)(entry + 0x50);
    return entry;
}

void fn_800DF928(void)
{
    typedef struct { float x, y, z; } Position;
    typedef struct { float m[3][4]; } Matrix;
    typedef struct {
        unsigned int flags;
        short indices[3];
        unsigned char pad[18];
        Position normal;
        unsigned int extra[2];
        Position max, min;
    } Triangle;
    typedef struct {
        int triangle_count;
        Triangle *triangles;
        int vertex_count;
        Position *vertices;
        Position center;
        unsigned int extra[2];
        Position max, min;
    } Geometry;
    typedef struct {
        unsigned int flags;
        unsigned int unknown;
        unsigned char *object;
        Matrix *matrix;
        int index;
        Geometry geometry;
        Geometry *original;
    } Entry;
    typedef struct {
        unsigned char pad0[0x1c];
        Entry *entries;
        unsigned char pad1[0x30];
        int count;
        unsigned char pad2[0x4e17c - 0x54];
        unsigned int cursor;
    } Context;
    extern unsigned char *lbl_803381B0;
    extern void *func_801B89C8();
    extern void fn_801C8398(void *);
    extern void fn_801C8A50(float *, float *, float *);
    Position triangle_max, triangle_min, max, min;
    Matrix matrix;
    short i, j, k;
    Entry *entry;
    Geometry *geometry, *original;
    Triangle *triangles, *source_triangles;
    Position *vertices, *source_vertices;

    ((Context *)lbl_803381B0)->cursor = 0x805c8000;
    for (i = 0; i < ((Context *)lbl_803381B0)->count; i++) {
        entry = ((Context *)lbl_803381B0)->entries + i;
        if ((entry->flags & 0x04000003) != 0x04000003 || entry->index == -2)
            continue;
        if (entry->object) {
            if ((*(unsigned int *)(entry->object + 0x8c) & 3) != 3) {
                entry->flags &= ~2;
                continue;
            }
            entry->flags |= 2;
        }
        geometry = &entry->geometry;
        original = entry->original;
        source_triangles = original->triangles;
        source_vertices = original->vertices;
        geometry->triangles = (Triangle *)((Context *)lbl_803381B0)->cursor;
        ((Context *)lbl_803381B0)->cursor += geometry->triangle_count * 0x48;
        geometry->vertices = (Position *)((Context *)lbl_803381B0)->cursor;
        ((Context *)lbl_803381B0)->cursor += geometry->vertex_count * 0xc;
        triangles = geometry->triangles;
        vertices = geometry->vertices;
        func_801B89C8(triangles, source_triangles, geometry->triangle_count * 0x48);
        matrix = *entry->matrix;
        if (entry->object && (*(unsigned int *)(entry->object + 0x178) & 0x00400000)) {
            fn_801C8398(&matrix);
            matrix.m[0][3] = entry->matrix->m[0][3];
            matrix.m[1][3] = entry->matrix->m[1][3];
            matrix.m[2][3] = entry->matrix->m[2][3];
        }
        fn_801C8A50((float *)&matrix, (float *)&original->center, (float *)&geometry->center);
        for (j = 0; j < geometry->triangle_count; j++)
            fn_801C8A50((float *)&matrix, (float *)&source_triangles[j].normal, (float *)&triangles[j].normal);
        for (j = 0; j < geometry->vertex_count; j++)
            fn_801C8A50((float *)&matrix, (float *)&source_vertices[j], (float *)&vertices[j]);
        max.x = -32000.0f;
        max.y = -32000.0f;
        max.z = -32000.0f;
        min.x = 32000.0f;
        min.y = 32000.0f;
        min.z = 32000.0f;
        for (j = 0; j < geometry->triangle_count; j++) {
            triangle_max.x = -32000.0f;
            triangle_max.y = -32000.0f;
            triangle_max.z = -32000.0f;
            triangle_min.x = 32000.0f;
            triangle_min.y = 32000.0f;
            triangle_min.z = 32000.0f;
            for (k = 0; k < 3; k++) {
                if (triangle_max.x < vertices[triangles[j].indices[k]].x)
                    triangle_max.x = vertices[triangles[j].indices[k]].x;
                if (triangle_max.y < vertices[triangles[j].indices[k]].y)
                    triangle_max.y = vertices[triangles[j].indices[k]].y;
                if (triangle_max.z < vertices[triangles[j].indices[k]].z)
                    triangle_max.z = vertices[triangles[j].indices[k]].z;
                if (triangle_min.x > vertices[triangles[j].indices[k]].x)
                    triangle_min.x = vertices[triangles[j].indices[k]].x;
                if (triangle_min.y > vertices[triangles[j].indices[k]].y)
                    triangle_min.y = vertices[triangles[j].indices[k]].y;
                if (triangle_min.z > vertices[triangles[j].indices[k]].z)
                    triangle_min.z = vertices[triangles[j].indices[k]].z;
            }
            triangles[j].max = triangle_max;
            triangles[j].min = triangle_min;
            if (max.x < triangle_max.x) max.x = triangle_max.x;
            if (max.y < triangle_max.y) max.y = triangle_max.y;
            if (max.z < triangle_max.z) max.z = triangle_max.z;
            if (min.x > triangle_min.x) min.x = triangle_min.x;
            if (min.y > triangle_min.y) min.y = triangle_min.y;
            if (min.z > triangle_min.z) min.z = triangle_min.z;
        }
        geometry->min = min;
        geometry->max = max;
    }
}

float fn_800DFDBC(int index)
{
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern void fn_801C8A50(float *, float *, float *);
    void *table;
    short count;
    float result[3];
    unsigned char *record;
    float height;

    fn_800DDBAC(7, 0, &table, &count);
    record = (unsigned char *)table + index * 0x60;
    if (*(unsigned int *)record & 1) {
        fn_801C8A50(*(float **)(record + 0x2c),
                    (float *)(record + 4), result);
        result[1] += *(float *)(record + 0x20);
        height = result[1];
    } else {
        height = 0.0f;
    }
    return height;
}

void fn_800DFE40(void *actor, float *start, float *end, unsigned int flags)
{
    typedef struct { float x, y, z; } ContactPosition;
    typedef struct {
        unsigned int kind;
        ContactPosition position;
        unsigned int words[6];
        unsigned int flags;
        unsigned int tail[3];
    } ContactTemplate;
    extern const ContactTemplate lbl_80201A10;
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800DDA94(void *, void *, int);
    ContactTemplate data = lbl_80201A10;
    float direction[3];
    ContactPosition point;
    float distance;
    short i;

    distance = func_801B5900(fn_800E90A4(end, start));
    fn_801C8C84(end, start, direction);
    fn_800EA3D0(direction, direction);
    for (i = 0; i < 32; i++) {
        fn_801C8CA8(direction, (float *)&point, (float)i * 20.0f * 2.0f);
        fn_801C8C60(start, (float *)&point, (float *)&point);
        if (!(func_801B5900(fn_800E90A4((float *)&point, start)) >= distance)) {
            data.position = point;
            data.flags |= flags;
            fn_800DDA94(actor, &data, 1);
        }
    }
}

void fn_800DFFE0(void *actor, void *data, int count, float value)
{
    typedef struct { float x, y, z; } ContactPosition;
    typedef struct { int index; ContactPosition direction; unsigned int flags; } ContactSetup;
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800E0624(const float *, const float *, float [3][4]);
    extern void fn_801C8490(float *, float *);
    extern void fn_801C8A50(float *, float *, float *);
    unsigned char *object = actor;
    ContactSetup *setup;
    unsigned char *head = *(void **)(object + 0x84);
    unsigned char *node;
    unsigned char *iterator;
    float delta[3];
    ContactPosition direction;
    float matrix[3][4];
    short i;
    float component;

    *(float *)(object + 0x778) = value;
    for (iterator = head; iterator; iterator = *(void **)(iterator + 0x84)) {
        unsigned char *other = *(void **)(iterator + 0xc8);
        if (other && other != object)
            *(float *)(iterator + 0x100) = func_801B5900(fn_800E90A4(
                (float *)(iterator + 0xa0), (float *)(other + 0xa0)));
    }
    setup = data;
    for (i = 0; i < count; i++, setup++) {
        unsigned char *next;
        unsigned int flags;
        node = fn_8019D610(head, setup->index);
        next = *(void **)(*(unsigned char **)(node + 0x84) + 0x84);
        *(unsigned int *)(node + 0xc4) |= 4;
        *(unsigned int *)(next + 0xc4) |= 0x10;
        direction = setup->direction;
        fn_801C8C84((float *)(next + 0xa0), (float *)(node + 0xa0), delta);
        fn_800E0624(delta, (float *)&direction, matrix);
        fn_801C8490((float *)matrix, (float *)(node + 0x104));
        direction.x = 1.0f;
        direction.y = 0.0f;
        direction.z = 0.0f;
        fn_801C8A50((float *)matrix, (float *)&direction, (float *)(node + 0x134));
        flags = *(unsigned int *)(node + 0xc4) | setup->flags;
        *(unsigned int *)(node + 0xc4) = flags;
        if (flags & 0x20)
            component = *(float *)(node + 0x134);
        else if (flags & 0x40)
            component = *(float *)(node + 0x138);
        else
            component = *(float *)(node + 0x13c);
        if (component < 0.0f)
            *(unsigned int *)(node + 0xc4) = flags | 8;
    }
}
