#include "include_asm.h"

void fn_8001EC2C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F7DB0[], lbl_801F7DB4[], lbl_801F7DB8[];
    extern void (*lbl_80214DA8[])(void *);
    extern unsigned char lbl_80214E2C[], lbl_80214E64[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    extern void fn_800A0A24(void *, int);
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
        if (*(float *)(a + 0x64) < *(float *)(a + 0x2D4)) {
            *(float *)(a + 0x260) = *(float *)(a + 0x2D4);
            *(float *)(a + 0x64) = *(float *)(a + 0x2D4);
            *(unsigned int *)(a + 0x7E8) = 0;
            *(float *)(a + 0x7EC) = lbl_801F7DB0[0];
            *(float *)(a + 0x7F0) = lbl_801F7DB0[0];
            a[0x7E7] = 0;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000))
            lbl_80214DA8[a[0x90]](actor);
        else
            a[0x830] = 0;
        if (*(unsigned int *)(a + 0x7A8) & 1)
            *(float *)(a + 0x60) = lbl_801F7DB0[0];
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(unsigned int *)(a + 0x7A8) & 0x80000000u) {
        fn_800A402C(actor);
    } else {
        *(float *)(a + 0xA18) = lbl_801F7DB0[0];
        *(float *)(a + 0xA1C) = lbl_801F7DB4[0];
        *(float *)(a + 0xA20) = lbl_801F7DB8[0];
        if (!(*(unsigned int *)(a + 0x7A8) & 0x10)) {
            fn_800DD9A0(actor, lbl_80214E2C);
            fn_800DD9A0(actor, lbl_80214E64);
        }
        fn_800DD4C4(actor);
        fn_800A0A24(actor, 2);
        if (a[0x7D0]) {
            *(float *)(a + 0xB0) -= step;
            if (*(float *)(a + 0xB0) < lbl_801F7DB0[0]) {
                unsigned char *context = lbl_803381B0;
                *(float *)(context + 0x1BC8) = lbl_801F7DB0[0];
                *(float *)(context + 0x1BA8) = lbl_801F7DB0[0];
                *(unsigned int *)(context + 0xA78) &= ~0x800000u;
                *(float *)(context + 0x1BB4) = lbl_801F7DB0[0];
                a[0x7D0] = 0;
            }
        }
    }
}

void fn_8001EDFC(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A270C(void *, int);
    extern void fn_800FA450(void *, int);
    unsigned char *player = lbl_802C6280;
    unsigned char *contact = actor + 0x5e8;
    unsigned char *hit;
    unsigned char *context;
    if (actor[0x90] == 3)
        return;
    if ((*(short *)(actor + 0x1050)) > 0) {
        if ((*(short *)(contact + 0x102)) == 0)
            return;
        hit = (*(unsigned char * *)(contact + 0xc0));
        if (((*(unsigned int *)(hit + 0x38)) & 0x100200) == 0x100000) {
            fn_800FE8C0(actor, 2, 2);
            fn_800A270C(actor, 100);
            return;
        }
        context = lbl_803381B0;
        if (((*(unsigned int *)(context + 0xaa4)) & 0x40000000) &&
            context[0x52453] && ((*(unsigned int *)(actor + 0x7a8)) & 0x1000)) {
            fn_800FA450(player, 3);
            fn_800FE8C0(actor, 2, 2);
            fn_800A270C(actor, 50);
            return;
        }
        if (actor[0x105d] == 1) {
            fn_800A270C(actor, 100);
            if ((*(short *)(actor + 0xfac)) <= 0)
                fn_800FE8C0(actor, 6, 0);
            return;
        }
        if (actor[0x1041] == 1)
            fn_800FE8C0(actor, 1, 2);
    } else {
        context = lbl_803381B0;
        if ((*(unsigned short *)(context + 0x5246e)) & 0x8000) {
            (*(unsigned short *)(actor + 0xfac)) += (*(unsigned short *)(context + 0x5246e));
            (*(unsigned short *)(context + 0x5246e)) = 0;
            if ((*(short *)(actor + 0xfac)) <= 0) {
                fn_800FE8C0(actor, 6, 0);
                return;
            }
        }
        if ((*(short *)(contact + 0x102)) == 0)
            return;
        hit = (*(unsigned char * *)(contact + 0xc0));
        (*(unsigned int *)(actor + 0x7a8)) &= ~0x100u;
        if (((*(unsigned int *)(hit + 0x38)) & 0x800) || actor[0x7d7]) {
            fn_800FE8C0(actor, 2, 2);
            if (((*(unsigned int *)(hit + 0x38)) & 0x100200) == 0x100000)
                fn_800A270C(actor, 50);
            else
                fn_800A270C(actor, 10);
        } else {
            fn_800FE8C0(actor, 2, 0);
            fn_800A270C(actor, 10);
        }
        if ((*(short *)(actor + 0xfac)) <= 0)
            fn_800FE8C0(actor, 6, 0);
    }
}

