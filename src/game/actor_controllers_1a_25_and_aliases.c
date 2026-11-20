#include "include_asm.h"

void fn_80069AC8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float lbl_80338114;
    extern void (*lbl_802189A4[])(void *);
    extern unsigned char lbl_8021896C[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void fn_800A3E60(void *, void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    unsigned char *reference = lbl_802C6280;
    unsigned char *state = lbl_803381B0;
    float distance;

    unsigned short flag = *(unsigned short *)(state + 0x52430);
    lbl_80338114 = *(float *)(state + 0x52484);
    if (flag == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0)
        lbl_802189A4[a[0x90]](actor);
    else if (a[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        distance = *(float *)(a + 0x68) - *(float *)(reference + 0x68);
        if ((distance < 0.0f ? -distance : distance) < 1000.0f)
            fn_800A3E60(actor, lbl_8021896C, 1);
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_80069BDC(void* actor)
{
}

void fn_80069BE0(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    *(unsigned int *)((unsigned char *)actor + 0x8C) =
        (*(unsigned int *)((unsigned char *)actor + 0x8C) & ~0x700U) | 0x10100000U;
    fn_800E348C(actor, 1, 0, 0, 0);
    fn_800E36CC(actor);
    ++((unsigned char *)actor)[0x90];
}

void fn_80069C5C(void *actor) {
}

void fn_80069C60(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char fn_800A3F44(void *, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129D10(int, int);
    extern void *fn_800F49B4(int);
    extern int fn_800E9704(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FBB48[];
    unsigned char *a = actor;
    unsigned char *other;
    switch (a[0x92]) {
    case 0:
        a[0x830] = 0;
        fn_800A3F44(actor, 1);
        if (!(*(unsigned int *)(lbl_803381B0 + 0x114) & 0x100000))
            *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x4000000;
        else *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x1000000;
        fn_800E348C(a, 0, 0, 0, 0);
        fn_80129D10(1, 0);
        fn_80129D10(1, 2);
        ++a[0x92];
        break;
    case 1:
        if (fn_800E36CC(a)) {
            unsigned char *state = lbl_803381B0;
            *(float *)(a + 0xA4) = lbl_801FBB48[0];
            *(unsigned int *)(state + 0xA90) &= ~0x4000000U;
            ++a[0x92];
        }
        break;
    case 2:
        if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x1000000) {
            if (*(unsigned int *)(lbl_803381B0 + 0x114) & 0x100000)
                *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x2000000;
            ++a[0x92];
        }
        break;
    case 3:
        other = fn_800F49B4(0x10);
        if (other && fn_800E9704(*(void **)(other + 0x304), lbl_802C6280)) {
            *(unsigned int *)(lbl_803381B0 + 0xA90) &= ~0x2000000U;
            fn_800E348C(a, 2, 0, 0, 0);
            fn_80129D10(1, 0);
            ++a[0x92];
        }
        break;
    case 4:
        if (fn_800E36CC(a)) {
            a[0x830] = 0;
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80069E14(void* actor) {
}

void fn_80069E18(void* actor)
{
}

void fn_80069E1C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *memset_like();
    extern int fn_80129E1C(void *, int, int);
    extern void (*lbl_80218AD8[])(void *);
    extern unsigned char lbl_802189C0[], lbl_80218A68[];
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_801208B0(int);
    extern void fn_8019C5C0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    unsigned char *reference = lbl_802C6280;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    float offset[3];

    memset_like(offset, 0, 12);
    {
        unsigned char *state = lbl_803381B0;
        *(float *)(a + 0x100) = *(float *)(state + 0x52478);
        if (*(unsigned short *)(state + 0x52430) == 0)
            a[0x15B] = 0;
    }
    if (*(float *)(a + 0x64) > *(float *)(a + 0x2E0))
        *(float *)(a + 0x64) = *(float *)(a + 0x2E0);
    *(float *)(a + 0x7EC) -= dt * 1.8f;
    if (*(float *)(a + 0x7EC) < -20.0f)
        *(float *)(a + 0x7EC) = -20.0f;
    *(float *)(a + 0x64) += *(float *)(a + 0x7EC) * dt;
    if (*(float *)(a + 0x64) <= *(float *)(a + 0x2D4) + 105.0f) {
        *(float *)(a + 0x64) = *(float *)(a + 0x260) = *(float *)(a + 0x2D4) + 105.0f;
        if (*(int *)(a + 0x7E8) < 0)
            fn_80129E1C(actor, 2, 0);
        else if (*(int *)(a + 0x81C) == 0)
            *(int *)(a + 0x81C) = fn_80129E1C(actor, 0, 0);
        *(float *)(a + 0x7EC) /= -3.0f;
        a[0x7E7] = *(int *)(a + 0x7E8) = 0;
    } else {
        *(int *)(a + 0x7E8) = 0x80000000;
    }
    lbl_80218AD8[a[0x90]](actor);
    if (*(unsigned int *)(a + 0x7A8) & 1)
        *(float *)(a + 0x60) = 0.0f;
    --*(short *)(a + 0xA0);
    if (a[0x90] <= 1 && *(short *)(a + 0xA0) < 0) {
        *(short *)(a + 0xA0) = 0;
        fn_800DD9A0(actor, lbl_802189C0);
    }
    --*(short *)(a + 0xA2);
    if (a[0x90] <= 1 && *(short *)(a + 0xA2) < 0) {
        *(short *)(a + 0xA2) = 0;
        if (*(float *)(a + 0x270) > 0.0f)
            fn_800DD9A0(actor, lbl_80218A68);
        fn_800FE970(reference, actor, 0, offset, 90.0f, 0x4000, 10);
    }
    if (*(float *)(a + 0x68) <= 600.0f)
        fn_800FE8C0(actor, 3, 0);
    if (*(int *)(a + 0x7A8) < 0) {
        if (*(int *)(a + 0x81C)) {
            fn_801208B0(*(int *)(a + 0x81C));
            *(int *)(a + 0x81C) = 0;
        }
        fn_8019C5C0(actor);
    } else {
        fn_800DD4C4(actor);
    }
}

void fn_8006A0BC(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern void fn_800A270C(void *, int);
    extern unsigned char *lbl_803381B0;
    extern float lbl_801FBB78[];
    extern float lbl_801FBB7C[];
    char *sub = (char *)actor + 0x5E8;

    if (*(short *)(sub + 0x102) != 0) {
        char *other;
        unsigned char *state;
        fn_800A270C(actor, 100);
        other = *(char **)(sub + 0xC0);
        state = lbl_803381B0;
        *(Position *)((char *)actor + 0x7AC) =
            *(Position *)(*(char **)(other + 0x28) + 0x60);
        if (*(unsigned int *)(state + 0xAA4) & 0x40000000U) {
            float value;
            *(short *)((char *)actor + 0xA0) = 30;
            if (*(unsigned int *)(other + 0x38) & 0x40U)
                value = (float)((state[0x52453] + 1) * 3 + 15);
            else
                value = lbl_801FBB78[0];
            *(float *)((char *)actor + 0x7EC) = value;
        }
    }
    *(float *)((char *)actor + 0x218) = lbl_801FBB7C[0];
}

void fn_8006A1A0(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_802189F8[];
    extern unsigned char lbl_80218A30[];
    extern float lbl_801FBB80[];

    *(float *)((char *)actor + 0x2E8) = lbl_801FBB80[0];
    *(unsigned int *)((char *)actor + 0x8C) |= 0x6B707U;
    *(unsigned int *)((char *)actor + 0x8C) &= ~0x700U;
    fn_800DD9A0(actor, lbl_802189F8);
    fn_800DD9A0(actor, lbl_80218A30);
    *(unsigned int *)((char *)actor + 0x8C) |= 0x9000U;
    *(short *)((char *)actor + 0x7F6) = 3;
    *((unsigned char *)actor + 0x830) = 0;
    *(unsigned int *)((char *)actor + 0x7A8) = 1;
    *(short *)((char *)actor + 0x7F4) = 3;
    *(short *)((char *)actor + 0xFAC) = 400;
    ++*((unsigned char *)actor + 0x90);
}

void fn_8006A240(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *sub = a + 0x5E8;
    float dt = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x91]) {
    case 0:
        *(unsigned int *)(a + 0x8C) &= ~0x1000U;
        *(float *)(a + 0x68) -= 4.5f;
        *(float *)(a + 0x7EC) += dt * 1.8f;
        if (*(float *)(a + 0x68) < 7650.0f) {
            *(float *)(a + 0x270) = 4.5f;
            ++a[0x91];
        }
        break;
    case 1:
        if (*(float *)(a + 0x7EC) > 0.0f)
            *(float *)(a + 0x7EC) += dt * 1.4f;
        else
            *(float *)(a + 0x7EC) += dt;
        *(unsigned int *)(a + 0x8C) |= 0x1000U;
        if (*(float *)(a + 0x64) == *(float *)(a + 0x2D4) + 105.0f) {
            *(float *)(a + 0xA4) -= 0.2f;
            if (*(float *)(a + 0xA4) < 0.0f)
                *(float *)(a + 0xA4) = 0.0f;
            *(float *)(a + 0x270) += 0.2f;
            if (*(float *)(a + 0x270) > *(float *)(a + 0xA4) + 4.5f)
                *(float *)(a + 0x270) = *(float *)(a + 0xA4) + 4.5f;
        }
        if (*(float *)(a + 0x270) < -6.0f)
            *(float *)(a + 0x270) = -6.0f;
        if (*(float *)(a + 0x270) > 6.0f)
            *(float *)(a + 0x270) = 6.0f;
        {
            float angle = *(float *)(a + 0x270) * 0.5f * dt * 3.1415927410125732f / 180.0f;
            *(float *)(a + 0x68) -= *(float *)(a + 0x270) * dt;
            *(float *)(a + 0x6C) += angle;
        }
        break;
    }
    if (*(short *)(sub + 0x100) > 0 || (*(unsigned int *)(a + 0x174) & 0x20U))
        fn_800FE8C0(actor, 3, 0);
}

void fn_8006A41C(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_802C6280[];
    extern float lbl_801FBBB4[];
    extern float lbl_801FBBB8[];
    extern float lbl_801FBBBC[];
    int direction;
    unsigned char *state = lbl_802C6280;

    if (*((unsigned char *)actor + 0x91) == 1 &&
        state[0x10E4] == 1) {
        *(float *)((char *)actor + 0x7EC) = lbl_801FBBB4[0];
    }
    if (*(short *)((char *)actor + 0xFAC) < 0) {
        fn_800FE8C0(actor, 3, 0);
    } else {
        direction = 1;
        if (*(float *)((char *)actor + 0x7B4) >=
            *(float *)((char *)actor + 0x68)) {
            direction = 0;
        }
        switch (direction) {
        case 1:
            *(float *)((char *)actor + 0x270) = lbl_801FBBB8[0];
            break;
        case 0:
            *(float *)((char *)actor + 0x270) =
                *(float *)((char *)actor + 0xA4) = lbl_801FBBBC[0];
            break;
        }
        fn_800FE8C0(actor, 1, 1);
    }
}

void fn_8006A4D8(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8006A5D8(int, void *, float);
    extern void fn_800A1198(void *);
    extern float lbl_801FBBC0[];
    Position position;

    fn_80129E1C(actor, 1, 0);
    position = *(Position *)((char *)actor + 0x60);
    fn_8006A5D8(0x218, &position, lbl_801FBBC0[0]);
    fn_8006A5D8(0x219, &position, lbl_801FBBC0[0]);
    fn_8006A5D8(0x21A, &position, lbl_801FBBC0[0]);
    fn_8006A5D8(0x21B, &position, lbl_801FBBC0[0]);
    fn_8006A5D8(0x21C, &position, lbl_801FBBC0[0]);
    fn_8006A5D8(0x21D, &position, lbl_801FBBC0[0]);
    fn_8006A5D8(0x21E, &position, lbl_801FBBC0[0]);
    fn_8006A5D8(0x21F, &position, lbl_801FBBC0[0]);
    fn_8006A5D8(0x220, &position, lbl_801FBBC0[0]);
    fn_800A1198(actor);
    *(unsigned int *)((char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_8006A5D4(void* actor) {
}

void fn_8006A5D8(int id, void *position, float scale)
{
    extern void *fn_800C513C(int, int, float *);
    extern int fn_8019D630(void);
    extern const float lbl_801FBBC4[], lbl_801FBBC8[];
    extern const float lbl_801FBBD8[], lbl_801FBBDC[];
    char *effect = fn_800C513C(id, 2, position);
    if (effect) {
        *(unsigned int *)(effect + 0x248) |= 0x40000U;
        *(unsigned char *)(effect + 0x24C) = 0;
        *(float *)(effect + 0xC4) = lbl_801FBBC4[0];
        *(float *)(effect + 0x70) = lbl_801FBBC8[0];
        *(float *)(effect + 0x88) =
            ((unsigned char)((unsigned int)fn_8019D630() % 6) - 3) *
            lbl_801FBBD8[0] * lbl_801FBBDC[0];
        *(float *)(effect + 0x5C) = (unsigned char)((unsigned int)fn_8019D630() % 10) + 10;
        *(float *)(effect + 0x60) = (unsigned char)((unsigned int)fn_8019D630() % 10) + 2;
        if (fn_8019D630() & 1)
            *(float *)(effect + 0x60) = -*(float *)(effect + 0x60);
        *(float *)(effect + 0x58) = 5 - (unsigned char)((unsigned int)fn_8019D630() % 10);
        *(float *)(effect + 0x88) =
            ((unsigned char)((unsigned int)fn_8019D630() % 3) + 5) *
            lbl_801FBBD8[0] * lbl_801FBBDC[0];
        if (fn_8019D630() & 1)
            *(float *)(effect + 0x88) = -*(float *)(effect + 0x88);
        *(float *)(effect + 0x98) = scale;
    }
}

void fn_8006A7EC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_80218AF4[])(void *);
    extern unsigned char lbl_80218B38[], lbl_80218B70[];
    extern void fn_800A28EC(void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800A402C(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    unsigned char *state = lbl_803381B0;
    unsigned short flag = *(unsigned short *)(state + 0x52430);
    float dt = *(float *)(state + 0x52484);
    if (flag == 0) a[0x15B] = 0;
    if (a[0x15B] == 0) {
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000)) {
            *(float *)(a + 0x7EC) -= dt * 1.8f;
            if (*(float *)(a + 0x7EC) < -22.0f) *(float *)(a + 0x7EC) = -22.0f;
            *(float *)(a + 0x64) += *(float *)(a + 0x7EC) * dt;
        }
        if (*(float *)(a + 0x64) < *(float *)(a + 0x2D4) + 70.0f) {
            *(float *)(a + 0x64) = *(float *)(a + 0x260) = *(float *)(a + 0x2D4) + 70.0f;
            *(float *)(a + 0x7EC) = *(unsigned int *)(a + 0x7E8) = 0;
            a[0x7E7] = *(float *)(a + 0x7F0) = 0.0f;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000)) lbl_80218AF4[a[0x90]](actor);
        else a[0x830] = 0;
        if (*(unsigned int *)(a + 0x7A8) & 1) *(float *)(a + 0x60) = 0.0f;
    } else if (a[0x15B] == 2) fn_800A28EC(actor, 0);
    if (!(*(unsigned int *)(a + 0x7A8) & 0x10)) {
        fn_800DD9A0(actor, lbl_80218B38);
        fn_800DD9A0(actor, lbl_80218B70);
    }
    if (*(int *)(a + 0x7A8) < 0) fn_800A402C(actor);
    else fn_800DD4C4(actor);
}

void fn_8006A980(void *actor)
{
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    char *sub = (char *)actor + 0x5E8;

    if (*(short *)(sub + 0x102) != 0) {
        char *other = *(char **)(sub + 0xC0);
        fn_800A270C(actor, 100);
        if (*(short *)((char *)actor + 0xFAC) <= 0 ||
            (*(unsigned int *)(other + 0x38) & 0x100000U)) {
            fn_800FE8C0(actor, 3, 0);
        } else if (*(unsigned int *)(other + 0x38) & 0x40U) {
            fn_800FE8C0(actor, 2, 6);
        } else if (*(unsigned int *)(other + 0x38) & 0x10U) {
            fn_800FE8C0(actor, 2, 5);
        } else {
            fn_800FE8C0(actor, 2, 4);
        }
    }
}

void fn_8006AA38(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801A8D30(void *, float);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_80218BA8[];
    extern float lbl_801FBBF0[];
    extern float lbl_801FBBF4[];

    *(float *)((char *)actor + 0x2E8) = lbl_801FBBF0[0];
    *(unsigned int *)((char *)actor + 0x8C) =
        (*(unsigned int *)((char *)actor + 0x8C) & ~0x700U) | 0x100000U;
    *(short *)((char *)actor + 0xFAC) = 4000;
    *(unsigned int *)((char *)actor + 0x7A8) |= 0x100U;
    fn_800DD9A0(actor, lbl_80218BA8);
    fn_801A8D30(actor, lbl_801FBBF4[0]);
    if (*((unsigned char *)actor + 0x95) == 1) {
        fn_800FE8C0(actor, 1, 0);
    } else {
        *(unsigned int *)((char *)actor + 0x7A8) |= 0x10U;
        fn_800FE8C0(actor, 1, 1);
    }
}

void fn_8006AAE8(void* actor)
{
    extern void (*lbl_80218B10[3])(void*);
    lbl_80218B10[*((unsigned char*)actor + 0x91)](actor);
}

void fn_8006AB20(void *actor)
{
    extern unsigned char *lbl_803381B0;

    *(float *)((char *)actor + 0x7EC) =
        *(float *)(lbl_803381B0 + 0x52484) * 1.8f;
    if (*((unsigned char *)actor + 0x92) == 0) {
        ++*((unsigned char *)actor + 0x92);
        *(float *)((char *)actor + 0xA4) = 480.0f;
    }
}

void fn_8006AB60(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_80218BE0[];
    extern float lbl_801FBC00[];
    extern float lbl_801FBC04[];

    switch (*((unsigned char *)actor + 0x92)) {
    case 0:
        *(float *)((char *)actor + 0x7EC) = lbl_801FBC00[0];
        *((unsigned char *)actor + 0x796) = 0;
        ++*((unsigned char *)actor + 0x92);
    case 1:
        if (*((unsigned char *)actor + 0x796) != 0) {
            fn_800FE8C0(actor, 3, 0);
        } else {
            fn_800DD9A0(actor, lbl_80218BE0);
            if (*(float *)((char *)actor + 0x64) <=
                *(float *)((char *)actor + 0x2D4) + lbl_801FBC04[0]) {
                fn_80129E1C(actor, 0, 0);
                *(unsigned int *)((char *)actor + 0x7A8) &= ~0x10U;
                if (*((unsigned char *)actor + 0x95) == 2)
                    fn_800FE8C0(actor, 3, 0);
                else
                    fn_800FE8C0(actor, 1, 2);
            }
        }
        break;
    }
}

void fn_8006AC44(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    switch (*((unsigned char *)actor + 0x92)) {
    case 0:
        ++*((unsigned char *)actor + 0x92);
        *(float *)((char *)actor + 0xA4) = 480.0f;
    case 1:
        *(float *)((char *)actor + 0xA4) -= delta;
        if (*(float *)((char *)actor + 0xA4) <= 0.0f) {
            fn_800FE8C0(actor, 3, 0);
        }
        break;
    }
}

void fn_8006ACC8(void *actor)
{
    extern void (*lbl_80218B1C[7])(void *);
    lbl_80218B1C[*((unsigned char *)actor + 0x91)](actor);
}

void fn_8006AD00(void *actor)
{
    extern void fn_800FE8D8(void *, int, int, int, int);
    *((unsigned char *)actor + 0x830) = 0;
    fn_800FE8D8(actor, 1, 2, 1, 0);
}

void fn_8006AD38(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FBC10[], lbl_801FBC14[], lbl_801FBC18[], lbl_801FBC1C[];
    extern const float lbl_801FBC20[], lbl_801FBC24[], lbl_801FBC28[], lbl_801FBC2C[];
    extern const float lbl_801FBC30[], lbl_801FBC34[], lbl_801FBC38[], lbl_801FBC3C[];
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FE808(void *, float, float);
    unsigned char *a = actor;
    unsigned char *target = lbl_802C6280;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    float vector[3];

    switch (a[0x92]) {
    case 0:
        if (*(float *)(a + 0x828) > *(float *)(a + 0x68))
            *(float *)(a + 0x70) = lbl_801FBC10[0];
        else
            *(float *)(a + 0x70) = lbl_801FBC14[0];
        a[0x7E7] = 2;
        a[0x2C0] = 0;
        *(float *)(a + 0x7EC) = lbl_801FBC18[0];
        *(float *)(a + 0x7F0) = lbl_801FBC1C[0];
        *(unsigned int *)(a + 0x7E8) = 0x80000100U;
        *(float *)(a + 0x7AC) = lbl_801FBC20[0];
        **(unsigned int **)(a + 0x304) &= ~0x04000000U;
        ++a[0x92];
    case 1:
        *(float *)(a + 0x7AC) *= lbl_801FBC24[0];
        *(float *)(a + 0x6C) += *(float *)(a + 0x7AC) * dt;
        if (a[0x2C0] || (*(unsigned int *)(a + 0x174) & 0x20U) ||
            (*(float *)(a + 0x64) <= *(float *)(a + 0x2D4) + lbl_801FBC28[0] && a[0x7E7] == 0)) {
            fn_800FE8C0(actor, 3, 0);
        } else {
            vector[0] = lbl_801FBC10[0];
            vector[1] = lbl_801FBC2C[0];
            vector[2] = lbl_801FBC10[0];
            fn_800FE970(target, actor, 0, vector, lbl_801FBC2C[0], 0x800, 10);
            vector[0] = lbl_801FBC10[0];
            vector[1] = lbl_801FBC30[0];
            vector[2] = lbl_801FBC10[0];
            fn_800FE970(target, actor, 0, vector, lbl_801FBC34[0], 0x800, 10);
        }
        break;
    }
    if (*(float *)(a + 0x7EC) > lbl_801FBC10[0])
        *(float *)(a + 0x7EC) += dt * lbl_801FBC38[0];
    else
        *(float *)(a + 0x7EC) += dt * lbl_801FBC3C[0];
    fn_800FE808(actor, *(float *)(a + 0x7F0) * dt, *(float *)(a + 0x70));
}

void fn_8006AF50(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FBC40[], lbl_801FBC44[], lbl_801FBC48[], lbl_801FBC4C[];
    extern const float lbl_801FBC50[], lbl_801FBC54[], lbl_801FBC58[], lbl_801FBC5C[];
    extern const float lbl_801FBC60[], lbl_801FBC64[], lbl_801FBC68[], lbl_801FBC6C[], lbl_801FBC70[];
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    unsigned char *a = actor;
    unsigned char *target = lbl_802C6280;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    float vector[3];
    switch (a[0x92]) {
    case 0:
        *(unsigned int *)(a + 0x8C) &= ~0x8000U;
        *(unsigned int *)(a + 0x7A8) |= 0x10U;
        a[0x830] = 0;
        if (*(float *)(a + 0x828) > *(float *)(a + 0x68))
            *(float *)(a + 0x70) = lbl_801FBC40[0];
        else
            *(float *)(a + 0x70) = lbl_801FBC44[0];
        *(float *)(a + 0x64) += lbl_801FBC48[0];
        *(float *)(a + 0xA4) = lbl_801FBC4C[0];
        *(float *)(a + 0x7AC) = lbl_801FBC50[0];
        *(float *)(a + 0x7B0) = *(float *)(a + 0x64);
        *(float *)(a + 0x7BC) = lbl_801FBC40[0];
        a[0x2C0] = 0;
        **(unsigned int **)(a + 0x304) &= ~0x04000000U;
        ++a[0x92];
    case 1:
        *(float *)(a + 0x7AC) *= lbl_801FBC54[0];
        *(float *)(a + 0x6C) += *(float *)(a + 0x7AC) * dt;
        if (*(float *)(a + 0xA4) > lbl_801FBC40[0])
            *(float *)(a + 0x64) = *(float *)(a + 0x7B0) + *(float *)(a + 0x7BC);
        *(float *)(a + 0x7BC) += dt * lbl_801FBC50[0];
        if (*(float *)(a + 0x7BC) > lbl_801FBC58[0])
            *(float *)(a + 0x7BC) = lbl_801FBC58[0];
        *(float *)(a + 0x7F0) = lbl_801FBC5C[0];
        fn_800FE808(actor, dt * *(float *)(a + 0x7F0), *(float *)(a + 0x70));
        if (a[0x2C0] || (*(unsigned int *)(a + 0x174) & 0x20U))
            fn_800FE8C0(actor, 3, 0);
        else {
            vector[0] = lbl_801FBC40[0]; vector[1] = lbl_801FBC60[0]; vector[2] = lbl_801FBC40[0];
            fn_800FE970(target, actor, 0, vector, lbl_801FBC60[0], 0x800, 10);
            vector[0] = lbl_801FBC40[0]; vector[1] = lbl_801FBC64[0]; vector[2] = lbl_801FBC40[0];
            fn_800FE970(target, actor, 0, vector, lbl_801FBC68[0], 0x800, 10);
        }
        *(float *)(a + 0xA4) -= dt;
        if (*(float *)(a + 0xA4) < lbl_801FBC40[0]) {
            if (*(float *)(a + 0x64) <= *(float *)(a + 0x2D4) + lbl_801FBC6C[0])
                fn_800FE8C0(actor, 3, 0);
        } else {
            *(float *)(a + 0x7EC) = dt * lbl_801FBC70[0];
        }
        break;
    }
}

void fn_8006B1D8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    unsigned char *a = actor;
    unsigned char *target = lbl_802C6280;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    float vector[3];
    switch (a[0x92]) {
    case 0:
        a[0x830] = 0;
        *(float *)(a + 0x64) += 30.6f;
        *(float *)(a + 0x7AC) = 4.0f;
        a[0x2C0] = 0;
        *(float *)(a + 0x7EC) = 30.6f;
        **(unsigned int **)(a + 0x304) &= ~0x04000000U;
        ++a[0x92];
    case 1:
        *(float *)(a + 0x7AC) *= 0.97f;
        *(float *)(a + 0x7EC) += dt * 1.4f;
        *(float *)(a + 0x6C) += *(float *)(a + 0x7AC) * dt;
        if (a[0x2C0] || *(float *)(a + 0x64) <= *(float *)(a + 0x2D4) + 70.0f ||
            *(float *)(a + 0x64) >= *(float *)(a + 0x2E0)) {
            fn_800FE8C0(actor, 3, 0);
        } else {
            vector[0] = 0.0f; vector[1] = 40.0f; vector[2] = 0.0f;
            fn_800FE970(target, actor, 0, vector, 40.0f, 0x800, 10);
            vector[0] = 0.0f; vector[1] = -30.0f; vector[2] = 0.0f;
            fn_800FE970(target, actor, 0, vector, 30.0f, 0x800, 10);
        }
        break;
    }
}

void fn_8006B374(void *actor)
{
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern void *fn_800C513C(int, int, float *);
    unsigned char *a = actor;
    unsigned int i;
    float velocity[3];
    unsigned char *effect;

    fn_80129E1C(actor, 1, 0);
    for (i = 0; i < 3; ++i) {
        velocity[0] = 0.0f;
        effect = 0;
        switch (i) {
        case 0:
            velocity[1] = (float)((fn_8019D630() & 3) * 3) + 8.0f;
            velocity[2] = fn_8019D704() * 10.0f;
            effect = fn_800C513C(0x206, 2, (float *)(a + 0x60));
            break;
        case 1:
            velocity[1] = (float)((fn_8019D630() & 3) * 4) + 6.0f;
            velocity[2] = fn_8019D704() * 7.0f;
            effect = fn_800C513C(0x234, 2, (float *)(a + 0x60));
            break;
        case 2:
            velocity[1] = (float)((fn_8019D630() & 7) * 3) + 6.0f;
            velocity[2] = -4.0f - (float)((fn_8019D630() & 3) * 3);
            effect = fn_800C513C(0x235, 2, (float *)(a + 0x60));
            break;
        }
        if (effect) {
            *(unsigned int *)(effect + 0x248) |= 0x40000;
            *(unsigned int *)(effect + 0x10C) = 0x01040100;
            effect[0x24C] = a[0x794];
            *(float *)(effect + 0xC4) = 0.97f;
            *(float *)(effect + 0x70) = -1.3f;
            *(float *)(effect + 0x98) = 2.3f;
            *(float *)(effect + 0x5C) = velocity[1];
            *(float *)(effect + 0x60) = velocity[2] * 1.2f;
            *(float *)(effect + 0x88) = (float)(i + 3) * 360.0f * 0.000244140625f;
        }
    }
    *(unsigned int *)(a + 0x8C) &= ~0x9000U;
    *(unsigned int *)(a + 0x7A8) |= 0x80000000U;
}

void fn_8006B63C(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 3, 0);
}

void fn_8006B664(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 3, 0);
}

void fn_8006B68C(void* actor) {
}

void fn_8006B690(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_80218DD8[])(void *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8006C0B4(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_8019C5C0(void *);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    unsigned char *state = lbl_803381B0;
    float dt = *(float *)(state + 0x52484);
    float gravity;

    *(float *)(a + 0x100) = *(float *)(state + 0x52478);
    if (*(unsigned short *)(state + 0x52430) == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0) {
        if (*(float *)(a + 0x64) > *(float *)(a + 0x2E0))
            *(float *)(a + 0x64) = *(float *)(a + 0x2E0);
        gravity = dt * 1.8f;
        *(float *)(a + 0x7EC) -= gravity;
        if (*(float *)(a + 0x7EC) < -20.0f)
            *(float *)(a + 0x7EC) = -20.0f;
        *(float *)(a + 0x64) += *(float *)(a + 0x7EC) * dt;
        if (*(float *)(a + 0x64) <= *(float *)(a + 0x2D4) + 160.0f) {
            if (*(int *)(a + 0x7E8) < 0) {
                if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000U))
                    fn_80129E1C(actor, 2, 0);
                fn_80005378(2, 15, 20.0f);
            }
            *(float *)(a + 0x64) = *(float *)(a + 0x260) = *(float *)(a + 0x2D4) + 160.0f;
            *(int *)(a + 0x7E8) = 0;
            if (a[0x91] == 0 && *(float *)(a + 0x7EC) != -gravity)
                fn_8006C0B4(actor);
            a[0x7E7] = 0;
            *(float *)(a + 0x7EC) = 0.0f;
            *(float *)(a + 0x7F0) = 0.0f;
        } else if (*(float *)(a + 0x64) - (*(float *)(a + 0x2D4) + 160.0f) > 10.0f) {
            *(unsigned int *)(a + 0x7E8) = 0x80000000U;
        }
        lbl_80218DD8[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(a + 0x7A8) < 0) {
        fn_8019C5C0(actor);
    } else {
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_8006B878(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern unsigned char *lbl_803381B0;
    extern float lbl_801FBCF8[];
    char *sub = (char *)actor + 0x5E8;

    if (*(short *)(sub + 0x102) != 0) {
        char *other = *(char **)(sub + 0xC0);
        fn_800A3F44(actor, 5);
        if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U) &&
            (*(unsigned int *)(other + 0x38) & 0x40U)) {
            *(float *)((char *)actor + 0x7EC) = lbl_801FBCF8[0];
        }
    }
}

void fn_8006B8E4(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_80218C50[];
    extern unsigned char lbl_80218D68[];

    *(float *)((char *)actor + 0x2E8) = 10000.0f;
    *(unsigned int *)((char *)actor + 0x8C) |= 0x7B707U;
    *(unsigned int *)((char *)actor + 0x8C) &= ~0x700U;
    *(unsigned int *)((char *)actor + 0x8C) |= 0x10100000U;
    *(unsigned int *)((char *)actor + 0x8C) &= ~0x1000U;
    *(unsigned int *)((char *)actor + 0x7A8) = 1;
    *((unsigned char *)actor + 0x830) = 0;
    *(unsigned short *)((char *)actor + 0xFAC) = 20000;
    fn_800DD9A0(actor, lbl_80218C50);
    fn_800DD9A0(actor, lbl_80218D68);
    *(short *)((char *)actor + 0x7F6) = 0;
    *(short *)((char *)actor + 0x7F4) = 1;
    *(float *)((char *)actor + 0x2D4) = *(float *)((char *)actor + 0x2D4) - 160.0f;
    ++*((unsigned char *)actor + 0x90);
}

void fn_8006B994(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_80218C18[], lbl_80218DA0[];
    extern const float lbl_801FBD04[], lbl_801FBD08[], lbl_801FBD0C[];
    extern const float lbl_801FBD10[], lbl_801FBD14[], lbl_801FBD18[];
    extern const float lbl_801FBD1C[], lbl_801FBD20[];
    extern void *memset_like();
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8012A0C4(unsigned short, int);
    extern int fn_80005378(int, int, float);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    unsigned char *a = actor;
    unsigned char *target = lbl_802C6280;
    unsigned char *sub = a + 0x5E8;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    float vector[3];

    memset_like(vector, 0, sizeof(vector));
    switch (a[0x91]) {
    case 0:
        if (*(signed char *)(lbl_803381B0 + 0xAF4) == -1 &&
            *(float *)(a + 0x64) > *(float *)(target + 0x64) &&
            *(float *)(a + 0x103C) <= lbl_801FBD04[0] && a[0x90] <= 1)
            fn_800DD9A0(actor, lbl_80218C18);
        if (*(unsigned int **)(a + 0x304))
            **(unsigned int **)(a + 0x304) |= 0x4000000U;
        if (*(unsigned int *)(lbl_803381B0 + 0x114) & 0x8000U)
            a[0x91] = 1;
        break;
    case 1:
        switch (a[0x92]) {
        case 0:
            if (*(unsigned int **)(a + 0x304))
                **(unsigned int **)(a + 0x304) &= ~0x4000000U;
            fn_80129E1C(actor, 3, 0);
            *(unsigned int *)(a + 0x8C) &= ~0x1000U;
            ++a[0x92];
            break;
        case 1:
            if (!fn_8012A0C4((unsigned short)*(signed char *)(a + 0x795), 3) &&
                !fn_8012A0C4((unsigned short)*(signed char *)(a + 0x795), 5))
                fn_80129E1C(actor, 5, 0);
            {
                float speed = *(float *)(a + 0x270);
                float step = speed * dt;
                *(float *)(a + 0x68) += step;
                *(float *)(a + 0x6C) +=
                    step / lbl_801FBD08[0] * lbl_801FBD0C[0] / lbl_801FBD10[0];
                if (speed < lbl_801FBD14[0])
                    *(float *)(a + 0x270) = speed + lbl_801FBD18[0];
            }
            if (*(short *)(sub + 0x100) != 0) {
                fn_80005378(2, 5, lbl_801FBD1C[0]);
                if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x8000000U)) {
                    *(short *)(a + 0xA0) = 30;
                    *(float *)(a + 0x270) *= lbl_801FBD20[0];
                }
            }
            if (*(short *)(a + 0xA0) < 0)
                fn_800DD9A0(actor, lbl_80218DA0);
            fn_800FE970(target, actor, 0, vector, lbl_801FBD10[0], 0x20005000, 10);
            --*(short *)(a + 0xA0);
            break;
        }
        break;
    }
}

