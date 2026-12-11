#include "include_asm.h"

void fn_80018E80(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F7968[], lbl_801F796C[], lbl_801F7970[], lbl_801F7974[];
    extern float lbl_802C62E4[];
    extern void (*lbl_80214978[])(unsigned char *);
    extern unsigned char lbl_802149EC[], lbl_80214A24[], lbl_80214A5C[], lbl_80214A94[];
    extern unsigned char lbl_80214ACC[], lbl_80214B04[], lbl_80214B3C[], lbl_80214B74[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    extern void fn_800A0A24(void *, int);
    unsigned char *initial = lbl_803381B0;
    unsigned char *context;
    float step = *(float *)(initial + 0x52484);

    *(float *)(actor + 0x100) = *(float *)(initial + 0x52478);
    if (*(unsigned short *)(initial + 0x52430) == 0)
        actor[0x15b] = 0;
    if (actor[0x15b] == 0) {
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2e0)) {
            *(float *)(actor + 0x260) = *(float *)(actor + 0x2e0);
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2e0);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000)) {
            *(float *)(actor + 0x7ec) -= step * lbl_801F7968[0];
            if (*(float *)(actor + 0x7ec) < lbl_801F796C[0])
                *(float *)(actor + 0x7ec) = lbl_801F796C[0];
            *(float *)(actor + 0x64) += *(float *)(actor + 0x7ec) * step;
        }
        if ((*(unsigned int *)(actor + 0x90) & 0xffff0000U) != 0x01020000U)
            *(unsigned int *)(actor + 0x7a8) &= ~0x40U;
        if (*(float *)(actor + 0x64) < *(float *)(actor + 0x2d4)) {
            if (*(float *)(actor + 0x7ec) <= lbl_801F7970[0]) {
                if ((*(unsigned int *)(actor + 0x7a8) & 0x40) &&
                    (*(unsigned int *)(actor + 0x2fc) & 0xff000000U) == 0x7f000000U)
                    goto above_ground;
                if (lbl_802C62E4[0] - *(float *)(actor + 0x64) >= lbl_801F7974[0]) {
                    if ((*(unsigned int *)(actor + 0x2fc) & 0xff000000U) != 0x7f000000U)
                        goto land_here;
                    goto above_ground;
                }
            } else if ((*(unsigned int *)(actor + 0x2fc) & 0xff000000U) == 0x7f000000U) {
                goto above_ground;
            }
land_here:
            *(float *)(actor + 0x260) = *(float *)(actor + 0x2d4);
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2d4);
            *(int *)(actor + 0x7e8) = 0;
            *(float *)(actor + 0x7ec) = lbl_801F7970[0];
            *(float *)(actor + 0x7f0) = lbl_801F7970[0];
            actor[0x7e7] = 0;
        }
above_ground:
        context = lbl_803381B0;
        if (*(short *)(context + 0x52470) != 0) {
            *(float *)(actor + 0x7c0) -= step;
            if (*(float *)(actor + 0x7c0) < lbl_801F7970[0]) {
                *(float *)(context + 0x1bc8) = lbl_801F7970[0];
                *(float *)(context + 0x1bbc) = lbl_801F7970[0];
                *(unsigned int *)(context + 0xa78) &= ~0x00800000U;
                *(short *)(context + 0x52470) = 0;
            }
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000))
            lbl_80214978[actor[0x90]](actor);
        else
            actor[0x830] = 0;
        if (*(unsigned int *)(actor + 0x7a8) & 1)
            *(float *)(actor + 0x60) = lbl_801F7970[0];
    } else if (actor[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(actor + 0x7a8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(actor + 0x7a8) & 0x10)) {
            fn_800DD9A0(actor, lbl_802149EC);
            fn_800DD9A0(actor, lbl_80214A24);
            fn_800DD9A0(actor, lbl_80214A5C);
            fn_800DD9A0(actor, lbl_80214A94);
            fn_800DD9A0(actor, lbl_80214ACC);
            fn_800DD9A0(actor, lbl_80214B04);
            fn_800DD9A0(actor, lbl_80214B3C);
            fn_800DD9A0(actor, lbl_80214B74);
        }
        fn_800DD4C4(actor);
        fn_800A0A24(actor, 2);
    }
}

void fn_80019184(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F7978[], lbl_801F797C[], lbl_801F7980[], lbl_801F7984[];
    extern void *fn_800A1DAC(void *, int);
    extern float fn_800E90A4(float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800A270C(void *, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *contact = actor + 0x5e8;
    unsigned char *other;
    unsigned char *hit;
    unsigned int action;

    if (!actor[0x7d0]) {
        action = *(unsigned int *)(actor + 0x90) & 0xffff0000U;
        if (action != 0x01080000U) {
            if (action == 0x010a0000U) {
                if (*(short *)(contact + 0x102))
                    return;
            } else {
                if (actor[0x94] == 0xb3)
                    other = fn_800A1DAC(0, 0xe3);
                else
                    other = fn_800A1DAC(0, 0x7d);
                if (other) {
                    if (other[0x91] == 1 &&
                        fn_800E90A4((float *)(actor + 0x60), (float *)(other + 0x60)) <= lbl_801F7978[0] &&
                        *(float *)(actor + 0x64) <= *(float *)(other + 0x64) &&
                        *(float *)(actor + 0x64) + lbl_801F797C[0] > *(float *)(other + 0x64)) {
                        fn_800FE8C0(actor, 1, 10);
                        return;
                    }
                } else if (*(float *)(actor + 0xac) > lbl_801F7980[0]) {
                    *(float *)(actor + 0xac) -= step;
                    if (*(float *)(actor + 0xac) <= lbl_801F7980[0]) {
                        *(float *)(actor + 0xac) = lbl_801F7980[0];
                        if (actor[0x94] == 0xb3)
                            fn_800F47C8(-1, 0x40007, 0xe3, 1, lbl_801F7980[0], 255, lbl_801F7980[0], lbl_801F7984[0], *(float *)(actor + 0x68), 2, actor[0x794]);
                        else
                            fn_800F47C8(-1, 0x40007, 0x7d, 1, lbl_801F7980[0], 255, lbl_801F7980[0], lbl_801F7984[0], *(float *)(actor + 0x68), 2, actor[0x794]);
                    }
                }
            }
        }
    }
    if (*(short *)(contact + 0x102)) {
        hit = *(unsigned char **)(contact + 0xc0);
        if (!(*(unsigned int *)(hit + 0x38) & 0x10000000U)) {
            if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000U) && lbl_803381B0[0x52453])
                actor[0x7d1]++;
            else
                actor[0x7d1] = 0;
        }
        if (*(float *)(actor + 0x7dc) > lbl_801F7980[0])
            goto ordinary_hit;
        action = *(unsigned int *)(actor + 0x90) & 0xffff0000U;
        if (action == 0x02070000U) {
            if (actor[0x830] != 0xff)
                goto ordinary_hit;
            goto special_hit;
        }
        if (actor[0x7d1] > 5) {
            fn_800FE8C0(actor, 2, 7);
        } else if (action == 0x01030000U || action == 0x01040000U || action == 0x01050000U ||
                   action == 0x01060000U || action == 0x01070000U || action == 0x01080000U) {
            fn_800A270C(actor, 5);
        } else {
            if (!actor[0x7d0])
                goto ordinary_hit;
            if (actor[0x830] != 0xff && !(*(unsigned int *)(hit + 0x38) & 0x10000000U))
                goto ordinary_hit;
special_hit:
            fn_800FE8C0(actor, 1, 13);
        }
        goto check_health;
ordinary_hit:
        fn_800A270C(actor, 10);
        fn_800FE8C0(actor, 2, 0);
check_health:
        if (*(short *)(actor + 0xfac) <= 0)
            fn_800FE8C0(actor, 6, 0);
    }
}

void fn_800194B0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F7988[], lbl_801F798C[], lbl_801F7990[], lbl_801F7994[], lbl_801F7998[];
    extern unsigned char lbl_80214BAC[], lbl_80214BE4[], lbl_80214C1C[];
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801A8D30(void *, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800A3118(void *);
    unsigned char *effect;

    register unsigned int flags asm("r0");
    register int kind asm("r9");
    register int state asm("r11");
    register float scale asm("fr0");
    register float x asm("fr11");
    register float y asm("fr12");
    register float z asm("fr13");
    register unsigned int scale_high asm("r9");
    register unsigned int x_high asm("r11");
    register unsigned int y_high asm("r10");
    register unsigned int z_high asm("r8");

    /* Load the initial scale and coordinates, and set both actor flags. */
    asm volatile("lis %0,lbl_801F7988@ha\n\t"
        "lwz %1,0x8c(%4)\n\t"
        "lis %2,lbl_801F798C@ha\n\t"
        "lfs %3,lbl_801F7988@l(%0)"
        : "=&b"(scale_high), "=&r"(flags), "=&b"(x_high), "=f"(scale)
        : "b"(actor),
          "m"(*(unsigned int *)(actor + 0x8c)));
    asm volatile("lis %0,lbl_801F7990@ha"
        : "=b"(y_high)
       );
    asm volatile("lis %1,lbl_801F7994@ha\n\t"
        "lfs %2,lbl_801F798C@l(%5)\n\t"
        "lfs %3,lbl_801F7990@l(%6)\n\t"
        "oris %0,%0,0x101\n\t"
        "lfs %4,lbl_801F7994@l(%1)"
        : "+r"(flags), "=&b"(z_high), "=f"(x), "=f"(y), "=f"(z)
        : "b"(x_high), "b"(y_high));
    state = 1;
    kind = actor[0x94];
    *(float *)(actor + 0x2e8) = scale;
    /* Kind 0xb3 starts with 5000 health. Other kinds start with 3000. */
    asm volatile("cmpwi %1,0xb3\n\t"
        "stw %0,0x8c(%2)\n\t"
        "stw %3,0xad0(%2)\n\t"
        "stfs %5,0xaa0(%2)\n\t"
        "stfs %6,0xaa4(%2)\n\t"
        "stfs %7,0xaa8(%2)\n\t"
        "li %0,3000\n\t"
        "bne 1f\n\t"
        "li %0,5000\n\t"
        "1:\n\t"
        "sth %0,0xfae(%2)\n\t"
        "sth %0,0xfac(%2)"
        : "+r"(flags)
        : "r"(kind), "b"(actor), "r"(state), "f"(scale),
          "f"(x), "f"(y), "f"(z)
        : "cr0", "memory");
    if (lbl_803381B0[0xf1] == 2)
        *(unsigned short *)(actor + 0xfac) += *(short *)(actor + 0xfac) / 2;
    if (lbl_803381B0[0xf1] == 3)
        *(unsigned short *)(actor + 0xfac) *= 2;
    *(short *)(actor + 0xfae) = *(short *)(actor + 0xfac);
    *(short *)(actor + 0x2ca) = 2;
    actor[0x1266] = 100;
    actor[0x1267] = 0;
    fn_800DD9A0(actor, lbl_80214BAC);
    fn_800DD9A0(actor, lbl_80214BE4);
    fn_800DD9A0(actor, lbl_80214C1C);
    fn_801A8D30(actor, 3.8f);
    fn_800E348C(actor, 0, 0, 0x11, 0);
    fn_800FE8C0(actor, 1, 0);
    *(short *)(lbl_803381B0 + 0x5246e) = 1000;
    actor[0x7d0] = 1;
    actor[0x7d1] = 0;
    if (actor[0x94] == 0xb3)
        effect = fn_800F47C8(-1, 7, 0xe2, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 2, actor[0x794]);
    else
        effect = fn_800F47C8(-1, 7, 0x68, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 2, actor[0x794]);
    if (effect)
        fn_800EA618(effect + 0x250, actor, 9);
    *(unsigned int *)(actor + 0x17c) &= ~0x80000U;
    fn_800A3118(actor);
}

