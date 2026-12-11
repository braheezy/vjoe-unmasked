#include "include_asm.h"

void fn_8004D6F4(void *actor, int state, int action)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, state, action);
}

void fn_8004D714(unsigned char *a)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FA240[], lbl_801FA244[], lbl_801FA248[], lbl_801FA24C[];
    extern const float lbl_801FA250[], lbl_801FA254[], lbl_801FA258[], lbl_801FA25C[];
    extern const float lbl_801FA260[], lbl_801FA264[], lbl_801FA268[], lbl_801FA26C[];
    extern void (*lbl_80217118[])(void *);
    extern unsigned char lbl_802172A4[], lbl_802171C4[], lbl_80217234[], lbl_8021726C[];
    extern unsigned char lbl_802172DC[], lbl_80217314[], lbl_802176CC[];
    extern void fn_800A28EC(void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern float fn_8019D6A4(void);
    extern void *fn_8019D610(void *, int);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8DA8(float *, float *);
    extern void fn_8019C5C0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);
    unsigned char *effect1, *effect2, *joint;
    float matrix[12];

    *(float *)(a + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        a[0x15b] = 0;
    if (a[0x15b] == 0) {
        if (!(*(unsigned int *)(a + 0x7a8) & 0x20)) {
            if (*(float *)(a + 0x64) > *(float *)(a + 0x2e0)) {
                *(float *)(a + 0x64) = *(float *)(a + 0x2e0);
                *(float *)(a + 0x260) = *(float *)(a + 0x2e0);
            }
            *(float *)(a + 0x7ec) -= step * lbl_801FA240[0];
            if (*(float *)(a + 0x7ec) < lbl_801FA244[0])
                *(float *)(a + 0x7ec) = lbl_801FA244[0];
            *(float *)(a + 0x64) += *(float *)(a + 0x7ec) * step;
            if ((*(unsigned int *)(a + 0x8c) & 0x2000) &&
                *(float *)(a + 0x64) <= *(float *)(a + 0x2d4)) {
                *(float *)(a + 0x260) = *(float *)(a + 0x2d4);
                *(float *)(a + 0x64) = *(float *)(a + 0x2d4);
                *(unsigned int *)(a + 0x7e8) = 0;
                *(float *)(a + 0x7ec) = lbl_801FA248[0];
                *(float *)(a + 0x7f0) = lbl_801FA248[0];
                a[0x7e7] = 0;
            }
        }
        lbl_80217118[a[0x90]](a);
        if (*(unsigned int *)(a + 0x7a8) & 1)
            *(float *)(a + 0x60) = lbl_801FA248[0];
    } else if (a[0x15b] == 2) {
        fn_800A28EC(a, 0);
    }
    effect1 = *(unsigned char **)(a + 0xfe0);
    if (effect1) {
        effect2 = *(unsigned char **)(a + 0xfe4);
        if (*(float *)(a + 0x9d4) <= lbl_801FA248[0]) {
            float value = *(float *)(a + 0x9d8) - step * lbl_801FA24C[0];
            float clamped;
            if (value < lbl_801FA248[0])
                clamped = lbl_801FA248[0];
            else
                clamped = value;
            *(float *)(a + 0x9d8) = clamped;
        }
        *(float *)(effect1 + 0xb4) = *(float *)(a + 0x9d8) * lbl_801FA250[0];
        *(float *)(effect2 + 0xb4) = *(float *)(a + 0x9d8) * lbl_801FA250[0];
        if (*(float *)(effect1 + 0xb4) <= lbl_801FA248[0]) {
            *(unsigned char **)(a + 0xfe0) = 0;
            *(unsigned char **)(a + 0xfe4) = 0;
        }
    }
    if (!(*(unsigned int *)(a + 0x7a8) & 0x10)) {
        fn_800DD9A0(a, lbl_802172A4);
        fn_800DD9A0(a, lbl_802171C4);
        fn_800DD9A0(a, lbl_80217234);
        fn_800DD9A0(a, lbl_8021726C);
        fn_800DD9A0(a, lbl_802172A4);
        fn_800DD9A0(a, lbl_802172DC);
        fn_800DD9A0(a, lbl_80217314);
    }
    if (*(float *)(a + 0x9d4) > lbl_801FA248[0])
        fn_800DD9A0(a, lbl_802176CC);
    if (*(short *)(a + 0x9ba) == 0)
        *(float *)(a + 0x9e4) -= fn_8019D6A4() * lbl_801FA254[0];
    else
        *(float *)(a + 0x9e4) -= fn_8019D6A4() * lbl_801FA258[0];
    while (*(float *)(a + 0x9e4) >= lbl_801FA25C[0])
        *(float *)(a + 0x9e4) -= lbl_801FA260[0];
    while (*(float *)(a + 0x9e4) <= lbl_801FA264[0])
        *(float *)(a + 0x9e4) += lbl_801FA260[0];
    joint = fn_8019D610(*(void **)(a + 0x84), 4);
    fn_801C85D8(matrix, 'y', *(float *)(a + 0x9e4));
    fn_801C8DA8((float *)(joint + 0x90), matrix);
    if (*(short *)(a + 0x9ba) == 0)
        *(float *)(a + 0x9e8) -= fn_8019D6A4() * lbl_801FA268[0];
    else
        *(float *)(a + 0x9e8) -= fn_8019D6A4() * lbl_801FA26C[0];
    while (*(float *)(a + 0x9e8) >= lbl_801FA25C[0])
        *(float *)(a + 0x9e8) -= lbl_801FA260[0];
    while (*(float *)(a + 0x9e8) <= lbl_801FA264[0])
        *(float *)(a + 0x9e8) += lbl_801FA260[0];
    joint = fn_8019D610(*(void **)(a + 0x84), 5);
    fn_801C85D8(matrix, 'y', -*(float *)(a + 0x9e8));
    fn_801C8DA8((float *)(joint + 0x90), matrix);
    if (*(int *)(a + 0x7a8) < 0)
        fn_8019C5C0(a);
    fn_800DD4C4(a);
}

