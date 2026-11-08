#include "include_asm.h"

void fn_80051CE4(unsigned char *a)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_80214860[][8];
    extern const unsigned char lbl_801FA5C0[];
    extern float lbl_802148C0[][4];
    extern unsigned char lbl_80214318[];
    extern const float lbl_801FA5D0[], lbl_801FA5D4[], lbl_801FA5D8[], lbl_801FA5DC[];
    extern const float lbl_801FA5E0[], lbl_801FA5E4[], lbl_801FA5E8[], lbl_801FA5EC[];
    extern const float lbl_801FA5F0[], lbl_801FA5F4[], lbl_801FA5F8[], lbl_801FA5FC[];
    extern const float lbl_801FA600[], lbl_801FA604[], lbl_801FA608[], lbl_801FA60C[];
    extern const float lbl_801FA610[], lbl_801FA618[], lbl_801FA61C[];
    extern const float lbl_801FA620[], lbl_801FA624[], lbl_801FA630[];
    extern int fn_8019D630(void);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800A1780(void *, void *, float);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8000DD44(unsigned char *);
    extern int fn_800FAC90(void *, int, float);
    extern float fn_800E93E8(float, float, float);
    extern float fn_800E9F74(float, int);
    extern void *fn_800C513C(int, int, float *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE664(void *, unsigned char *);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern void fn_800FAD58(int, void *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800E9668(void *, float *);
    extern void fn_800A26D0(void *);
    extern void fn_800FE8C0(void *, int, int);
    /* Partial actor layout for the fields initialized in state zero. */
    struct ResetFields {
        unsigned char pad0[0x9c];
        short count;
        unsigned char pad1[0xa4 - 0x9e];
        float timer, dust;
        unsigned char pad2[0x796 - 0xac];
        unsigned char hit;
        unsigned char pad3[0x7d2 - 0x797];
        unsigned char index;
        unsigned char pad4[0x830 - 0x7d3];
        unsigned char visibility;
        unsigned char pad5[0xfb4 - 0x831];
        unsigned short timer2;
    };
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    float limit = lbl_801FA5D0[0];
    int result = 0;
    float v[4];
    unsigned int attack[14];
    unsigned char *effect;
    float *position;
    float frame, degrees, angle_fraction;

    switch (a[0x92]) {
    case 0:
        a[0x7d3] = (fn_8019D630() & 3) * 4;
        if (lbl_801FA5C0[a[0x7d3]] & 1)
            fn_800E348C(a, 0xc, 0, 0x10, 4);
        else
            fn_800E348C(a, 0xd, 0, 0x10, 4);
        if (*(float *)(player + 0x68) > *(float *)(a + 0x68))
            *(float *)(a + 0x2ec) = lbl_801FA5D4[0];
        else
            *(float *)(a + 0x2ec) = lbl_801FA5D8[0];
        v[0] = lbl_801FA5D4[0];
        if (lbl_801FA5C0[a[0x7d3]] & 1)
            v[1] = lbl_801FA5DC[0];
        else
            v[1] = lbl_801FA5E0[0];
        if (*(float *)(a + 0x2ec) > lbl_801FA5E4[0])
            v[2] = lbl_801FA5E8[0];
        else
            v[2] = lbl_801FA5EC[0];
        fn_800A1780(a, v, lbl_801FA5F0[0]);
        {
            int zero = 0;
            ((struct ResetFields *)a)->visibility = 255;
            ((struct ResetFields *)a)->hit = zero;
            ((struct ResetFields *)a)->index = zero;
            ((struct ResetFields *)a)->timer = lbl_801FA5D4[0];
            ((struct ResetFields *)a)->dust = lbl_801FA5F4[0];
            ((struct ResetFields *)a)->timer2 = zero;
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
            *(short *)(a + 0x9c) = 0;
        else
            *(short *)(a + 0x9c) = 1;
        ++a[0x92];
        a[0x93] = 0;
        /* Fall through. */
    case 1:
        *(float *)(a + 0xa4) += step;
        if (*(float *)(a + 0xa4) >= lbl_801FA5E0[0]) {
            v[0] = lbl_801FA5D4[0];
            if (lbl_801FA5C0[a[0x7d3] + 1] & 1)
                v[1] = lbl_801FA5DC[0];
            else
                v[1] = lbl_801FA5E0[0];
            if (*(float *)(a + 0x2ec) > lbl_801FA5E4[0])
                v[2] = lbl_801FA5E8[0];
            else
                v[2] = lbl_801FA5EC[0];
            fn_800A1780(a, v, lbl_801FA5F0[0]);
            ++a[0x92];
        }
        /* Fall through. */
    case 2:
        if (fn_800E36CC(a)) {
            a[0x92] = 3;
        } else if (fn_8000DD44(a)) {
            if (fn_800FAC90(a, lbl_801FA5C0[a[0x7d3]] & 1, lbl_801FA5D0[0]) > 0 ||
                ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) && *(short *)(a + 0x9c)))
                a[0x92] = 3;
        }
        *(float *)(a + 0x70) += fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2ec), step * lbl_801FA5F8[0]);
        while (*(float *)(a + 0x70) >= lbl_801FA5D8[0])
            *(float *)(a + 0x70) -= lbl_801FA5FC[0];
        while (*(float *)(a + 0x70) <= lbl_801FA600[0])
            *(float *)(a + 0x70) += lbl_801FA5FC[0];
        *(float *)(a + 0xa8) = fn_800E9F74(*(float *)(a + 0xa8) + step, 2);
        if (*(float *)(a + 0xa8) >= lbl_801FA604[0]) {
            *(float *)(a + 0xa8) -= lbl_801FA604[0];
            v[0] = *(float *)(a + 0x60) + lbl_801FA5D4[0];
            v[1] = *(float *)(a + 0x64) + lbl_801FA608[0];
            v[2] = *(float *)(a + 0x68) + lbl_801FA5D4[0];
            effect = fn_800C513C(0x119, 1, v);
            if (effect) {
                effect[0x24c] = a[0x794];
                *(unsigned int *)(effect + 0x248) |= 0x40000;
                *(float *)(effect + 0x40) += lbl_802148C0[a[0x7d2]][0];
                *(float *)(effect + 0x44) += lbl_802148C0[a[0x7d2]][1];
                if (*(float *)(a + 0x70) < lbl_801FA5E4[0])
                    *(float *)(effect + 0x48) -= lbl_802148C0[a[0x7d2]][2];
                else
                    *(float *)(effect + 0x48) += lbl_802148C0[a[0x7d2]][2];
                *(float *)(effect + 0x5c) = lbl_801FA60C[0];
                if (*(float *)(a + 0x70) < lbl_801FA5E4[0]) {
                    degrees = lbl_801FA610[0];
                    angle_fraction = 0.000244140625f;
                    *(float *)(effect + 0x74) = -lbl_802148C0[a[0x7d2]][3] * degrees * angle_fraction;
                    *(float *)(effect + 0x7c) = lbl_802148C0[a[0x7d2]][3] * degrees * angle_fraction;
                } else {
                    degrees = lbl_801FA610[0];
                    angle_fraction = 0.000244140625f;
                    *(float *)(effect + 0x74) = lbl_802148C0[a[0x7d2]][3] * degrees * angle_fraction;
                    *(float *)(effect + 0x7c) = -lbl_802148C0[a[0x7d2]][3] * degrees * angle_fraction;
                }
                *(float *)(effect + 0x9c) = lbl_801FA618[0];
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                ++a[0x7d2];
            }
        }
        frame = *(float *)(a + 0xf4);
        if (lbl_801FA5C0[a[0x7d3]] & 1) {
            if (frame == lbl_801FA61C[0] || frame == lbl_801FA5E0[0])
                fn_80129E1C(a, 0xe, 0);
        } else {
            if (frame == lbl_801FA61C[0] || frame == lbl_801FA620[0])
                fn_80129E1C(a, 0xf, 0);
        }
        break;
    case 3:
        fn_80129E1C(a, 0, 0);
        if (a[0x93] == 0) {
            a[0x105f] = result;
            *(float *)(a + 0x70) = *(float *)(a + 0x2ec);
        }
        a[0x796] = result;
        fn_800FE664(a, lbl_80214860[lbl_801FA5C0[a[0x7d3]]]);
        ++a[0x7d0];
        a[0x830] = 0xf0;
        ++a[0x92];
        /* Fall through. */
    case 4:
        position = (float *)(a + 0x268);
        if (fn_800FE6DC(a, lbl_80214860[lbl_801FA5C0[a[0x7d3]]], a[0x796])) {
            if (a[0x94] == 0x81)
                limit *= lbl_801FA624[0];
            result = fn_800FAC90(a, lbl_801FA5C0[a[0x7d3]], limit);
            if (result > 0) {
                if (a[0x796] == 0)
                    fn_800FAD58(result, a);
                a[0x796] = 1;
                if (++a[0x105f] > 3)
                    fn_800FE8D8(a, 1, 2, 4, lbl_801FA5C0[a[0x7d3]]);
            } else if (result < 0) {
                __builtin_memcpy(attack, lbl_80214318 + lbl_801FA5C0[a[0x7d3]] * 56, 56);
                attack[13] |= 0x100;
                fn_800DD9A0(a, attack);
            }
        }
        if ((a[0x7d3] & 3) == 3 &&
            (float)(int)lbl_80214860[lbl_801FA5C0[a[0x7d3]]][1] < *(float *)(a + 0xf4))
            a[0x830] = 0;
        fn_800E9668(a, position);
        if (fn_800E36CC(a)) {
            if (a[0x796] == 0)
                *(float *)(a + 0x7c8) += lbl_801FA630[0];
            a[0x796] = 0;
            if (a[0x94] == 0x81)
                limit *= lbl_801FA624[0];
            result = fn_800FAC90(a, lbl_801FA5C0[a[0x7d3]], limit);
            if (result == 0) {
                if (a[0x1041] == 1)
                    fn_800A26D0(a);
                a[0x830] = result;
                fn_800FE8D8(a, 1, 1, 1, 0);
            } else {
                if (++a[0x93] > 3) {
                    if (a[0x105f] > 3) {
                        fn_800FE8C0(a, 1, 7);
                    } else {
                        if (a[0x1041] == 1)
                            fn_800A26D0(a);
                        a[0x830] = 0;
                        if (*(float *)(a + 0x64) > *(float *)(a + 0x2d4) + lbl_801FA620[0] && a[0x7e7] == 0)
                            a[0x7e7] |= 1;
                        if (*(float *)(a + 0x64) > *(float *)(a + 0x2d4) + lbl_801FA620[0] && a[0x7e7] == 0)
                            fn_800FE8C0(a, 1, 8);
                        else if (a[0x1042])
                            fn_800FE8C0(a, 1, 0);
                        else
                            fn_800FE8D8(a, 1, 1, 1, 0);
                    }
                } else {
                    a[0x92] = 2;
                    ++a[0x7d3];
                }
            }
        }
        break;
    }
}

