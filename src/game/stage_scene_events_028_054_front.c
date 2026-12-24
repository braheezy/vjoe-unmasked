#include "include_asm.h"

extern void (*lbl_8023E6D8[])(unsigned char *);

void fn_8013F268(unsigned char *event) {
    lbl_8023E6D8[event[0x90]](event);
}

void fn_8013F2A0(unsigned char *event) {
    event[0x90] = 1;
}

struct EntityLookupRecord;

void fn_8013F2AC(void *event)
{
    extern const float lbl_80207548[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8009F65C(int);
    extern void *fn_8009F844(int);
    extern int fn_8018A114(float *, int);
    extern void fn_8018B500(int, int, int);
    extern void fn_8018E5C4(int, int, int);
    extern void fn_8018EC5C(int, int);
    extern struct EntityLookupRecord *findActiveEntityById(int);
    extern void fn_8019263C(void);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    float distance;

    if (*(unsigned int *)(lbl_803381B0 + 0xC58) & 0x40000000U) {
        if (*(int *)(lbl_803381B0 + 0xAB0) < 0) {
            unsigned char *context;
            fn_8009F65C(1);
            context = lbl_803381B0;
            *(unsigned int *)(p + 0x198) = *(unsigned int *)(context + 0xC58);
            *(float *)(context + 0x1BC8) = 90.0f;
        }
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0xC58) & 0x40000000U) &&
        (*(unsigned int *)(p + 0x198) & 0x40000000U)) {
        unsigned char *context = lbl_803381B0;
        *(unsigned int *)(p + 0x198) = *(unsigned int *)(context + 0xC58);
        *(float *)(context + 0x1BC8) = 0.0f;
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xC58) & 0x20000000U) {
        actor = fn_8009F844(6);
        if (actor) {
            if (fn_8018A114((float *)(actor + 0x19C), 1))
                *(unsigned int *)(actor + 0x8C) |= 0x1000;
            else
                *(unsigned int *)(actor + 0x8C) &= ~0x1000U;
        }
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xC58) & 0x02000000U) {
        if (!fn_8009F844(0))
            fn_8018B500(0x2B, 3, 1);
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xC58) & 0x04000000U) {
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x08000000U) {
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)(p + 0x198) = *(unsigned int *)(context + 0xC58);
            *(float *)(context + 0x1BA8) = 50.0f;
            *(float *)(context + 0x1BC8) = 90.0f;
        }
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0xC58) & 0x04000000U) &&
        (*(unsigned int *)(p + 0x198) & 0x04000000U)) {
        unsigned char *context = lbl_803381B0;
        *(unsigned int *)(p + 0x198) = *(unsigned int *)(context + 0xC58);
        *(float *)(context + 0x1BA8) = 0.0f;
        *(float *)(context + 0x1BC8) = 0.0f;
    }
    if (*(unsigned int *)(lbl_803381B0 + 0x118) & 0x800)
        *(unsigned int *)(lbl_803381B0 + 0xC5C) |= 0x01000000U;
    if (!(*(unsigned int *)(lbl_803381B0 + 0x144) & 0x01000000U)) {
        if (*(unsigned int *)(lbl_803381B0 + 0xC58) & 0x01000000U) {
            fn_8018E5C4(0, 0x17, 0);
            *(float *)(lbl_803381B0 + 0x52424) = -740.0f;
            fn_8018EC5C(0x17, 0);
            {
                unsigned char *object = (unsigned char *)findActiveEntityById(0xAB);
                if (object) {
                    *(unsigned int *)(object + 0x8C) &= ~4U;
                    *(unsigned int *)(object + 0x7A8) &= ~0x20U;
                }
            }
            {
                unsigned char *object = (unsigned char *)findActiveEntityById(0xAC);
                if (object) {
                    *(unsigned int *)(object + 0x8C) &= ~4U;
                    *(unsigned int *)(object + 0x7A8) &= ~0x20U;
                }
            }
            fn_8019263C();
            distance = *(float *)(player + 0x18C) - 11000.0f;
            if (distance < 2700.0f && distance > 0.0f) {
                actor = fn_8009F844(0x24);
                if (!actor) {
                    actor = fn_8009F3C4(-1, 0x6B707, 0x24, 0, 0.0f, 255,
                        0.0f, 0.0f, *(float *)(player + 0x18C) - 1400.0f, 0x100201, 255, 0);
                    if (actor)
                        actor[0x91] = 1;
                } else {
                    if (*(float *)(*(unsigned char **)(actor + 0x1060) + 0x18C) > 19600.0f)
                        *(unsigned int *)(actor + 0x7A8) |= 0x80000000U;
                }
            }
        }
    }
    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x01000000U) {
        if (!*(void **)(p + 0xD8))
            *(void **)(p + 0xD8) = fn_800F47C8(-1, 0x40003, 0x5A, 0, 3.1415927f, 255,
                0.0f, 1500.0f, 19680.0f, 0x202, 0);
        actor = fn_8009F844(0x24);
        if (actor && *(short *)(p + 0x1A0) == 0 && (*(unsigned int *)(lbl_803381B0 + 0x118) & 0x20)) {
            distance = *(float *)(*(unsigned char **)(actor + 0x1060) + 0x18C);
            if (!(*(unsigned int *)(lbl_803381B0 + 0x118) & 0x10)) {
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0.0f, 255,
                    0.0f, 40.0f, distance - 300.0f, 0x1000202, 0x55, 0);
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0.0f, 255,
                    0.0f, 40.0f, distance - 150.0f, 0x1000202, 0x56, 0);
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0.0f, 255,
                    0.0f, 40.0f, distance + 150.0f, 0x1000202, 0x55, 0);
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0.0f, 255,
                    0.0f, 40.0f, distance + 300.0f, 0x1000202, 0x56, 0);
                {
                    unsigned char *context = lbl_803381B0;
                    *(short *)(p + 0x1A0) = 1;
                    *(unsigned int *)(context + 0x118) |= 0x10;
                }
            } else {
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0.0f, 255,
                    0.0f, 40.0f, distance - 300.0f, 0x1000202, 0, 0);
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0.0f, 255,
                    0.0f, 40.0f, distance - 150.0f, 0x1000202, 0, 0);
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0.0f, 255,
                    0.0f, 40.0f, distance + 150.0f, 0x1000202, 0, 0);
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0.0f, 255,
                    0.0f, 40.0f, distance + 300.0f, 0x1000202, 0, 0);
                *(short *)(p + 0x1A0) = 1;
            }
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x8000) && *(short *)(p + 0x1A2) == 0) {
            actor = fn_8009F3C4(-1, 0x6B707, 0x24, 0, 0.0f, 255,
                0.0f, 0.0f, 21000.0f, 0x100201, 255, 0);
            if (actor) {
                int done;
                float zero;
                do {
                    zero = lbl_80207548[0];
                    actor[0x91] = 2;
                } while (0);
                done = 1;
                *(float *)(actor + 0x270) = zero;
                *(short *)(p + 0x1A2) = done;
            }
        }
    }
}

void fn_8013F924(void *event)
{
    struct Table3 { unsigned int words[33]; };
    struct Table7 { unsigned int words[77]; };
    struct Table4 { unsigned int words[44]; };
    struct Condition { signed char bytes[12]; };
    struct Conditions { struct Condition items[2]; };
    struct Entry { int count; void *table; };
    struct Entries { struct Entry items[2]; };
    extern const struct Table3 lbl_80207584, lbl_80207608;
    extern const struct Table7 lbl_8020768C, lbl_802077C0;
    extern const struct Table4 lbl_802078F4;
    extern const struct Conditions lbl_802079A4;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_802079BC[], lbl_802079C0[];
    extern void *memset_like();
    extern void fn_8018D1FC(void *, int, void *, void *, int);
    unsigned char *player = lbl_802C6280;
    struct Table3 first = lbl_80207584;
    struct Table3 second = lbl_80207608;
    struct Condition condition;
    struct Entry entry;
    unsigned char *p = event;
    unsigned char *context;
    unsigned char *actor;
    float distance;

    memset_like(&condition, 0, 12);
    condition.bytes[0] = 25;
    condition.bytes[1] = -1;
    entry.count = 3;
    entry.table = &first;
    {
        struct Table7 third = lbl_8020768C;
        struct Table7 fourth = lbl_802077C0;
        struct Table4 fifth = lbl_802078F4;
        struct Conditions conditions = lbl_802079A4;
        struct Entries entries = {{{7, &third}, {4, &fifth}}};
        switch (p[0x91]) {
        case 0:
            context = lbl_803381B0;
            if (*(int *)(context + 0xC58) < 0) {
                actor = *(unsigned char **)(context + 4);
                for (; actor < *(unsigned char **)(context + 4) +
                           *(int *)(context + 0x38) * 0x1270;
                     actor += 0x1270) {
                    if ((*(unsigned int *)(actor + 0x8C) & 7) == 7 &&
                        (actor[0x94] == 0 || actor[0x94] == 15)) {
                        distance = *(float *)(actor + 0x18C) - *(float *)(player + 0x18C);
                        if ((distance < lbl_802079BC[0] ? -distance : distance) > lbl_802079C0[0]) {
                            *(unsigned int *)(actor + 0x7A8) |= 0x80000000U;
                        } else {
                            *(unsigned int *)(actor + 0x790) =
                                (*(unsigned int *)(actor + 0x790) | 0x100200) & ~0x400U;
                            ++*(short *)(p + 0x9C);
                        }
                    }
                }
                entry.count -= *(short *)(p + 0x9C);
                if (*(signed char *)(lbl_803381B0 + 0xF1) > 1)
                    entry.table = &second;
                else
                    entry.table = &first;
                fn_8018D1FC(event, 1, &condition, &entry, 0);
                *(int *)(p + 0xD4) = 0;
                ++p[0x91];
            }
            break;
        case 1: {
            unsigned char *context;
            if (*(signed char *)(lbl_803381B0 + 0xF1) > 1)
                entries.items[0].table = &fourth;
            else
                entries.items[0].table = &third;
            fn_8018D1FC(event, 2, &conditions, &entries, 0);
            context = lbl_803381B0;
            if (*(int *)(context + 0x144) < 0) {
                *(unsigned int *)(context + 0x118) |= 8;
                ++p[0x91];
            }
            break;
        }
        }
    }
}

void fn_8013FDE0(void *event) {
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *event);
    extern void (*lbl_8023E6E0[])(void *event);

    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x20000000) {
        fn_8019CF9C(event);
    } else {
        lbl_8023E6E0[((unsigned char *)event)[0x90]](event);
    }
}

void fn_8013FE30(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8018B66C(int character);
    extern void fn_8019CF9C(void *event);
    extern void fn_80189580(void *event, int flag, int variant);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);

    if ((*(unsigned int *)(lbl_803381B0 + 0x100) & 0x20000000U) ||
        fn_8018B66C(*(signed char *)(lbl_803381B0 + 0x160))) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000U) &&
            (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x00800000U)) {
            fn_8019CF9C(event);
        } else {
            fn_80189580(event, 2, 2);
        }
    } else {
        fn_8018A344(1, 0);
        fn_8009FEC0(0x88, 4, 6);
        fn_8009FEC0(0x87, 4, 6);
        fn_8009FEC0(0x88, 3, 6);
        fn_8009FEC0(6, 3, 6);
        fn_8009FEC0(0x26, 4, 6);
        fn_8009FEC0(0, 3, 4);
        ((unsigned char *)event)[0x90] = 1;
    }
}

void fn_8013FF2C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_802079C8[], lbl_802079CC[], lbl_802079D0[], lbl_802079D4[], lbl_802079D8[];
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void fn_8009F65C(int);
    extern void fn_800FC5E0(int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_8012A2E8(int, int, int);
    extern int fn_8018AC50(void *, void *, void *);
    extern void fn_80140338(void *), fn_80140CDC(void *), fn_8014066C(void *), fn_80140758(void *);
    extern void fn_8019CAC0(void *);
    extern void *fn_8009F844(int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8019C7CC(void *);
    extern void fn_8009FC80(void);
    extern void fn_8012A1C0(int);
    extern void fn_8012A478(void);
    extern void fn_8018A744(void *, int);
    extern void fn_8018B500(int, int, int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8019CF9C(void *);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    unsigned char *context;
    unsigned char *context2;
    unsigned char *context4;
    unsigned char *contextEnd;

    switch (p[0x91]) {
    case 0:
        if (*(float *)(player + 0x2D4) != *(float *)(player + 0x188))
            fn_800F93A4(player, 5, 0, 0, 10);
        else
            fn_800F93A4(player, 0, 0, 1, 15);
        p[0x91]++;
        break;
    case 1:
        *(float *)(player + 0x7EC) += lbl_802079C8[0];
        if (*(float *)(player + 0x2D4) == *(float *)(player + 0x188)) {
            fn_800F93A4(player, 0, 0, 0, 10);
            *(float *)(player + 0x2EC) = lbl_802079CC[0];
            *(float *)(player + 0x194) = lbl_802079CC[0];
            p[0x91]++;
        }
        break;
    case 2:
        if (fn_8012A4B0()) {
            p[0x91]++;
            fn_8012A368(0x16);
            fn_8009F65C(1);
            fn_800FC5E0(1);
            *(float *)(player + 0x194) = lbl_802079CC[0];
            *(float *)(player + 0x2EC) = lbl_802079CC[0];
            context2 = lbl_803381B0;
            *(unsigned int *)(context2 + 0xA8C) |= 0x02000000U;
            *(unsigned int *)(context2 + 0xA70) |= 0x08000000U;
            fn_800FE8C0(player, 6, 0);
            fn_8012A2E8(0, 1200, 0);
        }
        break;
    case 3:
        if (fn_8018AC50(event, 0, 0)) {
            p[0x91] = 4;
        } else {
            fn_80140338(event);
            fn_80140CDC(event);
            fn_8014066C(event);
            fn_80140758(event);
        }
        break;
    case 4:
        fn_8019CAC0(*(void **)(lbl_803381B0 + 0x52488));
        actor = fn_8009F844(6);
        if (actor)
            *(float *)(actor + 0x188) = *(float *)(actor + 0x2D4);
        context4 = lbl_803381B0;
        *(unsigned int *)(context4 + 0xC5C) |= 0x20000000U;
        *(unsigned int *)(context4 + 0xA98) &= ~0x100U;
        fn_800FE8C0(player, 1, 0);
        actor = fn_8009F844(6);
        if (actor) {
            unsigned int flags = *(unsigned int *)(actor + 0x17C);
            unsigned int flags2 = *(unsigned int *)(actor + 0x2C4);
            unsigned int flags3 = *(unsigned int *)(actor + 0x7A8);
            flags &= ~0x00800000U;
            flags |= 0x01400000U;
            flags &= ~0x00200000U;
            *(unsigned int *)(actor + 0x7A8) = flags3 & ~0x20U;
            *(unsigned int *)(actor + 0x2C4) = flags2 & ~0x40000U;
            *(unsigned int *)(actor + 0x17C) = flags;
            fn_800FE8C0(actor, 1, 0);
            *(float *)(actor + 0x18C) = lbl_802079D0[0];
            *(float *)(actor + 0x194) = lbl_802079CC[0];
        } else {
            fn_8009F3C4(-1, 0x6B707, 6, 2, lbl_802079CC[0], 255,
                lbl_802079CC[0], lbl_802079D4[0], lbl_802079D0[0], 0x100201U, 255, 0);
        }
        context = lbl_803381B0;
        *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
        *(unsigned int *)(*(unsigned char **)(context + 0) + 0x2C4) &= ~0x40000U;
        actor = *(unsigned char **)(context + 8);
        if (actor < *(unsigned char **)(context + 8) + *(int *)(context + 0x3C) * 0xA88) {
            do {
                if (actor[0x94] == 0x87 || actor[0x94] == 0x88)
                    fn_8019C7CC(actor);
                actor += 0xA88;
            } while (actor < *(unsigned char **)(lbl_803381B0 + 8) + *(int *)(lbl_803381B0 + 0x3C) * 0xA88);
        }
        fn_8009FC80();
        *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x02000000U;
        if (*(short *)(p + 0x1A2) == 0)
            fn_8012A1C0(0);
        fn_8012A478();
        fn_8018A744(event, 0);
        *(float *)(player + 0x194) = lbl_802079D8[0];
        *(float *)(player + 0x2EC) = lbl_802079D8[0];
        contextEnd = lbl_803381B0;
        *(unsigned int *)(contextEnd + 0x118) |= 0x200U;
        *(unsigned int *)(contextEnd + 0xAC0) &= ~0x40000000U;
        fn_8018B500(0x2E, 3, 1);
        p[0x91]++;
        break;
    case 5:
        if (fn_8012A4B0()) {
            if (*(short *)(p + 0x1A2) == 0) {
                if (!fn_8012A200(0))
                    break;
                fn_8012A0E4(0, 6);
            }
            p[0x91]++;
        }
        break;
    case 6:
        fn_8019CF9C(event);
        break;
    }
}

void fn_80140338(void *event)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *memset_like();
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_8009F844(int);
    extern double func_801B527C(double);
    extern float fn_800E91BC(void *, void *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern const float lbl_802079DC[], lbl_802079E0[], lbl_802079E4[], lbl_802079E8[], lbl_802079EC[];
    extern const float lbl_802079F0[], lbl_802079F4[], lbl_802079F8[], lbl_802079FC[];
    extern const float lbl_80207A08[], lbl_80207A0C[], lbl_80207A10[], lbl_80207A20[], lbl_80207A24[];
    extern const double lbl_80207A18[];
    extern const float lbl_80207A28[], lbl_80207A2C[], lbl_80207A30[], lbl_80207A34[], lbl_80207A38[], lbl_80207A3C[], lbl_80207A40[];
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *pool = *(unsigned char **)(lbl_803381B0 + 0x18);
    Vector position = *(Vector *)(player + 0x184);
    Vector output;
    Vector rotation;
    unsigned char *context;
    unsigned char *actor;

    memset_like(&rotation, 0, 12);
    context = lbl_803381B0;
    *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = lbl_802079DC[0];
    *(unsigned int *)(context + 0xA78) |= 0x08000000U;
    switch (p[0xCE]) {
    case 0: {
        unsigned char *context;
        *(short *)(p + 0x9C) = 60;
        fn_800050EC(0, 0, 1);
        context = lbl_803381B0;
        *(float *)(context + 0x1AF4) = *(float *)(player + 0x19C);
        *(float *)(context + 0x1AF8) = *(float *)(player + 0x1A0) + lbl_802079E0[0];
        *(float *)(context + 0x1AFC) = *(float *)(player + 0x1A4) + lbl_802079E4[0];
        *(float *)(context + 0x1B00) = *(float *)(player + 0x19C);
        *(float *)(context + 0x1B04) = *(float *)(player + 0x1A0) + lbl_802079E8[0];
        *(float *)(context + 0x1B08) = *(float *)(player + 0x1A4);
        *(float *)(context + 0x1B24) = lbl_802079EC[0];
        *(short *)(p + 0x9C) = 45;
        ++p[0xCE];
        break;
    }
    case 1: {
        unsigned char *camera;
        *(float *)(context + 0x1BFC) = lbl_802079F0[0];
        if (*(float *)(player + 0x194) < lbl_802079F4[0])
            *(float *)(player + 0x194) += lbl_802079F8[0];
        camera = lbl_803381B0;
        *(float *)(camera + 0x1B10) -= lbl_802079FC[0];
        ++*(short *)(p + 0x9C);
        {
            double z = position.z;
            position.z = z + func_801B527C(
                *(short *)(p + 0x9C) * lbl_80207A08[0] * lbl_80207A0C[0] /
                lbl_80207A10[0]) * lbl_80207A18[0];
        }
        fn_800067D0(0, 0x80000, &position, &rotation, 0, &output, 0, 0);
        *(float *)(lbl_803381B0 + 0x1AFC) = output.z;
        if (p[0xCC] > 3) {
            actor = fn_8009F844(6);
            if (actor) {
                *(float *)(player + 0x194) = lbl_80207A0C[0];
                *(float *)(player + 0x2EC) = lbl_80207A0C[0];
                *(float *)(actor + 0x184) = lbl_80207A20[0];
                *(float *)(actor + 0x188) = lbl_80207A20[0];
                *(float *)(actor + 0x18C) = lbl_80207A24[0];
                ++p[0xCE];
            }
        }
        break;
    }
    case 2:
        actor = fn_8009F844(6);
        if (actor) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_80207A28[0], lbl_80207A2C[0], lbl_80207A30[0], lbl_80207A34[0], lbl_80207A38[0], lbl_80207A3C[0]);
            *(float *)(pool + 0x18) = lbl_80207A40[0];
            *(float *)(actor + 0x194) = lbl_80207A20[0];
            *(unsigned short *)(actor + 0xD8) |= 0x100;
            *(float *)(player + 0x194) = lbl_80207A0C[0];
            *(float *)(player + 0x2EC) = lbl_80207A0C[0];
            *(short *)(p + 0x9C) = 120;
            ++p[0xCE];
        }
        break;
    }
    *(float *)(pool + 0x18) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
}

void fn_8014066C(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern float lbl_80207A44[];
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    unsigned char *bytes = event;
    unsigned char *actor = lbl_802C6280;

    switch (bytes[0xCD]) {
    case 0:
        fn_800F93A4(actor, 0x74, 0, 1, 10);
        *(short *)(bytes + 0x9E) = 60;
        bytes[0xCD]++;
        break;
    case 1:
        if (--*(short *)(bytes + 0x9E) < 0) {
            fn_800F93A4(actor, 0x77, 0, 1, 10);
            bytes[0xCD]++;
        }
        break;
    case 2:
        if (bytes[0xCC] > 1) {
            fn_800F93A4(actor, 0, 0, 1, 240);
            *(float *)(actor + 0x104) = lbl_80207A44[0];
            bytes[0xCD]++;
        }
        break;
    }
}

void fn_80140758(void *event)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F844(int);
    extern void fn_8018B2E8(int, int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_8019D768(float *, float *);
    extern void fn_80005108(int, int);
    unsigned char *p = event;
    unsigned char *effect = lbl_803381B0 + 0xDF20;
    unsigned char *pool = *(unsigned char **)(lbl_803381B0 + 0x18);
    unsigned char *actor;
    Vector position;
    Vector copy;

    switch (p[0xCC]) {
    case 0:
        if (fn_8009F844(6)) {
            fn_8018B2E8(0x400, 260);
            *(short *)(p + 0xA0) = 250;
            p[0xCC]++;
        }
        break;
    case 1:
        if (--*(short *)(p + 0xA0) < 0) {
            fn_8018B2E8(0x401, 300);
            *(short *)(p + 0xA0) = 140;
            p[0xCC]++;
        }
        break;
    case 2:
        if (--*(short *)(p + 0xA0) < 0) {
            *(short *)(p + 0xA0) = 160;
            p[0xCC]++;
        }
        break;
    case 3:
        if (--*(short *)(p + 0xA0) < 0) {
            fn_8018B2E8(0x402, 140);
            *(short *)(p + 0xA0) = 130;
            p[0xCC]++;
        }
        break;
    case 4:
        p[0xCC]++;
        break;
    case 5:
        --*(short *)(p + 0xA0);
        actor = fn_8009F844(6);
        if (actor) {
            fn_8012A1C0(0);
            *(unsigned int *)(actor + 0x17C) &= ~0x01000000U;
            *(unsigned int *)(actor + 0x17C) |= 0x00C00000U;
            *(unsigned int *)(actor + 0x17C) &= ~0x00200000U;
            fn_800A42C4(actor, 44, 0, 0, 5);
            *(float *)(actor + 0x104) = 0.25f;
            p[0xCC]++;
        }
        break;
    case 6:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 6);
            *(short *)(p + 0x1A2) = 1;
            p[0xCC]++;
        }
        break;
    case 7:
        --*(short *)(p + 0xA0);
        actor = fn_8009F844(6);
        if (actor && (*(unsigned int *)(actor + 0x174) & 0x10000)) {
            fn_800A42C4(actor, 0x80000005, 0, 0, 5);
            *(unsigned int *)(actor + 0x17C) &= ~0x01000000U;
            *(unsigned int *)(actor + 0x17C) |= 0x00800000U;
            *(unsigned int *)(actor + 0x17C) &= ~0x00400000U;
            *(unsigned int *)(actor + 0x17C) |= 0x00200000U;
            *(float *)(actor + 0x104) = 1.0f;
            *(short *)(p + 0xA0) = 20;
            p[0xCC]++;
            *(float *)(pool + 0x18) = 1.92f;
            *(short *)(p + 0x1A0) = 0;
            *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x100;
            *(unsigned int *)effect |= 1;
            *(unsigned int *)(actor + 0x2C4) |= 0x40000;
        }
        break;
    case 8:
        actor = fn_8009F844(6);
        if (actor) {
            if (++*(short *)(p + 0x1A0) > 20)
                *(unsigned int *)(lbl_803381B0 + 0xA98) &= ~0x400U;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(2762.0f, 80.0f, 4523.0f,
                        0.01f, 5.79f, 190.0f);
            {
                unsigned char *context = lbl_803381B0;
                *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = 0.2f;
                *(unsigned int *)(context + 0xA78) |= 0x08000000U;
            }
            position = *(Vector *)(actor + 0x19C);
            position.y += 80.0f;
            copy = position;
            fn_8019D768((float *)&copy, (float *)(effect + 4));
            if ((*(unsigned int *)(actor + 0x174) & 0x10000) &&
                --*(short *)(p + 0xA0) < 0) {
                fn_800A42C4(actor, 45, 0, 0, 15);
                *(float *)(actor + 0x104) = 1.0f;
                *(short *)(p + 0xA0) = 90;
                p[0xCC]++;
            }
        }
        break;
    case 9:
        actor = fn_8009F844(6);
        if (actor) {
            fn_80004FF8(2701.0f, 50.0f, 4555.0f,
                        0.25f, 5.2f, 120.0f);
            {
                unsigned char *context = lbl_803381B0;
                *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = 0.2f;
                *(unsigned int *)(context + 0xA78) |= 0x08000000U;
            }
            position = *(Vector *)(actor + 0x19C);
            position.y += 80.0f;
            copy = position;
            fn_8019D768((float *)&copy, (float *)(effect + 4));
            *(float *)(pool + 0x18) -= 0.05f;
            if (*(float *)(pool + 0x18) <= 0.8f)
                *(float *)(pool + 0x18) = 0.8f;
        }
        if (--*(short *)(p + 0xA0) < 0) {
            actor = fn_8009F844(6);
            if (actor)
                fn_800A42C4(actor, 0x80000002, 0, 0x101, 15);
            {
                unsigned char *context = lbl_803381B0;
                *(short *)(p + 0x1AA) = 2;
                *(unsigned int *)(context + 0xC5C) |= 0x20000000U;
            }
            p[0xCC]++;
            *(unsigned int *)(lbl_803381B0 + 0xA98) &= ~0x100U;
        }
        break;
    case 10:
        fn_80005108(0, 1);
        p[0x91]++;
        break;
    }
}

void fn_80140CDC(void *event)
{
    typedef struct { float x, y, z; } Vec;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_8009FC80(void);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800A0094(int, unsigned int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F844(int);
    extern float fn_800E91BC(void *, void *);
    extern void fn_801C86F8(void *, float, float, float);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *object = 0;
    unsigned char *actor = 0;
    Vec output, position;

    switch (p[0x92]) {
    case 0: {
        /* Preserve the fade-call argument and following load schedule. */
        register int flags asm("r3") = 0x04000000;
        do {
            *(int *)(p + 0x198) = fn_800E28FC(flags, 0, 255, 60, 0);
        } while (0);
        {
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)(player + 0x2C4) |= 0x40000;
            *(unsigned int *)(*(unsigned char **)context + 0x2C4) |= 0x40000;
        }
        p[0x92]++;
        break;
    }
    case 1:
        if (fn_800E2A20(*(unsigned int *)(p + 0x198))) {
            fn_800E2A5C(*(int *)(p + 0x198));
            fn_8009FC80();
            fn_8009FEC0(0x88, 4, 6);
            fn_8009FEC0(0x87, 4, 6);
            fn_8009FEC0(6, 3, 6);
            fn_800A0094(0xE, 6);
            {
                unsigned char *context = lbl_803381B0;
                *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
                *(unsigned int *)(*(unsigned char **)context + 0x2C4) &= ~0x40000U;
                *(unsigned int *)(context + 0xA80) |= 0x8000;
            }
            p[0x92]++;
        }
        break;
    case 2:
        position = *(Vec *)(player + 0x184);
        position.y += 500.0f;
        position.z += 340.0f;
        fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
        object = fn_800F47C8(-1, 7, 0x87, 0, 0.0f, 255, output.x, output.y, output.z, 0x202, 0);
        *(void **)(p + 0xD8) = object;
        if (object) {
            object[0x277] = 0;
            *(unsigned int *)(object + 0x8C) |= 0x10;
            *(float *)(object + 0x80) = *(float *)(object + 0x78) = 0.9f;
        }
        fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
        object = fn_800F47C8(-1, 7, 0x88, 0, 0.0f, 255, output.x, output.y, output.z, 0x202, 0);
        *(void **)(p + 0xDC) = object;
        if (object) {
            object[0x277] = 0;
            *(unsigned int *)(object + 0x8C) |= 0x10;
            *(float *)(object + 0x80) = *(float *)(object + 0x78) = 0.88f;
        }
        fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
        object = fn_800F47C8(-1, 7, 0x88, 1, 0.0f, 255, output.x, output.y, output.z, 0x202, 0);
        *(void **)(p + 0xE0) = object;
        if (object) {
            object[0x277] = 0;
            *(unsigned int *)(object + 0x8C) |= 0x10;
            *(float *)(object + 0x80) = *(float *)(object + 0x78) = 0.86f;
        }
        p[0x92]++;
        break;
    case 3:
        actor = fn_8009F3C4(-1, 0x6B707, 6, 2, -2.0943952f, 255,
            0.0f, 900.0f, *(float *)(player + 0x18C) + 500.0f, 0x100201, 255, 0);
        if (actor) {
            fn_800A42C4(actor, 0x80000004U, 0, 1, 0);
            fn_800FE8C0(actor, 6, 0);
            *(unsigned int *)(actor + 0x7A8) |= 0x20;
            p[0x92]++;
        }
        break;
    case 4:
        if (*(short *)(p + 0xA2) == 0)
            *(short *)(p + 0xA2) = 1;
        else
            *(short *)(p + 0xA2) = 0;
        if (*(short *)(p + 0xA2) == 0) {
            for (object = *(unsigned char **)(lbl_803381B0 + 0xC84); object; object = *(unsigned char **)(object + 0x784)) {
                if (object[0x94] == 0x87 || object[0x94] == 0x88) {
                    if (!(object[0x277] & 0x80))
                        object[0x277]++;
                    else {
                        p[0x92]++;
                        break;
                    }
                }
            }
        }
        /* fall through */
    case 5:
        actor = fn_8009F844(6);
        if (actor) {
            if (*(float *)(actor + 0x188) > *(float *)(actor + 0x2D4))
                *(float *)(actor + 0x188) -= 2.5f;
            else {
                fn_800A42C4(actor, 0x80000002U, 0, 1, 15);
                p[0x92]++;
            }
        }
        break;
    case 6:
        if (p[0xCC] > 3) {
            for (object = *(unsigned char **)(lbl_803381B0 + 0xC84); object; object = *(unsigned char **)(object + 0x784)) {
                if (object[0x94] == 0x87 || object[0x94] == 0x88)
                    *(unsigned int *)(object + 0x2C4) |= 0x40000;
            }
            *(int *)(p + 0x198) = fn_800E28FC(0x14000000, 255, 0, 60, 0);
            actor = fn_8009F844(6);
            if (actor)
                *(unsigned int *)(actor + 0xA14) |= 0x10000;
            fn_8009FC80();
            fn_8009FEC0(6, 3, 6);
            fn_8009FEC0(0x26, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x8000U;
            p[0x92]++;
        }
        break;
    case 7:
        for (object = *(unsigned char **)(lbl_803381B0 + 0xC84); object; object = *(unsigned char **)(object + 0x784)) {
            if (object[0x94] == 0x87 || object[0x94] == 0x88) {
                if (object[0x277] > 2)
                    object[0x277] -= 2;
                else
                    p[0x92]++;
            }
        }
        break;
    }
    object = *(unsigned char **)(p + 0xD8);
    if (object && object[0x94] == 0x87) {
        *(float *)(object + 0x70) = fn_800E91BC(object + 0x19C, lbl_803381B0 + 0x19E8);
        *(unsigned int *)(object + 0x178) |= 0x10;
        *(float *)(object + 0xA4) += 0.01f;
        if (*(float *)(object + 0xA4) > 1.0f)
            *(float *)(object + 0xA4) = 0.0f;
        fn_801C86F8(object + 0x27C, -*(float *)(object + 0xA4), -*(float *)(object + 0xA4), 1.0f);
    }
    object = *(unsigned char **)(p + 0xDC);
    if (object && object[0x94] == 0x88) {
        *(float *)(object + 0x70) = fn_800E91BC(object + 0x19C, lbl_803381B0 + 0x19E8);
        *(unsigned int *)(object + 0x178) |= 0x10;
        *(float *)(object + 0xA4) += 0.005f;
        if (*(float *)(object + 0xA4) > 1.0f)
            *(float *)(object + 0xA4) = 0.0f;
        fn_801C86F8(object + 0x27C, 0.0f, -*(float *)(object + 0xA4), 1.0f);
    }
    object = *(unsigned char **)(p + 0xE0);
    if (object && object[0x94] == 0x88) {
        *(float *)(object + 0x70) = fn_800E91BC(object + 0x19C, lbl_803381B0 + 0x19E8);
        *(unsigned int *)(object + 0x178) |= 0x10;
        *(float *)(object + 0xA4) += 0.002f;
        if (*(float *)(object + 0xA4) > 1.0f)
            *(float *)(object + 0xA4) = 0.0f;
        *(float *)(object + 0xA8) += 0.001f;
        if (*(float *)(object + 0xA8) > 1.0f)
            *(float *)(object + 0xA8) = 0.0f;
        fn_801C86F8(object + 0x27C, *(float *)(object + 0xA8), -*(float *)(object + 0xA4), 1.0f);
    }
}

void fn_8014143C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *event);
    extern void (*lbl_8023E6E8[3])(void *event);

    if (*(unsigned int *)(lbl_803381B0 + 0x118) & 0x1000) {
        fn_8019CF9C(event);
    } else {
        lbl_8023E6E8[((unsigned char *)event)[0x90]](event);
    }
}