extern void fn_800A2260(unsigned char *actor);
extern void (*lbl_80214994[])(unsigned char *actor);
extern const float lbl_801F799C[];

void fn_800196C8(unsigned char *actor)
{
    if (*(short *)(actor + 0x1050) > 0)
        fn_800A2260(actor);
    lbl_80214994[actor[0x91]](actor);
    if ((*(unsigned int *)(actor + 0x90) & 0xffff0000) == 0x01050000 &&
        *(float *)(actor + 0xf4) >= lbl_801F799C[0])
        return;
    if ((!actor[0x7d0] || actor[0x91] == 9) && actor[0x91] != 10)
        actor[0x830] = 0;
    else
        actor[0x830] = 0xff;
}

void fn_80019778(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E93E8(float, float, float);
    extern const float lbl_801F79A0[], lbl_801F79A4[], lbl_801F79A8[], lbl_801F79AC[];
    extern const float lbl_801F79B0[], lbl_801F79B4[], lbl_801F79B8[];
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float turn;

    switch (actor[0x92]) {
    case 0:
        fn_80129E1C(actor, 0, 1);
        if (fn_800E9358(actor + 0x60, player + 0x60,
                        *(float *)(actor + 0x70), lbl_801F79A0[0]) > lbl_801F79A4[0]) {
            fn_800E348C(actor, 1, 0, 5, 2);
            if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
                *(float *)(actor + 0x2ec) = lbl_801F79A8[0];
            else
                *(float *)(actor + 0x2ec) = lbl_801F79AC[0];
            actor[0x92] = 2;
        } else {
            fn_800E348C(actor, 0, 0, 1, 4);
            actor[0x92]++;
        }
        *(float *)(actor + 0xa4) = lbl_801F79A8[0];
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
                                                *(float *)(actor + 0x70), step * lbl_801F79B0[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F79AC[0])
            *(float *)(actor + 0x70) -= lbl_801F79A0[0];
        while (*(float *)(actor + 0x70) <= lbl_801F79B4[0])
            *(float *)(actor + 0x70) += lbl_801F79A0[0];
        *(float *)(actor + 0xa4) += step;
        if (*(float *)(actor + 0xa4) >= lbl_801F79B8[0])
            fn_800FE8C0(actor, 1, 1);
        break;
    case 2:
        fn_800E36CC(actor);
        turn = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * lbl_801F79B0[0]);
        *(float *)(actor + 0x70) += turn;
        while (*(float *)(actor + 0x70) >= lbl_801F79AC[0])
            *(float *)(actor + 0x70) -= lbl_801F79A0[0];
        while (*(float *)(actor + 0x70) <= lbl_801F79B4[0])
            *(float *)(actor + 0x70) += lbl_801F79A0[0];
        if (turn == lbl_801F79A8[0])
            actor[0x92] = 0;
        *(float *)(actor + 0xa4) += step;
        if (*(float *)(actor + 0xa4) >= lbl_801F79B8[0])
            fn_800FE8C0(actor, 1, 1);
        break;
    }
}

void fn_80019A50(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_8001EB18(unsigned char *, int);
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern const float lbl_801F79BC[], lbl_801F79C0[], lbl_801F79C4[], lbl_801F79C8[];
    extern const float lbl_801F79CC[], lbl_801F79D8[], lbl_801F79DC[], lbl_801F79E0[];
    extern const float lbl_801F79E4[], lbl_801F79E8[], lbl_801F79EC[], lbl_801F79F0[];
    extern const float lbl_801F79F4[], lbl_801F79F8[], lbl_801F79FC[];
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    int dz, dy;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 1, 0, 1, 8);
        fn_80129E1C(actor, 1, 1);
        *(unsigned int *)(actor + 0x7a8) &= ~0x40U;
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
            *(float *)(actor + 0x70), step * lbl_801F79BC[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F79C0[0])
            *(float *)(actor + 0x70) -= lbl_801F79C4[0];
        while (*(float *)(actor + 0x70) <= lbl_801F79C8[0])
            *(float *)(actor + 0x70) += lbl_801F79C4[0];
        fn_800FE808(actor, step + step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F79CC[0] && !actor[0x7e7]) {
            fn_800FE8C0(actor, 1, 12);
            break;
        }
        dz = (int)(*(float *)(actor + 0x68) - *(float *)(player + 0x68));
        dy = (int)(*(float *)(actor + 0x64) - *(float *)(player + 0x64));
        dz = __builtin_abs(dz);
        dy = __builtin_abs(dy);
        if ((float)dy >= lbl_801F79D8[0])
            dz = 15000;
        if ((float)dz <= lbl_801F79DC[0]) {
            if ((float)dz <= lbl_801F79E0[0] ||
                ((float)dz <= lbl_801F79E4[0] && (float)dy < lbl_801F79E8[0]))
                fn_8001EB18(actor, 5);
        } else {
            if (actor[0x7d2] > 2 && (float)dz > lbl_801F79EC[0]) {
                fn_8001EB18(actor, 8);
                break;
            }
            if ((float)dz > lbl_801F79DC[0]) {
                if (!actor[0x7d0])
                    fn_800FE8C0(actor, 1, 11);
                else if ((float)dy < lbl_801F79E8[0] && (float)dz < lbl_801F79F0[0])
                    fn_800FE8D8(actor, 1, 2, 0, 2);
                else if ((float)dz >= lbl_801F79F4[0])
                    fn_800FE8D8(actor, 1, 2, 0, 1);
                else
                    fn_800FE8D8(actor, 1, 2, 0, 0);
            }
        }
        break;
    case 2:
        fn_800E348C(actor, 2, 0, 1, 8);
        fn_80129E1C(actor, 2, 1);
        *(float *)(actor + 0xa4) = lbl_801F79F8[0];
        actor[0x92]++;
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) += step;
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
            *(float *)(actor + 0x70), step * lbl_801F79BC[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F79C0[0])
            *(float *)(actor + 0x70) -= lbl_801F79C4[0];
        while (*(float *)(actor + 0x70) <= lbl_801F79C8[0])
            *(float *)(actor + 0x70) += lbl_801F79C4[0];
        fn_800FE808(actor, -(step + step), *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F79CC[0] && !actor[0x7e7]) {
            fn_800FE8C0(actor, 1, 12);
            break;
        }
        dz = (int)(*(float *)(actor + 0x68) - *(float *)(player + 0x68));
        dy = (int)(*(float *)(actor + 0x64) - *(float *)(player + 0x64));
        dz = __builtin_abs(dz);
        dy = __builtin_abs(dy);
        if ((float)dy >= lbl_801F79D8[0])
            dz = 15000;
        if ((*(unsigned int *)(actor + 0x174) & 0x20) ||
            ((float)dz >= lbl_801F79E4[0] && (float)dy < lbl_801F79E8[0])) {
            fn_8001EB18(actor, 5);
        } else if ((float)dz >= lbl_801F79DC[0]) {
            if (!actor[0x7d0])
                fn_800FE8C0(actor, 1, 11);
            else if ((float)dy < lbl_801F79E8[0] && (float)dz < lbl_801F79F0[0])
                fn_800FE8D8(actor, 1, 2, 0, 2);
            else if ((float)dz >= lbl_801F79F4[0])
                fn_800FE8D8(actor, 1, 2, 0, 1);
            else
                fn_800FE8D8(actor, 1, 2, 0, 0);
        } else if (*(float *)(actor + 0xa4) > lbl_801F79FC[0]) {
            dz = (int)func_801B5900(fn_800E90A4((float *)(actor + 0x60), (float *)(player + 0x60)));
            if ((float)dz <= lbl_801F79E4[0])
                fn_8001EB18(actor, 3);
        }
        break;
    }
}

