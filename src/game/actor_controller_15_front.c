#include "include_asm.h"

void fn_8005D778(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FAFC0[], lbl_801FAFC4[];
    extern void (*lbl_80217E80[])(void *);
    extern unsigned char lbl_80217EC0[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    unsigned char *context = lbl_803381B0;
    float floor;

    *(float *)(a + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0) {
        if ((*(unsigned int *)(a + 0x90) & 0xFFFF0000) != 0x01050000 &&
            *(float *)(a + 0x64) > *(float *)(a + 0x2E0)) {
            *(float *)(a + 0x260) = *(float *)(a + 0x2E0);
            *(float *)(a + 0x64) = *(float *)(a + 0x2E0);
        }
        floor = *(float *)(a + 0x2D4) + lbl_801FAFC0[0];
        if (*(float *)(a + 0x64) < floor &&
            (*(unsigned int *)(a + 0x2FC) & 0xFF000000) != 0x7F000000 &&
            (*(unsigned int *)(a + 0x90) & 0xFFFF0000) != 0x01050000) {
            *(float *)(a + 0x260) = floor;
            *(float *)(a + 0x64) = floor;
            *(unsigned int *)(a + 0x7E8) = 0;
            *(float *)(a + 0x7EC) = lbl_801FAFC4[0];
            *(float *)(a + 0x7F0) = lbl_801FAFC4[0];
            a[0x7E7] = 0;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000))
            lbl_80217E80[a[0x90]](actor);
        else
            a[0x830] = 0;
        *(float *)(a + 0x60) = lbl_801FAFC4[0];
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(a + 0x7A8) & 0x10))
            fn_800DD9A0(actor, lbl_80217EC0);
        fn_800DD4C4(actor);
    }
}

void fn_8005D8F8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float func_801B5C1C(float);
    extern const float lbl_801FAFC8[], lbl_801FAFCC[], lbl_801FAFD0[], lbl_801FAFD4[];
    extern const float lbl_801FAFD8[], lbl_801FAFDC[], lbl_801FAFE0[], lbl_801FAFE4[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if (*(short *)(bytes + 0x6EA) == 0) {
        if ((*(unsigned int *)(bytes + 0x7A8) & 0x2000) &&
            bytes[0x95] == 1 &&
            *(float *)(bytes + 0xB0) <= lbl_801FAFC8[0]) {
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
            *(float *)(bytes + 0xAC) += step * lbl_801FAFCC[0];
            while (*(float *)(bytes + 0xAC) >= lbl_801FAFD0[0])
                *(float *)(bytes + 0xAC) -= lbl_801FAFD4[0];
            while (*(float *)(bytes + 0xAC) <= lbl_801FAFD8[0])
                *(float *)(bytes + 0xAC) += lbl_801FAFD4[0];
            *(float *)(bytes + 0x78) = func_801B5C1C(*(float *)(bytes + 0xAC)) * lbl_801FAFDC[0] * step + lbl_801FAFE0[0];
            *(float *)(bytes + 0x7C) = func_801B5C1C(*(float *)(bytes + 0xAC)) * lbl_801FAFE4[0] * step + lbl_801FAFE0[0];
            *(float *)(bytes + 0x80) = func_801B5C1C(*(float *)(bytes + 0xAC)) * lbl_801FAFDC[0] * step + lbl_801FAFE0[0];
        }
    }
}

void fn_8005DAB0(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800A0740(void *, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_80217EF8[];
    unsigned char *a = actor;

    *(unsigned int *)(a + 0x8C) &= ~0x700u;
    *(short *)(a + 0x832) = 10;
    *(float *)(a + 0x2E8) = 100.0f;
    fn_800DD9A0(actor, lbl_80217EF8);
    fn_800A0740(actor, 0);
    fn_800E348C(a, 0, 0, 0x11, 0);
    if (a[0x95] == 1) {
        fn_800FE8C0(actor, 1, 2);
        *(float *)(a + 0x7CC) = 540.0f;
    } else if (a[0x95] == 0) {
        *(Position *)(a + 0x7B8) = *(Position *)(a + 0x60);
        fn_800FE8C0(actor, 1, 1);
    } else {
        *(Position *)(a + 0x7B8) = *(Position *)(a + 0x60);
        fn_800FE8C0(actor, 1, 0);
    }
}

void fn_8005DBC0(void *actor)
{
    extern void (*lbl_80217E9C[])(void *);
    lbl_80217E9C[((unsigned char *)actor)[0x91]](actor);
}

void fn_8005DBF8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    float scale = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 0, 0, 0x11, 6);
        *(float *)(a + 0x7C8) = (float)(a[0x95] - 2) * 12.0f;
        a[0x92]++;
    case 1:
        fn_800E36CC(a);
        *(float *)(a + 0x7C8) -= scale;
        if (*(float *)(a + 0x7C8) <= 0.0f)
            fn_800FE8C0(a, 1, 1);
        break;
    }
}

