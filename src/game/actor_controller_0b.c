#include "include_asm.h"

void fn_800457B0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F9AC0[], lbl_801F9AC4[], lbl_801F9AC8[];
    extern const float lbl_801F9ACC[], lbl_801F9AD0[], lbl_801F9AD4[];
    extern void (*lbl_80216CC8[])(unsigned char *);
    extern unsigned char lbl_80216D3C[], lbl_80216D74[], lbl_80216DAC[];
    extern unsigned char lbl_80216DE4[], lbl_80216E1C[], lbl_80216E54[], lbl_80216E8C[];
    extern void fn_800A28EC(void *, int);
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
            *(float *)(actor + 0x260) = *(float *)(actor + 0x2e0);
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2e0);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000)) {
            *(float *)(actor + 0x7ec) -= step * lbl_801F9AC0[0];
            if (*(unsigned int *)(actor + 0x174) & 0x400)
                *(float *)(actor + 0x7ec) -= step * lbl_801F9AC4[0];
            if (*(unsigned int *)(actor + 0x174) & 0x200) {
                *(float *)(actor + 0x7ec) += step * lbl_801F9AC8[0];
                if (*(float *)(actor + 0x7ec) < lbl_801F9ACC[0])
                    *(float *)(actor + 0x7ec) = lbl_801F9ACC[0];
            } else {
                if (*(float *)(actor + 0x7ec) < lbl_801F9AD0[0])
                    *(float *)(actor + 0x7ec) = lbl_801F9AD0[0];
            }
            *(float *)(actor + 0x64) += *(float *)(actor + 0x7ec) * step;
        }
        if ((*(unsigned int *)(actor + 0x90) & 0xffff0000u) != 0x010b0000u)
            *(unsigned int *)(actor + 0x7a8) &= ~0x40u;
        if (*(float *)(actor + 0x64) < *(float *)(actor + 0x2d4)) {
            if (!(*(unsigned int *)(actor + 0x7a8) & 0x40) ||
                (*(unsigned int *)(actor + 0x2fc) & 0xff000000u) != 0x7f000000u) {
                *(float *)(actor + 0x260) = *(float *)(actor + 0x2d4);
                *(int *)(actor + 0x7e8) = 0;
                *(float *)(actor + 0x7ec) = lbl_801F9AD4[0];
                *(float *)(actor + 0x7f0) = lbl_801F9AD4[0];
                *(float *)(actor + 0x64) = *(float *)(actor + 0x2d4);
                actor[0x7e7] = 0;
            }
        }
        *(unsigned int *)(actor + 0x8c) |= 0x800;
        if ((*(unsigned int *)(actor + 0x90) & 0xffff0000u) == 0x01070000u)
            *(unsigned int *)(actor + 0x178) &= ~0x200u;
        else
            *(unsigned int *)(actor + 0x178) |= 0x200;
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000))
            lbl_80216CC8[actor[0x90]](actor);
        else
            actor[0x830] = 0;
        if (*(unsigned int *)(actor + 0x7a8) & 1)
            *(float *)(actor + 0x60) = lbl_801F9AD4[0];
    } else if (actor[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(actor + 0x7a8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(actor + 0x7a8) & 0x10)) {
            fn_800DD9A0(actor, lbl_80216D3C);
            fn_800DD9A0(actor, lbl_80216D74);
            fn_800DD9A0(actor, lbl_80216DAC);
            fn_800DD9A0(actor, lbl_80216DE4);
            fn_800DD9A0(actor, lbl_80216E1C);
            fn_800DD9A0(actor, lbl_80216E54);
            fn_800DD9A0(actor, lbl_80216E8C);
        }
        fn_800DD4C4(actor);
        fn_800A0A24(actor, 2);
    }
}

void fn_80045A84(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F9AD8[];
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800A270C(void *, int);
    unsigned char *context = lbl_803381B0;
    unsigned char *contact = actor + 0x5e8;
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(context + 0x52484);
    unsigned char *hit;

    if (actor[0x90] == 3)
        return;
    if (*(short *)(actor + 0x1050) > 0 && *(short *)(contact + 0x102) != 0) {
        hit = *(unsigned char **)(contact + 0xc0);
        if ((*(unsigned int *)(context + 0xaa4) & 0x40000000) && context[0x52453]) {
            if (context[0x5245a] || (*(unsigned int *)(actor + 0x90) & 0xffff0000u) == 0x02070000) {
                if (*(unsigned int *)(hit + 0x38) & 0x40)
                    fn_800FE8C0(actor, 2, 6);
                else if (*(unsigned int *)(hit + 0x38) & 0x10)
                    fn_800FE8C0(actor, 2, 5);
                else
                    fn_800FE8C0(actor, 2, 4);
                fn_800A270C(actor, 100);
            } else {
                fn_800FE8C0(actor, 2, 7);
            }
        } else if (*(unsigned int *)(hit + 0x38) & 0x400) {
            fn_800FE8C0(actor, 2, 7);
        } else if (actor[0x1041] != 1) {
            if (actor[0x105d] == 1)
                fn_800A270C(actor, 100);
            else if (actor[0x105d] == 0 && *(float *)(actor + 0x7dc) <= lbl_801F9AD8[0])
                fn_800FE8C0(actor, 1, 9);
        }
    } else if (*(short *)(contact + 0x102) == 0) {
        if ((*(unsigned int *)(actor + 0x90) & 0xffff0000u) == 0x02060000 ||
            (*(unsigned int *)(actor + 0x90) & 0xffff0000u) == 0x02050000 ||
            (*(unsigned int *)(actor + 0x90) & 0xffff0000u) == 0x02040000) return;
        if (*(float *)(actor + 0x7c4) > lbl_801F9AD8[0]) {
            *(float *)(actor + 0x7c4) -= step;
            if (*(float *)(actor + 0x7c4) <= lbl_801F9AD8[0] &&
                *(float *)(actor + 0x7dc) <= lbl_801F9AD8[0])
                fn_800FE8C0(actor, 1, 9);
        }
    } else {
        if (actor[0x830] == 0xf0) {
            fn_800A270C(actor, 100);
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
        } else if (actor[0x1040]) {
            hit = *(unsigned char **)(contact + 0xc0);
            if ((*(unsigned int *)(context + 0xaa4) & 0x40000000) && context[0x52453] &&
                (*(unsigned int *)(actor + 0x90) & 0xffff0000u) == 0x02070000) {
                if (*(unsigned int *)(hit + 0x38) & 0x40)
                    fn_800FE8C0(actor, 2, 6);
                else if (*(unsigned int *)(hit + 0x38) & 0x10)
                    fn_800FE8C0(actor, 2, 5);
                else
                    fn_800FE8C0(actor, 2, 4);
                fn_800A270C(actor, 100);
                if (*(short *)(actor + 0xfac) > 0) {
                    if (player[0x7e7])
                        fn_800FE8D8(actor, 1, 4, 2, 0);
                    else
                        fn_800FE8C0(actor, 1, 12);
                }
            } else {
                if ((*(unsigned int *)(actor + 0x90) & 0xffff0000u) == 0x01030000 ||
                    (*(unsigned int *)(actor + 0x90) & 0xffff0000u) == 0x01040000 ||
                    (*(unsigned int *)(actor + 0x90) & 0xffff0000u) == 0x01050000 ||
                    (*(unsigned int *)(actor + 0x90) & 0xffff0000u) == 0x010c0000) return;
                ++actor[0x7d7];
                if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x01000000) {
                    if (actor[0x7d7] <= 5) {
                        if (actor[0x7e7]) fn_800FE8C0(actor, 2, 2);
                        else fn_800FE8C0(actor, 2, 0);
                        return;
                    }
                } else if (actor[0x7d7] <= 2) return;
                if (*(float *)(actor + 0x7dc) <= lbl_801F9AD8[0]) {
                    if (actor[0x7e7]) fn_800FE8C0(actor, 1, 12);
                    else fn_800FE8C0(actor, 1, 9);
                    actor[0x7d7] = 0;
                }
            }
        } else {
            ++actor[0x7d8];
            if (actor[0x830] != 0xff) fn_800A270C(actor, 100);
            if ((*(unsigned int *)(actor + 0x90) & 0xffff0000u) == 0x02060000 ||
                (*(unsigned int *)(actor + 0x90) & 0xffff0000u) == 0x02050000 ||
                (*(unsigned int *)(actor + 0x90) & 0xffff0000u) == 0x02040000) return;
            if (*(short *)(actor + 0xfac) <= 0) fn_800FE8C0(actor, 3, 0);
        }
        return;
    }
}

void fn_80045EC4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F9ADC[], lbl_801F9AE0[], lbl_801F9AE4[], lbl_801F9AE8[], lbl_801F9AEC[], lbl_801F9AF0[], lbl_801F9AF4[], lbl_801F9AF8[];
    extern unsigned char lbl_80216CA0[], lbl_80216EC4[], lbl_80216EFC[];
    extern int fn_800A0740(void *, int);
    extern void fn_800DFFE0(void *, void *, int, float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_80018CE0(void *);
    extern void fn_801A8D30(void *, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);

    struct InitShortFields {
        unsigned char pad0[0x2ca];
        short field2ca;
        unsigned char pad2cc[0x832 - 0x2cc];
        short field832;
    };

    *(unsigned int *)(actor + 0x8c) |= 0x1000000;
    *(int *)(actor + 0xa48) = 2;
    *(int *)(actor + 0xa8c) = 2;
    *(int *)(actor + 0xad0) = 3;
    *(int *)(actor + 0xb14) = 2;
    *(float *)(actor + 0xa18) = lbl_801F9ADC[0];
    *(float *)(actor + 0xa1c) = lbl_801F9AE0[0];
    *(float *)(actor + 0xa20) = lbl_801F9AE4[0];
    *(float *)(actor + 0xa5c) = lbl_801F9ADC[0];
    *(float *)(actor + 0xa60) = lbl_801F9AE0[0];
    *(float *)(actor + 0xa64) = lbl_801F9ADC[0];
    *(float *)(actor + 0xaa0) = lbl_801F9ADC[0];
    *(float *)(actor + 0xaa4) = lbl_801F9AE8[0];
    *(float *)(actor + 0xaa8) = lbl_801F9AE4[0];
    *(float *)(actor + 0xae4) = lbl_801F9ADC[0];
    *(float *)(actor + 0xae8) = lbl_801F9ADC[0];
    *(float *)(actor + 0xaec) = lbl_801F9AEC[0];
    *(float *)(actor + 0x2e8) = lbl_801F9AF0[0];
    *(unsigned int *)(actor + 0x178) |= 0x200;
    fn_800A0740(actor, 3000);
    ((struct InitShortFields *)actor)->field2ca = 2;
    ((struct InitShortFields *)actor)->field832 = 200;
    if ((*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x8000) == 0)
        fn_800DFFE0(actor, lbl_80216CA0, 2, lbl_801F9AF4[0]);
    fn_800DD9A0(actor, lbl_80216EC4);
    fn_800DD9A0(actor, lbl_80216EFC);
    fn_80018CE0(actor);
    *(unsigned int *)(actor + 0x17c) &= ~0x01000000u;
    *(unsigned int *)(actor + 0x17c) &= ~0x00400000u;
    fn_801A8D30(actor, lbl_801F9AF8[0]);
    fn_800E348C(actor, 0, 0, 1, 0);
    if (actor[0x95] == 0)
        fn_800FE8C0(actor, 1, 0);
    else
        fn_800FE8C0(actor, 1, 13);
}

extern int fn_800A214C(void *actor, int amount);

extern void fn_8004B370(void *actor);

extern void (*lbl_80216CE4[14])(void *actor);

void fn_80046050(void *actor)
{
    if (fn_800A214C(actor, 20) == 0) {
        fn_8004B370(actor);
    }
    lbl_80216CE4[*((unsigned char *)actor + 0x91)](actor);
}

void fn_800460B0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F9AFC[], lbl_801F9B00[], lbl_801F9B04[], lbl_801F9B08[], lbl_801F9B0C[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E95A8(void *, void *);
    unsigned char *player = lbl_802C6280;
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    float turn;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 1, 0, 5, 3);
        if (fn_8019D630() & 1)
            fn_80129E1C(actor, 9, 0);
        if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F9AFC[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F9B00[0];
        actor[0x92]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        turn = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), scale * lbl_801F9B04[0]);
        *(float *)(actor + 0x70) += turn;
        while (*(float *)(actor + 0x70) >= lbl_801F9B00[0])
            *(float *)(actor + 0x70) -= lbl_801F9B08[0];
        while (*(float *)(actor + 0x70) <= lbl_801F9B0C[0])
            *(float *)(actor + 0x70) += lbl_801F9B08[0];
        if (turn == lbl_801F9AFC[0])
            actor[0x92] = 2;
        break;
    case 2:
        fn_800E348C(actor, 0, 0, 1, 6);
        actor[0x92]++;
        /* Fall through. */
    case 3:
        if (fn_800E36CC(actor)) {
            if (++actor[0x93] > 2)
                fn_800FE8C0(actor, 1, 1);
        } else {
            if (fn_800E95A8(actor, player) == 0)
                actor[0x92] = 0;
        }
        break;
    }
}

