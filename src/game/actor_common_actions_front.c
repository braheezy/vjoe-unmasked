#include "include_asm.h"

void fn_8000C4E0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F7118[], lbl_801F711C[], lbl_801F7120[];
    extern const float lbl_801F7124[], lbl_801F7128[], lbl_801F712C[];
    extern void (*lbl_80214040[])(unsigned char *);
    extern unsigned char lbl_80214158[], lbl_80214120[];
    extern unsigned char lbl_80214698[], lbl_80214190[];
    extern unsigned char lbl_802146D0[], lbl_80214708[], lbl_80214740[], lbl_80214778[], lbl_802147B0[];
    extern unsigned char lbl_802141C8[], lbl_80214200[], lbl_80214238[], lbl_80214270[], lbl_802142A8[];
    extern void fn_800A28EC(void *, int);
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019CAC0(void *);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    extern void fn_800A0A24(void *, int);
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);

    *(float *)(actor + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        actor[0x15b] = 0;
    if (actor[0x15b] == 0) {
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2e0)) {
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2e0);
            *(float *)(actor + 0x260) = *(float *)(actor + 0x2e0);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000)) {
            *(float *)(actor + 0x7ec) -= step * lbl_801F7118[0];
            if (*(unsigned int *)(actor + 0x174) & 0x400)
                *(float *)(actor + 0x7ec) -= step * lbl_801F711C[0];
            if (*(unsigned int *)(actor + 0x174) & 0x200) {
                *(float *)(actor + 0x7ec) += step * lbl_801F7120[0];
                if (*(float *)(actor + 0x7ec) < lbl_801F7124[0])
                    *(float *)(actor + 0x7ec) = lbl_801F7124[0];
            } else {
                if (*(float *)(actor + 0x7ec) < lbl_801F7128[0])
                    *(float *)(actor + 0x7ec) = lbl_801F7128[0];
            }
            *(float *)(actor + 0x64) += *(float *)(actor + 0x7ec) * step;
        }
        if ((*(unsigned int *)(actor + 0x90) & 0xffff0000u) != 0x01200000 &&
            (*(unsigned int *)(actor + 0x90) & 0xffff0000u) != 0x01150000 &&
            (*(unsigned int *)(actor + 0x90) & 0xffff0000u) != 0x01040000)
            *(unsigned int *)(actor + 0x7a8) &= ~0x40u;
        if (*(float *)(actor + 0x64) < *(float *)(actor + 0x2d4)) {
            if (!(*(unsigned int *)(actor + 0x7a8) & 0x40) ||
                (*(unsigned int *)(actor + 0x2fc) & 0xff000000u) != 0x7f000000u) {
                *(float *)(actor + 0x260) = *(float *)(actor + 0x2d4);
                *(float *)(actor + 0x64) = *(float *)(actor + 0x2d4);
                *(unsigned int *)(actor + 0x7e8) = 0;
                *(float *)(actor + 0x7ec) = lbl_801F712C[0];
                *(float *)(actor + 0x7f0) = lbl_801F712C[0];
                actor[0x7e7] = 0;
            }
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000))
            lbl_80214040[actor[0x90]](actor);
        else
            actor[0x830] = 0;
        if (*(unsigned int *)(actor + 0x7a8) & 1)
            *(float *)(actor + 0x60) = lbl_801F712C[0];
    } else if (actor[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(unsigned int *)(actor + 0x7a8) & 0x80000000u) {
        if (*(void **)(actor + 0xfe0)) {
            if (fn_800C3358(*(void **)(actor + 0xfe0), 0x123))
                fn_8019CAC0(*(void **)(actor + 0xfe0));
            *(void **)(actor + 0xfe0) = 0;
        }
        if (*(void **)(actor + 0xfe4)) {
            if (fn_800C3358(*(void **)(actor + 0xfe4), 0x297))
                fn_8019CAC0(*(void **)(actor + 0xfe4));
            *(void **)(actor + 0xfe4) = 0;
        }
        if (*(void **)(actor + 0xfe8)) {
            if (fn_800C3358(*(void **)(actor + 0xfe8), 0x297))
                fn_8019CAC0(*(void **)(actor + 0xfe8));
            *(void **)(actor + 0xfe8) = 0;
        }
        fn_800A402C(actor);
    } else {
        if (actor[0x94] == 0x14 || actor[0x94] == 0x4c)
            fn_800DD9A0(actor, lbl_80214158);
        else
            fn_800DD9A0(actor, lbl_80214120);
        if (!(*(unsigned int *)(actor + 0x7a8) & 0x10)) {
            if (actor[0x94] == 8 || actor[0x94] == 0x81 || actor[0x94] == 0x14 || actor[0x94] == 0x4c)
                fn_800DD9A0(actor, lbl_80214698);
            else
                fn_800DD9A0(actor, lbl_80214190);
            if (actor[0x94] == 0x14 || actor[0x94] == 0x4c) {
                fn_800DD9A0(actor, lbl_802146D0);
                fn_800DD9A0(actor, lbl_80214708);
                fn_800DD9A0(actor, lbl_80214740);
                fn_800DD9A0(actor, lbl_80214778);
                fn_800DD9A0(actor, lbl_802147B0);
            } else {
                fn_800DD9A0(actor, lbl_802141C8);
                fn_800DD9A0(actor, lbl_80214200);
                fn_800DD9A0(actor, lbl_80214238);
                fn_800DD9A0(actor, lbl_80214270);
                fn_800DD9A0(actor, lbl_802142A8);
            }
        }
        fn_800DD4C4(actor);
        fn_800A0A24(actor, 2);
    }
}

