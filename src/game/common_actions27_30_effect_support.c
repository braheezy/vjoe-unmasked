#include "include_asm.h"

void fn_8007C9D8(void *actor)
{
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *effect;

    effect = fn_800C503C(0x22C, 1, *(void **)((unsigned char *)actor + 0x84), 8);
    if (effect) {
        *(unsigned int *)(effect + 0x10C) = 0x01040100;
        *(float *)(effect + 0x98) = 1.2f;
        *(float *)(effect + 0x9C) = 0.1f;
        *(short *)(effect + 0xD4) = -1;
    }

    effect = fn_800C503C(0x22C, 1, *(void **)((unsigned char *)actor + 0x84), 12);
    if (effect) {
        *(unsigned int *)(effect + 0x10C) = 0x01040100;
        *(float *)(effect + 0x98) = 1.2f;
        *(float *)(effect + 0x9C) = 0.1f;
        *(short *)(effect + 0xD4) = -1;
    }
}

void fn_8007CA90(void *actor)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_80018CF0(void *, int, int);
    unsigned char *effect;

    effect = fn_800C503C(0x22C, 1, *(void **)((unsigned char *)actor + 0x84), 8);
    if (effect) {
        *(unsigned int *)(effect + 0x10C) = 0x01040100;
        *(float *)(effect + 0x98) = 1.2f;
        *(float *)(effect + 0x9C) = 0.1f;
        *(short *)(effect + 0xD4) = -1;
    }

    effect = fn_800C503C(0x22C, 1, *(void **)((unsigned char *)actor + 0x84), 12);
    if (effect) {
        *(unsigned int *)(effect + 0x10C) = 0x01040100;
        *(float *)(effect + 0x98) = 1.2f;
        *(float *)(effect + 0x9C) = 0.1f;
        *(short *)(effect + 0xD4) = -1;
    }
    *((unsigned char *)actor + 0x7D5) = 0;
    fn_80018CF0(actor, 0, 0);
    *(unsigned int *)((unsigned char *)actor + 0x17C) &= ~0xC000u;
}

void fn_8007CB6C(void *object, int mode, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern int fn_800811B0(unsigned char *, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FCF38[], lbl_801FCF3C[], lbl_801FCF40[], lbl_801FCF44[];
    extern const float lbl_801FCF58[], lbl_801FCF5C[], lbl_801FCF48[];
    unsigned char *actor = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                        *(float *)(actor + 0x70), step * lbl_801FCF38[0]);
    while (*(float *)(actor + 0x70) >= lbl_801FCF3C[0])
        *(float *)(actor + 0x70) -= lbl_801FCF40[0];
    while (*(float *)(actor + 0x70) <= lbl_801FCF44[0])
        *(float *)(actor + 0x70) += lbl_801FCF40[0];
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 2, frame, 1, 6);
        ++actor[0x93];
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, step * lbl_801FCF48[0], *(float *)(actor + 0x70));
        if (fn_800811B0(actor, 0) == 0) {
            if (distance <= (float)(int)actor[0x1042] * lbl_801FCF58[0] + lbl_801FCF5C[0])
                fn_800FE8D8(actor, 1, 1, 1, 0);
        }
        break;
    }
}

void fn_8007CD2C(void *object, int mode, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern int fn_800811B0(unsigned char *, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FCF60[], lbl_801FCF64[], lbl_801FCF68[], lbl_801FCF6C[];
    extern const float lbl_801FCF78[], lbl_801FCF7C[], lbl_801FCF80[], lbl_801FCF84[], lbl_801FCF88[];
    unsigned char *actor = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                        *(float *)(actor + 0x70), step * lbl_801FCF60[0]);
    while (*(float *)(actor + 0x70) >= lbl_801FCF64[0])
        *(float *)(actor + 0x70) -= lbl_801FCF68[0];
    while (*(float *)(actor + 0x70) <= lbl_801FCF6C[0])
        *(float *)(actor + 0x70) += lbl_801FCF68[0];
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 0x5f, frame, 1, 6);
        ++actor[0x93];
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, step + step, *(float *)(actor + 0x70));
        if (fn_800811B0(actor, 0) == 0) {
            if (distance > ((float)(int)actor[0x1042] * lbl_801FCF78[0] + lbl_801FCF7C[0]) * lbl_801FCF80[0])
                fn_800FE8D8(actor, 1, 1, 0, 0);
            else if (distance <= (float)(int)actor[0x1042] * lbl_801FCF84[0] + lbl_801FCF88[0])
                fn_800FE8D8(actor, 1, 1, 3, 0);
        }
        break;
    }
}

void fn_8007CF28(void *object, int mode, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_800137E0(void *, int);
    extern int fn_800811B0(unsigned char *, int);
    extern void fn_800133F8(unsigned char *, int);
    extern const float lbl_801FCF8C[], lbl_801FCF90[], lbl_801FCF94[], lbl_801FCF98[], lbl_801FCF9C[];
    extern const float lbl_801FCFA8[], lbl_801FCFAC[], lbl_801FCFB0[], lbl_801FCFB4[], lbl_801FCFB8[], lbl_801FCFBC[], lbl_801FCFC0[];
    unsigned char *actor = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
        *(float *)(actor + 0x70), (step * lbl_801FCF8C[0]) * 2.0f);
    while (*(float *)(actor + 0x70) >= lbl_801FCF90[0])
        *(float *)(actor + 0x70) -= lbl_801FCF94[0];
    while (*(float *)(actor + 0x70) <= lbl_801FCF98[0])
        *(float *)(actor + 0x70) += lbl_801FCF94[0];
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 0x60, frame, 5, 3);
        *(float *)(actor + 0xA4) = lbl_801FCF9C[0];
        ++actor[0x93];
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if ((*(unsigned int *)(target + 0x90) & 0xFFFF0000u) == 0x01020000u) {
            fn_800FE8D8(actor, 1, 1, 3, 0);
            break;
        }
        fn_800FE808(actor, -((step + step) + (step + step)), *(float *)(actor + 0x70));
        *(float *)(actor + 0xA4) -= step;
        if (*(unsigned int *)(actor + 0x174) & 0x20) {
            fn_800FE8C0(actor, 1, 4);
            break;
        }
        if (distance > ((float)(int)actor[0x1042] * lbl_801FCFA8[0] + lbl_801FCFAC[0]) * 2.0f) {
            fn_800FE8D8(actor, 1, 1, 0, 0);
        } else if (distance < lbl_801FCFB0[0]) {
            if ((*(unsigned int *)(target + 0x90) & 0xFFFF0000u) == 0x01100000u)
                fn_800FE8D8(actor, 1, 1, 8, 0);
            else if (fn_800137E0(actor, 0))
                fn_800FE8D8(actor, 1, 1, 7, 0);
        } else if (distance >= (float)(int)actor[0x1042] * lbl_801FCFB4[0] + lbl_801FCFB8[0]) {
            if (mode)
                fn_800FE8D8(actor, 1, 1, 3, 0);
            else if (*(float *)(actor + 0xA4) >= lbl_801FCFBC[0])
                fn_800FE8D8(actor, 1, 1, 3, 0);
            if (fn_800811B0(actor, 0))
                fn_800FE8D8(actor, 1, 1, 6, 0);
        } else if (*(float *)(actor + 0xA4) < lbl_801FCFC0[0] && !actor[0x1042] && mode) {
            fn_800133F8(actor, 1);
        }
        break;
    }
}