void fn_8001A168(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_80214C54[];
    extern const float lbl_80214964[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern unsigned int fn_8019D630(void);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_80005378(int, int, float);
    extern const float lbl_801F7A00[], lbl_801F7A04[], lbl_801F7A08[], lbl_801F7A0C[];
    extern const float lbl_801F7A14[], lbl_801F7A18[], lbl_801F7A1C[];
    extern const float lbl_801F7A20[], lbl_801F7A24[], lbl_801F7A28[], lbl_801F7A2C[];
    extern const float lbl_801F7A30[], lbl_801F7A34[], lbl_801F7A38[], lbl_801F7A3C[];
    extern const float lbl_801F7A40[], lbl_801F7A44[], lbl_801F7A48[], lbl_801F7A4C[];
    extern const float lbl_801F7A50[], lbl_801F7A54[], lbl_801F7A58[], lbl_801F7A5C[];
    extern const float lbl_801F7A60[], lbl_801F7A64[], lbl_801F7A68[], lbl_801F7A6C[];
    extern const float lbl_801F7A70[], lbl_801F7A74[];
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float distance;
    unsigned int choice;
    unsigned char *effect, *burst;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 1, 0, 5, 6);
        choice = fn_8019D630() & 3;
        if (choice == 1)
            fn_80129E1C(actor, 5, 1);
        else if (choice == 2)
            fn_80129E1C(actor, 0x27, 1);
        else
            fn_80129E1C(actor, 0x28, 1);
        *(unsigned int *)(actor + 0x7a8) &= ~0x40U;
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        distance = fn_800E9358(actor + 0x60, player + 0x60,
            *(float *)(actor + 0x70), step * lbl_801F7A00[0]);
        *(float *)(actor + 0x70) += distance;
        while (*(float *)(actor + 0x70) >= lbl_801F7A04[0])
            *(float *)(actor + 0x70) -= lbl_801F7A08[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7A0C[0])
            *(float *)(actor + 0x70) += lbl_801F7A08[0];
        if (distance == 0.0f)
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 3, 0, 0, 6);
        actor[0x7d2]++;
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < lbl_801F7A14[0])
            *(float *)(actor + 0x70) = 0.0f;
        else
            *(float *)(actor + 0x70) = lbl_801F7A04[0];
        switch (actor[0x93]) {
        case 0:
            *(float *)(actor + 0x7ec) = lbl_801F7A18[0];
            distance = *(float *)(player + 0x68) - *(float *)(actor + 0x68);
            if (distance < 0.0f)
                distance = -distance;
            *(float *)(actor + 0x7f0) = distance / lbl_801F7A1C[0];
            break;
        case 1:
            *(float *)(actor + 0x7ec) = lbl_801F7A20[0];
            *(float *)(actor + 0x7f0) = lbl_801F7A24[0];
            if (*(float *)(player + 0x2d4) >= lbl_80214964[0])
                *(float *)(actor + 0x7ec) *= lbl_801F7A28[0];
            break;
        case 2:
            *(float *)(actor + 0x7ec) = lbl_801F7A20[0];
            *(float *)(actor + 0x7f0) = lbl_801F7A2C[0];
            break;
        case 3:
            if (*(float *)(actor + 0x64) >= lbl_801F7A30[0]) {
                *(float *)(actor + 0x7ec) = lbl_801F7A20[0];
                *(float *)(actor + 0x7f0) = lbl_801F7A34[0];
            } else {
                *(float *)(actor + 0x7ec) = lbl_801F7A38[0];
                *(float *)(actor + 0x7f0) = lbl_801F7A3C[0];
            }
            break;
        case 4:
            if (*(float *)(actor + 0x64) >= lbl_801F7A30[0]) {
                *(float *)(actor + 0x7ec) = lbl_801F7A20[0];
                *(float *)(actor + 0x7f0) = lbl_801F7A34[0];
            } else {
                *(float *)(actor + 0x7ec) = lbl_801F7A38[0];
                *(float *)(actor + 0x7f0) = lbl_801F7A40[0];
            }
            break;
        case 5:
            if (*(float *)(actor + 0x64) >= lbl_801F7A30[0]) {
                *(float *)(actor + 0x7ec) = lbl_801F7A20[0];
                *(float *)(actor + 0x7f0) = lbl_801F7A34[0];
            } else {
                *(float *)(actor + 0x7ec) = lbl_801F7A38[0];
                *(float *)(actor + 0x7f0) = lbl_801F7A3C[0];
            }
            break;
        case 6:
            if (*(float *)(actor + 0x64) >= lbl_801F7A30[0]) {
                *(float *)(actor + 0x7ec) = lbl_801F7A20[0];
                *(float *)(actor + 0x7f0) = lbl_801F7A34[0];
            } else {
                *(float *)(actor + 0x7ec) = lbl_801F7A38[0];
                *(float *)(actor + 0x7f0) = lbl_801F7A40[0];
            }
            break;
        }
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= lbl_801F7A14[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100;
        *(float *)(actor + 0x7b0) = *(float *)(actor + 0x2d4);
        if (actor[0x93] <= 2 &&
            *(float *)(player + 0x64) - *(float *)(actor + 0x64) < lbl_801F7A44[0])
            *(unsigned int *)(actor + 0x7a8) |= 0x40;
        actor[0x92]++;
    case 3:
        if (*(float *)(actor + 0x7ec) <= step * lbl_801F7A48[0]) {
            fn_800E348C(actor, 4, 0, 0, 6);
            fn_80129E1C(actor, 19, 1);
            actor[0x92]++;
        }
    case 4:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            !actor[0x7e7] && *(float *)(actor + 0x7ec) <= 0.0f) {
            *(float *)(actor + 0x260) = *(float *)(actor + 0x2d4);
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2d4);
            *(unsigned int *)(actor + 0x7e8) = 0;
            *(float *)(actor + 0x7ec) = 0.0f;
            *(unsigned int *)(actor + 0x7a8) &= ~0x40U;
            *(float *)(actor + 0x7f0) = 0.0f;
            actor[0x7e7] = 0;
            actor[0x92]++;
        } else {
            if (*(float *)(actor + 0x7ec) > 0.0f)
                *(float *)(actor + 0x7ec) += step * lbl_801F7A4C[0];
            else {
                *(float *)(actor + 0x7ec) += step * lbl_801F7A50[0];
                effect = fn_800DD9A0(actor, lbl_80214C54);
                if (actor[0x94] == 0xb3 && effect)
                    effect[0x3f] <<= 1;
            }
        }
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        break;
    case 5:
        fn_800E348C(actor, 5, 0, 0, 4);
        fn_8009F3C4(-1, 0x162007, 0xbd, 0, 0.0f, 255,
                      *(float *)(actor + 0x60), *(float *)(actor + 0x64),
                      *(float *)(actor + 0x68), 2, actor[0x831], actor[0x794]);
        burst = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 13);
        if (burst) {
            *(unsigned int *)(burst + 0x10c) = 0x01040100;
            *(float *)(burst + 0x98) = lbl_801F7A54[0];
            *(float *)(burst + 0x5c) = lbl_801F7A58[0];
            *(float *)(burst + 0x9c) = lbl_801F7A5C[0];
            *(short *)(burst + 0xd4) = 50;
        }
        burst = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 13);
        if (burst) {
            *(unsigned int *)(burst + 0x10c) = 0x01040100;
            *(float *)(burst + 0x98) = lbl_801F7A54[0];
            *(unsigned int *)(burst + 0xd0) |= 4;
            *(float *)(burst + 0x5c) = lbl_801F7A60[0];
            *(float *)(burst + 0x9c) = lbl_801F7A5C[0];
            *(short *)(burst + 0xd4) = 50;
        }
        burst = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 16);
        if (burst) {
            *(unsigned int *)(burst + 0x10c) = 0x01040100;
            *(float *)(burst + 0x98) = lbl_801F7A54[0];
            *(float *)(burst + 0x5c) = lbl_801F7A58[0];
            *(float *)(burst + 0x9c) = lbl_801F7A5C[0];
            *(short *)(burst + 0xd4) = 50;
        }
        burst = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 16);
        if (burst) {
            *(unsigned int *)(burst + 0x10c) = 0x01040100;
            *(float *)(burst + 0x98) = lbl_801F7A54[0];
            *(unsigned int *)(burst + 0xd0) |= 4;
            *(float *)(burst + 0x5c) = lbl_801F7A60[0];
            *(float *)(burst + 0x9c) = lbl_801F7A5C[0];
            *(short *)(burst + 0xd4) = 50;
        }
        fn_80129E1C(actor, 20, 1);
        *(float *)(actor + 0xa4) = 0.0f;
        actor[0x92]++;
    case 6:
        if (fn_800E36CC(actor)) {
            distance = func_801B5900(fn_800E90A4((float *)(actor + 0x60), (float *)(player + 0x60)));
            if (actor[0x93] == 255)
                fn_800FE8C0(actor, 1, 4);
            else if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7A20[0] && !actor[0x7e7])
                fn_800FE8C0(actor, 1, 12);
            else if (!actor[0x7d0]) {
                if (distance >= lbl_801F7A64[0]) {
                    if (actor[0x7d5])
                        fn_800FE8C0(actor, 1, 7);
                    else
                        fn_800FE8C0(actor, 1, 6);
                    actor[0x7d5] = (actor[0x7d5] + 1) & 1;
                } else
                    fn_800FE8C0(actor, 1, 11);
            } else
                fn_800FE8C0(actor, 1, 0);
        }
        *(float *)(actor + 0xa4) += step;
        if (*(float *)(actor + 0xa4) == lbl_801F7A68[0]) {
            if (actor[0x93] == 255)
                fn_80005378(1, 5, lbl_801F7A68[0]);
            if (actor[0x93] == 0)
                fn_80005378(1, 10, lbl_801F7A6C[0]);
            if (actor[0x93] == 1)
                fn_80005378(1, 20, lbl_801F7A70[0]);
            if (actor[0x93] == 3)
                fn_80005378(1, 30, lbl_801F7A74[0]);
            if (actor[0x93] == 4)
                fn_80005378(1, 30, lbl_801F7A74[0]);
            if (actor[0x93] == 5)
                fn_80005378(1, 30, lbl_801F7A74[0]);
            if (actor[0x93] == 6)
                fn_80005378(1, 30, lbl_801F7A74[0]);
        }
        break;
    }
}