void fn_8004DB70(unsigned char *a)
{
    extern void fn_8004D6F4(void *, int, int);
    extern void fn_800518BC(void *, float);
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FA274[], lbl_801FA278[], lbl_801FA27C[];
    extern const float lbl_801FA280[], lbl_801FA284[], lbl_801FA288[];
    unsigned char *p = a + 0x5e8;

    if (a[0x90] == 3 || *(short *)(p + 0x102) == 0 || a[0x830] == 255)
        return;
    fn_800518BC(a, 0.0f);
    *(unsigned int *)(a + 0x7a8) &= ~0x20;
    p = *(unsigned char **)(p + 0xc0);
    switch (*(short *)(a + 0x9b4)) {
    case 2:
        if (*(float *)(a + 0x7dc) > 0.0f) {
            fn_800A270C(a, 10);
            fn_8004D6F4(a, 2, 3);
        } else if (*(unsigned short *)(a + 0x9b6) & 0x40) {
            fn_800A270C(a, 10);
            if (*(unsigned int *)(p + 0x5c) & 0x10000)
                ++*(short *)(a + 0x9c4);
            else
                *(short *)(a + 0x9c4) = 0;
            if (*(short *)(a + 0x9c4) <= 3)
                fn_800FE8D8(a, a[0xfa8], a[0xfa9], a[0xfaa], a[0xfab]);
            else {
                *(short *)(a + 0x9c4) = 0;
                *(unsigned int *)(a + 0x7a8) |= 0x10;
                fn_8004D6F4(a, 2, 3);
            }
        } else {
            fn_800A270C(a, 100);
            fn_8004D6F4(a, 2, 0);
        }
        break;
    case 1:
    case 3:
        if (*(float *)(a + 0x7dc) > 0.0f) {
            fn_800A270C(a, 100);
            fn_8004D6F4(a, 2, 0);
            return;
        }
        if (*(unsigned int *)(p + 0x38) & 0x100)
            *(float *)(a + 0x9dc) -= lbl_801FA274[0];
        else if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x41000000) == 0x41000000)
            *(float *)(a + 0x9dc) -= lbl_801FA278[0];
        else if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
            *(float *)(a + 0x9dc) -= lbl_801FA27C[0];
        else if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x01000000)
            *(float *)(a + 0x9dc) -= lbl_801FA27C[0];
        else if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000)
            *(float *)(a + 0x9dc) -= lbl_801FA280[0];
        else
            *(float *)(a + 0x9dc) -= lbl_801FA284[0];
        if (*(float *)(a + 0x9dc) < lbl_801FA288[0] && !(*(unsigned short *)(a + 0x9b6) & 0x80)) {
            *(unsigned short *)(a + 0x9b6) |= 0x80;
            fn_8004D6F4(a, 1, 4);
        } else
            fn_8004D6F4(a, 1, 12);
        return;
    case 0:
        if (*(float *)(a + 0x7dc) > 0.0f) {
            fn_800A270C(a, 100);
            fn_8004D6F4(a, 2, 3);
        } else if (*(short *)(a + 0x1050)) {
            *(short *)(a + 0x9b6) = 0;
            fn_800FE8D8(a, a[0xfa8], a[0xfa9], a[0xfaa], a[0xfab]);
            return;
        } else {
            fn_800A270C(a, 100);
            fn_8004D6F4(a, 2, 3);
        }
        break;
    }
    if (*(short *)(a + 0xfac) <= 0) {
        *(float *)(a + 0x9d4) = 0.0f;
        fn_8004D6F4(a, 3, 0);
    }
}

