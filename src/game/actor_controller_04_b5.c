#include "include_asm.h"

void fn_80028150(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F8408[], lbl_801F840C[], lbl_801F8410[];
    extern const float lbl_801F8414[], lbl_801F8418[], lbl_801F841C[], lbl_801F8420[];
    extern const float lbl_801F8424[], lbl_801F8428[];
    extern unsigned char lbl_802162E0[], lbl_80216318[], lbl_80216388[];
    extern unsigned char lbl_802163C0[], lbl_802163F8[], lbl_80216430[], lbl_80216468[];
    extern void (*lbl_802155F8[])(unsigned char *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A26D0(void *);
    extern void fn_8019C444(void *);
    extern void fn_8019C5C0(void *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    extern void fn_800A0A24(void *, int);
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);
    unsigned char *effect;
    unsigned char *child;
    unsigned int frame;

    *(float *)(actor + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        actor[0x15b] = 0;
    if (actor[0x15b] == 0) {
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2e0)) {
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2e0);
            *(float *)(actor + 0x260) = *(float *)(actor + 0x2e0);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000) &&
            !(*(unsigned int *)(actor + 0x7a8) & 0x20)) {
            *(float *)(actor + 0x7ec) -= step * lbl_801F8408[0];
            if (*(float *)(actor + 0x7ec) < lbl_801F840C[0])
                *(float *)(actor + 0x7ec) = lbl_801F840C[0];
            *(float *)(actor + 0x64) += *(float *)(actor + 0x7ec) * step;
        }
        if (!(*(unsigned int *)(actor + 0x7a8) & 0x40) &&
            *(float *)(actor + 0x64) < *(float *)(actor + 0x2d4)) {
            *(float *)(actor + 0x260) = *(float *)(actor + 0x2d4);
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2d4);
            *(int *)(actor + 0x7e8) = 0;
            *(float *)(actor + 0x7ec) = lbl_801F8410[0];
            *(float *)(actor + 0x7f0) = lbl_801F8410[0];
            actor[0x7e7] = 0;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000))
            lbl_802155F8[actor[0x90]](actor);
        else
            actor[0x830] = 0;
        if (*(unsigned int *)(actor + 0x7a8) & 1)
            *(float *)(actor + 0x60) = lbl_801F8410[0];
    } else if (actor[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    while (*(float *)(actor + 0x70) >= lbl_801F8414[0])
        *(float *)(actor + 0x70) -= lbl_801F8418[0];
    while (*(float *)(actor + 0x70) <= lbl_801F841C[0])
        *(float *)(actor + 0x70) += lbl_801F8418[0];
    if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000)) {
        if (*(float *)(actor + 0x70) > lbl_801F8420[0])
            *(unsigned short *)(actor + 0xd8) |= 0x100;
        else
            *(unsigned short *)(actor + 0xd8) &= ~0x100;
    }
    if (*(int *)(actor + 0x7a8) < 0) {
        fn_800A26D0(actor);
        fn_8019C444(*(void **)(actor + 0xb28));
        fn_8019C5C0(actor);
    } else {
        if (*(void **)(actor + 0x1070) == 0) {
            if (lbl_803381B0[0x5244e]) {
                effect = fn_800F47C8(-1, 7, 1, 0, 0.0f, 255,
                    0.0f, 0.0f, 0.0f, 0x202, actor[0x794]);
                if (effect) {
                    fn_800EA618(effect + 0x250, actor, 4);
                    *(float *)(effect + 0x64) = lbl_801F8424[0];
                    *(float *)(effect + 0x68) = lbl_801F8428[0];
                    effect[0x275] = 128;
                    effect[0x276] = 128;
                    *(void **)(actor + 0x1070) = effect;
                }
            } else {
                goto clear_effect;
            }
        } else if (!lbl_803381B0[0x5244e]) {
clear_effect:
            *(void **)(actor + 0x1070) = 0;
        }
        if (actor[0x95] == 0) {
            child = *(unsigned char **)(actor + 0xb28);
            if (*(unsigned int *)(actor + 0x8c) & 0x10)
                *(unsigned int *)(child + 0x8c) = (*(unsigned int *)(child + 0x8c) & ~0x100U) | 0x10;
            else
                *(unsigned int *)(child + 0x8c) = (*(unsigned int *)(child + 0x8c) | 0x100) & ~0x10U;
            child[0x277] = actor[0x277];
        }
        if (!(*(unsigned int *)(actor + 0x7a8) & 0x10)) {
            if ((*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x01050000U ||
                (*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x010a0000U) {
                fn_800DD9A0(actor, lbl_80216318);
            } else {
                fn_800DD9A0(actor, lbl_802162E0);
                fn_800DD9A0(actor, lbl_802163C0);
                fn_800DD9A0(actor, lbl_802163F8);
            }
            if ((*(unsigned int *)(actor + 0x90) & 0xffff0000U) != 0x01060000U) {
                fn_800DD9A0(actor, lbl_80216388);
                if ((*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x01010000U) {
                    frame = *(float *)(actor + 0xf4);
                    if (frame >= 12 && frame <= 30)
                        fn_800DD9A0(actor, lbl_80216468);
                    if ((frame >= 35 && frame <= 70) || frame <= 9)
                        fn_800DD9A0(actor, lbl_80216430);
                } else {
                    fn_800DD9A0(actor, lbl_80216468);
                    fn_800DD9A0(actor, lbl_80216430);
                }
            }
        }
        fn_800DD4C4(actor);
        fn_800A0A24(actor, 2);
    }
}

void fn_800285F4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CAC0(void *);
    extern void fn_8019C5C0(void *);
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8018D940(void *, int, int);
    unsigned char *work = actor + 0x5e8;
    unsigned char *child;
    unsigned char *hit;
    unsigned char *context;

    if (actor[0x95] != 0)
        return;
    context = lbl_803381B0;
    if (*(unsigned short *)(context + 0x5246e) & 0x8000) {
        *(short *)(actor + 0xfac) += *(unsigned short *)(context + 0x5246e);
        *(short *)(context + 0x5246e) = 0;
        if (*(short *)(actor + 0xfac) <= 0)
            *(short *)(actor + 0xfac) = 1;
    }
    child = *(unsigned char **)(actor + 0x1074);
    if (child && (*(int *)(child + 0x7a8) < 0 || child[0x90] == 3)) {
        *(unsigned int *)(actor + 0xa18) = 2;
        *(unsigned int *)(actor + 0x8c) |= 0x8004;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        if (*(void **)(child + 0xfe0)) {
            fn_8019CAC0(*(void **)(child + 0xfe0));
            *(void **)(*(unsigned char **)(actor + 0x1074) + 0xfe0) = 0;
        }
        fn_8019C5C0(*(void **)(actor + 0x1074));
        *(void **)(actor + 0x1074) = 0;
        if (*(unsigned int *)(actor + 0xa24) & 1)
            fn_800A270C(actor, 150);
        else
            fn_800A270C(actor, 50);
        if (*(short *)(actor + 0xfac) <= 0)
            fn_800FE8C0(actor, 3, 0);
        else
            fn_800FE8C0(actor, 2, 7);
        return;
    }
    if (*(unsigned short *)(work + 0x102) && (*(unsigned int *)(actor + 0xa24) & 2)) {
        fn_80129E1C(actor, 29, 0);
        actor[0x15b] = 0;
        *(unsigned int *)(actor + 0xa24) &= ~2u;
        fn_800FE8C0(actor, 1, 1);
        return;
    }
    if (actor[0x830] != 255 && *(short *)(work + 0x102)) {
        hit = *(unsigned char **)(work + 0xc0);
        if (*(unsigned int *)(hit + 0x38) & 0x200) {
            fn_800A270C(actor, 15);
            fn_800FE8C0(actor, 2, 0);
        } else {
            fn_800A270C(actor, 15);
        }
        if (*(unsigned int *)(hit + 0x38) & 0x100) {
            fn_8018D940(actor, 0, 0);
            fn_800FE8C0(actor, 2, 8);
        }
        actor[0x830] = 0;
        if (*(short *)(actor + 0xfac) <= 0)
            fn_800FE8C0(actor, 3, 0);
    }
}

void fn_80028828(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F8438[], lbl_801F843C[];
    extern unsigned char lbl_802162E0[], lbl_80216350[];
    extern void fn_8002D5A0(unsigned char *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800A3118(void *);
    extern void fn_800FE8C0(void *, int, int);

    *(void **)(actor + 0xb8c) = *(void **)(actor + 0x168);
    *(float *)(actor + 0x2e8) = lbl_801F8438[0];
    *(float *)(actor + 0x9ec) = lbl_801F843C[0];
    fn_8002D5A0(actor);
    if (*(signed char *)(actor + 0x95) == 0) {
        fn_800DD9A0(actor, lbl_802162E0);
        fn_800DD9A0(actor, lbl_80216350);
        if (actor[0x94] == 4)
            *(short *)(actor + 0xfac) = 4000;
        else
            *(short *)(actor + 0xfac) = 5000;
        if (lbl_803381B0[0xf1] == 2)
            *(short *)(actor + 0xfac) += *(short *)(actor + 0xfac) / 2;
        if (lbl_803381B0[0xf1] == 3)
            *(short *)(actor + 0xfac) += *(short *)(actor + 0xfac) / 2;
        *(short *)(actor + 0xfae) = *(short *)(actor + 0xfac);
        actor[0x1266] = 100;
        *(short *)(actor + 0x9b4) = 0;
        *(short *)(actor + 0x9b6) = 0;
        fn_800A3118(actor);
        *(short *)(lbl_803381B0 + 0x5246e) = 0;
        fn_800FE8C0(actor, 1, 0);
    } else {
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        fn_800FE8C0(actor, 1, 18);
        *(short *)(actor + 0xfac) = 1;
    }
    actor[0x94] = 4;
}

typedef unsigned char ActorByte;

extern void (*lbl_80215618[])(ActorByte *);

void fn_80028980(ActorByte *actor)
{
    lbl_80215618[actor[0x91]](actor);
    if ((*(short *)(actor + 0xfac)) < 1333) {
        if ((*(short *)(actor + 0x9b4)) != 2) {
            (*(short *)(actor + 0x9b4)) = 2;
            (*(short *)(actor + 0x9b6)) = 0;
        }
    } else if ((*(short *)(actor + 0xfac)) < 2666) {
        if ((*(short *)(actor + 0x9b4)) != 1) {
            (*(short *)(actor + 0x9b4)) = 1;
            (*(short *)(actor + 0x9b6)) = 0;
        }
    } else (*(short *)(actor + 0x9b4)) = 0;
}

extern unsigned char *lbl_803381B0;
extern unsigned char lbl_802C6280[];
extern int fn_8002DCF4(unsigned char *actor);
extern void fn_800FE8C0(void *actor, int state, int action);

int fn_80028A14(unsigned char *actor)
{
    if (*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x8000) {
        fn_800FE8C0(actor, 1, 0);
        return 1;
    }
    if (*(float *)(actor + 0x64) < 0.0f) {
        fn_800FE8C0(actor, 1, 1);
        return 1;
    }
    *(unsigned int *)(actor + 0xa24) &= ~1u;
    if (actor[0x91] == 0) {
        fn_8002DCF4(lbl_802C6280);
        fn_8002DCF4(actor);
        if ((fn_8002DCF4(lbl_802C6280) ^ fn_8002DCF4(actor)) == 2) {
            fn_800FE8C0(actor, 1, 1);
            return 1;
        }
    }
    return 0;
}

int fn_80028AD4(unsigned char *actor)
{
    extern float fn_8019D6A4(void);
    extern int fn_80028EC4(unsigned char *);
    extern const float lbl_801F8444[];
    extern const float lbl_801F8448[];
    extern const float lbl_801F844C[];
    /* Argument-placement temporaries, consumed before any intervening call. */
    register unsigned char *target asm("r3");
    register int group asm("r4");
    int action;
    float random = fn_8019D6A4();

    *(short *)(actor + 0xfb4) = 0;
    fn_8002DCF4(lbl_802C6280);
    fn_8002DCF4(actor);
    if (*(float *)(actor + 0x64) < lbl_801F8444[0]) {
        fn_800FE8C0(actor, 1, 1);
        return 1;
    }

    switch (*(short *)(actor + 0x9b4)) {
    case 0:
        switch (*(short *)(actor + 0x9b6)) {
        case 0:
        case 4:
            if (fn_80028EC4(actor)) {
                ++*(short *)(actor + 0x9b6);
            } else {
                fn_800FE8C0(actor, 1, 1);
            }
            return 0;

        case 1:
            if (*(int *)(actor + 0x106c) == 0) {
                target = actor;
                group = 1;
                action = 2;
                /* Keep the two action-2 setup paths distinct. */
                asm("");
            } else {
            action_one:
                target = actor;
                group = 1;
                action = 1;
            }
        apply_action:
            fn_800FE8C0(target, group, action);
        increment_state:
            ++*(short *)(actor + 0x9b6);
            goto done;

        case 3:
        case 7:
            fn_800FE8C0(actor, 1, 15);
            ++*(short *)(actor + 0x9b6);
            return 0;

        case 2:
        case 5:
        case 6:
            if (random >= lbl_801F8444[0] && random < lbl_801F8448[0]) {
                fn_800FE8C0(actor, 1, 23);
            } else {
                fn_800FE8C0(actor, 1, 15);
            }
            ++*(short *)(actor + 0x9b6);
            return 0;

        case 8:
        default:
            if (fn_80028EC4(actor)) {
                ++*(short *)(actor + 0x9b6);
            } else {
                fn_800FE8C0(actor, 1, 1);
            }
            *(short *)(actor + 0x9b6) = 0;
            return 0;
        }
        break;

    case 1:
        switch (*(short *)(actor + 0x9b6)) {
        case 0:
        case 4:
            if (fn_80028EC4(actor)) {
                ++*(short *)(actor + 0x9b6);
            } else {
                fn_800FE8C0(actor, 1, 1);
            }
            return 0;

        case 1:
            if (*(int *)(actor + 0x106c) == 0) {
                target = actor;
                group = 1;
                action = 3;
            } else {
                goto action_one;
            }
            goto apply_action;

        case 3:
        case 5:
            fn_800FE8C0(actor, 1, 15);
            ++*(short *)(actor + 0x9b6);
            return 0;

        case 2:
        case 6:
            if (random >= lbl_801F8444[0] && random < lbl_801F8448[0]) {
                fn_800FE8C0(actor, 1, 23);
            } else {
                fn_800FE8C0(actor, 1, 15);
            }
            ++*(short *)(actor + 0x9b6);
            return 0;

        case 7:
        default:
            if (fn_80028EC4(actor)) {
                ++*(short *)(actor + 0x9b6);
            } else {
                fn_800FE8C0(actor, 1, 1);
            }
            *(short *)(actor + 0x9b6) = 0;
            return 0;
        }
        break;

    case 2:
        switch (*(short *)(actor + 0x9b6)) {
        case 0:
            if (fn_80028EC4(actor)) {
                ++*(short *)(actor + 0x9b6);
            } else {
                fn_800FE8C0(actor, 1, 1);
            }
            return 0;

        case 1:
            fn_800FE8C0(actor, 1, 15);
            ++*(short *)(actor + 0x9b6);
            return 0;

        case 2:
            if (random >= lbl_801F8444[0] && random < lbl_801F8448[0]) {
                fn_800FE8C0(actor, 1, 23);
            } else {
                fn_800FE8C0(actor, 1, 15);
            }
            ++*(short *)(actor + 0x9b6);
            return 0;

        case 3:
            if (*(int *)(actor + 0x106c) == 0) {
                target = actor;
                group = 1;
                action = 2;
            } else if (random >= lbl_801F8444[0] && random < lbl_801F844C[0]) {
                target = actor;
                group = 1;
                action = 0;
            } else {
                fn_800FE8C0(actor, 1, 1);
                goto increment_state;
            }
            goto apply_action;

        case 4:
            if (fn_80028EC4(actor)) {
                ++*(short *)(actor + 0x9b6);
            } else {
                fn_800FE8C0(actor, 1, 1);
            }
            return 0;

        case 5:
            if (fn_80028EC4(actor)) {
                ++*(short *)(actor + 0x9b6);
            } else {
                fn_800FE8C0(actor, 1, 1);
            }
            return 0;

        case 6:
        default:
            fn_800FE8C0(actor, 1, 15);
            *(short *)(actor + 0x9b6) = 0;
            return 0;
        }
        break;
    }

done:
    return 0;
}

int fn_80028EC4(unsigned char *actor)
{
    extern float fn_8019D6A4(void);
    extern float fn_80032DE0(void *);
    extern int fn_800A1C74(void *, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801F8450[], lbl_801F8454[], lbl_801F8458[], lbl_801F845C[];
    extern const float lbl_801F8460[], lbl_801F8464[], lbl_801F8468[], lbl_801F846C[];
    float random = fn_8019D6A4();
    int player_region, actor_region;

    if (fn_80032DE0(actor) < lbl_801F8450[0]) {
        if (*(float *)(actor + 0x64) - *(float *)(lbl_802C6280 + 0x64) < lbl_801F8454[0]) {
            if (random >= lbl_801F8458[0] && random < lbl_801F845C[0])
                fn_800FE8C0(actor, 1, 14);
            else if (random >= lbl_801F845C[0] && random <= lbl_801F8460[0])
                fn_800FE8C0(actor, 1, 8);
        } else {
            fn_800FE8C0(actor, 1, 12);
        }
        return 1;
    }
    if (fn_800A1C74(0, 0xa4, 1) == 0)
        *(unsigned int *)(actor + 0xa1c) &= ~1u;
    if (*(unsigned int *)(actor + 0xa1c) & 1)
        return 0;
    player_region = fn_8002DCF4(lbl_802C6280);
    actor_region = fn_8002DCF4(actor);
    if (fn_80032DE0(actor) < lbl_801F8464[0]) {
        fn_800FE8C0(actor, 1, 6);
    } else if (player_region != actor_region) {
        if ((player_region == 0 || player_region == 2) && *(int *)(actor + 0x106c) == 0) {
            if (*(unsigned int *)(actor + 0xa24) & 8) {
                *(unsigned int *)(actor + 0xa24) &= ~8u;
                fn_800FE8C0(actor, 1, 13);
            } else {
                *(unsigned int *)(actor + 0xa24) |= 8;
                fn_800FE8C0(actor, 1, 22);
            }
        }
        if (random >= lbl_801F8458[0] && random < lbl_801F845C[0])
            fn_800FE8C0(actor, 1, 10);
        else if (random >= lbl_801F845C[0] && random <= lbl_801F8460[0])
            fn_800FE8C0(actor, 1, 5);
    } else {
        if (random >= lbl_801F8458[0] && random < lbl_801F8468[0])
            fn_800FE8C0(actor, 1, 10);
        else if (random >= lbl_801F8468[0] && random < lbl_801F846C[0])
            fn_800FE8C0(actor, 1, 4);
        else if (random >= lbl_801F846C[0] && random <= lbl_801F8460[0])
            fn_800FE8C0(actor, 1, 5);
    }
    return 1;
}

void fn_800291A4(unsigned char *actor)
{
    extern int fn_80028A14(unsigned char *);
    extern int fn_80028AD4(unsigned char *);
    extern void fn_8002DBE0(unsigned char *, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern float fn_8019D6A4(void);
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_800A1C74(void *, int, unsigned int);
    extern const float lbl_801F8470[], lbl_801F8474[], lbl_801F8478[];
    extern const float lbl_801F847C[], lbl_801F8480[], lbl_801F8484[], lbl_801F8488[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float heading;

    *(float *)(actor + 0xa4) -= step;
    switch (actor[0x92]) {
    case 0:
        actor[0x830] = 0;
        if (fn_80028A14(actor))
            break;
        fn_8002DBE0(actor, 0, 0);
        *(unsigned int *)(actor + 0x8c) |= 0x9000;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        fn_800A42C4(actor, 0, 0, 0x80000001, 8);
        *(float *)(actor + 0xa4) = fn_8019D6A4() * lbl_801F8470[0] + lbl_801F8474[0];
        ++actor[0x92];
    case 1:
        heading = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = heading;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), heading, step * lbl_801F8478[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F847C[0])
            *(float *)(actor + 0x70) -= lbl_801F8480[0];
        while (*(float *)(actor + 0x70) <= lbl_801F8484[0])
            *(float *)(actor + 0x70) += lbl_801F8480[0];
        fn_800E36CC(actor);
        if (actor[0x91] == 0) {
            if (*(float *)(actor + 0xa4) < lbl_801F8488[0])
                fn_80028AD4(actor);
        } else {
            if (fn_800A1C74(0, 0xa4, 1) == 0)
                *(unsigned int *)(actor + 0xa1c) &= ~1u;
            if (!(*(unsigned int *)(actor + 0xa1c) & 1))
                fn_80028AD4(actor);
        }
        break;
    }
}

void fn_80029394(unsigned char *actor)
{
    extern float fn_80032E28(void *);
    extern float fn_80032DE0(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80029B94(unsigned char *);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8002DAF0(unsigned char *);
    extern void fn_80032FC0(float *, float *, float *);
    extern float fn_801C8D08(float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern const float lbl_801F848C[], lbl_801F8490[], lbl_801F8494[], lbl_801F8498[];
    extern const float lbl_801F849C[], lbl_801F84A0[], lbl_801F84A4[], lbl_801F84A8[];
    extern const float lbl_801F84AC[], lbl_801F84B0[];
    typedef struct { float x, y, z; } Position;
    Position delta;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float heading = fn_80032E28(actor);
    float distance;
    float length;

    *(float *)(actor + 0x2ec) = heading;
    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), heading, step * lbl_801F848C[0]);
    while (*(float *)(actor + 0x70) >= lbl_801F8490[0])
        *(float *)(actor + 0x70) -= lbl_801F8494[0];
    while (*(float *)(actor + 0x70) <= lbl_801F8498[0])
        *(float *)(actor + 0x70) += lbl_801F8494[0];
    *(float *)(actor + 0x9d4) += step;
    switch (actor[0x92]) {
    case 0:
        actor[0x830] = 0;
        *(float *)(actor + 0xb0) = lbl_801F849C[0];
        fn_800A42C4(actor, 5, 0, 1, 6);
        *(unsigned int *)(actor + 0xa24) &= ~2u;
        *(float *)(actor + 0x9d4) = lbl_801F849C[0];
        *(unsigned int *)(actor + 0x8c) = (*(unsigned int *)(actor + 0x8c) & 0xffff68ff) | 0x14;
        actor[0x7e7] = 1;
        *(unsigned int *)(actor + 0x7a8) |= 0x70;
        *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xd0) |= 0x1000;
        ++actor[0x92];
        break;
    case 1:
        if (actor[0x277] < 100) {
            actor[0x277] = 100;
            *(float *)(actor + 0x9d4) = lbl_801F849C[0];
            fn_80029B94(actor);
            fn_80129E1C(actor, (fn_8019D630() & 1) | 30, 0);
            *(float *)(actor + 0xac) = lbl_801F849C[0];
            *(float *)(actor + 0xb0) = lbl_801F849C[0];
            *(Position *)(actor + 0x7c4) = *(Position *)(actor + 0x7b8);
            ++actor[0x92];
        } else {
            actor[0x277] -= 7;
        }
        break;
    case 2:
        *(float *)(actor + 0xb0) += step;
        if (*(float *)(actor + 0xb0) >= lbl_801F84A0[0]) {
            *(float *)(actor + 0xb0) = lbl_801F849C[0];
            fn_8002DAF0(actor);
        }
        fn_80032FC0((float *)(actor + 0x7c4), (float *)(actor + 0x60), (float *)&delta);
        fn_80032FC0((float *)(actor + 0x7b8), (float *)(actor + 0x60), (float *)(actor + 0x7ac));
        length = fn_801C8D08((float *)(actor + 0x7ac));
        distance = step * lbl_801F84A4[0];
        if (length <= distance ||
            fn_801C8D08((float *)&delta) < step * lbl_801F84A8[0] ||
            *(float *)(actor + 0xac) > lbl_801F84AC[0]) {
            *(Position *)(actor + 0x60) = *(Position *)(actor + 0x7b8);
            *(float *)(actor + 0x9d4) = lbl_801F849C[0];
            *(float *)(actor + 0x2d4) = *(float *)(actor + 0x64);
            *(unsigned int *)(actor + 0x7a8) &= ~0x40u;
            ++actor[0x92];
        } else {
            fn_800EA3D0((float *)(actor + 0x7ac), (float *)(actor + 0x7ac));
            fn_801C8CA8((float *)(actor + 0x7ac), (float *)(actor + 0x7ac), distance);
            *(Position *)(actor + 0x7c4) = *(Position *)(actor + 0x60);
            fn_801C8C60((float *)(actor + 0x7ac), (float *)(actor + 0x60), (float *)(actor + 0x60));
            *(Position *)(actor + 0x25c) = *(Position *)(actor + 0x60);
            *(float *)(actor + 0x2d4) = *(float *)(actor + 0x64);
            *(float *)(actor + 0xac) += step;
        }
        break;
    case 3:
        if (actor[0x277] > 235) {
            if ((fn_80032DE0(actor) < lbl_801F849C[0] ? -fn_80032DE0(actor) : fn_80032DE0(actor)) < lbl_801F84B0[0]) {
                actor[0x92] = 1;
                *(float *)(actor + 0x9d4) = lbl_801F849C[0];
            } else {
                actor[0x277] = 255;
                *(unsigned int *)(actor + 0x8c) = (*(unsigned int *)(actor + 0x8c) | 0x9700) & ~0x10u;
                *(unsigned int *)(actor + 0x7a8) &= ~0x70u;
                actor[0x7e7] = 0;
                *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xd0) &= ~0x1000u;
                if (actor[0x91] == 7)
                    fn_800FE8C0(actor, 1, 22);
                else if (actor[0x91] == 1)
                    fn_800FE8C0(actor, 1, 0);
                else if (actor[0x91] == 19 || actor[0x91] == 23)
                    fn_800FE8C0(actor, 1, 16);
            }
        } else {
            actor[0x277] += 20;
        }
        break;
    }
}

void fn_8002983C(unsigned char *actor)
{
    extern float fn_80032E28(void *);
    extern float fn_80032DE0(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_80029B94(unsigned char *);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern const float lbl_801F84B4[], lbl_801F84B8[], lbl_801F84BC[], lbl_801F84C0[];
    extern const float lbl_801F84C4[], lbl_801F84C8[], lbl_801F84CC[];
    typedef struct { float x, y, z; } Position;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float heading = fn_80032E28(actor);

    *(float *)(actor + 0x2ec) = heading;
    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), heading, step * lbl_801F84B4[0]);
    while (*(float *)(actor + 0x70) >= lbl_801F84B8[0])
        *(float *)(actor + 0x70) -= lbl_801F84BC[0];
    while (*(float *)(actor + 0x70) <= lbl_801F84C0[0])
        *(float *)(actor + 0x70) += lbl_801F84BC[0];
    *(float *)(actor + 0x9d4) += step;
    switch (actor[0x92]) {
    case 0:
        actor[0x830] = 0;
        *(float *)(actor + 0xb0) = lbl_801F84C4[0];
        fn_800A42C4(actor, 5, 0, 1, 6);
        *(unsigned int *)(actor + 0xa24) &= ~2u;
        *(float *)(actor + 0x9d4) = lbl_801F84C4[0];
        *(unsigned int *)(actor + 0x8c) = (*(unsigned int *)(actor + 0x8c) & 0xffff68ff) | 0x2014;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xd0) |= 0x1000;
        ++actor[0x92];
        break;
    case 1:
        fn_800E36CC(actor);
        if (actor[0x277] < 7)
            actor[0x277] = 0;
        else
            actor[0x277] -= 7;
        if (*(float *)(actor + 0x9d4) > lbl_801F84C8[0]) {
            actor[0x277] = 0;
            *(float *)(actor + 0x9d4) = lbl_801F84C4[0];
            ++actor[0x92];
        }
        break;
    case 2:
        if (!(*(unsigned int *)(actor + 0xa1c) & 1))
            ++actor[0x92];
        break;
    case 3:
        fn_80029B94(actor);
        *(Position *)(actor + 0x60) = *(Position *)(actor + 0x7b8);
        *(Position *)(actor + 0x25c) = *(Position *)(actor + 0x60);
        actor[0x277] = 0;
        *(float *)(actor + 0x9d4) = lbl_801F84C4[0];
        *(float *)(actor + 0x2d4) = *(float *)(actor + 0x64);
        ++actor[0x92];
        fn_80129E1C(actor, (fn_8019D630() & 1) | 30, 0);
        break;
    case 4:
        if (actor[0x277] > 235) {
            if ((fn_80032DE0(actor) < lbl_801F84C4[0] ? -fn_80032DE0(actor) : fn_80032DE0(actor)) < lbl_801F84CC[0]) {
                actor[0x92] = 1;
                *(float *)(actor + 0x9d4) = lbl_801F84C4[0];
            } else {
                actor[0x277] = 255;
                *(unsigned int *)(actor + 0x8c) = (*(unsigned int *)(actor + 0x8c) | 0x9700) & ~0x10u;
                *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
                *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xd0) &= ~0x1000u;
                fn_800FE8C0(actor, 1, 0);
            }
        } else {
            actor[0x277] += 20;
        }
        break;
    }
}

