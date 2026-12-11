#include "include_asm.h"

void fn_8003330C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F8B38[], lbl_801F8B3C[], lbl_801F8B40[];
    extern const float lbl_801F8B44[], lbl_801F8B48[], lbl_801F8B4C[];
    extern const float lbl_801F8B50[], lbl_801F8B54[], lbl_801F8B58[];
    extern const float lbl_801F8B5C[], lbl_801F8B60[], lbl_801F8B64[], lbl_801F8B68[];
    extern void (*lbl_80216898[])(unsigned char *);
    extern unsigned char lbl_802163C0[], lbl_802163F8[], lbl_80216388[];
    extern unsigned char lbl_80216468[], lbl_80216430[];
    extern void fn_8019D93C(unsigned char *);
    extern void fn_800A28EC(void *, int);
    extern void fn_80036B1C(unsigned char *);
    extern void fn_800A402C(void *);
    extern void fn_8019C5C0(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800A0A24(void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *context;
    unsigned char *settings = lbl_803381B0 + 0x50000;
    float step = *(float *)(settings + 0x2484) * *(float *)(actor + 0x9ec);

    *(float *)(actor + 0x100) = *(float *)(settings + 0x2478);
    if (*(unsigned short *)(settings + 0x2430) == 0)
        actor[0x15b] = 0;
    if (actor[0x15b] == 0) {
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2e0))
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2e0);
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000)) {
            if (!(*(unsigned int *)(actor + 0x7a8) & 0x20)) {
                unsigned int action;
                *(float *)(actor + 0x7ec) -= step * lbl_801F8B38[0];
                if (*(float *)(actor + 0x7ec) < lbl_801F8B3C[0])
                    *(float *)(actor + 0x7ec) = lbl_801F8B3C[0];
                *(float *)(actor + 0x64) += *(float *)(actor + 0x7ec) * step;
                action = *(unsigned int *)(actor + 0x90) & 0xffff0000;
                if (action != 0x010d0000 && action != 0x01080000 &&
                    action != 0x01060000 && action != 0x010a0000)
                    *(unsigned int *)(actor + 0x7a8) &= ~0x40;
            }
            if ((*(unsigned int *)(actor + 0x7a8) & 0x20) &&
                (*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000))
                goto dispatch;
            if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
                (!(*(unsigned int *)(actor + 0x7a8) & 0x40) ||
                 (*(unsigned int *)(actor + 0x2fc) & 0xff000000) != 0x7f000000)) {
                *(float *)(actor + 0x64) = *(float *)(actor + 0x260) = *(float *)(actor + 0x2d4);
                *(int *)(actor + 0x7e8) = 0;
                *(float *)(actor + 0x7f0) = *(float *)(actor + 0x7ec) = lbl_801F8B40[0];
                actor[0x7e7] = 0;
            }
        }
        context = lbl_803381B0;
        if (!(*(unsigned int *)(context + 0xa70) & 0x08000000)) {
            if (*(unsigned int *)(actor + 0xa14) & 0x8000) {
                *(float *)(actor + 0x9ec) = lbl_801F8B44[0];
                *(unsigned int *)(context + 0xa98) |= 0x40;
                *(unsigned short *)(actor + 0xd8) |= 4;
            } else {
                *(float *)(actor + 0x9ec) = lbl_801F8B48[0];
                *(unsigned int *)(context + 0xa98) &= ~0x40;
                *(unsigned short *)(actor + 0xd8) &= ~4;
            }
        }
    dispatch:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000)) {
            lbl_80216898[actor[0x90]](actor);
            fn_8019D93C(actor);
        } else {
            actor[0x830] = 0;
        }
        if (*(unsigned int *)(actor + 0x7a8) & 1)
            *(float *)(actor + 0x60) = lbl_801F8B40[0];
    } else if (actor[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (actor[0x94] == 6) {
        while (*(float *)(actor + 0x70) >= lbl_801F8B4C[0])
            *(float *)(actor + 0x70) -= lbl_801F8B50[0];
        while (*(float *)(actor + 0x70) <= lbl_801F8B54[0])
            *(float *)(actor + 0x70) += lbl_801F8B50[0];
        if (*(short *)(actor + 0x9d2) == 0) {
            if (*(float *)(actor + 0x70) > lbl_801F8B58[0])
                *(unsigned short *)(actor + 0xd8) |= 0x100;
            else
                *(unsigned short *)(actor + 0xd8) &= ~0x100;
        }
    }
    if (*(int *)(actor + 0x7a8) < 0) {
        fn_80036B1C(actor);
        fn_800A402C(actor);
        fn_8019C5C0(actor);
    } else {
        if (actor[0x95] != 15) {
            unsigned char *reset_context = lbl_803381B0;
            *(float *)(actor + 0xa18) = lbl_801F8B40[0];
            *(float *)(actor + 0xa1c) = lbl_801F8B5C[0];
            *(float *)(actor + 0xa20) = lbl_801F8B60[0];
            *(float *)(actor + 0xa5c) = lbl_801F8B40[0];
            *(float *)(actor + 0xa60) = lbl_801F8B5C[0];
            *(float *)(actor + 0xa64) = lbl_801F8B40[0];
            *(float *)(actor + 0xaa0) = lbl_801F8B40[0];
            *(float *)(actor + 0xaa4) = lbl_801F8B64[0];
            *(float *)(actor + 0xaa8) = lbl_801F8B60[0];
            *(float *)(actor + 0xae4) = lbl_801F8B40[0];
            *(float *)(actor + 0xae8) = lbl_801F8B40[0];
            *(float *)(actor + 0xaec) = lbl_801F8B68[0];
            if ((*(unsigned int *)(reset_context + 0xa70) & 0x08000000) &&
                !(*(unsigned int *)(actor + 0xa14) & 0x10000))
                *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xd0) |= 0x1000;
            else
                *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xd0) &= ~0x1000;
            if (*(float *)(actor + 0x103c) <= lbl_801F8B40[0] &&
                !(*(unsigned int *)(actor + 0x7a8) & 0x10)) {
                fn_800DD9A0(actor, lbl_802163C0);
                fn_800DD9A0(actor, lbl_802163F8);
                fn_800DD9A0(actor, lbl_80216388);
                fn_800DD9A0(actor, lbl_80216468);
                fn_800DD9A0(actor, lbl_80216430);
                fn_800DD9A0(actor, lbl_80216468);
                fn_800DD9A0(actor, lbl_80216430);
            }
            if (actor[0x95] != 15)
                fn_800A0A24(actor, 2);
        }
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_800337A0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F8B6C[], lbl_801F8B70[], lbl_801F8B80[], lbl_801F8B84[];
    extern const float lbl_801F8B88[], lbl_801F8B8C[], lbl_801F8B90[], lbl_801F8B94[];
    extern const float lbl_801F8B98[], lbl_801F8B9C[];
    extern const double lbl_801F8B78[];
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A270C(void *, int);
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_8003629C(unsigned char *, void (*)(void *, int), int, unsigned int);
    extern void fn_8003B2D8(void *, int);
    unsigned char *part = actor + 0x5e8;
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    float damage;
    *(float *)(actor + 0x9e8) += step;
    if (actor[0x95] == 15 || *(int *)(actor + 0x7a8) < 0 || actor[0x90] == 3)
        return;
    if (*(short *)(actor + 0xfac) <= 0) {
        fn_800FE8C0(actor, 3, 0);
        return;
    }
    if (actor[0x94] == 12 && (*(unsigned int *)(actor + 0x178) & 0x100)) {
        fn_800A270C(actor, 100);
        return;
    }
    if (*(short *)(actor + 0xfac) > 0) {
        *(float *)(actor + 0x9d8) -= step;
        if (*(float *)(actor + 0x9d8) < lbl_801F8B70[0]) {
            if (actor[0x1041] == 0) {
                *(unsigned int *)(actor + 0xa14) &= ~0x4000;
                fn_8003629C(actor, fn_8003B2D8, 1000, 0);
                *(unsigned int *)(actor + 0xa14) |= 0x10000000;
            } else {
                *(unsigned int *)(actor + 0xa14) &= ~0x10000000;
            }
        }
    }
    if (actor[0x94] == 12 && *(float *)(actor + 0x9d8) > lbl_801F8B70[0] &&
        (*(unsigned int *)(actor + 0x90) & 0xffff0000) != 0x010c0000 &&
        *(short *)(part + 0x102) == 0) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x01000000) && actor[0x90] != 2) {
            float distance = *(float *)(actor + 0x68) - *(float *)(target + 0x68);
            if (distance < lbl_801F8B70[0]) distance = -distance;
            if (distance < lbl_801F8B78[0]) fn_800FE8C0(actor, 2, 8);
        }
        return;
    }
    if (!(*(unsigned int *)(actor + 0x7a8) & 0x10)) {
        if (*(short *)(part + 0x102) == 0) return;
        *(short *)(actor + 0x9d2) = 0;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        fn_800A3F44(actor, 5);
        if (*(float *)(actor + 0x9e8) < lbl_801F8B80[0])
            ++*(unsigned short *)(actor + 0x9bc);
        else
            *(short *)(actor + 0x9bc) = 0;
        *(float *)(actor + 0x9e8) = lbl_801F8B70[0];
        if (actor[0x1041] == 1) {
            if (*(int *)(actor + 0xa14) >= 0) {
                if (!(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000))
                    fn_800FE8C0(actor, 1, 9);
                else fn_800FE8C0(actor, 1, 12);
            } else if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) {
                fn_800FE8C0(actor, 1, 12);
            }
            if (actor[0x95] != 0) fn_800A270C(actor, 1);
        } else if (actor[0x94] == 6) {
            unsigned char *context;
            /* Keep the case tree and per-case setup for the original code shape. */
            switch (actor[0x95]) {
            case 0:
                context = lbl_803381B0;
                damage = lbl_801F8B88[0];
                break;
            case 1:
            case 2:
                context = lbl_803381B0;
                damage = lbl_801F8B88[0];
                break;
            case 3:
                context = lbl_803381B0;
                damage = lbl_801F8B88[0];
                break;
            default:
                context = lbl_803381B0;
                damage = lbl_801F8B88[0];
                break;
            }
            if (*(unsigned int *)(context + 0xaa4) & 0x41000000) {
                switch (actor[0x95]) {
                case 0: damage = lbl_801F8B6C[0]; break;
                case 1: damage = lbl_801F8B6C[0]; break;
                case 2: damage = lbl_801F8B8C[0]; break;
                case 3:
                    damage = lbl_801F8B90[0];
                    if (*(unsigned int *)(context + 0xaa4) & 0x01000000) damage = lbl_801F8B94[0];
                    break;
                }
            }
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000) {
                switch (actor[0x95]) {
                case 0: damage = lbl_801F8B6C[0]; break;
                case 2: damage = lbl_801F8B90[0]; break;
                case 1: damage = lbl_801F8B84[0]; break;
                case 3: damage = lbl_801F8B84[0]; break;
                }
            }
            switch (actor[0x95]) {
            case 0:
                fn_800A270C(actor, (int)damage);
                break;
            case 1:
                fn_800A270C(actor, (int)damage);
                break;
            case 2:
                fn_800A270C(actor, (int)damage);
                break;
            case 3:
                fn_800A270C(actor, (int)damage);
                break;
            }
        } else {
            unsigned char *context = lbl_803381B0;
            damage = lbl_801F8B6C[0];
            if (*(unsigned int *)(context + 0xaa4) & 0x41000000) damage = lbl_801F8B8C[0];
            if (*(unsigned int *)(context + 0xaa4) & 0x08000000) damage = lbl_801F8B98[0];
            if (*(unsigned int *)(context + 0xaa4) & 0x01000000) fn_800FE8C0(actor, 2, 3);
            fn_800A270C(actor, (int)damage);
        }
        if (actor[0x95] == 15) fn_800A270C(actor, 100);
        if (*(float *)(actor + 0x9d8) > lbl_801F8B70[0] &&
            (*(unsigned int *)(actor + 0xfa8) & 0xffff0000) == 0x01060000) {
            fn_800FE8C0(actor, 2, 3);
            *(float *)(actor + 0x9d8) = lbl_801F8B9C[0];
        }
    }
    actor[0x830] = 0;
}

void fn_80033C84(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802162E0[], lbl_80216350[], lbl_80216848[];
    extern const float lbl_801F8BA0[], lbl_801F8BA8[];
    extern const float lbl_801F8BAC[], lbl_801F8BB0[];
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800A0740(void *, int);
    extern void fn_8003D1DC(void *, int);
    extern void fn_800A3118(void *);
    extern void *fn_800E6EAC(int, int, int, int, float, int, float, float, float, void *);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_801A8D30(void *, float);
    extern int fn_800E36CC(unsigned char *);

    void *effect;
    unsigned char *context;

    *(unsigned int *)(actor + 0xb8c) = *(unsigned int *)(actor + 0x168);
    *(float *)(actor + 0x2e8) = lbl_801F8BA0[0];
    fn_800DD9A0(actor, lbl_802162E0);
    if (actor[0x95] != 15) {
        if (actor[0x94] == 0xda)
            actor[0x94] = 6;
        fn_800DD9A0(actor, lbl_80216350);
        if (actor[0x94] == 6) {
            switch (actor[0x95]) {
            case 5:
                fn_800A0740(actor, 100);
                actor[0x95] = 0;
                break;
            case 0:
                fn_800A0740(actor, 500);
                break;
            case 1:
                fn_800A0740(actor, 1500);
                break;
            default:
                fn_800A0740(actor, 3000);
                break;
            }
        } else {
            if (actor[0x94] == 12) {
                fn_8003D1DC(actor, 1);
                *(short *)(actor + 0x832) = 50;
                actor[0x1265] = 1;
            }
            fn_800A0740(actor, 1200);
        }
        if (actor[0x94] == 6) {
            if (actor[0x95] != 5)
                fn_800A3118(actor);
            effect = fn_800E6EAC(1, 7, 1, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, actor);
            context = lbl_803381B0;
            *(void **)(actor + 0xb28) = effect;
            if ((*(unsigned int *)(context + 0xc8c) & 0xffff0000) == 0 &&
                actor[0x95] == 0)
                *(unsigned int *)(actor + 0x8c) |= 0x08000000;
            *(unsigned int *)(actor + 0x790) |= 0x00200000;
            fn_800A42C4(actor, 0x80000002, 0, 0x80000001, 0);
        } else {
            fn_800A42C4(actor, 0x80000000, 0, 0x80000001, 0);
        }
        fn_801A8D30(actor, lbl_801F8BA8[0]);
        *(float *)(actor + 0x9ec) = lbl_801F8BAC[0];
    } else {
        *(unsigned int *)(actor + 0x8c) |= 0x10100010;
        *(short *)(actor + 0xfac) = 100;
        actor[0x277] = 240;
        if (actor[0x94] == 6)
            fn_800A42C4(actor, 0x80000004, 0, 1, 0);
        else
            fn_800A42C4(actor, 0x80000001, 0, 1, 0);
    }
    *(void **)(actor + 0xe4) = lbl_80216848;
    *(unsigned int *)(actor + 0x8c) |= 0x01000000;
    *(int *)(actor + 0xad0) = 3;
    *(int *)(actor + 0xa48) = 2;
    *(int *)(actor + 0xa8c) = 2;
    *(int *)(actor + 0xb14) = 2;
    if (actor[0x94] == 6) {
        *(unsigned int *)(actor + 0x17c) &= ~0x00800000;
        *(unsigned int *)(actor + 0x17c) &= ~0x00200000;
    }
    *(float *)(actor + 0x78) = lbl_801F8BB0[0];
    *(float *)(actor + 0x7c) = lbl_801F8BB0[0];
    *(float *)(actor + 0x80) = lbl_801F8BB0[0];
    actor[0x830] = 0;
    actor[0x1041] = 0;
    if (actor[0x95] == 15) {
        actor[0x90] = 7;
        if (*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000)
            actor[0x90] = 8;
    } else if (actor[0x95] == 14) {
        actor[0x90] = 8;
    } else {
        actor[0x90] = 1;
    }
    fn_800E36CC(actor);
}

void fn_80033FA4(unsigned char *actor)
{
    extern int fn_800A214C(void *, int);
    extern void fn_80036EB8(void *);
    extern void (*lbl_802168C0[])(unsigned char *);

    if (fn_800A214C(actor, 20) == 0) {
        fn_80036EB8(actor);
    }
    lbl_802168C0[actor[0x91]](actor);
}

void fn_80034004(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_8019D630(void);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E9F74(float, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_80185454(void);
    extern void fn_8003CAD8(unsigned char *);
    extern int fn_800E36CC(unsigned char *);
    extern const float lbl_801F8BC0[], lbl_801F8BC4[], lbl_801F8BC8[], lbl_801F8BCC[];
    extern const float lbl_801F8BD0[], lbl_801F8BD4[], lbl_801F8BD8[];
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    unsigned char *target = lbl_802C6280;
    int distance = *(unsigned short *)(actor + 0x98) & 7;

    switch (actor[0x92]) {
    case 0:
        *(float *)(actor + 0xac) = (unsigned char)((unsigned int)fn_8019D630() % 60) + 10;
        if (actor[0x94] == 6) {
            fn_800A42C4(actor, 0x80000002, distance, 1, 3);
        } else {
            fn_800A42C4(actor, 0x80000000, distance, 1, 3);
            if ((fn_8019D630() & 3) == 0) {
                int choice = fn_8019D630() & 1;
                if (choice == 0)
                    fn_80129E1C(actor, 0x13, 1);
                else if (choice == 1)
                    fn_80129E1C(actor, 0x14, 1);
            }
        }
        actor[0x92]++;
        break;
    case 1:
        distance = (int)(*(float *)(actor + 0x68) - *(float *)(target + 0x68));
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                              *(float *)(actor + 0x70), lbl_801F8BC0[0]);
        distance = __builtin_abs(distance);
        while (*(float *)(actor + 0x70) >= lbl_801F8BC4[0])
            *(float *)(actor + 0x70) -= lbl_801F8BC8[0];
        while (*(float *)(actor + 0x70) <= lbl_801F8BCC[0])
            *(float *)(actor + 0x70) += lbl_801F8BC8[0];
        *(float *)(actor + 0xac) = fn_800E9F74(*(float *)(actor + 0xac) - step, 2);
        *(float *)(actor + 0x9dc) += step;
        if (*(float *)(actor + 0xac) <= lbl_801F8BD0[0] || target[0x90] == 2) {
            fn_800FE8C0(actor, 1, 1);
            *(float *)(actor + 0xa8) = (unsigned char)((unsigned int)fn_8019D630() % 30) + 30;
        }
        if (actor[0x94] == 6 && actor[0x95] != 0 && *(float *)(actor + 0x9dc) > lbl_801F8BD4[0]) {
            if (actor[0x95] == 3 && !(*(unsigned int *)(actor + 0xa14) & 0x8000)) {
                if (fn_8019D630() & 1) {
                    *(float *)(actor + 0x9dc) = lbl_801F8BD0[0];
                    fn_800FE8C0(actor, 1, 17);
                } else if (!fn_80185454()) {
                    *(float *)(actor + 0x9dc) = lbl_801F8BD0[0];
                    fn_800FE8C0(actor, 1, 19);
                }
            }
            if (*(float *)(actor + 0x9dc) != lbl_801F8BD0[0]) {
                fn_800FE8C0(actor, 1, 5);
                *(short *)(actor + 0x9ba) = 0;
                if (*(int *)(actor + 0x800) == 0)
                    *(int *)(actor + 0x800) = fn_80129E1C(actor, 0x3a, 1);
            }
        }
        fn_8003CAD8(actor);
        if ((float)distance > lbl_801F8BD8[0])
            fn_800FE8D8(actor, 1, 1, 1, 0);
        fn_800E36CC(actor);
        break;
    }
}

