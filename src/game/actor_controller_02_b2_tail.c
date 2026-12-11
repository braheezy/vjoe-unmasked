#include "include_asm.h"

void fn_800200EC(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_80214F44[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8019D630(void);
    extern void fn_8002316C(void *, int);
    extern void fn_800A23F8(void *, void (*)(void *, int), int, unsigned int, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE808(void *, float, float);
    extern float fn_800E9F74(float, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800E9668(void *, float *);
    extern void fn_800A26D0(void *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801F7EAC[], lbl_801F7EB0[], lbl_801F7EB4[], lbl_801F7EB8[];
    extern const float lbl_801F7EBC[], lbl_801F7EC0[], lbl_801F7EC4[], lbl_801F7EC8[];
    extern const float lbl_801F7ECC[], lbl_801F7ED0[], lbl_801F7ED4[], lbl_801F7ED8[];
    extern const float lbl_801F7EDC[], lbl_801F7EE0[], lbl_801F7EE4[], lbl_801F7EE8[];
    extern const float lbl_801F7EEC[], lbl_801F7EF0[], lbl_801F7EF4[], lbl_801F7EF8[];
    /* Typed fields preserve the original initialization schedule. */
    typedef struct ResetFields {
        unsigned char pad0[0x6c];
        float roll, yaw;
        unsigned char pad74[0x8c - 0x74];
        unsigned int flags;
        unsigned char pad90[0xa4 - 0x90];
        float timer;
        unsigned char pada8[0x7b0 - 0xa8];
        float rise, speed;
        unsigned char pad7b8[0x7d4 - 0x7b8];
        unsigned char active;
        unsigned char pad7d5[2];
        unsigned char mode;
    } ResetFields;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    unsigned char *context, *effect;
    float offset[3];
    int kind;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 2, 0, 1, 6);
        if (*(float *)(actor + 0x68) < *(float *)(actor + 0x7cc))
            *(float *)(actor + 0x70) = lbl_801F7EAC[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7EB0[0];
        ((ResetFields *)actor)->flags &= ~0x8000u;
        ((ResetFields *)actor)->timer = lbl_801F7EB4[0];
        ((ResetFields *)actor)->rise = lbl_801F7EB8[0];
        ((ResetFields *)actor)->speed = lbl_801F7EAC[0];
        ((ResetFields *)actor)->mode = 1;
        ((ResetFields *)actor)->roll = lbl_801F7EAC[0];
        ((ResetFields *)actor)->active = 1;
        fn_80129E1C(actor, 1, 1);
        switch (fn_8019D630() & 3) {
        case 0: fn_80129E1C(actor, 9, 1); break;
        case 1: fn_80129E1C(actor, 0x13, 1); break;
        case 2: fn_80129E1C(actor, 0x14, 1); break;
        case 3: fn_80129E1C(actor, 9, 1); break;
        }
        fn_800A23F8(actor, fn_8002316C, 12000, 0, lbl_801F7EBC[0]);
        *(unsigned int *)(actor + 0x7a8) |= 0x1000;
        fn_80129E1C(actor, 0x19, 1);
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xa78) &= ~0x800000u;
        *(float *)(context + 0x1bc8) = lbl_801F7EAC[0];
        *(float *)(context + 0x1ba8) = lbl_801F7EAC[0];
        *(float *)(context + 0x1bb4) = lbl_801F7EAC[0];
        actor[0x7d0] = 0;
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor)) actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 3, 0, 1, 0);
        actor[0x92]++;
        /* fall through */
    case 3:
    case 4:
        *(float *)(actor + 0x7b0) -= step * lbl_801F7EC0[0];
        if (*(float *)(actor + 0x7b0) < lbl_801F7EAC[0]) *(float *)(actor + 0x7b0) = lbl_801F7EAC[0];
        *(float *)(actor + 0x64) -= *(float *)(actor + 0x7b0) * step;
        if (*(float *)(actor + 0x64) < *(float *)(actor + 0x7c8) + lbl_801F7EBC[0]) *(float *)(actor + 0x7b0) = lbl_801F7EAC[0];
        *(float *)(actor + 0x7b4) += step + step;
        if (*(float *)(actor + 0x7b4) > lbl_801F7EC4[0]) *(float *)(actor + 0x7b4) = lbl_801F7EC4[0];
        if (actor[0x92] != 4) {
            *(float *)(actor + 0x6c) -= lbl_801F7EC8[0];
            if (*(float *)(actor + 0x6c) < lbl_801F7ECC[0]) {
                fn_800E348C(actor, 0x14, 0, 0x11, 4);
                *(unsigned int *)(lbl_803381B0 + 0xaac) |= 0x4000000;
                effect = fn_8009F3C4(-1, 0x12b017, 0x8b, 0, lbl_801F7EB0[0], 255,
                    lbl_801F7EAC[0], lbl_801F7ED0[0], lbl_801F7EAC[0], 2, actor[0x831], actor[0x794]);
                if (effect) fn_800EA618(effect + 0x250, actor, 1);
                *(float *)(actor + 0x64) -= step * lbl_801F7ED4[0];
                fn_800FE808(actor, step * lbl_801F7ED8[0], *(float *)(actor + 0x70));
                *(float *)(actor + 0x6c) = lbl_801F7EAC[0];
                actor[0x92]++;
            }
        }
        fn_800FE808(actor, *(float *)(actor + 0x7b4) * step, *(float *)(actor + 0x70));
        fn_800E36CC(actor);
        if (actor[0x92] == 4) {
            *(float *)(actor + 0xac) += step;
            if (*(float *)(actor + 0xac) >= lbl_801F7EDC[0]) {
                kind = 0x94;
                if (actor[0x94] == 0xb2) kind = 0xe5;
                fn_8009F3C4(-1, 0x16b017, kind, 0, *(float *)(actor + 0x70), 255,
                    *(float *)(actor + 0x25c), *(float *)(actor + 0x260), *(float *)(actor + 0x264), 2, actor[0x831], actor[0x794]);
                *(float *)(actor + 0xac) = lbl_801F7EAC[0];
            }
        }
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if ((*(unsigned int *)(actor + 0x2f8) & 0xff0000) == 0xff0000 || *(float *)(actor + 0xa4) <= lbl_801F7EAC[0]) {
            *(short *)(actor + 0xa2) = 2;
            actor[0x92] = 5;
        }
        if (*(unsigned int *)(actor + 0x174) & 0x20) *(float *)(actor + 0x64) += step * lbl_801F7EDC[0];
        fn_800DD9A0(actor, lbl_80214F44);
        offset[0] = lbl_801F7EAC[0];
        offset[1] = lbl_801F7EE0[0];
        offset[2] = lbl_801F7EAC[0];
        fn_800FE970(player, actor, 1, offset, lbl_801F7EE4[0], 0x20007000, 10);
        break;
    case 5:
        fn_800E348C(actor, 0x15, 0, 0x10, 4);
        fn_80129E1C(actor, (fn_8019D630() & 3) + 0x1f, 1);
        *(unsigned int *)(actor + 0x7a8) &= ~1u;
        *(float *)(actor + 0x6c) = lbl_801F7EAC[0];
        actor[0x92]++;
        /* fall through */
    case 6:
        if (*(float *)(actor + 0x64) < *(float *)(actor + 0x7c8) + lbl_801F7EBC[0]) {
            *(float *)(actor + 0x64) += step * lbl_801F7EE8[0];
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x7c8) + lbl_801F7EBC[0]) *(float *)(actor + 0x64) = *(float *)(actor + 0x7c8) + lbl_801F7EBC[0];
        } else if (*(float *)(actor + 0x64) > *(float *)(actor + 0x7c8) + lbl_801F7EBC[0]) {
            *(float *)(actor + 0x64) -= step * lbl_801F7EE8[0];
            if (*(float *)(actor + 0x64) < *(float *)(actor + 0x7c8) + lbl_801F7EBC[0]) *(float *)(actor + 0x64) = *(float *)(actor + 0x7c8) + lbl_801F7EBC[0];
        }
        if (*(float *)(actor + 0x64) < *(float *)(actor + 0x2d4)) *(float *)(actor + 0x64) = *(float *)(actor + 0x2d4);
        if (fn_800E36CC(actor)) {
            *(unsigned int *)(actor + 0x7a8) |= 1;
            actor[0x92]++;
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    case 7:
        fn_800E348C(actor, 0x14, 0, 0x411, 0);
        fn_80129E1C(actor, 1, 1);
        if (*(float *)(actor + 0x70) == lbl_801F7EB0[0]) *(float *)(actor + 0x70) = lbl_801F7EAC[0];
        else *(float *)(actor + 0x70) = lbl_801F7EB0[0];
        *(unsigned int *)(actor + 0x8c) |= 0x800000;
        *(float *)(actor + 0xa4) = lbl_801F7EEC[0];
        if (*(float *)(actor + 0x68) < *(float *)(actor + 0x7cc)) *(short *)(actor + 0x9e) = 0;
        else *(short *)(actor + 0x9e) = 1;
        *(float *)(actor + 0xac) = lbl_801F7EAC[0];
        actor[0x92]++;
        /* fall through */
    case 8:
    case 9:
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) += step;
        if (*(float *)(actor + 0xac) >= lbl_801F7EDC[0]) {
            kind = 0x94;
            if (actor[0x94] == 0xb2) kind = 0xe5;
            fn_8009F3C4(-1, 0x16b017, kind, 0, *(float *)(actor + 0x70), 255,
                *(float *)(actor + 0x25c), *(float *)(actor + 0x260), *(float *)(actor + 0x264), 2, actor[0x831], actor[0x794]);
            *(float *)(actor + 0xac) = lbl_801F7EAC[0];
        }
        if (actor[0x92] == 8) actor[0x92]++;
        else *(unsigned int *)(actor + 0x8c) &= ~0x800000u;
        if ((*(unsigned int *)(actor + 0x2f8) & 0xff0000) == 0xff0000) {
            if (*(short *)(actor + 0xa2) != 0) actor[0x92] = 5;
            else actor[0x92] = 11;
            (*(short *)(actor + 0xa2))--;
        }
        if (*(unsigned int *)(actor + 0x174) & 0x20) *(float *)(actor + 0x64) += step * lbl_801F7EDC[0];
        fn_800FE808(actor, step * lbl_801F7EC4[0], *(float *)(actor + 0x70));
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F7EAC[0] ||
            (*(short *)(actor + 0x9e) != 0 ? *(float *)(actor + 0x68) < *(float *)(actor + 0x7cc) : *(float *)(actor + 0x68) >= *(float *)(actor + 0x7cc))) {
            *(float *)(actor + 0xa4) = lbl_801F7EF0[0];
            actor[0x92]++;
        }
        fn_800DD9A0(actor, lbl_80214F44);
        offset[0] = lbl_801F7EAC[0];
        offset[1] = lbl_801F7EE0[0];
        offset[2] = lbl_801F7EAC[0];
        fn_800FE970(player, actor, 1, offset, lbl_801F7EE4[0], 0x20007000, 10);
        break;
    case 10:
        fn_800E36CC(actor);
        fn_800FE808(actor, step * lbl_801F7EC4[0], *(float *)(actor + 0x70));
        *(float *)(actor + 0xac) += step;
        if (*(float *)(actor + 0xac) >= lbl_801F7EDC[0]) {
            kind = 0x94;
            if (actor[0x94] == 0xb2) kind = 0xe5;
            fn_8009F3C4(-1, 0x16b017, kind, 0, *(float *)(actor + 0x70), 255,
                *(float *)(actor + 0x25c), *(float *)(actor + 0x260), *(float *)(actor + 0x264), 2, actor[0x831], actor[0x794]);
            *(float *)(actor + 0xac) = lbl_801F7EAC[0];
        }
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F7EAC[0]) {
            if (*(short *)(actor + 0xa2) != 0) actor[0x92] = 5;
            else actor[0x92] = 11;
            (*(short *)(actor + 0xa2))--;
        }
        fn_800DD9A0(actor, lbl_80214F44);
        offset[0] = lbl_801F7EAC[0];
        offset[1] = lbl_801F7EE0[0];
        offset[2] = lbl_801F7EAC[0];
        fn_800FE970(player, actor, 1, offset, lbl_801F7EF4[0], 0x20007000, 10);
        break;
    case 11:
        fn_800E348C(actor, 6, 0, 0x11, 2);
        ((ResetFields *)actor)->mode = 0;
        ((ResetFields *)actor)->active = 1;
        ((ResetFields *)actor)->flags |= 0x8000;
        ((ResetFields *)actor)->timer = lbl_801F7EF8[0];
        *(unsigned int *)(lbl_803381B0 + 0xaac) &= ~0x4000000u;
        if (actor[0x1041] == 1) fn_800A26D0(actor);
        *(unsigned int *)(actor + 0x7a8) &= ~0x1000u;
        actor[0x92]++;
        /* fall through */
    case 12:
        fn_800FE808(actor, *(float *)(actor + 0xa4) * step, *(float *)(actor + 0x70));
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0x6c) = lbl_801F7EAC[0];
            fn_800FE8D8(actor, 2, 2, 8, 0);
        }
        break;
    }
}