typedef struct { float x, y, z; } ControllerPosition;

extern ControllerPosition lbl_802153E8[];

extern int fn_8019D630(void);

void fn_80029B94(unsigned char *actor)
{
    int group = fn_8002DCF4(lbl_802C6280);
    int index;
    if (actor[0x91] != 7) {
        if (!(group & 1))
            group = (fn_8019D630() & 1) ? 1 : 3;
    } else {
        if (!(group & 1))
            group = (fn_8019D630() & 1) ? 1 : 3;
        else
            group ^= 2;
    }
    group *= 11;
    index = (unsigned char)(fn_8019D630() % 11u);
    if (*(short *)(actor + 0x9b8) == group + index) {
        ++index;
        index = index > 5 ? 0 : index;
    }
    *(short *)(actor + 0x9b8) = group + index;
    *(ControllerPosition *)(actor + 0x7b8) = lbl_802153E8[group + index];
}

void fn_80029C88(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800A1924(void *, float *, float *, int, int);
    extern float fn_8019D6A4(void);
    extern float fn_80032E28(void *);
    extern float fn_80032DE0(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800A1B68(unsigned char *);
    extern const float lbl_801F84D0[], lbl_801F84D4[], lbl_801F84D8[], lbl_801F84DC[];
    extern const float lbl_801F84E0[], lbl_801F84E4[], lbl_801F84E8[], lbl_801F84EC[];
    extern const float lbl_801F84F0[], lbl_801F84F4[], lbl_801F84F8[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float first[3];
    float second[3];

    *(float *)(actor + 0xa4) -= step;
    switch (actor[0x92]) {
    case 0:
        if (actor[0x91] == 16) {
            fn_800A42C4(actor, 0, 0, 0x80000001, 8);
        } else {
            first[0] = lbl_801F84D0[0];
            first[1] = lbl_801F84D0[0];
            first[2] = lbl_801F84D0[0];
            second[0] = lbl_801F84D4[0];
            second[1] = lbl_801F84D0[0];
            second[2] = lbl_801F84D8[0];
            *(float *)(actor + 0x7dc) = lbl_801F84DC[0];
            fn_800A1924(actor, first, second, 4, 1);
            fn_800A42C4(actor, 0x80000020, 0, 0x80000001, 8);
        }
        *(float *)(actor + 0xa4) = fn_8019D6A4() * lbl_801F84E0[0] + lbl_801F84E4[0];
        *(float *)(actor + 0x2ec) = fn_80032E28(actor);
        ++actor[0x92];
    case 1:
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * lbl_801F84E8[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F84EC[0])
            *(float *)(actor + 0x70) -= lbl_801F84F0[0];
        while (*(float *)(actor + 0x70) <= lbl_801F84F4[0])
            *(float *)(actor + 0x70) += lbl_801F84F0[0];
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xa4) < lbl_801F84D0[0]) {
            *(float *)(actor + 0x7dc) = lbl_801F84D0[0];
            fn_800A1B68(actor);
            if (fn_80032DE0(actor) < lbl_801F84F8[0]) {
                fn_800FE8C0(actor, 1, 1);
            } else if (*(unsigned int *)(actor + 0xa24) & 0x10) {
                fn_800FE8C0(actor, 1, 1);
                *(unsigned int *)(actor + 0xa24) &= ~0x10u;
            } else {
                *(unsigned int *)(actor + 0xa24) |= 0x10;
                fn_800FE8C0(actor, 1, 15);
            }
        }
        break;
    }
}