void fn_8007D264(void *object, int mode, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern float fn_800E9F74(float, int);
    extern int fn_800137E0(void *, int);
    extern void fn_800133F8(unsigned char *, int);
    extern const float lbl_801FCFC4[], lbl_801FCFC8[], lbl_801FCFCC[], lbl_801FCFD0[];
    extern const float lbl_801FCFD4[], lbl_801FCFE0[], lbl_801FCFE4[], lbl_801FCFE8[];
    extern const float lbl_801FCFEC[], lbl_801FCFF0[], lbl_801FCFF4[], lbl_801FCFF8[], lbl_801FCFFC[];
    unsigned char *actor = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;
    unsigned int action;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                        *(float *)(actor + 0x70), step * lbl_801FCFC4[0]);
    while (*(float *)(actor + 0x70) >= lbl_801FCFC8[0])
        *(float *)(actor + 0x70) -= lbl_801FCFCC[0];
    while (*(float *)(actor + 0x70) <= lbl_801FCFD0[0])
        *(float *)(actor + 0x70) += lbl_801FCFCC[0];
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 0x5e, frame, 1, 4);
        *(float *)(actor + 0xa4) = lbl_801FCFD4[0];
        ++actor[0x93];
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        action = *(unsigned int *)(target + 0x90) & 0xffff0000u;
        if (action == 0x01020000)
            break;
        if (*(unsigned int *)(actor + 0x174) & 0x20) {
            fn_800FE8C0(actor, 1, 4);
            break;
        }
        if (distance > ((float)(int)actor[0x1042] * lbl_801FCFE0[0] + lbl_801FCFE4[0]) + lbl_801FCFE8[0]) {
            *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
            if (*(float *)(actor + 0xa4) <= lbl_801FCFEC[0])
                fn_800FE8D8(actor, 1, 1, 0, 0);
        } else if (distance < lbl_801FCFF0[0]) {
            if (action == 0x01100000)
                fn_800FE8D8(actor, 1, 1, 8, 0);
            else if (fn_800137E0(actor, 0))
                fn_800FE8D8(actor, 1, 1, 7, 0);
        } else if (distance <= ((float)(int)actor[0x1042] * lbl_801FCFF4[0] + lbl_801FCFF8[0]) - lbl_801FCFFC[0]) {
            if (fn_800137E0(actor, 0))
                fn_800FE8D8(actor, 1, 1, 2, 0);
        }
        if (*(float *)(actor + 0x7c4) <= lbl_801FCFEC[0])
            fn_800133F8(actor, 0);
        break;
    }
}

void fn_8007D540(void *object, int mode, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FD000[], lbl_801FD004[], lbl_801FD008[], lbl_801FD00C[];
    extern const float lbl_801FD010[], lbl_801FD014[], lbl_801FD018[];
    unsigned char *actor = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 3, 0, 20, 4);
        actor[0x7E7] = 1;
        *(float *)(actor + 0x7EC) = lbl_801FD000[0];
        *(float *)(actor + 0x7F0) = lbl_801FD004[0];
        *(unsigned int *)(actor + 0x7E8) = 0x80000101;
        if (*(float *)(actor + 0x70) <= lbl_801FD008[0])
            *(unsigned int *)(actor + 0x7E8) = 0x82000101;
        else
            *(unsigned int *)(actor + 0x7E8) = 0x81000101;
        if (*(float *)(actor + 0x70) < lbl_801FD008[0])
            *(float *)(actor + 0x70) = lbl_801FD00C[0];
        else
            *(float *)(actor + 0x70) = lbl_801FD010[0];
        ++actor[0x93];
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x7F0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4) && !actor[0x7E7] &&
            *(float *)(actor + 0x7EC) <= lbl_801FD00C[0])
            fn_800FE8D8(actor, 1, 1, 0, 0);
        else
            *(float *)(actor + 0x7EC) += step * (*(float *)(actor + 0x7EC) > lbl_801FD00C[0] ? lbl_801FD014[0] : lbl_801FD018[0]);
        break;
    }
}

void fn_8007D6D8(void *object, int mode, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern int fn_800811B0(unsigned char *, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FD01C[], lbl_801FD020[], lbl_801FD024[], lbl_801FD028[];
    extern const float lbl_801FD02C[], lbl_801FD030[];
    unsigned char *actor = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                        *(float *)(actor + 0x70), step * lbl_801FD01C[0]);
    while (*(float *)(actor + 0x70) >= lbl_801FD020[0])
        *(float *)(actor + 0x70) -= lbl_801FD024[0];
    while (*(float *)(actor + 0x70) <= lbl_801FD028[0])
        *(float *)(actor + 0x70) += lbl_801FD024[0];
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 2, frame, 5, 6);
        ++actor[0x93];
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if (fn_800811B0(actor, 0) == 0) {
            if (distance <= lbl_801FD02C[0] || actor[0x1042]) {
                if (mode)
                    fn_800FE8D8(actor, 1, 1, 3, 0);
                else
                    fn_800FE8D8(actor, 1, 1, 1, 0);
            }
            fn_800FE808(actor, step * lbl_801FD030[0], *(float *)(actor + 0x70));
        }
        break;
    }
}

void fn_8007D898(void *actor, int mode, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE808(void *, float, float);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    int variant = (*(unsigned short *)(bytes + 0x98) & 3) * 4;

    switch (bytes[0x93]) {
    case 0:
        fn_800E348C(bytes, 6, variant, 5, 6);
        *(float *)(bytes + 0xA4) = 15.0f;
        ++bytes[0x93];
        /* Fall through to the active substage. */
    case 1:
        fn_800E36CC(bytes);
        *(float *)(bytes + 0xA4) -= step;
        if (*(float *)(bytes + 0xA4) < 0.0f || distance > 450.0f)
            fn_800FE8D8(bytes, 1, 1, 1, 0);
        fn_800FE808(bytes, -(step * 4.0f), *(float *)(bytes + 0x70));
        break;
    }
}