void fn_800462BC(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F9B10[], lbl_801F9B14[], lbl_801F9B18[], lbl_801F9B1C[], lbl_801F9B20[];
    extern const float lbl_801F9B24[], lbl_801F9B28[], lbl_801F9B2C[], lbl_801F9B30[], lbl_801F9B34[];
    extern const float lbl_801F9B38[], lbl_801F9B3C[], lbl_801F9B40[], lbl_801F9B44[], lbl_801F9B48[];
    extern const float lbl_801F9B4C[], lbl_801F9B50[], lbl_801F9B54[], lbl_801F9B58[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int frame = *(unsigned short *)(actor + 0x98) & 3;
    unsigned int variant = frame + 4;
    unsigned int animation = frame * 3;
    unsigned char *player = lbl_802C6280;
    float turn, height;
    unsigned char *effect;
    struct EffectShortFields { unsigned char pad[0xd4]; short timer; };

    switch (actor[0x92]) {
    case 0:
        if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F9B10[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F9B14[0];
        ++actor[0x92];
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        turn = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), scale * lbl_801F9B18[0]);
        *(float *)(actor + 0x70) += turn;
        while (*(float *)(actor + 0x70) >= lbl_801F9B14[0])
            *(float *)(actor + 0x70) -= lbl_801F9B1C[0];
        while (*(float *)(actor + 0x70) <= lbl_801F9B20[0])
            *(float *)(actor + 0x70) += lbl_801F9B1C[0];
        if (turn == lbl_801F9B10[0])
            ++actor[0x92];
        break;
    case 2:
        fn_800E348C(actor, 0, animation, 1, 8);
        ++*(unsigned short *)(player + 0x28e6);
        ++actor[0x92];
        /* Fall through. */
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) -= scale;
        if (*(float *)(actor + 0xa4) <= lbl_801F9B10[0])
            ++actor[0x92];
        break;
    case 4:
        fn_800E348C(actor, 3, 0, 0, variant);
        fn_80129E1C(actor, 15, 0);
        fn_80129E1C(actor, 6, 0);
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < lbl_801F9B24[0])
            *(float *)(actor + 0x70) = lbl_801F9B10[0];
        else
            *(float *)(actor + 0x70) = lbl_801F9B14[0];
        if (actor[0x93] != 1) {
            height = *(float *)(actor + 0xa50) - *(float *)(actor + 0x64);
            height -= lbl_801F9B28[0];
            if (height < lbl_801F9B10[0]) height = lbl_801F9B10[0];
            height /= lbl_801F9B2C[0];
            height = height * lbl_801F9B30[0] + lbl_801F9B34[0];
            if (height > lbl_801F9B38[0]) height = lbl_801F9B38[0];
            *(float *)(actor + 0x7ec) = height * lbl_801F9B3C[0];
            *(float *)(actor + 0x7f0) = lbl_801F9B40[0];
        } else {
            height = *(float *)(actor + 0xa94) - *(float *)(actor + 0x64);
            height -= lbl_801F9B28[0];
            if (height < lbl_801F9B10[0]) height = lbl_801F9B10[0];
            height /= lbl_801F9B2C[0];
            height = height * lbl_801F9B30[0] + lbl_801F9B34[0];
            if (height > lbl_801F9B38[0]) height = lbl_801F9B38[0];
            *(float *)(actor + 0x7ec) = height * lbl_801F9B3C[0];
        }
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= lbl_801F9B24[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100;
        *(float *)(actor + 0x7c4) = lbl_801F9B10[0];
        ++actor[0x92];
        /* Fall through. */
    case 5:
        if (*(float *)(actor + 0x7ec) <= scale * lbl_801F9B44[0]) {
            fn_800E348C(actor, 0x25, 0, 0, 6);
            actor[0x92] = 6;
        }
        /* Fall through. */
    case 6:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * scale, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0 &&
            *(float *)(actor + 0x7ec) <= lbl_801F9B10[0]) {
            ++actor[0x92];
        } else {
            if (*(float *)(actor + 0x7ec) > lbl_801F9B10[0]) {
                *(float *)(actor + 0x7ec) += scale * lbl_801F9B38[0];
            } else {
                *(float *)(actor + 0x7ec) += scale * lbl_801F9B48[0];
                if (actor[0x93] != 1)
                    *(float *)(actor + 0x7f0) = lbl_801F9B4C[0];
            }
        }
        break;
    case 7:
        fn_800E348C(actor, 5, 0, 0, 4);
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 13);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = lbl_801F9B50[0];
            *(float *)(effect + 0x5c) = lbl_801F9B54[0];
            *(float *)(effect + 0x9c) = lbl_801F9B58[0];
            ((struct EffectShortFields *)effect)->timer = 50;
        }
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 16);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = lbl_801F9B50[0];
            *(float *)(effect + 0x5c) = lbl_801F9B54[0];
            *(float *)(effect + 0x9c) = lbl_801F9B58[0];
            ((struct EffectShortFields *)effect)->timer = 50;
        }
        fn_80129E1C(actor, 0x1c, 0);
        ++actor[0x92];
        /* Fall through. */
    case 8:
        if (fn_800E36CC(actor)) {
            if (actor[0x1042]) fn_800FE8C0(actor, 1, 0);
            else fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_8004686C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_80216C80[];
    extern unsigned char lbl_80216F34[], lbl_80216F6C[], lbl_80216FA4[];
    extern const float lbl_801F9B5C[], lbl_801F9B60[], lbl_801F9B64[], lbl_801F9B68[];
    extern const float lbl_801F9B6C[], lbl_801F9B78[], lbl_801F9B7C[], lbl_801F9B80[];
    extern const float lbl_801F9B84[], lbl_801F9B88[], lbl_801F9B8C[];
    extern const float lbl_801F9F80[][4];
    extern void fn_800FE664(void *, unsigned char *);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A26D0(void *);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_800E95A8(void *, void *);
    extern int fn_8019D630(void);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800E9668(void *, float *);
    extern void *fn_800C513C(int, int, float *);
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float position[3];
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        fn_800FE664(actor, lbl_80216C80);
        if (*(signed char *)(lbl_803381B0 + 0xf1) > 1)
            fn_800E348C(actor, 0x22, 0, 20, 3);
        else
            fn_800E348C(actor, 0x22, 0, 16, 3);
        if (actor[0x1041] == 1)
            actor[0x830] = 0xff;
        *(float *)(actor + 0xa8) = lbl_801F9B5C[0];
        *(short *)(actor + 0xfb4) = 0;
        actor[0x796] = 0;
        actor[0x7d2] = 0;
        actor[0x7d3] = 0;
        *(float *)(actor + 0x7c4) = lbl_801F9B60[0];
        if (*(float *)(actor + 0x70) < lbl_801F9B64[0])
            *(float *)(actor + 0x70) = lbl_801F9B60[0];
        else
            *(float *)(actor + 0x70) = lbl_801F9B68[0];
        ++actor[0x92];
        /* Fall through. */
    case 1:
        if (fn_800FE6DC(actor, lbl_80216C80, actor[0x796])) {
            fn_800DD9A0(actor, lbl_80216F34);
            fn_800DD9A0(actor, lbl_80216F6C);
            fn_800DD9A0(actor, lbl_80216FA4);
        }
        if (*(float *)(actor + 0xf4) == lbl_801F9B6C[0])
            fn_80129E1C(actor, 21, 0);
        if ((float)(int)lbl_80216C80[1] < *(float *)(actor + 0xf4)) {
            actor[0x830] = 0;
            if (actor[0x1041] == 1)
                fn_800A26D0(actor);
        }
        if (fn_800E36CC(actor)) {
            actor[0x796] = 0;
            ++actor[0x7d6];
            if (fn_800E95A8(actor, player)) {
                if (player[0x7e7] && (fn_8019D630() & 1))
                    fn_800FE8D8(actor, 1, 4, 2, 0);
                else if (actor[0x7d6] > 5)
                    fn_800FE8D8(actor, 1, 1, 7, 0);
                else
                    fn_800FE8C0(actor, 1, 1);
            } else {
                fn_800FE8C0(actor, 1, 10);
            }
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        *(float *)(actor + 0xa8) += step;
        if (*(float *)(actor + 0xa8) >= lbl_801F9B78[0] && actor[0x7d3] <= 2) {
            *(float *)(actor + 0xa8) -= lbl_801F9B78[0];
            position[0] = *(float *)(actor + 0x60) + lbl_801F9B60[0];
            position[1] = *(float *)(actor + 0x64) + lbl_801F9B7C[0];
            position[2] = *(float *)(actor + 0x68) + lbl_801F9B60[0];
            effect = fn_800C513C(0x119, 1, position);
            if (effect) {
                effect[0x24c] = actor[0x794];
                *(unsigned int *)(effect + 0x248) |= 0x40000;
                *(float *)(effect + 0x40) += lbl_801F9F80[actor[0x7d2]][0];
                *(float *)(effect + 0x44) += lbl_801F9F80[actor[0x7d2]][1];
                if (*(float *)(actor + 0x70) < lbl_801F9B64[0])
                    *(float *)(effect + 0x48) -= lbl_801F9F80[actor[0x7d2]][2];
                else
                    *(float *)(effect + 0x48) += lbl_801F9F80[actor[0x7d2]][2];
                *(float *)(effect + 0x5c) = lbl_801F9B80[0];
                if (*(float *)(actor + 0x70) < lbl_801F9B64[0]) {
                    *(float *)(effect + 0x74) = -lbl_801F9F80[actor[0x7d2]][3] * lbl_801F9B84[0] * lbl_801F9B88[0];
                    *(float *)(effect + 0x7c) = lbl_801F9F80[actor[0x7d2]][3] * lbl_801F9B84[0] * lbl_801F9B88[0];
                } else {
                    *(float *)(effect + 0x74) = lbl_801F9F80[actor[0x7d2]][3] * lbl_801F9B84[0] * lbl_801F9B88[0];
                    *(float *)(effect + 0x7c) = -lbl_801F9F80[actor[0x7d2]][3] * lbl_801F9B84[0] * lbl_801F9B88[0];
                }
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                *(float *)(effect + 0x9c) = lbl_801F9B8C[0];
                if (++actor[0x7d2] > 2)
                    actor[0x7d2] = 0;
                ++actor[0x7d3];
            }
        }
        break;
    }
}