extern void fn_800B2EBC(void *actor);

void fn_80029EE8(void *actor)
{
    fn_800B2EBC(actor);
}

void fn_80029F08(unsigned char *actor)
{
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern ControllerPosition lbl_8021567C[];
    extern const float lbl_801F84FC[], lbl_801F8500[], lbl_801F8504[], lbl_801F8508[];
    extern const float lbl_801F850C[], lbl_801F8510[], lbl_801F8514[], lbl_801F8518[];
    typedef struct {
        unsigned char pad00[0x60];
        ControllerPosition position;
        unsigned char pad6c[0x19c - 0x6c];
        ControllerPosition origin;
    } Target;
    ControllerPosition origin, first, second;
    float matrix[12];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    float heading = fn_80032E28(actor);
    int reverse;
    int index;

    *(float *)(actor + 0x2ec) = heading;
    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), heading, step * lbl_801F84FC[0]);
    while (*(float *)(actor + 0x70) >= lbl_801F8500[0])
        *(float *)(actor + 0x70) -= lbl_801F8504[0];
    while (*(float *)(actor + 0x70) <= lbl_801F8508[0])
        *(float *)(actor + 0x70) += lbl_801F8504[0];
    *(float *)(actor + 0xa4) += step;
    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 5, 0, 1, 6);
        *(float *)(actor + 0xa4) = lbl_801F850C[0];
        *(unsigned int *)(actor + 0x8c) |= 0x14;
        *(unsigned int *)(actor + 0x8c) &= 0xffff68ff;
        {
            unsigned char *model = *(unsigned char **)(actor + 0x774);
            *(unsigned int *)(model + 0xd0) |= 0x1000;
        }
        actor[0x7e7] = 1;
        *(unsigned int *)(actor + 0x7a8) |= 0x30;
        ++actor[0x92];
        break;
    case 1:
        fn_800E36CC(actor);
        if (actor[0x277] < 7)
            actor[0x277] = 0;
        else
            actor[0x277] -= 7;
        if (*(float *)(actor + 0xa4) > lbl_801F8510[0]) {
            actor[0x277] = 0;
            *(float *)(actor + 0xa4) = lbl_801F850C[0];
            ++actor[0x92];
        }
        break;
    case 2:
        if (*(float *)(actor + 0xa4) > lbl_801F8514[0]) {
            index = fn_8019D630() & 1;
            *(short *)(actor + 0x9c) = index;
            step = *(float *)(player + 0x214);
            if (((Target *)lbl_802C6280)->position.y < lbl_801F850C[0]) {
                fn_800FE8C0(actor, 1, 1);
                break;
            }
            origin = ((Target *)lbl_802C6280)->origin;
            origin.y += lbl_801F8514[0];
            first = lbl_8021567C[index];
            second = lbl_8021567C[index ^ 1];
            fn_801C85D8(matrix, 'y', step);
            fn_801C8A50(matrix, (float *)&first, (float *)&first);
            fn_801C8C60((float *)&origin, (float *)&first, (float *)&first);
            fn_801C85D8(matrix, 'y', step);
            fn_801C8A50(matrix, (float *)&second, (float *)&second);
            fn_801C8C60((float *)&origin, (float *)&second, (float *)&second);
            *(unsigned int *)(actor + 0x8c) |= 0x1000000;
            *(int *)(actor + 0xa48) = 12;
            *(ControllerPosition *)(actor + 0xa24) = origin;
            *(ControllerPosition *)(actor + 0xa30) = first;
            *(int *)(actor + 0xa8c) = 12;
            *(ControllerPosition *)(actor + 0xa68) = origin;
            *(ControllerPosition *)(actor + 0xa74) = second;
            *(unsigned int *)(actor + 0x7a8) |= 1;
            *(ControllerPosition *)(actor + 0x60) = *(ControllerPosition *)(player + 0x60);
            *(float *)(actor + 0x64) += lbl_8021567C[*(short *)(actor + 0x9c)].y;
            *(float *)(actor + 0x68) += lbl_8021567C[*(short *)(actor + 0x9c)].z;
            ++actor[0x92];
        }
        break;
    case 3:
        reverse = 0;
        if (*(float *)(actor + 0xa3c) != *(float *)(actor + 0xa30) ||
            *(float *)(actor + 0xa40) != *(float *)(actor + 0xa34) ||
            *(float *)(actor + 0xa44) != *(float *)(actor + 0xa38)) {
            reverse = 1;
        } else if (*(float *)(actor + 0xa80) != *(float *)(actor + 0xa74) ||
                   *(float *)(actor + 0xa84) != *(float *)(actor + 0xa78) ||
                   *(float *)(actor + 0xa88) != *(float *)(actor + 0xa7c)) {
            reverse = 0;
        } else {
            if (*(float *)(actor + 0x2d4) < lbl_801F850C[0] ||
                ((*(float *)(actor + 0x64) - *(float *)(actor + 0x2d4)) < lbl_801F850C[0] ?
                    -(*(float *)(actor + 0x64) - *(float *)(actor + 0x2d4)) :
                    (*(float *)(actor + 0x64) - *(float *)(actor + 0x2d4))) > lbl_801F8518[0])
                reverse = 1;
        }
        if (!reverse) {
            *(ControllerPosition *)(actor + 0x60) = *(ControllerPosition *)(player + 0x60);
            *(float *)(actor + 0x64) += lbl_8021567C[*(short *)(actor + 0x9c)].y;
            *(float *)(actor + 0x68) += lbl_8021567C[*(short *)(actor + 0x9c)].z;
        } else {
            *(ControllerPosition *)(actor + 0x60) = *(ControllerPosition *)(player + 0x60);
            *(float *)(actor + 0x64) += lbl_8021567C[*(short *)(actor + 0x9c)].y;
            *(float *)(actor + 0x68) -= lbl_8021567C[*(short *)(actor + 0x9c)].z;
        }
        *(ControllerPosition *)(actor + 0x25c) = *(ControllerPosition *)(actor + 0x60);
        actor[0x277] = 0;
        ++actor[0x92];
        break;
    case 4:
        if (actor[0x277] > 248) {
            actor[0x277] = 255;
            *(unsigned int *)(actor + 0x8c) = (*(unsigned int *)(actor + 0x8c) | 0x9700) & ~0x10u;
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xd0) &= ~0x1000u;
            actor[0x7e7] = 0;
            *(unsigned int *)(actor + 0x7a8) &= ~0x20u;
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F8518[0] ||
                *(float *)(actor + 0x2d4) < lbl_801F850C[0]) {
                fn_800FE8C0(actor, 1, 1);
            } else {
                fn_8019D630();
                fn_800FE8C0(actor, 1, 14);
            }
        } else {
            actor[0x277] += 7;
        }
        break;
    }
}