void fn_8005DCE4(void *actor)
{
    typedef struct { float v[3]; } Vector;
    extern unsigned char *lbl_803381B0;
    extern const Vector lbl_801FB000;
    extern const float lbl_801FB00C[], lbl_801FB010[], lbl_801FB014[], lbl_801FB018[];
    extern const float lbl_801FB01C[], lbl_801FB020[], lbl_801FB024[], lbl_801FB028[];
    extern const float lbl_801FB02C[], lbl_801FB030[], lbl_801FB034[], lbl_801FB038[];
    extern const float lbl_801FB03C[], lbl_801FB040[], lbl_801FB044[], lbl_801FB048[], lbl_801FB04C[];
    extern unsigned char lbl_80217FD8[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern float fn_801C8D4C(float *, float *);
    extern float func_801B5478(float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    Vector axis = lbl_801FB000;
    Vector direction;
    float dot, floor;

    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 0, 0, 0x11, 6);
        *(float *)(a + 0xA4) = lbl_801FB00C[0];
        *(float *)(a + 0x7AC) = -*(float *)(a + 0x6C) + lbl_801FB014[0];
        while (*(float *)(a + 0x7AC) >= lbl_801FB014[0])
            *(float *)(a + 0x7AC) -= lbl_801FB018[0];
        while (*(float *)(a + 0x7AC) <= lbl_801FB01C[0])
            *(float *)(a + 0x7AC) += lbl_801FB018[0];
        *(float *)(a + 0x7B0) = lbl_801FB020[0];
        a[0x92]++;
    case 1:
        if (*(float *)(a + 0x6C) < lbl_801FB024[0]) {
            *(float *)(a + 0x6C) += lbl_801FB028[0];
            if (*(float *)(a + 0x6C) > lbl_801FB02C[0])
                *(float *)(a + 0x6C) = lbl_801FB024[0];
        } else if (*(float *)(a + 0x6C) > lbl_801FB024[0]) {
            *(float *)(a + 0x6C) -= lbl_801FB028[0];
            if (*(float *)(a + 0x6C) < lbl_801FB02C[0])
                *(float *)(a + 0x6C) = lbl_801FB024[0];
        }
        while (*(float *)(a + 0x6C) >= lbl_801FB014[0])
            *(float *)(a + 0x6C) -= lbl_801FB018[0];
        while (*(float *)(a + 0x6C) <= lbl_801FB01C[0])
            *(float *)(a + 0x6C) += lbl_801FB018[0];
        if (*(float *)(a + 0x6C) == lbl_801FB024[0])
            a[0x92]++;
        break;
    case 2:
        fn_800FE808(a, scale * lbl_801FB030[0], *(float *)(a + 0x70));
        *(float *)(a + 0x64) += *(float *)(a + 0x7B0) * scale;
        *(float *)(a + 0x7B0) += scale * lbl_801FB034[0];
        *(float *)(a + 0x7B0) -= scale * lbl_801FB038[0];
        fn_801C8C84((float *)(a + 0x60), (float *)(a + 0x25C), direction.v);
        fn_800EA3D0(direction.v, direction.v);
        dot = fn_801C8D4C(axis.v, direction.v);
        if (dot < lbl_801FB010[0]) dot = lbl_801FB010[0];
        if (dot > lbl_801FB03C[0]) dot = lbl_801FB03C[0];
        if (*(float *)(a + 0x260) - *(float *)(a + 0x64) > lbl_801FB040[0])
            *(float *)(a + 0x6C) = func_801B5478(dot);
        else
            *(float *)(a + 0x6C) = -func_801B5478(dot);
        if (*(float *)(a + 0x70) > lbl_801FB040[0])
            *(float *)(a + 0x6C) = -*(float *)(a + 0x6C) + lbl_801FB014[0];
        while (*(float *)(a + 0x6C) >= lbl_801FB014[0])
            *(float *)(a + 0x6C) -= lbl_801FB018[0];
        while (*(float *)(a + 0x6C) <= lbl_801FB01C[0])
            *(float *)(a + 0x6C) += lbl_801FB018[0];
        floor = *(float *)(a + 0x2D4) + lbl_801FB044[0] + lbl_801FB048[0];
        if (*(float *)(a + 0x64) < floor) {
            *(float *)(a + 0x64) = floor;
            a[0x92]++;
        } else
            fn_800DD9A0(a, lbl_80217FD8);
        break;
    case 3:
        if (*(float *)(a + 0x6C) > lbl_801FB040[0]) {
            *(float *)(a + 0x6C) -= lbl_801FB04C[0];
            if (*(float *)(a + 0x6C) <= lbl_801FB040[0]) {
                *(float *)(a + 0x6C) = lbl_801FB040[0];
                *(float *)(a + 0xA4) = lbl_801FB00C[0];
                a[0x92]++;
            }
        } else if (*(float *)(a + 0x6C) < lbl_801FB040[0]) {
            *(float *)(a + 0x6C) += lbl_801FB04C[0];
            if (*(float *)(a + 0x6C) >= lbl_801FB040[0]) {
                *(float *)(a + 0x6C) = lbl_801FB040[0];
                *(float *)(a + 0xA4) = lbl_801FB00C[0];
                a[0x92]++;
            }
        }
        fn_800DD9A0(a, lbl_80217FD8);
        break;
    case 4:
        *(float *)(a + 0xA4) -= scale;
        if (*(float *)(a + 0xA4) <= lbl_801FB040[0])
            fn_800FE8C0(a, 1, 1);
        break;
    }
    fn_800E36CC(a);
}