void fn_8007D994(void *object, int mode, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FD044[], lbl_801FD048[], lbl_801FD04C[];
    extern const float lbl_801FD050[], lbl_801FD054[], lbl_801FD058[], lbl_801FD05C[];
    extern const float lbl_801FD060[], lbl_801FD064[], lbl_801FD068[], lbl_801FD06C[];
    unsigned char *actor = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;

    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 3, 0, 20, 4);
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801FD044[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801FD048[0];
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = lbl_801FD04C[0];
        if ((*(unsigned int *)(target + 0x90) & 0xffff0000u) == 0x010a0000u)
            *(float *)(actor + 0x7f0) = lbl_801FD050[0];
        else
            *(float *)(actor + 0x7f0) = lbl_801FD054[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000101;
        if (*(float *)(actor + 0x70) <= lbl_801FD058[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000101;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000101;
        ++actor[0x93];
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
            *(float *)(actor + 0x70), step * lbl_801FD05C[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FD048[0])
            *(float *)(actor + 0x70) -= lbl_801FD060[0];
        while (*(float *)(actor + 0x70) <= lbl_801FD064[0])
            *(float *)(actor + 0x70) += lbl_801FD060[0];
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x2ec));
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
            *(unsigned int *)(actor + 0x7a8) |= 0x10;
        else
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            !actor[0x7e7] && *(float *)(actor + 0x7ec) <= lbl_801FD044[0]) {
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            fn_800FE8D8(actor, 1, 1, 3, 0);
        } else if (*(float *)(actor + 0x7ec) > lbl_801FD044[0]) {
            *(float *)(actor + 0x7ec) += step * lbl_801FD068[0];
        } else {
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            *(float *)(actor + 0x7ec) += step * lbl_801FD06C[0];
            if (*(unsigned int *)(actor + 0x174) & 0x20)
                fn_800FE8C0(actor, 1, 4);
        }
        break;
    }
}

void fn_8007DC48(void *object, int mode, float distance)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800E9668(void *, float *);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800A26D0(void *);
    extern void fn_800133F8(unsigned char *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = object;
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int i;
    int delay;
    unsigned char *effect;

    if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
        *(unsigned int *)(a + 0x7a8) |= 0x10;
    else
        *(unsigned int *)(a + 0x7a8) &= ~0x10u;
    switch (a[0x93]) {
    case 0:
        fn_800E348C(a, 0x12, 3, 0x14, 4);
        if (*(float *)(player + 0x68) > *(float *)(a + 0x68))
            *(float *)(a + 0x70) = 0.0f;
        else
            *(float *)(a + 0x70) = 3.1415927f;
        ++a[0x93];
        /* Fall through. */
    case 1:
        fn_800E9668(a, (float *)(a + 0x268));
        if (fn_800E36CC(a))
            ++a[0x93];
        break;
    case 2:
        fn_800E348C(a, 0x13, 0, 0x11, 2);
        *(unsigned int *)(a + 0x8c) &= ~0x8000u;
        a[0x796] = 0;
        *(float *)(a + 0xa4) = 0.0f;
        *(float *)(a + 0xa8) = 21.0f;
        fn_80129E1C(a, 0xc, 0);
        for (i = 0, delay = 0; i < 4; ++i, delay += 30) {
            effect = fn_800C503C(0x128, 1, *(void **)(a + 0x84), 2);
            if (effect) {
                *(float *)(effect + 0x9c) = 0.02f;
                *(short *)(effect + 0xd4) = delay;
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
            }
        }
        ++a[0x93];
        /* Fall through. */
    case 3:
        fn_800E36CC(a);
        fn_800FE808(a, *(float *)(a + 0xa8) * step, *(float *)(a + 0x70));
        *(float *)(a + 0xa4) += step;
        *(float *)(a + 0xa8) -= step;
        if (*(float *)(a + 0xa4) >= 6.0f || *(float *)(a + 0xa8) <= 0.0f)
            ++a[0x93];
        break;
    case 4:
        fn_800E348C(a, 0xa, 0, 5, 2);
        *(float *)(a + 0xa4) = 0.0f;
        ++a[0x93];
        /* Fall through. */
    case 5:
        fn_800E36CC(a);
        fn_800FE808(a, step * 8.0f, *(float *)(a + 0x70));
        *(float *)(a + 0xa4) += step;
        if (*(float *)(a + 0xa4) >= 30.0f)
            ++a[0x93];
        break;
    case 6:
        fn_800E348C(a, 0xb, 0, 0, 6);
        *(unsigned int *)(a + 0x8c) |= 0x8000;
        a[0x796] = 0;
        ++a[0x93];
        /* Fall through. */
    case 7:
        *(unsigned int *)(a + 0x7a8) &= ~0x10u;
        if (fn_800E36CC(a)) {
            if (a[0x1041] == 1)
                fn_800A26D0(a);
            if (*(float *)(a + 0x7c4) <= 0.0f)
                fn_800133F8(a, 0);
            else
                fn_800FE8C0(a, 1, 0);
        }
        fn_800FE808(a, step * 4.0f, *(float *)(a + 0x70));
        break;
    }
}

void fn_8007DFB4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void (*lbl_8021AAB0[])(void *, int, float);
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float distance;
    int in_range;

    if (*(int *)(lbl_803381B0 + 0xAAC) < 0 &&
        *(float *)(a + 0x64) < *(float *)(player + 0x28D0) + 50.0f &&
        *(float *)(a + 0x64) > *(float *)(player + 0x28D0) - 50.0f &&
        a[0x1043] == player[0x28E5] &&
        (unsigned int)a[0x1042] < (unsigned int)player[0x28E4]) {
        fn_800E36CC(a);
        fn_800FE8C0(a, 1, 5);
        return;
    }
    if (*(float *)(a + 0x64) > *(float *)(a + 0x2D4) + 20.0f && !a[0x7E7]) {
        fn_800FE8C0(a, 1, 8);
        return;
    }
    distance = *(float *)(a + 0x68) - *(float *)(player + 0x68);
    if (distance < 0.0f)
        distance = -distance;
    in_range = 1;
    if (*(float *)(player + 0x64) - 101.0f > *(float *)(a + 0x64))
        in_range = 0;
    if (*(float *)(player + 0x64) + 101.0f < *(float *)(a + 0x64))
        in_range = 0;
    if (*(unsigned int *)(lbl_803381B0 + 0xAA8) & 0x40000000)
        *(float *)(a + 0x7C4) = 0.0f;
    lbl_8021AAB0[a[0x92]](a, in_range, distance);
    *(float *)(a + 0x7C4) -= step;
}

