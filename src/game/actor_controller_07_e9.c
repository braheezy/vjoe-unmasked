#include "include_asm.h"

void fn_8003D3CC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F9470[], lbl_801F9474[], lbl_801F9478[];
    extern void (*lbl_802169BC[])(unsigned char *);
    extern unsigned char lbl_80216A60[], lbl_80216AD0[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);

    *(float *)(a + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0) {
        if (*(float *)(a + 0x64) > *(float *)(a + 0x2E0)) {
            *(float *)(a + 0x260) = *(float *)(a + 0x2E0);
            *(float *)(a + 0x64) = *(float *)(a + 0x2E0);
        }
        if (!(*(unsigned int *)(a + 0x7A8) & 0x20)) {
            *(float *)(a + 0x7EC) -= step * lbl_801F9470[0];
            if (*(float *)(a + 0x7EC) < lbl_801F9474[0])
                *(float *)(a + 0x7EC) = lbl_801F9474[0];
            *(float *)(a + 0x64) += *(float *)(a + 0x7EC) * step;
        }
        if (*(float *)(a + 0x64) < *(float *)(a + 0x2D4) &&
            !(*(unsigned int *)(a + 0x7A8) & 0x40)) {
            *(float *)(a + 0x260) = *(float *)(a + 0x2D4);
            *(float *)(a + 0x64) = *(float *)(a + 0x2D4);
            *(unsigned int *)(a + 0x7E8) = 0;
            *(float *)(a + 0x7EC) = lbl_801F9478[0];
            *(float *)(a + 0x7F0) = lbl_801F9478[0];
            a[0x7E7] = 0;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000))
            lbl_802169BC[a[0x90]](actor);
        else
            a[0x830] = 0;
        if (*(unsigned int *)(a + 0x7A8) & 1)
            *(float *)(a + 0x60) = lbl_801F9478[0];
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(a + 0x7A8) & 0x10)) {
            fn_800DD9A0(actor, lbl_80216A60);
            fn_800DD9A0(actor, lbl_80216AD0);
        }
        fn_800DD4C4(actor);
    }
}

extern unsigned char *lbl_803381B0;

extern int fn_8019D630(void);

extern int fn_80129E1C(void *actor, int sound, int mode);

extern void fn_800A270C(void *actor, int damage);

extern void fn_800FE8C0(void *actor, int state, int action);

void fn_8003D574(unsigned char *a) {
    if (*(short *)(a + 0x6EA)) {
        if (fn_8019D630() & 1) {
            switch ((int)(fn_8019D630() & 3)) {
            case 0: fn_80129E1C(a, 0x10, 0); break;
            case 1: fn_80129E1C(a, 0x11, 0); break;
            case 2: fn_80129E1C(a, 0x12, 0); break;
            default: fn_80129E1C(a, 0x10, 0); break;
            }
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x49000000) fn_800A270C(a, 0xA);
        else fn_800A270C(a, 0x1E);
        if (*(short *)(a + 0xFAC) <= 0) fn_800FE8C0(a, 6, 0);
    }
}

void fn_8003D664(unsigned char *a)
{
    extern unsigned char lbl_8021696C[], lbl_802169F0[], lbl_80216A28[];
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800E6EAC(int, int, int, int, float, int, float, float, float, void *);
    extern void fn_800A3118(void *);
    extern void fn_801A8D30(void *, float);
    unsigned char *child;

    *(float *)(a + 0x2E8) = 1000.0f;
    *(unsigned int *)(a + 0xB8C) = *(unsigned int *)(a + 0x168);
    *(unsigned short *)(a + 0xFAE) = *(unsigned short *)(a + 0xFAC) = 6000;
    if (lbl_803381B0[0xF1] == 2)
        *(unsigned short *)(a + 0xFAC) = 9000;
    if (lbl_803381B0[0xF1] == 3)
        *(unsigned short *)(a + 0xFAC) *= 2;
    *(unsigned short *)(a + 0xFAE) = *(unsigned short *)(a + 0xFAC);
    *(unsigned short *)(a + 0x2CA) = 2;
    *(void **)(a + 0xE4) = lbl_8021696C;
    fn_800DD9A0(a, lbl_802169F0);
    fn_800DD9A0(a, lbl_80216A28);
    *(unsigned int *)(a + 0x17C) &= 0xFE73FFFF;
    fn_800A42C4(a, 0x80000006, 0, 1, 0);
    if (a[0x95] == 0) {
        child = fn_8009F3C4(-1, 0x2B707, 0x6C, 0, 0.0f, 255,
                            0.0f, 0.0f, -20.0f, 0x202, 255, 0);
        if (child) {
            fn_800EA618(child + 0x250, a, 1);
            *(unsigned int *)(child + 0x178) |= 0x80000;
        }
        child = fn_8009F3C4(-1, 0x2B007, 0x6D, 1, 0.0f, 255,
                            0.0f, 0.0f, -20.0f, 0x202, 255, 0);
        if (child) {
            fn_800EA618(child + 0x250, a, 1);
            *(unsigned int *)(child + 0x178) |= 0x80000;
        }
    }
    *(void **)(a + 0xB28) = fn_800E6EAC(1, 7, 2, 0, 0.0f, 0,
                                        0.0f, 0.0f, 0.0f, a);
    *(void **)(a + 0xB2C) = fn_800E6EAC(1, 7, 3, 0, 0.0f, 0,
                                        0.0f, 0.0f, 0.0f, a);
    fn_800A3118(a);
    fn_800FE8C0(a, 1, 1);
    *(float *)(a + 0x78) = 1.2f;
    *(float *)(a + 0x7C) = 1.2f;
    *(float *)(a + 0x80) = 1.2f;
    fn_801A8D30(a, 1.5f);
}

