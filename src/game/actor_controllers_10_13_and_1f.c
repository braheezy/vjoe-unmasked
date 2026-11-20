#include "include_asm.h"

void fn_80053160(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021773C[])(void *);
    extern unsigned char lbl_802177A0[];
    extern const float lbl_801FA6B8[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;

    *(float *)(bytes + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0) {
        if ((*(unsigned int *)(bytes + 0x90) & 0xFFFF0000u) != 0x01040000u)
            *(unsigned int *)(bytes + 0x7A8) &= ~0x40u;
        if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x2D4) &&
            (!(*(unsigned int *)(bytes + 0x7A8) & 0x40u) ||
             (*(unsigned int *)(bytes + 0x2FC) & 0xFF000000u) != 0x7F000000u) &&
            (*(unsigned int *)(bytes + 0x90) & 0xFFFF0000u) != 0x01050000u &&
            (*(unsigned int *)(bytes + 0x90) & 0xFF00FF00u) != 0x03000000u) {
            *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2D4);
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2D4);
            *(int *)(bytes + 0x7E8) = 0;
            *(float *)(bytes + 0x7EC) = lbl_801FA6B8[0];
            *(float *)(bytes + 0x7F0) = lbl_801FA6B8[0];
            bytes[0x7E7] = 0;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u))
            lbl_8021773C[bytes[0x90]](actor);
        else
            bytes[0x830] = 0;
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000u) &&
            (*(unsigned int *)(bytes + 0x7A8) & 1u))
            *(float *)(bytes + 0x60) = lbl_801FA6B8[0];
    } else if (bytes[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(bytes + 0x7A8) & 0x10u))
            fn_800DD9A0(actor, lbl_802177A0);
        fn_800DD4C4(actor);
    }
}

void fn_80053304(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern float func_801B5C1C(float);
    extern const float lbl_801FA6BC[], lbl_801FA6C0[], lbl_801FA6C4[], lbl_801FA6C8[];
    extern const float lbl_801FA6CC[], lbl_801FA6D0[], lbl_801FA6D4[], lbl_801FA6D8[];
    unsigned char *bytes = actor;
    unsigned char *state = bytes + 0x5E8;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *linked;

    if (*(short *)(state + 0x102) == 0) {
        if ((*(unsigned int *)(bytes + 0x7A8) & 0x2000) &&
            *(float *)(bytes + 0xB0) <= lbl_801FA6BC[0]) {
            *(unsigned int *)(bytes + 0x8C) |= 0x10;
            if (bytes[0x275] > 60) {
                bytes[0x275] -= 6;
                if (bytes[0x275] < 60)
                    bytes[0x275] = 60;
            }
            if (bytes[0x276] > 60) {
                bytes[0x276] -= 6;
                if (bytes[0x276] < 60)
                    bytes[0x276] = 60;
            }
            *(float *)(bytes + 0xAC) += step * lbl_801FA6C0[0];
            while (*(float *)(bytes + 0xAC) >= lbl_801FA6C4[0])
                *(float *)(bytes + 0xAC) -= lbl_801FA6C8[0];
            while (*(float *)(bytes + 0xAC) <= lbl_801FA6CC[0])
                *(float *)(bytes + 0xAC) += lbl_801FA6C8[0];
            *(float *)(bytes + 0x78) = func_801B5C1C(*(float *)(bytes + 0xAC)) * lbl_801FA6D0[0] * step + lbl_801FA6D4[0];
            *(float *)(bytes + 0x7C) = func_801B5C1C(*(float *)(bytes + 0xAC)) * lbl_801FA6D8[0] * step + lbl_801FA6D4[0];
            *(float *)(bytes + 0x80) = func_801B5C1C(*(float *)(bytes + 0xAC)) * lbl_801FA6D0[0] * step + lbl_801FA6D4[0];
        }
    } else {
        linked = *(unsigned char **)(state + 0xC0);
        if (bytes[0x95] == 1) {
            if (*(unsigned int *)(linked + 0x38) & 0x200)
                fn_800A270C(actor, 5);
            else
                fn_800A270C(actor, 10);
            *(unsigned short *)(lbl_803381B0 + 0x5246E) += *(unsigned short *)(bytes + 0xFAC);
        } else if ((unsigned char)(bytes[0x95] - 3) > 4) {
            if (*(short *)(state + 0x100) != 0)
                fn_800FE8C0(actor, 3, 0);
            else if (*(unsigned int *)(bytes + 0x7A8) & 0x2000)
                fn_800FE8C0(actor, 3, 2);
            else if (*(unsigned int *)(linked + 0x38) & 0x40)
                fn_800FE8C0(actor, 2, 6);
            else if (*(unsigned int *)(linked + 0x38) & 0x10)
                fn_800FE8C0(actor, 2, 5);
            else
                fn_800FE8C0(actor, 2, 4);
        }
    }
}

void fn_800535A8(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_802177D8[];
    extern const float lbl_801FA6DC[], lbl_801FA6E0[], lbl_801FA6E4[];
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) &= ~0x700u;
    *(unsigned int *)(bytes + 0x8C) &= ~0x8000u;
    *(float *)(bytes + 0x2E8) = lbl_801FA6DC[0];
    *(short *)(bytes + 0xFAC) = 0;
    *(short *)(bytes + 0x832) = 10;
    fn_800DD9A0(actor, lbl_802177D8);
    fn_800E348C(bytes, 1, 0, 0x80000401u, 0);
    *(float *)(bytes + 0x70) = lbl_801FA6E0[0];
    *(float *)(bytes + 0x80) = *(float *)(bytes + 0x7C) = *(float *)(bytes + 0x78) = lbl_801FA6E4[0];
    if (bytes[0x95] == 1) {
        *(unsigned int *)(bytes + 0x8C) &= ~0x1000u;
        fn_800FE8C0(actor, 1, 2);
    } else if (bytes[0x95] == 2) {
        *(unsigned int *)(bytes + 0x8C) |= 0x10000000u;
        *(unsigned int *)(bytes + 0x7A8) = (*(unsigned int *)(bytes + 0x7A8) & ~1u) | 0x10;
        fn_800FE8C0(actor, 1, 6);
    } else if ((unsigned char)(bytes[0x95] - 3) <= 4) {
        *(unsigned int *)(bytes + 0x8C) &= ~0x1000u;
        fn_800FE8C0(actor, 1, 7);
    } else {
        fn_800FE8C0(actor, 1, 0);
    }
}

extern void (*lbl_80217758[8])(void *actor);

void fn_800536E0(void *actor)
{
    lbl_80217758[((unsigned char *)actor)[0x91]](actor);
}

void fn_80053718(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern unsigned int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_8019D610(void *, int);
    extern float fn_800E90A4(float *, float *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FA6F0[], lbl_801FA6F4[], lbl_801FA6F8[];
    extern const float lbl_801FA6FC[], lbl_801FA700[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned char *node;
    float position[3];

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 0, 0, 0, 6);
        *(float *)(bytes + 0xA4) = (int)(*(unsigned short *)(bytes + 0x98) * 300 + (fn_8019D630() & 63));
        ++bytes[0x92];
    case 1:
        *(float *)(bytes + 0xA4) -= step;
        if (*(float *)(bytes + 0xA4) <= lbl_801FA6F0[0]) {
            fn_80129E1C(actor, 0, 0);
            *(float *)(bytes + 0xA4) = (int)(*(unsigned short *)(bytes + 0x98) * 300 + (fn_8019D630() & 63));
        }
        node = fn_8019D610(*(void **)(target + 0x84), 1);
        position[0] = *(float *)(node + 0x60) + *(float *)(target + 0x60);
        position[1] = *(float *)(node + 0x64) + *(float *)(target + 0x64);
        position[2] = *(float *)(node + 0x68) + *(float *)(target + 0x68);
        if (fn_800E90A4((float *)(bytes + 0x60), position) <= lbl_801FA6F4[0]) {
            *(float *)(bytes + 0x7EC) = lbl_801FA6F8[0];
            ++bytes[0x92];
        }
        break;
    case 2:
        *(float *)(bytes + 0x7EC) -= step * lbl_801FA6FC[0];
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * step;
        if (*(float *)(bytes + 0x7EC) < lbl_801FA700[0]) {
            fn_800E348C(bytes, 2, 0, 0, 16);
            ++bytes[0x92];
        }
        break;
    case 3:
        *(float *)(bytes + 0x7EC) -= step * lbl_801FA6FC[0];
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * step;
        if (fn_800E36CC(bytes))
            fn_800FE8C0(actor, 1, 1);
        return;
    }
    fn_800E36CC(bytes);
}

void fn_80053980(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern float fn_800E93E8(float, float, float);
    extern float func_801B5C1C(float);
    extern void fn_800FE808(void *, float, float);
    extern unsigned int fn_8019D630(void);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern const float lbl_801FA704[], lbl_801FA710[], lbl_801FA714[], lbl_801FA718[];
    extern const float lbl_801FA71C[], lbl_801FA720[], lbl_801FA724[], lbl_801FA728[];
    extern const float lbl_801FA72C[], lbl_801FA730[], lbl_801FA734[], lbl_801FA738[], lbl_801FA73C[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 1, 0, 0x80000011u, 3);
        if (*(unsigned short *)(bytes + 0x98) & 1) {
            *(float *)(bytes + 0x7C0) = *(float *)(target + 0x68) - lbl_801FA704[0] + *(unsigned short *)(bytes + 0x98) * 10;
            *(float *)(bytes + 0x2EC) = lbl_801FA710[0];
            *(float *)(bytes + 0x70) = lbl_801FA710[0];
        } else {
            *(float *)(bytes + 0x7C0) = *(float *)(target + 0x68) + lbl_801FA704[0] - *(unsigned short *)(bytes + 0x98) * 10;
            *(float *)(bytes + 0x2EC) = lbl_801FA714[0];
            *(float *)(bytes + 0x70) = lbl_801FA714[0];
        }
        *(float *)(bytes + 0x7B0) = *(unsigned short *)(bytes + 0x98) * 3 + lbl_801FA718[0];
        if (bytes[0x95] == 1) {
            *(float *)(bytes + 0xA4) = ((*(unsigned short *)(bytes + 0x98) & 15) * 6 + 180);
            *(float *)(bytes + 0xA4) *= lbl_801FA71C[0];
        }
        else
            *(float *)(bytes + 0xA4) = 180 - *(unsigned short *)(bytes + 0x98) * 7;
        if (bytes[0x93])
            *(float *)(bytes + 0xA4) *= lbl_801FA71C[0];
        bytes[0x92] = 2;
        *(float *)(bytes + 0xA8) = lbl_801FA714[0];
        break;
    case 1:
        if (*(float *)(target + 0x68) >= *(float *)(bytes + 0x68)) {
            *(float *)(bytes + 0x7C0) = *(float *)(target + 0x68) + lbl_801FA704[0] + *(unsigned short *)(bytes + 0x98) * 3;
            *(float *)(bytes + 0x2EC) = lbl_801FA714[0];
        } else {
            *(float *)(bytes + 0x7C0) = *(float *)(target + 0x68) - lbl_801FA704[0] - *(unsigned short *)(bytes + 0x98) * 3;
            *(float *)(bytes + 0x2EC) = lbl_801FA710[0];
        }
        ++bytes[0x92];
    case 2:
        *(float *)(bytes + 0x7BC) = *(float *)(target + 0x64) + lbl_801FA720[0] + *(unsigned short *)(bytes + 0x98) * 2;
        if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x7BC)) {
            *(float *)(bytes + 0x64) += step * lbl_801FA724[0];
            if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x7BC)) {
                *(float *)(bytes + 0x64) = *(float *)(bytes + 0x7BC);
                ++bytes[0x92];
            }
        } else if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x7BC)) {
            *(float *)(bytes + 0x64) -= step + step;
            if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x7BC)) {
                *(float *)(bytes + 0x64) = *(float *)(bytes + 0x7BC);
                ++bytes[0x92];
            }
        }
    case 3:
        *(float *)(bytes + 0x70) += fn_800E93E8(*(float *)(bytes + 0x70), *(float *)(bytes + 0x2EC), step * lbl_801FA728[0]);
        while (*(float *)(bytes + 0x70) >= lbl_801FA710[0])
            *(float *)(bytes + 0x70) -= lbl_801FA72C[0];
        while (*(float *)(bytes + 0x70) <= lbl_801FA730[0])
            *(float *)(bytes + 0x70) += lbl_801FA72C[0];
        if (*(float *)(bytes + 0x2EC) >= lbl_801FA718[0]) {
            if (*(float *)(bytes + 0x7C0) > *(float *)(bytes + 0x68))
                bytes[0x92] = 1;
        } else {
            if (*(float *)(bytes + 0x7C0) < *(float *)(bytes + 0x68))
                bytes[0x92] = 1;
        }
        *(float *)(bytes + 0x64) += func_801B5C1C(*(float *)(bytes + 0x7B0)) * lbl_801FA724[0] * step;
        *(float *)(bytes + 0x7B0) += step * lbl_801FA734[0];
        fn_800FE808(actor, step * lbl_801FA738[0], *(float *)(bytes + 0x70));
        *(float *)(bytes + 0xA4) -= step;
        if (*(float *)(bytes + 0xA4) <= lbl_801FA714[0]) {
            if (fn_8019D630() & 1) {
                if (bytes[0x95] == 1 && *(unsigned short *)(lbl_803381B0 + 0x52470) != 0) {
                    --*(unsigned short *)(lbl_803381B0 + 0x52470);
                    fn_800FE8C0(actor, 1, 4);
                } else {
                    fn_800FE8C0(actor, 1, 4);
                }
            } else {
                *(float *)(bytes + 0xA4) = 180 - *(unsigned short *)(bytes + 0x98) * 3;
            }
        } else if (*(unsigned int *)(bytes + 0x174) & 0x20) {
            if (*(float *)(bytes + 0xA8) <= lbl_801FA714[0]) {
                if (*(float *)(bytes + 0x2EC) >= lbl_801FA718[0])
                    *(float *)(bytes + 0x2EC) = lbl_801FA714[0];
                else
                    *(float *)(bytes + 0x2EC) = lbl_801FA710[0];
                bytes[0x92] = 2;
                *(float *)(bytes + 0xA8) = lbl_801FA73C[0];
            }
        } else {
            *(float *)(bytes + 0xA8) -= step;
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x40000000u) && bytes[0x95] == 1)
            fn_800FE8C0(actor, 1, 3);
        break;
    }
    if (fn_800E36CC(bytes))
        fn_80129E1C(actor, 1, 0);
}