void fn_8005E190(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    float scale = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 0, 0, 0x11, 6);
        a[0x92]++;
    case 1:
        fn_800E36CC(a);
        *(float *)(a + 0x64) += *(float *)(a + 0x7BC) * scale;
        fn_800FE808(a, *(float *)(a + 0x7C0) * scale, *(float *)(a + 0x70));
        *(float *)(a + 0x7C0) -= scale;
        if (*(float *)(a + 0x7C0) < 5.0f) {
            *(float *)(a + 0x6C) = 0.0f;
            fn_800FE8C0(a, 1, 3);
        }
        break;
    }
}

void fn_8005E26C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern unsigned int fn_8019D630(void);
    extern float fn_8019D6A4(void);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    int random0, count0, random1, count1, random2, count2, random3, count3;

    /* Keep conversion arithmetic and final timer results in separate FPRs. */

    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 0, 0, 1, 6);
        random0 = fn_8019D630() & 15;
        count0 = *(unsigned short *)(a + 0x98) + 5;
        {
            register float numerator0 asm("fr0");
            register float timer0 asm("fr13");
            numerator0 = (random0 + count0) * 10.0f + 480.0f;
            timer0 = numerator0 / 3.0f;
            *(float *)(a + 0xA4) = timer0;
        }
        random1 = fn_8019D630() & 15;
        count1 = *(unsigned short *)(a + 0x98) + 5;
        {
            register float numerator1 asm("fr0");
            register float timer1 asm("fr13");
            numerator1 = (random1 + count1) * 2.0f;
            timer1 = numerator1 * 0.5f;
            *(float *)(a + 0xA8) = timer1;
        }
        a[0x92]++;
        /* fall through */
    case 1:
        if (*(float *)(a + 0x68) >= *(float *)(player + 0x68))
            *(float *)(a + 0x2EC) = 3.1415927f;
        else
            *(float *)(a + 0x2EC) = 0.0f;
        a[0x92]++;
        /* fall through */
    case 2:
        *(float *)(a + 0x70) += fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2EC), 0.13962634f);
        while (*(float *)(a + 0x70) >= 3.1415927f)
            *(float *)(a + 0x70) -= 6.2831855f;
        while (*(float *)(a + 0x70) <= -3.1415927f)
            *(float *)(a + 0x70) += 6.2831855f;
        fn_800FE808(a, step * 4.0f, *(float *)(a + 0x70));
        if (*(unsigned int *)(a + 0x174) & 0x20)
            *(float *)(a + 0x64) += 6.0f;
        if (*(float *)(player + 0x64) + 300.0f > *(float *)(a + 0x64)) {
            *(float *)(a + 0x64) += fn_8019D6A4() * 1.5f;
            if (*(float *)(player + 0x64) > *(float *)(a + 0x64))
                *(float *)(a + 0x64) += 1.5f;
        } else {
            *(float *)(a + 0x64) -= fn_8019D6A4() * 1.5f;
            if (*(float *)(player + 0x64) < *(float *)(a + 0x64))
                *(float *)(a + 0x64) -= 1.5f;
        }
        *(float *)(a + 0xA8) -= step;
        if (*(float *)(a + 0xA8) <= 0.0f) {
            random2 = fn_8019D630() & 7;
            count2 = *(unsigned short *)(a + 0x98) + 5;
            {
                register float numerator2 asm("fr0");
                register float timer2 asm("fr13");
                numerator2 = (random2 + count2) * 2.0f;
                timer2 = numerator2 * 0.5f;
                *(float *)(a + 0xA8) = timer2;
            }
            *(float *)(a + 0x7B4) = (int)(fn_8019D630() & 7) + 4.0f;
            a[0x92]++;
        }
        break;
    case 3:
        fn_800FE808(a, *(float *)(a + 0x7B4) * step, *(float *)(a + 0x70));
        *(float *)(a + 0xA8) -= step;
        if (*(float *)(a + 0xA8) <= 0.0f) {
            random3 = fn_8019D630() & 15;
            count3 = *(unsigned short *)(a + 0x98) + 5;
            {
                register float numerator3 asm("fr0");
                register float timer3 asm("fr13");
                numerator3 = (random3 + count3) * 2.0f;
                timer3 = numerator3 * 0.5f;
                *(float *)(a + 0xA8) = timer3;
            }
            a[0x92] = 1;
        }
        break;
    }
    fn_800E36CC(a);
    if (*(float *)(a + 0x6C) > 0.0f) {
        *(float *)(a + 0x6C) -= 0.08f;
        while (*(float *)(a + 0x6C) >= 3.1415927f)
            *(float *)(a + 0x6C) -= 6.2831855f;
        while (*(float *)(a + 0x6C) <= -3.1415927f)
            *(float *)(a + 0x6C) += 6.2831855f;
        if (*(float *)(a + 0x6C) < 0.0f)
            *(float *)(a + 0x6C) = 0.0f;
    } else if (*(float *)(a + 0x6C) < 0.0f) {
        *(float *)(a + 0x6C) += 0.08f;
        while (*(float *)(a + 0x6C) >= 3.1415927f)
            *(float *)(a + 0x6C) -= 6.2831855f;
        while (*(float *)(a + 0x6C) <= -3.1415927f)
            *(float *)(a + 0x6C) += 6.2831855f;
        if (*(float *)(a + 0x6C) > 0.0f)
            *(float *)(a + 0x6C) = 0.0f;
    }
    *(float *)(a + 0xA4) -= step;
    *(float *)(a + 0x7CC) -= step;
    if (*(float *)(a + 0x7CC) <= 0.0f)
        fn_800FE8C0(a, 3, 0);
    else if (*(float *)(a + 0xA4) < 0.0f)
        fn_800FE8C0(a, 1, 4);
    else if (!(*(unsigned int *)(a + 0x174) & 0x80))
        fn_800FE8C0(a, 1, 6);
}