void fn_8003D8B8(unsigned char *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern void (*lbl_802169D8[])(unsigned char *);
    extern const float lbl_801F9490[], lbl_801F9494[];
    extern unsigned char lbl_80216B08[];
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_8003B5FC(void *, int, int, int, int, int);
    extern void *fn_800DD9A0(void *, void *);
    typedef struct { unsigned char pad[0x19C]; Vector position; } ActorPosition;
    Vector position;

    position = ((ActorPosition *)actor)->position;
    *(unsigned short *)(actor + 0xD8) &= 0xFEFF;
    lbl_802169D8[actor[0x91]](actor);
    if (actor[0x1041] == 1) {
        position.x = lbl_801F9490[0];
        position.y = lbl_801F9494[0];
        position.z = lbl_801F9490[0];
        fn_800067D0(*(signed char *)(actor + 0x794),
            *(unsigned int *)(actor + 0x8C) & 0x80000u,
            actor + 0x60, actor + 0x6C, &position, &position, 0, 0);
        fn_8003B5FC(&position, 2, 40, 60, 40, 0x248);
        fn_800DD9A0(actor, lbl_80216B08);
    }
}

void fn_8003D9A8(unsigned char *a)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern float fn_800E91BC(void *, void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern float func_801B5C1C(float);
    extern const float lbl_801F9498[], lbl_801F949C[], lbl_801F94A0[], lbl_801F94A4[];
    extern const float lbl_801F94A8[], lbl_801F94AC[], lbl_801F94B0[], lbl_801F94B4[];
    extern const float lbl_801F94B8[], lbl_801F94BC[], lbl_801F94C0[], lbl_801F94C4[];
    extern const float lbl_801F94C8[], lbl_801F94CC[], lbl_801F94D0[], lbl_801F94D4[];
    extern const float lbl_801F94D8[], lbl_801F94DC[], lbl_801F94E0[], lbl_801F94E4[], lbl_801F94E8[];
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);
    unsigned char *target = lbl_802C6280;
    float position[4], rotation[4];
    float heading;
    switch (a[0x92]) {
    case 0:
        *(float *)(context + 0x1BC8) = lbl_801F9498[0];
        *(float *)(context + 0x1BBC) = lbl_801F949C[0];
        *(float *)(context + 0x1BA8) = lbl_801F94A0[0];
        *(unsigned int *)(context + 0xA78) &= ~0x800000u;
        fn_800A42C4(a, 0x80000004, 0, 1, 4);
        *(float *)(a + 0xA4) = lbl_801F94A4[0];
        fn_80129E1C(a, 1, 0);
        *(float *)(a + 0x2EC) = lbl_801F94A8[0];
        *(unsigned int *)(a + 0x7A8) |= 0x20;
        *(unsigned int *)(a + 0x7A8) &= ~1u;
        a[0x92]++;
        a[0x93] = 0;
    case 1:
        fn_800067D0(*(signed char *)(a + 0x794), *(unsigned int *)(a + 0x8C) & 0x80000u,
            a + 0x60, a + 0x6C, 0, position, rotation, 0);
        heading = fn_800E91BC(position, lbl_803381B0 + 0x19E8);
        *(float *)(a + 0x70) += fn_800E93E8(rotation[1], heading + lbl_801F94AC[0], step * lbl_801F94B0[0]);
        while (*(float *)(a + 0x70) >= lbl_801F94B4[0])
            *(float *)(a + 0x70) -= lbl_801F94B8[0];
        while (*(float *)(a + 0x70) <= lbl_801F94BC[0])
            *(float *)(a + 0x70) += lbl_801F94B8[0];
        fn_800E36CC(a);
        *(float *)(a + 0x60) += func_801B5C1C(*(float *)(a + 0x7AC)) * lbl_801F94C0[0] * step;
        *(float *)(a + 0x7AC) += step * lbl_801F94C4[0];
        if (*(float *)(a + 0x60) < lbl_801F94A4[0])
            *(float *)(a + 0x60) = lbl_801F94A4[0];
        if (*(float *)(a + 0x60) > lbl_801F94C8[0])
            *(float *)(a + 0x60) = lbl_801F94C8[0];
        *(float *)(a + 0x64) += func_801B5C1C(*(float *)(a + 0x7B0)) * lbl_801F94CC[0] * step;
        *(float *)(a + 0x7B0) += step * lbl_801F94D0[0];
        *(float *)(a + 0x68) += func_801B5C1C(*(float *)(a + 0x7B4)) * lbl_801F94D4[0] * step;
        *(float *)(a + 0x7B4) += step * lbl_801F94D8[0];
        if (*(float *)(a + 0x68) > *(float *)(target + 0x68) + lbl_801F94DC[0])
            *(float *)(a + 0x68) -= lbl_801F94E0[0];
        if (*(float *)(a + 0x68) < *(float *)(target + 0x68) - lbl_801F94DC[0])
            *(float *)(a + 0x68) += lbl_801F94E0[0];
        *(float *)(a + 0xA4) += step;
        if (*(float *)(a + 0xA4) >= lbl_801F94E4[0]) {
            if (a[0x7D1] & 1)
                fn_800FE8C0(a, 1, 3);
            else
                fn_800FE8C0(a, 1, 4);
        } else if (*(float *)(a + 0x64) < lbl_801F94E8[0]) {
            fn_800FE8C0(a, 1, 1);
        }
        break;
    }
    if (*(float *)(a + 0x70) > lbl_801F94A8[0])
        *(unsigned short *)(a + 0xD8) |= 0x100;
    else
        *(unsigned short *)(a + 0xD8) &= 0xFEFF;
}