void fn_800343E4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_80216910[])(unsigned char *actor);
    extern float fn_800E9F74(float value, int places);

    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    lbl_80216910[actor[0x92]](actor);
    *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
}

void fn_80034458(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE808(void *, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern const float lbl_801F8BDC[], lbl_801F8BE0[], lbl_801F8BE4[], lbl_801F8BE8[];
    extern const float lbl_801F8BF8[], lbl_801F8BFC[], lbl_801F8C00[], lbl_801F8C04[];
    extern const float lbl_801F8C08[], lbl_801F8C0C[];
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    int distance = (int)(*(float *)(actor + 0x68) - *(float *)(target + 0x68));

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                         *(float *)(actor + 0x70), step * lbl_801F8BDC[0]);
    distance = __builtin_abs(distance);
    while (*(float *)(actor + 0x70) >= lbl_801F8BE0[0])
        *(float *)(actor + 0x70) -= lbl_801F8BE4[0];
    while (*(float *)(actor + 0x70) <= lbl_801F8BE8[0])
        *(float *)(actor + 0x70) += lbl_801F8BE4[0];
    switch (actor[0x93]) {
    case 0:
        if (actor[0x94] == 6) {
            fn_800A42C4(actor, 0x80000004, 0, 1, 6);
            if ((fn_8019D630() & 3) == 0)
                fn_80129E1C(actor, 0, 1);
        } else {
            fn_800A42C4(actor, 0x80000001, 0, 1, 6);
            if ((fn_8019D630() & 3) == 0) {
                int choice = fn_8019D630() & 1;
                if (choice == 0)
                    fn_80129E1C(actor, 0x13, 1);
                else if (choice == 1)
                    fn_80129E1C(actor, 0x14, 1);
            }
        }
        actor[0x93] = 1;
        /* fall through */
    case 1:
        *(float *)(actor + 0xa8) -= step;
        if ((float)distance <= lbl_801F8BF8[0] || *(float *)(actor + 0xa8) < lbl_801F8BFC[0]) {
            fn_800FE8D8(actor, 1, 1, 2, 0);
        } else {
            fn_800FE808(actor, step * lbl_801F8C00[0], *(float *)(actor + 0x70));
            if (*(float *)(actor + 0x64) < *(float *)(actor + 0x2d4) + lbl_801F8C04[0])
                *(float *)(actor + 0x7ec) += step * lbl_801F8C08[0];
            else
                *(float *)(actor + 0x7ec) = step * lbl_801F8C0C[0];
            fn_800E36CC(actor);
        }
        break;
    }
}

void fn_800346F0(void *actor) {
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 14);
}

void fn_80034718(void *actor)
{
    extern void fn_8003474C(void *);
    extern void fn_80034990(void *);

    if (((unsigned char *)actor)[0x94] == 0x0C) {
        fn_8003474C(actor);
    } else {
        fn_80034990(actor);
    }
}

void fn_8003474C(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_8009F910(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80034990(void *);
    extern int fn_800E36CC(unsigned char *);
    unsigned char *actor = object;
    unsigned char *other;
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                         *(float *)(actor + 0x70), step * 0.10471976f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;

    switch (actor[0x93]) {
    case 0:
        if (actor[0x94] == 6)
            fn_800A42C4(actor, 0x80000002, 0, 1, 10);
        else
            fn_800A42C4(actor, 0x80000000, 0, 1, 10);
        actor[0x93] = 1;
        *(float *)(actor + 0xa4) = 32.0f;
        /* fall through */
    case 1:
        other = fn_8009F910(actor);
        if (other && *(short *)(actor + 0x9c2) == 4) {
            *(short *)(actor + 0x9c2) = 0;
            if (actor[0x1043] == 0) {
                *(unsigned int *)(actor + 0xa14) |= 0x2000;
                *(unsigned int *)(other + 0xa14) |= 0x1000;
                if (other[0x1043] == 0)
                    fn_800FE8C0(other, 1, 14);
                else
                    fn_800FE8C0(actor, 1, 18);
            } else {
                *(unsigned int *)(actor + 0xa14) |= 0x1000;
                *(unsigned int *)(other + 0xa14) |= 0x2000;
                if (other[0x1043] == 1)
                    fn_800FE8C0(other, 1, 14);
                else
                    fn_800FE8C0(actor, 1, 18);
            }
            fn_800FE8C0(actor, 1, 18);
            *(unsigned int *)(other + 0xa14) |= 0x800;
            *(unsigned int *)(actor + 0xa14) |= 0x800;
        } else {
            ++*(short *)(actor + 0x9c2);
            fn_80034990(actor);
            fn_800E36CC(actor);
        }
        break;
    }
}

void fn_80034990(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_8019D6A4(void);
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_8019D630(void);
    extern int fn_800E36CC(unsigned char *);
    unsigned char *actor = object;
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    int attack = 0;
    float random = fn_8019D6A4();
    int distance;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                         *(float *)(actor + 0x70), step * 0.10471976f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    distance = (int)(*(float *)(actor + 0x68) - *(float *)(target + 0x68));
    distance = __builtin_abs(distance);
    switch (actor[0x93]) {
    case 0:
        if (actor[0x94] == 6)
            fn_800A42C4(actor, 0x80000002, 0, 1, 10);
        else
            fn_800A42C4(actor, 0x80000000, 0, 1, 10);
        actor[0x93] = 1;
        *(float *)(actor + 0xa4) = 32.0f;
        /* fall through */
    case 1:
        if (target[0x90] == 2) {
            fn_800FE8C0(actor, 1, 1);
            *(float *)(actor + 0xa8) = (unsigned char)((unsigned int)fn_8019D630() % 20) + 30;
        } else if (distance > 600) {
            fn_800FE8C0(actor, 1, 14);
        } else if ((float)distance > 230.00002f) {
            if (actor[0x95] != 0) {
                if (random < 0.4f)
                    fn_800FE8C0(actor, 1, 7);
                else if (random <= 1.0f)
                    fn_800FE8C0(actor, 1, 14);
            } else {
                fn_800FE8C0(actor, 1, 8);
            }
        } else if ((float)distance > 115.0f) {
            if (actor[0x95] != 0) {
                if (random < 0.2f)
                    fn_800FE8C0(actor, 1, 7);
                else if (random < 0.4f)
                    fn_800FE8C0(actor, 1, 10);
                else if (random < 0.6f)
                    fn_800FE8C0(actor, 1, 2);
                else if (random <= 1.0f) {
                    if (random <= 0.7f)
                        *(unsigned int *)(actor + 0xa14) |= 0x00800000;
                    else if (random <= 0.9f)
                        *(unsigned int *)(actor + 0xa14) |= 0x02000000;
                    else
                        *(unsigned int *)(actor + 0xa14) |= 0x01000000;
                    fn_800FE8C0(actor, 1, 14);
                }
            } else {
                if (*(short *)(actor + 0xfac) > *(short *)(actor + 0xfae) / 2) {
                    if (random < 0.6f)
                        fn_800FE8C0(actor, 1, 2);
                    else if (random <= 1.0f)
                        attack = 1;
                } else {
                    attack = 1;
                }
                if (attack) {
                    if (actor[0x95] == 0) {
                        *(unsigned int *)(actor + 0xa14) |= 0x04000000;
                    } else {
                        if (random < 0.7f)
                            *(unsigned int *)(actor + 0xa14) |= 0x04000000;
                        else if (random < 0.8f)
                            *(unsigned int *)(actor + 0xa14) |= 0x02000000;
                        else if (random < 0.9f)
                            *(unsigned int *)(actor + 0xa14) |= 0x01000000;
                        *(unsigned int *)(actor + 0xa14) |= 0x00800000;
                    }
                    fn_800FE8C0(actor, 1, 14);
                }
            }
        } else {
            if (*(short *)(actor + 0xfac) > *(short *)(actor + 0xfae) / 2) {
                if (random < 0.6f)
                    fn_800FE8C0(actor, 1, 2);
                else if (random <= 1.0f)
                    attack = 1;
            } else {
                attack = 1;
            }
            if (attack) {
                if (actor[0x95] == 0) {
                    *(unsigned int *)(actor + 0xa14) |= 0x04000000;
                } else {
                    if (random < 0.7f)
                        *(unsigned int *)(actor + 0xa14) |= 0x04000000;
                    else if (random < 0.8f)
                        *(unsigned int *)(actor + 0xa14) |= 0x02000000;
                    else if (random < 0.9f)
                        *(unsigned int *)(actor + 0xa14) |= 0x01000000;
                    *(unsigned int *)(actor + 0xa14) |= 0x00800000;
                }
                fn_800FE8C0(actor, 1, 14);
            }
        }
        if (*(float *)(actor + 0x64) != *(float *)(actor + 0x2d4))
            *(float *)(actor + 0x7ec) = step * 0.19999993f;
        fn_800E36CC(actor);
        break;
    }
}

void fn_80034EE4(unsigned char *actor)
{
    extern void (*lbl_80216924[])(unsigned char *);

    if (*(unsigned int *)(actor + 0x8c) & 0x10) {
        *(unsigned int *)(actor + 0x8c) |= 0x9700;
        *(unsigned int *)(actor + 0x8c) &= ~0x10;
    }
    *(unsigned int *)(actor + 0x7a8) &= ~0x100;
    *(unsigned int *)(actor + 0x7a8) &= ~0x20;
    *(unsigned int *)(actor + 0xa14) &= 0x7ff747ff;
    if (actor[0x94] != 0xc) {
        *(unsigned int *)(actor + 0x17c) &= ~0x800000;
        *(unsigned int *)(actor + 0x17c) |= 0x1400000;
        *(unsigned int *)(actor + 0x17c) &= ~0x200000;
    }
    lbl_80216924[actor[0x91]](actor);
}

void fn_80034F78(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_800F947C(int, float *, unsigned char);
    extern void fn_800A1198(void *);
    extern void fn_800FA450(void *, int);
    extern int fn_8019D630(void);
    extern float fn_8019D6A4(void);
    extern float fn_8019D704(void);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_8019D610(void *, int);
    extern void *fn_800C513C(int, int, float *);
    extern int fn_80129D10(int, int);
    extern void *fn_800A2080(void *, void *);
    extern void fn_8019BF80(int);
    extern void fn_80036B1C(unsigned char *);
    extern void fn_80036BBC(unsigned char *);
    extern void fn_8019C444(void *);
    unsigned char *target = lbl_802C6280;
    unsigned int i;
    float velocity[3];
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        if (actor[0x94] == 12) {
            if (!(*(unsigned int *)(actor + 0x178) & 0x100))
                fn_800F947C(0, (float *)(actor + 0x60), actor[0x831]);
            fn_800A1198(actor);
            fn_800FA450(target, 5);
            if (!(fn_8019D630() & 3)) {
                int choice = fn_8019D630() & 1;
                if (choice == 0)
                    fn_80129E1C(actor, 0x13, 1);
                else if (choice == 1)
                    fn_80129E1C(actor, 0x14, 1);
            }
            for (i = 0; i < 6; i++) {
                effect = 0;
                switch (i) {
                case 0:
                    velocity[0] = fn_8019D6A4() * 10.0f + 5.0f;
                    fn_8019D630();
                    velocity[1] = 10.0f;
                    velocity[2] = fn_8019D704() * 10.0f;
                    effect = fn_800C513C(0x3ef, 2, (float *)((unsigned char *)
                        fn_8019D610(*(void **)(actor + 0x84), 2) + 0xa0));
                    break;
                case 1:
                    velocity[0] = fn_8019D6A4() * 20.0f + 5.0f;
                    velocity[1] = (float)(fn_8019D630() & 3u) + 17.0f;
                    velocity[2] = fn_8019D704() * 7.0f;
                    effect = fn_800C513C(0x3f0, 2, (float *)((unsigned char *)
                        fn_8019D610(*(void **)(actor + 0x84), 4) + 0xa0));
                    break;
                case 2:
                    velocity[0] = fn_8019D6A4() * 8.0f;
                    velocity[1] = (float)(i * (fn_8019D630() & 7u)) + 8.0f;
                    velocity[2] = -4.0f - (float)(i * (fn_8019D630() & 3u));
                    effect = fn_800C513C(0x3f1, 2, (float *)((unsigned char *)
                        fn_8019D610(*(void **)(actor + 0x84), 7) + 0xa0));
                    break;
                case 3:
                    velocity[0] = fn_8019D6A4() * 12.0f;
                    velocity[1] = (float)(i * (fn_8019D630() & 7u)) + 8.0f;
                    velocity[2] = (float)(i * (fn_8019D630() & 3u)) + 4.0f;
                    effect = fn_800C513C(0x3f1, 2, (float *)((unsigned char *)
                        fn_8019D610(*(void **)(actor + 0x84), 11) + 0xa0));
                    if (effect)
                        *(unsigned int *)(effect + 0xd0) |= 4;
                    break;
                case 4: {
                    float base_y = 15.0f;
                    fn_8019D6A4();
                    velocity[0] = 10.0f;
                    velocity[1] = (float)(i * (fn_8019D630() & 3u)) + base_y;
                    velocity[2] = fn_8019D704() * i;
                    effect = fn_800C513C(0x3f2, 2, (float *)((unsigned char *)
                        fn_8019D610(*(void **)(actor + 0x84), 15) + 0xa0));
                    break;
                }
                case 5:
                    fn_8019D6A4();
                    velocity[0] = 10.0f;
                    velocity[1] = 10.0f - (float)(i * (fn_8019D630() & 3u));
                    velocity[2] = fn_8019D704() * 5.0f;
                    effect = fn_800C513C(0x3f2, 2, (float *)((unsigned char *)
                        fn_8019D610(*(void **)(actor + 0x84), 18) + 0xa0));
                    if (effect)
                        *(unsigned int *)(effect + 0xd0) |= 4;
                    break;
                }
                if (effect) {
                    *(float *)(effect + 0xc4) = 0.97f;
                    *(float *)(effect + 0x58) = -velocity[0];
                    *(float *)(effect + 0x5c) = velocity[1];
                    *(float *)(effect + 0x60) = velocity[2] * 1.7f;
                    *(float *)(effect + 0x70) = -1.3f;
                    *(float *)(effect + 0x88) = (float)(i + 2) * 360.0f * 0.000244140625f;
                }
            }
            fn_80129D10(0, 0x5c);
            velocity[0] = 0.0f;
            velocity[1] = 60.0f;
            velocity[2] = 0.0f;
            fn_800A2080(actor, velocity);
            *(unsigned int *)(actor + 0x8c) &= ~0x9000;
            *(unsigned int *)(actor + 0x7a8) |= 0x80000000;
            fn_8019BF80(10);
        } else {
            *(unsigned int *)(actor + 0x7a8) |= 0x10;
            fn_80036B1C(actor);
            actor[0x92]++;
        }
        break;
    case 1:
        *(unsigned int *)(actor + 0x8c) |= 0x10;
        *(unsigned int *)(actor + 0x7a8) &= ~0x20;
        actor[0x92]++;
        /* fall through */
    case 2:
        actor[0x277] -= 2;
        fn_80036BBC(actor);
        if (actor[0x277] <= 2) {
            unsigned char *linked;
            actor[0x92] = 11;
            fn_8019C444(*(void **)(actor + 0xb28));
            *(unsigned int *)(actor + 0x8c) &= ~0x9000;
            *(unsigned int *)(actor + 0xa14) |= 0x40000;
            linked = *(unsigned char **)(actor + 0x1060);
            if (linked) {
                *(unsigned int *)(linked + 0xa14) &= ~0x40000;
                *(void **)(actor + 0x1060) = 0;
            }
            {
                unsigned char *linked2;
                *(unsigned int *)(actor + 0xa14) |= 0x20000;
                linked2 = *(unsigned char **)(actor + 0x1060);
                if (linked2) {
                    *(unsigned int *)(linked2 + 0xa14) &= ~0x20000;
                    *(void **)(actor + 0x1060) = 0;
                }
            }
            *(unsigned int *)(actor + 0x7a8) |= 0x80000000;
        }
        break;
    }
}

extern void fn_80036B1C(unsigned char *actor);
extern int fn_800E36CC(unsigned char *entity);

void fn_80035564(unsigned char *actor)
{
    fn_80036B1C(actor);
    fn_800E36CC(actor);
}

void fn_80035598(unsigned char *actor)
{
    extern void fn_800E9668(void *object, float *input);

    fn_80036B1C(actor);
    fn_800E36CC(actor);
    fn_800E9668(actor, (float *)(actor + 0x268));
}

void fn_800355D8(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE808(void *, float, float);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(unsigned int *)(actor + 0x7a8) |= 0x10;
    switch (actor[0x92]) {
    case 0:
        *(float *)(actor + 0xa4) = (float)(int)actor[0x277] / *(float *)(actor + 0xa4);
        actor[0x92]++;
        break;
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x7b4) * step, *(float *)(actor + 0x70));
        *(float *)(actor + 0x64) += *(float *)(actor + 0x7b0);
        *(float *)(actor + 0x60) += *(float *)(actor + 0x7ac);
        *(unsigned int *)(actor + 0x7a8) |= 0x20;
        *(unsigned int *)(actor + 0x8c) |= 0x800000;
        fn_80036B1C(actor);
        if ((float)(int)actor[0x277] <= *(float *)(actor + 0xa4)) {
            *(unsigned int *)(actor + 0x7a8) |= 0x80000000;
        } else {
            actor[0x277] -= *(float *)(actor + 0xa4) * *(float *)(lbl_803381B0 + 0x52484);
        }
        break;
    }
}