void fn_80053F88(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern float fn_8019D6A4(void);
    extern float fn_8019D704(void);
    extern float func_801B5C1C(float);
    extern const float lbl_801FA740[], lbl_801FA744[], lbl_801FA748[], lbl_801FA74C[], lbl_801FA750[];
    extern const float lbl_801FA760[], lbl_801FA764[], lbl_801FA768[], lbl_801FA76C[], lbl_801FA770[], lbl_801FA774[], lbl_801FA778[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 1, *(unsigned short *)(bytes + 0x98) & 15, 5, 0);
        bytes[0x830] = 0;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10;
        *(float *)(bytes + 0x7B0) = fn_8019D6A4() * lbl_801FA740[0];
        if ((*(float *)(bytes + 0x7B0) < lbl_801FA744[0] ? -*(float *)(bytes + 0x7B0) : *(float *)(bytes + 0x7B0)) < lbl_801FA748[0])
            *(float *)(bytes + 0x7B0) *= lbl_801FA748[0];
        *(float *)(bytes + 0x7B4) = fn_8019D704() * lbl_801FA74C[0];
        if ((*(float *)(bytes + 0x7B4) < lbl_801FA744[0] ? -*(float *)(bytes + 0x7B4) : *(float *)(bytes + 0x7B4)) < lbl_801FA750[0])
            *(float *)(bytes + 0x7B4) *= lbl_801FA750[0];
        *(float *)(bytes + 0x7C8) = *(unsigned short *)(bytes + 0x98) * 3 + lbl_801FA760[0];
        *(float *)(bytes + 0xA4) = lbl_801FA764[0];
        ++bytes[0x92];
    case 1:
        if (fn_800E36CC(bytes))
            fn_80129E1C(actor, 1, 0);
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7B0);
        *(float *)(bytes + 0x64) += func_801B5C1C(*(float *)(bytes + 0x7C8)) * lbl_801FA768[0] * step;
        *(float *)(bytes + 0x7C8) += step * lbl_801FA76C[0];
        if (*(float *)(bytes + 0x7B4) > lbl_801FA770[0])
            *(float *)(bytes + 0x7B4) = lbl_801FA770[0];
        *(float *)(bytes + 0x68) += *(float *)(bytes + 0x7B4);
        if (*(float *)(bytes + 0x7B0) > lbl_801FA744[0]) {
            *(float *)(bytes + 0x7B0) -= step;
            if (*(float *)(bytes + 0x7B0) < lbl_801FA774[0])
                *(float *)(bytes + 0x7B0) = lbl_801FA774[0];
        } else {
            *(float *)(bytes + 0x7B0) += step;
            if (*(float *)(bytes + 0x7B0) > lbl_801FA778[0])
                *(float *)(bytes + 0x7B0) = lbl_801FA778[0];
        }
        if (*(float *)(bytes + 0x7B4) > lbl_801FA744[0]) {
            *(float *)(bytes + 0x7B4) -= step;
            if (*(float *)(bytes + 0x7B4) < lbl_801FA774[0])
                *(float *)(bytes + 0x7B4) = lbl_801FA770[0];
        } else {
            *(float *)(bytes + 0x7B4) += step;
            if (*(float *)(bytes + 0x7B4) > lbl_801FA778[0])
                *(float *)(bytes + 0x7B4) = lbl_801FA778[0];
        }
        *(float *)(bytes + 0xA4) -= step;
        if (*(float *)(bytes + 0xA4) <= lbl_801FA744[0]) {
            *(unsigned int *)(bytes + 0x7A8) &= ~0x10u;
            fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_8005428C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern float func_801B5C1C(float);
    extern const float lbl_801FA788[], lbl_801FA78C[], lbl_801FA790[], lbl_801FA794[];
    extern const float lbl_801FA798[], lbl_801FA79C[], lbl_801FA7A0[], lbl_801FA7A4[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 1, *(unsigned short *)(bytes + 0x98), 17, 6);
        bytes[0x830] = 255;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10;
        *(float *)(bytes + 0xA4) = 25 - (*(unsigned short *)(bytes + 0x98) & 7);
        *(float *)(bytes + 0x7AC) = *(float *)(target + 0x28CC);
        *(float *)(bytes + 0x7B0) = *(float *)(target + 0x28D0);
        *(float *)(bytes + 0x7B4) = *(float *)(target + 0x28D4);
        *(float *)(bytes + 0x7BC) = (*(float *)(target + 0x28D0) - *(float *)(bytes + 0x64)) / *(float *)(bytes + 0xA4);
        *(float *)(bytes + 0x7C0) = (*(float *)(target + 0x28D4) - *(float *)(bytes + 0x68)) / *(float *)(bytes + 0xA4);
        *(float *)(bytes + 0x7B8) = (*(float *)(target + 0x28CC) - *(float *)(bytes + 0x60)) / *(float *)(bytes + 0xA4);
        *(float *)(bytes + 0x7C8) = *(unsigned short *)(bytes + 0x98) * 3 + lbl_801FA788[0];
        ++bytes[0x92];
    case 1:
        *(float *)(bytes + 0x70) += fn_800E9358(bytes + 0x60, bytes + 0x7AC, *(float *)(bytes + 0x70), step * lbl_801FA78C[0]);
        while (*(float *)(bytes + 0x70) >= lbl_801FA790[0])
            *(float *)(bytes + 0x70) -= lbl_801FA794[0];
        while (*(float *)(bytes + 0x70) <= lbl_801FA798[0])
            *(float *)(bytes + 0x70) += lbl_801FA794[0];
        *(float *)(bytes + 0xA4) -= step;
        if (*(float *)(bytes + 0xA4) <= lbl_801FA79C[0]) {
            fn_800FE8C0(actor, 3, 1);
        } else {
            *(float *)(bytes + 0x60) += *(float *)(bytes + 0x7B8) * step;
            *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7BC) * step;
            *(float *)(bytes + 0x68) += *(float *)(bytes + 0x7C0) * step;
            *(float *)(bytes + 0x64) += func_801B5C1C(*(float *)(bytes + 0x7C8)) * lbl_801FA7A0[0] * step;
            *(float *)(bytes + 0x7C8) += step * lbl_801FA7A4[0];
        }
        break;
    }
    if (fn_800E36CC(bytes))
        fn_80129E1C(actor, 1, 0);
}

void fn_80054530(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_80217810[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_8019D768(float *, float *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern void *fn_800DD9A0(void *, void *);
    extern const float lbl_801FA7A8[], lbl_801FA7AC[], lbl_801FA7B0[], lbl_801FA7B4[];
    extern const float lbl_801FA7B8[], lbl_801FA7C0[], lbl_801FA7C4[];
    extern const float lbl_801FA7C8[], lbl_801FA7CC[], lbl_801FA7D0[], lbl_801FA7D4[];
    extern const float lbl_801FA7D8[], lbl_801FA7DC[], lbl_801FA7E0[], lbl_801FA7E4[];
    extern const float lbl_801FA7F0[], lbl_801FA7F4[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    Vector position, copy;

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 1, 0, 5, 2);
        *(float *)(bytes + 0xA4) = lbl_801FA7A8[0];
        fn_80129E1C(actor, 0, 0);
        bytes[0x797] = 0;
        ++bytes[0x92];
    case 1:
        *(float *)(bytes + 0x70) += fn_800E9358(bytes + 0x60, target + 0x60, *(float *)(bytes + 0x70), step * lbl_801FA7AC[0]);
        while (*(float *)(bytes + 0x70) >= lbl_801FA7B0[0])
            *(float *)(bytes + 0x70) -= lbl_801FA7B4[0];
        while (*(float *)(bytes + 0x70) <= lbl_801FA7B8[0])
            *(float *)(bytes + 0x70) += lbl_801FA7B4[0];
        *(float *)(bytes + 0xA4) -= step;
        if (*(float *)(bytes + 0xA4) <= 0.0f) {
            ++bytes[0x92];
        } else {
            copy = *(Vector *)(bytes + 0x19C);
            fn_8019D768((float *)&copy, (float *)&position);
            if (position.x > lbl_801FA7C0[0] || position.x < 0.0f ||
                position.y > lbl_801FA7C4[0] || position.y < 0.0f)
                fn_800FE8D8(actor, 1, 1, 0, 3);
        }
        break;
    case 2:
        if (*(float *)(bytes + 0x70) < lbl_801FA7C8[0])
            *(float *)(bytes + 0x70) = 0.0f;
        else
            *(float *)(bytes + 0x70) = lbl_801FA7B0[0];
        *(float *)(bytes + 0x7B0) = (*(float *)(target + 0x64) - *(float *)(bytes + 0x64)) / lbl_801FA7CC[0];
        if ((*(float *)(bytes + 0x7B0) < 0.0f ? -*(float *)(bytes + 0x7B0) : *(float *)(bytes + 0x7B0)) < lbl_801FA7D0[0])
            *(float *)(bytes + 0x7B0) += *(float *)(bytes + 0x7B0);
        *(float *)(bytes + 0x7B4) = (*(float *)(target + 0x68) - *(float *)(bytes + 0x68)) / lbl_801FA7CC[0];
        *(float *)(bytes + 0x7B4) = *(float *)(bytes + 0x7B4) < 0.0f ? -*(float *)(bytes + 0x7B4) : *(float *)(bytes + 0x7B4);
        if (*(float *)(bytes + 0x7B4) < lbl_801FA7D4[0])
            *(float *)(bytes + 0x7B4) = lbl_801FA7D4[0];
        bytes[0x796] = 0;
        *(float *)(bytes + 0xA8) = 0.0f;
        if (*(float *)(bytes + 0x7B0) <= 0.0f)
            fn_800E348C(bytes, 3, 0, 0, 2);
        *(unsigned int *)(bytes + 0x7A8) |= 0x40;
        ++bytes[0x92];
    case 3:
        if (bytes[0x796] && !bytes[0x797]) {
            fn_800FE8C0(actor, 1, 5);
        } else if (bytes[0x92] == 4) {
            *(float *)(bytes + 0x7B0) = 0.0f;
        } else {
            *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7B0) * step;
            fn_800FE808(actor, *(float *)(bytes + 0x7B4) * step, *(float *)(bytes + 0x70));
            *(float *)(bytes + 0xA8) += step;
            if (*(float *)(bytes + 0xA8) >= lbl_801FA7D8[0])
                bytes[0x92] = 4;
            if (*(float *)(target + 0x64) + lbl_801FA7DC[0] > *(float *)(bytes + 0x64))
                bytes[0x92] = 4;
            if ((*(float *)(bytes + 0x7B0) < 0.0f ? -*(float *)(bytes + 0x7B0) : *(float *)(bytes + 0x7B0)) < lbl_801FA7E0[0])
                bytes[0x92] = 4;
            if (*(float *)(bytes + 0x7B4) < lbl_801FA7D0[0] &&
                (*(float *)(bytes + 0x7B0) < 0.0f ? -*(float *)(bytes + 0x7B0) : *(float *)(bytes + 0x7B0)) < lbl_801FA7E4[0])
                bytes[0x92] = 4;
            fn_800DD9A0(actor, lbl_80217810);
        }
        break;
    case 4:
        if (bytes[0x796] && !bytes[0x797]) {
            fn_800FE8C0(actor, 1, 5);
        } else if (*(float *)(bytes + 0x7BC) < *(float *)(bytes + 0x64)) {
            fn_800E348C(bytes, 1, *(unsigned short *)(bytes + 0x98), 1, 10);
            ++bytes[0x92];
        } else {
            *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7B0) * step;
            *(float *)(bytes + 0x7B0) += (int)((*(unsigned short *)(bytes + 0x98) & 1) + 2) * step;
            if (*(float *)(bytes + 0x7B0) >= lbl_801FA7CC[0])
                *(float *)(bytes + 0x7B0) = lbl_801FA7CC[0];
            *(float *)(bytes + 0x7B4) = (int)(*(unsigned short *)(bytes + 0x98) & 3) + lbl_801FA7F0[0];
            fn_800FE808(actor, *(float *)(bytes + 0x7B4) * step, *(float *)(bytes + 0x70));
            *(float *)(bytes + 0x7BC) = *(float *)(target + 0x64) + lbl_801FA7F4[0];
            fn_800DD9A0(actor, lbl_80217810);
        }
        break;
    case 5:
        *(float *)(bytes + 0x7B0) -= step + step;
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7B0) * step;
        if (*(float *)(bytes + 0x7B0) <= lbl_801FA7D0[0])
            ++bytes[0x92];
        break;
    case 6:
        *(float *)(bytes + 0x7B0) -= step + step;
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7B0) * step;
        if (*(float *)(bytes + 0x7B0) <= 0.0f)
            fn_800FE8C0(actor, 1, 1);
        break;
    }
    fn_800E36CC(bytes);
    if ((*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x40000000u) && bytes[0x95] == 1)
        fn_800FE8C0(actor, 1, 3);
}