void fn_8003DD30(unsigned char *a)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern float func_801B5C1C(float);
    extern float func_801B5D1C(float);
    extern const float lbl_801F94EC[], lbl_801F94F0[], lbl_801F94F4[];
    extern const float lbl_801F94F8[], lbl_801F94FC[], lbl_801F9500[];
    extern const float lbl_801F9504[], lbl_801F9508[], lbl_801F950C[], lbl_801F9510[];
    extern const float lbl_801F9514[], lbl_801F9518[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;

    switch (a[0x92]) {
    case 0:
        fn_800A42C4(a, 0x80000004, 0, 1, 3);
        *(float *)(a + 0xA4) = lbl_801F94EC[0];
        if (fn_8019D630() & 1)
            fn_80129E1C(a, 0, 0);
        else
            fn_80129E1C(a, 1, 0);
        a[0x92]++;
        a[0x93] = 0;
    case 1:
        *(float *)(a + 0x70) += fn_800E9358(a + 0x60, target + 0x60,
            *(float *)(a + 0x70) - lbl_801F94F0[0], step * lbl_801F94F4[0]);
        while (*(float *)(a + 0x70) >= lbl_801F94F8[0])
            *(float *)(a + 0x70) -= lbl_801F94FC[0];
        while (*(float *)(a + 0x70) <= lbl_801F9500[0])
            *(float *)(a + 0x70) += lbl_801F94FC[0];
        fn_800E36CC(a);
        *(float *)(a + 0x68) += func_801B5C1C(*(float *)(a + 0x7B4)) * lbl_801F9504[0] * step;
        *(float *)(a + 0x7B4) += step * lbl_801F9508[0];
        *(float *)(a + 0x60) += lbl_801F950C[0];
        if (*(float *)(a + 0x60) >= lbl_801F9510[0])
            *(float *)(a + 0x60) = lbl_801F9510[0];
        *(float *)(a + 0x7B0) += step * lbl_801F9514[0];
        while (*(float *)(a + 0x7B0) >= lbl_801F94F8[0])
            *(float *)(a + 0x7B0) -= lbl_801F94FC[0];
        while (*(float *)(a + 0x7B0) <= lbl_801F9500[0])
            *(float *)(a + 0x7B0) += lbl_801F94FC[0];
        *(float *)(a + 0x64) += func_801B5D1C(*(float *)(a + 0x7B0)) * lbl_801F9518[0];
        *(float *)(a + 0x64) += lbl_801F9504[0];
        if (*(float *)(a + 0x64) >= lbl_801F9510[0])
            *(float *)(a + 0x64) = lbl_801F9510[0];
        *(float *)(a + 0xAC) += step;
        if (*(float *)(a + 0x60) >= lbl_801F9510[0] && *(float *)(a + 0x64) >= lbl_801F9510[0]) {
            if (*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x20000000)
                fn_800FE8C0(a, 1, 2);
            else
                fn_800FE8C0(a, 1, 0);
        }
        break;
    }
}