void fn_8001AADC(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern unsigned int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800A1780(void *, void *, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_8001EB18(unsigned char *, int);
    extern void fn_800E9668(void *, float *);
    extern const float lbl_801F7A78[], lbl_801F7A7C[], lbl_801F7A80[], lbl_801F7A84[];
    extern const float lbl_801F7A88[], lbl_801F7A8C[], lbl_801F7A90[], lbl_801F7A94[];
    extern const float lbl_801F7A98[], lbl_801F7A9C[], lbl_801F7AA8[], lbl_801F7AAC[];
    extern const float lbl_801F7AB0[], lbl_801F7AB4[], lbl_801F7AB8[], lbl_801F7ABC[];
    extern const float lbl_801F7AC0[], lbl_801F7AC4[], lbl_801F7AC8[], lbl_801F7ACC[], lbl_801F7AD0[];
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float turn, frame;
    float values[3];
    unsigned int i, count;
    int result;
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 1, 0, 5, 6);
        result = fn_8019D630() & 3;
        if (result == 1)
            fn_80129E1C(actor, 5, 1);
        else if (result == 2)
            fn_80129E1C(actor, 0x27, 1);
        else
            fn_80129E1C(actor, 0x28, 1);
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        turn = fn_800E9358(actor + 0x60, player + 0x60,
                           *(float *)(actor + 0x70), step * lbl_801F7A78[0]);
        *(float *)(actor + 0x70) += turn;
        while (*(float *)(actor + 0x70) >= lbl_801F7A7C[0])
            *(float *)(actor + 0x70) -= lbl_801F7A80[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7A84[0])
            *(float *)(actor + 0x70) += lbl_801F7A80[0];
        if (turn == lbl_801F7A88[0])
            actor[0x92]++;
        break;
    case 2:
        if (actor[0x94] == 0xb3)
            fn_800E348C(actor, 11, 15, 17, 4);
        else
            fn_800E348C(actor, 11, 0, 17, 4);
        if (fn_8019D630() & 1)
            fn_80129E1C(actor, 6, 1);
        else
            fn_80129E1C(actor, 0x37, 1);
        *(unsigned short *)(actor + 0xfb4) = 0;
        actor[0x796] = 0;
        if (*(float *)(actor + 0x70) < lbl_801F7A8C[0])
            *(float *)(actor + 0x2ec) = lbl_801F7A88[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F7A7C[0];
        values[0] = lbl_801F7A88[0];
        values[1] = lbl_801F7A90[0];
        if (*(float *)(actor + 0x2ec) > lbl_801F7A8C[0])
            values[2] = lbl_801F7A94[0];
        else
            values[2] = lbl_801F7A98[0];
        fn_800A1780(actor, values, lbl_801F7A9C[0]);
        actor[0x7d2] = 0;
        count = 5;
        if (actor[0x94] == 0xb3)
            count = 7;
        for (i = 0; i < count; i++) {
            if (actor[0x94] == 0xb3)
                effect = fn_8009F3C4(-1, 0x162007, 0x5e, 0, lbl_801F7A8C[0], 255,
                                     lbl_801F7A88[0], (float)(i * 200) + lbl_801F7AA8[0],
                                     *(float *)(player + 0x68) - lbl_801F7AAC[0] + (float)(i * 150),
                                     2, player[0x831], player[0x794]);
            else
                effect = fn_8009F3C4(-1, 0x162007, 0x5e, 0, lbl_801F7A8C[0], 255,
                                     lbl_801F7A88[0], (float)(i * 200) + lbl_801F7AA8[0],
                                     *(float *)(player + 0x68) - lbl_801F7AB0[0] + (float)(i * 150),
                                     2, player[0x831], player[0x794]);
            if (effect) {
                *(float *)(effect + 0x6c) = lbl_801F7AB4[0];
                *(float *)(effect + 0x78) = lbl_801F7AB8[0];
                *(float *)(effect + 0x7c) = lbl_801F7AB8[0];
                *(float *)(effect + 0x80) = lbl_801F7AB8[0];
                *(float *)(effect + 0x2d4) = *(float *)(player + 0x2d4);
                *(float *)(effect + 0x7f0) = lbl_801F7ABC[0];
                fn_800FE8C0(effect, 1, 1);
            }
        }
        actor[0x92]++;
    case 3:
        if (fn_800E36CC(actor)) {
            if (actor[0x796])
                actor[0x92] = 4;
            else {
                if (actor[0x7d6] <= 1)
                    fn_8001EB18(actor, 4);
                else
                    fn_8001EB18(actor, 6);
                actor[0x7d6]++;
                if (actor[0x7d6] > 2)
                    actor[0x7d6] = 0;
            }
        }
        frame = *(float *)(actor + 0xf4);
        if (frame == lbl_801F7AC0[0])
            fn_80129E1C(actor, 15, 1);
        if (frame == lbl_801F7AC4[0])
            fn_80129E1C(actor, 14, 1);
        fn_800E9668(actor, (float *)(actor + 0x268));
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * lbl_801F7AC8[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F7A7C[0])
            *(float *)(actor + 0x70) -= lbl_801F7A80[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7A84[0])
            *(float *)(actor + 0x70) += lbl_801F7A80[0];
        break;
    case 4:
        fn_800E348C(actor, 3, 0, 0, 6);
        result = fn_8019D630() & 3;
        if (result == 1)
            fn_80129E1C(actor, 5, 1);
        else if (result == 2)
            fn_80129E1C(actor, 0x27, 1);
        else
            fn_80129E1C(actor, 0x28, 1);
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < lbl_801F7A8C[0])
            *(float *)(actor + 0x70) = lbl_801F7A88[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7A7C[0];
        *(float *)(actor + 0x7ec) = lbl_801F7ACC[0];
        *(float *)(actor + 0x7f0) = lbl_801F7AD0[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= lbl_801F7A8C[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100;
        *(unsigned int *)(actor + 0x7a8) |= 0x40;
        *(float *)(actor + 0x7b0) = *(float *)(actor + 0x2d4);
        fn_800E36CC(actor);
        fn_800FE8D8(actor, 1, 2, 3, 255);
        break;
    }
}

void fn_8001B1B4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_80214C8C[], lbl_80214CC4[], lbl_80214CFC[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern unsigned int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800FE808(void *, float, float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern const float lbl_801F7AD4[], lbl_801F7AD8[], lbl_801F7ADC[], lbl_801F7AE0[];
    extern const float lbl_801F7AE4[], lbl_801F7AE8[], lbl_801F7AEC[], lbl_801F7AF0[];
    extern const float lbl_801F7AF4[], lbl_801F7AF8[], lbl_801F7AFC[], lbl_801F7B00[];
    extern const float lbl_801F7B04[], lbl_801F7B08[], lbl_801F7B0C[], lbl_801F7B10[];
    extern const float lbl_801F7B14[], lbl_801F7B18[], lbl_801F7B1C[], lbl_801F7B20[];
    extern const float lbl_801F7B24[], lbl_801F7B28[], lbl_801F7B2C[], lbl_801F7B30[], lbl_801F7B34[];
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float turn;
    float values[3];
    int result;
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 1, 0, 5, 6);
        result = fn_8019D630() & 3;
        if (result == 1)
            fn_80129E1C(actor, 5, 1);
        else if (result == 2)
            fn_80129E1C(actor, 0x27, 1);
        else
            fn_80129E1C(actor, 0x28, 1);
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        turn = fn_800E9358(actor + 0x60, player + 0x60,
                           *(float *)(actor + 0x70), step * lbl_801F7AD4[0]);
        *(float *)(actor + 0x70) += turn;
        while (*(float *)(actor + 0x70) >= lbl_801F7AD8[0])
            *(float *)(actor + 0x70) -= lbl_801F7ADC[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7AE0[0])
            *(float *)(actor + 0x70) += lbl_801F7ADC[0];
        if (turn == lbl_801F7AE4[0])
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 9, 0, 1, 4);
        *(float *)(actor + 0xa4) = lbl_801F7AE4[0];
        actor[0x7d4] = actor[0x7d2] = *(short *)(actor + 0x9c) = 0;
        actor[0x92]++;
    case 3:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        if (*(float *)(actor + 0xf4) == lbl_801F7AE8[0] ||
            *(float *)(actor + 0xf4) == lbl_801F7AEC[0]) {
            result = fn_8019D630() & 3;
            if (result == 1)
                fn_80129E1C(actor, 0x24, 1);
            else if (result == 2)
                fn_80129E1C(actor, 0x25, 1);
            else
                fn_80129E1C(actor, 0xb, 1);
        }
        *(float *)(actor + 0xa4) += step;
        if (*(float *)(actor + 0xa4) >= lbl_801F7AF0[0] && *(short *)(actor + 0x9c) <= 1) {
            values[0] = lbl_801F7AE4[0];
            values[1] = lbl_801F7AF4[0];
            if (*(float *)(actor + 0x70) < lbl_801F7AF8[0])
                values[2] = lbl_801F7AFC[0];
            else
                values[2] = lbl_801F7B00[0];
            fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
                        actor + 0x60, actor + 0x6c, values, values, 0, 0);
            effect = fn_800C513C(0x204, 1, values);
            if (effect) {
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                if (*(float *)(actor + 0x70) < lbl_801F7AF8[0]) {
                    *(unsigned int *)(effect + 0xd0) |= 4;
                    *(float *)(effect + 0x60) = lbl_801F7B04[0];
                } else
                    *(float *)(effect + 0x60) = lbl_801F7B08[0];
                *(float *)(effect + 0x238) = lbl_801F7B0C[0];
                *(float *)(effect + 0x98) = lbl_801F7B10[0];
            }
            *(float *)(actor + 0xa4) = lbl_801F7AE4[0];
            (*(short *)(actor + 0x9c))++;
        }
        break;
    case 4:
        if (actor[0x94] == 0xb3)
            fn_800E348C(actor, 10, 0, 5, 5);
        else
            fn_800E348C(actor, 10, 0, 1, 5);
        if (fn_8019D630() & 1)
            fn_80129E1C(actor, 4, 1);
        else
            fn_80129E1C(actor, 0x26, 1);
        if (*(float *)(actor + 0x70) < lbl_801F7AF8[0])
            *(float *)(actor + 0x70) = lbl_801F7AE4[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7AD8[0];
        *(float *)(actor + 0xa4) = lbl_801F7AE4[0];
        actor[0x796] = *(short *)(actor + 0xfb4) = 0;
        actor[0x92]++;
    case 5:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xf4) == lbl_801F7B14[0] ||
            *(float *)(actor + 0xf4) == lbl_801F7B18[0])
            fn_80129E1C(actor, 12, 1);
        if (actor[0x94] == 0xb3)
            fn_800FE808(actor, step * lbl_801F7B1C[0] * 2.0f, *(float *)(actor + 0x70));
        else
            fn_800FE808(actor, step * lbl_801F7B1C[0], *(float *)(actor + 0x70));
        *(float *)(actor + 0xa4) += step;
        if ((!(*(float *)(actor + 0xad4) <= lbl_801F7B20[0]) || *(int *)(actor + 0xadc)) &&
            (*(unsigned int *)(actor + 0x174) & 0x20)) {
            actor[0x92]++;
            goto spawn_effects;
        }
        if (!actor[0x796] && *(float *)(actor + 0xa4) < lbl_801F7B24[0]) {
spawn_effects:
            effect = fn_800DD9A0(actor, lbl_80214C8C);
            if (actor[0x94] == 0xb3 && effect)
                effect[0x3f] <<= 1;
            effect = fn_800DD9A0(actor, lbl_80214CC4);
            if (actor[0x94] == 0xb3 && effect)
                effect[0x3f] <<= 1;
            effect = fn_800DD9A0(actor, lbl_80214CFC);
            if (actor[0x94] == 0xb3 && effect)
                effect[0x3f] <<= 1;
        } else {
            *(float *)(actor + 0xac) = lbl_801F7B28[0];
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7AE8[0] && !actor[0x7e7])
                fn_800FE8C0(actor, 1, 12);
            else if (!actor[0x7d0])
                fn_800FE8C0(actor, 1, 11);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    case 6:
        fn_800E348C(actor, 14, 0, 1, 2);
        fn_80129E1C(actor, 8, 1);
        fn_80129E1C(actor, 13, 1);
        fn_80005378(1, 20, lbl_801F7B2C[0]);
        actor[0x830] = 0;
        actor[0x92]++;
    case 7:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0x7dc) = lbl_801F7B30[0];
            fn_800FE8C0(actor, 1, 9);
        }
        fn_800FE808(actor, -(step * lbl_801F7B34[0]), *(float *)(actor + 0x70));
        break;
    }
}

extern unsigned char lbl_802C6280[];

extern const float lbl_801F7B38[];

extern float fn_800E90A4(float*, float*);

int fn_8001B8C0(void* actor) {
    unsigned char* player = lbl_802C6280;
    if (fn_800E90A4((float*)((unsigned char*)actor + 0x60),
                    (float*)(player + 0x60)) < lbl_801F7B38[0] &&
        (*(unsigned int*)(player + 0x90) & 0xFFFF0000u) == 0x01060000u) {
        return 2;
    }
    return 0;
}