void fn_80035744(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE808(void *, float, float);
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);
    *(unsigned int *)(actor + 0x7a8) |= 0x10;
    if ((*(unsigned int *)(context + 0xaa4) & 0x40000000) && context[0x52453]) {
        *(unsigned int *)(actor + 0x8c) &= ~4;
    } else {
        *(unsigned int *)(actor + 0x8c) |= 4;
    }
    fn_800E36CC(actor);
    fn_800FE808(actor, step * -3.0f, *(float *)(actor + 0x70));
    *(unsigned int *)(actor + 0x7a8) |= 0x20;
    *(unsigned int *)(actor + 0x8c) |= 0x800000;
    fn_80036B1C(actor);
    if (actor[0x277] <= 8) {
        *(unsigned int *)(actor + 0x7a8) |= 0x80000000;
    } else {
        actor[0x277] -= step * 8.0f;
    }
}

void fn_80035864(unsigned char *actor)
{
    extern void (*lbl_80216948[])(unsigned char *);
    lbl_80216948[actor[0x91]](actor);
}

void fn_8003589C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8019D630(void);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    unsigned char *spawned;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;

    fn_80036B1C(actor);
    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                         *(float *)(actor + 0x70), 0.5235988f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    switch (actor[0x92]) {
    case 0:
    {
        float x = *(float *)(actor + 0x184) - *(float *)(actor + 0x7ac);
        float y = *(float *)(actor + 0x188) - *(float *)(actor + 0x7b0);
        float z = *(float *)(actor + 0x18c) - *(float *)(actor + 0x7b4);
        *(float *)(actor + 0x7b4) = z / 30.0f;
        *(float *)(actor + 0x7ac) = x / 30.0f;
        *(float *)(actor + 0x7b0) = y / 30.0f;
        *(float *)(actor + 0xa8) = 30.0f;
        *(unsigned int *)(actor + 0x7a8) |= 0x20;
        *(unsigned int *)(actor + 0x7a8) &= ~1;
        *(unsigned int *)(actor + 0x8c) &= ~0x0100f700;
        *(unsigned int *)(actor + 0x8c) |= 0x800000;
        fn_800A42C4(actor, 0x2c, 0, 0, 0);
        actor[0x92]++;
    }
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa8) -= step;
        if (*(float *)(actor + 0xa8) < 1.0f) {
            actor[0x92]++;
        } else {
            *(float *)(actor + 0x7b4) = (*(float *)(actor + 0x68) - *(float *)(target + 0x68)) /
                                       *(float *)(actor + 0xa8);
            *(float *)(actor + 0x60) -= *(float *)(actor + 0x7ac) * step;
            *(float *)(actor + 0x64) -= *(float *)(actor + 0x7b0) * step;
            *(float *)(actor + 0x68) -= *(float *)(actor + 0x7b4) * step;
        }
        break;
    case 2:
        *(float *)(actor + 0x68) += (*(float *)(target + 0x68) - *(float *)(actor + 0x68)) / 40.0f * step;
        if (*(void **)(actor + 0x1064) == 0) {
            spawned = fn_8009F3C4(-1, 0x6b707, 0xd9, (fn_8019D630() & 1) | 2,
                                  0.0f, 255, *(float *)(actor + 0x60),
                                  *(float *)(actor + 0x64) + 80.0f,
                                  *(float *)(actor + 0x68), 2, 255, actor[0x794]);
            if (spawned) {
                *(void **)(spawned + 0x1060) = actor;
                *(void **)(actor + 0x1064) = spawned;
            }
        }
        break;
    }
}

void fn_80035B40(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;

    fn_80036B1C(actor);
    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                         *(float *)(actor + 0x70), 0.5235988f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    switch (actor[0x92]) {
    case 0:
    {
        float x = *(float *)(actor + 0x184) - *(float *)(actor + 0x7ac);
        float y = *(float *)(actor + 0x188) - *(float *)(actor + 0x7b0);
        float z = *(float *)(actor + 0x18c) - *(float *)(actor + 0x7b4);
        *(float *)(actor + 0x7b4) = z / 30.0f;
        *(float *)(actor + 0x7ac) = x / 30.0f;
        *(float *)(actor + 0x7b0) = y / 30.0f;
        *(float *)(actor + 0xa8) = 30.0f;
        *(unsigned int *)(actor + 0x7a8) |= 0x20;
        *(unsigned int *)(actor + 0x7a8) &= ~1;
        *(unsigned int *)(actor + 0x8c) &= ~0x0100f700;
        *(unsigned int *)(actor + 0x8c) |= 0x800000;
        fn_800A42C4(actor, 0x2c, 0, 0, 0);
        actor[0x92]++;
    }
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa8) -= step;
        if (*(float *)(actor + 0xa8) < 1.0f) {
            actor[0x92]++;
        } else {
            *(float *)(actor + 0x7b4) = (*(float *)(actor + 0x68) - *(float *)(target + 0x68)) /
                                       *(float *)(actor + 0xa8);
            *(float *)(actor + 0x60) -= *(float *)(actor + 0x7ac) * step;
            *(float *)(actor + 0x64) -= *(float *)(actor + 0x7b0) * step;
            *(float *)(actor + 0x68) -= *(float *)(actor + 0x7b4) * step;
        }
        break;
    case 2:
        *(float *)(actor + 0x68) += (*(float *)(target + 0x68) - *(float *)(actor + 0x68)) / 40.0f * step;
        break;
    }
}

void fn_80035D78(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80148914(int, void *, float, float, unsigned int, int);
    typedef struct { float x, y, z; } Vector;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;

    fn_80036B1C(actor);
    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                         *(float *)(actor + 0x70), 0.5235988f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    switch (actor[0x92]) {
    case 0:
    {
        float x = *(float *)(actor + 0x184) - *(float *)(actor + 0x7ac);
        float y = *(float *)(actor + 0x188) - *(float *)(actor + 0x7b0);
        float z = *(float *)(actor + 0x18c) - *(float *)(actor + 0x7b4);
        *(float *)(actor + 0x7ac) = x / 30.0f;
        *(float *)(actor + 0x7b0) = y / 30.0f;
        *(float *)(actor + 0x7b4) = z / 30.0f;
        *(float *)(actor + 0xa4) = (float)(int)actor[0x277] / *(float *)(actor + 0xa4);
        *(unsigned int *)(actor + 0x7a8) |= 0x20;
        *(unsigned int *)(actor + 0x8c) |= 0x800000;
        fn_800A42C4(actor, 0x2c, 0, 0, 0);
        actor[0x92]++;
    }
        /* fall through */
    case 1:
        *(float *)(actor + 0x60) -= *(float *)(actor + 0x7ac) * step;
        *(float *)(actor + 0x64) -= *(float *)(actor + 0x7b0) * step;
        *(float *)(actor + 0x68) -= *(float *)(actor + 0x7b4) * step;
        fn_800E36CC(actor);
        *(float *)(actor + 0xa8) -= step;
        if (*(float *)(actor + 0xa8) < 0.0f) {
            actor[0x92]++;
            *(Vector *)(actor + 0x7ac) = *(Vector *)(actor + 0x19c);
            *(float *)(actor + 0x7b0) += 100.0f;
            *(float *)(actor + 0xac) = (float)(160 / (int)actor[0x277]);
        }
        break;
    case 2:
        *(float *)(actor + 0xac) = (float)(160 / (int)actor[0x277] + 2);
        fn_80148914(0x248, actor + 0x7ac, *(float *)(actor + 0xac), 3.0f, 254, 16);
        fn_80148914(0x248, actor + 0x7ac, *(float *)(actor + 0xac), 6.0f, 254, 16);
        if ((float)(int)actor[0x277] <= *(float *)(actor + 0xa4))
            *(unsigned int *)(actor + 0x7a8) |= 0x80000000;
        else
            actor[0x277] -= *(float *)(actor + 0xa4) * step;
        break;
    }
}

void fn_800360E0(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801F8D48[], lbl_801F8D4C[], lbl_801F8D50[], lbl_801F8D54[], lbl_801F8D58[];
    typedef struct { unsigned int words[16]; } Block;
    unsigned char *target = lbl_802C6280;
    unsigned char *spawned;
    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 44, 0, 0, 5);
        spawned = fn_8009F3C4(-1, 0x6b707, actor[0x94], 15,
                             *(float *)(actor + 0x70), 255,
                             *(float *)(actor + 0x60), *(float *)(actor + 0x64),
                             *(float *)(actor + 0x68), 2, 255, actor[0x794]);
        if (!spawned)
            break;
        *(float *)(spawned + 0xa4) = lbl_801F8D48[0];
        *(float *)(spawned + 0xa8) = lbl_801F8D4C[0];
        *(float *)(spawned + 0x7ac) = lbl_801F8D50[0];
        if (actor[0x91] != 5)
            *(float *)(spawned + 0x7b0) = *(float *)(actor + 0x64) + lbl_801F8D54[0];
        *(float *)(spawned + 0x7b4) = *(float *)(target + 0x68);
        *(Block *)(spawned + 0xcc) = *(Block *)(actor + 0xcc);
        spawned[0x90] = 9;
        spawned[0x91] = 0;
        spawned[0x277] = 0xa0;
        *(unsigned int *)(spawned + 0x8c) |= 0x10;
        fn_800E36CC(spawned);
        *(unsigned char **)(spawned + 0x1060) = actor;
        *(float *)(actor + 0xac) = lbl_801F8D58[0];
        *(unsigned int *)(actor + 0xa14) |= 0x40000;
        actor[0x92]++;
        break;
    case 1:
        fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_8003629C(unsigned char *actor, void (*callback)(void *, int),
                 int duration, unsigned int priority)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80129D10(int, int);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *context = lbl_803381B0;
    unsigned char *effect;

    if (*(unsigned int *)(context + 0xa70) & 0x08000000)
        return;
    if (priority > *(unsigned short *)(actor + 0x1054))
        return;
    if (actor[0x1041] == 2 && (*(unsigned int *)(context + 0xaa4) & 0x08000000))
        return;
    if (actor[0x94] == 6)
        callback(actor, 0x11f);
    if (actor[0x94] == 7)
        callback(actor, 0x11f);
    if (actor[0x94] == 12)
        callback(actor, 0x11e);
    *(unsigned short *)(actor + 0x1050) = duration;
    *(unsigned short *)(actor + 0x1054) = 0;
    actor[0x1041] = 1;
    actor[0x830] = 255;
    fn_80129D10(0, 0x3f);
    if (actor[0x94] == 6) {
        effect = fn_800C503C(0x127, 0, *(void **)(actor + 0x84), 0);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = *(float *)(actor + 0x80) * 3.0f;
        }
    }
}

void fn_800363C0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800369B4(unsigned char *, float, float, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    typedef struct { float x, y, z; } Vector;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    float destination = 250.0f;
    unsigned char *target = lbl_802C6280;
    int stop = 0;
    switch (actor[0x92]) {
    case 0: {
        float height = *(float *)(actor + 0x2d4);
        *(float *)(actor + 0xac) = 20.0f;
        if (*(unsigned int *)(actor + 0xa14) & 0x05000000)
            destination = 150.0f;
        if (*(float *)(actor + 0x70) > 1.5707964f &&
            (*(float *)(target + 0x70) > 1.5707964f || *(float *)(target + 0x70) < 1.5707964f)) {
            destination = *(float *)(target + 0x68) - destination;
            actor[0x93] = 1;
        } else if (*(float *)(actor + 0x70) < 1.5707964f &&
            (*(float *)(target + 0x70) < 1.5707964f || *(float *)(target + 0x70) > 1.5707964f)) {
            destination += *(float *)(target + 0x68);
            actor[0x93] = 2;
        }
        if (*(unsigned int *)(actor + 0xa14) & 0x2000)
            destination = *(float *)(target + 0x18c) + 250.0f;
        if (*(unsigned int *)(actor + 0xa14) & 0x1000)
            destination = *(float *)(target + 0x18c) - 250.0f;
        *(float *)(actor + 0x7c0) = destination;
        *(float *)(actor + 0x7bc) = height;
        ++actor[0x92];
        break;
    }
    case 1:
        *(float *)(actor + 0x7c0) = (*(float *)(actor + 0x7c0) - *(float *)(actor + 0x68)) / *(float *)(actor + 0xac);
        *(float *)(actor + 0x7bc) = (*(float *)(actor + 0x7bc) - *(float *)(actor + 0x64)) / *(float *)(actor + 0xac);
        if (actor[0x94] == 6)
            fn_800A42C4(actor, 0x80000004, 0, 1, 6);
        else
            fn_800A42C4(actor, 0x80000001, 0, 1, 6);
        *(unsigned int *)(actor + 0x7a8) |= 0x30;
        *(unsigned int *)(actor + 0x8c) &= ~0x8000;
        *(float *)(actor + 0xa4) = 0.0f;
        ++actor[0x92];
        break;
    case 2: {
        Vector vector, copy;
        *(float *)(actor + 0x68) += *(float *)(actor + 0x7c0) * step;
        *(float *)(actor + 0x64) += *(float *)(actor + 0x7bc) * step;
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4))
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2d4);
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                             *(float *)(actor + 0x70), step * 0.20943952f);
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= -3.1415927f)
            *(float *)(actor + 0x70) += 6.2831855f;
        vector.x = 0.0f;
        vector.y = -1.0f;
        vector.z = -3.0f;
        copy = vector;
        fn_800369B4(actor, 3.0f, 10.0f, &copy);
        if (*(unsigned int *)(actor + 0xa14) & 0x04000000) {
            if (actor[0x93] == 1) {
                float distance = *(float *)(actor + 0x68) - *(float *)(target + 0x68);
                if (distance < -150.0f && distance > -220.0f) stop = 1;
            }
            if (actor[0x93] == 2) {
                float distance = *(float *)(actor + 0x68) - *(float *)(target + 0x68);
                if (distance > 150.0f && distance < 220.0f) stop = 1;
            }
        }
        if (*(unsigned int *)(actor + 0xa14) & 0x01c00000) {
            if (actor[0x93] == 1) {
                float distance = *(float *)(actor + 0x68) - *(float *)(target + 0x68);
                if (distance < -150.0f && distance > -220.0f) stop = 1;
            }
            if (actor[0x93] == 2) {
                float distance = *(float *)(actor + 0x68) - *(float *)(target + 0x68);
                if (distance > 150.0f && distance < 220.0f) stop = 1;
            }
        }
        *(float *)(actor + 0xac) -= step;
        if (*(float *)(actor + 0xac) < 0.0f ||
            (*(unsigned int *)(actor + 0x174) & 0x10) || stop)
            ++actor[0x92];
        break;
    }
    case 3:
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(unsigned int *)(actor + 0x7a8) &= ~0x30;
        *(float *)(actor + 0x9d8) = 0.0f;
        fn_800FE8C0(actor, 1, 0);
        if (*(unsigned int *)(actor + 0xa14) & 0x04000000)
            fn_800FE8C0(actor, 1, 2);
        if (*(unsigned int *)(actor + 0xa14) & 0x02000000) {
            if (*(unsigned int *)(actor + 0xa14) & 0x00200000)
                fn_800FE8D8(actor, 1, 7, 2, 1);
            else
                fn_800FE8C0(actor, 1, 7);
        }
        if (*(unsigned int *)(actor + 0xa14) & 0x01000000) {
            if (*(unsigned int *)(actor + 0xa14) & 0x00200000)
                fn_800FE8D8(actor, 1, 6, 2, 0);
            else
                fn_800FE8C0(actor, 1, 6);
        }
        if (*(unsigned int *)(actor + 0xa14) & 0x00800000)
            fn_800FE8C0(actor, 1, 10);
        if (*(unsigned int *)(actor + 0xa14) & 0x00400000)
            fn_800FE8D8(actor, 1, 10, 0, 1);
        *(unsigned int *)(actor + 0xa14) &= ~0x07e00000;
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + 100.0f)
            fn_800FE8D8(actor, 1, 6, 2, 0);
        if (*(unsigned int *)(actor + 0xa14) & 0x800)
            fn_800FE8C0(actor, 1, 18);
        break;
    }
}

void fn_800369B4(unsigned char *actor, float threshold, float value, void *vector)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F8DA4[];
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_800E36CC(unsigned char *);
    typedef struct { unsigned int words[16]; } Block;
    typedef struct { unsigned char pad[0x17c]; unsigned int flags[2]; } ActorFlags;
    typedef struct { float x, y, z; } Vector;
    unsigned char *spawned;
    short i;

    *(float *)(actor + 0x9d4) += *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    if (*(float *)(actor + 0x9d4) > threshold) {
        *(float *)(actor + 0x9d4) = lbl_801F8DA4[0];
        spawned = fn_8009F3C4(-1, 0x6b707, actor[0x94], 15,
                             *(float *)(actor + 0x70), 255,
                             *(float *)(actor + 0x60), *(float *)(actor + 0x64),
                             *(float *)(actor + 0x68), 2, 255, actor[0x794]);
        if (spawned) {
            for (i = 0; i < 2; i++)
                ((ActorFlags *)spawned)->flags[i] = ((ActorFlags *)actor)->flags[i];
            *(float *)(spawned + 0xa4) = value;
            *(Vector *)(spawned + 0x7ac) = *(Vector *)vector;
            *(Block *)(spawned + 0xcc) = *(Block *)(actor + 0xcc);
            fn_800E36CC(spawned);
        }
    }
}

void fn_80036B1C(unsigned char *actor)
{
    extern void fn_80036B58(unsigned char *actor);
    fn_80036B58(actor);
    *(unsigned short *)(actor + 0x1050) = 0;
    *(unsigned char *)(actor + 0x830) = 0;
    *(unsigned char *)(actor + 0x1041) = 0;
}

void fn_80036B58(unsigned char *actor)
{
    extern void fn_8019CAC0(void *);
    void **slot = (void **)(actor + 0x8B4);
    unsigned int i;

    for (i = 0; i < 32; ++i, ++slot) {
        unsigned char *effect = *slot;
        if (effect != 0) {
            if ((unsigned int)(*(unsigned short *)(effect + 0x222) - 0x11E) <= 1) {
                fn_8019CAC0(effect);
            }
            *slot = 0;
        }
    }
}

