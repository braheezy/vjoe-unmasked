#include "include_asm.h"

void fn_800AD3DC(unsigned char *actor)
{
    typedef struct { float x, y, z; } VectorAD3DC;
    struct ActorA9Links;
    extern unsigned int *lbl_803381B0;
    extern const float lbl_801FF548[], lbl_801FF54C[], lbl_801FF550[];
    extern const float lbl_801FF554[], lbl_801FF558[], lbl_801FF55C[];
    extern const float lbl_801FF560[], lbl_801FF564[], lbl_801FF568[];
    extern void (*lbl_8021E36C[])(void *);
    extern unsigned char lbl_802162E0[], lbl_802163C0[], lbl_802163F8[];
    extern unsigned char lbl_80216388[], lbl_80216468[], lbl_80216430[];
    extern int fn_800B5B84(unsigned char *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800B3608(struct ActorA9Links *);
    extern void fn_8019C7CC(void *);
    extern void fn_8019C5C0(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    extern void fn_800A0A24(void *, int);
    unsigned char *context = (unsigned char *)lbl_803381B0;
    float step = *(float *)(context + 0x52484);

    *(float *)(actor + 0x100) = *(float *)(context + 0x52478);
    if (actor[0x95] == 0) {
        if (actor[0x90] <= 5) {
            if (fn_800B5B84(actor)) {
                unsigned char *context = (unsigned char *)lbl_803381B0;
                *(float *)(context + 0x1bc8) = lbl_801FF548[0];
                *(float *)(context + 0x1bb4) = lbl_801FF54C[0];
                *(float *)(context + 0x1ba8) = lbl_801FF54C[0];
                *(unsigned int *)(context + 0xa78) |= 0x800000;
            } else {
                unsigned char *context = (unsigned char *)lbl_803381B0;
                *(unsigned int *)(context + 0xa78) &= ~0x800000u;
                *(float *)(context + 0x1bb4) = lbl_801FF550[0];
                *(float *)(context + 0x1ba8) = lbl_801FF550[0];
                *(float *)(context + 0x1bc8) = lbl_801FF550[0];
            }
        }
        if (*(unsigned short *)((unsigned char *)lbl_803381B0 + 0x52430) == 0)
            actor[0x15b] = 0;
        if (actor[0x15b] == 0) {
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2e0)) {
                *(float *)(actor + 0x64) = *(float *)(actor + 0x2e0);
                *(float *)(actor + 0x260) = *(float *)(actor + 0x2e0);
            }
            if (!(lbl_803381B0[0xa80/4] & 0x2000) && !(*(unsigned int *)(actor + 0x7a8) & 0x20)) {
                *(float *)(actor + 0x7ec) -= step * lbl_801FF554[0];
                if (*(float *)(actor + 0x7ec) < lbl_801FF558[0])
                    *(float *)(actor + 0x7ec) = lbl_801FF558[0];
                *(float *)(actor + 0x64) += *(float *)(actor + 0x7ec) * step;
            }
            if (*(float *)(actor + 0x64) < *(float *)(actor + 0x2d4)) {
                *(float *)(actor + 0x260) = *(float *)(actor + 0x2d4);
                *(float *)(actor + 0x64) = *(float *)(actor + 0x2d4);
                *(unsigned int *)(actor + 0x7e8) = 0;
                *(float *)(actor + 0x7ec) = lbl_801FF550[0];
                *(float *)(actor + 0x7f0) = lbl_801FF550[0];
                actor[0x7e7] = 0;
            }
            if (!(lbl_803381B0[0xa80/4] & 0x2000))
                lbl_8021E36C[actor[0x90]](actor);
            else
                actor[0x830] = 0;
            if (*(unsigned int *)(actor + 0x7a8) & 1)
                *(float *)(actor + 0x60) = lbl_801FF550[0];
        } else if (actor[0x15b] == 2) {
            fn_800A28EC(actor, 0);
        }
        while (*(float *)(actor + 0x70) >= lbl_801FF55C[0])
            *(float *)(actor + 0x70) -= lbl_801FF560[0];
        while (*(float *)(actor + 0x70) <= lbl_801FF564[0])
            *(float *)(actor + 0x70) += lbl_801FF560[0];
        if (*(short *)(actor + 0x9d2) == 0) {
            if (*(float *)(actor + 0x70) > lbl_801FF568[0])
                *(unsigned short *)(actor + 0xd8) |= 0x100;
            else
                *(unsigned short *)(actor + 0xd8) &= ~0x100;
        }
        if (*(int *)(actor + 0x7a8) < 0) {
            fn_800B3608((struct ActorA9Links *)actor);
            fn_8019C7CC(*(void **)(actor + 0x1074));
            fn_8019C7CC(*(void **)(actor + 0x1078));
            fn_8019C5C0(actor);
        } else {
            if (*(unsigned char **)(actor + 0x1074)) {
                if (*(unsigned int *)(actor + 0x8c) & 0x10)
                    *(unsigned int *)(*(unsigned char **)(actor + 0x1074) + 0x8c) |= 0x10;
                else
                    *(unsigned int *)(*(unsigned char **)(actor + 0x1074) + 0x8c) &= ~0x10u;
                (*(unsigned char **)(actor + 0x1074))[0x277] = actor[0x277];
                *(VectorAD3DC *)(*(unsigned char **)(actor + 0x1074) + 0x25c) =
                    *(VectorAD3DC *)(*(unsigned char **)(actor + 0x1074) + 0x60);
            }
            if (*(unsigned char **)(actor + 0x1078)) {
                if (*(unsigned int *)(actor + 0x8c) & 0x10)
                    *(unsigned int *)(*(unsigned char **)(actor + 0x1078) + 0x8c) |= 0x10;
                else
                    *(unsigned int *)(*(unsigned char **)(actor + 0x1078) + 0x8c) &= ~0x10u;
                (*(unsigned char **)(actor + 0x1078))[0x277] = actor[0x277];
                *(VectorAD3DC *)(*(unsigned char **)(actor + 0x1078) + 0x25c) =
                    *(VectorAD3DC *)(*(unsigned char **)(actor + 0x1078) + 0x60);
            }
            if (!(*(unsigned int *)(actor + 0x7a8) & 0x10)) {
                fn_800DD9A0(actor, lbl_802162E0);
                fn_800DD9A0(actor, lbl_802163C0);
                fn_800DD9A0(actor, lbl_802163F8);
                fn_800DD9A0(actor, lbl_80216388);
                fn_800DD9A0(actor, lbl_80216468);
                fn_800DD9A0(actor, lbl_80216430);
            }
            fn_800DD4C4(actor);
            fn_800A0A24(actor, 2);
        }
    } else {
        if (*(unsigned short *)(context + 0x52430) == 0)
            actor[0x15b] = 0;
        if (actor[0x15b] == 0) {
            if (!(lbl_803381B0[0xa80/4] & 0x2000))
                lbl_8021E36C[actor[0x90]](actor);
            else
                actor[0x830] = 0;
        } else if (actor[0x15b] == 2) {
            fn_800A28EC(actor, 0);
        }
        if (*(int *)(actor + 0x7a8) < 0)
            fn_8019C5C0(actor);
    }
}

extern const float lbl_801FF56C[];
extern unsigned int *lbl_803381B0;
extern void fn_800B58B0(void);
extern void fn_8019C5C0(void *);
extern void fn_800C5430(int);
extern void fn_800A270C(void *, int);
extern void fn_800FE8C0(void *, int, int);
extern void fn_8018D940(void *, int, int);

void fn_800AD870(unsigned char *actor)
{
    unsigned char *work = actor + 0x5e8;
    if (*(short *)(work + 0x102) == 0 || actor[0x830] == 0xff)
        return;
    actor[0xfa8] = 1;
    *(float *)(actor + 0x2e8) = lbl_801FF56C[0];
    if ((unsigned int)(actor[0x91] - 0x13) <= 1)
        fn_800B58B0();
    if (*(void **)(actor + 0x1068)) {
        fn_8019C5C0(*(void **)(actor + 0x1068));
        *(void **)(actor + 0x1068) = 0;
        fn_800C5430(0x2b8);
    }
    *(short *)(actor + 0x9b4) &= ~7;
    *(unsigned int *)(actor + 0x7a8) &= ~0x20u;
    work = *(unsigned char **)(work + 0xc0);
    if (*(unsigned int *)(work + 0x5c) & 4) {
        fn_800A270C(actor, 100);
        if (*(short *)(actor + 0xfac) <= 0)
            fn_800FE8C0(actor, 3, 0);
        else
            fn_800FE8C0(actor, 1, 0x10);
    } else if (actor[0x1041] == 1) {
        if (lbl_803381B0[0xaa4 / 4] & 0x40000000)
            fn_800FE8C0(actor, 1, 0x1b);
        else
            fn_800FE8C0(actor, 1, 0x1a);
    } else {
        if (*(unsigned int *)(work + 0x38) & 0x20000)
            fn_800A270C(actor, 50);
        else
            fn_800A270C(actor, 30);
        if (*(unsigned int *)(work + 0x38) & 0x100) {
            fn_8018D940(actor, 0, 0);
            fn_800FE8C0(actor, 2, 7);
        } else if (lbl_803381B0[0xaa4 / 4] & 0x40000000)
            fn_800FE8C0(actor, 2, 3);
        else
            fn_800FE8C0(actor, 2, 0);
        actor[0x830] = 0;
        if (*(short *)(actor + 0xfac) <= 0)
            fn_800FE8C0(actor, 3, 0);
    }
}