extern void fn_8018A344(int, int);
extern void fn_8009F65C(int);
extern void fn_8012A478(void);

void fn_8014148C(unsigned char *event)
{
    fn_8018A344(1, 0);
    fn_8009F65C(1);
    fn_8012A478();
    event[0x90] = 1;
}

void fn_801414D4(void *event)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A744(void *, int);
    extern void *fn_8009F8A4(int, int);
    extern void fn_800D7704(void *, void *, int, int);
    extern void fn_8019D768(float *, float *);
    extern void fn_8019CF9C(void *);
    extern const float lbl_80207AC8[], lbl_80207ACC[], lbl_80207AD0[];
    Vector screen;
    Vector left;
    Vector right;
    Vector position;
    Vector end;
    unsigned char *bytes = event;
    unsigned char *actor;
    unsigned char *context;
    signed char count = 0;

    switch (bytes[0x91]) {
    case 0:
        fn_8018A744(event, 1);
        actor = *(unsigned char **)(lbl_803381B0 + 0xC78);
        while (actor) {
            if (actor[0x94] == 0)
                *(unsigned int *)(actor + 0x8C) |= 0x2000;
            actor = *(unsigned char **)(actor + 0x784);
        }
        context = lbl_803381B0;
        *(unsigned int *)(context + 0x118) |= 0x4000;
        *(unsigned int *)(context + 0xC5C) |= 0x02000000;
        actor = fn_8009F8A4(0x27, 0);
        if (actor) {
            left = *(Vector *)(*(unsigned char **)(actor + 0x250) + 0x184);
            left.z -= lbl_80207AC8[0];
        }
        actor = fn_8009F8A4(0x27, 1);
        if (actor) {
            right = *(Vector *)(*(unsigned char **)(actor + 0x250) + 0x184);
            right.z += lbl_80207AC8[0];
        }
        position = left;
        end = right;
        fn_800D7704(&position, &end, 1, 1);
        bytes[0x91]++;
    case 1:
        actor = *(unsigned char **)(lbl_803381B0 + 0xC78);
        while (actor) {
            if (actor[0x94] == 0 && !(*(unsigned int *)(actor + 0x790) & 0x200)) {
                position = *(Vector *)(actor + 0x19C);
                fn_8019D768((float *)&position, (float *)&screen);
                if (screen.x > lbl_80207ACC[0] || screen.x < lbl_80207AD0[0]) {
                    *(unsigned int *)(actor + 0x7A8) |= 0x80000000U;
                    *(unsigned int *)(actor + 0x790) &= ~1U;
                }
                count++;
            }
            actor = *(unsigned char **)(actor + 0x784);
        }
        if (count == 0)
            fn_8019CF9C(event);
        break;
    }
}

void fn_80141728(void *event)
{
    struct Vector { float x, y, z; };
    struct EventState { unsigned char reserved[0x92]; volatile unsigned char step; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_8009F8A4(int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800050EC(int, int, int);
    unsigned char *p = event;
    struct EventState *state = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    unsigned char *spawn;

    switch (state->step) {
    case 0:
        if (*(float *)(player + 0x2D4) != *(float *)(player + 0x188))
            fn_800F93A4(player, 5, 0, 0, 10);
        else
            fn_800F93A4(player, 0, 0, 1, 15);
        state->step++;
        break;
    case 1:
        *(float *)(player + 0x7EC) += 0.8f;
        if (*(float *)(player + 0x2D4) == *(float *)(player + 0x188)) {
            fn_800F93A4(player, 0, 0, 1, 10);
            state->step++;
        }
        break;
    case 2:
        if (fn_8012A4B0()) {
            fn_8012A368(1);
            actor = fn_8009F3C4(-1, 0x40007, 0x27, 0, 0.0f, 255,
                0.0f, 0.0f, 9800.0f, 0x202, 255, 0);
            if (actor) {
                *(float *)(actor + 0x270) = 20.0f;
                fn_800FE8C0(actor, 1, 1);
                state->step++;
            }
            {
                unsigned char *context = lbl_803381B0;
                *(float *)(context + 0x1BFC) = 0.3f;
                *(unsigned int *)(context + 0xA78) |= 0x08000000U;
            }
            fn_800050EC(0, 0, 1);
            {
                unsigned char *context = lbl_803381B0;
                *(struct Vector *)(context + 0x1AF4) = *(struct Vector *)(player + 0x19C);
                *(float *)(context + 0x1AF8) = 100.0f;
                *(struct Vector *)(context + 0x1B00) = *(struct Vector *)(player + 0x19C);
                *(float *)(context + 0x1B04) = 100.0f;
                *(float *)(context + 0x1B08) += 280.0f;
                *(float *)(context + 0x1B24) = 260.0f;
            }
        }
        break;
    case 3:
        actor = fn_8009F8A4(0x27, 0);
        if (actor && *(float *)(player + 0x18C) - *(float *)(*(unsigned char **)(actor + 0x250) + 0x18C) < 1000.0f) {
            *(short *)(p + 0xA0) = 40;
            fn_800FE8C0(actor, 1, 2);
            state->step++;
        }
        break;
    case 4:
        if (--*(short *)(p + 0xA0) < 0) {
            actor = fn_8009F3C4(-1, 0x40007, 0x27, 1, 3.1415927f, 255,
                0.0f, 0.0f, 13800.0f, 0x202, 255, 0);
            if (actor) {
                *(float *)(actor + 0x270) = 20.0f;
                fn_800FE8C0(actor, 1, 1);
                state->step++;
                {
                    unsigned char *context = lbl_803381B0;
                    *(float *)(context + 0x1B08) = *(float *)(player + 0x1A4) - 290.0f;
                    *(float *)(context + 0x1B24) = 250.0f;
                }
            }
        }
        break;
    case 5:
        actor = fn_8009F8A4(0x27, 1);
        if (actor && *(float *)(player + 0x18C) - *(float *)(*(unsigned char **)(actor + 0x250) + 0x18C) > -1000.0f) {
            fn_800FE8C0(actor, 1, 2);
            state->step++;
        }
        break;
    case 6:
        actor = fn_8009F8A4(0x27, 1);
        if (actor && !actor[0x91]) {
            *(unsigned int *)(lbl_803381B0 + 0x118) |= 0x8000;
            state->step++;
        }
        break;
    case 7:
        *(short *)(p + 0xA0) = 10;
        state->step++;
        break;
    case 8:
        if (--*(short *)(p + 0xA0) < 0) {
            for (actor = *(unsigned char **)(lbl_803381B0 + 0xC78); actor; actor = *(unsigned char **)(actor + 0x784)) {
                if ((*(unsigned int *)(actor + 0x94) & 0xFFFF0000U) == 0x27010000U) {
                    spawn = fn_8009F3C4(-1, 0x6B707, 0, 0, 3.1415927f, 255,
                        0.0f, 120.0f, *(float *)(*(unsigned char **)(actor + 0x250) + 0x18C), 0x100201, 255, 0);
                    if (spawn) {
                        *(unsigned int *)(spawn + 0x8C) &= ~0x2000U;
                        fn_800FE8D8(spawn, 1, 1, 4, 0);
                        *(short *)(p + 0xA0) = 9;
                        if (*(short *)(p + 0xA2) > 2)
                            *(unsigned int *)(spawn + 0x790) &= ~0x200U;
                    }
                    ++*(short *)(p + 0xA2);
                }
                if (*(float *)(p + 0xA8) < 2.0f &&
                    (*(unsigned int *)(actor + 0x94) & 0xFFFF0000U) == 0x27000000U) {
                    spawn = fn_8009F3C4(-1, 0x6B707, 0, 0, 0.0f, 255,
                        0.0f, 200.0f, *(float *)(*(unsigned char **)(actor + 0x250) + 0x18C), 0x100201, 255, 0);
                    if (spawn) {
                        *(float *)(spawn + 0x7EC) = 15.0f;
                        *(float *)(p + 0xA8) += 1.0f;
                    }
                }
                if (!actor[0x94] && !(*(unsigned int *)(actor + 0x790) & 0x200)) {
                    if (*(float *)(actor + 0x7EC) < 0.0f)
                        *(unsigned int *)(actor + 0x8C) |= 0x2000;
                    *(float *)(actor + 0x18C) -= 4.0f;
                }
            }
        }
        for (actor = *(unsigned char **)(lbl_803381B0 + 0xC78); actor; actor = *(unsigned char **)(actor + 0x784)) {
            if (!actor[0x94]) {
                if (*(float *)(actor + 0x7EC) < 0.0f)
                    *(unsigned int *)(actor + 0x8C) |= 0x2000;
                *(float *)(actor + 0x18C) -= 4.0f;
            }
        }
        if (*(short *)(p + 0xA2) > 2) {
            state->step++;
            fn_800FE8C0(event, 2, 0);
        }
        break;
    }
}

extern void (*lbl_8023E6F4[3])(void *event);

void fn_80141D80(void *event) {
    lbl_8023E6F4[((unsigned char *)event)[0x90]](event);
}

void fn_80141DB8(void *event)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *bytes = event;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (bytes[0x91]) {
    case 0:
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) > 60.0f) {
            bytes[0x91]++;
        }
        break;
    case 1: {
        unsigned char *context;
        fn_8018A344(1, 0);
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xA80) |= 0xC0000;
        *(unsigned int *)(context + 0xA70) |= 8;
        bytes[0x91] = 0;
        bytes[0x90] = 1;
        break;
    }
    }
}

void fn_80141E64(void *event)
{
    struct Vector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F8A4(int, int);
    extern void fn_800050EC(int, int, int);
    extern int fn_80129D10(int, int);
    extern int fn_80005378(int, int, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_8004D6D4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800A00E0(int, int, int, int, int);
    extern void fn_8009FC30(int, unsigned int, int);
    extern const float lbl_80207B28[], lbl_80207B2C[], lbl_80207B30[], lbl_80207B34[];
    extern const float lbl_80207B38[], lbl_80207B40[], lbl_80207B44[];
    extern const float lbl_80207B48[], lbl_80207B4C[], lbl_80207B50[];
    unsigned char *bytes = event;
    unsigned char *actor;
    unsigned char *context;

    switch (bytes[0x91]) {
    case 0:
        actor = fn_8009F8A4(0x27, 0);
        if (actor) {
            fn_800050EC(0, 0, 0);
            context = lbl_803381B0;
            *(struct Vector *)(context + 0x1AF4) = *(struct Vector *)(*(unsigned char **)(actor + 0x250) + 0x19C);
            *(float *)(context + 0x1AF8) += lbl_80207B28[0];
            *(struct Vector *)(context + 0x1B00) = *(struct Vector *)(*(unsigned char **)(actor + 0x250) + 0x19C);
            *(float *)(context + 0x1B04) += lbl_80207B2C[0];
            *(float *)(context + 0x1B08) += lbl_80207B30[0];
            *(float *)(context + 0x1B24) = lbl_80207B34[0];
            *(short *)(bytes + 0xA0) = 30;
            bytes[0x91]++;
        }
        break;
    case 1:
        if (--*(short *)(bytes + 0xA0) < 0) {
            *(unsigned int *)(lbl_803381B0 + 0x118) |= 0x8000;
            fn_80129D10(1, 13);
            fn_80005378(2, 5, lbl_80207B38[0]);
            bytes[0x91]++;
        }
        break;
    case 2:
        actor = fn_8009F8A4(0x27, 0);
        if (actor) {
            actor = fn_8009F3C4(-1, 0x6B707, 12, 0, 0.0f, 255,
                0.0f, lbl_80207B40[0], *(float *)(*(unsigned char **)(actor + 0x250) + 0x18C), 0x100201, 255, 0);
            if (actor) {
                fn_800FE8C0(actor, 6, 0);
                fn_8004D6D4(actor, 0x80000002, 0, 0, 0);
                *(float *)(actor + 0x7EC) = lbl_80207B44[0];
                *(unsigned int *)(actor + 0x8C) &= ~0x2000U;
                *(unsigned char **)(bytes + 0xD8) = actor;
                bytes[0x91]++;
            }
        }
    case 3:
        actor = fn_8009F8A4(0x27, 1);
        if (actor) {
            actor = fn_8009F3C4(-1, 0x6B707, 12, 0, 0.0f, 255,
                0.0f, lbl_80207B48[0], *(float *)(*(unsigned char **)(actor + 0x250) + 0x18C), 0x100201, 255, 0);
            if (actor) {
                fn_800FE8C0(actor, 6, 0);
                *(unsigned char **)(bytes + 0xDC) = actor;
                bytes[0x91]++;
            }
        }
        break;
    case 4:
        actor = *(unsigned char **)(bytes + 0xD8);
        if (actor) {
            if (*(float *)(actor + 0x7EC) < 0.0f) {
                fn_800FE8C0(actor, 1, 0);
                *(unsigned int *)(actor + 0x8C) |= 0x2000;
                fn_800FE8C0(event, 2, 0);
                fn_800A00E0(actor[0x94], actor[0x90], actor[0x91], actor[0x92], actor[0x93]);
                fn_8009FC30(actor[0x94], *(unsigned int *)(actor + 0x8C), 1);
            }
            *(float *)(actor + 0x7EC) += lbl_80207B4C[0];
            *(float *)(actor + 0x18C) += lbl_80207B50[0];
        }
        break;
    }
}

void fn_801421B4(void *event)
{
    extern void fn_8018B500(int id, int mode, int enabled);
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8019CF9C(void *event);

    fn_8018B500(45, 3, 1);
    fn_8018A744(event, 0);
    fn_8019CF9C(event);
}

void fn_80142200(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8023E700[])(void *event);

    if (*(unsigned int *)(lbl_803381B0 + 0x118) & 0x400) {
        *(unsigned int *)((unsigned char *)event + 0x8C) = 0;
    } else {
        lbl_8023E700[((unsigned char *)event)[0x90]](event);
    }
}

void fn_80142254(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8012A0E4(int channel, int sound);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);

    unsigned char *entity = lbl_802C6280;
    *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x000F8000;
    fn_8012A0E4(0, 9);
    fn_8018A344(1, 0);
    fn_8009FEC0(0x26, 4, 6);
    fn_800F93A4(entity, 0x30, 0, 1, 0);
    ((unsigned char *)event)[0x90] = 1;
}

void fn_801422E0(void *event)
{
    struct Position { float x, y, z; };
    extern const struct Position lbl_80207B54;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *lbl_80338238;
    extern int fn_8018AC50(void *event, void *position, void *rotation);
    extern void fn_801424B0(void *event);
    extern void fn_8014253C(void *event);
    extern void fn_801427D0(void *event);
    extern void *fn_800F4A14(int kind, int subtype);
    extern void fn_80142A3C(void *actor);
    extern void fn_8019CAC0(void *actor);
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8019C7CC(void *actor);
    extern void fn_800FE8C0(void *event, int state, int substate);
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    extern void fn_80005108(int, int);
    extern void fn_8018B180(unsigned int mask, int enabled);
    extern void fn_8012A1C0(int channel);
    extern int fn_8012A200(int channel);
    extern void fn_8012A0E4(int channel, int sound);
    extern void fn_8019CF9C(void *event);
    struct Position position = lbl_80207B54;
    unsigned char *bytes = event;
    unsigned char *entity = lbl_802C6280;
    unsigned int *flags = (unsigned int *)(lbl_803381B0 + 0xDF20);
    void *actor;

    switch (bytes[0x91]) {
    case 0:
        bytes[0x91]++;
        break;
    case 1:
        if (fn_8018AC50(event, &position, 0)) {
            bytes[0x91] = 2;
            fn_8012A478();
        } else {
            fn_801424B0(event);
            fn_8014253C(event);
            fn_801427D0(event);
            actor = fn_800F4A14(0x26, 0);
            if (actor)
                fn_80142A3C(actor);
        }
        break;
    case 2:
        {
            void *cleanup = lbl_80338238;
            *flags &= ~1U;
            fn_8019CAC0(cleanup);
        }
        fn_8018A744(event, 4);
        actor = fn_800F4A14(0x26, 0);
        if (actor)
            fn_8019C7CC(actor);
        do {
            fn_800FE8C0(entity, 1, 15);
            fn_800F93A4(entity, 5, 0, 0, 0);
            fn_80005108(0, 1);
        } while (0);
        fn_8018B180(2, 1);
        bytes[0x91]++;
        if (*(short *)(bytes + 0xA2) == 0)
            fn_8012A1C0(0);
        break;
    case 3:
        if (*(short *)(bytes + 0xA2) == 0) {
            if (!fn_8012A200(0))
                break;
            fn_8012A0E4(0, 0);
        }
        *(unsigned int *)(lbl_803381B0 + 0x118) |= 0x400;
        fn_8019CF9C(event);
        break;
    }
}

void fn_801424B0(void *event)
{
    extern int fn_800D7A54(void *event);
    extern void fn_8012A1C0(int channel);
    extern int fn_8012A200(int channel);
    extern void fn_8012A0E4(int channel, int sound);
    unsigned char *bytes = event;

    switch (bytes[0xCC]) {
    case 0:
        if (fn_800D7A54(event) != 0) {
            fn_8012A1C0(0);
            bytes[0xCC]++;
        }
        break;
    case 1:
        if (fn_8012A200(0) != 0) {
            fn_8012A0E4(0, 9);
            bytes[0xCC] = 4;
        }
        break;
    }
}

void fn_8014253C(void *event)
{
    struct Vector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_80207B60[], lbl_80207B64[], lbl_80207B68[], lbl_80207B6C[], lbl_80207B70[];
    extern const float lbl_80207B74[], lbl_80207B78[], lbl_80207B7C[], lbl_80207B80[];
    extern const float lbl_80207B84[], lbl_80207B88[], lbl_80207B8C[];
    extern void fn_800050EC(int, int, int);
    extern void *fn_800F4A14(int kind, int subtype);
    extern void fn_8012A368(int sound);
    unsigned char *bytes = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;

    switch (bytes[0x92]) {
    case 0: {
        unsigned char *context;
        fn_800050EC(0, 0, 0);
        actor = fn_800F4A14(0x26, 0);
        if (actor) {
            context = lbl_803381B0;
            *(float *)(actor + 0x194) += lbl_80207B60[0];
            *(struct Vector *)(context + 0x1AF4) = *(struct Vector *)(actor + 0x19C);
            *(float *)(context + 0x1AF8) = lbl_80207B64[0];
            *(struct Vector *)(context + 0x1B00) = *(struct Vector *)(actor + 0x19C);
            *(float *)(context + 0x1B04) = lbl_80207B68[0];
            *(float *)(context + 0x1B00) -= lbl_80207B6C[0];
            *(float *)(context + 0x1B24) = lbl_80207B70[0];
            if (bytes[0xCC] > 3) {
                *(short *)(bytes + 0x9E) = 80;
                bytes[0x92]++;
            }
        }
        break;
    }
    case 1: {
        unsigned char *context;
        fn_800050EC(0, 0, 1);
        context = lbl_803381B0;
        *(float *)(context + 0x1B10) += lbl_80207B74[0];
        *(float *)(context + 0x1AF8) -= lbl_80207B78[0];
        *(float *)(context + 0x1B00) += lbl_80207B7C[0];
        *(float *)(context + 0x1B04) -= lbl_80207B78[0];
        *(float *)(context + 0x1B24) -= lbl_80207B80[0];
        if (--*(short *)(bytes + 0x9E) == 1) {
            actor = fn_800F4A14(0x26, 0);
            if (actor) {
                actor[0x91] = 1;
                fn_8012A368(0);
            }
        }
        if (*(short *)(bytes + 0x9E) < 0) {
            fn_8012A368(0);
            *(short *)(bytes + 0x9E) = 100;
            bytes[0x92]++;
        }
        break;
    }
    case 2: {
        if (--*(short *)(bytes + 0x9E) < 0) {
            actor = fn_800F4A14(0x26, 0);
            if (actor) {
                actor[0x91] = 2;
                actor[0x92] = 0;
            }
            *(short *)(bytes + 0x9E) = 20;
            bytes[0x92]++;
        }
        break;
    }
    case 3: {
        unsigned char *context;
        if (bytes[0xCD] > 1) {
            context = lbl_803381B0;
            *(unsigned int *)(context + 0xA78) |= 0x08000000;
            *(float *)(context + 0x1C00) = lbl_80207B84[0];
            *(float *)(context + 0x1B10) = lbl_80207B88[0];
            *(float *)(context + 0x1AF4) = *(float *)(player + 0x60);
            *(float *)(context + 0x1AF8) = *(float *)(player + 0x64) + lbl_80207B8C[0];
            *(float *)(context + 0x1AFC) = *(float *)(player + 0x68);
        }
        break;
    }
    }
}

void fn_801427D0(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80207B90[], lbl_80207B94[], lbl_80207B98[], lbl_80207B9C[];
    extern const float lbl_80207BA0[], lbl_80207BA4[], lbl_80207BA8[], lbl_80207BAC[], lbl_80207BB0[];
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    extern void fn_8012A1C0(int channel);
    unsigned char *bytes = event;
    unsigned char *actor = lbl_802C6280;
    unsigned char *context;

    switch (bytes[0xCD]) {
    case 0:
        if (bytes[0x92] > 2)
            bytes[0xCD]++;
        break;
    case 1:
        fn_800F93A4(actor, 0x30, 0, 1, 0);
        do {
            fn_8012A1C0(0);
        } while (0);
        bytes[0xCD]++;
        break;
    case 2:
        *(float *)(actor + 0x188) += lbl_80207B90[0];
        if (*(float *)(actor + 0x188) > lbl_80207B94[0])
            bytes[0xCD]++;
        break;
    case 3:
        *(float *)(actor + 0x7EC) = lbl_80207B98[0];
        bytes[0xCD]++;
        break;
    case 4:
        if (*(float *)(actor + 0x7EC) < lbl_80207B9C[0]) {
            fn_800F93A4(actor, 7, 0, 0, 8);
            *(short *)(bytes + 0xA0) = 10;
            *(float *)(bytes + 0xA4) = *(float *)(actor + 0x64);
            bytes[0xCD]++;
        }
        *(float *)(actor + 0x7EC) += lbl_80207BA0[0];
        break;
    case 5:
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xA98) |= 0x100;
        *(float *)(context + 0x1B28) -= lbl_80207BA4[0];
        *(float *)(actor + 0x7EC) = lbl_80207BA8[0];
        if (--*(short *)(bytes + 0xA0) < 0) {
            *(float *)(context + 0x1B00) = *(float *)(actor + 0x60) - lbl_80207BAC[0];
            *(float *)(context + 0x1B04) = *(float *)(actor + 0x64) + lbl_80207BB0[0];
            *(float *)(context + 0x1B08) = *(float *)(actor + 0x68);
            *(short *)(bytes + 0xA0) = 60;
            bytes[0xCD]++;
        }
        break;
    case 6:
        --*(short *)(bytes + 0xA0);
        *(float *)(actor + 0x7EC) = lbl_80207BA8[0];
        if (*(short *)(bytes + 0xA0) < 0) {
            fn_800F93A4(actor, 9, 0, 0, 8);
            *(short *)(bytes + 0xA0) = 8;
            bytes[0xCD]++;
        }
        break;
    case 7:
        if (--*(short *)(bytes + 0xA0) < 0) {
            fn_800F93A4(actor, 0, 0, 0, 8);
            bytes[0x91]++;
        }
        break;
    }
}

void fn_80142A3C(void *object)
{
    extern const float lbl_80207BB4[], lbl_80207BB8[], lbl_80207BBC[], lbl_80207BC0[], lbl_80207BC4[], lbl_80207BC8[];
    struct Vector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern float fn_8019D704(void);
    extern int fn_80005378(int, int, float);
    unsigned char *p = object;
    unsigned char *context;
    switch (p[0x91]) {
    case 0:
        break;
    case 1:
        switch (p[0x92]) {
        case 0:
            *(struct Vector *)(p + 0x7AC) = *(struct Vector *)(p + 0x60);
            p[0x92]++;
            break;
        case 1:
            *(float *)(p + 0x68) = fn_8019D704() * lbl_80207BB4[0] + *(float *)(p + 0x7B4);
            *(float *)(p + 0x60) = fn_8019D704() * lbl_80207BB4[0] + *(float *)(p + 0x7AC);
            break;
        }
        break;
    case 2:
        switch (p[0x92]) {
        case 0:
            context = lbl_803381B0;
            *(float *)(p + 0x7AC) = *(float *)(context + 0x19E8) + lbl_80207BB8[0] - *(float *)(p + 0x60);
            *(float *)(p + 0x7B0) = *(float *)(context + 0x19EC) + lbl_80207BB8[0] - *(float *)(p + 0x64);
            *(float *)(p + 0x7B4) = *(float *)(context + 0x19F0) - lbl_80207BBC[0] - *(float *)(p + 0x68);
            *(float *)(p + 0x7AC) /= lbl_80207BC0[0];
            *(float *)(p + 0x7B0) /= lbl_80207BC0[0];
            *(float *)(p + 0x7B4) /= lbl_80207BC0[0];
            fn_80005378(2, 5, lbl_80207BC4[0]);
            p[0x92]++;
            break;
        case 1:
            *(float *)(p + 0x74) -= lbl_80207BC8[0];
            *(float *)(p + 0x60) += *(float *)(p + 0x7AC);
            *(float *)(p + 0x64) += *(float *)(p + 0x7B0);
            *(float *)(p + 0x68) += *(float *)(p + 0x7B4);
            break;
        }
        break;
    }
}

extern void (*lbl_8023E708[])(void *event);

void fn_80142BDC(void *event) {
    lbl_8023E708[((unsigned char *)event)[0x90]](event);
}

void fn_80142C14(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F844(int kind);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int sound);
    extern void fn_800D79D8(void);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    unsigned char *bytes = event;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *actor = lbl_802C6280;

    switch (bytes[0x91]) {
    case 0:
        if (fn_8009F844(12) == 0) {
            fn_8012A478();
            bytes[0x91]++;
        }
        break;
    case 1:
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) > 60.0f) {
            if (fn_8012A4B0() != 0) {
                fn_8012A368(2);
                fn_800D79D8();
                bytes[0x90] = 1;
                bytes[0x91] = 0;
                fn_8018A344(3, 3);
                fn_8009FEC0(12, 3, 6);
                fn_8009FEC0(0x27, 3, 6);
                fn_8009FEC0(0x28, 3, 6);
                fn_8009FEC0(0x29, 3, 6);
                fn_8009FEC0(0x2F, 4, 6);
                *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x020C0000U;
                *(unsigned int *)(actor + 0x8C) &= ~0x1000U;
            }
        }
        break;
    }
}

void fn_80142D44(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8019CF9C(void *event);
    unsigned char *bytes = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor = lbl_802C6280;

    *(unsigned int *)(context + 0x118) |= 0x1800;
    *(unsigned int *)(context + 0xA80) &= ~0x02000000U;
    *(unsigned int *)(context + 0xA80) &= ~0x00080000U;
    *(unsigned int *)(actor + 0x8C) |= 0x1000;
    *(unsigned int *)(*(unsigned char **)(bytes + 0xD8) + 0x7A8) |= 0x80000000U;
    *(unsigned int *)(*(unsigned char **)(bytes + 0xDC) + 0x7A8) |= 0x80000000U;
    fn_8018A744(event, 0);
    *(unsigned int *)(lbl_803381B0 + 0xC5C) |= 0x01000000;
    fn_8019CF9C(event);
}

void fn_80142DE0(void *event)
{
    struct Vector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F8A4(int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_8004D6D4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern const float lbl_80207BDC[];
    extern const float lbl_80207BE0[], lbl_80207BE4[], lbl_80207BE8[], lbl_80207BEC[];
    extern const float lbl_80207BF0[], lbl_80207BF4[], lbl_80207BF8[], lbl_80207BFC[];
    extern const float lbl_80207C00[], lbl_80207C04[];
    unsigned char *bytes = event;
    unsigned char *actor;
    unsigned char *context;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (bytes[0x91]) {
    case 0: {
        unsigned char *object;

        actor = fn_8009F8A4(0x27, 0);
        if (!actor)
            break;
        *(void **)(bytes + 0xD8) = actor;
        object = fn_8009F3C4(-1, 0x6B707, 12, 0, 3.1415927f, 255,
                            0.0f, 0.0f,
                            *(float *)(*(unsigned char **)(actor + 0x1060) + 0x18C) + 300.0f,
                            0x100201, 255, 0);
        if (!object)
            break;
        *(void **)(bytes + 0xDC) = object;
        fn_800FE8C0(object, 6, 0);
        fn_8004D6D4(*(unsigned char **)(bytes + 0xDC), 0x80000003U, 0, 0, 0);
        *(float *)(*(unsigned char **)(bytes + 0xDC) + 0x7EC) = lbl_80207BDC[0];
        bytes[0x91]++;
        break;
    }
    case 1:
        actor = fn_8009F8A4(0x27, 1);
        if (!actor)
            break;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_80207BE0[0], lbl_80207BE4[0], lbl_80207BE8[0],
                    lbl_80207BEC[0], lbl_80207BF0[0], lbl_80207BF4[0]);
        *(unsigned int *)(actor + 0x7A8) |= 0x80000000U;
        bytes[0x91]++;
        break;
    case 2: {
        unsigned char *object;

        *(float *)(*(unsigned char **)(bytes + 0xDC) + 0x7EC) += step;
        *(float *)(*(unsigned char **)(bytes + 0xDC) + 0x18C) -= lbl_80207BF8[0];
        object = *(unsigned char **)(bytes + 0xDC);
        if (*(float *)(object + 0x188) == *(float *)(object + 0x2D4)) {
            *(float *)(object + 0x194) = 0.0f;
            fn_8004D6D4(*(unsigned char **)(bytes + 0xDC), 0x80000000U, 0, 1, 5);
            bytes[0x91]++;
        }
        break;
    }
    case 3:
        fn_800FE8C0(*(void **)(bytes + 0xD8), 1, 1);
        *(float *)(*(unsigned char **)(bytes + 0xD8) + 0x270) = lbl_80207BFC[0];
        *(short *)(bytes + 0xA0) = 100;
        bytes[0x91]++;
        break;
    case 4:
        if (*(short *)(bytes + 0xA0) > 34) {
            fn_800050EC(0, 0, 1);
            context = lbl_803381B0;
            *(unsigned int *)(context + 0xA78) |= 0x08000000;
            *(float *)(context + 0x1BFC) += lbl_80207C00[0];
            *(float *)(context + 0x1C00) += lbl_80207C00[0];
            *(struct Vector *)(context + 0x1AF4) =
                *(struct Vector *)(*(unsigned char **)(
                    *(unsigned char **)(bytes + 0xD8) + 0x250) + 0x19C);
            *(float *)(context + 0x1AF8) += lbl_80207C04[0];
        }
        if (--*(short *)(bytes + 0xA0) < 0)
            fn_800FE8C0(event, 2, 0);
        break;
    }
}

void fn_801430B4(void *event) {
    extern void (*lbl_8023E714[3])(void *);
    lbl_8023E714[((unsigned char *)event)[0x90]](event);
}