void fn_8000C8E4(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F7130[], lbl_801F7140[];
    extern const double lbl_801F7138[];
    extern void fn_800FA450(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A270C(void *, int);
    extern void fn_800A1B68(unsigned char *);
    extern unsigned int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);

    unsigned char *collision = actor + 0x5e8;
    unsigned char *target = lbl_802C6280;
    unsigned char *hit;
    float distance;

    if (actor[0x90] == 3) {
        if ((*(unsigned int *)(actor + 0xfa8) & 0xffff0000U) == 0x02060000 ||
            (*(unsigned int *)(actor + 0xfa8) & 0xffff0000U) == 0x02050000 ||
            (*(unsigned int *)(actor + 0xfa8) & 0xffff0000U) == 0x02040000) {
            fn_800FA450(target, 1);
            actor[0xfa8] = actor[0x90];
            actor[0xfa9] = actor[0x91];
            actor[0xfaa] = actor[0x92];
            actor[0xfab] = actor[0x93];
        }
    } else if (*(short *)(actor + 0x1050) > 0 && *(short *)(collision + 0x102) != 0) {
        hit = *(unsigned char **)(collision + 0xc0);
        if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000U) && lbl_803381B0[0x52453]) {
            if (!lbl_803381B0[0x5245a]) {
                if (*(unsigned int *)(actor + 0x7a8) & 0x1000) {
                    if (*(unsigned int *)(hit + 0x38) & 0x800)
                        fn_800FE8C0(actor, 2, 3);
                    else if (*(unsigned int *)(hit + 0x38) & 0x40)
                        fn_800FE8C0(actor, 2, 1);
                    else if (actor[0x7e7])
                        fn_800FE8C0(actor, 2, 2);
                    else
                        fn_800FE8C0(actor, 2, 0);
                    fn_800A270C(actor, 100);
                    if (*(short *)(actor + 0xfac) <= 0)
                        fn_800FE8C0(actor, 3, 0);
                    return;
                } else if ((*(unsigned int *)(actor + 0x90) & 0xffff0000U) != 0x02070000) {
                    fn_800FE8C0(actor, 2, 7);
                    return;
                }
            }
            if (*(unsigned int *)(hit + 0x38) & 0x40)
                fn_800FE8C0(actor, 2, 6);
            else if (*(unsigned int *)(hit + 0x38) & 0x10)
                fn_800FE8C0(actor, 2, 5);
            else
                fn_800FE8C0(actor, 2, 4);
            fn_800A270C(actor, 100);
        } else if (*(unsigned int *)(hit + 0x38) & 0x400) {
            fn_800FE8C0(actor, 2, 7);
        } else if (actor[0x1041] != 1 &&
                   (*(unsigned int *)(actor + 0x90) & 0xffff0000U) != 0x01020000 &&
                   (*(unsigned int *)(actor + 0x90) & 0xffff0000U) != 0x010d0000 &&
                   (*(unsigned int *)(actor + 0x90) & 0xffff0000U) != 0x010e0000) {
            if (actor[0x105d] == 1)
                fn_800A270C(actor, 100);
            else if (actor[0x105d] == 0)
                fn_800FE8C0(actor, 1, 10);
        }
    } else if (*(short *)(collision + 0x102) == 0) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x01000000U) && actor[0x90] != 2 &&
            (*(unsigned int *)(actor + 0x90) & 0xffff0000U) != 0x01060000 &&
            (*(unsigned int *)(actor + 0x90) & 0xffff0000U) != 0x01070000 &&
            (*(unsigned int *)(actor + 0x90) & 0xffff0000U) != 0x01270000 &&
            !(*(float *)(actor + 0x7dc) > lbl_801F7130[0])) {
            distance = *(float *)(actor + 0x68) - *(float *)(target + 0x68);
            if (distance < lbl_801F7130[0])
                distance = -distance;
            if (distance < lbl_801F7138[0] && actor[0x94] != 8 && actor[0x94] != 0x81 &&
                actor[0x94] != 0x14 && actor[0x94] != 0xf &&
                (*(unsigned int *)(actor + 0x94) & 0xffff0000U) != 0x00010000 &&
                (*(unsigned int *)(actor + 0x94) & 0xffff0000U) != 0xc2010000U &&
                (*(unsigned int *)(actor + 0x94) & 0xffff0000U) != 0xc3010000U)
                fn_800FE8C0(actor, 2, 8);
        }
    } else {
        hit = *(unsigned char **)(collision + 0x80);
        if (hit[0x3e] == 2)
            actor[0x105a] = 0;
        else
            actor[0x105a] = 1;
        if (actor[0x830] != 0xff)
            fn_800A270C(actor, 100);
        if ((*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x02060000 ||
            (*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x02050000 ||
            (*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x02040000)
            return;
        if (*(short *)(actor + 0xfac) <= 0) {
            fn_800FE8C0(actor, 3, 0);
            return;
        }
        hit = *(unsigned char **)(collision + 0xc0);
        if (*(unsigned int *)(hit + 0x38) & 0x08000000)
            actor[0x93] = 1;
        if (actor[0x94] == 8 || actor[0x94] == 0x81 || actor[0x94] == 0x14 || actor[0x94] == 0xf) {
            if (*(short *)(actor + 0xfb6) > 3 && actor[0x7e7]) {
                fn_800A1B68(actor);
                *(unsigned int *)(actor + 0x7a8) &= ~0x100U;
                *(float *)(actor + 0x7dc) = lbl_801F7130[0];
                *(short *)(actor + 0xfb6) = 0;
                if (actor[0x94] == 0x14) {
                    switch ((int)(fn_8019D630() & 3)) {
                    case 0: fn_80129E1C(actor, 0x3f, 0); break;
                    default:
                    case 1: fn_80129E1C(actor, 0x40, 0); break;
                    case 2:
                    case 3: fn_80129E1C(actor, 0x41, 0); break;
                    }
                    if (actor[0x95] == 0)
                        fn_800FE8C0(actor, 1, 0x17);
                    else
                        fn_800FE8C0(actor, 1, 0x23);
                } else {
                    fn_800FE8C0(actor, 1, 0xf);
                }
            }
            if ((*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x02030000 &&
                (*(unsigned int *)(hit + 0x38) & 0x80)) {
                *(float *)(actor + 0x7cc) += lbl_801F7140[0];
                if (actor[0x7e7])
                    actor[0x91] = 2;
                else
                    actor[0x91] = 0;
            }
        } else if (actor[0x94] == 0x4c) {
            if (*(unsigned int *)(hit + 0x38) & 0x80)
                *(float *)(actor + 0x7cc) += lbl_801F7140[0];
            if (*(unsigned int *)(hit + 0x38) & 0x08000000)
                actor[0x93] = 1;
            else if (*(short *)(actor + 0xfb6) > 2 && actor[0x7e7]) {
                fn_800A1B68(actor);
                *(unsigned int *)(actor + 0x7a8) &= ~0x100U;
                *(float *)(actor + 0x7dc) = lbl_801F7130[0];
                *(short *)(actor + 0xfb6) = 0;
                fn_800FE8C0(actor, 1, 0x23);
            }
        }
    }
}

void fn_8000CEC4(unsigned char *actor)
{
    extern const float lbl_801F7144[], lbl_801F7148[], lbl_801F714C[];
    extern const float lbl_801F7150[], lbl_801F7154[], lbl_801F7158[], lbl_801F715C[];
    extern const float lbl_801F7160[], lbl_801F7164[], lbl_801F7168[], lbl_801F7178[];
    extern unsigned char lbl_80214660[], lbl_802142E0[];
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80018CE0(void *);
    extern unsigned int fn_8019D630(void);
    extern void fn_801A8D30(void *, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8005D564(void *, int, int);
    extern void *fn_800E6EAC(int, int, int, int, float, int, float, float, float, void *);
    extern void fn_800A3118(void *);
    extern void fn_80018CF0(void *, int, int);
    extern int fn_800A0740(void *, int);

    *(unsigned int *)(actor + 0x8c) |= 0x01000000;
    *(int *)(actor + 0xa48) = 2;
    *(float *)(actor + 0xa18) = lbl_801F7144[0];
    *(float *)(actor + 0xa1c) = lbl_801F7148[0];
    *(float *)(actor + 0xa20) = lbl_801F714C[0];
    *(int *)(actor + 0xa8c) = 2;
    *(float *)(actor + 0xa5c) = lbl_801F7144[0];
    *(float *)(actor + 0xa60) = lbl_801F7148[0];
    *(float *)(actor + 0xa64) = lbl_801F7144[0];
    *(int *)(actor + 0xad0) = 3;
    *(float *)(actor + 0xaa0) = lbl_801F7144[0];
    *(float *)(actor + 0xaa4) = lbl_801F7150[0];
    *(float *)(actor + 0xaa8) = lbl_801F714C[0];
    *(int *)(actor + 0xb14) = 2;
    *(float *)(actor + 0xae4) = lbl_801F7144[0];
    *(float *)(actor + 0xae8) = lbl_801F7144[0];
    *(float *)(actor + 0xaec) = lbl_801F7154[0];
    *(float *)(actor + 0x2e8) = lbl_801F7158[0];
    if (actor[0x94] == 0x14 || actor[0x94] == 0x4c)
        fn_800DD9A0(actor, lbl_80214660);
    else
        fn_800DD9A0(actor, lbl_802142E0);
    *(short *)(actor + 0x832) = 10;
    actor[0x1265] = 1;
    *(float *)(actor + 0x1048) = lbl_801F7150[0];
    *(float *)(actor + 0x104c) = lbl_801F715C[0];
    fn_800E348C(actor, 0, 0, 0x80000401, 0);
    fn_80018CE0(actor);
    if (actor[0x94] == 8) {
        *(short *)(actor + 0xfac) = 4000;
        *(unsigned short *)(actor + 0xfac) += (fn_8019D630() & 3) * 100;
        *(short *)(actor + 0x832) = 50;
        actor[0x1265] = 10;
        *(float *)(actor + 0x78) *= lbl_801F7160[0];
        *(float *)(actor + 0x7c) *= lbl_801F7160[0];
        *(float *)(actor + 0x80) *= lbl_801F7160[0];
        *(unsigned int *)(actor + 0x17c) &= 0xfebfbfffU;
        fn_801A8D30(actor, lbl_801F7164[0]);
        fn_800FE8C0(actor, 1, 12);
    } else if (actor[0x94] == 0x81) {
        *(short *)(actor + 0xfac) = 4000;
        *(unsigned short *)(actor + 0xfac) += (fn_8019D630() & 3) * 100;
        *(short *)(actor + 0x832) = 100;
        actor[0x1265] = 10;
        *(float *)(actor + 0x78) *= lbl_801F7160[0];
        *(float *)(actor + 0x7c) *= lbl_801F7160[0];
        *(float *)(actor + 0x80) *= lbl_801F7160[0];
        *(unsigned int *)(actor + 0x17c) &= 0xfebfbfffU;
        fn_801A8D30(actor, lbl_801F7164[0]);
        fn_800FE8C0(actor, 1, 12);
    } else if (actor[0x94] == 0x14) {
        if (actor[0x95] == 1)
            *(unsigned int *)(actor + 0x178) |= 0x00200000;
        *(short *)(actor + 0xfac) = 2000 + actor[0x95] * 1000;
        *(short *)(actor + 0x832) = 400 + actor[0x95] * 200;
        actor[0x1265] = 5;
        *(float *)(actor + 0x78) *= lbl_801F7164[0];
        *(float *)(actor + 0x7c) *= lbl_801F7164[0];
        *(float *)(actor + 0x80) *= lbl_801F7164[0];
        *(unsigned int *)(actor + 0x17c) &= ~0x03c00000U;
        fn_8005D564(actor, 0, 0);
        fn_801A8D30(actor, lbl_801F7168[0]);
        *(void **)(actor + 0xb28) = fn_800E6EAC(-1, 7, 4, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, actor);
        fn_800FE8C0(actor, 1, 1);
        fn_800A3118(actor);
    } else {
        if (actor[0x94] == 0x4c) {
            *(short *)(actor + 0xfac) = 2000;
            *(short *)(actor + 0x832) = 30;
            actor[0x1265] = 1;
            *(float *)(actor + 0x78) *= lbl_801F7160[0];
            *(float *)(actor + 0x7c) *= lbl_801F7160[0];
            *(float *)(actor + 0x80) *= lbl_801F7160[0];
            *(unsigned int *)(actor + 0x17c) &= ~0x03c00000U;
        } else {
            *(unsigned int *)(actor + 0x17c) &= ~0x01000000U;
            *(unsigned int *)(actor + 0x17c) &= ~0x00400000U;
            if (actor[0x94] == 0xf) {
                *(short *)(actor + 0xfac) = 2000;
                *(unsigned short *)(actor + 0xfac) += (fn_8019D630() & 3) * 100;
                *(short *)(actor + 0x832) = 50;
                actor[0x1265] = 1;
                actor[0x1267] = 0;
                *(unsigned int *)(actor + 0x17c) &= ~0xf000U;
                if (actor[0x95] == 1)
                    *(unsigned int *)(actor + 0x17c) |= 0x8000;
                if (actor[0x95] == 2)
                    *(unsigned int *)(actor + 0x17c) |= 0x2000;
            } else if (actor[0x94] == 0xa) {
                *(short *)(actor + 0xfac) = 1000;
                *(unsigned short *)(actor + 0xfac) += (fn_8019D630() & 3) * 100;
                *(short *)(actor + 0x832) = 10;
                actor[0x1265] = 1;
            } else {
                *(short *)(actor + 0xfac) = 800;
                switch (actor[0x95]) {
                case 0:
                    *(short *)(actor + 0xfac) = 800;
                    *(unsigned short *)(actor + 0xfac) += (fn_8019D630() & 1) * 100;
                    *(unsigned short *)(actor + 0xfac) += (fn_8019D630() & 1) * 100;
                    *(short *)(actor + 0x832) = 10;
                    actor[0x1265] = 1;
                    *(unsigned int *)(actor + 0x17c) &= ~0xff00U;
                    break;
                case 1:
                    *(short *)(actor + 0xfac) = 1500;
                    *(unsigned short *)(actor + 0xfac) += (fn_8019D630() & 1) * 100;
                    *(unsigned short *)(actor + 0xfac) += (fn_8019D630() & 1) * 100;
                    *(short *)(actor + 0x832) = 30;
                    actor[0x1265] = 1;
                    *(unsigned int *)(actor + 0x17c) &= 0xfd7ff0ffU;
                    break;
                case 2:
                    *(short *)(actor + 0xfac) = 1000;
                    *(unsigned short *)(actor + 0xfac) += (fn_8019D630() & 3) * 100;
                    *(short *)(actor + 0x832) = 20;
                    actor[0x1265] = 1;
                    *(unsigned int *)(actor + 0x17c) &= ~0xf000U;
                    break;
                }
            }
            fn_80018CF0(actor, 0, 0);
            if (actor[0x94] == 0xc3) {
                *(short *)(actor + 0xfac) *= lbl_801F7164[0];
                *(unsigned short *)(actor + 0x832) *= lbl_801F7164[0];
            }
            if (actor[0x94] == 0xc2) {
                *(short *)(actor + 0xfac) *= 2.0f;
                *(unsigned short *)(actor + 0x832) *= 2.0f;
            }
        }
        actor[0x7d4] = 1;
        fn_801A8D30(actor, lbl_801F7178[0]);
        fn_800FE8C0(actor, 1, 1);
    }
    *(unsigned int *)(actor + 0x7a8) |= 1;
    fn_800A0740(actor, *(short *)(actor + 0xfac));
}

struct Actor;
extern unsigned char *lbl_803381B0;
extern const float lbl_801F717C[], lbl_801F7180[];
extern void (*lbl_8021405C[])(unsigned char *);
extern int fn_800A214C(void *, int);
extern void fn_80012724(struct Actor *);
extern void fn_800A2260(unsigned char *);
extern void fn_800FE8C0(void *, int, int);

void fn_8000D55C(unsigned char *actor)
{
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if (fn_800A214C(actor, 20) == 0)
        fn_80012724((struct Actor *)actor);
    if (actor[0x94] == 9) {
        if (actor[0x91] <= 1)
            *(float *)(actor + 0xb0) += step;
        if (*(float *)(actor + 0xb0) > lbl_801F717C[0] &&
            actor[0x90] == 1 && actor[0x91] != 11)
            fn_800FE8C0(actor, 1, 11);
    }
    if (*(short *)(actor + 0x1050) > 0) {
        fn_800A2260(actor);
        if (actor[0x94] == 9 &&
            *(float *)(actor + 0xb0) > lbl_801F7180[0] &&
            actor[0x90] == 1 && actor[0x91] != 11) {
            fn_800FE8C0(actor, 1, 11);
            return;
        }
    }
    if ((*(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000U) == 0x03000000) {
        *(unsigned int *)(actor + 0x178) |= 0x8000;
        if (actor[0x91] <= 1 && (*(unsigned int *)(actor + 0x174) & 0x100))
            fn_800FE8C0(actor, 1, 0x27);
    }
    if (actor[0x94] == 0x4c && actor[0x91] == 1)
        actor[0x91] = 0x1b;
    if (actor[0x94] == 0x14 && actor[0x91] == 1)
        actor[0x91] = 0x1f;
    lbl_8021405C[actor[0x91]](actor);
}

void fn_8000D71C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E36CC(unsigned char *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_80018CF0(void *, int, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800133F8(unsigned char *, int);
    extern int fn_800137E0(void *, int);
    extern int fn_80013800(unsigned char *, int);
    extern float fn_8019D6A4(void);
    extern int fn_80129E1C(void *, int, int);
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    int frame = (*(unsigned short *)(actor + 0x98) & 7) * 9;
    int rate = (*(unsigned short *)(actor + 0x98) & 3) + 7;
    int within = 1;
    int distance;

    if (*(int *)(lbl_803381B0 + 0xaac) < 0 &&
        *(float *)(actor + 0x64) < *(float *)(target + 0x28d0) + 50.0f &&
        *(float *)(actor + 0x64) > *(float *)(target + 0x28d0) - 50.0f &&
        actor[0x1043] == target[0x28e5] && actor[0x1042] < target[0x28e4]) {
        fn_800E36CC(actor);
        fn_800FE8C0(actor, 1, 5);
        return;
    }
    switch (actor[0x92]) {
    case 0:
        *(float *)(actor + 0xa4) = *(unsigned short *)(actor + 0x98) * 10;
        if (*(float *)(actor + 0xa4) > 80.0f)
            *(float *)(actor + 0xa4) -= 80.0f;
        *(float *)(actor + 0xa4) += 24.0f;
        /* fall through */
    case 1:
        if (actor[0x94] == 8 || actor[0x94] == 0x81) {
            fn_800E348C(actor, 0x44, frame, 1, rate);
            *(float *)(actor + 0xa4) *= 0.5f;
        } else if (actor[0x94] == 0x4c) {
            fn_800E348C(actor, 0x5e, frame, 1, rate);
        } else if (actor[0x94] == 0xf) {
            fn_800E348C(actor, 8, frame, 1, rate);
        } else if (actor[0x94] == 0 || actor[0x94] == 0xc2 || actor[0x94] == 0xc3) {
            if (actor[0x95] == 2) {
                fn_800E348C(actor, 0x74, frame, 1, rate);
                fn_80018CF0(actor, 1, 1);
            } else {
                fn_800E348C(actor, 0, frame, 1, rate);
            }
        } else {
            fn_800E348C(actor, 0, frame, 1, rate);
        }
        actor[0x92] = 2;
        /* fall through */
    case 2:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                             *(float *)(actor + 0x70), step * 0.10471976f);
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= -3.1415927f)
            *(float *)(actor + 0x70) += 6.2831855f;
        if (*(float *)(target + 0x64) - 101.0f > *(float *)(actor + 0x64))
            within = 0;
        if (*(float *)(target + 0x64) + 101.0f < *(float *)(actor + 0x64))
            within = 0;
        distance = (int)(*(float *)(actor + 0x68) - *(float *)(target + 0x68));
        distance = __builtin_abs(distance);
        *(float *)(actor + 0xa4) -= step;
        if (actor[0x1042] == 0 && distance > *(float *)(actor + 0x80) * 120.00001f) {
            if (actor[0x94] == 0x14)
                fn_800FE8D8(actor, 1, 1, 1, 0);
            else
                fn_800FE8D8(actor, 1, 1, 5, 0);
            return;
        }
        if (actor[0x7d4] == 0 && (actor[0x94] == 8 || actor[0x94] == 0x81)) {
            fn_800FE8D8(actor, 1, 12, 2, 0);
            return;
        }
        if ((*(unsigned int *)(actor + 0x1040) & 0x00ffff00u) == 0x10000 && within) {
            fn_800133F8(actor, 1);
            return;
        }
        if (distance >= actor[0x1042] * 110.0f + 240.00002f + 30.000002f) {
            *(float *)(actor + 0xa8) -= step;
            if (*(float *)(actor + 0xa8) <= 0.0f) {
                *(float *)(actor + 0xa8) = fn_8019D6A4() * 200.0f +
                                            (*(unsigned short *)(actor + 0x98) & 7) * 60;
                fn_80129E1C(actor, 9, 0);
            }
            if (within)
                fn_800FE8D8(actor, 1, 1, 1, 0);
        } else if (fn_800137E0(actor, 0) &&
                   distance < *(float *)(actor + 0x80) * 120.00001f + actor[0x1042] * 120.00001f - 30.000002f) {
            fn_800FE8D8(actor, 1, 1, 2, 0);
        } else {
            if (actor[0x1042] == 2) {
                if (actor[0x1043] == 0) {
                    if (target[0x2936] == 0)
                        fn_800FE8C0(actor, 1, 0x17);
                } else {
                    if (target[0x2937] == 0)
                        fn_800FE8C0(actor, 1, 0x17);
                }
            }
            if (fn_80013800(actor, 0) == 0 && actor[0x1042] == 0 &&
                *(float *)(actor + 0xa4) <= 30.0f)
                fn_800133F8(actor, 1);
        }
        break;
    }
}

extern unsigned char lbl_802C6280[];

extern const float lbl_801F71CC[];

extern const float lbl_801F71D0[];

extern const float lbl_801F71D4[];

extern int fn_800E95A8(void *, void *);

extern float fn_800E90A4(float *, float *);

int fn_8000DD44(unsigned char *actor)
{
    unsigned char *target = lbl_802C6280;
    float distance, limit;
    if (fn_800E95A8(actor, target)) {
        distance = fn_800E90A4((float *)(actor + 0x60), (float *)(target + 0x60));
        limit = lbl_801F71CC[0];
        if (actor[0x94] == 8 || actor[0x94] == 0x81)
            limit *= lbl_801F71D0[0];
        if (distance <= limit) {
            if (*(float *)(target + 0x70) < lbl_801F71D4[0]) {
                if (*(float *)(actor + 0x70) > lbl_801F71D4[0])
                    return 1;
            } else {
                if (*(float *)(actor + 0x70) < lbl_801F71D4[0])
                    return 1;
            }
        }
    }
    return 0;
}

void fn_8000DE04(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80214860[][8], lbl_80214318[];
    extern const float lbl_802148C0[][4];
    extern const float lbl_801F71D8[], lbl_801F71DC[], lbl_801F71E0[], lbl_801F71E4[];
    extern const float lbl_801F71E8[], lbl_801F71EC[], lbl_801F71F0[], lbl_801F71F4[];
    extern const float lbl_801F71F8[], lbl_801F71FC[], lbl_801F7200[], lbl_801F7204[];
    extern const float lbl_801F7208[], lbl_801F720C[], lbl_801F7210[], lbl_801F7214[];
    extern const float lbl_801F7218[], lbl_801F721C[], lbl_801F7220[], lbl_801F7224[];
    extern const float lbl_801F7228[], lbl_801F722C[], lbl_801F7230[], lbl_801F7234[];
    extern const float lbl_801F7238[], lbl_801F723C[], lbl_801F7240[], lbl_801F7244[];
    extern const float lbl_801F7250[], lbl_801F7254[], lbl_801F7258[];
    extern int fn_8019D630(void);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A1780(void *, void *, float);
    extern float fn_800E93E8(float, float, float);
    extern int fn_8000DD44(unsigned char *);
    extern int fn_800FAC90(void *, int, float);
    extern void fn_800FAD58(int, void *);
    extern void *fn_800C513C(int, int, float *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE664(void *, unsigned char *);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern void fn_80018CF0(void *, int, int);
    extern void fn_800A26D0(void *);
    extern void fn_80018DA8(unsigned char *);
    extern void fn_800A0C40(void *, void *, int, float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800E9668(void *, float *);
    extern void fn_80012E44(void *, int);
    extern void fn_800A241C(void *, void (*)(void *, int), int);
    extern void fn_800A1924(void *, float *, float *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    float values[3], first[3], second[3];
    register float tail_value asm("fr0");
    float limit;
    register float velocity_scale asm("fr13");
    register float velocity_unit asm("fr12");
    int result;
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        if (actor[0x7d4] == 0 && (actor[0x94] == 8 || actor[0x94] == 0x81)) {
            fn_800FE8D8(actor, 1, 12, 2, 0);
            break;
        }
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F71D8[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F71DC[0];
        actor[0x93] = fn_8019D630() & 3;
        if (actor[0x94] == 8 || actor[0x94] == 0x81) {
            actor[0x93] += 4;
            *(unsigned int *)(actor + 0x17c) &= ~0x00c00000U;
            *(unsigned int *)(actor + 0x17c) |= 0x4000;
            *(unsigned int *)(actor + 0x17c) &= ~0x8000U;
            if (actor[0x93] & 1)
                fn_800E348C(actor, 0x4a, 0, 0x10, 4);
            else
                fn_800E348C(actor, 0x4c, 0, 0x10, 4);
            values[0] = lbl_801F71D8[0];
            if (actor[0x93] & 1)
                values[1] = lbl_801F71E0[0];
            else
                values[1] = lbl_801F71E4[0];
            if (*(float *)(actor + 0x2ec) > lbl_801F71E8[0])
                values[2] = lbl_801F71EC[0];
            else
                values[2] = lbl_801F71F0[0];
            if (actor[0x94] == 0x81)
                actor[0x830] = 0xf0;
        } else {
            if (actor[0x93] & 1)
                fn_800E348C(actor, 0xc, 0, 0x10, 4);
            else
                fn_800E348C(actor, 0xd, 0, 0x10, 4);
            values[0] = lbl_801F71D8[0];
            if (actor[0x93] & 1)
                values[1] = lbl_801F71F4[0];
            else
                values[1] = lbl_801F71E4[0];
            if (*(float *)(actor + 0x2ec) > lbl_801F71E8[0])
                values[2] = lbl_801F71F8[0];
            else
                values[2] = lbl_801F71FC[0];
        }
        fn_800A1780(actor, values, lbl_801F7200[0]);
        if (actor[0x1041] == 1)
            actor[0x830] = 0xff;
        *(short *)(actor + 0xfb4) = 0;
        *(float *)(actor + 0xa8) = lbl_801F7204[0];
        actor[0x796] = 0;
        actor[0x7d2] = 0;
        if (actor[0x94] == 8 || actor[0x94] == 0x81)
            actor[0x7d2] = 3;
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
            *(short *)(actor + 0x9c) = 0;
        else
            *(short *)(actor + 0x9c) = 1;
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        else if (fn_8000DD44(actor)) {
            limit = lbl_801F7208[0];
            if (actor[0x94] == 8 || actor[0x94] == 0x81)
                limit *= lbl_801F720C[0];
            if (fn_800FAC90(actor, actor[0x93], limit) > 0 ||
                ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) && *(short *)(actor + 0x9c)))
                actor[0x92] = 2;
        }
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step * lbl_801F7210[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F71DC[0])
            *(float *)(actor + 0x70) -= lbl_801F7214[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7218[0])
            *(float *)(actor + 0x70) += lbl_801F7214[0];
        *(float *)(actor + 0xa8) += step;
        if (*(float *)(actor + 0xa8) >= lbl_801F721C[0]) {
            *(float *)(actor + 0xa8) -= lbl_801F721C[0];
            values[0] = *(float *)(actor + 0x60) + lbl_801F71D8[0];
            values[1] = *(float *)(actor + 0x64) + lbl_801F7220[0];
            values[2] = *(float *)(actor + 0x68) + lbl_801F71D8[0];
            effect = fn_800C513C(0x119, 1, values);
            if (effect) {
                effect[0x24c] = actor[0x794];
                *(unsigned int *)(effect + 0x248) |= 0x40000;
                *(float *)(effect + 0x40) += lbl_802148C0[actor[0x7d2]][0];
                *(float *)(effect + 0x44) += lbl_802148C0[actor[0x7d2]][1];
                if (*(float *)(actor + 0x70) < lbl_801F71E8[0])
                    *(float *)(effect + 0x48) -= lbl_802148C0[actor[0x7d2]][2];
                else
                    *(float *)(effect + 0x48) += lbl_802148C0[actor[0x7d2]][2];
                *(float *)(effect + 0x5c) = lbl_801F7224[0];
                if (*(float *)(actor + 0x70) < lbl_801F71E8[0]) {
                    velocity_scale = lbl_801F7228[0];
                    velocity_unit = lbl_801F722C[0];
                    *(float *)(effect + 0x74) = -lbl_802148C0[actor[0x7d2]][3] * velocity_scale * velocity_unit;
                    tail_value = lbl_802148C0[actor[0x7d2]][3];
                } else {
                    velocity_scale = lbl_801F7228[0];
                    velocity_unit = lbl_801F722C[0];
                    *(float *)(effect + 0x74) = lbl_802148C0[actor[0x7d2]][3] * velocity_scale * velocity_unit;
                    tail_value = -lbl_802148C0[actor[0x7d2]][3];
                }
                *(float *)(effect + 0x7c) = tail_value * velocity_scale * velocity_unit;
                /* Keep the following effect initialization after the velocity store. */
                asm("" : : : "memory");
                *(float *)(effect + 0x9c) = lbl_801F7230[0];
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                actor[0x7d2]++;
            }
        }
        if (actor[0x94] != 8 && actor[0x94] != 0x81) {
            float frame = *(float *)(actor + 0xf4);
            if (actor[0x93] & 1) {
                if (frame == lbl_801F7234[0] || frame == lbl_801F71E4[0])
                    fn_80129E1C(actor, 0xe, 0);
            } else {
                if (frame == lbl_801F7234[0] || frame == lbl_801F7238[0])
                    fn_80129E1C(actor, 0xf, 0);
            }
        }
        break;
    case 2:
        fn_80129E1C(actor, 0, 0);
        if (*(float *)(actor + 0x2ec) < lbl_801F71E8[0])
            *(float *)(actor + 0x70) = lbl_801F71D8[0];
        else
            *(float *)(actor + 0x70) = lbl_801F71DC[0];
        actor[0x7d0]++;
        if (actor[0x94] == 8 || actor[0x94] == 0x81) {
            fn_800FE664(actor, lbl_80214860[actor[0x93]]);
        } else {
            fn_800FE664(actor, lbl_80214860[actor[0x93]]);
            switch (actor[0x93]) {
            case 0: fn_80018CF0(actor, 1, 1); break;
            case 1: break;
            case 2: fn_80018CF0(actor, 0, 1); break;
            case 3: fn_80018CF0(actor, 1, 1); break;
            }
        }
        if (actor[0x93] == 2)
            fn_80018CF0(actor, 0, 1);
        actor[0x92]++;
        *(short *)(actor + 0xfb4) = 0;
        actor[0x796] = 0;
        /* fall through */
    case 3:
        if (fn_800FE6DC(actor, lbl_80214860[actor[0x93]], actor[0x796])) {
            limit = lbl_801F7208[0];
            if (actor[0x94] == 8 || actor[0x94] == 0x81)
                limit *= lbl_801F720C[0];
            result = fn_800FAC90(actor, actor[0x93], limit);
            if (result > 0) {
                if (actor[0x796] == 0)
                    fn_800FAD58(result, actor);
                actor[0x796] = 1;
                if (actor[0x94] == 8 || actor[0x94] == 0x81) {
                    if (actor[0x1041] == 1)
                        fn_800A26D0(actor);
                    fn_80018DA8(actor);
                    values[1] = *(float *)(actor + 0x7c) * lbl_801F723C[0];
                    values[0] = lbl_801F71D8[0];
                    values[2] = lbl_801F71D8[0];
                    fn_800A0C40(actor, values, 1, lbl_801F7240[0]);
                    actor[0x830] = 0;
                } else {
                    *(float *)(actor + 0x7c8) -= lbl_801F7244[0];
                    actor[0x92] = 4;
                }
            } else {
                fn_800DD9A0(actor, lbl_80214318 + actor[0x93] * 0x38);
                if (actor[0x94] == 8 || actor[0x94] == 0x81) {
                    fn_800DD9A0(actor, lbl_80214318 + 0x230);
                    fn_800DD9A0(actor, lbl_80214318 + 0x310);
                }
            }
        }
        if ((float)(int)lbl_80214860[actor[0x93]][1] < *(float *)(actor + 0xf4)) {
            actor[0x830] = 0;
            if (actor[0x1041] == 1)
                fn_800A26D0(actor);
        }
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (actor[0x796] == 0)
                *(float *)(actor + 0x7c8) += lbl_801F7244[0];
            actor[0x796] = 0;
            if (actor[0x1041] == 1)
                fn_800A26D0(actor);
            fn_80018CF0(actor, 0, 0);
            if (actor[0x94] == 8 || actor[0x94] == 0x81) {
                *(unsigned int *)(actor + 0x7a8) &= ~0x100U;
                *(float *)(actor + 0x7dc) = lbl_801F71D8[0];
                if (*(float *)(actor + 0x7c8) >= lbl_801F7250[0])
                    fn_800FE8C0(actor, 1, 0x10);
                else
                    fn_800FE8D8(actor, 1, 1, 3, 0);
            } else {
                fn_800FE8D8(actor, 1, 1, 3, 0);
            }
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (actor[0x94] == 0x14)
            *(float *)(actor + 0x7ec) = step * lbl_801F7254[0];
        break;
    case 4:
        switch (actor[0x93]) {
        case 0: fn_800E348C(actor, 0x38, 0, 0x10, 1); break;
        case 1: fn_800E348C(actor, 0x36, 0, 0x10, 1); break;
        case 2: fn_800E348C(actor, 0x39, 0, 0x10, 1); break;
        case 3: fn_800E348C(actor, 0x37, 0, 0x10, 1); break;
        }
        if (actor[0x93] != 1)
            fn_80018CF0(actor, 1, 1);
        fn_800A241C(actor, fn_80012E44, 0x708);
        actor[0x830] = 0;
        fn_80018DA8(actor);
        values[1] = *(float *)(actor + 0x7c) * lbl_801F723C[0];
        values[0] = lbl_801F71D8[0];
        values[2] = lbl_801F71D8[0];
        fn_800A0C40(actor, values, 1, lbl_801F7240[0]);
        first[0] = lbl_801F71D8[0];
        first[1] = lbl_801F71E4[0];
        first[2] = lbl_801F71D8[0];
        second[0] = lbl_801F71E4[0];
        second[1] = lbl_801F71D8[0];
        second[2] = lbl_801F7258[0];
        fn_800A1924(actor, first, second, 4, 1);
        actor[0x92]++;
        /* fall through */
    case 5:
        if (fn_800E36CC(actor)) {
            actor[0x796] = 0;
            actor[0x830] = 0;
            fn_800FE8C0(actor, 1, 7);
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    }
}

void fn_8000EA0C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802144D8[];
    extern const float lbl_801F725C[], lbl_801F7260[], lbl_801F7264[];
    extern const float lbl_801F7268[], lbl_801F726C[], lbl_801F7270[];
    extern const float lbl_801F7274[], lbl_801F7278[], lbl_801F727C[];
    extern const float lbl_801F7280[], lbl_801F7284[], lbl_801F7288[];
    extern const float lbl_801F728C[], lbl_801F7290[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800A1780(void *, void *, float);
    extern float fn_800E93E8(float, float, float);
    extern float fn_800E9F74(float, int);
    extern void fn_800E9668(void *, float *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern int fn_800FAC90(void *, int, float);
    extern void fn_800A26D0(void *);
    extern void fn_800FAD58(int, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    float values[3];
    float limit;
    int result;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0xd, 0, 0x10, 6);
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F725C[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F7260[0];
        values[0] = lbl_801F725C[0];
        values[1] = lbl_801F7264[0];
        if (*(float *)(actor + 0x2ec) > lbl_801F7268[0])
            values[2] = lbl_801F726C[0];
        else
            values[2] = lbl_801F7270[0];
        fn_800A1780(actor, values, lbl_801F7274[0]);
        *(float *)(actor + 0xa4) = lbl_801F725C[0];
        actor[0x92]++;
        *(unsigned short *)(actor + 0xfb4) = 0;
        actor[0x796] = 0;
        /* fall through */
    case 1:
        *(float *)(actor + 0x70) += fn_800E93E8(
            *(float *)(actor + 0x70), *(float *)(actor + 0x2ec),
            step * lbl_801F7278[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F7260[0])
            *(float *)(actor + 0x70) -= lbl_801F727C[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7280[0])
            *(float *)(actor + 0x70) += lbl_801F727C[0];
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) + step, 2);
        if (*(float *)(actor + 0xa4) >= lbl_801F7264[0]) {
            unsigned char *context = lbl_803381B0;
            *(float *)(actor + 0xa4) = lbl_801F725C[0];
            *(unsigned int *)(context + 0xaac) |= 0x80000000u;
            target[0x28e4] = actor[0x1042];
            target[0x28e5] = actor[0x1043];
            *(float *)(target + 0x28d0) = *(float *)(actor + 0x64);
        } else {
            *(unsigned int *)(lbl_803381B0 + 0xaac) &= ~0x80000000u;
        }
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 0x12, 0, 0x10, 4);
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801F725C[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7260[0];
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 4:
        fn_800E348C(actor, 0x13, 0, 0x11, 2);
        *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        actor[0x796] = 0;
        *(float *)(actor + 0xa4) = lbl_801F725C[0];
        *(float *)(actor + 0xa8) = lbl_801F7284[0];
        fn_80129E1C(actor, 0xc, 0);
        actor[0x92]++;
        /* fall through */
    case 5:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0xa8) * step, *(float *)(actor + 0x70));
        *(float *)(actor + 0xa4) += step;
        *(float *)(actor + 0xa8) -= step;
        limit = lbl_801F7288[0];
        if (actor[0x94] == 8 || actor[0x94] == 0x81)
            limit *= lbl_801F728C[0];
        result = fn_800FAC90(actor, 0, limit);
        if (result > 0) {
            if (actor[0x1041] == 1)
                fn_800A26D0(actor);
            if (actor[0x796] == 0)
                fn_800FAD58(result, actor);
            actor[0x796] = 1;
            actor[0x92] = 6;
        } else {
            if (actor[0x796] != 0) {
                *(unsigned int *)(actor + 0x8c) |= 0x02100000;
                fn_800FE8C0(actor, 1, 0x16);
            } else if (*(float *)(actor + 0xa4) >= lbl_801F7264[0] || *(float *)(actor + 0xa8) <= lbl_801F725C[0]) {
                actor[0x92] = 7;
            } else {
                fn_800DD9A0(actor, lbl_802144D8);
            }
        }
        break;
    case 6:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0xa8) * step, *(float *)(actor + 0x70));
        *(float *)(actor + 0xa4) += step;
        *(float *)(actor + 0xa8) -= step;
        if (*(float *)(actor + 0xa4) >= lbl_801F7264[0] || *(float *)(actor + 0xa8) <= lbl_801F725C[0])
            actor[0x92]++;
        break;
    case 7:
        fn_800E348C(actor, 0x14, 0, 0x10, 4);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        actor[0x796] = 0;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        actor[0x92]++;
        /* fall through */
    case 8:
        if (fn_800E36CC(actor)) {
            if (actor[0x1041] == 1)
                fn_800A26D0(actor);
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7290[0] && actor[0x7e7] == 0)
                actor[0x7e7] |= 1;
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7290[0] && actor[0x7e7] == 0)
                fn_800FE8C0(actor, 1, 8);
            else if (actor[0x1042] != 0)
                fn_800FE8C0(actor, 1, 0);
            else
                fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_8000EFD8(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F7294[], lbl_801F7298[], lbl_801F729C[];
    extern const float lbl_801F72A0[], lbl_801F72A4[], lbl_801F72A8[];
    extern const float lbl_801F72AC[], lbl_801F72B0[], lbl_801F72B4[], lbl_801F72B8[];
    extern unsigned char lbl_80214510[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800A26D0(void *);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 3, 0, 0x10, 6);
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801F7294[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7298[0];
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = lbl_801F729C[0];
        *(float *)(actor + 0x7f0) = lbl_801F72A0[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000101u;
        if (*(float *)(actor + 0x70) <= lbl_801F72A4[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000101u;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000101u;
        actor[0x92]++;
        /* fall through */
    case 1:
        if (*(float *)(actor + 0x7ec) > lbl_801F7294[0])
            *(float *)(actor + 0x7ec) += step * lbl_801F72A8[0];
        else
            *(float *)(actor + 0x7ec) += step * lbl_801F72AC[0];
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0xf4) > lbl_801F72B0[0])
            actor[0x92]++;
        fn_800E36CC(actor);
        break;
    case 2:
        fn_800E348C(actor, 0x16, 0, 0x11, 6);
        actor[0x92]++;
        /* fall through */
    case 3:
        if (*(float *)(actor + 0x7ec) > lbl_801F7294[0])
            *(float *)(actor + 0x7ec) += step * lbl_801F72A8[0];
        else
            *(float *)(actor + 0x7ec) += step * lbl_801F72AC[0];
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x7ec) <= step * lbl_801F72B4[0])
            actor[0x92]++;
        fn_800E36CC(actor);
        break;
    case 4:
        *(unsigned int *)(actor + 0x7a8) |= 0x40;
        *(float *)(actor + 0x7ec) = step * lbl_801F72B8[0];
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 5:
        fn_800E348C(actor, 0x17, 0, 0x10, 6);
        if (actor[0x94] == 0x14)
            fn_80129E1C(actor, 0x35, 0);
        else
            fn_80129E1C(actor, 2, 0);
        actor[0x92]++;
        /* fall through */
    case 6:
        *(float *)(actor + 0x7ec) += step * lbl_801F72A8[0];
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 7:
        fn_800E348C(actor, 0x18, 0, 0x10, 6);
        fn_80129E1C(actor, 0xd, 0);
        *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        actor[0x796] = 0;
        *(float *)(actor + 0x7f0) = lbl_801F72B4[0];
        actor[0x92]++;
        /* fall through */
    case 8:
        fn_800E36CC(actor);
        if (actor[0x796] == 0)
            fn_800DD9A0(actor, lbl_80214510);
        else
            *(unsigned int *)(actor + 0x8c) |= 0x8000u;
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F7294[0]) {
            *(unsigned int *)(actor + 0x8c) |= 0x8000u;
            *(unsigned int *)(actor + 0x7a8) &= ~0x40u;
            if (actor[0x1041] == 1)
                fn_800A26D0(actor);
            fn_800FE8C0(actor, 1, 1);
        } else {
            *(float *)(actor + 0x7ec) += step * lbl_801F72A8[0];
        }
        break;
    }
}

void fn_8000F3E0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F72BC[], lbl_801F72C0[], lbl_801F72C4[];
    extern const float lbl_801F72C8[], lbl_801F72D0[], lbl_801F72D4[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int variant = *(unsigned short *)(actor + 0x98) & 7;
    unsigned int animation = (*(unsigned short *)(actor + 0x98) & 3) + 3;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 3, variant, 0x10, animation);
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < lbl_801F72BC[0])
            *(float *)(actor + 0x70) = lbl_801F72C0[0];
        else
            *(float *)(actor + 0x70) = lbl_801F72C4[0];
        *(float *)(actor + 0x7ec) = lbl_801F72C8[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100u;
        if (*(float *)(actor + 0x70) <= lbl_801F72BC[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000100u;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100u;
        actor[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F72C0[0]) {
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + 20.0f)
                actor[0x7e7] |= 1;
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + 20.0f && actor[0x7e7] == 0)
                fn_800FE8C0(actor, 1, 8);
            else if (actor[0x1042])
                fn_800FE8C0(actor, 1, 0);
            else
                fn_800FE8C0(actor, 1, 1);
        } else {
            *(float *)(actor + 0x7ec) += step *
                (*(float *)(actor + 0x7ec) > lbl_801F72C0[0] ? lbl_801F72D0[0] : lbl_801F72D4[0]);
        }
        break;
    }
}