void fn_80020B5C(unsigned char *actor)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801F7EFC[], lbl_801F7F00[], lbl_801F7F04[];
    extern const float lbl_801F7F08[], lbl_801F7F0C[], lbl_801F7F10[];
    extern const float lbl_801F7F14[], lbl_801F7F18[], lbl_801F7F1C[];
    unsigned char *child;
    float turn;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 1, 0, 0x11, 6);
        *(float *)(actor + 0x6c) = lbl_801F7EFC[0];
        actor[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        turn = fn_800E9358(actor + 0x60, actor + 0x7c4,
                          *(float *)(actor + 0x70), lbl_801F7F00[0]);
        *(float *)(actor + 0x70) += turn;
        while (*(float *)(actor + 0x70) >= lbl_801F7F04[0])
            *(float *)(actor + 0x70) -= lbl_801F7F08[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7F0C[0])
            *(float *)(actor + 0x70) += lbl_801F7F08[0];
        if (turn <= lbl_801F7EFC[0])
            actor[0x92]++;
        break;
    case 2:
        if (*(short *)(actor + 0xfac) < *(short *)(actor + 0xfae) / 4)
            *(short *)(actor + 0x9c) = 3;
        else if (*(short *)(actor + 0xfac) < *(short *)(actor + 0xfae) / 2)
            *(short *)(actor + 0x9c) = 2;
        else
            *(short *)(actor + 0x9c) = 1;
        if (actor[0x94] == 0xb2)
            *(short *)(actor + 0x9c) *= 2;
        fn_80129E1C(actor, 0x12, 1);
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E348C(actor, 0xb, 0, 0x11, 2);
        child = fn_8009F3C4(-1, 0x16b017, 0x1e, 0, lbl_801F7F04[0], 255,
                            *(float *)(actor + 0x60), *(float *)(actor + 0x64) + lbl_801F7F10[0],
                            *(float *)(actor + 0x68), 2, actor[0x831], actor[0x794]);
        if (child) {
            fn_80129E1C(actor, 2, 1);
            *(float *)(child + 0x2d4) = *(float *)(actor + 0x2d4);
            *(void **)(child + 0x7a4) = actor;
            if (*(float *)(actor + 0x70) < lbl_801F7F14[0])
                *(float *)(child + 0x7b4) = lbl_801F7F18[0];
            else
                *(float *)(child + 0x7b4) = lbl_801F7F1C[0];
        }
        actor[0x92]++;
        /* fall through */
    case 4:
        if (fn_800E36CC(actor)) {
            if (--*(short *)(actor + 0x9c))
                actor[0x92] = 3;
            else
                fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_80020E30(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_800C5430(int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    extern int fn_8019D630(void);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_80214F0C[];
    typedef struct ResetFields {
        unsigned char pad0[0x6c];
        float speed;
        unsigned char pad70[0xb0 - 0x70];
        float timer;
        unsigned char padb4[0x7a8 - 0xb4];
        unsigned int flags;
        unsigned char pad7ac[0x7d0 - 0x7ac];
        unsigned char mode;
        unsigned char pad7d1[0x830 - 0x7d1];
        unsigned char visibility;
    } ResetFields;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;
    unsigned char *context;
    unsigned int i, count;
    int selected, kind;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 8, 0, 1, 2);
        actor[0x830] = 255;
        ((ResetFields *)actor)->flags |= 0x10;
        ((ResetFields *)actor)->speed = 0.0f;
        ((ResetFields *)actor)->timer = 600.0f;
        actor[0x7d0] = 1;
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xa78) |= 0x800000;
        *(float *)(context + 0x1bc8) = 500.0f;
        *(float *)(context + 0x1bb4) = *(float *)(context + 0x1ba8) = 200.0f;
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 2:
        fn_80129E1C(actor, 3, 1);
        fn_800E348C(actor, 9, 0, 0x15, 1);
        *(float *)(actor + 0x7b0) = -26.0f;
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0x64) += *(float *)(actor + 0x7b0) * step;
        *(float *)(actor + 0x7b0) += 0.8f;
        if (*(float *)(actor + 0x7b0) > 0.0f) {
            effect = fn_800C503C(0x203, 0, *(void **)(actor + 0x84), 1);
            if (effect) {
                *(unsigned int *)(effect + 0x10c) = 0x01040100;
                *(short *)(effect + 0xd4) = -1;
                *(float *)(effect + 0x98) = 2.2f;
            }
            *(unsigned short *)(actor + 0xd8) &= ~4;
            kind = 0x94;
            if (actor[0x94] == 0xb2)
                kind = 0xe5;
            fn_8009F3C4(-1, 0x16b017, kind, 1, *(float *)(actor + 0x70), 255,
                *(float *)(actor + 0x25c), *(float *)(actor + 0x260), *(float *)(actor + 0x264),
                2, actor[0x831], actor[0x794]);
            *(float *)(actor + 0xac) = 0.0f;
            actor[0x92]++;
        }
        break;
    case 4:
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) += step;
        if (*(float *)(actor + 0xac) >= 6.0f) {
            kind = 0x94;
            if (actor[0x94] == 0xb2)
                kind = 0xe5;
            fn_8009F3C4(-1, 0x16b017, kind, 1, *(float *)(actor + 0x70), 255,
                *(float *)(actor + 0x25c), *(float *)(actor + 0x260), *(float *)(actor + 0x264),
                2, actor[0x831], actor[0x794]);
            *(float *)(actor + 0xac) = 0.0f;
        }
        *(float *)(actor + 0x64) += step * 48.0f;
        if (*(float *)(actor + 0x64) >= *(float *)(actor + 0x2e0)) {
            selected = 255;
            fn_80129E1C(actor, 4, 1);
            fn_80129E1C(actor, 0x1a, 1);
            fn_80005378(1, 40, 15.0f);
            fn_800C5430(0x203);
            effect = fn_800C503C(0x203, 0, *(void **)(actor + 0x84), 1);
            if (effect) {
                *(unsigned int *)(effect + 0x10c) = 0x01040100;
                *(short *)(effect + 0xd4) = -1;
                *(float *)(effect + 0x98) = 5.2f;
                *(float *)(effect + 0xc4) = 0.91f;
            }
            if (*(short *)(actor + 0xa0) <= 0)
                (*(short *)(actor + 0xa0))++;
            else {
                *(short *)(actor + 0xa0) = 0;
                selected = fn_8019D630() & 3;
                selected += fn_8019D630() & 3;
            }
            count = 6;
            if (actor[0x94] == 0xb2)
                count = 8;
            for (i = 0; i < count; i++) {
                if (actor[0x94] == 0xb2)
                    effect = fn_8009F4E8(-1, 0x16b707, 0x1c, 0, 0.0f, 255,
                        0.0f, 0.0f, 0.0f, 2, actor[0x831], actor[0x794]);
                else if (i == selected)
                    effect = fn_8009F4E8(-1, 0x16b707, 0x39, 1, 0.0f, 255,
                        0.0f, 0.0f, 0.0f, 2, actor[0x831], actor[0x794]);
                else
                    effect = fn_8009F4E8(-1, 0x16b707, 0x1c, 0, 0.0f, 255,
                        0.0f, 0.0f, 0.0f, 2, actor[0x831], actor[0x794]);
                if (effect) {
                    *(float *)(effect + 0x25c) = 0.0f;
                    *(float *)(effect + 0x60) = 0.0f;
                    *(float *)(effect + 0x64) = *(float *)(effect + 0x260) = *(float *)(actor + 0x64);
                    if (actor[0x94] == 0xb2)
                        *(float *)(effect + 0x68) = *(float *)(effect + 0x264) = *(float *)(actor + 0x68) + i * 180 - 540.0f;
                    else
                        *(float *)(effect + 0x68) = *(float *)(effect + 0x264) = *(float *)(actor + 0x68) + i * 250 - 500.0f;
                }
            }
            actor[0x92]++;
        } else
            fn_800DD9A0(actor, lbl_80214F0C);
        break;
    case 5:
        fn_800E348C(actor, 10, 0, 0x11, 1);
        actor[0x92]++;
        /* fall through */
    case 6:
        if (fn_800E36CC(actor)) {
            *(unsigned int *)(actor + 0x8c) |= 0x8000;
            actor[0x830] = 0;
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            fn_800FE8C0(actor, 1, 6);
        }
        break;
    }
}

