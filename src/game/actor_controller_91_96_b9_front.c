#include "include_asm.h"

void fn_80099F94(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8009A240(void *);
    extern void fn_8019CAC0(void *);
    extern void (*lbl_8021C944[])(void *);
    extern void fn_800A28EC(void *, int);
    extern int fn_800A1C24(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_8021C9FC[];
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    unsigned int active = *(unsigned short *)(a + 0x9B6) & 1;

    *(float *)(a + 0x100) = *(float *)(lbl_803381B0 + 0x52478);
    if (active) {
        if (*(void **)(a + 0xFE0) == 0)
            fn_8009A240(actor);
    } else {
        fn_8019CAC0(*(void **)(a + 0xFE0));
        *(unsigned int *)(a + 0xFE0) = active;
    }
    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0) {
        if (*(float *)(a + 0x64) > *(float *)(a + 0x2E0) &&
            (a[0x94] != 0xB9 || (*(unsigned int *)(a + 0x8C) & 0x4000))) {
            *(float *)(a + 0x64) = *(float *)(a + 0x2E0);
            *(float *)(a + 0x260) = *(float *)(a + 0x2E0);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000))
            lbl_8021C944[a[0x90]](actor);
        else
            a[0x830] = 0;
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(a + 0x7A8) < 0) {
        if (fn_800A1C24(actor, 0x96) == 0) {
            unsigned char *context = lbl_803381B0;
            *(float *)(context + 0x1BC8) = 0.0f;
            *(unsigned int *)(context + 0xA78) &= ~0x800000;
        }
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(a + 0x7A8) & 0x10))
            fn_800DD9A0(actor, lbl_8021C9FC);
        fn_800DD4C4(actor);
    }
}

void fn_8009A108(void *actor)
{
    extern void fn_800A270C(void *, int);
    extern void fn_8009AE8C(void *);
    extern void *fn_800A2080(void *, void *);
    extern int fn_80129D10(int, int);
    typedef struct { float x, y, z; } Position;
    unsigned char *a = actor;
    unsigned char *collision = a + 0x5E8;
    unsigned char *effect;

    if (a[0x90] == 3 || *(short *)(collision + 0x102) == 0)
        return;
    if (a[0x95] == 1) {
        if (*(unsigned int *)(*(unsigned char **)(collision + 0xC0) + 0x38) & 0x02000000)
            *(short *)(a + 0xFAC) = 0;
        else
            fn_800A270C(actor, 50);
        if (*(short *)(a + 0xFAC) <= 0) {
            a[0x796] = 0;
            *(unsigned int *)(a + 0x7A8) |= 0x10;
            *(unsigned int *)(a + 0x7A8) |= 0x80000000;
            fn_8009AE8C(actor);
        } else {
            unsigned char s0 = a[0xFA8];
            unsigned char s1 = a[0xFA9];
            unsigned char s2 = a[0xFAA];
            unsigned char s3 = a[0xFAB];
            a[0x90] = s0;
            a[0x91] = s1;
            a[0x92] = s2;
            a[0x93] = s3;
        }
    } else {
        if (a[0x95] == 3) {
            fn_800A2080(actor, 0);
            fn_80129D10(0, 0x70);
            *(unsigned int *)(a + 0x7A8) |= 0x80000000;
            return;
        } else {
            effect = fn_800A2080(actor, 0);
            if (effect != 0) {
                *(Position *)(effect + 0x40) = *(Position *)(a + 0x60);
                effect[0x24C] = 255;
            }
        }
        fn_80129D10(0, 0x70);
        *(unsigned int *)(a + 0x7A8) |= 0x80000000;
    }
}

void fn_8009A240(void *actor)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern int fn_8019D630(void);
    unsigned char *a = actor;
    unsigned char *effect;
    effect = fn_800C503C(0x105, 0, *(void **)(a + 0x84), 0);
    *(void **)(a + 0xFE0) = effect;
    if (effect != 0) {
        fn_800EA618(effect + 0x258, actor, 0);
        *(float *)(effect + 0x238) = 0.0f;
        *(short *)(effect + 0xD4) = -1;
        *(float *)(effect + 0x98) = 5.0f;
        fn_8019D630();
        *(float *)(effect + 0x78) = 3.1415927410125732f;
        *(unsigned int *)(effect + 0x10C) = 0x1040100;
        *(float *)(effect + 0xB0) = 0.0f;
        *(float *)(effect + 0xB4) = 128.0f;
    }
}

void fn_8009A2F0(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801A8D30(void *, float);
    extern int fn_800A0740(void *, int);
    extern void fn_8009A450(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021CA34[];
    extern unsigned char *lbl_803381B0;
    unsigned char *a = actor;

    *(float *)(a + 0x2E8) = 10000.0f;
    *(unsigned int *)(a + 0x8C) = (*(unsigned int *)(a + 0x8C) & ~0x700u) | 0x10101000;
    fn_800DD9A0(actor, lbl_8021CA34);
    fn_801A8D30(actor, 1.6f);
    *(float *)(a + 0x70) = 0.0f;
    *(float *)(a + 0x74) = 0.0f;
    *(float *)(a + 0x78) = 0.0f;
    *(float *)(a + 0x7C) = 0.0f;
    *(float *)(a + 0x80) = 0.0f;
    switch (a[0x95]) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
        fn_800A0740(actor, 1500);
        fn_8009A450(actor, 0);
        *(unsigned int *)(a + 0x7A8) |= 0x10;
        break;
    case 1:
        if (*(signed char *)(lbl_803381B0 + 0xF1) <= 0)
            fn_800A0740(actor, 3000);
        else
            fn_800A0740(actor, 1500);
        *(unsigned int *)(a + 0x7A8) |= 0x10;
        break;
    case 7:
        fn_8009A450(actor, 1);
        fn_800A0740(actor, 1500);
        break;
    case 9:
        fn_800A0740(actor, 1000);
        break;
    default:
        fn_800A0740(actor, 1500);
        break;
    }
    fn_800FE8C0(actor, 1, a[0x95]);
}

extern void *fn_800C503C(int, int, void *, int);

void fn_8009A450(void *actor, int variant)
{
    void *effect;
    int id = 0x11F;

    if (!variant)
        id = 0x11C;
    effect = fn_800C503C(id, 0, *(void **)((unsigned char *)actor + 0x84), 0);
    *(void **)((unsigned char *)actor + 0xFE4) = effect;
    if (effect) {
        *(short *)((unsigned char *)effect + 0xD4) = -1;
        *(float *)((unsigned char *)effect + 0x98) = 6.0f;
        *(float *)((unsigned char *)effect + 0x238) = 80.0f;
        *(unsigned int *)((unsigned char *)effect + 0x10C) = 0x01040100;
        if (!variant) {
            *(float *)((unsigned char *)effect + 0xB0) = 0.0f;
            *(float *)((unsigned char *)effect + 0xB4) = 128.0f;
        }
        *(void **)((unsigned char *)actor + 0xFE4) = effect;
    }
}

extern void (*lbl_8021C960[])(void *);

void fn_8009A500(void *actor)
{
    lbl_8021C960[((unsigned char *)actor)[0x91]](actor);
}