void fn_8000F5C8(unsigned char *actor)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801F72D8[];

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x27, 0, 0, 2);
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(float *)(actor + 0x7DC) <= lbl_801F72D8[0]) {
                if (actor[0x94] == 0x4C && actor[0x7D5])
                    fn_800FE8C0(actor, 1, 0x1E);
                else
                    fn_800FE8C0(actor, 1, 1);
            } else {
                fn_800FE8C0(actor, 1, 7);
            }
        }
        break;
    }
}

void fn_8000F6AC(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F72DC[], lbl_801F72E0[], lbl_801F72E4[];
    extern const float lbl_801F72E8[], lbl_801F72EC[], lbl_801F72F0[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A26D0(void *);
    extern void fn_800A1924(void *, float *, float *, int, int);
    extern void fn_800A0C40(void *, void *, int, float);
    extern void fn_80018CF0(void *, int, int);
    extern void fn_800A1B68(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int variant = *(unsigned short *)(actor + 0x98) & 3;
    unsigned int offset = variant * 15;
    unsigned int animation = variant + 4;
    float first[3], second[3];

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x2b, offset, 1, animation);
        if (actor[0x94] == 0x14)
            fn_80129E1C(actor, 0x3b, 0);
        else
            fn_80129E1C(actor, 7, 0);
        if (*(float *)(actor + 0x7dc) <= lbl_801F72DC[0])
            *(float *)(actor + 0x7dc) = lbl_801F72E0[0];
        *(unsigned int *)(actor + 0x7a8) |= 0x100;
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        *(unsigned int *)(actor + 0x7a8) &= ~0x10U;
        actor[0x830] = 0;
        actor[0x277] = 0xff;
        *(unsigned int *)(actor + 0x8c) = (*(unsigned int *)(actor + 0x8c) & ~0x10U) | 0x9700;
        first[1] = lbl_801F72E4[0];
        second[0] = lbl_801F72E4[0];
        second[2] = lbl_801F72E8[0];
        first[0] = lbl_801F72DC[0];
        first[2] = lbl_801F72DC[0];
        second[1] = lbl_801F72DC[0];
        fn_800A1924(actor, first, second, 4, 1);
        first[1] = *(float *)(actor + 0x7c) * lbl_801F72EC[0];
        first[0] = lbl_801F72DC[0];
        first[2] = lbl_801F72DC[0];
        fn_800A0C40(actor, first, 1, lbl_801F72F0[0]);
        fn_80018CF0(actor, 1, 1);
        actor[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x7dc) -= step;
        if (*(float *)(actor + 0x7dc) <= lbl_801F72DC[0]) {
            fn_800A26D0(actor);
            fn_800A1B68(actor);
            *(float *)(actor + 0x7dc) = lbl_801F72DC[0];
            *(unsigned int *)(actor + 0x7a8) &= ~0x100U;
            fn_80018CF0(actor, 0, 0);
            fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_8000F8C4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F72F4[], lbl_801F72F8[], lbl_801F72FC[];
    extern const float lbl_801F7300[], lbl_801F7304[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int variant = *(unsigned short *)(actor + 0x98) & 3;
    unsigned int animation = variant + 2;

    switch (actor[0x92]) {
    case 0:
        *(float *)(actor + 0xa4) = lbl_801F72F4[0];
        actor[0x93] = animation;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(float *)(actor + 0x7ec) = lbl_801F72F8[0];
        /* fall through */
    case 1:
        fn_800E348C(actor, 4, variant, 0, actor[0x93]);
        actor[0x7e7] = 1;
        *(unsigned int *)(actor + 0x7e8) = 0x80000000u;
        *(float *)(actor + 0x64) -= lbl_801F72FC[0];
        actor[0x92] = 2;
        /* fall through */
    case 2:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F7300[0]) {
            fn_800FE8C0(actor, 1, 1);
        } else {
            *(float *)(actor + 0x7ec) += step * lbl_801F7304[0];
        }
        break;
    }
}

void fn_8000FA10(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F7308[], lbl_801F730C[], lbl_801F7310[];
    extern const float lbl_801F7314[], lbl_801F7318[], lbl_801F731C[];
    extern const float lbl_801F7320[], lbl_801F7324[], lbl_801F7328[], lbl_801F732C[];
    extern const float lbl_801F7330[], lbl_801F7338[], lbl_801F733C[], lbl_801F7340[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_80018CF0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned int variant = *(unsigned short *)(actor + 0x98) & 3;
    unsigned int animation = variant + 4;
    unsigned int offset = variant * 3;
    float delta;
    float launch;

    switch (actor[0x92]) {
    case 0:
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F7308[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F730C[0];
        actor[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        delta = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * lbl_801F7310[0]);
        *(float *)(actor + 0x70) += delta;
        while (*(float *)(actor + 0x70) >= lbl_801F730C[0])
            *(float *)(actor + 0x70) -= lbl_801F7314[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7318[0])
            *(float *)(actor + 0x70) += lbl_801F7314[0];
        if (delta <= lbl_801F7308[0])
            actor[0x92]++;
        break;
    case 2:
        if (actor[0x94] == 8 || actor[0x94] == 0x81)
            fn_800E348C(actor, 0x44, offset, 1, 8);
        else if (actor[0x94] == 0x14)
            fn_800E348C(actor, 0x77, offset, 1, 4);
        else if (actor[0x94] == 0 || actor[0x94] == 0xc2 || actor[0x94] == 0xc3) {
            if (actor[0x95] == 2) {
                fn_800E348C(actor, 0x74, offset, 1, 12);
                fn_80018CF0(actor, 1, 1);
            } else {
                fn_800E348C(actor, 8, offset, 1, 8);
            }
        } else {
            fn_800E348C(actor, 8, offset, 1, 8);
        }
        (*(unsigned short *)(target + 0x28e6))++;
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) -= step;
        if (*(float *)(actor + 0xa4) <= lbl_801F7308[0])
            actor[0x92]++;
        break;
    case 4:
        fn_800E348C(actor, 3, 0, 0, animation);
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < lbl_801F731C[0])
            *(float *)(actor + 0x70) = lbl_801F7308[0];
        else
            *(float *)(actor + 0x70) = lbl_801F730C[0];
        if (actor[0x93] != 1) {
            launch = lbl_801F7320[0];
            launch += lbl_801F7324[0];
            *(float *)(actor + 0x7ec) = launch * lbl_801F7328[0];
            *(float *)(actor + 0x7f0) = lbl_801F732C[0];
        } else {
            launch = lbl_801F7320[0];
            launch += lbl_801F7324[0];
            *(float *)(actor + 0x7ec) = launch * lbl_801F7328[0];
        }
        *(unsigned int *)(actor + 0x7e8) = 0x80000100u;
        if (*(float *)(actor + 0x70) <= lbl_801F731C[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000100u;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100u;
        actor[0x92]++;
        /* fall through */
    case 5:
        if (*(float *)(actor + 0x7ec) <= step * lbl_801F7330[0]) {
            fn_800E348C(actor, 4, 0, 0, 6);
            actor[0x92] = 6;
        }
        /* fall through */
    case 6:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F7308[0]) {
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + 20.0f)
                actor[0x7e7] |= 1;
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + 20.0f && actor[0x7e7] == 0)
                fn_800FE8C0(actor, 1, 8);
            else if (actor[0x1042])
                fn_800FE8C0(actor, 1, 0);
            else
                fn_800FE8C0(actor, 1, 1);
        } else {
            if (*(float *)(actor + 0x7ec) > lbl_801F7308[0]) {
                *(float *)(actor + 0x7ec) += step * lbl_801F7338[0];
            } else {
                *(float *)(actor + 0x7ec) += step * lbl_801F733C[0];
                if (actor[0x93] != 1)
                    *(float *)(actor + 0x7f0) = lbl_801F7340[0];
            }
        }
        break;
    }
}

void fn_8000FEE0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F7344[], lbl_801F7348[], lbl_801F734C[];
    extern const float lbl_801F7350[], lbl_801F7354[], lbl_801F7358[];
    extern const float lbl_801F735C[], lbl_801F7368[], lbl_801F736C[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E9F74(float, int);
    extern void fn_800133F8(unsigned char *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int abs(int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float decrement = step * lbl_801F7344[0];
    unsigned char *target = lbl_802C6280;
    int distance;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 7, 0, 0, 3);
        *(float *)(actor + 0xa4) = lbl_801F7348[0];
        if (*(short *)(actor + 0x1052) <= 0)
            *(short *)(actor + 0x1052) = 600;
        *(short *)(actor + 0x1050) = 12000;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        actor[0x7d1]++;
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor)) {
            fn_800133F8(actor, 0);
            break;
        }
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
            *(float *)(actor + 0x70), step * lbl_801F734C[0] * 2.0f);
        while (*(float *)(actor + 0x70) >= lbl_801F7350[0])
            *(float *)(actor + 0x70) -= lbl_801F7354[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7358[0])
            *(float *)(actor + 0x70) += lbl_801F7354[0];
        distance = (int)(*(float *)(actor + 0x68) - *(float *)(target + 0x68));
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) + step, 2);
        distance = abs(distance);
        if (*(float *)(actor + 0xa4) >= lbl_801F735C[0] || (float)distance >= lbl_801F7368[0]) {
            actor[0x830] = 0;
            if ((float)distance <= *(float *)(actor + 0x80) * lbl_801F736C[0]) {
                if (actor[0x94] == 0x81)
                    fn_800FE8C0(actor, 1, 0xd);
                else
                    fn_800133F8(actor, 0);
            } else {
                fn_800FE8C0(actor, 1, 1);
            }
        }
        *(short *)(actor + 0x1052) -= (int)decrement;
        if (*(short *)(actor + 0x1052) <= 0)
            fn_800133F8(actor, 0);
        break;
    }
}