void fn_8006BC38(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_80218CC0[];
    extern const float lbl_801FBD24[], lbl_801FBD28[], lbl_801FBD2C[];
    extern const float lbl_801FBD30[], lbl_801FBD34[], lbl_801FBD38[];
    extern const float lbl_801FBD3C[], lbl_801FBD40[];
    extern void *memset_like();
    extern void fn_8019BF80(int);
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern int fn_80129E1C(void *, int, int);
    unsigned char *a = actor;
    unsigned char *target = lbl_802C6280;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    float vector[3];
    unsigned char *sub = a + 0x5E8;

    memset_like(vector, 0, sizeof(vector));
    {
        unsigned char *state = lbl_803381B0;
        if ((*(unsigned int *)(state + 0xC8C) & 0xFFFF0000U) == 0x10000U &&
            *(signed char *)(state + 0xAF4) == 0)
            a[0x91] = 0;
    }
    if (a[0x91] == 1) {
        switch (a[0x92]) {
        case 0:
            fn_8019BF80(10);
            *(float *)(a + 0x7EC) = lbl_801FBD24[0];
            *(float *)(a + 0xB0) = lbl_801FBD28[0];
            ++a[0x92];
            break;
        case 1:
            if (*(float *)(a + 0x7EC) < lbl_801FBD28[0]) {
                if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U)
                    *(float *)(a + 0x7EC) += lbl_801FBD2C[0];
                *(float *)(a + 0x7EC) -= dt * lbl_801FBD30[0];
                *(float *)(a + 0xB0) -= dt;
                if (*(short *)(sub + 0x100) > 0)
                    *(float *)(a + 0xB0) = lbl_801FBD34[0];
                if (*(float *)(a + 0xB0) < lbl_801FBD28[0])
                    fn_800DD9A0(actor, lbl_80218CC0);
                fn_800FE970(target, actor, 0, vector, lbl_801FBD38[0], 0x20004000, 10);
            } else {
                if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U)
                    *(float *)(a + 0x7EC) += lbl_801FBD2C[0];
                *(float *)(a + 0x7EC) += dt * lbl_801FBD30[0];
            }
            if (*(float *)(a + 0x64) <= *(float *)(a + 0x2D4) + lbl_801FBD3C[0])
                ++a[0x92];
            break;
        case 2:
            fn_800FE8C0(actor, 0, 0);
            fn_80005378(2, 30, lbl_801FBD40[0]);
            break;
        }
    } else {
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x1000000U) {
            if (lbl_803381B0[0x5244E] > 1)
                fn_80129E1C(actor, 1, 0);
            else
                fn_80129E1C(actor, 0, 0);
        } else {
            fn_80129E1C(actor, 0, 0);
        }
        fn_800FE8C0(actor, 0, 0);
        fn_8019BF80(10);
    }
    *(short *)(a + 0xFAC) = 20000;
    a[0x830] = 0;
}