void fn_8007E134(void *object)
{
    typedef struct Vec { float x, y, z; } Vec;
    typedef struct Actor Actor;
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_80018CF0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_80080BF4(void *, float *, float *, float *);
    extern void fn_80080DB4(Actor *, int, Vec *);
    extern void fn_800A26D0(void *);
    extern void fn_8007CA90(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FD0A0[], lbl_801FD0A4[], lbl_801FD0A8[];
    extern const float lbl_801FD0AC[], lbl_801FD0B0[], lbl_801FD0B4[], lbl_801FD0B8[];
    extern const float lbl_801FD0BC[], lbl_801FD0C0[], lbl_801FD0C4[], lbl_801FD0C8[];
    extern const float lbl_801FD0CC[], lbl_801FD0D0[];
    unsigned char *a = object;
    unsigned char *context;
    float matrix[12];
    Vec first, second, rotation;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x93]) {
    case 0:
        if (a[0x94] == 0x14)
            fn_800E348C(a, 0x82, 0, 0, 4);
        else
            fn_800E348C(a, 0x61, 0, 0, 4);
        fn_80018CF0(a, 2, 2);
        *(unsigned int *)(a + 0x17c) |= 0xc000;
        ++a[0x93];
        goto active;
    case 2:
        if (a[0x94] == 0x14)
            fn_800E348C(a, 0x83, 0, 0, 1);
        else
            fn_800E348C(a, 0x62, 0, 0, 1);
        ++a[0x93];
        /* Fall through. */
    case 3:
        if (fn_800E36CC(a))
            a[0x93] = 4;
        if (*(float *)(a + 0xf4) >= lbl_801FD0A0[0]) {
            fn_80129E1C(a, 0x2d, 0);
            context = lbl_803381B0;
            *(float *)(a + 0xa4) = lbl_801FD0A4[0];
            if (*(unsigned int *)(context + 0xaa4) & 0x40000000)
                a[0x93] = 5;
            else
                a[0x93] = 4;
        }
        break;
    case 4:
        *(float *)(a + 0xa4) += step;
        if (*(float *)(a + 0xa4) >= lbl_801FD0A8[0])
            ++a[0x93];
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
            a[0x93] = 5;
        break;
    case 5:
        rotation = *(Vec *)(a + 0x6c);
        fn_800F89C4(matrix, &rotation);
        if (a[0x94] == 0x14) {
            first.x = lbl_801FD0AC[0];
            first.y = lbl_801FD0B0[0];
            first.z = lbl_801FD0B4[0];
            second.x = lbl_801FD0AC[0];
            second.y = first.y;
            second.z = first.z + lbl_801FD0B8[0];
            fn_80080BF4(a, matrix, &first.x, &second.x);
            first.x = lbl_801FD0BC[0];
            first.y = lbl_801FD0A4[0];
            first.z = lbl_801FD0C0[0];
            fn_80080DB4((Actor *)a, 12, &first);
        } else {
            first.x = lbl_801FD0AC[0];
            first.y = lbl_801FD0C4[0];
            first.z = lbl_801FD0C8[0];
            second.x = lbl_801FD0AC[0];
            second.y = first.y;
            second.z = first.z + lbl_801FD0B8[0];
            fn_80080BF4(a, matrix, &first.x, &second.x);
            first.x = lbl_801FD0CC[0];
            first.y = lbl_801FD0A4[0];
            first.z = lbl_801FD0D0[0];
            fn_80080DB4((Actor *)a, 12, &first);
        }
        fn_80129E1C(a, 0x18, 0);
        if (a[0x1041] == 1)
            fn_800A26D0(a);
        *(unsigned int *)(a + 0x7a8) &= ~0x100u;
        *(unsigned int *)(a + 0x7a8) &= ~0x1000u;
        ++a[0x93];
        /* Fall through. */
    case 1:
    case 6:
active:
        if (fn_800E36CC(a))
            ++a[0x93];
        break;
    case 7:
        if (a[0x94] == 0x14) {
            fn_800E348C(a, 0x84, 0, 0, 2);
            fn_8007CA90(a);
        } else {
            fn_800E348C(a, 0x63, 0, 0, 2);
        }
        ++a[0x93];
        /* Fall through. */
    case 8:
        if (fn_800E36CC(a)) {
            if (a[0x94] == 0x14)
                fn_800FE8C0(a, 1, 1);
            else if (a[0x7d0] > 5)
                fn_800FE8C0(a, 1, 0x1e);
            else
                fn_800FE8C0(a, 1, 1);
        }
        break;
    }
}

void fn_8007E588(void *object)
{
    typedef struct Vec { float x, y, z; } Vec;
    typedef struct Actor Actor;
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_80018CF0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_80080BF4(void *, float *, float *, float *);
    extern void fn_80080DB4(Actor *, int, Vec *);
    extern void fn_800A26D0(void *);
    extern void fn_8007CA90(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FD0D4[], lbl_801FD0D8[], lbl_801FD0DC[];
    extern const float lbl_801FD0E0[], lbl_801FD0E4[], lbl_801FD0E8[], lbl_801FD0EC[];
    extern const float lbl_801FD0F0[], lbl_801FD0F4[];
    unsigned char *a = object;
    unsigned char *context;
    float matrix[12];
    Vec first, second, rotation;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x93]) {
    case 0:
        fn_800E348C(a, 0x64, 0, 0, 4);
        fn_80018CF0(a, 2, 2);
        *(unsigned int *)(a + 0x17c) |= 0xc000;
        ++a[0x93];
        goto active;
    case 2:
        fn_800E348C(a, 0x65, 0, 0, 1);
        ++a[0x93];
        /* Fall through. */
    case 3:
        if (fn_800E36CC(a))
            a[0x93] = 4;
        if (*(float *)(a + 0xf4) >= lbl_801FD0D4[0]) {
            fn_80129E1C(a, 0x2d, 0);
            context = lbl_803381B0;
            *(float *)(a + 0xa4) = lbl_801FD0D8[0];
            if (*(unsigned int *)(context + 0xaa4) & 0x40000000)
                a[0x93] = 5;
            else
                a[0x93] = 4;
        }
        break;
    case 4:
        *(float *)(a + 0xa4) += step;
        if (*(float *)(a + 0xa4) >= lbl_801FD0DC[0])
            ++a[0x93];
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
            a[0x93] = 5;
        break;
    case 5:
        rotation = *(Vec *)(a + 0x6c);
        fn_800F89C4(matrix, &rotation);
        first.x = lbl_801FD0E0[0];
        first.y = lbl_801FD0E4[0];
        first.z = lbl_801FD0E8[0];
        second.x = lbl_801FD0E0[0];
        second.y = first.y + lbl_801FD0EC[0];
        second.z = first.z + lbl_801FD0EC[0];
        fn_80080BF4(a, matrix, &first.x, &second.x);
        first.x = lbl_801FD0F0[0];
        first.y = lbl_801FD0D8[0];
        first.z = lbl_801FD0F4[0];
        fn_80080DB4((Actor *)a, 8, &first);
        fn_80129E1C(a, 0x18, 0);
        if (a[0x1041] == 1)
            fn_800A26D0(a);
        *(unsigned int *)(a + 0x7a8) &= ~0x100u;
        *(unsigned int *)(a + 0x7a8) &= ~0x1000u;
        ++a[0x93];
        /* Fall through. */
    case 1:
    case 6:
active:
        if (fn_800E36CC(a))
            ++a[0x93];
        break;
    case 7:
        fn_800E348C(a, 0x66, 0, 0, 2);
        if (a[0x94] == 0x14)
            fn_8007CA90(a);
        ++a[0x93];
        /* Fall through. */
    case 8:
        if (fn_800E36CC(a)) {
            if (a[0x94] == 0x14)
                fn_800FE8C0(a, 1, 1);
            else if (a[0x7d0] > 5)
                fn_800FE8C0(a, 1, 0x1e);
            else
                fn_800FE8C0(a, 1, 1);
        }
        break;
    }
}