void fn_800101AC(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800A26D0(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern int abs(int);
    unsigned char *target = lbl_802C6280;
    unsigned int variant = *(unsigned short *)(actor + 0x98) & 7;
    unsigned int animation = (*(unsigned short *)(actor + 0x98) & 3) + 3;
    int distance;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 2, 0, 1, 2);
        *(unsigned int *)(actor + 0x8c) = (*(unsigned int *)(actor + 0x8c) | 0x100000) & ~0x8000u;
        *(float *)(actor + 0xa4) = 0.0f;
        actor[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = 3.1415927f;
        else
            *(float *)(actor + 0x2ec) = 0.0f;
        *(float *)(actor + 0x70) += fn_800E93E8(
            *(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * 0.20943952f);
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= -3.1415927f)
            *(float *)(actor + 0x70) += 6.2831855f;
        fn_800FE808(actor, step * 4.0f, *(float *)(actor + 0x70));
        *(float *)(actor + 0xa4) += step;
        distance = (int)(*(float *)(actor + 0x68) - *(float *)(target + 0x68));
        distance = abs(distance);
        if (*(float *)(actor + 0xa4) >= 120.0f || (float)distance >= 300.0f ||
            (*(unsigned int *)(actor + 0x174) & 0x20))
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 3, variant, 0x10, animation);
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = 12.0f;
        *(unsigned int *)(actor + 0x7e8) = 0x80000100u;
        if (*(float *)(actor + 0x70) <= 1.5707964f)
            *(unsigned int *)(actor + 0x7e8) = 0x82000100u;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100u;
        if (*(float *)(actor + 0x70) < 1.5707964f)
            *(float *)(actor + 0x70) = 0.0f;
        else
            *(float *)(actor + 0x70) = 3.1415927f;
        if (actor[0x1041] == 2)
            fn_800A26D0(actor);
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= 0.0f) {
            *(unsigned int *)(actor + 0x8c) &= ~0x100000u;
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + 20.0f)
                actor[0x7e7] |= 1;
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + 20.0f && actor[0x7e7] == 0)
                fn_800FE8C0(actor, 1, 8);
            else if (actor[0x1042])
                fn_800FE8C0(actor, 1, 0);
            else
                fn_800FE8C0(actor, 1, 1);
        } else {
            if (*(float *)(actor + 0x7ec) > 0.0f) {
                *(float *)(actor + 0x7ec) += step * 1.4f;
            } else {
                *(float *)(actor + 0xb0) = 0.0f;
                *(unsigned int *)(actor + 0x8c) = (*(unsigned int *)(actor + 0x8c) & ~0x100000u) | 0x8000;
                actor[0x9a] = 9;
                *(float *)(actor + 0x7ec) = 0.0f;
                *(unsigned int *)(actor + 0x7e8) = 0;
                actor[0x7e7] = 0;
                fn_800FE8C0(actor, 1, 1);
            }
        }
        break;
    }
}