void fn_8006BEE0(void *actor)
{
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    char *a = actor;
    char *effect;
    float position[3];
    short i;

    fn_80129E1C(actor, 4, 0);
    fn_800067D0(*(signed char *)(a + 0x794),
                *(unsigned int *)(a + 0x8C) & 0x80000U,
                a + 0x60, a + 0x6C, 0, position, 0, 0);
    effect = fn_800C513C(0x126, 1, position);
    if (effect) {
        *(float *)(effect + 0x9C) = 0.2f;
        *(float *)(effect + 0x98) = 4.0f;
    }
    for (i = 0; i < 6; ++i) {
        effect = fn_800C513C(0x221 + i, 2, position);
        if (effect) {
            float scale;
            *(float *)(effect + 0xC4) = 0.97f;
            *(float *)(effect + 0x70) = -1.3f;
            scale = i + 1;
            *(float *)(effect + 0x88) = scale * 360.0f * 0.000244140625f;
            *(float *)(effect + 0x5C) = 20.0f - (float)(i * (fn_8019D630() & 5));
            *(float *)(effect + 0x58) = fn_8019D704() * scale * 15.0f;
            *(float *)(effect + 0x60) = fn_8019D704() * scale * 15.0f;
            *(float *)(effect + 0x98) = 3.0f;
        }
    }
    *(unsigned int *)(a + 0x7A8) |= 0x80000000U;
}