void fn_800213E0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E9F74(float, int);
    extern void fn_800232C4(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80023370(unsigned char *, int);
    extern float func_801B5C1C(float);
    extern const float lbl_801F7F5C[], lbl_801F7F60[], lbl_801F7F64[];
    extern const float lbl_801F7F68[], lbl_801F7F6C[], lbl_801F7F70[];
    extern const float lbl_801F7F74[], lbl_801F7F78[], lbl_801F7F7C[];
    extern const float lbl_801F7F80[], lbl_801F7F84[], lbl_801F7F88[];
    extern const float lbl_801F7F8C[], lbl_801F7F90[];
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 1, 0, 0x11, 4);
        *(float *)(actor + 0x6c) = lbl_801F7F5C[0];
        *(float *)(actor + 0x7b0) = lbl_801F7F5C[0];
        *(float *)(actor + 0x7b4) = lbl_801F7F5C[0];
        *(float *)(actor + 0xa4) = lbl_801F7F60[0];
        actor[0x92]++;
        /* fall through */
    case 1:
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, actor + 0x7c4,
                                             *(float *)(actor + 0x70), lbl_801F7F64[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F7F68[0])
            *(float *)(actor + 0x70) -= lbl_801F7F6C[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7F70[0])
            *(float *)(actor + 0x70) += lbl_801F7F6C[0];
        if (*(float *)(actor + 0x70) > lbl_801F7F74[0])
            *(unsigned short *)(actor + 0xd8) |= 0x100;
        else
            *(unsigned short *)(actor + 0xd8) &= ~0x100;
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F7F5C[0]) {
            if (actor[0x7d5])
                fn_800232C4(actor);
            else
                fn_800FE8C0(actor, 1, 0);
        } else {
            *(float *)(actor + 0x64) += ((*(float *)(actor + 0x7c8) + lbl_801F7F78[0]) - *(float *)(actor + 0x64)) / lbl_801F7F7C[0] * step;
            *(float *)(actor + 0x64) += func_801B5C1C(*(float *)(actor + 0x7b0)) * lbl_801F7F80[0] * step;
            *(float *)(actor + 0x7b0) += step * lbl_801F7F84[0];
            *(float *)(actor + 0x68) += (*(float *)(actor + 0x7cc) - *(float *)(actor + 0x68)) / lbl_801F7F88[0] * step;
            *(float *)(actor + 0x68) += func_801B5C1C(*(float *)(actor + 0x7b4)) * lbl_801F7F8C[0] * step;
            *(float *)(actor + 0x7b4) += step * lbl_801F7F90[0];
        }
        break;
    }
    fn_800E36CC(actor);
    fn_80023370(actor, 0);
}