void fn_800105C0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F73AC[], lbl_801F73B0[], lbl_801F73B4[];
    extern const float lbl_801F73B8[], lbl_801F73BC[], lbl_801F73C0[];
    extern const float lbl_801F73D0[], lbl_801F73CC[], lbl_801F73D8[], lbl_801F73DC[];
    extern const float lbl_801F73E0[], lbl_801F73E8[], lbl_801F73EC[], lbl_801F73F0[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern const float lbl_801F73C4[], lbl_801F73C8[], lbl_801F73D4[];
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_80018CF0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned int variant = *(unsigned short *)(actor + 0x98) & 3;
    unsigned int animation = variant + 4;
    unsigned int offset = variant * 3;
    float delta;
    float launch;

    switch (actor[0x92]) {
    case 0:
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F73AC[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F73B0[0];
        actor[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        delta = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * lbl_801F73B4[0]);
        *(float *)(actor + 0x70) += delta;
        while (*(float *)(actor + 0x70) >= lbl_801F73B0[0])
            *(float *)(actor + 0x70) -= lbl_801F73B8[0];
        while (*(float *)(actor + 0x70) <= lbl_801F73BC[0])
            *(float *)(actor + 0x70) += lbl_801F73B8[0];
        if (delta <= lbl_801F73AC[0])
            actor[0x92]++;
        break;
    case 2:
        if (actor[0x94] == 8 || actor[0x94] == 0x81)
            fn_800E348C(actor, 0x44, offset, 1, 8);
        else if (actor[0x94] == 0x14) {
            fn_800E348C(actor, 0x77, offset, 1, 4);
            fn_80129E1C(actor, 0x42, 0);
        } else if (actor[0x94] == 0 || actor[0x94] == 0xc2 || actor[0x94] == 0xc3) {
            if (actor[0x95] == 2) {
                fn_800E348C(actor, 0x74, offset, 1, 12);
                fn_80018CF0(actor, 1, 1);
            } else {
                fn_800E348C(actor, 8, offset, 1, 8);
            }
        } else {
            fn_800E348C(actor, 8, offset, 1, 8);
        }
        (*(unsigned short *)(target + 0x28e6))++;
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) -= step;
        if (*(float *)(actor + 0xa4) <= lbl_801F73AC[0])
            actor[0x92]++;
        break;
    case 4:
        fn_800E348C(actor, 3, 0, 0, animation);
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < lbl_801F73C0[0])
            *(float *)(actor + 0x70) = lbl_801F73AC[0];
        else
            *(float *)(actor + 0x70) = lbl_801F73B0[0];
        if (actor[0x93] != 1) {
            launch = *(float *)(actor + 0xa50) - *(float *)(actor + 0x64);
            launch -= lbl_801F73C4[0];
            if (launch < lbl_801F73AC[0])
                launch = lbl_801F73AC[0];
            launch /= lbl_801F73C8[0];
            launch = launch * lbl_801F73CC[0] + lbl_801F73D0[0];
            if (launch > lbl_801F73D4[0])
                launch = lbl_801F73D4[0];
            *(float *)(actor + 0x7ec) = launch * lbl_801F73D8[0];
            *(float *)(actor + 0x7f0) = lbl_801F73DC[0];
        } else {
            launch = *(float *)(actor + 0xa94) - *(float *)(actor + 0x64);
            launch -= lbl_801F73C4[0];
            if (launch < lbl_801F73AC[0])
                launch = lbl_801F73AC[0];
            launch /= lbl_801F73C8[0];
            launch = launch * lbl_801F73CC[0] + lbl_801F73D0[0];
            if (launch > lbl_801F73D4[0])
                launch = lbl_801F73D4[0];
            *(float *)(actor + 0x7ec) = launch * lbl_801F73D8[0];
        }
        *(unsigned int *)(actor + 0x7e8) = 0x80000100u;
        if (*(float *)(actor + 0x70) <= lbl_801F73C0[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000100u;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100u;
        actor[0x92]++;
        /* fall through */
    case 5:
        if (*(float *)(actor + 0x7ec) <= step * lbl_801F73E0[0]) {
            fn_800E348C(actor, 4, 0, 0, 6);
            actor[0x92] = 6;
        }
        /* fall through */
    case 6:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F73AC[0]) {
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + 20.0f)
                actor[0x7e7] |= 1;
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + 20.0f && actor[0x7e7] == 0)
                fn_800FE8C0(actor, 1, 8);
            else if (actor[0x1042])
                fn_800FE8C0(actor, 1, 0);
            else
                fn_800FE8C0(actor, 1, 1);
        } else {
            if (*(float *)(actor + 0x7ec) > lbl_801F73AC[0]) {
                *(float *)(actor + 0x7ec) += step * lbl_801F73E8[0];
            } else {
                *(float *)(actor + 0x7ec) += step * lbl_801F73EC[0];
                if (actor[0x93] != 1)
                    *(float *)(actor + 0x7f0) = lbl_801F73F0[0];
            }
        }
        break;
    }
}