void fn_80054B8C(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_80217848[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern unsigned int fn_8019D630(void);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern float func_801B5D1C(float);
    extern float func_801B5C1C(float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FA7F8[], lbl_801FA7FC[], lbl_801FA800[], lbl_801FA804[];
    extern const float lbl_801FA808[], lbl_801FA80C[], lbl_801FA810[], lbl_801FA814[];
    extern const float lbl_801FA818[], lbl_801FA81C[], lbl_801FA820[], lbl_801FA824[];
    extern const float lbl_801FA830[], lbl_801FA834[], lbl_801FA838[], lbl_801FA83C[];
    extern const float lbl_801FA840[], lbl_801FA844[], lbl_801FA848[], lbl_801FA84C[];
    extern const float lbl_801FA850[], lbl_801FA854[], lbl_801FA858[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    float matrix[12];
    Vector rotation;
    unsigned char *effect;

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 1, 0, 5, 2);
        *(float *)(bytes + 0x60) -= *(float *)(target + 0x60);
        *(float *)(bytes + 0x64) -= *(float *)(target + 0x64);
        *(float *)(bytes + 0x68) -= *(float *)(target + 0x68);
        rotation = *(Vector *)(target + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(bytes + 0x60), (float *)(bytes + 0x60));
        switch (target[0x28A6]) {
        case 0:
            *(float *)(bytes + 0x7AC) = lbl_801FA7F8[0];
            *(float *)(bytes + 0x7B0) = lbl_801FA7FC[0];
            *(float *)(bytes + 0x7B4) = lbl_801FA800[0];
            *(float *)(bytes + 0x2EC) = lbl_801FA804[0];
            break;
        case 1:
            *(float *)(bytes + 0x7AC) = lbl_801FA7F8[0];
            *(float *)(bytes + 0x7B0) = lbl_801FA808[0];
            *(float *)(bytes + 0x7B4) = lbl_801FA80C[0];
            *(float *)(bytes + 0x2EC) = lbl_801FA810[0];
            break;
        case 2:
            *(float *)(bytes + 0x7AC) = lbl_801FA7F8[0];
            *(float *)(bytes + 0x7B0) = lbl_801FA814[0];
            *(float *)(bytes + 0x7B4) = lbl_801FA818[0];
            *(float *)(bytes + 0x2EC) = lbl_801FA810[0];
            break;
        case 3:
            *(float *)(bytes + 0x7AC) = lbl_801FA7F8[0];
            *(float *)(bytes + 0x7B0) = lbl_801FA81C[0];
            *(float *)(bytes + 0x7B4) = lbl_801FA820[0];
            *(float *)(bytes + 0x2EC) = lbl_801FA804[0];
            break;
        case 4:
            *(float *)(bytes + 0x7AC) = lbl_801FA7F8[0];
            *(float *)(bytes + 0x7B0) = lbl_801FA824[0];
            *(float *)(bytes + 0x7B4) = lbl_801FA7F8[0];
            *(float *)(bytes + 0x2EC) = lbl_801FA810[0];
            break;
        default:
            *(float *)(bytes + 0x7AC) = lbl_801FA7F8[0];
            *(float *)(bytes + 0x7B0) = (int)(target[0x28A6] & 7) * lbl_801FA814[0] + lbl_801FA814[0];
            *(float *)(bytes + 0x7B4) = (int)(fn_8019D630() & 3) * lbl_801FA814[0] + lbl_801FA818[0];
            *(float *)(bytes + 0x2EC) = lbl_801FA804[0];
            break;
        }
        fn_800EA618(bytes + 0x250, target, -1);
        *(unsigned int *)(bytes + 0x8C) &= ~0x40000u;
        *(unsigned int *)(bytes + 0x7A8) |= 0x2000;
        *(float *)(bytes + 0x80) = *(float *)(bytes + 0x7C) = *(float *)(bytes + 0x78) = lbl_801FA830[0];
        *(float *)(bytes + 0xB0) = lbl_801FA834[0];
        ++target[0x28A6];
        effect = fn_800C503C(0x122, 4, *(void **)(bytes + 0x84), 0);
        *(void **)(bytes + 0x8B4) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(bytes + 0x80) * lbl_801FA838[0];
        effect = fn_800C503C(0x103, 0, *(void **)(bytes + 0x84), 0);
        if (effect) {
            *(unsigned int *)(effect + 0x10C) = 0x01040100;
            *(float *)(effect + 0x98) = *(float *)(bytes + 0x80) + *(float *)(bytes + 0x80);
            *(unsigned short *)(effect + 0xD4) = 0xFFFF;
        }
        *(unsigned int *)(bytes + 0x7A8) &= ~1u;
        *(float *)(bytes + 0xA4) = lbl_801FA810[0];
        *(float *)(bytes + 0x7B8) = lbl_801FA810[0];
        *(float *)(bytes + 0x7C0) = lbl_801FA83C[0];
        ++bytes[0x92];
    case 1:
        fn_800E36CC(bytes);
        *(float *)(bytes + 0x70) += fn_800E93E8(*(float *)(bytes + 0x70), *(float *)(bytes + 0x2EC), step * lbl_801FA840[0]);
        while (*(float *)(bytes + 0x70) >= lbl_801FA804[0])
            *(float *)(bytes + 0x70) -= lbl_801FA844[0];
        while (*(float *)(bytes + 0x70) <= lbl_801FA848[0])
            *(float *)(bytes + 0x70) += lbl_801FA844[0];
        *(float *)(bytes + 0x60) += (*(float *)(bytes + 0x7AC) - *(float *)(bytes + 0x60)) / lbl_801FA814[0];
        *(float *)(bytes + 0x64) += (*(float *)(bytes + 0x7B0) - *(float *)(bytes + 0x64)) / lbl_801FA814[0];
        *(float *)(bytes + 0x68) += (*(float *)(bytes + 0x7B4) - *(float *)(bytes + 0x68)) / lbl_801FA814[0];
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) > lbl_801FA814[0]) {
            *(float *)(bytes + 0x60) = *(float *)(bytes + 0x7AC);
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x7B0);
            *(float *)(bytes + 0x68) = *(float *)(bytes + 0x7B4);
            ++bytes[0x92];
        }
        break;
    case 2:
        fn_800E36CC(bytes);
        *(float *)(bytes + 0x70) += fn_800E93E8(*(float *)(bytes + 0x70), *(float *)(bytes + 0x2EC), step * lbl_801FA840[0]);
        while (*(float *)(bytes + 0x70) >= lbl_801FA804[0])
            *(float *)(bytes + 0x70) -= lbl_801FA844[0];
        while (*(float *)(bytes + 0x70) <= lbl_801FA848[0])
            *(float *)(bytes + 0x70) += lbl_801FA844[0];
        while (*(float *)(bytes + 0x7C0) >= lbl_801FA804[0])
            *(float *)(bytes + 0x7C0) -= lbl_801FA844[0];
        while (*(float *)(bytes + 0x7C0) <= lbl_801FA848[0])
            *(float *)(bytes + 0x7C0) += lbl_801FA844[0];
        *(float *)(bytes + 0x7C0) -= step * lbl_801FA84C[0];
        *(float *)(bytes + 0x68) += (func_801B5D1C(*(float *)(bytes + 0x7C0)) * 2.0f) * step;
        while (*(float *)(bytes + 0x7BC) >= lbl_801FA804[0])
            *(float *)(bytes + 0x7BC) -= lbl_801FA844[0];
        while (*(float *)(bytes + 0x7BC) <= lbl_801FA848[0])
            *(float *)(bytes + 0x7BC) += lbl_801FA844[0];
        *(float *)(bytes + 0x64) += func_801B5C1C(*(float *)(bytes + 0x7BC)) * step;
        *(float *)(bytes + 0x7BC) += step * lbl_801FA850[0];
        *(float *)(bytes + 0xB0) -= step;
        if (*(float *)(bytes + 0xB0) <= lbl_801FA810[0]) {
            if (fn_8019D630() & 1)
                *(float *)(bytes + 0x828) = lbl_801FA854[0];
            else
                *(float *)(bytes + 0x828) = lbl_801FA858[0];
            fn_800DD9A0(actor, lbl_80217848);
            fn_800FE8C0(actor, 3, 0);
        } else if (*(short *)(target + 0x10E0) <= 0 ||
                   (*(unsigned int *)(target + 0x90) & 0xFFFF0000) == 0x02020000 ||
                   (*(unsigned int *)(target + 0x90) & 0xFFFF0000) == 0x02000000) {
            fn_800FE8D8(actor, 3, 2, 0, 1);
        } else if ((*(unsigned int *)(target + 0x90) & 0xFFFF0000) == 0x01150000) {
            fn_800FE8D8(actor, 3, 2, 0, 1);
        }
        break;
    }
}

void fn_800552DC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FA85C[], lbl_801FA860[], lbl_801FA864[], lbl_801FA868[];
    extern const float lbl_801FA86C[], lbl_801FA870[], lbl_801FA874[], lbl_801FA878[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float delta;

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 1, 0, 5, 2);
        fn_80129E1C(actor, 0, 0);
        if (*(float *)(bytes + 0x60) < lbl_801FA85C[0]) {
            bytes[0x92] = 1;
            *(float *)(bytes + 0x70) = lbl_801FA860[0];
        } else if (*(float *)(bytes + 0x60) > lbl_801FA85C[0]) {
            bytes[0x92] = 2;
            *(float *)(bytes + 0x70) = lbl_801FA864[0];
        } else {
            bytes[0x92] = 3;
        }
        if (*(unsigned short *)(bytes + 0x98) & 1)
            *(float *)(bytes + 0x2EC) = lbl_801FA868[0];
        else
            *(float *)(bytes + 0x2EC) = lbl_801FA85C[0];
    case 1:
    case 2:
        fn_800E36CC(bytes);
        fn_800FE808(actor, step * lbl_801FA86C[0], *(float *)(bytes + 0x70));
        if (bytes[0x92] == 1 && *(float *)(bytes + 0x60) >= lbl_801FA85C[0])
            bytes[0x92] = 3;
        if (bytes[0x92] == 2 && *(float *)(bytes + 0x60) <= lbl_801FA85C[0])
            bytes[0x92] = 3;
        break;
    case 3:
        delta = fn_800E93E8(*(float *)(bytes + 0x70), *(float *)(bytes + 0x2EC), step * lbl_801FA870[0]);
        *(float *)(bytes + 0x70) += delta;
        while (*(float *)(bytes + 0x70) >= lbl_801FA868[0])
            *(float *)(bytes + 0x70) -= lbl_801FA874[0];
        while (*(float *)(bytes + 0x70) <= lbl_801FA878[0])
            *(float *)(bytes + 0x70) += lbl_801FA874[0];
        if (delta <= lbl_801FA85C[0]) {
            *(unsigned int *)(bytes + 0x8C) &= ~0x10000000u;
            *(unsigned int *)(bytes + 0x7A8) = (*(unsigned int *)(bytes + 0x7A8) | 1u) & ~0x10u;
            fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_80055528(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void *fn_800DD9A0(void *, void *);
    extern float func_801B5D1C(float);
    extern unsigned char lbl_80217880[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int i, j;

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 1, 0, 17, 3);
        *(float *)(bytes + 0xA8) = 3.0f;
        for (i = 0; i < bytes[0x95] - 3; ++i) {
            fn_800E36CC(bytes);
            fn_800FE808(actor, -*(float *)(bytes + 0xA8) * 22.0f, *(float *)(bytes + 0x70));
            for (j = 0; j < 22; ++j) {
                *(float *)(bytes + 0x7B0) -= 0.06f;
                while (*(float *)(bytes + 0x7B0) >= 3.1415927410125732f)
                    *(float *)(bytes + 0x7B0) -= 6.2831854820251465f;
                while (*(float *)(bytes + 0x7B0) <= -3.1415927410125732f)
                    *(float *)(bytes + 0x7B0) += 6.2831854820251465f;
                *(float *)(bytes + 0x64) -= func_801B5D1C(*(float *)(bytes + 0x7B0)) * 5.1f;
            }
        }
        ++bytes[0x92];
        break;
    case 1:
        fn_800E36CC(bytes);
        fn_800FE808(actor, *(float *)(bytes + 0xA8) * step, *(float *)(bytes + 0x70));
        fn_800DD9A0(actor, lbl_80217880);
        *(float *)(bytes + 0x7B0) += step * 0.06f;
        while (*(float *)(bytes + 0x7B0) >= 3.1415927410125732f)
            *(float *)(bytes + 0x7B0) -= 6.2831854820251465f;
        while (*(float *)(bytes + 0x7B0) <= -3.1415927410125732f)
            *(float *)(bytes + 0x7B0) += 6.2831854820251465f;
        *(float *)(bytes + 0x64) += func_801B5D1C(*(float *)(bytes + 0x7B0)) * 5.1f * step;
        break;
    }
}

extern void (*lbl_80217778[7])(unsigned char *entity);

void fn_800557A8(unsigned char *entity)
{
    lbl_80217778[entity[0x91]](entity);
}

void fn_800557E0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_80056378(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern const float lbl_801FA898[], lbl_801FA89C[], lbl_801FA8A0[], lbl_801FA8A4[], lbl_801FA8A8[];
    extern const float lbl_801FA8AC[], lbl_801FA8B0[], lbl_801FA8B4[], lbl_801FA8B8[], lbl_801FA8BC[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    float vector[3];

    switch (bytes[0x92]) {
    case 0:
        if (*(unsigned int *)(bytes + 0x7A8) & 0x200)
            fn_80056378(actor);
        fn_800E348C(bytes, 4, 0, 5, 2);
        *(unsigned int *)(bytes + 0x8C) &= ~0x8000u;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10;
        bytes[0x830] = 0;
        if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
            *(float *)(bytes + 0x70) = lbl_801FA898[0];
        else
            *(float *)(bytes + 0x70) = lbl_801FA89C[0];
        bytes[0x7E7] = 2;
        *(float *)(bytes + 0x7EC) = lbl_801FA8A0[0];
        *(float *)(bytes + 0x7F0) = lbl_801FA8A4[0];
        *(unsigned int *)(bytes + 0x7E8) = 0x80000100;
        bytes[0x2C0] = 0;
        ++bytes[0x92];
    case 1:
        fn_800E36CC(bytes);
        if (*(float *)(bytes + 0x7EC) > lbl_801FA898[0])
            *(float *)(bytes + 0x7EC) += step * lbl_801FA8A8[0];
        else
            *(float *)(bytes + 0x7EC) += step * lbl_801FA8AC[0];
        *(float *)(bytes + 0x7EC) -= step * lbl_801FA8B0[0];
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * step;
        fn_800FE808(actor, *(float *)(bytes + 0x7F0) * step, *(float *)(bytes + 0x70));
        if (bytes[0x2C0] || (*(unsigned int *)(bytes + 0x174) & 0x20)) {
            fn_800FE8C0(actor, 3, 0);
        } else {
            vector[0] = lbl_801FA898[0];
            vector[1] = lbl_801FA8B4[0];
            vector[2] = lbl_801FA8B8[0];
            fn_800FE970(target, actor, 0, vector, lbl_801FA8BC[0], 0, 10);
        }
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) && bytes[0x7E7] == 0)
            fn_800FE8C0(actor, 3, 0);
        break;
    }
}

void fn_80055A00(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_80056378(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern const float lbl_801FA8C0[], lbl_801FA8C4[], lbl_801FA8C8[], lbl_801FA8CC[], lbl_801FA8D0[];
    extern const float lbl_801FA8D4[], lbl_801FA8D8[], lbl_801FA8DC[], lbl_801FA8E0[], lbl_801FA8E4[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    float vector[3];

    switch (bytes[0x92]) {
    case 0:
        if (*(unsigned int *)(bytes + 0x7A8) & 0x200)
            fn_80056378(actor);
        fn_800E348C(bytes, 4, 0, 5, 2);
        *(unsigned int *)(bytes + 0x8C) &= ~0x8000u;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10;
        bytes[0x830] = 0;
        if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
            *(float *)(bytes + 0x70) = lbl_801FA8C0[0];
        else
            *(float *)(bytes + 0x70) = lbl_801FA8C4[0];
        *(float *)(bytes + 0xA4) = lbl_801FA8C8[0];
        *(float *)(bytes + 0x7B0) = *(float *)(bytes + 0x64);
        *(float *)(bytes + 0x7BC) = lbl_801FA8C0[0];
        bytes[0x2C0] = 0;
        ++bytes[0x92];
    case 1:
        fn_800E36CC(bytes);
        if (*(float *)(bytes + 0xA4) > lbl_801FA8C0[0])
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x7B0) + *(float *)(bytes + 0x7BC);
        *(float *)(bytes + 0x7BC) += step * lbl_801FA8CC[0];
        if (*(float *)(bytes + 0x7BC) > lbl_801FA8D0[0])
            *(float *)(bytes + 0x7BC) = lbl_801FA8D0[0];
        *(float *)(bytes + 0x7EC) -= step * lbl_801FA8D4[0];
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * step;
        *(float *)(bytes + 0x7F0) = lbl_801FA8D8[0];
        fn_800FE808(actor, step * *(float *)(bytes + 0x7F0), *(float *)(bytes + 0x70));
        if (bytes[0x2C0] || (*(unsigned int *)(bytes + 0x174) & 0x20)) {
            fn_800FE8C0(actor, 3, 0);
        } else {
            vector[0] = lbl_801FA8C0[0];
            vector[1] = lbl_801FA8DC[0];
            vector[2] = lbl_801FA8E0[0];
            fn_800FE970(target, actor, 0, vector, lbl_801FA8E4[0], 0, 10);
        }
        *(float *)(bytes + 0xA4) -= step;
        if (*(float *)(bytes + 0xA4) < lbl_801FA8C0[0]) {
            if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4))
                fn_800FE8C0(actor, 3, 0);
        } else {
            *(float *)(bytes + 0x7EC) = step * lbl_801FA8D4[0];
        }
        break;
    }
}