void fn_800526C4(unsigned char *a)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    float frame = *(float *)(lbl_803381B0 + 0x52484);
    int variant = *(unsigned short *)(a + 0x98) & 7;

    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 3, variant, 0, 3);
        a[0x7e7] = 1;
        if (*(float *)(a + 0x70) < 1.5707964f)
            *(float *)(a + 0x70) = 0.0f;
        else
            *(float *)(a + 0x70) = 3.1415927f;
        *(float *)(a + 0x7ec) = 12.0f;
        *(float *)(a + 0x7f0) = 8.0f;
        *(unsigned int *)(a + 0x7e8) = 0x80000100u;
        if (*(float *)(a + 0x70) <= 1.5707964f)
            *(unsigned int *)(a + 0x7e8) = 0x82000100u;
        else
            *(unsigned int *)(a + 0x7e8) = 0x81000100u;
        a[0x92]++;
        /* Fall through to the first movement update. */
    case 1:
        fn_800E36CC(a);
        fn_800FE808(a, *(float *)(a + 0x7f0) * frame, *(float *)(a + 0x70));
        if (*(float *)(a + 0x7ec) > 0.0f)
            *(float *)(a + 0x7ec) += frame * 1.4f;
        if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4) && a[0x7e7] == 0) {
            /* Preserve both observed threshold checks and the intervening flag store. */
            if (*(float *)(a + 0x64) > *(float *)(a + 0x2d4) + 20.0f)
                a[0x7e7] |= 1;
            if (*(float *)(a + 0x64) > *(float *)(a + 0x2d4) + 20.0f && a[0x7e7] == 0)
                fn_800FE8C0(a, 1, 8);
            else if (a[0x1042])
                fn_800FE8C0(a, 1, 0);
            else
                fn_800FE8D8(a, 1, 1, 1, 0);
        }
        break;
    }
}