void fn_80036BBC(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80129D10(int, int);
    extern int fn_8019D630(void);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801F8DA8[], lbl_801F8DAC[], lbl_801F8DB0[], lbl_801F8DB4[];
    extern const float lbl_801F8DB8[], lbl_801F8DC8[], lbl_801F8DCC[], lbl_801F8DD0[], lbl_801F8DD4[];
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);

    switch (actor[0x93]) {
    case 0:
        *(unsigned int *)(actor + 0x8c) |= 0x9000;
        fn_800A42C4(actor, 0x45, 0, 4, 1);
        if (*(float *)(actor + 0x68) >= *(float *)(actor + 0x828))
            *(float *)(actor + 0x2ec) = lbl_801F8DA8[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F8DAC[0];
        {
            register unsigned int flags asm("r11");
            register float zero_value asm("fr13");
            register float initial_speed asm("fr12");

            flags = *(unsigned int *)(actor + 0x7a8);
            flags |= 0x10;
            actor[0x7e7] = 1;
            *(unsigned int *)(actor + 0x7e8) = 0x80000100;
            *(float *)(actor + 0x7ec) = lbl_801F8DB0[0];
            *(unsigned int *)(actor + 0x7a8) = flags;
            /* Keep each initializer in its register through the store. */
            zero_value = 0.0f;
            asm("" : "+f"(zero_value));
            *(float *)(actor + 0x7f0) = zero_value;
            initial_speed = lbl_801F8DB4[0];
            asm("" : "+f"(initial_speed));
            *(float *)(actor + 0x7b4) = initial_speed;
            fn_80129E1C(actor, 0x15, 1);
            actor[0x93]++;
        }
        /* fall through */
    case 1:
        *(float *)(actor + 0x7ec) += step * lbl_801F8DB8[0];
        if (fn_800E36CC(actor))
            actor[0x93]++;
        break;
    case 2:
        fn_800A42C4(actor, 0x46, 0, 4, 1);
        actor[0x93]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0)
            actor[0x93]++;
        break;
    case 4:
        fn_80129D10(0, 0x4b);
        fn_800A42C4(actor, 0x38, 0, 4, 1);
        actor[0x93]++;
        /* fall through */
    case 5:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xac) = (float)(fn_8019D630() & 7);
            actor[0x93]++;
        }
        break;
    case 6:
        break;
    }
    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec),
                                         step * lbl_801F8DC8[0]);
    while (*(float *)(actor + 0x70) >= lbl_801F8DA8[0])
        *(float *)(actor + 0x70) -= lbl_801F8DCC[0];
    while (*(float *)(actor + 0x70) <= lbl_801F8DD0[0])
        *(float *)(actor + 0x70) += lbl_801F8DCC[0];
    *(float *)(actor + 0x7b4) += step * lbl_801F8DD4[0];
    if (*(float *)(actor + 0x7b4) > lbl_801F8DAC[0])
        *(float *)(actor + 0x7b4) = lbl_801F8DAC[0];
    fn_800FE808(actor, *(float *)(actor + 0x7b4) * step, *(float *)(actor + 0x2ec));
}

void fn_80036EB8(void *actor)
{
}

void fn_80036EBC(void* actor) {
}

void fn_80036EC0(unsigned char *actor)
{
    typedef struct {
        unsigned char prefix[0x1c];
        float scale[3];
        unsigned char pad[6];
        unsigned char kind;
        unsigned char tail[9];
    } Contact;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_80216820[], lbl_80217040[];
    extern unsigned char lbl_80216580[], lbl_80216628[], lbl_802162E0[];
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_8019D6A4(void);
    extern int fn_8019D630(void);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80129D10(int, int);
    extern void fn_800A1780(void *, void *, float);
    extern int fn_800FAC90(void *, int, float);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern void fn_800FAD58(int, void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8003BCFC(unsigned char *);
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    unsigned char *target = lbl_802C6280;
    Contact local_contact;
    float values[3];
    int result;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
        *(float *)(actor + 0x70), step * 0.10471975803375244f);
    while (*(float *)(actor + 0x70) >= 3.1415927410125732f)
        *(float *)(actor + 0x70) -= 6.2831854820251465f;
    while (*(float *)(actor + 0x70) <= -3.1415927410125732f)
        *(float *)(actor + 0x70) += 6.2831854820251465f;
    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0xa14) =
            (*(unsigned int *)(actor + 0xa14) & ~0x60000000) | 0x80000000;
        if (actor[0x94] == 6) {
            if (++*(short *)(actor + 0x9b6) > 2) {
                if (actor[0x95] == 0)
                    fn_800FE8C0(actor, 1, 7);
                else
                    fn_800FE8C0(actor, 1, 6);
                *(short *)(actor + 0x9b6) = 0;
            } else
                goto advance_state;
        } else
            goto advance_state;
        break;
    case 1: {
        float random = fn_8019D6A4();
        if ((*(unsigned int *)(actor + 0x94) & 0xffff0000) == 0x06020000) {
            if (random < 0.2f)
                actor[0x93] = 0;
            else if (random < 0.4f)
                actor[0x93] = 1;
            else if (random <= 1.0f)
                actor[0x93] = 2;
        } else if (actor[0x94] == 6) {
            if (random < 0.5f)
                actor[0x93] = 0;
            else if (random < 1.0f)
                actor[0x93] = 1;
        } else {
            if (random < 0.4f)
                actor[0x93] = 0;
            else if (random < 0.8f)
                actor[0x93] = 1;
            else if (random <= 1.0f)
                actor[0x93] = 2;
        }
        *(int *)(actor + 0x934) = 0;
        if (actor[0x93] != 2) {
            values[0] = 0.0f;
            if (actor[0x93] & 1)
                values[1] = 110.0f;
            else
                values[1] = 30.0f;
            if (*(float *)(actor + 0x70) > 1.5707963705062866f)
                values[2] = -85.0f;
            else
                values[2] = 85.0f;
        }
        switch (actor[0x93]) {
        case 1:
            if (actor[0x94] == 6) {
                fn_800A42C4(actor, 0x2c, 0, 0, 5);
                fn_80129E1C(actor, 0x19, 1);
            } else {
                fn_800A42C4(actor, 0x80000004, 0, 0, 5);
                if (*(float *)(actor + 0x70) > 1.5707963705062866f)
                    values[2] = -90.0f;
                else
                    values[2] = 90.0f;
            }
            break;
        case 0:
            if (actor[0x94] == 6) {
                fn_800A42C4(actor, 0x2d, 0, 0, 5);
                fn_80129E1C(actor, 0x1a, 1);
            } else {
                fn_800A42C4(actor, 0x80000005, 0, 0, 5);
                if (*(float *)(actor + 0x70) > 1.5707963705062866f)
                    values[2] = -120.0f;
                else
                    values[2] = 120.0f;
            }
            break;
        case 2:
            if (actor[0x94] == 6) {
                fn_80129E1C(actor, 0x1a, 1);
                values[0] = 0.0f;
                if (*(float *)(actor + 0x70) > 1.5707963705062866f)
                    values[2] = -85.0f;
                else
                    values[2] = 85.0f;
                values[1] = 110.0f;
                fn_800A1780(actor, values, 1.1f);
                values[1] = 30.0f;
                fn_800A1780(actor, values, 1.1f);
                fn_800A42C4(actor, 0x80000001, 0, 1, 5);
            } else
                fn_800A42C4(actor, 0x2e, 0, 0, 5);
            break;
        }
        if (actor[0x94] == 12) {
            unsigned char sound = (unsigned int)fn_8019D630() % 3;
            if (sound == 0)
                fn_80129E1C(actor, 3, 1);
            else if (sound == 1)
                fn_80129E1C(actor, 4, 1);
            else if (sound == 2)
                fn_80129E1C(actor, 5, 1);
        }
        if (actor[0x93] != 2)
            fn_800A1780(actor, values, 1.1f);
        *(short *)(actor + 0xfb4) = 0;
        *(float *)(actor + 0xac) = 0.0f;
        actor[0x92]++;
    }
    /* fall through */
    case 2:
        result = fn_800FAC90(actor, actor[0x93], 40000.0f);
        if (actor[0x94] == 12) {
            if (*(unsigned int *)(actor + 0x174) & 0x10000)
                result = 1;
            if (*(float *)(actor + 0xf4) > 61.0f)
                result = 1;
        }
        *(float *)(actor + 0xac) += step;
        if (fn_800E36CC(actor)) {
            if (*(float *)(actor + 0xac) > 65.0f) {
                actor[0x92]++;
                break;
            }
        }
        if (result > 0)
            actor[0x92]++;
        break;
    case 3:
        switch (actor[0x93]) {
        case 1:
            if (actor[0x94] == 6)
                fn_80129E1C(actor, 6, 1);
            else
                fn_80129E1C(actor, 6, 1);
            fn_80129E1C(actor, 0x2a, 1);
            break;
        case 0:
            if (actor[0x94] == 6)
                fn_80129E1C(actor, 7, 1);
            else
                fn_80129E1C(actor, 6, 1);
            fn_80129E1C(actor, 0x2b, 1);
            break;
        case 2:
            if (actor[0x94] == 6)
                fn_80129E1C(actor, 7, 1);
            else
                fn_80129E1C(actor, 6, 1);
            fn_80129E1C(actor, 0x2b, 1);
            break;
        }
    advance_state:
        actor[0x92]++;
        break;
    case 4:
        /* Retain the table-base lifetime before indexing its animation byte. */
        if (actor[0x94] == 6) {
            register unsigned char *table asm("r9") = lbl_80216820;
            table += 2;
            fn_800A42C4(actor, table[actor[0x93] * 8], 0, 0, 5);
        } else {
            register unsigned char *table asm("r9") = lbl_80217040;
            table += 2;
            fn_800A42C4(actor, table[actor[0x93] * 8], 0, 0, 5);
        }
        actor[0x796] = 0;
        actor[0x92]++;
        if (actor[0x94] == 6) {
            if (*(float *)(actor + 0x70) < 1.5707963705062866f)
                *(unsigned short *)(actor + 0xd8) |= 0x100;
            else
                *(unsigned short *)(actor + 0xd8) &= ~0x100;
            if (actor[0x93] == 1)
                *(short *)(actor + 0x9d2) = 1;
        }
        *(float *)(actor + 0x2ec) = *(float *)(actor + 0x70);
        /* fall through */
    case 5:
        *(unsigned int *)(actor + 0x7a8) |= 0x20;
        if (fn_800FE6DC(actor, lbl_80216820 + actor[0x93] * 8, actor[0x796])) {
            result = fn_800FAC90(actor, actor[0x93], 40000.0f);
            if (actor[0x92] != 2 && result > 0) {
                if (actor[0x796] == 0)
                    fn_800FAD58(result, actor);
                actor[0x796] = 1;
                *(unsigned int *)(actor + 0xa14) |= 0x40000000;
                *(float *)(actor + 0xac) = 10.0f;
                actor[0x92]++;
            }
            switch (actor[0x93]) {
            case 1: {
                unsigned char *contact = lbl_80216580;
                if (actor[0x94] == 6) {
                    if (*(float *)(actor + 0x2ec) == 0.0f)
                        contact[0x2e] = 11;
                    else
                        contact[0x2e] = 7;
                } else
                    contact[0x2e] = 16;
                fn_800DD9A0(actor, contact);
                break;
            }
            case 0: {
                unsigned char *contact = lbl_80216628;
                if (actor[0x94] == 6) {
                    if (*(float *)(actor + 0x2ec) != 0.0f)
                        contact[0x2e] = 19;
                    else
                        contact[0x2e] = 16;
                } else
                    contact[0x2e] = 16;
                fn_800DD9A0(actor, contact);
                break;
            }
            case 2: {
                /* Keep the source base separate from the aggregate copy address. */
                register unsigned char *table asm("r9") = lbl_802162E0;
                local_contact = *(Contact *)(table + 0x348);
                local_contact.kind = 19;
                local_contact.scale[0] = local_contact.scale[1] = local_contact.scale[2] =
                    local_contact.scale[0] + local_contact.scale[0];
                fn_800DD9A0(actor, &local_contact);
                break;
            }
            }
        }
        /* fall through */
    case 6:
        if (*(unsigned int *)(actor + 0xa14) & 0x40000000) {
            *(float *)(actor + 0xac) -= step;
            if (*(float *)(actor + 0xac) < 0.0f && !(*(unsigned int *)(actor + 0xa14) & 0x20000000)) {
                *(unsigned int *)(actor + 0xa14) |= 0x4000;
                *(unsigned int *)(actor + 0xa14) &= ~0x80000000;
                *(float *)(actor + 0x9d8) = 180.0f;
                if (!(*(unsigned int *)(actor + 0xa14) & 0x10000000)) {
                    if (*(short *)(actor + 0x1050))
                        fn_80129D10(0, 0x40);
                    fn_8003BCFC(actor);
                }
                *(unsigned int *)(actor + 0xa14) |= 0x20000000;
            }
        }
        if (fn_800E36CC(actor)) {
            if (*(unsigned int *)(actor + 0xa14) & 0x40000000) {
                if (!(*(unsigned int *)(actor + 0xa14) & 0x20000000)) {
                    *(unsigned int *)(actor + 0xa14) |= 0x4000;
                    *(unsigned int *)(actor + 0xa14) &= ~0x80000000;
                    *(float *)(actor + 0x9d8) = 180.0f;
                    if (!(*(unsigned int *)(actor + 0xa14) & 0x10000000))
                        fn_8003BCFC(actor);
                }
            }
            *(unsigned int *)(actor + 0xa14) &= ~0xe0000000;
            if (actor[0x94] == 6)
                *(short *)(actor + 0x9d2) = 0;
            *(unsigned int *)(actor + 0x7a8) &= ~0x20;
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80037948(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80129D10(int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *target = lbl_802C6280;
    unsigned int animation;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                         *(float *)(actor + 0x70), step * 0.10471976f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    switch (actor[0x93]) {
    case 0:
        animation = 0x80000002;
        if (actor[0x94] == 6)
            animation = 4;
        fn_800A42C4(actor, animation, 0, 16, 4);
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = 18.0f;
        *(float *)(actor + 0x7f0) = 1.5f;
        *(unsigned int *)(actor + 0x7e8) = 0x80000101;
        if (*(float *)(actor + 0x70) <= 1.5707964f)
            *(unsigned int *)(actor + 0x7e8) |= 0x02000000;
        else
            *(unsigned int *)(actor + 0x7e8) |= 0x01000000;
        if (*(float *)(actor + 0x70) < 1.5707964f)
            *(float *)(actor + 0x70) = 0.0f;
        else
            *(float *)(actor + 0x70) = 3.1415927f;
        if (actor[0x94] == 6)
            fn_80129E1C(actor, 3, 1);
        else
            fn_80129E1C(actor, 8, 1);
        fn_80129E1C(actor, 41, 1);
        actor[0x93]++;
        break;
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x7ec) > 0.0f)
            *(float *)(actor + 0x7ec) += step * 1.4f;
        else
            actor[0x93]++;
        break;
    case 2:
        animation = 0x80000003;
        if (actor[0x94] == 6)
            animation = 5;
        fn_800A42C4(actor, animation, 0, 16, 4);
        actor[0x93]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0x7ec) += step * 0.7f;
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0) {
            fn_80129D10(0, 90);
            fn_800FE8D8(actor, 1, 1, 0, 0);
        }
        break;
    }
}

void fn_80037C24(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F8E6C[], lbl_801F8E70[], lbl_801F8E74[];
    extern const float lbl_801F8E78[], lbl_801F8E7C[], lbl_801F8E80[], lbl_801F8E84[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80129D10(int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE808(void *, float, float);
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    unsigned int animation;

    switch (actor[0x93]) {
    case 0:
        animation = 0x80000002;
        if (actor[0x94] == 6)
            animation = 4;
        fn_800A42C4(actor, animation, 0, 16, 4);
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = lbl_801F8E6C[0];
        *(float *)(actor + 0x7f0) = lbl_801F8E70[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000101;
        if (*(float *)(actor + 0x70) <= lbl_801F8E74[0])
            *(unsigned int *)(actor + 0x7e8) |= 0x02000000;
        else
            *(unsigned int *)(actor + 0x7e8) |= 0x01000000;
        if (*(float *)(actor + 0x70) < lbl_801F8E74[0])
            *(float *)(actor + 0x70) = lbl_801F8E78[0];
        else
            *(float *)(actor + 0x70) = lbl_801F8E7C[0];
        if (actor[0x94] == 6)
            fn_80129E1C(actor, 3, 1);
        else
            fn_80129E1C(actor, 8, 1);
        fn_80129E1C(actor, 0x29, 1);
        actor[0x93]++;
        break;
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x7ec) > lbl_801F8E78[0])
            *(float *)(actor + 0x7ec) += step * lbl_801F8E80[0];
        else
            actor[0x93]++;
        break;
    case 2:
        animation = 0x80000003;
        if (actor[0x94] == 6)
            animation = 5;
        fn_800A42C4(actor, animation, 0, 16, 4);
        actor[0x93]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0x7ec) += step * lbl_801F8E84[0];
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0) {
            fn_80129D10(0, 0x5a);
            fn_800FE8D8(actor, 1, 1, 0, 0);
        }
        break;
    }
    fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
}