extern unsigned char lbl_802162E0[];

extern unsigned char lbl_80216350[];

extern unsigned char lbl_8021E388[];

extern unsigned int *lbl_803381B0;

extern void *fn_800DD9A0(void *, void *);

extern void fn_800B58F4(unsigned char *);

extern void fn_800A3118(void *);

extern void fn_800FE8C0(void *, int, int);

void fn_800ADA58(unsigned char *actor)
{
    typedef struct {
        unsigned char pad[0xfac];
        short health;
        short initialHealth;
    } Health;
    if (actor[0x95] == 0) {
        *(float *)(actor + 0x9ec) = 1.0f;
        *(unsigned int *)(actor + 0xb8c) = *(unsigned int *)(actor + 0x168);
        *(short *)(actor + 0x9d2) = 0;
        *(float *)(actor + 0x2e8) = 100.0f;
        fn_800DD9A0(actor, lbl_802162E0);
        *(void **)(actor + 0xe4) = lbl_8021E388;
        fn_800DD9A0(actor, lbl_80216350);
        ((Health *)actor)->health = 6000;
        if (((unsigned char *)lbl_803381B0)[0xf1] == 2)
            ((Health *)actor)->health = 9000;
        if (((unsigned char *)lbl_803381B0)[0xf1] == 3)
            ((Health *)actor)->health += ((Health *)actor)->health / 2;
        ((Health *)actor)->initialHealth = ((Health *)actor)->health;
        actor[0x1266] = 100;
        fn_800B58F4(actor);
        fn_800A3118(actor);
        fn_800FE8C0(actor, 1, 0);
    } else {
        ((Health *)actor)->health = 1;
        *(unsigned int *)(actor + 0x8c) &= ~4u;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        fn_800FE8C0(actor, 1, 10);
    }
}

extern void (*lbl_8021E3D8[])(void *);

void fn_800ADB88(void *actor)
{
    lbl_8021E3D8[*((unsigned char *)actor + 0x91)](actor);
    *(short *)((char *)actor + 0x9d2) = 0;
    if (*(short *)((char *)actor + 0xfac) < 1500) {
        if (*(short *)((char *)actor + 0x9b8) != 2)
            *(short *)((char *)actor + 0x9b6) = 0;
        *(short *)((char *)actor + 0x9b8) = 2;
    } else if (*(short *)((char *)actor + 0xfac) < 4000) {
        if (*(short *)((char *)actor + 0x9b8) != 1)
            *(short *)((char *)actor + 0x9b6) = 0;
        *(short *)((char *)actor + 0x9b8) = 1;
    } else {
        *(short *)((char *)actor + 0x9b8) = 0;
    }
}

extern unsigned int *lbl_803381B0;

extern void fn_800FE8C0(void *, int, int);

int fn_800ADC24(void *actor) {
    if (lbl_803381B0[0xa70 / 4] & 0x8000) {
        fn_800FE8C0(actor, 1, 0);
        return 1;
    }
    if (*(unsigned int *)((char *)actor + 0x178) & 0x100) {
        fn_800FE8C0(actor, 1, 0x10);
        return 1;
    }
    return 0;
}

int fn_800ADC84(void *actor) {
    *(short *)((char *)actor + 0xfb4) = 0;
    switch (*(short *)((char *)actor + 0x9b8)) {
    case 0:
    case 1:
    case 2:
        if (*(short *)((char *)actor + 0x9b6) == 0) {
            fn_800FE8C0(actor, 1, 2);
            (*(short *)((char *)actor + 0x9b6))++;
            return 1;
        } else {
            fn_800FE8C0(actor, 1, 0xf);
            return 1;
        }
    }
    return 0;
}

int fn_800ADD10(void *actor) {
    if (*(unsigned int *)((char *)actor + 0x178) & 0x100) {
        fn_800FE8C0(actor, 1, 0x10);
        return 1;
    }
    return 0;
}

int fn_800ADD54(unsigned char *actor)
{
    extern void *fn_800A1CC4(void *, int);
    *(short *)(actor + 0xfb4) = 0;
    switch (*(short *)(actor + 0x9b8)) {
    case 0:
    case 1:
    case 2:
        switch (*(short *)(actor + 0x9b6)) {
        case 0:
            fn_800FE8C0(actor, 1, 3);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 1:
            if (fn_800A1CC4(0, 0xa2))
                fn_800B58B0();
            fn_800FE8C0(actor, 1, 8);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 2:
            if (fn_800A1CC4(0, 0xa2))
                fn_800FE8C0(actor, 1, 0x11);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 3:
            fn_800FE8C0(actor, 1, 0xd);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 4:
            *(short *)(actor + 0x9c0) =
                ((signed char *)lbl_803381B0)[0xf1] == 0 ? 3 :
                ((signed char *)lbl_803381B0)[0xf1] == 1 ? 5 : 7;
            fn_800FE8C0(actor, 1, 0x1c);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 5:
            fn_800FE8C0(actor, 1, 0x16);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 6:
            fn_800FE8C0(actor, 1, 0x18);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 7:
            fn_800FE8C0(actor, 1, 0xd);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 8:
            fn_800FE8C0(actor, 1, 0x28);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 9:
            fn_800FE8C0(actor, 1, 0xd);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 10:
            fn_800FE8C0(actor, 1, 0x17);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 11:
            if (*(short *)(actor + 0x9b8) == 0)
                *(short *)(actor + 0x9ba) = ((signed char *)lbl_803381B0)[0xf1] > 1 ? 7 : 5;
            else if (*(short *)(actor + 0x9b8) == 1)
                *(short *)(actor + 0x9ba) = ((signed char *)lbl_803381B0)[0xf1] > 1 ? 8 : 6;
            else
                *(short *)(actor + 0x9ba) = ((signed char *)lbl_803381B0)[0xf1] > 1 ? 10 : 7;
            fn_800FE8C0(actor, 1, 4);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 12:
            if (fn_800A1CC4(0, 0xa2))
                fn_800B58B0();
            fn_800FE8C0(actor, 1, 0x14);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 13:
            fn_800FE8C0(actor, 1, 0x27);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 14:
            if (fn_800A1CC4(0, 0xa2))
                fn_800B58B0();
            fn_800FE8C0(actor, 1, 8);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 15:
            if (fn_800A1CC4(0, 0xa2))
                fn_800FE8C0(actor, 1, 0x11);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 16:
            fn_800FE8C0(actor, 1, 0x17);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 17:
            *(short *)(actor + 0x9c0) =
                ((signed char *)lbl_803381B0)[0xf1] == 0 ? 3 :
                ((signed char *)lbl_803381B0)[0xf1] == 1 ? 5 : 7;
            fn_800FE8C0(actor, 1, 0x1c);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 18:
            fn_800FE8C0(actor, 1, 0x24);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 19:
            fn_800FE8C0(actor, 1, 0x16);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 20:
            fn_800FE8C0(actor, 1, 0xd);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 21:
            if (fn_800A1CC4(0, 0xa2))
                fn_800B58B0();
            fn_800FE8C0(actor, 1, 0x13);
            ++*(short *)(actor + 0x9b6);
            return 1;
        case 22:
        default:
            if (*(short *)(actor + 0x9b8) == 0)
                *(short *)(actor + 0x9ba) = ((signed char *)lbl_803381B0)[0xf1] > 1 ? 7 : 5;
            else if (*(short *)(actor + 0x9b8) == 1)
                *(short *)(actor + 0x9ba) = ((signed char *)lbl_803381B0)[0xf1] > 1 ? 8 : 6;
            else
                *(short *)(actor + 0x9ba) = ((signed char *)lbl_803381B0)[0xf1] > 1 ? 10 : 7;
            fn_800FE8C0(actor, 1, 4);
            *(short *)(actor + 0x9b6) = 0;
            return 1;
        }

    }
    return 0;
}