void fn_8002A570(unsigned char *actor)
{
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern float fn_800E91BC(void *, void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8002DBE0(unsigned char *, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern float fn_80032DE0(void *);
    extern unsigned char *fn_8002D67C(unsigned char *, int, int);
    extern const float lbl_801F851C[], lbl_801F8520[], lbl_801F8524[], lbl_801F8528[];
    extern const float lbl_801F852C[], lbl_801F8530[], lbl_801F8534[], lbl_801F8538[];
    extern const float lbl_801F853C[], lbl_801F8540[], lbl_801F8544[], lbl_801F8548[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float heading;
    float position[4];
    float rotation[4];
    unsigned char *effect;

    fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
        actor + 0x60, actor + 0x6c, 0, position, rotation, 0);
    heading = fn_800E91BC(position, lbl_803381B0 + 0x19e8);
    *(float *)(actor + 0x70) += fn_800E93E8(rotation[1], heading, step * lbl_801F851C[0]);
    while (*(float *)(actor + 0x70) >= lbl_801F8520[0])
        *(float *)(actor + 0x70) -= lbl_801F8524[0];
    while (*(float *)(actor + 0x70) <= lbl_801F8528[0])
        *(float *)(actor + 0x70) += lbl_801F8524[0];
    *(float *)(actor + 0xa4) += step;
    switch (actor[0x92]) {
    case 0:
        fn_80129E1C(actor, 0x16, 0);
        fn_8002DBE0(actor, 0, 2);
        fn_800A42C4(actor, 0x2c, 0, 0, 3);
        *(short *)(actor + 0x9c) = 5;
        ++actor[0x92];
    case 1:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            effect = fn_800C503C(0x12f, 1, *(void **)(actor + 0x84), 2);
            if (effect) {
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                *(float *)(effect + 0x98) = lbl_801F852C[0];
                effect[0x10b] = 2;
                *(float *)(effect + 0x238) = lbl_801F8530[0];
                *(float *)(effect + 0x88) = lbl_801F8534[0];
                *(float *)(effect + 0x9c) = lbl_801F8538[0];
                *(short *)(effect + 0xd4) = -1;
            }
            *(float *)(actor + 0x9d4) = lbl_801F853C[0];
            ++actor[0x92];
            *(float *)(actor + 0xa4) = lbl_801F8540[0];
        }
        break;
    case 2:
        fn_800E36CC(actor);
        if (fn_80032DE0(actor) < lbl_801F8544[0] || *(short *)(actor + 0x9c) <= 0) {
            fn_800FE8C0(actor, 1, 16);
        } else if (*(float *)(actor + 0xa4) > lbl_801F8548[0]) {
            fn_80129E1C(actor, 0x2f, 0);
            fn_8002D67C(actor, 9, 0);
            *(float *)(actor + 0xa4) = lbl_801F853C[0];
            --*(short *)(actor + 0x9c);
        }
        break;
    }
}

void fn_8002A82C(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern unsigned char *fn_8002D854(unsigned char *, int);
    extern const float lbl_801F854C[], lbl_801F8550[];

    *(float *)(actor + 0xa4) += *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 0x2e, 0, 0, 3);
        fn_80129E1C(actor, 8, 0);
        *(float *)(actor + 0xa4) = lbl_801F854C[0];
        ++actor[0x92];
    case 1:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            fn_800A42C4(actor, 0, 0, 0x80000001, 8);
            fn_8002D854(actor, 0);
            *(float *)(actor + 0xa4) = lbl_801F854C[0];
            ++actor[0x92];
        }
        break;
    case 2:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xa4) > lbl_801F8550[0])
            fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_8002A958(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern unsigned char *fn_8002D854(unsigned char *, int);
    extern const float lbl_801F8554[], lbl_801F8558[];

    *(float *)(actor + 0xa4) += *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 0x2e, 0, 0, 3);
        fn_80129E1C(actor, 8, 0);
        ++actor[0x92];
    case 1:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            fn_800A42C4(actor, 0, 0, 0x80000001, 8);
            if (actor[0x91] == 3)
                fn_8002D854(actor, 1);
            else
                fn_8002D854(actor, 6);
            *(float *)(actor + 0xa4) = lbl_801F8554[0];
            ++actor[0x92];
        }
        break;
    case 2:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xa4) > lbl_801F8558[0])
            fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_8002AA94(unsigned char *actor)
{
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern float fn_800E91BC(void *, void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8002DBE0(unsigned char *, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern unsigned char *fn_8002D67C(unsigned char *, int, int);
    extern float fn_80032E28(void *);
    extern const float lbl_801F855C[], lbl_801F8560[], lbl_801F8564[], lbl_801F8568[];
    extern const float lbl_801F856C[], lbl_801F8570[], lbl_801F8574[], lbl_801F8578[];
    extern const float lbl_801F857C[], lbl_801F8580[], lbl_801F8584[], lbl_801F8588[], lbl_801F858C[];
    typedef struct { unsigned char pad[0xa18]; unsigned int action_flags; } ActionFlags;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float position[4];
    float rotation[4];
    unsigned char *effect;
    unsigned char *context;
    float heading;
    float initial_heading;
    float distance;

    fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
        actor + 0x60, actor + 0x6c, 0, position, rotation, 0);
    initial_heading = fn_800E91BC(position, lbl_803381B0 + 0x19e8);
    *(float *)(actor + 0x70) += fn_800E93E8(rotation[1], initial_heading, step * lbl_801F855C[0]);
    while (*(float *)(actor + 0x70) >= lbl_801F8560[0])
        *(float *)(actor + 0x70) -= lbl_801F8564[0];
    while (*(float *)(actor + 0x70) <= lbl_801F8568[0])
        *(float *)(actor + 0x70) += lbl_801F8564[0];
    *(float *)(actor + 0xa4) += step;
    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0xa1c) &= ~0x44u;
        fn_8002DBE0(actor, 0, 2);
        fn_800A42C4(actor, 0x2c, 0, 0, 3);
        ((ActionFlags *)actor)->action_flags = 0;
        ++actor[0x92];
    case 1:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            effect = fn_800C503C(0x12f, 1, *(void **)(actor + 0x84), 2);
            if (effect) {
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                *(float *)(effect + 0x98) = lbl_801F856C[0];
                effect[0x10b] = 2;
                *(float *)(effect + 0x238) = lbl_801F8570[0];
                *(float *)(effect + 0x88) = lbl_801F8574[0];
                *(float *)(effect + 0x9c) = lbl_801F8578[0];
                *(short *)(effect + 0xd4) = -1;
            }
            fn_80129E1C(actor, 0x15, 0);
            fn_80129E1C(actor, 0x33, 0);
            goto advance_state;
        }
        break;
    case 2:
        if (*(float *)(actor + 0xa4) > lbl_801F8580[0])
            ++actor[0x92];
        break;
    case 3:
        if (actor[0x91] == 4) {
            fn_8002D67C(actor, 0, 0);
            fn_8002D67C(actor, 0, 1);
            fn_8002D67C(actor, 0, 2);
            fn_8002D67C(actor, 0, 3);
            fn_8002D67C(actor, 0, 4);
        } else if (actor[0x91] == 6) {
            if (*(short *)(actor + 0x9b4) == 0) {
                fn_8002D67C(actor, 1, 0);
                fn_8002D67C(actor, 1, 1);
                fn_8002D67C(actor, 1, 2);
                fn_8002D67C(actor, 1, 3);
            } else if (*(short *)(actor + 0x9b4) == 1) {
                fn_8002D67C(actor, 1, 6);
                fn_8002D67C(actor, 1, 7);
                fn_8002D67C(actor, 1, 8);
                fn_8002D67C(actor, 1, 9);
                fn_8002D67C(actor, 1, 10);
                fn_8002D67C(actor, 1, 11);
            } else if (*(short *)(actor + 0x9b4) == 2) {
                fn_8002D67C(actor, 1, 0);
                fn_8002D67C(actor, 1, 1);
                fn_8002D67C(actor, 1, 2);
                fn_8002D67C(actor, 1, 3);
                fn_8002D67C(actor, 1, 4);
                fn_8002D67C(actor, 1, 5);
                fn_8002D67C(actor, 1, 6);
                fn_8002D67C(actor, 1, 7);
            }
        } else if (actor[0x91] == 10) {
            if (*(short *)(actor + 0x9b4) == 0) {
                fn_8002D67C(actor, 6, 0);
                fn_8002D67C(actor, 6, 1);
                fn_8002D67C(actor, 6, 2);
                fn_8002D67C(actor, 6, 3);
            } else if (*(short *)(actor + 0x9b4) == 1) {
                fn_8002D67C(actor, 6, 6);
                fn_8002D67C(actor, 6, 7);
                fn_8002D67C(actor, 6, 8);
                fn_8002D67C(actor, 6, 9);
                fn_8002D67C(actor, 6, 10);
                fn_8002D67C(actor, 6, 11);
            } else if (*(short *)(actor + 0x9b4) == 2) {
                fn_8002D67C(actor, 6, 0);
                fn_8002D67C(actor, 6, 1);
                fn_8002D67C(actor, 6, 2);
                fn_8002D67C(actor, 6, 3);
                fn_8002D67C(actor, 6, 4);
                fn_8002D67C(actor, 6, 5);
                fn_8002D67C(actor, 6, 6);
                fn_8002D67C(actor, 6, 7);
            }
        } else if (actor[0x91] == 20) {
            if (*(short *)(actor + 0x9b4) == 0) {
                fn_8002D67C(actor, 8, 0);
                fn_8002D67C(actor, 8, 1);
                fn_8002D67C(actor, 8, 2);
                fn_8002D67C(actor, 8, 3);
            } else if (*(short *)(actor + 0x9b4) == 1) {
                fn_8002D67C(actor, 8, 6);
                fn_8002D67C(actor, 8, 7);
                fn_8002D67C(actor, 8, 8);
                fn_8002D67C(actor, 8, 9);
                fn_8002D67C(actor, 8, 10);
                fn_8002D67C(actor, 8, 11);
            } else if (*(short *)(actor + 0x9b4) == 2) {
                fn_8002D67C(actor, 8, 0);
                fn_8002D67C(actor, 8, 1);
                fn_8002D67C(actor, 8, 2);
                fn_8002D67C(actor, 8, 3);
                fn_8002D67C(actor, 8, 4);
                fn_8002D67C(actor, 8, 5);
                fn_8002D67C(actor, 8, 6);
                fn_8002D67C(actor, 8, 7);
            }
        }
        *(unsigned int *)(actor + 0xa24) |= 1;
        ((ActionFlags *)actor)->action_flags = 1;
        *(float *)(actor + 0xa4) = lbl_801F857C[0];
        ++actor[0x92];
        break;
    case 4:
        fn_800E36CC(actor);
        ((ActionFlags *)actor)->action_flags |= 1;
        context = lbl_803381B0;
        distance = lbl_801F8584[0];
        *(float *)(context + 0x1bbc) = lbl_801F8588[0];
        *(float *)(context + 0x1bc8) = distance;
        *(unsigned int *)(context + 0xa78) |= 0x800000;
        fn_800A42C4(actor, 0x8000000e, 0, 1, 6);