void fn_80037E74(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F8E88[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80036EBC(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_80015054(unsigned char *, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8019D630(void);
    int limit = 2;
    int multiplier = 1;

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 10, 0, 16, 0);
        actor[0x830] = 0;
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_80036EBC(actor);
        if (actor[0x94] == 6) {
            if (actor[0x95] != 0 && (*(unsigned int *)(actor + 0xa14) & 0x4000))
                multiplier = 2;
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) limit = 2;
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000) limit = 10;
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x01000000) limit = 5;
            if (*(short *)(actor + 0x9bc) >= limit * multiplier) {
                switch (actor[0x95]) {
                case 0:
                    switch (*(short *)(actor + 0x9be)) {
                    case 0: *(unsigned int *)(actor + 0xa14) |= 0x02000000; break;
                    case 1: *(unsigned int *)(actor + 0xa14) |= 0x01200000; break;
                    case 2:
                        *(unsigned int *)(actor + 0xa14) |= 0x00800000;
                        *(short *)(actor + 0x9be) = -1;
                        break;
                    }
                    break;
                case 1:
                    switch (*(short *)(actor + 0x9be)) {
                    case 0: *(unsigned int *)(actor + 0xa14) |= 0x02200000; break;
                    case 1: *(unsigned int *)(actor + 0xa14) |= 0x01200000; break;
                    case 2: *(unsigned int *)(actor + 0xa14) |= 0x02200000; break;
                    case 3:
                        *(unsigned int *)(actor + 0xa14) |= 0x00400000;
                        *(short *)(actor + 0x9be) = -1;
                        break;
                    }
                    /* fall through */
                default:
                    switch (*(short *)(actor + 0x9be)) {
                    case 0: *(unsigned int *)(actor + 0xa14) |= 0x02200000; break;
                    case 1: *(unsigned int *)(actor + 0xa14) |= 0x00400000; break;
                    case 2: *(unsigned int *)(actor + 0xa14) |= 0x01200000; break;
                    case 3:
                        *(unsigned int *)(actor + 0xa14) |= 0x00400000;
                        *(short *)(actor + 0x9be) = -1;
                        break;
                    }
                    break;
                }
                ++*(short *)(actor + 0x9be);
                fn_800FE8C0(actor, 1, 14);
                return;
            }
        } else {
            limit = 3;
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) limit = 2;
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000) limit = 8;
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x01000000) limit = 5;
            if (*(unsigned int *)(actor + 0xa14) & 0x4000) multiplier = 2;
            if (*(short *)(actor + 0x9bc) >= limit * multiplier) {
                switch (*(short *)(actor + 0x9be)) {
                case 0: *(unsigned int *)(actor + 0xa14) |= 0x02200000; break;
                case 1: *(unsigned int *)(actor + 0xa14) |= 0x01200000; break;
                case 2: *(unsigned int *)(actor + 0xa14) |= 0x02200000; break;
                case 3:
                    *(unsigned int *)(actor + 0xa14) |= 0x00400000;
                    *(short *)(actor + 0x9be) = -1;
                    break;
                }
                ++*(short *)(actor + 0x9be);
                fn_800FE8C0(actor, 1, 14);
                return;
            }
        }
        if (actor[0x94] == 12) fn_80015054(actor, 0);
        if (!(*(unsigned int *)(actor + 0xa14) & 0x4000)) {
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
                *(short *)(actor + 0xfb4) += 150;
            else if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000)
                *(short *)(actor + 0xfb4) += 30;
            else
                *(short *)(actor + 0xfb4) += 60;
            if (*(short *)(actor + 0xfb4) >= multiplier * 300) {
                *(short *)(actor + 0xfb4) = 0;
                if (actor[0x94] == 6) {
                    *(float *)(actor + 0x9d8) = lbl_801F8E88[0];
                    if (actor[0x95] == 0) {
                        switch (*(short *)(actor + 0x9b8)) {
                        case 0: fn_800FE8C0(actor, 1, 7); break;
                        case 1: fn_800FE8C0(actor, 1, 6); break;
                        case 2: fn_800FE8C0(actor, 1, 10); break;
                        }
                        /* Separate completion preserves the distinct action call. */
                        if (++*(short *)(actor + 0x9b8) > 3)
                            *(short *)(actor + 0x9b8) = 0;
                        return;
                    } else {
                        switch (*(short *)(actor + 0x9b8)) {
                        case 0: fn_800FE8C0(actor, 1, 10); break;
                        case 1: *(unsigned int *)(actor + 0xa14) |= 0x02200000; break;
                        case 2: fn_800FE8D8(actor, 1, 10, 0, 1); break;
                        }
                    }
                    if (++*(short *)(actor + 0x9b8) > 3)
                        *(short *)(actor + 0x9b8) = 0;
                    return;
                }
                goto random_sound;
            }
        }
        if (actor[0x94] == 6) {
            fn_80129E1C(actor, 18, 1);
        } else {
        random_sound:
            {
                int choice = fn_8019D630() & 3;
                if (choice == 0) fn_80129E1C(actor, 12, 1);
                else if (choice == 1) fn_80129E1C(actor, 13, 1);
                else if (choice == 2) fn_80129E1C(actor, 14, 1);
                else if (choice == 3) fn_80129E1C(actor, 15, 1);
            }
        }
        ++actor[0x92];
        /* fall through */
    case 1:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_800383A8(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F8E8C[], lbl_801F8E90[], lbl_801F8E94[], lbl_801F8E98[];
    extern const float lbl_801F8E9C[], lbl_801F8EA8[];
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80036EBC(void *);
    extern float fn_8019D6A4(void);
    extern int fn_8019D630(void);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_80015054(unsigned char *, int);
    extern int fn_80129D10(int, int);
    extern float fn_800E9F74(float, int);
    extern void fn_800FE808(void *, float, float);
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);

    switch (actor[0x92]) {
    case 0:
        if ((*(unsigned int *)(actor + 0xb30) & 0xffff0000) == 0x02010000) {
            fn_800FE8C0(actor, 1, 14);
            return;
        }
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_80036EBC(actor);
        if (actor[0x94] == 6 && actor[0x95] != 0) {
            float random = fn_8019D6A4();
            if (random <= lbl_801F8E8C[0])
                fn_800FE8C0(actor, 1, 11);
            else if (random <= lbl_801F8E90[0])
                fn_800FE8C0(actor, 1, 14);
            if (actor[0x90] != 2)
                return;
        }
        fn_800A42C4(actor, 11, 10, 16, 0);
        if (actor[0x94] == 6) {
            fn_80129E1C(actor, 18, 1);
        } else {
            int choice = fn_8019D630() & 3;
            if (choice == 0)
                fn_80129E1C(actor, 12, 1);
            else if (choice == 1)
                fn_80129E1C(actor, 13, 1);
            else if (choice == 2)
                fn_80129E1C(actor, 14, 1);
            else if (choice == 3)
                fn_80129E1C(actor, 15, 1);
        }
        actor[0x830] = 0;
        if (actor[0x94] == 12)
            fn_80015054(actor, 0);
        *(float *)(actor + 0x7ec) = lbl_801F8E94[0];
        *(float *)(actor + 0x7f0) = lbl_801F8E98[0];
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
        if (*(float *)(actor + 0x7ec) <= lbl_801F8E9C[0])
            ++actor[0x92];
        break;
    case 3:
        fn_800A42C4(actor, 0x38, 0x17, 0, 0x14);
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0) {
            fn_80129D10(0, 75);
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
        if (*(float *)(actor + 0xac) <= lbl_801F8E9C[0]) {
            fn_800A42C4(actor, 0x39, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 6:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
    *(float *)(actor + 0x7ec) += step * lbl_801F8EA8[0];
    fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
}

void fn_80038790(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float fn_8019D6A4(void);
    extern int fn_8019D630(void);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern float fn_800E9F74(float, int);
    extern const float lbl_801F8EAC[], lbl_801F8EB0[], lbl_801F8EB4[];
    extern const float lbl_801F8EB8[], lbl_801F8EBC[], lbl_801F8EC8[];
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    float random = fn_8019D6A4();

    switch (actor[0x92]) {
    case 0:
        if (random <= lbl_801F8EAC[0]) {
            if (actor[0x95])
                *(unsigned int *)(actor + 0xa14) |= 0x02000000;
            *(unsigned int *)(actor + 0xa14) |= 0x00200000;
            fn_800FE8C0(actor, 1, 14);
        }
        if (random <= lbl_801F8EB0[0])
            fn_800FE8C0(actor, 1, 10);
        *(float *)(actor + 0x9d8) = lbl_801F8EB4[0];
        return;
    case 1:
        *(float *)(actor + 0x7ec) = step * lbl_801F8EB8[0];
        if (fn_800E36CC(actor)) {
            ++actor[0x92];
            *(float *)(actor + 0x7ec) = step * lbl_801F8EBC[0];
        }
        break;
    case 2:
        if (*(float *)(actor + 0x7ec) <= lbl_801F8EB4[0])
            ++actor[0x92];
        break;
    case 3:
        fn_800A42C4(actor, 0x38, 0x17, 0, 0x14);
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && !actor[0x7e7]) {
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
        if (*(float *)(actor + 0xac) <= lbl_801F8EB4[0]) {
            fn_800A42C4(actor, 0x39, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 6:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
    *(float *)(actor + 0x7ec) += step * lbl_801F8EC8[0];
    fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
}

void fn_80038A74(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E36CC(unsigned char *);
    extern void fn_80036EBC(void *);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8019D630(void);
    extern float fn_800E9F74(float, int);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801F8ECC[], lbl_801F8ED0[], lbl_801F8ED4[], lbl_801F8ED8[];
    extern const float lbl_801F8EDC[], lbl_801F8EE8[], lbl_801F8EEC[], lbl_801F8EF0[], lbl_801F8EF4[];
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 0x45, 0, 4, 1);
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_80036EBC(actor);
        if (*(short *)(actor + 0x9bc) > 1) {
            fn_800FE8C0(actor, 1, 14);
            *(float *)(actor + 0x7ec) = lbl_801F8ECC[0];
            *(float *)(actor + 0x7b4) = lbl_801F8ECC[0];
            return;
        }
        if (*(float *)(actor + 0x68) >= *(float *)(actor + 0x828))
            *(float *)(actor + 0x2ec) = lbl_801F8ED0[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F8ECC[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        *(float *)(actor + 0x7ec) = lbl_801F8ED4[0];
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(float *)(actor + 0x7f0) = lbl_801F8ECC[0];
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7b4) = lbl_801F8ED8[0];
        *(unsigned int *)(actor + 0xa14) |= 0x4000;
        if (actor[0x94] == 6) {
            fn_80129E1C(actor, 0x15, 1);
        } else {
            int choice = fn_8019D630() & 3;
            if (choice == 0)
                fn_80129E1C(actor, 12, 1);
            else if (choice == 1)
                fn_80129E1C(actor, 13, 1);
            else if (choice == 2)
                fn_80129E1C(actor, 14, 1);
            else if (choice == 3)
                fn_80129E1C(actor, 15, 1);
        }
        actor[0x92]++;
        /* fall through */
    case 1:
        *(float *)(actor + 0x7ec) += step * lbl_801F8EDC[0];
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 2:
        fn_800A42C4(actor, 0x46, 0, 4, 1);
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && !actor[0x7e7])
            actor[0x92]++;
        break;
    case 4:
        fn_80129E1C(actor, 0x36, 1);
        *(unsigned int *)(actor + 0x7a8) &= ~0x10;
        fn_800A42C4(actor, 0x38, 0, 4, 1);
        actor[0x92]++;
        /* fall through */
    case 5:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xac) = (float)(fn_8019D630() & 7);
            actor[0x92]++;
        }
        break;
    case 6:
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) = fn_800E9F74(*(float *)(actor + 0xac) - step, 2);
        if (*(float *)(actor + 0xac) <= lbl_801F8ECC[0]) {
            fn_800A42C4(actor, 0x39, 0, 0, 8);
            if (actor[0x94] == 6)
                fn_80129E1C(actor, 0x17, 1);
            actor[0x92]++;
        }
        break;
    case 7:
        if (fn_800E36CC(actor))
            fn_800FE8C0(actor, 1, 0);
        break;
    }
    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * lbl_801F8EE8[0]);
    while (*(float *)(actor + 0x70) >= lbl_801F8ED0[0])
        *(float *)(actor + 0x70) -= lbl_801F8EEC[0];
    while (*(float *)(actor + 0x70) <= lbl_801F8EF0[0])
        *(float *)(actor + 0x70) += lbl_801F8EEC[0];
    *(float *)(actor + 0x7b4) += step * lbl_801F8EF4[0];
    if (*(float *)(actor + 0x7b4) > lbl_801F8ECC[0])
        *(float *)(actor + 0x7b4) = lbl_801F8ECC[0];
    fn_800FE808(actor, *(float *)(actor + 0x7b4) * step, *(float *)(actor + 0x2ec));
}

void fn_80038EC4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F8F68[], lbl_801F8F6C[], lbl_801F8F70[];
    extern const float lbl_801F8F74[], lbl_801F8F78[], lbl_801F8F7C[];
    extern void fn_800A1924(void *, float *, float *, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E9F74(float, int);
    extern void fn_800A1B68(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    unsigned char *target = lbl_802C6280;
    float first[3];
    float second[3];

    switch (actor[0x92]) {
    case 0:
        *(float *)(actor + 0x7dc) = lbl_801F8F68[0];
        first[0] = lbl_801F8F6C[0];
        first[1] = lbl_801F8F70[0];
        first[2] = lbl_801F8F6C[0];
        second[0] = lbl_801F8F74[0];
        second[1] = lbl_801F8F6C[0];
        second[2] = lbl_801F8F78[0];
        fn_800A1924(actor, first, second, 1, 1);
        fn_800A42C4(actor, 0x73, 0, 1, 15);
        *(unsigned int *)(actor + 0x7a8) |= 0x100;
        actor[0x1041] = 0;
        actor[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                               *(float *)(actor + 0x70), lbl_801F8F7C[0]);
        *(float *)(actor + 0x7dc) = fn_800E9F74(*(float *)(actor + 0x7dc) - step, 2);
        *(float *)(actor + 0x9d8) = lbl_801F8F78[0];
        if (*(float *)(actor + 0x7dc) <= lbl_801F8F6C[0]) {
            fn_80036B1C(actor);
            fn_800A1B68(actor);
            *(unsigned int *)(actor + 0x7a8) &= ~0x100;
            fn_800FE8C0(actor, 1, 0);
            actor[0x1041] = 1;
        }
        break;
    }
}

void fn_8003904C(void *actor)
{
}

void fn_80039050(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float func_801B5D1C(float);
    extern void (*lbl_80216960[])(unsigned char *);

    float scaled = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    *(float *)(actor + 0x7b0) += scaled * 0.10000000149011612f;
    while (*(float *)(actor + 0x7b0) >= 3.1415927410125732f)
        *(float *)(actor + 0x7b0) -= 6.2831854820251465f;
    while (*(float *)(actor + 0x7b0) <= -3.1415927410125732f)
        *(float *)(actor + 0x7b0) += 6.2831854820251465f;
    *(float *)(actor + 0x64) += func_801B5D1C(*(float *)(actor + 0x7b0)) * 0.5f * scaled;
    lbl_80216960[actor[0x92]](actor);
    *(float *)(actor + 0x9d8) = 20.0f;
}

void fn_80039164(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801F8F98[], lbl_801F8F9C[], lbl_801F8FA0[], lbl_801F8FA4[], lbl_801F8FA8[];
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    switch (actor[0x93]) {
    case 0:
        fn_800A42C4(actor, 4, 0, 16, 10);
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < lbl_801F8F98[0])
            *(float *)(actor + 0x70) = lbl_801F8F9C[0];
        else
            *(float *)(actor + 0x70) = lbl_801F8FA0[0];
        *(float *)(actor + 0x7ec) = lbl_801F8FA4[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= lbl_801F8F98[0])
            *(unsigned int *)(actor + 0x7e8) |= 0x02000000;
        else
            *(unsigned int *)(actor + 0x7e8) |= 0x01000000;
        if (actor[0x94] == 6)
            fn_80129E1C(actor, 3, 1);
        else
            fn_80129E1C(actor, 8, 1);
        fn_80129E1C(actor, 41, 1);
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(float *)(actor + 0x9d8) = lbl_801F8F9C[0];
        actor[0x93]++;
        /* fall through */
    case 1:
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x7ec) > lbl_801F8F9C[0])
            *(float *)(actor + 0x7ec) += step * lbl_801F8FA8[0];
        else {
            *(unsigned int *)(actor + 0xa14) |= 0x80000;
            *(unsigned int *)(actor + 0x7a8) &= ~0x10;
            fn_800FE8D8(actor, 1, 5, 1, 0);
        }
        break;
    }
}

void fn_8003931C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F8FAC[], lbl_801F8FB0[], lbl_801F8FB4[], lbl_801F8FB8[];
    extern const float lbl_801F8FBC[], lbl_801F8FC0[], lbl_801F8FC4[], lbl_801F8FC8[];
    extern const float lbl_801F8FCC[], lbl_801F8FD0[], lbl_801F8FE8[];
    extern const double lbl_801F8FD8[], lbl_801F8FE0[];
    extern void fn_8003984C(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_8019D6A4(void);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80185454(void);
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    float random;

    fn_8003984C(actor);
    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                         *(float *)(actor + 0x70), step * lbl_801F8FAC[0]);
    while (*(float *)(actor + 0x70) >= lbl_801F8FB0[0])
        *(float *)(actor + 0x70) -= lbl_801F8FB4[0];
    while (*(float *)(actor + 0x70) <= lbl_801F8FB8[0])
        *(float *)(actor + 0x70) += lbl_801F8FB4[0];
    switch (actor[0x93]) {
    case 0:
        fn_800A42C4(actor, 0x80000004, 0, 17, 10);
        if (!(fn_8019D630() & 3) && actor[0x94] == 6)
            fn_80129E1C(actor, 1, 1);
        *(float *)(actor + 0xac) = lbl_801F8FBC[0];
        *(float *)(actor + 0x7ec) = lbl_801F8FC0[0];
        actor[0x93]++;
        break;
    case 1:
        *(float *)(actor + 0x68) +=
            (*(float *)(target + 0x68) + lbl_801F8FC4[0] - *(float *)(actor + 0x68)) /
            lbl_801F8FC8[0] * step;
        *(float *)(actor + 0xac) -= step;
        if (*(float *)(actor + 0xac) < lbl_801F8FC0[0]) {
            random = fn_8019D6A4();
            if (random < lbl_801F8FCC[0])
                fn_800FE8D8(actor, 1, 5, 2, 0);
            else if (random < lbl_801F8FD0[0])
                fn_800FE8D8(actor, 1, 6, 2, 0);
            else if (random <= lbl_801F8FD8[0])
                fn_800FE8D8(actor, 1, 10, 0, 0);
            if (actor[0x95] == 3 && fn_8019D6A4() < lbl_801F8FE0[0]) {
                if (!(*(unsigned int *)(actor + 0xa14) & 0x8000))
                    fn_800FE8C0(actor, 1, 17);
                else if (!fn_80185454())
                    fn_800FE8C0(actor, 1, 19);
            }
            *(float *)(actor + 0x9dc) = lbl_801F8FC0[0];
        }
        fn_800E36CC(actor);
        break;
    }
    *(float *)(actor + 0x7ec) += step * lbl_801F8FE8[0];
}

void fn_800395D4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F8FEC[], lbl_801F8FF0[], lbl_801F8FF4[], lbl_801F8FF8[], lbl_801F8FFC[];
    extern const float lbl_801F9000[], lbl_801F9004[], lbl_801F9008[], lbl_801F900C[], lbl_801F9010[], lbl_801F9014[];
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_8003984C(unsigned char *);
    extern int fn_8019D630(void);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_801208B0(int);
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    float distance;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                         *(float *)(actor + 0x70), step * lbl_801F8FF0[0]);
    while (*(float *)(actor + 0x70) >= lbl_801F8FF4[0])
        *(float *)(actor + 0x70) -= lbl_801F8FF8[0];
    while (*(float *)(actor + 0x70) <= lbl_801F8FFC[0])
        *(float *)(actor + 0x70) += lbl_801F8FF8[0];
    fn_800E36CC(actor);
    fn_8003984C(actor);
    switch (actor[0x93]) {
    case 0:
        *(float *)(actor + 0xac) = lbl_801F9000[0];
        actor[0x93] = (fn_8019D630() & 1) + 1;
        /* fall through */
    case 1:
    case 2:
        if (actor[0x93] == 1)
            *(float *)(actor + 0x68) +=
                (*(float *)(target + 0x68) + lbl_801F9004[0] - *(float *)(actor + 0x68)) /
                lbl_801F9008[0] * step;
        else
            *(float *)(actor + 0x68) +=
                (*(float *)(target + 0x68) - lbl_801F9004[0] - *(float *)(actor + 0x68)) /
                lbl_801F9008[0] * step;
        /* fall through */
    case 3:
        distance = *(float *)(actor + 0x68) - *(float *)(target + 0x68);
        if (distance < lbl_801F8FEC[0])
            distance = -distance;
        *(float *)(actor + 0xac) -= step;
        if (*(float *)(actor + 0xac) <= lbl_801F8FEC[0]) {
            if (fn_8019D630() & 1) {
                /* Both branches store 2 in the original routine. */
                if (actor[0x93] == 1)
                    actor[0x93] = 2;
                else
                    actor[0x93] = 2;
                *(float *)(actor + 0xac) = lbl_801F900C[0];
            } else {
                if (distance < lbl_801F9010[0])
                    fn_800FE8D8(actor, 1, 6, 2, 0);
                else
                    fn_800FE8D8(actor, 1, 10, 0, 0);
                if (*(int *)(actor + 0x800)) {
                    fn_801208B0(*(int *)(actor + 0x800));
                    *(int *)(actor + 0x800) = 0;
                }
                *(unsigned int *)(actor + 0xa14) &= ~0x80000;
            }
        }
        break;
    }
    *(float *)(actor + 0x7ec) += step * lbl_801F9014[0];
}