void fn_801430EC(void *event)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F844(int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8012A1C0(int);
    extern const float lbl_80207C08[], lbl_80207C0C[], lbl_80207C10[], lbl_80207C14[], lbl_80207C18[], lbl_80207C1C[];
    extern const float lbl_80207C20[], lbl_80207C24[], lbl_80207C28[], lbl_80207C2C[], lbl_80207C30[], lbl_80207C34[];
    unsigned char *bytes = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *context;
    Vector output;
    Vector position;

    if (fn_8009F844(6))
        return;
    switch (bytes[0x91]) {
    case 0:
        fn_8009F65C(1);
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xAC0) |= 0x40000000;
        *(unsigned int *)(context + 0xA8C) |= 0x02000000;
        fn_8018A344(1, 3);
        fn_8009FEC0(6, 3, 6);
        fn_8009FEC0(0x2A, 3, 6);
        fn_8009FEC0(0x2B, 3, 6);
        fn_8009FEC0(0x88, 3, 6);
        fn_8009FEC0(0x2F, 4, 4);
        fn_8009FEC0(0x88, 4, 4);
        fn_8009FEC0(0x87, 4, 4);
        fn_8009FEC0(0x26, 4, 4);
        bytes[0x91]++;
        break;
    case 1:
        position = *(Vector *)(player + 0x184);
        position.y = lbl_80207C08[0];
        position.z = lbl_80207C0C[0];
        if (!*(void **)(bytes + 0xD8)) {
            unsigned char *actor;
            fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
            actor = fn_800F47C8(-1, 7, 0x87, 0, lbl_80207C10[0], 255, output.x, output.y, output.z, 0x202, 0);
            if (actor) {
                *(float *)(actor + 0xA8) = *(float *)(actor + 0xA4) = lbl_80207C14[0];
                *(float *)(actor + 0xAC) = lbl_80207C18[0];
                *(unsigned int *)(actor + 0x8C) |= 0x10;
                actor[0x277] = 1;
                *(float *)(actor + 0x80) = *(float *)(actor + 0x78) = lbl_80207C1C[0];
                *(void **)(bytes + 0xD8) = actor;
            }
        }
        if (!*(void **)(bytes + 0xDC)) {
            unsigned char *actor;
            fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
            actor = fn_800F47C8(-1, 7, 0x88, 0, lbl_80207C10[0], 255, output.x, output.y, output.z, 0x202, 0);
            if (actor) {
                *(float *)(actor + 0xA8) = lbl_80207C20[0];
                *(float *)(actor + 0xAC) = lbl_80207C18[0];
                *(unsigned int *)(actor + 0x8C) |= 0x10;
                actor[0x277] = 1;
                *(void **)(bytes + 0xDC) = actor;
                *(float *)(actor + 0x80) = *(float *)(actor + 0x78) = lbl_80207C24[0];
            }
        }
        if (!*(void **)(bytes + 0xE0)) {
            unsigned char *actor;
            fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
            actor = fn_800F47C8(-1, 7, 0x88, 1, lbl_80207C10[0], 255, output.x, output.y, output.z, 0x202, 0);
            if (actor) {
                *(float *)(actor + 0xA4) = lbl_80207C28[0];
                *(float *)(actor + 0xA8) = lbl_80207C2C[0];
                *(float *)(actor + 0xAC) = lbl_80207C18[0];
                *(unsigned int *)(actor + 0x8C) |= 0x10;
                actor[0x277] = 1;
                *(void **)(bytes + 0xE0) = actor;
                *(float *)(actor + 0x80) = *(float *)(actor + 0x78) = lbl_80207C30[0];
            }
        }
        if (!*(void **)(bytes + 0xE4)) {
            unsigned char *actor;
            actor = fn_8009F3C4(-1, 0x6B707, 6, 0, lbl_80207C34[0], 255, lbl_80207C10[0], lbl_80207C08[0], lbl_80207C0C[0], 0x100201, 255, 0);
            if (actor) {
                fn_800A42C4(actor, 0x80000004, 0, 1, 0);
                fn_800FE8C0(actor, 6, 0);
                *(unsigned int *)(actor + 0x8C) &= ~4U;
                *(unsigned int *)(actor + 0x7A8) |= 0x20;
                *(unsigned int *)(*(unsigned char **)(actor + 0xB28) + 0x8C) &= ~4U;
                *(void **)(bytes + 0xE4) = actor;
            }
        }
        if (*(void **)(bytes + 0xD8) && *(void **)(bytes + 0xDC) &&
            *(void **)(bytes + 0xE0) && *(void **)(bytes + 0xE4)) {
            fn_8012A1C0(0);
            bytes[0x90] = 1;
            bytes[0x91] = 0;
        }
        break;
    }
}