void fn_800AE1F0(unsigned char *actor)
{
    extern int fn_800ADC24(void *);
    extern int fn_800ADC84(void *);
    extern void fn_8002DBE0(unsigned char *, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern float fn_8019D6A4(void);
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern const float lbl_801FF578[], lbl_801FF57C[], lbl_801FF580[], lbl_801FF584[];
    extern const float lbl_801FF588[], lbl_801FF58C[], lbl_801FF590[], lbl_801FF594[];
    float angle;
    float dt = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    *(float *)(actor + 0xa4) -= dt;
    switch (actor[0x92]) {
    case 0:
        *(float *)(actor + 0x2e8) = lbl_801FF578[0];
        if (fn_800ADC24(actor))
            break;
        actor[0x7e7] = 0;
        *(unsigned int *)(actor + 0x7a8) &= ~0x20u;
        *(unsigned int *)(actor + 0x8c) |= 0x9000;
        fn_8002DBE0(actor, 0, 0);
        fn_800A42C4(actor, 0, 0, 0x80000001, 8);
        *(float *)(actor + 0xa4) = fn_8019D6A4() * lbl_801FF57C[0] + lbl_801FF580[0];
        ++actor[0x92];
    case 1:
        angle = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = angle;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), angle, dt * lbl_801FF584[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FF588[0])
            *(float *)(actor + 0x70) -= lbl_801FF58C[0];
        while (*(float *)(actor + 0x70) <= lbl_801FF590[0])
            *(float *)(actor + 0x70) += lbl_801FF58C[0];
        fn_800E36CC(actor);
        if (!(lbl_803381B0[0xa70 / 4] & 0x8000) && *(float *)(actor + 0xa4) < lbl_801FF594[0])
            fn_800ADC84(actor);
        break;
    }
}

struct ActorAED08;

void fn_800AE3B4(unsigned char *actor)
{
    typedef struct { float x, y, z; } VectorAE3B4;
    extern void fn_800AED08(struct ActorAED08 *);
    /* This immutable table has another function-local vector view in the unit. */
    extern const VectorAE3B4 movementOffsetAE3B4 __asm__("lbl_801FF598");
    extern const float lbl_801FF5A4[], lbl_801FF5A8[];
    extern const float lbl_801FF5B0[], lbl_801FF5B4[], lbl_801FF5B8[], lbl_801FF5BC[];
    extern const float lbl_801FF5C0[], lbl_801FF5C4[], lbl_801FF5C8[], lbl_801FF5CC[];
    extern const float lbl_801FF5D0[], lbl_801FF5D4[], lbl_801FF5D8[], lbl_801FF5DC[];
    extern unsigned char lbl_802C6280[];
    extern float lbl_8021E47C[];
    extern void fn_8003B2D8(void *, int);
    extern void fn_800B32FC(void *, void (*)(void *, int), int, unsigned int);
    extern void fn_8002DBE0(unsigned char *, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern float fn_80033188(float *, float *);
    extern void fn_80032FC0(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_800332C4(float *, float *, float *, float);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8019D630(void);
    extern float fn_8019D6A4(void);
    extern void *fn_8003B5FC(float *, int, int, int, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    float angle, distance;
    float dt = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    VectorAE3B4 target, position;
    unsigned char *player;
    *(float *)(actor + 0xa4) -= dt;
    switch (actor[0x92]) {
    case 0:
        fn_800B32FC(actor, fn_8003B2D8, 1000, 0);
        *(float *)(actor + 0x2e8) = lbl_801FF5A4[0];
        *(unsigned int *)(actor + 0x7a8) |= 0x20;
        *(unsigned int *)(actor + 0x8c) |= 0x9000;
        actor[0x7e7] = 1;
        fn_8002DBE0(actor, 0, 0);
        fn_800A42C4(actor, 0x80000000, 0, 0x80000001, 8);
        *(float *)(actor + 0xa4) = lbl_801FF5A8[0];
        *(float *)(actor + 0x268) = 0.0f;
        ++actor[0x92];
    case 1:
    case 3:
    case 5:
        angle = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = angle;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), angle, dt * lbl_801FF5B0[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FF5B4[0])
            *(float *)(actor + 0x70) -= lbl_801FF5B8[0];
        while (*(float *)(actor + 0x70) <= lbl_801FF5BC[0])
            *(float *)(actor + 0x70) += lbl_801FF5B8[0];
        player = lbl_802C6280;
        target = movementOffsetAE3B4;
        if (*(float *)(player + 0x70) > lbl_801FF5C0[0])
            target.z = -target.z;
        fn_801C8C60((float *)&target, (float *)(player + 0x60), (float *)&target);
        *(float *)(actor + 0x268) += dt * lbl_801FF5C4[0];
        if (*(float *)(actor + 0x268) > lbl_801FF5C8[0])
            *(float *)(actor + 0x268) = lbl_801FF5C8[0];
        if (*(float *)(actor + 0xa4) < 0.0f) {
            if ((actor[0x92] == 1 && (fn_8019D630() & 3) == 0) ||
                (actor[0x92] == 3 && (fn_8019D630() & 1) == 0) ||
                actor[0x92] == 5) {
                *(float *)(actor + 0xa4) = fn_8019D6A4() * lbl_801FF5CC[0] + lbl_801FF5D0[0];
                actor[0x92] = 6;
            } else {
                *(float *)(actor + 0xa4) = lbl_801FF5D4[0];
                ++actor[0x92];
            }
            break;
        }
        distance = *(float *)(actor + 0x268);
        if ((fn_80033188((float *)&target, (float *)(actor + 0x60)) < 0.0f) ?
            -fn_80033188((float *)&target, (float *)(actor + 0x60)) > distance :
            fn_80033188((float *)&target, (float *)(actor + 0x60)) > distance) {
            fn_80032FC0((float *)&target, (float *)(actor + 0x60), (float *)&target);
            fn_800EA3D0((float *)&target, (float *)&target);
            fn_800332C4((float *)(actor + 0x60), (float *)&target, (float *)(actor + 0x60), dt * *(float *)(actor + 0x268));
        }
        fn_800E36CC(actor);
        fn_800AED08((struct ActorAED08 *)actor);
        break;
    case 2:
    case 4:
        position = *(VectorAE3B4 *)(actor + 0x19c);
        position.y += lbl_801FF5D8[0];
        fn_8003B5FC((float *)&position, 4, 40, 60, 40, 0x34d);
        *(float *)(actor + 0x64) -= lbl_8021E47C[15 - (((int)*(float *)(actor + 0xa4) >> 1) & 15)];
        if (*(float *)(actor + 0xa4) < 0.0f) {
            *(float *)(actor + 0xa4) = fn_8019D6A4() * lbl_801FF5CC[0] + lbl_801FF5D0[0];
            ++actor[0x92];
        }
        break;
    case 6:
        angle = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = angle;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), angle, dt * lbl_801FF5DC[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FF5B4[0])
            *(float *)(actor + 0x70) -= lbl_801FF5B8[0];
        while (*(float *)(actor + 0x70) <= lbl_801FF5BC[0])
            *(float *)(actor + 0x70) += lbl_801FF5B8[0];
        fn_800E36CC(actor);
        fn_800AED08((struct ActorAED08 *)actor);
        if (*(float *)(actor + 0xa4) < 0.0f) {
            if (*(float *)(actor + 0x2d4) < 0.0f) {
                *(short *)(actor + 0x9c0) =
                    ((signed char *)lbl_803381B0)[0xf1] == 0 ? 3 :
                    ((signed char *)lbl_803381B0)[0xf1] == 1 ? 5 : 7;
                fn_800FE8C0(actor, 1, 0x1c);
            } else {
                *(unsigned int *)(actor + 0x7a8) &= ~0x20u;
                fn_800FE8D8(actor, 1, 0x15, 4, 0);
            }
        }
        break;
    }
}

struct ActorAED08;
extern void fn_800AED08(struct ActorAED08 *);

void fn_800AE92C(unsigned char *actor)
{
    typedef struct { float x, y, z; } VectorAE92C;
    extern const VectorAE92C lbl_801FF598;
    extern const float lbl_801FF5E0[], lbl_801FF5E4[], lbl_801FF5E8[];
    extern const float lbl_801FF5EC[], lbl_801FF5F0[], lbl_801FF5F4[], lbl_801FF5F8[];
    extern const float lbl_801FF5FC[], lbl_801FF600[], lbl_801FF604[];
    extern unsigned char lbl_802C6280[];
    extern void fn_8002DBE0(unsigned char *, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern float fn_80033188(float *, float *);
    extern void fn_80032FC0(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_800332C4(float *, float *, float *, float);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_8019D6A4(void);
    float angle, distance;
    float dt = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    VectorAE92C target;
    unsigned char *player;
    *(float *)(actor + 0xa4) -= dt;
    switch (actor[0x92]) {
    case 0:
        *(float *)(actor + 0x2e8) = lbl_801FF5E0[0];
        *(unsigned int *)(actor + 0x7a8) |= 0x20;
        *(unsigned int *)(actor + 0x8c) |= 0x9000;
        fn_8002DBE0(actor, 0, 0);
        fn_800A42C4(actor, 0x80000000, 0, 0x80000001, 3);
        *(float *)(actor + 0xa4) = lbl_801FF5E4[0];
        ++actor[0x92];
        break;
    case 1:
    case 4:
        angle = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = angle;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), angle, dt * lbl_801FF5E8[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FF5EC[0])
            *(float *)(actor + 0x70) -= lbl_801FF5F0[0];
        while (*(float *)(actor + 0x70) <= lbl_801FF5F4[0])
            *(float *)(actor + 0x70) += lbl_801FF5F0[0];
        player = lbl_802C6280;
        target = lbl_801FF598;
        if (*(float *)(player + 0x70) > lbl_801FF5F8[0])
            target.z = -target.z;
        fn_801C8C60((float *)&target, (float *)(player + 0x60), (float *)&target);
        *(float *)(actor + 0x268) += dt * lbl_801FF5FC[0];
        if (*(float *)(actor + 0x268) > lbl_801FF600[0])
            *(float *)(actor + 0x268) = lbl_801FF600[0];
        distance = *(float *)(actor + 0x268);
        if ((fn_80033188((float *)&target, (float *)(actor + 0x60)) < lbl_801FF604[0]) ?
            -fn_80033188((float *)&target, (float *)(actor + 0x60)) > distance :
            fn_80033188((float *)&target, (float *)(actor + 0x60)) > distance) {
            fn_80032FC0((float *)&target, (float *)(actor + 0x60), (float *)&target);
            fn_800EA3D0((float *)&target, (float *)&target);
            fn_800332C4((float *)(actor + 0x60), (float *)&target, (float *)(actor + 0x60), dt * *(float *)(actor + 0x268));
        }
        fn_800E36CC(actor);
        fn_800AED08((struct ActorAED08 *)actor);
        if (*(float *)(actor + 0xa4) < lbl_801FF604[0]) {
            if (actor[0x92] == 1)
                ++actor[0x92];
            else if (actor[0x91] == 0x27)
                fn_800FE8C0(actor, 1, 0x22);
            else {
                *(short *)(actor + 0x9c0) =
                    ((signed char *)lbl_803381B0)[0xf1] == 0 ? 3 :
                    ((signed char *)lbl_803381B0)[0xf1] == 1 ? 5 : 7;
                fn_800FE8C0(actor, 1, 9);
            }
        }
        break;
    case 2:
        fn_800A42C4(actor, 0x8000000d, 0, 0, 3);
        fn_80129E1C(actor, (fn_8019D630() & 3) + 0x19, 0);
        ++actor[0x92];
    /* Fall through. */
    case 3:
        fn_800E36CC(actor);
        fn_800AED08((struct ActorAED08 *)actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            fn_800A42C4(actor, 0x80000000, 0, 0x80000001, 3);
            *(float *)(actor + 0xa4) = fn_8019D6A4() * lbl_801FF5E4[0] + lbl_801FF5E4[0];
            ++actor[0x92];
        }
        break;
    }
}

typedef struct ActorAED08 {
    unsigned char pad00[0x64];
    float position64;
    unsigned char pad68[0x2B];
    unsigned char phase93;
} ActorAED08;

extern float lbl_8021E4BC[8];

void fn_800AED08(ActorAED08* actor) {
    actor->phase93++;
    actor->position64 += lbl_8021E4BC[(actor->phase93 & 0x1C) >> 2];
}

extern void fn_8003B2D8(void *, int);
extern void fn_800B32FC(void *, void (*)(void *, int), int, unsigned int);
extern void fn_8003BF24(void *);

void fn_800AED34(void *actor) {
    if (*((unsigned char *)actor + 0x92) == 0) {
        fn_800B32FC(actor, fn_8003B2D8, 1000, 0);
    }
    fn_8003BF24(actor);
}

void fn_800AED84(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern const float lbl_801FF608[], lbl_801FF60C[], lbl_801FF610[];
    extern const float lbl_801FF614[], lbl_801FF618[], lbl_801FF61C[], lbl_801FF620[];
    float dt = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    *(float *)(actor + 0xa4) += dt;
    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 0x8000001d, 0, 0, 2);
        *(float *)(actor + 0xa4) = lbl_801FF608[0];
        *(short *)(actor + 0xfb4) += 100;
        if (*(short *)(actor + 0xfb4) >= 200) {
            fn_800FE8C0(actor, 1, 3);
            break;
        }
        *(unsigned int *)(actor + 0x7a8) |= 0x30;
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x7ec) = dt * lbl_801FF60C[0];
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60, *(float *)(actor + 0x70), dt * lbl_801FF610[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FF614[0])
            *(float *)(actor + 0x70) -= lbl_801FF618[0];
        while (*(float *)(actor + 0x70) <= lbl_801FF61C[0])
            *(float *)(actor + 0x70) += lbl_801FF618[0];
        if (*(float *)(actor + 0xa4) > lbl_801FF620[0]) {
            *(unsigned int *)(actor + 0x7a8) &= ~0x30u;
            fn_800FE8C0(actor, 1, 15);
        }
        break;
    }
}

extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
extern void fn_800B33B8(void *);
extern int fn_80129D10(int, int);
extern int fn_800E36CC(unsigned char *);

void fn_800AEF38(unsigned char *actor)
{
    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 0x47, 0, 0, 0);
        fn_800B33B8(actor);
        fn_80129D10(0, 0x40);
        actor[0x92]++;
    case 1:
        if (fn_800E36CC(actor)) {
            fn_800FE8C0(actor, 1, 0x19);
        }
        break;
    }
}

void fn_800AEFD0(unsigned char *actor)
{
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A1924(void *, float *, float *, int, int);
    extern void fn_800A1B68(unsigned char *);
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern const float lbl_801FF624[], lbl_801FF628[], lbl_801FF62C[], lbl_801FF630[];
    extern const float lbl_801FF634[], lbl_801FF638[], lbl_801FF63C[], lbl_801FF640[];
    extern const float lbl_801FF644[], lbl_801FF648[];
    float first[4], second[4];
    float angle;
    float dt = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    *(float *)(actor + 0xa4) -= dt;
    switch (actor[0x92]) {
    case 0:
        if (actor[0x91] == 0x1e) {
            fn_800A42C4(actor, 0x8000000d, 0, 0, 3);
            fn_80129E1C(actor, (fn_8019D630() & 3) + 0x19, 0);
            *(float *)(actor + 0xa4) = lbl_801FF624[0];
            actor[0x92]++;
        } else if (actor[0x91] == 0x19) {
            if (*(float *)(actor + 0x64) < *(float *)(actor + 0x2d4))
                fn_800A42C4(actor, 0, 0, 0x80000001, 8);
            else
                fn_800A42C4(actor, 0x80000000, 0, 0x80000001, 8);
            actor[0x92] = 2;
            *(float *)(actor + 0xa4) = lbl_801FF624[0];
        } else {
            first[0] = lbl_801FF628[0];
            first[1] = lbl_801FF628[0];
            first[2] = lbl_801FF628[0];
            second[0] = lbl_801FF62C[0];
            second[1] = lbl_801FF628[0];
            second[2] = lbl_801FF630[0];
            *(float *)(actor + 0x7dc) = lbl_801FF634[0];
            fn_800A1924(actor, first, second, 4, 1);
            fn_800A42C4(actor, 0x80000020, 0, 0x80000001, 8);
            actor[0x92] = 3;
            *(float *)(actor + 0xa4) = lbl_801FF638[0];
            break;
        }
        fn_800B33B8(actor);
        /* Fall through. */
    case 1:
        angle = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = angle;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), angle, dt * lbl_801FF63C[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FF640[0])
            *(float *)(actor + 0x70) -= lbl_801FF644[0];
        while (*(float *)(actor + 0x70) <= lbl_801FF648[0])
            *(float *)(actor + 0x70) += lbl_801FF644[0];
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            fn_800A42C4(actor, 0x80000000, 0, 0x80000001, 2);
            actor[0x92]++;
        }
        /* Fall through. */
    case 2:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xa4) < lbl_801FF628[0])
            fn_800FE8C0(actor, 1, 1);
        break;
    case 3:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xa4) < lbl_801FF628[0]) {
            *(float *)(actor + 0x7dc) = lbl_801FF628[0];
            fn_800A1B68(actor);
            fn_800FE8C0(actor, 1, 15);
        }
        break;
    }
}