void fn_8006C0B0(void* actor)
{
}

void fn_8006C0B4(void *actor)
{
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800C513C(int, int, float *);
    char *joint = fn_8019D610(*(void **)((char *)actor + 0x84), 0);
    char *effect;
    float position[3];
    float y = 200.0f;
    float z = 100.0f;

    position[0] = *(float *)(joint + 0x60);
    position[1] = *(float *)(joint + 0x64) - y;
    position[2] = *(float *)(joint + 0x68) - z;
    fn_801C8A50((float *)joint, position, position);
    effect = fn_800C513C(0x204, 1, position);
    if (effect) {
        *(unsigned int *)(effect + 0xD0) |= 0x2000U;
        *(float *)(effect + 0x9C) = 0.1f;
    }
    position[0] = *(float *)(joint + 0x60);
    position[1] = *(float *)(joint + 0x64) - y;
    position[2] = *(float *)(joint + 0x68) + z;
    fn_801C8A50((float *)joint, position, position);
    effect = fn_800C513C(0x204, 1, position);
    if (effect) {
        *(unsigned int *)(effect + 0xD0) |= 0x2004U;
        *(float *)(effect + 0x9C) = 0.1f;
    }
}

void fn_8006C1C4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_80218DF4[])(void *);
    extern float lbl_801FBD80[];
    extern void fn_800A402C(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0) {
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000U))
            lbl_80218DF4[a[0x90]](actor);
        else
            a[0x830] = 0;
        if (*(unsigned int *)(a + 0x7A8) & 1U)
            *(float *)(a + 0x60) = lbl_801FBD80[0];
    }
    if (*(int *)(a + 0x7A8) < 0)
        fn_800A402C(actor);
    else
        fn_800DD4C4(actor);
}

void fn_8006C280(void* actor)
{
}

void fn_8006C284(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801A8D30(void *, float);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_80218EB4[];

    *(unsigned int *)((char *)actor + 0x8C) =
        (*(unsigned int *)((char *)actor + 0x8C) & ~0x700u) | 0x10100050u;
    fn_800DD9A0(actor, lbl_80218EB4);
    fn_801A8D30(actor, 4.0f);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8006C2EC(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FBD88[], lbl_801FBD8C[], lbl_801FBD90[], lbl_801FBD94[];
    extern const float lbl_801FBD98[], lbl_801FBD9C[], lbl_801FBDA0[], lbl_801FBDA4[];
    extern const float lbl_801FBDA8[], lbl_801FBDAC[], lbl_801FBDB0[], lbl_801FBDB4[];
    extern const float lbl_801FBDB8[], lbl_801FBDBC[], lbl_801FBDC0[], lbl_801FBDC4[];
    extern const float lbl_801FBDC8[], lbl_801FBDCC[];
    extern float func_801B5C1C(float);
    extern void fn_800FE808(void *, float, float);
    extern float fn_800E9124(float *, float *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_80218E0C[], lbl_80218E44[], lbl_80218E7C[];
    unsigned char *a = actor;
    unsigned char *reference = lbl_802C6280;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    Vector movement;
    Vector rotation;
    float matrix[12];
    Vector rotationCopy;
    a[0x7D5] = 1;
    *(Vector *)(a + 0x7C4) = *(Vector *)(reference + 0x60);
    if (*(float *)(reference + 0x68) >= lbl_801FBD88[0] &&
        *(float *)(reference + 0x68) <= lbl_801FBD8C[0] &&
        *(float *)(reference + 0x2D4) <= lbl_801FBD90[0] &&
        *(float *)(reference + 0x64) < lbl_801FBD94[0]) {
        a[0x7D5] = 0;
        *(float *)(a + 0x7C8) = lbl_801FBD98[0];
        *(float *)(a + 0x7CC) = lbl_801FBD9C[0];
    }
    switch (a[0x92]) {
    case 0:
        a[0x797] = a[0x796] = 0;
        *(float *)(a + 0xA4) = lbl_801FBDA0[0];
        ++a[0x92];
    case 1:
    case 2:
        if (*(float *)(a + 0xA4) < lbl_801FBDA4[0])
            a[0x277] = (int)*(float *)(a + 0xA4);
        *(float *)(a + 0x7AC) += dt * lbl_801FBDA8[0];
        *(float *)(a + 0x68) += func_801B5C1C(*(float *)(a + 0x7AC)) * *(float *)(a + 0x7B4) * dt;
        *(float *)(a + 0x70) += dt * lbl_801FBDAC[0];
        while (*(float *)(a + 0x70) >= lbl_801FBDB0[0])
            *(float *)(a + 0x70) -= lbl_801FBDB4[0];
        while (*(float *)(a + 0x70) <= lbl_801FBDB8[0])
            *(float *)(a + 0x70) += lbl_801FBDB4[0];
        fn_800FE808(actor, dt, *(float *)(a + 0x70));
        movement.x = *(float *)(a + 0x7C4);
        movement.y = *(float *)(a + 0x7C8) + lbl_801FBDBC[0];
        movement.z = *(float *)(a + 0x7CC);
        rotation.x = -fn_800E9124((float *)(a + 0x60), (float *)&movement) * dt;
        movement.x = lbl_801FBDC0[0];
        movement.y = lbl_801FBDC0[0];
        movement.z = dt * lbl_801FBDC4[0];
        rotation.y = lbl_801FBDC0[0];
        rotation.z = lbl_801FBDC0[0];
        rotationCopy = rotation;
        fn_800F89C4(matrix, &rotationCopy);
        fn_801C8A50(matrix, (float *)&movement, (float *)&rotation);
        *(float *)(a + 0x60) += rotation.x;
        *(float *)(a + 0x64) += rotation.y;
        *(float *)(a + 0x68) += rotation.z;
        if (a[0x92] == 1) {
            fn_800DD9A0(actor, lbl_80218E0C);
            fn_800DD9A0(actor, lbl_80218E44);
            fn_800DD9A0(actor, lbl_80218E7C);
            movement.x = lbl_801FBDC0[0];
            movement.y = lbl_801FBDC0[0];
            movement.z = lbl_801FBDC8[0];
            fn_800FE970(reference, actor, 0, (float *)&movement, lbl_801FBDCC[0], 0x20007000, 10);
        }
        *(float *)(a + 0xA4) -= dt;
        if (*(float *)(a + 0xA4) <= lbl_801FBDC0[0])
            fn_800FE8C0(actor, 3, 0);
        else if (*(float *)(a + 0xA4) < lbl_801FBDA4[0])
            a[0x92] = 2;
        else if (a[0x92] == 1 && *(unsigned short *)(a + 0x796) != 0) {
            *(float *)(a + 0xA4) = lbl_801FBDA4[0];
            a[0x92] = 2;
        }
        break;
    }
}

void fn_8006C6B8(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 3, 0);
}

void fn_8006C6E0(void* actor)
{
    *(unsigned int*)((char*)actor + 0x8C) &= ~0x9000U;
    *(unsigned int*)((char*)actor + 0x7A8) |= 0x80000000U;
}

void fn_8006C704(void *actor) {
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 3, 0);
}

void fn_8006C72C(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 3, 0);
}

void fn_8006C754(void *actor)
{
    extern void (*lbl_8021934C[])(void *);
    extern float lbl_801FBDD0[];
    extern unsigned char lbl_8021815C[], lbl_8021838C[];
    extern unsigned char lbl_80218194[], lbl_802183C4[];
    extern unsigned char lbl_802192DC[], lbl_80219314[];
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_8019C5C0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;

    lbl_8021934C[a[0x90]](actor);
    if (*(unsigned int *)(a + 0x7A8) & 1U)
        *(float *)(a + 0x60) = lbl_801FBDD0[0];
    if (*(int *)(a + 0x7A8) < 0) {
        fn_8019C5C0(actor);
    } else {
        if (a[0x95] == 0) {
            if (a[0x90] <= 2) {
                fn_800DD9A0(actor, lbl_8021815C + a[0x94] * 0x70);
                if (a[0x94] == 0x1F)
                    fn_800DD9A0(actor, lbl_8021838C + a[0x94] * 0x70);
                if ((unsigned int)(a[0x94] - 0x20) <= 1)
                    fn_800DD9A0(actor, lbl_8021838C + a[0x94] * 0x70);
            }
            fn_800DD9A0(actor, lbl_80218194 + a[0x94] * 0x70);
            if (a[0x94] == 0x1F)
                fn_800DD9A0(actor, lbl_802183C4 + a[0x94] * 0x70);
            if ((unsigned int)(a[0x94] - 0x20) <= 1)
                fn_800DD9A0(actor, lbl_802183C4 + a[0x94] * 0x70);
        } else {
            fn_800DD9A0(actor, lbl_802192DC);
            fn_800DD9A0(actor, lbl_80219314);
        }
        fn_800DD4C4(actor);
    }
}

void fn_8006C8D4(void* actor) {
}

void fn_8006C8D8(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern const Position lbl_801FBDD4;
    extern float lbl_801FBDE0[];
    extern float lbl_801FBDE4[];
    extern unsigned char lbl_8021926C[];
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *a = actor;
    Position position = lbl_801FBDD4;
    void *spawned;
    register int zero asm("r3") = 0;

    *(unsigned int *)(a + 0x8C) &= ~0x1700U;
    *(short *)(a + 0xFAC) = 100;
    *(unsigned int *)(a + 0x8C) |= 0x200000U;
    a[0x830] = zero;
    *(int *)(a + 0x7A8) = 1;
    if (a[0x95] == 15) {
        fn_800DD9A0(actor, lbl_8021926C);
        spawned = fn_8009F3C4(-1, 0x6B707, 0x3E, 0, lbl_801FBDE4[0], 255,
            *(float *)(a + 0x60), *(float *)(a + 0x64) + lbl_801FBDE0[0],
            *(float *)(a + 0x68), 0x202, a[0x831], a[0x794]);
        if (spawned) {
            *(Position *)(a + 0x60) = *(Position *)(a + 0x184) =
                *(Position *)(a + 0x19C) = position;
            *(unsigned int *)(a + 0x8C) &= ~0x40000U;
            fn_800EA618(a + 0x250, spawned, 0);
        }
    }
    ++a[0x90];
}

void fn_8006CA28(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8019D630(void);
    extern double func_801B527C(double);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *collision = a + 0x5E8;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *other;

    switch (a[0x95]) {
    case 15:
        *(float *)(a + 0xA4) += (unsigned char)((unsigned int)(fn_8019D630() & 3) / 100) + 0.02f;
        *(float *)(a + 0x70) = func_801B527C(*(float *)(a + 0xA4)) * (double)0.15f + (double)1.5707963705062866f;
        if (!*(void **)(a + 0x250)) {
            if (*(float *)(a + 0x64) > *(float *)(a + 0x2E0))
                *(float *)(a + 0x64) = *(float *)(a + 0x2E0);
            *(float *)(a + 0x7EC) -= dt * 1.8f;
            if (*(float *)(a + 0x7EC) < -20.0f)
                *(float *)(a + 0x7EC) = -20.0f;
            *(float *)(a + 0x64) += *(float *)(a + 0x7EC) * dt;
            if (*(float *)(a + 0x64) <= *(float *)(a + 0x2D4))
                fn_800FE8C0(actor, 3, 0);
        }
        break;
    case 0:
        *(unsigned int *)(a + 0x8C) &= ~0x1000U;
        *(float *)(a + 0x68) += *(float *)(a + 0x270) * dt;
        if (*(short *)(collision + 0x100) > 0) {
            other = *(unsigned char **)(*(unsigned char **)(collision + 0x40) + 0x28);
            if (other[0x95] == 15)
                fn_800FE8C0(other, 2, 0);
            fn_800FE8C0(actor, 3, 0);
        }
        break;
    }

    switch (a[0x94]) {
    case 0x1F:
    case 0x21:
    case 0x23:
        if (++*(short *)(a + 0x9C) > 10) {
            *(short *)(a + 0x9C) = 0;
            a[0x2BF] = 1;
            a[0x2AC] = 0;
            ++a[0x2B4];
            if (a[0x94] == 0x21) {
                if (*(signed char *)(a + 0x2B4) == 1)
                    ++a[0x2B4];
                if (*(signed char *)(a + 0x2B4) > 3)
                    a[0x2B4] = 0;
            } else if (*(signed char *)(a + 0x2B4) > 2)
                a[0x2B4] = 0;
        }
        break;
    }
}