extern unsigned char *lbl_803381B0;

extern const float lbl_801F7DBC[], lbl_801F7DC0[];

extern unsigned char lbl_80214D34[], lbl_80214E9C[], lbl_80214ED4[];

extern void *fn_800DD9A0(void *, void *);

extern void fn_801A8D30(void *, float);

extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);

extern void fn_800FE8C0(void *, int, int);

extern void fn_800A3118(void *);

struct B2InitActor {
    unsigned char pad00[0x8C];
    unsigned int flags8C;
    unsigned char pad90[4];
    unsigned char kind94;
    unsigned char pad95[0xE4 - 0x95];
    void *tableE4;
    unsigned char padE8[0x2E8 - 0xE8];
    float value2E8;
    unsigned char pad2EC[0xA48 - 0x2EC];
    int stateA48;
    unsigned char padA4C[0xFAC - 0xA4C];
    short healthFAC;
    short healthFAE;
    unsigned char padFB0[0x1266 - 0xFB0];
    unsigned char value1266;
    unsigned char value1267;
};

void fn_8001F030(unsigned char *actor)
{
    struct B2InitActor *a = (struct B2InitActor *)actor;
    a->flags8C |= 0x1000000;
    a->stateA48 = 1;
    a->value2E8 = lbl_801F7DBC[0];
    if (a->kind94 == 0xB2)
        a->healthFAE = a->healthFAC = 4000;
    else
        a->healthFAE = a->healthFAC = 1000;
    if (lbl_803381B0[0xF1] == 2)
        *(unsigned short *)(actor + 0xFAC) += a->healthFAC / 2;
    if (lbl_803381B0[0xF1] == 3)
        *(unsigned short *)(actor + 0xFAC) *= 2;
    a->value1266 = 100;
    a->value1267 = 0;
    a->healthFAE = a->healthFAC;
    a->tableE4 = lbl_80214D34;
    *(short *)(lbl_803381B0 + 0x52470) = *(short *)(lbl_803381B0 + 0x5246E) = 0;
    fn_800DD9A0(actor, lbl_80214E9C);
    fn_800DD9A0(actor, lbl_80214ED4);
    fn_801A8D30(actor, lbl_801F7DC0[0]);
    fn_800E348C(actor, 1, 0, 0x401, 0);
    fn_800FE8C0(actor, 1, 1);
    fn_800A3118(actor);
}