void fn_8005E814(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_80217F68[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern unsigned int fn_8019D630(void);
    extern float fn_800E9124(float *, float *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float matrix[12];
    Vector movement, rotation;
    float desired;
    int random;
    int count;

    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 0, 0, 5, 3);
        random = fn_8019D630() & 15;
        count = *(unsigned short *)(a + 0x98) + 2;
        *(float *)(a + 0xA4) = (random + count) * 4.0f;
        *(unsigned int *)(a + 0x8C) |= 0x800000u;
        movement = *(Vector *)(player + 0x60);
        movement.y += 110.0f;
        desired = -fn_800E9124((float *)(a + 0x60), (float *)&movement);
        *(float *)(a + 0x6C) += fn_800E93E8(*(float *)(a + 0x6C), desired, 3.1415927f);
        while (*(float *)(a + 0x6C) >= 3.1415927f)
            *(float *)(a + 0x6C) -= 6.2831855f;
        while (*(float *)(a + 0x6C) <= -3.1415927f)
            *(float *)(a + 0x6C) += 6.2831855f;
        if (*(float *)(a + 0x6C) < 1.5707964f && *(float *)(a + 0x6C) > -1.5707964f)
            *(float *)(a + 0x2EC) = 0.0f;
        else {
            *(float *)(a + 0x2EC) = 3.1415927f;
            *(float *)(a + 0x6C) = 3.1415927f - *(float *)(a + 0x6C);
        }
        while (*(float *)(a + 0x6C) >= 3.1415927f)
            *(float *)(a + 0x6C) -= 6.2831855f;
        while (*(float *)(a + 0x6C) <= -3.1415927f)
            *(float *)(a + 0x6C) += 6.2831855f;
        *(float *)(a + 0x7B4) = 15.0f;
        a[0x92]++;
        /* fall through */
    case 1:
        fn_800E36CC(a);
        *(float *)(a + 0x70) += fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2EC), 0.13962634f);
        while (*(float *)(a + 0x70) >= 3.1415927f)
            *(float *)(a + 0x70) -= 6.2831855f;
        while (*(float *)(a + 0x70) <= -3.1415927f)
            *(float *)(a + 0x70) += 6.2831855f;
        movement.y = movement.x = 0.0f;
        movement.z = *(float *)(a + 0x7B4) * step;
        rotation = *(Vector *)(a + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
        *(float *)(a + 0x60) += movement.x;
        *(float *)(a + 0x64) += movement.y;
        *(float *)(a + 0x68) += movement.z;
        *(float *)(a + 0xA4) -= step;
        if (a[0x796] && !a[0x797])
            fn_800FE8C0(a, 1, 5);
        else if (*(unsigned int *)(a + 0x174) & 0x20)
            fn_800FE8C0(a, 1, 3);
        else if (*(unsigned int *)(a + 0x174) & 0x100000)
            fn_800FE8C0(a, 1, 3);
        else if (*(float *)(a + 0xA4) < 0.0f)
            fn_800FE8C0(a, 3, 0);
        else
            fn_800DD9A0(a, lbl_80217F68);
        break;
    }
}