void fn_8001B924(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern unsigned int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A1780(void *, void *, float);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern float fn_800E93E8(float, float, float);
    extern int fn_8001B8C0(void *);
    extern void fn_800FAD58(int, void *);
    extern const float lbl_801F7B3C[], lbl_801F7B40[], lbl_801F7B44[];
    extern const float lbl_801F7B48[], lbl_801F7B4C[], lbl_801F7B50[];
    extern const float lbl_801F7B54[], lbl_801F7B58[], lbl_801F7B5C[];
    extern const float lbl_801F7B60[], lbl_801F7B64[], lbl_801F7B68[];
    extern const float lbl_801F7B6C[], lbl_801F7B70[], lbl_801F7B74[];
    extern const float lbl_801F7B78[], lbl_801F7B7C[], lbl_801F7B80[];
    extern const float lbl_801F7B84[], lbl_801F7B88[], lbl_801F7B8C[], lbl_801F7B90[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float values[3];
    float frame;
    int result;

    switch (actor[0x92]) {
    case 0:
        if (actor[0x94] == 0xb3)
            fn_800E348C(actor, 12, 17, 0, 8);
        else
            fn_800E348C(actor, 12, 0, 0, 8);
        switch ((int)(fn_8019D630() & 3)) {
        case 0: fn_80129E1C(actor, 7, 1); break;
        case 1: fn_80129E1C(actor, 0x42, 1); break;
        case 2: fn_80129E1C(actor, 0x43, 1); break;
        case 3: fn_80129E1C(actor, 7, 1); break;
        }
        *(short *)(actor + 0xfb4) = 0;
        actor[0x796] = 0;
        if (*(float *)(actor + 0x70) < lbl_801F7B3C[0])
            *(float *)(actor + 0x2ec) = lbl_801F7B40[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F7B44[0];
        actor[0x7d2] = 0;
        actor[0x7d4]++;
        values[0] = lbl_801F7B40[0];
        values[1] = lbl_801F7B48[0];
        if (*(float *)(actor + 0x2ec) > lbl_801F7B3C[0])
            values[2] = lbl_801F7B4C[0];
        else
            values[2] = lbl_801F7B50[0];
        fn_800A1780(actor, values, lbl_801F7B54[0]);
        values[0] = lbl_801F7B40[0];
        values[1] = lbl_801F7B58[0];
        if (*(float *)(actor + 0x2ec) > lbl_801F7B3C[0])
            values[2] = lbl_801F7B5C[0];
        else
            values[2] = lbl_801F7B60[0];
        fn_800A1780(actor, values, lbl_801F7B54[0]);
        values[0] = lbl_801F7B40[0];
        values[1] = lbl_801F7B64[0];
        if (*(float *)(actor + 0x2ec) > lbl_801F7B3C[0])
            values[2] = lbl_801F7B68[0];
        else
            values[2] = lbl_801F7B6C[0];
        fn_800A1780(actor, values, lbl_801F7B54[0]);
        actor[0x92]++;
    case 1:
        if (fn_800E36CC(actor)) {
            if (actor[0x7d4] > 3)
                actor[0x92]++;
            else if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7B70[0] && !actor[0x7e7])
                fn_800FE8C0(actor, 1, 12);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * lbl_801F7B74[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F7B44[0])
            *(float *)(actor + 0x70) -= lbl_801F7B78[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7B7C[0])
            *(float *)(actor + 0x70) += lbl_801F7B78[0];
        frame = *(float *)(actor + 0xf4);
        if (frame == lbl_801F7B70[0])
            fn_80129E1C(actor, 16, 1);
        if (frame >= lbl_801F7B80[0] && frame <= lbl_801F7B84[0]) {
            result = fn_8001B8C0(actor);
            if (result) {
                if (!actor[0x796])
                    fn_800FAD58(result, actor);
                actor[0x796] = 1;
            }
        }
        if (actor[0x796] && *(float *)(actor + 0xf4) >= lbl_801F7B88[0])
            actor[0x830] = 0;
        break;
    case 2:
        fn_800E348C(actor, 3, 0, 0, 6);
        result = fn_8019D630() & 3;
        if (result == 1)
            fn_80129E1C(actor, 5, 1);
        else if (result == 2)
            fn_80129E1C(actor, 0x27, 1);
        else
            fn_80129E1C(actor, 0x28, 1);
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < lbl_801F7B3C[0])
            *(float *)(actor + 0x70) = lbl_801F7B40[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7B44[0];
        *(float *)(actor + 0x7ec) = lbl_801F7B8C[0];
        *(float *)(actor + 0x7f0) = lbl_801F7B90[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= lbl_801F7B3C[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100;
        *(unsigned int *)(actor + 0x7a8) |= 0x40;
        *(float *)(actor + 0x7b0) = *(float *)(actor + 0x2d4);
        fn_800E36CC(actor);
        fn_800FE8D8(actor, 1, 2, 3, 255);
        break;
    }
}

extern unsigned int fn_8019D630(void);

extern int fn_80129E1C(void *, int, int);

extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);

extern int fn_800E36CC(unsigned char *);

extern void fn_800FE8C0(void *, int, int);

extern int fn_80005378(int, int, float);

extern unsigned char *lbl_803381B0;

extern const float lbl_801F7B94[], lbl_801F7B98[], lbl_801F7B9C[];

extern const float lbl_801F7BA0[], lbl_801F7BA4[], lbl_801F7BA8[];

extern const float lbl_801F7BAC[], lbl_801F7BB0[], lbl_801F7BB4[], lbl_801F7BB8[];

void fn_8001BE60(unsigned char *actor)
{
    float frame;
    unsigned char *game;

    switch (actor[0x92]) {
    case 0:
        switch ((int)(fn_8019D630() & 3)) {
        case 0: fn_80129E1C(actor, 0x15, 1); break;
        case 1: fn_80129E1C(actor, 0x34, 1); break;
        case 2: fn_80129E1C(actor, 0x35, 1); break;
        case 3: fn_80129E1C(actor, 0x36, 1); break;
        }
        fn_800E348C(actor, 8, 0, 0, 6);
        if (*(float *)(actor + 0x70) < lbl_801F7B94[0])
            *(float *)(actor + 0x70) = lbl_801F7B98[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7B9C[0];
        *(unsigned int *)(lbl_803381B0 + 0xaac) |= 0x20000000;
        actor[0x7d2] = 0;
        game = lbl_803381B0;
        *(float *)(game + 0x1bc8) = lbl_801F7BA0[0];
        *(float *)(game + 0x1bbc) = lbl_801F7BA4[0];
        *(unsigned int *)(game + 0xa78) |= 0x00800000;
        *(unsigned short *)(game + 0x52470) = 1;
        *(float *)(actor + 0x7c0) = lbl_801F7BA8[0];
        actor[0x92]++;
    case 1:
        if (fn_800E36CC(actor)) {
            fn_80129E1C(actor, 12, 1);
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7BAC[0] &&
                !actor[0x7e7])
                fn_800FE8C0(actor, 1, 12);
            else if (!actor[0x7d0])
                fn_800FE8C0(actor, 1, 11);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        frame = *(float *)(actor + 0xf4);
        if (frame == lbl_801F7BB0[0])
            fn_80129E1C(actor, 22, 1);
        if (frame == lbl_801F7BB4[0])
            fn_80005378(1, 10, lbl_801F7BB8[0]);
        break;
    }
}

void fn_8001C094(unsigned char *actor)
{
    extern float func_801B5900(float);
    extern void fn_800FE808(void *, float, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern float lbl_80214954[][3];
    extern const float lbl_801F7BBC[], lbl_801F7BC0[], lbl_801F7BC4[], lbl_801F7BC8[];
    extern const float lbl_801F7BCC[], lbl_801F7BD0[], lbl_801F7BD4[], lbl_801F7BD8[];
    extern const float lbl_801F7BDC[], lbl_801F7BE0[], lbl_801F7BE4[];
    extern const float lbl_801F7BF0[], lbl_801F7BF4[], lbl_801F7BF8[], lbl_801F7BFC[];
    extern const float lbl_801F7C00[], lbl_801F7C04[], lbl_801F7C08[];
    extern const float lbl_801F7C18[], lbl_801F7C1C[], lbl_801F7C20[], lbl_801F7C24[];
    extern const float lbl_801F7C28[], lbl_801F7C2C[], lbl_801F7C30[], lbl_801F7C34[], lbl_801F7C38[];
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float distance, best, frame;
    unsigned int i, count;
    int nearest;
    unsigned char *effect, *game, *burst;

    switch (actor[0x92]) {
    case 0:
        best = lbl_801F7BBC[0];
        for (i = 0, nearest = 0; i < 3; i++) {
            distance = func_801B5900(fn_800E90A4((float *)(actor + 0x60), lbl_80214954[i]));
            if (distance <= best) {
                best = distance;
                nearest = i;
            }
        }
        *(short *)(actor + 0x9c) = nearest;
        fn_800E348C(actor, 3, 0, 0, 6);
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < lbl_801F7BC0[0])
            *(float *)(actor + 0x70) = lbl_801F7BC4[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7BC8[0];
        *(float *)(actor + 0x7ec) = lbl_801F7BCC[0];
        if (nearest == 1)
            *(float *)(actor + 0x7ec) *= lbl_801F7BD0[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= lbl_801F7BC0[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100;
        actor[0x7d2] = 0;
        actor[0x92]++;
    case 1:
        if (*(float *)(actor + 0x7ec) <= step * lbl_801F7BD4[0]) {
            fn_800E348C(actor, 4, 0, 0, 3);
            game = lbl_803381B0;
            *(float *)(game + 0x1bc8) = lbl_801F7BD8[0];
            *(float *)(game + 0x1bbc) = lbl_801F7BDC[0];
            *(unsigned int *)(game + 0xa78) |= 0x00800000;
            *(short *)(game + 0x52470) = 1;
            *(float *)(actor + 0x7c0) = lbl_801F7BE0[0];
            actor[0x92]++;
        }
    case 2:
        fn_800E36CC(actor);
        distance = lbl_80214954[*(short *)(actor + 0x9c)][2] - *(float *)(actor + 0x68);
        *(float *)(actor + 0x7f0) = (int)(distance / lbl_801F7BE4[0]);
        if (*(float *)(actor + 0x70) >= lbl_801F7BC0[0])
            *(float *)(actor + 0x7f0) = -*(float *)(actor + 0x7f0);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            !actor[0x7e7] && *(float *)(actor + 0x7ec) <= lbl_801F7BC4[0])
            actor[0x92]++;
        else {
            if (*(float *)(actor + 0x7ec) > lbl_801F7BC4[0])
                *(float *)(actor + 0x7ec) += step * lbl_801F7BF0[0];
            else
                *(float *)(actor + 0x7ec) += step * lbl_801F7BF4[0];
        }
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        break;
    case 3:
        fn_800E348C(actor, 5, 0, 0, 4);
        fn_8009F3C4(-1, 0x162007, 0xbd, 0, lbl_801F7BC4[0], 255,
                      *(float *)(actor + 0x60), *(float *)(actor + 0x64),
                      *(float *)(actor + 0x68), 2, actor[0x831], actor[0x794]);
        burst = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 13);
        if (burst) {
            *(unsigned int *)(burst + 0x10c) = 0x01040100;
            *(float *)(burst + 0x98) = lbl_801F7BF8[0];
            *(float *)(burst + 0x5c) = lbl_801F7BFC[0];
            *(float *)(burst + 0x9c) = lbl_801F7C00[0];
            *(short *)(burst + 0xd4) = 50;
        }
        burst = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 13);
        if (burst) {
            *(unsigned int *)(burst + 0x10c) = 0x01040100;
            *(float *)(burst + 0x98) = lbl_801F7BF8[0];
            *(unsigned int *)(burst + 0xd0) |= 4;
            *(float *)(burst + 0x5c) = lbl_801F7C04[0];
            *(float *)(burst + 0x9c) = lbl_801F7C00[0];
            *(short *)(burst + 0xd4) = 50;
        }
        burst = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 16);
        if (burst) {
            *(unsigned int *)(burst + 0x10c) = 0x01040100;
            *(float *)(burst + 0x98) = lbl_801F7BF8[0];
            *(float *)(burst + 0x5c) = lbl_801F7BFC[0];
            *(float *)(burst + 0x9c) = lbl_801F7C00[0];
            *(short *)(burst + 0xd4) = 50;
        }
        burst = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 16);
        if (burst) {
            *(unsigned int *)(burst + 0x10c) = 0x01040100;
            *(float *)(burst + 0x98) = lbl_801F7BF8[0];
            *(unsigned int *)(burst + 0xd0) |= 4;
            *(float *)(burst + 0x5c) = lbl_801F7C04[0];
            *(float *)(burst + 0x9c) = lbl_801F7C00[0];
            *(short *)(burst + 0xd4) = 50;
        }
        fn_80129E1C(actor, 20, 1);
        fn_80005378(1, 10, lbl_801F7C08[0]);
        actor[0x92]++;
    case 4:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 5:
        switch ((int)(fn_8019D630() & 3)) {
        case 0: fn_80129E1C(actor, 0x15, 1); break;
        case 1: fn_80129E1C(actor, 0x34, 1); break;
        case 2: fn_80129E1C(actor, 0x35, 1); break;
        case 3: fn_80129E1C(actor, 0x36, 1); break;
        }
        fn_800E348C(actor, 8, 0, 0, 6);
        actor[0x92]++;
    case 6:
        if (fn_800E36CC(actor)) {
            count = 5;
            if (actor[0x94] == 0xb3)
                count = 7;
            for (i = 0; i < count; i++) {
                if (actor[0x94] == 0xb3)
                    effect = fn_8009F3C4(-1, 0x162007, 0x5e, 0, 1.5707963705062866f, 255,
                                         lbl_801F7BC4[0], (float)(i * 200) + 10400.0f,
                                         *(float *)(player + 0x68) - lbl_801F7C1C[0] + (float)(i * 150),
                                         2, player[0x831], player[0x794]);
                else
                    effect = fn_8009F3C4(-1, 0x162007, 0x5e, 0, 1.5707963705062866f, 255,
                                         lbl_801F7BC4[0], (float)(i * 200) + 10400.0f,
                                         *(float *)(player + 0x68) - lbl_801F7C20[0] + (float)(i * 150),
                                         2, player[0x831], player[0x794]);
                if (effect) {
                    *(float *)(effect + 0x6c) = lbl_801F7C24[0];
                    *(float *)(effect + 0x78) = 0.3f;
                    *(float *)(effect + 0x7c) = 0.3f;
                    *(float *)(effect + 0x80) = 0.3f;
                    *(float *)(effect + 0x2d4) = *(float *)(player + 0x2d4);
                    *(float *)(effect + 0x7f0) = lbl_801F7C2C[0];
                    fn_800FE8C0(effect, 1, 1);
                }
            }
            *(float *)(actor + 0xa4) = lbl_801F7BC4[0];
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7BCC[0] &&
                !actor[0x7e7])
                fn_800FE8C0(actor, 1, 12);
            else if (!actor[0x7d0])
                fn_800FE8C0(actor, 1, 11);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        frame = *(float *)(actor + 0xf4);
        if (frame == lbl_801F7C30[0])
            fn_80129E1C(actor, 22, 1);
        if (frame == lbl_801F7C34[0])
            fn_80005378(1, 10, lbl_801F7C38[0]);
        break;
    }
}

void fn_8001C8D0(unsigned char *actor)
{
    extern float fn_800E93E8(float, float, float);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern const float lbl_801F7C3C[], lbl_801F7C40[], lbl_801F7C44[], lbl_801F7C48[];
    extern const float lbl_801F7C4C[], lbl_801F7C50[], lbl_801F7C54[], lbl_801F7C58[];
    extern const float lbl_801F7C5C[], lbl_801F7C60[], lbl_801F7C64[], lbl_801F7C68[];
    extern const float lbl_801F7C6C[], lbl_801F7C70[], lbl_801F7C74[], lbl_801F7C78[];
    extern const float lbl_801F7C7C[], lbl_801F7C80[], lbl_801F7C84[];
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float turn;
    unsigned char *game;
    unsigned char *spawn;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 1, 0, 5, 2);
        if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F7C3C[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F7C40[0];
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        turn = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), step * lbl_801F7C44[0]);
        *(float *)(actor + 0x70) += turn;
        while (*(float *)(actor + 0x70) >= lbl_801F7C40[0])
            *(float *)(actor + 0x70) -= lbl_801F7C48[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7C4C[0])
            *(float *)(actor + 0x70) += lbl_801F7C48[0];
        if (turn == lbl_801F7C3C[0])
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 13, 0, 0, 3);
        if (*(float *)(actor + 0x70) < lbl_801F7C50[0])
            *(float *)(actor + 0x70) = lbl_801F7C3C[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7C40[0];
        actor[0x7d2] = 0;
        game = lbl_803381B0;
        *(float *)(game + 0x1bc8) = lbl_801F7C54[0];
        *(float *)(game + 0x1bbc) = lbl_801F7C58[0];
        *(unsigned int *)(game + 0xa78) |= 0x00800000;
        actor[0x92]++;
    case 3:
        if (fn_800E36CC(actor)) {
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7C5C[0] && !actor[0x7e7])
                fn_800FE8C0(actor, 1, 12);
            else
                fn_800FE8C0(actor, 1, 11);
        }
        if (*(float *)(actor + 0xf4) == lbl_801F7C60[0]) {
            fn_80129E1C(actor, 62, 1);
            actor[0x7d0] = 0;
            *(unsigned int *)(actor + 0x17c) = (*(unsigned int *)(actor + 0x17c) & ~0x100000U) | 0x80000U;
            if (actor[0x94] == 0xb3)
                spawn = fn_800F47C8(-1, 0x40007, 0xe3, 0, 0.0f, 255, 0.0f,
                                     *(float *)(actor + 0x64) + lbl_801F7C64[0], *(float *)(actor + 0x68), 2, actor[0x794]);
            else
                spawn = fn_800F47C8(-1, 0x40007, 0x7d, 0, 0.0f, 255, 0.0f,
                                     *(float *)(actor + 0x64) + lbl_801F7C64[0], *(float *)(actor + 0x68), 2, actor[0x794]);
            if (spawn) {
                if (*(float *)(actor + 0x70) > lbl_801F7C50[0]) {
                    *(float *)(spawn + 0x68) -= lbl_801F7C68[0];
                    *(float *)(spawn + 0x6c) = lbl_801F7C6C[0];
                    *(float *)(spawn + 0x7ac) = lbl_801F7C70[0];
                    *(float *)(spawn + 0x7b8) = lbl_801F7C74[0];
                } else {
                    *(float *)(spawn + 0x64) += lbl_801F7C78[0];
                    *(float *)(spawn + 0x68) += lbl_801F7C68[0];
                    *(float *)(spawn + 0x6c) = lbl_801F7C7C[0];
                    *(float *)(spawn + 0x7ac) = lbl_801F7C80[0];
                    *(float *)(spawn + 0x7b8) = lbl_801F7C84[0];
                }
                while (*(float *)(spawn + 0x6c) >= lbl_801F7C40[0])
                    *(float *)(spawn + 0x6c) -= lbl_801F7C48[0];
                while (*(float *)(spawn + 0x6c) <= lbl_801F7C4C[0])
                    *(float *)(spawn + 0x6c) += lbl_801F7C48[0];
            }
        }
        break;
    }
}