void fn_800AF2E4(unsigned char *actor)
{
    extern int fn_800ADD10(void *);
    extern int fn_800ADD54(unsigned char *);
    extern void fn_800AED08(ActorAED08 *);
    extern void fn_8002DBE0(unsigned char *, int, int);
    extern float fn_8019D6A4(void);
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern const float lbl_801FF64C[], lbl_801FF650[], lbl_801FF654[], lbl_801FF658[];
    extern const float lbl_801FF65C[], lbl_801FF660[], lbl_801FF664[], lbl_801FF668[];
    float angle;
    float dt = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    *(float *)(actor + 0xa4) -= dt;
    switch (actor[0x92]) {
    case 0:
        actor[0x7e7] = 1;
        *(float *)(actor + 0x2e8) = lbl_801FF64C[0];
        *(unsigned int *)(actor + 0x7a8) |= 0x20;
        if (fn_800ADD10(actor))
            break;
        *(unsigned int *)(actor + 0x8c) |= 0x9000;
        fn_8002DBE0(actor, 0, 0);
        fn_800A42C4(actor, 0x80000000, 0, 0x80000001, 8);
        *(float *)(actor + 0xa4) = fn_8019D6A4() * lbl_801FF650[0] + lbl_801FF654[0];
        ++actor[0x92];
    case 1:
        angle = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = angle;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), angle, dt * lbl_801FF658[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FF65C[0])
            *(float *)(actor + 0x70) -= lbl_801FF660[0];
        while (*(float *)(actor + 0x70) <= lbl_801FF664[0])
            *(float *)(actor + 0x70) += lbl_801FF660[0];
        fn_800E36CC(actor);
        fn_800AED08((ActorAED08 *)actor);
        if (*(float *)(actor + 0xa4) < lbl_801FF668[0])
            fn_800ADD54(actor);
        break;
    }
}

void fn_800AF4A4(unsigned char *actor)
{
    typedef struct { float x, y, z; } VectorAF4A4;
    typedef struct { unsigned char pad[0x19c]; VectorAF4A4 target; unsigned char pad1a8[0x6c]; float angle; } PlayerAF4A4;
    extern unsigned char lbl_802C6280[], lbl_8021E644[];
    extern float lbl_8021E660[];
    extern const float lbl_801FF66C[], lbl_801FF670[], lbl_801FF674[], lbl_801FF678[];
    extern const float lbl_801FF680[], lbl_801FF684[], lbl_801FF688[];
    extern const float lbl_801FF68C[], lbl_801FF690[], lbl_801FF694[], lbl_801FF698[];
    extern const float lbl_801FF69C[], lbl_801FF6A0[], lbl_801FF6A4[];
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800B5A04(unsigned char *, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_8003B5FC(float *, int, int, int, int, int);
    float dt = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    float target[4], start[4], matrix[12], position[4];
    float angle;
    *(float *)(actor + 0xa4) += dt;
    switch (actor[0x92]) {
    case 0:
        *(VectorAF4A4 *)target = ((PlayerAF4A4 *)lbl_802C6280)->target;
        target[1] += lbl_801FF66C[0];
        *(VectorAF4A4 *)start = *(VectorAF4A4 *)(actor + 0x60);
        start[1] += lbl_801FF670[0];
        fn_801C85D8(matrix, 0x79, ((PlayerAF4A4 *)lbl_802C6280)->angle);
        fn_801C8A50(matrix, start, start);
        fn_801C8C60(target, start, start);
        *(unsigned int *)(actor + 0x8c) |= 0x1000000;
        *(int *)(actor + 0xa48) = 12;
        *(VectorAF4A4 *)(actor + 0xa24) = *(VectorAF4A4 *)target;
        *(VectorAF4A4 *)(actor + 0xa30) = *(VectorAF4A4 *)start;
        *(unsigned int *)(actor + 0x7a8) |= 1;
        lbl_8021E660[0] = lbl_801FF674[0];
        *(float *)(actor + 0xb0) = lbl_801FF678[0];
        actor[0x92]++;
        break;
    case 1:
        if (*(float *)(actor + 0xa3c) != *(float *)(actor + 0xa30) ||
            *(float *)(actor + 0xa40) != *(float *)(actor + 0xa34) ||
            *(float *)(actor + 0xa44) != *(float *)(actor + 0xa38)) {
            actor[0x7e7] = 1;
            *(unsigned int *)(actor + 0x7a8) |= 0x20;
            fn_800FE8C0(actor, 1, 1);
            return;
        }
        fn_800B32FC(actor, fn_8003B2D8, 1000, 0);
        angle = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = angle;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), angle, 3.1415927410125732f);
        while (*(float *)(actor + 0x70) >= 3.1415927410125732f)
            *(float *)(actor + 0x70) -= lbl_801FF680[0];
        while (*(float *)(actor + 0x70) <= lbl_801FF684[0])
            *(float *)(actor + 0x70) += lbl_801FF680[0];
        if (actor[0x91] == 2) {
            fn_800A42C4(actor, 15, 0, 0, 3);
            fn_80129E1C(actor, 0x17, 0);
        } else {
            fn_800A42C4(actor, 0x17, 0, 0, 3);
            fn_80129E1C(actor, 0x24, 0);
        }
        actor[0x92]++;
        /* Fall through. */
    case 2:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xf4) >= lbl_801FF688[0]) {
            *(short *)(actor + 0x9b4) |= 1;
            if (actor[0x91] == 2)
                fn_800B5A04(actor, 0);
            else
                fn_800B5A04(actor, 1);
            *(float *)(actor + 0xa4) = lbl_801FF68C[0];
            actor[0x92]++;
        }
        break;
    case 3:
        if (*(float *)(actor + 0xa4) > lbl_801FF690[0]) {
            actor[0x92]++;
            *(float *)(actor + 0xa4) = lbl_801FF68C[0];
            fn_80129E1C(actor, 0x37, 0);
        }
        break;
    case 4:
        if (actor[0x91] == 2) {
            fn_800FE808(actor, dt * lbl_801FF694[0], *(float *)(actor + 0x70));
            if (*(float *)(actor + 0xa4) > lbl_801FF690[0]) {
                *(short *)(actor + 0x9b4) &= ~1;
                fn_800A42C4(actor, 15, 13, 0, 1);
                *(float *)(actor + 0xa4) = lbl_801FF68C[0];
                actor[0x92]++;
            }
        } else {
            fn_800FE808(actor, dt * lbl_801FF674[0], *(float *)(actor + 0x70));
            if (*(float *)(actor + 0xa4) > lbl_801FF690[0]) {
                *(short *)(actor + 0x9b4) &= ~1;
                fn_800A42C4(actor, 15, 17, 0, 1);
                *(float *)(actor + 0xa4) = lbl_801FF68C[0];
                actor[0x92]++;
            }
        }
        break;
    case 5:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xa4) > lbl_801FF698[0]) {
            fn_80129E1C(actor, 0x38, 0);
            fn_800B33B8(actor);
            actor[0x92]++;
        }
        break;
    case 6:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000)
            fn_800FE8C0(actor, 1, 0x23);
        break;
    }
    if ((unsigned int)(actor[0x92] - 1) <= 4) {
        unsigned char *effect = lbl_8021E644;
        if (lbl_803381B0[0xaa4 / 4] & 0x40000000) {
            *(float *)(actor + 0xb0) += dt * lbl_801FF69C[0];
            if (*(float *)(actor + 0xb0) > lbl_801FF6A0[0])
                *(float *)(actor + 0xb0) = lbl_801FF6A0[0];
        }
        *(VectorAF4A4 *)position = *(VectorAF4A4 *)(actor + 0x184);
        fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
            &position, actor + 0x6c, 0, &position, 0, 0);
        *(float *)(effect + 0x1c) =
            *(float *)(effect + 0x20) =
            *(float *)(effect + 0x24) = *(float *)(actor + 0xb0) * lbl_801FF674[0];
        fn_800DD9A0(actor, effect);
        fn_8003B5FC(position, (int)(*(float *)(actor + 0xb0) + lbl_801FF6A4[0]),
            (short)(*(float *)(actor + 0xb0) * lbl_801FF690[0]),
            (short)(*(float *)(actor + 0xb0) * lbl_801FF698[0]),
            (short)(*(float *)(actor + 0xb0) * lbl_801FF690[0]), 0x34d);
    }
}