void fn_8005EC40(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_80217FA0[];
    extern const float lbl_801FB0C8[], lbl_801FB0CC[], lbl_801FB0D0[], lbl_801FB0D4[];
    extern const float lbl_801FB0D8[], lbl_801FB0DC[], lbl_801FB0E0[], lbl_801FB0E4[];
    extern const float lbl_801FB0E8[], lbl_801FB0EC[], lbl_801FB0F0[], lbl_801FB100[];
    extern const float lbl_801FB104[], lbl_801FB108[], lbl_801FB10C[], lbl_801FB110[];
    extern const float lbl_801FB114[], lbl_801FB118[], lbl_801FB11C[], lbl_801FB120[];
    extern const float lbl_801FB124[], lbl_801FB128[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern unsigned int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E93E8(float, float, float);
    extern float func_801B5C1C(float), func_801B5D1C(float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float matrix[12];
    Vector rotation;
    float dx, dy, dz;
    unsigned char *effect;
    unsigned int action;
    float wave;

    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 0, 0, 5, 3);
        *(float *)(a + 0x60) -= *(float *)(player + 0x60);
        *(float *)(a + 0x64) -= *(float *)(player + 0x64);
        *(float *)(a + 0x68) -= *(float *)(player + 0x68);
        rotation = *(Vector *)(player + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(a + 0x60), (float *)(a + 0x60));
        switch (player[0x28A6]) {
        case 0:
            *(float *)(a + 0x7AC) = lbl_801FB0C8[0];
            *(float *)(a + 0x7B0) = lbl_801FB0CC[0];
            *(float *)(a + 0x7B4) = lbl_801FB0CC[0];
            *(float *)(a + 0x2EC) = lbl_801FB0D0[0];
            break;
        case 1:
            *(float *)(a + 0x7AC) = lbl_801FB0C8[0];
            *(float *)(a + 0x7B0) = lbl_801FB0D4[0];
            *(float *)(a + 0x7B4) = lbl_801FB0D8[0];
            *(float *)(a + 0x2EC) = lbl_801FB0DC[0];
            break;
        case 2:
            *(float *)(a + 0x7AC) = lbl_801FB0C8[0];
            *(float *)(a + 0x7B0) = lbl_801FB0E0[0];
            *(float *)(a + 0x7B4) = lbl_801FB0E4[0];
            *(float *)(a + 0x2EC) = lbl_801FB0DC[0];
            break;
        case 3:
            *(float *)(a + 0x7AC) = lbl_801FB0C8[0];
            *(float *)(a + 0x7B0) = lbl_801FB0E8[0];
            *(float *)(a + 0x7B4) = lbl_801FB0EC[0];
            *(float *)(a + 0x2EC) = lbl_801FB0D0[0];
            break;
        case 4:
            *(float *)(a + 0x7AC) = lbl_801FB0C8[0];
            *(float *)(a + 0x7B0) = lbl_801FB0F0[0];
            *(float *)(a + 0x7B4) = lbl_801FB0C8[0];
            *(float *)(a + 0x2EC) = lbl_801FB0DC[0];
            break;
        default:
            *(float *)(a + 0x7AC) = lbl_801FB0C8[0];
            *(float *)(a + 0x7B0) = (int)(player[0x28A6] & 7) * lbl_801FB0E0[0] + lbl_801FB0E0[0];
            *(float *)(a + 0x7B4) = (int)(fn_8019D630() & 3) * lbl_801FB0E0[0] + lbl_801FB0E4[0];
            *(float *)(a + 0x2EC) = lbl_801FB0D0[0];
            break;
        }
        fn_800EA618(a + 0x250, player, -1);
        *(unsigned int *)(a + 0x8C) &= ~0x40000u;
        *(unsigned int *)(a + 0x8C) |= 0x800000;
        *(unsigned int *)(a + 0x7A8) |= 0x2000;
        *(float *)(a + 0xB0) = lbl_801FB100[0];
        player[0x28A6]++;
        effect = fn_800C503C(0x122, 4, *(void **)(a + 0x84), 0);
        *(void **)(a + 0x8B4) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(a + 0x80) * lbl_801FB104[0];
        effect = fn_800C503C(0x103, 0, *(void **)(a + 0x84), 0);
        if (effect) {
            *(unsigned int *)(effect + 0x10C) = 0x1040100;
            *(float *)(effect + 0x98) = *(float *)(a + 0x80) * 2.0f;
            *(short *)(effect + 0xD4) = -1;
        }
        *(unsigned int *)(a + 0x7A8) &= ~1u;
        *(float *)(a + 0xA4) = lbl_801FB0DC[0];
        *(float *)(a + 0x7B8) = lbl_801FB0DC[0];
        *(float *)(a + 0x7C0) = lbl_801FB108[0];
        a[0x92]++;
    case 1:
        fn_800E36CC(a);
        *(float *)(a + 0x70) += fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2EC), step * lbl_801FB10C[0]);
        while (*(float *)(a + 0x70) >= lbl_801FB0D0[0])
            *(float *)(a + 0x70) -= lbl_801FB110[0];
        while (*(float *)(a + 0x70) <= lbl_801FB114[0])
            *(float *)(a + 0x70) += lbl_801FB110[0];
        dx = (*(float *)(a + 0x7AC) - *(float *)(a + 0x60)) / lbl_801FB0E0[0];
        dy = (*(float *)(a + 0x7B0) - *(float *)(a + 0x64)) / lbl_801FB0E0[0];
        dz = (*(float *)(a + 0x7B4) - *(float *)(a + 0x68)) / lbl_801FB0E0[0];
        *(float *)(a + 0x60) += dx;
        *(float *)(a + 0x64) += dy;
        *(float *)(a + 0x68) += dz;
        *(float *)(a + 0xA4) += step;
        if (*(float *)(a + 0xA4) > lbl_801FB0E0[0]) {
            *(float *)(a + 0x60) = *(float *)(a + 0x7AC);
            *(float *)(a + 0x64) = *(float *)(a + 0x7B0);
            *(float *)(a + 0x68) = *(float *)(a + 0x7B4);
            a[0x92]++;
        }
        break;
    case 2:
        if (fn_800E36CC(a))
            fn_80129E1C(a, 0, 0);
        *(float *)(a + 0x70) += fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2EC), step * lbl_801FB10C[0]);
        while (*(float *)(a + 0x70) >= lbl_801FB0D0[0])
            *(float *)(a + 0x70) -= lbl_801FB110[0];
        while (*(float *)(a + 0x70) <= lbl_801FB114[0])
            *(float *)(a + 0x70) += lbl_801FB110[0];
        while (*(float *)(a + 0x7C0) >= lbl_801FB0D0[0])
            *(float *)(a + 0x7C0) -= lbl_801FB110[0];
        while (*(float *)(a + 0x7C0) <= lbl_801FB114[0])
            *(float *)(a + 0x7C0) += lbl_801FB110[0];
        *(float *)(a + 0x7C0) -= step * lbl_801FB118[0];
        wave = func_801B5D1C(*(float *)(a + 0x7C0));
        *(float *)(a + 0x68) += (wave + wave) * step;
        while (*(float *)(a + 0x7BC) >= lbl_801FB0D0[0])
            *(float *)(a + 0x7BC) -= lbl_801FB110[0];
        while (*(float *)(a + 0x7BC) <= lbl_801FB114[0])
            *(float *)(a + 0x7BC) += lbl_801FB110[0];
        *(float *)(a + 0x64) += func_801B5C1C(*(float *)(a + 0x7BC)) * step;
        *(float *)(a + 0x7BC) += step * lbl_801FB11C[0];
        *(float *)(a + 0xB0) -= step;
        if (*(float *)(a + 0xB0) <= lbl_801FB0DC[0]) {
            if (fn_8019D630() & 1)
                *(float *)(a + 0x828) = lbl_801FB120[0];
            else
                *(float *)(a + 0x828) = lbl_801FB124[0];
            fn_800DD9A0(a, lbl_80217FA0);
            fn_800FE8C0(a, 3, 0);
        } else if (*(short *)(player + 0x10E0) <= 0 ||
                   ((action = *(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x2020000) || action == 0x2000000)
            fn_800FE8D8(a, 3, 1, 0, 1);
        else if (action == 0x1150000)
            fn_800FE8D8(a, 3, 1, 0, 1);
        break;
    }
    if (*(float *)(a + 0x6C) > lbl_801FB0DC[0]) {
        *(float *)(a + 0x6C) -= lbl_801FB128[0];
        while (*(float *)(a + 0x6C) >= lbl_801FB0D0[0])
            *(float *)(a + 0x6C) -= lbl_801FB110[0];
        while (*(float *)(a + 0x6C) <= lbl_801FB114[0])
            *(float *)(a + 0x6C) += lbl_801FB110[0];
        if (*(float *)(a + 0x6C) < lbl_801FB0DC[0])
            *(float *)(a + 0x6C) = lbl_801FB0DC[0];
    } else if (*(float *)(a + 0x6C) < lbl_801FB0DC[0]) {
        *(float *)(a + 0x6C) += lbl_801FB128[0];
        while (*(float *)(a + 0x6C) >= lbl_801FB0D0[0])
            *(float *)(a + 0x6C) -= lbl_801FB110[0];
        while (*(float *)(a + 0x6C) <= lbl_801FB114[0])
            *(float *)(a + 0x6C) += lbl_801FB110[0];
        if (*(float *)(a + 0x6C) > lbl_801FB0DC[0])
            *(float *)(a + 0x6C) = lbl_801FB0DC[0];
    }
}