void fn_80055C5C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_80056378(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern const float lbl_801FA8E8[], lbl_801FA8EC[], lbl_801FA8F0[], lbl_801FA8F4[];
    extern const float lbl_801FA8F8[], lbl_801FA8FC[], lbl_801FA900[], lbl_801FA904[], lbl_801FA908[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    float vector[3];

    switch (bytes[0x92]) {
    case 0:
        if (*(unsigned int *)(bytes + 0x7A8) & 0x200)
            fn_80056378(actor);
        fn_800E348C(bytes, 4, 0, 5, 2);
        *(unsigned int *)(bytes + 0x8C) &= ~0x8000u;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10;
        bytes[0x830] = 0;
        if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
            *(float *)(bytes + 0x70) = lbl_801FA8E8[0];
        else
            *(float *)(bytes + 0x70) = lbl_801FA8EC[0];
        bytes[0x7E7] = 2;
        *(float *)(bytes + 0x7EC) = lbl_801FA8F0[0];
        *(float *)(bytes + 0x7F0) = lbl_801FA8E8[0];
        *(unsigned int *)(bytes + 0x7E8) = 0x80000100;
        bytes[0x2C0] = 0;
        ++bytes[0x92];
    case 1:
        fn_800E36CC(bytes);
        if (*(float *)(bytes + 0x7EC) > lbl_801FA8E8[0])
            *(float *)(bytes + 0x7EC) += step * lbl_801FA8F4[0];
        else
            *(float *)(bytes + 0x7EC) += step * lbl_801FA8F8[0];
        *(float *)(bytes + 0x7EC) -= step * lbl_801FA8FC[0];
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * step;
        if (bytes[0x2C0] || (*(unsigned int *)(bytes + 0x174) & 0x20) ||
            (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) && bytes[0x7E7] == 0)) {
            fn_800FE8C0(actor, 3, 0);
        } else {
            vector[0] = lbl_801FA8E8[0];
            vector[1] = lbl_801FA900[0];
            vector[2] = lbl_801FA904[0];
            fn_800FE970(target, actor, 0, vector, lbl_801FA908[0], 0, 10);
        }
        break;
    }
}

extern void (*lbl_80217794[3])(unsigned char *);

void fn_80055E54(unsigned char *actor)
{
    lbl_80217794[actor[0x91]](actor);
}

void fn_80055E8C(void *actor)
{
    extern int fn_800A0780(void *, unsigned int);
    extern void fn_800F947C(int, void *, unsigned char);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_801208B0(int);
    extern int fn_80129D10(int, int);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800A3B84(void *);
    extern void fn_800A1198(void *);
    extern const float lbl_801FA90C[], lbl_801FA910[];
    unsigned char *bytes = actor;
    unsigned char *effect;

    if ((unsigned char)(bytes[0x95] - 3) <= 4) {
        bytes[0x95] -= 3;
        if (fn_800A0780(actor, bytes[0x95]))
            fn_800F947C(0, bytes + 0x60, bytes[0x831]);
    }
    fn_80129E1C(actor, 2, 0);
    *(float *)(bytes + 0x80) = *(float *)(bytes + 0x7C) =
        *(float *)(bytes + 0x78) = lbl_801FA90C[0];
    if (*(int *)(bytes + 0x800) == 0) {
        fn_801208B0(0);
        *(int *)(bytes + 0x800) = 0;
    }
    fn_80129D10(0, 0x6F);
    fn_800C513C(0x120, 1, (float *)(bytes + 0x19C));
    fn_80129D10(0, 0x70);
    effect = fn_800C513C(0x126, 1, (float *)(bytes + 0x19C));
    if (effect) {
        *(float *)(effect + 0x9C) = lbl_801FA910[0];
        *(unsigned int *)(effect + 0xD0) |= 0x2000;
    }
    *(unsigned int *)(bytes + 0x8C) &= 0xFFFF6FFFu;
    *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
    fn_800A3B84(actor);
    fn_800A1198(actor);
}

void fn_80055FB4(void *actor)
{
    extern int fn_801208B0(int handle);
    unsigned char *data = actor;

    *(float *)(data + 0x80) = *(float *)(data + 0x7C) = *(float *)(data + 0x78) = 1.35f;
    if (*(int *)(data + 0x800) == 0) {
        fn_801208B0(0);
        *(int *)(data + 0x800) = 0;
    }
    *(unsigned int *)(data + 0x8C) &= 0xFFFF6FFF;
    *(unsigned int *)(data + 0x7A8) |= 0x80000000;
}

void fn_80056028(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_80056378(void *);
    extern int fn_801208B0(int);
    extern void fn_800A3B84(void *);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern unsigned int fn_8019D630(void);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_800A2080(void *, void *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FA918[], lbl_801FA91C[], lbl_801FA920[], lbl_801FA924[];
    extern const float lbl_801FA928[], lbl_801FA92C[], lbl_801FA930[], lbl_801FA934[];
    extern const float lbl_801FA938[], lbl_801FA93C[], lbl_801FA940[], lbl_801FA944[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    float matrix[12];
    Vector rotation;

    switch (bytes[0x92]) {
    case 0:
        if (*(unsigned int *)(bytes + 0x7A8) & 0x200)
            fn_80056378(actor);
        if (*(int *)(bytes + 0x800) == 0) {
            fn_801208B0(0);
            *(int *)(bytes + 0x800) = 0;
        }
        fn_800A3B84(actor);
        *(unsigned int *)(bytes + 0x8C) |= 0x40000;
        bytes[0x794] = target[0x794];
        fn_800EA618(bytes + 0x250, 0, 0);
        rotation = *(Vector *)(target + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(bytes + 0x60), (float *)(bytes + 0x60));
        fn_801C8C60((float *)(bytes + 0x60), (float *)(target + 0x60), (float *)(bytes + 0x60));
        fn_800E348C(bytes, 4, fn_8019D630() & 7, 5, 2);
        *(unsigned int *)(bytes + 0x8C) &= ~0x8000u;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10;
        bytes[0x830] = 0;
        if (fn_8019D630() & 1)
            *(float *)(bytes + 0x828) = lbl_801FA918[0];
        else
            *(float *)(bytes + 0x828) = lbl_801FA91C[0];
        if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
            *(float *)(bytes + 0x70) = lbl_801FA920[0];
        else
            *(float *)(bytes + 0x70) = lbl_801FA924[0];
        bytes[0x7E7] = 2;
        *(float *)(bytes + 0x7EC) = lbl_801FA928[0];
        *(float *)(bytes + 0x7F0) = lbl_801FA92C[0];
        if (fn_8019D630() & 1)
            *(float *)(bytes + 0x7EC) *= lbl_801FA930[0];
        if (fn_8019D630() & 4)
            *(float *)(bytes + 0x7F0) *= lbl_801FA934[0];
        *(unsigned int *)(bytes + 0x7E8) = 0x80000100u;
        bytes[0x2C0] = 0;
        if (bytes[0x93])
            fn_800A2080(actor, 0);
        if (target[0x28A6])
            --target[0x28A6];
        *(float *)(bytes + 0x80) = *(float *)(bytes + 0x7C) = *(float *)(bytes + 0x78) = lbl_801FA938[0];
        fn_80129E1C(actor, 2, 0);
        ++bytes[0x92];
    case 1:
        fn_800E36CC(bytes);
        if (*(float *)(bytes + 0x7EC) > lbl_801FA920[0])
            *(float *)(bytes + 0x7EC) += step * lbl_801FA93C[0];
        else
            *(float *)(bytes + 0x7EC) += step * lbl_801FA940[0];
        *(float *)(bytes + 0x7EC) -= step * lbl_801FA944[0];
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * step;
        fn_800FE808(actor, *(float *)(bytes + 0x7F0) * step, *(float *)(bytes + 0x70));
        if (*(unsigned int *)(bytes + 0x174) & 0x20)
            fn_800FE8D8(actor, 3, 0, 0, bytes[0x93]);
        else if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) && bytes[0x7E7] == 0)
            fn_800FE8D8(actor, 3, 0, 0, bytes[0x93]);
        break;
    }
}

void fn_80056350(void* actor) {
}

void fn_80056354(void* actor) {
}

extern int fn_800E36CC(unsigned char *entity);

void fn_80056358(unsigned char *entity)
{
    fn_800E36CC(entity);
}

void fn_80056378(void *actor)
{
    extern int fn_80129D10(int, int);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *bytes = actor;
    void *effect;

    fn_80129D10(0, 0x46);
    if (*(void **)(bytes + 0x834) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(bytes + 0x84), 0);
        *(void **)(bytes + 0x834) = effect;
        if (effect != 0)
            *(float *)((unsigned char *)effect + 0x98) = 2.5f;
    }
}

void fn_800563E4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_802178B8[])(void *);
    extern unsigned char lbl_802178F8[];
    extern const float lbl_801FA950[], lbl_801FA954[], lbl_801FA958[], lbl_801FA95C[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);

    float floor;

    *(float *)(bytes + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0) {
        if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2E0)) {
            *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2E0);
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2E0);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u)) {
            *(float *)(bytes + 0x7EC) -= step * lbl_801FA950[0];
            if (*(float *)(bytes + 0x7EC) < lbl_801FA954[0])
                *(float *)(bytes + 0x7EC) = lbl_801FA954[0];
            *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * step;
        }
        floor = *(float *)(bytes + 0x2D4) + lbl_801FA958[0];
        if (*(float *)(bytes + 0x64) < floor) {
            *(float *)(bytes + 0x260) = floor;
            *(float *)(bytes + 0x64) = floor;
            *(int *)(bytes + 0x7E8) = 0;
            *(float *)(bytes + 0x7EC) = lbl_801FA95C[0];
            *(float *)(bytes + 0x7F0) = lbl_801FA95C[0];
            bytes[0x7E7] = 0;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u))
            lbl_802178B8[bytes[0x90]](actor);
        else
            bytes[0x830] = 0;
        *(float *)(bytes + 0x60) = lbl_801FA95C[0];
    } else if (bytes[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(bytes + 0x7A8) & 0x10u))
            fn_800DD9A0(actor, lbl_802178F8);
        fn_800DD4C4(actor);
    }
}

void fn_80056578(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A0C40(void *, void *, int, float);
    extern void *fn_8019D610(void *, int);
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5C1C(float);
    extern const float lbl_801FA960[], lbl_801FA964[], lbl_801FA968[], lbl_801FA96C[], lbl_801FA970[];
    extern const float lbl_801FA974[], lbl_801FA978[], lbl_801FA97C[], lbl_801FA980[];
    extern const float lbl_801FA984[], lbl_801FA988[], lbl_801FA98C[], lbl_801FA990[];
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    unsigned char *state = bytes + 0x5E8;
    float step = *(float *)(context + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned char *node;
    float position[3];

    if (bytes[0x90] == 3)
        return;
    if (bytes[0x90] == 2)
        return;
    if (*(short *)(state + 0x102) == 0) {
        if (*(unsigned int *)(context + 0xA80) & 0x800000u)
            return;
        if (*(short *)(bytes + 0xA2) != 0) {
            *(float *)(bytes + 0xB0) -= step;
            if (*(float *)(bytes + 0xB0) < lbl_801FA960[0]) {
                if (*(unsigned int *)(context + 0xAA4) & 0x40000000u)
                    fn_800FE8C0(actor, 3, 1);
                else
                    fn_800FE8C0(actor, 3, 0);
            } else if (*(float *)(bytes + 0xB0) <= lbl_801FA964[0]) {
                if (!(*(unsigned int *)(bytes + 0x7A8) & 0x100)) {
                    position[0] = lbl_801FA960[0];
                    position[1] = lbl_801FA968[0];
                    position[2] = lbl_801FA960[0];
                    *(unsigned int *)(bytes + 0x7A8) |= 0x100;
                    *(float *)(bytes + 0x7DC) = lbl_801FA96C[0];
                    fn_800A0C40(actor, position, 0, lbl_801FA970[0]);
                } else {
                    *(unsigned int *)(bytes + 0x7A8) &= ~0x100u;
                    *(float *)(bytes + 0x7DC) = lbl_801FA960[0];
                }
                if (bytes[0x275] > 60) {
                    bytes[0x275] -= 6;
                    if (bytes[0x275] < 60)
                        bytes[0x275] = 60;
                }
                if (bytes[0x276] > 60) {
                    bytes[0x276] -= 6;
                    if (bytes[0x276] < 60)
                        bytes[0x276] = 60;
                }
                *(float *)(bytes + 0xAC) += step * lbl_801FA974[0];
                while (*(float *)(bytes + 0xAC) >= lbl_801FA978[0])
                    *(float *)(bytes + 0xAC) -= lbl_801FA97C[0];
                while (*(float *)(bytes + 0xAC) <= lbl_801FA980[0])
                    *(float *)(bytes + 0xAC) += lbl_801FA97C[0];
                *(float *)(bytes + 0x78) = func_801B5C1C(*(float *)(bytes + 0xAC)) * lbl_801FA984[0] * step + *(float *)(bytes + 0x7C4);
                *(float *)(bytes + 0x7C) = func_801B5C1C(*(float *)(bytes + 0xAC)) * lbl_801FA988[0] * step + *(float *)(bytes + 0x7C8);
                {
                    float product = func_801B5C1C(*(float *)(bytes + 0xAC)) * lbl_801FA984[0];
                    unsigned char *current = lbl_803381B0;
                    *(float *)(bytes + 0x80) = product * step + *(float *)(bytes + 0x7CC);
                    if (*(unsigned int *)(current + 0xAA4) & 0x40000000u)
                        fn_800FE8C0(actor, 3, 1);
                }
            }
        } else {
            node = fn_8019D610(*(void **)(target + 0x84), 1);
            position[0] = *(float *)(node + 0x60) + *(float *)(target + 0x60);
            position[1] = *(float *)(node + 0x64) + *(float *)(target + 0x64);
            position[2] = *(float *)(node + 0x68) + *(float *)(target + 0x68);
            if (fn_800E90A4((float *)(bytes + 0x60), position) <= lbl_801FA98C[0]) {
                *(short *)(bytes + 0xA2) = 1;
                *(float *)(bytes + 0xB0) = lbl_801FA990[0];
            }
        }
    } else {
        unsigned char *linked = *(unsigned char **)(state + 0xC0);
        if (*(unsigned int *)(linked + 0x38) & 0x40)
            fn_800FE8C0(actor, 2, 1);
        else if (*(unsigned int *)(linked + 0x38) & 0x10)
            fn_800FE8C0(actor, 2, 5);
        else
            fn_800FE8C0(actor, 2, 4);
    }
}

void fn_800568C0(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801A8D30(void *, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_80217930[], lbl_80217968[];
    extern const float lbl_801FA994[], lbl_801FA998[], lbl_801FA99C[];
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) = (*(unsigned int *)(bytes + 0x8C) & ~0x700u) | 0x100000u;
    *(float *)(bytes + 0x2E8) = lbl_801FA994[0];
    fn_800DD9A0(actor, lbl_80217930);
    fn_800DD9A0(actor, lbl_80217968);
    *(short *)(bytes + 0x832) = *(short *)(bytes + 0xFAC) = 10;
    *(float *)(bytes + 0x80) = *(float *)(bytes + 0x7CC) =
    *(float *)(bytes + 0x7C) = *(float *)(bytes + 0x7C8) =
    *(float *)(bytes + 0x78) = *(float *)(bytes + 0x7C4) = lbl_801FA998[0];
    fn_801A8D30(actor, lbl_801FA99C[0]);
    fn_800E348C(bytes, 0, 0, 1, 0);
    fn_800FE8C0(actor, 1, 0);
}

extern void (*lbl_802178D4[])(void *actor);

void fn_80056984(void *actor)
{
    lbl_802178D4[((unsigned char *)actor)[0x91]](actor);
}

void fn_800569BC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern unsigned int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FA9A0[], lbl_801FA9A4[], lbl_801FA9A8[], lbl_801FA9AC[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned int delay;

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 0, 0, 1, 6);
        delay = (fn_8019D630() & 15) + 30;
        *(unsigned short *)(bytes + 0x9C) = *(unsigned short *)(bytes + 0x98) + delay;
        if (fn_8019D630() & 1)
            fn_80129E1C(actor, 0, 0);
        bytes[0x92] = 1;
    case 1:
        *(float *)(bytes + 0x70) += fn_800E9358(bytes + 0x60, target + 0x60, *(float *)(bytes + 0x70), step * lbl_801FA9A0[0]);
        while (*(float *)(bytes + 0x70) >= lbl_801FA9A4[0])
            *(float *)(bytes + 0x70) -= lbl_801FA9A8[0];
        while (*(float *)(bytes + 0x70) <= lbl_801FA9AC[0])
            *(float *)(bytes + 0x70) += lbl_801FA9A8[0];
        if (*(unsigned short *)(bytes + 0x9C) == 0)
            fn_800FE8C0(actor, 1, 1);
        else
            --*(unsigned short *)(bytes + 0x9C);
        break;
    }
    fn_800E36CC(bytes);
}