advance_state:
        *(float *)(actor + 0xa4) = lbl_801F857C[0];
        ++actor[0x92];
        break;
    case 5:
        heading = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = heading;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), heading, step * lbl_801F858C[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F8560[0])
            *(float *)(actor + 0x70) -= lbl_801F8564[0];
        while (*(float *)(actor + 0x70) <= lbl_801F8568[0])
            *(float *)(actor + 0x70) += lbl_801F8564[0];
        fn_800E36CC(actor);
        if (actor[0x91] == 6) {
            if ((*(unsigned int *)(actor + 0xa1c) & 5) != 1 || *(float *)(actor + 0x64) < lbl_801F857C[0]) {
                *(unsigned int *)(actor + 0xa24) &= ~1u;
                *(float *)(actor + 0xa4) = lbl_801F857C[0];
                fn_800FE8C0(actor, 1, 9);
            }
        } else if (actor[0x91] == 4) {
            *(unsigned int *)(actor + 0xa24) &= ~1u;
            fn_800FE8C0(actor, 1, 15);
        } else if (actor[0x91] == 20) {
            *(float *)(actor + 0xa4) = lbl_801F857C[0];
            fn_800FE8C0(actor, 1, 19);
        } else if (actor[0x91] == 10) {
            if (*(unsigned int *)(actor + 0xa1c) & 0x40) {
                *(unsigned int *)(actor + 0xa24) &= ~1u;
                fn_800FE8C0(actor, 1, 7);
            }
        }
        break;
    }
}