void fn_8006CC6C(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    *(unsigned short *)((char *)actor + 0xFAC) -= 100;
    fn_800FE8C0(actor, 3, 0);
}

void fn_8006CCA4(void *actor)
{
    typedef struct { float x, y, z; } Position;
    typedef struct { void (*entries[5])(void *); } Dispatch;
    extern const Dispatch lbl_801FBE10;
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    Dispatch table = lbl_801FBE10;
    Position position;

    if (*(void **)((char *)actor + 0x250)) {
        void *matrix = fn_8019D610(*(void **)((char *)actor + 0x84), 0);
        position = *(Position *)((char *)actor + 0x60);
        fn_801C8A50(matrix, (float *)&position, (float *)&position);
        fn_800067D0(*(signed char *)((char *)actor + 0x794),
            *(unsigned int *)((char *)actor + 0x8C) & 0x80000U,
            &position, (char *)actor + 0x6C, 0, &position, 0, 0);
        position.y -= *(float *)((char *)actor + 0x64);
        fn_800FE8C0(*(void **)((char *)actor + 0x250), 1, 1);
    }
    table.entries[*((unsigned char *)actor + 0x94) - 0x1F](actor);
    *(unsigned int *)((char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_8006CDB8(void* actor) {
}


typedef struct ActorControllerPosition { float x, y, z; } ActorControllerPosition;

void fn_8006D254(void *actor)
{
    typedef ActorControllerPosition Position;
    typedef struct { Position v[5]; } OffsetTable;
    typedef struct { float v[5]; } ScaleTable;
    typedef struct { int v[3]; } IdTable;
    extern const OffsetTable lbl_801FBF34;
    extern const ScaleTable lbl_801FBF70;
    extern const IdTable lbl_801FBF84;
    extern const float lbl_801FBF90[], lbl_801FBF94[];
    extern const float lbl_801FBF98[];
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_8006D890(void *, Position, float, int);
    Position position;
    OffsetTable offsets = lbl_801FBF34;
    ScaleTable scales = lbl_801FBF70;
    IdTable ids = lbl_801FBF84;
    short i;
    char *effect;
    char *a = actor;

    fn_800067D0(*(signed char *)(a + 0x794),
        *(unsigned int *)(a + 0x8C) & 0x80000U,
        a + 0x60, a + 0x6C, 0, &position, 0, 0);
    effect = fn_800C513C(0x126, 1, (float *)&position);
    if (effect) {
        *(float *)(effect + 0x9C) = lbl_801FBF90[0];
        *(float *)(effect + 0x98) = lbl_801FBF94[0];
    }
    for (i = 0; i < 3; ++i) {
        fn_801C8C60((float *)&offsets.v[i], (float *)(a + 0x60), (float *)&position);
        fn_8006D890(actor, position, scales.v[i], ids.v[i]);
    }
    fn_801C8C60((float *)&offsets.v[3], (float *)(a + 0x60), (float *)&position);
    fn_8006D890(actor, position, lbl_801FBF98[0], 0x268);
    for (i = 0; i < 3; ++i) {
        fn_801C8C60((float *)&offsets.v[4], (float *)(a + 0x60), (float *)&position);
        fn_8006D890(actor, position, lbl_801FBF98[0], 0x269);
    }
}

void fn_8006CDBC(void *actor)
{
    typedef ActorControllerPosition Position;
    typedef struct { Position v[4]; } OffsetTable;
    typedef struct { float v[4]; } ScaleTable;
    typedef struct { int v[4]; } IdTable;
    extern const OffsetTable lbl_801FBE24;
    extern const ScaleTable lbl_801FBE54;
    extern const IdTable lbl_801FBE64;
    extern const OffsetTable lbl_801FBE74;
    extern const float lbl_801FBEA4[], lbl_801FBEA8[];
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_8006D890(void *, Position, float, int);
    Position position;
    OffsetTable offsets = lbl_801FBE24;
    ScaleTable scales = lbl_801FBE54;
    IdTable ids = lbl_801FBE64;
    OffsetTable offsets2 = lbl_801FBE74;
    short i;
    char *effect;
    char *a = actor;

    fn_800067D0(*(signed char *)(a + 0x794),
        *(unsigned int *)(a + 0x8C) & 0x80000U,
        a + 0x60, a + 0x6C, 0, &position, 0, 0);
    effect = fn_800C513C(0x126, 1, (float *)&position);
    if (effect) {
        *(float *)(effect + 0x9C) = lbl_801FBEA4[0];
        *(float *)(effect + 0x98) = lbl_801FBEA8[0];
    }
    for (i = 0; i < 4; ++i) {
        fn_801C8C60((float *)&offsets.v[i], (float *)(a + 0x60), (float *)&position);
        fn_8006D890(actor, position, scales.v[i], ids.v[i]);
    }
    for (i = 0; i < 4; ++i) {
        fn_801C8C60((float *)&offsets2.v[i], (float *)(a + 0x60), (float *)&position);
        fn_8006D890(actor, position, lbl_801FBEA8[0], 0x26D);
    }
}

void fn_8006D00C(void *actor)
{
    typedef ActorControllerPosition Position;
    typedef struct { Position v[7]; } OffsetTable;
    typedef struct { float v[5]; } ScaleTable;
    typedef struct { int v[5]; } IdTable;
    extern const OffsetTable lbl_801FBEAC;
    extern const ScaleTable lbl_801FBF00;
    extern const IdTable lbl_801FBF14;
    extern const float lbl_801FBF28[], lbl_801FBF2C[];
    extern float lbl_801FBF30[];
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_8006D890(void *, Position, float, int);
    Position position;
    OffsetTable offsets = lbl_801FBEAC;
    ScaleTable scales = lbl_801FBF00;
    IdTable ids = lbl_801FBF14;
    short i;
    char *effect;
    char *a = actor;

    fn_800067D0(*(signed char *)(a + 0x794),
        *(unsigned int *)(a + 0x8C) & 0x80000U,
        a + 0x60, a + 0x6C, 0, &position, 0, 0);
    effect = fn_800C513C(0x126, 1, (float *)&position);
    if (effect) {
        *(float *)(effect + 0x9C) = lbl_801FBF28[0];
        *(float *)(effect + 0x98) = lbl_801FBF2C[0];
    }
    for (i = 0; i < 5; ++i) {
        fn_801C8C60((float *)&offsets.v[i], (float *)(a + 0x60), (float *)&position);
        fn_8006D890(actor, position, scales.v[i], ids.v[i]);
    }
    fn_801C8C60((float *)&offsets.v[5], (float *)(a + 0x60), (float *)&position);
    fn_8006D890(actor, position, lbl_801FBF30[0], 0x26F);
    fn_801C8C60((float *)&offsets.v[6], (float *)(a + 0x60), (float *)&position);
    fn_8006D890(actor, position, lbl_801FBF30[0], 0x270);
}

void fn_8006D4AC(void *actor)
{
    typedef ActorControllerPosition Position;
    typedef struct { Position v[4]; } OffsetTable;
    typedef struct { float v[4]; } ScaleTable;
    typedef struct { int v[5]; } IdTable;
    extern const OffsetTable lbl_801FBF9C;
    extern const ScaleTable lbl_801FBE54;
    extern const IdTable lbl_801FBFCC;
    extern const float lbl_801FBFE0[], lbl_801FBFE4[];
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_8006D890(void *, Position, float, int);
    extern int fn_8019D630(void);
    Position position;
    OffsetTable offsets = lbl_801FBF9C;
    ScaleTable scales = lbl_801FBE54;
    IdTable ids = lbl_801FBFCC;
    short i;
    char *effect;
    char *a = actor;

    fn_800067D0(*(signed char *)(a + 0x794),
        *(unsigned int *)(a + 0x8C) & 0x80000U,
        a + 0x60, a + 0x6C, 0, &position, 0, 0);
    effect = fn_800C513C(0x126, 1, (float *)&position);
    if (effect) {
        *(float *)(effect + 0x9C) = lbl_801FBFE0[0];
        *(float *)(effect + 0x98) = lbl_801FBFE4[0];
    }
    for (i = 0; i < 3; ++i) {
        fn_801C8C60((float *)&offsets.v[i], (float *)(a + 0x60), (float *)&position);
        fn_8006D890(actor, position, scales.v[i], ids.v[i]);
    }
    for (i = 0; i < 4; ++i) {
        fn_801C8C60((float *)&offsets.v[i], (float *)(a + 0x60), (float *)&position);
        fn_8006D890(actor, position, scales.v[i], ids.v[(fn_8019D630() & 1) + 3]);
    }
}

void fn_8006D6CC(void *actor)
{
    typedef ActorControllerPosition Position;
    typedef struct { Position v[5]; } OffsetTable;
    typedef struct { float v[5]; } ScaleTable;
    typedef struct { int v[5]; } IdTable;
    extern const OffsetTable lbl_801FBFE8;
    extern const ScaleTable lbl_801FBF00;
    extern const IdTable lbl_801FC024;
    extern const float lbl_801FC038[], lbl_801FC03C[];
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_8006D890(void *, Position, float, int);
    Position position;
    OffsetTable offsets = lbl_801FBFE8;
    ScaleTable scales = lbl_801FBF00;
    IdTable ids = lbl_801FC024;
    short i;
    char *effect;
    char *a = actor;

    fn_800067D0(*(signed char *)(a + 0x794),
        *(unsigned int *)(a + 0x8C) & 0x80000U,
        a + 0x60, a + 0x6C, 0, &position, 0, 0);
    effect = fn_800C513C(0x126, 1, (float *)&position);
    if (effect) {
        *(float *)(effect + 0x9C) = lbl_801FC038[0];
        *(float *)(effect + 0x98) = lbl_801FC03C[0];
    }
    for (i = 0; i < 5; ++i) {
        fn_801C8C60((float *)&offsets.v[i], (float *)(a + 0x60), (float *)&position);
        fn_8006D890(actor, position, scales.v[i], ids.v[i]);
    }
}

void fn_8006D890(void *actor, ActorControllerPosition position, float scale, int id)
{
    extern void *fn_800C513C(int, int, float *);
    extern int fn_8019D630(void);
    extern const float lbl_801FC040[], lbl_801FC044[];
    extern const float lbl_801FC050[], lbl_801FC054[], lbl_801FC058[];
    char *effect = fn_800C513C(id, 2, (float *)&position);
    if (effect) {
        *(unsigned char *)(effect + 0x24C) = *((unsigned char *)actor + 0x794);
        *(float *)(effect + 0xC4) = lbl_801FC040[0];
        *(float *)(effect + 0x70) = lbl_801FC044[0];
        *(unsigned int *)(effect + 0x248) |= 0x40000U;
        *(float *)(effect + 0x88) = ((fn_8019D630() & 3) - 2) * lbl_801FC050[0] * lbl_801FC054[0];
        if (position.y < lbl_801FC058[0])
            *(float *)(effect + 0x5C) = fn_8019D630() & 7;
        else
            *(float *)(effect + 0x5C) = (unsigned char)((unsigned int)fn_8019D630() % 10) + 15;
        *(float *)(effect + 0x60) = (unsigned char)((unsigned int)fn_8019D630() % 10) - 5;
        *(float *)(effect + 0x58) = (unsigned char)((unsigned int)fn_8019D630() % 20) - 10;
        *(float *)(effect + 0x88) = ((unsigned char)((unsigned int)fn_8019D630() % 20) - 10) * lbl_801FC050[0] * lbl_801FC054[0];
        *(float *)(effect + 0x84) = ((unsigned char)((unsigned int)fn_8019D630() % 20) - 10) * lbl_801FC050[0] * lbl_801FC054[0];
        *(float *)(effect + 0x98) = scale;
    }
}

void fn_8006DAE8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *memset_like();
    extern void fn_800E9730(void *, float *, int, int);
    extern void (*lbl_802194F0[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_8019C7CC(void *);
    extern void fn_8019C5C0(void *);
    extern void fn_800A26D0(void *);
    extern void fn_801A8DA8(void *);
    extern void fn_8018A990(int);
    extern int fn_8012A0C4(unsigned short, int);
    extern int fn_801208B0(int);
    extern void fn_800DD4C4(void *);
    extern const float lbl_801FC060[], lbl_801FC064[], lbl_801FC068[];
    extern const float lbl_801FC070[];
    unsigned char *a = actor;
    unsigned char *reference;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    float delta[3];
    short i;

    memset_like(delta, 0, 12);
    reference = lbl_802C6280;
    if (*(void **)(a + 0x304) == *(void **)(reference + 0x30C) &&
        *(float *)(reference + 0x64) == *(float *)(reference + 0x2D4)) {
        unsigned char *state = lbl_803381B0;
        *(unsigned int *)(a + 0xA14) |= 0x4000000U;
        *(unsigned int *)(state + 0xA8C) &= ~0x1000U;
    } else {
        if (*(unsigned int *)(a + 0xA14) & 0x4000000U)
            *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x1000U;
        if (*(float *)(reference + 0x64) == *(float *)(reference + 0x2D4)) {
            *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x1000U;
            *(unsigned int *)(a + 0xA14) &= ~0x4000000U;
        }
    }
    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0) {
        if (*(void **)(a + 0x1074) && *(void **)(a + 0x1060)) {
            if (!(*(unsigned int *)(a + 0x7A8) & 0x20U)) {
                *(float *)(a + 0x7EC) -= dt * lbl_801FC060[0];
                if (*(float *)(a + 0x7EC) < lbl_801FC064[0])
                    *(float *)(a + 0x7EC) = lbl_801FC064[0];
                *(float *)(*(unsigned char **)(a + 0x1060) + 0x64) += *(float *)(a + 0x7EC) * dt;
                delta[1] = *(float *)(a + 0x7EC) * dt;
                fn_800E9730(*(void **)(a + 0x304), delta, 1, 0);
            }
            if (*(float *)(*(unsigned char **)(a + 0x1060) + 0x64) <
                *(float *)(*(unsigned char **)(a + 0x1074) + 0x2D4) + lbl_801FC068[0]) {
                *(float *)(*(unsigned char **)(a + 0x1060) + 0x64) =
                    *(float *)(*(unsigned char **)(a + 0x1060) + 0x260) =
                    *(float *)(*(unsigned char **)(a + 0x1074) + 0x2D4) + lbl_801FC068[0];
                *(float *)(a + 0x2D4) = *(float *)(*(unsigned char **)(a + 0x1074) + 0x2D4);
                a[0x7E7] = *(float *)(a + 0x7F0) =
                    *(float *)(a + 0x7EC) = *(int *)(a + 0x7E8) = 0.0f;
            }
        }
        lbl_802194F0[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(a + 0x7A8) < 0) {
        void **children;
        i = 1;
        fn_8019C7CC(*(void **)(a + 0x1060));
        children = (void **)(a + 0x1060);
        for (; i <= 5; ++i)
            fn_8019C5C0(children[i]);
        *(unsigned int *)(lbl_803381B0 + 0xA78) &= ~0x800000U;
        fn_800A26D0(actor);
        fn_801A8DA8(actor);
        {
            unsigned char *state = lbl_803381B0;
            *(float *)(state + 0x1C00) = *(float *)(state + 0x1BFC) = lbl_801FC070[0];
            *(unsigned int *)(state + 0x104) &= ~0x8000U;
        }
        fn_8018A990(1);
        if (fn_8012A0C4((unsigned short)*(signed char *)(a + 0x795), 1))
            fn_801208B0(*(int *)(a + 0x800));
        if (fn_8012A0C4((unsigned short)*(signed char *)(a + 0x795), 2))
            fn_801208B0(*(int *)(a + 0x804));
        if (fn_8012A0C4((unsigned short)*(signed char *)(a + 0x795), 3))
            fn_801208B0(*(int *)(a + 0x808));
        fn_8019C5C0(actor);
    } else {
        fn_800DD4C4(actor);
    }
}

void fn_8006DDFC(void* actor)
{
}

void fn_8006DE00(void *actor)
{
    typedef struct { float x, y, z; } Position;
    typedef struct {
        int id, flags, kind, extra;
        float angle;
        int alpha;
        Position position;
        unsigned int attributes;
        unsigned char flag28, flag29, pad[2];
    } Descriptor;
    struct ActorPositions {
        unsigned char pad0[0x60];
        Position position60;
        unsigned char pad1[0x184 - 0x6C];
        Position position184;
        unsigned char pad2[0x19C - 0x190];
        Position position19c;
    };
    typedef struct { Descriptor entries[4]; } Four;
    struct Links { unsigned char pad[0x1060]; void *entries[6]; };
    extern const Four lbl_801FC074;
    extern const Descriptor lbl_801FC124, lbl_801FC150;
    extern const Position lbl_801FC17C;
    extern const float lbl_801FC188[], lbl_801FC18C[], lbl_801FC190[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80219448[];
    extern void *fn_800F4758(void *);
    extern void *fn_8009F350(void *);
    extern void *fn_8019D610(void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800DD9A0(void *, void *);
    struct ActorPositions *ap = actor;
    Four children = lbl_801FC074;
    Descriptor base = lbl_801FC124;
    Descriptor extra = lbl_801FC150;
    Position position = lbl_801FC17C;
    unsigned char *a = actor;
    unsigned char *parent, *child;
    unsigned char *scene = *(unsigned char **)(lbl_803381B0 + 0x1DDC);
    unsigned char *link1 = scene + 0x1E0;
    unsigned char *link2 = scene + 0x480;
    short i;

    *(unsigned int *)(a + 0x8C) = (*(unsigned int *)(a + 0x8C) & ~0x700U) | 0x40;
    *(float *)(a + 0x2E8) = lbl_801FC188[0];
    *(float *)(a + 0x70) = lbl_801FC18C[0];
    base.position = ap->position184;
    ap->position19c = ap->position60 = ap->position184 = position;
    *(unsigned int *)(a + 0x8C) &= ~0x40000U;
    parent = fn_800F4758(&base);
    if (parent) {
        fn_800EA618(a + 0x250, parent, 0);
        *(void **)(a + 0x1060) = parent;
        *(void **)(parent + 0x808) = a;
        for (i = 0; i <= 3; i++) {
            children.entries[i].flag28 = a[0x831];
            children.entries[i].position = *(Position *)((unsigned char *)fn_8019D610(*(void **)(a + 0x84), i + 1) + 0xA0);
            child = fn_8009F350(&children.entries[i]);
            if (child) {
                ((struct Links *)actor)->entries[i + 1] = child;
                *(Position *)(child + 0x7AC) = children.entries[i].position;
                *(void **)(child + 0x1060) = parent;
                *(void **)(child + 0x1064) = a;
                *(short *)(child + 0x9C) = i + 1;
            }
        }
        extra.flag28 = a[0x831];
        child = fn_8009F350(&extra);
        if (child) {
            *(void **)(child + 0x1060) = a;
            **(unsigned int **)(child + 0x304) &= ~0x4000000U;
            *(void **)(a + 0x1074) = child;
        }
        if (*(unsigned int *)link1 & 1)
            fn_800EA618(link1 + 0x28, parent, 0);
        if (*(unsigned int *)link2 & 1)
            fn_800EA618(link2 + 0x28, parent, 0);
        ++a[0x90];
        *(float *)(a + 0xA4) = lbl_801FC190[0];
        {
            unsigned char *state = lbl_803381B0;
            *(unsigned int *)(state + 0xA78) |= 0x800000U;
            if (!(*(unsigned int *)(state + 0xF4) & 0x10)) {
                fn_800DD9A0(actor, lbl_80219448);
                *(unsigned int *)(a + 0x8C) |= 0x10000U;
            }
        }
    }
}

typedef struct ControllerMotionVector { float x, y, z; } ControllerMotionVector;

void fn_8006E1C0(void *actor)
{
    typedef ControllerMotionVector Position;
    extern void *memset_like();
    extern const Position lbl_801FC194;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_80219368[];
    extern const float lbl_801FC1A0[], lbl_801FC1A4[], lbl_801FC1A8[];
    extern const float lbl_801FC1AC[], lbl_801FC1B0[], lbl_801FC1B4[];
    extern int fn_8012A0C4(unsigned short, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8018A114(float *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_8006EDB0(void *);
    extern void fn_8006F758(void *);
    extern void fn_8006FA2C(void *);
    extern void fn_8006E95C(void *);
    extern ControllerMotionVector fn_8006F674(void *, ControllerMotionVector, ControllerMotionVector);
    extern void fn_800E9730(void *, float *, int, int);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_80192638(void *, void *);
    unsigned char *a = actor;
    Position delta;
    void *d;
    Position offset;
    float dt;
    unsigned char *reference;
    unsigned char *state;
    signed char i;

    d = (void *)&delta;
    memset_like(d, 0, 12);
    state = lbl_803381B0;
    offset = lbl_801FC194;
    dt = *(float *)(state + 0x52484);
    reference = lbl_802C6280;
    *(Position *)(a + 0x7C4) = *(Position *)(*(unsigned char **)(a + 0x1060) + 0x19C);
    switch (a[0x91]) {
    case 0:
        break;
    case 1:
        if (!fn_8012A0C4((unsigned short)*(signed char *)(a + 0x795), 3) &&
            !fn_8012A0C4((unsigned short)*(signed char *)(a + 0x795), 2) &&
            !fn_8012A0C4((unsigned short)*(signed char *)(a + 0x795), 1))
            *(int *)(a + 0x800) = fn_80129E1C(actor, 1, 0);
        if (fn_8018A114((float *)(*(unsigned char **)(a + 0x1060) + 0x19C), 14)) {
            *(float *)(a + 0xA4) += dt * lbl_801FC1A0[0];
            if (*(float *)(a + 0xA4) < 18.0f)
                *(float *)(a + 0xA4) = 18.0f;
        }
        *(float *)(a + 0x270) += dt * lbl_801FC1A8[0];
        if (*(float *)(a + 0x270) > *(float *)(a + 0xA4))
            *(float *)(a + 0x270) = *(float *)(a + 0xA4);
        if (*(void **)(a + 0x304) != *(void **)(reference + 0x30C) &&
            !(*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x80000U)) {
            for (i = 0; i <= 3; ++i)
                fn_800DD9A0(actor, lbl_80219368 + i * 0x38);
        }
        fn_8006EDB0(actor);
        break;
    case 2:
        *(float *)(a + 0x270) -= dt * lbl_801FC1AC[0];
        if (*(float *)(a + 0x270) < lbl_801FC1B0[0]) {
            *(unsigned int *)(state + 0x118) |= 0x20;
            *(float *)(a + 0x270) = lbl_801FC1B0[0];
        }
        break;
    }
    fn_8006F758(actor);
    fn_8006FA2C(actor);
    fn_8006E95C(actor);
    if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x4000000U)
        *(unsigned int *)(lbl_803381B0 + 0x104) |= 0x8000;
    else
        *(unsigned int *)(lbl_803381B0 + 0x104) &= ~0x8000U;
    delta = *(Position *)(a + 0x268);
    delta.z *= dt;
    delta = fn_8006F674(*(void **)(a + 0x1060), delta,
                       *(Position *)(*(unsigned char **)(a + 0x1060) + 0x6C));
    fn_800E9730(*(void **)(a + 0x304), (float *)&delta, 1, 0);
    fn_801C8C60((float *)(a + 0x7B8), (float *)&delta, (float *)(a + 0x7B8));
    fn_800067D0(*(signed char *)(a + 0x794), 0x80000,
        *(unsigned char **)(a + 0x1060) + 0x60,
        *(unsigned char **)(a + 0x1060) + 0x6C, 0, (float *)&delta, 0, 0);
    fn_801C8C84((float *)&delta, (float *)(a + 0x7C4), (float *)(a + 0x7C4));
    *(float *)(a + 0x7B8) = lbl_801FC1B0[0];
    *(float *)(a + 0x7BC) = lbl_801FC1B0[0];
    if (*(float *)(reference + 0x70) > lbl_801FC1B4[0] &&
        reference[0x7E7] && *(float *)(reference + 0x7F0) > lbl_801FC1B0[0]) {
        *(float *)(a + 0x7C0) = lbl_801FC1B0[0];
        offset = *(Position *)(a + 0x7AC);
        *(Position *)(lbl_803381B0 + 0x524D8) = *(Position *)(a + 0x7AC);
        *(Position *)(lbl_803381B0 + 0x524E4) = *(Position *)(a + 0x7AC);
    }
    {
        Position first = *(Position *)(a + 0x7B8);
        Position second = offset;
        fn_80192638(&first, &second);
    }
    *(float *)(a + 0x7C0) = lbl_801FC1B0[0];
}

void fn_8006E5F4(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 0, 0);
}

void fn_8006E61C(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_80129D10(int, int);
    unsigned char *a = actor;
    Position position;
    void *effect;

    *(Position *)(a + 0x19C) = *(Position *)(*(unsigned char **)(a + 0x1060) + 0x19C);
    position = *(Position *)(a + 0x19C);
    position.x += 0.0f;
    position.y += 100.0f;
    position.z += 0.0f;
    effect = fn_800C513C(0x126, 0, (float *)&position);
    if (effect)
        fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 2, 15.0f, 0.0f, 0.0f);

    position = *(Position *)(a + 0x19C);
    position.x += 200.0f;
    position.y += 60.0f;
    position.z += 0.0f;
    effect = fn_800C513C(0x126, 0, (float *)&position);
    if (effect)
        fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 2, 10.0f, 0.0f, 0.0f);

    position = *(Position *)(a + 0x19C);
    position.x += -200.0f;
    position.y += 60.0f;
    position.z += 0.0f;
    effect = fn_800C513C(0x126, 0, (float *)&position);
    if (effect)
        fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 2, 10.0f, 0.0f, 0.0f);

    position = *(Position *)(a + 0x19C);
    position.x += 0.0f;
    position.y += 60.0f;
    position.z += 200.0f;
    effect = fn_800C513C(0x126, 0, (float *)&position);
    if (effect)
        fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 2, 10.0f, 0.0f, 0.0f);

    position = *(Position *)(a + 0x19C);
    position.x += 0.0f;
    position.y += 60.0f;
    position.z += -200.0f;
    effect = fn_800C513C(0x126, 0, (float *)&position);
    if (effect)
        fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 2, 10.0f, 0.0f, 0.0f);
    fn_80129D10(0, 0x71);
    *(unsigned int *)(a + 0x7A8) |= 0x80000000U;
}

void fn_8006E958(void* actor)
{
}

void fn_8006E95C(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern const Position lbl_801FC1D8[], lbl_801FC1E4[];
    extern unsigned char *lbl_803381B0;
    extern int fn_8018A114(float *, int);
    extern float fn_800E9124(float *, float *);
    extern void fn_8006FCE8(void *);
    extern int fn_80005378(int, int, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *state = lbl_803381B0;
    float dt = *(float *)(state + 0x52484);
    Position first = lbl_801FC1D8[0];
    Position second = lbl_801FC1E4[0];
    float difference, angle = 0.0f, height, height_diff;

    switch (a[0x92]) {
    case 0: case 1: case 2: case 3: case 4:
        ++a[0x92];
        break;
    case 5:
        if (!*(void **)(a + 0x1068) || !*(void **)(a + 0x106C) || *(int *)(a + 0xA14) < 0)
            break;
        if (fn_8018A114((float *)(*(unsigned char **)(a + 0x1060) + 0x19C), 6)) {
            *(unsigned int *)(a + 0xA14) |= 0x80000000U;
            ++a[0x92];
        }
        first.y = *(float *)(*(unsigned char **)(a + 0x1068) + 0x2D4);
        second.y = *(float *)(*(unsigned char **)(a + 0x106C) + 0x2D4);
        difference = first.y - *(float *)(*(unsigned char **)(a + 0x1074) + 0x2D4);
        if ((difference < angle ? -difference : difference) > 150.0f)
            first.y = *(float *)(*(unsigned char **)(a + 0x1074) + 0x2D4);
        difference = second.y - *(float *)(*(unsigned char **)(a + 0x1074) + 0x2D4);
        if ((difference < 0.0f ? -difference : difference) > 150.0f)
            second.y = *(float *)(*(unsigned char **)(a + 0x1074) + 0x2D4);
        angle = *(float *)(*(unsigned char **)(a + 0x1060) + 0x6C) + fn_800E9124((float *)&second, (float *)&first);
        if (angle > 0.017453292f) angle = 0.017453292f;
        if (angle < -0.017453292f) angle = -0.017453292f;
        *(float *)(*(unsigned char **)(a + 0x1060) + 0x6C) -= angle;
        height_diff = first.y - second.y;
        *(float *)(a + 0x9D4) = height_diff;
        height_diff /= 2.3f;
        height = *(float *)(*(unsigned char **)(a + 0x106C) + 0x2D4) + 200.0f + height_diff;
        if (*(float *)(*(unsigned char **)(a + 0x1060) + 0x64) < height) {
            *(float *)(*(unsigned char **)(a + 0x1060) + 0x64) = height;
            *(float *)(a + 0x7EC) = 0.0f;
        }
        if (*(float *)(*(unsigned char **)(a + 0x1060) + 0x68) > 20900.0f) a[0x91] = 2;
        break;
    case 6:
        if (*(float *)(a + 0x7EC) != angle) {
            if (!(*(unsigned int *)(state + 0xAA4) & 0x40000000U)) fn_8006FCE8(actor);
            if (!(*(unsigned int *)(a + 0xA14) & 0x40000000U)) *(float *)(a + 0xA4) = 18.0f;
        }
        if (fn_8018A114((float *)(*(unsigned char **)(a + 0x1060) + 0x19C), 13)) {
            *(unsigned int *)(a + 0xA14) |= 0x20000000U;
            *(float *)(a + 0xA4) = 8.0f;
        }
        if (!fn_8018A114((float *)(*(unsigned char **)(a + 0x1060) + 0x19C), 6)) {
            if (*(float *)(*(unsigned char **)(a + 0x106C) + 0x64) <= *(float *)(*(unsigned char **)(a + 0x106C) + 0x2D4) + 120.0f ||
                *(float *)(*(unsigned char **)(a + 0x1068) + 0x64) <= *(float *)(*(unsigned char **)(a + 0x1068) + 0x2D4) + 120.0f ||
                *(float *)(*(unsigned char **)(a + 0x1060) + 0x64) <= *(float *)(*(unsigned char **)(a + 0x1074) + 0x2D4) + 200.0f) {
                *(unsigned int *)(a + 0xA14) &= ~0x80000000U;
                a[0x92] = 5;
                *(float *)(a + 0xA4) = 8.0f;
                fn_80005378(2, 40, 60.0f);
                *(short *)(a + 0x9E) = 7;
                *(short *)(a + 0x9C) = 0;
                if ((*(unsigned int *)(a + 0xA14) & 0x20000000U) && (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x1000000U)) {
                    fn_80129E1C(actor, 4, 0);
                    *(short *)(a + 0x9C4) = 0;
                } else fn_800FE8C0(actor, 3, 0);
            }
            if (*(float *)(*(unsigned char **)(a + 0x1060) + 0x68) > 19000.0f &&
                *(float *)(*(unsigned char **)(a + 0x1060) + 0x64) < 0.0f) fn_800FE8C0(actor, 3, 0);
        }
        *(float *)(a + 0x7EC) += dt * 1.6f;
        break;
    }
}

void fn_8006EDB0(void *actor)
{
    typedef ControllerMotionVector Position;
    typedef struct { Position v[2]; } OffsetTable;
    extern const OffsetTable lbl_801FC224;
    extern unsigned char *lbl_803381B0;
    extern void *memset_like();
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8019CAC0(void *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_8006F3B0(void *);
    extern void fn_8006F880(void *);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern int fn_8018A114(float *, int);
    extern ControllerMotionVector fn_8006F674(void *, ControllerMotionVector, ControllerMotionVector);
    extern void fn_800E9730(void *, float *, int, int);
    extern void fn_8006F670(void *);
    typedef struct {
        unsigned char pad0[0x60]; Position position;
        unsigned char pad6C[0x18]; void *model;
        unsigned char pad88[0xA]; unsigned char state;
        unsigned char pad93[0x19]; float speed, counter;
        unsigned char padB4[0x250]; void *collision;
        unsigned char pad308[0x4B0]; Position accumulated;
        unsigned char pad7C4[0x28]; float velocity;
        unsigned char pad7F0[0x14]; int handle804, handle808;
        unsigned char pad80C[0x1D0]; float timer;
        unsigned char pad9E0[0x34]; unsigned int flags;
        unsigned char padA18[0x5A0]; void *effects[14];
        unsigned char padFF0[0x70]; unsigned char *linked;
    } Actor;
    Actor *a = actor;
    Position delta;
    float dt;
    Position result;
    OffsetTable offsets;
    Position jitter;
    void *d;
    unsigned char *effect;
    short i, j, k;

    d = (void *)&delta;
    memset_like(d, 0, 12);
    dt = *(float *)(lbl_803381B0 + 0x52484);
    memset_like(&result, 0, 12);
    offsets = lbl_801FC224;
    memset_like(&jitter, 0, 12);
    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x20000000U) {
        a->handle804 = fn_80129E1C(actor, 2, 0);
        for (i = 0; i < 2; ++i) {
            for (j = 0; j < 2; ++j) {
                if (a->effects[10 + i + j * 2]) {
                    for (k = 0; k <= 12; ++k) {
                        if (*(unsigned short *)((unsigned char *)a->effects[10 + i + j * 2] + 0x222) == k + 0x141) {
                            fn_8019CAC0(a->effects[10 + i + j * 2]);
                            a->effects[10 + i + j * 2] = 0;
                            break;
                        }
                    }
                }
                if (i == 0) offsets.v[j].x = 200.0f;
                else offsets.v[j].x = -200.0f;
                effect = fn_800C503C(0x141, 0x33, a->model, 0);
                if (effect) {
                    *(short *)(effect + 0xD4) = -1;
                    fn_801C8C60((float *)(effect + 0x40), (float *)&offsets.v[j], (float *)(effect + 0x40));
                    a->effects[10 + i + j * 2] = effect;
                }
            }
        }
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U) {
        if (!(a->flags & 0x40000000U)) {
            a->speed += dt * 0.04f;
            if (a->speed > 1.2f)
                a->speed = 1.2f;
        }
        fn_8006F3B0(actor);
    }
    if ((a->flags & 0x40000000U) ||
        !(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U)) {
        if (a->speed <= 0.0f) {
            a->timer = a->speed = 0.0f;
            a->counter += 1.0f;
            if (a->counter >= 3.0f) {
                i = fn_8019D630() & 1;
                j = fn_8019D630() & 1;
                effect = fn_800C503C(0x129, 1, a->model, 0);
                if (effect) {
                    if (i == 0) offsets.v[j].x = 200.0f;
                    else offsets.v[j].x = -200.0f;
                    fn_801C8C60((float *)(effect + 0x40), (float *)&offsets.v[j], (float *)(effect + 0x40));
                    *(float *)(effect + 0x60) -= 4.0f;
                }
                a->counter = 0.0f;
            }
        } else {
            if (!fn_8018A114((float *)(a->linked + 0x19C), 14) &&
                a->timer != 0.0f) {
                a->timer -= dt;
                if (a->timer >= 2.0f)
                    a->speed -= (a->speed / a->timer) * dt;
                else a->speed = 0.0f;
            }
            fn_8006F880(actor);
            fn_8006F3B0(actor);
        }
    }
    if (!(a->flags & 0x20000000U)) {
        delta.x = delta.y = 0.0f;
        if (a->flags & 0x40000000U)
            delta.z = a->speed * 30.0f * dt;
        else delta.z = a->speed * 20.0f * dt;
        /* The original motion path applies dt a second time here. */
        delta.z *= dt;
        result = fn_8006F674(a->linked, delta,
                            *(Position *)(a->linked + 0x6C));
        delta.z = result.z;
        fn_800E9730(a->collision, (float *)&delta, 1, 0);
        fn_801C8C60((float *)&a->accumulated, (float *)&delta, (float *)&a->accumulated);
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x10000000U)
        a->handle808 = fn_80129E1C(actor, 3, 0);
    if (!(a->flags & 0x40000000U)) {
        a->timer = 120.0f;
        if (a->speed >= 1.0f &&
            fn_8018A114((float *)(a->linked + 0x19C), 6) &&
            a->state == 6 &&
            (a->velocity < 0.0f ? -a->velocity : a->velocity) < 3.0f) {
            a->flags |= 0x40000000U;
            a->velocity = 13.0f;
            fn_8006F670(actor);
        }
    }
    if ((unsigned char)((unsigned int)fn_8019D630() % 3) == 0)
        jitter.x = fn_8019D704() * 10.0f * a->speed;
    if ((unsigned char)((unsigned int)fn_8019D630() % 3) == 0)
        jitter.z = fn_8019D704() * 10.0f * a->speed;
    jitter.y = 10.0f;
    a->position = jitter;
}

void fn_8006F3B0(void *actor)
{
    typedef struct { float x, y, z; } Position;
    typedef struct { Position v[2]; } OffsetTable;
    extern const OffsetTable lbl_801FC274;
    extern unsigned char *lbl_803381B0;
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_801C8C60(float *, float *, float *);
    extern int fn_8019D630(void);
    extern void fn_8019CAC0(void *);
    OffsetTable offsets = lbl_801FC274;
    typedef struct {
        unsigned char pad0[0x84]; void *model;
        unsigned char pad88[0x24]; float ac;
        unsigned char padB0[0x904]; short ids[4];
        unsigned char pad9BC[0x1C]; float timer;
        unsigned char pad9DC[0x5DC]; void *effects[4];
    } Actor;
    Actor *a = actor;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    typedef struct {
        unsigned char p0[0x78]; float field78;
        unsigned char p7C[0x1C]; float field98;
        unsigned char p9C[0x18]; float fieldB4;
        unsigned char pB8[0x170]; float field228;
    } Effect;
    Effect *effect;
    short i, j, k;
    int enabled = 1;
    int disabled;
    for (i = 0, disabled = 0; i < 2; ++i) {
        for (j = 0; j < 2; ++j) {
            if (i == 0) offsets.v[j].x = 200.0f;
            else offsets.v[j].x = -200.0f;
            if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U) &&
                (a->timer += dt) > 5.0f) {
                a->timer = 0.0f;
                effect = fn_800C503C(a->ids[j] + 0x2D6, (unsigned char)enabled, a->model, 0);
            } else {
                effect = fn_800C503C(a->ids[j] + 0x2D6, (unsigned char)disabled, a->model, 0);
            }
            if (effect) {
                *(unsigned int *)((unsigned char *)effect + 0xD0) |= 0x100090U;
                *(unsigned int *)((unsigned char *)effect + 0x10C) = 0x1040500;
                *(short *)((unsigned char *)effect + 0xD4) = -1;
                fn_801C8C60((float *)((unsigned char *)effect + 0x40),
                           (float *)&offsets.v[j],
                           (float *)((unsigned char *)effect + 0x40));
                effect->field78 = -1.5707963705062866f;
                effect->field98 = a->ac + 0.3f;
                effect->field228 = 2.0f;
                if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U)
                    effect->fieldB4 = 192.0f;
                else effect->fieldB4 = 224.0f;
                /* Advance the RNG even though this increment is always one. */
                a->ids[i + j * 2] += fn_8019D630() % 1 + 1;
                if (a->ids[i + j * 2] > 6)
                    a->ids[i + j * 2] = 0;
                if (a->effects[i + j * 2]) {
                    for (k = 0; k <= 6; ++k) {
                        if (*(unsigned short *)((unsigned char *)
                            a->effects[i + j * 2] + 0x222) == k + 0x2D6) {
                            fn_8019CAC0(a->effects[i + j * 2]);
                            a->effects[i + j * 2] = 0;
                            break;
                        }
                    }
                }
                a->effects[i + j * 2] = effect;
            }
        }
    }
}