void fn_8005F4DC(void *actor)
{
    typedef struct { float v[3]; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const Vector lbl_801FB000;
    extern const float lbl_801FB12C[], lbl_801FB138[], lbl_801FB13C[], lbl_801FB140[], lbl_801FB144[];
    extern const float lbl_801FB148[], lbl_801FB14C[], lbl_801FB150[], lbl_801FB154[], lbl_801FB158[];
    extern const float lbl_801FB15C[], lbl_801FB160[], lbl_801FB164[], lbl_801FB168[], lbl_801FB16C[];
    extern const float lbl_801FB170[], lbl_801FB174[], lbl_801FB178[], lbl_801FB17C[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern unsigned int fn_8019D630(void);
    extern void fn_800FE808(void *, float, float);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern float fn_801C8D4C(float *, float *);
    extern float func_801B5478(float);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    Vector axis = lbl_801FB000;
    unsigned char *player = lbl_802C6280;
    Vector direction;
    float dot, floor;
    register float delta asm("fr1");
    int random, count;

    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 0, 0, 0x11, 6);
        *(float *)(a + 0xA4) = lbl_801FB12C[0];
        random = fn_8019D630() & 15;
        count = *(unsigned short *)(a + 0x98) + 5;
        *(float *)(a + 0xA8) = (random + count) * 2.0f;
        *(float *)(a + 0x7AC) = -*(float *)(a + 0x6C) + lbl_801FB13C[0];
        while (*(float *)(a + 0x7AC) >= lbl_801FB13C[0])
            *(float *)(a + 0x7AC) -= lbl_801FB140[0];
        while (*(float *)(a + 0x7AC) <= lbl_801FB144[0])
            *(float *)(a + 0x7AC) += lbl_801FB140[0];
        *(float *)(a + 0x7B0) = lbl_801FB148[0];
        *(float *)(a + 0x7BC) = lbl_801FB12C[0];
        a[0x92]++;
    case 1:
        if (*(float *)(a + 0x6C) < lbl_801FB14C[0]) {
            *(float *)(a + 0x6C) += lbl_801FB150[0];
            if (*(float *)(a + 0x6C) > lbl_801FB154[0])
                *(float *)(a + 0x6C) = lbl_801FB14C[0];
        } else if (*(float *)(a + 0x6C) > lbl_801FB14C[0]) {
            *(float *)(a + 0x6C) -= lbl_801FB150[0];
            if (*(float *)(a + 0x6C) < lbl_801FB154[0])
                *(float *)(a + 0x6C) = lbl_801FB14C[0];
        }
        while (*(float *)(a + 0x6C) >= lbl_801FB13C[0])
            *(float *)(a + 0x6C) -= lbl_801FB140[0];
        while (*(float *)(a + 0x6C) <= lbl_801FB144[0])
            *(float *)(a + 0x6C) += lbl_801FB140[0];
        if (*(float *)(a + 0x6C) == lbl_801FB14C[0])
            a[0x92]++;
        break;
    case 2:
        fn_800FE808(a, step * lbl_801FB158[0], *(float *)(a + 0x70));
        *(float *)(a + 0x64) += *(float *)(a + 0x7B0) * step;
        *(float *)(a + 0x7B0) += step * lbl_801FB15C[0];
        *(float *)(a + 0x7B0) -= step * lbl_801FB160[0];
        fn_801C8C84((float *)(a + 0x60), (float *)(a + 0x25C), direction.v);
        fn_800EA3D0(direction.v, direction.v);
        dot = fn_801C8D4C(axis.v, direction.v);
        if (dot < lbl_801FB138[0]) dot = lbl_801FB138[0];
        if (dot > lbl_801FB164[0]) dot = lbl_801FB164[0];
        if (*(float *)(a + 0x260) - *(float *)(a + 0x64) > lbl_801FB12C[0])
            *(float *)(a + 0x6C) = func_801B5478(dot);
        else
            *(float *)(a + 0x6C) = -func_801B5478(dot);
        if (*(float *)(a + 0x70) > lbl_801FB12C[0])
            *(float *)(a + 0x6C) = -*(float *)(a + 0x6C) + lbl_801FB13C[0];
        while (*(float *)(a + 0x6C) >= lbl_801FB13C[0])
            *(float *)(a + 0x6C) -= lbl_801FB140[0];
        while (*(float *)(a + 0x6C) <= lbl_801FB144[0])
            *(float *)(a + 0x6C) += lbl_801FB140[0];
        if (*(unsigned int *)(a + 0x174) & 0x80) {
            *(float *)(a + 0x7EC) += step * lbl_801FB168[0];
            *(float *)(a + 0x7BC) += step;
            if (*(float *)(a + 0x7BC) >= lbl_801FB16C[0]) {
                if (*(float *)(a + 0x68) >= *(float *)(player + 0x68))
                    *(float *)(a + 0x2EC) = lbl_801FB13C[0];
                else
                    *(float *)(a + 0x2EC) = lbl_801FB12C[0];
                fn_800FE8C0(a, 1, 3);
            }
        } else if ((*(unsigned int *)(a + 0x2FC) & 0xFF000000) != 0x7F000000 ||
                   !(*(float *)(player + 0x64) < *(float *)(a + 0x64))) {
            floor = *(float *)(a + 0x2D4) + lbl_801FB170[0];
            if (*(float *)(a + 0x64) < floor) {
                *(float *)(a + 0x64) = floor;
                if (*(float *)(a + 0x68) >= *(float *)(player + 0x68))
                    *(float *)(a + 0x2EC) = lbl_801FB13C[0];
                else
                    *(float *)(a + 0x2EC) = lbl_801FB12C[0];
                a[0x92]++;
            }
        }
        break;
    case 3:
        if (*(float *)(a + 0x6C) > lbl_801FB12C[0]) {
            *(float *)(a + 0x6C) -= lbl_801FB174[0];
            if (*(float *)(a + 0x6C) <= lbl_801FB12C[0]) {
                *(float *)(a + 0x6C) = lbl_801FB12C[0];
                *(float *)(a + 0xA4) = lbl_801FB178[0];
                a[0x92]++;
            }
        } else if (*(float *)(a + 0x6C) < lbl_801FB12C[0]) {
            *(float *)(a + 0x6C) += lbl_801FB174[0];
            if (*(float *)(a + 0x6C) >= lbl_801FB12C[0]) {
                *(float *)(a + 0x6C) = lbl_801FB12C[0];
                *(float *)(a + 0xA4) = lbl_801FB178[0];
                a[0x92]++;
            }
        }
        while (*(float *)(a + 0x6C) >= lbl_801FB13C[0])
            *(float *)(a + 0x6C) -= lbl_801FB140[0];
        while (*(float *)(a + 0x6C) <= lbl_801FB144[0])
            *(float *)(a + 0x6C) += lbl_801FB140[0];
        break;
    case 4:
        fn_800E36CC(a);
        delta = fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2EC), lbl_801FB17C[0]);
        *(float *)(a + 0x70) += delta;
        while (*(float *)(a + 0x70) >= lbl_801FB13C[0])
            *(float *)(a + 0x70) -= lbl_801FB140[0];
        while (*(float *)(a + 0x70) <= lbl_801FB144[0])
            *(float *)(a + 0x70) += lbl_801FB140[0];
        *(float *)(a + 0xA4) -= step;
        if (*(float *)(a + 0xA4) <= lbl_801FB12C[0] && delta <= lbl_801FB12C[0])
            fn_800FE8C0(a, 1, 6);
        else if (*(unsigned int *)(a + 0x174) & 0x80)
            fn_800FE8C0(a, 1, 3);
        else {
            *(float *)(a + 0xA8) -= step;
            if (*(float *)(a + 0xA8) < lbl_801FB12C[0])
                fn_800FE8C0(a, 1, 4);
        }
        break;
    }
}