void fn_8002B338(unsigned char *actor)
{
    struct WrappedPosition;
    extern float fn_80032D24(struct WrappedPosition *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern float fn_800E91BC(void *, void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8002DBE0(unsigned char *, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern unsigned char *fn_8002D67C(unsigned char *, int, int);
    extern void fn_8019CAC0(void *);
    extern void fn_8019C5C0(void *);
    extern const float lbl_801F8590[], lbl_801F8594[], lbl_801F8598[], lbl_801F859C[];
    extern const float lbl_801F85A0[], lbl_801F85A4[], lbl_801F85A8[], lbl_801F85AC[];
    extern const float lbl_801F85B0[], lbl_801F85B4[], lbl_801F85B8[], lbl_801F85BC[];
    extern const float lbl_801F85C0[], lbl_801F85C4[], lbl_801F85C8[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float position[4];
    float rotation[4];
    ControllerPosition target;
    unsigned char *effect;
    unsigned char *context;
    float heading;
    int group;
    float distance;

    fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
        actor + 0x60, actor + 0x6c, 0, position, rotation, 0);
    heading = fn_800E91BC(position, lbl_803381B0 + 0x19e8);
    *(float *)(actor + 0x70) += fn_800E93E8(rotation[1], heading, step * lbl_801F8590[0]);
    while (*(float *)(actor + 0x70) >= lbl_801F8594[0])
        *(float *)(actor + 0x70) -= lbl_801F8598[0];
    while (*(float *)(actor + 0x70) <= lbl_801F859C[0])
        *(float *)(actor + 0x70) += lbl_801F8598[0];
    *(float *)(actor + 0xa4) += step;
    switch (actor[0x92]) {
    case 0:
        fn_80129E1C(actor, 0x16, 0);
        *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        fn_8002DBE0(actor, 0, 2);
        fn_800A42C4(actor, 0x2c, 0, 0, 3);
        *(int *)(actor + 0xa18) = 0;
        ++actor[0x92];
    case 1:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            effect = fn_800C503C(0x12f, 1, *(void **)(actor + 0x84), 2);
            if (effect) {
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                *(float *)(effect + 0x98) = lbl_801F85A0[0];
                effect[0x10b] = 2;
                *(float *)(effect + 0x238) = lbl_801F85A4[0];
                *(float *)(effect + 0x88) = lbl_801F85A8[0];
                *(float *)(effect + 0x9c) = lbl_801F85AC[0];
                *(short *)(effect + 0xd4) = -1;
            }
            *(unsigned int *)(actor + 0x8c) &= ~4u;
            ++actor[0x92];
            *(float *)(actor + 0x9d4) = lbl_801F85B0[0];
            *(float *)(actor + 0xa4) = lbl_801F85B0[0];
            group = fn_8002DCF4(actor) * 11;
            context = lbl_803381B0;
            *(short *)(actor + 0x9c) = group;
            distance = lbl_801F85B4[0];
            *(float *)(context + 0x1bbc) = lbl_801F85B8[0];
            *(float *)(context + 0x1bc8) = distance;
            *(unsigned int *)(context + 0xa78) |= 0x800000;
        }
        break;
    case 2:
        if (*(float *)(actor + 0xa4) > lbl_801F85BC[0]) {
            fn_80129E1C(actor, 0x2f, 0);
            fn_8002D67C(actor, 2, 0);
            *(short *)(actor + 0x9e) = (unsigned char)(fn_8019D630() % 11u);
            target = lbl_802153E8[*(short *)(actor + 0x9c) + *(short *)(actor + 0x9e)];
            if (fn_80032D24((struct WrappedPosition *)&target) < lbl_801F85B0[0]) {
                target = lbl_802153E8[*(short *)(actor + 0x9c) + *(short *)(actor + 0x9e)];
                if (-fn_80032D24((struct WrappedPosition *)&target) < lbl_801F85C0[0])
                    goto next_target;
            } else {
                target = lbl_802153E8[*(short *)(actor + 0x9c) + *(short *)(actor + 0x9e)];
                if (fn_80032D24((struct WrappedPosition *)&target) < lbl_801F85C0[0]) {
next_target:
                    ++*(unsigned short *)(actor + 0x9e);
                    if (*(unsigned short *)(actor + 0x9e) > 10)
                        *(short *)(actor + 0x9e) = 0;
                }
            }
            *(unsigned char **)(actor + 0x1074) = fn_8002D67C(actor, 5, (unsigned char)(actor[0x9d] + actor[0x9f]));
            *(float *)(actor + 0xa4) += lbl_801F85C4[0];
            ++actor[0x92];
        }
        break;
    case 4: case 6: case 8: case 10: case 12: case 14:
    case 16: case 18: case 20: case 22:
        if (*(float *)(actor + 0xa4) > lbl_801F85BC[0]) {
            if (*(unsigned char **)(actor + 0x1074)) {
                if (*(void **)(*(unsigned char **)(actor + 0x1074) + 0xfe0)) {
                    fn_8019CAC0(*(void **)(*(unsigned char **)(actor + 0x1074) + 0xfe0));
                    *(void **)(*(unsigned char **)(actor + 0x1074) + 0xfe0) = 0;
                }
                fn_8019C5C0(*(void **)(actor + 0x1074));
                *(void **)(actor + 0x1074) = 0;
            }
            ++*(unsigned short *)(actor + 0x9e);
            if (*(unsigned short *)(actor + 0x9e) > 10)
                *(short *)(actor + 0x9e) = 0;
            fn_80129E1C(actor, 0x2f, 0);
            if (fn_8019D630() & 2) {
                fn_8002D67C(actor, 2, 0);
                *(unsigned char **)(actor + 0x1074) = fn_8002D67C(actor, 5, (unsigned char)(actor[0x9d] + actor[0x9f]));
            } else {
                *(unsigned char **)(actor + 0x1074) = fn_8002D67C(actor, 3, 0);
                fn_8002D67C(actor, 4, (unsigned char)(actor[0x9d] + actor[0x9f]));
            }
            ++actor[0x92];
        }
        break;
    case 3: case 5: case 7: case 9: case 11: case 13:
    case 15: case 17: case 19: case 21: case 23:
        if (*(unsigned int *)(actor + 0xa1c) & 0x20) {
            *(unsigned int *)(actor + 0xa1c) &= ~0x20u;
            *(ControllerPosition *)(actor + 0x60) = *(ControllerPosition *)(*(unsigned char **)(actor + 0x1074) + 0x60);
            *(ControllerPosition *)(actor + 0x25c) = *(ControllerPosition *)(actor + 0x60);
            *(float *)(actor + 0xa4) = lbl_801F85B0[0];
            if (*(unsigned short *)(actor + 0x9b4) <= 1 && actor[0x92] == 15) {
                actor[0x92] = 24;
            } else {
                ++actor[0x92];
            }
        }
        break;
    case 24:
        if (*(float *)(actor + 0xa4) > lbl_801F85C8[0]) {
            if (*(void **)(*(unsigned char **)(actor + 0x1074) + 0xfe0)) {
                fn_8019CAC0(*(void **)(*(unsigned char **)(actor + 0x1074) + 0xfe0));
                *(void **)(*(unsigned char **)(actor + 0x1074) + 0xfe0) = 0;
            }
            fn_8019C5C0(*(void **)(actor + 0x1074));
            *(void **)(actor + 0x1074) = 0;
            *(float *)(actor + 0xa4) = lbl_801F85B0[0];
            *(unsigned int *)(actor + 0xa18) |= 1;
            *(unsigned int *)(actor + 0x8c) |= 0x8004;
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            fn_800FE8C0(actor, 1, 7);
        }
        break;
    }
}

void fn_8002BA18(unsigned char *actor)
{
    extern int fn_80032F30(void *);
    extern int fn_80129D10(int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE808(void *, float, float);
    extern unsigned char lbl_8021579C[];
    extern const float lbl_801F85D8[];
    extern const float lbl_801F85DC[], lbl_801F85E0[], lbl_801F85E4[], lbl_801F85E8[];
    extern const float lbl_801F85EC[], lbl_801F85F0[], lbl_801F85F4[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        if (fn_80032F30(actor)) {
            *(float *)(actor + 0x2ec) =
                (*(float *)(actor + 0x70) < 0.0f ?
                    -*(float *)(actor + 0x70) : *(float *)(actor + 0x70))
                    < 1.5707964f ? 0.0f : 3.1415927f;
        } else {
            *(float *)(actor + 0x2ec) =
                (*(float *)(actor + 0x70) < 0.0f ?
                    -*(float *)(actor + 0x70) : *(float *)(actor + 0x70))
                    < 1.5707964f ? 3.1415927f : 0.0f;
        }
        *(float *)(actor + 0x70) = *(float *)(actor + 0x2ec);
        fn_80129D10(0, 0x4d);
        fn_800A42C4(actor, 0x21, 0, 0x10, 3);
        *(float *)(actor + 0x64) += lbl_801F85D8[0];
        actor[0x796] = 0;
        ++actor[0x92];
        /* Fall through. */
    case 1:
        *(float *)(actor + 0x7ec) = step * lbl_801F85DC[0];
        if (fn_800E36CC(actor)) {
            fn_80129D10(0, 0x28);
            ++actor[0x92];
        }
        break;
    case 2:
        fn_800A42C4(actor, 0x22, 0, 0x10, 1);
        *(float *)(actor + 0xa8) = 0.0f;
        ++actor[0x92];
        /* Fall through. */
    case 3:
        *(float *)(actor + 0xa8) += step;
        if (*(float *)(actor + 0xa8) >= lbl_801F85E0[0]) {
            if (!(*(unsigned int *)(actor + 0x174) & 0x80)) {
                effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 0x13);
                if (effect) {
                    *(unsigned int *)(effect + 0xd0) |= 0x2000;
                    if (*(float *)(actor + 0x2ec) == 3.1415927f)
                        *(unsigned int *)(effect + 0xd0) |= 4;
                    *(float *)(effect + 0x98) = lbl_801F85E4[0];
                    *(float *)(effect + 0x5c) = lbl_801F85E8[0];
                    *(float *)(effect + 0x9c) = lbl_801F85EC[0];
                }
            }
            *(float *)(actor + 0xa8) = 0.0f;
        }
        if (!actor[0x796])
            fn_800DD9A0(actor, lbl_8021579C);
        fn_800FE808(actor, step * lbl_801F85F0[0], *(float *)(actor + 0x70));
        *(float *)(actor + 0x7ec) = step * lbl_801F85DC[0];
        if (fn_800E36CC(actor))
            actor[0x92] = 4;
        break;
    case 4:
        fn_800A42C4(actor, 0x23, 0, 0x10, 2);
        ++actor[0x92];
        /* Fall through. */
    case 5:
        *(float *)(actor + 0x7ec) += step * lbl_801F85F4[0];
        if (fn_800E36CC(actor))
            fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_8002BD30(unsigned char *actor)
{
    typedef struct {
        unsigned int prefix[7];
        float x, y, z;
        unsigned int flags;
        unsigned int tail[3];
    } Attack;
    extern unsigned char *lbl_803381B0;
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129D10(int, int);
    extern int fn_80032F30(void *);
    extern void fn_8002DBE0(unsigned char *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800E9668(void *, float *);
    extern int fn_800FE750(void *, unsigned int, unsigned int);
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern const Attack lbl_802157D4[], lbl_8021580C[];
    extern const float lbl_801F85F8[], lbl_801F85FC[], lbl_801F8600[];
    extern const float lbl_801F8604[], lbl_801F8608[], lbl_801F860C[];
    extern const float lbl_801F8610[], lbl_801F8614[], lbl_801F8618[];
    extern const float lbl_801F861C[], lbl_801F8620[], lbl_801F8624[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;

    *(float *)(actor + 0x70) = *(float *)(actor + 0x2ec);
    switch (actor[0x92]) {
    case 0:
        if (actor[0x7e7])
            fn_800A42C4(actor, 0x8000001f, 0, 0x10, 2);
        else
            fn_800A42C4(actor, 0x8000001e, 0, 0x10, 2);
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        fn_80129D10(0, 0x2e);
        if (fn_80032F30(actor)) {
            *(float *)(actor + 0x2ec) =
                (*(float *)(actor + 0x70) < lbl_801F85F8[0] ?
                    -*(float *)(actor + 0x70) : *(float *)(actor + 0x70))
                    < lbl_801F85FC[0] ? lbl_801F85F8[0] : lbl_801F8600[0];
        } else {
            *(float *)(actor + 0x2ec) =
                (*(float *)(actor + 0x70) < lbl_801F85F8[0] ?
                    -*(float *)(actor + 0x70) : *(float *)(actor + 0x70))
                    < lbl_801F85FC[0] ? lbl_801F8600[0] : lbl_801F85F8[0];
        }
        actor[0x796] = 0;
        fn_8002DBE0(actor, 1, 1);
        actor[0x93] = 0;
        ++actor[0x92];
        /* Fall through. */
    case 1:
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F8604[0] && !actor[0x7e7])
            actor[0x7e7] |= 1;
        if (fn_800E36CC(actor)) {
            fn_8002DBE0(actor, 0, 0);
            fn_800FE8C0(actor, 1, 1);
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        *(float *)(actor + 0x7ec) = step * lbl_801F8608[0];
        if (fn_800FE750(actor, 0x10, 0x13) ||
            fn_800FE750(actor, 0x16, 0x1b) ||
            fn_800FE750(actor, 0x23, 0x27)) {
            if (!actor[0x796]) {
                Attack attack = lbl_802157D4[0];
                attack.x *= lbl_801F860C[0];
                attack.y *= lbl_801F860C[0];
                attack.z *= lbl_801F860C[0];
                if (actor[0x93] > 1)
                    attack.flags |= 0x800;
                fn_800DD9A0(actor, &attack);
                attack = lbl_8021580C[0];
                attack.x *= lbl_801F860C[0];
                attack.y *= lbl_801F860C[0];
                attack.z *= lbl_801F860C[0];
                if (actor[0x93] > 1)
                    attack.flags |= 0x800;
                fn_800DD9A0(actor, &attack);
            }
        } else if (*(float *)(actor + 0xf4) == lbl_801F8610[0] ||
                   *(float *)(actor + 0xf4) == lbl_801F8614[0] ||
                   *(float *)(actor + 0xf4) == lbl_801F8618[0]) {
            actor[0x796] = 0;
            ++actor[0x93];
        }
        if (*(float *)(actor + 0xf4) == lbl_801F861C[0] ||
            *(float *)(actor + 0xf4) == lbl_801F8620[0])
            fn_80129D10(0, 0x4a);
        if (*(float *)(actor + 0xf4) == lbl_801F8624[0]) {
            effect = fn_800F47C8(-1, 7, 13, 0, 0.0f, 255,
                0.0f, 0.0f, 0.0f, 0x202, actor[0x794]);
            if (effect)
                fn_800EA618(effect + 0x250, actor, 1);
        }
        break;
    }
}

extern void fn_800A1B68(unsigned char *entity);
extern void (*lbl_802156AC[])(unsigned char *entity);
extern const float lbl_801F8628[];

void fn_8002C1AC(unsigned char *entity)
{
    if (*(unsigned int *)(entity + 0x8c) & 0x10) {
        *(unsigned int *)(entity + 0x8c) |= 0x9700;
        *(unsigned int *)(entity + 0x8c) &= ~0x10;
        *(unsigned int *)(entity + 0x7a8) &= ~0x10;
        *(unsigned int *)(*(unsigned char **)(entity + 0x774) + 0xd0) &= ~0x1000;
    }
    if (!(*(unsigned int *)(entity + 0x8c) & 0x8000)) {
        *(unsigned int *)(entity + 0x8c) |= 0x8000;
        *(unsigned int *)(entity + 0x7a8) &= ~0x10;
    }
    *(float *)(entity + 0x7dc) = lbl_801F8628[0];
    fn_800A1B68(entity);
    *(unsigned int *)(entity + 0x7a8) &= ~0x100;
    *(unsigned int *)(entity + 0x7a8) &= ~0x20;
    lbl_802156AC[entity[0x91]](entity);
}

void fn_8002C26C(unsigned char *actor)
{
    extern float fn_80032E28(void *);
    extern float fn_80032DE0(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    float heading;

    switch (actor[0x92]) {
    case 0:
        heading = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = heading;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), heading, 3.1415927f);
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= -3.1415927f)
            *(float *)(actor + 0x70) += 6.2831855f;
        fn_800A42C4(actor, 10, 0, 16, 0);
        fn_80129E1C(actor, (fn_8019D630() & 3) + 14, 0);
        actor[0x830] = 0;
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000)
            *(short *)(actor + 0xfb4) += 1;
        else
            *(short *)(actor + 0xfb4) += 2;
        if (*(short *)(actor + 0xfb4) > 9) {
            *(short *)(actor + 0xfb4) = 0;
            fn_800FE8C0(actor, 1, 21);
            break;
        }
        ++actor[0x92];
    case 1:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else if ((fn_80032DE0(actor) < 0.0f ? -fn_80032DE0(actor) : fn_80032DE0(actor)) < 200.0f)
                fn_800FE8C0(actor, 1, 12);
            else
                fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_8002C488(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9F74(float, int);
    extern float fn_80032DE0(void *);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801F8640[], lbl_801F8644[], lbl_801F8648[];
    extern const float lbl_801F8658[], lbl_801F865C[];
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 11, 10, 16, 0);
        fn_80129E1C(actor, (fn_8019D630() & 3) + 14, 0);
        actor[0x830] = 0;
        ++*(short *)(actor + 0xfb4);
        if (*(short *)(actor + 0xfb4) > 1) {
            *(short *)(actor + 0xfb4) = 0;
            fn_800FE8C0(actor, 1, 11);
            return;
        }
        *(float *)(actor + 0x7ec) = lbl_801F8640[0];
        *(float *)(actor + 0x7f0) = lbl_801F8644[0];
        actor[0x7e7] = 2;
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        ++actor[0x92];
        break;
    case 1:
        if (*(float *)(actor + 0x7ec) <= step + step)
            ++actor[0x92];
        fn_800E36CC(actor);
        break;
    case 2:
        if (*(float *)(actor + 0x7ec) <= lbl_801F8648[0])
            ++actor[0x92];
        break;
    case 3:
        fn_800A42C4(actor, 0x38, 0x17, 0, 0x14);
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0) {
            fn_80129E1C(actor, 0x31, 1);
            fn_800A42C4(actor, 0x38, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 4:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xac) = (float)(fn_8019D630() & 7);
            fn_800A42C4(actor, 0x3a, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 5:
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) = fn_800E9F74(*(float *)(actor + 0xac) - step, 2);
        if (*(float *)(actor + 0xac) <= lbl_801F8648[0]) {
            fn_800A42C4(actor, 0x39, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 6:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else if ((fn_80032DE0(actor) < lbl_801F8648[0] ? -fn_80032DE0(actor) : fn_80032DE0(actor)) < lbl_801F8658[0])
                fn_800FE8C0(actor, 1, 12);
            else
                fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
    *(float *)(actor + 0x7ec) += step * lbl_801F865C[0];
    fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
}

void fn_8002C7D4(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9F74(float, int);
    extern float fn_80032DE0(void *);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801F8660[], lbl_801F8664[], lbl_801F8668[];
    extern const float lbl_801F8678[], lbl_801F867C[], lbl_801F8680[];
    typedef struct {
        unsigned char pad_000[0x8c];
        unsigned int flags;
        unsigned char pad_090[0x718];
        unsigned int motion_flags;
    } ControllerFlagFields;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 11, 0, 17, 0);
        actor[0x830] = 0;
        ((ControllerFlagFields *)actor)->flags |= 0x8000;
        ((ControllerFlagFields *)actor)->motion_flags &= ~0x10u;
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000)
            *(short *)(actor + 0xfb4) += 1;
        else
            *(short *)(actor + 0xfb4) += 2;
        if (*(short *)(actor + 0xfb4) > 4) {
            *(short *)(actor + 0xfb4) = 0;
            fn_800FE8C0(actor, 1, 11);
            return;
        }
        ++actor[0x92];
        /* Fall through. */
    case 1:
        *(float *)(actor + 0x7ec) = step * lbl_801F8660[0];
        if (fn_800E36CC(actor)) {
            ++actor[0x92];
            *(float *)(actor + 0x7ec) = step * lbl_801F8664[0];
        }
        break;
    case 2:
        if (*(float *)(actor + 0x7ec) <= lbl_801F8668[0])
            ++actor[0x92];
        break;
    case 3:
        fn_800A42C4(actor, 56, 23, 0, 20);
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0) {
            fn_800A42C4(actor, 56, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 4:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xac) = fn_8019D630() & 7;
            fn_800A42C4(actor, 58, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 5:
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) = fn_800E9F74(*(float *)(actor + 0xac) - step, 2);
        if (*(float *)(actor + 0xac) <= lbl_801F8668[0]) {
            fn_800A42C4(actor, 57, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 6:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else if ((fn_80032DE0(actor) < lbl_801F8668[0] ? -fn_80032DE0(actor) : fn_80032DE0(actor)) < lbl_801F8678[0])
                fn_800FE8C0(actor, 1, 12);
            else
                fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
    *(float *)(actor + 0x7ec) += step * lbl_801F867C[0];
    fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, lbl_801F8680[0] - *(float *)(actor + 0x70));
}

void fn_8002CB24(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9F74(float, int);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801F8684[], lbl_801F8688[], lbl_801F868C[], lbl_801F8690[];
    extern const float lbl_801F8694[], lbl_801F86A0[], lbl_801F86A4[], lbl_801F86A8[], lbl_801F86AC[];
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 0x45, 0, 4, 1);
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000)
            *(short *)(actor + 0xfb4) += 1;
        else
            *(short *)(actor + 0xfb4) += 2;
        if (*(short *)(actor + 0xfb4) > 7) {
            *(short *)(actor + 0xfb4) = 0;
            *(unsigned int *)(actor + 0x7a8) |= 0x70;
            fn_800FE8C0(actor, 1, 1);
            return;
        }
        if (*(float *)(actor + 0x68) >= *(float *)(actor + 0x828))
            *(float *)(actor + 0x2ec) = lbl_801F8684[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F8688[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        *(float *)(actor + 0x7ec) = lbl_801F868C[0];
        *(float *)(actor + 0x7f0) = lbl_801F8688[0];
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7b4) = lbl_801F8690[0];
        fn_80129E1C(actor, (fn_8019D630() & 3) + 14, 0);
        ++actor[0x92];
        /* Fall through. */
    case 1:
        *(float *)(actor + 0x7ec) += step * lbl_801F8694[0];
        if (fn_800E36CC(actor))
            ++actor[0x92];
        break;
    case 2:
        fn_800A42C4(actor, 0x46, 0, 4, 1);
        ++actor[0x92];
        /* Fall through. */
    case 3:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0)
            ++actor[0x92];
        break;
    case 4:
        fn_80129E1C(actor, 0x31, 1);
        fn_800A42C4(actor, 0x38, 0, 4, 1);
        ++actor[0x92];
        /* Fall through. */
    case 5:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xac) = fn_8019D630() & 7;
            ++actor[0x92];
        }
        break;
    case 6:
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) = fn_800E9F74(*(float *)(actor + 0xac) - step, 2);
        if (*(float *)(actor + 0xac) <= lbl_801F8688[0]) {
            fn_800A42C4(actor, 0x39, 0, 0, 8);
            fn_80129E1C(actor, (fn_8019D630() & 3) + 14, 0);
            ++actor[0x92];
        }
        break;
    case 7:
        if (fn_800E36CC(actor))
            fn_800FE8C0(actor, 1, 1);
        break;
    }
    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * lbl_801F86A0[0]);
    while (*(float *)(actor + 0x70) >= lbl_801F8684[0])
        *(float *)(actor + 0x70) -= lbl_801F86A4[0];
    while (*(float *)(actor + 0x70) <= lbl_801F86A8[0])
        *(float *)(actor + 0x70) += lbl_801F86A4[0];
    *(float *)(actor + 0x7b4) += step * lbl_801F86AC[0];
    if (*(float *)(actor + 0x7b4) > lbl_801F8688[0])
        *(float *)(actor + 0x7b4) = lbl_801F8688[0];
    fn_800FE808(actor, *(float *)(actor + 0x7b4) * step, *(float *)(actor + 0x2ec));
}