void fn_80010B38(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F73F4[], lbl_801F73F8[], lbl_801F73FC[];
    extern const float lbl_801F7400[], lbl_801F7404[], lbl_801F7410[];
    extern const float lbl_801F7414[], lbl_801F7418[], lbl_801F741C[];
    extern const float lbl_801F7420[], lbl_801F7424[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    float delta;

    switch (actor[0x92]) {
    case 0:
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F73F4[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F73F8[0];
        actor[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        delta = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * lbl_801F73FC[0]);
        *(float *)(actor + 0x70) += delta;
        while (*(float *)(actor + 0x70) >= lbl_801F73F8[0])
            *(float *)(actor + 0x70) -= lbl_801F7400[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7404[0])
            *(float *)(actor + 0x70) += lbl_801F7400[0];
        if (delta <= lbl_801F73F4[0])
            actor[0x92]++;
        *(float *)(actor + 0x7b0) = *(float *)(actor + 0x64);
        break;
    case 2:
        if (actor[0x94] == 8 || actor[0x94] == 0x81)
            fn_800E348C(actor, 0x44, 0, 1, 4);
        else
            fn_800E348C(actor, 8, 0, 1, 4);
        *(float *)(actor + 0xa4) = (float)((*(unsigned short *)(target + 0x28e6) << 4) + 8);
        (*(unsigned short *)(target + 0x28e6))++;
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) -= step;
        if (*(float *)(actor + 0xa4) <= lbl_801F73F4[0]) {
            actor[0x92]++;
            if ((*(unsigned int *)(actor + 0x2fc) & 0xff000000u) != 0x7f000000u)
                fn_800FE8C0(actor, 1, 1);
        }
        break;
    case 4:
        fn_800E348C(actor, 3, 0, 0x80000000, 4);
        *(unsigned int *)(actor + 0x7a8) |= 0x40;
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < lbl_801F7410[0])
            *(float *)(actor + 0x70) = lbl_801F73F4[0];
        else
            *(float *)(actor + 0x70) = lbl_801F73F8[0];
        *(float *)(actor + 0x7ec) = lbl_801F7414[0];
        *(float *)(actor + 0x7f0) = lbl_801F73F4[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000000u;
        if (*(float *)(actor + 0x70) <= lbl_801F7410[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000000u;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000000u;
        actor[0x92]++;
        break;
    case 5:
        if (*(float *)(actor + 0x7ec) <= step * lbl_801F7418[0]) {
            fn_800E348C(actor, 4, 0, 0, 2);
            actor[0x92] = 6;
        }
        /* fall through */
    case 6:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F73F4[0]) {
            fn_800FE8C0(actor, 1, 1);
        } else {
            *(float *)(actor + 0x7ec) += step *
                (*(float *)(actor + 0x7ec) > lbl_801F73F4[0] ? lbl_801F741C[0] : lbl_801F7420[0]);
        }
        break;
    }
    if (*(float *)(actor + 0x7b0) - lbl_801F7424[0] >= *(float *)(actor + 0x64))
        *(unsigned int *)(actor + 0x7a8) &= ~0x40u;
}

void fn_80010F30(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F7428[], lbl_801F742C[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x3b, 0, 0, 4);
        *(unsigned int *)(actor + 0x8c) |= 0x02100000;
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 0x3c, 0, 1, 4);
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        break;
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0xaa8) & 0x40000000)) {
        *(unsigned int *)(actor + 0x8c) = (*(unsigned int *)(actor + 0x8c) & ~0x02100000U) | 0x8000;
        *(float *)(actor + 0x820) = *(float *)(target + 0x60);
        *(float *)(actor + 0x824) = *(float *)(target + 0x64) + lbl_801F7428[0];
        *(float *)(actor + 0x828) = *(float *)(target + 0x68);
        fn_800FE8C0(actor, 2, 3);
    }
    *(float *)(actor + 0x7ec) = step * lbl_801F742C[0];
}

void fn_8001108C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F7430[], lbl_801F7434[], lbl_801F7438[];
    extern const float lbl_801F743C[], lbl_801F7440[], lbl_801F7444[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800A1B68(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern unsigned int fn_8019D630(void);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800133F8(unsigned char *, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 9, 0, 0, 3);
        *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        if (actor[0x93]) {
            if (*(float *)(actor + 0x70) < lbl_801F7430[0])
                *(float *)(actor + 0x70) = lbl_801F7434[0];
            else
                *(float *)(actor + 0x70) = lbl_801F7438[0];
        } else {
            if (*(float *)(actor + 0x70) < lbl_801F7430[0])
                *(float *)(actor + 0x70) = lbl_801F7438[0];
            else
                *(float *)(actor + 0x70) = lbl_801F7434[0];
        }
        fn_800A1B68(actor);
        *(unsigned int *)(actor + 0x7a8) &= ~0x100u;
        *(float *)(actor + 0x7dc) = lbl_801F7438[0];
        actor[0x92]++;
        actor[0x93] = 0;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        fn_800FE808(actor, step * lbl_801F743C[0], *(float *)(actor + 0x70));
        break;
    case 2:
        fn_800E348C(actor, 10, 0, 4, 1);
        fn_80129E1C(actor, 6, 0);
        actor[0x92]++;
        /* fall through */
    case 3:
        if (fn_800E36CC(actor)) {
            fn_80129E1C(actor, 6, 0);
            actor[0x93]++;
            if (actor[0x93] > 4)
                actor[0x92] = 4;
            else
                actor[0x92] = 2;
        }
        fn_800FE808(actor, step * lbl_801F7440[0], *(float *)(actor + 0x70));
        break;
    case 4:
        fn_800E348C(actor, 11, 0, 0, 6);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        actor[0x92]++;
        /* fall through */
    case 5:
        fn_800FE808(actor, step * lbl_801F743C[0], *(float *)(actor + 0x70));
        if (fn_800E36CC(actor)) {
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7444[0] && actor[0x7e7] == 0)
                actor[0x7e7] |= 1;
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            if (actor[0x94] == 0x14) {
                if (actor[0x95] == 0) {
                    if (fn_8019D630() & 1)
                        fn_800FE8D8(actor, 1, 1, 3, 0);
                    else
                        fn_800FE8C0(actor, 1, 0x25);
                } else {
                    fn_800133F8(actor, 0);
                }
            }
            if (actor[0x94] == 0x81) {
                if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7444[0] && actor[0x7e7] == 0) {
                    fn_800FE8C0(actor, 1, 8);
                } else if (actor[0x1042] == 0) {
                    actor[0x830] = 0xff;
                    fn_800FE8C0(actor, 1, 0xd);
                } else {
                    fn_800FE8C0(actor, 1, 0);
                }
            } else if (actor[0x94] == 0xf) {
                if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7444[0] && actor[0x7e7] == 0) {
                    fn_800FE8C0(actor, 1, 8);
                } else if (actor[0x1042] == 0) {
                    actor[0x830] = 0xff;
                    fn_800FE8C0(actor, 1, 0x11);
                } else {
                    fn_800FE8C0(actor, 1, 0);
                }
            } else {
                if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7444[0] && actor[0x7e7] == 0)
                    fn_800FE8C0(actor, 1, 8);
                else
                    fn_800FE8C0(actor, 1, 0);
            }
        }
        break;
    }
}