void fn_80046D34(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_80216FDC[];
    extern const float lbl_801F9B90[], lbl_801F9B94[], lbl_801F9B98[], lbl_801F9B9C[];
    extern const float lbl_801F9BA0[], lbl_801F9BA4[], lbl_801F9BA8[], lbl_801F9BAC[];
    extern const float lbl_801F9BB0[], lbl_801F9BB4[], lbl_801F9BB8[], lbl_801F9BBC[];
    extern const float lbl_801F9BC0[], lbl_801F9BC4[], lbl_801F9BC8[], lbl_801F9BCC[];
    extern const float lbl_801F9BD0[], lbl_801F9BD4[], lbl_801F9BD8[], lbl_801F9BDC[];
    extern const float lbl_801F9BE0[], lbl_801F9BE4[], lbl_801F9BE8[], lbl_801F9BEC[], lbl_801F9BF0[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E95A8(void *, void *);
    extern float fn_800E90A4(float *, float *);
    extern void fn_800E9668(void *, float *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800C5C38(void *);
    extern void fn_800A26D0(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    float scale = *(float *)(context + 0x52484);
    float turn, acceleration;
    unsigned char *effect;
    float *position;
    struct EffectShortFields { unsigned char pad[0xd4]; short timer; };

    switch (actor[0x92]) {
    case 0:
        if (*(signed char *)(context + 0xf1) > 1)
            fn_800E348C(actor, 0x23, 0, 20, 6);
        else
            fn_800E348C(actor, 0x23, 0, 16, 6);
        if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F9B90[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F9B94[0];
        fn_80129E1C(actor, 0x16, 0);
        actor[0x830] = 0xf0;
        *(float *)(actor + 0x7c4) = lbl_801F9B90[0];
        actor[0x92]++;
        /* Fall through. */
    case 1:
        position = (float *)(actor + 0x268);
        turn = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), scale * lbl_801F9B98[0]);
        *(float *)(actor + 0x70) += turn;
        while (*(float *)(actor + 0x70) >= lbl_801F9B94[0])
            *(float *)(actor + 0x70) -= lbl_801F9B9C[0];
        while (*(float *)(actor + 0x70) <= lbl_801F9BA0[0])
            *(float *)(actor + 0x70) += lbl_801F9B9C[0];
        if ((fn_800E36CC(actor) && turn == lbl_801F9B90[0]) ||
            (fn_800E95A8(actor, player) &&
             fn_800E90A4((float *)(actor + 0x60), (float *)(player + 0x60)) <= lbl_801F9BA4[0] &&
             *(float *)(player + 0x64) >= *(float *)(actor + 0x64) + lbl_801F9BA8[0] &&
             player[0x7e7]))
            actor[0x92]++;
        if (*(float *)(actor + 0xf4) == lbl_801F9BAC[0] ||
            *(float *)(actor + 0xf4) == lbl_801F9BB0[0] ||
            *(float *)(actor + 0xf4) == lbl_801F9BB4[0] ||
            *(float *)(actor + 0xf4) == lbl_801F9BB8[0] ||
            *(float *)(actor + 0xf4) == lbl_801F9BBC[0])
            fn_80129E1C(actor, 0x17, 0);
        else if (*(float *)(actor + 0xf4) == lbl_801F9BC0[0])
            fn_80129E1C(actor, 0x17, 0);
        fn_800E9668(actor, position);
        break;
    case 2:
        fn_800E348C(actor, 0x26, 0, 16, 3);
        *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        effect = fn_800C503C(0x2d5, 1, *(void **)(actor + 0x84), 2);
        if (effect) {
            unsigned char *link = effect + 0x114;
            if (*(float *)(actor + 0x70) >= lbl_801F9BC4[0])
                *(unsigned int *)(effect + 0xd0) |= 4;
            *(float *)(effect + 0x98) = lbl_801F9BC8[0];
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            ((struct EffectShortFields *)effect)->timer = -1;
            fn_800EA618(effect + 0x258, actor, -1);
            *(unsigned int *)link |= 1;
            link[4] = actor[0x90];
            link[5] = actor[0x91];
            link[6] = actor[0x92];
            link[7] = actor[0x93];
        }
        *(unsigned char **)(actor + 0xfe0) = effect;
        fn_80129E1C(actor, 0x18, 0);
        fn_80129E1C(actor, 0x19, 0);
        actor[0x796] = 0;
        actor[0x92]++;
        /* Fall through. */
    case 3:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        else if (actor[0x796] == 0)
            fn_800DD9A0(actor, lbl_80216FDC);
        break;
    case 4:
        fn_800E348C(actor, 0x24, 0, 0x405, 0);
        if (*(float *)(actor + 0x70) < lbl_801F9BC4[0]) {
            *(float *)(actor + 0x70) = lbl_801F9B90[0];
            *(float *)(actor + 0x68) += lbl_801F9BCC[0];
        } else {
            *(float *)(actor + 0x70) = lbl_801F9B94[0];
            *(float *)(actor + 0x68) -= lbl_801F9BCC[0];
        }
        *(float *)(actor + 0x64) += lbl_801F9BD0[0];
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = lbl_801F9BD4[0];
        *(float *)(actor + 0x7f0) = lbl_801F9BD8[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000101;
        if (*(float *)(actor + 0x70) <= lbl_801F9BC4[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000101;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000101;
        fn_80129E1C(actor, 0x19, 0);
        actor[0x92]++;
        /* Fall through. */
    case 5:
        if (fn_800E36CC(actor))
            fn_80129E1C(actor, 0x19, 0);
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * scale, *(float *)(actor + 0x70));
        if (actor[0x796] == 0)
            fn_800DD9A0(actor, lbl_80216FDC);
        if (*(float *)(actor + 0x7ec) > lbl_801F9B90[0]) {
            *(float *)(actor + 0x7ec) += scale * 1.4f;
        } else {
            effect = *(unsigned char **)(actor + 0xfe0);
            if (effect)
                fn_800C5C38(effect);
            *(unsigned char **)(actor + 0xfe0) = 0;
            actor[0x92]++;
        }
        break;
    case 6:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(float *)(actor + 0x7ec) = scale * lbl_801F9BE0[0];
        break;
    case 7:
        fn_800E348C(actor, 0x25, 0, 0x10, 2);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        actor[0x830] = 0;
        *(float *)(actor + 0x7ec) = lbl_801F9B90[0];
        fn_80129E1C(actor, 0x19, 0);
        actor[0x92]++;
        /* Fall through. */
    case 8:
        fn_800E36CC(actor);
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F9B90[0]) {
            actor[0x92]++;
        } else {
            float velocity = *(float *)(actor + 0x7ec);
            if (velocity > lbl_801F9B90[0])
                acceleration = lbl_801F9BDC[0];
            else
                acceleration = lbl_801F9BE4[0];
            *(float *)(actor + 0x7ec) = velocity + scale * acceleration;
        }
        break;
    case 9:
        fn_800E348C(actor, 5, 0, 0, 4);
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 13);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = lbl_801F9BE8[0];
            *(float *)(effect + 0x5c) = lbl_801F9BEC[0];
            *(float *)(effect + 0x9c) = lbl_801F9BF0[0];
            ((struct EffectShortFields *)effect)->timer = 50;
        }
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 16);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = lbl_801F9BE8[0];
            *(float *)(effect + 0x5c) = lbl_801F9BEC[0];
            *(float *)(effect + 0x9c) = lbl_801F9BF0[0];
            ((struct EffectShortFields *)effect)->timer = 50;
        }
        fn_80129E1C(actor, 0x1c, 0);
        actor[0x796] = 0;
        actor[0x92]++;
        /* Fall through. */
    case 10:
        if (fn_800E36CC(actor)) {
            actor[0x7d6]++;
            if (fn_800E95A8(actor, player)) {
                if (actor[0x7d6] > 5)
                    fn_800FE8D8(actor, 1, 1, 7, 0);
                else
                    fn_800FE8C0(actor, 1, 1);
            } else {
                fn_800FE8C0(actor, 1, 10);
            }
        }
        break;
    }
}

void fn_80047580(unsigned char *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_80018CF0(void *, int, int);
    extern void fn_800A26D0(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800E9668(void *, float *);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern float fn_800E9124(float *, float *);
    extern const float lbl_801F9C6C[];
    float matrix[12];
    Vector movement;
    Vector rotation;
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float frame, angle, speed;
    unsigned char *child, *effect;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x27, 0, 16, 6);
        *(float *)(actor + 0x70) = *(float *)(actor + 0x2ec);
        *(float *)(actor + 0xa4) = 0.0f;
        fn_80018CF0(actor, 1, 0);
        *(float *)(actor + 0x7c4) = 0.0f;
        fn_80129E1C(actor, 16, 0);
        fn_80129E1C(actor, 19, 0);
        actor[0x92]++;
        /* Fall through. */
    case 1:
        if (fn_800E36CC(actor)) {
            if (actor[0x1041] == 1)
                fn_800A26D0(actor);
            fn_80018CF0(actor, 0, 0);
            if (actor[0x95] == 0)
                fn_800FE8C0(actor, 1, 0);
            else
                fn_800FE8C0(actor, 1, 13);
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        *(float *)(actor + 0xa4) += step;
        frame = *(float *)(actor + 0xf4);
        if (frame == 30.0f)
            fn_80129E1C(actor, 17, 0);
        if (frame > 30.0f && frame < 40.0f && *(float *)(actor + 0xa4) >= 2.0f) {
            effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 16);
            if (effect)
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
            *(float *)(actor + 0xa4) = 0.0f;
        }
        if (frame == 78.0f) {
            child = fn_8009F3C4(-1, 0x6b707, 0xa7, 0, *(float *)(actor + 0x70), 255,
                                *(float *)(actor + 0x60), *(float *)(actor + 0x64), *(float *)(actor + 0x68),
                                0x202, 255, actor[0x794]);
            if (child) {
                fn_80129E1C(actor, 18, 0);
                fn_80129E1C(actor, 20, 0);
                if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) == 0) {
                    movement.x = 0.0f;
                    movement.y = 205.0f;
                    movement.z = 85.0f;
                } else {
                    movement.x = 0.0f;
                    movement.y = 205.0f;
                    movement.z = 125.0f;
                }
                rotation = *(Vector *)(actor + 0x6c);
                fn_800F89C4(matrix, &rotation);
                fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
                fn_801C8C60((float *)(child + 0x60), (float *)&movement, (float *)(child + 0x60));
                if (child[0x95] == 0) {
                    angle = 3.1415927f - fn_800E9124((float *)(child + 0x60), (float *)(player + 0x60));
                    while (angle >= 3.1415927f)
                        angle -= 6.2831855f;
                    while (angle <= -3.1415927f)
                        angle += 6.2831855f;
                    angle = angle * 180.0f / 3.1415927f;
                    if (angle >= 60.0f) angle = 60.0f;
                    if (angle <= -60.0f) angle = -60.0f;
                    speed = 10.0f;
                    if (angle < 0.0f) {
                        if (angle > -5.0f) {
                            *(float *)(child + 0x7b4) = angle;
                            if (angle < 0.0f)
                                *(float *)(child + 0x7b4) = -angle;
                        } else if (angle < -20.0f) {
                            *(float *)(child + 0x7b4) = 1.0f;
                        } else if (angle < -13.0f) {
                            *(float *)(child + 0x7b4) = 1.5f;
                            speed = 8.0f;
                        } else if (angle < -10.0f) {
                            *(float *)(child + 0x7b4) = (angle < 0.0f ? -angle : angle) / 9.0f;
                        } else {
                            *(float *)(child + 0x7b4) = -angle / 5.0f;
                        }
                    } else {
                        *(float *)(child + 0x7b4) = angle + 18.0f;
                    }
                    if (*(float *)(child + 0x7b4) < 0.0f)
                        *(float *)(child + 0x7b4) = 0.0f;
                    if (*(float *)(child + 0x7b4) >= 20.0f)
                        *(float *)(child + 0x7b4) = 0.0f;
                    angle /= 10.0f;
                    *(float *)(child + 0x7ac) = angle * 12.0f;
                    *(float *)(child + 0x7b0) = speed * 5.6f;
                } else {
                    *(float *)(child + 0x7b4) = 25.0f;
                    *(float *)(child + 0x7ac) = 12.0f;
                    *(float *)(child + 0x7b0) = 56.0f;
                }
                *(unsigned char **)(child + 0x7a4) = actor;
                *(float *)(child + 0x2d4) = *(float *)(actor + 0x2d4);
                *(float *)(child + 0x78) = lbl_801F9C6C[0];
                *(float *)(child + 0x7c) = lbl_801F9C6C[0];
                *(float *)(child + 0x80) = lbl_801F9C6C[0];
            }
            fn_80018CF0(actor, 0, 1);
            if (actor[0x1041] == 1)
                fn_800A26D0(actor);
        }
        break;
    }
}

void fn_80047AD0(unsigned char *actor)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x1f, 0, 0, 2);
        *(float *)(actor + 0x7c4) = 0.0f;
        actor[0x92]++;
        /* Fall through. */
    case 1:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(float *)(actor + 0x7dc) <= 0.0f) {
                fn_800FE8C0(actor, 1, 1);
            } else {
                fn_800FE8C0(actor, 1, 7);
            }
        }
        break;
    }
}

void fn_80047B94(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F9C74[], lbl_801F9C78[], lbl_801F9C7C[], lbl_801F9C80[];
    extern const float lbl_801F9C84[], lbl_801F9C88[], lbl_801F9C8C[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A1924(void *, float *, float *, int, int);
    extern void fn_800A0C40(void *, void *, int, float);
    extern void fn_800A26D0(void *);
    extern void fn_800A1B68(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int frame = *(unsigned short *)(actor + 0x98) & 3;
    unsigned int animation = frame * 15;
    unsigned int variant = frame + 4;
    float offset[3], rotation[3];

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 15, animation, 1, variant);
        fn_80129E1C(actor, 7, 0);
        if (*(float *)(actor + 0x7dc) <= lbl_801F9C74[0])
            *(float *)(actor + 0x7dc) = lbl_801F9C78[0];
        *(unsigned int *)(actor + 0x7a8) |= 0x100;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(float *)(actor + 0x7c4) = lbl_801F9C74[0];
        offset[0] = lbl_801F9C74[0];
        offset[1] = lbl_801F9C7C[0];
        offset[2] = lbl_801F9C74[0];
        rotation[0] = lbl_801F9C80[0];
        rotation[1] = lbl_801F9C74[0];
        rotation[2] = lbl_801F9C84[0];
        fn_800A1924(actor, offset, rotation, 3, 1);
        offset[0] = lbl_801F9C74[0];
        offset[1] = lbl_801F9C88[0];
        offset[2] = lbl_801F9C74[0];
        fn_800A0C40(actor, offset, 1, lbl_801F9C8C[0]);
        actor[0x830] = 0;
        actor[0x92]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x7dc) -= scale;
        if (*(float *)(actor + 0x7dc) <= lbl_801F9C74[0]) {
            fn_800A26D0(actor);
            fn_800A1B68(actor);
            *(unsigned int *)(actor + 0x7a8) &= ~0x100u;
            fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_80047D3C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F9C90[], lbl_801F9C94[], lbl_801F9C98[], lbl_801F9C9C[];
    extern const float lbl_801F9CA0[], lbl_801F9CA4[], lbl_801F9CA8[], lbl_801F9CAC[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int frame = *(unsigned short *)(actor + 0x98) & 3;
    unsigned int variant = frame + 2;
    struct EffectShortFields { unsigned char pad[0xd4]; short timer; };
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        *(float *)(actor + 0xa4) = lbl_801F9C90[0];
        actor[0x93] = variant;
        *(float *)(actor + 0x7ec) = lbl_801F9C94[0];
        /* Fall through. */
    case 1:
        fn_800E348C(actor, 0x25, frame, 0, actor[0x93]);
        actor[0x7e7] = 1;
        *(unsigned int *)(actor + 0x7e8) = 0x80000000;
        *(float *)(actor + 0x64) -= lbl_801F9C98[0];
        actor[0x92] = 2;
        /* Fall through. */
    case 2:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F9C9C[0]) {
            actor[0x92] = 3;
        } else {
            *(float *)(actor + 0x7ec) += scale * lbl_801F9CA0[0];
        }
        break;
    case 3:
        fn_800E348C(actor, 5, 0, 0, 4);
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 13);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = lbl_801F9CA4[0];
            *(float *)(effect + 0x5c) = lbl_801F9CA8[0];
            *(float *)(effect + 0x9c) = lbl_801F9CAC[0];
            ((struct EffectShortFields *)effect)->timer = 50;
        }
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 16);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = lbl_801F9CA4[0];
            *(float *)(effect + 0x5c) = lbl_801F9CA8[0];
            *(float *)(effect + 0x9c) = lbl_801F9CAC[0];
            ((struct EffectShortFields *)effect)->timer = 50;
        }
        fn_80129E1C(actor, 0x1c, 0);
        actor[0x92]++;
        /* Fall through. */
    case 4:
        if (fn_800E36CC(actor))
            fn_800FE8C0(actor, 1, 1);
        break;
    }
}