extern const float lbl_801F7C88[], lbl_801F7C8C[], lbl_801F7C90[];

extern const float lbl_801F7C94[], lbl_801F7C98[], lbl_801F7C9C[];

extern const float lbl_801F7CA0[], lbl_801F7CA4[], lbl_801F7CA8[];

extern void fn_800A1924(void *, float *, float *, int, int);

extern void fn_800A1B68(unsigned char *);

extern void fn_8001EB18(unsigned char *, int);

void fn_8001CD14(unsigned char *actor)
{
    float first[3];
    float second[3];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float zero;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 15, 0, 1, 6);
        fn_80129E1C(actor, 9, 1);
        if (*(float *)(actor + 0x70) < lbl_801F7C88[0])
            *(float *)(actor + 0x70) = lbl_801F7C8C[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7C90[0];
        first[0] = lbl_801F7C8C[0];
        first[1] = lbl_801F7C94[0];
        first[2] = lbl_801F7C8C[0];
        second[0] = lbl_801F7C98[0];
        second[1] = lbl_801F7C8C[0];
        second[2] = lbl_801F7C9C[0];
        fn_800A1924(actor, first, second, 3, 0);
        actor[0x7d2] = 0;
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += step * lbl_801F7CA0[0];
        while (*(float *)(actor + 0x70) >= lbl_801F7C90[0])
            *(float *)(actor + 0x70) -= lbl_801F7CA4[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7CA8[0])
            *(float *)(actor + 0x70) += lbl_801F7CA4[0];
        *(float *)(actor + 0x7dc) -= step;
        zero = lbl_801F7C8C[0];
        if (*(float *)(actor + 0x7dc) < zero) {
            fn_800A1B68(actor);
            *(float *)(actor + 0x7dc) = zero;
            *(unsigned int *)(actor + 0x7a8) &= ~0x100U;
            switch ((int)(fn_8019D630() & 3)) {
            case 0: fn_80129E1C(actor, 0x38, 1); break;
            case 1: fn_80129E1C(actor, 0x39, 1); break;
            case 2: fn_80129E1C(actor, 0x3a, 1); break;
            case 3: fn_80129E1C(actor, 0x39, 1); break;
            }
            fn_8001EB18(actor, 7);
        }
        break;
    }
}

void fn_8001CF60(unsigned char *actor)
{
    extern void *fn_800A1DAC(void *, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern float fn_800E93E8(float, float, float);
    extern const float lbl_801F7CAC[], lbl_801F7CB0[], lbl_801F7CB4[];
    extern const float lbl_801F7CB8[], lbl_801F7CBC[], lbl_801F7CC0[], lbl_801F7CC4[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *other;
    unsigned char *game;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 17, 0, 1, 4);
        if (actor[0x94] == 0xb3)
            other = fn_800A1DAC(0, 0xe3);
        else
            other = fn_800A1DAC(0, 0x7d);
        if (other) {
            if (*(float *)(other + 0x68) > *(float *)(actor + 0x68))
                *(float *)(actor + 0x2ec) = lbl_801F7CAC[0];
            else
                *(float *)(actor + 0x2ec) = lbl_801F7CB0[0];
        }
        fn_800A1B68(actor);
        *(unsigned int *)(actor + 0x7a8) &= ~0x100U;
        *(float *)(actor + 0x7dc) = lbl_801F7CAC[0];
        *(float *)(actor + 0xa4) = lbl_801F7CAC[0];
        actor[0x92]++;
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
                                                *(float *)(actor + 0x2ec),
                                                step * lbl_801F7CB4[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F7CB0[0])
            *(float *)(actor + 0x70) -= lbl_801F7CB8[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7CBC[0])
            *(float *)(actor + 0x70) += lbl_801F7CB8[0];
        *(float *)(actor + 0x7ec) = step * lbl_801F7CC0[0];
        break;
    case 2:
        fn_800E348C(actor, 18, 0, 1, 2);
        fn_80129E1C(actor, 0x44, 1);
        actor[0x7d0] = 1;
        *(unsigned int *)(actor + 0x17c) |= 0x100000;
        *(unsigned int *)(actor + 0x17c) &= ~0x80000U;
        if (actor[0x94] == 0xb3)
            other = fn_800F47C8(-1, 7, 0xe2, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f,
                                  2, actor[0x794]);
        else
            other = fn_800F47C8(-1, 7, 0x68, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f,
                                  2, actor[0x794]);
        if (other)
            fn_800EA618(other + 0x250, actor, 9);
        switch ((int)(fn_8019D630() & 3)) {
        case 0: fn_80129E1C(actor, 0x3b, 1); break;
        case 1: fn_80129E1C(actor, 0x3c, 1); break;
        case 2: fn_80129E1C(actor, 0x3d, 1); break;
        case 3: fn_80129E1C(actor, 0x3b, 1); break;
        }
        actor[0x92]++;
    case 3:
        if (fn_800E36CC(actor)) {
            game = lbl_803381B0;
            if (*(short *)(game + 0x52470) == 0) {
                *(float *)(game + 0x1bc8) = lbl_801F7CAC[0];
                *(float *)(game + 0x1bbc) = lbl_801F7CAC[0];
                *(unsigned int *)(game + 0xa78) &= ~0x800000U;
            }
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7CC4[0] &&
                !actor[0x7e7])
                fn_800FE8C0(actor, 1, 12);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
                                                *(float *)(actor + 0x2ec),
                                                step * lbl_801F7CB4[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F7CB0[0])
            *(float *)(actor + 0x70) -= lbl_801F7CB8[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7CBC[0])
            *(float *)(actor + 0x70) += lbl_801F7CB8[0];
        *(float *)(actor + 0x7ec) = step * lbl_801F7CC0[0];
        break;
    }
}