void fn_80056B34(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800DD14C(void *, float *, float *, unsigned int *, int);
    extern float fn_800E9F74(float, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FA9B0[], lbl_801FA9B4[], lbl_801FA9B8[], lbl_801FA9BC[];
    extern const float lbl_801FA9C0[], lbl_801FA9C4[], lbl_801FA9C8[], lbl_801FA9CC[];
    extern const float lbl_801FA9D0[], lbl_801FA9D4[], lbl_801FA9D8[], lbl_801FA9DC[], lbl_801FA9E0[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    float vector[3];
    float speed;
    unsigned int hitFlags;

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 1, 0, 1, 2);
        *(float *)(bytes + 0xA4) = lbl_801FA9B0[0];
        ++bytes[0x92];
    case 1:
        if (*(float *)(bytes + 0xA4) <= lbl_801FA9B4[0]) {
            vector[1] = vector[0] = lbl_801FA9B4[0];
            vector[2] = lbl_801FA9B8[0];
            fn_800DD14C(actor, vector, &speed, &hitFlags, 0);
            *(float *)(bytes + 0x7B0) = speed * lbl_801FA9BC[0];
            if (*(float *)(bytes + 0x7B0) < lbl_801FA9C0[0])
                *(float *)(bytes + 0x7B0) = lbl_801FA9C0[0];
            if ((*(unsigned int *)(target + 0x90) & 0xFFFF0000u) == 0x01050000u)
                *(float *)(bytes + 0x7B0) += lbl_801FA9C4[0];
            ++bytes[0x92];
        } else {
            *(float *)(bytes + 0xA4) = fn_800E9F74(*(float *)(bytes + 0xA4) - step, 2);
        }
        break;
    case 2:
        *(float *)(bytes + 0x7EC) = step * lbl_801FA9C8[0];
        *(float *)(bytes + 0x70) += fn_800E9358(bytes + 0x60, target + 0x60, *(float *)(bytes + 0x70), step * lbl_801FA9CC[0]);
        while (*(float *)(bytes + 0x70) >= lbl_801FA9D0[0])
            *(float *)(bytes + 0x70) -= lbl_801FA9D4[0];
        while (*(float *)(bytes + 0x70) <= lbl_801FA9D8[0])
            *(float *)(bytes + 0x70) += lbl_801FA9D4[0];
        fn_800FE808(actor, step * lbl_801FA9DC[0], *(float *)(bytes + 0x70));
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7B0) * step;
        *(float *)(bytes + 0x7B0) -= step * 2.0f;
        if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x2D4) + lbl_801FA9E0[0]) {
            fn_800FE8C0(actor, 1, 0);
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2D4) + lbl_801FA9E0[0];
        }
        break;
    }
    fn_800E36CC(bytes);
}

extern void (*lbl_802178DC[7])(void *actor);

void fn_80056DB0(void *actor)
{
    lbl_802178DC[((unsigned char *)actor)[0x91]](actor);
}

void fn_80056DE8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800574E8(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_80033188(float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801FA9E4[], lbl_801FA9E8[], lbl_801FA9EC[], lbl_801FA9F0[];
    extern const float lbl_801FA9F4[], lbl_801FA9F8[], lbl_801FA9FC[], lbl_801FAA00[], lbl_801FAA04[];
    typedef struct {
        unsigned char pad0[0x8C];
        unsigned int flags8c;
        unsigned char pad90[0x7A8 - 0x90];
        unsigned int flags7a8;
        unsigned char pad7ac[0x830 - 0x7AC];
        unsigned char state830;
    } InitFields;
    InitFields *fields = actor;
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;

    switch (bytes[0x92]) {
    case 0:
        if (fields->flags7a8 & 0x200)
            fn_800574E8(actor);
        fn_800E348C(bytes, 2, 0, 5, 3);
        fields->flags8c &= ~0x8000u;
        fields->flags7a8 |= 0x10;
        fields->state830 = 0;
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x40000000u)) {
            if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
                *(float *)(bytes + 0x70) = lbl_801FA9E4[0];
            else
                *(float *)(bytes + 0x70) = lbl_801FA9E8[0];
        } else {
            if (fn_80033188((float *)(bytes + 0x820), (float *)(bytes + 0x60)) < lbl_801FA9E4[0])
                *(float *)(bytes + 0x70) = lbl_801FA9E4[0];
            else
                *(float *)(bytes + 0x70) = lbl_801FA9E8[0];
        }
        bytes[0x7E7] = 2;
        *(float *)(bytes + 0x7EC) = lbl_801FA9EC[0];
        *(float *)(bytes + 0x7F0) = lbl_801FA9F0[0];
        *(unsigned int *)(bytes + 0x7E8) = 0x80000100;
        bytes[0x2C0] = 0;
        *(float *)(bytes + 0xA8) = lbl_801FA9E4[0];
        ++bytes[0x92];
    case 1:
        fn_800E36CC(bytes);
        *(float *)(bytes + 0xA8) += step;
        if (*(float *)(bytes + 0xA8) > lbl_801FA9F4[0] || bytes[0x2C0] ||
            (*(unsigned int *)(bytes + 0x174) & 0x20))
            fn_800FE8C0(actor, 3, 0);
        else if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) + lbl_801FA9F8[0] && bytes[0x7E7] == 0)
            fn_800FE8C0(actor, 3, 0);
        else if (*(float *)(bytes + 0x64) >= *(float *)(bytes + 0x2E0))
            fn_800FE8C0(actor, 3, 0);
        else
            fn_800FE970(target, actor, 0, 0, lbl_801FA9FC[0], 0x10020000, 10);
        break;
    }
    if (*(float *)(bytes + 0x7EC) > lbl_801FA9E4[0])
        *(float *)(bytes + 0x7EC) += step * lbl_801FAA00[0];
    else
        *(float *)(bytes + 0x7EC) += step * lbl_801FAA04[0];
    fn_800FE808(actor, *(float *)(bytes + 0x7F0) * step, *(float *)(bytes + 0x70));
}

void fn_80057024(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800574E8(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_80033188(float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801FAA08[], lbl_801FAA10[], lbl_801FAA14[];
    extern const float lbl_801FAA18[], lbl_801FAA1C[], lbl_801FAA20[], lbl_801FAA24[], lbl_801FAA28[];
    typedef struct {
        unsigned char pad0[0x8C];
        unsigned int flags8c;
        unsigned char pad90[0x7A8 - 0x90];
        unsigned int flags7a8;
        unsigned char pad7ac[0x830 - 0x7AC];
        unsigned char state830;
    } InitFields;
    InitFields *fields = actor;
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;

    *(float *)(bytes + 0x7EC) = step * lbl_801FAA08[0];
    switch (bytes[0x92]) {
    case 0:
        if (fields->flags7a8 & 0x200)
            fn_800574E8(actor);
        fn_800E348C(bytes, 2, 0, 5, 3);
        fields->flags8c &= ~0x8000u;
        fields->flags7a8 |= 0x10;
        fields->state830 = 0;
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x40000000u)) {
            if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
                *(float *)(bytes + 0x70) = 0.0f;
            else
                *(float *)(bytes + 0x70) = lbl_801FAA10[0];
        } else {
            if (fn_80033188((float *)(bytes + 0x820), (float *)(bytes + 0x60)) < 0.0f)
                *(float *)(bytes + 0x70) = 0.0f;
            else
                *(float *)(bytes + 0x70) = lbl_801FAA10[0];
        }
        *(float *)(bytes + 0xA4) = lbl_801FAA14[0];
        *(float *)(bytes + 0x7B0) = *(float *)(bytes + 0x64);
        *(float *)(bytes + 0x7BC) = *(float *)(bytes + 0xA8) = 0.0f;
        bytes[0x2C0] = 0;
        ++bytes[0x92];
    case 1:
        fn_800E36CC(bytes);
        if (*(float *)(bytes + 0xA4) > 0.0f)
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x7B0) + *(float *)(bytes + 0x7BC);
        *(float *)(bytes + 0x7BC) += step * lbl_801FAA18[0];
        if (*(float *)(bytes + 0x7BC) > lbl_801FAA1C[0])
            *(float *)(bytes + 0x7BC) = lbl_801FAA1C[0];
        *(float *)(bytes + 0x7F0) = lbl_801FAA20[0];
        fn_800FE808(actor, step * *(float *)(bytes + 0x7F0), *(float *)(bytes + 0x70));
        *(float *)(bytes + 0xA4) -= step;
        if (*(float *)(bytes + 0xA4) < 0.0f) {
            if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4))
                fn_800FE8C0(actor, 3, 0);
        }
        *(float *)(bytes + 0xA8) += step;
        if (*(float *)(bytes + 0xA8) > lbl_801FAA24[0] || bytes[0x2C0] ||
            (*(unsigned int *)(bytes + 0x174) & 0x20) ||
            *(float *)(bytes + 0x64) >= *(float *)(bytes + 0x2E0))
            fn_800FE8C0(actor, 3, 0);
        else
            fn_800FE970(target, actor, 0, 0, lbl_801FAA28[0], 0x10020000, 10);
        break;
    }
}

void fn_80057294(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800574E8(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_80033188(float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern const float lbl_801FAA2C[], lbl_801FAA30[], lbl_801FAA34[], lbl_801FAA38[];
    extern const float lbl_801FAA3C[], lbl_801FAA40[], lbl_801FAA44[], lbl_801FAA48[], lbl_801FAA4C[], lbl_801FAA50[];
    typedef struct {
        unsigned char pad0[0x8C];
        unsigned int flags8c;
        unsigned char pad90[0x7A8 - 0x90];
        unsigned int flags7a8;
        unsigned char pad7ac[0x830 - 0x7AC];
        unsigned char state830;
    } InitFields;
    InitFields *fields = actor;
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    float vector[3];

    switch (bytes[0x92]) {
    case 0:
        if (fields->flags7a8 & 0x200)
            fn_800574E8(actor);
        fn_800E348C(bytes, 2, 0, 5, 3);
        fields->flags8c &= ~0x8000u;
        fields->flags7a8 |= 0x10;
        fields->state830 = 0;
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x40000000u)) {
            if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
                *(float *)(bytes + 0x70) = lbl_801FAA2C[0];
            else
                *(float *)(bytes + 0x70) = lbl_801FAA30[0];
        } else {
            if (fn_80033188((float *)(bytes + 0x820), (float *)(bytes + 0x60)) < lbl_801FAA2C[0])
                *(float *)(bytes + 0x70) = lbl_801FAA2C[0];
            else
                *(float *)(bytes + 0x70) = lbl_801FAA30[0];
        }
        bytes[0x7E7] = 2;
        *(float *)(bytes + 0x7EC) = lbl_801FAA34[0];
        *(float *)(bytes + 0x7F0) = lbl_801FAA2C[0];
        *(unsigned int *)(bytes + 0x7E8) = 0x80000100;
        bytes[0x2C0] = 0;
        *(float *)(bytes + 0xA8) = lbl_801FAA2C[0];
        ++bytes[0x92];
    case 1:
        fn_800E36CC(bytes);
        *(float *)(bytes + 0xA8) += step;
        if (*(float *)(bytes + 0xA8) > lbl_801FAA38[0] || bytes[0x2C0] ||
            (*(unsigned int *)(bytes + 0x174) & 0x20))
            fn_800FE8C0(actor, 3, 0);
        else if (*(float *)(bytes + 0x2D4) + lbl_801FAA3C[0] <= *(float *)(bytes + 0x64))
            fn_800FE8C0(actor, 3, 0);
        else if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) + lbl_801FAA40[0] && bytes[0x7E7] == 0)
            fn_800FE8C0(actor, 3, 0);
        else if (*(float *)(bytes + 0x64) >= *(float *)(bytes + 0x2E0))
            fn_800FE8C0(actor, 3, 0);
        else {
            /* The original initializes this local vector but passes a null vector. */
            vector[0] = lbl_801FAA2C[0];
            vector[1] = lbl_801FAA44[0];
            vector[2] = lbl_801FAA2C[0];
            fn_800FE970(target, actor, 0, 0, lbl_801FAA48[0], 0x10020000, 10);
        }
        break;
    }
    if (*(float *)(bytes + 0x7EC) > lbl_801FAA2C[0])
        *(float *)(bytes + 0x7EC) += step * lbl_801FAA4C[0];
    else
        *(float *)(bytes + 0x7EC) += step * lbl_801FAA50[0];
}

void fn_800574E8(void *actor)
{
    extern int fn_80129D10(int, int);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *bytes = actor;
    void *effect;

    fn_80129D10(0, 0x46);
    if (*(void **)(bytes + 0x834) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(bytes + 0x84), 0);
        *(void **)(bytes + 0x834) = effect;
        if (effect != 0)
            *(float *)((unsigned char *)effect + 0x98) = 2.5f;
    }
}