void fn_8003E024(unsigned char *a)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8003B2D8(void *, int);
    extern void fn_8003629C(unsigned char *, void (*)(void *, int), int, unsigned int);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern float fn_8019D704(void);
    extern void fn_8003BCFC(unsigned char *);
    extern float func_801B5D1C(float);
    extern const float lbl_801F951C[], lbl_801F9520[], lbl_801F9524[], lbl_801F9528[], lbl_801F952C[];
    extern const float lbl_801F9530[], lbl_801F9534[], lbl_801F9538[], lbl_801F953C[], lbl_801F9540[], lbl_801F9544[];
    extern const float lbl_801F9548[], lbl_801F954C[], lbl_801F9550[], lbl_801F9554[];
    extern const float lbl_801F9558[], lbl_801F955C[], lbl_801F9560[], lbl_801F9564[];
    unsigned char *context = lbl_803381B0;
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(context + 0x52484);
    unsigned char *animation = a + 0xCC;
    float random;

    switch (a[0x92]) {
    case 0:
        fn_800A42C4(a, 0x8000000C, 0, 0, 4);
        fn_80129E1C(a, 7, 0);
        a[0x830] = 0xF0;
        fn_8003629C(a, fn_8003B2D8, 1000, 0);
        a[0x7D0] = 0;
        *(float *)(a + 0xB0) = lbl_801F951C[0];
        *(float *)(a + 0x2EC) = lbl_801F951C[0];
        a[0x92]++;
    case 1:
        *(float *)(a + 0x70) += fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2EC), step * lbl_801F9520[0]);
        while (*(float *)(a + 0x70) >= lbl_801F9524[0])
            *(float *)(a + 0x70) -= lbl_801F9528[0];
        while (*(float *)(a + 0x70) <= lbl_801F952C[0])
            *(float *)(a + 0x70) += lbl_801F9528[0];
        if (fn_800E36CC(a)) {
            if (a[0x7D1] & 1)
                fn_800FE8C0(a, 1, 3);
            else
                a[0x92]++;
        }
        if (*(float *)(animation + 0x28) == lbl_801F9530[0]) {
            fn_800F47C8(-1, 0x40007, 150, 0, lbl_801F951C[0], 255, lbl_801F951C[0], lbl_801F951C[0],
                *(float *)(target + 0x68) - lbl_801F9534[0] + lbl_801F951C[0], 0x202, 0);
            fn_800F47C8(-1, 0x40007, 150, 0, lbl_801F951C[0], 255, lbl_801F951C[0], lbl_801F951C[0],
                *(float *)(target + 0x68) - lbl_801F9534[0] + lbl_801F9538[0], 0x202, 0);
            fn_800F47C8(-1, 0x40007, 150, 0, lbl_801F951C[0], 255, lbl_801F951C[0], lbl_801F951C[0],
                *(float *)(target + 0x68) - lbl_801F9534[0] + lbl_801F953C[0], 0x202, 0);
            fn_800F47C8(-1, 0x40007, 150, 0, lbl_801F951C[0], 255, lbl_801F951C[0], lbl_801F951C[0],
                *(float *)(target + 0x68) - lbl_801F9534[0] + lbl_801F9540[0], 0x202, 0);
            fn_800F47C8(-1, 0x40007, 150, 0, lbl_801F951C[0], 255, lbl_801F951C[0], lbl_801F951C[0],
                *(float *)(target + 0x68) - lbl_801F9534[0] + lbl_801F9544[0], 0x202, 0);
            fn_80129E1C(a, 0x22, 0);
            fn_80129E1C(a, 0x23, 0);
        }
        break;
    case 2:
        if (!(*(unsigned int *)(context + 0xAAC) & 0x20000000)) {
            random = fn_8019D704() * lbl_801F9548[0];
            if (random <= 0.0f) random -= lbl_801F954C[0];
            else random += lbl_801F954C[0];
            a[0x7D3]++;
            if (a[0x7D3] > 4) {
                fn_8009F3C4(-1, 0x6B707, 0xDD, 0, 0.0f, 255,
                    0.0f, lbl_801F9554[0], random + lbl_801F9550[0], 0x202, 0, 0);
                a[0x7D3] = 0;
            } else {
                fn_8009F3C4(-1, 0x6B707, 0xDD, 0, 0.0f, 255,
                    0.0f, lbl_801F9554[0], random + lbl_801F9550[0], 0x202, 255, 0);
            }
        }
        *(unsigned int *)(lbl_803381B0 + 0xAAC) |= 0x20000000;
        a[0x830] = 0;
        fn_8003BCFC(a);
        *(float *)(a + 0xAC) = 0.0f;
        a[0x92]++;
    case 3:
        *(float *)(a + 0x60) += lbl_801F9558[0];
        if (*(float *)(a + 0x60) >= lbl_801F9538[0])
            *(float *)(a + 0x60) = lbl_801F9538[0];
        *(float *)(a + 0x7B0) += step * lbl_801F955C[0];
        while (*(float *)(a + 0x7B0) >= lbl_801F9524[0])
            *(float *)(a + 0x7B0) -= lbl_801F9528[0];
        while (*(float *)(a + 0x7B0) <= lbl_801F952C[0])
            *(float *)(a + 0x7B0) += lbl_801F9528[0];
        *(float *)(a + 0x64) += func_801B5D1C(*(float *)(a + 0x7B0)) * lbl_801F9560[0];
        if (*(float *)(a + 0x60) >= lbl_801F9538[0]) {
            *(float *)(a + 0xAC) = lbl_801F951C[0];
            a[0x92]++;
        }
        break;
    case 4:
        *(float *)(a + 0xAC) += step;
        if (*(float *)(a + 0xAC) >= lbl_801F9564[0])
            fn_800FE8C0(a, 1, 4);
        break;
    }
}