void fn_8003984C(unsigned char *actor)
{
    typedef struct { unsigned int head[7]; float x, y, z; unsigned int tail[4]; } Contact;
    typedef struct { Contact contact[2]; } Templates;
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern const Templates lbl_801F9018;
    extern const float lbl_801F9088[], lbl_801F908C[], lbl_801F9090[], lbl_801F90A0[];
    extern const double lbl_801F9098[];
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_8003B5FC(float *, int, int, int, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    Vector position;
    Templates templates = lbl_801F9018;
    float scale;

    switch (*(short *)(actor + 0x9ba)) {
    case 0:
        *(float *)(actor + 0x9e0) = lbl_801F9088[0];
        *(float *)(actor + 0x9e4) = lbl_801F908C[0];
        (*(short *)(actor + 0x9ba))++;
        break;
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) {
            *(float *)(actor + 0x9e0) += *(float *)(actor + 0x9e4) * step;
            if (*(float *)(actor + 0x9e0) > lbl_801F9090[0])
                *(float *)(actor + 0x9e0) = lbl_801F9090[0];
        }
        scale = *(float *)(actor + 0x9e0) * lbl_801F9098[0];
        if (scale < lbl_801F9088[0])
            scale = lbl_801F9088[0];
        templates.contact[1].x = templates.contact[1].y = templates.contact[1].z =
            templates.contact[0].x = templates.contact[0].y = templates.contact[0].z =
            templates.contact[0].x * scale;
        fn_800DD9A0(actor, &templates.contact[0]);
        fn_800DD9A0(actor, &templates.contact[1]);
        position = *(Vector *)(actor + 0x19c);
        position.y += lbl_801F90A0[0];
        fn_8003B5FC((float *)&position, (int)(*(float *)(actor + 0x9e0) + lbl_801F9088[0]), 20, 100, 20, 0x248);
        break;
    }
}

void fn_80039A30(unsigned char *actor)
{
    typedef struct { float x, y, z; } Vector;
    typedef struct {
        unsigned int flags;
        Vector position;
        unsigned int words[3];
        Vector scale;
        unsigned int tail[4];
    } Contact;
    typedef struct { Contact contact[3]; } Templates;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const Templates lbl_801F90A4;
    extern void *fn_8003B5FC(float *, int, int, int, int, int);
    extern void *fn_8003B420(float *, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_8003BCFC(unsigned char *);
    extern int fn_80129D10(int, int);
    extern int fn_801208B0(int);
    extern int fn_80005378(int, int, float);
    extern void fn_8019C7CC(void *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    Vector position;
    int landed = 0;
    Templates templates = lbl_801F90A4;
    unsigned int id;
    float scale;

    if (actor[0x92] >= 1 && actor[0x92] <= 5) {
        position = *(Vector *)(actor + 0x19c);
        position.y += 40.0f;
        if (actor[0x94] == 6)
            id = 0x248;
        else if (actor[0x94] == 0xa9)
            id = 0x34d;
        else
            id = 0x2f5;
        if (*(float *)(actor + 0xac) > 3.0f)
            *(float *)(actor + 0xac) = 3.0f;
        if (*(float *)(actor + 0xac) <= 0.0f)
            *(float *)(actor + 0xac) = 0.0f;
        fn_8003B5FC((float *)&position, (int)(*(float *)(actor + 0xac) + 2.0f), 40, 60, 40, id);
    }
    if (actor[0x92] > 1)
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
            *(float *)(actor + 0x70), 0.10471976f);
    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0xa14) |= 0x80100000;
        fn_800A42C4(actor, 0x2d, 0, 16, 10);
        *(float *)(actor + 0x70) = -1.5707964f;
        *(unsigned int *)(actor + 0xa14) |= 0x400;
        *(float *)(actor + 0xa8) = 0.0f;
        *(float *)(actor + 0xac) = 0.0f;
        if (*(unsigned int *)(actor + 0xa14) & 0x200000) {
            *(unsigned int *)(actor + 0xa14) &= ~0x300000;
            actor[0x92] = 2;
        } else {
            actor[0x92]++;
        }
        /* fall through */
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 2:
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(unsigned int *)(actor + 0xa14) &= ~0x100000;
        id = 0x80000002;
        if (actor[0x94] == 6)
            id = 4;
        fn_800A42C4(actor, id, 0, 16, 10);
        actor[0x7e7] = 1;
        if (actor[0x94] == 6 || actor[0x94] == 12)
            *(unsigned int *)(actor + 0x7a8) &= ~0x20;
        if (*(float *)(actor + 0x64) != *(float *)(actor + 0x2d4))
            *(float *)(actor + 0x7ec) = 13.0f;
        else
            *(float *)(actor + 0x7ec) = 16.0f;
        *(float *)(actor + 0xa8) = 3.0f / (*(float *)(actor + 0x7ec) / 0.39999998f);
        if (actor[0x94] == 6)
            fn_80129E1C(actor, 3, 1);
        else
            fn_80129E1C(actor, 8, 1);
        fn_80129E1C(actor, 0x29, 1);
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (actor[0x94] == 6 || actor[0x94] == 12)
            *(unsigned int *)(actor + 0x7a8) |= 0x40;
        actor[0x92]++;
        /* fall through */
    case 3:
        *(float *)(actor + 0xac) += *(float *)(actor + 0xa8) * step;
        if (*(float *)(actor + 0xac) > 1.0f) {
            fn_800DD9A0(actor, &templates.contact[1]);
            fn_800DD9A0(actor, &templates.contact[2]);
        }
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x7ec) > 0.0f)
            *(float *)(actor + 0x7ec) += step * 1.4f;
        else
            actor[0x92]++;
        break;
    case 4:
        *(unsigned int *)(actor + 0x7a8) &= ~0x10;
        fn_800A42C4(actor, 0x35, 0, 16, 10);
        if (actor[0x94] == 6)
            fn_80129E1C(actor, 16, 1);
        else
            fn_80129E1C(actor, 9, 1);
        *(unsigned int *)(actor + 0xa14) &= ~0x80000000;
        *(float *)(actor + 0x9d8) = 60.0f;
        if (!(*(unsigned int *)(actor + 0xa14) & 0x10000000)) {
            fn_8003BCFC(actor);
            fn_80129D10(0, 0x40);
        }
        actor[0x92]++;
        break;
    case 5:
        fn_800E36CC(actor);
        if (actor[0x94] == 6 || actor[0x94] == 12) {
            if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0)
                landed = 1;
        } else {
            if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4))
                landed = 1;
        }
        if (landed) {
            if (actor[0x94] == 6 || actor[0x94] == 12)
                *(unsigned int *)(actor + 0x7a8) &= ~0x40;
            actor[0x92]++;
            if (*(int *)(actor + 0x800)) {
                fn_801208B0(*(int *)(actor + 0x800));
                *(int *)(actor + 0x800) = 0;
            }
        } else {
            *(float *)(actor + 0x7ec) -= step * 1.8f;
        }
        break;
    case 6:
        fn_800A42C4(actor, 0x36, 0, 16, 2);
        fn_80005378(2, 120, 5.0f);
        *(float *)(actor + 0xac) = 120.0f;
        fn_8019C7CC(*(void **)(actor + 0x1060));
        fn_80129D10(0, 150);
        fn_80129D10(0, 151);
        fn_80129E1C(actor, 0x3b, 1);
        *(float *)(actor + 0xa8) = 0.125f;
        *(float *)(actor + 0xb0) = 1.0f;
        actor[0x92]++;
        /* fall through */
    case 7:
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) {
            *(float *)(actor + 0xb0) += *(float *)(actor + 0xa8) * step;
            if (*(float *)(actor + 0xb0) > 4.0f)
                *(float *)(actor + 0xb0) = 4.0f;
        }
        if (actor[0x94] == 6)
            id = 0x248;
        else if (actor[0x94] == 0xa9)
            id = 0x34d;
        else
            id = 0x2f5;
        position = *(Vector *)(actor + 0x184);
        position.z += 120.0f;
        fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
            &position, actor + 0x6c, 0, &position, 0, 0);
        scale = *(float *)(actor + 0xb0) * 0.7;
        if (scale < 1.0f)
            scale = 1.0f;
        templates.contact[0].scale.x = templates.contact[0].scale.y = templates.contact[0].scale.z =
            templates.contact[0].scale.x * scale;
        templates.contact[0].position = position;
        templates.contact[0].position.y += 40.0f;
        fn_800DD9A0(actor, &templates.contact[0]);
        templates.contact[0].position.y -= 80.0f;
        fn_800DD9A0(actor, &templates.contact[0]);
        fn_8003B5FC((float *)&position, (int)(*(float *)(actor + 0xb0) + 3.0f),
            (short)(int)(*(float *)(actor + 0xb0) * 30.0f),
            (short)(int)(*(float *)(actor + 0xb0) * 0.5f * 50.0f),
            (short)(int)(*(float *)(actor + 0xb0) * 30.0f), id);
        position = *(Vector *)(actor + 0x184);
        position.z -= 120.0f;
        fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
            &position, actor + 0x6c, 0, &position, 0, 0);
        templates.contact[0].position = position;
        templates.contact[0].position.y += 40.0f;
        fn_800DD9A0(actor, &templates.contact[0]);
        templates.contact[0].position.y -= 80.0f;
        fn_800DD9A0(actor, &templates.contact[0]);
        fn_8003B5FC((float *)&position, (int)(*(float *)(actor + 0xb0) + 3.0f),
            (short)(int)(*(float *)(actor + 0xb0) * 30.0f),
            (short)(int)(*(float *)(actor + 0xb0) * 0.5f * 50.0f),
            (short)(int)(*(float *)(actor + 0xb0) * 30.0f), id);
        fn_8003B420((float *)(actor + 0x19c), id);
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) -= step;
        if (*(float *)(actor + 0xac) < 0.0f) {
            *(float *)(actor + 0x9d8) = 0.0f;
            if (actor[0x94] == 0xa9)
                fn_800FE8C0(actor, 1, 25);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_8003A370(unsigned char *actor)
{
    typedef struct { float x, y, z; } Vector;
    typedef struct {
        unsigned int flags;
        Vector position;
        unsigned char pad[0x1e];
        unsigned char kind;
        unsigned char tail[9];
    } Contact;
    typedef struct { Contact contact[2]; } Templates;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_80216820[], lbl_80216838[];
    extern const Templates lbl_801F91A8;
    extern const float lbl_801F9218[], lbl_801F921C[], lbl_801F9220[], lbl_801F9224[];
    extern const float lbl_801F9228[], lbl_801F922C[], lbl_801F9230[], lbl_801F9234[];
    extern const float lbl_801F9238[], lbl_801F923C[], lbl_801F9240[], lbl_801F9244[];
    extern const float lbl_801F9248[], lbl_801F924C[], lbl_801F9250[], lbl_801F9254[];
    extern const float lbl_801F9258[], lbl_801F925C[], lbl_801F9260[], lbl_801F9264[];
    extern const float lbl_801F9268[], lbl_801F926C[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_8003B5FC(float *, int, int, int, int, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern void *fn_800C503C(int, int, void *, int);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE664(void *, unsigned char *);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129D10(int, int);
    extern void fn_8003BCFC(unsigned char *);
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    unsigned char *target = lbl_802C6280;
    Vector offset;
    Vector position;
    Templates templates = lbl_801F91A8;
    float scale = lbl_801F9218[0];
    unsigned char *effect;
    int distance;

    if (actor[0x94] == 12)
        scale = lbl_801F921C[0];
    switch (actor[0x92]) {
    case 0:
        *(short *)(actor + 0xfb4) = 0;
        if (actor[0x94] == 6) {
            fn_800A42C4(actor, 0x36, 0, 16, 10);
            if (actor[0x94] == 6)
                fn_80129E1C(actor, 4, 1);
            *(unsigned int *)(actor + 0xa14) |= 0x400;
            *(float *)(actor + 0xac) = lbl_801F9220[0];
            if ((*(unsigned int *)(actor + 0xa14) |= 0x80100000) & 0x200000) {
                *(unsigned int *)(actor + 0xa14) &= ~0x300000;
                actor[0x92] = 2;
            } else {
                actor[0x92]++;
            }
        } else {
            actor[0x92] = 2;
            *(unsigned int *)(actor + 0xa14) |= 0x80000000;
            break;
        }
        /* fall through */
    case 1:
        position = *(Vector *)(actor + 0x19c);
        position.y += lbl_801F9224[0];
        fn_8003B5FC((float *)&position, 2, 40, 60, 40, 0x248);
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) -= step;
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
            *(float *)(actor + 0x70), lbl_801F9228[0]);
        if (*(float *)(actor + 0xac) < lbl_801F922C[0]) {
            actor[0x92]++;
            effect = fn_800C503C(0x115, 1, *(void **)(actor + 0x84), 0);
            if (effect)
                *(float *)(effect + 0x98) = lbl_801F9230[0];
        }
        break;
    case 2:
        fn_800A42C4(actor, 2, 0, 5, 10);
        offset.x = lbl_801F922C[0];
        offset.y = lbl_801F9234[0];
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
            *(float *)(actor + 0x70), lbl_801F9228[0]);
        *(float *)(actor + 0x270) = scale * lbl_801F9238[0];
        *(unsigned int *)(actor + 0xa14) &= ~0x100000;
        while (*(float *)(actor + 0x70) >= lbl_801F923C[0])
            *(float *)(actor + 0x70) -= lbl_801F9240[0];
        while (*(float *)(actor + 0x70) <= lbl_801F9244[0])
            *(float *)(actor + 0x70) += lbl_801F9240[0];
        if (*(float *)(actor + 0x70) > lbl_801F9248[0])
            offset.z = lbl_801F924C[0];
        else
            offset.z = lbl_801F9250[0];
        fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
            actor + 0x60, actor + 0x6c, &offset, &offset, 0, 0);
        effect = fn_800C513C(0x124, 1, (float *)&offset);
        if (effect) {
            *(float *)(effect + 0xc4) = lbl_801F9254[0];
            if (*(float *)(actor + 0x70) > lbl_801F9248[0])
                *(unsigned int *)(effect + 0xd0) |= 4;
            *(float *)(effect + 0x98) = lbl_801F9230[0];
        }
        actor[0x92]++;
        /* fall through */
    case 3:
        distance = (int)(*(float *)(actor + 0x68) - *(float *)(target + 0x68));
        fn_800E36CC(actor);
        distance = __builtin_abs(distance);
        *(float *)(actor + 0x270) -= step * lbl_801F9258[0] * scale;
        fn_800FE808(actor, *(float *)(actor + 0x270) * step, *(float *)(actor + 0x70));
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
            *(float *)(actor + 0x70), lbl_801F925C[0]);
        if (distance < 100 || *(float *)(actor + 0x270) < scale + scale)
            actor[0x92]++;
        break;
    case 4:
        fn_800A42C4(actor, 1, 0, 0, 10);
        *(float *)(actor + 0xac) = lbl_801F9260[0];
        actor[0x92]++;
        /* fall through */
    case 5:
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) -= step;
        if (*(float *)(actor + 0xac) < lbl_801F922C[0]) {
            actor[0x92]++;
            if (actor[0x94] == 6)
                fn_80129E1C(actor, 9, 1);
            else
                fn_80129E1C(actor, 11, 1);
            fn_80129E1C(actor, 0x2d, 1);
        }
        break;
    case 6:
        if (actor[0x94] == 6)
            fn_800FE664(actor, lbl_80216838);
        else
            fn_800A42C4(actor, lbl_80216820[0x1a], 0, 0, lbl_80216820[0x1b]);
        *(float *)(actor + 0xac) = lbl_801F9264[0];
        actor[0x796] = 0;
        *(float *)(actor + 0x270) = lbl_801F9260[0];
        actor[0x92]++;
        /* fall through */
    case 7: {
        int hit = fn_800FE6DC(actor, lbl_80216838, actor[0x796]);
        /* Retain the contact pointer across the state-result test. */
        register Contact *contact asm("r30") = &templates.contact[1];
        if (hit) {
            if (actor[0x94] == 6) {
                if (*(float *)(actor + 0x70) < lbl_801F9248[0])
                    contact->kind = 11;
                else
                    contact->kind = 7;
            } else {
                contact->kind = 11;
            }
            fn_800DD9A0(actor, contact);
            position = *(Vector *)(actor + 0x60);
            if (*(float *)(actor + 0x70) > lbl_801F9248[0])
                position.z -= lbl_801F9220[0];
            else
                position.z += lbl_801F9220[0];
            fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
                &position, actor + 0x6c, 0, &position, 0, 0);
            templates.contact[0].position = position;
            templates.contact[0].position.y += lbl_801F9268[0];
            fn_800DD9A0(actor, &templates.contact[0]);
        }
        if (*(short *)(actor + 0xd4) < 18)
            fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x270) * step, *(float *)(actor + 0x70));
        *(float *)(actor + 0xac) -= step;
        if (*(float *)(actor + 0xac) < lbl_801F922C[0]) {
            *(unsigned int *)(actor + 0xa14) &= ~0x80000000;
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
    }
    if (actor[0x93] == 0 && !(*(unsigned int *)(actor + 0xa14) & 0x10000000) &&
        actor[0x92] > 2) {
        if ((*(float *)(actor + 0x70) < lbl_801F9248[0] &&
             *(float *)(target + 0x68) < *(float *)(actor + 0x68)) ||
            (*(float *)(actor + 0x70) > lbl_801F9248[0] &&
             *(float *)(target + 0x68) > *(float *)(actor + 0x68))) {
            if (actor[0x1041] == 1) {
                *(unsigned int *)(actor + 0xa14) |= 0x4000;
                *(float *)(actor + 0x9d8) = lbl_801F926C[0];
                if (*(short *)(actor + 0x1050))
                    fn_80129D10(0, 0x40);
                *(unsigned int *)(actor + 0xa14) &= ~0x80000000;
                fn_8003BCFC(actor);
                *(unsigned int *)(actor + 0x7a8) &= ~0x10;
            }
        }
    }
}