void fn_80047F78(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F9CB0[], lbl_801F9CB4[], lbl_801F9CB8[], lbl_801F9CBC[];
    extern const float lbl_801F9CC0[], lbl_801F9CC4[], lbl_801F9CD0[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_80018CF0(void *, int, int);
    extern void fn_8004C82C(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A26D0(void *);
    extern int abs(int);
    struct TimerFields { unsigned char pad[0x1052]; short timer; };
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    float step = scale * lbl_801F9CB0[0];
    unsigned char *player = lbl_802C6280;
    int distance;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x20, 0, 0, 3);
        *(float *)(actor + 0x7c4) = lbl_801F9CB4[0];
        *(float *)(actor + 0xa4) = lbl_801F9CB4[0];
        if (((struct TimerFields *)actor)->timer <= 0)
            ((struct TimerFields *)actor)->timer = 300;
        actor[0x830] = 255;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        *(float *)(actor + 0x7dc) = lbl_801F9CB4[0];
        *(unsigned int *)(actor + 0x7a8) &= ~0x100u;
        if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F9CB4[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F9CB8[0];
        *(unsigned int *)(actor + 0x8c) |= 0x8000u;
        fn_80018CF0(actor, 0, 0);
        actor[0x92]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), scale * lbl_801F9CBC[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F9CB8[0])
            *(float *)(actor + 0x70) -= lbl_801F9CC0[0];
        while (*(float *)(actor + 0x70) <= lbl_801F9CC4[0])
            *(float *)(actor + 0x70) += lbl_801F9CC0[0];
        /* Truncate the separation before taking its integer absolute value. */
        distance = (int)(*(float *)(actor + 0x68) - *(float *)(player + 0x68));
        distance = abs(distance);
        ((struct TimerFields *)actor)->timer -= (int)step;
        if (((struct TimerFields *)actor)->timer <= 0) {
            fn_8004C82C(actor);
        } else if ((float)distance >= lbl_801F9CD0[0]) {
            fn_800FE8C0(actor, 1, 1);
            if (actor[0x1041] == 1)
                fn_800A26D0(actor);
        } else {
            break;
        }
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x7a8) &= ~0x100u;
        *(float *)(actor + 0x7dc) = lbl_801F9CB4[0];
        break;
    }
}

void fn_80048200(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F9CD4[], lbl_801F9CD8[], lbl_801F9CDC[], lbl_801F9CE0[];
    extern const float lbl_801F9CE4[], lbl_801F9CE8[], lbl_801F9CEC[], lbl_801F9CF0[];
    extern const float lbl_801F9CF4[], lbl_801F9CF8[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E95A8(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *player = lbl_802C6280;
    unsigned char *animation = actor + 0xcc;
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x13, 0, 1, 4);
        fn_80129E1C(actor, 0x1e, 0);
        actor[0x7d5] = 1;
        actor[0x92]++;
        /* Fall through. */
    case 1:
        if (fn_800E36CC(actor) || fn_800E95A8(actor, player)) {
            actor[0x7d5] = 0;
            *(float *)(actor + 0x7c4) = lbl_801F9CD4[0];
            fn_800FE8C0(actor, 1, 1);
        }
        if (*(float *)(animation + 0x28) == lbl_801F9CD8[0] ||
            *(float *)(animation + 0x28) == lbl_801F9CDC[0] ||
            *(float *)(animation + 0x28) == lbl_801F9CE0[0] ||
            *(float *)(animation + 0x28) == lbl_801F9CE4[0] ||
            *(float *)(animation + 0x28) == lbl_801F9CE8[0]) {
            fn_80129E1C(actor, 0x1d, 0);
            effect = fn_800C503C(0x2dd, 1, *(void **)(actor + 0x84), 3);
            if (effect) {
                *(float *)(effect + 0x5c) = lbl_801F9CEC[0];
                *(float *)(effect + 0x40) = lbl_801F9CF0[0];
                *(float *)(effect + 0x98) = lbl_801F9CF4[0];
                *(float *)(effect + 0x238) = lbl_801F9CF8[0];
                *(short *)(effect + 0xd4) = -1;
            }
        }
        if (*(float *)(animation + 0x28) == lbl_801F9CE4[0] ||
            *(float *)(animation + 0x28) == lbl_801F9CE8[0])
            fn_80129E1C(actor, 0x1e, 0);
        break;
    }
}

void fn_800483BC(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F9CFC[], lbl_801F9D00[], lbl_801F9D04[], lbl_801F9D08[], lbl_801F9D0C[];
    extern const float lbl_801F9D18[], lbl_801F9D1C[], lbl_801F9D20[], lbl_801F9D24[], lbl_801F9D28[];
    extern const float lbl_801F9D2C[], lbl_801F9D30[], lbl_801F9D34[], lbl_801F9D38[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *player = lbl_802C6280;
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    float turn;
    float acceleration;
    unsigned char *effect;
    struct EffectShortFields { unsigned char pad[0xd4]; short timer; };

    switch (actor[0x92]) {
    case 0:
        if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F9CFC[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F9D00[0];
        actor[0x92]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        turn = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), scale * lbl_801F9D04[0]);
        *(float *)(actor + 0x70) += turn;
        while (*(float *)(actor + 0x70) >= lbl_801F9D00[0])
            *(float *)(actor + 0x70) -= lbl_801F9D08[0];
        while (*(float *)(actor + 0x70) <= lbl_801F9D0C[0])
            *(float *)(actor + 0x70) += lbl_801F9D08[0];
        if (turn == lbl_801F9CFC[0])
            actor[0x92]++;
        *(float *)(actor + 0x7b0) = *(float *)(actor + 0x64);
        break;
    case 2:
        fn_800E348C(actor, 0, 0, 1, 4);
        *(float *)(actor + 0x7c4) = lbl_801F9CFC[0];
        *(float *)(actor + 0xa4) = (*(unsigned short *)(player + 0x28e6) << 4) + 8;
        (*(unsigned short *)(player + 0x28e6))++;
        actor[0x92]++;
        /* Fall through. */
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) -= scale;
        if (*(float *)(actor + 0xa4) <= lbl_801F9CFC[0]) {
            actor[0x92]++;
            if ((*(unsigned int *)(actor + 0x2fc) & 0xff000000) != 0x7f000000)
                fn_800FE8C0(actor, 1, 1);
        }
        break;
    case 4:
        fn_800E348C(actor, 3, 0, 0x80000000, 4);
        *(unsigned int *)(actor + 0x7a8) |= 0x40;
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < lbl_801F9D18[0])
            *(float *)(actor + 0x70) = lbl_801F9CFC[0];
        else
            *(float *)(actor + 0x70) = lbl_801F9D00[0];
        *(float *)(actor + 0x7ec) = lbl_801F9D1C[0];
        *(float *)(actor + 0x7f0) = lbl_801F9CFC[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000000;
        if (*(float *)(actor + 0x70) <= lbl_801F9D18[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000000;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000000;
        fn_80129E1C(actor, 0x1a, 0);
        fn_80129E1C(actor, 0x1b, 0);
        actor[0x92]++;
        break;
    case 5:
        if (*(float *)(actor + 0x7ec) <= scale * lbl_801F9D20[0]) {
            fn_800E348C(actor, 0x25, 0, 0, 6);
            actor[0x92] = 6;
        }
        /* Fall through. */
    case 6:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F9CFC[0]) {
            actor[0x92]++;
        } else {
            float velocity = *(float *)(actor + 0x7ec);
            if (velocity > lbl_801F9CFC[0])
                acceleration = lbl_801F9D24[0];
            else
                acceleration = lbl_801F9D28[0];
            *(float *)(actor + 0x7ec) = velocity + scale * acceleration;
        }
        break;
    case 7:
        fn_800E348C(actor, 5, 0, 0x80000000, 4);
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 13);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = lbl_801F9D2C[0];
            *(float *)(effect + 0x5c) = lbl_801F9D30[0];
            *(float *)(effect + 0x9c) = lbl_801F9D34[0];
            ((struct EffectShortFields *)effect)->timer = 50;
        }
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 16);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = lbl_801F9D2C[0];
            *(float *)(effect + 0x5c) = lbl_801F9D30[0];
            *(float *)(effect + 0x9c) = lbl_801F9D34[0];
            ((struct EffectShortFields *)effect)->timer = 50;
        }
        fn_80129E1C(actor, 0x1c, 0);
        actor[0x92]++;
        /* Fall through. */
    case 8:
        if (fn_800E36CC(actor))
            fn_800FE8C0(actor, 1, 1);
        break;
    }
    if (*(float *)(actor + 0x7b0) - lbl_801F9D38[0] >= *(float *)(actor + 0x64))
        *(unsigned int *)(actor + 0x7a8) &= ~0x40u;
}

void fn_800488C8(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_80216FDC[];
    extern const float lbl_801F9D3C[], lbl_801F9D40[], lbl_801F9D44[], lbl_801F9D48[];
    extern const float lbl_801F9D4C[], lbl_801F9D50[], lbl_801F9D54[], lbl_801F9D58[];
    extern const float lbl_801F9D5C[], lbl_801F9D60[], lbl_801F9D64[], lbl_801F9D68[];
    extern const float lbl_801F9D6C[], lbl_801F9D70[], lbl_801F9D74[], lbl_801F9D78[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800A26D0(void *);
    extern void fn_800A1B68(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800C5C38(void *);
    extern void fn_800E9668(void *, float *);
    extern int fn_800E95A8(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *player = lbl_802C6280;
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;
    float acceleration;
    struct EffectShortFields { unsigned char pad[0xd4]; short timer; };

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x24, 0, 5, 5);
        *(float *)(actor + 0x7c4) = lbl_801F9D3C[0];
        if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F9D3C[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F9D40[0];
        fn_800A26D0(actor);
        fn_800A1B68(actor);
        *(unsigned int *)(actor + 0x7a8) &= ~0x100u;
        actor[0x796] = 0;
        *(float *)(actor + 0x7dc) = lbl_801F9D3C[0];
        if (*(float *)(actor + 0x70) < lbl_801F9D44[0]) {
            *(float *)(actor + 0x70) = lbl_801F9D3C[0];
            *(float *)(actor + 0x68) += lbl_801F9D48[0];
        } else {
            *(float *)(actor + 0x70) = lbl_801F9D40[0];
            *(float *)(actor + 0x68) -= lbl_801F9D48[0];
        }
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7f0) = lbl_801F9D4C[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000101;
        if (*(float *)(actor + 0x70) <= lbl_801F9D44[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000101;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000101;
        *(float *)(actor + 0xa4) = lbl_801F9D50[0];
        effect = fn_800C503C(0x2d5, 1, *(void **)(actor + 0x84), 2);
        if (effect) {
            unsigned char *link = effect + 0x114;
            if (*(float *)(actor + 0x70) >= lbl_801F9D44[0])
                *(unsigned int *)(effect + 0xd0) |= 4;
            *(float *)(effect + 0x98) = lbl_801F9D54[0];
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            ((struct EffectShortFields *)effect)->timer = -1;
            fn_800EA618(effect + 0x258, actor, -1);
            *(unsigned int *)(link + 0) |= 1;
            link[4] = actor[0x90];
            link[5] = actor[0x91];
            link[6] = actor[0x92];
            link[7] = actor[0x93];
        }
        *(unsigned char **)(actor + 0xfe0) = effect;
        fn_80129E1C(actor, 0x18, 0);
        fn_80129E1C(actor, 0x19, 0);
        actor[0x92]++;
        /* Fall through. */
    case 1:
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), scale * lbl_801F9D58[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F9D40[0])
            *(float *)(actor + 0x70) -= lbl_801F9D5C[0];
        while (*(float *)(actor + 0x70) <= lbl_801F9D60[0])
            *(float *)(actor + 0x70) += lbl_801F9D5C[0];
        if (fn_800E36CC(actor))
            fn_80129E1C(actor, 0x19, 0);
        *(float *)(actor + 0x7ec) = scale * lbl_801F9D64[0];
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * scale, *(float *)(actor + 0x70));
        if (actor[0x796] == 0)
            fn_800DD9A0(actor, lbl_80216FDC);
        *(float *)(actor + 0xa4) -= scale;
        if (*(float *)(actor + 0xa4) <= lbl_801F9D3C[0]) {
            effect = *(unsigned char **)(actor + 0xfe0);
            if (effect)
                fn_800C5C38(effect);
            *(unsigned char **)(actor + 0xfe0) = 0;
            actor[0x92]++;
        }
        if (actor[0x796])
            actor[0x92] = 2;
        break;
    case 2:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(float *)(actor + 0x7ec) = scale * lbl_801F9D64[0];
        break;
    case 3:
        fn_800E348C(actor, 0x25, 0, 0x10, 2);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        *(float *)(actor + 0x7ec) = lbl_801F9D3C[0];
        actor[0x92]++;
        /* Fall through. */
    case 4:
        fn_800E36CC(actor);
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F9D3C[0]) {
            actor[0x92]++;
        } else {
            float velocity = *(float *)(actor + 0x7ec);
            if (velocity > lbl_801F9D3C[0])
                acceleration = lbl_801F9D68[0];
            else
                acceleration = lbl_801F9D6C[0];
            *(float *)(actor + 0x7ec) = velocity + scale * acceleration;
        }
        break;
    case 5:
        fn_800E348C(actor, 5, 0, 0, 4);
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 13);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = lbl_801F9D70[0];
            *(float *)(effect + 0x5c) = lbl_801F9D74[0];
            *(float *)(effect + 0x9c) = lbl_801F9D78[0];
            ((struct EffectShortFields *)effect)->timer = 50;
        }
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 16);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = lbl_801F9D70[0];
            *(float *)(effect + 0x5c) = lbl_801F9D74[0];
            *(float *)(effect + 0x9c) = lbl_801F9D78[0];
            ((struct EffectShortFields *)effect)->timer = 50;
        }
        fn_80129E1C(actor, 0x1c, 0);
        actor[0x796] = 0;
        actor[0x92]++;
        /* Fall through. */
    case 6:
        if (fn_800E36CC(actor)) {
            actor[0x7d6]++;
            if (fn_800E95A8(actor, player)) {
                if (actor[0x7d6] > 5)
                    fn_800FE8D8(actor, 1, 1, 7, 0);
                else
                    fn_800FE8C0(actor, 1, 1);
            } else {
                fn_800FE8C0(actor, 1, 10);
            }
        }
        break;
    }
}