void fn_8004DE90(unsigned char *actor)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *child;

    if (*(void **)(actor + 0xfe0) == 0) {
        child = fn_800C503C(0x2f7, 3, *(void **)(actor + 0x84), 3);
        if (child != 0) {
            fn_800EA618(child + 0x258, actor, 3);
            *(unsigned int *)(child + 0xd0) |= 0x100080;
            *(float *)(child + 0x44) = 120.0f;
            *(float *)(child + 0x48) = -25.0f;
            *(float *)(child + 0x74) = -0.296705961227417f;
            *(float *)(child + 0x78) = 0.0f;
            *(float *)(child + 0xfc) = 256.0f;
            *(float *)(child + 0x98) = 0.9f;
            *(void **)(actor + 0xfe0) = child;
        }
        child = fn_800C503C(0x2f7, 3, *(void **)(actor + 0x84), 3);
        if (child != 0) {
            fn_800EA618(child + 0x258, actor, 3);
            *(unsigned int *)(child + 0xd0) |= 0x100080;
            *(float *)(child + 0x44) = 120.0f;
            *(float *)(child + 0x48) = -25.0f;
            *(float *)(child + 0x74) = 0.0f;
            *(float *)(child + 0x78) = 1.5707963705062866f;
            *(float *)(child + 0xfc) = 256.0f;
            *(void **)(actor + 0xfe4) = child;
        }
        *(float *)(actor + 0x9d4) = 1000.0f;
        *(float *)(actor + 0x9d8) = 1.0f;
    }
}

void fn_8004DFE0(unsigned char *actor, int mode)
{
    extern void *memset_like();
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800EA618(void *, void *, int);
    extern const float lbl_801FA2B0[], lbl_801FA2B4[], lbl_801FA2B8[], lbl_801FA2BC[];
    float position[3];
    float *pos;
    unsigned char *child;
    unsigned char *parameters;

    switch (mode) {
    case 0:
        *(unsigned short *)(actor + 0x9c4) = 0;
        *(short *)(actor + 0x9b6) |= 0x40;
        pos = position;
        memset_like(pos, 0, 12);
        if (actor[0x94] == 13)
            child = fn_800C513C(0x397, 0x15, pos);
        else
            child = fn_800C513C(0x123, 0x15, pos);
        if (child) {
            *(float *)(child + 0x238) = lbl_801FA2B0[0];
            *(float *)(child + 0x98) = lbl_801FA2B4[0];
            *(unsigned int *)(child + 0x10c) = 0x1040100;
            fn_800EA618(child + 0x258, actor, 0);
            parameters = child + 0x114;
            *(float *)(parameters + 0) = position[0];
            *(float *)(parameters + 4) = position[1];
            *(float *)(parameters + 8) = position[2];
            *(unsigned int *)(parameters + 12) = 0;
            parameters[16] = actor[0x90];
            parameters[17] = actor[0x91];
            parameters[18] = actor[0x92];
            parameters[19] = actor[0x93];
            *(float *)(parameters + 20) = *(float *)(child + 0x98);
        }
        *(void **)(actor + 0xfec) = child;
        break;
    case 1:
        *(short *)(actor + 0x9b6) &= ~0x40;
        child = *(void **)(actor + 0xfec);
        if (child) {
            *(float *)(child + 0xc4) = lbl_801FA2B8[0];
            *(unsigned int *)(child + 0x10c) = 0x1040100;
            *(unsigned short *)(child + 0xd4) = 0;
            *(unsigned int *)(child + 0xd0) &= ~0x3000;
            fn_800EA618(child + 0x258, 0, 0);
            child[0xa4] = 3;
            *(float *)(child + 0xa0) = lbl_801FA2BC[0];
        }
        *(void **)(actor + 0xfec) = 0;
        break;
    }
}

int fn_8004E170(void *actor) {
    return 0;
}

int fn_8004E178(unsigned char *a)
{
    extern float lbl_802C62E8[];
    extern const float lbl_801FA2C4[], lbl_801FA2C8[];
    extern void fn_8004D6F4(void *, int, int);
    extern int fn_8019D630(void);
    float distance = *(float *)(a + 0x68) - lbl_802C62E8[0];
    int facing;

    if ((distance < 0.0f &&
         (*(float *)(a + 0x70) < 0.0f ? -*(float *)(a + 0x70) : *(float *)(a + 0x70)) < lbl_801FA2C4[0]) ||
        (distance > 0.0f &&
         (*(float *)(a + 0x70) < 0.0f ? -*(float *)(a + 0x70) : *(float *)(a + 0x70)) > lbl_801FA2C4[0]))
        facing = 0;
    else
        facing = 1;
    switch (*(short *)(a + 0x9b4)) {
    case 0:
        fn_8004D6F4(a, 1, 8);
        break;
    case 1:
    case 3:
        if ((distance < 0.0f ? -distance : distance) > lbl_801FA2C8[0])
            fn_8004D6F4(a, 1, 1);
        else if (!facing) {
            if (fn_8019D630() & 1)
                fn_8004D6F4(a, 1, 5);
            else
                fn_8004D6F4(a, 1, 6);
        } else
            fn_8004D6F4(a, 1, 9);
        break;
    case 2:
        if (*(short *)(a + 0x9c2) == 0) {
            fn_8004D6F4(a, 1, 7);
            ++*(short *)(a + 0x9c2);
            return 1;
        } else {
            if ((distance < 0.0f ? -distance : distance) > lbl_801FA2C8[0])
                fn_8004D6F4(a, 1, 1);
            else if (!facing) {
                if (fn_8019D630() & 1)
                    fn_8004D6F4(a, 1, 5);
                else
                    fn_8004D6F4(a, 1, 6);
            } else
                fn_8004D6F4(a, 1, 9);
            *(short *)(a + 0x9c2) = 0;
            return 1;
        }
        break;
    }
    return 1;
}