void fn_8014355C(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern float lbl_80207C38[], lbl_80207C3C[], lbl_80207C40[];
    extern void fn_8019C7CC(void *object);
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8012A1C0(int channel);
    extern void fn_8018B500(int id, int mode, int enabled);
    extern int fn_8012A200(int channel);
    extern void fn_8012A0E4(int channel, int sound);
    extern int fn_8012A4B0(void);
    extern void fn_8019CF9C(void *event);
    unsigned char *bytes = event;
    unsigned char *actor = lbl_802C6280;
    void **objects;
    unsigned char *context;
    short i;

    switch (bytes[0x91]) {
    case 0:
        i = 0;
        fn_8009F65C(1);
        *(unsigned int *)(*(unsigned char **)(bytes + 0xE4) + 0x7A8) |= 0x80000000U;
        objects = (void **)(bytes + 0xD8);
        for (; i < 3; i++) {
            fn_8019C7CC(objects[i]);
        }
        fn_8018A744(event, 0);
        fn_8012A478();
        fn_8012A1C0(0);
        *(float *)(actor + 0x18C) = lbl_80207C38[0];
        *(float *)(actor + 0x188) = lbl_80207C3C[0];
        *(float *)(actor + 0x194) = lbl_80207C3C[0];
        *(float *)(actor + 0x2EC) = lbl_80207C3C[0];
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xA8C) &= ~0x8000U;
        *(unsigned int *)(context + 0xF4) |= 4;
        bytes[0x91]++;
    case 1:
        if (!(*(unsigned int *)(lbl_803381B0 + 0x104) & 0x04000000U)) {
            fn_8018B500(0x11C, 3, 1);
            *(float *)(actor + 0x18C) = lbl_80207C40[0];
        } else {
            if (!fn_8012A200(0))
                break;
            fn_8012A0E4(0, 0);
        }
        bytes[0x91]++;
    case 2:
        if (fn_8012A4B0()) {
            *(unsigned int *)(lbl_803381B0 + 0x100) |= 0x20000000U;
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_801436CC(void *event)
{
    struct Event { unsigned char pad[0xD8]; unsigned char *child[4]; };
    struct Vec { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8023E720[];
    extern int fn_8018AC50(void *, void *, void *);
    extern void fn_80188D90(void *);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_8009F65C(int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_8009FC80(void);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_801920D0(int, void *, unsigned int);
    extern void fn_801440A0(void *);
    extern void fn_80143F10(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern const float lbl_80207C44[];
    extern const float lbl_80207C48[];
    extern const float lbl_80207C4C[];
    extern const float lbl_80207C50[];
    extern const float lbl_80207C54[];
    extern const float lbl_80207C58[];
    extern const float lbl_80207C5C[];
    extern const float lbl_80207C60[];
    extern const float lbl_80207C64[];
    extern const float lbl_80207C68[];
    extern const float lbl_80207C6C[];
    extern const float lbl_80207C70[];
    extern const float lbl_80207C74[];
    extern const float lbl_80207C78[];
    extern const float lbl_80207C7C[];
    extern const float lbl_80207C80[];
    extern const float lbl_80207C84[];
    extern const float lbl_80207C88[];
    extern const float lbl_80207C8C[];
    extern const float lbl_80207C90[];
    extern const float lbl_80207C94[];
    extern const float lbl_80207C98[];
    extern const float lbl_80207C9C[];
    extern const float lbl_80207CA0[];
    extern const float lbl_80207CA4[];
    extern const float lbl_80207CB0[];
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *camera = *(unsigned char **)(lbl_803381B0 + 0x18);
    unsigned char **objects;
    unsigned char *context, *context5, *context6, *context7;
    unsigned char *actor;
    struct Vec position;
    short i;

    if (fn_8018AC50(event, 0, 0))
        p[0x91] = 10;
    switch (p[0x91]) {
    case 0:
        fn_80188D90(event);
        if (p[0x91] != 0) {
            fn_8012A478();
            fn_800F93A4(player, 0, 0, 1, 5);
        }
        break;
    case 1:
        if (!fn_8012A4B0())
            return;
        fn_8012A368(23);
        *(int *)(p + 0x198) = fn_800E28FC(0x04000000, 0, 255, 30, 0);
        p[0x91]++;
        break;
    case 2:
        if (fn_800E2A20(*(unsigned int *)(p + 0x198))) {
            /* Keep transition setup together for ProDG scheduling. */
            do {
                fn_8009F65C(1);
                fn_800E2A5C(*(int *)(p + 0x198));
                context = lbl_803381B0;
                *(unsigned int *)(context + 0xA80) |= 0x8000;
                *(float *)(player + 0x18C) = lbl_80207C44[0];
                *(float *)(player + 0x194) = lbl_80207C48[0];
                fn_800F93A4(player, 0x77, 0, 1, 0);
                *(unsigned int *)(*(unsigned char **)(p + 0xE4) + 0x8C) |= 4;
                *(unsigned int *)(*(unsigned char **)(*(unsigned char **)(p + 0xE4) + 0xB28) + 0x8C) |= 4;
                fn_800050EC(0, 0, 0);
            } while (0);
            fn_80004FF8(lbl_80207C4C[0], lbl_80207C50[0], lbl_80207C54[0], lbl_80207C58[0], lbl_80207C5C[0], lbl_80207C60[0]);
            *(int *)(p + 0x198) = fn_800E28FC(0x14000000, 255, 0, 60, 0);
            fn_8009FC80();
            fn_8009FEC0(6, 3, 6);
            fn_8009FEC0(0x88, 4, 4);
            fn_8009FEC0(0x87, 4, 4);
            p[0x91]++;
        }
        break;
    case 3:
        fn_801920D0(6, lbl_8023E720, 1);
        *(short *)(p + 0x9C) = 255;
        p[0x91]++;
        break;
    case 4:
        *(float *)(lbl_803381B0 + 0x1B10) += lbl_80207C64[0];
        if (--*(short *)(p + 0x9C) < 0) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_80207C68[0], lbl_80207C6C[0], lbl_80207C70[0], lbl_80207C74[0], lbl_80207C78[0], lbl_80207C7C[0]);
            *(float *)(camera + 0x18) -= lbl_80207C80[0];
            *(short *)(p + 0x9C) = 180;
            p[0x91]++;
        }
        break;
    case 5:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_80207C68[0], lbl_80207C6C[0], lbl_80207C70[0], lbl_80207C74[0], lbl_80207C84[0], lbl_80207C7C[0]);
        context5 = lbl_803381B0;
        *(float *)(context5 + 0x1C00) = *(float *)(context5 + 0x1BFC) = lbl_80207C88[0];
        if (--*(short *)(p + 0x9C) < 0) {
            *(short *)(p + 0x9C) = 218;
            p[0x91]++;
        }
        break;
    case 6:
        if (--*(short *)(p + 0x9C) < 0) {
            position = *(struct Vec *)(*(unsigned char **)(p + 0xE4) + 0x60);
            fn_800050EC(0, 0, 1);
            fn_80004FF8(position.x, position.y + lbl_80207C8C[0], position.z, lbl_80207C74[0], lbl_80207C84[0], lbl_80207C90[0]);
            context6 = lbl_803381B0;
            *(float *)(context6 + 0x1C00) = *(float *)(context6 + 0x1BFC) = lbl_80207C94[0];
            *(short *)(p + 0x9C) = 290;
            p[0x91]++;
        }
        break;
    case 7:
        if (--*(short *)(p + 0x9C) < 0) {
            position = *(struct Vec *)(*(unsigned char **)(p + 0xE4) + 0x60);
            fn_80004FF8(position.x, position.y + lbl_80207C8C[0], position.z, lbl_80207C74[0], lbl_80207C84[0], lbl_80207C98[0]);
            context7 = lbl_803381B0;
            *(float *)(context7 + 0x1BFC) = lbl_80207C94[0];
            *(float *)(context7 + 0x1C00) = lbl_80207C9C[0];
            *(short *)(p + 0x9C) = 330;
            {
                struct Event *group;
                objects = (unsigned char **)(p + 0xD8);
                group = (struct Event *)p;
                for (i = 0; i <= 2; i++) {
                    group->child[i][0x91] = 1;
                    *(float *)(group->child[i] + 0xAC) = lbl_80207C94[0];
                }
            }
            p[0x91]++;
        }
        break;
    case 8:
        --*(short *)(p + 0x9C);
        ++*(short *)(p + 0x9E);
        if (*(short *)(p + 0x9C) == 300)
            fn_801440A0(event);
        {
            struct Event *group;
            objects = (unsigned char **)(p + 0xD8);
            group = (struct Event *)p;
            for (i = 0; i <= 3; i++) {
                *(float *)(group->child[i] + 0x64) += lbl_80207CA0[0];
                *(float *)(group->child[i] + 0x188) += lbl_80207CA0[0];
            }
        }
        position = *(struct Vec *)(*(unsigned char **)(p + 0xE4) + 0x60);
        *(struct Vec *)(lbl_803381B0 + 0x1AF4) = position;
        if ((short)(*(short *)(p + 0x9E) % 20) == 0) {
            float rotation = *(float *)(*(unsigned char **)(p + 0xE4) + 0x194);
            position = *(struct Vec *)(*(unsigned char **)(p + 0xE4) + 0x184);
            actor = fn_8009F3C4(-1, 0x6B747, 6, 15,
                rotation, 255,
                position.x, position.y, position.z + lbl_80207CA4[0], 2, 255, 0);
            if (actor)
                actor[0x277] = (*(unsigned char **)(p + 0xE4))[0x277] / lbl_80207CB0[0];
        }
        *(unsigned int *)(*(unsigned char **)(p + 0xE4) + 0x8C) |= 0x10;
        (*(unsigned char **)(p + 0xE4))[0x277] -= lbl_80207CA0[0];
        *(unsigned int *)(*(unsigned char **)(*(unsigned char **)(p + 0xE4) + 0xB28) + 0x8C) |= 0x10;
        (*(unsigned char **)(*(unsigned char **)(p + 0xE4) + 0xB28))[0x277] -= lbl_80207CA0[0];
        if ((*(unsigned char **)(p + 0xE4))[0x277] == 0) {
            (*(unsigned char **)(p + 0xE4))[0x277] = 1;
            if (*(short *)(p + 0x9C) < 0) {
                p[0x91]++;
                *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x8000;
                *(short *)(p + 0x9C) = 230;
            }
        }
        break;
    case 9:
        if (--*(short *)(p + 0x9C) < 0)
            p[0x91] = 10;
        break;
    case 10:
        *(int *)(p + 0x198) = fn_800E28FC(0x14000000, 255, 0, 60, 0);
        fn_800FE8C0(event, 2, 0);
        break;
    }
    objects = (unsigned char **)(p + 0xD8);
    for (i = 0; i <= 2; i++) {
        if (*(unsigned int *)(objects[i] + 0x8C) & 1)
            fn_80143F10(objects[i]);
    }
}

void fn_80143F10(void *object)
{
    extern const float lbl_80207CB4[], lbl_80207CB8[], lbl_80207CBC[];
    extern unsigned char *lbl_803381B0;
    extern float fn_800E91BC(void *, void *);
    extern void fn_801C86F8(void *, float, float, float);
    extern void fn_8019C7CC(void *);
    unsigned char *p = object;
    *(float *)(p + 0x70) = fn_800E91BC(p + 0x19C, lbl_803381B0 + 0x19E8);
    *(unsigned int *)(p + 0x178) |= 0x10;
    *(float *)(p + 0x7AC) += *(float *)(p + 0xA4);
    if (*(float *)(p + 0x7AC) > lbl_80207CB4[0])
        *(float *)(p + 0x7AC) -= lbl_80207CB4[0];
    if (*(float *)(p + 0x7AC) < lbl_80207CB8[0])
        *(float *)(p + 0x7AC) += lbl_80207CB4[0];
    *(float *)(p + 0x7B0) += *(float *)(p + 0xA8);
    if (*(float *)(p + 0x7B0) > lbl_80207CB4[0])
        *(float *)(p + 0x7B0) -= lbl_80207CBC[0];
    if (*(float *)(p + 0x7B0) < lbl_80207CB8[0])
        *(float *)(p + 0x7B0) += lbl_80207CB4[0];
    fn_801C86F8(p + 0x27C, *(float *)(p + 0x7AC), *(float *)(p + 0x7B0), lbl_80207CB4[0]);
    switch (p[0x91]) {
    case 0:
        if (!(p[0x277] & 0x80))
            p[0x277] += *(float *)(p + 0xAC);
        break;
    case 1:
        if ((float)(int)p[0x277] > *(float *)(p + 0xAC))
            p[0x277] -= *(float *)(p + 0xAC);
        else
            fn_8019C7CC(object);
        break;
    }
}

void fn_801440A0(void *event)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern float fn_8019D6A4(void);
    extern float fn_8019D704(void);
    unsigned char *actor = *(unsigned char **)((unsigned char *)event + 0xE4);
    unsigned char *effect = fn_800C503C(0x12F, 1, *(void **)(actor + 0x84), 0);

    if (effect != 0) {
        *(float *)(effect + 0x44) = fn_8019D6A4() * 80.0f;
        *(float *)(effect + 0x58) = fn_8019D704() * 4.0f;
        *(float *)(effect + 0x5C) = fn_8019D704() * 4.0f;
        *(float *)(effect + 0x60) = fn_8019D704() * 4.0f;
        *(float *)(effect + 0x88) = 0.01f;
        *(float *)(effect + 0x98) = fn_8019D6A4() * 0.01f;
        *(unsigned int *)(effect + 0x10C) = 0x01040100;
    }
}

extern void (*lbl_8023E768[])(void *);

void fn_80144158(void *event) {
    lbl_8023E768[((unsigned char *)event)[0x90]](event);
}

void fn_80144190(void *event) {
    ((unsigned char *)event)[0x90] = 1;
}

void fn_8014419C(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern float lbl_80207CD8[];
    extern void fn_8018A344(int, int);
    extern void fn_80188D90(void *);
    extern void fn_801442A0(void *);
    extern void fn_80144318(void *);
    extern void fn_8014431C(void *);
    extern void fn_8018A744(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = event;
    unsigned char *actor = lbl_802C6280;

    switch (bytes[0x91]) {
    case 0:
        fn_8018A344(1, 0);
        *(unsigned int *)(actor + 0x7A8) &= ~1U;
        *(float *)(actor + 0x2EC) = lbl_80207CD8[0];
        *(float *)(actor + 0x194) = lbl_80207CD8[0];
        bytes[0x91]++;
        break;
    case 1:
        fn_80188D90(event);
        break;
    case 2:
        fn_801442A0(event);
        fn_80144318(event);
        fn_8014431C(event);
        break;
    case 3:
        fn_8018A744(event, 0);
        fn_800FE8C0(actor, 1, 0);
        lbl_803381B0[0xC97] = 1;
        lbl_803381B0[0x159] = 1;
        *(unsigned int *)(actor + 0x7A8) |= 1;
        *(unsigned int *)(bytes + 0x8C) = 0;
        bytes[0x91]++;
        break;
    }
}

void fn_801442A0(void *event) {
    extern void fn_800050EC(int, int, int);
    extern unsigned char *lbl_803381B0;
    extern float lbl_80207CDC[];

    switch (((unsigned char *)event)[0xCE]) {
    case 0:
        fn_800050EC(0, 1, 1);
        ((unsigned char *)event)[0xCE]++;
        break;
    case 1:
        *(float *)(lbl_803381B0 + 0x1AF8) += lbl_80207CDC[0];
        break;
    }
}

void fn_80144318(void *event) {
}

void fn_8014431C(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    extern void fn_800FE808(void *actor, float speed, float angle);
    extern int fn_800E28FC(int flags, unsigned int start, unsigned int end, unsigned int duration, unsigned int depth);
    unsigned char *bytes = event;
    unsigned char *actor = lbl_802C6280;
    unsigned char *context;

    switch (bytes[0xCD]) {
    case 0:
        fn_800F93A4(actor, 2, 0, 1, 6);
        *(short *)(bytes + 0xA0) = 30;
        *(unsigned int *)(actor + 0x8C) &= ~0x40000U;
        bytes[0xCD]++;
        break;
    case 1:
        context = lbl_803381B0;
        *(float *)(context + 0x1B24) -= 8.0f;
        *(float *)(context + 0x1AF8) -= 2.0f;
        *(float *)(context + 0x1B04) -= 4.0f;
        *(float *)(actor + 0x70) += 0.05235988f;
        if (--*(short *)(bytes + 0xA0) < 0) {
            *(short *)(bytes + 0xA0) = 180;
            bytes[0xCD]++;
        }
        fn_800FE808(actor, 2.0f, *(float *)(actor + 0x70));
        break;
    case 2:
        if (*(short *)(bytes + 0xA0) == 60)
            fn_800E28FC(0x04000000, 0, 255, 61, 0);
        fn_800FE808(actor, 2.0f, *(float *)(actor + 0x70));
        if (--*(short *)(bytes + 0xA0) < 0)
            bytes[0x91]++;
        break;
    }
}

extern void (*lbl_8023E770[3])(void *event);

void fn_80144494(void *event) {
    lbl_8023E770[((unsigned char *)event)[0x90]](event);
}

void fn_801444CC(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float lbl_80207CF0[];
    extern void fn_800FC5E0(int);
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    unsigned char *actor = lbl_802C6280;
    signed char mode = *(signed char *)(lbl_803381B0 + 0xC8C);
    struct Context {
        unsigned char pad[0xA8C];
        unsigned int flags;
        unsigned char pad2[0x20];
        unsigned int enabled;
    };
    int bit = 0;

    if (mode == 1)
        bit = 19;
    else if (mode == 4)
        bit = 5;
    {
        struct Context *context = (struct Context *)lbl_803381B0;
        if (context->enabled & (0x80000000U >> bit)) {
            context->flags |= 0x02000000;
            fn_8018A344(1, 0);
            fn_800F93A4(actor, 5, 0, 0, 5);
            if (*(float *)(actor + 0x7EC) > lbl_80207CF0[0])
                *(float *)(actor + 0x7EC) = lbl_80207CF0[0];
            fn_800FC5E0(0);
            ((unsigned char *)event)[0x90] = 1;
        }
    }
}

void fn_80144598(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8012A1C0(int channel);
    extern int fn_8012A200(int channel);
    extern void fn_8012A0E4(int channel, int sound);
    extern void fn_800FE8C0(void *event, int state, int substate);
    unsigned char *bytes = event;

    switch (bytes[0x91]) {
    case 0:
        fn_8018A744(event, 1);
        bytes[0x91]++;
        break;
    case 1:
        if (lbl_803381B0[0xC8C] == 1)
            fn_8012A1C0(0);
        bytes[0x91]++;
        break;
    case 2:
        if (lbl_803381B0[0xC8C] == 1) {
            if (fn_8012A200(0) != 0) {
                if (lbl_803381B0[0xC8C] == 1)
                    fn_8012A0E4(0, 10);
                fn_800FE8C0(event, 0, 0);
            }
        } else {
            fn_800FE8C0(event, 0, 0);
        }
        break;
    }
}

void fn_80144680(void *event)
{
    extern const float lbl_80207CF4[], lbl_80207CF8[], lbl_80207CFC[], lbl_80207D00[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float lbl_802C6554[];
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_8009F65C(int);
    extern void fn_800050EC(int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    struct Actor { unsigned char pad[0x188]; float x, y; unsigned char pad2[0x144]; float saved; };
    struct Event { unsigned char pad[0x198]; int handle; };
    unsigned char *p = event;
    switch (p[0x91]) {
    case 0:
        ((struct Event *)p)->handle = fn_800E28FC(0x04000000, 0, 255, 10, 0);
        *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x08000000;
        p[0x91]++;
        break;
    case 1:
        if (fn_800E2A20(*(unsigned int *)(p + 0x198))) {
            fn_8009F65C(1);
            fn_800050EC(0, 2, 0);
            if (*(signed char *)(lbl_803381B0 + 0xC8C) == 1) {
                ((struct Actor *)lbl_802C6280)->x = lbl_80207CF4[0];
                ((struct Actor *)lbl_802C6280)->y = lbl_80207CF8[0];
                ((struct Actor *)lbl_802C6280)->saved = lbl_80207CF4[0];
            } else if (*(signed char *)(lbl_803381B0 + 0xC8C) == 4) {
                ((struct Actor *)lbl_802C6280)->x = lbl_80207CF4[0];
                ((struct Actor *)lbl_802C6280)->y = lbl_80207CFC[0];
                ((struct Actor *)lbl_802C6280)->saved = lbl_80207CF4[0];
            }
            {
                unsigned char *context = lbl_803381B0;
                *(short *)(p + 0x9C) = 5;
                *(unsigned int *)(context + 0xA80) &= ~0x08000000U;
            }
            p[0x91]++;
        }
        break;
    case 2:
        if (*(signed char *)(lbl_803381B0 + 0xC8C) == 1 || *(signed char *)(lbl_803381B0 + 0xC8C) == 4)
            lbl_802C6554[0] = lbl_80207D00[0];
        if (--*(short *)(p + 0x9C) < 0) {
            fn_800E2A5C(*(int *)(p + 0x198));
            *(int *)(p + 0x198) = fn_800E28FC(0x14000000, 255, 0, 10, 0);
            fn_800FE8C0(event, 2, 0);
        }
        break;
    }
}

extern void (*lbl_8023E77C[4])(void *event);

void fn_80144828(void *event) {
    lbl_8023E77C[((unsigned char *)event)[0x90]](event);
}

void fn_80144860(void *event)
{
    struct Vector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8012A478(void);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern const float lbl_80207D08[], lbl_80207D0C[], lbl_80207D10[], lbl_80207D14[];
    extern const float lbl_80207D18[], lbl_80207D1C[], lbl_80207D20[], lbl_80207D24[];
    extern const float lbl_80207D28[], lbl_80207D2C[], lbl_80207D30[], lbl_80207D34[];
    unsigned char *bytes = event;
    unsigned char *actor;

    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x800000) {
        fn_8019CF9C(event);
        return;
    }
    if (!*(void **)(bytes + 0xD8)) {
        actor = fn_8009F3C4(-1, 0x6B707, 0x18, 1, lbl_80207D08[0], 255,
                            lbl_80207D0C[0], lbl_80207D10[0], lbl_80207D14[0],
                            0x100201, 255, 0);
        *(void **)(bytes + 0xD8) = actor;
        if (actor) {
            *(unsigned int *)(actor + 0xA14) |= 0x20000;
            *(float *)(actor + 0xA0C) = lbl_80207D18[0];
        }
    }
    if (!*(void **)(bytes + 0xDC)) {
        actor = fn_8009F3C4(-1, 0x6B707, 0x18, 0, lbl_80207D1C[0], 255,
                            lbl_80207D0C[0], lbl_80207D10[0], lbl_80207D20[0],
                            0x300201, 2, 0);
        *(void **)(bytes + 0xDC) = actor;
        if (actor) {
            *(unsigned int *)(actor + 0xA14) |= 0x20000;
            *(float *)(actor + 0xA0C) = lbl_80207D18[0];
        }
    }
    if (*(void **)(bytes + 0xD8) && *(void **)(bytes + 0xDC)) {
        fn_8012A478();
        *(unsigned int *)(*(unsigned char **)(bytes + 0xD8) + 0x7A8) |= 0x20;
        *(unsigned int *)(*(unsigned char **)(bytes + 0xDC) + 0x7A8) |= 0x20;
        fn_800FE8C0(*(void **)(bytes + 0xD8), 6, 0);
        fn_800FE8C0(*(void **)(bytes + 0xDC), 6, 0);
        *(float *)(*(unsigned char **)(bytes + 0xD8) + 0x190) = lbl_80207D24[0];
        *(float *)(*(unsigned char **)(bytes + 0xDC) + 0x190) = lbl_80207D24[0];
        *(float *)(bytes + 0xB4) = lbl_80207D18[0];
        *(float *)(bytes + 0xB8) = lbl_80207D28[0];
        *(float *)(bytes + 0xBC) = lbl_80207D2C[0];
        *(float *)(bytes + 0xC0) = lbl_80207D18[0];
        *(float *)(bytes + 0xC4) = lbl_80207D30[0];
        *(float *)(bytes + 0xC8) = lbl_80207D34[0];
        *(struct Vector *)(*(unsigned char **)(bytes + 0xD8) + 0x7AC) = *(struct Vector *)(*(unsigned char **)(bytes + 0xD8) + 0x184);
        *(struct Vector *)(*(unsigned char **)(bytes + 0xDC) + 0x7AC) = *(struct Vector *)(*(unsigned char **)(bytes + 0xDC) + 0x184);
        *(struct Vector *)(*(unsigned char **)(bytes + 0xD8) + 0x7C4) = *(struct Vector *)(bytes + 0xB4);
        *(struct Vector *)(*(unsigned char **)(bytes + 0xDC) + 0x7C4) = *(struct Vector *)(bytes + 0xC0);
        *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x2000000;
        fn_8018A344(1, 0);
        fn_8009FEC0(0x18, 3, 6);
        fn_8009FEC0(0x6A, 3, 6);
        fn_8009FEC0(0x6B, 3, 6);
        fn_8009FEC0(0x93, 3, 6);
        fn_8009FEC0(0x24, 3, 6);
        fn_8009FEC0(0x26, 3, 6);
        fn_8009FEC0(0x25, 3, 6);
        bytes[0x90] = 1;
    }
}

void fn_80144B70(void *event)
{
    struct SceneVector { float x, y, z; };
    extern const struct SceneVector lbl_80207D38, lbl_80207D44, lbl_80207D50;
    extern const float lbl_80207D5C[], lbl_80207D60[];
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F844(int kind);
    extern void fn_800D7704(void *, void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8018A744(void *, int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    struct SceneVector position;
    struct SceneVector end;
    struct SceneVector start;
    unsigned char *bytes = event;
    unsigned int *contextFlag = (unsigned int *)(lbl_803381B0 + 0xDF20);
    unsigned char *context;
    unsigned char *context2;
    unsigned char *actor;

    position = lbl_80207D38;
    end = lbl_80207D44;
    start = lbl_80207D50;
    actor = fn_8009F844(0x24);

    switch (bytes[0x91]) {
    case 0:
        if (actor)
            start.z = *(float *)(*(unsigned char **)(actor + 0x1060) + 0x18C) + lbl_80207D5C[0];
        {
            struct SceneVector cameraStart = start;
            struct SceneVector cameraEnd = end;
            fn_800D7704(&cameraStart, &cameraEnd, 3, 1);
        }
        {
            unsigned int flags = *contextFlag;
            context = lbl_803381B0;
            *contextFlag = flags & ~1U;
        }
        *(unsigned int *)(context + 0xA98) &= ~0x580U;
        fn_800FE8C0(*(void **)(bytes + 0xDC), 1, 0);
        *(unsigned int *)(*(unsigned char **)(bytes + 0xDC) + 0x7A8) &= ~0x20U;
        *(struct SceneVector *)(*(unsigned char **)(bytes + 0xD8) + 0x184) = position;
        *(float *)(*(unsigned char **)(bytes + 0xD8) + 0x194) = lbl_80207D60[0];
        *(unsigned int *)(*(unsigned char **)(bytes + 0xD8) + 0x8C) |= 0x10100000U;
        *(unsigned int *)(*(unsigned char **)(bytes + 0xD8) + 0x8C) &= ~0x9000U;
        **(unsigned int **)(*(unsigned char **)(bytes + 0xD8) + 0x304) &= ~0x04000000U;
        *(struct SceneVector *)(*(unsigned char **)(bytes + 0xDC) + 0x184) = *(struct SceneVector *)(bytes + 0xC0);
        fn_8018A744(event, 1);
        context2 = lbl_803381B0;
        *(unsigned int *)(context2 + 0xC5C) |= 0x00800000U;
        *(unsigned int *)(context2 + 0xAC0) &= ~8U;
        if (*(short *)(bytes + 0x1A0) == 0)
            fn_8012A1C0(0);
        bytes[0x91]++;
        break;
    case 1:
        if (*(short *)(bytes + 0x1A0) != 0) {
            fn_800FE8C0(event, 3, 0);
        } else if (fn_8012A200(0)) {
            fn_8012A0E4(0, 6);
            fn_800FE8C0(event, 3, 0);
            *(short *)(bytes + 0x1A0) = 1;
        }
        break;
    }
}

void fn_80144E04(void *event)
{
    struct SceneVector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_8018AC50(void *, void *, void *);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_80005108(int, int);
    extern void fn_801455B0(void *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern int fn_80005378(int, int, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern const float lbl_80207D64[], lbl_80207D68[], lbl_80207D6C[], lbl_80207D70[];
    extern const float lbl_80207D74[], lbl_80207D78[], lbl_80207D7C[], lbl_80207D80[];
    extern const float lbl_80207D84[], lbl_80207D88[], lbl_80207D8C[], lbl_80207D90[];
    extern const float lbl_80207D94[], lbl_80207D98[], lbl_80207D9C[], lbl_80207DA0[];
    extern const float lbl_80207DA4[], lbl_80207DA8[], lbl_80207DAC[], lbl_80207DB0[];
    extern const float lbl_80207DB4[], lbl_80207DB8[], lbl_80207DBC[], lbl_80207DC0[];
    extern const float lbl_80207DC4[], lbl_80207DC8[], lbl_80207DCC[], lbl_80207DD0[];
    extern const float lbl_80207DD4[], lbl_80207DE0[];
    unsigned char *p = event;
    unsigned char *actor = *(unsigned char **)(p + 0xD8);
    unsigned char *other = *(unsigned char **)(p + 0xDC);
    unsigned char *player = lbl_802C6280;
    unsigned char *camera = lbl_803381B0 + 0xDF20;
    float time = *(float *)(lbl_803381B0 + 0x52484);
    struct SceneVector position;
    unsigned char *context1, *context2, *context3, *context4, *context5, *context8, *context6, *context7;

    if (fn_8018AC50(event, 0, 0))
        p[0x91] = 11;
    switch (p[0x91]) {
    case 0:
        if (*(float *)(player + 0x2D4) != *(float *)(player + 0x188))
            fn_800F93A4(player, 5, 0, 0, 10);
        else
            fn_800F93A4(player, 0, 0, 1, 15);
        p[0x91]++;
        break;
    case 1:
        *(float *)(player + 0x7EC) += lbl_80207D64[0];
        if (*(float *)(player + 0x2D4) == *(float *)(player + 0x188)) {
            if (!fn_8012A4B0())
                return;
            fn_8012A368(24);
            fn_800F93A4(player, 0, 0, 1, 10);
            *(float *)(player + 0x2EC) = lbl_80207D68[0];
            *(float *)(player + 0x194) = lbl_80207D68[0];
            *(short *)(p + 0x9C) = 50;
            p[0x91]++;
        }
        break;
    case 2:
        context1 = lbl_803381B0;
        *(float *)(context1 + 0x1AFC) += lbl_80207D6C[0];
        *(float *)(context1 + 0x1AF8) += lbl_80207D6C[0];
        if (--*(short *)(p + 0x9C) < 0) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(lbl_80207D70[0], lbl_80207D74[0], lbl_80207D78[0],
                        lbl_80207D7C[0], lbl_80207D80[0], lbl_80207D84[0]);
            context2 = lbl_803381B0;
            *(float *)(context2 + 0x1BFC) = lbl_80207D88[0];
            *(float *)(context2 + 0x1C00) = lbl_80207D88[0];
            *(unsigned int *)(context2 + 0xA98) |= 0x80;
            *(short *)(p + 0x9C) = 50;
            p[0x91]++;
        }
        break;
    case 3:
        if (*(short *)(p + 0x9C) == 35)
            *(unsigned int *)(lbl_803381B0 + 0xA98) &= ~0x80U;
        if (--*(short *)(p + 0x9C) < 0) {
            *(short *)(p + 0x9C) = 0;
            p[0x91]++;
        }
        break;
    case 4:
        if (--*(short *)(p + 0x9C) < 0) {
            context3 = lbl_803381B0;
            *(float *)(context3 + 0x1BFC) = lbl_80207D8C[0];
            *(float *)(context3 + 0x1C00) = lbl_80207D8C[0];
            *(short *)(p + 0x9C) = 200;
            p[0x91]++;
        }
        break;
    case 5:
        if (*(short *)(p + 0x9C) < 120) {
            float distance = (lbl_80207D90[0] - *(float *)(p + 0xB8)) / lbl_80207D94[0];
            context4 = lbl_803381B0;
            *(float *)(context4 + 0x1AF8) -= distance;
            *(float *)(context4 + 0x1B24) -= lbl_80207D98[0];
        }
        if (*(short *)(p + 0x9C) == 60) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(lbl_80207D70[0], lbl_80207D9C[0], lbl_80207D78[0],
                        lbl_80207DA0[0], lbl_80207DA4[0], lbl_80207DA8[0]);
            context5 = lbl_803381B0;
            *(float *)(context5 + 0x1BFC) = lbl_80207D64[0];
            *(float *)(context5 + 0x1C00) = lbl_80207D64[0];
            p[0x91]++;
        }
        /* Fall through: both stages update the moving actors. */
    case 6:
        fn_801455B0(actor);
        *(float *)(actor + 0xA8) = lbl_80207DAC[0];
        *(float *)(actor + 0x194) -= lbl_80207DB0[0];
        *(float *)(actor + 0x188) -= (lbl_80207D90[0] - *(float *)(p + 0xB8)) / lbl_80207D94[0];
        *(float *)(other + 0x188) -= (lbl_80207D90[0] - *(float *)(p + 0xB8)) / lbl_80207D94[0];
        if (*(short *)(p + 0x9C) > 60) {
            fn_800FE808(other, time * lbl_80207DB4[0], *(float *)(other + 0x194));
            fn_801C8C84((float *)(other + 0x60), (float *)(other + 0x19C), &position.x);
            fn_801C8C60(&position.x, (float *)(other + 0x184), (float *)(other + 0x184));
        } else {
            *(float *)(other + 0x194) += lbl_80207DB8[0];
            fn_800FE808(other, time * lbl_80207D98[0], *(float *)(other + 0x194));
            fn_801C8C84((float *)(other + 0x60), (float *)(other + 0x19C), &position.x);
            fn_801C8C60(&position.x, (float *)(other + 0x184), (float *)(other + 0x184));
            *(float *)(other + 0x184) += lbl_80207DBC[0];
        }
        if (*(short *)(p + 0x9C) == 60) {
            *(float *)(other + 0x194) = lbl_80207DC0[0];
            *(unsigned int *)(other + 0x8C) |= 0x800000;
            *(struct SceneVector *)(other + 0x184) = *(struct SceneVector *)(p + 0xC0);
            *(float *)(other + 0x184) -= lbl_80207DC4[0];
            *(float *)(other + 0x188) += lbl_80207DC8[0];
            *(float *)(other + 0x18C) += lbl_80207DCC[0];
        }
        if (*(short *)(p + 0x9C) == 59)
            *(unsigned int *)(other + 0x8C) &= ~0x800000U;
        if (--*(short *)(p + 0x9C) < 0) {
            *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x100;
            *(unsigned int *)(camera + 0) |= 1;
            position.x = lbl_80207DD0[0];
            position.y = lbl_80207DD4[0];
            position.z = lbl_80207D68[0];
            *(struct SceneVector *)(camera + 4) = position;
            fn_80005378(2, 30, lbl_80207DB4[0]);
            *(short *)(p + 0x9C) = 20;
            p[0x91]++;
        }
        break;
    case 7:
        if (--*(short *)(p + 0x9C) < 0) {
            *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x100;
            *(short *)(p + 0x9C) = 40;
            p[0x91]++;
        }
        break;
    case 8:
        if (--*(short *)(p + 0x9C) < 0) {
            unsigned int flags = *(unsigned int *)(camera + 0);
            context8 = lbl_803381B0;
            *(unsigned int *)(camera + 0) = flags & ~1U;
            *(unsigned int *)(context8 + 0xA98) &= ~0x400U;
            *(unsigned int *)(context8 + 0xA98) &= ~0x100U;
            *(short *)(p + 0x9C) = 60;
            p[0x91]++;
        }
        break;
    case 9:
        *(short *)(p + 0x9E) -= 4;
        fn_80004FF8(lbl_80207D70[0], lbl_80207D9C[0], *(short *)(p + 0x9E) + 21512,
                    lbl_80207DA0[0], lbl_80207DA4[0], lbl_80207DA8[0]);
        context6 = lbl_803381B0;
        *(float *)(context6 + 0x1BFC) = lbl_80207D8C[0];
        *(float *)(context6 + 0x1C00) = lbl_80207D8C[0];
        if (--*(short *)(p + 0x9C) < 0) {
            fn_800050EC(0, 2, 1);
            fn_80005108(0, 1);
            context7 = lbl_803381B0;
            *(float *)(context7 + 0x1BFC) = lbl_80207DE0[0];
            *(float *)(context7 + 0x1C00) = lbl_80207DE0[0];
            *(short *)(p + 0x9C) = 15;
            *(unsigned int *)(context7 + 0xA98) |= 0x80;
            p[0x91]++;
        }
        break;
    case 10:
        if (--*(short *)(p + 0x9C) < 0) {
            *(unsigned int *)(lbl_803381B0 + 0xA98) &= ~0x80U;
            p[0x91] = 11;
        }
        break;
    case 11:
        fn_800FE8C0(event, 2, 0);
        return;
    }
    switch (p[0x92]) {
    case 0:
        if (p[0x91] > 4) {
            fn_8012A1C0(0);
            p[0x92]++;
        }
        break;
    case 1:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 6);
            *(short *)(p + 0x1A0) = 1;
            p[0x92]++;
        }
        break;
    }
}

void fn_801455B0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *p = actor;
    float middleX = 405.0f;
    float middleZ = 27000.0f;
    float t = *(float *)(p + 0xB0);
    float inverse = 1.0f - t;
    register float middle asm("fr0") = (t + t) * inverse;
    float start = inverse * inverse;
    float end = t * t;
    float x = start * *(float *)(p + 0x7AC) + middle * middleX
            + end * *(float *)(p + 0x7C4);
    float z = start * *(float *)(p + 0x7B4) + middle * middleZ
            + end * *(float *)(p + 0x7CC);
    *(float *)(p + 0xB0) = *(float *)(p + 0xA8) * *(float *)(lbl_803381B0 + 0x52484) + t;
    *(float *)(p + 0x7BC) = 0.0f;
    *(float *)(p + 0x184) = x;
    *(float *)(p + 0x18C) = z;
    *(float *)(p + 0x7B8) = middleX;
    *(float *)(p + 0x7C0) = middleZ;
    *(unsigned int *)(p + 0x7A8) |= 0x20;
}

void fn_8014564C(void *event)
{
    struct SceneVector { float x, y, z; };
    extern const struct SceneVector lbl_80207D38;
    extern const float lbl_80207DF4[], lbl_80207DFC[], lbl_80207E00[];
    extern const float lbl_80207E04[], lbl_80207E08[], lbl_80207E0C[], lbl_80207E10[];
    extern const float lbl_80207E14[], lbl_80207E18[], lbl_80207E1C[], lbl_80207E20[];
    extern const float lbl_80207E24[], lbl_80207E28[], lbl_80207E2C[], lbl_80207E30[];
    extern const float lbl_80207E34[], lbl_80207E38[], lbl_80207E3C[], lbl_80207E40[];
    extern const float lbl_80207E44[], lbl_80207E4C[];
    extern unsigned char *lbl_803381B0;
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018A744(void *, int);
    extern void fn_800D79D8(void);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8019CF9C(void *);
    struct SceneVector position = lbl_80207D38;
    unsigned char *bytes = event;
    unsigned char *actor = *(unsigned char **)(bytes + 0xD8);
    unsigned char *other = *(unsigned char **)(bytes + 0xDC);
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *context;

    switch (bytes[0x91]) {
    case 0:
        if (!other || !(*(unsigned int *)(other + 0x8C) & 1))
            bytes[0x91]++;
        if (bytes[0x91] == 1)
            *(float *)(bytes + 0xA4) = lbl_80207DF4[0];
        break;
    case 1:
        *(float *)(bytes + 0xA4) -= delta;
        if (*(float *)(bytes + 0xA4) < 0.0f) {
            fn_8018A344(1, 0);
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC0000;
            fn_8009FEC0(0x18, 3, 6);
            fn_8009FEC0(0x6A, 3, 6);
            fn_8009FEC0(0x6B, 3, 6);
            fn_8009FEC0(0x93, 3, 6);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_80207DFC[0], lbl_80207E00[0], lbl_80207E04[0],
                        lbl_80207E08[0], lbl_80207E0C[0], lbl_80207E10[0]);
            *(struct SceneVector *)(bytes + 0xB4) = *(struct SceneVector *)(actor + 0x184);
            *(struct SceneVector *)(actor + 0x184) = position;
            bytes[0x91]++;
        }
        break;
    case 2:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_80207E14[0], lbl_80207E18[0], lbl_80207E1C[0],
                    lbl_80207E20[0], lbl_80207E24[0], lbl_80207E28[0]);
        context = lbl_803381B0;
        *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = lbl_80207E2C[0];
        *(unsigned int *)(context + 0xA78) |= 0x08000000;
        if (*(float *)(actor + 0x184) > *(float *)(bytes + 0xB4) * lbl_80207E30[0]) {
            *(float *)(bytes + 0xA8) += lbl_80207E34[0];
            *(float *)(bytes + 0xAC) += lbl_80207E38[0];
        } else {
            *(float *)(bytes + 0xA8) -= lbl_80207E34[0];
            *(float *)(bytes + 0xAC) -= lbl_80207E38[0];
        }
        *(float *)(actor + 0x184) -= *(float *)(bytes + 0xA8);
        *(float *)(actor + 0x194) -= *(float *)(bytes + 0xAC) * lbl_80207E3C[0] / lbl_80207E40[0];
        if (*(float *)(actor + 0x184) < lbl_80207E44[0]) {
            *(short *)(bytes + 0x9C) = 120;
            fn_800FE8C0(actor, 1, 8);
            bytes[0x91]++;
        }
        break;
    case 3:
        if (--*(short *)(bytes + 0x9C) < 0)
            bytes[0x91]++;
        break;
    case 4:
        if (actor)
            *(unsigned int *)(actor + 0x7A8) |= 0x80000000U;
        *(void **)(bytes + 0xD8) = fn_8009F3C4(-1, 0x6B707, 0x18, 0,
            3.1415927f, 255, 0.0f, 300.0f,
            *(float *)(bytes + 0xBC), 0x300201, 2, 0);
        if (*(void **)(bytes + 0xD8)) {
            *(unsigned int *)(*(unsigned char **)(bytes + 0xD8) + 0xA14) |= 0x20000;
            *(float *)(*(unsigned char **)(bytes + 0xD8) + 0xA0C) = 0.0f;
            *(float *)(*(unsigned char **)(bytes + 0xD8) + 0x9EC) = lbl_80207E4C[0];
            fn_8018A744(event, 0);
            bytes[0x91]++;
        }
        break;
    case 5:
        if (*(int *)(actor + 0x7A8) < 0) {
            fn_800D79D8();
            fn_8012A1C0(0);
            bytes[0x91]++;
        }
        break;
    case 6:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 0);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_80145A60(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8019CF9C(void *);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern struct EntityLookupRecord *findActiveEntityById(int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_8018E5C4(int, int, int);
    extern void fn_800E9A04(int, float *, int);
    extern void fn_801C86F8(void *, float, float, float);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *context;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    float motion[3];
    int mode = *(signed char *)(lbl_803381B0 + 0xC8C) == 4 ? 3 : 1;
    if (*(signed char *)(lbl_803381B0 + 0xC8C) == 4) {
        if (*(unsigned int *)(lbl_803381B0 + 0x12C) & 0x10000000U) {
            fn_8019CF9C(event);
            return;
        }
    } else {
        if (*(unsigned int *)(lbl_803381B0 + 0x118) & 0x40) {
            fn_8019CF9C(event);
            return;
        }
    }
    switch (p[0x90]) {
    case 0: {
        unsigned char *actor;
        unsigned char *second;
        unsigned char *created;
        created = fn_8009F3C4(-1, 0x10140007, 0xA6, 1, 0.0f, 8,
            0.0f, *(float *)(lbl_803381B0 + 0x524C4) + -4400.0f,
            *(float *)(lbl_803381B0 + 0x524C8) + 14674.0f, 0x1000202, 255, 0);
        if (created) {
            *(unsigned int *)(created + 0xA14) |= 0x20000000U;
            *(float *)(created + 0x9F0) = -3600.0f;
        }
        if (lbl_803381B0[0xC8C] != 4) {
            fn_8009F3C4(-1, 0x10140007, 0xA3, 0, 0.0f, 9,
                0.0f, *(float *)(lbl_803381B0 + 0x524C4) + -6430.0f,
                *(float *)(lbl_803381B0 + 0x524C8) + 17320.0f, 0x1000202, 255, 0);
            second = (unsigned char *)findActiveEntityById(0x234);
            if (second)
                *(unsigned int *)(second + 0x2C4) |= 0x40000;
            second = (unsigned char *)findActiveEntityById(0x235);
            if (second)
                *(unsigned int *)(second + 0x2C4) |= 0x40000;
            second = (unsigned char *)findActiveEntityById(0x236);
            if (second)
                *(unsigned int *)(second + 0x2C4) |= 0x40000;
            second = (unsigned char *)findActiveEntityById(0x237);
            if (second)
                *(unsigned int *)(second + 0x2C4) |= 0x40000;
            fn_800F47C8(-1, 0x47, 0xC5, 0, 0.0f, 9,
                *(float *)(lbl_803381B0 + 0x524C0) + 3300.0f,
                *(float *)(lbl_803381B0 + 0x524C4) + -6330.0f,
                *(float *)(lbl_803381B0 + 0x524C8) + 13400.0f, 0x1000202, 0);
            actor = fn_800F47C8(-1, 0x47, 0xCA, 0, -1.57079637f, 9,
                *(float *)(lbl_803381B0 + 0x524C0) + 2507.0f,
                *(float *)(lbl_803381B0 + 0x524C4) + -5504.0f,
                *(float *)(lbl_803381B0 + 0x524C8) + 13978.0f, 0x1000202, 0);
            *(void **)(p + 0xFC) = actor;
            second = fn_800F47C8(-1, 0x47, 0xCB, 1, 0.0f, 9,
                0.0f, 0.0f, 0.0f, 0x1000202, 0);
            *(void **)(p + 0x100) = second;
            if (actor && second) {
                fn_800EA618(second + 0x250, actor, -1);
                *(unsigned int *)(second + 0x178) |= 0x800;
                *(unsigned int *)(actor + 0x804) |= 0x40000000U;
            }
            actor = fn_800F47C8(-1, 0x47, 0xCA, 0, 0.0f, 9,
                *(float *)(lbl_803381B0 + 0x524C0) + 2641.0f,
                *(float *)(lbl_803381B0 + 0x524C4) + -5108.0f,
                *(float *)(lbl_803381B0 + 0x524C8) + 13405.0f, 0x1000202, 0);
            *(void **)(p + 0x104) = actor;
            second = fn_800F47C8(-1, 0x47, 0xCB, 1, 0.0f, 9,
                0.0f, 0.0f, 0.0f, 0x1000202, 0);
            *(void **)(p + 0x108) = second;
            if (actor && second) {
                fn_800EA618(second + 0x250, actor, -1);
                *(unsigned int *)(second + 0x178) |= 0x800;
            }
            fn_800F47C8(-1, 0x40007, 0xC9, 0, 0.0f, 9, 0.0f, -6500.0f, 17100.0f, 0x202, 0);
            fn_800F47C8(-1, 0x40007, 0xC9, 0, 0.0f, 9, 0.0f, -6500.0f, 17500.0f, 0x202, 0);
            fn_8009F3C4(-1, 0x10140007, 0x86, 0, 0.0f, 10, 0.0f, -4800.0f, 18685.0f, 0x1000202, 255, 0);
            fn_8009F3C4(-1, 0x10140007, 0x86, 1, 0.0f, 10, 0.0f, -4800.0f, 19083.0f, 0x1000202, 255, 0);
            fn_8009F3C4(-1, 0x10140007, 0x86, 0, 0.0f, 10, 0.0f, -4800.0f, 19474.0f, 0x1000202, 255, 0);
            fn_8009F3C4(-1, 0x10140007, 0xA6, 3, 0.0f, 11, 0.0f, -5000.0f, 20384.0f, 0x1000202, 255, 0);
            created = fn_8009F3C4(-1, 0x10140007, 0x86, 1, 0.0f, 11, 0.0f, -4700.0f, 20084.0f, 0x1000202, 255, 0);
            if (created) {
                *(float *)(created + 0x6C) = -1.57079637f;
                *(float *)(created + 0x1A8) = -1.57079637f;
                *(float *)(created + 0x190) = -1.57079637f;
            }
            created = fn_8009F3C4(-1, 0x10140007, 0x86, 0, 0.0f, 11, 0.0f, -4300.0f, 20682.0f, 0x1000202, 255, 0);
            if (created) {
                *(float *)(created + 0x6C) = 1.57079637f;
                *(float *)(created + 0x1A8) = 1.57079637f;
                *(float *)(created + 0x190) = 1.57079637f;
            }
            fn_8009F3C4(-1, 0x6B707, 0xA8, 3, 3.14159274f, 255, 0.0f, -4100.0f, 19908.0f, 0x100201, 255, 0);
        } else {
            fn_800F47C8(-1, 0x47, 0x9E, 0, 0.0f, 9,
                *(float *)(lbl_803381B0 + 0x524CC) + 3300.0f,
                *(float *)(lbl_803381B0 + 0x524D0) + -6330.0f,
                *(float *)(lbl_803381B0 + 0x524D4) + 13400.0f, 0x1000202, 0);
            actor = fn_800F47C8(-1, 0x47, 0x9F, 0, -1.57079637f, 9,
                *(float *)(lbl_803381B0 + 0x524CC) + 2507.0f,
                *(float *)(lbl_803381B0 + 0x524D0) + -5504.0f,
                *(float *)(lbl_803381B0 + 0x524D4) + 13978.0f, 0x1000202, 0);
            *(void **)(p + 0xFC) = actor;
            if (actor) {
                *(unsigned int *)(actor + 0x804) |= 0x40000000U;
                *(short *)(actor + 0x9E) = 3;
            }
            actor = fn_800F47C8(-1, 0x47, 0x9F, 0, 0.0f, 9,
                *(float *)(lbl_803381B0 + 0x524CC) + 2641.0f,
                *(float *)(lbl_803381B0 + 0x524D0) + -5108.0f,
                *(float *)(lbl_803381B0 + 0x524D4) + 13405.0f, 0x1000202, 0);
            *(void **)(p + 0x104) = actor;
            if (actor)
                *(short *)(actor + 0x9E) = 3;
            fn_8009F3C4(-1, 0x6B707, 0xA8, 3, 3.14159274f, 255, 0.0f, -4050.0f, 34485.0f, 0x100201, 255, 0);
        }
        p[0x90]++;
        break;
    }
    case 1: {
        unsigned char *actor;
        if (*(int *)(lbl_803381B0 + 0xA90) >= 0)
            fn_8018E5C4(mode, 17, 1);
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x40000000U)) {
            fn_8018E5C4(mode, 18, 1);
            context = lbl_803381B0;
            if (*(unsigned int *)(context + 0xAB0) & 0x800000U) {
                unsigned char *target;
                if (*(float *)(context + 0x19EC) < *(float *)(context + 0x52424)) {
                    *(unsigned int *)(context + 0xA98) |= 0x200;
                    target = *(unsigned char **)(p + 0xFC);
                    if (target)
                        *(unsigned int *)(target + 0x8C) &= ~4U;
                    target = *(unsigned char **)(p + 0x100);
                    if (target)
                        *(unsigned int *)(target + 0x8C) &= ~4U;
                    target = *(unsigned char **)(p + 0x104);
                    if (target)
                        *(unsigned int *)(target + 0x8C) &= ~4U;
                    target = *(unsigned char **)(p + 0x108);
                    if (target)
                        *(unsigned int *)(target + 0x8C) &= ~4U;
                } else {
                    *(unsigned int *)(context + 0xA98) &= ~0x200U;
                    target = *(unsigned char **)(p + 0xFC);
                    if (target)
                        *(unsigned int *)(target + 0x8C) |= 4;
                    target = *(unsigned char **)(p + 0x100);
                    if (target)
                        *(unsigned int *)(target + 0x8C) |= 4;
                    target = *(unsigned char **)(p + 0x104);
                    if (target)
                        *(unsigned int *)(target + 0x8C) |= 4;
                    target = *(unsigned char **)(p + 0x108);
                    if (target)
                        *(unsigned int *)(target + 0x8C) |= 4;
                }
                fn_8018E5C4(mode, -1, 0);
                if (*(float *)(player + 0x1A0) <= *(float *)(lbl_803381B0 + 0x52424) - 100.0f)
                    *(unsigned int *)(lbl_803381B0 + 0xA88) |= 0x2000000;
            }
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x40000000U) {
            if (lbl_803381B0[0xC8C] != 4) {
                if (!(*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x20000000U) &&
                    !(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x8000000U)) {
                    motion[1] = motion[0] = 0.0f;
                    motion[2] = delta * -4.0f;
                    fn_800E9A04(15, motion, 0);
                }
                fn_8018E5C4(mode, 15, 1);
            } else {
                fn_8018E5C4(mode, 15, 1);
                fn_8018E5C4(mode, 16, 3);
            }
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x4000000U) {
            if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x8000000U) && player[0x90] != 6) {
                motion[1] = motion[0] = 0.0f;
                motion[2] = delta * 4.0f;
                fn_800E9A04(16, motion, 0);
            }
            fn_8018E5C4(mode, 16, 1);
        }
        if (lbl_803381B0[0xC8C] != 4) {
            for (actor = *(unsigned char **)(lbl_803381B0 + 12);
                 actor < *(unsigned char **)(lbl_803381B0 + 12) + *(int *)(lbl_803381B0 + 0x40) * 0x7C8;
                 actor += 0x7C8) {
                switch (*(unsigned short *)(actor + 0x7B8)) {
                case 0x24D:
                case 0x24E:
                case 0x24F:
                case 0x250:
                case 0x251:
                    *(unsigned int *)(actor + 0x178) |= 0x10;
                    *(float *)(actor + 0xA4) += delta * 0.0199999996f;
                    if (*(float *)(actor + 0xA4) > 1.0f)
                        *(float *)(actor + 0xA4) = 0.0f;
                    fn_801C86F8(actor + 0x27C, 0.0f, -*(float *)(actor + 0xA4), 1.0f);
                    break;
                case 0x258:
                case 0x259:
                    *(unsigned int *)(actor + 0x178) |= 0x10;
                    *(float *)(actor + 0xA4) += delta * 0.00999999978f;
                    if (*(float *)(actor + 0xA4) > 1.0f)
                        *(float *)(actor + 0xA4) = 0.0f;
                    fn_801C86F8(actor + 0x27C, 0.0f, -*(float *)(actor + 0xA4), 1.0f);
                    break;
                case 0x24B:
                    context = lbl_803381B0;
                    *(unsigned int *)(actor + 0x178) |= 0x10;
                    if (!(*(unsigned int *)(context + 0xA90) & 0x20000000U))
                        *(float *)(actor + 0xA4) += delta * 0.0199999996f;
                    else
                        *(float *)(actor + 0xA4) += delta * 0.00200000009f;
                    if (*(float *)(actor + 0xA4) > 1.0f)
                        *(float *)(actor + 0xA4) = 0.0f;
                    fn_801C86F8(actor + 0x27C, *(float *)(actor + 0xA4), 0.0f, 1.0f);
                    break;
                case 0x256:
                    context = lbl_803381B0;
                    *(unsigned int *)(actor + 0x178) |= 0x10;
                    if (!(*(unsigned int *)(context + 0xA90) & 0x20000000U))
                        *(float *)(actor + 0xA4) += delta * 0.00999999978f;
                    else
                        *(float *)(actor + 0xA4) += delta * 0.00100000005f;
                    if (*(float *)(actor + 0xA4) > 1.0f)
                        *(float *)(actor + 0xA4) = 0.0f;
                    fn_801C86F8(actor + 0x27C, *(float *)(actor + 0xA4), 0.0f, 1.0f);
                    break;
                case 0x24C:
                    *(unsigned int *)(actor + 0x178) |= 0x10;
                    *(float *)(actor + 0xA4) += delta * 0.0199999996f;
                    if (*(float *)(actor + 0xA4) > 1.0f)
                        *(float *)(actor + 0xA4) = 0.0f;
                    fn_801C86F8(actor + 0x27C, -*(float *)(actor + 0xA4), 0.0f, 1.0f);
                    break;
                case 0x257:
                    *(unsigned int *)(actor + 0x178) |= 0x10;
                    *(float *)(actor + 0xA4) += delta * 0.00999999978f;
                    if (*(float *)(actor + 0xA4) > 1.0f)
                        *(float *)(actor + 0xA4) = 0.0f;
                    fn_801C86F8(actor + 0x27C, -*(float *)(actor + 0xA4), 0.0f, 1.0f);
                    break;
                }
            }
        } else {
            for (actor = *(unsigned char **)(lbl_803381B0 + 12);
                 actor < *(unsigned char **)(lbl_803381B0 + 12) + *(int *)(lbl_803381B0 + 0x40) * 0x7C8;
                 actor += 0x7C8) {
                switch (*(unsigned short *)(actor + 0x7B8)) {
                case 0x25A:
                case 0x25B:
                case 0x25C:
                case 0x25D:
                case 0x25E:
                case 0x262:
                case 0x281:
                case 0x282:
                case 0x294:
                case 0x295:
                case 0x296:
                case 0x297:
                case 0x298:
                    *(unsigned int *)(actor + 0x178) |= 0x10;
                    *(float *)(actor + 0xA4) += delta * 0.00200000009f;
                    if (*(float *)(actor + 0xA4) > 1.0f)
                        *(float *)(actor + 0xA4) = 0.0f;
                    fn_801C86F8(actor + 0x27C, 0.0f, -*(float *)(actor + 0xA4), 1.0f);
                    break;
                }
            }
        }
        break;
    }
    }
}

void fn_80146860(void *event) {
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *event);
    extern void (*lbl_8023E78C[])(void *event);

    if (*(unsigned int *)(lbl_803381B0 + 0xAF0) & 0x00800000) {
        fn_8019CF9C(event);
    } else {
        lbl_8023E78C[((unsigned char *)event)[0x90]](event);
    }
}