void fn_80021654(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E9F74(float, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_80023370(unsigned char *, int);
    extern const float lbl_801F7F94[], lbl_801F7F98[], lbl_801F7F9C[];
    extern const float lbl_801F7FA0[], lbl_801F7FA4[], lbl_801F7FA8[];
    extern const float lbl_801F7FAC[], lbl_801F7FB0[], lbl_801F7FB4[];
    extern const float lbl_801F7FB8[], lbl_801F7FBC[], lbl_801F7FC0[];
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 1, 0, 0x15, 4);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        if (actor[0x93]) {
            *(float *)(actor + 0x7b0) = (*(float *)(actor + 0x7c8) + lbl_801F7F94[0] - *(float *)(actor + 0x64)) / lbl_801F7F98[0];
            if (*(float *)(actor + 0x68) < *(float *)(actor + 0x7cc))
                *(float *)(actor + 0x7b4) = (*(float *)(actor + 0x7cc) - lbl_801F7F9C[0] - *(float *)(actor + 0x68)) / lbl_801F7F98[0];
            else
                *(float *)(actor + 0x7b4) = (*(float *)(actor + 0x7cc) + lbl_801F7F9C[0] - *(float *)(actor + 0x68)) / lbl_801F7F98[0];
            *(float *)(actor + 0xa4) = lbl_801F7F98[0];
        } else {
            *(float *)(actor + 0x7b0) = (*(float *)(actor + 0x7c8) + lbl_801F7FA0[0] - *(float *)(actor + 0x64)) / lbl_801F7FA4[0];
            *(float *)(actor + 0xa4) = lbl_801F7FA4[0];
            *(float *)(actor + 0x7f0) = lbl_801F7FA8[0];
        }
        actor[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, actor + 0x7c4,
                                             *(float *)(actor + 0x70), lbl_801F7FAC[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F7FB0[0])
            *(float *)(actor + 0x70) -= lbl_801F7FB4[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7FB8[0])
            *(float *)(actor + 0x70) += lbl_801F7FB4[0];
        if (*(float *)(actor + 0x70) > lbl_801F7FBC[0])
            *(unsigned short *)(actor + 0xd8) |= 0x100;
        else
            *(unsigned short *)(actor + 0xd8) &= ~0x100;
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F7FC0[0]) {
            if (actor[0x93])
                fn_800FE8C0(actor, 1, 1);
            else if (!actor[0x7d5])
                fn_800FE8C0(actor, 1, 0);
            else
                fn_800FE8C0(actor, 1, 3);
        } else {
            *(float *)(actor + 0x64) += *(float *)(actor + 0x7b0) * step;
            fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        }
        break;
    }
    fn_80023370(actor, 0);
}