void fn_8003AB88(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802166D0[];
    extern const float lbl_801F9270[], lbl_801F9274[], lbl_801F9278[], lbl_801F927C[];
    extern const float lbl_801F9280[], lbl_801F9284[], lbl_801F9288[], lbl_801F928C[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800FE808(void *, float, float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    int landed = 0;
    unsigned char *effect;
    unsigned char *table;
    unsigned int action;

    switch (actor[0x92]) {
    case 0:
        if (actor[0x94] == 6)
            action = 4;
        else if (actor[0x94] == 7)
            action = 4;
        else
            action = 0x80000002;
        fn_800A42C4(actor, action, 0, 16, 10);
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < lbl_801F9270[0])
            *(float *)(actor + 0x70) = lbl_801F9274[0];
        else
            *(float *)(actor + 0x70) = lbl_801F9278[0];
        *(float *)(actor + 0x7ec) = lbl_801F927C[0];
        *(unsigned int *)(actor + 0x7a8) &= ~0x20;
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= lbl_801F9270[0]) {
            *(unsigned int *)(actor + 0x7e8) = 0x82000100;
            *(float *)(actor + 0x2ec) = lbl_801F9274[0];
        } else {
            *(unsigned int *)(actor + 0x7e8) = 0x81000100;
            *(float *)(actor + 0x2ec) = lbl_801F9278[0];
        }
        if (actor[0x94] == 6)
            fn_80129E1C(actor, 3, 1);
        else
            fn_80129E1C(actor, 10, 1);
        fn_80129E1C(actor, 0x29, 1);
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        if (actor[0x94] == 6 || actor[0x94] == 12)
            *(unsigned int *)(actor + 0x7a8) |= 0x40;
        actor[0x92]++;
        break;
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x7ec) > lbl_801F9274[0]) {
            *(float *)(actor + 0x7ec) += step * lbl_801F9280[0];
        } else {
            actor[0x92]++;
            *(float *)(actor + 0x7ec) += step * lbl_801F9280[0];
        }
        break;
    case 2:
        fn_800A42C4(actor, 0x28, 0, 0, 10);
        *(unsigned int *)(actor + 0x7a8) &= ~0x10;
        *(float *)(actor + 0x270) = lbl_801F9284[0];
        effect = fn_800C503C(0x124, 1, *(void **)(actor + 0x84), 0);
        if (effect) {
            *(float *)(effect + 0xc4) = lbl_801F9288[0];
            if (*(float *)(actor + 0x70) > lbl_801F9270[0])
                *(unsigned int *)(effect + 0xd0) |= 4;
            *(float *)(effect + 0x74) = lbl_801F9270[0];
            *(float *)(effect + 0x98) = lbl_801F928C[0];
        }
        if (actor[0x94] == 6)
            fn_80129E1C(actor, 0x18, 1);
        else
            fn_80129E1C(actor, 7, 1);
        fn_80129E1C(actor, 0x37, 1);
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x270) * step, *(float *)(actor + 0x70));
        table = lbl_802166D0;
        if (actor[0x94] == 6) {
            if (*(float *)(actor + 0x70) <= lbl_801F9274[0])
                table[0x2e] = 0x13;
            else
                table[0x2e] = 0x10;
        } else {
            table[0x2e] = 0x13;
        }
        fn_800DD9A0(actor, table);
        if (actor[0x94] == 6 || actor[0x94] == 12) {
            if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
                actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F9274[0])
                landed = 1;
        } else {
            if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4))
                landed = 1;
        }
        if (landed) {
            if (actor[0x94] == 6 || actor[0x94] == 12)
                *(unsigned int *)(actor + 0x7a8) &= ~0x40;
            fn_800FE8C0(actor, 1, 0);
        } else {
            *(float *)(actor + 0x7ec) += step * lbl_801F9280[0];
        }
        break;
    }
}

void fn_8003AF60(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_8019D6A4(void);
    extern int fn_8019D630(void);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern const float lbl_801F9290[], lbl_801F9294[], lbl_801F9298[], lbl_801F929C[];
    extern const float lbl_801F92A0[], lbl_801F92A4[], lbl_801F92A8[], lbl_801F92AC[];
    extern const float lbl_801F92B0[], lbl_801F92B4[], lbl_801F92B8[];
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    unsigned char *target = lbl_802C6280;
    float random = fn_8019D6A4();
    unsigned int action;
    unsigned char choice;

    switch (actor[0x92]) {
    case 0:
        if (*(short *)(actor + 0x9bc) > 2) {
            if (random < lbl_801F9290[0])
                *(unsigned int *)(actor + 0xa14) |= 0x02200000;
            else if (random < lbl_801F9294[0])
                *(unsigned int *)(actor + 0xa14) |= 0x01200000;
            else if (random < lbl_801F9298[0])
                *(unsigned int *)(actor + 0xa14) |= 0x00800000;
            else if (random <= lbl_801F929C[0])
                *(unsigned int *)(actor + 0xa14) |= 0x00400000;
            fn_800FE8C0(actor, 1, 14);
            break;
        }
        *(short *)(actor + 0xfb4) += 100;
        if (*(short *)(actor + 0xfb4) >= 400) {
            fn_800FE8C0(actor, 1, 7);
            break;
        }
        if (*(short *)(actor + 0xfb4) >= 200) {
            fn_800FE8C0(actor, 1, 2);
            break;
        }
        *(float *)(actor + 0xa4) = lbl_801F92A0[0];
        action = 0x80000007;
        if (actor[0x94] == 6)
            action = 0x80000003;
        fn_800A42C4(actor, action, 0, 0, 2);
        if (actor[0x94] == 6) {
            choice = (unsigned int)fn_8019D630() % 3;
            if (choice == 0)
                fn_80129E1C(actor, 30, 1);
        } else if ((fn_8019D630() & 3) == 0) {
            choice = (unsigned int)fn_8019D630() % 3;
            if (choice == 0)
                fn_80129E1C(actor, 16, 1);
            else if (choice == 1)
                fn_80129E1C(actor, 17, 1);
            else if (choice == 2)
                fn_80129E1C(actor, 18, 1);
        }
        *(unsigned int *)(actor + 0x7a8) |= 0x20;
        *(float *)(actor + 0xac) = lbl_801F92A4[0];
        actor[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x7ec) = step * lbl_801F92A8[0];
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                             *(float *)(actor + 0x70), step * lbl_801F92AC[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F92B0[0])
            *(float *)(actor + 0x70) -= lbl_801F92B4[0];
        while (*(float *)(actor + 0x70) <= lbl_801F92B8[0])
            *(float *)(actor + 0x70) += lbl_801F92B4[0];
        *(float *)(actor + 0xac) -= step;
        if (*(float *)(actor + 0xac) < lbl_801F92A0[0]) {
            if (*(unsigned int *)(actor + 0xa14) & 0x80000) {
                fn_800FE8D8(actor, 1, 5, 1, 0);
                *(short *)(actor + 0x9ba) = 0;
            } else {
                *(unsigned int *)(actor + 0x7a8) &= ~0x20;
                fn_800FE8C0(actor, 1, 0);
            }
        }
        break;
    }
}

void fn_8003B2D8(void *object, int id)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CAC0(void *);
    extern void *fn_800C503C(int, int, void *, int);
    typedef struct { unsigned char pad[0x8b4]; void *effects[32]; } Actor;
    Actor *actor = object;
    typedef struct { short values[10]; } BoneTable;
    extern const BoneTable lbl_801F92C0;
    BoneTable bones = lbl_801F92C0;
    signed char i = 0;
    int count = 10;

    if (*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000)
        return;
    do {
        unsigned char *effect;
        if (actor->effects[i])
            fn_8019CAC0(actor->effects[i]);
        effect = fn_800C503C(id, 4, *(void **)((unsigned char *)actor + 0x84), bones.values[i]);
        actor->effects[i] = effect;
        if (effect) {
            if (bones.values[i] == 4) {
                *(float *)(effect + 0x40) = 0.0f;
                *(float *)(effect + 0x44) = 20.0f;
                *(float *)(effect + 0x48) = 0.0f;
                *(float *)(effect + 0x98) = *(float *)((unsigned char *)actor + 0x80) * 2.8f;
            } else if (bones.values[i] == 1) {
                *(float *)(effect + 0x98) = *(float *)((unsigned char *)actor + 0x80) * 2.8f;
            } else {
                *(float *)(effect + 0x98) = *(float *)((unsigned char *)actor + 0x80) * 1.8f;
            }
        }
    } while (++i < count);
}

void *fn_8003B420(float *position, int id)
{
    extern int fn_8019D630(void);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    float offset[3];
    unsigned char *effect;

    offset[0] = position[0] + (float)(((signed char)fn_8019D630() * 2) % 400);
    offset[1] = position[1];
    offset[2] = position[2] + (float)(((signed char)fn_8019D630() * 2) % 400);
    effect = fn_800C513C(id + 0x8000, 0, offset);
    if (effect) {
        fn_800C52FC(effect, 0x8000, 0xf0, 0x10, 0.96f, 0, 5.0f, 0.0f, 0.0f);
        *(unsigned int *)(effect + 0x10c) = 0x02000007;
        *(unsigned int *)(effect + 0xd0) |= 0x80;
        *(float *)(effect + 0x74) = 1.5707963705062866f;
        *(float *)(effect + 0x78) = (float)((fn_8019D630() * 2) % 360) * 3.1415927410125732f / 180.0f;
        if (fn_8019D630() & 1)
            *(unsigned int *)(effect + 0xd0) |= 4;
        return effect;
    }
    return 0;
}

void *fn_8003B5FC(float *position, int scale, int x_range, int y_range, int z_range, int id)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8019D630(void);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    unsigned char *effect;

    if (*(unsigned int *)(lbl_803381B0 + 0xb4) %
        (unsigned int)(1.0f / *(float *)(lbl_803381B0 + 0x52478)) == 0) {
        position[0] += (float)((signed char)fn_8019D630() % x_range);
        position[1] += (float)((signed char)fn_8019D630() % y_range);
        position[2] += (float)((signed char)fn_8019D630() % z_range);
        effect = fn_800C513C(id + 0x8000, 0, position);
        if (effect) {
            fn_800C52FC(effect, 0x8000, 0xf0, 0x10, 0.96f, 0, (float)(fn_8019D630() % scale + 1), 0.0f, 0.0f);
            *(unsigned int *)(effect + 0x10c) = 0x02000007;
            *(float *)(effect + 0x78) = (float)((fn_8019D630() * 2) % 360) * 3.1415927410125732f / 180.0f;
            *(float *)(effect + 0x7c) = (float)((fn_8019D630() * 2) % 360) * 3.1415927410125732f / 180.0f;
            if (fn_8019D630() & 1)
                *(unsigned int *)(effect + 0xd0) |= 4;
            return effect;
        }
    }
    return 0;
}

void fn_8003B8C0(unsigned char *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8003BCFC(unsigned char *);
    extern int fn_80129D10(int, int);
    extern int fn_8019D630(void);
    extern void fn_800FE8D8(void *, int, int, int, int);

    if (*(unsigned int *)(actor + 0xa14) & 0x100000) {
        fn_800FE8C0(actor, 1, 14);
        *(unsigned int *)(actor + 0xa14) &= ~0x100000;
    } else {
        switch (actor[0x92]) {
        case 0:
            fn_800A42C4(actor, 0x47, 0, 0, 0);
            if (!(*(unsigned int *)(actor + 0xa14) & 0x10000000)) {
                fn_8003BCFC(actor);
            }
            fn_80129D10(0, 0x40);
            *(float *)(actor + 0x9d8) = 120.0f;
            actor[0x92]++;
            /* fall through */
        case 1:
            if (fn_800E36CC(actor)) {
                fn_800FE8D8(actor, 1, 2, 3, fn_8019D630() & 1);
            }
            break;
        }
    }
}

void fn_8003B9A4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E93E8(float, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    unsigned char *other = lbl_802C6280;
    float delta;

    switch (actor[0x92]) {
    case 0:
        if (*(float *)(other + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = 0.0f;
        else
            *(float *)(actor + 0x2ec) = 3.1415927410125732f;
        actor[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        delta = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * 0.15707963705062866f);
        *(float *)(actor + 0x70) += delta;
        while (*(float *)(actor + 0x70) >= 3.1415927410125732f)
            *(float *)(actor + 0x70) -= 6.2831854820251465f;
        while (*(float *)(actor + 0x70) <= -3.1415927410125732f)
            *(float *)(actor + 0x70) += 6.2831854820251465f;
        if (delta <= 0.0f)
            actor[0x92]++;
        *(float *)(actor + 0x7b0) = *(float *)(actor + 0x64);
        break;
    case 2:
        actor[0x92]++;
        /* fall through */
    case 3:
        actor[0x92]++;
        if ((*(unsigned int *)(actor + 0x2fc) & 0xff000000) != 0x7f000000)
            fn_800FE8C0(actor, 1, 0);
        break;
    case 4:
        fn_800A42C4(actor, 4, 0, 0x80000000, 4);
        if (actor[0x94] == 6 || actor[0x94] == 12)
            *(unsigned int *)(actor + 0x7a8) |= 0x40;
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < 1.5707963705062866f)
            *(float *)(actor + 0x70) = 0.0f;
        else
            *(float *)(actor + 0x70) = 3.1415927410125732f;
        *(float *)(actor + 0x7ec) = 6.299999713897705f;
        *(float *)(actor + 0x7f0) = 0.0f;
        *(unsigned int *)(actor + 0x7e8) = 0x80000000;
        if (*(float *)(actor + 0x70) <= 1.5707963705062866f)
            *(unsigned int *)(actor + 0x7e8) = 0x82000000;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000000;
        actor[0x92]++;
        break;
    case 5:
        if (*(float *)(actor + 0x7ec) <= step * 5.0f) {
            fn_800A42C4(actor, 5, 0, 0, 2);
            actor[0x92] = 6;
        }
        /* fall through */
    case 6:
        do {
            fn_800E36CC(actor);
            *(float *)(actor + 0x7ec) += step *
                (*(float *)(actor + 0x7ec) > 0.0f ? 1.4f : 0.7f);
        } while (0);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0)
            fn_800FE8C0(actor, 1, 0);
        break;
    }
    if (*(float *)(actor + 0x7b0) - 70.0f >= *(float *)(actor + 0x64))
        *(unsigned int *)(actor + 0x7a8) &= ~0x40;
}

void fn_8003BCFC(unsigned char *actor)
{
    extern void fn_8019CAC0(void *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    typedef struct { float x, y, z; } Vector;
    typedef struct {
        unsigned char pad0[0x830];
        unsigned char flag830;
        unsigned char pad831[0x8b4 - 0x831];
        unsigned char *effects[32];
        unsigned char pad934[0x1041 - 0x934];
        unsigned char flag1041;
        unsigned char pad1042[0x1050 - 0x1042];
        unsigned short timer;
    } Actor;
    Actor *owner = (Actor *)actor;
    unsigned int i;
    Vector vector;
    float matrix[12];
    Vector copy;

    for (i = 0; i < 32; ++i) {
        unsigned char *effect = owner->effects[i];
        if (effect) {
            if ((unsigned int)(*(unsigned short *)(effect + 0x224) - 0x11e) > 1) {
                fn_8019CAC0(effect);
                owner->effects[i] = 0;
            } else {
                *(unsigned short *)(effect + 0xd4) = 30;
                effect[0xa4] = 2;
                *(float *)(effect + 0xb4) = 255.0f;
                owner->effects[i] = 0;
                vector.x = *(float *)(actor + 0x70) - (float)(i & 7) * 0.7853981852531433f;
                vector.y = 0.0f;
                vector.z = 0.0f;
                while (vector.x >= 3.1415927410125732f)
                    vector.x -= 6.2831854820251465f;
                while (vector.x <= -3.1415927410125732f)
                    vector.x += 6.2831854820251465f;
                copy = vector;
                fn_800F89C4(matrix, &copy);
                vector.x = 0.0f;
                vector.y = 0.0f;
                vector.z = 20.0f;
                fn_801C8A50(matrix, (float *)&vector, (float *)(effect + 0x58));
                *(float *)(effect + 0x68) = -(*(float *)(effect + 0x5c) / 20.0f);
                *(float *)(effect + 0x6c) = -(*(float *)(effect + 0x60) / 20.0f);
                *(float *)(effect + 0x98) *= 0.8f;
                *(float *)(effect + 0x9c) = 0.02f;
            }
        }
    }
    owner->timer = 0;
    owner->flag830 = 0;
    owner->flag1041 = 0;
}

void fn_8003BF24(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_802166D0[];
    extern const float lbl_801F93C0[], lbl_801F93C4[], lbl_801F93C8[], lbl_801F93CC[];
    extern const float lbl_801F93D0[], lbl_801F93D4[], lbl_801F93D8[], lbl_801F93DC[], lbl_801F93E0[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800FE808(void *, float, float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    unsigned char *target = lbl_802C6280;
    int landed = 0;
    unsigned char *effect;
    unsigned char *table;

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 6, 0, 16, 6);
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = lbl_801F93C0[0];
        *(float *)(actor + 0x7f0) = lbl_801F93C4[0];
        *(unsigned int *)(actor + 0x7a8) &= ~0x20;
        *(unsigned int *)(actor + 0x7e8) = 0x80000101;
        if (*(float *)(actor + 0x70) <= lbl_801F93C8[0])
            *(unsigned int *)(actor + 0x7e8) = 0x81000101;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x82000101;
        if (*(float *)(actor + 0x68) < *(float *)(target + 0x68))
            *(float *)(actor + 0x70) = lbl_801F93CC[0];
        else
            *(float *)(actor + 0x70) = lbl_801F93D0[0];
        if (actor[0x94] == 6)
            fn_80129E1C(actor, 3, 1);
        else if (actor[0x94] == 0xa9 || actor[0x94] == 4)
            fn_80129E1C(actor, 10, 1);
        else
            fn_80129E1C(actor, 8, 1);
        fn_80129E1C(actor, 0x29, 1);
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        if (actor[0x94] == 6 || actor[0x94] == 12)
            *(unsigned int *)(actor + 0x7a8) |= 0x40;
        actor[0x92]++;
        break;
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x7ec) > lbl_801F93CC[0])
            *(float *)(actor + 0x7ec) += step * lbl_801F93D4[0];
        else
            actor[0x92]++;
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        break;
    case 2:
        if (actor[0x94] != 6 || actor[0x95] == 0)
            actor[0x93] = 0;
        if (actor[0x93]) {
            *(unsigned int *)(actor + 0xa14) |= 0x80000;
            *(unsigned int *)(actor + 0x7a8) &= ~0x10;
            fn_800FE8D8(actor, 1, 5, 1, 0);
            break;
        }
        fn_800A42C4(actor, 0x28, 0, 0, 2);
        *(unsigned int *)(actor + 0x7a8) &= ~0x10;
        *(float *)(actor + 0x270) = lbl_801F93D8[0];
        effect = fn_800C503C(0x124, 1, *(void **)(actor + 0x84), 0);
        if (effect) {
            *(float *)(effect + 0xc4) = lbl_801F93DC[0];
            if (*(float *)(actor + 0x70) > lbl_801F93C8[0])
                *(unsigned int *)(effect + 0xd0) |= 4;
            *(float *)(effect + 0x74) = lbl_801F93C8[0];
            *(float *)(effect + 0x98) = lbl_801F93E0[0];
        }
        if (actor[0x94] == 6)
            fn_80129E1C(actor, 0x1e, 1);
        else if (actor[0x94] == 12)
            fn_80129E1C(actor, 7, 1);
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x270) * step, *(float *)(actor + 0x70));
        table = lbl_802166D0;
        if (actor[0x94] != 4) {
            if (*(float *)(actor + 0x70) <= lbl_801F93CC[0])
                table[0x2e] = 0x13;
            else
                table[0x2e] = 0x10;
        } else {
            table[0x2e] = 0x13;
        }
        fn_800DD9A0(actor, table);
        if (actor[0x94] == 6 || actor[0x94] == 12) {
            if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
                actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F93CC[0])
                landed = 1;
        } else {
            if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4))
                landed = 1;
        }
        if (landed) {
            if (actor[0x94] == 6 || actor[0x94] == 12)
                *(unsigned int *)(actor + 0x7a8) &= ~0x40;
            if (actor[0x94] == 4)
                fn_800FE8C0(actor, 1, 1);
            else if (actor[0x94] == 0xa9)
                fn_800FE8C0(actor, 1, 0x19);
            else
                fn_800FE8C0(actor, 1, 0);
        } else {
            *(float *)(actor + 0x7ec) += step * lbl_801F93D4[0];
        }
        break;
    }
}