void fn_801468B0(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8000583C(unsigned int, float, float, float, float, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    unsigned char *bytes = event;
    struct Object {
        unsigned char pad0[0xA4];
        float saved;
        unsigned char pad1[0xE0];
        float x, y;
        unsigned char pad2[0x5F0];
        void *camera;
    };
    struct Object *object;
    void *actor;
    void *camera;

    switch (bytes[0x91]) {
    case 0:
        object = fn_800F47C8(-1, 0x40007, 0xC6, 0, 0.0f, 255,
                            *(float *)(lbl_803381B0 + 0x524C0) + -180.0f,
                            *(float *)(lbl_803381B0 + 0x524C4) + -4500.0f,
                            *(float *)(lbl_803381B0 + 0x524C8) + 15284.0f, 0x1000202, 0);
        *(void **)(bytes + 0xD8) = object;
        camera = fn_8000583C(0, object->y, 1000.0f, 1000.0f,
                            object->x + 500.0f,
                            object->x - 500.0f);
        object->camera = camera;
        object->saved = object->x;
        if (lbl_803381B0[0xC8C] == 4) {
            unsigned char *context;
            actor = fn_8009F3C4(-1, 0x10160007, 0x9F, 0, 0.0f, 8, 0.0f,
                                 *(float *)(lbl_803381B0 + 0x524C4) + -4700.0f,
                                *(float *)(lbl_803381B0 + 0x524C8) + 14850.0f, 0x1000202, 255, 0);
            context = lbl_803381B0;
            *(void **)(bytes + 0xDC) = actor;
            *(void **)(bytes + 0xE0) = fn_8009F3C4(-1, 0x10160007, 0x9F, 0, 0.0f, 8, 0.0f,
                                 *(float *)(context + 0x524C4) + -4700.0f,
                                *(float *)(context + 0x524C8) + 15150.0f, 0x1000202, 255, 0);
        } else {
            unsigned char *context;
            actor = fn_8009F3C4(-1, 0x10160007, 0x9F, 0, 0.0f, 8, 0.0f,
                                 *(float *)(lbl_803381B0 + 0x524C4) + -4700.0f,
                                *(float *)(lbl_803381B0 + 0x524C8) + 15000.0f, 0x1000202, 255, 0);
            context = lbl_803381B0;
            *(void **)(bytes + 0xDC) = actor;
            *(void **)(bytes + 0xE0) = fn_8009F3C4(-1, 0x10160007, 0x9F, 0, 0.0f, 8, 0.0f,
                                 *(float *)(context + 0x524C4) + -4700.0f,
                                *(float *)(context + 0x524C8) + 15150.0f, 0x1000202, 255, 0);
        }
        bytes[0x91] = 0;
        bytes[0x90]++;
        break;
    }
}

void fn_80146A8C(void *event)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char *lbl_80338248;
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800A0094(int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_8019D768(float *, float *);
    extern void fn_8018A744(void *, int);
    extern const float lbl_80207F24[], lbl_80207F28[], lbl_80207F2C[];
    extern const float lbl_80207F30[], lbl_80207F34[], lbl_80207F38[];
    extern const float lbl_80207F3C[], lbl_80207F40[], lbl_80207F44[];
    extern const float lbl_80207F48[], lbl_80207F4C[], lbl_80207F50[];
    extern const float lbl_80207F54[], lbl_80207F58[], lbl_80207F5C[], lbl_80207F60[];
    unsigned char *bytes = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor1 = *(unsigned char **)(bytes + 0xDC);
    unsigned char *actor2 = *(unsigned char **)(bytes + 0xE0);

    switch (bytes[0x91]) {
    case 0:
        if ((*(unsigned int *)(actor1 + 0xA14) & 0x20000000U) ||
            (*(unsigned int *)(actor2 + 0xA14) & 0x20000000U)) {
            fn_800FE8C0(actor1, 1, 2);
            fn_800FE8C0(actor2, 1, 2);
            fn_80129E1C(actor1, 4, 5);
            fn_8018A344(3, 3);
            fn_8009FEC0(0x9F, 3, 6);
            fn_8009FEC0(0xCE, 4, 6);
            fn_8009FEC0(0xC6, 4, 6);
            fn_800A0094(0x11C, 6);
            fn_800A0094(0x11F, 6);
            fn_800050EC(0, 0, 0);
            if (lbl_803381B0[0xC8C] == 4)
                fn_80004FF8(lbl_80207F24[0], lbl_80207F28[0], lbl_80207F2C[0], lbl_80207F30[0], lbl_80207F34[0], lbl_80207F38[0]);
            else
                fn_80004FF8(lbl_80207F3C[0], lbl_80207F40[0], lbl_80207F44[0], lbl_80207F48[0], lbl_80207F4C[0], lbl_80207F50[0]);
            *(float *)(bytes + 0xA4) = lbl_80207F54[0];
            bytes[0x91] = 20;
        } else if ((*(unsigned int *)(actor1 + 0xA14) & 0x40000000U) &&
                   (*(unsigned int *)(actor2 + 0xA14) & 0x40000000U) &&
                   (*(unsigned int *)(lbl_803381B0 + 0xF4) & 4)) {
            fn_800FE8C0(actor1, 1, 3);
            fn_800FE8C0(actor2, 1, 3);
            fn_80129E1C(actor1, 5, 5);
            fn_8018A344(3, 3);
            fn_8009FEC0(0x9F, 3, 6);
            fn_8009FEC0(0xCE, 4, 6);
            fn_8009FEC0(0xC6, 4, 6);
            fn_800A0094(0x11C, 6);
            fn_800A0094(0x11F, 6);
            fn_800050EC(0, 0, 0);
            if (lbl_803381B0[0xC8C] == 4)
                fn_80004FF8(lbl_80207F24[0], lbl_80207F28[0], lbl_80207F2C[0], lbl_80207F30[0], lbl_80207F34[0], lbl_80207F38[0]);
            else
                fn_80004FF8(lbl_80207F3C[0], lbl_80207F40[0], lbl_80207F44[0], lbl_80207F48[0], lbl_80207F4C[0], lbl_80207F50[0]);
            *(float *)(bytes + 0xA4) = lbl_80207F54[0];
            bytes[0x91] = 10;
        }
        break;
    case 10: {
        Vector position = *(Vector *)(player + 0x19C);
        Vector copy;
        unsigned char *context;
        unsigned char *effect;
        position.y += lbl_80207F58[0];
        effect = lbl_80338248;
        *(unsigned int *)effect |= 1;
        copy = position;
        fn_8019D768((float *)&copy, (float *)(effect + 4));
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xA98) |= 0x100;
        *(float *)(bytes + 0xA4) += lbl_80207F5C[0];
        if (*(float *)(bytes + 0xA4) >= lbl_80207F60[0]) {
            *(unsigned int *)lbl_80338248 &= ~1U;
            *(unsigned int *)(context + 0xA98) &= ~0x100U;
            bytes[0x91] = 0;
            bytes[0x90]++;
        }
        break;
    }
    case 20:
        *(float *)(bytes + 0xA4) += lbl_80207F5C[0];
        if (*(float *)(bytes + 0xA4) >= lbl_80207F60[0]) {
            fn_8018A744(event, 0);
            bytes[0x91] = 0;
        }
        break;
    }
}

void fn_80146E7C(void *event)
{
    extern const float lbl_80207F64[], lbl_80207F68[], lbl_80207F6C[], lbl_80207F70[], lbl_80207F74[], lbl_80207F78[], lbl_80207F7C[], lbl_80207F80[], lbl_80207F84[], lbl_80207F88[], lbl_80207F8C[], lbl_80207F90[];
    extern unsigned char *lbl_803381B0;
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8018A744(void *, int);
    extern void fn_800C5430(int);
    unsigned char *p = event;
    unsigned char *actor = *(unsigned char **)(p + 0xD8);
    switch (p[0x91]) {
    case 0:
        *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC0000;
        fn_800C5430(0x126);
        fn_800C5430(0x128);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(*(float *)(lbl_803381B0 + 0x524CC) + lbl_80207F64[0], *(float *)(lbl_803381B0 + 0x524D0) + lbl_80207F68[0], *(float *)(lbl_803381B0 + 0x524D4) + lbl_80207F6C[0], lbl_80207F70[0], lbl_80207F74[0], lbl_80207F78[0]);
        fn_80129E1C(actor, 0, 5);
        p[0x91]++;
        break;
    case 1:
        *(float *)(actor + 0x188) += lbl_80207F7C[0];
        if (*(float *)(actor + 0x188) >= *(float *)(actor + 0xA4) + lbl_80207F80[0]) {
            *(float *)(actor + 0x188) = *(float *)(actor + 0xA4) + lbl_80207F80[0];
            fn_80005378(2, 20, lbl_80207F84[0]);
            fn_80129E1C(actor, 2, 5);
            *(float *)(p + 0xA4) = lbl_80207F88[0];
            p[0x91]++;
        }
        break;
    case 2:
        *(float *)(p + 0xA4) += lbl_80207F8C[0];
        if (*(float *)(p + 0xA4) >= lbl_80207F90[0]) {
            **(unsigned int **)(actor + 0x780) &= ~2U;
            fn_8018A744(event, 0);
            p[0x91] = 0;
            p[0x90]++;
        }
        break;
    }
}

void fn_80147040(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80207F94[], lbl_80207F98[], lbl_80207F9C[], lbl_80207FA0[], lbl_80207FA4[], lbl_80207FA8[];
    extern const float lbl_80207FAC[], lbl_80207FB0[], lbl_80207FB4[], lbl_80207FB8[], lbl_80207FBC[];
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_800A0094(int kind, unsigned int mask);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80005378(int, int, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8018B180(unsigned int, int);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    unsigned char *p = event;
    unsigned char *actor = *(unsigned char **)(p + 0xD8);
    unsigned char *context;

    switch (p[0x91]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 4) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x9F, 3, 6);
            fn_8009FEC0(0xCE, 4, 6);
            fn_8009FEC0(0xC6, 4, 6);
            fn_800A0094(0x11C, 6);
            fn_800A0094(0x11F, 6);
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(*(float *)(lbl_803381B0 + 0x524CC) + lbl_80207F94[0],
                        *(float *)(lbl_803381B0 + 0x524D0) + lbl_80207F98[0],
                        *(float *)(lbl_803381B0 + 0x524D4) + lbl_80207F9C[0],
                        lbl_80207FA0[0], lbl_80207FA4[0], lbl_80207FA8[0]);
            fn_80129E1C(actor, 0, 5);
            p[0x91]++;
        }
        break;
    case 1:
        *(float *)(actor + 0x188) -= lbl_80207FAC[0];
        if (*(float *)(actor + 0x188) <= *(float *)(actor + 0xA4)) {
            *(float *)(actor + 0x188) = *(float *)(actor + 0xA4);
            fn_80005378(2, 20, lbl_80207FB0[0]);
            fn_80129E1C(actor, 2, 5);
            *(float *)(p + 0xA4) = lbl_80207FB4[0];
            p[0x91]++;
        }
        break;
    case 2:
        *(float *)(p + 0xA4) += lbl_80207FB8[0];
        if (*(float *)(p + 0xA4) >= lbl_80207FBC[0]) {
            **(unsigned int **)(actor + 0x780) |= 2;
            fn_8018B180(0x100, 1);
            context = lbl_803381B0;
            *(unsigned int *)(context + 0xA90) |= 0x80000000;
            /* Both paths set the same flag; retain the original mode test. */
            if (context[0xC8C] == 4)
                *(unsigned int *)(context + 0xC5C) |= 0x10000000;
            else
                *(unsigned int *)(context + 0xC5C) |= 0x10000000;
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_80147270(void *event) {
    extern void (*lbl_8023E79C[])(void *);
    lbl_8023E79C[((unsigned char *)event)[0x90]](event);
}

void fn_801472A8(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8000583C(unsigned int, float, float, float, float, float);
    extern void fn_8019CF9C(void *event);
    unsigned char *bytes = event;
    struct Object {
        unsigned char pad0[0xA4];
        float saved, value;
        unsigned char pad1[0xDC];
        float x, y;
        unsigned char pad2[0x5F0];
        unsigned int *camera;
    };
    struct Object *object;
    unsigned int *camera;
    unsigned char *context;
    float rotation[3], position[3];

    switch (bytes[0x91]) {
    case 0:
        if (lbl_803381B0[0xC8C] == 4) {
            rotation[1] = -0.09f;
            position[2] = -15.0f;
        } else {
            rotation[1] = 0.0f;
            position[2] = 0.0f;
        }
        object = fn_800F47C8(-1, 0x40007, 0xC6, 0, rotation[1], 255,
                            *(float *)(lbl_803381B0 + 0x524C0) + -190.0f,
                            *(float *)(lbl_803381B0 + 0x524C4) + -5110.0f,
                            *(float *)(lbl_803381B0 + 0x524C8) + 17697.0f + position[2],
                            0x1000202, 0);
        *(void **)(bytes + 0xD8) = object;
        camera = fn_8000583C(0, object->y, 1000.0f, 1000.0f,
                            object->x + 500.0f,
                            object->x - 500.0f);
        object->camera = camera;
        object->saved = object->x;
        object->x += 450.0f;
        context = lbl_803381B0;
        *camera &= ~2U;
        object = fn_800F47C8(-1, 0x40007, 0xD1, 0, 0.0f, 255, 0.0f,
                            *(float *)(context + 0x524C4) + -5410.0f,
                            *(float *)(context + 0x524C8) + 17789.0f, 0x202, 0);
        *(void **)(bytes + 0xE0) = object;
        if (object) {
            object->saved = 100.0f;
            object->value = 90.0f;
        }
        bytes[0x91] = 0;
        bytes[0x90]++;
        break;
    }
    if (lbl_803381B0[0xC8C] == 4 && (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x10000000U)) {
        object = *(struct Object **)(bytes + 0xD8);
        object->x = object->saved;
        *object->camera |= 2;
        fn_8019CF9C(event);
    }
}

void fn_801474B4(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80207FF4[], lbl_80207FF8[], lbl_80207FFC[];
    extern const float lbl_80208000[], lbl_80208004[], lbl_80208008[];
    extern const float lbl_8020800C[], lbl_80208010[], lbl_80208014[];
    extern const float lbl_80208018[], lbl_8020801C[];
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8018B180(unsigned int, int);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    unsigned char *bytes = event;
    unsigned char *actor = *(unsigned char **)(bytes + 0xD8);

    switch (bytes[0x91]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x00400000U) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0xC6, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(*(float *)(lbl_803381B0 + 0x524CC) + lbl_80207FF4[0],
                        *(float *)(lbl_803381B0 + 0x524D0) + lbl_80207FF8[0],
                        *(float *)(lbl_803381B0 + 0x524D4) + lbl_80207FFC[0],
                        lbl_80208000[0], lbl_80208004[0], lbl_80208008[0]);
            fn_80129E1C(actor, 0, 5);
            bytes[0x91]++;
        }
        break;
    case 1:
        *(float *)(actor + 0x188) -= lbl_8020800C[0];
        if (*(float *)(actor + 0x188) <= *(float *)(actor + 0xA4)) {
            *(float *)(actor + 0x188) = *(float *)(actor + 0xA4);
            fn_80005378(2, 20, lbl_80208010[0]);
            fn_80129E1C(actor, 2, 5);
            *(float *)(bytes + 0xA4) = lbl_80208014[0];
            bytes[0x91]++;
        }
        break;
    case 2:
        *(float *)(bytes + 0xA4) += lbl_80208018[0];
        if (*(float *)(bytes + 0xA4) >= lbl_8020801C[0]) {
            **(unsigned int **)(actor + 0x780) |= 2;
            fn_8018B180(0x200, 1);
            *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x40000000U;
            *(unsigned int *)(*(unsigned char **)(bytes + 0xE0) + 0x8C) |= 2;
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_801476A8(void *event) {
    extern void (*lbl_8023E7A4[])(void *);
    lbl_8023E7A4[((unsigned char *)event)[0x90]](event);
}

void fn_801476E0(void *event)
{
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8000583C(unsigned int, float, float, float, float, float);
    unsigned char *bytes = event;
    unsigned char *object;
    unsigned int *camera;

    switch (bytes[0x91]) {
    case 0:
        object = fn_800F47C8(-1, 0x40007, 0xC6, 0, 0.0f, 255,
                            -190.0f, -5200.0f, 20091.0f, 0x1000202, 0);
        *(void **)(bytes + 0xD8) = object;
        camera = fn_8000583C(0, *(float *)(object + 0x18C), 1000.0f, 1000.0f,
                            *(float *)(object + 0x188) + 500.0f,
                            *(float *)(object + 0x188) - 500.0f);
        *(void **)(object + 0x780) = camera;
        *(float *)(object + 0xA4) = *(float *)(object + 0x188);
        *(float *)(object + 0x188) += 450.0f;
        *camera &= ~2U;
        bytes[0x91] = 0;
        bytes[0x90]++;
        break;
    }
}

void fn_801477C8(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020803C[], lbl_80208040[], lbl_80208044[];
    extern const float lbl_80208048[], lbl_8020804C[], lbl_80208050[];
    extern const float lbl_80208054[], lbl_80208058[], lbl_8020805C[];
    extern const float lbl_80208060[], lbl_80208064[];
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8018B180(unsigned int, int);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    unsigned char *bytes = event;
    unsigned char *actor = *(unsigned char **)(bytes + 0xD8);

    switch (bytes[0x91]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB4) & 0x30000000U) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0xC6, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020803C[0], lbl_80208040[0], lbl_80208044[0],
                        lbl_80208048[0], lbl_8020804C[0], lbl_80208050[0]);
            fn_80129E1C(actor, 0, 5);
            bytes[0x91]++;
        }
        break;
    case 1:
        *(float *)(actor + 0x188) -= lbl_80208054[0];
        if (*(float *)(actor + 0x188) <= *(float *)(actor + 0xA4)) {
            *(float *)(actor + 0x188) = *(float *)(actor + 0xA4);
            fn_80005378(2, 20, lbl_80208058[0]);
            fn_80129E1C(actor, 2, 5);
            *(float *)(bytes + 0xA4) = lbl_8020805C[0];
            bytes[0x91]++;
        }
        break;
    case 2:
        *(float *)(bytes + 0xA4) += lbl_80208060[0];
        if (*(float *)(bytes + 0xA4) >= lbl_80208064[0]) {
            **(unsigned int **)(actor + 0x780) |= 2;
            fn_8018B180(0x400, 1);
            *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x20000000U;
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_8014798C(void *event) {
    extern void (*lbl_8023E7AC[3])(void *);
    lbl_8023E7AC[((unsigned char *)event)[0x90]](event);
}

void fn_801479C4(void *event)
{
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8000583C(unsigned int, float, float, float, float, float);
    extern void fn_8019CF9C(void *event);
    extern unsigned char *lbl_803381B0;
    unsigned char *bytes = event;
    unsigned char *object;
    void *camera;

    switch (bytes[0x91]) {
    case 0:
        object = fn_800F47C8(-1, 0x40007, 0xC6, 0, 0.0f, 255,
                            -190.0f, -3900.0f, 19686.0f, 0x1000202, 0);
        *(void **)(bytes + 0xD8) = object;
        camera = fn_8000583C(0, *(float *)(object + 0x18C), 1000.0f, 1000.0f,
                            *(float *)(object + 0x188) + 500.0f,
                            *(float *)(object + 0x188) - 500.0f);
        *(void **)(object + 0x780) = camera;
        *(float *)(object + 0xA4) = *(float *)(object + 0x188);
        bytes[0x91] = 0;
        bytes[0x90]++;
        break;
    }
    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x10000000) {
        *(unsigned int *)(lbl_803381B0 + 0xC5C) |= 0x08000000;
        fn_8019CF9C(event);
    }
}

void fn_80147AB4(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8023E89C[], lbl_8023E894[];
    extern const float lbl_80208080[], lbl_80208084[], lbl_80208088[], lbl_8020808C[];
    extern const float lbl_80208090[], lbl_80208094[], lbl_80208098[], lbl_8020809C[];
    extern const float lbl_802080A0[], lbl_802080A4[], lbl_802080A8[], lbl_802080AC[];
    extern void fn_8018D1FC(void *, int, void *, void *, int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8018A744(void *, int);
    unsigned char *bytes = event;
    unsigned char *actor = *(unsigned char **)(bytes + 0xD8);

    switch (bytes[0x91]) {
    case 0:
        if ((*(unsigned int *)(lbl_803381B0 + 0x144) & 0x10000000) &&
            (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x400)) {
            fn_8018D1FC(event, 1, lbl_8023E89C, lbl_8023E894, 0);
            *(float *)(bytes + 0xA4) = lbl_80208080[0];
            bytes[0x91]++;
        }
        break;
    case 1:
        fn_8018A344(3, 3);
        fn_8009FEC0(0xC6, 4, 6);
        fn_8009FEC0(0xCC, 4, 6);
        fn_8009FEC0(0xE5, 4, 6);
        *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC0000;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_80208084[0], lbl_80208088[0], lbl_8020808C[0],
                    lbl_80208090[0], lbl_80208094[0], lbl_80208098[0]);
        fn_80129E1C(actor, 0, 5);
        *(float *)(bytes + 0xA4) = lbl_80208080[0];
        bytes[0x91]++;
        break;
    case 2:
        *(float *)(actor + 0x188) += lbl_8020809C[0];
        if (*(float *)(actor + 0x188) >= *(float *)(actor + 0xA4) + lbl_802080A0[0]) {
            *(float *)(actor + 0x188) = *(float *)(actor + 0xA4) + lbl_802080A0[0];
            fn_80005378(2, 20, lbl_802080A4[0]);
            fn_80129E1C(actor, 2, 5);
            *(float *)(bytes + 0xA4) = lbl_80208080[0];
            bytes[0x91]++;
        }
        break;
    case 3:
        *(float *)(bytes + 0xA4) += lbl_802080A8[0];
        if (*(float *)(bytes + 0xA4) >= lbl_802080AC[0]) {
            unsigned char *context = lbl_803381B0;
            **(unsigned int **)(actor + 0x780) &= ~2U;
            *(unsigned int *)(context + 0xA90) |= 0x10000000;
            fn_8018A744(event, 0);
            bytes[0x91] = 0;
            bytes[0x90]++;
        }
        break;
    }
}

void fn_80147CC8(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_802080B0[], lbl_802080B4[], lbl_802080B8[];
    extern const float lbl_802080BC[], lbl_802080C0[], lbl_802080C4[];
    extern const float lbl_802080C8[], lbl_802080CC[], lbl_802080D0[];
    extern const float lbl_802080D4[], lbl_802080D8[];
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8018B180(unsigned int, int);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    unsigned char *bytes = event;
    unsigned char *actor = *(unsigned char **)(bytes + 0xD8);

    switch (bytes[0x91]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB4) & 0x40000000U) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0xC6, 4, 6);
            fn_8009FEC0(0xCC, 4, 6);
            fn_8009FEC0(0xE5, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_802080B0[0], lbl_802080B4[0], lbl_802080B8[0],
                        lbl_802080BC[0], lbl_802080C0[0], lbl_802080C4[0]);
            fn_80129E1C(actor, 0, 5);
            bytes[0x91]++;
        }
        break;
    case 1:
        *(float *)(actor + 0x188) -= lbl_802080C8[0];
        if (*(float *)(actor + 0x188) <= *(float *)(actor + 0xA4)) {
            *(float *)(actor + 0x188) = *(float *)(actor + 0xA4);
            fn_80005378(2, 20, lbl_802080CC[0]);
            fn_80129E1C(actor, 2, 5);
            *(float *)(bytes + 0xA4) = lbl_802080D0[0];
            bytes[0x91]++;
        }
        break;
    case 2:
        *(float *)(bytes + 0xA4) += lbl_802080D4[0];
        if (*(float *)(bytes + 0xA4) >= lbl_802080D8[0]) {
            **(unsigned int **)(actor + 0x780) |= 2;
            fn_8018B180(0x800, 1);
            *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x08000000U;
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
            *(unsigned int *)(lbl_803381B0 + 0xC5C) |= 0x08000000U;
        }
        break;
    }
}

extern void (*lbl_8023E8A8[4])(void *event);

void fn_80147EBC(void *event) {
    lbl_8023E8A8[((unsigned char *)event)[0x90]](event);
}

void fn_80147EF4(void *event)
{
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8000583C(unsigned int, float, float, float, float, float);
    unsigned char *p = event;
    unsigned char *actor;
    switch (p[0x91]) {
    case 0:
        actor = fn_800F47C8(-1, 0x40007, 0xC6, 0, 0.0f, 255, -190.0f, -3900.0f, 18096.0f, 0x1000202, 0);
        *(void **)(p + 0xD8) = actor;
        if (actor) {
            *(void **)(actor + 0x780) = fn_8000583C(0, *(float *)(actor + 0x18C), 1000.0f, 1000.0f,
                *(float *)(actor + 0x188) + 500.0f, *(float *)(actor + 0x188) - 500.0f);
            *(float *)(actor + 0xA4) = *(float *)(actor + 0x188);
        }
        *(void **)(p + 0xDC) = fn_800F47C8(-1, 7, 0xCC, 0, 0.0f, 255, 2489.0f, -3903.0f, 14380.0f, 0x1000202, 0);
        *(void **)(p + 0xE4) = fn_800F47C8(-1, 7, 0xE5, 0, 0.0f, 255, 2550.0f, -3900.0f, 14540.0f, 0x1000202, 0);
        actor = fn_800F47C8(-1, 0x40007, 0xD1, 0, 0.0f, 255, 0.0f, -4220.0f, 18173.0f, 0x202, 0);
        *(void **)(p + 0xE0) = actor;
        if (actor) {
            *(float *)(actor + 0xA4) = 100.0f;
            *(float *)(actor + 0xA8) = 90.0f;
        }
        p[0x91] = 0;
        p[0x90]++;
        *(float *)(p + 0xA4) = 0.0f;
        *(float *)(p + 0xA8) = 0.0f;
        break;
    }
}

void fn_801480BC(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C641C[];
    extern float lbl_802C6420[];
    extern const float lbl_80208134[], lbl_80208138[], lbl_8020813C[], lbl_80208148[];
    extern const float lbl_80208158[], lbl_8020815C[], lbl_80208160[], lbl_80208170[];
    extern const double lbl_80208150[];
    extern unsigned int fn_8019D66C(void);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern void fn_80148914(int, void *, float, float, unsigned int, int);
    extern int fn_80129D10(int, int);
    extern void *fn_800C54D4(int, unsigned int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    float first[3], second[3], middle[3], size[4];
    unsigned char *p = event;
    unsigned char *actor = *(unsigned char **)(p + 0xDC);
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    first[0] = 2200.0f;
    first[1] = -3840.0f;
    first[2] = 14749.0f;
    second[0] = 2200.0f;
    second[1] = -4080.0f;
    second[2] = 14749.0f;
    middle[0] = first[0];
    middle[1] = (first[1] + second[1]) * 0.5f;
    size[1] = size[0] = __builtin_fabs(second[1] - first[1]) * 0.015625;
    middle[2] = first[2];
    *(float *)(actor + 0x68) -= dt * lbl_80208134[0];
    if (*(float *)(actor + 0x68) <= lbl_80208138[0])
        *(float *)(actor + 0x68) = lbl_80208138[0];
    switch (p[0x91]) {
    case 0:
        *(float *)(p + 0xA4) = lbl_8020813C[0];
        *(float *)(p + 0xA8) = (unsigned short)(fn_8019D66C() % 60) + 30;
        p[0x91]++;
        break;
    case 1:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U)) {
            *(float *)(p + 0xA4) += dt;
            if (*(float *)(p + 0xA4) > *(float *)(p + 0xA8)) {
                *(short *)(p + 0x9C) = 0;
                *(float *)(p + 0xA4) = lbl_8020813C[0];
                p[0x91]++;
            }
        }
        break;
    case 2:
        if (func_801B5900(fn_800E90EC(lbl_802C641C, &first)) > lbl_80208148[0]) break;
        if (__builtin_fabs(lbl_802C6420[0] - first[1]) > lbl_80208150[0]) break;
        *(float *)(actor + 0x68) += dt * lbl_80208158[0];
        if (*(float *)(actor + 0x68) >= lbl_8020815C[0])
            *(float *)(actor + 0x68) = lbl_8020815C[0];
        *(float *)(p + 0xA4) -= dt;
        if (*(float *)(p + 0xA4) < lbl_8020813C[0]) {
            *(float *)(p + 0xA4) = lbl_80208160[0];
            if (*(short *)(p + 0x9C) <= 2) {
                ++*(short *)(p + 0x9C);
                fn_80148914(0x248, &middle, *(float *)&size, 2.0f, 254, 16);
                fn_80148914(0x248, &middle, *(float *)&size, 4.0f, 254, 16);
                fn_80148914(0x248, &first, 2.0f, 2.0f, 254, 16);
                fn_80148914(0x248, &second, 2.0f, 2.0f, 254, 16);
                fn_80129D10(1, 18);
            }
        }
        if (fn_800C54D4(0x248, 0x800000)) {
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U) {
                *(float *)(p + 0xA4) = lbl_8020813C[0];
                p[0x91]++;
            }
        } else if (*(short *)(p + 0x9C) > 2) {
            p[0x91] = 0;
        }
        break;
    case 3:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U)) {
            p[0x91] = 0;
            break;
        }
        *(float *)(p + 0xA4) -= dt;
        if (*(float *)(p + 0xA4) < lbl_8020813C[0]) {
            *(float *)(p + 0xA4) = lbl_80208160[0];
            fn_80148914(0x248, &middle, *(float *)&size, 4.0f, 254, 16);
            fn_80148914(0x248, &middle, *(float *)&size, 8.0f, 254, 16);
            fn_80148914(0x248, &first, 2.0f, 4.0f, 254, 16);
            fn_80148914(0x248, &second, 2.0f, 4.0f, 254, 16);
            fn_800E28FC(0x14000000, -1, 0, 10, 0);
            fn_80129D10(1, 19);
        }
        *(float *)(actor + 0x68) += dt * lbl_80208170[0];
        if (*(float *)(actor + 0x68) >= lbl_8020815C[0]) {
            *(float *)(actor + 0x68) = lbl_8020815C[0];
            fn_8018A344(3, 3);
            fn_8009FEC0(0xC6, 4, 6);
            fn_8009FEC0(0xCC, 4, 6);
            fn_8009FEC0(0xE5, 4, 6);
            fn_80129D10(0, 94);
            actor = *(unsigned char **)(p + 0xE4);
            *(unsigned int *)(actor + 0x17C) &= ~0x40000000U;
            p[0x91] = 0;
            p[0x90]++;
        }
        break;
    }
}

void fn_8014858C(void *event)
{
    extern const float lbl_80208174[], lbl_80208178[], lbl_8020817C[], lbl_80208180[], lbl_80208184[], lbl_80208188[], lbl_8020818C[], lbl_80208190[], lbl_80208194[], lbl_80208198[], lbl_8020819C[], lbl_802081A0[];
    extern unsigned char *lbl_803381B0;
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8018A744(void *, int);
    unsigned char *p = event;
    unsigned char *actor = *(unsigned char **)(p + 0xD8);
    switch (p[0x91]) {
    case 0:
        *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC0000;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_80208174[0], lbl_80208178[0], lbl_8020817C[0], lbl_80208180[0], lbl_80208184[0], lbl_80208188[0]);
        fn_80129E1C(actor, 0, 5);
        *(float *)(p + 0xA4) = lbl_8020818C[0];
        p[0x91]++;
        break;
    case 1:
        *(float *)(actor + 0x188) += lbl_80208190[0];
        if (*(float *)(actor + 0x188) >= *(float *)(actor + 0xA4) + lbl_80208194[0]) {
            *(float *)(actor + 0x188) = *(float *)(actor + 0xA4) + lbl_80208194[0];
            fn_80005378(2, 20, lbl_80208198[0]);
            fn_80129E1C(actor, 2, 5);
            *(float *)(p + 0xA4) = lbl_8020818C[0];
            p[0x91]++;
        }
        break;
    case 2:
        *(float *)(p + 0xA4) += lbl_8020819C[0];
        if (*(float *)(p + 0xA4) >= lbl_802081A0[0]) {
            unsigned char *context = lbl_803381B0;
            **(unsigned int **)(actor + 0x780) &= ~2U;
            *(unsigned int *)(context + 0xA90) |= 0x04000000;
            *(unsigned int *)(*(unsigned char **)(p + 0xE0) + 0x8C) |= 2;
            fn_8018A744(event, 0);
            p[0x91] = 0;
            p[0x90]++;
        }
        break;
    }
}

