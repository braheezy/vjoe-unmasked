#include "include_asm.h"

void fn_8008C3EC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021BD4C[])(void *);
    extern unsigned char lbl_8021BD8C[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        a[0x15b] = 0;
    if (a[0x15b] == 0) {
        if (*(float *)(a + 0x64) > *(float *)(a + 0x2e0)) {
            *(float *)(a + 0x260) = *(float *)(a + 0x2e0);
            *(float *)(a + 0x64) = *(float *)(a + 0x2e0);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000))
            lbl_8021BD4C[a[0x90]](actor);
        else
            a[0x830] = 0;
        *(float *)(a + 0x60) = 0.0f;
    } else if (a[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(a + 0x7a8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(a + 0x7a8) & 0x10))
            fn_800DD9A0(actor, lbl_8021BD8C);
        fn_800DD4C4(actor);
    }
}

void fn_8008C4E4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A0C40(void *, void *, int, float);
    extern float func_801B5C1C(float);
    extern const float lbl_801FDCD4[], lbl_801FDCD8[], lbl_801FDCDC[], lbl_801FDCE0[], lbl_801FDCE4[];
    extern const float lbl_801FDCE8[], lbl_801FDCEC[], lbl_801FDCF0[], lbl_801FDCF4[], lbl_801FDCF8[], lbl_801FDCFC[];
    unsigned char *a = actor;
    unsigned char *context = lbl_803381B0;
    unsigned char *part = a + 0x5e8;
    float step = *(float *)(context + 0x52484);
    float position[3];
    unsigned int i;
    unsigned char *child;

    if (a[0x90] == 3)
        return;
    if (*(short *)(part + 0x102) == 0) {
        if (*(unsigned int *)(context + 0xa80) & 0x800000u)
            return;
        if (a[0x7d1])
            *(float *)(a + 0xb0) -= step;
        if (*(float *)(a + 0xb0) < lbl_801FDCD4[0]) {
            fn_800FE8C0(actor, 3, 0);
        } else if (*(float *)(a + 0xb0) <= lbl_801FDCD8[0]) {
            if (a[0x7d2]) {
                if (!(*(unsigned int *)(a + 0x7a8) & 0x100)) {
                    position[0] = lbl_801FDCD4[0];
                    position[1] = lbl_801FDCDC[0];
                    position[2] = lbl_801FDCD4[0];
                    *(unsigned int *)(a + 0x7a8) |= 0x100;
                    *(float *)(a + 0x7dc) = lbl_801FDCE0[0];
                    fn_800A0C40(actor, position, 0, lbl_801FDCE4[0]);
                } else {
                    *(unsigned int *)(a + 0x7a8) &= ~0x100u;
                    *(float *)(a + 0x7dc) = lbl_801FDCD4[0];
                }
            }
            if (a[0x275] > 60) {
                a[0x275] -= 6;
                if (a[0x275] < 60)
                    a[0x275] = 60;
            }
            if (a[0x276] > 60) {
                a[0x276] -= 6;
                if (a[0x276] < 60)
                    a[0x276] = 60;
            }
            *(float *)(a + 0xac) += step * lbl_801FDCE8[0];
            while (*(float *)(a + 0xac) >= lbl_801FDCEC[0])
                *(float *)(a + 0xac) -= lbl_801FDCF0[0];
            while (*(float *)(a + 0xac) <= lbl_801FDCF4[0])
                *(float *)(a + 0xac) += lbl_801FDCF0[0];
            *(float *)(a + 0x78) = func_801B5C1C(*(float *)(a + 0xac)) * lbl_801FDCF8[0] * step + *(float *)(a + 0x7c4);
            *(float *)(a + 0x7c) = func_801B5C1C(*(float *)(a + 0xac)) * lbl_801FDCFC[0] * step + *(float *)(a + 0x7c8);
            {
                float z = func_801B5C1C(*(float *)(a + 0xac)) * lbl_801FDCF8[0];
                unsigned char *updated = lbl_803381B0;
                *(float *)(a + 0x80) = z * step + *(float *)(a + 0x7cc);
                if (*(unsigned int *)(updated + 0xaa4) & 0x40000000u)
                    fn_800FE8C0(actor, 3, 0);
            }
        }
    } else {
        for (i = 0; i < *(short *)(part + 0x102); i++) {
            /* This call-free lifetime preserves the original loop registers. */
            register unsigned char *linked_actor asm("r9") =
                *(unsigned char **)(*(unsigned char **)(a + 0x6a8 + i * 4) + 0x28);
            if (linked_actor[0x97] == 1)
                return;
            if (linked_actor[0x97] == 3 &&
                (linked_actor[0x94] == 3 || linked_actor[0x94] == 180)) {
                fn_800FE8C0(actor, 3, 1);
                return;
            }
        }
        child = *(unsigned char **)(part + 0xc0);
        {
            /* The typed field preserves the context-load/store scheduling. */
            struct TimerActor {
                unsigned char prefix[0xfac];
                short timer;
            };
            ((struct TimerActor *)actor)->timer = 4000;
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u) {
            if (*(unsigned int *)(child + 0x38) & 0x10)
                fn_800FE8C0(actor, 2, 5);
            else
                fn_800FE8C0(actor, 2, 4);
        }
    }
}