void fn_80048EF8(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F9D7C[], lbl_801F9D80[], lbl_801F9D84[], lbl_801F9D88[], lbl_801F9D8C[], lbl_801F9D90[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E95A8(void *, void *);
    extern float fn_800E90A4(float *, float *);
    unsigned char *player = lbl_802C6280;
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    float turn;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 1, 0, 5, 3);
        if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801F9D7C[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F9D80[0];
        actor[0x92]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        turn = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), scale * lbl_801F9D84[0]);
        *(float *)(actor + 0x70) += turn;
        while (*(float *)(actor + 0x70) >= lbl_801F9D80[0])
            *(float *)(actor + 0x70) -= lbl_801F9D88[0];
        while (*(float *)(actor + 0x70) <= lbl_801F9D8C[0])
            *(float *)(actor + 0x70) += lbl_801F9D88[0];
        if (turn == lbl_801F9D7C[0])
            actor[0x92] = 2;
        break;
    case 2:
        fn_800E348C(actor, 0, 0, 1, 6);
        *(float *)(actor + 0x7c4) = lbl_801F9D7C[0];
        actor[0x92]++;
        /* Fall through. */
    case 3:
        if (fn_800E36CC(actor)) {
            if (++actor[0x93] > 2)
                fn_800FE8C0(actor, 1, 5);
        } else {
            if (fn_800E95A8(actor, player) == 0)
                actor[0x92] = 0;
            else if (fn_800E90A4((float *)(actor + 0x60), (float *)(player + 0x60)) <= lbl_801F9D90[0]) {
                actor[0x95] = 0;
                fn_800FE8C0(actor, 1, 1);
            }
        }
        break;
    }
}

extern void fn_80018CF0(void *actor, int arg1, int arg2);

extern void fn_800A1B68(unsigned char *entity);

extern void (*lbl_80216D1C[])(unsigned char *entity);

extern const float lbl_801F9D94[];

extern const float lbl_801F9D98[];

void fn_8004912C(unsigned char *entity)
{
    float zero;
    entity[0x95] = 0;
    fn_80018CF0(entity, 0, 0);
    lbl_80216D1C[entity[0x91]](entity);
    zero = lbl_801F9D94[0];
    if (*(float *)(entity + 0x7dc) < zero) {
        fn_800A1B68(entity);
        *(float *)(entity + 0x7dc) = zero;
        *(unsigned int *)(entity + 0x7a8) &= ~0x100U;
    } else {
        *(float *)(entity + 0x7dc) -= lbl_801F9D98[0];
    }
}

void fn_800491D0(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned short lbl_80216C88[];
    extern const float lbl_801F9D9C[], lbl_801F9DA0[], lbl_801F9DA4[], lbl_801F9DA8[];
    extern const float lbl_801F9DAC[], lbl_801F9DB8[], lbl_801F9DBC[], lbl_801F9DC0[], lbl_801F9DC4[];
    extern void fn_8004B1A4(unsigned char *);
    extern void fn_80015054(unsigned char *, int);
    extern int fn_8019D630(void);
    extern float fn_8019D6A4(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A26D0(void *);
    extern int fn_800A28E8(int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8004AF6C(void *, int);
    extern void fn_800A23F8(void *, void (*)(void *, int), int, unsigned int, float);
    extern void fn_800E9668(void *, float *);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_800E95A8(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *player = lbl_802C6280;
    register unsigned int random asm("r3");
    unsigned int threshold;
    int level;
    int in_range;
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_8004B1A4(actor);
        fn_80015054(actor, 0);
        switch (fn_8019D630() & 3U) {
        case 0: fn_80129E1C(actor, 3, 0); break;
        case 1: fn_80129E1C(actor, 4, 0); break;
        case 2: fn_80129E1C(actor, 5, 0); break;
        case 3: fn_80129E1C(actor, 3, 0); break;
        }
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        if (actor[0x1041] == 2)
            fn_800A26D0(actor);
        if (*(float *)(actor + 0x7dc) <= lbl_801F9D9C[0])
            *(unsigned short *)(actor + 0xfb4) += fn_800A28E8(150);
        if (*(float *)(actor + 0x70) <= lbl_801F9DA0[0]) {
            *(float *)(actor + 0x70) = lbl_801F9D9C[0];
            if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
                fn_800E348C(actor, 0x10, 0, 0x10, 3);
            else
                fn_800E348C(actor, 0x14, 0, 0x10, 3);
        } else {
            *(float *)(actor + 0x70) = lbl_801F9DA4[0];
            if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
                fn_800E348C(actor, 0x14, 0, 0x10, 3);
            else
                fn_800E348C(actor, 0x10, 0, 0x10, 3);
        }
        if (*(float *)(actor + 0x7c4) <= lbl_801F9D9C[0])
            *(float *)(actor + 0x7c4) = lbl_801F9DA8[0];
        if (actor[0x91] != 3)
            actor[0x830] = 0;
        else
            *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        ++actor[0x92];
        random = (unsigned int)(fn_8019D6A4() * lbl_801F9DAC[0]);
        level = (short)(*(short *)(actor + 0xfb4) / 100);
        if ((unsigned int)level > 6)
            threshold = 10000;
        else
            threshold = lbl_80216C88[level];
        if (random <= threshold) {
            in_range = 1;
            if (*(float *)(player + 0x64) - 100.5f > *(float *)(actor + 0x64))
                in_range = 0;
            if (*(float *)(player + 0x64) + 100.5f < *(float *)(actor + 0x64))
                in_range = 0;
            if (in_range)
                actor[0x92] = 2;
        }
        if (*(float *)(actor + 0x7dc) <= lbl_801F9D9C[0])
            fn_800A23F8(actor, fn_8004AF6C, 12000, 30000, lbl_801F9DBC[0]);
        /* Fall through. */
    case 1:
    case 2:
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (fn_800E36CC(actor)) {
            if (*(short *)(actor + 0x1050) > 0)
                actor[0x830] = 0;
            if (actor[0x91] == 3)
                *(unsigned int *)(actor + 0x7a8) &= ~0x10U;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else if (*(float *)(actor + 0x7dc) <= lbl_801F9D9C[0]) {
                if (fn_800E95A8(actor, player) && actor[0x92] == 2)
                    fn_800FE8C0(actor, 1, 3);
                else
                    fn_800FE8C0(actor, 1, 1);
            } else
                fn_800FE8C0(actor, 1, 7);
        }
        break;
    case 3:
        fn_800E348C(actor, 0x10, 0, 0x10, 0);
        if ((fn_8019D630() & 3U) > 1)
            fn_80129E1C(actor, 3, 0);
        effect = fn_800C503C(0x107, 1, *(void **)(actor + 0x84), 3);
        if (effect) {
            *(unsigned int *)(effect + 0xd0) |= 0x2008;
            if (*(float *)(actor + 0x70) >= lbl_801F9DA0[0])
                *(unsigned int *)(effect + 0xd0) |= 4;
            *(float *)(effect + 0x238) = lbl_801F9DC0[0];
            *(float *)(effect + 0x98) = lbl_801F9DC4[0];
        }
        ++actor[0x92];
        /* Fall through. */
    case 4:
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else if (*(float *)(actor + 0x7dc) <= lbl_801F9D9C[0])
                fn_800FE8C0(actor, 1, 1);
            else
                fn_800FE8C0(actor, 1, 7);
        }
        break;
    }
}

void fn_800496E4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F9DC8[], lbl_801F9DCC[], lbl_801F9DD0[], lbl_801F9DD4[], lbl_801F9DD8[], lbl_801F9DDC[];
    extern const float lbl_801F9DE0[], lbl_801F9DE4[], lbl_801F9DE8[], lbl_801F9DEC[], lbl_801F9DF0[], lbl_801F9DF4[], lbl_801F9DF8[];
    extern const float lbl_801F9DFC[], lbl_801F9E00[], lbl_801F9E04[], lbl_801F9E08[], lbl_801F9E18[];
    extern void fn_8004B1A4(unsigned char *);
    extern void fn_80015054(unsigned char *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A26D0(void *);
    extern void fn_8004AF6C(void *, int);
    extern void fn_800A241C(void *, void (*)(void *, int), int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FA0AC(void *);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80005378(int, int, float);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FA450(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8019BF80(int);
    extern int fn_8019D630(void);
    extern float fn_800E9F74(float, int);
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    float offset[3];

    switch (actor[0x92]) {
    case 0:
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_8004B1A4(actor);
        fn_80015054(actor, 1);
        fn_80129E1C(actor, 5, 0);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        fn_800A241C(actor, fn_8004AF6C, 0x708);
        *(float *)(actor + 0xa8) = lbl_801F9DC8[0];
        fn_800E348C(actor, 0x16, 0, 1, 2);
        actor[0x830] = 0;
        actor[0x105c] = 0;
        actor[0x2c0] = 0;
        *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        fn_800FA0AC(actor);
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801F9DCC[0];
        else
            *(float *)(actor + 0x70) = lbl_801F9DD0[0];
        actor[0x7e7] = 2;
        *(float *)(actor + 0x7ec) = lbl_801F9DD4[0];
        *(float *)(actor + 0x7f0) = lbl_801F9DD8[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100u;
        ++actor[0x92];
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xf4) == *(float *)(actor + 0xa8) + lbl_801F9DDC[0]) {
            unsigned char *effect = fn_800C503C(0x12d, 0, *(void **)(actor + 0x84), 0);
            if (effect) {
                fn_800EA618(effect + 0x258, actor, -1);
                *(unsigned int *)(effect + 0xd0) |= 0x80;
                *(unsigned int *)(effect + 0x10c) = 0x01040100;
                *(float *)(effect + 0x44) = lbl_801F9DE0[0];
                *(float *)(effect + 0x94) = lbl_801F9DE4[0];
                *(float *)(effect + 0x98) = lbl_801F9DE8[0];
                *(float *)(effect + 0xc4) = lbl_801F9DEC[0];
                *(short *)(effect + 0xd4) = -1;
            }
        }
        if ((*(unsigned int *)(actor + 0x174) & 0x20) || actor[0x2c0] == 3) {
            fn_80129E1C(actor, 10, 0);
            fn_80005378(2, 12, lbl_801F9DF0[0]);
            actor[0x92] = 4;
        }
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F9DCC[0]) {
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                actor[0x92] = 2;
        } else {
            unsigned char *hit;
            offset[0] = lbl_801F9DCC[0];
            offset[1] = lbl_801F9DF4[0];
            offset[2] = lbl_801F9DCC[0];
            hit = fn_800FE970(player, actor, 1, offset, lbl_801F9DF8[0], 0x800, 10);
            if (hit)
                *(unsigned int *)(hit + 0x5c) |= 0x10000;
        }
        if (actor[0x2c0] == 2) {
            fn_800FA450(player, actor[0x105c] + 1);
            actor[0x2c0] = 0;
            ++actor[0x105c];
        }
        break;
    case 2:
        fn_800E348C(actor, 0x1d, 0, 0, 2);
        ++actor[0x92];
        /* Fall through. */
    case 3:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            *(unsigned int *)(actor + 0x8c) |= 0x9000;
            *(unsigned int *)(actor + 0x7a8) = 1;
            fn_800FE8C0(actor, 1, 6);
        }
        break;
    case 4:
        fn_800E348C(actor, 0x18, 0, 0x10, 3);
        *(float *)(actor + 0x7ec) = scale * lbl_801F9DFC[0];
        *(float *)(actor + 0x7f0) = lbl_801F9DCC[0];
        fn_80005378(2, 12, lbl_801F9DF0[0]);
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        fn_8019BF80(12);
        ++actor[0x92];
        /* Fall through. */
    case 5:
        *(float *)(actor + 0x7ec) = scale * lbl_801F9DFC[0] - scale * lbl_801F9E00[0];
        if (fn_800E36CC(actor))
            ++actor[0x92];
        break;
    case 6:
        fn_800E348C(actor, 0x1a, 0, 0, 0);
        *(float *)(actor + 0x7ec) = lbl_801F9E04[0];
        *(float *)(actor + 0x7f0) = lbl_801F9DE4[0];
        ++actor[0x92];
        /* Fall through. */
    case 7:
        if (fn_800E36CC(actor))
            ++actor[0x92];
        break;
    case 8:
        fn_800E348C(actor, 0x19, 0, 1, 2);
        ++actor[0x92];
        /* Fall through. */
    case 9:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4)) {
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                actor[0x92] = 10;
            *(float *)(actor + 0x7f0) = lbl_801F9E08[0];
        }
        break;
    case 10:
        fn_800E348C(actor, 0x1d, 0, 0, 3);
        fn_80129E1C(actor, 11, 0);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(unsigned int *)(actor + 0x7a8) = 1;
        ++actor[0x92];
        /* Fall through. */
    case 11:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xa4) = (int)((fn_8019D630() & 7) + 3);
            ++actor[0x92];
        }
        break;
    case 12:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - scale, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F9DCC[0])
            fn_800FE8C0(actor, 1, 6);
        break;
    }
    if (*(float *)(actor + 0x7ec) > lbl_801F9DCC[0])
        *(float *)(actor + 0x7ec) += scale * lbl_801F9E00[0];
    else
        *(float *)(actor + 0x7ec) += scale * lbl_801F9E18[0];
    fn_800FE808(actor, *(float *)(actor + 0x7f0) * scale, *(float *)(actor + 0x70));
}