void fn_8003E5E4(unsigned char *a)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8003BCFC(unsigned char *);
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);
    unsigned char *child;
    float turn;
    float scene_parameter;

    switch (a[0x92]) {
    case 0: {
        unsigned char *scene;
        fn_800A42C4(a, 0x8000000B, 0, 0, 4);
        scene = lbl_803381B0;
        *(unsigned int *)(scene + 0xA78) |= 0x800000;
        scene_parameter = 420.0f;
        *(float *)(scene + 0x1BBC) = 0.101647004f;
        *(float *)(scene + 0x1BA8) = 110.0f;
        *(float *)(scene + 0x1BC8) = scene_parameter;
        child = fn_8009F3C4(-1, 0x2B707, 0x6E, 0, 0.0f, 255,
            0.0f, 0.0f, 0.0f, 0x202, 255, 0);
        if (child) {
            fn_800EA618(child + 0x250, a, 7);
            child[0x7D8] = a[0x90];
            child[0x7D9] = a[0x91];
            child[0x7DA] = a[0x92];
            child[0x7DB] = a[0x93];
            *(unsigned int *)(child + 0x178) |= 0x80000;
        }
        fn_80129E1C(a, 8, 0);
        *(float *)(a + 0x2EC) = 0.0f;
        a[0x92]++;
    }
    case 1:
        turn = fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2EC), step * 0.10471976f);
        *(float *)(a + 0x70) += turn;
        while (*(float *)(a + 0x70) >= 3.1415927f)
            *(float *)(a + 0x70) -= 6.2831855f;
        while (*(float *)(a + 0x70) <= -3.1415927f)
            *(float *)(a + 0x70) += 6.2831855f;
        if (*(float *)(a + 0x64) >= 200.0f)
            *(float *)(a + 0x64) -= 2.0f;
        if (fn_800E36CC(a) && turn == 0.0f)
            a[0x92]++;
        break;
    case 2:
        *(unsigned int *)(context + 0xA90) |= 0x80000000;
        a[0x7D1]++;
        fn_80129E1C(a, 0x16, 0);
        fn_80129E1C(a, 0x17, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            620.0f, 50.0f, 3000.0f, 0x100501, 255, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            520.0f, 60.0f, 3050.0f, 0x100501, 255, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            620.0f, 60.0f, 2950.0f, 0x100501, 255, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            500.0f, 50.0f, 3100.0f, 0x100501, 255, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            570.0f, 50.0f, 2900.0f, 0x100501, 255, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            920.0f, 170.0f, 3000.0f, 0x100501, 255, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            820.0f, 180.0f, 3050.0f, 0x100501, 255, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            920.0f, 180.0f, 2950.0f, 0x100501, 255, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            800.0f, 170.0f, 3100.0f, 0x100501, 255, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            870.0f, 160.0f, 2900.0f, 0x100501, 255, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            1020.0f, 50.0f, 3000.0f, 0x100501, 255, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            920.0f, 60.0f, 3050.0f, 0x100501, 255, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            920.0f, 60.0f, 2950.0f, 0x100501, 255, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            900.0f, 50.0f, 3100.0f, 0x100501, 255, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 255,
            970.0f, 50.0f, 2900.0f, 0x100501, 255, 0);
        a[0x830] = 0;
        fn_8003BCFC(a);
        *(float *)(a + 0xAC) = 0.0f;
        a[0x92]++;
    case 3:
        *(float *)(a + 0xAC) += step;
        if (*(float *)(a + 0xAC) >= 60.0f)
            fn_800FE8C0(a, 1, 5);
        break;
    }
}