void fn_800AFAB8(unsigned char *actor)
{
    typedef struct { float x, y, z; } VectorAFAB8;
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800B5A04(unsigned char *, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_8003B5FC(float *, int, int, int, int, int);
    extern unsigned char lbl_8021E644[];
    float angle;
    float dt = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    float position[4];
    *(float *)(actor + 0xa4) += dt;
    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0x8c) &= ~0x9000u;
        *(unsigned int *)(actor + 0x7a8) |= 0x30;
        actor[0x830] = 255;
        fn_800B32FC(actor, fn_8003B2D8, 1000, 0);
        angle = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = angle;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), angle, 3.1415927410125732f);
        while (*(float *)(actor + 0x70) >= 3.1415927410125732f)
            *(float *)(actor + 0x70) -= 6.2831854820251465f;
        while (*(float *)(actor + 0x70) <= -3.1415927410125732f)
            *(float *)(actor + 0x70) += 6.2831854820251465f;
        fn_800A42C4(actor, 0x17, 0, 0, 3);
        fn_80129E1C(actor, 0x24, 0);
        actor[0x92]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xf4) >= 17.0f) {
            *(short *)(actor + 0x9b4) |= 1;
            if (actor[0x91] == 2)
                fn_800B5A04(actor, 0);
            else
                fn_800B5A04(actor, 1);
            *(float *)(actor + 0xa4) = 0.0f;
            actor[0x92]++;
        }
        break;
    case 2:
        if (*(float *)(actor + 0xa4) > 30.0f) {
            actor[0x92]++;
            *(float *)(actor + 0xa4) = 0.0f;
            fn_80129E1C(actor, 0x37, 0);
        }
        break;
    case 3:
        fn_800FE808(actor, dt * 45.0f, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0xa4) > 100.0f) {
            *(short *)(actor + 0x9b4) &= ~1;
            fn_800A42C4(actor, 15, 17, 0, 1);
            *(float *)(actor + 0xa4) = 0.0f;
            actor[0x92]++;
        }
        break;
    case 4:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xa4) > 20.0f) {
            fn_80129E1C(actor, 0x38, 0);
            fn_800B33B8(actor);
            actor[0x92]++;
        }
        break;
    case 5:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            *(unsigned int *)(actor + 0x7a8) |= 0x30;
            actor[0x830] = 255;
            fn_800FE8C0(actor, 1, 12);
        }
        break;
    }
    if ((unsigned int)(actor[0x92] - 1) <= 4) {
        unsigned char *effect = lbl_8021E644;
        if (lbl_803381B0[0xaa4 / 4] & 0x40000000) {
            *(float *)(actor + 0xb0) += dt * 0.008333333767950535f;
            if (*(float *)(actor + 0xb0) > 2.0f)
                *(float *)(actor + 0xb0) = 2.0f;
        }
        *(VectorAFAB8 *)position = *(VectorAFAB8 *)(actor + 0x184);
        fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
            &position, actor + 0x6c, 0, &position, 0, 0);
        *(float *)(effect + 0x1c) =
            *(float *)(effect + 0x20) =
            *(float *)(effect + 0x24) = *(float *)(actor + 0xb0) * 45.0f;
        fn_800DD9A0(actor, effect);
        fn_8003B5FC((float *)&position, (int)(*(float *)(actor + 0xb0) + 3.0f),
            (short)(*(float *)(actor + 0xb0) * 30.0f),
            (short)(*(float *)(actor + 0xb0) * 20.0f),
            (short)(*(float *)(actor + 0xb0) * 30.0f), 0x34d);
    }
}

void fn_800AFF0C(unsigned char *actor)
{
    typedef struct { float x, y, z; } VectorAFF0C;
    typedef struct { unsigned char pad[0x60]; VectorAFF0C position; } PlayerAFF0C;
    typedef struct { unsigned int action; float y, z, angle; } DirectionAFF0C;
    typedef struct { DirectionAFF0C entries[8]; } DirectionsAFF0C;
    extern const DirectionsAFF0C lbl_801FF6D8[];
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_8021E59C[], lbl_8021E67C[];
    extern const float lbl_801FF760[];
    extern float fn_8003307C(void *, void *);
    extern int fn_800B0438(float);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800B5A04(unsigned char *, int);
    extern void fn_800332C4(float *, float *, float *, float);
    extern void fn_8018DD1C(void *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    float dt = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    DirectionsAFF0C directions = lbl_801FF6D8[0];
    float position[4];
    int dir;

    if (actor[0x91] == 4) {
        if (lbl_803381B0[0xaa4 / 4] & 0x40000000)
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        else
            *(unsigned int *)(actor + 0x7a8) |= 0x10;
    } else {
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        actor[0x830] = 255;
    }
    *(float *)(actor + 0xa4) += dt;
    switch (actor[0x92]) {
    case 0:
        *(VectorAFF0C *)(actor + 0x7ac) = ((PlayerAFF0C *)lbl_802C6280)->position;
        actor[0x92]++;
        /* Fall through. */
    case 1:
        if (actor[0x91] == 4) {
            if (*(float *)(actor + 0x64) > 150.0f) {
                *(VectorAFF0C *)(actor + 0x7ac) = ((PlayerAFF0C *)lbl_802C6280)->position;
            } else {
                *(VectorAFF0C *)(actor + 0x7ac) = *(VectorAFF0C *)(actor + 0x60);
                *(float *)(actor + 0x7b0) += 500.0f;
            }
        } else {
            *(VectorAFF0C *)(actor + 0x7ac) = *(VectorAFF0C *)(actor + 0x60);
            *(float *)(actor + 0x7b0) += 500.0f;
            *(short *)(actor + 0x9ba) = 0;
        }
        actor[0x7e7] = 1;
        *(unsigned int *)(actor + 0x7a8) |= 0x20;
        dir = fn_800B0438(fn_8003307C(actor + 0x7ac, actor + 0x60));
        if ((*(unsigned short *)(actor + 0x9c) & 7) == dir) {
            dir = !dir;
            if (*(unsigned short *)(actor + 0x9c) & 0x10)
                *(short *)(actor + 0x9ba) = 0;
            *(unsigned short *)(actor + 0x9c) |= 0x10;
        }
        *(unsigned short *)(actor + 0x9c) = (*(unsigned short *)(actor + 0x9c) & 0xf0) + dir;
        fn_800A42C4(actor, directions.entries[dir].action, 0, 1, 0);
        fn_80129E1C(actor, 0x16, 0);
        fn_80129E1C(actor, 0x3c, 0);
        *(short *)(actor + 0x9b4) |= 2;
        fn_800B5A04(actor, (unsigned char)(dir + 2));
        *(float *)(actor + 0x26c) = directions.entries[dir].y * 20.0f;
        *(float *)(actor + 0x270) = directions.entries[dir].z * 20.0f;
        *(float *)(actor + 0x268) = lbl_801FF760[0];
        *(float *)(actor + 0x70) = directions.entries[dir].angle;
        *(float *)(actor + 0xa4) = lbl_801FF760[0];
        actor[0x92]++;
        /* Fall through. */
    case 2:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000)
            fn_80129E1C(actor, 0x3c, 0);
        if (actor[0x91] == 4) {
            fn_800332C4((float *)(actor + 0x60), (float *)(actor + 0x268), position, dt);
            if (position[1] > 100.0f)
                *(VectorAFF0C *)(actor + 0x60) = *(VectorAFF0C *)position;
            else
                *(float *)(actor + 0xa4) = 142.0f;
        } else {
            fn_800332C4((float *)(actor + 0x60), (float *)(actor + 0x268), (float *)(actor + 0x60), dt);
        }
        if (*(float *)(actor + 0xa4) > 42.0f) {
            if (*(short *)(actor + 0x9ba) == 0) {
                *(short *)(actor + 0x9b4) &= ~2;
                *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
                actor[0x830] = 0;
                if (actor[0x91] == 0x20)
                    fn_8018DD1C(actor);
                fn_800FE8C0(actor, 1, 0x1e);
            } else {
                --*(short *)(actor + 0x9ba);
                *(float *)(actor + 0xa4) = lbl_801FF760[0];
                actor[0x92]++;
            }
        } else {
            if (actor[0x91] == 4)
                fn_800DD9A0(actor, lbl_8021E59C);
            else
                fn_800DD9A0(actor, lbl_8021E67C);
        }
        break;
    case 3:
        fn_800A42C4(actor, 0x80000000u, 0, 0x80000001, 0);
        *(short *)(actor + 0x9b4) &= ~2;
        *(float *)(actor + 0xa4) = lbl_801FF760[0];
        *(VectorAFF0C *)(actor + 0x7ac) = ((PlayerAFF0C *)lbl_802C6280)->position;
        actor[0x92]++;
        /* Fall through. */
    case 4:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xa4) > 60.0f)
            fn_800FE8D8(actor, 1, 4, 1, 0);
        break;
    }
}