int fn_8004E3F4(unsigned char *a)
{
    extern float lbl_802C62E8[];
    extern const float lbl_801FA2D0[], lbl_801FA2D4[];
    extern void fn_8004D6F4(void *, int, int);
    extern int fn_8019D630(void);
    float distance = *(float *)(a + 0x68) - lbl_802C62E8[0];
    int facing;

    if ((distance < 0.0f &&
         (*(float *)(a + 0x70) < 0.0f ? -*(float *)(a + 0x70) : *(float *)(a + 0x70)) < lbl_801FA2D0[0]) ||
        (distance > 0.0f &&
         (*(float *)(a + 0x70) < 0.0f ? -*(float *)(a + 0x70) : *(float *)(a + 0x70)) > lbl_801FA2D0[0]))
        facing = 0;
    else
        facing = 1;
    switch (*(short *)(a + 0x9b4)) {
    case 1:
    case 2:
        if ((distance < 0.0f ? -distance : distance) > lbl_801FA2D4[0])
            fn_8004D6F4(a, 1, 1);
        else if (!facing) {
            if (fn_8019D630() & 1)
                fn_8004D6F4(a, 1, 5);
            else
                fn_8004D6F4(a, 1, 6);
        } else
            fn_8004D6F4(a, 1, 9);
        return 1;
    case 0:
    case 3:
        fn_8004D6F4(a, 1, 0);
        return 1;
    default:
        return 0;
    }
}

void fn_8004E58C(void *actor)
{
    unsigned char workspace[0x50];
}

void fn_8004E598(void *actor, int mode, int unused)
{
    extern int fn_80129E1C(void *, int, int);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern const float lbl_801FA2D8[], lbl_801FA2DC[], lbl_801FA2E0[], lbl_801FA2E4[];
    extern const float lbl_801FA2E8[], lbl_801FA2EC[], lbl_801FA2F0[], lbl_801FA2F4[];
    extern const float lbl_801FA2F8[], lbl_801FA2FC[], lbl_801FA300[], lbl_801FA304[];
    extern const float lbl_801FA308[], lbl_801FA30C[], lbl_801FA310[], lbl_801FA314[], lbl_801FA318[];
    unsigned char *a = actor;
    unsigned char *child;
    float position[3];
    int i, previous;

    switch (mode) {
    case 0:
        position[0] = lbl_801FA2D8[0];
        position[1] = lbl_801FA2DC[0];
        position[2] = *(float *)(a + 0x70) > lbl_801FA2D8[0] ? lbl_801FA2E0[0] : lbl_801FA2E4[0];
        fn_80129E1C(a, 11, 0);
        fn_801C8C60(position, (float *)(a + 0x60), position);
        child = fn_8009F4E8(-1, 0x9ab007, 0xb9, 7, *(float *)(a + 0x70), 255,
                            position[0], position[1], position[2], 0x202, a[0x831], a[0x794]);
        if (child) {
            *(float *)(child + 0x2ec) = *(float *)(a + 0x70) + lbl_801FA2E8[0];
            while (*(float *)(child + 0x2ec) >= lbl_801FA2E8[0])
                *(float *)(child + 0x2ec) -= lbl_801FA2EC[0];
            while (*(float *)(child + 0x2ec) <= lbl_801FA2F0[0])
                *(float *)(child + 0x2ec) += lbl_801FA2EC[0];
            *(float *)(child + 0x7ec) = lbl_801FA2F4[0];
            *(float *)(child + 0x9d4) = *(float *)(a + 0x70) > lbl_801FA2D8[0] ? lbl_801FA2F8[0] : lbl_801FA2FC[0];
            *(void **)(child + 0x7a4) = a;
        }
        break;
    case 1:
        child = fn_800F47C8(-1, 0x40007, 0xd5, 0, *(float *)(a + 0x70), 255,
                            *(float *)(a + 0x60), *(float *)(a + 0x64), *(float *)(a + 0x68), 0x202, a[0x794]);
        if (child) {
            *(float *)(child + 0x2ec) = *(float *)(child + 0x70) + lbl_801FA2E8[0];
            while (*(float *)(child + 0x2ec) >= lbl_801FA2E8[0])
                *(float *)(child + 0x2ec) -= lbl_801FA2EC[0];
            while (*(float *)(child + 0x2ec) <= lbl_801FA2F0[0])
                *(float *)(child + 0x2ec) += lbl_801FA2EC[0];
            *(float *)(child + 0x64) += lbl_801FA300[0];
            *(float *)(child + 0x68) += *(float *)(a + 0x70) < lbl_801FA304[0] ? lbl_801FA308[0] : lbl_801FA30C[0];
            *(float *)(child + 0x270) = *(float *)(a + 0x70) < lbl_801FA304[0] ? lbl_801FA310[0] : lbl_801FA314[0];
            *(void **)(child + 0x7a4) = a;
        }
        break;
    case 2:
        position[0] = lbl_801FA2D8[0];
        position[1] = lbl_801FA318[0];
        position[2] = lbl_801FA2D8[0];
        fn_80129E1C(a, 11, 0);
        fn_801C8C60(position, (float *)(a + 0x60), position);
        i = 7;
        do {
            child = fn_8009F4E8(-1, 0x9ab007, 0xb9, 8, *(float *)(a + 0x70), 255,
                                position[0], position[1], position[2], 0x202, a[0x831], a[0x794]);
            if (child) {
                *(float *)(child + 0x2ec) = *(float *)(a + 0x70) + 3.1415927f;
                while (*(float *)(child + 0x2ec) >= 3.1415927f)
                    *(float *)(child + 0x2ec) -= 6.2831855f;
                while (*(float *)(child + 0x2ec) <= -3.1415927f)
                    *(float *)(child + 0x2ec) += 6.2831855f;
                *(float *)(child + 0x7ec) = -0.0f;
                *(void **)(child + 0x7a4) = a;
                *(short *)(child + 0x9c) = i;
                *(float *)(child + 0xa8) = (float)i * 2.0f;
            }
            previous = i;
            --i;
        } while (previous);
        break;
    }
}