void fn_8007E8DC(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_80018CF0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_80080BF4(void *, float *, float *, float *);
    struct Actor;
    struct Vec { float x, y, z; };
    extern void fn_80080DB4(struct Actor *, int, struct Vec *);
    extern void fn_800A26D0(void *);
    extern void fn_8007CA90(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FD0F8[], lbl_801FD0FC[], lbl_801FD100[];
    extern const float lbl_801FD104[], lbl_801FD108[], lbl_801FD10C[], lbl_801FD110[];
    extern const float lbl_801FD114[], lbl_801FD118[];
    unsigned char *a = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float matrix[12];
    struct Vec first, second, rotation;

    switch (a[0x93]) {
    case 0:
        fn_800E348C(a, 0x67, 0, 0, 4);
        fn_80018CF0(a, 2, 2);
        *(unsigned int *)(a + 0x17c) |= 0xc000;
        ++a[0x93];
        /* Fall through. */
    case 1:
        if (fn_800E36CC(a))
            ++a[0x93];
        break;
    case 2:
        fn_800E348C(a, 0x68, 0, 0, 1);
        ++a[0x93];
        /* Fall through. */
    case 3:
        if (fn_800E36CC(a))
            a[0x93] = 4;
        if (*(float *)(a + 0xf4) >= lbl_801FD0F8[0]) {
            unsigned char *state;
            fn_80129E1C(a, 0x2d, 0);
            state = lbl_803381B0;
            *(float *)(a + 0xa4) = lbl_801FD0FC[0];
            if (*(unsigned int *)(state + 0xaa4) & 0x40000000)
                a[0x93] = 5;
            else
                a[0x93] = 4;
        }
        break;
    case 4:
        *(float *)(a + 0xa4) += step;
        if (*(float *)(a + 0xa4) >= lbl_801FD100[0])
            ++a[0x93];
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
            a[0x93] = 5;
        break;
    case 5:
        rotation = *(struct Vec *)(a + 0x6c);
        fn_800F89C4(matrix, &rotation);
        first.x = lbl_801FD104[0];
        first.y = lbl_801FD108[0];
        first.z = lbl_801FD10C[0];
        second.x = first.x;
        second.y = first.y - lbl_801FD110[0];
        second.z = first.z + lbl_801FD110[0];
        fn_80080BF4(a, matrix, &first.x, &second.x);
        first.x = lbl_801FD114[0];
        first.y = lbl_801FD0FC[0];
        first.z = lbl_801FD118[0];
        fn_80080DB4(object, 12, &first);
        fn_80129E1C(a, 0x18, 0);
        if (a[0x1041] == 1)
            fn_800A26D0(a);
        *(unsigned int *)(a + 0x7a8) &= ~0x100u;
        *(unsigned int *)(a + 0x7a8) &= ~0x1000u;
        ++a[0x93];
        /* Fall through. */
    case 6:
        if (fn_800E36CC(a))
            ++a[0x93];
        break;
    case 7:
        fn_800E348C(a, 0x69, 0, 0, 2);
        if (a[0x94] == 0x14)
            fn_8007CA90(a);
        ++a[0x93];
        /* Fall through. */
    case 8:
        if (fn_800E36CC(a)) {
            if (a[0x94] == 0x14)
                fn_800FE8C0(a, 1, 1);
            else if (a[0x7d0] > 5u)
                fn_800FE8C0(a, 1, 0x1e);
            else
                fn_800FE8C0(a, 1, 1);
        }
        break;
    }
}

void fn_8007EC30(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_80018CF0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_80080BF4(void *, float *, float *, float *);
    struct Actor;
    struct Vec { float x, y, z; };
    extern void fn_80080DB4(struct Actor *, int, struct Vec *);
    extern void fn_800A26D0(void *);
    extern void fn_8007CA90(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FD11C[], lbl_801FD120[], lbl_801FD124[];
    extern const float lbl_801FD128[], lbl_801FD12C[], lbl_801FD130[], lbl_801FD134[];
    extern const float lbl_801FD138[], lbl_801FD13C[], lbl_801FD140[], lbl_801FD144[];
    unsigned char *a = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float matrix[12];
    struct Vec first, second, rotation;

    switch (a[0x93]) {
    case 0:
        fn_800E348C(a, 0x71, 0, 0, 4);
        fn_80018CF0(a, 2, 2);
        *(unsigned int *)(a + 0x17c) |= 0xc000;
        ++a[0x93];
        goto active;
    case 2:
        fn_800E348C(a, 0x72, 0, 0, 1);
        ++a[0x93];
        /* Fall through. */
    case 3:
        if (fn_800E36CC(a))
            a[0x93] = 4;
        if (*(float *)(a + 0xf4) >= lbl_801FD11C[0]) {
            unsigned char *state;
            fn_80129E1C(a, 0x2d, 0);
            state = lbl_803381B0;
            *(float *)(a + 0xa4) = lbl_801FD120[0];
            if (*(unsigned int *)(state + 0xaa4) & 0x40000000)
                a[0x93] = 5;
            else
                a[0x93] = 4;
        }
        break;
    case 4:
        *(float *)(a + 0xa4) += step;
        if (*(float *)(a + 0xa4) >= lbl_801FD124[0])
            ++a[0x93];
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
            a[0x93] = 5;
        break;
    case 5:
        rotation = *(struct Vec *)(a + 0x6c);
        fn_800F89C4(matrix, &rotation);
        first.x = lbl_801FD128[0];
        first.y = lbl_801FD12C[0];
        first.z = lbl_801FD120[0];
        second.x = first.x;
        second.y = first.y - lbl_801FD130[0];
        second.z = first.z;
        fn_80080BF4(a, matrix, &first.x, &second.x);
        first.x = lbl_801FD134[0];
        first.y = lbl_801FD120[0];
        first.z = lbl_801FD120[0];
        fn_80080DB4(object, 12, &first);
        first.x = lbl_801FD138[0];
        first.y = lbl_801FD13C[0];
        first.z = lbl_801FD140[0];
        second.x = first.x;
        second.y = first.y + lbl_801FD130[0];
        second.z = first.z;
        fn_80080BF4(a, matrix, &first.x, &second.x);
        first.x = lbl_801FD144[0];
        first.y = lbl_801FD120[0];
        first.z = lbl_801FD134[0];
        fn_80080DB4(object, 8, &first);
        fn_80129E1C(a, 0x18, 0);
        if (a[0x1041] == 1)
            fn_800A26D0(a);
        *(unsigned int *)(a + 0x7a8) &= ~0x100u;
        *(unsigned int *)(a + 0x7a8) &= ~0x1000u;
        ++a[0x93];
        /* Fall through. */
    case 1:
    case 6:
active:
        if (fn_800E36CC(a))
            ++a[0x93];
        break;
    case 7:
        fn_800E348C(a, 0x73, 0, 0, 2);
        if (a[0x94] == 0x14)
            fn_8007CA90(a);
        ++a[0x93];
        /* Fall through. */
    case 8:
        if (fn_800E36CC(a)) {
            if (a[0x94] == 0x14)
                fn_800FE8C0(a, 1, 1);
            else if (a[0x7d0] > 5u)
                fn_800FE8C0(a, 1, 0x1e);
            else
                fn_800FE8C0(a, 1, 1);
        }
        break;
    }
}

void fn_8007EFF8(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E9124(float *, float *);
    extern int fn_80129D10(int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_80018CF0(void *, int, int);
    extern void fn_8007C9D8(void *);
    extern void fn_80080E3C(void *);
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019CAC0(void *);
    extern void fn_800A26D0(void *);
    extern void fn_8007E134(void *);
    extern void fn_8007E588(void *);
    extern void fn_8007E8DC(void *);
    extern void fn_8007EC30(void *);
    extern const float lbl_801FD148[], lbl_801FD14C[], lbl_801FD150[], lbl_801FD154[];
    extern const float lbl_801FD158[], lbl_801FD15C[], lbl_801FD160[], lbl_801FD164[];
    extern const float lbl_801FD168[], lbl_801FD16C[], lbl_801FD170[], lbl_801FD174[];
    unsigned char *a = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    void *effect;
    float angle;

    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 0x6b, 0, 0, 4);
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000) &&
            (a[0x1041] != 2 || !(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000))) {
            if (a[0x1041] != 1)
                fn_80129D10(0, 0x3f);
            *(short *)(a + 0x1050) = 12000;
            *(short *)(a + 0x1054) = 0;
            a[0x1041] = 1;
            a[0x830] = 255;
        }
        *(unsigned int *)(a + 0x7a8) |= 0x1000;
        if (a[0x94] == 0x14)
            fn_8007C9D8(a);
        ++a[0x92];
        /* Fall through. */
    case 1:
        *(float *)(a + 0x70) += fn_800E9358(a + 0x60, target + 0x60,
            *(float *)(a + 0x70), (step * lbl_801FD148[0]) * 2.0f);
        while (*(float *)(a + 0x70) >= lbl_801FD14C[0])
            *(float *)(a + 0x70) -= lbl_801FD150[0];
        while (*(float *)(a + 0x70) <= lbl_801FD154[0])
            *(float *)(a + 0x70) += lbl_801FD150[0];
        if (fn_800E36CC(a))
            ++a[0x92];
        break;
    case 2:
        if (*(float *)(a + 0x70) < lbl_801FD158[0])
            *(float *)(a + 0x70) = lbl_801FD15C[0];
        else
            *(float *)(a + 0x70) = lbl_801FD14C[0];
        fn_800E348C(a, 0x6c, 0, 1, 4);
        fn_80018CF0(a, 1, 1);
        *(unsigned int *)(a + 0x17c) &= ~0xc000u;
        fn_80080E3C(a);
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
            *(short *)(a + 0x9c) = 0;
        else
            *(short *)(a + 0x9c) = 1;
        *(short *)(a + 0x9e) = 0;
        ++a[0x92];
        /* Fall through. */
    case 3:
        if (fn_800E36CC(a)) {
            if (++*(short *)(a + 0x9e) <= 1) {
                fn_80129E1C(a, 0x27, 0);
                break;
            }
        } else if (!(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) ||
                   !*(short *)(a + 0x9c)) {
            break;
        }
        effect = *(void **)(a + 0xfe8);
        if (effect && fn_800C3358(effect, 0x297))
            fn_8019CAC0(effect);
        *(void **)(a + 0xfe8) = 0;
        effect = *(void **)(a + 0xfe4);
        if (effect && fn_800C3358(effect, 0x297))
            fn_8019CAC0(effect);
        *(void **)(a + 0xfe4) = 0;
        angle = fn_800E9124((float *)(a + 0x60), (float *)(target + 0x60));
        if (*(float *)(a + 0x70) > lbl_801FD158[0])
            angle = lbl_801FD14C[0] - angle;
        while (angle >= lbl_801FD14C[0])
            angle -= lbl_801FD150[0];
        while (angle <= lbl_801FD154[0])
            angle += lbl_801FD150[0];
        if (angle > lbl_801FD160[0] || angle < lbl_801FD164[0])
            a[0x92] = 7;
        else if (angle > lbl_801FD168[0] && angle < lbl_801FD16C[0])
            a[0x92] = 5;
        else if (angle < lbl_801FD170[0] && angle > lbl_801FD174[0])
            a[0x92] = 6;
        else
            a[0x92] = 4;
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) {
            fn_80018CF0(a, 2, 2);
            *(unsigned int *)(a + 0x17c) |= 0xc000;
            a[0x93] = 2;
        } else {
            a[0x93] = 0;
        }
        *(short *)(a + 0xfb4) = 0;
        ++a[0x7d0];
        if (a[0x1041] == 1)
            fn_800A26D0(a);
        break;
    case 4:
        fn_8007E134(a);
        break;
    case 5:
        fn_8007E588(a);
        break;
    case 6:
        fn_8007E8DC(a);
        break;
    case 7:
        fn_8007EC30(a);
        break;
    }
}