void fn_80021900(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E9F74(float, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800A26D0(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80023370(unsigned char *, int);
    extern unsigned char lbl_80214F0C[];
    extern const float lbl_801F7FC4[], lbl_801F7FC8[], lbl_801F7FCC[];
    extern const float lbl_801F7FD0[], lbl_801F7FD4[], lbl_801F7FD8[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 8, 0, 0x11, 0);
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        actor[0x830] = 255;
        actor[0x7d7] = 0;
        *(float *)(actor + 0x6c) = lbl_801F7FC4[0];
        *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 9, 0, 0x11, 1);
        effect = fn_800C503C(0x203, 0, *(void **)(actor + 0x84), 1);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(short *)(effect + 0xd4) = -1;
            *(float *)(effect + 0x98) = lbl_801F7FC8[0];
            *(float *)(effect + 0x228) = lbl_801F7FCC[0];
        }
        fn_80129E1C(actor, 3, 1);
        *(float *)(actor + 0xa4) = lbl_801F7FD0[0];
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0x64) += step * lbl_801F7FD4[0];
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F7FC4[0]) {
            effect = fn_800C503C(0x203, 0, *(void **)(actor + 0x84), 1);
            if (effect) {
                *(unsigned int *)(effect + 0x10c) = 0x01040100;
                *(short *)(effect + 0xd4) = -1;
                *(float *)(effect + 0x98) = lbl_801F7FC8[0];
                *(float *)(effect + 0xc4) = lbl_801F7FD8[0];
            }
            actor[0x92]++;
        }
        fn_800DD9A0(actor, lbl_80214F0C);
        break;
    case 4:
        fn_800E348C(actor, 10, 0, 0x11, 1);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        actor[0x92]++;
        /* fall through */
    case 5:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            if (++actor[0x7d3] > 3) {
                if (actor[0x7d5]) {
                    fn_800FE8C0(actor, 1, 7);
                    actor[0x7d3] = 0;
                } else
                    fn_800FE8C0(actor, 1, 6);
            } else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
    fn_80023370(actor, 1);
}

extern void (*lbl_80214DE8[])(unsigned char *);

void fn_80021BF4(unsigned char *actor)
{
    *(unsigned int *)(actor + 0x7a8) &= ~0x1000u;
    lbl_80214DE8[actor[0x91]](actor);
}

void fn_80021C3C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800C5430(int);
    extern void fn_800A39E0(unsigned char *);
    extern void fn_800A26D0(void *);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E9F74(float, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    extern float func_801B5C1C(float);
    extern int fn_800A1C24(void *, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800232C4(unsigned char *);

    /* Typed reset fields preserve the original initialization scheduling. */
    typedef struct ResetFields {
        unsigned char pad0[0x6c];
        float speed;
        unsigned char pad70[0x8c - 0x70];
        unsigned int flags;
        unsigned char pad90[0x7a8 - 0x90];
        unsigned int controller_flags;
        unsigned char pad7ac[0x830 - 0x7ac];
        unsigned char visibility;
    } ResetFields;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *world = lbl_802C6280;
    float position[3];
    unsigned char *flash;
    unsigned char *effect;
    unsigned int i, count;

    switch (actor[0x92]) {
    case 0:
        fn_80129E1C(actor, 0x17, 1);
        fn_800C5430(0x203);
        fn_800A39E0(actor);
        *(unsigned int *)(lbl_803381B0 + 0xaac) &= ~0x40000000u;
        ((ResetFields *)actor)->visibility = 0;
        ((ResetFields *)actor)->flags &= ~0x8000u;
        ((ResetFields *)actor)->flags &= ~4u;
        ((ResetFields *)actor)->controller_flags |= 0x11;
        ((ResetFields *)actor)->speed = 0.0f;
        *(unsigned short *)(lbl_803381B0 + 0x52470) = 1;
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        *(float *)(actor + 0xa4) = 180.0f;
        /* fall through */
    case 1:
    case 2:
        for (i = 0; i < 6; i++) {
            if (actor[0x94] == 0xb2)
                effect = fn_8009F3C4(-1, 0x62007, 0x1f, 1, 0.0f, 255,
                    0.0f, 0.0f, 0.0f, 2, actor[0x831], actor[0x794]);
            else
                effect = fn_8009F3C4(-1, 0x62007, 0x10, 1, 0.0f, 255,
                    0.0f, 0.0f, 0.0f, 2, actor[0x831], actor[0x794]);
            if (effect) {
                if (fn_8019D630() & 1)
                    *(float *)(effect + 0x70) = -1.5707964f;
                else
                    *(float *)(effect + 0x70) = 1.5707964f;
                *(float *)(effect + 0x60) = *(float *)(effect + 0x25c) = 0.0f;
                *(float *)(effect + 0x64) = *(float *)(effect + 0x260) =
                    fn_8019D704() * 100.0f + *(float *)(actor + 0x64) + 40.0f;
                *(float *)(effect + 0x68) = *(float *)(effect + 0x264) =
                    fn_8019D704() * 100.0f + *(float *)(actor + 0x68);
                *(float *)(effect + 0x2d4) = *(float *)(actor + 0x2d4);
            }
        }
        actor[0x92]++;
        /* fall through */
    case 3:
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, actor + 0x7c4,
                                             *(float *)(actor + 0x70), 0.10471976f);
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= -3.1415927f)
            *(float *)(actor + 0x70) += 6.2831855f;
        if (*(float *)(actor + 0x70) > 1.5707964f)
            *(unsigned short *)(actor + 0xd8) |= 0x100;
        else
            *(unsigned short *)(actor + 0xd8) &= ~0x100;
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= 0.0f) {
            *(unsigned int *)(lbl_803381B0 + 0xaac) |= 0x40000000;
            fn_80129E1C(actor, 5, 1);
            *(float *)(world + 0x28cc) = *(float *)(actor + 0x60);
            *(float *)(world + 0x28d0) = *(float *)(actor + 0x64) + 80.0f;
            *(float *)(world + 0x28d4) = *(float *)(actor + 0x68);
            *(float *)(actor + 0xa4) = 30.0f;
            position[0] = 0.0f;
            position[1] = 80.0f;
            position[2] = 0.0f;
            fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000u,
                actor + 0x60, actor + 0x6c, position, position, 0, 0);
            flash = fn_800C513C(0x252, 1, position);
            if (flash) {
                *(unsigned int *)(flash + 0xd0) |= 0x2000;
                *(float *)(flash + 0x9c) = 0.06f;
                *(float *)(flash + 0x98) = 2.0f;
            }
            actor[0x92]++;
        } else {
            *(float *)(actor + 0x64) += (*(float *)(actor + 0x7c8) + 155.0f - *(float *)(actor + 0x64)) / 20.0f * step;
            *(float *)(actor + 0x64) += func_801B5C1C(*(float *)(actor + 0x7b0)) * 2.0f * step;
            *(float *)(actor + 0x7b0) += step * 0.08f;
            *(float *)(actor + 0x68) += (*(float *)(actor + 0x7cc) + 90.0f - *(float *)(actor + 0x68)) / 30.0f * step;
            *(float *)(actor + 0x68) += func_801B5C1C(*(float *)(actor + 0x7b4)) * 6.0f * step;
            *(float *)(actor + 0x7b4) += step * 0.04f;
            *(float *)(actor + 0xa8) -= step;
            if (*(float *)(actor + 0xa8) < 0.0f) {
                if (actor[0x94] == 0xb2)
                    count = fn_800A1C24(actor, 0x1f);
                else
                    count = fn_800A1C24(actor, 0x10);
                *(float *)(actor + 0xa8) = 60.0f;
                if (count <= 8)
                    actor[0x92] = 2;
            }
        }
        break;
    case 4:
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, actor + 0x7c4,
                                             *(float *)(actor + 0x70), 0.10471976f);
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= -3.1415927f)
            *(float *)(actor + 0x70) += 6.2831855f;
        if (*(float *)(actor + 0x70) > 1.5707964f)
            *(unsigned short *)(actor + 0xd8) |= 0x100;
        else
            *(unsigned short *)(actor + 0xd8) &= ~0x100;
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= 0.0f) {
            *(unsigned int *)(actor + 0x8c) |= 0x14;
            *(unsigned int *)(actor + 0x8c) &= ~0x700u;
            *(float *)(actor + 0xa4) = 60.0f;
            actor[0x277] = 0x87;
            position[0] = 0.0f;
            position[1] = 80.0f;
            position[2] = 0.0f;
            fn_80129E1C(actor, 0x18, 1);
            fn_80129E1C(actor, 6, 1);
            fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000u,
                actor + 0x60, actor + 0x6c, position, position, 0, 0);
            flash = fn_800C513C(0x253, 1, position);
            if (flash) {
                *(unsigned int *)(flash + 0xd0) |= 0x2000;
                *(float *)(flash + 0x9c) = 0.06f;
                *(float *)(flash + 0x98) = 2.0f;
            }
            actor[0x92]++;
        }
        break;
    case 5:
        fn_800E36CC(actor);
        /* Promote through signed int to retain the original conversion ABI. */
        if ((float)(int)actor[0x277] < 255.0f)
            actor[0x277] += 6;
        if ((float)(int)actor[0x277] >= 255.0f) {
            actor[0x277] = 255;
            *(unsigned int *)(actor + 0x8c) &= ~0x10u;
            *(unsigned int *)(actor + 0x8c) |= 0x700;
        }
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= 0.0f) {
            *(unsigned int *)(actor + 0x8c) |= 0x9700;
            *(unsigned int *)(actor + 0x8c) &= ~0x10u;
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            actor[0x277] = 255;
            if (++actor[0x7d3] > 3) {
                if (actor[0x7d5]) {
                    fn_800FE8C0(actor, 1, 7);
                    actor[0x7d3] = 0;
                } else
                    fn_800FE8C0(actor, 1, 1);
            } else
                fn_800232C4(actor);
        }
        break;
    }
}