void fn_8006F670(void* actor) {
}

ControllerMotionVector fn_8006F674(void *actor, ControllerMotionVector input,
                                ControllerMotionVector orientation)
{
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    ControllerMotionVector displacement = input;
    ControllerMotionVector rotation = orientation;
    float matrix[12];
    ControllerMotionVector angles = rotation;
    fn_800F89C4(matrix, &angles);
    fn_801C8A50(matrix, (float *)&displacement, (float *)&rotation);
    *(float *)((char *)actor + 0x60) += rotation.x;
    *(float *)((char *)actor + 0x64) += rotation.y;
    *(float *)((char *)actor + 0x68) += rotation.z;
    return rotation;
}

void fn_8006F758(void *actor)
{
    extern const ControllerMotionVector lbl_801FC17C;
    extern double func_801B527C(double);
    ControllerMotionVector reset = lbl_801FC17C;
    char *a = actor;

    if (*(short *)(a + 0x9C4) == 1) {
        float rotation = *(float *)(a + 0x6C);
        *(float *)(a + 0x6C) = rotation + func_801B527C(*(short *)(a + 0x9C) * 3.1415927f / 180.0f) * (double)0.009f;
        *(short *)(a + 0x9C) += *(short *)(a + 0x9E);
        if (*(short *)(a + 0x9C) > 360) {
            *(short *)(a + 0x9C) -= 360;
            *(short *)(a + 0x9E) += 10;
            if (*(short *)(a + 0x9E) > 29) {
                *(float *)(a + 0x6C) = 0.0f;
                *(short *)(a + 0x9C4) = 0;
                *(ControllerMotionVector *)(a + 0x60) = reset;
            }
        }
    }
}