void fn_8001D398(unsigned char *actor)
{
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern float func_801B5900(float);
    extern float lbl_80214954[][3];
    extern const float lbl_801F7CC8[], lbl_801F7CCC[], lbl_801F7CD0[], lbl_801F7CD4[];
    extern const float lbl_801F7CD8[], lbl_801F7CDC[], lbl_801F7CE0[], lbl_801F7CE4[];
    extern const float lbl_801F7CF0[], lbl_801F7CF4[], lbl_801F7CF8[], lbl_801F7CFC[];
    extern const float lbl_801F7D00[], lbl_801F7D04[], lbl_801F7D08[], lbl_801F7D0C[];
    extern const float lbl_801F7D10[], lbl_801F7D14[], lbl_801F7D18[], lbl_801F7D1C[];
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    /* Keep the repeated separation checks in the original FPR. */
    register float dz asm("fr1");
    float distance, maxDistance;
    int dy, best;
    unsigned int i;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 2, 0, 5, 4);
        fn_80129E1C(actor, 2, 1);
        *(float *)(actor + 0xa4) = lbl_801F7CC8[0];
        actor[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
            *(float *)(actor + 0x70), step * lbl_801F7CCC[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F7CD0[0])
            *(float *)(actor + 0x70) -= lbl_801F7CD4[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7CD8[0])
            *(float *)(actor + 0x70) += lbl_801F7CD4[0];
        fn_800FE808(actor, -(step * lbl_801F7CDC[0]), *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7CE0[0] && !actor[0x7e7]) {
            fn_800FE8C0(actor, 1, 12);
            break;
        }
        dy = (int)(*(float *)(actor + 0x64) - *(float *)(player + 0x64));
        dz = *(float *)(actor + 0x68) - *(float *)(player + 0x68);
        dy = __builtin_abs(dy);
        if (dz < lbl_801F7CC8[0])
            dz = -dz;
        if (dz < lbl_801F7CE4[0] && (float)dy <= lbl_801F7CF0[0]) {
            if (*(float *)(player + 0x68) < lbl_801F7CF4[0]) {
                if (*(float *)(actor + 0x68) <= lbl_801F7CF8[0]) {
                    if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
                        fn_800FE8D8(actor, 1, 2, 0, 6);
                    else
                        fn_800FE8D8(actor, 1, 2, 0, 5);
                }
            } else if (*(float *)(player + 0x68) >= lbl_801F7CFC[0]) {
                if (*(float *)(actor + 0x68) >= lbl_801F7CF8[0]) {
                    if (*(float *)(player + 0x68) <= *(float *)(actor + 0x68))
                        fn_800FE8D8(actor, 1, 2, 0, 4);
                    else
                        fn_800FE8D8(actor, 1, 2, 0, 3);
                }
            }
        } else
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 0, 0, 1, 4);
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
            *(float *)(actor + 0x70), step * lbl_801F7CCC[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F7CD0[0])
            *(float *)(actor + 0x70) -= lbl_801F7CD4[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7CD8[0])
            *(float *)(actor + 0x70) += lbl_801F7CD4[0];
        dy = (int)(*(float *)(actor + 0x64) - *(float *)(player + 0x64));
        dz = *(float *)(actor + 0x68) - *(float *)(player + 0x68);
        dy = __builtin_abs(dy);
        if (dz < lbl_801F7CC8[0])
            dz = -dz;
        if (dz < lbl_801F7CE4[0] && (float)dy <= lbl_801F7CF0[0]) {
            if (*(float *)(player + 0x68) < lbl_801F7CF4[0]) {
                if (*(float *)(actor + 0x68) <= lbl_801F7CF8[0]) {
                    if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
                        fn_800FE8D8(actor, 1, 2, 0, 6);
                    else
                        fn_800FE8D8(actor, 1, 2, 0, 5);
                }
            } else if (*(float *)(player + 0x68) >= lbl_801F7CFC[0]) {
                if (*(float *)(actor + 0x68) >= lbl_801F7CF8[0]) {
                    if (*(float *)(player + 0x68) <= *(float *)(actor + 0x68))
                        fn_800FE8D8(actor, 1, 2, 0, 4);
                    else
                        fn_800FE8D8(actor, 1, 2, 0, 3);
                }
            } else
                actor[0x92] = 0;
        }
        break;
    case 4:
        fn_800E348C(actor, 2, 0, 5, 4);
        fn_80129E1C(actor, 2, 1);
        *(float *)(actor + 0xa4) = lbl_801F7CC8[0];
        actor[0x92]++;
        /* fall through */
    case 5:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        else if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7CE0[0] && !actor[0x7e7])
            fn_800FE8C0(actor, 1, 12);
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
            *(float *)(actor + 0x70), step * lbl_801F7CCC[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F7CD0[0])
            *(float *)(actor + 0x70) -= lbl_801F7CD4[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7CD8[0])
            *(float *)(actor + 0x70) += lbl_801F7CD4[0];
        fn_800FE808(actor, -(step * lbl_801F7CDC[0]), *(float *)(actor + 0x70));
        break;
    case 6:
        maxDistance = lbl_801F7CC8[0];
        i = 0;
        best = 0;
        for (; i < 3; ++i) {
            distance = func_801B5900(fn_800E90A4((float *)(actor + 0x60), lbl_80214954[i]));
            if (distance >= maxDistance) {
                maxDistance = distance;
                best = i;
            }
        }
        *(short *)(actor + 0x9c) = best;
        fn_800E348C(actor, 3, 0, 0, 6);
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < lbl_801F7D00[0])
            *(float *)(actor + 0x70) = lbl_801F7CC8[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7CD0[0];
        *(float *)(actor + 0x7ec) = lbl_801F7D04[0];
        if (best == 1)
            *(float *)(actor + 0x7ec) *= lbl_801F7D08[0];
        distance = lbl_80214954[*(short *)(actor + 0x9c)][2] - *(float *)(actor + 0x68);
        *(float *)(actor + 0x7f0) = distance / lbl_801F7D0C[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= lbl_801F7D00[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100;
        actor[0x7d2] = 0;
        actor[0x92]++;
        /* fall through */
    case 7:
        if (*(float *)(actor + 0x7ec) <= step * lbl_801F7D10[0]) {
            fn_800E348C(actor, 4, 0, 0, 3);
            actor[0x92]++;
        }
        /* fall through */
    case 8:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && !actor[0x7e7] &&
            *(float *)(actor + 0x7ec) <= lbl_801F7CC8[0]) {
            if (func_801B5900(fn_800E90A4((float *)(actor + 0x60), (float *)(player + 0x60))) >= lbl_801F7D14[0]) {
                if (actor[0x7d5])
                    fn_800FE8C0(actor, 1, 7);
                else
                    fn_800FE8C0(actor, 1, 6);
                actor[0x7d5] = (actor[0x7d5] + 1) & 1;
            } else
                actor[0x92] = 2;
        } else {
            if (*(float *)(actor + 0x7ec) > lbl_801F7CC8[0])
                *(float *)(actor + 0x7ec) += step * lbl_801F7D18[0];
            else
                *(float *)(actor + 0x7ec) += step * lbl_801F7D1C[0];
        }
        break;
    }
}

void fn_8001DC6C(unsigned char *actor)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern const float lbl_801F7D20[], lbl_801F7D24[], lbl_801F7D28[];
    extern const float lbl_801F7D2C[], lbl_801F7D30[], lbl_801F7D34[], lbl_801F7D38[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 4, 0, 0, 4);
        actor[0x7e7] = 1;
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            !actor[0x7e7] && *(float *)(actor + 0x7ec) <= 0.0f)
            actor[0x92]++;
        else
            *(float *)(actor + 0x7ec) += step * lbl_801F7D24[0];
        break;
    case 2:
        fn_800E348C(actor, 5, 0, 0, 4);
        fn_8009F3C4(-1, 0x162007, 0xbd, 0, 0.0f, 255,
                      *(float *)(actor + 0x60), *(float *)(actor + 0x64),
                      *(float *)(actor + 0x68), 2, actor[0x831], actor[0x794]);
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 13);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = lbl_801F7D28[0];
            *(float *)(effect + 0x5c) = lbl_801F7D2C[0];
            *(float *)(effect + 0x9c) = lbl_801F7D30[0];
            *(short *)(effect + 0xd4) = 50;
        }
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 13);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = lbl_801F7D28[0];
            *(unsigned int *)(effect + 0xd0) |= 4;
            *(float *)(effect + 0x5c) = lbl_801F7D34[0];
            *(float *)(effect + 0x9c) = lbl_801F7D30[0];
            *(short *)(effect + 0xd4) = 50;
        }
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 16);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = lbl_801F7D28[0];
            *(float *)(effect + 0x5c) = lbl_801F7D2C[0];
            *(float *)(effect + 0x9c) = lbl_801F7D30[0];
            *(short *)(effect + 0xd4) = 50;
        }
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 16);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = lbl_801F7D28[0];
            *(unsigned int *)(effect + 0xd0) |= 4;
            *(float *)(effect + 0x5c) = lbl_801F7D34[0];
            *(float *)(effect + 0x9c) = lbl_801F7D30[0];
            *(short *)(effect + 0xd4) = 50;
        }
        fn_80129E1C(actor, 20, 1);
        *(float *)(actor + 0xa4) = 0.0f;
        actor[0x92]++;
    case 3:
        if (fn_800E36CC(actor)) {
            if (!actor[0x7d0])
                fn_800FE8C0(actor, 1, 11);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        *(float *)(actor + 0xa4) += step;
        if (*(float *)(actor + 0xa4) == lbl_801F7D38[0])
            fn_80005378(1, 10, lbl_801F7D38[0]);
        break;
    }
}