void fn_800223F8(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_80022D08(unsigned char *);
    extern void fn_800C5430(int);
    extern void fn_800A26D0(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_80022D08(actor);
        fn_800C5430(0x203);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(float *)(actor + 0x6c) = 0.0f;
        actor[0x7d7] = 0;
        *(unsigned int *)(actor + 0x7a8) |= 0x11;
        fn_800E348C(actor, 0x10, 0, 0x10, 6);
        *(float *)(actor + 0x64) += 80.0f;
        *(float *)(actor + 0xa4) = 15.0f;
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 2:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) -= step;
        if (*(float *)(actor + 0xa4) < 0.0f) {
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            actor[0x830] = 0;
            actor[0x7d7] = 0;
            fn_800FE8C0(actor, 1, 6);
        }
        break;
    }
}

void fn_80022564(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_80022D08(unsigned char *);
    extern void fn_800C5430(int);
    extern void fn_800A26D0(void *);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800232C4(unsigned char *);
    extern void fn_80023370(unsigned char *, int);
    extern unsigned char lbl_80214DF4[];
    extern const float lbl_801F8048[], lbl_801F804C[], lbl_801F8050[], lbl_801F8054[];
    extern const float lbl_801F8058[], lbl_801F805C[], lbl_801F8060[], lbl_801F8064[];
    extern const float lbl_801F8068[], lbl_801F806C[], lbl_801F8070[], lbl_801F8074[];
    extern const float lbl_801F8078[], lbl_801F807C[], lbl_801F8080[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float position[3];
    unsigned char *effect;

    if (actor[0x92] <= 6) {
        if (*(float *)(actor + 0x64) < *(float *)(actor + 0x2d4)) {
            *(float *)(actor + 0x260) = *(float *)(actor + 0x2d4);
            *(int *)(actor + 0x7e8) = 0;
            *(float *)(actor + 0x7ec) = lbl_801F8048[0];
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2d4);
            *(float *)(actor + 0x7f0) = lbl_801F8048[0];
            actor[0x7e7] = 0;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000)) {
            *(float *)(actor + 0x7ec) -= step * lbl_801F804C[0];
            if (*(float *)(actor + 0x7ec) < lbl_801F8050[0])
                *(float *)(actor + 0x7ec) = lbl_801F8050[0];
            *(float *)(actor + 0x64) += *(float *)(actor + 0x7ec) * step;
        }
    }
    switch (actor[0x92]) {
    case 0:
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_80022D08(actor);
        fn_800C5430(0x203);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        switch (fn_8019D630() & 3) {
        case 0: fn_80129E1C(actor, 0x1c, 1); break;
        case 1: fn_80129E1C(actor, 0x1d, 1); break;
        case 2: fn_80129E1C(actor, 0x1e, 1); break;
        case 3: fn_80129E1C(actor, 0x1c, 1); break;
        }
        actor[0x7d7] = 1;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(float *)(actor + 0x6c) = lbl_801F8048[0];
        *(unsigned int *)(actor + 0x7a8) |= 1;
        if (actor[0x7d6])
            goto state4;
        fn_800E348C(actor, 0x10, 0, 0x11, 6);
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(float *)(actor + 0x64) += lbl_801F8054[0];
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 0xc, 0, 0x15, 0);
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4)) {
            fn_80129E1C(actor, 7, 1);
            fn_80129E1C(actor, 0x10, 1);
            fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000u,
                        actor + 0x60, actor + 0x6c, 0, position, 0, 0);
            position[1] += lbl_801F8054[0];
            effect = fn_800C513C(0x12c, 1, position);
            if (effect)
                *(float *)(effect + 0x98) = lbl_801F8058[0];
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            actor[0x7d6] = 1;
            actor[0x92]++;
        }
        break;
    case 4:
state4:
        switch (fn_8019D630() & 3) {
        case 0: fn_80129E1C(actor, 0x1c, 1); break;
        case 1: fn_80129E1C(actor, 0x1d, 1); break;
        case 2: fn_80129E1C(actor, 0x1e, 1); break;
        case 3: fn_80129E1C(actor, 0x1c, 1); break;
        }
        fn_800E348C(actor, 0xd, 0, 0x10, 2);
        fn_800C5430(0x203);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        actor[0x830] = 0;
        if (actor[0x94] == 0xb2)
            *(float *)(actor + 0x7c0) += lbl_801F805C[0];
        actor[0x92] = 5;
        /* fall through */
    case 5:
        fn_800E36CC(actor);
        if (*(short *)(actor + 0xfac) <= 0) {
            fn_800FE8C0(actor, 6, 0);
            break;
        }
        *(float *)(actor + 0x7c0) += step;
        if (*(float *)(actor + 0x7c0) >= lbl_801F8060[0]) {
            *(float *)(actor + 0x7c0) = lbl_801F8048[0];
            actor[0x830] = 255;
            *(unsigned int *)(actor + 0x7a8) |= 0x10;
            actor[0x7d4] = 0;
            actor[0x7d6] = 0;
            actor[0x7d7] = 0;
            fn_800FE8C0(actor, 1, 8);
        } else if (!(*(unsigned int *)(actor + 0x7a8) & 0x10))
            fn_800DD9A0(actor, lbl_80214DF4);
        if (*(unsigned int *)(actor + 0x174) & 0x40) {
            *(float *)(actor + 0x7bc) -= step;
            if (*(float *)(actor + 0x7bc) <= lbl_801F8048[0]) {
                *(short *)(actor + 0xfac) -= 5;
                if (*(short *)(actor + 0xfac) <= 0)
                    *(short *)(actor + 0xfac) = 1;
                *(float *)(actor + 0x7bc) = lbl_801F8064[0];
            }
        }
        break;
    case 6:
        fn_800E348C(actor, 0xe, 0, 0x10, 1);
        actor[0x830] = 255;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        actor[0x7d6] = 0;
        actor[0x7d7] = 0;
        fn_80129E1C(actor, 0x11, 1);
        actor[0x92]++;
        /* fall through */
    case 7:
        if (fn_800E36CC(actor)) {
            *(unsigned int *)(actor + 0x8c) |= 0x8000;
            actor[0x92]++;
        }
        break;
    case 8:
        fn_800E348C(actor, 7, 0, 0x11, 2);
        fn_80129E1C(actor, 0, 1);
        actor[0x92]++;
        /* fall through */
    case 9:
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, actor + 0x7c4,
                                             *(float *)(actor + 0x70), lbl_801F8068[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F806C[0])
            *(float *)(actor + 0x70) -= lbl_801F8070[0];
        while (*(float *)(actor + 0x70) <= lbl_801F8074[0])
            *(float *)(actor + 0x70) += lbl_801F8070[0];
        if (*(float *)(actor + 0x70) > lbl_801F8078[0])
            *(unsigned short *)(actor + 0xd8) |= 0x100;
        else
            *(unsigned short *)(actor + 0xd8) &= ~0x100;
        fn_800FE808(actor, step + step, lbl_801F806C[0] - *(float *)(actor + 0x70));
        *(float *)(actor + 0x64) += step * lbl_801F807C[0];
        if (fn_800E36CC(actor))
            fn_80129E1C(actor, 0, 1);
        if (*(float *)(actor + 0x7c8) + lbl_801F8080[0] < *(float *)(actor + 0x64)) {
            actor[0x830] = 0;
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            *(float *)(actor + 0x7c0) = lbl_801F8048[0];
            *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
            actor[0x7d7] = 0;
            actor[0x7d3]++;
            if (actor[0x7d3] > 3) {
                if (actor[0x7d5]) {
                    fn_800FE8C0(actor, 1, 7);
                    actor[0x7d3] = 0;
                } else
                    fn_800FE8C0(actor, 1, 6);
            } else
                fn_800232C4(actor);
        }
        fn_80023370(actor, 0);
        break;
    }
}

void fn_80022D08(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern unsigned char *lbl_803381B0;
    typedef struct { unsigned char pad[0xfb0]; short timer; } Timer;
    typedef struct { unsigned char pad[0xaa4]; unsigned int flags; } Context;
    unsigned char *effect;
    Context *context;

    fn_80129D10(0, 0x46);
    ((Timer *)actor)->timer = 1800;
    if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000)
        ((Timer *)actor)->timer = 3600;
    if (!*(int *)(actor + 0x7fc))
        *(int *)(actor + 0x7fc) = fn_80129D10(0, 0x49);
    if (!*(void **)(actor + 0x834)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0x4);
        *(void **)(actor + 0x834) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * 2.5f;
    }
    if (!*(void **)(actor + 0x838)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0x1);
        *(void **)(actor + 0x838) = effect;
        if (effect)
            *(float *)(effect + 0x98) = 1.5f;
    }
    if (!*(void **)(actor + 0x83c)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0x11);
        *(void **)(actor + 0x83c) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * 1.5f;
    }
    if (!*(void **)(actor + 0x840)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0xc);
        *(void **)(actor + 0x840) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * 1.5f;
    }
    if (!*(void **)(actor + 0x844)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0x1a);
        *(void **)(actor + 0x844) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * 1.5f;
    }
    if (!*(void **)(actor + 0x848)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0x17);
        *(void **)(actor + 0x848) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * 1.5f;
    }
}

void fn_80022EF0(unsigned char *actor)
{
    extern int fn_801208B0(int handle);
    unsigned char **effect;
    int i;

    *(short *)(actor + 0xfb0) = 0;
    *(unsigned int *)(actor + 0x7a8) &= ~0x200u;
    fn_801208B0(*(int *)(actor + 0x7fc));
    *(int *)(actor + 0x7fc) = 0;
    effect = (unsigned char **)(actor + 0x834);
    for (i = 0; i < 6; i++, effect++) {
        if (*effect) {
            *(float *)(*effect + 0xc4) = 0.95f;
            *effect = 0;
        }
    }
}

void fn_80022F70(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F8090[], lbl_801F8094[];
    extern void fn_800A011C(int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FA450(void *, int);
    extern void fn_800A39E0(unsigned char *);
    extern float fn_800E9F74(float, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    unsigned char *context;

    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0x8c) &= ~0x9004u;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(float *)(actor + 0xa4) = lbl_801F8090[0];
        if (actor[0x94] == 0xb2)
            fn_800A011C(0x1f, 1);
        else
            fn_800A011C(0x10, 1);
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xa78) &= ~0x800000u;
        *(float *)(context + 0x1bc8) = lbl_801F8090[0];
        *(float *)(context + 0x1ba8) = lbl_801F8090[0];
        *(float *)(context + 0x1bb4) = lbl_801F8090[0];
        actor[0x7d0] = 0;
        fn_80129E1C(actor, 0xd, 1);
        fn_800FA450(player, 0xa);
        fn_800A39E0(actor);
        actor[0x92]++;
        /* fall through */
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F8090[0]) {
            *(float *)(actor + 0xa4) = lbl_801F8094[0];
            actor[0x92]++;
        }
        break;
    case 11:
        *(unsigned int *)(actor + 0x8c) &= ~0x9000u;
        fn_80129E1C(actor, 0xe, 1);
        *(unsigned int *)(actor + 0x7a8) |= 0x80000000u;
        break;
    }
}