void fn_80011488(unsigned char *actor)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);

    switch (actor[0x92]) {
    case 0:
        if (actor[0x94] == 8 || actor[0x94] == 0x81)
            fn_800E348C(actor, 0x44, 0, 1, 4);
        else
            fn_800E348C(actor, 8, 0, 1, 4);
        actor[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(actor);
    }
}

void fn_80011524(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F7448[], lbl_801F744C[], lbl_801F7450[];
    extern const float lbl_801F7454[], lbl_801F7458[], lbl_801F745C[], lbl_801F7460[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_80018CF0(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern float fn_800E9358(void *, void *, float, float);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned char *child;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x40, 0, 1, 4);
        if (*(float *)(actor + 0x70) < lbl_801F7448[0])
            *(float *)(actor + 0x70) = lbl_801F744C[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7450[0];
        fn_80018CF0(actor, 1, 1);
        child = fn_8009F3C4(-1, 0x2b707, 0x7e, 1, 0.0f, 255,
                            0.0f, 0.0f, 0.0f,
                            0x202, 255, actor[0x794]);
        if (child) {
            fn_800EA618(child + 0x250, actor, -1);
            *(unsigned int *)(child + 0x7a8) &= ~1U;
            *(float *)(child + 0x80) = *(float *)(child + 0x7c) = *(float *)(child + 0x78) = lbl_801F7454[0];
        }
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor)) {
            fn_80018CF0(actor, 0, 0);
            fn_800FE8C0(actor, 1, 0x19);
        }
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                              *(float *)(actor + 0x70), step * lbl_801F7458[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F7450[0])
            *(float *)(actor + 0x70) -= lbl_801F745C[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7460[0])
            *(float *)(actor + 0x70) += lbl_801F745C[0];
        break;
    }
}

void fn_8001171C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8000DD44(unsigned char *);
    extern unsigned int fn_8019D630(void);
    extern void fn_80012E44(void *, int);
    extern void fn_800A23F8(void *, void (*)(void *, int), int, unsigned int, float);
    extern void fn_80018CF0(void *, int, int);
    extern int fn_800FAC90(void *, int, float);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800EA618(void *, void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern float func_801B5C1C(float);
    extern void fn_800A1780(void *, void *, float);
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801F7464[], lbl_801F7468[], lbl_801F746C[], lbl_801F7470[];
    extern const float lbl_801F7474[], lbl_801F7478[], lbl_801F747C[], lbl_801F7480[];
    extern const float lbl_801F7484[], lbl_801F7488[], lbl_801F748C[], lbl_801F7490[];
    extern const float lbl_801F7494[], lbl_801F7498[], lbl_801F749C[], lbl_801F74A0[];
    extern const float lbl_801F74A4[], lbl_801F74A8[], lbl_801F74AC[], lbl_801F74B0[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned char *effect;
    unsigned char *work;
    float values[3];
    float limit;
    float slow_step;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x41, 0, 0, 4);
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F7464[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F7468[0];
        actor[0x796] = *(short *)(actor + 0xfb4) = 0;
        actor[0x93] = fn_8019D630() & 3;
        /* Keep the original selection ladder: the identical calls retain
         * distinct decision paths in the original ProDG output. */
        if (actor[0x94] == 8 || actor[0x94] == 0x81 || actor[0x94] == 0x4c) {
            fn_800A23F8(actor, fn_80012E44, 12000, 0, lbl_801F746C[0]);
        } else if (actor[0x94] == 0 || actor[0x94] == 0xc2 || actor[0x94] == 0xc3) {
            if (actor[0x95] == 1)
                fn_800A23F8(actor, fn_80012E44, 12000, 0, lbl_801F746C[0]);
            else if (actor[0x95] == 2)
                fn_800A23F8(actor, fn_80012E44, 12000, 0, lbl_801F746C[0]);
            else
                fn_800A23F8(actor, fn_80012E44, 12000, 0, lbl_801F746C[0]);
        } else {
            fn_800A23F8(actor, fn_80012E44, 12000, 0, lbl_801F746C[0]);
        }
        *(unsigned int *)(actor + 0x7a8) |= 0x1000;
        fn_80018CF0(actor, 1, 1);
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        else if (fn_8000DD44(actor)) {
            limit = lbl_801F7470[0];
            if (actor[0x94] == 8 || actor[0x94] == 0x81)
                limit *= lbl_801F7474[0];
            if (fn_800FAC90(actor, actor[0x93], limit) > 0)
                actor[0x92] = 4;
        }
        break;
    case 2:
        fn_800E348C(actor, 0x42, 0, 1, 4);
        values[0] = lbl_801F7464[0];
        values[1] = lbl_801F7464[0];
        values[2] = lbl_801F7464[0];
        effect = fn_800C513C(0x123, 0x15, values);
        if (effect) {
            *(float *)(effect + 0x238) = lbl_801F7478[0];
            *(float *)(effect + 0x98) = lbl_801F747C[0];
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            fn_800EA618(effect + 0x258, actor, 0);
            work = effect + 0x114;
            *(float *)(work + 0) = values[0];
            *(float *)(work + 4) = values[1];
            *(float *)(work + 8) = values[2];
            *(int *)(work + 12) = 0;
            work[16] = actor[0x90];
            work[17] = actor[0x91];
            work[18] = actor[0x92];
            work[19] = actor[0x93];
            *(float *)(work + 20) = *(float *)(effect + 0x98);
        }
        *(void **)(actor + 0xfe0) = effect;
        fn_80129E1C(actor, 0x2e, 0);
        *(short *)(actor + 0x9c) = 0;
        *(float *)(actor + 0xa4) = lbl_801F7464[0];
        actor[0x92]++;
        /* fall through */
    case 3:
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000U) {
            *(float *)(actor + 0x100) = *(float *)(lbl_803381B0 + 0x52478) / lbl_801F7480[0];
            limit = func_801B5C1C(*(float *)(actor + 0x7b4));
            slow_step = step / lbl_801F7480[0];
            *(float *)(actor + 0x68) += limit * lbl_801F746C[0] * slow_step;
            *(float *)(actor + 0x7b4) += slow_step * lbl_801F7484[0];
            while (*(float *)(actor + 0x7b4) >= lbl_801F7468[0])
                *(float *)(actor + 0x7b4) -= lbl_801F7488[0];
            while (*(float *)(actor + 0x7b4) <= lbl_801F748C[0])
                *(float *)(actor + 0x7b4) += lbl_801F7488[0];
            *(unsigned int *)(actor + 0x8c) = (*(unsigned int *)(actor + 0x8c) & ~0x10U) | 0x700;
            actor[0x277] = 0xff;
        } else {
            *(float *)(actor + 0x68) += func_801B5C1C(*(float *)(actor + 0x7b4)) * lbl_801F746C[0] * step;
            *(float *)(actor + 0x7b4) += step * lbl_801F7484[0];
            while (*(float *)(actor + 0x7b4) >= lbl_801F7468[0])
                *(float *)(actor + 0x7b4) -= lbl_801F7488[0];
            while (*(float *)(actor + 0x7b4) <= lbl_801F748C[0])
                *(float *)(actor + 0x7b4) += lbl_801F7488[0];
            *(unsigned int *)(actor + 0x8c) = (*(unsigned int *)(actor + 0x8c) | 0x10U) & ~0x700U;
            actor[0x277] = 0xb4;
        }
        if (fn_800E36CC(actor)) {
            if (++*(short *)(actor + 0x9c) == 2) {
                values[0] = lbl_801F7464[0];
                if (actor[0x93] & 1)
                    values[1] = lbl_801F7490[0];
                else
                    values[1] = lbl_801F7494[0];
                if (*(float *)(actor + 0x2ec) > lbl_801F7498[0])
                    values[2] = lbl_801F749C[0];
                else
                    values[2] = lbl_801F74A0[0];
                fn_800A1780(actor, values, lbl_801F74A4[0]);
            }
            if (*(short *)(actor + 0x9c) > 9)
                actor[0x92]++;
        } else if (fn_8000DD44(actor)) {
            limit = lbl_801F7470[0];
            if (actor[0x94] == 8 || actor[0x94] == 0x81)
                limit *= lbl_801F7474[0];
            if (fn_800FAC90(actor, actor[0x93], limit) > 0)
                actor[0x92] = 4;
        }
        *(float *)(actor + 0xa4) += step;
        if (*(float *)(actor + 0xa4) >= lbl_801F74A8[0]) {
            *(float *)(actor + 0xa4) = lbl_801F7464[0];
            fn_80129E1C(actor, 0x2f, 0);
        }
        break;
    case 4:
        effect = *(unsigned char **)(actor + 0xfe0);
        *(unsigned int *)(actor + 0x8c) = (*(unsigned int *)(actor + 0x8c) & ~0x10U) | 0x700;
        actor[0x277] = 0xff;
        if (effect && fn_800C3358(effect, 0x123)) {
            *(float *)(effect + 0xc4) = lbl_801F74AC[0];
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(short *)(effect + 0xd4) = 0;
            *(unsigned int *)(effect + 0xd0) &= ~0x3000U;
            fn_800EA618(effect + 0x258, 0, 0);
            *(float *)(effect + 0xa0) = lbl_801F74B0[0];
            effect[0xa4] = 3;
        }
        *(void **)(actor + 0xfe0) = 0;
        fn_80018CF0(actor, 0, 0);
        *(unsigned int *)(actor + 0x7a8) &= ~0x1000U;
        fn_800FE8D8(actor, 1, 2, 2, actor[0x93]);
        break;
    }
}