void fn_8001DFB4(unsigned char *actor)
{
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800A28E8(int);
    extern float func_801B5900(float);
    extern const float lbl_801F7D3C[], lbl_801F7D40[], lbl_801F7D44[], lbl_801F7D48[];
    extern const float lbl_801F7D4C[], lbl_801F7D50[], lbl_801F7D54[], lbl_801F7D58[];
    extern const float lbl_801F7D5C[], lbl_801F7D60[], lbl_801F7D64[];
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float zero;
    unsigned char *effect;
    unsigned char *game;
    int increment;

    switch (actor[0x92]) {
    case 0:
        switch ((int)(fn_8019D630() & 7)) {
        case 0: fn_80129E1C(actor, 0x2a, 1); break;
        case 1: fn_80129E1C(actor, 0x2b, 1); break;
        case 2: fn_80129E1C(actor, 0x2c, 1); break;
        case 3: fn_80129E1C(actor, 0x2d, 1); break;
        case 4: fn_80129E1C(actor, 0x2e, 1); break;
        }
        fn_80129E1C(actor, 0x11, 1);
        fn_800E348C(actor, 6, 0, 0, 2);
        fn_800A1B68(actor);
        zero = lbl_801F7D3C[0];
        *(float *)(actor + 0x7dc) = zero;
        *(unsigned int *)(actor + 0x7a8) &= ~0x100U;
        increment = fn_800A28E8(100);
        game = lbl_803381B0;
        *(unsigned short *)(actor + 0xfb4) += increment;
        *(float *)(actor + 0xa4) = zero;
        if ((*(unsigned int *)(game + 0xaa4) & 0x40000000U) && game[0x52453])
            *(unsigned short *)(game + 0x5246e) -= 200;
        else
            *(unsigned short *)(lbl_803381B0 + 0x5246e) -= 100;
        effect = fn_800F47C8(-1, 7, 0xf5, 1, 0.0f, 255, 0.0f, 0.0f, 0.0f, 2, actor[0x794]);
        if (effect)
            fn_800EA618(effect + 0x250, actor, 9);
        actor[0x92]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x7ec) = step * lbl_801F7D40[0];
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
                                                *(float *)(actor + 0x70), step * lbl_801F7D44[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F7D48[0])
            *(float *)(actor + 0x70) -= lbl_801F7D4C[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7D50[0])
            *(float *)(actor + 0x70) += lbl_801F7D4C[0];
        *(float *)(actor + 0xa4) += step;
        if (*(float *)(actor + 0xa4) == lbl_801F7D54[0] &&
            *(short *)(lbl_803381B0 + 0x5246e) <= 0) {
            switch ((int)(fn_8019D630() & 3)) {
            case 0: fn_80129E1C(actor, 0x3f, 1); break;
            case 1: fn_80129E1C(actor, 0x40, 1); break;
            case 2: fn_80129E1C(actor, 0x41, 1); break;
            case 3: fn_80129E1C(actor, 0x40, 1); break;
            }
            actor[0x7d0] = 0;
            *(unsigned int *)(actor + 0x17c) = (*(unsigned int *)(actor + 0x17c) & ~0x100000U) | 0x80000U;
            *(float *)(actor + 0xac) = lbl_801F7D58[0];
        }
        if (*(float *)(actor + 0xa4) >= lbl_801F7D5C[0]) {
            if (actor[0x7d0]) {
                if (*(short *)(actor + 0xfb4) > 599) {
                    if (actor[0x7d5])
                        fn_800FE8C0(actor, 1, 7);
                    else
                        fn_800FE8C0(actor, 1, 6);
                    actor[0x7d5] = (actor[0x7d5] + 1) & 1;
                } else {
                    if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7D60[0])
                        fn_800FE8C0(actor, 1, 12);
                    else
                        fn_800FE8C0(actor, 1, 0);
                }
            } else
                fn_800FE8C0(actor, 1, 11);
        } else {
            if (*(short *)(actor + 0xfb4) > 599 &&
                func_801B5900(fn_800E90A4((float *)(actor + 0x60),
                                         (float *)(player + 0x60))) <= lbl_801F7D64[0])
                fn_8001EB18(actor, 3);
        }
        break;
    }
}

extern void (*lbl_802149CC[])(unsigned char *entity);

extern void fn_800A1B68(unsigned char *entity);

extern const float lbl_801F7D68[];

extern const float lbl_801F7D6C[];

void fn_8001E41C(unsigned char *entity)
{
    float zero;

    lbl_802149CC[entity[0x91]](entity);
    *(float *)(entity + 0x7DC) -= lbl_801F7D68[0];
    zero = lbl_801F7D6C[0];
    if (*(float *)(entity + 0x7DC) < zero) {
        fn_800A1B68(entity);
        *(float *)(entity + 0x7DC) = zero;
        *(unsigned int *)(entity + 0x7A8) &= ~0x100U;
    }
}

extern const float lbl_801F7D70[], lbl_801F7D74[], lbl_801F7D78[];

extern const float lbl_801F7D7C[], lbl_801F7D80[], lbl_801F7D84[], lbl_801F7D88[];

extern int fn_800A28E8(int);

extern float func_801B5900(float);

void fn_8001E4A4(unsigned char *actor)
{
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float zero;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 16, 0, 0, 0);
        switch ((int)(fn_8019D630() & 7)) {
        case 0: fn_80129E1C(actor, 0x2f, 1); break;
        case 1: fn_80129E1C(actor, 0x30, 1); break;
        case 2: fn_80129E1C(actor, 0x31, 1); break;
        case 3: fn_80129E1C(actor, 0x32, 1); break;
        case 4: fn_80129E1C(actor, 0x33, 1); break;
        }
        if (*(float *)(actor + 0x70) < lbl_801F7D70[0])
            *(float *)(actor + 0x70) = lbl_801F7D74[0];
        else
            *(float *)(actor + 0x70) = lbl_801F7D78[0];
        zero = lbl_801F7D74[0];
        if (*(float *)(actor + 0x7dc) <= zero)
            *(unsigned short *)(actor + 0xfb4) += fn_800A28E8(100);
        if (*(float *)(actor + 0xb0) <= zero)
            *(float *)(actor + 0xb0) = lbl_801F7D7C[0];
        actor[0x7d3]++;
        actor[0x92]++;
    case 1:
        if (*(float *)(actor + 0x7dc) <= lbl_801F7D74[0]) {
            if (actor[0x7d0]) {
                *(float *)(actor + 0xb0) -= step;
                if (*(float *)(actor + 0xb0) <= lbl_801F7D74[0])
                    actor[0x830] = 0xff;
            }
            if (actor[0x7d3] > (int)((fn_8019D630() & 3) + 10)) {
                if (actor[0x7d0]) {
                    actor[0x830] = 0xff;
                    if (*(short *)(actor + 0xfb4) > 599 &&
                        func_801B5900(fn_800E90A4((float *)(actor + 0x60),
                                                 (float *)(player + 0x60))) <= lbl_801F7D80[0]) {
                        fn_800E36CC(actor);
                        fn_8001EB18(actor, 3);
                        break;
                    }
                } else
                    *(float *)(actor + 0xac) = lbl_801F7D84[0];
            }
        }
        if (fn_800E36CC(actor)) {
            if (*(float *)(actor + 0x7dc) <= lbl_801F7D74[0]) {
                if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7D88[0] &&
                    !actor[0x7e7])
                    fn_800FE8C0(actor, 1, 12);
                else if (!actor[0x7d0])
                    fn_800FE8C0(actor, 1, 11);
                else
                    fn_800FE8C0(actor, 1, 0);
            } else
                fn_800FE8C0(actor, 1, 9);
        }
        break;
    }
}

extern const float lbl_801F7D8C[];

extern const float lbl_801F7D90[];

extern const float lbl_801F7D94[];

extern const float lbl_801F7D98[];

extern const float lbl_801F7D9C[];

extern const float lbl_801F7DA0[];

extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);

extern int fn_80129E1C(void *, int, int);

extern int fn_800A28E8(int);

extern unsigned int fn_8019D630(void);

extern int fn_800E36CC(unsigned char *);

extern float func_801B5900(float);

extern void fn_8001EB18(unsigned char *, int);

extern void fn_800FE8C0(void *, int, int);

void fn_8001E79C(unsigned char *actor)
{
    unsigned char *player = lbl_802C6280;
    float zero;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 7, 0, 0, 0);
        fn_80129E1C(actor, 10, 1);
        fn_80129E1C(actor, 18, 1);
        zero = lbl_801F7D8C[0];
        if (*(float *)(actor + 0x7dc) <= zero)
            *(unsigned short *)(actor + 0xfb4) += fn_800A28E8(100);
        if (*(float *)(actor + 0x70) < lbl_801F7D90[0])
            *(float *)(actor + 0x70) = zero;
        else
            *(float *)(actor + 0x70) = lbl_801F7D94[0];
        actor[0x7d1] = 0;
        actor[0x7d3]++;
        actor[0x92]++;
    case 1:
        if (*(float *)(actor + 0x7dc) <= lbl_801F7D8C[0]) {
            if (actor[0x7d3] > (int)((fn_8019D630() & 3) + 10)) {
                if (actor[0x7d0])
                    actor[0x830] = 0xff;
                else
                    *(float *)(actor + 0xac) = lbl_801F7D98[0];
            }
        }
        if (fn_800E36CC(actor)) {
            if (actor[0x7d0]) {
                if (*(short *)(actor + 0xfb4) > 599 &&
                    func_801B5900(fn_800E90A4((float *)(actor + 0x60),
                                             (float *)(player + 0x60))) <= lbl_801F7D9C[0]) {
                    fn_8001EB18(actor, 3);
                    break;
                }
                if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F7DA0[0] &&
                    !actor[0x7e7])
                    fn_800FE8C0(actor, 1, 12);
                else
                    fn_800FE8C0(actor, 1, 0);
            } else {
                fn_800FE8C0(actor, 1, 11);
            }
        }
        break;
    }
}

extern unsigned char *lbl_803381B0;

extern const float lbl_801F7DA4[];

extern const float lbl_801F7DA8[];

extern void fn_800A39E0(unsigned char *actor);

extern float fn_800E9F74(float value, int places);

void fn_8001E9A8(unsigned char *actor)
{
    float step = *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0x8c) &= 0xffff6ffbU;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(float *)(actor + 0xa4) = lbl_801F7DA4[0];
        fn_800A39E0(actor);
        actor[0x7d0] = 0;
        actor[0x92]++;
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10:
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F7DA4[0]) {
            *(float *)(actor + 0xa4) = lbl_801F7DA8[0];
            actor[0x92]++;
        }
        break;
    case 11:
        *(unsigned int *)(actor + 0x8c) &= 0xffff6fffU;
        *(unsigned int *)(actor + 0x7a8) |= 0x80000000U;
        break;
    }
}

extern int fn_800E36CC(unsigned char *entity);

void fn_8001EAB8(unsigned char *entity)
{
    fn_800E36CC(entity);
}

extern int fn_800E36CC(unsigned char *);

void fn_8001EAD8(unsigned char *actor)
{
    fn_800E36CC(actor);
}

extern int fn_800E36CC(unsigned char *);

void fn_8001EAF8(unsigned char *entity)
{
    fn_800E36CC(entity);
}

extern void fn_800FE8C0(void *, int, int);

extern void fn_800FE8D8(void *, int, int, int, int);

void fn_8001EB18(unsigned char *actor, int action)
{
    actor[0x7d3] = 0;
    if (actor[0x7d0]) {
        if (action == 6 || action == 7) {
            if (actor[0x7d5])
                fn_800FE8C0(actor, 1, 7);
            else
                fn_800FE8C0(actor, 1, 6);
            actor[0x7d5] = (actor[0x7d5] + 1) & 1;
        } else if (action == 5) {
            if (actor[0x7d4] > 2) {
                actor[0x7d4] = 0;
                fn_800FE8C0(actor, 1, 4);
            } else {
                fn_800FE8C0(actor, 1, 5);
            }
        } else {
            fn_800FE8C0(actor, 1, action);
        }
    } else {
        if (action == 3 || action == 4)
            fn_800FE8D8(actor, 1, 2, 0, 2);
        else
            fn_800FE8C0(actor, 1, 11);
    }
}