void fn_8001F174(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F7DC4[], lbl_801F7DC8[], lbl_801F7DCC[];
    extern const float lbl_801F7DD0[], lbl_801F7DD4[], lbl_801F7DD8[];
    extern const float lbl_801F7DDC[], lbl_801F7DE0[], lbl_801F7DE4[];
    extern const float lbl_801F7DE8[], lbl_801F7DEC[], lbl_801F7DF0[];
    extern const float lbl_801F7DF4[], lbl_801F7DF8[];
    extern int fn_800A214C(void *, int);
    extern void fn_80022EF0(unsigned char *);
    extern void (*lbl_80214DC4[])(unsigned char *);
    unsigned char *player = lbl_802C6280;

    if (fn_800A214C(actor, 5) <= 0)
        fn_80022EF0(actor);
    actor[0x7d5] = 1;
    __builtin_memcpy(actor + 0x7c4, player + 0x60, 12);
    if (*(float *)(actor + 0x64) < lbl_801F7DC4[0]) {
        if (*(float *)(player + 0x68) < lbl_801F7DC8[0]) {
            *(float *)(actor + 0x7c8) = lbl_801F7DCC[0];
            *(float *)(actor + 0x7cc) = lbl_801F7DD0[0];
        } else if (*(float *)(player + 0x68) < lbl_801F7DD4[0]) {
            *(float *)(actor + 0x7c8) = lbl_801F7DCC[0];
            *(float *)(actor + 0x7cc) = lbl_801F7DD8[0];
        } else {
            *(float *)(actor + 0x7c8) = lbl_801F7DCC[0];
            *(float *)(actor + 0x7cc) = lbl_801F7DDC[0];
        }
    } else if (*(float *)(player + 0x68) >= lbl_801F7DCC[0] &&
               *(float *)(player + 0x68) <= lbl_801F7DE0[0] &&
               *(float *)(player + 0x2d4) <= lbl_801F7DE4[0] &&
               *(float *)(player + 0x64) < lbl_801F7DE8[0]) {
        actor[0x7d5] = 0;
        if (*(float *)(player + 0x68) >= lbl_801F7DEC[0])
            *(float *)(actor + 0x7c8) = lbl_801F7DF0[0];
        else if (*(float *)(player + 0x68) >= lbl_801F7DF4[0])
            *(float *)(actor + 0x7c8) = lbl_801F7DF8[0];
        else
            *(float *)(actor + 0x7c8) = lbl_801F7DCC[0];
    }
    lbl_80214DC4[actor[0x91]](actor);
}

void fn_8001F330(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F7DFC[], lbl_801F7E00[], lbl_801F7E04[];
    extern const float lbl_801F7E08[], lbl_801F7E0C[], lbl_801F7E10[];
    extern const float lbl_801F7E14[], lbl_801F7E18[], lbl_801F7E1C[];
    extern const float lbl_801F7E20[], lbl_801F7E24[], lbl_801F7E28[];
    extern const float lbl_801F7E2C[], lbl_801F7E30[];
    extern unsigned int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E9F74(float, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_80023370(unsigned char *, int);
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
        *(float *)(actor + 0x64) -= step * lbl_801F7DFC[0];
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 1, 0, 0x11, 6);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        fn_80129E1C(actor, 0, 1);
        switch ((int)(fn_8019D630() & 3)) {
        case 0: fn_80129E1C(actor, 8, 1); break;
        case 1: fn_80129E1C(actor, 0x15, 1); break;
        case 2: fn_80129E1C(actor, 0x16, 1); break;
        case 3: fn_80129E1C(actor, 8, 1); break;
        }
        *(float *)(actor + 0x6c) = lbl_801F7E00[0];
        *(float *)(actor + 0xa4) = lbl_801F7E04[0];
        actor[0x92]++;
        /* fall through */
    case 1:
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, actor + 0x7c4,
                                             *(float *)(actor + 0x70), lbl_801F7E08[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F7E0C[0])
            *(float *)(actor + 0x70) -= lbl_801F7E10[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7E14[0])
            *(float *)(actor + 0x70) += lbl_801F7E10[0];
        if (*(float *)(actor + 0x70) > lbl_801F7E18[0])
            *(unsigned short *)(actor + 0xd8) |= 0x100;
        else
            *(unsigned short *)(actor + 0xd8) &= ~0x100;
        *(float *)(actor + 0x64) -= step;
        if (*(float *)(actor + 0x64) < *(float *)(actor + 0x2d4))
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2d4);
        else if (*(float *)(actor + 0x64) < *(float *)(actor + 0x7c8) + lbl_801F7E1C[0]) {
            if ((*(unsigned int *)(player + 0x90) & 0xffff0000) == 0x01020000)
                *(float *)(actor + 0x64) += step * lbl_801F7E20[0];
            else
                *(float *)(actor + 0x64) += step;
        }
        if ((*(unsigned int *)(player + 0x90) & 0xffff0000) == 0x01020000)
            *(float *)(actor + 0x64) += ((*(float *)(actor + 0x7c8) + lbl_801F7E24[0]) - *(float *)(actor + 0x64)) / lbl_801F7E28[0] * step;
        else
            *(float *)(actor + 0x64) += ((*(float *)(actor + 0x7c8) + lbl_801F7E24[0]) - *(float *)(actor + 0x64)) / lbl_801F7E04[0] * step;
        if (actor[0x92] == 2)
            *(float *)(actor + 0x68) += ((*(float *)(actor + 0x7cc) + lbl_801F7E2C[0]) - *(float *)(actor + 0x68)) / lbl_801F7E30[0] * step;
        else
            *(float *)(actor + 0x68) += ((*(float *)(actor + 0x7cc) - lbl_801F7E2C[0]) - *(float *)(actor + 0x68)) / lbl_801F7E30[0] * step;
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F7E00[0]) {
            *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
            fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
    if (fn_800E36CC(actor))
        fn_80129E1C(actor, 0, 1);
    if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x10000000)
        fn_800FE8D8(actor, 1, 7, 0, 1);
    fn_80023370(actor, 0);
}