void fn_8004E9C8(unsigned char *a)
{
    extern unsigned char lbl_8021734C[], lbl_80217384[], lbl_802173BC[];
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800A0740(void *, int);
    extern void fn_801A8D30(void *, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8004DE90(unsigned char *);
    extern void fn_8004D6F4(void *, int, int);

    *(void **)(a + 0xfe0) = 0;
    *(void **)(a + 0xfe4) = 0;
    *(void **)(a + 0xfe8) = 0;
    *(float *)(a + 0x9dc) = 10.0f;
    *(unsigned int *)(a + 0x8c) |= 0x800000;
    *(float *)(a + 0x2e8) = 800.0f;
    *(short *)(a + 0x832) = 200;
    a[0x1265] = 10;
    fn_800DD9A0(a, lbl_8021734C);
    fn_800DD9A0(a, lbl_80217384);
    fn_800DD9A0(a, lbl_802173BC);
    fn_800A0740(a, 4000);
    *(short *)(a + 0x2ca) = 2;
    *(unsigned int *)(a + 0x7a8) |= 1;
    fn_801A8D30(a, 1.9f);
    fn_800E348C(a, 0, 0, 17, 0);
    *(short *)(a + 0x9b6) = 0;
    *(float *)(a + 0x9d4) = 0.0f;
    if (a[0x95] == 2) {
        a[0x95] = 0;
        fn_8004DE90(a);
    } else if (a[0x95] == 3) {
        a[0x95] = 1;
        fn_8004DE90(a);
    }
    a[0x830] = *(short *)(a + 0x9be) = 0;
    *(unsigned int *)(a + 0x7a8) |= 16;
    *(short *)(a + 0x7f6) = *(short *)(a + 0x7f4) = 16;
    fn_8004D6F4(a, 1, 0);
}

typedef unsigned char u8;

typedef unsigned short u16;

typedef unsigned int u32;

typedef struct Actor Actor;

struct Actor {
    unsigned char pad_0[0x91];
    u8 action;
    unsigned char pad_92[0x256];
    float value2e8;
    unsigned char pad_2ec[0x4f0];
    float timer;
    unsigned char pad_7e0[0x1da];
    short tier;
    unsigned char pad_9bc[0x20];
    float value9dc;
    unsigned char pad_9e0[0x5cc];
    short health;
    unsigned char pad_fae[0x93];
    u8 mode;
    unsigned char pad_1042[0xe];
    short countdown;
};

extern void (*lbl_80217138[])(Actor *);

void fn_8004EB24(Actor *a) {
    a->value2e8 = 800.0f;
    if (a->value9dc > 0.0f && a->timer <= 0.0f) {
        a->countdown = 50;
        a->mode = 1;
    }
    lbl_80217138[a->action](a);
    if (a->health < 1000) a->tier = 2;
    else if (a->health < 2666) a->tier = 1;
    else a->tier = 0;
}

void fn_8004EBD4(unsigned char *a)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80217384[];
    extern const float lbl_801FA340[], lbl_801FA344[], lbl_801FA348[];
    extern const float lbl_801FA34C[], lbl_801FA350[], lbl_801FA354[];
    extern void fn_800518BC(void *, float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800A1B68(unsigned char *);
    extern int fn_8004E170(void *);
    extern int fn_8004E178(unsigned char *);
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float delta, limit;

    fn_800518BC(a, 0.0f);
    a[0x830] = 0;
    *(unsigned int *)(a + 0x7a8) &= ~16;
    switch (a[0x92]) {
    case 0:
        fn_800DD9A0(a, lbl_80217384);
        fn_800A1B68(a);
        *(unsigned int *)(a + 0x7a8) &= ~256;
        if (fn_8004E170(a)) break;
    case 1:
        *(float *)(a + 0x2ec) = fn_80032E28(a);
        delta = fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2ec), step * 0.10471975803375244f);
        if ((delta < 0.0f ? -delta : delta) < 0.10471975803375244f) {
            fn_800E348C(a, 0, 0, 1, 4);
            a[0x92] = 3;
        } else {
            fn_800E348C(a, 1, 0, 5, 2);
            a[0x92] = 2;
        }
        *(float *)(a + 0xa4) = 0.0f;
        break;
    case 2:
        fn_800E36CC(a);
        *(float *)(a + 0x2ec) = fn_80032E28(a);
        limit = step * 0.10471975803375244f;
        delta = fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2ec), limit);
        if ((delta < 0.0f ? -delta : delta) < limit) {
            fn_800E348C(a, 0, 0, 1, 4);
            a[0x92] = 3;
        } else {
            *(float *)(a + 0x70) += delta;
            while (*(float *)(a + 0x70) >= 3.1415927410125732f)
                *(float *)(a + 0x70) -= 6.2831854820251465f;
            while (*(float *)(a + 0x70) <= -3.1415927410125732f)
                *(float *)(a + 0x70) += 6.2831854820251465f;
        }
        *(float *)(a + 0xa4) += step;
        if (*(float *)(a + 0xa4) >= 24.0f) {
            *(float *)(a + 0xa4) = 0.0f;
            fn_8004E178(a);
        }
        break;
    case 3:
        fn_800E36CC(a);
        *(float *)(a + 0xa4) += step;
        if (*(float *)(a + 0xa4) >= 24.0f) {
            *(float *)(a + 0xa4) = 0.0f;
            fn_8004E178(a);
        }
        break;
    }
}