void fn_80049D70(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F9E1C[], lbl_801F9E20[], lbl_801F9E24[], lbl_801F9E28[];
    extern const float lbl_801F9E2C[], lbl_801F9E30[], lbl_801F9E34[], lbl_801F9E38[];
    extern const float lbl_801F9E3C[], lbl_801F9E40[], lbl_801F9E44[], lbl_801F9E48[];
    extern const float lbl_801F9E4C[], lbl_801F9E50[], lbl_801F9E54[], lbl_801F9E58[], lbl_801F9E5C[];
    extern void fn_8004B1A4(unsigned char *);
    extern void fn_80015054(unsigned char *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A26D0(void *);
    extern void fn_8004AF6C(void *, int);
    extern void fn_800A241C(void *, void (*)(void *, int), int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FA0AC(void *);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80005378(int, int, float);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FA450(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_8019BF80(int);
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    float offset[3];

    switch (actor[0x92]) {
    case 0:
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_8004B1A4(actor);
        fn_80015054(actor, 1);
        fn_80129E1C(actor, 5, 0);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        fn_800A241C(actor, fn_8004AF6C, 0x708);
        *(float *)(actor + 0xa8) = lbl_801F9E1C[0];
        fn_800E348C(actor, 0x15, 0, 1, 2);
        actor[0x830] = 0;
        actor[0x105c] = 0;
        actor[0x2c0] = 0;
        *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        fn_800FA0AC(actor);
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801F9E20[0];
        else
            *(float *)(actor + 0x70) = lbl_801F9E24[0];
        *(float *)(actor + 0xa4) = lbl_801F9E28[0];
        *(float *)(actor + 0x7b0) = *(float *)(actor + 0x64);
        *(float *)(actor + 0x7bc) = lbl_801F9E20[0];
        actor[0x92]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xf4) == *(float *)(actor + 0xa8) + lbl_801F9E2C[0]) {
            unsigned char *effect = fn_800C503C(0x12d, 0, *(void **)(actor + 0x84), 0);
            if (effect) {
                fn_800EA618(effect + 0x258, actor, -1);
                *(unsigned int *)(effect + 0xd0) |= 0x80;
                *(unsigned int *)(effect + 0x10c) = 0x01040100;
                *(float *)(effect + 0x48) = lbl_801F9E30[0];
                *(float *)(effect + 0x74) = lbl_801F9E34[0];
                *(float *)(effect + 0x94) = lbl_801F9E38[0];
                *(float *)(effect + 0x98) = lbl_801F9E3C[0];
                *(float *)(effect + 0xc4) = lbl_801F9E40[0];
                *(short *)(effect + 0xd4) = -1;
            }
        }
        *(float *)(actor + 0x7f0) = lbl_801F9E44[0];
        fn_800FE808(actor, scale * lbl_801F9E44[0], *(float *)(actor + 0x70));
        *(float *)(actor + 0x7bc) += scale * lbl_801F9E48[0];
        if (*(float *)(actor + 0x7bc) > lbl_801F9E4C[0])
            *(float *)(actor + 0x7bc) = lbl_801F9E4C[0];
        if ((*(unsigned int *)(actor + 0x174) & 0x20) || actor[0x2c0] == 3) {
            fn_80129E1C(actor, 10, 0);
            fn_80005378(2, 12, lbl_801F9E50[0]);
            actor[0x92]++;
        } else {
            unsigned char *hit;
            offset[0] = lbl_801F9E20[0];
            offset[1] = lbl_801F9E54[0];
            offset[2] = lbl_801F9E20[0];
            hit = fn_800FE970(player, actor, 2, offset, lbl_801F9E58[0], 0x800, 10);
            if (hit)
                *(unsigned int *)(hit + 0x5c) |= 0x10000;
        }
        if (actor[0x2c0] == 2) {
            fn_800FA450(player, actor[0x105c] + 1);
            actor[0x2c0] = 0;
            actor[0x105c]++;
        }
        *(float *)(actor + 0xa4) -= scale;
        if (*(float *)(actor + 0xa4) < lbl_801F9E20[0]) {
            if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4)) {
                if (*(short *)(actor + 0xfac) <= 0)
                    fn_800FE8C0(actor, 3, 0);
                else
                    fn_800FE8D8(actor, 2, 4, 10, 0);
            }
        } else {
            *(float *)(actor + 0x7ec) = scale * lbl_801F9E5C[0];
        }
        break;
    case 2:
        fn_800E348C(actor, 0x18, 0, 0x80000010u, 0);
        *(float *)(actor + 0x7ec) = scale * lbl_801F9E5C[0];
        *(float *)(actor + 0x7f0) = lbl_801F9E20[0];
        *(float *)(actor + 0x64) -= lbl_801F9E4C[0];
        if (*(float *)(actor + 0x64) < *(float *)(actor + 0x2d4))
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2d4);
        *(float *)(actor + 0x260) = *(float *)(actor + 0x64);
        fn_80005378(2, 12, lbl_801F9E50[0]);
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        fn_8019BF80(12);
        fn_800FE8D8(actor, 2, 4, 5, 0);
        break;
    }
}

void fn_8004A1D0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F9E60[], lbl_801F9E64[], lbl_801F9E68[], lbl_801F9E6C[];
    extern const float lbl_801F9E70[], lbl_801F9E74[], lbl_801F9E78[], lbl_801F9E7C[];
    extern const float lbl_801F9E80[], lbl_801F9E84[], lbl_801F9E88[], lbl_801F9E8C[];
    extern const float lbl_801F9E90[], lbl_801F9E94[], lbl_801F9E98[], lbl_801F9E9C[];
    extern const float lbl_801F9EA0[], lbl_801F9EA4[], lbl_801F9EA8[], lbl_801F9EB8[];
    extern void fn_8004B1A4(unsigned char *);
    extern void fn_80015054(unsigned char *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A26D0(void *);
    extern void fn_8004AF6C(void *, int);
    extern void fn_800A241C(void *, void (*)(void *, int), int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FA0AC(void *);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    extern int fn_80005378(int, int, float);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FA450(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8019BF80(int);
    extern int fn_8019D630(void);
    extern float fn_800E9F74(float, int);
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    float position[3];
    float offset[3];
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        if (*(unsigned int *)(actor + 0x7a8) & 0x200)
            fn_8004B1A4(actor);
        fn_80015054(actor, 1);
        fn_80129E1C(actor, 5, 0);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        fn_800A241C(actor, fn_8004AF6C, 0x708);
        *(float *)(actor + 0xa4) = lbl_801F9E60[0];
        fn_800E348C(actor, 0x17, 0, 1, 2);
        actor[0x830] = 0;
        actor[0x105c] = 0;
        actor[0x2c0] = 0;
        *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        fn_800FA0AC(actor);
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801F9E64[0];
        else
            *(float *)(actor + 0x70) = lbl_801F9E68[0];
        actor[0x7e7] = 2;
        *(float *)(actor + 0x7ec) = lbl_801F9E6C[0];
        *(float *)(actor + 0x7f0) = lbl_801F9E64[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100u;
        ++actor[0x92];
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xf4) == *(float *)(actor + 0xa4) + lbl_801F9E70[0]) {
            effect = fn_800C503C(0x12d, 0, *(void **)(actor + 0x84), 0);
            if (effect) {
                fn_800EA618(effect + 0x258, actor, -1);
                *(unsigned int *)(effect + 0xd0) |= 0x80;
                *(unsigned int *)(effect + 0x10c) = 0x01040100;
                *(float *)(effect + 0x48) = lbl_801F9E74[0];
                *(float *)(effect + 0x74) = lbl_801F9E78[0];
                *(float *)(effect + 0x94) = lbl_801F9E7C[0];
                *(float *)(effect + 0x98) = lbl_801F9E80[0];
                *(float *)(effect + 0xc4) = lbl_801F9E84[0];
                *(short *)(effect + 0xd4) = -1;
            }
        }
        if ((*(float *)(actor + 0x64) >= *(float *)(actor + 0x2e0) && actor[0x7e7]) ||
            actor[0x2c0] == 3 ||
            *(float *)(actor + 0x2d4) + lbl_801F9E88[0] <= *(float *)(actor + 0x64)) {
            fn_80129E1C(actor, 10, 0);
            actor[0x92] = 4;
            break;
        }
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801F9E64[0]) {
            fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
                actor + 0x60, actor + 0x6c, 0, position, 0, 0);
            position[1] += lbl_801F9E8C[0];
            effect = fn_800C513C(0x12c, 1, position);
            if (effect)
                *(float *)(effect + 0x98) = lbl_801F9E90[0];
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                actor[0x92] = 2;
            break;
        } else {
            unsigned char *hit;
            offset[0] = lbl_801F9E64[0];
            offset[1] = lbl_801F9E94[0];
            offset[2] = lbl_801F9E64[0];
            hit = fn_800FE970(player, actor, 2, offset, lbl_801F9E98[0], 0x800, 10);
            if (hit)
                *(unsigned int *)(hit + 0x5c) |= 0x10000;
        }
        if (actor[0x2c0] == 2) {
            fn_800FA450(player, actor[0x105c] + 1);
            actor[0x2c0] = 0;
            ++actor[0x105c];
        }
        break;
    case 2:
        fn_800E348C(actor, 0x1d, 0, 0, 2);
        ++actor[0x92];
        /* Fall through. */
    case 3:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            *(unsigned int *)(actor + 0x8c) |= 0x9000;
            *(unsigned int *)(actor + 0x7a8) = 1;
            fn_800FE8C0(actor, 1, 6);
        }
        break;
    case 4:
        fn_800E348C(actor, 0x1b, 0, 0, 3);
        *(float *)(actor + 0x7f0) = lbl_801F9E64[0];
        fn_80005378(2, 12, lbl_801F9E9C[0]);
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        fn_8019BF80(12);
        ++actor[0x92];
        /* Fall through. */
    case 5:
        *(float *)(actor + 0x7ec) = scale * lbl_801F9EA0[0];
        if (fn_800E36CC(actor))
            ++actor[0x92];
        break;
    case 6:
        fn_800E348C(actor, 0x1c, 0, 0, 0);
        *(float *)(actor + 0x7f0) = lbl_801F9E64[0];
        ++actor[0x92];
        /* Fall through. */
    case 7:
        if (fn_800E36CC(actor))
            ++actor[0x92];
        if (*(float *)(actor + 0xf4) <= lbl_801F9EA4[0])
            *(float *)(actor + 0x7ec) = scale * lbl_801F9EA0[0] - scale * lbl_801F9EA8[0];
        break;
    case 8:
        ++actor[0x92];
        /* Fall through. */
    case 9:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4)) {
            fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
                actor + 0x60, actor + 0x6c, 0, position, 0, 0);
            position[1] += lbl_801F9E8C[0];
            effect = fn_800C513C(0x12c, 1, position);
            if (effect)
                *(float *)(effect + 0x98) = lbl_801F9E90[0];
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                actor[0x92] = 10;
        }
        break;
    case 10:
        fn_800E348C(actor, 0x1d, 0, 0, 3);
        fn_80129E1C(actor, 11, 0);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(unsigned int *)(actor + 0x7a8) = 1;
        ++actor[0x92];
        /* Fall through. */
    case 11:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xa4) = (int)((fn_8019D630() & 7) + 3);
            ++actor[0x92];
        }
        break;
    case 12:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - scale, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F9E64[0])
            fn_800FE8C0(actor, 1, 6);
        break;
    }
    if (*(float *)(actor + 0x7ec) > lbl_801F9E64[0])
        *(float *)(actor + 0x7ec) += scale * lbl_801F9EA8[0];
    else
        *(float *)(actor + 0x7ec) += scale * lbl_801F9EB8[0];
}