void fn_800528A8(unsigned char *a)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_80214510[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800A26D0(void *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    float frame = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;

    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 3, 0, 0x10, 6);
        if (*(float *)(player + 0x68) > *(float *)(a + 0x68))
            *(float *)(a + 0x70) = 0.0f;
        else
            *(float *)(a + 0x70) = 3.1415927f;
        a[0x7e7] = 1;
        *(float *)(a + 0x7ec) = 12.8f;
        *(float *)(a + 0x7f0) = -5.6f;
        *(unsigned int *)(a + 0x7e8) = 0x80000101u;
        if (*(float *)(a + 0x70) <= 1.5707964f)
            *(unsigned int *)(a + 0x7e8) = 0x82000101u;
        else
            *(unsigned int *)(a + 0x7e8) = 0x81000101u;
        a[0x92]++;
    case 1:
        if (*(float *)(a + 0x7ec) > 0.0f)
            *(float *)(a + 0x7ec) += frame * 1.4f;
        else
            *(float *)(a + 0x7ec) += frame * 0.7f;
        fn_800FE808(a, *(float *)(a + 0x7f0) * frame, *(float *)(a + 0x70));
        if (*(float *)(a + 0xf4) > 10.0f)
            a[0x92]++;
        fn_800E36CC(a);
        break;
    case 2:
        fn_800E348C(a, 0x16, 0, 0x11, 6);
        a[0x92]++;
    case 3:
        if (*(float *)(a + 0x7ec) > 0.0f)
            *(float *)(a + 0x7ec) += frame * 1.4f;
        else
            *(float *)(a + 0x7ec) += frame * 0.7f;
        fn_800FE808(a, *(float *)(a + 0x7f0) * frame, *(float *)(a + 0x70));
        if (*(float *)(a + 0x7ec) <= frame * 6.0f)
            a[0x92]++;
        fn_800E36CC(a);
        break;
    case 4:
        *(float *)(a + 0x7ec) = frame * 1.8f;
        if (fn_800E36CC(a))
            a[0x92]++;
        break;
    case 5:
        fn_800E348C(a, 0x17, 0, 0x10, 6);
        a[0x92]++;
    case 6:
        *(float *)(a + 0x7ec) += frame * 1.4f;
        if (fn_800E36CC(a))
            a[0x92]++;
        break;
    case 7:
        fn_800E348C(a, 0x18, 0, 0x10, 6);
        fn_80129E1C(a, 2, 0);
        fn_80129E1C(a, 0xd, 0);
        *(unsigned int *)(a + 0x8c) &= ~0x8000u;
        a[0x796] = 0;
        *(float *)(a + 0x7f0) = 12.0f;
        a[0x92]++;
    case 8:
        if (a[0x796] == 0)
            fn_800DD9A0(a, lbl_80214510);
        else
            *(unsigned int *)(a + 0x8c) |= 0x8000u;
        *(float *)(a + 0x7ec) += frame * 1.4f;
        fn_800FE808(a, *(float *)(a + 0x7f0) * frame, *(float *)(a + 0x70));
        fn_800E36CC(a);
        break;
    }
    if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4) && a[0x7e7] == 0) {
        *(unsigned int *)(a + 0x8c) |= 0x8000u;
        if (a[0x1041] == 1)
            fn_800A26D0(a);
        fn_800FE8D8(a, 1, 1, 1, 0);
    }
}