void fn_8014872C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_802081A4[], lbl_802081A8[], lbl_802081AC[];
    extern const float lbl_802081B0[], lbl_802081B4[], lbl_802081B8[];
    extern const float lbl_802081BC[], lbl_802081C0[], lbl_802081C4[];
    extern const float lbl_802081C8[], lbl_802081CC[];
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern const float lbl_802081D0[];
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    unsigned char *bytes = event;
    unsigned char *actor = *(unsigned char **)(bytes + 0xD8);
    unsigned char *other = *(unsigned char **)(bytes + 0xE0);

    switch (bytes[0x91]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x400U) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0xC6, 4, 6);
            fn_8009FEC0(0xCC, 4, 6);
            fn_8009FEC0(0xE5, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_802081A4[0], lbl_802081A8[0], lbl_802081AC[0],
                        lbl_802081B0[0], lbl_802081B4[0], lbl_802081B8[0]);
            fn_80129E1C(actor, 0, 5);
            bytes[0x91]++;
        }
        break;
    case 1:
        *(float *)(actor + 0x188) -= lbl_802081BC[0];
        if (*(float *)(actor + 0x188) <= *(float *)(actor + 0xA4)) {
            *(float *)(actor + 0x188) = *(float *)(actor + 0xA4);
            fn_80005378(2, 20, lbl_802081C0[0]);
            fn_80129E1C(actor, 2, 5);
            *(float *)(bytes + 0xA4) = lbl_802081C4[0];
            bytes[0x91]++;
        }
        break;
    case 2:
        *(float *)(bytes + 0xA4) += lbl_802081C8[0];
        if (*(float *)(bytes + 0xA4) >= lbl_802081CC[0]) {
            unsigned char *context = lbl_803381B0;
            **(unsigned int **)(actor + 0x780) |= 2;
            *(unsigned int *)(context + 0xA90) |= 0x02000000U;
            *(float *)(other + 0x364) = lbl_802081D0[0];
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_80148914(int id, void *position, float x, float y, unsigned int value, int frame)
{
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_8019D630(void);
    unsigned char *effect = fn_800C513C(id, 1, position);

    if (effect) {
        fn_800C52FC(effect, 0x8000, value, frame, 0.96f, 0, 1.0f, 0.0f, 0.0f);
        *(float *)(effect + 0x90) = x;
        *(float *)(effect + 0x94) = y;
        *(unsigned int *)(effect + 0x10C) = 0x01040100;
        *(unsigned int *)(effect + 0xD0) |= 0x00800000;
        *(float *)(effect + 0x7C) = -1.5707964f;
        if (fn_8019D630() & 1)
            *(unsigned int *)(effect + 0xD0) |= 4;
        if (fn_8019D630() & 1)
            *(unsigned int *)(effect + 0xD0) |= 2;
    }
}

void fn_80148A00(void *event) {
    extern int fn_8018F640(void *event, int flag, int value, int mode, int finish,
                         float x, float y, float z);
    fn_8018F640(event, -1, 255, 1, 1, -4049.0f, 16560.0f, 0.0f);
}

void fn_80148A48(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_802081F0[], lbl_802081F4[], lbl_802081F8[];
    extern const float lbl_802081FC[], lbl_80208200[], lbl_80208204[], lbl_80208208[];
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void fn_8018A990(int);
    extern void fn_8018A744(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = event;
    unsigned char *actor = lbl_802C6280;
    unsigned char *context;

    switch (bytes[0x90]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x01000000) {
            fn_8018A344(1, 3);
            context = lbl_803381B0;
            *(unsigned int *)(context + 0xA80) |= 0x02000000;
            if (context[0xC8C] != 4)
                fn_8012A1C0(0);
            *(int *)(bytes + 0x198) = fn_800E28FC(0x04000000, 0, 255, 20, 0);
            *(short *)(bytes + 0x9C) = 0;
            bytes[0x90]++;
        }
        break;
    case 1:
        if (lbl_803381B0[0xC8C] != 4 && !fn_8012A200(0))
            break;
        if (!fn_800E2A20(*(unsigned int *)(bytes + 0x198)))
            break;
        fn_800E2A5C(*(int *)(bytes + 0x198));
        fn_800E28FC(0x14000000, 255, 0, 20, 0);
        if (lbl_803381B0[0xC8C] == 4)
            fn_8018AB50(actor, 0, lbl_802081F0[0], lbl_802081F4[0], lbl_802081F0[0]);
        else
            fn_8018AB50(actor, 0, lbl_802081F0[0], lbl_802081F8[0], lbl_802081F0[0]);
        {
            /* Keep the trailing arguments live while preparing the actor pointer. */
            unsigned char *argument = actor;
            register unsigned int input5 asm("r5") = 0;
            register unsigned int input6 asm("r6") = 1;
            register unsigned int input7 asm("r7") = 0;
            asm("" : "+r"(argument) : "r"(input5), "r"(input6), "r"(input7));
            fn_800F93A4(argument, 0x30, 0, 1, 0);
        }
        *(float *)(actor + 0x7EC) = lbl_802081FC[0];
        *(float *)(actor + 0x2E0) = lbl_80208200[0];
        *(float *)(actor + 0x2D4) = lbl_80208204[0];
        *(unsigned int *)(actor + 0x8C) &= ~0x2000U;
        *(float *)(actor + 0x70) = lbl_80208208[0];
        *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x02000000U;
        fn_80129D10(0, 14);
        fn_8018A990(0);
        if (lbl_803381B0[0xC8C] != 4)
            fn_8012A0E4(0, 0);
        bytes[0x90]++;
        break;
    case 2:
        if (*(float *)(actor + 0x7EC) < lbl_802081F0[0]) {
            fn_8018A744(event, 0);
            fn_800FE8C0(actor, 1, 15);
            *(unsigned int *)(actor + 0x8C) |= 0x2000;
            bytes[0x90] = 0;
        }
        break;
    }
}

void fn_80148C94(void *event) {
    extern void (*lbl_8023E8B8[3])(void *);
    lbl_8023E8B8[((unsigned char *)event)[0x90]](event);
}

void fn_80148CCC(void *event)
{
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern float lbl_8020820C[], lbl_80208210[], lbl_80208214[];
    extern float lbl_80208218[], lbl_8020821C[], lbl_80208220[];
    extern float lbl_80208224[], lbl_80208228[], lbl_8020822C[];
    unsigned char *bytes = event;
    unsigned char *object;

    switch (bytes[0x91]) {
    case 0:
        object = fn_800F47C8(-1, 0x40007, 0xB9, 0, lbl_8020820C[0], 255,
                            lbl_8020820C[0], lbl_80208210[0], lbl_80208214[0], 0x1000202, 0);
        *(void **)(bytes + 0xDC) = object;
        if (object) {
            *(unsigned int *)(object + 0x8C) &= ~6U;
            *(float *)(bytes + 0xB0) = *(float *)(object + 0x188);
        }
        object = fn_800F47C8(-1, 7, 0x26, 2, lbl_8020820C[0], 255,
                            lbl_80208218[0], lbl_80208210[0], lbl_8020821C[0], 0x1000202, 0);
        *(void **)(bytes + 0xE0) = object;
        if (object) {
            fn_800FE8D8(object, 1, 0, 0, 0);
            *(float *)(object + 0x80) = *(float *)(object + 0x7C) =
                *(float *)(object + 0x78) = lbl_80208220[0];
        }
        object = fn_800F47C8(-1, 7, 0xFD, 2, lbl_8020820C[0], 255,
                            lbl_80208218[0], lbl_80208224[0], lbl_8020821C[0], 0x1000202, 0);
        *(void **)(bytes + 0xE8) = object;
        if (object) {
            fn_800FE8D8(object, 1, 0, 0, 0);
            *(float *)(object + 0x80) = *(float *)(object + 0x7C) =
                *(float *)(object + 0x78) = lbl_80208220[0];
        }
        object = fn_800F47C8(-1, 7, 0x26, 2, lbl_8020820C[0], 255,
                            lbl_80208228[0], lbl_8020820C[0], lbl_8020822C[0], 0x1000202, 0);
        *(void **)(bytes + 0xE4) = object;
        if (object) {
            fn_800FE8D8(object, 1, 0, 0, 0);
            *(unsigned int *)(object + 0x8C) &= ~4U;
        }
        bytes[0x90]++;
        bytes[0x91] = 0;
        break;
    }
}

void fn_80148EC8(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800D75D4(int);
    extern int fn_80129D10(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80005378(int, int, float);
    extern void fn_80005490(short);
    extern void fn_8012A368(int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_8018F10C(int, void *, float, unsigned int, unsigned int, int, float);
    extern void fn_8019C7CC(void *);
    extern void fn_8012A1C0(int);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(p + 0xDC);
    unsigned char *other = *(unsigned char **)(p + 0xE0);
    unsigned char *object = *(unsigned char **)(p + 0xE8);
    unsigned char *context;
    float position[3];

    switch (p[0x91]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x01000000U) {
            if (*(unsigned int *)(lbl_803381B0 + 0xC58) & 0x08000000U)
                fn_800D75D4(13);
            fn_80129D10(1, 15);
            *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x00800000U;
            *(float *)(p + 0xA4) = 0.0f;
            p[0x91]++;
        }
        break;
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x400) {
            fn_8018A344(1, 3);
            fn_8009FEC0(0xB9, 4, 6);
            fn_8009FEC0(0xD8, 4, 6);
            fn_8009FEC0(0x89, 3, 6);
            fn_8009FEC0(0xBE, 4, 6);
            fn_8009FEC0(0x26, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xA80) &= 0xFD3FFEFFU;
            fn_8018AB50(player, 0, -3900.0f, 16200.0f, 0.0f);
            {
                /* Prepare the actor pointer before the immediate animation arguments. */
                unsigned char *argument = player;
                asm("" : "+r"(argument));
                fn_800F93A4(argument, 0x74, 0, 1, 0);
            }
            fn_800E28FC(0x14000000, 255, 0, 120, 0);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(2247.0f, -3750.0f, 12858.0f,
                -0.029999999f, 5.1999998f, 1000.0f);
            *(int *)(p + 0xD0) = fn_80005378(2, -1, 20.0f);
            fn_8012A368(11);
            *(float *)(p + 0xA4) = 0.0f;
            p[0x91]++;
        }
        break;
    case 2:
        *(float *)(p + 0xA4) += 1.0f;
        if (*(float *)(p + 0xA4) > 120.0f) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(2333.0f, -3780.0f, 12512.0f,
                -0.82999998f, 5.52f, 400.0f);
            *(float *)(p + 0xA4) = 0.0f;
            p[0x91]++;
        }
        break;
    case 3:
        *(float *)(p + 0xA4) += 1.0f;
        if (*(float *)(p + 0xA4) > 90.0f) {
            fn_80005490(*(short *)(p + 0xD2));
            fn_80005378(2, 60, 40.0f);
            *(int *)(p + 0xD0) = fn_80005378(2, -1, 10.0f);
            *(unsigned int *)(actor + 0x8C) |= 6;
            *(unsigned int *)(player + 0x7A8) |= 0x20;
            *(unsigned int *)(player + 0x8C) &= ~0x2000U;
            fn_800F93A4(player, 0x30, 0, 1, 0);
            if (other) {
                fn_800FE8D8(other, 1, 1, 0, 0);
                *(float *)(other + 0x7AC) = 0.0f;
                *(float *)(other + 0x7B0) = 10.0f;
                *(float *)(other + 0x7B4) = 5.0f;
                *(short *)(other + 0x9C) = 60;
            }
            position[0] = 2334.0f;
            position[1] = -3900.0f;
            position[2] = 12516.0f;
            fn_8018F10C(0x82E6, position, 2.0f, actor[0x277], 6, 10, 1.0f);
            *(short *)(p + 0x9C) = 0;
            *(float *)(p + 0xA4) = 0.0f;
            p[0x91]++;
        }
        break;
    case 4:
        context = lbl_803381B0;
        *(float *)(context + 0x1B0C) += 0.050000001f;
        if (*(float *)(context + 0x1B0C) > 1.0f)
            *(float *)(context + 0x1B0C) = 1.0f;
        *(float *)(actor + 0x188) += 20.0f;
        if (*(float *)(actor + 0x188) > *(float *)(p + 0xB0) + 1000.0f)
            *(float *)(actor + 0x188) = *(float *)(p + 0xB0) + 1000.0f;
        *(float *)(player + 0x18C) = 16200.0f;
        *(float *)(player + 0x188) += 19.0f;
        if (*(float *)(player + 0x188) > -2920.0f)
            *(float *)(player + 0x188) = -2920.0f;
        *(float *)(p + 0xA4) += 1.0f;
        if (((int)*(float *)(p + 0xA4) & 10) == 0) {
            position[0] = 2334.0f;
            position[1] = -3900.0f;
            position[2] = 12516.0f;
            fn_8018F10C(0x82E6, position, 1.0f, actor[0x277], 6, 10, 1.0f);
        }
        if (++*(short *)(p + 0x9C) == 11 && object)
            fn_8019C7CC(object);
        if (*(float *)(p + 0xA4) > 100.0f) {
            *(int *)(p + 0x198) = fn_800E28FC(0x04000000, 0, 255, 20, 0);
            fn_8012A1C0(0);
            p[0x91] = 0;
            p[0x90]++;
            *(float *)(p + 0xA4) = 0.0f;
        }
        break;
    }
}

void fn_80149430(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_8012A200(int), fn_8012A4B0(void);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8012A0E4(int, int);
    extern void *fn_800F4A80(int, int);
    extern void fn_800A0400(void), fn_8012A368(int);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_80005078(float, float, float, float, float, float);
    extern void fn_80005490(short);
    extern int fn_80005378(int, int, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_8018F10C(int, void *, float, unsigned int, unsigned int, int, float);
    extern void fn_8018A744(void *, int), fn_800FE8C0(void *, int, int);
    extern void fn_8019C7CC(void *), fn_8018B180(unsigned int, int), fn_8019CF9C(void *);
    extern const float lbl_802082A4[], lbl_802082A8[], lbl_802082AC[], lbl_802082B0[];
    extern const float lbl_802082B4[], lbl_802082B8[], lbl_802082BC[], lbl_802082C0[];
    extern const float lbl_802082C4[], lbl_802082C8[], lbl_802082CC[], lbl_802082D0[];
    extern const float lbl_802082D4[], lbl_802082D8[], lbl_802082DC[], lbl_802082E0[];
    extern const float lbl_802082E4[], lbl_802082E8[], lbl_802082EC[], lbl_802082F0[];
    extern const float lbl_802082F4[], lbl_802082F8[], lbl_802082FC[], lbl_80208300[];
    extern const float lbl_80208304[], lbl_80208308[], lbl_8020830C[], lbl_80208310[], lbl_80208314[];
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(p + 0xDC);
    unsigned char *other = *(unsigned char **)(p + 0xE4);
    float copy[4], position[4], camera[4];
    float start, finish;
    int effect;

    if (lbl_803381B0[0xC8C] == 4) {
        start = 8005.0f;
        finish = 8500.0f;
        position[0] = 3309.0f;
        position[1] = 0.0f;
        position[2] = 5014.0f;
        camera[0] = 3257.0f;
        camera[1] = 120.0f;
        camera[2] = 4679.0f;
        effect = 0x8246;
    } else {
        start = 8316.0f;
        finish = 9225.0f;
        position[0] = 2536.0f;
        position[1] = 0.0f;
        position[2] = 4721.0f;
        camera[0] = 2533.0f;
        camera[1] = 120.0f;
        camera[2] = 4702.0f;
        effect = 0x82E6;
    }
    switch (p[0x91]) {
    case 0:
        if (!fn_8012A200(0)) break;
        if (lbl_803381B0[0xC8C] == 4 && !fn_8012A4B0()) break;
        if (!fn_800E2A20(*(unsigned int *)(p + 0x198))) break;
        fn_800E2A5C(*(int *)(p + 0x198));
        fn_800E28FC(0x14000000, 255, 0, 20, 0);
        if (lbl_803381B0[0xC8C] == 4) {
            unsigned char *object;
            fn_8012A0E4(0, 0);
            object = fn_800F4A80(0xD8, 1);
            if (object) *(unsigned int *)(object + 0x8C) &= ~4U;
            fn_800A0400();
            fn_8012A368(3);
        } else {
            fn_8012A0E4(0, 8);
        }
        fn_8018AB50(player, 0, 0.0f, start, 0.0f);
        {
            /* Keep the trailing arguments live while preparing the actor pointer. */
            unsigned char *argument = player;
            register unsigned int input6 asm("r6") = 1;
            register unsigned int input7 asm("r7") = 0;
            asm("" : "+r"(argument) : "r"(input6), "r"(input7));
            fn_800F93A4(argument, 0x30, 0, 1, 0);
        }
        *(unsigned int *)(player + 0x8C) &= ~0x3000U;
        *(float *)(player + 0x2E0) = 32000.0f;
        *(float *)(player + 0x2D4) = -32000.0f;
        *(float *)(player + 0x70) = 0.0f;
        *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x020C0000U;
        *(float *)(actor + 0x184) = 0.0f;
        *(float *)(actor + 0x188) = 0.0f;
        *(float *)(actor + 0x18C) = start;
        *(unsigned int *)(actor + 0x8C) &= ~6U;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(camera[0], camera[1], camera[2], -0.17f, 4.33f, 530.0f);
        *(float *)(p + 0xA4) = 0.0f;
        p[0x91]++;
        break;
    case 1:
        *(float *)(p + 0xA4) += 1.0f;
        if (*(float *)(p + 0xA4) > 50.0f) {
            *(float *)(player + 0x7EC) = 20.0f;
            *(unsigned int *)(player + 0x7A8) |= 0x20;
            {
                unsigned char *context = lbl_803381B0;
                *(unsigned int *)(context + 0xA80) &= ~0x02000000U;
                *(unsigned int *)(context + 0xA80) &= ~0x000C0000U;
            }
            *(unsigned int *)(actor + 0x8C) |= 6;
            fn_80005490(*(short *)(p + 0xD2));
            fn_80005378(2, 60, 40.0f);
            if (other) {
                fn_800FE8D8(other, 1, 1, 0, 0);
                *(unsigned int *)(other + 0x8C) |= 4;
                *(float *)(other + 0x7AC) = -5.0f;
                *(float *)(other + 0x7B0) = 10.0f;
                *(float *)(other + 0x7B4) = -2.0f;
                *(short *)(other + 0x9C) = 120;
            }
            copy[0] = position[0]; copy[1] = position[1]; copy[2] = position[2];
            fn_8018F10C(effect, copy, 2.0f, actor[0x277], 6, 10, 1.0f);
            p[0x91]++;
        }
        break;
    case 2:
        fn_800050EC(0, 0, 1);
        fn_80005078(*(float *)(player + 0x19C), *(float *)(player + 0x1A0), *(float *)(player + 0x1A4),
            *(float *)(lbl_803381B0 + 0x19E8), *(float *)(lbl_803381B0 + 0x19EC), *(float *)(lbl_803381B0 + 0x19F0));
        *(unsigned int *)(player + 0x8C) &= ~0x3000U;
        *(float *)(player + 0x188) += 19.0f;
        *(float *)(actor + 0x188) += 20.0f;
        if (*(float *)(actor + 0x188) > 1000.0f)
            *(float *)(actor + 0x188) = 1000.0f;
        *(float *)(p + 0xA4) += 1.0f;
        if (((int)*(float *)(p + 0xA4) & 10) == 0) {
            copy[0] = position[0]; copy[1] = position[1]; copy[2] = position[2];
            fn_8018F10C(effect, copy, 2.0f, actor[0x277], 6, 10, 1.0f);
        }
        if (*(float *)(actor + 0x188) >= 1000.0f) p[0x91]++;
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        fn_80005078(*(float *)(player + 0x19C), *(float *)(player + 0x1A0), *(float *)(player + 0x1A4),
            *(float *)(lbl_803381B0 + 0x19E8), *(float *)(lbl_803381B0 + 0x19EC), *(float *)(lbl_803381B0 + 0x19F0));
        *(unsigned int *)(player + 0x8C) &= ~0x3000U;
        *(float *)(player + 0x188) += 10.0f;
        *(float *)(player + 0x18C) += 10.0f;
        if (*(float *)(player + 0x18C) > finish) {
            fn_8018A744(event, 0);
            fn_800FE8C0(player, 1, 15);
            *(unsigned int *)(player + 0x8C) |= 0x3000;
            fn_8019C7CC(*(void **)(p + 0xDC));
            if (lbl_803381B0[0xC8C] == 4) {
                unsigned char *object = fn_800F4A80(0xD8, 1);
                if (object) *(unsigned int *)(object + 0x8C) |= 4;
                fn_8018B180(0x800, 1);
                *(unsigned int *)(lbl_803381B0 + 0x12C) |= 0x10000000;
            } else {
                fn_8018B180(1, 1);
                *(unsigned int *)(lbl_803381B0 + 0x118) |= 0x40;
            }
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_801499F8(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F4A14(int kind, int subtype);
    extern void fn_8019284C(unsigned char *actor, float *position);
    unsigned char *actor;
    float position[3];

    if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x00800000U) {
        actor = fn_800F4A14(0xC9, 0);
        if (actor) {
            position[0] = *(float *)(actor + 0x184) + 0.0f;
            position[1] = *(float *)(actor + 0x188) + 50.0f;
            position[2] = *(float *)(actor + 0x18C) + 0.0f;
            fn_8019284C(event, position);
        }
    } else {
        *(float *)((unsigned char *)event + 0xA4) = 0.0f;
    }
}

void fn_80149A94(void *event) {
    extern void (*lbl_8023FA48[])(void *);
    lbl_8023FA48[((unsigned char *)event)[0x90]](event);
}

void fn_80149ACC(void *event) {
    ((unsigned char *)event)[0x90] = 1;
}

void fn_80149AD8(void *event) {
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_8023F928[];
    extern unsigned char lbl_8023F868[];

    fn_8018D1FC(event, 24, lbl_8023F928, lbl_8023F868, 0);
}

extern void (*lbl_8023FAE8[])(unsigned char *);

void fn_80149B10(unsigned char *event) {
    lbl_8023FAE8[event[0x90]](event);
}

void fn_80149B48(unsigned char *event) {
    event[0x90] = 1;
}

void fn_80149B54(void *event) {
    extern unsigned char lbl_8023FADC[];
    extern unsigned char lbl_8023FAD4[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    fn_8018D1FC(event, 1, lbl_8023FADC, lbl_8023FAD4, 1);
}

void fn_80149B8C(void *event) {
    extern void (*lbl_8023FAF0[])(void *);
    lbl_8023FAF0[((unsigned char *)event)[0x90]](event);
}

void fn_80149BC4(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80208320[], lbl_80208324[], lbl_80208328[];
    extern const float lbl_8020832C[], lbl_80208330[], lbl_80208334[], lbl_80208338[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    unsigned char *bytes = event;
    unsigned char *object;
    float offset = lbl_80208320[0];

    if (*(int *)(lbl_803381B0 + 0x144) < 0)
        offset = lbl_80208324[0];
    object = fn_800F47C8(-1, 0x40047, 0x1C, 0, lbl_80208328[0], 1,
                         lbl_80208320[0], offset + lbl_80208320[0], lbl_8020832C[0], 0x1000202, 0);
    *(void **)(bytes + 0xD8) = object;
    if (object && *(int *)(lbl_803381B0 + 0x144) < 0)
        object[0x91] = 2;

    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x40000000U)
        offset = lbl_80208324[0];
    else
        offset = lbl_80208320[0];
    object = fn_800F47C8(-1, 0x40047, 0x23, 1, lbl_80208328[0], 15,
                         lbl_80208320[0], offset + lbl_80208324[0], lbl_80208330[0], 0x1000202, 0);
    *(void **)(bytes + 0xDC) = object;
    if (object && (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x40000000U))
        object[0x91] = 2;

    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x20000000U)
        offset = lbl_80208324[0];
    else
        offset = lbl_80208320[0];
    object = fn_800F47C8(-1, 0x40047, 0x1C, 2, lbl_80208328[0], 0x100,
                         lbl_80208320[0], offset + lbl_80208334[0], lbl_8020832C[0], 0x1000202, 0);
    *(void **)(bytes + 0xE0) = object;
    if (object && (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x20000000U))
        object[0x91] = 2;

    *(void **)(bytes + 0xE4) = fn_800F47C8(-1, 0x40047, 0x23, 3, lbl_80208328[0], 0x600,
                         lbl_80208320[0], lbl_80208338[0], lbl_80208330[0], 0x1000202, 0);
    bytes[0x90] = 1;
}

void fn_80149DF0(void *event)
{
    extern unsigned char *lbl_803381B0;
    struct ContextBits { unsigned char pad[0xAE8]; unsigned int bits[8]; };
    struct ContextBits *context = (struct ContextBits *)lbl_803381B0;
    unsigned char **actors = (unsigned char **)((unsigned char *)event + 0xD8);
    short i;
    for (i = 0; i < 4; i++) {
        unsigned char *actor = actors[i];
        int active = 0;
        if (actor && (actor[0x94] == 0x1C || actor[0x94] == 0x23)) {
            if (context->bits[actor[0x95] >> 5] & (0x80000000U >> (actor[0x95] & 31)))
                active = 1;
            if (context->bits[(actor[0x95] + 1) >> 5] & (0x80000000U >> ((actor[0x95] + 1) & 31)))
                active = 1;
            if (active)
                *(unsigned int *)(actor + 0x8C) |= 4;
            else
                *(unsigned int *)(actor + 0x8C) &= ~4U;
        }
    }
}

void fn_80149EA4(unsigned char *event) {
    extern void (*lbl_8023FAF8[])(unsigned char *);
    lbl_8023FAF8[event[0x90]](event);
}

void fn_80149EDC(unsigned char *event) {
    event[0x90] = 1;
}

void fn_80149EE8(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_80149FBC(void *event);
    extern void fn_8014A04C(void *event);
    extern void fn_8014A064(void *event);
    extern void fn_8018A744(void *event, int flag);
    unsigned char *bytes = event;

    switch (bytes[0x91]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x10000000) {
            bytes[0x91]++;
            fn_8018A344(0, 0);
        }
        break;
    case 1:
        fn_80149FBC(event);
        fn_8014A04C(event);
        fn_8014A064(event);
        break;
    case 2:
        fn_8018A744(event, 0);
        *(unsigned int *)(bytes + 0x8C) = 0;
        bytes[0x91]++;
        lbl_803381B0[0xC97] = 1;
        lbl_803381B0[0x159]++;
        break;
    }
}

void fn_80149FBC(void *event)
{
    extern int fn_800E28FC(int flags, unsigned int start, unsigned int end, unsigned int duration, unsigned int depth);
    unsigned char *bytes = event;

    switch (bytes[0xCE]) {
    case 0:
        fn_800E28FC(0x04000000, 0, 255, 123, 0);
        *(unsigned short *)(bytes + 0x9C) = 120;
        bytes[0xCE]++;
        break;
    case 1:
        if (--*(unsigned short *)(bytes + 0x9C) & 0x8000) {
            bytes[0x91]++;
        }
        break;
    }
}

void fn_8014A04C(unsigned char *event) {
    if (event[0xCD] == 0) {
        event[0xCD]++;
    }
}

void fn_8014A064(void *event) {
    unsigned char *bytes = event;
    if (bytes[0x92] == 0) {
        bytes[0x92]++;
    }
}

void fn_8014A07C(void *event) {
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *event);
    extern void (*lbl_8023FB00[])(void *event);

    if (*(unsigned int *)(lbl_803381B0 + 0x11C) & 0x08000000) {
        fn_8019CF9C(event);
    } else {
        lbl_8023FB00[((unsigned char *)event)[0x90]](event);
    }
}

void fn_8014A0CC(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);

    unsigned char *entity = lbl_802C6280;
    ((unsigned char *)event)[0x90] = 1;
    fn_8018A344(1, 0);
    fn_8009FEC0(31, 4, 6);
    fn_800F93A4(entity, 2, 0, 1, 5);
}

void fn_8014A134(void *event)
{
    struct Position { float x, y, z; };
    extern struct Position lbl_80208340;
    extern float lbl_8020834C[];
    extern unsigned char *lbl_803381B0;
    extern int fn_8018AC50(void *event, void *position, void *rotation);
    extern void fn_8014A240(void *event);
    extern void fn_8014A418(void *event);
    extern void fn_8014A4E4(void *event);
    extern void *fn_800F49B4(int id);
    extern void fn_8018A744(void *event, int flag);
    struct Position position = lbl_80208340;
    unsigned char *bytes = event;
    unsigned char *object;

    switch (bytes[0x91]) {
    case 0:
        bytes[0x91]++;
        break;
    case 1:
        if (fn_8018AC50(event, &position, 0)) {
            bytes[0x91] = 2;
        } else {
            fn_8014A240(event);
            fn_8014A418(event);
            fn_8014A4E4(event);
        }
        break;
    case 2:
        object = fn_800F49B4(31);
        if (object)
            *(float *)(object + 0x184) = lbl_8020834C[0];
        *(unsigned int *)(lbl_803381B0 + 0x11C) |= 0x08000000;
        fn_8018A744(event, 1);
        *(unsigned int *)(bytes + 0x8C) = 0;
        bytes[0x91]++;
        break;
    }
}

void fn_8014A240(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80208350[], lbl_80208354[], lbl_80208358[];
    extern const float lbl_8020835C[], lbl_80208360[], lbl_80208364[];
    extern const float lbl_80208368[], lbl_8020836C[], lbl_80208370[];
    extern void *fn_800F49B4(int id);
    extern int fn_800E28FC(int flags, unsigned int start, unsigned int end, unsigned int duration, unsigned int depth);
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    unsigned char *bytes = event;
    unsigned char *initial = lbl_803381B0;
    unsigned char *actor;

    *(unsigned int *)(initial + 0xA78) |= 0x08000000;
    *(float *)(initial + 0x1C00) = *(float *)(initial + 0x1BFC) = lbl_80208350[0];
    switch (bytes[0xCE]) {
    case 0:
        actor = fn_800F49B4(31);
        if (actor) {
            unsigned char *context;
            fn_800E28FC(0x14000000, 255, 0, 40, 0);
            fn_80003480();
            context = lbl_803381B0;
            *(float *)(context + 0x1AF4) += *(float *)(actor + 0x19C);
            *(float *)(context + 0x1AF8) += *(float *)(actor + 0x1A0) - lbl_80208354[0] + lbl_80208358[0];
            *(float *)(context + 0x1AFC) += *(float *)(actor + 0x1A4) + lbl_8020835C[0];
            *(float *)(context + 0x1B00) += *(float *)(actor + 0x19C);
            *(float *)(context + 0x1B04) += *(float *)(actor + 0x1A0) - lbl_80208354[0] + lbl_80208360[0];
            *(float *)(context + 0x1B08) += *(float *)(actor + 0x1A4) + lbl_80208360[0] + lbl_80208364[0];
            fn_800050EC(0, 0, 0);
            *(short *)(bytes + 0x9C) = 120;
            bytes[0xCE]++;
        }
        break;
    case 1: {
        unsigned char *context;
        fn_800050EC(0, 0, 1);
        context = lbl_803381B0;
        *(float *)(context + 0x1AF8) -= lbl_80208368[0];
        *(float *)(context + 0x1B04) -= lbl_8020836C[0];
        *(float *)(context + 0x1B08) -= lbl_80208370[0];
        if (--*(short *)(bytes + 0x9C) < 0) {
            bytes[0xCE]++;
            bytes[0x92]++;
        }
        break;
    }
    }
}

void fn_8014A418(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    extern void *fn_800F49B4(int id);
    unsigned char *bytes = event;
    unsigned char *entity = lbl_802C6280;

    switch (bytes[0xCD]) {
    case 0:
        fn_800F93A4(entity, 2, 0, 1, 5);
        bytes[0xCD]++;
        break;
    case 1:
        break;
    case 2:
        *(float *)(entity + 0x18C) += 4.5;
        fn_800F49B4(31);
        if (*(float *)(entity + 0x18C) > 2150.0f) {
            bytes[0xCD]++;
            bytes[0x91]++;
        }
        break;
    }
}

void fn_8014A4E4(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_80208384[], lbl_80208388[], lbl_8020838C[];
    extern int fn_80129D10(int channel, int sound);
    extern void *fn_800F49B4(int id);
    unsigned char *bytes = event;
    unsigned char *entity = lbl_802C6280;
    unsigned char *actor;

    switch (bytes[0x92]) {
    case 0:
        break;
    case 1:
        fn_80129D10(1, 7);
        bytes[0x92]++;
    case 2:
        actor = fn_800F49B4(31);
        if (actor) {
            *(float *)(actor + 0x184) += lbl_80208384[0];
            if (*(float *)(actor + 0x184) > lbl_80208388[0]) {
                bytes[0x92]++;
                bytes[0xCD]++;
            }
        }
        break;
    case 3:
        fn_80129D10(1, 8);
        bytes[0x92]++;
    case 4:
        actor = fn_800F49B4(31);
        if (actor && *(float *)(entity + 0x18C) > *(float *)(actor + 0x18C)) {
            *(float *)(actor + 0x184) -= lbl_80208384[0];
            if (*(float *)(actor + 0x184) < lbl_8020838C[0]) {
                *(float *)(actor + 0x184) = lbl_8020838C[0];
                bytes[0x92]++;
            }
        }
        break;
    }
}

void fn_8014A620(void *event) {
    extern void (*lbl_8023FCE0[3])(void *);
    lbl_8023FCE0[((unsigned char *)event)[0x90]](event);
}