void fn_8004EEA4(void *actor_arg, int mode)
{
    unsigned char *actor = actor_arg;
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_800C513C(int, int, float *);
    extern float fn_8019D704(void);
    extern const float lbl_801FA358[];
    float position[6];
    int i;
    volatile union {
        double d;
        struct { unsigned int hi, lo; } w;
    } cv;
    unsigned char *child;
    const float *offset = lbl_801FA358;

    for (i = 0; i < 3; i++, offset += 2) {
        if (mode == 0) {
            fn_80129E1C(actor, 0x2f, 1);
            fn_801C8C60((float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 7) + 0x60), (float *)(actor + 0x60), position);
            child = fn_800C513C(i + 0x2b9, 2, position);
        } else {
            fn_80129E1C(actor, 0xf, 1);
            fn_801C8C60((float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 7) + 0x60), (float *)(actor + 0x60), position);
            child = fn_800C513C(i + 0x2f8, 2, position);
        }
        if (child) {
            *(unsigned int *)(child + 0x248) |= 0x40000;
            child[0x24c] = actor[0x794];
            *(float *)(child + 0xc4) = 0.97f;
            *(float *)(child + 0x70) = -1.3f;
            *(float *)(child + 0x98) = 1.3f;
            *(float *)(child + 0x5c) = fn_8019D704() * 2.0f + 15.0f;
            {
                float velocity;
                unsigned int low;
                register unsigned int high asm("r11");
                float xpart;
                float ypart;
                float xoff;
                float yoff;
                register double raw asm("fr0");
                register float turn asm("fr0");
                /* Empty constraints retain the conversion and XY load schedule.
                 * The bound scratch registers are used only between calls. */
                velocity = fn_8019D704();
                low = (unsigned int)(i + 2) ^ 0x80000000U;
                asm volatile("" : "+r"(low) : : "r11");
                high = 0x43300000U;
                cv.w.lo = low;
                velocity *= 5.0f;
                asm volatile("" : "+f"(velocity));
                xpart = *(float *)(child + 0x44);
                cv.w.hi = high;
                ypart = *(float *)(child + 0x48);
                raw = cv.d;
                asm("" : "+f"(raw) : : "memory");
                xoff = offset[0];
                raw -= 4503601774854144.0;
                asm("" : "+f"(raw) : : "memory");
                yoff = offset[1];
                turn = (float)raw;
                *(float *)(child + 0x60) = velocity;
                turn *= 360.0f;
                asm volatile("" : "+f"(turn));
                xpart += xoff;
                ypart += yoff;
                *(float *)(child + 0x44) = xpart;
                turn *= (1.0f / 4096.0f);
                asm volatile("" : "+f"(turn));
                *(float *)(child + 0x48) = ypart;
                asm("" : : "m"(*(float *)(child + 0x48)));
                *(float *)(child + 0x88) = turn;
            }
        }
    }
    *(unsigned int *)(actor + 0x17c) &= ~0x04000000;
}