void fn_80023104(void *actor)
{
}

extern void fn_800FE8D8(void *actor, int state0, int state1, int state2, int state3);

extern int fn_800E36CC(unsigned char *entity);

void fn_80023108(unsigned char *actor)
{
    fn_800FE8D8(actor, 4, 0, 6, 0);
    fn_800E36CC(actor);
}

extern int fn_800E36CC(unsigned char *entity);

void fn_8002314C(unsigned char *entity)
{
    fn_800E36CC(entity);
}

void fn_8002316C(void *object, int id)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    typedef struct { signed char values[10]; } BoneTable;
    extern const BoneTable lbl_801F8098;
    typedef struct { unsigned char pad[0x8b4]; void *effects[32]; } Actor;
    BoneTable bones = lbl_801F8098;
    Actor *actor = object;
    int i;
    for (i = 0; bones.values[i] >= 0; i++) {
        unsigned char *effect;
        int bone = bones.values[i];
        effect = fn_800C503C(id, 4, *(void **)((unsigned char *)actor + 0x84), bone);
        actor->effects[i] = effect;
        if (effect) {
            fn_800EA618(effect + 0x258, actor, bone);
            if (bone == 4) {
                *(float *)(effect + 0x44) = 20.0f;
                *(float *)(effect + 0x48) = 10.0f;
                *(float *)(effect + 0x98) = 2.6f;
            } else if (bone == 2) {
                *(float *)(effect + 0x98) = 2.5f;
            } else if (bone == 1) {
                *(float *)(effect + 0x98) = 1.8f;
            } else {
                *(float *)(effect + 0x98) = 1.4f;
            }
        }
    }
}

extern int fn_800A1BEC(int kind);
extern void fn_800FE8C0(void *actor, int state, int action);

void fn_800232C4(unsigned char *actor)
{
    if (actor[0x7d5]) {
        if (fn_800A1BEC(30))
            fn_800FE8C0(actor, 1, 0);
        else {
            if (actor[0x7d2])
                fn_800FE8C0(actor, 1, 5);
            else
                fn_800FE8C0(actor, 1, 4);
            actor[0x7d2] = (actor[0x7d2] + 1) & 1;
        }
    } else
        fn_800FE8C0(actor, 1, 0);
}

void fn_80023370(unsigned char *actor, int both)
{
    extern void *fn_800C513C(int, int, float *);
    extern int fn_8019D630(void);
    float position[3];
    float height;
    unsigned int i;
    unsigned char *effect;
    float *animation = (float *)(actor + 0xcc);

    if ((unsigned int)animation[10] == 5 ||
        (unsigned int)animation[10] == 11 ||
        (unsigned int)animation[10] == 17) {
        if (both) {
            height = *(float *)(actor + 0x2d4) - *(float *)(actor + 0x64);
            if (height > -210.0f) {
                for (i = 0; i < 2; i++) {
                    position[0] = *(float *)(actor + 0x60);
                    position[1] = *(float *)(actor + 0x2d4);
                    position[2] = *(float *)(actor + 0x68) - height - i * 45.0f;
                    effect = fn_800C513C(0x204, 1, position);
                    if (effect) {
                        *(unsigned int *)(effect + 0xd0) |= 0x2000;
                        *(unsigned int *)(effect + 0x248) |= 0x40000;
                        effect[0x24c] = actor[0x794];
                        *(float *)(effect + 0x58) = -2.0f;
                        *(float *)(effect + 0x60) = 6.0f;
                        *(float *)(effect + 0x98) = i * 0.2f + 1.5f;
                        effect[0x24d] = fn_8019D630() & 3;
                    }
                    position[0] = *(float *)(actor + 0x60);
                    position[1] = *(float *)(actor + 0x2d4);
                    position[2] = *(float *)(actor + 0x68) + height + i * 45.0f;
                    effect = fn_800C513C(0x204, 1, position);
                    if (effect) {
                        *(unsigned int *)(effect + 0xd0) |= 0x2004;
                        *(unsigned int *)(effect + 0x248) |= 0x40000;
                        effect[0x24c] = actor[0x794];
                        *(float *)(effect + 0x58) = -2.0f;
                        *(float *)(effect + 0x60) = -6.0f;
                        *(float *)(effect + 0x98) = i * 0.2f + 1.5f;
                        effect[0x24d] = fn_8019D630() & 3;
                    }
                }
            }
        } else {
            height = *(float *)(actor + 0x2d4) - *(float *)(actor + 0x64);
            if (height > -210.0f) {
                if (*(float *)(actor + 0x70) < 1.5707963705062866f) {
                    for (i = 0; i < 2; i++) {
                        position[0] = *(float *)(actor + 0x60);
                        position[1] = *(float *)(actor + 0x2d4);
                        position[2] = *(float *)(actor + 0x68) - height - i * 45.0f;
                        effect = fn_800C513C(0x204, 1, position);
                        if (effect) {
                            *(unsigned int *)(effect + 0xd0) |= 0x2000;
                            *(unsigned int *)(effect + 0x248) |= 0x40000;
                            effect[0x24c] = actor[0x794];
                            *(float *)(effect + 0x58) = -2.0f;
                            *(float *)(effect + 0x60) = 6.0f;
                            *(float *)(effect + 0x98) = i * 0.2f + 1.5f;
                            effect[0x24d] = fn_8019D630() & 3;
                        }
                    }
                } else {
                    for (i = 0; i < 2; i++) {
                        position[0] = *(float *)(actor + 0x60);
                        position[1] = *(float *)(actor + 0x2d4);
                        position[2] = *(float *)(actor + 0x68) + height + i * 45.0f;
                        effect = fn_800C513C(0x204, 1, position);
                        if (effect) {
                            *(unsigned int *)(effect + 0xd0) |= 0x2004;
                            *(unsigned int *)(effect + 0x248) |= 0x40000;
                            effect[0x24c] = actor[0x794];
                            *(float *)(effect + 0x58) = -2.0f;
                            *(float *)(effect + 0x60) = -6.0f;
                            *(float *)(effect + 0x98) = i * 0.2f + 1.5f;
                            effect[0x24d] = fn_8019D630() & 3;
                        }
                    }
                }
            }
        }
    }
}