int fn_800B0438(float angle)
{
    if (angle < -2.7488937377929688f)
        return 6;
    else if (angle < -1.9634954929351807f)
        return 5;
    else if (angle < -1.1780972480773926f)
        return 4;
    else if (angle < -0.39269909262657166f)
        return 3;
    else if (angle < 0.39269909262657166f)
        return 2;
    else if (angle < 1.1780972480773926f)
        return 1;
    else if (angle < 1.9634954929351807f)
        return 0;
    else if (angle < 2.7488937377929688f)
        return 7;
    else
        return 6;
}

void fn_800B04F4(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_80129E1C(void *, int, int);
    extern float fn_80032E28(void *);
    extern float fn_80032CF8(void *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800332C4(float *, float *, float *, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern float func_801B5C1C(float);
    extern float func_801B5D1C(float);
    unsigned char *player = lbl_802C6280;
    unsigned char *child;
    float distance;
    float dt = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    int i;

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 0x8000000a, 0, 0, 3);
        if (actor[0x91] == 6)
            fn_80129E1C(actor, 0x23, 0);
        else
            fn_80129E1C(actor, 0x18, 0);
        fn_80129E1C(actor, 0x3d, 0);
        if (*(unsigned int *)(actor + 0x7a8) & 0x20) {
            *(float *)(actor + 0x268) = 0.0f;
            *(float *)(actor + 0x26c) = 0.0f;
            *(float *)(actor + 0x270) = 0.0f;
        } else {
            actor[0x7e7] = 1;
            *(unsigned int *)(actor + 0x7a8) |= 0x20;
            *(float *)(actor + 0x268) = 0.0f;
            *(float *)(actor + 0x26c) = 8.0f;
            *(float *)(actor + 0x270) = 0.0f;
        }
        actor[0x92]++;
        break;
    case 1: {
        float angle;
        fn_800E36CC(actor);
        angle = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = angle;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), angle, dt * 0.10471975803375244f);
        while (*(float *)(actor + 0x70) >= 3.1415927410125732f)
            *(float *)(actor + 0x70) -= 6.2831854820251465f;
        while (*(float *)(actor + 0x70) <= -3.1415927410125732f)
            *(float *)(actor + 0x70) += 6.2831854820251465f;
        fn_800332C4((float *)(actor + 0x60), (float *)(actor + 0x268), (float *)(actor + 0x60), dt);
        if (*(float *)(actor + 0xf4) >= 30.0f)
            actor[0x92]++;
        break;
    }
    case 2:
        fn_800E36CC(actor);
        i = 0;
        child = fn_8009F3C4(-1, 0x16b017, 0xa0, 6, 0.0f, 255,
            0.0f, *(float *)(actor + 0x64) + 130.0f, *(float *)(actor + 0x68),
            0x202, actor[0x831], actor[0x794]);
        if (child) {
            child[0x277] = 0;
            switch (child[0x95]) {
            case 4:
                *(float *)(child + 0x7b8) = 0.0f;
                *(float *)(child + 0x7bc) = *(float *)(player + 0x2d4) + 55.0f + 0.0f;
                distance = fn_80032CF8(actor);
                if (distance > 0.0f)
                    *(float *)(child + 0x7c0) = *(float *)(actor + 0x68) + distance + 400.0f;
                else
                    *(float *)(child + 0x7c0) = *(float *)(actor + 0x68) + distance - 400.0f;
                break;
            case 5:
                *(float *)(child + 0x7b8) = 0.0f;
                *(float *)(child + 0x7bc) = *(float *)(player + 0x2d4) + 390.0f;
                distance = fn_80032CF8(actor);
                *(float *)(child + 0x7c0) = *(float *)(actor + 0x68) + distance - 340.0f + 0.0f;
                break;
            case 6:
            default: {
                float angle, base;
                *(float *)(child + 0x7b8) = 0.0f;
                angle = (float)i * 1.2566370964050293f;
                *(float *)(child + 0x7bc) = *(float *)(player + 0x2d4) + func_801B5C1C(angle) * 270.0f + 150.0f;
                distance = fn_80032CF8(actor);
                base = *(float *)(actor + 0x68) + distance;
                *(float *)(child + 0x7c0) = base + func_801B5D1C(angle) * 270.0f;
                *(float *)(child + 0x7c4) = 0.0f;
                *(float *)(child + 0x7c8) = *(float *)(player + 0x64);
                *(float *)(child + 0x7cc) = *(float *)(actor + 0x68) + distance;
                break;
            }
            }
        }
        actor[0x92]++;
        break;
    case 3:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            if (actor[0x91] == 5)
                fn_800FE8C0(actor, 1, 6);
            else if (actor[0x91] == 6)
                fn_800FE8C0(actor, 1, 7);
            else {
                unsigned char *context = (unsigned char *)lbl_803381B0;
                short count = ++*(short *)(actor + 0x9c2);
                if (*(signed char *)(context + 0xf1) > 1 ? count > 3 : count > 1)
                    fn_800FE8C0(actor, 1, 1);
                else
                    fn_800FE8C0(actor, 1, 5);
            }
        }
        break;
    }
}

void fn_800B099C(unsigned char *actor)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8019D630(void);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    unsigned char *effect;
    unsigned int i;
    int variant;
    switch (actor[0x92]) {
    case 0:
        *(short *)(actor + 0x9b4) &= ~8;
        fn_800A42C4(actor, 0x8000000a, 0, 0, 3);
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            effect = fn_800C503C(0x12f, 1, *(void **)(actor + 0x84), 2);
            if (effect) {
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                *(float *)(effect + 0x98) = 0.2f;
                effect[0x10b] = 2;
                *(float *)(effect + 0x238) = 40.0f;
                *(float *)(effect + 0x88) = 87.890625f;
                *(float *)(effect + 0x9c) = 0.06f;
                *(short *)(effect + 0xd4) = -1;
            }
            fn_80129E1C(actor, 0x39, 0);
            actor[0x92]++;
        }
        break;
    case 2:
        variant = 0;
        if (fn_8019D630() & 1)
            variant = 8;
        *(short *)(actor + 0x9bc) = 0;
        for (i = 0; i < 4; i++) {
            effect = fn_8009F3C4(-1, 0x1016b017, 0xa2, variant + i, 0.0f, 0xff,
                0.0f, 0.0f, 0.0f, 0x202, actor[0x831], actor[0x794]);
            if (effect)
                *(void **)(effect + 0x1070) = actor;
        }
        fn_800FE8C0(actor, 1, 1);
        break;
    }
}

void fn_800B0B40(unsigned char *actor)
{
    typedef struct { float x, y, z; } VectorB0B40;
    typedef struct {
        unsigned char pad[0x60];
        VectorB0B40 position;
        unsigned char pad6c[0x268];
        float height;
    } PlayerB0B40;
    typedef struct {
        unsigned char pad[8];
        float a, b;
    } EffectB0B40;
    extern void fn_8002DBE0(unsigned char *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800B10A8(void *, int);
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_8021E564[];
    extern const float lbl_801FF7F4[], lbl_801FF7F8[], lbl_801FF7FC[], lbl_801FF800[];
    extern const float lbl_801FF804[], lbl_801FF808[], lbl_801FF80C[];
    float angle;
    float dt = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    *(float *)(actor + 0xa4) += dt;
    switch (actor[0x92]) {
    case 0:
        fn_800B32FC(actor, fn_8003B2D8, 1000, 0);
        *(float *)(actor + 0x2e8) = lbl_801FF7F4[0];
        actor[0x7e7] = 1;
        *(unsigned int *)(actor + 0x7a8) |= 0x20;
        fn_8002DBE0(actor, 0, 2);
        fn_800A42C4(actor, 0x80000001, 0, 0, 3);
        fn_80129E1C(actor, 0x15, 0);
        fn_800B10A8(actor, 1);
        *(VectorB0B40 *)(actor + 0x7ac) = ((PlayerB0B40 *)lbl_802C6280)->position;
        *(float *)(actor + 0x7b0) = ((PlayerB0B40 *)lbl_802C6280)->height;
        actor[0x92]++;
        break;
    case 1:
        angle = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = angle;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), angle, dt * lbl_801FF7F8[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FF7FC[0])
            *(float *)(actor + 0x70) -= lbl_801FF800[0];
        while (*(float *)(actor + 0x70) <= lbl_801FF804[0])
            *(float *)(actor + 0x70) += lbl_801FF800[0];
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            ((EffectB0B40 *)lbl_8021E564)->a = lbl_801FF808[0];
            ((EffectB0B40 *)lbl_8021E564)->b = lbl_801FF808[0];
            fn_800DD9A0(actor, lbl_8021E564);
            fn_800B10A8(actor, 2);
            fn_80129E1C(actor, 0x3f, 0);
            fn_8002DBE0(actor, 0, 0);
            fn_800A42C4(actor, 0x80000002, 0, 0, 3);
            *(float *)(actor + 0xa4) = lbl_801FF808[0];
            actor[0x92]++;
        }
        break;
    case 2:
        if (*(float *)(actor + 0xa4) > lbl_801FF80C[0])
            *(short *)(actor + 0x9b4) &= ~4;
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            --*(short *)(actor + 0x9c0);
            if (*(short *)(actor + 0x9c0) <= 0) {
                fn_800B33B8(actor);
                fn_800FE8C0(actor, 1, 0x26);
            } else {
                fn_800FE8C0(actor, 1, 0x1c);
            }
        }
        break;
    }
}