void fn_8003ECA0(unsigned char *a)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern float fn_800E91BC(void *, void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern float func_801B5D1C(float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_8003BCFC(unsigned char *);
    extern const float lbl_801F95E8[], lbl_801F95EC[], lbl_801F95F0[], lbl_801F95F4[], lbl_801F95F8[];
    extern const float lbl_801F9600[], lbl_801F9604[], lbl_801F9608[], lbl_801F960C[];
    extern const float lbl_801F9610[], lbl_801F9614[], lbl_801F9618[], lbl_801F9628[], lbl_801F962C[], lbl_801F9630[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    float position[4], rotation[4];
    float heading;
    unsigned char *child;

    fn_800067D0(*(signed char *)(a + 0x794), *(unsigned int *)(a + 0x8C) & 0x80000u,
        a + 0x60, a + 0x6C, 0, position, rotation, 0);
    heading = fn_800E91BC(position, lbl_803381B0 + 0x19E8);
    *(float *)(a + 0x70) += fn_800E93E8(rotation[1], heading + lbl_801F95E8[0], step * lbl_801F95EC[0]);
    while (*(float *)(a + 0x70) >= lbl_801F95F0[0])
        *(float *)(a + 0x70) -= lbl_801F95F4[0];
    while (*(float *)(a + 0x70) <= lbl_801F95F8[0])
        *(float *)(a + 0x70) += lbl_801F95F4[0];
    switch (a[0x92]) {
    case 0:
        fn_800A42C4(a, 0x80000004, 0, 0, 9);
        *(unsigned int *)(a + 0x7A8) &= ~1u;
        *(unsigned int *)(a + 0x7A8) |= 0x20;
        if (fn_8019D630() & 1)
            fn_80129E1C(a, 4, 0);
        else if (fn_8019D630() & 1)
            fn_80129E1C(a, 5, 0);
        else
            fn_80129E1C(a, 6, 0);
        *(float *)(a + 0xA4) = 0.0f;
        a[0x92]++;
    case 1:
        fn_800E36CC(a);
        *(float *)(a + 0x60) += lbl_801F9600[0];
        if (*(float *)(a + 0x60) >= lbl_801F9604[0])
            *(float *)(a + 0x60) = lbl_801F9604[0];
        *(float *)(a + 0x7B0) += step * lbl_801F9608[0];
        while (*(float *)(a + 0x7B0) >= lbl_801F95F0[0])
            *(float *)(a + 0x7B0) -= lbl_801F95F4[0];
        while (*(float *)(a + 0x7B0) <= lbl_801F95F8[0])
            *(float *)(a + 0x7B0) += lbl_801F95F4[0];
        *(float *)(a + 0x64) += func_801B5D1C(*(float *)(a + 0x7B0)) * lbl_801F960C[0];
        if (*(float *)(a + 0x64) >= lbl_801F9604[0])
            *(float *)(a + 0x64) -= lbl_801F9610[0];
        *(float *)(a + 0xAC) += step;
        if (*(float *)(a + 0x60) >= lbl_801F9604[0])
            a[0x92]++;
        break;
    case 2:
        fn_800A42C4(a, 0x80000008, 0, 0, 3);
        a[0x7D1]++;
        fn_80129E1C(a, 9, 0);
        a[0x92]++;
    case 3:
        *(float *)(a + 0x7B0) += step * lbl_801F9608[0];
        while (*(float *)(a + 0x7B0) >= lbl_801F95F0[0])
            *(float *)(a + 0x7B0) -= lbl_801F95F4[0];
        while (*(float *)(a + 0x7B0) <= lbl_801F95F8[0])
            *(float *)(a + 0x7B0) += lbl_801F95F4[0];
        *(float *)(a + 0x64) += func_801B5D1C(*(float *)(a + 0x7B0)) * lbl_801F9614[0];
        if (fn_800E36CC(a))
            a[0x92]++;
        break;
    case 4:
        fn_800A42C4(a, 0x80000009, 0, 1, 1);
        child = fn_8009F3C4(-1, 0x2B707, 0x6E, 0, 0.0f, 255,
                            0.0f, 0.0f, 0.0f, 0x202, 255, 0);
        if (child) {
            fn_800EA618(child + 0x250, a, 7);
            child[0x7D8] = a[0x90];
            child[0x7D9] = a[0x91];
            child[0x7DA] = a[0x92];
            child[0x7DB] = a[0x93];
            *(unsigned int *)(child + 0x178) |= 0x80000;
        }
        a[0x7D2] = fn_8019D630() & 3;
        *(float *)(a + 0x7C4) = *(float *)(target + 0x2954);
        *(float *)(a + 0x7C8) = 0.0f;
        *(float *)(a + 0x7CC) = lbl_801F9618[0];
        a[0x93] = *(short *)(a + 0xA2) = 0;
        a[0x92]++;
        fn_80129E1C(a, 0x22, 0);
        fn_80129E1C(a, 0x23, 0);
        if (a[0x7D2] != 3) {
            if (a[0x7D2] & 1)
                *(float *)(a + 0x7CC) += (float)(int)a[0x93] * lbl_801F9628[0] + lbl_801F962C[0];
            else
                *(float *)(a + 0x7CC) += lbl_801F9630[0] - (float)(int)a[0x93] * lbl_801F9628[0];
        }
    case 5:
        if (fn_800E36CC(a)) {
            if (++*(short *)(a + 0xA2) > 1) {
                *(short *)(a + 0xA2) = 0;
                if (a[0x7D2] == 3) {
                    if (a[0x93] > 1) {
                        fn_800F47C8(-1, 0x40007, 150, 0, 0.0f, 255, 0.0f, 0.0f,
                            *(float *)(a + 0x7CC), 0x202, 0);
                    } else {
                        fn_800F47C8(-1, 0x40007, 150, 0, 0.0f, 255, 0.0f, 0.0f,
                            *(float *)(a + 0x7CC) - lbl_801F9630[0] + (float)(int)a[0x93] * lbl_801F9628[0], 0x202, 0);
                        fn_800F47C8(-1, 0x40007, 150, 0, 0.0f, 255, 0.0f, 0.0f,
                            *(float *)(a + 0x7CC) + lbl_801F9630[0] - (float)(int)a[0x93] * lbl_801F9628[0], 0x202, 0);
                    }
                    if (++a[0x93] > 2) {
                        a[0x830] = 0;
                        fn_8003BCFC(a);
                        fn_800FE8C0(a, 1, 0);
                    }
                } else {
                    if (a[0x7D2] & 1) {
                        *(float *)(a + 0x7C8) = *(float *)(a + 0x7C4) - *(float *)(target + 0x2954);
                        fn_800F47C8(-1, 0x40007, 150, 0, 0.0f, 255, 0.0f, 0.0f,
                            *(float *)(a + 0x7CC) + *(float *)(a + 0x7C8), 0x202, 0);
                        *(float *)(a + 0x7CC) += lbl_801F9628[0];
                    } else {
                        *(float *)(a + 0x7C8) = *(float *)(a + 0x7C4) - *(float *)(target + 0x2954);
                        fn_800F47C8(-1, 0x40007, 150, 0, 0.0f, 255, 0.0f, 0.0f,
                            *(float *)(a + 0x7CC) + *(float *)(a + 0x7C8), 0x202, 0);
                        *(float *)(a + 0x7CC) -= lbl_801F9628[0];
                    }
                    if (++a[0x93] > 4) {
                        a[0x830] = 0;
                        fn_8003BCFC(a);
                        fn_800FE8C0(a, 1, 0);
                    }
                }
            }
        }
        break;
    }
}

void fn_8003F4E0(unsigned char *a)
{
    typedef struct { float x, y, z; } Vector;
    extern const float lbl_801F9634[], lbl_801F9638[], lbl_801F963C[], lbl_801F9640[], lbl_801F9644[];
    extern const float lbl_801F9648[], lbl_801F964C[], lbl_801F9650[], lbl_801F9654[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float turn;
    unsigned char *child;
    switch (a[0x92]) {
    case 0:
        fn_800A42C4(a, 0x8000000D, 0, 0, 4);
        fn_80129E1C(a, 10, 0);
        *(float *)(a + 0x2EC) = lbl_801F9634[0];
        a[0x92]++;
    case 1:
        turn = fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2EC), step * lbl_801F9638[0]);
        *(float *)(a + 0x70) += turn;
        while (*(float *)(a + 0x70) >= lbl_801F963C[0])
            *(float *)(a + 0x70) -= lbl_801F9640[0];
        while (*(float *)(a + 0x70) <= lbl_801F9644[0])
            *(float *)(a + 0x70) += lbl_801F9640[0];
        if (fn_800E36CC(a) && turn == lbl_801F9634[0])
            a[0x92]++;
        *(float *)(a + 0x60) -= lbl_801F9648[0];
        if (*(float *)(a + 0x60) < lbl_801F9634[0])
            *(float *)(a + 0x60) = lbl_801F9634[0];
        if (*(float *)(a + 0x60) <= lbl_801F9634[0])
            a[0x92]++;
        break;
    case 2:
        *(float *)(a + 0xAC) = lbl_801F9634[0];
        child = fn_8009F3C4(-1, 0x6B707, 0x6E, 2, lbl_801F9634[0], 255,
                            lbl_801F9634[0], lbl_801F9634[0], lbl_801F9634[0], 0x202, 255, 0);
        if (child) {
            *(Vector *)(child + 0x60) = *(Vector *)(a + 0x60);
            *(float *)(child + 0x64) += lbl_801F964C[0];
            *(float *)(child + 0x68) -= lbl_801F9650[0];
            *(float *)(child + 0x60) = lbl_801F9634[0];
        }
        a[0x92]++;
    case 3:
        fn_800E36CC(a);
        *(float *)(a + 0xAC) += step;
        if (*(float *)(a + 0xAC) >= lbl_801F9654[0]) {
            if (a[0x7D1] & 1)
                fn_800FE8C0(a, 1, 3);
            else
                fn_800FE8C0(a, 1, 4);
        }
        break;
    }
}

void fn_8003F7A0(unsigned char *actor)
{
    typedef struct { float x, y, z; } Vector;
    typedef struct { unsigned char pad[0x19C]; Vector position; } ActorPosition;
    extern unsigned char lbl_802C6280[], lbl_80216B08[];
    extern const float lbl_801F9658[], lbl_801F965C[], lbl_801F9660[], lbl_801F9664[], lbl_801F9668[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8003BCFC(unsigned char *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_8003B5FC(void *, int, int, int, int, int);
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *other = lbl_802C6280;
    Vector position;

    position = ((ActorPosition *)actor)->position;
    *(float *)(actor + 0xB0) += *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x92]) {
    case 0:
        fn_80129E1C(actor, 3, 0);
        fn_800A42C4(actor, 0x8000000A, 0, 0, 3);
        if (*(float *)(other + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2EC) = lbl_801F9658[0];
        else
            *(float *)(actor + 0x2EC) = lbl_801F965C[0];
        *(unsigned int *)(actor + 0x8C) |= 0x800000;
        actor[0x92]++;
        if (*(float *)(actor + 0xB0) >= lbl_801F9660[0] &&
            !(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x20000000))
            fn_800FE8C0(actor, 1, 2);
    case 1:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            fn_8003BCFC(actor);
            *(unsigned int *)(actor + 0x8C) &= ~0x800000u;
            if (actor[0x7D0] > 5)
                fn_800FE8C0(actor, 1, 2);
            else
                fn_800FE8C0(actor, 1, 0);
        } else if (*(float *)(actor + 0xB0) >= lbl_801F9660[0]) {
            fn_800FE8C0(actor, 1, 2);
        }
        if (*(float *)(actor + 0x70) > lbl_801F9664[0])
            *(unsigned short *)(actor + 0xD8) |= 0x100;
        else
            *(unsigned short *)(actor + 0xD8) &= 0xFEFF;
        break;
    }
    if (actor[0x1041] == 1) {
        position.x = lbl_801F9658[0];
        position.y = lbl_801F9668[0];
        position.z = lbl_801F9658[0];
        fn_800067D0(*(signed char *)(actor + 0x794),
            *(unsigned int *)(actor + 0x8C) & 0x80000u,
            actor + 0x60, actor + 0x6C, &position, &position, 0, 0);
        fn_8003B5FC(&position, 2, 40, 60, 40, 0x248);
        fn_800DD9A0(actor, lbl_80216B08);
    }
}

void fn_8003F9F8(unsigned char *a)
{
    extern void fn_8019C444(void *);
    extern void fn_80036B1C(unsigned char *);
    extern float fn_800E9F74(float, int);
    extern float fn_8019D6A4(void);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_8019BF80(int);
    extern const float lbl_801F966C[], lbl_801F9670[], lbl_801F9674[], lbl_801F9678[], lbl_801F967C[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float position[3];
    unsigned char *effect;
    switch (a[0x92]) {
    case 0:
        fn_8019C444(*(void **)(a + 0xb28));
        if (a[0x94] == 12 && !(fn_8019D630() & 1))
            fn_8019D630();
        *(unsigned int *)(a + 0x7a8) |= 0x20;
        fn_80036B1C(a);
        a[0x92]++;
        break;
    case 1:
        *(unsigned int *)(a + 0x8c) &= 0xffff6ffb;
        *(unsigned int *)(a + 0x7a8) |= 0x10;
        *(float *)(a + 0xac) = lbl_801F966C[0];
        a[0x92]++;
        if (a[0x95] == 15)
            a[0x92]++;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        *(float *)(a + 0xac) = fn_800E9F74(*(float *)(a + 0xac) - step, 2);
        if (*(float *)(a + 0xac) <= lbl_801F966C[0]) {
            position[0] = lbl_801F9670[0];
            position[1] = fn_8019D6A4() * lbl_801F9674[0];
            position[2] = fn_8019D6A4() * lbl_801F9674[0];
            fn_800067D0(*(signed char *)(a + 0x794), *(unsigned int *)(a + 0x8c) & 0x80000u,
                        a + 0x60, a + 0x6c, position, position, 0, 0);
            effect = fn_800C513C(0x126, 1, position);
            if (effect) {
                *(void **)(a + 0x908) = effect;
                *(float *)(effect + 0x9c) = lbl_801F9678[0];
            }
            *(float *)(a + 0xac) = lbl_801F967C[0];
            fn_8019BF80(12);
            a[0x92]++;
        }
        break;
    case 11:
        *(unsigned int *)(a + 0x8c) &= 0xffff6fff;
        *(unsigned int *)(a + 0xa14) |= 0x40000;
        if (*(unsigned char **)(a + 0x1060)) {
            *(unsigned int *)(*(unsigned char **)(a + 0x1060) + 0xa14) &= ~0x40000u;
            *(void **)(a + 0x1060) = 0;
        }
        *(unsigned int *)(a + 0xa14) |= 0x20000;
        if (*(unsigned char **)(a + 0x1060)) {
            *(unsigned int *)(*(unsigned char **)(a + 0x1060) + 0xa14) &= ~0x20000u;
            *(void **)(a + 0x1060) = 0;
        }
        *(unsigned int *)(a + 0x7a8) |= 0x80000000;
        break;
    }
}

extern int fn_800E36CC(unsigned char *entity);

void fn_8003FC34(unsigned char *entity)
{
    fn_800E36CC(entity);
}

extern int fn_800E36CC(unsigned char *entity);

void fn_8003FC54(unsigned char *entity)
{
    fn_800E36CC(entity);
}

extern void fn_800E9668(void *object, float *input);

void fn_8003FC74(unsigned char *entity) {
    fn_800E36CC(entity);
    fn_800E9668(entity, (float *)(entity + 0x268));
}