void fn_80057554(void *actor)
{
    typedef struct { unsigned int words[7]; float value; unsigned int tail[6]; } Record;
    extern const Record lbl_801FAA58;
    extern const float lbl_801FAA90[], lbl_801FAA94[], lbl_801FAA98[], lbl_801FAA9C[], lbl_801FAAA0[], lbl_801FAAA4[];
    extern unsigned char *lbl_803381B0;
    extern void *fn_800A1FE0(void *, void *);
    extern int fn_800A1DF8(void *, void *, int);
    extern int fn_80129D10(int, int);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_8019BF80(int);
    extern void fn_800A1198(void *);
    extern void *fn_800DD9A0(void *, void *);
    Record record = lbl_801FAA58;
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);
    unsigned char *effect;

    *(float *)(bytes + 0x7EC) = step * lbl_801FAA90[0];
    switch (bytes[0x92]) {
    case 0:
        *(unsigned int *)(bytes + 0x8C) &= 0xFFFF6FFFu;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10;
        *(unsigned int *)(bytes + 0x8C) &= ~4u;
        *(float *)(bytes + 0x80) = *(float *)(bytes + 0x7C) = *(float *)(bytes + 0x78) = lbl_801FAA94[0];
        if (*(unsigned int *)(context + 0xAA4) & 0x40000000u)
            bytes[0x91] = 1;
        if (bytes[0x91]) {
            *(void **)(bytes + 0xFE0) = fn_800A1FE0(actor, 0);
            if (*(void **)(bytes + 0xFE0) == 0)
                *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
            fn_80129D10(0, 0xB3);
            bytes[0x796] = 0;
            *(float *)(bytes + 0xA4) = lbl_801FAA98[0];
        } else {
            effect = fn_800C513C(0x126, 1, bytes + 0x19C);
            if (effect) {
                *(unsigned int *)(effect + 0xD0) |= 0x2000;
                *(float *)(effect + 0x9C) = lbl_801FAA9C[0];
            }
            *(unsigned int *)(bytes + 0x8C) &= 0xFFFF6FFFu;
            fn_80129D10(0, 0x70);
            fn_8019BF80(10);
            bytes[0x796] = 0;
            *(float *)(bytes + 0xA4) = lbl_801FAA98[0];
            fn_800A1198(actor);
        }
        ++bytes[0x92];
        break;
    case 1:
        if (bytes[0x91]) {
            if (fn_800A1DF8(actor, *(void **)(bytes + 0xFE0), 1)) {
                *(void **)(bytes + 0xFE0) = 0;
                *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
            }
        } else {
            *(float *)(bytes + 0xA4) += step;
            if (*(float *)(bytes + 0xA4) < lbl_801FAAA0[0]) {
                if (bytes[0x796] == 0) {
                    record.value = lbl_801FAAA4[0];
                    fn_800DD9A0(actor, &record);
                }
            } else {
                *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
            }
        }
        break;
    }
}

void fn_800577A4(void *actor) {
}

void fn_800577A8(void* actor)
{
}

void fn_800577AC(unsigned char *entity)
{
    fn_800E36CC(entity);
}

void fn_800577CC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_802179A0[])(void *);
    extern unsigned char lbl_802179D0[];
    extern const float lbl_801FAAA8[], lbl_801FAAAC[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    float floor;

    *(float *)(bytes + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0) {
        floor = *(float *)(bytes + 0x2D4) + lbl_801FAAA8[0];
        if (*(float *)(bytes + 0x64) < floor) {
            *(float *)(bytes + 0x260) = floor;
            *(float *)(bytes + 0x64) = floor;
            *(int *)(bytes + 0x7E8) = 0;
            *(float *)(bytes + 0x7EC) = lbl_801FAAAC[0];
            *(float *)(bytes + 0x7F0) = lbl_801FAAAC[0];
            bytes[0x7E7] = 0;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u))
            lbl_802179A0[bytes[0x90]](actor);
        else
            bytes[0x830] = 0;
        if (*(unsigned int *)(bytes + 0x7A8) & 1u)
            *(float *)(bytes + 0x60) = lbl_801FAAAC[0];
    } else if (bytes[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(bytes + 0x7A8) & 0x10u))
            fn_800DD9A0(actor, lbl_802179D0);
        fn_800DD4C4(actor);
    }
}

void fn_800578FC(void* actor) {
}

void fn_80057900(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_80217A08[], lbl_80217A40[];
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) = (*(unsigned int *)(bytes + 0x8C) & ~0x700) | 0x10;
    *(float *)(bytes + 0x2E8) = 100.0f;
    fn_800DD9A0(actor, lbl_80217A08);
    fn_800DD9A0(actor, lbl_80217A40);
    if (bytes[0x95] == 0)
        fn_800FE8C0(actor, 1, 1);
    else
        fn_800FE8C0(actor, 1, 4);
}

extern void (*lbl_802179BC[5])(unsigned char *actor);

void fn_80057990(unsigned char *actor)
{
    lbl_802179BC[actor[0x91]](actor);
}

void fn_800579C8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (bytes[0x92]) {
    case 0:
        ++bytes[0x92];
        *(float *)(bytes + 0xA4) = 0.0f;
    case 1:
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= 30.0f)
            fn_800FE8C0(actor, 1, 1);
        break;
    }
}

void fn_80057A4C(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FAABC[];
    extern const float lbl_801FAADC[], lbl_801FAAE0[], lbl_801FAAE4[], lbl_801FAAE8[];
    extern const float lbl_801FAAEC[], lbl_801FAAF0[], lbl_801FAAF4[], lbl_801FAB00[];
    extern const float lbl_801FAB04[], lbl_801FAB08[], lbl_801FAB0C[], lbl_801FAB10[];
    extern void fn_800587D0(void *);
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    extern void *fn_8019D610(void *, int);
    extern unsigned int fn_8019D630(void);
    extern float fn_800E90A4(float *, float *);
    extern float fn_800E9124(float *, float *);
    extern float func_801B5C1C(float);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern int fn_800A1BEC(int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    Vector movement, angle;
    float matrix[12];
    Vector position, rotation;
    unsigned char *node;
    int index;

    fn_800587D0(actor);
    fn_801A7E7C(actor, 16, 16, 0, 48, 0);
    switch (bytes[0x92]) {
    case 0:
        node = fn_8019D610(*(void **)(target + 0x84), 1);
        position.x = *(float *)(node + 0x60) + *(float *)(target + 0x60);
        position.y = *(float *)(node + 0x64) + *(float *)(target + 0x64);
        position.z = *(float *)(node + 0x68) + *(float *)(target + 0x68);
        if (fn_800E90A4((float *)(bytes + 0x60), (float *)&position) < lbl_801FAADC[0]) {
            index = fn_8019D630() & 3;
            if (*(float *)(bytes + 0x68) < *(float *)(target + 0x68)) {
                index += 2;
                *(float *)(bytes + 0x7AC) = lbl_801FAABC[index];
            } else {
                index = (index + 3) & 7;
                *(float *)(bytes + 0x7AC) = lbl_801FAABC[index];
            }
            *(float *)(bytes + 0xA8) = lbl_801FAAE0[0];
        } else {
            position.x = *(float *)(target + 0x60);
            position.y = *(float *)(target + 0x64) + lbl_801FAAE4[0];
            position.z = *(float *)(target + 0x68);
            *(float *)(bytes + 0x7AC) = -fn_800E9124((float *)(bytes + 0x60), (float *)&position);
            *(float *)(bytes + 0xA8) = lbl_801FAAE8[0];
        }
        *(float *)(bytes + 0x7B0) = lbl_801FAAEC[0];
        *(float *)(bytes + 0x7B4) = lbl_801FAAEC[0];
        *(float *)(bytes + 0x7B8) = lbl_801FAAEC[0];
        *(float *)(bytes + 0x7BC) = *(float *)(target + 0x64) + lbl_801FAAF0[0];
        *(float *)(bytes + 0x7C0) = lbl_801FAAEC[0];
        *(float *)(bytes + 0xA4) = lbl_801FAAEC[0];
        ++bytes[0x92];
    case 1:
        *(float *)(bytes + 0x68) += func_801B5C1C(*(float *)(bytes + 0x7B4)) * lbl_801FAAF4[0] * step;
        *(float *)(bytes + 0x7B4) += step;
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= *(unsigned short *)(bytes + 0x98) + lbl_801FAB00[0]) {
            *(float *)(bytes + 0xA4) = lbl_801FAAEC[0];
            ++bytes[0x92];
        }
        break;
    case 2:
        movement.x = lbl_801FAAEC[0];
        movement.y = lbl_801FAAEC[0];
        movement.z = *(float *)(bytes + 0xA8) * step;
        *(float *)(bytes + 0xA8) += step * lbl_801FAB04[0];
        if (*(float *)(bytes + 0xA8) > lbl_801FAB08[0])
            *(float *)(bytes + 0xA8) = lbl_801FAB08[0];
        angle.x = *(float *)(bytes + 0x7AC);
        angle.y = lbl_801FAAEC[0];
        angle.z = lbl_801FAAEC[0];
        rotation = angle;
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
        *(float *)(bytes + 0x60) += movement.x;
        *(float *)(bytes + 0x64) += movement.y;
        *(float *)(bytes + 0x68) += movement.z;
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= *(unsigned short *)(bytes + 0x98) + lbl_801FAB0C[0]) {
            node = fn_8019D610(*(void **)(target + 0x84), 1);
            position.x = *(float *)(node + 0x60) + *(float *)(target + 0x60);
            position.y = *(float *)(node + 0x64) + *(float *)(target + 0x64);
            position.z = *(float *)(node + 0x68) + *(float *)(target + 0x68);
            if (fn_800E90A4((float *)(bytes + 0x60), (float *)&position) < lbl_801FAB10[0]) {
                if (fn_800A1BEC(18) > 1)
                    fn_800FE8C0(actor, 1, 2);
                else
                    fn_800FE8C0(actor, 1, 3);
            } else {
                bytes[0x92] = 0;
            }
        }
        break;
    }
}

void fn_80057E48(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    extern void *fn_80058758(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern unsigned char lbl_80217A78[];
    extern float lbl_801FAB14[];
    extern const float lbl_801FAB18[], lbl_801FAB1C[], lbl_801FAB20[];
    unsigned char *bytes = actor;
    unsigned char *linked;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (bytes[0x92]) {
    case 0:
        *(unsigned int *)(bytes + 0x8C) |= 0x9000u;
        bytes[0x277] = 255;
        *(unsigned int *)(bytes + 0x7A8) &= ~0x10u;
        fn_801A7E7C(actor, 16, 0, 0, 0, 0);
        *(float *)(bytes + 0xA4) = lbl_801FAB14[0];
        ++bytes[0x92];
    case 1:
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= lbl_801FAB18[0])
            ++bytes[0x92];
        break;
    case 2:
        if (*(void **)(bytes + 0xFE0) == 0)
            *(void **)(bytes + 0xFE0) = fn_80058758(actor);
        ++bytes[0x92];
        break;
    case 3:
        ++bytes[0x92];
        break;
    case 4:
        if (*(void **)(bytes + 0xFE4) == 0)
            *(void **)(bytes + 0xFE4) = fn_80058758(actor);
        *(float *)(bytes + 0xA4) = lbl_801FAB14[0];
        bytes[0x796] = 0;
        ++bytes[0x92];
    case 5:
        if (bytes[0x796] == 0)
            fn_800DD9A0(actor, lbl_80217A78);
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= lbl_801FAB18[0]) {
            if (*(unsigned char **)(bytes + 0xFE0)) {
                linked = *(unsigned char **)(bytes + 0xFE0);
                linked[0xC9] = 1;
                linked[0xA4] = 3;
                *(void **)(bytes + 0xFE0) = 0;
            }
            if (*(unsigned char **)(bytes + 0xFE4)) {
                linked = *(unsigned char **)(bytes + 0xFE4);
                linked[0xC9] = 1;
                linked[0xA4] = 3;
                *(void **)(bytes + 0xFE4) = 0;
            }
            *(float *)(bytes + 0xA4) = lbl_801FAB1C[0];
            ++bytes[0x92];
        }
        break;
    case 6:
    case 7:
    case 8:
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) > lbl_801FAB20[0]) {
            fn_8009F3C4(-1, 0x16B003, 0x58, 0, lbl_801FAB14[0], 255,
                         lbl_801FAB14[0], *(float *)(bytes + 0x64), *(float *)(bytes + 0x68),
                         0x202, bytes[0x831], bytes[0x794]);
            *(float *)(bytes + 0xA4) = lbl_801FAB14[0];
            if (bytes[0x92] == 8)
                fn_800FE8C0(actor, 1, 1);
            else
                ++bytes[0x92];
        }
        break;
    }
}

void fn_800580D8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    extern void *fn_80058758(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern float func_801B5C1C(float);
    extern float func_801B5D1C(float);
    extern float lbl_801FAB24[];
    extern const float lbl_801FAB28[], lbl_801FAB2C[];
    extern const float lbl_801FAB30[], lbl_801FAB34[], lbl_801FAB38[], lbl_801FAB3C[];
    unsigned char *bytes = actor;
    unsigned char *linked;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (bytes[0x92]) {
    case 0:
        *(unsigned int *)(bytes + 0x8C) |= 0x9000u;
        bytes[0x277] = 255;
        *(unsigned int *)(bytes + 0x7A8) &= ~0x10u;
        fn_801A7E7C(actor, 16, 0, 0, 0, 0);
        *(float *)(bytes + 0xA4) = lbl_801FAB24[0];
        ++bytes[0x92];
    case 1:
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= lbl_801FAB28[0])
            ++bytes[0x92];
        break;
    case 2:
        if (*(void **)(bytes + 0xFE0) == 0)
            *(void **)(bytes + 0xFE0) = fn_80058758(actor);
        ++bytes[0x92];
        break;
    case 3:
        ++bytes[0x92];
        break;
    case 4:
        if (*(void **)(bytes + 0xFE4) == 0)
            *(void **)(bytes + 0xFE4) = fn_80058758(actor);
        *(float *)(bytes + 0xA4) = lbl_801FAB24[0];
        ++bytes[0x92];
    case 5:
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= lbl_801FAB28[0]) {
            if (*(unsigned char **)(bytes + 0xFE0)) {
                linked = *(unsigned char **)(bytes + 0xFE0);
                linked[0xC9] = 1;
                linked[0xA4] = 3;
                *(void **)(bytes + 0xFE0) = 0;
            }
            if (*(unsigned char **)(bytes + 0xFE4)) {
                linked = *(unsigned char **)(bytes + 0xFE4);
                linked[0xC9] = 1;
                linked[0xA4] = 3;
                *(void **)(bytes + 0xFE4) = 0;
            }
            *(float *)(bytes + 0x7AC) = 0.0f;
            *(float *)(bytes + 0x7B0) = lbl_801FAB2C[0];
            *(float *)(bytes + 0xA4) = 0.0f;
            ++bytes[0x92];
        }
        break;
    case 6:
        *(float *)(bytes + 0x7AC) += step * lbl_801FAB30[0];
        while (*(float *)(bytes + 0x7AC) >= lbl_801FAB34[0])
            *(float *)(bytes + 0x7AC) -= lbl_801FAB38[0];
        while (*(float *)(bytes + 0x7AC) <= lbl_801FAB3C[0])
            *(float *)(bytes + 0x7AC) += lbl_801FAB38[0];
        *(float *)(bytes + 0x64) += step * 2.0f;
        *(float *)(bytes + 0x64) += func_801B5C1C(*(float *)(bytes + 0x7AC)) * *(float *)(bytes + 0x7B0) * step;
        *(float *)(bytes + 0x68) += func_801B5D1C(*(float *)(bytes + 0x7AC)) * *(float *)(bytes + 0x7B0) * step;
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= lbl_801FAB28[0])
            ++bytes[0x92];
        break;
    case 7:
        fn_8009F3C4(-1, 0x163007, 0x12, 1, lbl_801FAB24[0], 255,
                     lbl_801FAB24[0], *(float *)(bytes + 0x64), *(float *)(bytes + 0x68),
                     0x202, bytes[0x831], bytes[0x794]);
        fn_8009F3C4(-1, 0x163007, 0x12, 2, lbl_801FAB24[0], 255,
                     lbl_801FAB24[0], *(float *)(bytes + 0x64), *(float *)(bytes + 0x68),
                     0x202, bytes[0x831], bytes[0x794]);
        *(unsigned int *)(bytes + 0x8C) &= ~0x8000u;
        fn_800FE8C0(actor, 1, 4);
        break;
    }
}