void fn_80052C64(void *actor, float *matrix, float *first, float *second)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    extern float fn_800E9124(float *, float *);
    unsigned char *a = actor;
    unsigned char *child;
    float v[3];
    int kind, variant;
    float angle;

    fn_801C8A50(matrix, first, v);
    fn_801C8CA8(v, v, *(float *)(a + 0x80));
    kind = 0x162013;
    if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) &&
        lbl_803381B0[0x52453])
        kind = 0x162017;
    if (a[0x95] == 2) {
        kind = 0x162017;
        variant = 0xb0;
    } else {
        variant = 0xbb;
    }
    child = fn_8009F4E8(-1, kind, variant, 0, 0.0f, 255,
                        *(float *)(a + 0x60) + v[0],
                        *(float *)(a + 0x64) + v[1],
                        *(float *)(a + 0x68) + v[2],
                        0x202, a[0x831], a[0x794]);
    if (child) {
        *(unsigned int *)(child + 0x7a8) &= ~1U;
        fn_801C8A50(matrix, second, v);
        fn_801C8CA8(v, v, *(float *)(a + 0x80));
        v[0] += *(float *)(a + 0x60);
        v[1] += *(float *)(a + 0x64);
        v[2] += *(float *)(a + 0x68);
        *(void **)(child + 0x7a4) = actor;
        angle = -fn_800E9124((float *)(child + 0x60), v);
        *(float *)(child + 0x6c) = angle;
        *(float *)(child + 0x70) = 0.0f;
        *(float *)(child + 0x74) = 0.0f;
        *(float *)(child + 0x2d4) = -32000.0f;
    }
}