void fn_8002CF00(unsigned char *actor)
{
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    float heading;

    switch (actor[0x92]) {
    case 0:
        heading = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = heading;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), heading, 3.1415927f);
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= (-3.1415927f))
            *(float *)(actor + 0x70) += 6.2831855f;
        fn_800A42C4(actor, 10, 0, 16, 0);
        fn_80129E1C(actor, (fn_8019D630() & 3) + 14, 0);
        actor[0x830] = 0;
        ++*(short *)(actor + 0xfb4);
        if (*(short *)(actor + 0xfb4) > 9) {
            *(short *)(actor + 0xfb4) = 0;
            fn_800FE8C0(actor, 1, 1);
            break;
        }
        ++actor[0x92];
        /* Fall through. */
    case 1:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_8002D09C(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9F74(float, int);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801F86BC[], lbl_801F86C0[], lbl_801F86C4[];
    extern const float lbl_801F86C8[], lbl_801F86CC[], lbl_801F86D8[];
    extern const float lbl_801F86DC[], lbl_801F86E0[], lbl_801F86E4[];
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 0x45, 0, 4, 1);
        if (*(float *)(actor + 0x68) >= *(float *)(actor + 0x828))
            *(float *)(actor + 0x2ec) = lbl_801F86BC[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F86C0[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        *(float *)(actor + 0x7ec) = lbl_801F86C4[0];
        *(float *)(actor + 0x7f0) = lbl_801F86C0[0];
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7b4) = lbl_801F86C8[0];
        fn_80129E1C(actor, (fn_8019D630() & 3) + 14, 0);
        ++actor[0x92];
        /* Fall through. */
    case 1:
        *(float *)(actor + 0x7ec) += step * lbl_801F86CC[0];
        if (fn_800E36CC(actor))
            ++actor[0x92];
        break;
    case 2:
        fn_800A42C4(actor, 0x46, 0, 4, 1);
        ++actor[0x92];
        /* Fall through. */
    case 3:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0)
            ++actor[0x92];
        break;
    case 4:
        fn_80129E1C(actor, 0x31, 1);
        fn_800A42C4(actor, 0x38, 0, 4, 1);
        ++actor[0x92];
        /* Fall through. */
    case 5:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xac) = (int)(fn_8019D630() & 7);
            ++actor[0x92];
        }
        break;
    case 6:
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) = fn_800E9F74(*(float *)(actor + 0xac) - step, 2);
        if (*(float *)(actor + 0xac) <= lbl_801F86C0[0]) {
            fn_800A42C4(actor, 0x39, 0, 0, 8);
            fn_80129E1C(actor, (fn_8019D630() & 3) + 14, 0);
            ++actor[0x92];
        }
        break;
    case 7:
        if (fn_800E36CC(actor))
            fn_800FE8C0(actor, 1, 0x18);
        break;
    }
    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * lbl_801F86D8[0]);
    while (*(float *)(actor + 0x70) >= lbl_801F86BC[0])
        *(float *)(actor + 0x70) -= lbl_801F86DC[0];
    while (*(float *)(actor + 0x70) <= lbl_801F86E0[0])
        *(float *)(actor + 0x70) += lbl_801F86DC[0];
    *(float *)(actor + 0x7b4) += step * lbl_801F86E4[0];
    if (*(float *)(actor + 0x7b4) > lbl_801F86C0[0])
        *(float *)(actor + 0x7b4) = lbl_801F86C0[0];
    fn_800FE808(actor, *(float *)(actor + 0x7b4) * step, *(float *)(actor + 0x2ec));
}