void fn_8006F880(void *actor)
{
    typedef struct { float x, y, z; } Position;
    typedef struct { Position v[2]; } OffsetTable;
    extern const OffsetTable lbl_801FC2CC;
    extern unsigned char *lbl_803381B0;
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_801C8C60(float *, float *, float *);
    OffsetTable offsets = lbl_801FC2CC;
    unsigned char *a = actor;
    unsigned char *effect;
    short i;
    if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U)) {
        for (i = 0; i < 2; ++i) {
            if ((unsigned char)((unsigned int)fn_8019D630() % 5) == 0) {
                effect = fn_800C503C(0x12D, 0, *(void **)(a + 0x84), 0);
                if (effect) {
                    fn_800EA618(effect + 0x258, actor, -1);
                    offsets.v[i].y += fn_8019D704() * 50.0f;
                    fn_801C8C60((float *)(effect + 0x40), (float *)&offsets.v[i], (float *)(effect + 0x40));
                    *(unsigned int *)(effect + 0xD0) |= 0x80;
                    *(float *)(effect + 0x74) = -1.5707963705062866f;
                    *(float *)(effect + 0x78) = 3.1415927410125732f;
                    *(float *)(effect + 0x7C) = -1.5707963705062866f;
                    *(float *)(effect + 0x94) = *(float *)(a + 0xAC) + 3.5f;
                    *(float *)(effect + 0x98) = 8.0f;
                    *(unsigned int *)(effect + 0x10C) = 0x1040100;
                    *(float *)(effect + 0xC4) = 0.86f;
                    *(short *)(effect + 0xD4) = -1;
                }
            }
        }
    }
}