void fn_8004A920(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F9EBC[], lbl_801F9EC0[], lbl_801F9EC4[], lbl_801F9EC8[];
    extern void fn_8004B1A4(void *);
    extern void fn_800FA450(void *, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A2464(void *);
    extern int fn_80129D10(int, int);
    extern void fn_800A0C40(void *, void *, int, float);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *player = lbl_802C6280;
    float position[3];
    unsigned char *context;

    switch (actor[0x92]) {
    case 0:
        if (*(unsigned int *)(actor + 0x7a8) & 0x200) {
            fn_8004B1A4(actor);
        }
        fn_800FA450(player, 2);
        fn_800E348C(actor, 0x21, 0, 0, 0);
        fn_80129E1C(actor, 5, 0);
        if (actor[0x1041] == 1) {
            fn_800A2464(actor);
            fn_80129D10(0, 0x40);
        }
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        position[0] = lbl_801F9EBC[0];
        position[1] = lbl_801F9EC0[0];
        position[2] = lbl_801F9EBC[0];
        fn_800A0C40(actor, position, 1, lbl_801F9EC4[0]);
        ++actor[0x92];
        /* Fall through. */
    case 1:
        context = lbl_803381B0;
        *(unsigned int *)(actor + 0x7a8) |= 0x100;
        *(float *)(actor + 0x7dc) = lbl_801F9EC8[0];
        if (!(*(unsigned int *)(context + 0xaa4) & 0x40000000) && actor[0x1041] == 1) {
            fn_80129D10(0, 0x40);
        }
        if (fn_800E36CC(actor)) {
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_8004AA7C(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_800FA450(void *, int);
    extern void fn_800F947C(int, float *, unsigned char);
    extern float fn_8019D6A4(void);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern void *fn_8019D610(void *, int);
    extern void *fn_800C513C(int, int, float *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80129D10(int, int);
    extern void *fn_800A2080(void *, void *);
    extern void fn_8019BF80(int);
    extern void fn_800A1198(void *);
    float velocity[3];
    unsigned int i;
    unsigned char *effect;
    unsigned char *player = lbl_802C6280;

    if (*(int *)(actor + 0x82c) < 0)
        fn_800FA450(player, 2);
    fn_800F947C(0, (float *)(actor + 0x60), actor[0x831]);
    for (i = 0; i < 6; ++i) {
        effect = 0;
        switch (i) {
        case 0:
            velocity[0] = fn_8019D6A4() * 10.0f + 5.0f;
            fn_8019D630();
            velocity[1] = 10.0f;
            velocity[2] = fn_8019D704() * 10.0f;
            effect = fn_800C513C(0xe3, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 2) + 0xa0));
            break;
        case 1:
            velocity[0] = fn_8019D6A4() * 20.0f + 5.0f;
            velocity[1] = (float)(fn_8019D630() & 3u) + 17.0f;
            velocity[2] = fn_8019D704() * 7.0f;
            effect = fn_800C513C(0xe2, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 3) + 0xa0));
            break;
        case 2:
            velocity[0] = fn_8019D6A4() * 8.0f;
            velocity[1] = (float)((fn_8019D630() & 7u) * 2) + 8.0f;
            velocity[2] = -4.0f - (float)((fn_8019D630() & 3u) * 2);
            effect = fn_800C513C(0xe4, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 5) + 0xa0));
            break;
        case 3:
            velocity[0] = fn_8019D6A4() * 12.0f;
            velocity[1] = (float)(i * (fn_8019D630() & 7u)) + 8.0f;
            velocity[2] = (float)(i * (fn_8019D630() & 3u)) + 4.0f;
            effect = fn_800C513C(0xe4, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 8) + 0xa0));
            if (effect) *(unsigned int *)(effect + 0xd0) |= 4;
            break;
        case 4:
            fn_8019D6A4();
            velocity[0] = 10.0f;
            velocity[1] = (float)(i * (fn_8019D630() & 3u)) + 15.0f;
            velocity[2] = fn_8019D704() * (float)i;
            effect = fn_800C513C(0xe5, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 12) + 0xa0));
            {
                /* Keep this literal visible to the loop-invariant pass. */
                register float fifteen_hint asm("fr23") = 15.0f;
            }
            break;
        case 5:
            fn_8019D6A4();
            velocity[0] = 10.0f;
            velocity[1] = 10.0f - (float)(i * (fn_8019D630() & 3u));
            velocity[2] = fn_8019D704() * 5.0f;
            effect = fn_800C513C(0xe5, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 15) + 0xa0));
            if (effect) *(unsigned int *)(effect + 0xd0) |= 4;
            break;
        }
        if (effect) {
            float scaled_z;
            *(float *)(effect + 0xc4) = 0.97f;
            *(float *)(effect + 0x58) = -velocity[0];
            *(float *)(effect + 0x5c) = velocity[1];
            scaled_z = velocity[2] * 1.7f;
            *(float *)(effect + 0x98) = 1.7f;
            *(float *)(effect + 0x60) = scaled_z;
            *(float *)(effect + 0x70) = -1.3f;
            *(float *)(effect + 0x88) = (float)(i + 2) * 360.0f * 0.000244140625f;
        }
    }
    if (fn_8019D630() & 1)
        fn_80129E1C(actor, 12, 0);
    else
        fn_80129E1C(actor, 13, 0);
    fn_80129E1C(actor, 8, 0);
    fn_80129D10(0, 0x5c);
    velocity[0] = 0.0f;
    velocity[1] = 60.0f;
    velocity[2] = 0.0f;
    fn_800A2080(actor, velocity);
    *(unsigned int *)(actor + 0x8c) &= ~0x9000u;
    *(unsigned int *)(actor + 0x7a8) |= 0x80000000u;
    fn_8019BF80(10);
    fn_800A1198(actor);
}

void fn_8004AF44(void* actor) {
}

void fn_8004AF48(void* actor) {
}

extern int fn_800E36CC(unsigned char *entity);

void fn_8004AF4C(unsigned char *entity)
{
    fn_800E36CC(entity);
}

void fn_8004AF6C(void *actor, int kind)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern const float lbl_801F9F38[], lbl_801F9F3C[], lbl_801F9F40[];
    extern const float lbl_801F9F44[], lbl_801F9F48[], lbl_801F9F4C[];
    extern const float lbl_801F9F50[], lbl_801F9F54[], lbl_801F9F58[];
    extern const float lbl_801F9F5C[], lbl_801F9F60[], lbl_801F9F64[];
    struct JointList { signed char entries[15]; };
    extern const struct JointList lbl_801F9F28;
    struct JointList joints = lbl_801F9F28;
    unsigned int i = 0;
    if (!(joints.entries[i] & 0x80)) {
        unsigned char **slot = (unsigned char **)(actor + 0x8b4);
        while (!(joints.entries[i] & 0x80)) {
            int joint = joints.entries[i];
            unsigned char *effect = fn_800C503C(kind, 4, *(void **)(actor + 0x84), joint);
            *slot++ = effect;
            if (effect) {
                fn_800EA618(effect + 0x258, actor, joint);
                if (joint == 2) {
                    *(float *)(effect + 0x98) = lbl_801F9F38[0];
                } else if (joint == 1) {
                    *(float *)(effect + 0x44) = lbl_801F9F3C[0];
                    *(float *)(effect + 0x98) = lbl_801F9F40[0];
                } else if (joint == 11 || joint == 14) {
                    *(float *)(effect + 0x44) = lbl_801F9F44[0];
                    *(float *)(effect + 0x98) = lbl_801F9F48[0];
                } else if (joint == 13 || joint == 16) {
                    *(float *)(effect + 0x44) = lbl_801F9F4C[0];
                    *(float *)(effect + 0x98) = lbl_801F9F50[0];
                } else if (joint == 12 || joint == 15) {
                    *(float *)(effect + 0x98) = lbl_801F9F54[0];
                } else if (joint == 4 || joint == 7) {
                    *(float *)(effect + 0x98) = lbl_801F9F58[0];
                } else if (joint == 5 || joint == 8) {
                    *(float *)(effect + 0x98) = lbl_801F9F5C[0];
                } else {
                    *(float *)(effect + 0x98) = lbl_801F9F60[0];
                }
                *(float *)(effect + 0x238) = lbl_801F9F64[0];
            }
            i++;
        }
    }
}

void fn_8004B1A4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80129D10(int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern const float lbl_801F9F68[], lbl_801F9F6C[], lbl_801F9F70[];
    struct TimerFields { unsigned char pad[0xfb0]; short timer; };
    unsigned char *effect;

    fn_80129D10(0, 0x46);
    ((struct TimerFields *)actor)->timer = 1800;
    if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000u)
        ((struct TimerFields *)actor)->timer = 3600;
    if (*(int *)(actor + 0x7fc) == 0)
        *(int *)(actor + 0x7fc) = fn_80129D10(0, 0x49);
    if (*(void **)(actor + 0x834) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 3);
        *(void **)(actor + 0x834) = effect;
        if (effect) {
            *(float *)(effect + 0x98) = lbl_801F9F68[0];
        }
    }
    if (*(void **)(actor + 0x838) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 1);
        *(void **)(actor + 0x838) = effect;
        if (effect) {
            *(unsigned int *)(effect + 0xd0) |= 4;
            *(float *)(effect + 0x98) = lbl_801F9F6C[0];
        }
    }
    if (*(void **)(actor + 0x83c) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 8);
        *(void **)(actor + 0x83c) = effect;
        if (effect) {
            *(float *)(effect + 0x98) = lbl_801F9F70[0];
        }
    }
    if (*(void **)(actor + 0x840) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 5);
        *(void **)(actor + 0x840) = effect;
        if (effect) {
            *(float *)(effect + 0x98) = lbl_801F9F70[0];
        }
    }
    if (*(void **)(actor + 0x844) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 15);
        *(void **)(actor + 0x844) = effect;
        if (effect) {
            *(float *)(effect + 0x98) = lbl_801F9F70[0];
        }
    }
    if (*(void **)(actor + 0x848) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 12);
        *(void **)(actor + 0x848) = effect;
        if (effect) {
            *(float *)(effect + 0x98) = lbl_801F9F70[0];
        }
    }
}

void fn_8004B370(void *actor)
{
    extern int fn_801208B0(int handle);
    extern const float lbl_801F9F74[3];
    unsigned char *a = actor;
    unsigned char **link;
    int i;

    *(unsigned int *)(a + 0x7a8) &= ~0x200u;
    *(short *)(a + 0xfb0) = 0;
    fn_801208B0(*(int *)(a + 0x7fc));
    *(int *)(a + 0x7fc) = 0;
    link = (unsigned char **)(a + 0x834);
    for (i = 0; i < 32; i++, link++) {
        if (*link) {
            *(float *)(*link + 0xc4) = lbl_801F9F74[0];
            *link = 0;
        }
    }
}

int fn_8004B3F0(unsigned char *actor, int mode)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *player = lbl_802C6280;
    float actorY = *(float *)(actor + 0x64);
    float y = *(float *)(player + 0x64);

    if (y >= actorY + 200.0f) {
        if (mode == 0 &&
            (y = *(float *)(actor + 0xa94)) > *(float *)(actor + 0x64) &&
            y < *(float *)(actor + 0x2e0) &&
            y == *(float *)(player + 0x2d4)) {
            fn_800FE8D8(actor, 1, 2, 0, 1);
            return 1;
        }
        y = *(float *)(actor + 0xa50);
        if (y > *(float *)(actor + 0x64) &&
            y < *(float *)(actor + 0x2e0) &&
            y != *(float *)(actor + 0x2d4) &&
            y > *(float *)(actor + 0x2d4) + 150.0f &&
            *(float *)(actor + 0x2d4) + 60.0f < *(float *)(player + 0x2d4)) {
            fn_800FE8D8(actor, 1, 2, 0, 0);
            return 1;
        }
    } else if (*(float *)(player + 0x64) <= *(float *)(actor + 0x64) - 100.0f) {
        if ((*(unsigned int *)(actor + 0x2fc) & 0xff000000u) == 0x7f000000u) {
            fn_800FE8C0(actor, 1, 11);
            return 2;
        }
    }
    y = *(float *)(actor + 0xad8);
    if (y <= *(float *)(actor + 0x2d4) + 110.0f &&
        y >= *(float *)(actor + 0x2d4) + 45.0f) {
        if (*(float *)(actor + 0x70) < 1.5707964f) {
            if (*(float *)(player + 0x68) > *(float *)(actor + 0x68)) {
                fn_800FE8D8(actor, 1, 1, 4, 0);
                return 1;
            }
        } else {
            if (*(float *)(player + 0x68) < *(float *)(actor + 0x68)) {
                fn_800FE8D8(actor, 1, 1, 4, 0);
                return 1;
            }
        }
    }
    y = *(float *)(actor + 0xa50);
    if (y > *(float *)(actor + 0x64) &&
        y < *(float *)(actor + 0x2e0) &&
        y != *(float *)(actor + 0x2d4) &&
        *(float *)(actor + 0x2d4) + 150.0f < y &&
        y < *(float *)(actor + 0x2d4) + 250.0f &&
        *(float *)(actor + 0x2d4) - 60.0f <= *(float *)(player + 0x2d4) &&
        *(float *)(player + 0x2d4) <= *(float *)(actor + 0x2d4) + 60.0f &&
        (*(float *)(actor + 0xad4) != 0.0f || *(int *)(actor + 0xadc) != 0)) {
        fn_800FE8D8(actor, 1, 2, 0, 0);
        return 1;
    }
    return 0;
}

void fn_8004B654(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    struct Position { unsigned char pad[0x64]; float height, lateral; };
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F9FE4[], lbl_801F9FE8[];
    extern void fn_800FE8C0(void *, int, int);
    extern void (*lbl_80217020[])(unsigned char *, float, int);
    struct Position *player = (struct Position *)lbl_802C6280;
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    float distance;
    int in_range;

    if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + lbl_801F9FE4[0] && actor[0x7e7] == 0) {
        fn_800FE8C0(actor, 1, 8);
    } else {
        distance = *(float *)(actor + 0x68) - player->lateral;
        if (distance < lbl_801F9FE8[0]) {
            distance = -distance;
        }
        in_range = 1;
        if (player->height - 101.0f > *(float *)(actor + 0x64)) {
            in_range = 0;
        }
        if (player->height + 101.0f < *(float *)(actor + 0x64)) {
            in_range = 0;
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xaa8) & 0x40000000u) {
            *(float *)(actor + 0x7c8) = lbl_801F9FE8[0];
        }
        lbl_80217020[actor[0x92]](actor, distance, in_range);
        if (actor[0x92] == 3) {
            *(float *)(actor + 0x7c8) -= scale;
        }
    }
}