void fn_8001F6E8(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F7E34[], lbl_801F7E38[], lbl_801F7E3C[];
    extern const float lbl_801F7E40[], lbl_801F7E44[], lbl_801F7E48[];
    extern const float lbl_801F7E4C[], lbl_801F7E50[], lbl_801F7E54[];
    extern const float lbl_801F7E58[], lbl_801F7E5C[], lbl_801F7E60[];
    extern const float lbl_801F7E64[], lbl_801F7E68[], lbl_801F7E6C[];
    extern const float lbl_801F7E70[], lbl_801F7E74[], lbl_801F7E78[];
    extern const float lbl_801F7E7C[], lbl_801F7E80[], lbl_801F7E84[];
    extern const float lbl_801F7E88[];
    extern unsigned int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E9F74(float, int);
    extern float func_801B5C1C(float);
    extern void fn_800232C4(unsigned char *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_80023370(unsigned char *, int);
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float distance, velocity;

    if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
        *(float *)(actor + 0x64) -= step * lbl_801F7E34[0];
    switch (actor[0x92]) {
    case 0:
        fn_80129E1C(actor, 0, 1);
        switch ((int)(fn_8019D630() & 3)) {
        case 0: fn_80129E1C(actor, 8, 1); break;
        case 1: fn_80129E1C(actor, 0x15, 1); break;
        case 2: fn_80129E1C(actor, 0x16, 1); break;
        case 3: fn_80129E1C(actor, 8, 1); break;
        }
        fn_800E348C(actor, 1, 0, 0x11, 4);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(float *)(actor + 0x6c) = lbl_801F7E38[0];
        *(float *)(actor + 0x7b0) = lbl_801F7E38[0];
        *(float *)(actor + 0xa4) = lbl_801F7E3C[0];
        *(float *)(actor + 0x7b4) = lbl_801F7E38[0];
        actor[0x92]++;
        /* fall through */
    case 1:
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, actor + 0x7c4,
                                             *(float *)(actor + 0x70), lbl_801F7E40[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F7E44[0])
            *(float *)(actor + 0x70) -= lbl_801F7E48[0];
        while (*(float *)(actor + 0x70) <= lbl_801F7E4C[0])
            *(float *)(actor + 0x70) += lbl_801F7E48[0];
        if (*(float *)(actor + 0x70) > lbl_801F7E50[0])
            *(unsigned short *)(actor + 0xd8) |= 0x100;
        else
            *(unsigned short *)(actor + 0xd8) &= ~0x100;
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F7E38[0]) {
            if (actor[0x7d5])
                fn_800232C4(actor);
            else
                fn_800FE8C0(actor, 1, 0);
            *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        } else {
            if ((*(unsigned int *)(player + 0x90) & 0xffff0000) == 0x01020000) {
                *(float *)(actor + 0x64) += ((*(float *)(actor + 0x7c8) + lbl_801F7E54[0]) - *(float *)(actor + 0x64)) / lbl_801F7E58[0] * step;
                *(float *)(actor + 0x64) += func_801B5C1C(*(float *)(actor + 0x7b0)) * lbl_801F7E5C[0] * step;
                *(float *)(actor + 0x7b0) += step * lbl_801F7E60[0];
                *(float *)(actor + 0x68) += func_801B5C1C(*(float *)(actor + 0x7b4)) * lbl_801F7E64[0] * step;
                *(float *)(actor + 0x7b4) += step * lbl_801F7E68[0];
            } else {
                *(float *)(actor + 0x64) += ((*(float *)(actor + 0x7c8) + lbl_801F7E54[0]) - *(float *)(actor + 0x64)) / lbl_801F7E6C[0] * step;
                *(float *)(actor + 0x64) += func_801B5C1C(*(float *)(actor + 0x7b0)) * 2.0f * step;
                *(float *)(actor + 0x7b0) += step * lbl_801F7E60[0];
                *(float *)(actor + 0x68) += func_801B5C1C(*(float *)(actor + 0x7b4)) * lbl_801F7E70[0] * step;
                *(float *)(actor + 0x7b4) += step * lbl_801F7E68[0];
            }
            distance = *(float *)(actor + 0x7cc) - *(float *)(actor + 0x68);
            if (distance < lbl_801F7E38[0])
                distance = -distance;
            if (*(float *)(actor + 0x68) < *(float *)(actor + 0x7cc)) {
                if (distance < lbl_801F7E74[0]) {
                    actor[0x92] = 2;
                    *(float *)(actor + 0xa8) = lbl_801F7E78[0];
                    velocity = lbl_801F7E38[0];
                } else {
                    velocity = (*(float *)(actor + 0x7cc) - lbl_801F7E7C[0] - *(float *)(actor + 0x68)) / lbl_801F7E58[0];
                }
            } else {
                if (distance < lbl_801F7E74[0]) {
                    actor[0x92] = 3;
                    *(float *)(actor + 0xa8) = lbl_801F7E78[0];
                    velocity = lbl_801F7E38[0];
                } else {
                    velocity = (*(float *)(actor + 0x7cc) + lbl_801F7E7C[0] - *(float *)(actor + 0x68)) / lbl_801F7E58[0];
                }
            }
            *(float *)(actor + 0x68) += velocity * step;
        }
        break;
    case 2:
    case 3:
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F7E38[0]) {
            if (actor[0x7d5])
                fn_800232C4(actor);
            else
                fn_800FE8C0(actor, 1, 0);
            *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
        } else {
            if ((*(unsigned int *)(player + 0x90) & 0xffff0000) == 0x01020000) {
                *(float *)(actor + 0x64) += ((*(float *)(actor + 0x7c8) + lbl_801F7E54[0]) - *(float *)(actor + 0x64)) / lbl_801F7E58[0] * step;
                if (actor[0x92] == 2)
                    *(float *)(actor + 0x68) += ((*(float *)(actor + 0x7cc) + lbl_801F7E80[0]) - *(float *)(actor + 0x68)) / lbl_801F7E84[0] * step;
                else
                    *(float *)(actor + 0x68) += ((*(float *)(actor + 0x7cc) - lbl_801F7E80[0]) - *(float *)(actor + 0x68)) / lbl_801F7E84[0] * step;
            } else {
                *(float *)(actor + 0x64) += ((*(float *)(actor + 0x7c8) + lbl_801F7E54[0]) - *(float *)(actor + 0x64)) / lbl_801F7E6C[0] * step;
                if (actor[0x92] == 2)
                    *(float *)(actor + 0x68) += ((*(float *)(actor + 0x7cc) + lbl_801F7E80[0]) - *(float *)(actor + 0x68)) / lbl_801F7E58[0] * step;
                else
                    *(float *)(actor + 0x68) += ((*(float *)(actor + 0x7cc) - lbl_801F7E80[0]) - *(float *)(actor + 0x68)) / lbl_801F7E58[0] * step;
            }
            *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, actor + 0x7c4,
                                                 *(float *)(actor + 0x70), lbl_801F7E88[0]);
            while (*(float *)(actor + 0x70) >= lbl_801F7E44[0])
                *(float *)(actor + 0x70) -= lbl_801F7E48[0];
            while (*(float *)(actor + 0x70) <= lbl_801F7E4C[0])
                *(float *)(actor + 0x70) += lbl_801F7E48[0];
            if (*(float *)(actor + 0x70) > lbl_801F7E50[0])
                *(unsigned short *)(actor + 0xd8) |= 0x100;
            else
                *(unsigned short *)(actor + 0xd8) &= ~0x100;
            *(float *)(actor + 0xa8) = fn_800E9F74(*(float *)(actor + 0xa8) - step, 2);
            if (*(float *)(actor + 0xa8) <= lbl_801F7E38[0])
                actor[0x92] = 1;
        }
        break;
    }
    if (fn_800E36CC(actor))
        fn_80129E1C(actor, 0, 1);
    if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x10000000)
        fn_800FE8D8(actor, 1, 7, 0, 1);
    fn_80023370(actor, 0);
}