extern int fn_800E36CC(unsigned char *entity);

int fn_8002D41C(unsigned char *entity)
{
    return fn_800E36CC(entity);
}

void fn_8002D43C(unsigned char *actor)
{
    extern float fn_800E9F74(float, int);
    extern const float lbl_801F86E8[], lbl_801F86EC[];
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        *(float *)(actor + 0x7dc) = lbl_801F86E8[0];
        *(unsigned int *)(actor + 0x8c) &= 0xffff6ffb;
        fn_800A1B68(actor);
        *(unsigned int *)(actor + 0xa18) = 2;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(float *)(actor + 0xac) = lbl_801F86E8[0];
        if (actor[0x95] == 0) {
            unsigned char *child = *(unsigned char **)(actor + 0xb28);
            *(unsigned int *)(child + 0x8c) &= 4;
            child[0x277] = actor[0x277];
        }
        ++actor[0x92];
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10:
        *(float *)(actor + 0xac) = fn_800E9F74(*(float *)(actor + 0xac) - step, 2);
        if (*(float *)(actor + 0xac) <= lbl_801F86E8[0]) {
            *(float *)(actor + 0xac) = lbl_801F86EC[0];
            ++actor[0x92];
        }
        break;
    case 11:
        *(unsigned int *)(actor + 0x8c) &= 0xffff6fff;
        *(unsigned int *)(actor + 0x7a8) |= 0x80000000;
        break;
    }
}

extern int fn_800E36CC(unsigned char *entity);

void fn_8002D580(unsigned char *entity)
{
    fn_800E36CC(entity);
}

void fn_8002D5A0(unsigned char *actor)
{
    extern void *memset_like();
    extern void *fn_800E6EAC(int, int, int, int, float, int, float, float, float, void *);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_801A8D30(void *, float);
    extern const float lbl_801F86F4[];

    memset_like(actor + 0x17c, 0, 8);
    *(unsigned int *)(actor + 0x17c) |= 0x1ee40;
    if (actor[0x95] == 0) {
        if (actor[0x94] == 0xb5) {
            *(void **)(actor + 0xb28) = fn_800E6EAC(-1, 7, 9, 0, 0.0f, 0,
                0.0f, 0.0f, 0.0f, actor);
        } else {
            *(void **)(actor + 0xb28) = fn_800E6EAC(-1, 7, 0, 0, 0.0f, 0,
                0.0f, 0.0f, 0.0f, actor);
        }
        fn_800A42C4(actor, 0, 0, 0x80000001, 0);
        fn_801A8D30(actor, lbl_801F86F4[0]);
    }
}

unsigned char *fn_8002D67C(unsigned char *actor, int mode, int index)
{
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    extern void fn_801C8C60(float *, float *, float *);
    extern ControllerPosition lbl_802156D0[], lbl_8021570C[];
    ControllerPosition position;
    unsigned char *child;

    child = fn_8009F4E8(-1, 0x6b707, 0xa4, 0, *(float *)(actor + 0x70), 255,
        *(float *)(actor + 0x60), *(float *)(actor + 0x64), *(float *)(actor + 0x68),
        0x202, actor[0x831], actor[0x794]);
    switch (mode) {
    case 0: default:
        fn_801C8C60((float *)&lbl_802156D0[index], (float *)(actor + 0x60), (float *)&position);
        break;
    case 1: case 8:
        fn_801C8C60((float *)&lbl_8021570C[index], (float *)(actor + 0x60), (float *)&position);
        break;
    case 2: case 3: case 9:
        position = *(ControllerPosition *)(actor + 0x60);
        break;
    case 4: case 5:
        position = lbl_802153E8[index];
        break;
    case 6:
        fn_801C8C60((float *)&lbl_8021570C[index], (float *)(actor + 0x60), (float *)&position);
        if (child)
            *(ControllerPosition *)(child + 0x7c4) = lbl_8021570C[index];
        break;
    }
    if (child) {
        *(ControllerPosition *)(child + 0x7ac) = position;
        child[0x95] = mode;
        *(unsigned char **)(child + 0x1068) = actor;
        *(int *)(actor + 0xa1c) = 1;
        if (mode == 1)
            *(unsigned int *)(actor + 0xa24) |= 4;
        else
            *(unsigned int *)(actor + 0xa24) &= ~4u;
    }
    return child;
}

unsigned char *fn_8002D854(unsigned char *actor, int mode)
{
    extern void *memset_like();
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    extern float lbl_802C62E8[];
    ControllerPosition position;
    float angle;
    unsigned char *child = 0;

    memset_like(&position, 0, 12);
    angle = 0.0f;
    if (mode == 0) {
        position.x = 0.0f;
        position.y = 1000.0f;
        position.z = lbl_802C62E8[0] + *(float *)(lbl_803381B0 + 0xc9c) * 0.5f;
        if (*(float *)(actor + 0x70) > 1.5707964f)
            angle = 3.1415927f;
        /* Preserve the local-position lifetime in ProDG. */
        do {
        } while (0);
        if (*(short *)(actor + 0x9b4) != 0)
            mode = 1;
        child = fn_8009F3C4(-1, 0x62707, 0xa5, mode, angle, 255,
            position.x, position.y, position.z, 0x202, actor[0x831], actor[0x794]);
    } else if (mode == 6) {
        int variant = (fn_8019D630() & 1) | 6;
        position.y = 800.0f;
        child = fn_8009F4E8(-1, 0x62707, 0xa5, variant, angle, 255,
            position.x, position.y, position.z, 0x202, actor[0x831], actor[0x794]);
    } else if (mode == 1) {
        child = fn_8009F4E8(-1, 0x62707, 0xa5, (fn_8019D630() & 1) | 2, angle, 255,
            position.x, position.y, position.z, 0x202, actor[0x831], actor[0x794]);
    }
    if (child) {
        *(unsigned char **)(child + 0x106c) = actor;
        *(unsigned char **)(actor + 0x106c) = child;
    }
    return child;
}

void fn_8002D9E8(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern const float lbl_801F8710[], lbl_801F8714[], lbl_801F8718[];

    unsigned int flags = *(unsigned int *)(actor + 0x7a8);
    *(float *)(actor + 0xa4) += *(float *)(lbl_803381B0 + 0x52484);
    *(unsigned int *)(actor + 0x7a8) = flags | 0x10;
    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 5, 0, 0x80000001, 0);
        *(float *)(actor + 0xa4) = lbl_801F8710[0];
        ++actor[0x92];
        break;
    case 1:
        fn_800E36CC(actor);
        ++actor[0x92];
    case 2:
        if (*(float *)(actor + 0xa4) > lbl_801F8714[0]) {
            *(unsigned int *)(actor + 0x7a8) |= 0x80000000;
        } else {
            actor[0x277] = (int)(((lbl_801F8714[0] - *(float *)(actor + 0xa4)) / lbl_801F8714[0]) * lbl_801F8718[0]);
        }
        break;
    }
}

void fn_8002DAF0(unsigned char *actor)
{
    /* Keep the short conversion inlined to retain its value lifetime. */
    inline short *health_pointer(unsigned char *address)
    {
        return (short *)address;
    }

    unsigned char *result;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    int health;
    unsigned char *spawned;

    if (lbl_803381B0[0xc8c] == 3) {
        spawned = fn_8009F3C4(-1, 0x62707, 4, 1, *(float *)(actor + 0x70), 255,
            *(float *)(actor + 0x60), *(float *)(actor + 0x64), *(float *)(actor + 0x68),
            0x202, actor[0x831], actor[0x794]);
    } else {
        spawned = fn_8009F3C4(-1, 0x62707, 0xb5, 1, *(float *)(actor + 0x70), 255,
            *(float *)(actor + 0x60), *(float *)(actor + 0x64), *(float *)(actor + 0x68),
            0x202, actor[0x831], actor[0x794]);
    }
    if (spawned) {
        *(unsigned int *)(spawned + 0x8c) |= 0x100014;
        *(unsigned int *)(spawned + 0x8c) &= ~0x9700;
        result = spawned;
        spawned[0x277] = 100;
        *(unsigned int *)(result + 0x8c) |= 0x14;
        spawned[0x7e7] = 1;
        *(unsigned int *)(spawned + 0x7a8) |= 0x30;
        health = 1;
        *health_pointer(result + 0xfac) = health;
    }
}

void fn_8002DBE0(ActorByte *actor, int first, int second)
{
    if (actor[0x94] == 4) {
        (*(unsigned int *)(actor + 0x17c)) &= ~0x3f0u;
        if (second == 0) (*(unsigned int *)(actor + 0x17c)) |= 0x200;
        else if (second == 1) (*(unsigned int *)(actor + 0x17c)) |= 0x100;
        else if (second == 2) (*(unsigned int *)(actor + 0x17c)) |= 0x80;
        if (first == 0) (*(unsigned int *)(actor + 0x17c)) |= 0x40;
        else if (first == 1) (*(unsigned int *)(actor + 0x17c)) |= 0x20;
        else if (first == 2) (*(unsigned int *)(actor + 0x17c)) |= 0x10;
    } else {
        (*(unsigned int *)(actor + 0x17c)) &= ~0x7e0000u;
        if (second == 0) (*(unsigned int *)(actor + 0x17c)) |= 0x400000;
        else if (second == 1) (*(unsigned int *)(actor + 0x17c)) |= 0x200000;
        else if (second == 2) (*(unsigned int *)(actor + 0x17c)) |= 0x100000;
        if (first == 0) (*(unsigned int *)(actor + 0x17c)) |= 0x80000;
        else if (first == 1) (*(unsigned int *)(actor + 0x17c)) |= 0x40000;
        else if (first == 2) (*(unsigned int *)(actor + 0x17c)) |= 0x20000;
    }
}

extern unsigned char *lbl_803381B0;

int fn_8002DCF4(unsigned char *actor)
{
    float position = *(float *)(actor + 0x68);
    while (position < -200.0f || position > *(float *)(lbl_803381B0 + 0xc9c) - 200.0f) {
        if (position < -200.0f)
            position += *(float *)(lbl_803381B0 + 0xc9c);
        else
            position -= *(float *)(lbl_803381B0 + 0xc9c);
    }
    if (position < 900.0f) return 0;
    if (position < 2100.0f) return 1;
    if (position < 3240.0f) return 2;
    return 3;
}