void fn_8004B770(unsigned char *actor, float value, int in_range)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8004B3F0(unsigned char *, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801F9FF0[], lbl_801F9FF4[], lbl_801F9FF8[], lbl_801F9FFC[];
    extern const float lbl_801FA000[], lbl_801FA004[], lbl_801FA008[];
    extern const float lbl_801FA018[], lbl_801FA01C[], lbl_801FA020[];
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;
    float threshold;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
        *(float *)(actor + 0x70), scale * lbl_801F9FF0[0]);
    while (*(float *)(actor + 0x70) >= lbl_801F9FF4[0])
        *(float *)(actor + 0x70) -= lbl_801F9FF8[0];
    while (*(float *)(actor + 0x70) <= lbl_801F9FFC[0])
        *(float *)(actor + 0x70) += lbl_801F9FF8[0];
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 2, frame, 5, 6);
        if (*(float *)(actor + 0x7c8) <= lbl_801FA000[0])
            *(float *)(actor + 0x7c8) = lbl_801FA004[0];
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, scale * lbl_801FA008[0], *(float *)(actor + 0x70));
        if (fn_8004B3F0(actor, 0) == 0) {
            threshold = (float)(int)actor[0x1042] * lbl_801FA018[0] + lbl_801FA01C[0];
            if (value >= threshold + lbl_801FA020[0])
                fn_800FE8C0(actor, 1, 5);
            else if (value <= threshold)
                fn_800FE8D8(actor, 1, 1, 1, 0);
        }
        break;
    }
}

void fn_8004B980(unsigned char *actor, float distance, int in_range)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8004B3F0(unsigned char *, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FA024[], lbl_801FA028[], lbl_801FA02C[], lbl_801FA030[];
    extern const float lbl_801FA034[], lbl_801FA040[], lbl_801FA044[], lbl_801FA048[];
    extern const float lbl_801FA04C[], lbl_801FA050[];
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;
    float level;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
        *(float *)(actor + 0x70), scale * lbl_801FA024[0]);
    while (*(float *)(actor + 0x70) >= lbl_801FA028[0])
        *(float *)(actor + 0x70) -= lbl_801FA02C[0];
    while (*(float *)(actor + 0x70) <= lbl_801FA030[0])
        *(float *)(actor + 0x70) += lbl_801FA02C[0];
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 1, frame, 1, 6);
        *(float *)(actor + 0xa4) = lbl_801FA034[0];
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, scale + scale, *(float *)(actor + 0x70));
        *(float *)(actor + 0xa4) += scale;
        if (fn_8004B3F0(actor, 0) == 0) {
            level = (float)(int)actor[0x1042];
            if (distance > (level * lbl_801FA040[0] + lbl_801FA044[0]) * lbl_801FA048[0])
                fn_800FE8D8(actor, 1, 1, 0, 0);
            else if (distance <= level * lbl_801FA04C[0] + lbl_801FA04C[0]) {
                if (in_range)
                    fn_800FE8D8(actor, 1, 1, 3, 0);
                else if (*(float *)(actor + 0xa4) >= lbl_801FA050[0])
                    fn_800FE8D8(actor, 1, 1, 3, 0);
            }
        }
        break;
    }
}

void fn_8004BBC4(unsigned char *actor, float distance, int in_range)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8004B3F0(unsigned char *, int);
    extern void fn_8004C82C(void *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FA054[], lbl_801FA058[], lbl_801FA05C[], lbl_801FA060[];
    extern const float lbl_801FA064[], lbl_801FA070[], lbl_801FA074[], lbl_801FA080[];
    extern const float lbl_801FA078[], lbl_801FA07C[];
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;
    float level;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
        *(float *)(actor + 0x70), scale * lbl_801FA054[0]);
    while (*(float *)(actor + 0x70) >= lbl_801FA058[0])
        *(float *)(actor + 0x70) -= lbl_801FA05C[0];
    while (*(float *)(actor + 0x70) <= lbl_801FA060[0])
        *(float *)(actor + 0x70) += lbl_801FA05C[0];
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 2, frame, 1, 6);
        *(float *)(actor + 0xa4) = lbl_801FA064[0];
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if ((*(unsigned int *)(player + 0x90) & 0xffff0000u) == 0x01020000u) {
            fn_800FE8D8(actor, 1, 1, 3, 0);
            break;
        }
        fn_800FE808(actor, -(scale + scale), *(float *)(actor + 0x70));
        if ((*(unsigned int *)(actor + 0x1040) & 0x00ffff00u) == 0x00010000u) {
            fn_8004C82C(actor);
            break;
        }
        level = (float)(int)actor[0x1042];
        *(float *)(actor + 0xa4) -= scale;
        if (distance > (level * lbl_801FA070[0] + lbl_801FA074[0]) * 2.0f)
            fn_800FE8D8(actor, 1, 1, 0, 0);
        else if (distance >= level * lbl_801FA078[0] + lbl_801FA078[0]) {
            if (in_range)
                fn_800FE8D8(actor, 1, 1, 3, 0);
            else if (*(float *)(actor + 0xa4) >= lbl_801FA07C[0])
                fn_800FE8D8(actor, 1, 1, 3, 0);
            if (fn_8004B3F0(actor, 0))
                fn_800FE8D8(actor, 1, 1, 6, 0);
        } else {
            if (*(float *)(actor + 0xa4) < lbl_801FA080[0] && actor[0x1042] == 0)
                fn_8004C82C(actor);
        }
        break;
    }
}

void fn_8004BE84(unsigned char *actor, float distance, int in_range)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_800E95A8(void *, void *);
    extern float fn_800E9F74(float, int);
    extern int fn_8004C80C(void *);
    extern void fn_8004C82C(void *);
    extern int fn_8004B3F0(unsigned char *, int);
    extern float fn_800E93E8(float, float, float);
    extern const float lbl_801FA090[], lbl_801FA094[], lbl_801FA098[], lbl_801FA09C[];
    extern const float lbl_801FA0A0[], lbl_801FA0A4[], lbl_801FA0A8[], lbl_801FA0AC[];
    extern const float lbl_801FA0B0[], lbl_801FA0B4[], lbl_801FA0B8[], lbl_801FA0BC[];
    unsigned char *player = lbl_802C6280;
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;
    float level;
    float threshold;
    float turn;

    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 0, frame, 1, 4);
        actor[0x7d4] = 0;
        actor[0x93]++;
        /* Fall through. */
    case 1:
        if (fn_800E36CC(actor)) {
            if (++actor[0x7d4] > 2)
                fn_800FE8C0(actor, 1, 1);
        }
        if (fn_800E95A8(actor, player) == 0) {
            actor[0x93] = 2;
            break;
        }
        if ((*(unsigned int *)(actor + 0x1040) & 0x00ffff00u) == 0x10000u ||
            ((*(unsigned int *)(actor + 0x174) & 0x20) && actor[0x1042] == 0)) {
            fn_8004C82C(actor);
            break;
        }
        level = (float)(int)actor[0x1042];
        threshold = level * lbl_801FA090[0] + lbl_801FA094[0];
        if (distance > threshold + lbl_801FA098[0]) {
            *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - scale, 2);
            if (*(float *)(actor + 0xa4) <= lbl_801FA09C[0])
                fn_800FE8D8(actor, 1, 1, 0, 0);
        } else if (distance > threshold + lbl_801FA0A0[0]) {
            *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - scale, 2);
            if (*(float *)(actor + 0xa4) <= lbl_801FA09C[0])
                fn_800FE8C0(actor, 1, 5);
        } else {
            if (fn_8004C80C(actor) && distance <
                ((float)(int)actor[0x1042] * lbl_801FA0A4[0] + lbl_801FA0A4[0]) - lbl_801FA0A8[0]) {
                fn_800FE8D8(actor, 1, 1, 2, 0);
                break;
            }
            if (*(float *)(actor + 0x7c8) <= lbl_801FA09C[0]) {
                if (distance <= lbl_801FA0A4[0]) {
                    *(float *)(actor + 0x7c8) = lbl_801FA0AC[0];
                    if (in_range)
                        fn_8004C82C(actor);
                    else if (fn_8004B3F0(actor, 0) == 0)
                        fn_800FE8D8(actor, 1, 1, 2, 0);
                } else if (actor[0x1042]) {
                    *(float *)(actor + 0xa4) = (float)(int)((*(unsigned short *)(actor + 0x98) & 31) * 20);
                    *(float *)(actor + 0xa4) += lbl_801FA0A0[0];
                    fn_800FE8D8(actor, 1, 0, 1, 0);
                } else {
                    fn_800FE8D8(actor, 1, 1, 1, 0);
                }
            }
        }
        break;
    case 2:
        fn_800E348C(actor, 1, 0, 5, 1);
        if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801FA09C[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801FA0B0[0];
        actor[0x93]++;
        /* Fall through. */
    case 3:
        fn_800E36CC(actor);
        turn = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2ec), scale * lbl_801FA0B4[0]);
        *(float *)(actor + 0x70) += turn;
        while (*(float *)(actor + 0x70) >= lbl_801FA0B0[0])
            *(float *)(actor + 0x70) -= lbl_801FA0B8[0];
        while (*(float *)(actor + 0x70) <= lbl_801FA0BC[0])
            *(float *)(actor + 0x70) += lbl_801FA0B8[0];
        if (turn == lbl_801FA09C[0])
            actor[0x93] = 0;
        break;
    }
}

void fn_8004C2F0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FA0C0[], lbl_801FA0C4[], lbl_801FA0C8[], lbl_801FA0CC[], lbl_801FA0D0[], lbl_801FA0D4[], lbl_801FA0D8[];
    float scale = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 3, 0, 20, 4);
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = lbl_801FA0C0[0];
        *(float *)(actor + 0x7f0) = lbl_801FA0C4[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000101u;
        if (*(float *)(actor + 0x70) <= lbl_801FA0C8[0])
            *(unsigned int *)(actor + 0x7e8) |= 0x02000000u;
        else
            *(unsigned int *)(actor + 0x7e8) |= 0x01000000u;
        if (*(float *)(actor + 0x70) < lbl_801FA0C8[0])
            *(float *)(actor + 0x70) = lbl_801FA0CC[0];
        else
            *(float *)(actor + 0x70) = lbl_801FA0D0[0];
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x7ec) > lbl_801FA0CC[0])
            *(float *)(actor + 0x7ec) += scale * lbl_801FA0D4[0];
        else
            *(float *)(actor + 0x7ec) += scale * lbl_801FA0D8[0];
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * scale, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0) {
            fn_800FE8D8(actor, 1, 1, 0, 0);
        }
        break;
    }
}

void fn_8004C46C(unsigned char *actor, float distance, int in_range)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FA0DC[], lbl_801FA0E0[], lbl_801FA0E4[], lbl_801FA0E8[];
    extern const float lbl_801FA0EC[], lbl_801FA0F0[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8004B3F0(unsigned char *, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
        *(float *)(actor + 0x70), scale * lbl_801FA0DC[0]);
    while (*(float *)(actor + 0x70) >= lbl_801FA0E0[0])
        *(float *)(actor + 0x70) -= lbl_801FA0E4[0];
    while (*(float *)(actor + 0x70) <= lbl_801FA0E8[0])
        *(float *)(actor + 0x70) += lbl_801FA0E4[0];
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 2, frame, 5, 6);
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if (fn_8004B3F0(actor, 0) == 0) {
            if (distance <= lbl_801FA0EC[0] || actor[0x1042]) {
                if (in_range)
                    fn_800FE8D8(actor, 1, 1, 3, 0);
                else
                    fn_800FE8D8(actor, 1, 1, 1, 0);
            }
            fn_800FE808(actor, scale * lbl_801FA0F0[0], *(float *)(actor + 0x70));
        }
        break;
    }
}

void fn_8004C62C(unsigned char *actor, float value, int in_range)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FA0F4[], lbl_801FA0F8[], lbl_801FA0FC[], lbl_801FA100[];
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 2, frame, 5, 6);
        *(float *)(actor + 0xa4) = lbl_801FA0F4[0];
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) -= scale;
        if (*(float *)(actor + 0xa4) < lbl_801FA0F8[0] || value > lbl_801FA0FC[0]) {
            fn_800FE8D8(actor, 1, 1, 1, 0);
        }
        fn_800FE808(actor, -(scale * lbl_801FA100[0]), *(float *)(actor + 0x70));
        break;
    }
}

void fn_8004C728(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FA104[], lbl_801FA108[], lbl_801FA10C[];
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 2, frame, 5, 6);
        actor[0x7d6] = 0;
        *(float *)(actor + 0xa4) = lbl_801FA104[0];
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, -(scale * lbl_801FA108[0]), *(float *)(actor + 0x70));
        *(float *)(actor + 0xa4) -= scale;
        if (*(float *)(actor + 0xa4) < lbl_801FA10C[0]) {
            fn_800FE8D8(actor, 1, 1, 1, 0);
        }
        break;
    }
}

int fn_8004C80C(void* actor)
{
    if (*(float*)((char*)actor + 0xB1C) < *(float*)((char*)actor + 0x2D4)) {
        return 0;
    }
    return 1;
}

void fn_8004C82C(void *actor)
{
    extern const float lbl_801FA110[];
    extern unsigned char lbl_802C6280[];
    extern int fn_800E95A8(void *, void *);
    extern int fn_8019D630(void);
    extern void fn_800FE8C0(void *, int, int);

    *(float *)((unsigned char *)actor + 0x7c8) = lbl_801FA110[0];
    if (fn_800E95A8(actor, lbl_802C6280)) {
        if (fn_8019D630() & 1) {
            fn_800FE8C0(actor, 1, 4);
        } else {
            fn_800FE8C0(actor, 1, 3);
        }
    } else {
        fn_800FE8C0(actor, 1, 1);
    }
}