void *fn_800B0E1C(float *position, int mode, float value)
{
    extern void *fn_800C513C(int, int, void *);
    extern float fn_8003320C(float *, float *);
    extern float lbl_802C62E0[];
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_8019D630(void);
    extern int fn_800C4C4C(void *);
    extern const float lbl_801FF810[], lbl_801FF814[], lbl_801FF818[], lbl_801FF81C[];
    extern const float lbl_801FF820[], lbl_801FF824[], lbl_801FF828[];
    float scale;
    float lower;
    unsigned char *effect = fn_800C513C(0x2b8, 0, position);
    if (effect) {
        if (mode == 2) {
            scale = fn_8003320C(lbl_802C62E0, position) / (*(float *)((char *)lbl_803381B0 + 0xc9c) / lbl_801FF810[0]);
            scale *= scale;
            if (scale > lbl_801FF814[0])
                scale = lbl_801FF818[0];
            if (scale < lbl_801FF81C[0])
                lower = lbl_801FF81C[0];
            else
                lower = scale;
            scale = lower * lbl_801FF820[0];
            fn_800C52FC(effect, 0, (unsigned char)(int)scale, 0x10, lbl_801FF81C[0], 0, value, lbl_801FF824[0], lbl_801FF824[0]);
        } else if (mode == 0) {
            fn_800C52FC(effect, 0, 0xf0, 0x10, lbl_801FF828[0], 0, value, lbl_801FF824[0], lbl_801FF824[0]);
        } else {
            fn_800C52FC(effect, 0, 0xf0, 0x10, lbl_801FF818[0], 0, value, lbl_801FF824[0], lbl_801FF824[0]);
        }
        effect[0xd7] = effect[0x24d];
        *(float *)(effect + 0xf8) = lbl_801FF824[0];
        effect[0xd7] += fn_8019D630() % *(unsigned int *)(effect + 0xd8);
        fn_800C4C4C(effect);
        *(unsigned int *)(effect + 0x10c) = 0x02000007;
    }
    return effect;
}

extern int fn_800C3358(void *effect, unsigned short code);
extern void fn_8019CAC0(void *effect);

void fn_800B0FD0(int mode)
{
    int i;
    unsigned int *active = (unsigned int *)((char *)lbl_803381B0 + 0x4c2e0);
    for (i = 0; (unsigned int)i < lbl_803381B0[0x44 / 4]; ++i) {
        if ((active[i >> 5] >> (i & 31)) & 1) {
            void *effect = (char *)lbl_803381B0[0x10 / 4] + i * 0x388;
            if (fn_800C3358(effect, 0x2b8)) {
                if (mode == 0) {
                    *(float *)((char *)effect + 0xc4) = 0.88f;
                } else if (*(float *)((char *)effect + 0xc4) != 0.88f) {
                    fn_8019CAC0(effect);
                }
            }
        }
    }
}

void *fn_800B10A8(void *parent, int mode)
{
    typedef struct { float x, y, z; } VectorB10A8;
    typedef struct { unsigned char pad[0x60]; VectorB10A8 position; unsigned char pad6c[0x268]; float height; } PlayerB10A8;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FF830[], lbl_801FF834[], lbl_801FF838[], lbl_801FF83C[];
    extern const float lbl_801FF840[], lbl_801FF844[], lbl_801FF848[], lbl_801FF84C[];
    extern const float lbl_801FF850[], lbl_801FF854[];
    unsigned char *actor = parent;
    unsigned char *child = fn_8009F3C4(-1, 0x92b007, 0xa9, mode, lbl_801FF830[0], 255,
        *(float *)(actor + 0x60), *(float *)(actor + 0x64), *(float *)(actor + 0x68),
        0x202, actor[0x831], actor[0x794]);
    if (child) {
        *(short *)(child + 0xfac) = 1;
        *(float *)(child + 0x70) = *(float *)(actor + 0x70) - lbl_801FF834[0];
        while (*(float *)(child + 0x70) >= lbl_801FF838[0])
            *(float *)(child + 0x70) -= lbl_801FF83C[0];
        while (*(float *)(child + 0x70) <= lbl_801FF840[0])
            *(float *)(child + 0x70) += lbl_801FF83C[0];
        switch (mode) {
        case 1:
            *(VectorB10A8 *)(child + 0x7ac) = ((PlayerB10A8 *)lbl_802C6280)->position;
            *(float *)(child + 0x7b0) = ((PlayerB10A8 *)lbl_802C6280)->height;
            *(VectorB10A8 *)(actor + 0x7ac) = *(VectorB10A8 *)(child + 0x7ac);
            *(VectorB10A8 *)(child + 0x60) = *(VectorB10A8 *)(actor + 0x60);
            *(float *)(child + 0x64) += lbl_801FF844[0];
            break;
        case 2: case 3: case 4: case 5:
            *(VectorB10A8 *)(child + 0x7ac) = *(VectorB10A8 *)(actor + 0x7ac);
            *(VectorB10A8 *)(child + 0x60) = *(VectorB10A8 *)(actor + 0x60);
            *(float *)(child + 0x64) += lbl_801FF844[0];
            break;
        case 6:
            *(VectorB10A8 *)(child + 0x7ac) = *(VectorB10A8 *)(actor + 0x60);
            *(float *)(actor + 0x7b0) = lbl_801FF848[0];
            *(VectorB10A8 *)(child + 0x60) = *(VectorB10A8 *)(actor + 0x60);
            *(float *)(child + 0x64) += lbl_801FF84C[0];
            break;
        case 7: {
            VectorB10A8 position = *(VectorB10A8 *)(actor + 0x60);
            position.y += lbl_801FF850[0];
            position.z -= lbl_801FF854[0];
            fn_800067D0(*(signed char *)(actor + 0x794), 0x80000, &position, 0, 0, child + 0x60, 0, 0);
            fn_800067D0(*(signed char *)(actor + 0x794), 0x80000, actor + 0x7ac, 0, 0, child + 0x7ac, 0, 0);
            *(unsigned int *)(child + 0x8c) &= ~0x40000u;
            break;
        }
        case 8: case 9: case 10: case 11: {
            VectorB10A8 position = *(VectorB10A8 *)(actor + 0x60);
            position.y += lbl_801FF850[0];
            position.z -= lbl_801FF854[0];
            fn_800067D0(*(signed char *)(actor + 0x794), 0x80000, &position, 0, 0, child + 0x60, 0, 0);
            *(VectorB10A8 *)(child + 0x268) = *(VectorB10A8 *)(actor + 0x7ac);
            *(unsigned int *)(child + 0x8c) &= ~0x40000u;
            break;
        }
        }
        *(void **)(child + 0x1068) = actor;
        *(void **)(actor + 0x1068) = child;
        *(short *)(actor + 0x9b4) |= 4;
    }
    return child;
}

void *fn_800B1444(void *position, void *target, float value)
{
    typedef struct { float x, y, z; } VectorB1444;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    unsigned char *actor = fn_8009F3C4(-1, 0x92b007, 0xa9, 0xc, 0.0f, 0xff,
        ((VectorB1444 *)position)->x, ((VectorB1444 *)position)->y, ((VectorB1444 *)position)->z,
        0x202, 0, 0xff);
    if (actor) {
        *(short *)(actor + 0xfac) = 1;
        *(VectorB1444 *)(actor + 0x60) = *(VectorB1444 *)position;
        *(VectorB1444 *)(actor + 0x7ac) = *(VectorB1444 *)target;
        *(float *)(actor + 0x9d4) = value;
        *(float *)(actor + 0xa4) = 0.0f;
        *(unsigned int *)(actor + 0x8c) &= ~0x40000;
        *(unsigned int *)(actor + 0x7a8) &= ~1u;
    }
    return actor;
}