void fn_80058448(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FAB40[], lbl_801FAB44[], lbl_801FAB48[];
    extern const float lbl_801FAB4C[], lbl_801FAB50[], lbl_801FAB54[], lbl_801FAB58[];
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    Vector movement, angle;
    float matrix[12];
    Vector rotation;

    switch (bytes[0x92]) {
    case 0:
        if (bytes[0x95] == 0)
            *(float *)(bytes + 0x7AC) = lbl_801FAB40[0];
        else if (bytes[0x95] == 1)
            *(float *)(bytes + 0x7AC) = lbl_801FAB44[0];
        else
            *(float *)(bytes + 0x7AC) = lbl_801FAB48[0];
        *(float *)(bytes + 0x7B4) = lbl_801FAB4C[0];
        bytes[0x95] = 0;
        *(float *)(bytes + 0xA4) = lbl_801FAB50[0];
        ++bytes[0x92];
    case 1:
        movement.x = lbl_801FAB50[0];
        movement.y = lbl_801FAB50[0];
        movement.z = *(float *)(bytes + 0x7B4) * step;
        *(float *)(bytes + 0x7B4) -= step;
        if (*(float *)(bytes + 0x7B4) < lbl_801FAB50[0])
            *(float *)(bytes + 0x7B4) = lbl_801FAB54[0];
        angle.x = *(float *)(bytes + 0x7AC);
        angle.y = lbl_801FAB50[0];
        angle.z = lbl_801FAB50[0];
        rotation = angle;
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
        *(float *)(bytes + 0x60) += movement.x;
        *(float *)(bytes + 0x64) += movement.y;
        *(float *)(bytes + 0x68) += movement.z;
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= lbl_801FAB58[0]) {
            *(unsigned int *)(bytes + 0x8C) |= 0x8000;
            fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_800585F4(void *actor)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;

    switch (bytes[0x92]) {
    case 0:
        bytes[0x830] = 16;
        fn_800C503C(0x124, 0, *(void **)(bytes + 0x84), 0);
        bytes[0x92] = 1;
    case 1:
        if (bytes[0x830])
            --bytes[0x830];
        else {
            bytes[0x830] = 0;
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2D4) + 40.0f;
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_8005869C(void *actor)
{
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, void *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8019BF80(int);
    unsigned char *bytes = actor;
    float position[3];
    void *effect;

    fn_800067D0(*(signed char *)(bytes + 0x794),
                *(unsigned int *)(bytes + 0x8C) & 0x80000u,
                bytes + 0x60, bytes + 0x6C, 0, position, 0, 0);
    effect = fn_800C513C(0x120, 1, position);
    if (effect != 0)
        *(float *)((unsigned char *)effect + 0x9C) = 0.1f;
    *(unsigned int *)(bytes + 0x8C) &= 0xFFFF6FFFu;
    *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
    fn_80129E1C(actor, 1, 0);
    fn_8019BF80(10);
}

void fn_8005874C(void* actor) {
}

void fn_80058750(void* actor) {
}

void fn_80058754(void* actor) {
}

void *fn_80058758(void *actor)
{
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *effect = fn_800C503C(0x240, 0, *(void **)((unsigned char *)actor + 0x84), 0);
    if (effect != 0) {
        *(unsigned int *)(effect + 0xD0) |= 0x6000;
        *(short *)(effect + 0xD4) = -1;
        effect[0x10B] = 4;
        *(float *)(effect + 0x40) = 10.0f;
        *(float *)(effect + 0x88) = -0.00439453125f;
        *(float *)(effect + 0x98) = 2.3f;
    }
    return effect;
}

void fn_800587D0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FAB70[], lbl_801FAB74[];
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);

    switch (*(short *)(bytes + 0xA2)) {
    case 0:
        *(unsigned int *)(bytes + 0x8C) |= 0x9000u;
        *(unsigned int *)(bytes + 0x7A8) &= ~0x10u;
        *(float *)(bytes + 0xB0) = lbl_801FAB70[0];
        ++*(short *)(bytes + 0xA2);
    case 1:
        bytes[0x277] += 3;
        if (!(bytes[0x277] & 0x80))
            bytes[0x277] = 255;
        *(float *)(bytes + 0xB0) += step;
        if (*(float *)(bytes + 0xB0) >= lbl_801FAB74[0]) {
            *(float *)(bytes + 0xB0) = lbl_801FAB70[0];
            ++*(short *)(bytes + 0xA2);
        }
        break;
    case 2:
        bytes[0x277] -= 3;
        if (bytes[0x277] <= 128)
            bytes[0x277] = 128;
        *(float *)(bytes + 0xB0) += step;
        if (*(float *)(bytes + 0xB0) >= lbl_801FAB74[0]) {
            *(unsigned int *)(bytes + 0x8C) &= ~0x9000u;
            *(unsigned int *)(bytes + 0x7A8) |= 0x10u;
            *(float *)(bytes + 0xB0) = lbl_801FAB70[0];
            ++*(short *)(bytes + 0xA2);
        }
        break;
    case 3:
        if (*(unsigned int *)(context + 0xAA4) & 0x40000000u) {
            *(short *)(bytes + 0xA2) = 0;
        } else {
            bytes[0x277] -= 3;
            if (bytes[0x277] > 128)
                bytes[0x277] = 0;
            *(float *)(bytes + 0xB0) += step;
            if (*(float *)(bytes + 0xB0) >= lbl_801FAB74[0]) {
                *(float *)(bytes + 0xB0) = lbl_801FAB70[0];
                ++*(short *)(bytes + 0xA2);
            }
        }
        break;
    case 4:
        bytes[0x277] += 3;
        if (bytes[0x277] & 0x80)
            bytes[0x277] = 128;
        *(float *)(bytes + 0xB0) += step;
        if (*(float *)(bytes + 0xB0) >= lbl_801FAB74[0])
            *(short *)(bytes + 0xA2) = 0;
        break;
    }
}

void fn_80058990(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_80217AB0[])(void *);
    extern unsigned char lbl_80217AF8[];
    extern const float lbl_801FAB78[], lbl_801FAB7C[], lbl_801FAB80[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);

    *(float *)(bytes + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0) {
        if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2E0)) {
            *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2E0);
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2E0);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u)) {
            *(float *)(bytes + 0x7EC) -= step * lbl_801FAB78[0];
            if (*(float *)(bytes + 0x7EC) < lbl_801FAB7C[0])
                *(float *)(bytes + 0x7EC) = lbl_801FAB7C[0];
            *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * step;
        }
        if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x2D4) && !(*(unsigned int *)(bytes + 0x7A8) & 0x40u)) {
            *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2D4);
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2D4);
            *(int *)(bytes + 0x7E8) = 0;
            *(float *)(bytes + 0x7EC) = lbl_801FAB80[0];
            *(float *)(bytes + 0x7F0) = lbl_801FAB80[0];
            bytes[0x7E7] = 0;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u))
            lbl_80217AB0[bytes[0x90]](actor);
        else
            bytes[0x830] = 0;
        *(float *)(bytes + 0x60) = lbl_801FAB80[0];
    } else if (bytes[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(bytes + 0x7A8) & 0x10u))
            fn_800DD9A0(actor, lbl_80217AF8);
        fn_800DD4C4(actor);
    }
}

void fn_80058B20(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *state = (unsigned char *)actor + 0x5E8;
    unsigned char *linked;
    unsigned int flags;

    if (*(short *)(state + 0x102) != 0) {
        linked = *(unsigned char **)(state + 0xC0);
        flags = *(unsigned int *)(linked + 0x38);
        if (flags & 0x10)
            fn_800FE8C0(actor, 2, 5);
        else
            fn_800FE8C0(actor, 2, 4);
    }
}

void fn_80058B78(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_80217B30[], lbl_80217B68[];
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) = (*(unsigned int *)(bytes + 0x8C) & 0xFFFF68FB) | 0x00100000;
    *(float *)(bytes + 0x2E8) = 100.0f;
    fn_800DD9A0(actor, lbl_80217B30);
    fn_800DD9A0(actor, lbl_80217B68);
    *(unsigned int *)(bytes + 0x17C) &= ~0x04000000;
    *(short *)(bytes + 0xFAC) = 200;
    fn_800FE8C0(actor, 1, 1);
}

extern void (*lbl_80217ACC[4])(void *actor);

void fn_80058C04(void *actor)
{
    lbl_80217ACC[((unsigned char *)actor)[0x91]](actor);
}

void fn_80058C3C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern unsigned int fn_8019D630(void);
    extern float fn_800E9358(void *, void *, float, float);
    extern const float lbl_801FAB88[], lbl_801FAB8C[], lbl_801FAB90[], lbl_801FAB94[], lbl_801FAB98[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned int delay;

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 0, 0, 1, 2);
        delay = (fn_8019D630() & 15) + 30;
        *(unsigned short *)(bytes + 0x9C) = *(unsigned short *)(bytes + 0x98) + delay;
        *(unsigned int *)(bytes + 0x8C) &= ~4u;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10;
        *(float *)(bytes + 0xA4) = lbl_801FAB88[0];
        bytes[0x92] = 1;
    case 1:
        fn_800E36CC(bytes);
        *(float *)(bytes + 0x70) += fn_800E9358(bytes + 0x60, target + 0x60, *(float *)(bytes + 0x70), step * lbl_801FAB8C[0]);
        while (*(float *)(bytes + 0x70) >= lbl_801FAB90[0])
            *(float *)(bytes + 0x70) -= lbl_801FAB94[0];
        while (*(float *)(bytes + 0x70) <= lbl_801FAB98[0])
            *(float *)(bytes + 0x70) += lbl_801FAB94[0];
        break;
    }
}

void fn_80058D94(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern const float lbl_801FAB9C[], lbl_801FABA0[], lbl_801FABA4[], lbl_801FABA8[], lbl_801FABAC[];
    extern const float lbl_801FABB0[], lbl_801FABB4[], lbl_801FABB8[], lbl_801FABC8[], lbl_801FABCC[], lbl_801FABD0[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned char *effect;
    float delta;

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 1, 0, 1, 2);
        *(unsigned int *)(bytes + 0x8C) &= ~4u;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10;
        *(float *)(bytes + 0x6C) = lbl_801FAB9C[0];
        *(float *)(bytes + 0xA4) = lbl_801FAB9C[0];
        *(float *)(bytes + 0xA8) = lbl_801FABA0[0];
        ++bytes[0x92];
    case 1:
        fn_800E36CC(bytes);
        *(float *)(bytes + 0x70) += fn_800E9358(bytes + 0x60, target + 0x60, *(float *)(bytes + 0x70), step * lbl_801FABA4[0]);
        while (*(float *)(bytes + 0x70) >= lbl_801FABA8[0])
            *(float *)(bytes + 0x70) -= lbl_801FABAC[0];
        while (*(float *)(bytes + 0x70) <= lbl_801FABB0[0])
            *(float *)(bytes + 0x70) += lbl_801FABAC[0];
        fn_800FE808(actor, step * lbl_801FABB4[0], *(float *)(bytes + 0x70));
        delta = *(float *)(target + 0x68) - *(float *)(bytes + 0x68);
        if (delta < lbl_801FAB9C[0])
            delta = -delta;
        if (delta <= lbl_801FABB8[0]) {
            fn_800FE8C0(actor, 1, 2);
            break;
        }
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) > (float)(*(unsigned short *)(bytes + 0x98) + 30)) {
            *(float *)(bytes + 0xA4) = lbl_801FAB9C[0];
            if (fn_8019D630() & 1) {
                fn_800FE8C0(actor, 1, 3);
                break;
            }
        }
        *(float *)(bytes + 0xA8) += step;
        if (*(float *)(bytes + 0xA8) > lbl_801FABC8[0]) {
            *(float *)(bytes + 0xA8) = lbl_801FAB9C[0];
            fn_80129E1C(actor, 0, 0);
            effect = fn_800C503C(0x22E, 1, *(void **)(bytes + 0x84), 0);
            if (effect) {
                *(unsigned int *)(effect + 0xD0) |= 0x2000;
                *(float *)(effect + 0x44) = lbl_801FABCC[0];
                *(float *)(effect + 0x98) = lbl_801FABD0[0];
            }
        }
        break;
    }
}