void fn_8007F4C8(void *object)
{
    typedef struct Vec { float x, y, z; } Vec;
    typedef struct Actor Actor;
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_80018CF0(void *, int, int);
    extern void fn_80080E3C(void *);
    extern int fn_80129D10(int, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019CAC0(void *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_80080BF4(void *, float *, float *, float *);
    extern void fn_80080DB4(Actor *, int, Vec *);
    extern void fn_800A26D0(void *);
    extern void fn_8007CA90(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FD178[], lbl_801FD17C[], lbl_801FD180[], lbl_801FD184[];
    extern const float lbl_801FD188[], lbl_801FD18C[], lbl_801FD190[], lbl_801FD194[];
    extern const float lbl_801FD198[], lbl_801FD19C[], lbl_801FD1A0[], lbl_801FD1A4[];
    extern const float lbl_801FD1A8[], lbl_801FD1AC[], lbl_801FD1B0[], lbl_801FD1B4[];
    extern const float lbl_801FD1B8[], lbl_801FD1BC[], lbl_801FD1C0[], lbl_801FD1C4[];
    extern const float lbl_801FD1C8[], lbl_801FD1CC[], lbl_801FD1D0[], lbl_801FD1D4[];
    extern const float lbl_801FD1D8[], lbl_801FD1DC[], lbl_801FD1E0[];
    unsigned char *a = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    int special = 0;
    void *effect;
    float matrix[12];
    Vec first, second, rotation;

    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 3, 0, 16, 4);
        a[0x7e7] = 1;
        if (*(float *)(a + 0x70) < lbl_801FD178[0])
            *(float *)(a + 0x70) = lbl_801FD17C[0];
        else
            *(float *)(a + 0x70) = lbl_801FD180[0];
        *(float *)(a + 0x7ec) = lbl_801FD184[0];
        *(unsigned int *)(a + 0x7e8) = 0x80000100;
        if (*(float *)(a + 0x70) <= lbl_801FD178[0])
            *(unsigned int *)(a + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(a + 0x7e8) = 0x81000100;
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000) &&
            (a[0x1041] != 2 || !(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000))) {
            if (a[0x1041] != 1)
                fn_80129D10(0, 0x3f);
            *(short *)(a + 0x1050) = 12000;
            *(short *)(a + 0x1054) = 0;
            a[0x1041] = 1;
            a[0x830] = 255;
        }
        *(unsigned int *)(a + 0x7a8) |= 0x1000;
        ++a[0x92];
        /* Fall through. */
    case 1:
        fn_800E36CC(a);
        if (*(float *)(a + 0x7ec) > lbl_801FD17C[0])
            *(float *)(a + 0x7ec) += step * lbl_801FD188[0];
        else
            *(float *)(a + 0x7ec) += step * lbl_801FD18C[0];
        if (*(float *)(a + 0x7ec) < lbl_801FD190[0])
            ++a[0x92];
        break;
    case 2:
        fn_800E348C(a, 0x6d, 0, 1, 4);
        fn_80018CF0(a, 1, 1);
        *(unsigned int *)(a + 0x17c) &= ~0xc000u;
        fn_80080E3C(a);
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
            *(short *)(a + 0x9c) = 0;
        else
            *(short *)(a + 0x9c) = 1;
        *(short *)(a + 0x9e) = 0;
        ++a[0x92];
        /* Fall through. */
    case 3:
        *(float *)(a + 0x7ec) = step * lbl_801FD194[0];
        if (fn_800E36CC(a)) {
            if (++*(short *)(a + 0x9e) <= 4) {
                fn_80129E1C(a, 0x27, 0);
                break;
            }
        } else if (!(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) ||
                   !*(short *)(a + 0x9c)) {
            break;
        }
        a[0x92] = 4;
        break;
    case 4:
        fn_800E348C(a, 0x6a, 0, 0, 4);
        fn_80018CF0(a, 2, 2);
        *(unsigned int *)(a + 0x17c) |= 0xc000;
        *(unsigned int *)(a + 0x7a8) &= ~0x100u;
        *(unsigned int *)(a + 0x7a8) &= ~0x1000u;
        *(short *)(a + 0xfb4) = 0;
        effect = *(void **)(a + 0xfe8);
        if (effect && fn_800C3358(effect, 0x297))
            fn_8019CAC0(effect);
        *(void **)(a + 0xfe8) = 0;
        effect = *(void **)(a + 0xfe4);
        if (effect && fn_800C3358(effect, 0x297))
            fn_8019CAC0(effect);
        *(void **)(a + 0xfe4) = 0;
        if (a[0x94] == 0x14)
            a[0x7d0] = 0;
        else
            a[0x7d0] += 6;
        a[0x7db] ^= 1;
        if ((*(unsigned int *)(a + 0x94) & 0xffff0000u) == 0x4c010000u && !a[0x7db])
            a[0x7d0] = 0;
        ++a[0x92];
        /* Fall through. */
    case 5:
        *(float *)(a + 0x7ec) = step * lbl_801FD194[0];
        if (fn_800E36CC(a))
            a[0x92] = 6;
        if ((*(unsigned int *)(a + 0x94) & 0xffff0000u) == 0x4c010000u)
            special = 1;
        if (*(float *)(a + 0xf4) == lbl_801FD198[0] && (a[0x7db] || special)) {
            rotation = *(Vec *)(a + 0x6c);
            fn_800F89C4(matrix, &rotation);
            first.x = lbl_801FD19C[0];
            first.y = lbl_801FD1A0[0];
            first.z = lbl_801FD1A4[0];
            second.x = lbl_801FD19C[0];
            second.y = first.y + lbl_801FD1A8[0];
            second.z = first.z;
            fn_80080BF4(a, matrix, &first.x, &second.x);
            first.x = lbl_801FD19C[0];
            first.y = lbl_801FD1AC[0];
            first.z = lbl_801FD1A4[0];
            second.x = lbl_801FD19C[0];
            second.y = first.y - lbl_801FD1A8[0];
            second.z = first.z;
            fn_80080BF4(a, matrix, &first.x, &second.x);
        } else if ((*(float *)(a + 0xf4) == lbl_801FD1B0[0] && !a[0x7db]) ||
                   (*(float *)(a + 0xf4) == lbl_801FD198[0] && special)) {
            rotation = *(Vec *)(a + 0x6c);
            fn_800F89C4(matrix, &rotation);
            first.x = lbl_801FD19C[0];
            first.y = lbl_801FD1B4[0];
            first.z = lbl_801FD1B8[0];
            second.x = lbl_801FD19C[0];
            second.y = first.y + lbl_801FD1A8[0];
            second.z = first.z + lbl_801FD1A8[0];
            fn_80080BF4(a, matrix, &first.x, &second.x);
            first.x = lbl_801FD19C[0];
            first.y = lbl_801FD1BC[0];
            first.z = lbl_801FD1C0[0];
            second.x = lbl_801FD19C[0];
            second.y = first.y - lbl_801FD1A8[0];
            second.z = first.z - lbl_801FD1A8[0];
            fn_80080BF4(a, matrix, &first.x, &second.x);
        } else if ((*(float *)(a + 0xf4) == lbl_801FD184[0] && a[0x7db]) ||
                   (*(float *)(a + 0xf4) == lbl_801FD198[0] && special)) {
            rotation = *(Vec *)(a + 0x6c);
            fn_800F89C4(matrix, &rotation);
            first.x = lbl_801FD19C[0];
            first.y = lbl_801FD1B8[0];
            first.z = lbl_801FD1C4[0];
            second.x = lbl_801FD19C[0];
            second.y = first.y;
            second.z = first.z + lbl_801FD1A8[0];
            fn_80080BF4(a, matrix, &first.x, &second.x);
            first.x = lbl_801FD19C[0];
            first.y = lbl_801FD1B8[0];
            first.z = lbl_801FD1C8[0];
            second.x = lbl_801FD19C[0];
            second.y = first.y;
            second.z = first.z - lbl_801FD1A8[0];
            fn_80080BF4(a, matrix, &first.x, &second.x);
            if (a[0x1041] == 1)
                fn_800A26D0(a);
        } else if ((*(float *)(a + 0xf4) == lbl_801FD1CC[0] && !a[0x7db]) ||
                   (*(float *)(a + 0xf4) == lbl_801FD198[0] && special)) {
            rotation = *(Vec *)(a + 0x6c);
            fn_800F89C4(matrix, &rotation);
            first.x = lbl_801FD19C[0];
            first.y = lbl_801FD1BC[0];
            first.z = lbl_801FD1B8[0];
            second.x = lbl_801FD19C[0];
            second.y = first.y - lbl_801FD1A8[0];
            second.z = first.z + lbl_801FD1A8[0];
            fn_80080BF4(a, matrix, &first.x, &second.x);
            first.x = lbl_801FD19C[0];
            first.y = lbl_801FD1B4[0];
            first.z = lbl_801FD1C0[0];
            second.x = lbl_801FD19C[0];
            second.y = first.y + lbl_801FD1A8[0];
            second.z = first.z - lbl_801FD1A8[0];
            fn_80080BF4(a, matrix, &first.x, &second.x);
            if (a[0x1041] == 1)
                fn_800A26D0(a);
            *(unsigned int *)(a + 0x7a8) &= ~0x10u;
        } else {
            goto finish_active;
        }
        first.x = lbl_801FD1D0[0];
        first.y = lbl_801FD17C[0];
        first.z = lbl_801FD1B0[0];
        fn_80080DB4((Actor *)a, 12, &first);
        first.x = lbl_801FD1D4[0];
        first.y = lbl_801FD1D8[0];
        first.z = lbl_801FD17C[0];
        fn_80080DB4((Actor *)a, 8, &first);
        fn_80129E1C(a, 0x18, 0);
        *(unsigned int *)(a + 0x7a8) &= ~0x100u;
finish_active:
        if (*(float *)(a + 0xf4) >= lbl_801FD1DC[0]) {
            if (a[0x94] == 0x14)
                fn_8007CA90(a);
            a[0x92] = 6;
        }
        break;
    case 6:
        fn_800E36CC(a);
        if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4) && !a[0x7e7] &&
            *(float *)(a + 0x7ec) <= lbl_801FD17C[0]) {
            if (a[0x94] != 0x14 && a[0x7d0] > 5u)
                fn_800FE8C0(a, 1, 0x1e);
            else
                fn_800FE8C0(a, 1, 1);
        } else {
            *(float *)(a + 0x7ec) += step * lbl_801FD1E0[0];
        }
        break;
    }
}