void fn_80011DC0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F74B4[], lbl_801F74B8[], lbl_801F74BC[], lbl_801F74C0[];
    extern const float lbl_801F74C4[], lbl_801F74C8[], lbl_801F74CC[], lbl_801F74D0[];
    extern const float lbl_801F74D4[], lbl_801F74D8[], lbl_801F74DC[], lbl_801F74E0[];
    extern const float lbl_801F74E4[], lbl_801F74E8[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    float delta;

    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        *(unsigned int *)(actor + 0x7a8) = (*(unsigned int *)(actor + 0x7a8) & ~1u) | 0x14;
        *(float *)(actor + 0x70) = *(float *)(actor + 0x2ec) = lbl_801F74B4[0];
        actor[0x92]++;
        actor[0x93] = 1;
        fn_800E348C(actor, 9, 0, 4, 3);
        /* fall through */
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 2:
        switch (actor[0x93]) {
        case 0:
            fn_800E348C(actor, 0x13, 0, 0x11, 2);
            fn_80129E1C(actor, 0xc, 0);
            break;
        case 1:
            fn_800E348C(actor, 0xa, 0, 5, 1);
            break;
        }
        *(float *)(actor + 0xa4) = lbl_801F74B8[0];
        *(float *)(actor + 0xa8) = lbl_801F74BC[0];
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0xa8) * step, *(float *)(actor + 0x70));
        *(float *)(actor + 0xa4) += step;
        *(float *)(actor + 0xa8) -= step;
        if (*(float *)(actor + 0xa4) >= lbl_801F74C0[0] || *(float *)(actor + 0xa8) <= lbl_801F74B8[0])
            actor[0x92]++;
        break;
    case 4:
        switch (actor[0x93]) {
        case 0:
            fn_800E348C(actor, 0x14, 0, 0x10, 4);
            break;
        case 1:
            fn_800E348C(actor, 0xb, 0, 0, 6);
            break;
        }
        actor[0x92]++;
        /* fall through */
    case 5:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 6:
        fn_800E348C(actor, 2, 0, 1, 4);
        *(float *)(actor + 0x2ec) = lbl_801F74C4[0];
        actor[0x92]++;
        /* fall through */
    case 7:
        fn_800E36CC(actor);
        delta = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * lbl_801F74C8[0]);
        *(float *)(actor + 0x70) += delta;
        while (*(float *)(actor + 0x70) >= lbl_801F74CC[0])
            *(float *)(actor + 0x70) -= lbl_801F74D0[0];
        while (*(float *)(actor + 0x70) <= lbl_801F74D4[0])
            *(float *)(actor + 0x70) += lbl_801F74D0[0];
        if ((delta < 0.0f ? -delta : delta) <= 0.0f)
            actor[0x92]++;
        break;
    case 8:
        fn_800E348C(actor, 8, 0, 1, 4);
        actor[0x92]++;
        /* fall through */
    case 9:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) += step;
        if (*(float *)(actor + 0xa4) >= lbl_801F74D8[0])
            actor[0x92]++;
        break;
    case 10:
        fn_800E348C(actor, 2, 0, 1, 4);
        *(float *)(actor + 0x70) = lbl_801F74C4[0];
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F74B8[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F74CC[0];
        actor[0x92]++;
        /* fall through */
    case 11:
        fn_800E36CC(actor);
        fn_800FE808(actor, step * lbl_801F74DC[0], *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x60) <= lbl_801F74B8[0]) {
            *(unsigned int *)(actor + 0x7a8) |= 1;
            *(unsigned int *)(actor + 0x7a8) &= ~4u;
            *(unsigned int *)(actor + 0x8c) |= 0x9000;
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            actor[0x92]++;
        }
        break;
    case 12:
        fn_800E36CC(actor);
        delta = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * lbl_801F74C8[0]);
        *(float *)(actor + 0x70) += delta;
        while (*(float *)(actor + 0x70) >= lbl_801F74CC[0])
            *(float *)(actor + 0x70) -= lbl_801F74D0[0];
        while (*(float *)(actor + 0x70) <= lbl_801F74D4[0])
            *(float *)(actor + 0x70) += lbl_801F74D0[0];
        if ((delta < 0.0f ? -delta : delta) <= 0.0f)
            fn_800FE8D8(actor, 1, 1, 1, 0);
        break;
    case 13:
        if (*(float *)(actor + 0x7ec) <= step * lbl_801F74E0[0]) {
            fn_800E348C(actor, 4, 0, 0, 6);
            actor[0x92] = 14;
        }
        /* fall through */
    case 14:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0xa8) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F74B8[0]) {
            actor[0x92] = 6;
        } else {
            *(float *)(actor + 0x7ec) += step * (*(float *)(actor + 0x7ec) > lbl_801F74B8[0] ? lbl_801F74E4[0] : lbl_801F74E8[0]);
        }
        break;
    }
}

extern void fn_80018CF0(void *, int, int);

extern void fn_800A1B68(unsigned char *);

extern void (*lbl_802140FC[])(unsigned char *);

extern const float lbl_801F74EC[];

extern const float lbl_801F74F0[];

void fn_800123FC(unsigned char *actor)
{
    float zero;
    *(unsigned int *)(actor + 0x7a8) &= ~0x1000U;
    *(unsigned int *)(actor + 0x8c) = (*(unsigned int *)(actor + 0x8c) & 0xfd6fffefU) | 0x704;
    actor[0x277] = 0xff;
    if (actor[0x92] == 0) {
        if (actor[0x94] == 0x4c) {
            *(unsigned int *)(actor + 0x17c) = (*(unsigned int *)(actor + 0x17c) & ~0x03c00000U) | 0xc000;
        } else if (actor[0x94] == 0xf) {
            *(unsigned int *)(actor + 0x17c) &= ~0xf000U;
            if (actor[0x95] == 1)
                *(unsigned int *)(actor + 0x17c) |= 0x8000;
            if (actor[0x95] == 2)
                *(unsigned int *)(actor + 0x17c) |= 0x2000;
        } else {
            fn_80018CF0(actor, 0, 0);
        }
    }
    lbl_802140FC[actor[0x91]](actor);
    *(float *)(actor + 0x7dc) -= lbl_801F74EC[0];
    zero = lbl_801F74F0[0];
    if (*(float *)(actor + 0x7dc) <= zero) {
        fn_800A1B68(actor);
        *(float *)(actor + 0x7dc) = zero;
        *(unsigned int *)(actor + 0x7a8) &= ~0x100U;
    }
}

void fn_80012538(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F74F4[], lbl_801F74F8[];
    typedef struct { unsigned char pad[0xfb0]; short timer; } Timer;
    unsigned char *effect;

    fn_80129D10(0, 0x46);
    ((Timer *)actor)->timer = 1800;
    if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000)
        ((Timer *)actor)->timer = 3600;
    if (!*(int *)(actor + 0x7fc))
        *(int *)(actor + 0x7fc) = fn_80129D10(0, 0x49);
    if (!*(void **)(actor + 0x834)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0x4);
        *(void **)(actor + 0x834) = effect;
        if (effect) {
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F74F4[0];
            *(unsigned int *)(effect + 0xd0) |= 0x2000;
        }
    }
    if (!*(void **)(actor + 0x83c)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0xc);
        *(void **)(actor + 0x83c) = effect;
        if (effect) {
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F74F8[0];
            *(unsigned int *)(effect + 0xd0) |= 0x2000;
        }
    }
    if (!*(void **)(actor + 0x840)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0x8);
        *(void **)(actor + 0x840) = effect;
        if (effect) {
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F74F8[0];
            *(unsigned int *)(effect + 0xd0) |= 0x2000;
        }
    }
    if (!*(void **)(actor + 0x844)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0x13);
        *(void **)(actor + 0x844) = effect;
        if (effect) {
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F74F8[0];
            *(unsigned int *)(effect + 0xd0) |= 0x2000;
        }
    }
    if (!*(void **)(actor + 0x848)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0x10);
        *(void **)(actor + 0x848) = effect;
        if (effect) {
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F74F8[0];
            *(unsigned int *)(effect + 0xd0) |= 0x2000;
        }
    }
}

typedef struct Effect {
    unsigned char pad[0xC4];
    float parameter;
} Effect;

typedef struct Actor {
    unsigned char pad[0x7A8];
    unsigned int flags;
    unsigned char pad2[0x7FC - 0x7AC];
    int sound;
    unsigned char pad3[0x834 - 0x800];
    Effect *effects[32];
    unsigned char pad4[0xFB0 - 0x8B4];
    short counter;
} Actor;

extern int fn_801208B0(int handle);

void fn_80012724(Actor *actor)
{
    int i;
    actor->flags &= ~0x200u;
    actor->counter = 0;
    fn_801208B0(actor->sound);
    actor->sound = 0;
    for (i=0; i<32; i++) {
        if (actor->effects[i]) {
            actor->effects[i]->parameter = 0.95f;
            actor->effects[i] = 0;
        }
    }
}

void fn_800127A4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800F947C(int, float *, unsigned char);
    extern void fn_800A1198(void *);
    extern void fn_800FA450(void *, int);
    extern float fn_8019D6A4(void);
    extern unsigned int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern void *fn_8019D610(void *, int);
    extern void *fn_800C513C(int, int, float *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80129D10(int, int);
    extern void *fn_800A2080(void *, void *);
    extern void fn_8019BF80(int);
    unsigned char *target = lbl_802C6280;
    unsigned int i;
    unsigned char *effect;
    float position[3];

    if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x49000000)
        fn_800F947C(0, (float *)(actor + 0x60), 3);
    if ((*(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000) == 0x02000000) {
        if (*(float *)(actor + 0x64) >= 500.0f) {
            fn_800F947C(0, (float *)(actor + 0x60), actor[0x831]);
            fn_800A1198(actor);
        }
    } else {
        if (actor[0x831] != 3)
            fn_800F947C(0, (float *)(actor + 0x60), actor[0x831]);
        fn_800A1198(actor);
    }
    if (*(int *)(actor + 0x82c) < 0) {
        if (actor[0x94] == 0x14)
            fn_800FA450(target, 5);
        else if (actor[0x94] == 8)
            fn_800FA450(target, 2);
        else if (actor[0x94] == 0x81)
            fn_800FA450(target, 3);
        else if (actor[0x94] == 0x4c || actor[0x94] == 0xf)
            fn_800FA450(target, 2);
        else if (actor[0x94] == 0xa)
            fn_800FA450(target, 1);
        else {
            switch (actor[0x95]) {
            case 0: fn_800FA450(target, 1); break;
            case 1: fn_800FA450(target, 1); break;
            case 2: fn_800FA450(target, 1); break;
            }
        }
    }
    for (i = 0; i < 6; ++i) {
        effect = 0;
        switch (i) {
        case 0:
            position[0] = fn_8019D6A4() * 10.0f + 5.0f;
            fn_8019D630();
            position[1] = 10.0f;
            position[2] = fn_8019D704() * 10.0f;
            effect = fn_800C513C(0xe3, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 2) + 0xa0));
            break;
        case 1:
            position[0] = fn_8019D6A4() * 20.0f + 5.0f;
            position[1] = (float)(fn_8019D630() & 3) + 17.0f;
            position[2] = fn_8019D704() * 7.0f;
            effect = fn_800C513C(0xe2, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 4) + 0xa0));
            break;
        case 2:
            position[0] = fn_8019D6A4() * 8.0f;
            position[1] = (float)(i * (fn_8019D630() & 7)) + 8.0f;
            position[2] = -4.0f - (float)(i * (fn_8019D630() & 3));
            effect = fn_800C513C(0xe4, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 7) + 0xa0));
            break;
        case 3:
            position[0] = fn_8019D6A4() * 12.0f;
            position[1] = (float)(i * (fn_8019D630() & 7)) + 8.0f;
            position[2] = (float)(i * (fn_8019D630() & 3)) + 4.0f;
            effect = fn_800C513C(0xe4, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 0xb) + 0xa0));
            if (effect)
                *(unsigned int *)(effect + 0xd0) |= 4;
            break;
        case 4:
            fn_8019D6A4();
            position[0] = 10.0f;
            position[1] = (float)(i * (fn_8019D630() & 3)) + 5.0f * (i - 1);
            position[2] = fn_8019D704() * i;
            effect = fn_800C513C(0xe5, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 0xf) + 0xa0));
            break;
        case 5:
            fn_8019D6A4();
            position[0] = 10.0f;
            position[1] = 10.0f - (float)(i * (fn_8019D630() & 3));
            position[2] = fn_8019D704() * 5.0f;
            effect = fn_800C513C(0xe5, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 0x12) + 0xa0));
            if (effect)
                *(unsigned int *)(effect + 0xd0) |= 4;
            break;
        }
        if (effect) {
            *(float *)(effect + 0xc4) = 0.97f;
            *(float *)(effect + 0x58) = -position[0];
            *(float *)(effect + 0x5c) = position[1];
            *(float *)(effect + 0x60) = position[2] * 1.7f;
            *(float *)(effect + 0x70) = -1.3f;
            *(float *)(effect + 0x88) = ((float)(i + 2) * 360.0f) * 0.000244140625f;
        }
    }
    if (actor[0x94] == 8 || actor[0x94] == 0x81) {
        if (fn_8019D630() & 1)
            fn_80129E1C(actor, 0x1b, 0);
        else
            fn_80129E1C(actor, 0x1c, 0);
    } else if (actor[0x94] == 0x14) {
        fn_80129E1C(actor, 0x3d, 0);
    } else if ((fn_8019D630() & 3) > 1) {
        i = fn_8019D630() & 3;
        if (i == 0)
            fn_80129E1C(actor, 0x24, 0);
        else if (i <= 2)
            fn_80129E1C(actor, 0x25, 0);
        else
            fn_80129E1C(actor, 0x26, 0);
    }
    fn_80129E1C(actor, 8, 0);
    fn_80129D10(0, 0x5c);
    position[0] = 0.0f;
    position[1] = 60.0f;
    position[2] = 0.0f;
    fn_800A2080(actor, position);
    *(unsigned int *)(actor + 0x8c) &= 0xffff6fff;
    *(unsigned int *)(actor + 0x7a8) |= 0x80000000;
    fn_8019BF80(10);
}

extern int fn_800E36CC(unsigned char *entity);

void fn_80012DE4(unsigned char *entity)
{
    fn_800E36CC(entity);
}

extern int fn_800E36CC(unsigned char *entity);

void fn_80012E04(unsigned char *entity)
{
    fn_800E36CC(entity);
}

int fn_80012E24(unsigned char *entity)
{
    return fn_800E36CC(entity);
}