void fn_80059024(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80217BA0[];
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FABD4[], lbl_801FABD8[], lbl_801FABDC[], lbl_801FABE0[];
    extern const float lbl_801FABE4[], lbl_801FABE8[], lbl_801FABEC[], lbl_801FABF0[];
    extern const float lbl_801FABF4[], lbl_801FABF8[], lbl_801FABFC[], lbl_801FAC00[];
    extern const float lbl_801FAC04[], lbl_801FAC08[], lbl_801FAC0C[], lbl_801FAC10[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;

    switch (bytes[0x92]) {
    case 0:
        *(float *)(bytes + 0xA4) = lbl_801FABD4[0];
        ++bytes[0x92];
    case 1:
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) > lbl_801FABD8[0])
            ++bytes[0x92];
        break;
    case 2:
        fn_80129E1C(actor, 1, 0);
        fn_800E348C(bytes, 1, 0, 0x401, 0);
        *(unsigned int *)(bytes + 0x8C) |= 4;
        *(unsigned int *)(bytes + 0x7A8) &= ~0x10u;
        *(float *)(bytes + 0x6C) = lbl_801FABD4[0];
        if (*(float *)(bytes + 0x70) < lbl_801FABDC[0])
            *(float *)(bytes + 0x70) = lbl_801FABD4[0];
        else
            *(float *)(bytes + 0x70) = lbl_801FABE0[0];
        bytes[0x7E7] = 1;
        *(unsigned int *)(bytes + 0x7E8) = 0x80000100u;
        *(float *)(bytes + 0x7EC) = lbl_801FABE4[0];
        *(float *)(bytes + 0x7F0) = lbl_801FABD4[0];
        if (*(float *)(bytes + 0x70) <= lbl_801FABDC[0])
            *(unsigned int *)(bytes + 0x7E8) = 0x82000100u;
        else
            *(unsigned int *)(bytes + 0x7E8) = 0x81000100u;
        effect = fn_800C503C(0x242, 1, *(void **)(bytes + 0x84), 0);
        if (effect) {
            *(unsigned int *)(effect + 0xD0) |= 0x2000;
            *(float *)(effect + 0x44) = lbl_801FABE8[0];
            *(float *)(effect + 0x98) = lbl_801FABEC[0];
        }
        bytes[0x796] = 0;
        *(float *)(bytes + 0x7AC) = lbl_801FABF0[0];
        ++bytes[0x92];
    case 3:
        fn_800E36CC(bytes);
        if (bytes[0x796] == 0)
            fn_800DD9A0(actor, lbl_80217BA0);
        if (*(float *)(bytes + 0x7EC) > lbl_801FABD4[0]) {
            if (*(float *)(bytes + 0x7EC) > lbl_801FABF4[0])
                *(float *)(bytes + 0x7EC) += step * lbl_801FABF8[0];
            else
                *(float *)(bytes + 0x7EC) += step * lbl_801FABFC[0];
        } else {
            *(float *)(bytes + 0x7EC) += step * lbl_801FAC00[0];
            *(unsigned short *)(bytes + 0xD8) |= 4;
            *(float *)(bytes + 0x6C) += *(float *)(bytes + 0x7AC);
            *(float *)(bytes + 0x7AC) += step * lbl_801FAC04[0];
            if (*(float *)(bytes + 0x6C) > lbl_801FABE0[0])
                *(float *)(bytes + 0x6C) = lbl_801FABE0[0];
            fn_800FE808(actor, step * lbl_801FAC08[0], *(float *)(bytes + 0x70));
        }
        while (*(float *)(bytes + 0x6C) >= lbl_801FABE0[0])
            *(float *)(bytes + 0x6C) -= lbl_801FAC0C[0];
        while (*(float *)(bytes + 0x6C) <= lbl_801FAC10[0])
            *(float *)(bytes + 0x6C) += lbl_801FAC0C[0];
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) && bytes[0x7E7] == 0) {
            effect = fn_800C503C(0x242, 1, *(void **)(bytes + 0x84), 0);
            if (effect) {
                *(unsigned int *)(effect + 0xD0) |= 0x2000;
                *(float *)(effect + 0x44) = lbl_801FABD8[0];
                *(float *)(effect + 0x98) = lbl_801FABEC[0];
            }
            fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_800593B4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_800C503C(int, int, void *, int);
    extern float fn_800E93E8(float, float, float);
    extern void *fn_8019D610(void *, int);
    extern void fn_8019CAC0(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern const float lbl_801FAC14[], lbl_801FAC18[], lbl_801FAC1C[], lbl_801FAC20[];
    extern const float lbl_801FAC24[], lbl_801FAC28[], lbl_801FAC2C[], lbl_801FAC30[];
    extern const float lbl_801FAC34[], lbl_801FAC38[], lbl_801FAC3C[], lbl_801FAC40[];
    extern const float lbl_801FAC44[], lbl_801FAC48[], lbl_801FAC4C[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect, *model;
    float delta;
    float position[3];

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 0, 0, 1, 2);
        if (*(float *)(bytes + 0x70) < lbl_801FAC14[0]) {
            *(float *)(bytes + 0x70) = lbl_801FAC18[0];
            *(float *)(bytes + 0x2EC) = lbl_801FAC1C[0];
        } else {
            *(float *)(bytes + 0x70) = lbl_801FAC1C[0];
            *(float *)(bytes + 0x2EC) = lbl_801FAC18[0];
        }
        *(unsigned int *)(bytes + 0x17C) = (*(unsigned int *)(bytes + 0x17C) & ~0xF8000000u) | 0x04000000u;
        *(unsigned int *)(bytes + 0x8C) |= 0x8004;
        *(unsigned int *)(bytes + 0x7A8) &= ~0x10u;
        effect = fn_800C503C(0x242, 1, *(void **)(bytes + 0x84), 0);
        if (effect) {
            *(unsigned int *)(effect + 0xD0) |= 0x2000;
            *(float *)(effect + 0x44) = lbl_801FAC20[0];
            *(float *)(effect + 0x98) = lbl_801FAC24[0];
        }
        *(float *)(bytes + 0x7B0) = lbl_801FAC28[0];
        *(float *)(bytes + 0xA4) = lbl_801FAC18[0];
        *(float *)(bytes + 0xA8) = lbl_801FAC18[0];
        effect = fn_800C503C(0x22E, 0, *(void **)(bytes + 0x84), 0);
        *(void **)(bytes + 0xFE0) = effect;
        if (effect) {
            *(unsigned int *)(effect + 0xD0) |= 0x2000;
            *(float *)(effect + 0x44) = lbl_801FAC2C[0];
            *(float *)(effect + 0x238) = lbl_801FAC30[0];
            *(float *)(effect + 0x98) = lbl_801FAC34[0];
            *(short *)(effect + 0xD4) = -1;
        }
        ++bytes[0x92];
    case 1:
        delta = fn_800E93E8(*(float *)(bytes + 0x70), *(float *)(bytes + 0x2EC), step * lbl_801FAC38[0]);
        *(float *)(bytes + 0x70) += delta;
        while (*(float *)(bytes + 0x70) >= lbl_801FAC1C[0])
            *(float *)(bytes + 0x70) -= lbl_801FAC3C[0];
        while (*(float *)(bytes + 0x70) <= lbl_801FAC40[0])
            *(float *)(bytes + 0x70) += lbl_801FAC3C[0];
        if (delta == lbl_801FAC18[0]) {
            ++bytes[0x92];
            *(float *)(bytes + 0xA8) = lbl_801FAC18[0];
            if (*(float *)(bytes + 0x70) < lbl_801FAC14[0])
                *(float *)(bytes + 0x2EC) = lbl_801FAC1C[0];
            else
                *(float *)(bytes + 0x2EC) = lbl_801FAC18[0];
        }
    case 2:
        fn_800E36CC(bytes);
        model = fn_8019D610(*(void **)(bytes + 0x84), 0);
        *(float *)(model + 0x64) = *(float *)(bytes + 0x7B0);
        if (*(float *)(bytes + 0x7B0) < lbl_801FAC18[0])
            *(float *)(bytes + 0x7B0) += lbl_801FAC44[0];
        else
            *(float *)(bytes + 0x7B0) = lbl_801FAC18[0];
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) > lbl_801FAC48[0]) {
            effect = fn_800C503C(0x242, 1, *(void **)(bytes + 0x84), 0);
            if (effect) {
                *(unsigned int *)(effect + 0xD0) |= 0x2000;
                *(float *)(effect + 0x44) = lbl_801FAC20[0];
                *(float *)(effect + 0x98) = lbl_801FAC24[0];
            }
            fn_800067D0(*(signed char *)(bytes + 0x794), *(unsigned int *)(bytes + 0x8C) & 0x80000u,
                        bytes + 0x60, bytes + 0x6C, 0, position, 0, 0);
            if (*(void **)(bytes + 0xFE0)) {
                fn_8019CAC0(*(void **)(bytes + 0xFE0));
                *(void **)(bytes + 0xFE0) = 0;
            }
            ++bytes[0x92];
        } else if (bytes[0x92] == 2) {
            *(float *)(bytes + 0xA8) += step;
            if (*(float *)(bytes + 0xA8) > lbl_801FAC4C[0])
                bytes[0x92] = 1;
        }
        break;
    case 3:
        fn_800E36CC(bytes);
        model = fn_8019D610(*(void **)(bytes + 0x84), 0);
        *(float *)(model + 0x64) = *(float *)(bytes + 0x7B0);
        *(float *)(bytes + 0x7B0) -= lbl_801FAC44[0];
        if (*(float *)(bytes + 0x7B0) < lbl_801FAC28[0]) {
            *(unsigned int *)(bytes + 0x8C) &= ~4u;
            *(unsigned int *)(bytes + 0x8C) &= ~0x8000u;
            *(unsigned int *)(bytes + 0x7A8) |= 0x10;
            *(unsigned int *)(bytes + 0x17C) = (*(unsigned int *)(bytes + 0x17C) | 0xF8000000u) & ~0x04000000u;
            fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

extern void (*lbl_80217ADC[7])(unsigned char *actor);

void fn_800597E4(unsigned char *actor)
{
    *(unsigned int *)(actor + 0x8c) |= 4;
    *(unsigned int *)(actor + 0x17c) = (*(unsigned int *)(actor + 0x17c) | 0xf8000000) & ~0x04000000;
    lbl_80217ADC[actor[0x91]](actor);
}

void fn_8005983C(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FAC50[], lbl_801FAC54[], lbl_801FAC58[], lbl_801FAC5C[];
    extern const float lbl_801FAC60[], lbl_801FAC64[], lbl_801FAC68[], lbl_801FAC6C[];
    extern void fn_80059CA4(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_8019D768(float *, float *);
    extern void fn_80059D04(void *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    Vector position, copy;

    switch (bytes[0x92]) {
    case 0:
        if (*(unsigned int *)(bytes + 0x7A8) & 0x200)
            fn_80059CA4(actor);
        fn_800E348C(bytes, 2, 0, 5, 2);
        *(unsigned int *)(bytes + 0x8C) &= ~0x8000u;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10;
        bytes[0x830] = 0;
        if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
            *(float *)(bytes + 0x70) = lbl_801FAC50[0];
        else
            *(float *)(bytes + 0x70) = lbl_801FAC54[0];
        bytes[0x7E7] = 2;
        *(float *)(bytes + 0x7EC) = lbl_801FAC58[0];
        *(float *)(bytes + 0x7F0) = lbl_801FAC5C[0];
        *(unsigned int *)(bytes + 0x7E8) = 0x80000100;
        bytes[0x2C0] = 0;
        ++bytes[0x92];
    case 1:
        if (bytes[0x2C0] || (*(unsigned int *)(bytes + 0x174) & 0x20))
            bytes[0x92] = 2;
        else {
            fn_800067D0(*(signed char *)(bytes + 0x794),
                        *(unsigned int *)(bytes + 0x8C) & 0x80000u,
                        bytes + 0x60, bytes + 0x6C, 0, &position, 0, 0);
            copy = position;
            fn_8019D768((float *)&copy, (float *)&position);
            if (lbl_801FAC64[0] - step * lbl_801FAC60[0] < position.x ||
                step * lbl_801FAC60[0] > position.x)
                bytes[0x92] = 2;
        }
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) && bytes[0x7E7] == 0)
            bytes[0x92] = 2;
        fn_80059D04(actor);
        break;
    case 2:
        fn_800FE8C0(actor, 3, 0);
        break;
    }
    fn_800E36CC(bytes);
    if (*(float *)(bytes + 0x7EC) > lbl_801FAC50[0])
        *(float *)(bytes + 0x7EC) += step * lbl_801FAC68[0];
    else
        *(float *)(bytes + 0x7EC) += step * lbl_801FAC6C[0];
    fn_800FE808(actor, *(float *)(bytes + 0x7F0) * step, *(float *)(bytes + 0x70));
}

void fn_80059A80(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FAC70[], lbl_801FAC74[], lbl_801FAC78[], lbl_801FAC7C[];
    extern const float lbl_801FAC80[], lbl_801FAC84[], lbl_801FAC88[], lbl_801FAC8C[];
    extern void fn_80059CA4(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_8019D768(float *, float *);
    extern void fn_80059D04(void *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    Vector position, copy;

    *(float *)(bytes + 0x7EC) = step * lbl_801FAC70[0];
    switch (bytes[0x92]) {
    case 0:
        if (*(unsigned int *)(bytes + 0x7A8) & 0x200)
            fn_80059CA4(actor);
        fn_800E348C(bytes, 2, 0, 5, 2);
        *(unsigned int *)(bytes + 0x8C) &= ~0x8000u;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10;
        bytes[0x830] = 0;
        if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
            *(float *)(bytes + 0x70) = lbl_801FAC74[0];
        else
            *(float *)(bytes + 0x70) = lbl_801FAC78[0];
        *(float *)(bytes + 0x7BC) = lbl_801FAC74[0];
        *(float *)(bytes + 0x7B0) = *(float *)(bytes + 0x64);
        bytes[0x2C0] = 0;
        ++bytes[0x92];
    case 1:
        fn_800E36CC(bytes);
        *(float *)(bytes + 0x64) = *(float *)(bytes + 0x7B0) + *(float *)(bytes + 0x7BC);
        *(float *)(bytes + 0x7BC) += step * lbl_801FAC7C[0];
        if (*(float *)(bytes + 0x7BC) > lbl_801FAC80[0])
            *(float *)(bytes + 0x7BC) = lbl_801FAC80[0];
        *(float *)(bytes + 0x7F0) = lbl_801FAC84[0];
        fn_800FE808(actor, step * *(float *)(bytes + 0x7F0), *(float *)(bytes + 0x70));
        if (bytes[0x2C0] || (*(unsigned int *)(bytes + 0x174) & 0x20))
            ++bytes[0x92];
        else {
            fn_800067D0(*(signed char *)(bytes + 0x794),
                        *(unsigned int *)(bytes + 0x8C) & 0x80000u,
                        bytes + 0x60, bytes + 0x6C, 0, &position, 0, 0);
            copy = position;
            fn_8019D768((float *)&copy, (float *)&position);
            if (lbl_801FAC8C[0] - step * lbl_801FAC88[0] < position.x ||
                step * lbl_801FAC88[0] > position.x)
                ++bytes[0x92];
        }
        fn_80059D04(actor);
        break;
    case 2:
        fn_800FE8C0(actor, 3, 0);
        break;
    }
}

void fn_80059CA4(void *actor)
{
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *bytes = actor;
    void *effect;

    if (*(void **)(bytes + 0x834) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(bytes + 0x84), 0);
        *(void **)(bytes + 0x834) = effect;
        if (effect != 0)
            *(float *)((unsigned char *)effect + 0x98) = 2.5f;
    }
}

void fn_80059D04(void *actor)
{
    typedef struct {
        int kind;
        float position[3];
        unsigned int fields[10];
    } PositionRecord;
    extern const PositionRecord lbl_801FAC94;
    extern const float lbl_801FACCC[], lbl_801FACD0[], lbl_801FACD4[];
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800DD9A0(void *, void *);
    PositionRecord record = lbl_801FAC94;
    float position[3];
    unsigned char *matrix = fn_8019D610(*(void **)((unsigned char *)actor + 0x84), 0);

    position[0] = *(float *)(matrix + 0x60) + lbl_801FACCC[0];
    position[1] = *(float *)(matrix + 0x64) - lbl_801FACD0[0];
    position[2] = *(float *)(matrix + 0x68) + lbl_801FACD4[0];
    fn_801C8A50((float *)matrix, position, record.position);
    fn_800DD9A0(actor, &record);
}

void fn_80059DF8(void *actor)
{
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, void *);
    extern int fn_80129D10(int, int);
    extern void fn_8019BF80(int);
    extern void fn_800A1198(void *);
    extern unsigned char *lbl_803381B0;
    unsigned char *bytes = actor;
    float position[3];
    void *effect;
    unsigned char *context;

    fn_800067D0(*(signed char *)(bytes + 0x794),
                *(unsigned int *)(bytes + 0x8C) & 0x80000u,
                bytes + 0x60, bytes + 0x6C, 0, position, 0, 0);
    effect = fn_800C513C(0x120, 1, position);
    if (effect != 0)
        *(float *)((unsigned char *)effect + 0x9C) = 0.1f;
    context = lbl_803381B0;
    *(unsigned int *)(bytes + 0x8C) &= 0xFFFF6FFFu;
    *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
    if (*(unsigned int *)(context + 0xAA4) & 0x40000000u)
        fn_80129D10(0, 0x70);
    else
        fn_80129D10(0, 0x6F);
    fn_8019BF80(10);
    fn_800A1198(actor);
}

void fn_80059ECC(void* actor) {
}

void fn_80059ED0(void* actor) {
}

void fn_80059ED4(void* actor) {
}