void fn_8007FE48(void *object)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_80018CF0(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FD1E4[], lbl_801FD1E8[], lbl_801FD1EC[], lbl_801FD1F0[];
    unsigned char *a = object;

    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 0x6e, 0, 0, 4);
        if (*(float *)(a + 0x70) < lbl_801FD1E4[0])
            *(float *)(a + 0x70) = lbl_801FD1E8[0];
        else
            *(float *)(a + 0x70) = lbl_801FD1EC[0];
        if (!a[0x7d5])
            a[0x7d5] = 5;
        a[0x7d0] = 0;
        ++a[0x92];
        /* Fall through. */
    case 1:
        if (fn_800E36CC(a))
            ++a[0x92];
        if (*(float *)(a + 0xf4) >= lbl_801FD1F0[0]) {
            *(unsigned int *)(a + 0x17c) |= 0x00800000;
            *(unsigned int *)(a + 0x17c) &= ~0x03000000;
            *(unsigned int *)(a + 0x17c) &= ~0x00400000;
            *(unsigned int *)(a + 0x17c) |= 0x8000;
            *(unsigned int *)(a + 0x17c) &= ~0x4000;
        }
        break;
    case 2:
        fn_800E348C(a, 0x6f, 0, 1, 4);
        *(unsigned int *)(a + 0x17c) |= 0x00800000;
        *(unsigned int *)(a + 0x17c) &= ~0x03000000;
        *(unsigned int *)(a + 0x17c) &= ~0x00400000;
        *(unsigned int *)(a + 0x17c) |= 0x8000;
        *(unsigned int *)(a + 0x17c) &= ~0x4000;
        fn_80129E1C(a, 0x28, 0);
        --a[0x7d5];
        *(short *)(a + 0x9c) = 0;
        ++a[0x92];
        /* Fall through. */
    case 3:
        if (fn_800E36CC(a)) {
            fn_80129E1C(a, 0x28, 0);
            if (!a[0x7d5])
                ++a[0x92];
            else
                --a[0x7d5];
        }
        break;
    case 4:
        fn_800E348C(a, 0x70, 0, 0, 4);
        if (a[0x94] == 0x14) {
            fn_80018CF0(a, 0, 0);
            *(unsigned int *)(a + 0x17c) &= ~0xc000;
        } else {
            fn_80018CF0(a, 2, 2);
            *(unsigned int *)(a + 0x17c) |= 0xc000;
        }
        a[0x7d8] = 0;
        ++a[0x92];
        /* Fall through. */
    case 5:
        if (fn_800E36CC(a))
            fn_800FE8C0(a, 1, 1);
        break;
    }
}