void fn_8003C398(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_802162E0[];
    extern const float lbl_801F93E4[], lbl_801F93E8[], lbl_801F93EC[], lbl_801F93F0[];
    extern const float lbl_801F93F4[], lbl_801F93F8[], lbl_801F93FC[], lbl_801F9400[];
    extern const float lbl_801F9404[], lbl_801F9408[];
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E93E8(float, float, float);
    extern float fn_80032E68(void *);
    extern void fn_800FE808(void *, float, float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    typedef struct {
        unsigned char pad[0x1c];
        float x, y, z;
        unsigned char pad28[6];
        unsigned char kind;
        unsigned char pad2f[9];
    } Settings;
    unsigned char *settings_source;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    unsigned char *target = lbl_802C6280;
    unsigned char *effect;
    Settings settings;
    Settings *setting;

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 6, 0, 16, 6);
        actor[0x7e7] = 1;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(unsigned int *)(actor + 0x7a8) &= ~1;
        *(float *)(actor + 0x7f0) = *(float *)(actor + 0x7ec) = lbl_801F93E4[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000101;
        if (*(float *)(actor + 0x70) <= lbl_801F93E8[0])
            *(unsigned int *)(actor + 0x7e8) = 0x81000101;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x82000101;
        if (*(float *)(actor + 0x70) < lbl_801F93E8[0])
            *(float *)(actor + 0x70) = lbl_801F93EC[0];
        else
            *(float *)(actor + 0x70) = lbl_801F93F0[0];
        if (actor[0x94] == 6)
            fn_80129E1C(actor, 3, 1);
        else if (actor[0x94] == 4)
            fn_80129E1C(actor, 10, 1);
        else
            fn_80129E1C(actor, 8, 1);
        fn_80129E1C(actor, 0x29, 1);
        actor[0x92]++;
        break;
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x7ec) > lbl_801F93EC[0])
            *(float *)(actor + 0x7ec) += step * lbl_801F93F4[0];
        else
            actor[0x92]++;
        if (*(float *)(actor + 0x70) < lbl_801F93E8[0])
            *(float *)(actor + 0x68) -= step + step;
        else
            *(float *)(actor + 0x68) += step + step;
        *(float *)(actor + 0x60) -= *(float *)(actor + 0x7f0) * step;
        break;
    case 2:
        fn_800A42C4(actor, 0x2a, 0, 1, 2);
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(unsigned int *)(actor + 0x8c) &= ~0x8000;
        *(float *)(actor + 0x270) = step * lbl_801F93F8[0];
        effect = fn_800C503C(0x124, 1, *(void **)(actor + 0x84), 0);
        if (actor[0x94] != 4)
            *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                *(float *)(actor + 0x70), lbl_801F93E8[0]);
        else
            *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
                fn_80032E68(actor), lbl_801F93E8[0]);
        if (actor[0x94] == 6)
            fn_80129E1C(actor, 0x1e, 1);
        else
            fn_80129E1C(actor, 7, 1);
        if (effect) {
            *(float *)(effect + 0xc4) = lbl_801F93FC[0];
            if (actor[0x94] != 4 && *(float *)(actor + 0x70) > lbl_801F93E8[0])
                *(unsigned int *)(effect + 0xd0) |= 4;
            *(float *)(effect + 0x74) = lbl_801F93E8[0];
            *(float *)(effect + 0x98) = lbl_801F9400[0];
        }
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x270) * step, *(float *)(actor + 0x70));
        if (actor[0x94] != 4)
            *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                *(float *)(actor + 0x70), lbl_801F9404[0]);
        else
            *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
                fn_80032E68(actor), lbl_801F9404[0]);
        {
            register unsigned char *table asm("r10") = lbl_802162E0;
            *(float *)(actor + 0x7ec) += step * lbl_801F9408[0];
            /* Retain the separate table-base and copy-source lifetimes. */
            settings_source = table;
            setting = __builtin_memcpy(&settings, settings_source + 0x3f0, sizeof(settings));
        }
        setting->x = setting->y = setting->z = setting->x + setting->x;
        if (*(float *)(actor + 0x2ec) == lbl_801F93EC[0])
            setting->kind = 0x13;
        else
            setting->kind = 0x10;
        fn_800DD9A0(actor, setting);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4)) {
            *(unsigned int *)(actor + 0x7a8) |= 1;
            *(unsigned int *)(actor + 0x8c) |= 0x8000;
            *(unsigned int *)(actor + 0x7a8) &= ~0x10;
            if (actor[0x94] != 4)
                fn_800FE8C0(actor, 1, 0);
            else
                fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_8003C870(float *position, float *scale, void *rotation, int flip)
{
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_8019D630(void);
    typedef struct { float x, y, z; } Rotation;
    unsigned char *effect = fn_800C513C(0x248, 0, position);
    if (effect) {
        fn_800C52FC(effect, 0x8000, 0xF0, 0x10, 0.96f, 0, 5.0f, 0.0f, 0.0f);
        *(unsigned int *)(effect + 0xD0) |= 0x80;
        *(unsigned int *)(effect + 0x10C) = 0x02000007;
        *(float *)(effect + 0x90) = scale[0];
        *(float *)(effect + 0x94) = scale[1];
        *(float *)(effect + 0x98) = scale[2];
        *(Rotation *)(effect + 0x74) = *(Rotation *)rotation;
        if (flip)
            *(unsigned int *)(effect + 0xD0) |= 2;
        if (fn_8019D630() & 1)
            *(unsigned int *)(effect + 0xD0) |= 4;
    }
}

void fn_8003C968(unsigned char *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern const Vector lbl_801F9418;
    extern const float lbl_801F9424[], lbl_801F9428[], lbl_801F942C[], lbl_801F9430[];
    extern void *memset_like();
    extern int fn_8019D630(void);
    extern void fn_8003C870(float *, float *, void *, int);
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x9ec);
    Vector scale = lbl_801F9418;
    Vector rotation;

    memset_like(&rotation, 0, sizeof(rotation));
    switch (actor[0x92]) {
    case 0:
        *(float *)(actor + 0xa8) = lbl_801F9424[0];
        actor[0x92]++;
        break;
    case 1:
        *(float *)(actor + 0xa8) += step;
        *(float *)(actor + 0xa4) += step * lbl_801F9428[0] / lbl_801F942C[0];
        if (*(float *)(actor + 0xa8) > lbl_801F9430[0]) {
            Vector position, outgoing_scale, outgoing_rotation;
            *(float *)(actor + 0xa8) = lbl_801F9424[0];
            position = *(Vector *)(actor + 0x19c);
            outgoing_scale = scale;
            outgoing_rotation = rotation;
            fn_8003C870((float *)&position, (float *)&outgoing_scale, &outgoing_rotation,
                        fn_8019D630() & 1);
        }
        break;
    }
}

void fn_8003CAD8(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);

    unsigned char *other = lbl_802C6280;

    if (*(float *)(other + 0x64) >= *(float *)(actor + 0x64) + 100.0f) {
        if (*(float *)(actor + 0xa94) > *(float *)(actor + 0x64) &&
            *(float *)(actor + 0xa94) < *(float *)(actor + 0x2e0) &&
            *(float *)(actor + 0xa94) == *(float *)(other + 0x2d4)) {
            fn_800FE8D8(actor, 1, 1, 4, 0);
        } else if (*(float *)(actor + 0xa50) > *(float *)(actor + 0x64) &&
                   *(float *)(actor + 0xa50) < *(float *)(actor + 0x2e0) &&
                   *(float *)(actor + 0xa50) != *(float *)(actor + 0x2d4) &&
                   *(float *)(actor + 0xa50) > *(float *)(actor + 0x2d4) + 150.0f &&
                   *(float *)(actor + 0x2d4) + 60.0f < *(float *)(other + 0x2d4)) {
            fn_800FE8D8(actor, 1, 1, 3, 0);
        }
    } else if (*(float *)(other + 0x64) <= *(float *)(actor + 0x64) - 100.0f &&
               (*(unsigned int *)(actor + 0x2fc) & 0xff000000) == 0x7f000000) {
        fn_800FE8C0(actor, 1, 13);
    }
}

void fn_8003CBEC(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);

    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0xa14) &= ~0x8000;
        fn_800A42C4(actor, 0x80000005, 0, 0, 5);
        if (*(float *)(actor + 0x70) > 1.5707963705062866f)
            *(short *)(actor + 0x9d2) = 1;
        *(unsigned int *)(actor + 0xa14) |= 0x400;
        if (actor[0x94] == 6) {
            fn_80129E1C(actor, 0x21, 1);
            fn_80129E1C(actor, 0x3c, 1);
            *(unsigned int *)(lbl_803381B0 + 0xa98) |= 0x2000;
            *(unsigned int *)(actor + 0xa14) |= 0x8000;
        }
        *(unsigned int *)(actor + 0x7a8) |= 0x20;
        actor[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        if (fn_800E36CC(actor)) {
            if (*(unsigned int *)(actor + 0xa14) & 0x80000) {
                fn_800FE8D8(actor, 1, 5, 1, 0);
                *(short *)(actor + 0x9ba) = 0;
            } else {
                *(unsigned int *)(actor + 0x7a8) &= ~0x20;
                fn_800FE8C0(actor, 1, 0);
            }
        }
        break;
    }
}

void fn_8003CD40(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8004D6D4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_8004D6D4(actor, 0x80000006, 0, 1, 3);
        if (actor[0x1041] == 1)
            fn_80036B1C(actor);
        *(unsigned int *)(actor + 0x8c) |= 0x9000;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10;
        actor[0x830] = 0;
        if (*(float *)(actor + 0x70) < 1.5707963705062866f)
            *(float *)(actor + 0x70) = 0.0f;
        else
            *(float *)(actor + 0x70) = 3.1415927410125732f;
        actor[0x92]++;
        /* fall through */
    case 1:
        *(float *)(actor + 0x7e0) = 60.0f;
        /* fall through */
    case 2:
    {
        unsigned char *context;
        fn_800E36CC(actor);
        context = lbl_803381B0;
        *(float *)(actor + 0x7ec) = step * 1.8f;
        if (*(unsigned int *)(context + 0xaa4) & 0x01000000) {
            actor[0x92] = 1;
            *(float *)(actor + 0x7e0) = 60.0f;
        } else {
            actor[0x92] = 2;
        }
        *(float *)(actor + 0x7e0) -= step;
        if (*(float *)(actor + 0x7e0) <= 0.0f || actor[0x1041] == 1)
            fn_800FE8C0(actor, 1, 0);
        break;
    }
    }
}

void fn_8003CEB8(unsigned char *actor)
{
    extern float fn_8019D6A4(void);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_8009F910(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801F9458[], lbl_801F945C[], lbl_801F9460[];
    extern const float lbl_801F9464[], lbl_801F9468[], lbl_801F946C[];
    unsigned char *other;
    float random = fn_8019D6A4();

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 0x80000000, 0, 1, 10);
        *(unsigned int *)(actor + 0xa14) &= ~0x800;
        actor[0x92]++;
        /* fall through */
    case 1:
        other = fn_8009F910(actor);
        if (!other || !(*(unsigned int *)(other + 0xa14) & 0x800))
            actor[0x92]++;
        break;
    case 2:
        other = fn_8009F910(actor);
        if (other && (*(unsigned int *)(other + 0x90) & 0xffff0000) == 0x01120000) {
            if (actor[0x1042] == 0) {
                switch (*(short *)(actor + 0x9c0)) {
                case 0:
                    *(unsigned int *)(actor + 0xa14) |= 0x01200000;
                    *(unsigned int *)(other + 0xa14) |= 0x01200000;
                    ++*(short *)(actor + 0x9c0);
                    break;
                case 1:
                    *(unsigned int *)(actor + 0xa14) |= 0x02000000;
                    *(unsigned int *)(other + 0xa14) |= 0x02000000;
                    ++*(short *)(actor + 0x9c0);
                    break;
                case 2:
                    *(unsigned int *)(actor + 0xa14) |= 0x04000000;
                    *(unsigned int *)(other + 0xa14) |= 0x04000000;
                    *(short *)(actor + 0x9c0) = 0;
                    break;
                }
            } else {
                switch (*(short *)(actor + 0x9c0)) {
                case 0:
                    *(unsigned int *)(actor + 0xa14) |= 0x00800000;
                    *(unsigned int *)(other + 0xa14) |= 0x00800000;
                    ++*(short *)(actor + 0x9c0);
                    break;
                case 1:
                    *(unsigned int *)(actor + 0xa14) |= 0x01200000;
                    *(unsigned int *)(other + 0xa14) |= 0x00800000;
                    ++*(short *)(actor + 0x9c0);
                    break;
                case 2:
                    *(unsigned int *)(actor + 0xa14) |= 0x00800000;
                    *(unsigned int *)(other + 0xa14) |= 0x02000000;
                    *(short *)(actor + 0x9c0) = 0;
                    break;
                }
            }
            *(unsigned int *)(actor + 0xa14) &= ~0x3800;
            *(unsigned int *)(other + 0xa14) &= ~0x3800;
            fn_800FE8C0(actor, 1, 14);
            fn_800FE8C0(other, 1, 14);
            return;
        } else {
            if (random < lbl_801F9458[0])
                fn_800FE8C0(actor, 1, 7);
            else if (random < lbl_801F945C[0])
                fn_800FE8C0(actor, 1, 10);
            else if (random < lbl_801F9460[0])
                fn_800FE8C0(actor, 1, 2);
            else if (random <= lbl_801F9464[0]) {
                if (random <= lbl_801F9468[0])
                    *(unsigned int *)(actor + 0xa14) |= 0x00800000;
                else if (random <= lbl_801F946C[0])
                    *(unsigned int *)(actor + 0xa14) |= 0x02000000;
                else
                    *(unsigned int *)(actor + 0xa14) |= 0x01000000;
                fn_800FE8C0(actor, 1, 14);
            }
        }
        break;
    }
    fn_800E36CC(actor);
}

void fn_8003D1DC(void *actor, int enabled)
{
    unsigned int *flags = (unsigned int *)((unsigned char *)actor + 0x17C);
    if (enabled) {
        *flags |= 0xC0000000;
        *flags |= 0x1C000000;
        *flags |= 0x02000000;
        *flags &= ~0x01000000;
        *flags |= 0x00800000;
        *flags &= ~0x00400000;
        *flags &= ~0x003F0000;
    } else {
        *flags &= ~0xC0000000;
        *flags &= ~0x1C000000;
        *flags |= 0x02000000;
        *flags &= ~0x01000000;
        *flags |= 0x00800000;
        *flags &= ~0x00400000;
        *flags |= 0x003F0000;
    }
}

void fn_8003D224(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    switch (actor[0x92]) {
    case 0:
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4))
            fn_800A42C4(actor, 0x80000006, 0, 0, 5);
        else
            fn_800A42C4(actor, 0x80000007, 0, 0, 5);
        *(unsigned int *)(actor + 0x17c) &= ~0x1000000;
        *(unsigned int *)(actor + 0x17c) |= 0x800000;
        *(unsigned int *)(actor + 0x17c) &= ~0x400000;
        *(unsigned int *)(actor + 0x17c) |= 0x200000;
        switch (*(short *)(actor + 0x9c4)) {
        case 0: *(unsigned int *)(lbl_803381B0 + 0xa90) |= 0x80000000; break;
        case 1: *(unsigned int *)(lbl_803381B0 + 0xa90) |= 0x40000000; break;
        case 2: *(unsigned int *)(lbl_803381B0 + 0xa90) |= 0x20000000; break;
        }
        if (++*(short *)(actor + 0x9c4) > 2)
            *(short *)(actor + 0x9c4) = 0;
        *(unsigned int *)(actor + 0x7a8) |= 0x20;
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor)) {
            *(unsigned int *)(actor + 0x17c) &= ~0x800000;
            *(unsigned int *)(actor + 0x17c) |= 0x1400000;
            *(unsigned int *)(actor + 0x17c) &= ~0x200000;
            if (*(unsigned int *)(actor + 0xa14) & 0x80000) {
                fn_800FE8D8(actor, 1, 5, 1, 0);
                *(short *)(actor + 0x9ba) = 0;
            } else {
                *(unsigned int *)(actor + 0x7a8) &= ~0x20;
                fn_800FE8C0(actor, 1, 0);
            }
        }
        break;
    }
}