void fn_80052DE0(unsigned char *a)
{
    typedef struct Vec { float x, y, z; } Vec;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_80052C64(void *, float *, float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FA684[], lbl_801FA688[], lbl_801FA68C[];
    extern const float lbl_801FA690[], lbl_801FA694[], lbl_801FA698[], lbl_801FA69C[];
    extern const float lbl_801FA6A0[], lbl_801FA6A4[], lbl_801FA6A8[], lbl_801FA6AC[], lbl_801FA6B0[];
    float matrix[12];
    Vec first, second, rotation;
    unsigned char *effect;
    float frame = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;

    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 0x87, 0, 0, 4);
        if (*(float *)(player + 0x68) > *(float *)(a + 0x68))
            *(float *)(a + 0x70) = lbl_801FA684[0];
        else
            *(float *)(a + 0x70) = lbl_801FA688[0];
        *(float *)(a + 0xa4) = lbl_801FA684[0];
        ++a[0x92];
        /* Fall through. */
    case 1:
        if (fn_800E36CC(a))
            ++a[0x92];
        break;
    case 2:
        fn_800E348C(a, 0x88, 0, 0, 6);
        if (a[0x95] == 1) {
            *(unsigned int *)(a + 0x17c) &= ~0x8000u;
            *(unsigned int *)(a + 0x17c) |= 0x4000u;
        } else {
            *(unsigned int *)(a + 0x17c) &= ~0x2000u;
            *(unsigned int *)(a + 0x17c) |= 0x1000u;
        }
        *(float *)(a + 0xa4) = lbl_801FA684[0];
        ++a[0x92];
        /* Fall through. */
    case 3:
        if (fn_800E36CC(a))
            ++a[0x92];
        break;
    case 4:
        *(float *)(a + 0xa4) += frame;
        if (*(float *)(a + 0xa4) > lbl_801FA68C[0])
            ++a[0x92];
        break;
    case 5:
        fn_800E348C(a, 0x8e, 0, 0, 2);
        fn_80129E1C(a, 0x17, 0);
        effect = fn_800C503C(0x128, 1, *(void **)(a + 0x84), 8);
        if (effect) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x40) = lbl_801FA690[0];
            *(float *)(effect + 0x48) = lbl_801FA694[0];
            *(float *)(effect + 0x5c) = lbl_801FA698[0];
            *(float *)(effect + 0x9c) = lbl_801FA69C[0];
            *(unsigned short *)(effect + 0xd4) = 10;
        }
        rotation = *(Vec *)(a + 0x6c);
        fn_800F89C4(matrix, &rotation);
        /* Both variants share these offsets; retain the original variant test. */
        if (a[0x95] == 1) {
            first.x = lbl_801FA6A0[0];
            first.y = lbl_801FA6A4[0];
            first.z = lbl_801FA6A8[0];
            second.x = first.x;
            second.y = first.y;
            second.z = first.z + lbl_801FA6AC[0];
        } else {
            first.x = lbl_801FA6A0[0];
            first.y = lbl_801FA6A4[0];
            first.z = lbl_801FA6A8[0];
            second.x = first.x;
            second.y = first.y;
            second.z = first.z + lbl_801FA6AC[0];
        }
        fn_80052C64(a, matrix, &first.x, &second.x);
        ++a[0x92];
        /* Fall through. */
    case 6:
        if (fn_800E36CC(a))
            ++a[0x92];
        break;
    case 7:
        *(float *)(a + 0xa4) += frame;
        if (*(float *)(a + 0xa4) > lbl_801FA6B0[0])
            ++a[0x92];
        break;
    case 8:
        fn_800E348C(a, 0x8b, 0, 0, 2);
        *(float *)(a + 0xa4) = lbl_801FA684[0];
        ++a[0x92];
        /* Fall through. */
    case 9:
        if (fn_800E36CC(a))
            ++a[0x92];
        break;
    case 10:
        fn_800E348C(a, 0x8c, 0, 0, 2);
        if (a[0x95] == 1) {
            *(unsigned int *)(a + 0x17c) |= 0x8000u;
            *(unsigned int *)(a + 0x17c) &= ~0x4000u;
        } else {
            *(unsigned int *)(a + 0x17c) |= 0x2000u;
            *(unsigned int *)(a + 0x17c) &= ~0x1000u;
        }
        ++a[0x92];
        /* Fall through. */
    case 11:
        if (fn_800E36CC(a)) {
            if (a[0x94] == 0xae)
                fn_800FE8C0(a, 1, 1);
            else
                fn_800FE8D8(a, 1, 1, 1, 0);
        }
        break;
    }
}