void fn_8001FDBC(unsigned char *actor)
{
    extern const float lbl_801F7E8C[], lbl_801F7E90[], lbl_801F7E94[];
    extern const float lbl_801F7E98[], lbl_801F7E9C[], lbl_801F7EA0[];
    extern const float lbl_801F7EA4[], lbl_801F7EA8[];
    extern unsigned char lbl_80214F0C[];
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern float fn_800E9F74(float, int);
    extern void fn_800A26D0(void *);
    extern void fn_80023370(unsigned char *, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;
    int state = actor[0x92];

    switch (state) {
    case 0:
        fn_800E348C(actor, 8, 0, 0x11, 0);
        *(unsigned int *)(actor + 0x7A8) |= 0x10;
        actor[0x830] = 0xFF;
        actor[0x7D7] = state;
        *(float *)(actor + 0x6C) = lbl_801F7E8C[0];
        *(unsigned int *)(actor + 0x8C) &= ~0x8000u;
        *(float *)(actor + 0xA8) = lbl_801F7E90[0];
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        fn_800FE808(actor, *(float *)(actor + 0xA8) * step, *(float *)(actor + 0x70));
        *(float *)(actor + 0xA8) -= step * lbl_801F7E94[0];
        if (*(float *)(actor + 0xA8) < lbl_801F7E8C[0])
            *(float *)(actor + 0xA8) = lbl_801F7E8C[0];
        break;
    case 2:
        fn_80129E1C(actor, 3, 1);
        fn_800E348C(actor, 9, 0, 0x11, 1);
        effect = fn_800C503C(0x203, 0, *(void **)(actor + 0x84), 1);
        if (effect) {
            *(unsigned int *)(effect + 0x10C) = 0x1040100;
            *(short *)(effect + 0xD4) = -1;
            *(float *)(effect + 0x98) = lbl_801F7E98[0];
            *(float *)(effect + 0x228) = lbl_801F7E9C[0];
        }
        *(float *)(actor + 0xA4) = lbl_801F7EA0[0];
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0x64) += step * lbl_801F7EA4[0];
        fn_800FE808(actor, *(float *)(actor + 0xA8) * step, *(float *)(actor + 0x70));
        *(float *)(actor + 0xA8) -= step * lbl_801F7E94[0];
        if (*(float *)(actor + 0xA8) < lbl_801F7E8C[0])
            *(float *)(actor + 0xA8) = lbl_801F7E8C[0];
        *(float *)(actor + 0xA4) = fn_800E9F74(*(float *)(actor + 0xA4) - step, 2);
        if (*(float *)(actor + 0xA4) <= lbl_801F7E8C[0]) {
            effect = fn_800C503C(0x203, 0, *(void **)(actor + 0x84), 1);
            if (effect) {
                *(unsigned int *)(effect + 0x10C) = 0x1040100;
                *(short *)(effect + 0xD4) = -1;
                *(float *)(effect + 0x98) = lbl_801F7E98[0];
                *(float *)(effect + 0xC4) = lbl_801F7EA8[0];
            }
            actor[0x92]++;
        }
        fn_800DD9A0(actor, lbl_80214F0C);
        break;
    case 4:
        fn_800E348C(actor, 10, 0, 0x11, 1);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        *(unsigned int *)(actor + 0x8C) |= 0x8000;
        actor[0x92]++;
        /* fall through */
    case 5:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            *(unsigned int *)(actor + 0x7A8) &= ~0x10u;
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
    fn_80023370(actor, 1);
}