void fn_8008C7F8(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801A8D30(void *, float);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021BDC4[];
    unsigned char *a = actor;

    *(float *)(a + 0x2e8) = 10000.0f;
    *(unsigned int *)(a + 0x8c) = (*(unsigned int *)(a + 0x8c) & ~0x700u) | 0x10;
    fn_800DD9A0(actor, lbl_8021BDC4);
    fn_801A8D30(actor, 1.6f);
    *(float *)(a + 0x7cc) = *(float *)(a + 0x7c8) = *(float *)(a + 0x7c4) = 1.0f;
    *(float *)(a + 0x80) = *(float *)(a + 0x7c) = *(float *)(a + 0x78) = 0.3f;
    *(float *)(a + 0xb0) = 180.0f;
    *(short *)(a + 0xfac) = 4000;
    *(float *)(a + 0x70) = 0.0f;
    *(float *)(a + 0x9d4) = 360.0f;
    fn_800FE8C0(actor, 1, 1);
}

extern void (*lbl_8021BD68[])(void*);

void fn_8008C8BC(void* actor)
{
    if (*(unsigned int*)((unsigned char*)actor + 0x174) & 0x40) {
        *((unsigned char*)actor + 0x7D0) = 1;
    }
    lbl_8021BD68[*((unsigned char*)actor + 0x91)](actor);
}

void fn_8008C908(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float func_801B5D1C(float);
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    a[0x830] = 0;
    *(unsigned int *)(a + 0x7a8) &= ~0x10u;
    *(unsigned int *)(a + 0x8c) |= 0x8000;
    if (a[0x92] == 0) {
        a[0x796] = 0;
        a[0x92]++;
    }
    *(float *)(a + 0x9d4) -= step;
    *(float *)(a + 0x7ec) = step * 1.8f;
    if (*(float *)(a + 0x9d4) < 0.0f || (*(unsigned int *)(a + 0x174) & 2))
        a[0x7d1] = 1;
    if (*(float *)(a + 0x2f4) + 10.0f <= *(float *)(a + 0x64) && a[0x7d0])
        *(float *)(a + 0x64) = *(float *)(a + 0x2f4) + 10.0f;
    if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4) + 35.0f) {
        if (*(unsigned int *)(a + 0x174) & 0x40) {
            *(float *)(a + 0x7ac) += 0.04f;
            while (*(float *)(a + 0x7ac) >= 3.1415927410125732f)
                *(float *)(a + 0x7ac) -= 6.2831854820251465f;
            while (*(float *)(a + 0x7ac) <= -3.1415927410125732f)
                *(float *)(a + 0x7ac) += 6.2831854820251465f;
            *(float *)(a + 0x64) += func_801B5D1C(*(float *)(a + 0x7ac)) * 0.2f * step;
            *(float *)(a + 0x68) += func_801B5D1C(*(float *)(a + 0x7ac)) * 0.5f * step;
        } else {
            *(float *)(a + 0x260) = *(float *)(a + 0x2d4) + 35.0f;
            *(unsigned int *)(a + 0x7e8) = 0;
            *(float *)(a + 0x7ec) = 0.0f;
            a[0x7e7] = 0;
            *(float *)(a + 0x64) = *(float *)(a + 0x2d4) + 35.0f;
            *(float *)(a + 0x7f0) = 0.0f;
        }
    } else {
        a[0x7e7] = 1;
        *(unsigned int *)(a + 0x7e8) = 0x80000100u;
    }
}