void fn_8004F084(unsigned char *a)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_802C62E8[];
    extern const float lbl_801FA3A0[], lbl_801FA3A4[], lbl_801FA3A8[], lbl_801FA3AC[];
    extern const float lbl_801FA3B0[], lbl_801FA3B4[], lbl_801FA3B8[], lbl_801FA3BC[], lbl_801FA3C0[];
    extern unsigned char lbl_80217384[];
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern float fn_80032E28(void *);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern int fn_8004E3F4(unsigned char *);
    float distance = *(float *)(a + 0x68) - lbl_802C62E8[0];
    float step;

    if (distance < lbl_801FA3A0[0]) distance = -distance;
    step = *(float *)(lbl_803381B0 + 0x52484);
    *(float *)(a + 0xa4) += step;
    switch (a[0x92]) {
    default:
    case 0:
        fn_800DD9A0(a, lbl_80217384);
        fn_800E348C(a, 1, 0, 1, 2);
        *(float *)(a + 0x2ec) = fn_80032E28(a);
        *(float *)(a + 0xa4) = lbl_801FA3A0[0];
        *(short *)(a + 0x9c) = 0;
        a[0x92] = 1;
    case 1:
        fn_800E36CC(a);
        *(float *)(a + 0x70) += fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2ec), step * lbl_801FA3A4[0]);
        while (*(float *)(a + 0x70) >= lbl_801FA3A8[0])
            *(float *)(a + 0x70) -= lbl_801FA3AC[0];
        while (*(float *)(a + 0x70) <= lbl_801FA3B0[0])
            *(float *)(a + 0x70) += lbl_801FA3AC[0];
        fn_800FE808(a, step * lbl_801FA3B4[0], *(float *)(a + 0x70));
        if (*(short *)(a + 0x9b4) == 2) {
            if ((distance < lbl_801FA3A0[0] ? -distance : distance) < lbl_801FA3B8[0] || *(float *)(a + 0xa4) > lbl_801FA3BC[0])
                fn_8004E3F4(a);
        } else {
            if ((distance < lbl_801FA3A0[0] ? -distance : distance) < lbl_801FA3B8[0])
                fn_8004E3F4(a);
            else if (*(float *)(a + 0xa4) > lbl_801FA3C0[0])
                fn_8004E3F4(a);
        }
        break;
    }
}

void fn_8004F2C8(unsigned char *a)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80217110[], lbl_802173F4[];
    extern void fn_800FE664(void *, unsigned char *);
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern void fn_8004E598(void *, int, int);
    extern void fn_800508F8(void *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8004D6F4(void *, int, int);
    *(float *)(a + 0xa4) += *(float *)(lbl_803381B0 + 0x52484);
    switch (a[0x92]) {
    case 0:
        fn_800FE664(a, lbl_80217110);
        fn_800DD9A0(a, lbl_802173F4);
        fn_80129E1C(a, 2, 0);
        fn_80129E1C(a, 14, 0);
        a[0x796] = 0;
        *(float *)(a + 0x2ec) = *(float *)(a + 0x70);
        a[0x92]++;
    case 1:
        if (fn_800FE6DC(a, lbl_80217110, a[0x796])) {
            fn_8004E598(a, 1, 0);
            fn_800508F8(a);
            a[0x92]++;
        }
    case 2:
        fn_800E36CC(a);
        if (*(unsigned int *)(a + 0x174) & 0x10000)
            fn_8004D6F4(a, 1, 0);
        break;
    }
}

void fn_8004F3EC(void *actor) {
}