void fn_8006FA2C(void *actor)
{
    extern const ControllerMotionVector lbl_801FC2FC;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FC308[], lbl_801FC30C[], lbl_801FC310[];
    extern const float lbl_801FC314[], lbl_801FC318[], lbl_801FC31C[], lbl_801FC320[];
    extern const float lbl_801FC324[], lbl_801FC328[], lbl_801FC32C[], lbl_801FC330[];
    extern const float lbl_801FC334[], lbl_801FC338[], lbl_801FC33C[];
    extern const float lbl_801FC340[], lbl_801FC344[], lbl_801FC348[];
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_8006FCEC(int);
    ControllerMotionVector position = lbl_801FC2FC;
    unsigned char *a = actor;
    unsigned char *other = *(unsigned char **)(a + 0x1060);
    unsigned char *reference = lbl_802C6280;
    float distance;

    if (a[0x91] == 2)
        return;
    if ((*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x80000U) &&
        !(*(unsigned int *)(a + 0xA14) & 0x20000000U)) {
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U) {
            unsigned char *matrix = fn_8019D610(*(void **)(other + 0x84), 0);
            position.x = *(float *)(matrix + 0x60);
            position.y = *(float *)(matrix + 0x64) + lbl_801FC30C[0];
            position.z = *(float *)(matrix + 0x68) - lbl_801FC310[0];
            fn_801C8A50((float *)matrix, (float *)&position, (float *)&position);
            *(unsigned int *)(lbl_803381B0 + 0xA78) |= 0x400000U;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(position.x, position.y, position.z,
                        lbl_801FC314[0], lbl_801FC318[0], lbl_801FC31C[0]);
            {
                unsigned char *state = lbl_803381B0;
                *(float *)(state + 0x1C00) = *(float *)(state + 0x1BFC) = lbl_801FC320[0];
                *(unsigned int *)(state + 0xA78) |= 0x8000000U;
            }
            *(unsigned int *)(a + 0xA14) |= 0xA000000U;
        } else {
            float y;
            *(unsigned int *)(a + 0xA14) |= 0x8000000U;
            fn_800067D0(*(signed char *)(other + 0x794), 0x80000U,
                        other + 0x184, other + 0x190, &position, &position, 0, 0);
            fn_800050EC(0, 0, 1);
            y = position.y;
            if (y > lbl_801FC324[0])
                y = lbl_801FC324[0];
            fn_80004FF8(position.x, y, position.z,
                        lbl_801FC328[0], lbl_801FC32C[0], lbl_801FC330[0]);
            {
                unsigned char *state = lbl_803381B0;
                *(float *)(state + 0x1C00) = *(float *)(state + 0x1BFC) = lbl_801FC320[0];
                *(unsigned int *)(state + 0xA78) |= 0x8000000U;
                *(float *)(state + 0x1AF8) = position.y;
            }
        }
    } else if (*(unsigned int *)(a + 0xA14) & 0x8000000U) {
        fn_8006FCEC(1);
        *(unsigned int *)(a + 0xA14) &= ~0x8000000U;
    }
    if (!(*(unsigned int *)(a + 0xA14) & 0x20000000U) &&
        (distance = *(float *)(*(unsigned char **)(a + 0x1060) + 0x68) - *(float *)(reference + 0x68)) < lbl_801FC334[0] &&
        distance > lbl_801FC338[0]) {
        if (*(float *)(reference + 0x70) > lbl_801FC33C[0]) {
            unsigned char *state = lbl_803381B0;
            *(float *)(state + 0x1BAC) = lbl_801FC340[0];
            *(float *)(state + 0x1BC0) = lbl_801FC344[0];
        } else {
            unsigned char *state = lbl_803381B0;
            *(float *)(state + 0x1BAC) = lbl_801FC348[0];
            *(float *)(state + 0x1BC0) = lbl_801FC308[0];
        }
    } else {
        unsigned char *state = lbl_803381B0;
        *(float *)(state + 0x1BC8) = lbl_801FC308[0];
        *(float *)(state + 0x1BA8) = lbl_801FC308[0];
        *(float *)(state + 0x1BAC) = lbl_801FC308[0];
        *(float *)(state + 0x1BB4) = lbl_801FC308[0];
        *(float *)(state + 0x1BC0) = lbl_801FC308[0];
    }
}

void fn_8006FCE8(void* actor) {
}

void fn_8006FCEC(int mode)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern void fn_80005108(int, int);
    unsigned char *state;
    float reset;

    if (mode == 2)
        return;
    state = lbl_803381B0;
    *(unsigned int *)(state + 0xA78) &= 0xE5BFFFFFU;
    reset = 1.0f;
    *(float *)(state + 0x1BFC) = reset;
    *(float *)(state + 0x1C00) = reset;
    fn_80003480();
    if (mode == 0)
        fn_800050EC(0, 2, 0);
    else if (mode == 1)
        fn_800050EC(0, 2, 1);
    fn_80005108(0, 1);
}

void fn_8006FD88(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_80219544[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_8019C5C0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        a[0x15b] = 0;
    if (a[0x15b] == 0)
        lbl_80219544[a[0x90]](actor);
    else if (a[0x15b] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(a + 0x7a8) < 0)
        fn_8019C5C0(actor);
    else
        fn_800DD4C4(actor);
}

void fn_8006FE2C(void* actor)
{
}

void fn_8006FE30(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_8021950C[];

    *(unsigned int *)((char *)actor + 0x8C) &= ~0x1700U;
    if (*((unsigned char *)actor + 0x94) == 0x25) {
        *(unsigned int *)((char *)actor + 0x8C) |= 0x2000U;
        fn_800DD9A0(actor, lbl_8021950C);
    }
    *((unsigned char *)actor + 0x90) = 1;
}

void fn_8006FE90(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *a = actor;
    unsigned char *joint;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    if (*(unsigned char **)(a + 0x250)) {
        if (a[0x94] == 0x25) {
            *(float *)(a + 0x6C) += (*(float *)(a + 0xA4) - *(float *)(*(unsigned char **)(a + 0x250) + 0x68)) * 3.1415927410125732f / 180.0f;
        } else {
            *(float *)(a + 0x6C) += (*(float *)(a + 0xA4) - *(float *)(*(unsigned char **)(a + 0x250) + 0x68)) * 3.1415927410125732f / 180.0f;
        }
        *(float *)(a + 0xA4) = *(float *)(*(unsigned char **)(a + 0x250) + 0x68);
    }

    if (a[0x94] == 0x25) {
        unsigned char *other = *(unsigned char **)(a + 0x1060);
        *(float *)(a + 0x6C) += (*(float *)(a + 0xA4) - *(float *)(other + 0x68)) * 3.1415927410125732f / 180.0f;
        *(float *)(a + 0xA4) = *(float *)(other + 0x68);
        joint = fn_8019D610(*(void **)(*(unsigned char **)(a + 0x1064) + 0x84), *(short *)(a + 0x9C));
        *(float *)(a + 0xB0) = *(float *)(a + 0x64);
        *(Position *)(a + 0x60) = *(Position *)(joint + 0xA0);
        fn_801C8C60((float *)(a + 0x60), (float *)(*(unsigned char **)(a + 0x1064) + 0x7C4), (float *)(a + 0x60));
        *(float *)(a + 0x64) = *(float *)(a + 0xB0);
        *(float *)(a + 0x7EC) -= dt * 1.8f;
        if (*(float *)(a + 0x7EC) < -22.0f) *(float *)(a + 0x7EC) = -22.0f;
        *(float *)(a + 0x64) += *(float *)(a + 0x7EC) * dt;
        if (*(float *)(a + 0x64) < *(float *)(joint + 0xA4) - 35.0f)
            *(float *)(a + 0x64) = *(float *)(joint + 0xA4) - 35.0f;
        if (*(float *)(a + 0x64) < *(float *)(a + 0x2D4) + 85.0f) {
            *(float *)(a + 0x64) = *(float *)(a + 0x2D4) + 85.0f;
            *(float *)(a + 0x7EC) = 0.0f;
        }
    }
}

void fn_80070040(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 0, 0);
}

void fn_80070068(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 0, 0);
}

void fn_80070090(void* actor)
{
}