void fn_8005FBE0(void *actor) {
}

extern void (*lbl_80217EB8[])(void *actor);

void fn_8005FBE4(void *actor) {
    lbl_80217EB8[((unsigned char *)actor)[0x91]](actor);
}

void fn_8005FC1C(void *actor)
{
    extern int fn_800A0780(void *, unsigned int);
    extern void fn_800F947C(int, void *, unsigned char);
    extern int fn_80129D10(int, int);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800A3B84(void *);
    extern void fn_800A1198(void *);
    unsigned char *data = actor;
    unsigned char *effect;

    if (data[0x95] > 1) {
        data[0x95] -= 2;
        if (fn_800A0780(actor, data[0x95]))
            fn_800F947C(0, data + 0x60, data[0x831]);
    }
    fn_80129D10(0, 0x70);
    effect = fn_800C513C(0x120, 1, data + 0x19C);
    if (effect) {
        *(float *)(effect + 0x9C) = 0.1f;
        *(unsigned int *)(effect + 0xD0) |= 0x2000;
    }
    *(unsigned int *)(data + 0x8C) &= ~0x9000u;
    *(unsigned int *)(data + 0x7A8) |= 0x80000000u;
    fn_800A3B84(actor);
    if (data[0x95] > 1)
        fn_800A1198(actor);
}