void fn_8004F3F0(unsigned char *a)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80217100[], lbl_80217464[], lbl_8021749C[], lbl_802174D4[];
    extern const float lbl_801FA3C4[], lbl_801FA3C8[], lbl_801FA3CC[], lbl_801FA3D0[];
    extern const float lbl_801FA3D4[], lbl_801FA3D8[], lbl_801FA3DC[], lbl_801FA3E0[], lbl_801FA3E4[];
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE664(void *, unsigned char *);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern void fn_800A1780(void *, void *, float);
    extern int fn_800FAC90(void *, int, float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FAD58(int, void *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8004D6F4(void *, int, int);
    float values[3];
    int result;

    *(float *)(a + 0xa4) += *(float *)(lbl_803381B0 + 0x52484);
    switch (a[0x92]) {
    case 0:
        a[0x830] = 255;
        *(unsigned int *)(a + 0x7a8) |= 16;
        if (fn_8019D630() & 1) {
            if (a[0x94] == 13)
                fn_80129E1C(a, 0, 0);
            else
                fn_80129E1C(a, 2, 0);
            values[0] = lbl_801FA3C4[0];
            values[1] = lbl_801FA3C8[0];
            values[2] = *(float *)(a + 0x70) > lbl_801FA3CC[0] ? lbl_801FA3D0[0] : lbl_801FA3D4[0];
            a[0x93] = 0;
        } else {
            if (a[0x94] == 13)
                fn_80129E1C(a, 1, 0);
            else
                fn_80129E1C(a, 0, 0);
            values[0] = lbl_801FA3C4[0];
            values[1] = lbl_801FA3D8[0];
            values[2] = *(float *)(a + 0x70) > lbl_801FA3CC[0] ? lbl_801FA3DC[0] : lbl_801FA3C8[0];
            a[0x93] = 1;
        }
        fn_800FE664(a, lbl_80217100 + a[0x93] * 8);
        *(unsigned short *)(a + 0xd8) |= 4;
        if (a[0x94] == 13)
            fn_80129E1C(a, 14, 0);
        else
            fn_80129E1C(a, 42, 0);
        fn_800A1780(a, values, lbl_801FA3E0[0]);
        a[0x796] = 0;
        *(float *)(a + 0x2ec) = *(float *)(a + 0x70);
        a[0x92]++;
    case 1:
        if (fn_800FE6DC(a, lbl_80217100 + a[0x93] * 8, a[0x796])) {
            float limit = lbl_801FA3E4[0];
            if (a[0x93] == 0) {
                result = fn_800FAC90(a, 1, limit);
                fn_800DD9A0(a, lbl_80217464);
                fn_800DD9A0(a, lbl_8021749C);
            } else {
                result = fn_800FAC90(a, 0, limit);
                fn_800DD9A0(a, lbl_802174D4);
            }
            if (result > 0) {
                if (a[0x796] == 0)
                    fn_800FAD58(result, a);
                a[0x796] = 1;
                a[0x92]++;
            }
        }
    case 2:
        fn_800E36CC(a);
        if (*(unsigned int *)(a + 0x174) & 0x10000) {
            a[0x830] = 0;
            *(unsigned int *)(a + 0x7a8) &= ~16;
            if (a[0x94] == 13)
                fn_8004D6F4(a, 1, 0);
            else
                fn_8004D6F4(a, 1, 0);
        }
        break;
    }
}

void fn_8004F710(unsigned char *a)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802173F4[], lbl_80217100[], lbl_80217108[];
    extern unsigned char lbl_80217464[], lbl_8021749C[], lbl_802174D4[];
    extern const float lbl_801FA3E8[], lbl_801FA3EC[], lbl_801FA3F0[], lbl_801FA3F4[];
    extern const float lbl_801FA3F8[], lbl_801FA3FC[], lbl_801FA400[], lbl_801FA404[], lbl_801FA408[];
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE664(void *, unsigned char *);
    extern void fn_800A1780(void *, void *, float);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern int fn_800FAC90(void *, int, float);
    extern void fn_800FAD58(int, void *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8004D6F4(void *, int, int);
    float position[3];
    int result;
    float limit;

    *(float *)(a + 0xa4) += *(float *)(lbl_803381B0 + 0x52484);
    switch (a[0x92]) {
    case 0:
        fn_800DD9A0(a, lbl_802173F4);
        if (a[0x91] == 5) {
            fn_80129E1C(a, 0, 0);
            fn_800FE664(a, lbl_80217100);
            position[0] = lbl_801FA3E8[0];
            position[1] = lbl_801FA3EC[0];
            position[2] = *(float *)(a + 0x70) > lbl_801FA3F0[0] ? lbl_801FA3F4[0] : lbl_801FA3F8[0];
            a[0x93] = 0;
        } else if (a[0x91] == 6) {
            fn_80129E1C(a, 1, 0);
            fn_800FE664(a, lbl_80217108);
            position[0] = lbl_801FA3E8[0];
            position[1] = lbl_801FA3FC[0];
            position[2] = *(float *)(a + 0x70) > lbl_801FA3F0[0] ? lbl_801FA400[0] : lbl_801FA3EC[0];
            a[0x93] = 1;
        }
        fn_80129E1C(a, 14, 0);
        fn_800A1780(a, position, lbl_801FA404[0]);
        a[0x796] = 0;
        *(float *)(a + 0x2ec) = *(float *)(a + 0x70);
        a[0x92]++;
    case 1:
        if (fn_800FE6DC(a, lbl_80217100 + 8 * a[0x93], a[0x796])) {
            limit = lbl_801FA408[0];
            if (a[0x93] == 0) {
                result = fn_800FAC90(a, 1, limit);
                fn_800DD9A0(a, lbl_80217464);
                fn_800DD9A0(a, lbl_8021749C);
            } else {
                result = fn_800FAC90(a, 0, limit);
                fn_800DD9A0(a, lbl_802174D4);
            }
            if (result > 0) {
                if (!a[0x796])
                    fn_800FAD58(result, a);
                a[0x796] = 1;
                a[0x92]++;
            }
        }
    case 2:
        fn_800E36CC(a);
        if (*(unsigned int *)(a + 0x174) & 0x10000)
            fn_8004D6F4(a, 1, 0);
        break;
    }
}