void fn_8014A658(void *event)
{
    extern float lbl_80208390[], lbl_80208394[], lbl_80208398[], lbl_8020839C[];
    extern float lbl_802083A0[], lbl_802083A4[], lbl_802083A8[], lbl_802083AC[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    unsigned char *bytes = event;
    unsigned char *object;

    object = fn_800F47C8(-1, 0x40007, 0xCD, 0, lbl_80208390[0], 1,
                        lbl_80208394[0], lbl_80208398[0], lbl_8020839C[0], 0x202, 0);
    if (object)
        *(void **)(bytes + 0xD8) = object;

    object = fn_8009F4E8(-1, 0x1016B707, 0x98, 3, lbl_802083A0[0], 255,
                        lbl_802083A4[0], lbl_802083A8[0], lbl_802083AC[0], 0x1004202, 255, 0);
    if (object) {
        *(void **)(bytes + 0xE0) = object;
        *(float *)(object + 0xA8) = 108.86198f;
    }
    bytes[0x90] = 1;
}

void fn_8014A73C(void *event) {
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8019CF9C(void *event);
    extern unsigned char *lbl_803381B0;

    fn_8018A744(event, 0);
    fn_8019CF9C(event);
    *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x00080000;
}

void fn_8014A784(void *event)
{
    struct Position { float x, y, z; };
    struct PoolEntry {
        unsigned char pad0[0x8C];
        unsigned int flags;
        unsigned char pad90[0x718];
        unsigned int flags2;
        unsigned char pad7ac[0xC];
        unsigned short kind;
        unsigned char pad7ba[0xE];
    };
    struct PoolContext {
        unsigned char pad0[0xC];
        struct PoolEntry *entries;
        unsigned char pad10[0x30];
        int count;
        unsigned char pad44[0xA2C];
        unsigned int flags;
    };
    extern const struct Position lbl_802083B4, lbl_802083C0;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_8023FCBC[], lbl_8023FC80[], lbl_8023FC98[], lbl_8023FC68[];
    extern unsigned char lbl_8023FCB0[], lbl_8023FC78[];
    extern const float lbl_802083CC[], lbl_802083D0[], lbl_802083D4[], lbl_802083D8[];
    extern const float lbl_802083DC[], lbl_802083E0[], lbl_802083E4[], lbl_802083E8[];
    extern const float lbl_802083EC[], lbl_802083F0[], lbl_802083F4[], lbl_802083F8[];
    extern const float lbl_802083FC[], lbl_80208400[], lbl_80208404[], lbl_80208408[];
    extern const float lbl_8020840C[], lbl_80208410[], lbl_80208414[];
    extern void fn_8018D1FC(void *, int, void *, void *, int);
    extern void *fn_8009F844(int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_80129D10(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(int);
    extern void fn_800E2A5C(int);
    extern int fn_80005378(int, int, float);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern float fn_8019D704(void);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = event;
    struct Position rotation = lbl_802083B4;
    struct Position position = lbl_802083C0;
    unsigned char *initial = *(unsigned char **)(bytes + 0xE0);
    unsigned char *player = lbl_802C6280;
    unsigned char *object;

    switch (bytes[0x91]) {
    case 0:
        if ((*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x08000010U) &&
            (*(unsigned int *)(initial + 0x90) & 0xFF00FF00U) == 0x02000400U)
            bytes[0x91]++;
        break;
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x08000000U) {
            if (*(signed char *)(lbl_803381B0 + 0xF1) > 1) {
                fn_8018D1FC(event, 2, lbl_8023FCBC, lbl_8023FC80, 0);
                if (*(short *)(bytes + 0x1A2) > 7) {
                    void *second;
                    object = fn_8009F844(0);
                    second = fn_8009F844(0x4C);
                    if (!object && !second) {
                        *(void **)(bytes + 0xD4) = object;
                        bytes[0x91]++;
                    }
                }
            } else {
                fn_8018D1FC(event, 2, lbl_8023FC98, lbl_8023FC68, 0);
                if (*(short *)(bytes + 0x1A2) > 7) {
                    object = fn_8009F844(0);
                    if (!object) {
                        *(void **)(bytes + 0xD4) = object;
                        bytes[0x91]++;
                    }
                }
            }
        }
        break;
    case 2:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x08000000U) {
            fn_8018D1FC(event, 1, lbl_8023FCB0, lbl_8023FC78, 0);
            if (*(short *)(bytes + 0x1A4) > 1 && !fn_8009F844(8)) {
                *(void **)(bytes + 0xDC) = fn_8009F3C4(-1, 0x6B707, 0xAB, 0, lbl_802083CC[0], 1,
                    lbl_802083CC[0], lbl_802083D0[0], lbl_802083D4[0], 0x100201, 255, 0);
                if (*(void **)(bytes + 0xDC)) {
                    fn_80129D10(0, 0x5E);
                    object = *(unsigned char **)(bytes + 0xDC);
                    *(struct Position *)(object + 0x7AC) = position;
                    *(struct Position *)(object + 0x7B8) = rotation;
                    *(float *)(object + 0xA4) = lbl_802083D8[0];
                    *(short *)(object + 0x9C) = 7;
                    *(short *)(object + 0x9E) = -1;
                    *(unsigned int *)(object + 0x8C) &= ~0x700U;
                    *(float *)(object + 0x7EC) = lbl_802083DC[0];
                    *(unsigned int *)(object + 0x7A8) &= ~1U;
                    *(float *)(object + 0x184) = lbl_802083E0[0];
                    *(float *)(object + 0x9E8) = lbl_802083E4[0];
                    object[0x91] = 2;
                    fn_80129D10(0, 0x5E);
                    bytes[0x91]++;
                }
            }
        }
        break;
    case 3:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000U) &&
            (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x01000000U))
            bytes[0x91]++;
        break;
    case 4: {
        struct PoolEntry *entry;
        if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000U)
            break;
        fn_80129D10(1, 0x1F);
        fn_8018A344(1, 0);
        ((struct PoolContext *)lbl_803381B0)->flags |= 8;
        for (entry = ((struct PoolContext *)lbl_803381B0)->entries;
             entry < ((struct PoolContext *)lbl_803381B0)->entries + ((struct PoolContext *)lbl_803381B0)->count;
             entry++) {
            if ((entry->flags & 3) == 3 &&
                entry->kind == 0x2ED) {
                entry->flags &= ~4U;
                entry->flags2 &= ~2U;
            }
        }
        *(unsigned int *)(lbl_803381B0 + 0xA70) |= 8;
        *(float *)(player + 0x188) = lbl_802083D0[0];
        if (*(float *)(player + 0x18C) >= lbl_802083E8[0])
            *(float *)(player + 0x18C) = lbl_802083E8[0];
        *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC0000;
        *(int *)(bytes + 0x198) = fn_800E28FC(0x04000000, 0, 255, 10, 0);
        bytes[0x91]++;
        break;
    }
    case 5:
        if (fn_800E2A20(*(int *)(bytes + 0x198))) {
            fn_800E2A5C(*(int *)(bytes + 0x198));
            fn_800E28FC(0x14000000, 255, 0, 10, 0);
            fn_80005378(2, 200, lbl_802083EC[0]);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_802083F0[0], lbl_802083F4[0], lbl_802083F8[0],
                lbl_802083FC[0], lbl_80208400[0], lbl_80208404[0]);
            fn_80129D10(1, 0x20);
            bytes[0x91]++;
        }
        break;
    case 6: {
        unsigned char *actor = *(unsigned char **)(bytes + 0xD8);
        position = *(struct Position *)(actor + 0x184);
        position.x -= lbl_80208408[0];
        position.y = lbl_802083D0[0];
        object = *(unsigned char **)(bytes + 0xDC);
        position.z += fn_8019D704() * lbl_8020840C[0];
        rotation.y = lbl_802083CC[0];
        fn_800067D0(0, 0x80000, &position, &rotation, 0, &position, 0, 0);
        fn_800C513C(0x128, 1, &position);
        *(float *)(actor + 0x184) -= lbl_80208410[0];
        *(float *)(object + 0x7C4) -= lbl_80208410[0];
        if (*(float *)(actor + 0x184) <= lbl_80208414[0]) {
            bytes[0x91]++;
            *(int *)(bytes + 0x198) = fn_800E28FC(0x04000000, 0, 255, 10, 0);
        }
        break;
    }
    case 7: {
        struct PoolEntry *entry;
        if (fn_800E2A20(*(int *)(bytes + 0x198))) {
            for (entry = ((struct PoolContext *)lbl_803381B0)->entries;
                 entry < ((struct PoolContext *)lbl_803381B0)->entries + ((struct PoolContext *)lbl_803381B0)->count;
                 entry++) {
                if ((entry->flags & 3) == 3 &&
                    entry->kind == 0x2ED) {
                    entry->flags |= 4;
                    entry->flags2 |= 2;
                }
            }
            fn_800E28FC(0x14000000, 255, 0, 10, 0);
            fn_800E2A5C(*(int *)(bytes + 0x198));
            fn_800FE8C0(event, 2, 0);
        }
        break;
    }
    }
}

void fn_8014AE24(void *event) {
    extern void (*lbl_8023FCEC[3])(void *);
    lbl_8023FCEC[((unsigned char *)event)[0x90]](event);
}

void fn_8014AE5C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern int fn_80129D10(int channel, int sound);
    extern void fn_800FE8C0(void *event, int state, int substate);
    unsigned char *bytes = event;

    switch (bytes[0x91]) {
    case 0:
        if ((*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x30000000) == 0x30000000)
            bytes[0x91]++;
        break;
    case 1:
        fn_8018A344(1, 3);
        fn_8009FEC0(0x30, 3, 6);
        fn_8009FEC0(0x31, 3, 6);
        fn_8009FEC0(0x9C, 3, 6);
        fn_8009FEC0(0x9D, 3, 6);
        fn_8009FEC0(0x1C, 4, 6);
        *(int *)(bytes + 0x1C0) = fn_80129D10(1, 0x24);
        fn_800FE8C0(event, 1, 0);
        break;
    }
}

void fn_8014AF40(void *event) {
    extern int fn_8012A0C4(unsigned short group, int sound);
    extern int fn_801208B0(int handle);
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8019CF9C(void *event);

    if (fn_8012A0C4(1, 0x24) != 0) {
        fn_801208B0(*(int *)((unsigned char *)event + 0x1C0));
    }
    *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x00040000;
    fn_8018A744(event, 0);
    fn_8019CF9C(event);
}

void fn_8014AFA8(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_8018AC50(void *event, void *position, void *rotation);
    extern void *fn_800F4A14(int kind, int subtype);
    extern void fn_800D75D4(int group);
    extern void fn_800FE8C0(void *event, int state, int substate);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_8009F8A4(int kind, int subtype);
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    extern const float lbl_80208418[], lbl_8020841C[], lbl_80208420[], lbl_80208424[];
    extern const float lbl_80208428[], lbl_8020842C[], lbl_80208430[], lbl_80208434[];
    extern const float lbl_80208438[], lbl_8020843C[];
    unsigned char *bytes = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    unsigned char *object;

    if (fn_8018AC50(event, 0, 0)) {
        object = fn_800F4A14(0x1C, 0);
        if (object) {
            actor = *(unsigned char **)(object + 0x818);
            object[0x92] = 2;
            actor[0x91] = 1;
            actor = *(unsigned char **)(object + 0x81C);
            actor[0x91] = 2;
            fn_800D75D4(13);
            fn_800FE8C0(event, 2, 0);
        }
        return;
    }

    switch (bytes[0x91]) {
    case 0:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_80208418[0], lbl_8020841C[0], lbl_80208420[0],
                    lbl_80208424[0], lbl_80208428[0], lbl_8020842C[0]);
        actor = fn_8009F8A4(0x30, 0);
        if (actor) {
            fn_800D75D4(13);
            *(unsigned int *)(actor + 0x790) |= 0x40000;
            bytes[0x91]++;
        }
        break;
    case 1:
        object = fn_800F4A14(0x1C, 0);
        if (object && object[0x90] == 1 && object[0x92] > 1) {
            *(float *)(bytes + 0xA4) = lbl_80208430[0];
            bytes[0x91]++;
        }
        break;
    case 2:
        *(float *)(bytes + 0xA4) -= lbl_80208434[0];
        if (*(float *)(bytes + 0xA4) < lbl_80208438[0])
            bytes[0x91]++;
        break;
    case 3:
        fn_800FE8C0(event, 2, 0);
        break;
    }

    switch (bytes[0x92]) {
    case 0:
        if (*(float *)(player + 0x2D4) != *(float *)(player + 0x188)) {
            fn_800F93A4(player, 5, 0, 0, 10);
        } else {
            fn_800F93A4(player, 0, 0, 1, 15);
        }
        bytes[0x92]++;
        break;
    case 1:
        *(float *)(player + 0x7EC) += lbl_8020843C[0];
        if (*(float *)(player + 0x2D4) == *(float *)(player + 0x188)) {
            fn_800F93A4(player, 0, 0, 1, 10);
            bytes[0x92]++;
        }
        break;
    }
}

void fn_8014B210(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8023FCF8[])(void *event);
    extern void fn_8019CF9C(void *event);

    lbl_8023FCF8[((unsigned char *)event)[0x90]](event);
    if (*(int *)(lbl_803381B0 + 0x144) < 0) {
        fn_8019CF9C(event);
    }
}

void fn_8014B26C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80208440[], lbl_80208444[], lbl_80208448[], lbl_8020844C[];
    extern const float lbl_80208450[], lbl_80208454[], lbl_80208458[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8014B8EC(unsigned char *);
    extern int fn_80129D10(int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    unsigned char *bytes = event;
    unsigned char *first;
    unsigned char *second;

    switch (bytes[0x91]) {
    case 0:
        if (!*(void **)(bytes + 0xDC))
            *(void **)(bytes + 0xDC) = fn_800F47C8(-1, 0x40007, 0x2F, 0, lbl_80208440[0], 0,
                lbl_80208444[0], lbl_80208448[0], lbl_8020844C[0], 0x202, 0);
        if (!*(void **)(bytes + 0xE0))
            *(void **)(bytes + 0xE0) = fn_8009F3C4(-1, 0x2B747, 0x3B, 0, 0.0f, 255,
                0.0f, lbl_80208450[0], 0.0f, 0x202, 255, 0);
        if (!*(void **)(bytes + 0xE4))
            *(void **)(bytes + 0xE4) = fn_8009F3C4(-1, 0x2B747, 0x3B, 0, 0.0f, 255,
                0.0f, lbl_80208450[0], 0.0f, 0x202, 255, 0);
        if (!*(void **)(bytes + 0xDC))
            break;
        first = *(unsigned char **)(bytes + 0xE0);
        if (!first)
            break;
        second = *(unsigned char **)(bytes + 0xE4);
        if (!second)
            break;
        fn_800EA618(first + 0x250, *(void **)(bytes + 0xDC), 0);
        fn_800EA618(second + 0x250, *(void **)(bytes + 0xDC), 0);
        *(unsigned int *)(first + 0x7A8) |= 0x30;
        *(unsigned int *)(second + 0x7A8) |= 0x30;
        **(unsigned int **)(first + 0x304) &= ~0x04000000U;
        **(unsigned int **)(second + 0x304) &= ~0x04000000U;
        *(float *)(first + 0x68) = lbl_80208454[0];
        *(float *)(second + 0x68) = lbl_80208458[0];
        *(unsigned int *)(first + 0x8C) |= 0x2000;
        *(unsigned int *)(second + 0x8C) |= 0x2000;
        fn_800FE8C0(first, 6, 0);
        fn_800FE8C0(second, 6, 0);
        bytes[0x91]++;
        break;
    case 1:
        fn_8014B8EC(*(unsigned char **)(bytes + 0xE0));
        fn_8014B8EC(*(unsigned char **)(bytes + 0xE4));
        if (*(unsigned int *)(lbl_803381B0 + 0xAA8) & 0x04000000) {
            fn_80129D10(1, 0x21);
            fn_8018A344(1, 3);
            fn_8009FEC0(0x3B, 3, 6);
            fn_8009FEC0(0x92, 3, 6);
            fn_8009FEC0(0x88, 3, 6);
            fn_8009FEC0(0x30, 3, 6);
            fn_8009FEC0(0x31, 3, 6);
            fn_8009FEC0(0x9C, 3, 6);
            fn_8009FEC0(0x9D, 3, 6);
            fn_8009FEC0(0x7D, 3, 6);
            fn_8009FEC0(0x1C, 4, 6);
            bytes[0x90] = 1;
            bytes[0x91] = 0;
        }
        break;
    }
}

void fn_8014B54C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8014B8EC(unsigned char *actor);
    extern void fn_8019CF9C(void *event);
    unsigned char *bytes = event;
    unsigned char *first = *(unsigned char **)(bytes + 0xE0);
    unsigned char *second = *(unsigned char **)(bytes + 0xE4);

    switch (bytes[0x91]) {
    case 0:
        **(unsigned int **)(first + 0x304) |= 0x04000000;
        **(unsigned int **)(second + 0x304) |= 0x04000000;
        fn_8018A744(event, 1);
        bytes[0x91]++;
        break;
    case 1:
        fn_8014B8EC(first);
        fn_8014B8EC(*(unsigned char **)(bytes + 0xE4));
        if ((*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x30000000) == 0x30000000)
            bytes[0x91]++;
        break;
    case 2:
        fn_8019CF9C(event);
        break;
    }
}

void fn_8014B610(void *event)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F8A4(int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80005378(int, int, float);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8014B8EC(unsigned char *);
    extern void fn_8019CF9C(void *);
    extern const float lbl_8020845C[], lbl_80208460[], lbl_80208464[], lbl_80208468[], lbl_8020846C[], lbl_80208470[];
    extern const float lbl_80208474[], lbl_80208478[], lbl_8020847C[];
    extern const float lbl_80208480[], lbl_80208484[], lbl_80208488[], lbl_8020848C[], lbl_80208490[], lbl_80208494[];
    extern const float lbl_80208498[], lbl_8020849C[], lbl_802084A0[];
    unsigned char *bytes = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(bytes + 0xD8);

    switch (bytes[0x91]) {
    case 0:
        *(void **)(bytes + 0xD8) = fn_8009F8A4(0x92, 0);
        if (*(void **)(bytes + 0xD8))
            bytes[0x91]++;
        break;
    case 1:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_8020845C[0], lbl_80208460[0], lbl_80208464[0], lbl_80208468[0], lbl_8020846C[0], lbl_80208470[0]);
        *(Vector *)(actor + 0x7AC) = *(Vector *)(actor + 0x184);
        bytes[0x91]++;
        break;
    case 2:
        *(float *)(actor + 0x188) += lbl_80208474[0];
        if (*(float *)(actor + 0x188) > lbl_80208478[0]) {
            bytes[0x91]++;
            fn_80005378(2, 10, lbl_8020847C[0]);
        }
        break;
    case 3:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_80208480[0], lbl_80208484[0], lbl_80208488[0], lbl_8020848C[0], lbl_80208490[0], lbl_80208494[0]);
        fn_80005378(2, 120, lbl_8020847C[0]);
        bytes[0x91]++;
        break;
    case 4:
        *(float *)(*(unsigned char **)(bytes + 0xE0) + 0x64) -= lbl_80208498[0];
        *(float *)(*(unsigned char **)(bytes + 0xE4) + 0x64) -= lbl_80208498[0];
        if (*(float *)(*(unsigned char **)(bytes + 0xE0) + 0x64) < lbl_8020849C[0]) {
            *(float *)(*(unsigned char **)(bytes + 0xE0) + 0x64) = lbl_8020849C[0];
            *(float *)(*(unsigned char **)(bytes + 0xE4) + 0x64) = lbl_8020849C[0];
            bytes[0x91]++;
        }
        break;
    case 5:
        bytes[0x91] = 6;
        break;
    case 6:
        fn_800FE8C0(event, 2, 0);
        break;
    }
    switch (bytes[0x92]) {
    case 0:
        if (*(float *)(player + 0x2D4) != *(float *)(player + 0x188))
            fn_800F93A4(player, 5, 0, 0, 10);
        else
            fn_800F93A4(player, 0, 0, 1, 15);
        bytes[0x92]++;
        break;
    case 1:
        *(float *)(player + 0x7EC) += lbl_802084A0[0];
        if (*(float *)(player + 0x2D4) == *(float *)(player + 0x188)) {
            fn_800F93A4(player, 0, 0, 0, 10);
            bytes[0x92]++;
        }
        break;
    }
    fn_8014B8EC(*(unsigned char **)(bytes + 0xE0));
    fn_8014B8EC(*(unsigned char **)(bytes + 0xE4));
    if ((*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x30000000) == 0x30000000)
        fn_8019CF9C(event);
}

void fn_8014B8EC(unsigned char *actor) {
    extern unsigned char *lbl_803381B0;
    float value = *(float *)(lbl_803381B0 + 0x52484) * 1.8f;
    unsigned int flags8C = *(unsigned int *)(actor + 0x8C) | 0x2000;
    unsigned int flags7A8 = *(unsigned int *)(actor + 0x7A8) & ~1U;
    *(unsigned int *)(actor + 0x7A8) = flags7A8;
    *(float *)(actor + 0x7EC) = value;
    *(unsigned int *)(actor + 0x8C) = flags8C;
    actor[0x796] = 0;
    actor[0x2C0] = 0;
    actor[0x830] = 0;
}

void fn_8014B934(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *event);
    extern void (*lbl_8023FD04[])(void *event);

    lbl_8023FD04[((unsigned char *)event)[0x90]](event);
    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x40000000) {
        fn_8019CF9C(event);
    }
}

void fn_8014B990(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_802084A8[], lbl_802084AC[], lbl_802084B0[], lbl_802084B4[];
    extern float lbl_802084B8[], lbl_802084BC[], lbl_802084C0[], lbl_802084C4[];
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *event, int state, int substate);
    unsigned char *bytes = event;
    unsigned char *actor;

    switch (bytes[0x91]) {
    case 0:
        actor = fn_8009F4E8(-1, 0x1016B707, 0x32, 4, lbl_802084A8[0], 255,
                            lbl_802084AC[0], lbl_802084B0[0], lbl_802084B4[0], 0x1004202, 255, 0);
        if (actor) {
            if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x40000000)
                actor[0x95] = 3;
            *(float *)(actor + 0xA8) = lbl_802084B8[0];
            *(void **)(bytes + 0xD8) = actor;
        }
        bytes[0x91]++;
        break;
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x80) {
            *(void **)(bytes + 0xDC) = fn_8009F3C4(-1, 0x1016B707, 0x5C, 2, lbl_802084BC[0], 2,
                                lbl_802084C0[0], lbl_802084B4[0], lbl_802084C4[0], 0x1000202, 255, 0);
            fn_800FE8C0(event, 1, 0);
        }
        break;
    }
}

extern void fn_8018A744(void *event, int flag);
extern void fn_8019CF9C(void *event);

void fn_8014BACC(void *event) {
    fn_8018A744(event, 0);
    fn_8019CF9C(event);
}

void fn_8014BB04(void *event)
{
    struct Table3 { unsigned int words[33]; };
    struct Table2 { unsigned int words[22]; };
    struct Condition { unsigned int words[3]; };
    struct Entry { int count; void *table; };
    extern const struct Table3 lbl_802084C8, lbl_80208558;
    extern const struct Table2 lbl_802085E8;
    extern const struct Condition lbl_8020854C, lbl_802085DC, lbl_80208640;
    extern unsigned char *lbl_803381B0;
    extern void fn_8018B180(unsigned int, int);
    extern void fn_8018D1FC(void *, int, void *, void *, int);
    extern void *fn_8009F844(int);
    struct Table3 table1 = lbl_802084C8;
    struct Entry entry1 = {3, &table1};
    struct Condition condition1 = lbl_8020854C;
    struct Table3 table2 = lbl_80208558;
    struct Entry entry2 = {3, &table2};
    struct Condition condition2 = lbl_802085DC;
    struct Table2 table3 = lbl_802085E8;
    struct Entry entry3 = {2, &table3};
    struct Condition condition3 = lbl_80208640;
    unsigned char *bytes = event;
    unsigned char *first = *(unsigned char **)(bytes + 0xD8);
    unsigned char *second = *(unsigned char **)(bytes + 0xDC);

    switch (bytes[0x91]) {
    case 0:
        if ((*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x02000000) &&
            (*(unsigned int *)(first + 0x90) & 0xFF00FF00U) == 0x02000400) {
            *(unsigned int *)(second + 0xA14) |= 0x40000000;
            fn_8018B180(2, 1);
            bytes[0x91]++;
        }
        break;
    case 1:
        fn_8018D1FC(event, 1, &condition1, &entry1, 0);
        if (*(short *)(bytes + 0x1A0) > 9 && !fn_8009F844(0)) {
            *(unsigned int *)(bytes + 0xD4) &= 0x7FFFFFFFU;
            bytes[0x91]++;
        }
        break;
    case 2:
        fn_8018D1FC(event, 1, &condition2, &entry2, 0);
        if (*(short *)(bytes + 0x1A2) > 3 && !fn_8009F844(0)) {
            *(unsigned int *)(bytes + 0xD4) &= 0x7FFFFFFFU;
            fn_8018D1FC(event, 1, &condition3, &entry3, 0);
            bytes[0x91]++;
        }
        break;
    case 3:
        if (!fn_8009F844(8))
            bytes[0x91]++;
        break;
    }
}

struct EntityLookupRecord;

void fn_8014BE5C(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern struct EntityLookupRecord *findActiveEntityById(int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129D10(int, int);
    extern int fn_80005378(int, int, float);
    extern const float lbl_8020864C[], lbl_80208650[], lbl_80208654[], lbl_80208658[];
    extern const float lbl_8020865C[], lbl_80208660[], lbl_80208664[], lbl_80208668[];
    extern const float lbl_8020866C[], lbl_80208670[], lbl_80208674[], lbl_80208678[];
    extern const float lbl_8020867C[], lbl_80208680[], lbl_80208684[], lbl_80208688[];
    extern const float lbl_8020868C[], lbl_80208690[];
    unsigned char *bytes = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(bytes + 0xD8);
    unsigned char *object;
    int kind;

    switch (bytes[0x90]) {
    case 0:
        if (!actor) {
            *(void **)(bytes + 0xD8) = fn_8009F3C4(-1, 0x1016B707, 0x33, 0,
                lbl_8020864C[0], 1, lbl_80208650[0], lbl_80208654[0],
                lbl_80208658[0], 0x1000202, 255, 0);
            if (!*(void **)(bytes + 0xD8))
                break;
        }
        object = (unsigned char *)findActiveEntityById(0x2DE);
        if (object)
            *(unsigned int *)(object + 0x8C) |= 4;
        object = (unsigned char *)findActiveEntityById(0x2C4);
        if (object)
            *(unsigned int *)(object + 0x8C) &= ~4U;
        bytes[0x90]++;
        break;
    case 1:
        if (actor[0x90] == 2)
            *(int *)(bytes + 0x204) = 1;
        if (*(int *)(bytes + 0x204) == 1) {
            if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) {
                fn_8019CF9C(event);
                return;
            }
            fn_8018A344(1, 3);
            fn_8009FEC0(0x33, 3, 6);
            fn_8009FEC0(0x32, 3, 6);
            fn_8009FEC0(0xE7, 4, 6);
            fn_8009FEC0(0x2B, 4, 6);
            fn_8009FEC0(0x2A, 4, 6);
            fn_8009FEC0(0x77, 4, 6);
            fn_8009FEC0(3, 4, 6);
            fn_8009FEC0(7, 4, 6);
            fn_8009FEC0(9, 4, 6);
            if (*(signed char *)(lbl_803381B0 + 0x160) == 7)
                kind = 7;
            else if (*(signed char *)(lbl_803381B0 + 0x160) == 8)
                kind = 3;
            else
                kind = 9;
            actor = fn_800F47C8(-1, 7, kind, 0, 0.0f, 255,
                0.0f, lbl_80208660[0], 0.0f, 0x202, player[0x794]);
            if (actor) {
                fn_800EA618(actor + 0x250, player, 1);
                *(void **)(bytes + 0xDC) = actor;
            }
            bytes[0x90]++;
        }
        break;
    case 2:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_80208664[0], lbl_80208668[0], lbl_8020866C[0],
            lbl_80208670[0], lbl_80208674[0], lbl_80208678[0]);
        if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x00080000) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02000000;
            *(float *)(bytes + 0xA4) = lbl_8020867C[0];
            fn_800F93A4(player, 0x30, 0, 0x80000001, 0);
        } else {
            *(float *)(bytes + 0xA4) = lbl_8020867C[0];
        }
        bytes[0x90]++;
        break;
    case 3:
        *(float *)(bytes + 0xA4) -= lbl_80208680[0];
        if (*(float *)(bytes + 0xA4) < lbl_8020865C[0]) {
            fn_800FE8C0(actor, 3, 0);
            fn_80129D10(1, 6);
            if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x00080000)
                *(float *)(bytes + 0xA4) = lbl_80208684[0];
            else
                *(float *)(bytes + 0xA4) = lbl_80208688[0];
            fn_80005378(2, 30, lbl_8020868C[0]);
            bytes[0x90]++;
        }
        break;
    case 4:
        *(float *)(bytes + 0xA4) -= lbl_80208680[0];
        if (*(float *)(bytes + 0xA4) < lbl_8020865C[0]) {
            if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x00080000) {
                *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x02000000U;
                *(float *)(player + 0x7EC) = lbl_80208690[0];
                bytes[0x90]++;
            } else {
                bytes[0x90] = 8;
            }
        }
        break;
    case 5:
        if (*(float *)(player + 0x64) > lbl_80208668[0])
            *(float *)(lbl_803381B0 + 0x1AF8) = *(float *)(player + 0x64);
        if (*(float *)(player + 0x7EC) < lbl_8020865C[0])
            bytes[0x90] = 8;
        break;
    case 8:
        fn_8018A744(event, 1);
        fn_800FE8C0(player, 1, 15);
        fn_8019CF9C(event);
        break;
    }
    if (actor)
        actor[0x277] = 0x80;
}

void fn_8014C2A8(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129D10(int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80005378(int, int, float);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    extern const float lbl_80208694[], lbl_80208698[], lbl_8020869C[], lbl_802086A0[];
    extern const float lbl_802086A4[], lbl_802086A8[], lbl_802086AC[], lbl_802086B0[], lbl_802086B4[];
    extern const float lbl_802086B8[], lbl_802086BC[], lbl_802086C0[], lbl_802086C4[], lbl_802086C8[], lbl_802086CC[];
    unsigned char *bytes = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(bytes + 0xD8);
    unsigned char *animation;

    switch (bytes[0x90]) {
    case 0:
        if (!actor) {
            *(void **)(bytes + 0xD8) = fn_8009F3C4(-1, 0x1016B707, 0x34, 0x80,
                        lbl_80208694[0], 1, lbl_80208698[0], lbl_8020869C[0],
                        lbl_802086A0[0], 0x1000202, 255, 0);
            if (!*(void **)(bytes + 0xD8))
                break;
        }
        bytes[0x90]++;
        break;
    case 1:
        fn_800FE8C0(actor, 1, 0);
        animation = actor + 0x5E8;
        if (animation) {
            animation = *(unsigned char **)(animation + 0xC0);
            if (animation && (*(unsigned int *)(animation + 0x5C) & 1)) {
                fn_80129D10(1, 6);
                fn_8018A344(1, 3);
                fn_8009FEC0(0x34, 3, 6);
                fn_8009FEC0(0x32, 3, 6);
                fn_8009FEC0(0x2B, 4, 6);
                fn_8009FEC0(0x2A, 4, 6);
                fn_8009FEC0(0x77, 4, 6);
                bytes[0x90]++;
            }
        }
        break;
    case 2:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_802086A4[0], *(float *)(player + 0x64),
                    lbl_802086A8[0], lbl_802086AC[0], lbl_802086B0[0], lbl_802086B4[0]);
        *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02000000;
        fn_800F93A4(player, 0x35, 0, 0x80000000, 0);
        *(float *)(bytes + 0xA4) = lbl_802086B8[0];
        bytes[0x90]++;
        break;
    case 3:
        *(float *)(bytes + 0xA4) -= lbl_802086BC[0];
        if (*(float *)(bytes + 0xA4) < lbl_802086C0[0]) {
            fn_80005378(2, 30, lbl_802086C4[0]);
            fn_800FE8C0(actor, 3, 0);
            *(float *)(bytes + 0xA4) = lbl_80208698[0];
            bytes[0x90]++;
        }
        break;
    case 4:
        *(float *)(bytes + 0xA4) -= lbl_802086BC[0];
        if (*(float *)(bytes + 0xA4) < lbl_802086C0[0]) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x02000000U;
            bytes[0x90]++;
        }
        break;
    case 5:
        if (*(float *)(player + 0x64) > *(float *)(player + 0x2D4) + lbl_802086C8[0])
            *(float *)(lbl_803381B0 + 0x1AF8) = *(float *)(player + 0x64);
        if (*(float *)(player + 0x64) == *(float *)(player + 0x2D4))
            bytes[0x90]++;
        break;
    case 6:
        do {
            fn_80129D10(0, 0x96);
            fn_80129D10(0, 0x97);
        } while (0);
        fn_800F93A4(player, 0x36, 0, 0x80000000, 5);
        fn_80005378(2, 30, lbl_802086C4[0]);
        *(float *)(bytes + 0xA4) = lbl_802086CC[0];
        bytes[0x90]++;
        break;
    case 7:
        *(float *)(bytes + 0xA4) -= lbl_802086BC[0];
        if (*(float *)(bytes + 0xA4) < lbl_802086C0[0])
            bytes[0x90] = 8;
        break;
    case 8:
        fn_8018A744(event, 1);
        fn_8019CF9C(event);
        break;
    }
}

void fn_8014C634(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F8A4(int, int);
    extern void fn_8014CF18(float *, int, float, float, float);
    unsigned char *bytes = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor;
    float position[3];

    if (*(unsigned int *)(context + 0xAF0) & 0x00800000) {
        fn_8019CF9C(event);
    } else switch (bytes[0x90]) {
    case 0:
        if (*(unsigned int *)(context + 0xAB0) & 0x00200000) {
            actor = fn_8009F3C4(-1, 0x50160007, 0x9A, 1, 0.0f, 8,
                4.0f, 5173.0f, 2829.0f, 0x01000202, 255, 0);
            if (actor)
                *(short *)(actor + 0xA2) = 10;
            *(void **)(bytes + 0xE0) = fn_800F47C8(-1, 0x40040003, 0xC4, 0, 0.0f, 8,
                4.0f, 5173.0f, 2829.0f, 0x01000202, 0);
            actor = fn_8009F3C4(-1, 0x50160007, 0x9B, 0, 0.0f, 8,
                0.0f, 4600.0f, 2425.0f, 0x01000202, 255, 0);
            if (actor)
                *(short *)(actor + 0xA2) = 8;
            *(void **)(bytes + 0xD8) = fn_800F47C8(-1, 0x40040003, 0xC3, 0, 0.0f, 8,
                0.0f, 4600.0f, 2425.0f, 0x01000202, 0);
            actor = fn_8009F3C4(-1, 0x50160007, 0x9B, 0, 0.0f, 8,
                0.0f, 4600.0f, 3475.0f, 0x01000202, 255, 0);
            if (actor)
                *(short *)(actor + 0xA2) = 9;
            *(void **)(bytes + 0xDC) = fn_800F47C8(-1, 0x40040003, 0xC3, 0, 0.0f, 8,
                0.0f, 4600.0f, 3475.0f, 0x01000202, 0);
            actor = fn_8009F3C4(-1, 0x50160007, 0x9B, 0, 0.0f, 8,
                0.0f, 5200.0f, 4075.0f, 0x01000202, 255, 0);
            if (actor)
                *(short *)(actor + 0xA2) = 11;
            *(void **)(bytes + 0xE4) = fn_800F47C8(-1, 0x40040003, 0xC3, 0, 0.0f, 8,
                0.0f, 5200.0f, 4075.0f, 0x01000202, 0);
            *(float *)(bytes + 0xA4) = 0.0f;
            *(float *)(bytes + 0xA8) = 0.0f;
            *(float *)(bytes + 0xAC) = 0.0f;
            bytes[0x90]++;
        }
        break;
    case 1:
        if (*(unsigned int *)(context + 0xA90) & 0x00800000)
            *(unsigned int *)(*(unsigned char **)(bytes + 0xD8) + 0x8C) |= 4;
        if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x00400000)
            *(unsigned int *)(*(unsigned char **)(bytes + 0xDC) + 0x8C) |= 4;
        if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x00200000)
            *(unsigned int *)(*(unsigned char **)(bytes + 0xE0) + 0x8C) |= 4;
        if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x00100000)
            *(unsigned int *)(*(unsigned char **)(bytes + 0xE4) + 0x8C) |= 4;
        if ((*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x01000000) &&
            !(*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x00800000) && !fn_8009F8A4(0x7E, 0)) {
            *(float *)(bytes + 0xA4) = 0.0f;
            position[0] = 0.0f;
            position[1] = 5810.0f;
            position[2] = 2216.0f;
            fn_8014CF18(position, 0, 0.0f, 0.0f, 0.0f);
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x00800000) && !fn_8009F8A4(0x7E, 0)) {
            *(float *)(bytes + 0xA8) = 0.0f;
            position[0] = 330.0f;
            position[1] = 4700.0f;
            position[2] = 3070.0f;
            fn_8014CF18(position, 0, 3.1415927f, 20.0f, 7.0f);
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x00400000) && !fn_8009F8A4(0x7E, 2)) {
            *(float *)(bytes + 0xAC) = 0.0f;
            position[0] = 730.0f;
            position[1] = 5300.0f;
            position[2] = 3670.0f;
            fn_8014CF18(position, 2, 0.0f, 20.0f, -15.0f);
        }
        break;
    }
}