void fn_8005FCF0(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FB184[], lbl_801FB188[], lbl_801FB18C[], lbl_801FB190[];
    extern const float lbl_801FB194[], lbl_801FB198[], lbl_801FB19C[], lbl_801FB1A0[];
    extern const float lbl_801FB1A4[], lbl_801FB1A8[], lbl_801FB1AC[], lbl_801FB1B0[];
    extern const float lbl_801FB1B4[], lbl_801FB1B8[], lbl_801FB1BC[], lbl_801FB1C0[];
    extern void fn_80060094(void *);
    extern void fn_800A3B84(void *);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern unsigned int fn_8019D630(void);
    extern void *fn_800A2080(void *, void *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *a = actor;
    unsigned char *parent = lbl_802C6280;
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    float matrix[12];
    Vector rotation;

    if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000)) {
        *(float *)(a + 0x7EC) -= scale * lbl_801FB184[0];
        if (*(float *)(a + 0x7EC) < lbl_801FB188[0])
            *(float *)(a + 0x7EC) = lbl_801FB188[0];
        *(float *)(a + 0x64) += *(float *)(a + 0x7EC) * scale;
    }
    switch (a[0x92]) {
    case 0:
        if (*(unsigned int *)(a + 0x7A8) & 0x200)
            fn_80060094(a);
        fn_800A3B84(a);
        *(unsigned int *)(a + 0x8C) |= 0x40000;
        a[0x794] = parent[0x794];
        fn_800EA618(a + 0x250, 0, 0);
        rotation = *(Vector *)(parent + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(a + 0x60), (float *)(a + 0x60));
        fn_801C8C60((float *)(a + 0x60), (float *)(parent + 0x60), (float *)(a + 0x60));
        *(unsigned int *)(a + 0x8C) &= ~0x8000u;
        a[0x830] = 0;
        *(unsigned int *)(a + 0x7A8) |= 0x10;
        if (fn_8019D630() & 1)
            *(float *)(a + 0x828) = lbl_801FB18C[0];
        else
            *(float *)(a + 0x828) = lbl_801FB190[0];
        if (*(float *)(a + 0x828) > *(float *)(a + 0x68))
            *(float *)(a + 0x70) = lbl_801FB194[0];
        else
            *(float *)(a + 0x70) = lbl_801FB198[0];
        a[0x7E7] = 2;
        *(float *)(a + 0x7EC) = lbl_801FB19C[0];
        *(float *)(a + 0x7F0) = lbl_801FB1A0[0];
        if (fn_8019D630() & 1)
            *(float *)(a + 0x7EC) *= lbl_801FB1A4[0];
        if (fn_8019D630() & 4)
            *(float *)(a + 0x7F0) *= lbl_801FB1A8[0];
        *(unsigned int *)(a + 0x7E8) = 0x80000100;
        a[0x2C0] = 0;
        if (a[0x93])
            fn_800A2080(a, 0);
        if (parent[0x28A6])
            parent[0x28A6]--;
        a[0x92]++;
    case 1:
        *(float *)(a + 0x6C) += lbl_801FB1AC[0];
        while (*(float *)(a + 0x6C) >= lbl_801FB198[0])
            *(float *)(a + 0x6C) -= lbl_801FB1B0[0];
        while (*(float *)(a + 0x6C) <= lbl_801FB1B4[0])
            *(float *)(a + 0x6C) += lbl_801FB1B0[0];
        if (*(float *)(a + 0x7EC) > lbl_801FB194[0])
            *(float *)(a + 0x7EC) += scale * lbl_801FB1B8[0];
        else
            *(float *)(a + 0x7EC) += scale * lbl_801FB1BC[0];
        *(float *)(a + 0x7EC) -= scale * lbl_801FB184[0];
        *(float *)(a + 0x64) += *(float *)(a + 0x7EC) * scale;
        fn_800FE808(a, *(float *)(a + 0x7F0) * scale, *(float *)(a + 0x70));
        if (*(unsigned int *)(a + 0x174) & 0x20)
            fn_800FE8D8(a, 3, 0, 0, a[0x93]);
        else if (*(float *)(a + 0x64) < *(float *)(a + 0x2D4) + lbl_801FB1C0[0] && a[0x7E7] == 0)
            fn_800FE8D8(a, 3, 0, 0, a[0x93]);
        break;
    }
}

void fn_80060088(void* actor) {
}

void fn_8006008C(void* actor) {
}

void fn_80060090(void* actor) {
}