void fn_8014CAD4(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80189E50(int index, float *position);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_800A0094(int kind, unsigned int mask);
    extern int fn_80005378(int, int, float);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    unsigned char *bytes = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor;
    short i;

    if (*(unsigned int *)(context + 0xAF0) & 0x00800000) {
        fn_8019CF9C(event);
    } else switch (bytes[0x90]) {
    case 0:
        if (!(*(unsigned int *)(context + 0xA70) & 0x08000000)) {
            if (*(unsigned int *)(context + 0xAB0) & 0x00800000) {
                *(float *)(context + 0x1BA8) = 80.0f;
                *(float *)(context + 0x1BB4) = 80.0f;
                *(float *)(context + 0x1BBC) = 0.14f;
                *(float *)(context + 0x1BC8) = 130.0f;
            } else {
                *(float *)(context + 0x1BA8) = 0.0f;
                *(float *)(context + 0x1BB4) = 0.0f;
                *(float *)(context + 0x1BBC) = 0.0f;
                *(float *)(context + 0x1BC8) = 0.0f;
            }
        }
        for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x38); i++) {
            actor = *(unsigned char **)(lbl_803381B0 + 4) + i * 0x1270;
            if ((*(unsigned int *)(actor + 0x8C) & 1) && actor[0x94] == 0x7E && actor[0x90] == 2) {
                if (fn_80189E50(0x17, (float *)(actor + 0x19C))) {
                    *(float *)(actor + 0xB0) = 0.0f;
                    break;
                }
            }
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x00200000) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x99, 4, 6);
            fn_8009FEC0(0xC3, 4, 6);
            fn_8009FEC0(0xC4, 4, 6);
            fn_8009FEC0(0x9A, 3, 6);
            fn_8009FEC0(0x9B, 3, 6);
            fn_800A0094(0x2ED, 6);
            fn_800A0094(0x2EE, 6);
            fn_800A0094(0x2EF, 6);
            fn_800A0094(0x2F0, 6);
            fn_80005378(2, 20, 20.0f);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1244.0f, 5170.0f, 778.0f, 0.81f, 5.24f, 740.0f);
            *(float *)(bytes + 0xA4) = 0.0f;
            bytes[0x90]++;
        }
        break;
    case 1:
        *(float *)(bytes + 0xA4) += 1.0f;
        if (*(float *)(bytes + 0xA4) >= 90.0f) {
            fn_8018A744(event, 0);
            bytes[0x90]++;
            fn_8009F3C4(-1, 0x10140007, 0x86, 0, 0.0f, 8, 0.0f, 5850.0f, 3150.0f, 0x01000202, 255, 0);
            fn_8009F3C4(-1, 0x10140007, 0x86, 1, 0.0f, 8, 0.0f, 5850.0f, 3450.0f, 0x01000202, 255, 0);
            fn_8009F3C4(-1, 0x10140007, 0x86, 0, 0.0f, 8, 0.0f, 5850.0f, 3750.0f, 0x01000202, 255, 0);
        }
        break;
    }
}

void fn_8014CE20(void *event)
{
    struct Descriptor { unsigned int words[11]; };
    struct Condition { unsigned int words[3]; };
    struct EventEntry { int count; void *descriptor; };
    extern struct Descriptor lbl_80208768;
    extern struct Condition lbl_80208794;
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *event);
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    struct Descriptor descriptor = lbl_80208768;
    struct EventEntry entry = {1, &descriptor};
    volatile struct Condition condition = lbl_80208794;

    if (*(unsigned int *)(lbl_803381B0 + 0xAF0) & 0x00800000) {
        fn_8019CF9C(event);
    } else {
        fn_8018D1FC(event, 1, (void *)&condition, &entry, 0);
    }
}

void fn_8014CF18(float *position, int variant, float angle, float speed, float scale)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *actor;
    float value, threshold;
    unsigned int flags;

    actor = fn_8009F3C4(-1, 0x6B707, 0x7E, variant, angle, 8,
                       position[0], position[1], position[2], 0x202, 255, 0);
    if (!actor)
        return;
    fn_800FE8D8(actor, 1, 1, 1, 0);
    value = -32000.0f;
    threshold = 1.5707963705062866f;
    *(float *)(actor + 0x2D4) = value;
    *(unsigned int *)(actor + 0x7E8) = 0x80000100;
    if (*(float *)(actor + 0x70) <= threshold)
        *(unsigned int *)(actor + 0x7E8) = 0x82000100;
    else
        *(unsigned int *)(actor + 0x7E8) = 0x81000100;
    actor[0x7D1] = 1;
    *(float *)(actor + 0x7EC) = speed;
    *(float *)(actor + 0x7F0) = 0.0f;
    flags = *(unsigned int *)(actor + 0x7A8);
    flags |= 0x10;
    flags &= ~1U;
    *(unsigned int *)(actor + 0x7A8) = flags;
    *(float *)(actor + 0x268) = scale;
}

void fn_8014D014(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018B180(unsigned int mask, int enabled);
    extern void fn_800F46B0(int kind, int matching);

    unsigned char *bytes = event;
    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x10000000) {
        fn_8019CF9C(event);
    } else if (bytes[0x90] == 0) {
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x00100000) {
            fn_8009F65C(1);
            fn_8018B180(0x100, 1);
            fn_800F46B0(0xCD, 1);
            bytes[0x90]++;
        }
    }
}

void fn_8014D098(void *event)
{
    struct Table3 { unsigned int words[33]; };
    struct Table1 { unsigned int words[11]; };
    struct Table2 { unsigned int words[22]; };
    struct Condition { unsigned int words[3]; };
    struct Conditions2 { struct Condition items[2]; };
    struct Entry { int count; void *table; };
    extern const struct Table3 lbl_802087AC[], lbl_8020883C[];
    extern const struct Table1 lbl_802088CC[];
    extern const struct Table2 lbl_802088F8[];
    extern const struct Condition lbl_80208830[], lbl_802088C0[];
    extern const struct Conditions2 lbl_80208950[];
    extern const float lbl_80208968[], lbl_8020896C[], lbl_80208970[], lbl_80208974[];
    extern unsigned char *lbl_803381B0;
    extern void fn_8018D1FC(void *, int, void *, void *, int);
    extern void *fn_8009F844(int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    struct Table3 table1 = lbl_802087AC[0];
    struct Entry entry1 = {3, &table1};
    struct Condition condition1 = lbl_80208830[0];
    struct Table3 table2 = lbl_8020883C[0];
    struct Entry entry2 = {3, &table2};
    struct Condition condition2 = lbl_802088C0[0];
    struct Table1 table3 = lbl_802088CC[0];
    struct Table2 table4 = lbl_802088F8[0];
    struct Entry entries[2] = {{1, &table3}, {2, &table4}};
    struct Conditions2 conditions = lbl_80208950[0];
    unsigned char *bytes = event;
    unsigned char *actor;
    void *player;
    int count;
    int kind;

    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x10000000U) {
        fn_8019CF9C(event);
    } else {
        switch (bytes[0x90]) {
        case 0:
            if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x00100000U) {
                *(unsigned int *)(lbl_803381B0 + 0xAF0) &= ~0x00200000U;
                actor = fn_8009F3C4(-1, 0x1016B707, 0x5C, 2,
                    lbl_80208968[0], 10, lbl_8020896C[0], lbl_80208970[0],
                    lbl_80208974[0], 0x01000202U, 255, 0);
                if (actor)
                    *(unsigned int *)(actor + 0xA14) |= 0x40000000U;
                bytes[0x90]++;
            }
            break;
        case 1:
            fn_8018D1FC(event, 1, &condition1, &entry1, 0);
            if (*(short *)(bytes + 0x1A0) > 9 && !fn_8009F844(0)) {
                *(unsigned int *)(bytes + 0xD4) &= 0x7FFFFFFFU;
                bytes[0x90]++;
            }
            break;
        case 2:
            fn_8018D1FC(event, 1, &condition2, &entry2, 0);
            if (*(short *)(bytes + 0x1A2) > 3 && !fn_8009F844(0)) {
                *(unsigned int *)(bytes + 0xD4) &= 0x7FFFFFFFU;
                bytes[0x90]++;
            }
            break;
        case 3:
            if (*(signed char *)(lbl_803381B0 + 0xF1) > 1) {
                count = 2;
                kind = 11;
            } else {
                count = 1;
                kind = 76;
            }
            fn_8018D1FC(event, 2, &conditions, entries, 0);
            if (*(short *)(bytes + 0x1A4) >= count) {
                actor = fn_8009F844(kind);
                player = fn_8009F844(0);
                if (!actor && player)
                    bytes[0x90]++;
            }
            break;
        }
    }
}

void fn_8014D544(void *event)
{
    typedef struct { float x, y, z; } Vector;
    struct ActorHeight { unsigned char pad[0x188]; float height; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char *lbl_80338248;
    extern unsigned char lbl_802C6280[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800A0094(int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80005378(int, int, float);
    extern int fn_80129D10(int, int);
    extern void fn_8019D768(float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor1 = *(unsigned char **)(bytes + 0xD8);
    unsigned char *actor2 = *(unsigned char **)(bytes + 0xDC);

    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x10000000U) {
        fn_8019CF9C(event);
    } else {
        switch (bytes[0x90]) {
        case 0:
            *(void **)(bytes + 0xD8) = fn_800F47C8(-1, 0x40007, 0x21, 0,
                0.0f, 9, 175.0f, 7480.0f, 3600.0f, 0x1000202, 0);
            actor2 = fn_8009F3C4(-1, 0x10160007, 0x92, 1,
                0.0f, 9, 0.0f, 6970.0f, 3250.0f, 0x1000202, 255, 0);
            *(void **)(bytes + 0xDC) = actor2;
            *(float *)(bytes + 0xB0) = ((struct ActorHeight *)actor2)->height;
            if (actor2)
                *(float *)(actor2 + 0x190) = 3.1415927f;
            bytes[0x90]++;
            break;
        case 1:
            if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x08000000U) {
                unsigned char *linked;
                fn_8018A344(3, 3);
                fn_8009FEC0(0x86, 3, 4);
                fn_8009FEC0(0x21, 4, 6);
                fn_8009FEC0(0xB6, 4, 6);
                fn_8009FEC0(0x92, 3, 6);
                fn_8009FEC0(0x98, 3, 6);
                fn_800A0094(0x22D, 6);
                fn_800A0094(0x296, 6);
                linked = *(unsigned char **)(actor2 + 0x304);
                if (linked)
                    *(unsigned int *)linked &= ~0x04000000U;
                *(unsigned int *)(actor2 + 0x8C) &= ~0x20000U;
                fn_800050EC(0, 0, 0);
                fn_80004FF8(1227.0f, 6999.0f, 1246.0f, -0.2f, 4.78f, 310.0f);
                fn_80005378(2, 20, 20.0f);
                fn_80129D10(1, 26);
                *(float *)(bytes + 0xA4) = 0.0f;
                bytes[0x90]++;
            }
            break;
        case 2: {
            Vector position = *(Vector *)(player + 0x19C);
            Vector copy;
            unsigned char *effect;
            unsigned char *context;
            position.y += 100.0f;
            effect = lbl_80338248;
            *(unsigned int *)effect |= 1;
            copy = position;
            fn_8019D768((float *)&copy, (float *)(effect + 4));
            context = lbl_803381B0;
            *(unsigned int *)(context + 0xA98) |= 0x100;
            ((struct ActorHeight *)actor2)->height -= 1.0f;
            if (((struct ActorHeight *)actor2)->height < 6895.0f) {
                ((struct ActorHeight *)actor2)->height = 6895.0f;
                *(unsigned int *)lbl_80338248 &= ~1U;
                *(unsigned int *)(context + 0xA98) &= ~0x100U;
                *(unsigned int *)(context + 0xA80) |= 0xC0000U;
                fn_800050EC(0, 0, 0);
                fn_80004FF8(1191.0f, 7249.0f, 1572.0f, 0.39f, 3.87f, 660.0f);
                fn_800FE8C0(actor1, 1, 1);
                bytes[0x90]++;
            }
            break;
        }
        case 3:
            if ((*(unsigned int *)(actor1 + 0x90) & 0xFFFF0000U) == 0x01000000U) {
                bytes[0x90]++;
                *(float *)(bytes + 0xA4) = 0.0f;
            }
            break;
        case 4:
            *(float *)(bytes + 0xA4) += 1.0f;
            if (*(float *)(bytes + 0xA4) >= 30.0f) {
                fn_8018A744(event, 0);
                fn_8019CF9C(event);
                if (*(signed char *)(lbl_803381B0 + 0xF1) > 1) {
                    fn_8009F3C4(-1, 0x10140007, 0x86, 0, 0.0f, 9,
                        0.0f, 8150.0f, 2790.0f, 0x1000202, 255, 0);
                    fn_8009F3C4(-1, 0x10140007, 0x86, 1, 0.0f, 9,
                        0.0f, 8150.0f, 3070.0f, 0x1000202, 255, 0);
                    fn_8009F3C4(-1, 0x10140007, 0x86, 0, 0.0f, 9,
                        0.0f, 8150.0f, 3340.0f, 0x1000202, 255, 0);
                    fn_8009F3C4(-1, 0x10140007, 0x86, 1, 0.0f, 9,
                        0.0f, 8150.0f, 3860.0f, 0x1000202, 255, 0);
                }
                fn_800F47C8(-1, 0x40007, 0xCD, 0, 0.0f, 9,
                    400.0f, 7720.0f, 2500.0f, 0x1000202, 0);
            }
            break;
        }
    }
}

void fn_8014DAA8(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F49B4(int);
    extern void *fn_8009F844(int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800A0094(int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80005378(int, int, float);
    extern int fn_80129D10(int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_8018F640(void *, int, int, int, int, float, float, float);
    extern void fn_800EA618(void *, void *, int);
    extern int fn_8019D630(void);
    unsigned char *bytes = event;
    unsigned char *actor1 = fn_800F49B4(0x21);
    unsigned char *actor2 = fn_800F49B4(0xCD);
    unsigned char *actor3 = fn_8009F844(0xAB);

    switch (bytes[0x90]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x10000000U) {
            fn_800F47C8(-1, 0x40007, 0xCD, 0, 0.0f, 9,
                0.0f, 7720.0f, 2500.0f, 0x1000202, 0);
            fn_8019CF9C(event);
        } else if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x80000U) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x86, 3, 4);
            fn_8009FEC0(0x21, 4, 6);
            fn_8009FEC0(0xB6, 4, 6);
            fn_8009FEC0(0xCD, 4, 6);
            fn_8009FEC0(0x92, 3, 6);
            fn_8009FEC0(0x98, 3, 6);
            fn_800A0094(0x22D, 6);
            fn_800A0094(0x296, 6);
            fn_800050EC(0, 0, 1);
            fn_80004FF8(1180.0f, 7696.0f, 496.0f, 0.01f, 5.52f, 590.0f);
            *(float *)(bytes + 0xA4) = 0.0f;
            bytes[0x90]++;
        }
        break;
    case 1:
        *(float *)(bytes + 0xA4) += 1.0f;
        if (*(float *)(bytes + 0xA4) >= 30.0f) {
            *(float *)(bytes + 0xA4) = 0.0f;
            fn_80129D10(1, 29);
            bytes[0x90]++;
        }
        break;
    case 2:
        *(float *)(actor2 + 0x184) -= 10.0f;
        if (*(float *)(actor2 + 0x184) <= 0.0f) {
            *(float *)(actor2 + 0x184) = 0.0f;
            fn_80005378(2, 20, 20.0f);
            fn_80129D10(1, 30);
            *(float *)(bytes + 0xA4) = 0.0f;
            bytes[0x90]++;
        }
        break;
    case 3:
        *(float *)(bytes + 0xA4) += 1.0f;
        if (*(float *)(bytes + 0xA4) >= 30.0f) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1191.0f, 7249.0f, 1572.0f, 0.39f, 3.87f, 660.0f);
            fn_800FE8C0(actor1, 1, 2);
            bytes[0x90]++;
        }
        break;
    case 4:
        if ((*(unsigned int *)(actor1 + 0x90) & 0xFFFF0000U) == 0x01000000U) {
            bytes[0x90]++;
            *(float *)(bytes + 0xA4) = 0.0f;
        }
        break;
    case 5:
        *(float *)(bytes + 0xA4) += 1.0f;
        if (*(float *)(bytes + 0xA4) >= 30.0f)
            bytes[0x90]++;
        break;
    case 6:
        if (fn_8018F640(event, -1, 255, 0, 1, 7496.0f, 2930.0f, 0.0f)) {
            bytes[0x91] = 0;
            bytes[0x90]++;
        }
        break;
    case 7:
        if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x04000000U) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x86, 3, 4);
            fn_8009FEC0(0x21, 4, 6);
            fn_8009FEC0(0xB6, 4, 6);
            fn_8009FEC0(0xCD, 4, 6);
            fn_800A0094(0x22D, 6);
            fn_800A0094(0x296, 6);
            if (actor3) {
                fn_800EA618(actor3 + 0x250, actor2, -1);
                *(unsigned int *)(actor3 + 0x8C) &= ~0x40000U;
                *(float *)(actor3 + 0x7C4) = 0.0f;
                *(float *)(actor3 + 0x7C8) = -80.0f;
                *(float *)(actor3 + 0x7CC) = 65.0f;
            }
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1180.0f, 7696.0f, 496.0f, 0.01f, 5.52f, 590.0f);
            *(float *)(bytes + 0xA4) = 0.0f;
            bytes[0x90]++;
        }
        break;
    case 8:
        *(float *)(actor3 + 0x7CC) -= 1.5f;
        if (*(float *)(actor3 + 0x7CC) <= 15.0f) {
            *(float *)(actor3 + 0x7CC) = 15.0f;
            fn_80005378(2, 20, 20.0f);
            fn_80129D10(1, 31);
            *(float *)(bytes + 0xA4) = 0.0f;
            bytes[0x90]++;
        }
        break;
    case 9:
        if (*(float *)(bytes + 0xA4) >= 20.0f && !((int)*(float *)(bytes + 0xA4) & 2)) {
            signed char random = (signed char)fn_8019D630();
            random %= 2;
            *(float *)(actor3 + 0x64) = random + -80.0f;
        }
        *(float *)(bytes + 0xA4) += 1.0f;
        if (*(float *)(bytes + 0xA4) >= 30.0f) {
            *(float *)(actor3 + 0x60) = 0.0f;
            *(float *)(actor3 + 0x64) = -80.0f;
            *(float *)(actor3 + 0x68) = 15.0f;
            fn_80129D10(1, 29);
            bytes[0x90]++;
        }
        break;
    case 10:
        *(float *)(actor2 + 0x184) += 10.0f;
        if (*(float *)(actor2 + 0x184) >= 400.0f) {
            *(float *)(actor2 + 0x184) = 400.0f;
            *(float *)(bytes + 0xA4) = 0.0f;
            fn_80005378(2, 20, 20.0f);
            fn_80129D10(1, 30);
            bytes[0x90]++;
        }
        break;
    case 11:
        *(float *)(bytes + 0xA4) += 1.0f;
        if (*(float *)(bytes + 0xA4) >= 30.0f) {
            fn_8018A744(event, 0);
            bytes[0x90]++;
        }
        break;
    }
}

void fn_8014E15C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern void fn_8018E5C4(int, int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern int fn_80005378(int, int, float);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_8018F10C(int, void *, float, unsigned int, unsigned int, int, float);
    unsigned char *bytes = event;
    unsigned char *actor;
    float position[3];
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    signed char random;

    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x10000000U) {
        *(void **)(bytes + 0xD8) = fn_800F47C8(-1, 0x40040007, 0xC2, 0,
            0.0f, 9, 0.0f, 6874.0f, 2703.0f, 0x01000202, 0);
        fn_8019CF9C(event);
    } else {
        switch (bytes[0x90]) {
        case 0: {
            unsigned char *spawned_actor;
            spawned_actor = fn_8009F3C4(-1, 0x50160007, 0x99, 2,
                0.0f, 9, 0.0f, 6874.0f, 2703.0f, 0x01000202, 255, 0);
            if (spawned_actor)
                *(short *)(spawned_actor + 0xA2) = 6;
            *(void **)(bytes + 0xD8) = fn_800F47C8(-1, 0x40040003, 0xC2, 0,
                0.0f, 9, 0.0f, 6874.0f, 2703.0f, 0x01000202, 0);
            *(float *)(bytes + 0xA4) = 0.0f;
            bytes[0x90]++;
            break;
        }
        case 1:
            if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x40) {
                *(float *)(bytes + 0xA4) += delta;
                if ((int)*(float *)(bytes + 0xA4) % 5 == 0) {
                    position[0] = 1245.0f;
                    position[1] = 6901.0f;
                    position[2] = fn_8019D704() * 50.0f + 698.0f;
                    actor = fn_800C513C(0x129, 0, position);
                    if (actor) {
                        fn_800C52FC(actor, 0, 0xF8, 12, 0.96f, 0, 2.0f, 0.04f, 0.0f);
                        *(float *)(actor + 0x5C) = 4.0f;
                        random = fn_8019D630();
                        random %= 10;
                        *(float *)(actor + 0x58) = random / 10.0f;
                        random = fn_8019D630();
                        random %= 10;
                        *(float *)(actor + 0x60) = random / 10.0f;
                    }
                }
                fn_8018E5C4(2, 26, 1);
            }
            if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x02000000) {
                *(unsigned int *)(*(unsigned char **)(bytes + 0xD8) + 0x8C) |= 4;
                fn_8018A344(3, 3);
                fn_8009FEC0(0x99, 4, 6);
                fn_8009FEC0(0xC2, 4, 6);
                fn_80005378(2, 20, 20.0f);
                fn_800050EC(0, 0, 0);
                fn_80004FF8(1245.0f, 6788.0f, 669.0f,
                    0.64f, 5.1f, 770.0f);
                *(float *)(bytes + 0xA4) = 0.0f;
                bytes[0x90]++;
            }
            break;
        case 2:
            if (*(float *)(bytes + 0xA4) <= 10.0f &&
                (((int)*(float *)(bytes + 0xA4) & 5) == 0)) {
                position[0] = 1245.0f;
                position[1] = 6901.0f;
                position[2] = 711.0f;
                fn_8018F10C(0x8254, position, 3.0f, 0xB0, 4, 15, 10.0f);
                position[0] = 1245.0f;
                position[1] = 6901.0f;
                position[2] = 711.0f;
                fn_8018F10C(0x8254, position, 2.5f, 0xB0, 5, 10, 8.0f);
                position[0] = 1245.0f;
                position[1] = 6901.0f;
                position[2] = 711.0f;
                fn_8018F10C(0x8254, position, 1.5f, 0xB0, 3, 20, 12.0f);
            }
            *(float *)(bytes + 0xA4) += 1.0f;
            if (*(float *)(bytes + 0xA4) >= 60.0f) {
                fn_8018A744(event, 0);
                bytes[0x90]++;
            }
            break;
        }
    }
}

void fn_8014E644(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *event);
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    struct Spawn { unsigned int words[11]; };
    struct Condition { unsigned int words[3]; };
    extern const struct Spawn lbl_80208ADC;
    extern const struct Condition lbl_80208B08;
    struct Spawn spawn = lbl_80208ADC;
    struct { int count; void *data; } entry = {1, &spawn};
    struct Condition condition = lbl_80208B08;

    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x10000000)
        fn_8019CF9C(event);
    else
        fn_8018D1FC(event, 1, &condition, &entry, 0);
}

void fn_8014E73C(void *event) {
    extern void (*lbl_80240AB4[])(void *);
    lbl_80240AB4[((unsigned char *)event)[0x90]](event);
}

void fn_8014E774(void *event) {
    ((unsigned char *)event)[0x90] = 1;
}

void fn_8014E780(void *event) {
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_80240988[];
    extern unsigned char lbl_802408C0[];

    fn_8018D1FC(event, 25, lbl_80240988, lbl_802408C0, 0);
}

void fn_8014E7B8(void *event) {
    extern void (*lbl_80240B4C[])(void *);
    lbl_80240B4C[((unsigned char *)event)[0x90]](event);
}

void fn_8014E7F0(void *event) {
    extern void fn_8018CA28(void *event, int index, void *conditions, void *events, int flag);
    extern unsigned char lbl_80240B10[];
    extern unsigned char lbl_80240AE8[];

    fn_8018CA28(event, 0, lbl_80240B10, lbl_80240AE8, 1);
    ((unsigned char *)event)[0x90] = 1;
}

void fn_8014E83C(void *event) {
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_80240B10[];
    extern unsigned char lbl_80240AE8[];

    fn_8018D1FC(event, 1, lbl_80240B10, lbl_80240AE8, 1);
}

void fn_8014E874(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_80240B54[])(void *event);

    lbl_80240B54[((unsigned char *)event)[0x90]](event);
    if (*(unsigned int *)(lbl_803381B0 + 0x11C) & 0x4000) {
        fn_8019CF9C(event);
    }
}

void fn_8014E8D0(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80208B18[], lbl_80208B1C[], lbl_80208B20[];
    extern float lbl_80208B24[], lbl_80208B28[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    unsigned char *object;
    float offset = lbl_80208B18[0];

    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x8000) {
        offset = lbl_80208B1C[0];
    }
    object = fn_800F47C8(-1, 0x40007, 0x23, 0, lbl_80208B24[0], 255,
                         lbl_80208B18[0], offset + lbl_80208B20[0],
                         lbl_80208B28[0], 0x202, 0);
    if (object && (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x8000)) {
        object[0x91] = 2;
    }
    ((unsigned char *)event)[0x90] = 1;
}

void fn_8014E984(void *event) {
}

void fn_8014E988(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80208B30[];
    extern float lbl_802C640C[4];
    extern void (*lbl_80240B5C[3])(void *event);

    if (*(unsigned int *)(lbl_803381B0 + 0x11C) & 0x8000) {
        lbl_802C640C[0] = lbl_80208B30[0];
        fn_8019CF9C(event);
    } else {
        lbl_80240B5C[((unsigned char *)event)[0x90]](event);
    }
}

void fn_8014E9E8(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_80208B34[], lbl_80208B38[], lbl_80208B3C[], lbl_80208B40[];
    extern const float lbl_80208B44[], lbl_80208B48[];
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8019CAC0(void *);
    extern int fn_80120964(void);
    extern void fn_8018B180(unsigned int, int);
    extern int fn_8012A0C4(unsigned short, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    unsigned char *bytes = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = 0;
    unsigned char **objects;
    short i;
    unsigned char *context;

    switch (bytes[0x91]) {
    case 0:
        actor = fn_8009F3C4(-1, 0x6B707, 1, 0, lbl_80208B34[0], 255,
                            lbl_80208B38[0], lbl_80208B3C[0], lbl_80208B40[0],
                            0x300201, 255, 0);
        if (!actor)
            break;
        fn_800FE8C0(actor, 6, 0);
        context = lbl_803381B0;
        *(float *)(actor + 0x184) = lbl_80208B44[0];
        *(float *)(actor + 0x18C) = lbl_80208B48[0];
        *(unsigned int *)(actor + 0x7A8) &= ~1U;
        objects = (unsigned char **)(context + 0x4E124);
        *(unsigned int *)(*(unsigned char **)(context + 0x4E120) + 0x10) &= ~4U;
        for (i = 0; i <= 20; i++) {
            *(unsigned int *)(objects[i] + 0x10) &= ~4U;
        }
        if (*(void **)(player + 0x1038))
            fn_8019CAC0(*(void **)(player + 0x1038));
        *(void **)(player + 0x1038) = 0;
        if (*(void **)(player + 0x103C))
            fn_8019CAC0(*(void **)(player + 0x103C));
        *(void **)(player + 0x103C) = 0;
        *(void **)(player + 0xFA8) = 0;
        *(void **)(bytes + 0xD8) = actor;
        bytes[0x91]++;
        break;
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x20000000) {
            fn_80120964();
            fn_8018A344(1, 0);
            fn_8018B180(1, 1);
            bytes[0x90] = 1;
            bytes[0x91] = 0;
            break;
        }
        actor = *(unsigned char **)(bytes + 0xD8);
        if (actor[0x90] != 6)
            fn_800FE8C0(actor, 6, 0);
        if (!fn_8012A0C4((unsigned short)*(signed char *)(actor + 0x795), 23)) {
            fn_80129E1C(actor, 23, 0);
            fn_800E348C(actor, 20, 0, 0, 10);
        }
        break;
    }
}

void fn_8014EBE0(void *event)
{
    struct Position { float x, y, z; };
    extern const struct Position lbl_80208B4C;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80208B58[], lbl_80208B5C[], lbl_80208B60[];
    extern const float lbl_80208B64[], lbl_80208B68[];
    extern void fn_8012A1C0(int channel);
    extern int fn_8012A200(int channel);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F49B4(int id);
    extern void fn_8019C7CC(void *object);
    extern void fn_800A3118(void *actor);
    extern void fn_800FE8C0(void *actor, int state, int substate);
    extern void fn_8018B500(int id, int mode, int enabled);
    extern void fn_8018B180(unsigned int mask, int enabled);
    extern void fn_8012A0E4(int channel, int sound);
    unsigned char *bytes = event;
    struct Position position = lbl_80208B4C;
    unsigned char *actor = *(unsigned char **)(bytes + 0xD8);
    unsigned char *player = lbl_802C6280;
    void *object;

    switch (bytes[0x91]) {
    case 0:
        fn_8012A1C0(0);
        bytes[0x91]++;
    case 1:
        if (!fn_8012A200(0))
            break;
        *(float *)(player + 0x2EC) = lbl_80208B58[0];
        *(float *)(player + 0x194) = lbl_80208B58[0];
        *(struct Position *)(player + 0x184) = position;
        *(unsigned int *)(lbl_803381B0 + 0xA98) &= ~0x80000000U;
        *(float *)(actor + 0x188) = lbl_80208B5C[0];
        *(float *)(actor + 0x18C) = lbl_80208B60[0];
        *(float *)(actor + 0x184) = lbl_80208B58[0];
        *(unsigned int *)(actor + 0x7A8) |= 1;
        *(unsigned int *)(player + 0x17C) &= ~0x00C00000U;
        *(unsigned int *)(player + 0x17C) |= 0x01200000U;
        *(unsigned int *)(player + 0x17C) &= ~0x00180000U;
        fn_8009F3C4(-1, 0x10160007, 0x56, 4, lbl_80208B58[0], 255,
                    lbl_80208B58[0], lbl_80208B64[0], lbl_80208B68[0], 0x202, 255, 0);
        object = fn_800F49B4(0x77);
        if (object)
            fn_8019C7CC(object);
        *(void **)(player + 0xFA8) = actor;
        fn_800A3118(actor);
        fn_800FE8C0(actor, 1, 1);
        fn_8018B500(0x57, 3, 1);
        fn_8018A744(event, 1);
        fn_8018B180(0x100, 1);
        fn_8019C7CC(*(void **)(bytes + 0xDC));
        *(unsigned int *)(lbl_803381B0 + 0x11C) |= 0x8000;
        fn_8012A0E4(0, 3);
        fn_8019CF9C(event);
        break;
    }
}
