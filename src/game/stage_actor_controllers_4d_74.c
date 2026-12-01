#include "include_asm.h"

void fn_8008131C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338128;
    extern void (*lbl_8021AE54[])(void *);
    extern unsigned char lbl_8021AAD4[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void fn_800A3E60(void *, void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned short suspended = *(unsigned short *)(lbl_803381B0 + 0x52430);

    lbl_80338128 = *(float *)(lbl_803381B0 + 0x52484);
    if (suspended == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0)
        lbl_8021AE54[bytes[0x90]](actor);
    else if (bytes[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        fn_800A3E60(actor, lbl_8021AAD4, 1);
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_800813E4(void *actor)
{
}

void fn_800813E8(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void fn_800DDA94(void *, void *, int);
    extern int fn_80005378(int, int, float);
    extern unsigned char lbl_8021AD3C[];
    extern float lbl_801FD2D8[];
    unsigned char *bytes = actor;

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    *(unsigned int *)(bytes + 0x8C) |= 0x18000u;
    fn_800DDA94(actor, lbl_8021AD3C, 5);
    if (bytes[0x95] == 0 || bytes[0x95] == 3)
        *(short *)(bytes + 0x79A) = fn_80005378(2, -1, lbl_801FD2D8[0]);
    bytes[0x90]++;
}

void fn_80081484(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8021AB0C[];
    extern float lbl_80338128;
    extern int fn_8019D630(void);
    extern void fn_800DDA94(void *, void *, int);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    typedef struct {
        unsigned char pad0[0x34];
        float value;
        unsigned char pad38[0xC];
    } Entry;
    typedef struct { unsigned char pad[0x1CBC]; Entry entries[4]; } Context;
    unsigned char *bytes = actor;
    unsigned char *player = lbl_802C6280;
    float distance;

    *(float *)(bytes + 0x74) = (float)(fn_8019D630() & 1) * 3.1415927f / 180.0f;
    if (*(int *)(player + 0x30C) == *(int *)(bytes + 0x304) &&
        *(float *)(player + 0x64) <= *(float *)(player + 0x2D4) + 10.0f)
        *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x00400000u;
    if ((*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x00400000u) == 0)
        fn_800DDA94(actor, lbl_8021AB0C, 10);
    if (bytes[0x95] == 0 || bytes[0x95] == 3) {
        *(float *)(bytes + 0xB0) += lbl_80338128;
        if (*(float *)(bytes + 0xB0) > 120.0f)
            *(float *)(bytes + 0xB0) = 0.0f;
        distance = func_801B5900(fn_800E90EC(player + 0x19C, bytes + 0x19C));
        ((Context *)lbl_803381B0)->entries[*(short *)(bytes + 0x79A)].value =
            (3000.0f - distance) / 3000.0f * 5.0f;
    }
}

void fn_800815E0(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_80081628(void) {
}

void fn_8008162C(void* actor)
{
}

void fn_80081630(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_8033812C;
    extern void (*lbl_8021AF50[])(void *);
    extern unsigned char lbl_8021AE70[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void fn_800A3E60(void *, void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned short suspended = *(unsigned short *)(lbl_803381B0 + 0x52430);

    lbl_8033812C = *(float *)(lbl_803381B0 + 0x52484);
    if (suspended == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0)
        lbl_8021AF50[bytes[0x90]](actor);
    else if (bytes[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        *(float *)(bytes + 0xA4) -= lbl_8033812C;
        if (*(float *)(bytes + 0xA4) < 0.0f) {
            fn_800A3E60(actor, lbl_8021AE70, 4);
            *(float *)(bytes + 0xA4) = 0.0f;
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000u) == 0)
            fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_80081734(void *actor)
{
}

void fn_80081738(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_8009F5E4(void *);
    extern unsigned char *lbl_803381B0;
    unsigned char *bytes = actor;

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    if (*(unsigned int *)(lbl_803381B0 + 0x128) & 0x10000000u) {
        *(unsigned int *)(bytes + 0x8C) &= ~0x00040000u;
        fn_800EA618(bytes + 0x250, 0, -3);
        bytes[0x90]++;
    } else {
        bytes[0x9A] = 0x9C;
        fn_8009F5E4(actor);
    }
    *(unsigned int *)(bytes + 0x8C) |= 0x10100000u;
}

void fn_800817D0(void *actor)
{
}

void fn_800817D4(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char *lbl_803381B0;
    unsigned char *bytes = actor;
    unsigned char *state;

    bytes[0x830] = 0;
    fn_800A3F44(actor, 30);
    fn_800FE8C0(actor, 1, 0);
    state = lbl_803381B0;
    *(float *)(bytes + 0xA4) = 30.0f;
    *(unsigned int *)(state + 0xA90) |= 0x80000000u;
}

void fn_80081838(void *actor)
{
}

void fn_8008183C(void *actor) {
}

void fn_80081840(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021AF6C[])(void *);
    extern unsigned char lbl_8021AFA0[], lbl_8021AFD8[];
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned char state;
    float floor;

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        bytes[0x15B] = 0;
    state = bytes[0x15B];
    if (state == 0) {
        if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2E0)) {
            *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2E0);
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2E0);
        }
        if ((*(unsigned int *)(bytes + 0x2FC) & 0xFF000000u) != 0x7F000000u) {
            floor = *(float *)(bytes + 0x2D4) + 20.0f;
            if (*(float *)(bytes + 0x64) < floor) {
                *(float *)(bytes + 0x260) = floor;
                *(float *)(bytes + 0x64) = floor;
                *(unsigned int *)(bytes + 0x7E8) = 0;
                *(float *)(bytes + 0x7EC) = 0.0f;
                *(float *)(bytes + 0x7F0) = 0.0f;
                bytes[0x7E7] = 0;
            }
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u) == 0) {
            *(float *)(bytes + 0xAC) += *(float *)(lbl_803381B0 + 0x52484);
            if (*(float *)(bytes + 0xAC) >= 600.0f)
                fn_800FE8C0(actor, 3, 1);
            lbl_8021AF6C[bytes[0x90]](actor);
        } else {
            bytes[0x830] = 0;
        }
        if (*(unsigned int *)(bytes + 0x7A8) & 1)
            *(float *)(bytes + 0x60) = 0.0f;
    } else if (state == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if ((*(unsigned int *)(bytes + 0x7A8) & 0x10u) == 0) {
            fn_800DD9A0(actor, lbl_8021AFA0);
            fn_800DD9A0(actor, lbl_8021AFD8);
        }
        fn_800DD4C4(actor);
    }
}

void fn_800819E0(void *actor) {
}

void fn_800819E4(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801A8D30(void *, float);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021B010[];
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) &= ~0x700u;
    *(unsigned int *)(bytes + 0x8C) &= ~0x8000u;
    *(unsigned int *)(bytes + 0x8C) |= 0x00100010u;
    *(unsigned int *)(bytes + 0x5E4) |= 0x80u;
    *(float *)(bytes + 0x2E8) = 100.0f;
    *(short *)(bytes + 0xFAC) = 5000;
    *(unsigned int *)(bytes + 0x7A8) &= ~1u;
    if (*(float *)(bytes + 0x70) >= 0.0f) {
        if (*(float *)(bytes + 0x70) > 1.5707964f)
            *(float *)(bytes + 0x2EC) = 3.1415927f;
        else
            *(float *)(bytes + 0x2EC) = 0.0f;
    } else {
        if (*(float *)(bytes + 0x70) < -1.5707964f)
            *(float *)(bytes + 0x2EC) = 3.1415927f;
        else
            *(float *)(bytes + 0x2EC) = 0.0f;
    }
    fn_800DD9A0(actor, lbl_8021B010);
    fn_801A8D30(actor, 1.0f);
    *(unsigned int *)(bytes + 0x17C) &= ~0x70000000u;
    fn_800FE8C0(actor, 1, 0);
}

void fn_80081ADC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021AF88[])(void *);
    unsigned char *bytes = actor;

    if (bytes[0x95] == 0) {
        unsigned int frames = (unsigned int)*(float *)(bytes + 0xAC);
        frames /= 60;
        if (frames >= 7) {
            float delta = *(float *)(lbl_803381B0 + 0x52484);
            bytes[0x274] -= delta;
            if (bytes[0x274] < 90)
                bytes[0x274] = 90;
            bytes[0x275] -= delta;
            if (bytes[0x275] < 90)
                bytes[0x275] = 90;
            bytes[0x276] -= delta;
            if (bytes[0x276] < 90)
                bytes[0x276] = 90;
        }
    }
    lbl_8021AF88[bytes[0x91]](actor);
}

void fn_80081C74(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern float func_801B5D1C(float);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *bytes = actor;
    unsigned char *effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int *bits;

    switch (bytes[0x92]) {
    case 0:
        *(short *)(bytes + 0xA2) = 0;
        *(float *)(bytes + 0xA4) = 60.0f;
        *(float *)(bytes + 0xB0) = 1000.0f;
        *(float *)(bytes + 0x7B0) = 0.19999998807907104f;
        fn_80129E1C(actor, 3, 1);
        bytes[0x92]++;
        /* fall through */
    case 1:
        *(float *)(bytes + 0x7B0) += 0.1f;
        while (*(float *)(bytes + 0x7B0) >= 3.1415927f)
            *(float *)(bytes + 0x7B0) -= 6.2831855f;
        while (*(float *)(bytes + 0x7B0) <= -3.1415927f)
            *(float *)(bytes + 0x7B0) += 6.2831855f;
        *(float *)(bytes + 0x64) += func_801B5D1C(*(float *)(bytes + 0x7B0)) * 0.9f;
        *(float *)(bytes + 0x78) += step * 0.03f;
        if (*(float *)(bytes + 0x78) > 1.0f)
            *(float *)(bytes + 0x78) = 1.0f;
        *(float *)(bytes + 0x7C) += step * 0.03f;
        if (*(float *)(bytes + 0x7C) > 1.0f)
            *(float *)(bytes + 0x7C) = 1.0f;
        *(float *)(bytes + 0x80) += step * 0.03f;
        if (*(float *)(bytes + 0x80) > 1.0f)
            *(float *)(bytes + 0x80) = 1.0f;
        *(float *)(bytes + 0xA4) -= step;
        if (*(float *)(bytes + 0xA4) <= 0.0f)
            fn_800FE8C0(actor, 1, 1);
        break;
    }
    bits = (unsigned int *)(bytes + 0x17C);
    *(unsigned int *)((unsigned char *)bits +
        ((*(short *)(bytes + 0xA2) >> 5) << 2)) &=
        ~(0x80000000u >> (*(short *)(bytes + 0xA2) & 31));
    *(short *)(bytes + 0xA2) = (*(short *)(bytes + 0xA2) + 1) & 3;
    if (*(short *)(bytes + 0xA2) == 0)
        *(short *)(bytes + 0xA2) += 1;
    *(unsigned int *)((unsigned char *)bits +
        ((*(short *)(bytes + 0xA2) >> 5) << 2)) |=
        0x80000000u >> (*(short *)(bytes + 0xA2) & 31);
    *(unsigned int *)(bytes + 0x17C) |= 0x80000000u;
    *(float *)(bytes + 0xB0) += step;
    if ((unsigned int)*(float *)(bytes + 0xB0) > 5) {
        effect = fn_800C503C(0x823C, 1, *(void **)(bytes + 0x84), 0);
        if (effect != 0) {
            *(unsigned int *)(effect + 0xD0) |= 0x2000u;
            *(float *)(effect + 0x48) = -80.0f;
            *(float *)(effect + 0x98) = 1.0f;
            *(float *)(effect + 0x5C) = 2.0f;
            *(float *)(effect + 0x9C) = 0.05f;
            if (*(float *)(bytes + 0x6C) < 0.0f) {
                if (*(float *)(bytes + 0x6C) < -1.5707964f)
                    *(unsigned int *)(effect + 0xD0) |= 4;
            } else {
                if (*(float *)(bytes + 0x6C) > 1.5707964f)
                    *(unsigned int *)(effect + 0xD0) |= 4;
            }
        }
        *(float *)(bytes + 0xB0) = 0.0f;
    }
}

void fn_80081FAC(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern float fn_800E93E8(float, float, float);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float matrix[12];
    Vector movement, rotation;
    unsigned int *bits;
    unsigned char *effect;
    float delta;

    switch (bytes[0x92]) {
    case 0:
        *(float *)(bytes + 0x78) = 1.0f;
        *(float *)(bytes + 0x7C) = 1.0f;
        *(float *)(bytes + 0x80) = 1.0f;
        *(float *)(bytes + 0x7B0) = 3.0f;
        *(float *)(bytes + 0x7B4) = 0.03f;
        *(float *)(bytes + 0x7C4) = 5.0f;
        *(short *)(bytes + 0xA2) = 0;
        *(float *)(bytes + 0xB0) = 1000.0f;
        fn_80129E1C(actor, 4, 0);
        bytes[0x92]++;
        /* fall through */
    case 1:
        *(float *)(bytes + 0x64) -= *(float *)(bytes + 0x7B0);
        if (*(float *)(bytes + 0x7B0) > 0.0f) {
            *(float *)(bytes + 0x7B0) -= 0.05f;
        } else {
            fn_80129E1C(actor, 4, 0);
            *(float *)(bytes + 0x7B0) = 0.0f;
            bytes[0x92]++;
        }
        /* fall through */
    case 2:
        *(float *)(bytes + 0x78) += step * 0.03f;
        if (*(float *)(bytes + 0x78) > 1.0f)
            *(float *)(bytes + 0x78) = 1.0f;
        *(float *)(bytes + 0x7C) += step * 0.03f;
        if (*(float *)(bytes + 0x7C) > 1.0f)
            *(float *)(bytes + 0x7C) = 1.0f;
        *(float *)(bytes + 0x80) += step * 0.03f;
        if (*(float *)(bytes + 0x80) > 1.0f)
            *(float *)(bytes + 0x80) = 1.0f;
        if (*(float *)(bytes + 0x7B4) > 4.5f) {
            fn_80129E1C(actor, 0, 0);
            *(float *)(bytes + 0x7B4) = 4.5f;
            bytes[0x92]++;
        } else {
            *(float *)(bytes + 0x7B4) *= 1.1f;
        }
        break;
    case 3:
        delta = fn_800E93E8(*(float *)(bytes + 0x70), *(float *)(bytes + 0x2EC), step * 0.10471975803375244f);
        *(float *)(bytes + 0x70) += delta;
        while (*(float *)(bytes + 0x70) >= 3.1415927f)
            *(float *)(bytes + 0x70) -= 6.2831855f;
        while (*(float *)(bytes + 0x70) <= -3.1415927f)
            *(float *)(bytes + 0x70) += 6.2831855f;
        if (delta == 0.0f) {
            if (*(float *)(bytes + 0x70) > 1.5707964f) {
                *(float *)(bytes + 0x6C) = -*(float *)(bytes + 0x6C) + 3.1415927f;
                *(float *)(bytes + 0x7AC) = 3.1415927f;
            } else {
                *(float *)(bytes + 0x7AC) = 0.0f;
            }
            while (*(float *)(bytes + 0x6C) >= 3.1415927f)
                *(float *)(bytes + 0x6C) -= 6.2831855f;
            while (*(float *)(bytes + 0x6C) <= -3.1415927f)
                *(float *)(bytes + 0x6C) += 6.2831855f;
            *(float *)(bytes + 0x70) = 0.0f;
            bytes[0x92]++;
        }
        break;
    case 4:
        *(float *)(bytes + 0x6C) += fn_800E93E8(*(float *)(bytes + 0x6C), *(float *)(bytes + 0x7AC), step * 0.10471975803375244f);
        while (*(float *)(bytes + 0x6C) >= 3.1415927f)
            *(float *)(bytes + 0x6C) -= 6.2831855f;
        while (*(float *)(bytes + 0x6C) <= -3.1415927f)
            *(float *)(bytes + 0x6C) += 6.2831855f;
        if (*(float *)(bytes + 0x60) <= 0.0f) {
            *(float *)(bytes + 0x60) += *(float *)(bytes + 0x7C4) * step;
            if (*(float *)(bytes + 0x60) >= 0.0f) {
                *(unsigned int *)(bytes + 0x8C) |= 0x1000u;
                fn_80129E1C(actor, 2, 0);
                *(unsigned int *)(bytes + 0x7A8) |= 1u;
                fn_800FE8D8(actor, 1, 2, 2, 0);
            }
        } else {
            *(float *)(bytes + 0x60) -= *(float *)(bytes + 0x7C4) * step;
            if (*(float *)(bytes + 0x60) <= 0.0f) {
                *(unsigned int *)(bytes + 0x8C) |= 0x1000u;
                fn_80129E1C(actor, 2, 0);
                *(unsigned int *)(bytes + 0x7A8) |= 1u;
                fn_800FE8D8(actor, 1, 2, 2, 0);
            }
        }
        break;
    }
    movement.x = 0.0f;
    movement.y = 0.0f;
    movement.z = *(float *)(bytes + 0x7B4) * step;
    rotation = *(Vector *)(bytes + 0x6C);
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
    *(float *)(bytes + 0x60) += movement.x;
    *(float *)(bytes + 0x64) += movement.y;
    *(float *)(bytes + 0x68) += movement.z;
    bits = (unsigned int *)(bytes + 0x17C);
    *(unsigned int *)((unsigned char *)bits +
        ((*(short *)(bytes + 0xA2) >> 5) << 2)) &=
        ~(0x80000000u >> (*(short *)(bytes + 0xA2) & 31));
    *(short *)(bytes + 0xA2) = (*(short *)(bytes + 0xA2) + 1) & 3;
    if (*(short *)(bytes + 0xA2) == 0)
        *(short *)(bytes + 0xA2) += 1;
    *(unsigned int *)((unsigned char *)bits +
        ((*(short *)(bytes + 0xA2) >> 5) << 2)) |=
        0x80000000u >> (*(short *)(bytes + 0xA2) & 31);
    *(unsigned int *)(bytes + 0x17C) |= 0x80000000u;
    *(float *)(bytes + 0xB0) += step;
    if ((unsigned int)*(float *)(bytes + 0xB0) > 5) {
        effect = fn_800C503C(0x823C, 1, *(void **)(bytes + 0x84), 0);
        if (effect != 0) {
            *(unsigned int *)(effect + 0xD0) |= 0x2000u;
            *(float *)(effect + 0x48) = -80.0f;
            *(float *)(effect + 0x98) = 1.0f;
            *(float *)(effect + 0x5C) = 2.0f;
            *(float *)(effect + 0x9C) = 0.05f;
            if (*(float *)(bytes + 0x6C) < 0.0f) {
                if (*(float *)(bytes + 0x6C) < -1.5707964f)
                    *(unsigned int *)(effect + 0xD0) |= 4;
            } else {
                if (*(float *)(bytes + 0x6C) > 1.5707964f)
                    *(unsigned int *)(effect + 0xD0) |= 4;
            }
        }
        *(float *)(bytes + 0xB0) = 0.0f;
    }
}

void fn_8008269C(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8021B048[];
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800A1D10(void *);
    extern void *fn_8019D610(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern float fn_800E9124(float *, float *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *bytes = actor;
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float turn = 0.034906585f;
    unsigned int *bits;
    unsigned int interval;
    unsigned char *effect;
    float matrix[12];
    Vector movement, rotation;

    switch (bytes[0x92]) {
    case 0:
        if (*(float *)(bytes + 0x7B4) > 4.5f) {
            fn_80129E1C(actor, 0, 0);
            *(float *)(bytes + 0x80) = *(float *)(bytes + 0x7C) = *(float *)(bytes + 0x78) = 1.0f;
            *(float *)(bytes + 0x7B4) = 4.5f;
            bytes[0x92]++;
            *(float *)(bytes + 0xA8) = 0.0f;
        } else {
            *(float *)(bytes + 0x7B4) *= 1.1f;
        }
        break;
    case 1:
        *(float *)(bytes + 0xA8) += step;
        if ((unsigned int)*(float *)(bytes + 0xA8) >= 60) {
            fn_80129E1C(actor, 2, 0);
            *(float *)(bytes + 0xA4) = 0.0f;
            bytes[0x92]++;
        }
        break;
    case 2:
        if (*(float *)(bytes + 0x7B4) < 1.0f) {
            bytes[0x92] = 0;
            break;
        }
        if (bytes[0x95] == 0) {
            *(float *)(bytes + 0x7B4) *= 0.93f;
            turn *= 3.0f;
            *(float *)(bytes + 0x7B8) = *(float *)(target + 0x60);
            *(float *)(bytes + 0x7BC) = *(float *)(target + 0x64) + 100.0f;
            *(float *)(bytes + 0x7C0) = *(float *)(target + 0x68);
        } else {
            unsigned char *linked = fn_800A1D10(actor);
            if (linked != 0) {
                unsigned char *joint = fn_8019D610(*(void **)(linked + 0x84), 0);
                *(float *)(bytes + 0x7B8) = *(float *)(linked + 0x60) + *(float *)(joint + 0x60);
                *(float *)(bytes + 0x7BC) = *(float *)(linked + 0x64) + *(float *)(joint + 0x64);
                *(float *)(bytes + 0x7C0) = *(float *)(linked + 0x68) + *(float *)(joint + 0x68);
                *(float *)(bytes + 0x7CC) = 0.0f;
            } else {
                *(float *)(bytes + 0x7B8) = *(float *)(target + 0x60);
                *(float *)(bytes + 0x7BC) = *(float *)(target + 0x64) + 100.0f;
                *(float *)(bytes + 0x7C0) = *(float *)(target + 0x68);
                *(float *)(bytes + 0x7CC) += step;
                if (*(float *)(bytes + 0x7CC) >= 180.0f)
                    fn_800FE8C0(actor, 3, 0);
            }
            *(float *)(bytes + 0xA4) += step;
            turn *= 6.0f;
            if (*(float *)(bytes + 0xA4) >= 30.0f) {
                fn_80129E1C(actor, 0, 0);
                *(float *)(bytes + 0xA4) = 0.0f;
            }
        }
        {
            float heading = -fn_800E9124((float *)(bytes + 0x60), (float *)(bytes + 0x7B8));
            float delta = fn_800E93E8(*(float *)(bytes + 0x6C), heading, turn * step);
            *(float *)(bytes + 0x6C) += delta;
        }
        while (*(float *)(bytes + 0x6C) >= 3.1415927f)
            *(float *)(bytes + 0x6C) -= 6.2831855f;
        while (*(float *)(bytes + 0x6C) <= -3.1415927f)
            *(float *)(bytes + 0x6C) += 6.2831855f;
        break;
    }
    movement.y = movement.x = 0.0f;
    if (bytes[0x95] == 0)
        movement.z = *(float *)(bytes + 0x7B4) * step;
    else
        movement.z = (*(float *)(bytes + 0x7B4) * 3.0f) * step;
    rotation = *(Vector *)(bytes + 0x6C);
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
    *(float *)(bytes + 0x60) += movement.x;
    *(float *)(bytes + 0x64) += movement.y;
    *(float *)(bytes + 0x68) += movement.z;
    if (bytes[0x797] != 0) {
        *(unsigned int *)(bytes + 0x7A8) |= 0x10u;
        bytes[0x797] = 0;
        bytes[0x830] = 0;
        bytes[0x95] = 1;
        *(float *)(bytes + 0xAC) = 0.0f;
        fn_800FE8C0(actor, 1, 3);
    } else if (bytes[0x95] == 0) {
        if (bytes[0x796] != 0)
            fn_800FE8C0(actor, 3, 0);
        else
            fn_800DD9A0(actor, lbl_8021B048);
    } else if (bytes[0x95] == 1) {
        if (bytes[0x2C0] != 0) {
            *(short *)(bytes + 0x832) = 1;
            fn_800FE8C0(actor, 3, 0);
        } else {
            fn_800FE970(target, actor, 0, 0, 40.0f, 0x10020000, 20);
        }
    }
    bits = (unsigned int *)(bytes + 0x17C);
    *(unsigned int *)((unsigned char *)bits +
        ((*(short *)(bytes + 0xA2) >> 5) << 2)) &=
        ~(0x80000000u >> (*(short *)(bytes + 0xA2) & 31));
    *(short *)(bytes + 0xA2) = (*(short *)(bytes + 0xA2) + 1) & 3;
    if (*(short *)(bytes + 0xA2) == 0)
        *(short *)(bytes + 0xA2) += 1;
    *(unsigned int *)((unsigned char *)bits +
        ((*(short *)(bytes + 0xA2) >> 5) << 2)) |=
        0x80000000u >> (*(short *)(bytes + 0xA2) & 31);
    *(unsigned int *)(bytes + 0x17C) |= 0x80000000u;
    interval = (unsigned int)*(float *)(bytes + 0xAC);
    interval /= 60;
    if (interval < 3)
        interval = 3;
    *(float *)(bytes + 0xB0) += step;
    if ((unsigned int)*(float *)(bytes + 0xB0) > interval) {
        effect = fn_800C503C(0x823C, 1, *(void **)(bytes + 0x84), 0);
        if (effect != 0) {
            *(unsigned int *)(effect + 0xD0) |= 0x2000u;
            *(float *)(effect + 0x48) = -80.0f;
            *(float *)(effect + 0x98) = 1.5f;
            *(float *)(effect + 0x5C) = 2.0f;
            *(float *)(effect + 0x9C) = 0.1f;
            if (*(float *)(bytes + 0x6C) < 0.0f) {
                if (*(float *)(bytes + 0x6C) < -1.5707964f) {
                    *(unsigned int *)(effect + 0xD0) |= 4;
                    *(float *)(effect + 0x60) = 5.0f;
                } else {
                    *(float *)(effect + 0x60) = -5.0f;
                }
            } else {
                if (*(float *)(bytes + 0x6C) > 1.5707964f) {
                    *(unsigned int *)(effect + 0xD0) |= 4;
                    *(float *)(effect + 0x60) = 5.0f;
                } else {
                    *(float *)(effect + 0x60) = -5.0f;
                }
            }
        }
        *(float *)(bytes + 0xB0) = 0.0f;
    }
}

void fn_80082DB4(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int *bits;
    unsigned char *effect;
    unsigned int interval;
    float matrix[12];
    Vector movement, rotation;

    switch (bytes[0x92]) {
    case 0:
        if (*(float *)(bytes + 0x7B4) > 4.5f) {
            fn_80129E1C(actor, 0, 0);
            *(float *)(bytes + 0x80) = *(float *)(bytes + 0x7C) = *(float *)(bytes + 0x78) = 1.0f;
            *(float *)(bytes + 0x7B4) = 4.5f;
            *(float *)(bytes + 0xA8) = 0.0f;
            bytes[0x92]++;
        } else {
            *(float *)(bytes + 0x7B4) *= 1.1f;
        }
        *(unsigned int *)(bytes + 0x8C) |= 0x1000;
        break;
    case 1:
        *(float *)(bytes + 0xA8) += step;
        if ((unsigned int)*(float *)(bytes + 0xA8) >= 60) {
            *(unsigned int *)(bytes + 0x7A8) |= 0x10;
            bytes[0x830] = 0;
            bytes[0x95] = 1;
            *(float *)(bytes + 0xAC) = 0.0f;
            fn_800FE8D8(actor, 1, 2, 2, 2);
        }
        break;
    }
    *(unsigned int *)(bytes + 0x8C) |= 0x10;
    if (bytes[0x274] < 249)
        bytes[0x274] += step * 6.0f;
    if (bytes[0x274] > 249)
        bytes[0x274] = 255;
    if (bytes[0x275] > 128) {
        bytes[0x275] -= step * 6.0f;
        if (bytes[0x275] < 128)
            bytes[0x275] = 128;
    } else if (bytes[0x275] < 128) {
        bytes[0x275] += step * 6.0f;
        if (bytes[0x275] > 128)
            bytes[0x275] = 128;
    }
    if (bytes[0x276] > 128) {
        bytes[0x276] -= step * 6.0f;
        if (bytes[0x276] < 128)
            bytes[0x276] = 128;
    } else if (bytes[0x276] < 128) {
        bytes[0x276] += step * 6.0f;
        if (bytes[0x276] > 128)
            bytes[0x276] = 128;
    }
    bytes[0x277] = 255;
    movement.y = movement.x = 0.0f;
    if (bytes[0x95] == 0)
        movement.z = *(float *)(bytes + 0x7B4) * step;
    else
        movement.z = (*(float *)(bytes + 0x7B4) * 3.0f) * step;
    rotation = *(Vector *)(bytes + 0x6C);
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
    *(float *)(bytes + 0x60) += movement.x;
    *(float *)(bytes + 0x64) += movement.y;
    *(float *)(bytes + 0x68) += movement.z;
    bits = (unsigned int *)(bytes + 0x17C);
    *(unsigned int *)((unsigned char *)bits +
        ((*(short *)(bytes + 0xA2) >> 5) << 2)) &=
        ~(0x80000000u >> (*(short *)(bytes + 0xA2) & 31));
    *(short *)(bytes + 0xA2) = (*(short *)(bytes + 0xA2) + 1) & 3;
    if (*(short *)(bytes + 0xA2) == 0)
        *(short *)(bytes + 0xA2) += 1;
    *(unsigned int *)((unsigned char *)bits +
        ((*(short *)(bytes + 0xA2) >> 5) << 2)) |=
        0x80000000u >> (*(short *)(bytes + 0xA2) & 31);
    *(unsigned int *)(bytes + 0x17C) |= 0x80000000u;
    interval = (unsigned int)*(float *)(bytes + 0xAC);
    interval /= 60;
    if (interval < 3)
        interval = 3;
    *(float *)(bytes + 0xB0) += step;
    if ((unsigned int)*(float *)(bytes + 0xB0) > interval) {
        effect = fn_800C503C(0x823C, 1, *(void **)(bytes + 0x84), 0);
        if (effect != 0) {
            *(unsigned int *)(effect + 0xD0) |= 0x2000u;
            *(float *)(effect + 0x48) = -80.0f;
            *(float *)(effect + 0x98) = 1.5f;
            *(float *)(effect + 0x5C) = 2.0f;
            *(float *)(effect + 0x9C) = 0.1f;
            if (*(float *)(bytes + 0x6C) < 0.0f) {
                if (*(float *)(bytes + 0x6C) < -1.5707964f) {
                    *(unsigned int *)(effect + 0xD0) |= 4;
                    *(float *)(effect + 0x60) = 5.0f;
                } else {
                    *(float *)(effect + 0x60) = -5.0f;
                }
            } else {
                if (*(float *)(bytes + 0x6C) > 1.5707964f) {
                    *(unsigned int *)(effect + 0xD0) |= 4;
                    *(float *)(effect + 0x60) = 5.0f;
                } else {
                    *(float *)(effect + 0x60) = -5.0f;
                }
            }
        }
        *(float *)(bytes + 0xB0) = 0.0f;
    }
}

extern void fn_800833E0(void *actor);

void fn_800833C0(void *actor) {
    fn_800833E0(actor);
}

void fn_800833E0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int *bits;
    unsigned char *effect;
    /* Preserve the original case-zero initialization register allocation. */
    register unsigned int initial_flags asm("r7");

    switch (bytes[0x92]) {
    case 0:
        bytes[0x830] = 0;
        bytes[0x95] = 1;
        *(float *)(bytes + 0xAC) = 0.0f;
        *(unsigned int *)(bytes + 0x7A8) |= 0x11;
        initial_flags = *(unsigned int *)(bytes + 0x8C) | 0x1000;
        *(unsigned int *)(bytes + 0x8C) = initial_flags;
        *(float *)(bytes + 0x7AC) = 0.4f;
        *(float *)(bytes + 0x7B4) = 4.5f;
        fn_80129E1C(actor, 2, 0);
        bytes[0x92]++;
        /* fall through */
    case 1:
        *(float *)(bytes + 0x6C) += *(float *)(bytes + 0x7AC);
        while (*(float *)(bytes + 0x6C) >= 3.1415927f)
            *(float *)(bytes + 0x6C) -= 6.2831855f;
        while (*(float *)(bytes + 0x6C) <= -3.1415927f)
            *(float *)(bytes + 0x6C) += 6.2831855f;
        *(float *)(bytes + 0x7AC) -= 0.01f;
        if (*(float *)(bytes + 0x7AC) <= 0.0f)
            fn_800FE8D8(actor, 1, 2, 2, 2);
        break;
    }
    bits = (unsigned int *)(bytes + 0x17C);
    *(unsigned int *)(bytes + 0x8C) |= 0x10;
    if (bytes[0x274] < 249)
        bytes[0x274] += step * 6.0f;
    if (bytes[0x274] > 249)
        bytes[0x274] = 255;
    if (bytes[0x275] > 128) {
        bytes[0x275] -= step * 6.0f;
        if (bytes[0x275] < 128)
            bytes[0x275] = 128;
    } else if (bytes[0x275] < 128) {
        bytes[0x275] += step * 6.0f;
        if (bytes[0x275] > 128)
            bytes[0x275] = 128;
    }
    if (bytes[0x276] > 128) {
        bytes[0x276] -= step * 6.0f;
        if (bytes[0x276] < 128)
            bytes[0x276] = 128;
    } else if (bytes[0x276] < 128) {
        bytes[0x276] += step * 6.0f;
        if (bytes[0x276] > 128)
            bytes[0x276] = 128;
    }
    bytes[0x277] = 255;
    *(unsigned int *)((unsigned char *)bits +
        ((*(short *)(bytes + 0xA2) >> 5) << 2)) &=
        ~(0x80000000u >> (*(short *)(bytes + 0xA2) & 31));
    *(short *)(bytes + 0xA2) = (*(short *)(bytes + 0xA2) + 1) & 3;
    if (*(short *)(bytes + 0xA2) == 0)
        *(short *)(bytes + 0xA2) += 1;
    *(unsigned int *)((unsigned char *)bits +
        ((*(short *)(bytes + 0xA2) >> 5) << 2)) |=
        0x80000000u >> (*(short *)(bytes + 0xA2) & 31);
    *(unsigned int *)(bytes + 0x17C) |= 0x80000000u;
    *(float *)(bytes + 0xB0) += step;
    if ((unsigned int)*(float *)(bytes + 0xB0) > 3) {
        effect = fn_800C503C(0x823C, 1, *(void **)(bytes + 0x84), 0);
        if (effect != 0) {
            *(unsigned int *)(effect + 0xD0) |= 0x2000u;
            *(float *)(effect + 0x48) = -80.0f;
            *(float *)(effect + 0x98) = 1.5f;
            *(float *)(effect + 0x5C) = 2.0f;
            *(float *)(effect + 0x9C) = 0.1f;
            if (*(float *)(bytes + 0x6C) < 0.0f) {
                if (*(float *)(bytes + 0x6C) < -1.5707964f) {
                    *(unsigned int *)(effect + 0xD0) |= 4;
                    *(float *)(effect + 0x60) = 5.0f;
                } else {
                    *(float *)(effect + 0x60) = -5.0f;
                }
            } else {
                if (*(float *)(bytes + 0x6C) > 1.5707964f) {
                    *(unsigned int *)(effect + 0xD0) |= 4;
                    *(float *)(effect + 0x60) = 5.0f;
                } else {
                    *(float *)(effect + 0x60) = -5.0f;
                }
            }
        }
        *(float *)(bytes + 0xB0) = 0.0f;
    }
}

extern void (*lbl_8021AF98[])(void *actor);

void fn_800838FC(void *actor)
{
    lbl_8021AF98[((unsigned char *)actor)[0x91]](actor);
}

void fn_80083934(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800A1FE0(void *, void *);
    extern int fn_800A1DF8(void *, void *, int);
    extern int fn_80129D10(int, int);
    extern void *fn_800C513C(int, int, void *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8019BF80(int);
    extern void fn_800A1198(void *);
    unsigned char *bytes = actor;
    unsigned char *effect;
    unsigned char *context;

    switch (bytes[0x92]) {
    case 0:
        context = lbl_803381B0;
        *(unsigned int *)(bytes + 0x8C) &= ~0x9000u;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10u;
        *(unsigned int *)(bytes + 0x8C) &= ~4u;
        if (*(unsigned int *)(context + 0xAA4) & 0x40000000u)
            bytes[0x93] = 1;
        if (bytes[0x93] != 0) {
            *(void **)(bytes + 0xFE0) = fn_800A1FE0(actor, 0);
            if (*(void **)(bytes + 0xFE0) == 0)
                *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
            fn_80129D10(0, 0xB3);
            bytes[0x796] = 0;
            *(float *)(bytes + 0xA4) = 0.0f;
            bytes[0x92]++;
        } else {
            effect = fn_800C513C(0x126, 1, bytes + 0x19C);
            if (effect != 0) {
                *(unsigned int *)(effect + 0xD0) |= 0x2000u;
                *(float *)(effect + 0x9C) = 0.1f;
            }
            *(unsigned int *)(bytes + 0x8C) &= ~0x9000u;
            *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
            fn_80129E1C(actor, 1, 0);
            fn_8019BF80(10);
            fn_800A1198(actor);
        }
        break;
    case 1:
        if (fn_800A1DF8(actor, *(void **)(bytes + 0xFE0), 1) != 0) {
            *(void **)(bytes + 0xFE0) = 0;
            *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
        }
        break;
    }
}

void fn_80083AA4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800C513C(int, int, void *);
    extern int fn_80129D10(int, int);
    unsigned char *bytes = actor;
    unsigned char *effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if ((*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u) == 0) {
        *(float *)(bytes + 0x7EC) -= step * 1.4f;
        if (*(float *)(bytes + 0x7EC) < -9.0f)
            *(float *)(bytes + 0x7EC) = -9.0f;
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * step;
    }
    switch (bytes[0x92]) {
    case 0:
        bytes[0x92]++;
        *(unsigned int *)(bytes + 0x17C) &= ~0x70000000u;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10u;
    case 1:
        if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x2D4) + 20.0f) {
            effect = fn_800C513C(0x120, 1, bytes + 0x19C);
            if (effect != 0) {
                *(unsigned int *)(effect + 0xD0) |= 0x2000u;
                *(float *)(effect + 0x9C) = 0.1f;
            }
            fn_80129D10(0, 0x6F);
            *(unsigned int *)(bytes + 0x8C) &= ~0x9000u;
            *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
        }
        break;
    }
}

void fn_80083BD4(void *actor) {
}

void fn_80083BD8(void *actor) {
}

void fn_80083BDC(void *actor)
{
}

void fn_80083BE0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021B080[])(void *);
    extern float lbl_801FD500[];
    extern unsigned char lbl_8021B0C0[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    unsigned char state;

    *(float *)(bytes + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        bytes[0x15B] = 0;
    state = bytes[0x15B];
    if (state == 0) {
        if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2E0)) {
            *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2E0);
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2E0);
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u) == 0)
            lbl_8021B080[bytes[0x90]](actor);
        else
            bytes[0x830] = state;
        *(float *)(bytes + 0x60) = lbl_801FD500[0];
    } else if (state == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if ((*(unsigned int *)(bytes + 0x7A8) & 0x10u) == 0)
            fn_800DD9A0(actor, lbl_8021B0C0);
        fn_800DD4C4(actor);
    }
}

void fn_80083CE0(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *state = (unsigned char *)actor + 0x5E8;
    unsigned char *linked;
    unsigned int flags;

    if (*(short *)(state + 0x102) != 0) {
        linked = *(unsigned char **)(state + 0xC0);
        flags = *(unsigned int *)(linked + 0x38);
        if (flags & 0x40)
            fn_800FE8C0(actor, 2, 1);
        else if (flags & 0x10)
            fn_800FE8C0(actor, 2, 5);
        else
            fn_800FE8C0(actor, 2, 4);
    }
}

void fn_80083D50(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021B0F8[];
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) &= ~0x700u;
    *(unsigned int *)(bytes + 0x8C) &= ~0x8000u;
    *(unsigned int *)(bytes + 0x8C) |= 0x00100000u;
    *(short *)(bytes + 0xFAC) = 0;
    *(float *)(bytes + 0x2E8) = 100.0f;
    fn_800DD9A0(actor, lbl_8021B0F8);
    *(float *)(bytes + 0x7F0) = 3.0f;
    fn_800FE8C0(actor, 1, 0);
}

void fn_80083DC8(void *actor)
{
    extern void (*lbl_8021B09C[])(void *);

    lbl_8021B09C[*((unsigned char *)actor + 0x91)](actor);
}

void fn_80083E00(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *linked = *(unsigned char **)(bytes + 0x250);

    if (linked == 0 ||
        (*(unsigned int *)(linked + 0x8C) & 1) == 0 ||
        (unsigned int)(linked[0x90] - 2) <= 1 ||
        (*(unsigned int *)(linked + 0x90) & 0xFFFFFF00u) == 0x01020600u) {
        fn_800EA618(bytes + 0x250, 0, 0);
        *(unsigned int *)(bytes + 0x8C) |= 0x00840000u;
        bytes[0x794] = linked[0x794];
        *(float *)(bytes + 0x70) = *(float *)(linked + 0x70);
        *(float *)(bytes + 0x60) = *(float *)(linked + 0x60);
        *(float *)(bytes + 0x64) = *(float *)(linked + 0x64) + 30.000002f;
        *(float *)(bytes + 0x68) = *(float *)(linked + 0x68);
        *(Position *)(bytes + 0x25C) = *(Position *)(bytes + 0x60);
        *(float *)(bytes + 0x2E0) = *(float *)(linked + 0x2E0);
        *(float *)(bytes + 0x2D4) = *(float *)(linked + 0x2D4);
        fn_800FE8C0(actor, 1, 1);
    }
}

void fn_80083EF8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801A8D30(void *, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_8021B130[];
    typedef struct {
        unsigned char pad0[0x64];
        float y;
        unsigned char pad68[4];
        float rotation;
        unsigned char pad70[8];
        float scale_x, scale_y, scale_z;
        unsigned char pad84[8];
        unsigned int flags;
        unsigned char pad90[2];
        unsigned char state;
        unsigned char pad93[0x260 - 0x93];
        float saved_y;
        unsigned char pad264[0x2D4 - 0x264];
        float ground;
        unsigned char pad2D8[0x796 - 0x2D8];
        unsigned char triggered;
        unsigned char pad797[0x7E7 - 0x797];
        unsigned char motion_state;
        unsigned int motion_flags;
        float velocity, speed;
    } Actor83EF8;
    Actor83EF8 *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if (bytes->state == 0) {
        fn_801A8D30(actor, 1.0f);
        bytes->flags |= 0x1000u;
        fn_80129E1C(actor, 0, 1);
        bytes->state++;
    }
    if (bytes->triggered != 0) {
        fn_800FE8C0(actor, 3, 0);
        return;
    }
    if ((*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u) == 0) {
        bytes->velocity -= step;
        if (bytes->velocity < -5.0f)
            bytes->velocity = -5.0f;
        bytes->y += bytes->velocity * step;
    }
    {
        float floor = bytes->ground + 40.0f;
        if (bytes->y < floor) {
            bytes->saved_y = floor;
            bytes->y = floor;
            bytes->motion_flags = 0;
            bytes->velocity = 0.0f;
            bytes->speed = 0.0f;
            bytes->motion_state = 0;
        }
    }
    if (bytes->y <= bytes->ground + 40.0f)
        fn_800FE8C0(actor, 3, 0);
    else
        fn_800DD9A0(actor, lbl_8021B130);
    bytes->rotation += step * 0.06f;
    if (bytes->rotation > 0.0f)
        bytes->rotation = 0.0f;
    bytes->scale_x += step * 0.03f;
    if (bytes->scale_x > 1.0f)
        bytes->scale_x = 1.0f;
    bytes->scale_y += step * 0.03f;
    if (bytes->scale_y > 1.0f)
        bytes->scale_y = 1.0f;
    bytes->scale_z += step * 0.03f;
    if (bytes->scale_z > 1.0f)
        bytes->scale_z = 1.0f;
}

void fn_800840D4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021B0A4[])(void *);
    typedef struct {
        unsigned char pad0[0x64];
        float y;
        unsigned char pad68[0x91 - 0x68];
        unsigned char state;
        unsigned char pad92[0x260 - 0x92];
        float saved_y;
        unsigned char pad264[0x2D4 - 0x264];
        float ground;
        unsigned char pad2D8[0x7E7 - 0x2D8];
        unsigned char motion_state;
        int motion_flags;
        float velocity;
        float speed;
    } Actor840D4;
    Actor840D4 *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float floor;

    if ((*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u) == 0) {
        bytes->velocity -= step;
        if (bytes->velocity < -5.0f)
            bytes->velocity = -5.0f;
        bytes->y += bytes->velocity * step;
    }
    floor = bytes->ground + 40.0f;
    if (bytes->y < floor) {
        bytes->saved_y = floor;
        bytes->y = floor;
        bytes->motion_flags = 0;
        bytes->velocity = 0.0f;
        bytes->speed = 0.0f;
        bytes->motion_state = 0;
    }
    lbl_8021B0A4[bytes->state](actor);
}

void fn_80084194(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_80084890(void *);
    extern float fn_80033188(float *, float *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FE808(void *, float, float);
    typedef struct {
        unsigned char pad000[0x64];
        float y;
        float z;
        unsigned char pad06c[0x4];
        float angle;
        unsigned char pad074[0x18];
        unsigned int flags;
        unsigned char pad090[0x2];
        unsigned char state;
        unsigned char pad093[0x15];
        float timer;
        unsigned char pad0ac[0xC8];
        unsigned int flags174;
        unsigned char pad178[0x148];
        unsigned char hit;
        unsigned char pad2c1[0x13];
        float ground;
        unsigned char pad2d8[0x8];
        float ceiling;
        unsigned char pad2e4[0x4C4];
        unsigned int flags7a8;
        unsigned char pad7ac[0x3B];
        unsigned char motion;
        unsigned int motion_flags;
        float velocity;
        float speed;
        unsigned char pad7f4[0x34];
        float target_z;
        unsigned char pad82c[0x4];
        unsigned char field830;
    } Actor84194;
    Actor84194 *a = actor;
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    void *target = lbl_802C6280;

    switch (a->state) {
    case 0:
        if (a->flags7a8 & 0x200u)
            fn_80084890(actor);
        a->field830 = 0;
        a->flags &= ~0x8000u;
        a->flags7a8 |= 0x10u;
        if ((*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x40000000u) == 0) {
            if (a->target_z > a->z)
                a->angle = 0.0f;
            else
                a->angle = 3.1415927f;
        } else {
            if (fn_80033188((float *)(bytes + 0x820), (float *)(bytes + 0x60)) < 0.0f)
                a->angle = 0.0f;
            else
                a->angle = 3.1415927f;
        }
        a->motion = 2;
        a->velocity = 24.0f;
        a->motion_flags = 0x80000100u;
        a->hit = 0;
        a->speed = -16.8f;
        fn_800E348C(bytes, 1, 0, 5, 3);
        a->timer = 0.0f;
        a->state++;
    case 1:
        fn_800E36CC(bytes);
        a->timer += step;
        if (a->timer > 360.0f || a->hit != 0 || (a->flags174 & 0x20u)) {
            fn_800FE8C0(actor, 3, 0);
        } else if (a->y <= a->ground + 40.0f && a->motion == 0) {
            fn_800FE8C0(actor, 3, 0);
        } else if (a->y >= a->ceiling) {
            fn_800FE8C0(actor, 3, 0);
        } else {
            fn_800FE970(target, actor, 0, 0, 45.0f, 0x10020000, 10);
        }
        break;
    }
    if (a->velocity > 0.0f)
        a->velocity += step * 1.4f;
    else
        a->velocity += step * 0.7f;
    fn_800FE808(actor, a->speed * step, a->angle);
}

void fn_800843D0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_80084890(void *);
    extern float fn_80033188(float *, float *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FE808(void *, float, float);
    typedef struct {
        unsigned char pad000[0x64];
        float y, z;
        unsigned char pad06c[4];
        float angle;
        unsigned char pad074[0x18];
        unsigned int flags;
        unsigned char pad090[2];
        unsigned char state;
        unsigned char pad093[0x11];
        float timer, elapsed;
        unsigned char pad0ac[0xC8];
        unsigned int flags174;
        unsigned char pad178[0x148];
        unsigned char hit;
        unsigned char pad2c1[0x13];
        float ground;
        unsigned char pad2d8[8];
        float ceiling;
        unsigned char pad2e4[0x4C4];
        unsigned int flags7a8;
        unsigned char pad7ac[4];
        float saved_y;
        unsigned char pad7b4[8];
        float rise;
        unsigned char pad7c0[0x2C];
        float velocity, speed;
        unsigned char pad7f4[0x34];
        float target_z;
        unsigned char pad82c[4];
        unsigned char field830;
    } Actor843D0;
    Actor843D0 *a = actor;
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    void *target = lbl_802C6280;

    a->velocity = step;
    switch (a->state) {
    case 0:
        if (a->flags7a8 & 0x200u)
            fn_80084890(actor);
        a->field830 = 0;
        a->flags &= ~0x8000u;
        a->flags7a8 |= 0x10u;
        if ((*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x40000000u) == 0) {
            if (a->target_z > a->z)
                a->angle = 0.0f;
            else
                a->angle = 3.1415927f;
        } else {
            if (fn_80033188((float *)(bytes + 0x820), (float *)(bytes + 0x60)) < 0.0f)
                a->angle = 0.0f;
            else
                a->angle = 3.1415927f;
        }
        a->timer = 60.0f;
        a->saved_y = a->y;
        a->elapsed = 0.0f;
        a->rise = 0.0f;
        a->hit = 0;
        fn_800E348C(bytes, 1, 0, 5, 3);
        a->state++;
    case 1:
        fn_800E36CC(bytes);
        if (a->timer > 0.0f)
            a->y = a->saved_y + a->rise;
        a->rise += step * 4.0f;
        if (a->rise > 60.000004f)
            a->rise = 60.000004f;
        a->speed = -16.8f;
        fn_800FE808(actor, step * a->speed, a->angle);
        a->timer -= step;
        if (a->timer < 0.0f && a->y <= a->ground)
            fn_800FE8C0(actor, 3, 0);
        a->elapsed += step;
        if (a->elapsed > 360.0f || a->hit != 0 || (a->flags174 & 0x20u) || a->y >= a->ceiling)
            fn_800FE8C0(actor, 3, 0);
        else
            fn_800FE970(target, actor, 0, 0, 45.0f, 0x10020000, 10);
        break;
    }
}

void fn_80084634(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_80084890(void *);
    extern float fn_80033188(float *, float *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    typedef struct {
        unsigned char pad000[0x64];
        float y;
        float z;
        unsigned char pad06c[0x4];
        float angle;
        unsigned char pad074[0x18];
        unsigned int flags;
        unsigned char pad090[0x2];
        unsigned char state;
        unsigned char pad093[0x15];
        float timer;
        unsigned char pad0ac[0xC8];
        unsigned int flags174;
        unsigned char pad178[0x148];
        unsigned char hit;
        unsigned char pad2c1[0x13];
        float ground;
        unsigned char pad2d8[0x8];
        float ceiling;
        unsigned char pad2e4[0x4C4];
        unsigned int flags7a8;
        unsigned char pad7ac[0x3B];
        unsigned char motion;
        unsigned int motion_flags;
        float velocity;
        float speed;
        unsigned char pad7f4[0x34];
        float target_z;
        unsigned char pad82c[0x4];
        unsigned char field830;
    } Actor84634;
    Actor84634 *a = actor;
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    void *target = lbl_802C6280;

    switch (a->state) {
    case 0:
        if (a->flags7a8 & 0x200u)
            fn_80084890(actor);
        a->field830 = 0;
        a->flags &= ~0x8000u;
        a->flags7a8 |= 0x10u;
        if ((*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x40000000u) == 0) {
            if (a->target_z > a->z)
                a->angle = 0.0f;
            else
                a->angle = 3.1415927f;
        } else {
            if (fn_80033188((float *)(bytes + 0x820), (float *)(bytes + 0x60)) < 0.0f)
                a->angle = 0.0f;
            else
                a->angle = 3.1415927f;
        }
        a->motion = 2;
        a->speed = 0.0f;
        a->velocity = 24.0f;
        a->motion_flags = 0x80000100u;
        a->hit = 0;
        fn_800E348C(bytes, 1, 0, 5, 3);
        a->timer = 0.0f;
        a->state++;
    case 1:
        fn_800E36CC(bytes);
        a->timer += step;
        if (a->timer > 360.0f || a->hit != 0 || (a->flags174 & 0x20u)) {
            fn_800FE8C0(actor, 3, 0);
        } else if (a->ground + 1500.0f <= a->y || (a->y <= a->ground + 40.0f && a->motion == 0)) {
            fn_800FE8C0(actor, 3, 0);
        } else if (a->y >= a->ceiling) {
            fn_800FE8C0(actor, 3, 0);
        } else {
            /* Preserve the original local vector setup; the helper uses a null offset. */
            float offset[3];
            offset[0] = 0.0f;
            offset[1] = -10.0f;
            offset[2] = 0.0f;
            fn_800FE970(target, actor, 0, 0, 45.0f, 0x10020000, 10);
        }
        break;
    }
    if (a->velocity > 0.0f)
        a->velocity += step * 1.4f;
    else
        a->velocity += step * 0.7f;
}

void fn_80084890(void *actor)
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

void fn_800848F0(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800A1FE0(void *, void *);
    extern int fn_800A1DF8(void *, void *, int);
    extern int fn_80129D10(int, int);
    extern void *fn_800C513C(int, int, void *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8019BF80(int);
    extern void fn_800A1198(void *);
    extern float lbl_801FD5AC[], lbl_801FD5B0[], lbl_801FD5B4[];
    unsigned char *bytes = actor;
    unsigned char *linked = *(unsigned char **)(bytes + 0x250);
    unsigned char *effect;
    float matrix[12];
    Vector rotation;
    unsigned char state = bytes[0x92];
    int count;

    switch (state) {
    case 0:
        *(unsigned int *)(bytes + 0x8C) &= ~0x9000u;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10u;
        *(unsigned int *)(bytes + 0x8C) &= ~4u;
        if (linked != 0) {
            *(unsigned int *)(bytes + 0x8C) |= 0x40000u;
            bytes[0x794] = linked[0x794];
            *(float *)(bytes + 0x70) = *(float *)(linked + 0x70);
            rotation = *(Vector *)(linked + 0x6C);
            fn_800F89C4(matrix, &rotation);
            fn_801C8A50(matrix, (float *)(bytes + 0x60), (float *)(bytes + 0x60));
            fn_801C8C60((float *)(bytes + 0x60), (float *)(linked + 0x60), (float *)(bytes + 0x60));
            *(unsigned int *)(bytes + 0x8C) |= 0x1000u;
            *(float *)(bytes + 0x25C) = *(float *)(linked + 0x60);
            *(float *)(bytes + 0x260) = *(float *)(linked + 0x64);
            *(float *)(bytes + 0x264) = *(float *)(linked + 0x68);
            fn_800EA618(bytes + 0x250, 0, 0);
            *(float *)(bytes + 0x2E0) = *(float *)(linked + 0x2E0);
            *(float *)(bytes + 0x2D4) = *(float *)(linked + 0x2D4);
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000u)
            bytes[0x93] = 1;
        if (bytes[0x93] != 0) {
            *(void **)(bytes + 0xFE4) = fn_800A1FE0(actor, 0);
            if (*(void **)(bytes + 0xFE4) == 0)
                *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
            fn_80129D10(0, 0xB3);
            bytes[0x92]++;
            *(float *)(bytes + 0xA4) = 0.0f;
            bytes[0x796] = 0;
        } else {
            effect = fn_800C513C(0x126, 1, bytes + 0x19C);
            if (effect != 0) {
                *(unsigned int *)(effect + 0xD0) |= 0x2000u;
                *(float *)(effect + 0x9C) = 0.1f;
            }
            *(unsigned int *)(bytes + 0x8C) &= ~0x9000u;
            *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
            fn_80129E1C(actor, 1, 0);
            count = 0;
            if (*(float *)(bytes + 0x1044) < lbl_801FD5AC[0])
                count = 9;
            else if (*(float *)(bytes + 0x1044) < lbl_801FD5B0[0])
                count = 6;
            else if (*(float *)(bytes + 0x1044) < lbl_801FD5B4[0])
                count = 3;
            fn_8019BF80(count);
            fn_800A1198(actor);
        }
        break;
    case 1:
        if (fn_800A1DF8(actor, *(void **)(bytes + 0xFE4), 1) != 0) {
            *(void **)(bytes + 0xFE4) = 0;
            *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
        }
        break;
    }
}

void fn_80084B60(void *actor) {
}

void fn_80084B64(void *actor) {
}

void fn_80084B68(void *actor) {
}

void fn_80084B6C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021B168[])(void *);
    extern float lbl_801FD5B8[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;

    *(float *)(bytes + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u) == 0)
            lbl_8021B168[bytes[0x90]](actor);
        else
            bytes[0x830] = 0;
        *(float *)(bytes + 0x60) = lbl_801FD5B8[0];
    } else if (bytes[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0)
        fn_800A402C(actor);
    else
        fn_800DD4C4(actor);
}

void fn_80084C3C(void *actor) {
}

void fn_80084C40(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) = (*(unsigned int *)(bytes + 0x8C) & 0xFFFF68FBu) | 0x00100000u;
    *(short *)(bytes + 0xFAC) = 0;
    *(float *)(bytes + 0x2E8) = 100.0f;
    fn_800FE8C0(actor, 1, 0);
}

void fn_80084C98(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    typedef struct { int id; float x, y, z; unsigned int rest[10]; } Descriptor;
    extern const Descriptor lbl_801FD5C0;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9124(float *, float *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float matrix[12];
    Vector movement;
    Descriptor collision __attribute__((aligned(8))) = lbl_801FD5C0;
    Vector rotation;
    unsigned char *effect;

    switch (bytes[0x92]) {
    case 0:
        *(float *)(bytes + 0x7AC) = 0.0f;
        *(float *)(bytes + 0x7B0) = 0.0f;
        *(float *)(bytes + 0x7B4) = 3.0f;
        movement.x = *(float *)(target + 0x60);
        movement.y = *(float *)(target + 0x64) + 100.0f;
        movement.z = *(float *)(target + 0x68);
        *(float *)(bytes + 0x6C) = -fn_800E9124((float *)(bytes + 0x60), (float *)&movement);
        *(float *)(bytes + 0x70) = 0.0f;
        *(float *)(bytes + 0x74) = 0.0f;
        *(float *)(bytes + 0xA4) = 0.0f;
        bytes[0x796] = 0;
        effect = fn_800C503C(0x241, 0x18, *(void **)(bytes + 0x84), 0);
        *(void **)(bytes + 0xFE4) = effect;
        if (effect != 0) {
            *(unsigned int *)(effect + 0xD0) |= 0x6000u;
            *(short *)(effect + 0xD4) = -1;
            effect[0x10B] = 8;
            *(float *)(effect + 0x7C) = 1.5707964f - *(float *)(bytes + 0x6C);
            *(float *)(effect + 0x98) = 0.5f;
            *(float *)(effect + 0x9C) = 0.02f;
        }
        bytes[0x92]++;
        /* fall through */
    case 1:
        if (bytes[0x796] == 0) {
            collision.y *= *(float *)(bytes + 0x7C);
            fn_800DD9A0(actor, &collision);
            collision.y = -collision.y;
            fn_800DD9A0(actor, &collision);
        }
        *(float *)(bytes + 0x7C) += 0.005f;
        if (*(float *)(bytes + 0x7C) > 1.4f)
            *(float *)(bytes + 0x7C) = 1.4f;
        rotation = *(Vector *)(bytes + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(bytes + 0x7AC), (float *)&movement);
        *(float *)(bytes + 0x60) += movement.x * step;
        *(float *)(bytes + 0x64) += movement.y * step;
        *(float *)(bytes + 0x68) += movement.z * step;
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= 120.0f) {
            effect = *(unsigned char **)(bytes + 0xFE4);
            if (effect != 0) {
                *(float *)(effect + 0xC4) = 0.9f;
                *(unsigned int *)(effect + 0x10C) = 0x01040100u;
                *(unsigned int *)(effect + 0xD0) &= ~0x2000u;
                *(float *)(effect + 0x9C) = 0.02f;
            }
            bytes[0x92]++;
            *(float *)(bytes + 0xA4) = 0.0f;
            *(float *)(bytes + 0x7B4) = 2.0f;
            *(void **)(bytes + 0xFE4) = 0;
        }
        break;
    case 2:
        rotation = *(Vector *)(bytes + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(bytes + 0x7AC), (float *)&movement);
        *(float *)(bytes + 0x60) += movement.x * step;
        *(float *)(bytes + 0x64) += movement.y * step;
        *(float *)(bytes + 0x68) += movement.z * step;
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= 120.0f)
            fn_800FE8C0(actor, 3, 0);
        break;
    }
}

void fn_80085044(void *actor)
{
}

void fn_80085048(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_80085058(void *actor) {
}

void fn_8008505C(void *actor) {
}

void fn_80085060(void *actor) {
}

void fn_80085064(void *actor)
{
    typedef struct { float x, y, z; } Position85064;
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A28EC(void *, int);
    extern void fn_8019C5C0(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    extern void (*lbl_8021B264[])(void *);
    extern unsigned char lbl_8021B184[];
    unsigned char *bytes = actor;
    unsigned char *collision = bytes + 0x5E8;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if (*(short *)(collision + 0x102) > 0) {
        *(Position85064 *)(bytes + 0x7AC) = *(Position85064 *)(*(unsigned char **)(*(unsigned char **)(collision + 0xC0) + 0x28) + 0x184);
        *(short *)(bytes + 0xA2) = (*(unsigned char **)(collision + 0xC0))[0x94];
        fn_800FE8C0(actor, 2, 0);
    }
    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u) == 0) {
            *(float *)(bytes + 0x7EC) -= step * 1.8f;
            if (*(float *)(bytes + 0x7EC) < -22.0f)
                *(float *)(bytes + 0x7EC) = -22.0f;
            *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * step;
        }
        if (*(float *)(bytes + 0x2D4) <= -32000.0f)
            *(float *)(bytes + 0x2D4) = 0.0f;
        if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x2D4) + *(float *)(bytes + 0xA4)) {
            float ground = *(float *)(bytes + 0x2D4) + *(float *)(bytes + 0xA4);
            float bounce = *(float *)(bytes + 0xA8) * 0.5f;

            *(float *)(bytes + 0x260) = ground;
            *(int *)(bytes + 0x7E8) = 0;
            *(float *)(bytes + 0x64) = ground;
            *(float *)(bytes + 0xA8) = bounce;
            *(float *)(bytes + 0x7EC) = bounce;
            *(float *)(bytes + 0x7F0) = 0.0f;
            bytes[0x7E7] = 0;
        }
        lbl_8021B264[bytes[0x90]](actor);
        if (*(unsigned int *)(bytes + 0x7A8) & 1)
            *(float *)(bytes + 0x60) = 0.0f;
    } else if (bytes[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_8019C5C0(actor);
    } else {
        if ((*(unsigned int *)(bytes + 0x7A8) & 0x10u) == 0)
            fn_800DD9A0(actor, lbl_8021B184);
        fn_800DD4C4(actor);
    }
}

void fn_8008525C(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_8021B1BC[];
    extern unsigned char lbl_8021B1F4[];
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) = (*(unsigned int *)(bytes + 0x8C) & ~0x700u) | 0x00200000u;
    *(float *)(bytes + 0xA4) = 40.0f;
    fn_800DD9A0(actor, lbl_8021B1BC);
    fn_800DD9A0(actor, lbl_8021B1F4);
    *(short *)(bytes + 0xFAC) = 200;
    *(float *)(bytes + 0x6C) = 0.0f;
    bytes[0x830] = 0;
    *(unsigned int *)(bytes + 0x7A8) = 1;
    bytes[0x90]++;
}

void fn_800852EC(void *actor)
{
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x7A8) &= ~0x10u;
    *(float *)(bytes + 0x270) -= 0.3f;
    if (*(float *)(bytes + 0x270) < 0.0f)
        *(float *)(bytes + 0x270) = 0.0f;
    *(float *)(bytes + 0x68) += *(float *)(bytes + 0x270);
}

void fn_80085334(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    typedef struct {
        unsigned char pad0[0x64];
        float y;
        float z;
        float rotation;
        unsigned char pad70[0x22];
        unsigned char state;
        unsigned char pad93[0x9];
        short direction;
        unsigned char pad9E[0x4];
        short code;
        float floor_offset;
        float bounce;
        unsigned char padAC[0x1B4];
        float saved_y;
        unsigned char pad264[0xC];
        float speed;
        unsigned char pad274[0x60];
        float ground;
        unsigned char pad2D8[0x4D0];
        unsigned int flags;
        unsigned char pad7AC[0x8];
        float target_z;
        unsigned char pad7B8[0x34];
        float velocity;
        unsigned char pad7F0[0x7BC];
        unsigned short health;
    } Actor85334;
    Actor85334 *bytes = actor;

    bytes->flags |= 0x10u;
    switch (bytes->state) {
    case 0:
        bytes->health -= 100;
        bytes->floor_offset = 40.0f;
        bytes->speed = 15.0f;
        bytes->y = (bytes->saved_y = bytes->ground + 40.0f);
        bytes->bounce = 20.0f;
        bytes->velocity += 20.0f;
        if (bytes->z > bytes->target_z) {
            bytes->direction = 1;
        } else {
            bytes->direction = -1;
        }
        if (bytes->code == 42) {
            bytes->direction *= -1;
        }
        bytes->state++;
        break;
    case 1:
        bytes->speed -= 0.25f;
        if (bytes->speed < 0.0f) {
            bytes->state++;
        }
        bytes->z = (bytes->speed * bytes->direction) + bytes->z;
        bytes->rotation += (((bytes->speed * 2.0f) * 3.1415927f) / 180.0f) * bytes->direction;
        if (bytes->speed < 8.0f) {
            if (((bytes->rotation * 180.0f) / 3.1415927f) > 0.0f) {
                bytes->rotation = 0.0f;
            } else if (((bytes->rotation * 180.0f) / 3.1415927f) < 0.0f) {
                bytes->rotation = -0.0f;
            }
        }
        if (((bytes->rotation * 180.0f) / 3.1415927f) > 180.0f) {
            bytes->rotation -= 3.1415927f;
        }
        if (((bytes->rotation * 180.0f) / 3.1415927f) < (-180.0f)) {
            bytes->rotation += 3.1415927f;
        }
        break;
    case 2:
        bytes->speed = 0.0f;
        bytes->rotation = bytes->direction * 0.0f;
        fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_80085580(void *actor)
{
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, void *);
    unsigned char *bytes = actor;
    float position[3];
    void *effect;

    if (bytes[0x91] == 0) {
        fn_800067D0(*(signed char *)(bytes + 0x794),
                    *(unsigned int *)(bytes + 0x8C) & 0x80000u,
                    bytes + 0x60, bytes + 0x6C, 0, position, 0, 0);
        effect = fn_800C513C(0x126, 1, position);
        if (effect != 0) {
            *(float *)((unsigned char *)effect + 0x9C) = 0.4f;
            *(float *)((unsigned char *)effect + 0x98) = 1.0f;
        }
    }
    *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
}

void fn_8008561C(void *actor) {
}

void fn_80085620(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338130;
    extern void (*lbl_8021B6A8[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_8019C7CC(void *);
    extern void fn_800A402C(void *);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned short suspended = *(unsigned short *)(lbl_803381B0 + 0x52430);

    lbl_80338130 = *(float *)(lbl_803381B0 + 0x52484);
    if (suspended == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0)
        lbl_8021B6A8[bytes[0x90]](actor);
    else if (bytes[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_8019C7CC(*(void **)(bytes + 0x1060));
        fn_800A402C(actor);
    } else {
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_800856DC(void *actor)
{
}

void fn_800856E0(void *actor)
{
    struct ActorModelMotionVectors;
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void fn_800DDA94(void *, void *, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_801A8ABC(struct ActorModelMotionVectors *, float *, float *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8021B670[];
    unsigned short states[4] = {8, 6, 4, 2};
    float position[3];
    float direction[3];
    unsigned char *bytes = actor;
    unsigned char *child;

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    *(unsigned int *)(bytes + 0x8C) |= 0x18000u;
    fn_800DDA94(actor, lbl_8021B670, 1);
    child = fn_800F47C8(-1, 7, 0xD2, 0, 0.0f,
        *(int *)(bytes + 0x2D0), 0.0f, 0.0f, 0.0f,
        *(int *)(bytes + 0x790), 0);
    *(void **)(bytes + 0x1060) = child;
    if (child != 0) {
        fn_800EA618(child + 0x250, actor, 0);
        if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) == 0x03030000u) {
            *(float *)(child + 0x74) = 3.1415927f;
            *(float *)(child + 0x1B0) = 3.1415927f;
            *(float *)(child + 0x198) = 3.1415927f;
        }
    }
    position[2] = position[1] = position[0] = 0.0f;
    direction[1] = direction[0] = 300.0f;
    direction[2] = 800.0f;
    fn_801A8ABC(actor, position, direction);
    *(short *)(bytes + 0x79A) = -1;
    fn_800FE8D8(actor, bytes[0x90], states[bytes[0x95]], 0, 0);
    bytes[0x90]++;
}

void fn_80085854(void *actor)
{
    typedef struct { float x, y, z; } Vec;
    typedef struct { Vec p[2][5]; } Positions;
    typedef struct { float v[2]; } Speeds;
    typedef struct { char pad[0x1CF0]; float volumes[256][17]; } VolumeContext;
    extern const Positions lbl_801FD6A0[];
    extern const Speeds lbl_801FD718[];
    extern unsigned char lbl_802C6280[], lbl_8021B638[], lbl_8021B280[];
    extern unsigned char *lbl_803381B0;
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800DDA94(void *, void *, int);
    extern void fn_800DDAF0(void *, void *, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8012A688(int *, int, void *, int, int);
    extern int fn_80126AC0(unsigned int, unsigned int);
    extern void fn_8012A7CC(int *, void *, int, int);
    extern void fn_8008626C(void *);
    extern void fn_800E9730(void *, float *, int, int);
    unsigned char *player = lbl_802C6280;
    unsigned char *a = actor;
    typedef struct { unsigned char pad[0x8C]; unsigned int flags; unsigned char pad90[0x274-0x90]; unsigned char r,g,b,a; } ActorColors;
    Vec delta;
    Vec previous;
    Positions positions = lbl_801FD6A0[0];
    Speeds speeds = lbl_801FD718[0];
    int side;
    unsigned char *child;
    int done;
    float volume, factor;

    if (*(unsigned int *)(lbl_803381B0 + 0x124) & 0x40) return;
    previous = *(Vec *)(a + 0x60);
    side = 1;
    if (lbl_803381B0[0xC8D] == 0) side = 0;
    child = *(unsigned char **)(a + 0x1060);
    if (child != 0) {
        switch (a[0x91]) {
        case 8:
        case 9:
            *(unsigned int *)(child + 0x8C) |= 4;
            *(float *)(child + 0x68) -= 20.0f;
            if (*(float *)(child + 0x68) < 0.0f) *(float *)(child + 0x68) = 0.0f;
            break;
        default:
            *(unsigned int *)(child + 0x8C) &= ~4u;
            break;
        }
    }
    *(unsigned int *)(a + 0x178) &= ~0x4000u;
    switch (a[0x91]) {
    case 0:
        *(float *)(a + 0x60) = positions.p[side][4].x;
        *(float *)(a + 0x64) = positions.p[side][4].y;
        *(float *)(a + 0x68) = positions.p[side][4].z;
        break;
    case 1:
        switch (a[0x92]) {
        case 0:
            fn_80129E1C(actor, 0, 0);
            a[0x92]++;
        case 1:
            *(float *)(a + 0x64) -= speeds.v[side] * *(float *)(lbl_803381B0 + 0x52478);
            done = 0;
            if (side == 0 && *(float *)(a + 0x64) <= positions.p[side][3].y) done = 1;
            if (side == 1 && *(float *)(a + 0x64) >= positions.p[side][3].y) done = 1;
            if (done) {
                *(float *)(a + 0x60) = positions.p[side][3].x;
                *(float *)(a + 0x64) = positions.p[side][3].y;
                *(float *)(a + 0x68) = positions.p[side][3].z;
                fn_800FE8D8(actor, a[0x90], 2, 0, 0);
            }
            break;
        }
        break;
    case 2:
        *(float *)(a + 0x60) = positions.p[side][3].x;
        *(float *)(a + 0x64) = positions.p[side][3].y;
        *(float *)(a + 0x68) = positions.p[side][3].z;
        break;
    case 3:
        switch (a[0x92]) {
        case 0:
            fn_80129E1C(actor, 0, 0);
            a[0x92]++;
        case 1:
            *(float *)(a + 0x64) -= speeds.v[side] * *(float *)(lbl_803381B0 + 0x52478);
            done = 0;
            if (side == 0 && *(float *)(a + 0x64) <= positions.p[side][2].y) done = 1;
            if (side == 1 && *(float *)(a + 0x64) >= positions.p[side][2].y) done = 1;
            if (done) {
                *(float *)(a + 0x60) = positions.p[side][2].x;
                *(float *)(a + 0x64) = positions.p[side][2].y;
                *(float *)(a + 0x68) = positions.p[side][2].z;
                fn_800FE8D8(actor, a[0x90], 4, 0, 0);
            }
            break;
        }
        break;
    case 4:
        *(float *)(a + 0x60) = positions.p[side][2].x;
        *(float *)(a + 0x64) = positions.p[side][2].y;
        *(float *)(a + 0x68) = positions.p[side][2].z;
        break;
    case 5:
        switch (a[0x92]) {
        case 0:
            fn_80129E1C(actor, 0, 0);
            a[0x92]++;
        case 1:
            *(float *)(a + 0x64) -= speeds.v[side] * *(float *)(lbl_803381B0 + 0x52478);
            done = 0;
            if (side == 0 && *(float *)(a + 0x64) <= positions.p[side][1].y) done = 1;
            if (side == 1 && *(float *)(a + 0x64) >= positions.p[side][1].y) done = 1;
            if (done) {
                *(float *)(a + 0x60) = positions.p[side][1].x;
                *(float *)(a + 0x64) = positions.p[side][1].y;
                *(float *)(a + 0x68) = positions.p[side][1].z;
                fn_800FE8D8(actor, a[0x90], 6, 0, 0);
            }
            break;
        }
        break;
    case 6:
        *(float *)(a + 0x60) = positions.p[side][1].x;
        *(float *)(a + 0x64) = positions.p[side][1].y;
        *(float *)(a + 0x68) = positions.p[side][1].z;
        break;
    case 7:
        switch (a[0x92]) {
        case 0:
            fn_80129E1C(actor, 0, 0);
            a[0x92]++;
        case 1:
            *(float *)(a + 0x64) -= speeds.v[side] * *(float *)(lbl_803381B0 + 0x52478);
            done = 0;
            if (side == 0 && *(float *)(a + 0x64) <= positions.p[side][0].y) done = 1;
            if (side == 1 && *(float *)(a + 0x64) >= positions.p[side][0].y) done = 1;
            if (done) {
                *(float *)(a + 0x60) = positions.p[side][0].x;
                *(float *)(a + 0x64) = positions.p[side][0].y;
                *(float *)(a + 0x68) = positions.p[side][0].z;
                fn_800FE8D8(actor, a[0x90], 8, 0, 0);
                child = *(unsigned char **)(a + 0x1060);
                if (child != 0) {
                    *(float *)(child + 0x68) = 1200.0f;
                    fn_80129E1C(actor, 1, 0);
                }
            }
            break;
        }
        break;
    case 8:
        *(float *)(a + 0x60) = positions.p[side][0].x;
        *(float *)(a + 0x64) = positions.p[side][0].y;
        *(float *)(a + 0x68) = positions.p[side][0].z;
        break;
    case 9: {
        unsigned char *state;
        fn_800DDA94(actor, lbl_8021B638, 1);
        fn_800DDAF0(actor, lbl_8021B638, 1);
        state = lbl_803381B0;
        *(unsigned int *)(a + 0x178) |= 0x4000;
        volume = 2.0f;
        if ((*(unsigned int *)(state + 0xC8C) & 0xFFFF0000u) == 0x03000000 &&
            (*(unsigned int *)(state + 0xAB0) & 0x0C000000)) volume = 10.0f;
        if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) == 0x03030000 &&
            (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x01800000)) volume = 10.0f;
        factor = (2700.0f - __builtin_fabsf(*(float *)(player + 0x68) - *(float *)(a + 0x68))) / 2700.0f;
        if (*(short *)(a + 0x79A) != -1)
            ((VolumeContext *)lbl_803381B0)->volumes[*(short *)(a + 0x79A)][0] = volume * factor;
        switch (a[0x92]) {
        case 0:
            {
                unsigned char *effect = fn_800C503C(0x125, 0, *(void **)(a + 0x84), 0);
                if (effect != 0) {
                    *(void **)(a + 0xFE0) = effect;
                    {
                        /* Separate flag updates preserve the original ProDG scheduling. */
                        register unsigned int flags asm("r0") = *(unsigned int *)(effect + 0xD0) | 0x4000;
                        register int id asm("r8") = -1;

                        *(unsigned int *)(effect + 0xD0) = flags;
                        *(float *)(effect + 0x48) = 800.0f;
                        *(short *)(effect + 0xD4) = id;
                        *(float *)(effect + 0x98) = 5.0f;
                        *(float *)(effect + 0x7C) = -1.5707964f;
                        *(unsigned int *)(effect + 0xD0) |= 0x01000000;
                        fn_800EA618(effect + 0x258, actor, 0);
                    }
                }
            }
            fn_80129E1C(actor, 2, 0);
            *(short *)(a + 0x79A) = fn_80005378(2, -1, factor * 10.0f);
            *(float *)(a + 0xA4) = 0.0f;
            a[0x92]++;
            break;
        case 1:
            *(unsigned int *)(a + 0x8C) |= 0x10;
            a[0x276] = a[0x275] = (int)(255.0f - *(float *)(a + 0xA4) * 191.0f / 30.0f);
            *(float *)(a + 0xA4) += *(float *)(lbl_803381B0 + 0x52478);
            if (*(float *)(a + 0xA4) > 30.0f) {
                *(float *)(a + 0xA4) = 0.0f;
                if (__builtin_fabsf(*(float *)(player + 0x68) - *(float *)(a + 0x68)) < 2000.0)
                    fn_80005378(2, 10, factor * 40.0f);
                a[0x92]++;
            }
            break;
        case 2:
            fn_8012A688((int *)(a + 0xB34), 3, actor, 5, 0);
            fn_8012A7CC((int *)(a + 0xB34), a + 0x19C, 0x100,
                       (short)fn_80126AC0((unsigned short)*(signed char *)(a + 0x795), 3));
            fn_8012A688((int *)(a + 0xB38), 4, actor, 5, 0);
            fn_8012A7CC((int *)(a + 0xB38), a + 0x19C, 0x100,
                       (short)fn_80126AC0((unsigned short)*(signed char *)(a + 0x795), 4));
            fn_800DDA94(actor, lbl_8021B280, 0x11);
            fn_800DDAF0(actor, lbl_8021B280, 0x11);
            ((ActorColors *)a)->flags |= 0x10;
            ((ActorColors *)a)->r = 255;
            ((ActorColors *)a)->g = 64;
            ((ActorColors *)a)->b = 64;
            ((ActorColors *)a)->a = 255;
            *(float *)(a + 0x68) -= *(float *)(lbl_803381B0 + 0x52478) * 10.0f;
            if (*(float *)(a + 0x68) <= 0.0f || *(float *)(a + 0x68) <= *(float *)(player + 0x68) - 2700.0f) {
                *(float *)(a + 0x60) = positions.p[side][4].x;
                *(float *)(a + 0x64) = positions.p[side][4].y;
                *(float *)(a + 0x68) = positions.p[side][4].z;
                fn_800FE8D8(actor, a[0x90], 0, 0, 0);
                fn_8008626C(actor);
                return;
            }
            break;
        }
        break;
    }
    }
    delta.x = *(float *)(a + 0x60) - previous.x;
    delta.y = *(float *)(a + 0x64) - previous.y;
    delta.z = *(float *)(a + 0x68) - previous.z;
    fn_800E9730(*(void **)(a + 0x304), (float *)&delta, 0, 0);
}

void fn_8008626C(void *actor)
{
    extern void fn_8012A78C(int *);
    extern void fn_80005490(int);
    extern void fn_8019CAC0(void *);
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) &= ~0x10u;
    bytes[0x274] = 0xFF;
    bytes[0x275] = 0xFF;
    bytes[0x276] = 0xFF;
    bytes[0x277] = 0xFF;
    fn_8012A78C((int *)(bytes + 0xB34));
    fn_8012A78C((int *)(bytes + 0xB38));
    fn_80005490(*(short *)(bytes + 0x79A));
    *(short *)(bytes + 0x79A) = -1;
    fn_8019CAC0(*(void **)(bytes + 0xFE0));
    *(void **)(bytes + 0xFE0) = 0;
}

void fn_800862E4(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8008632C(void *actor)
{
}

void fn_80086330(void *actor)
{
}

void fn_80086334(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021B6C4[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;

    *(float *)(bytes + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u) == 0)
            lbl_8021B6C4[bytes[0x90]](actor);
        else
            bytes[0x830] = 0;
        *(float *)(bytes + 0x60) = 0.0f;
    } else if (bytes[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0)
        fn_800A402C(actor);
    else
        fn_800DD4C4(actor);
}

void fn_80086404(void *actor) {
}

void fn_80086408(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801A8D30(void *, float);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021B6EC[];
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) |= 0x00100000u;
    *(float *)(bytes + 0x2E8) = 100.0f;
    *(short *)(bytes + 0xFAC) = 0;
    fn_800DD9A0(actor, lbl_8021B6EC);
    fn_801A8D30(actor, 1.0f);
    *(float *)(bytes + 0x7F0) = 3.0f;
    fn_800FE8C0(actor, 1, 1);
}

void fn_80086488(void *actor)
{
    extern void (*lbl_8021B6E0[3])(void *);
    lbl_8021B6E0[*((unsigned char *)actor + 0x91)](actor);
}

void fn_800864C0(void *actor)
{
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *linked = *(unsigned char **)(bytes + 0x250);

    if (linked[0x90] == 2 ||
        (*(unsigned int *)(linked + 0x90) & 0xFFFFFF00u) == 0x01020500u) {
        fn_800EA618(bytes + 0x250, 0, 0);
        *(unsigned int *)(bytes + 0x8C) |= 0x40000u;
        *(float *)(bytes + 0x70) = *(float *)(linked + 0x70);
        *(float *)(bytes + 0x60) = *(float *)(linked + 0x60);
        *(float *)(bytes + 0x64) = *(float *)(linked + 0x64) + 35.0f;
        *(float *)(bytes + 0x68) = *(float *)(linked + 0x68);
        bytes[0x794] = linked[0x794];
        fn_800FE8C0(actor, 1, 1);
    }
}

void fn_80086570(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    if (bytes[0x92] == 0) {
        fn_80129E1C(actor, 0, 0);
        bytes[0x92]++;
    }
    if ((*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u) == 0) {
        *(float *)(bytes + 0x7EC) -= delta * 1.8f;
        if (*(float *)(bytes + 0x7EC) < -20.0f)
            *(float *)(bytes + 0x7EC) = -20.0f;
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * delta;
    }
    if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x2D4) + 40.0f) {
        *(float *)(bytes + 0x64) = *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2D4) + 40.0f;
        *(unsigned int *)(bytes + 0x7E8) = 0;
        *(float *)(bytes + 0x7F0) = *(float *)(bytes + 0x7EC) = 0.0f;
        bytes[0x7E7] = 0;
    }
    *(float *)(bytes + 0x6C) += delta * 0.06f;
    if (*(float *)(bytes + 0x6C) > 0.0f)
        *(float *)(bytes + 0x6C) = 0.0f;
    *(float *)(bytes + 0x78) += delta * 0.03f;
    if (*(float *)(bytes + 0x78) > 1.0f)
        *(float *)(bytes + 0x78) = 1.0f;
    *(float *)(bytes + 0x7C) += delta * 0.03f;
    if (*(float *)(bytes + 0x7C) > 1.0f)
        *(float *)(bytes + 0x7C) = 1.0f;
    *(float *)(bytes + 0x80) += delta * 0.03f;
    if (*(float *)(bytes + 0x80) > 1.0f)
        *(float *)(bytes + 0x80) = 1.0f;
    if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) + 40.0f) {
        fn_80129E1C(actor, 2, 0);
        *(float *)(bytes + 0x64) = *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2D4) - 10.0f;
        fn_800FE8C0(actor, 1, 2);
    }
}

void fn_80086730(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_8012A688(int *, int, void *, int, int);
    extern int fn_800DE5C4(float *, void *, float *, float *, float *);
    extern void fn_8018D940(void *, int, int);
    unsigned char *p = actor;
    unsigned char *player = lbl_802C6280;
    struct Effect { unsigned char pad0[0x48]; float x;
        unsigned char pad1[0x4C]; float scale;
        unsigned char pad2[0x34]; unsigned int flags;
        unsigned char pad3[0x164]; float duration; };
    struct Effect *effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float position[3], bounds[3], translation[3], rotation[3];

    switch (p[0x92]) {
    case 0:
        fn_80129E1C(actor, 3, 0);
        *(unsigned int *)(p + 0x8C) &= ~4u;
        fn_800067D0(*(signed char *)(p + 0x794), *(unsigned int *)(p + 0x8C) & 0x80000u,
                    p + 0x60, p + 0x6C, 0, position, 0, 0);
        effect = fn_800C513C(0x245, 1, position);
        if (effect) {
            effect->duration = 10.0f;
            effect->flags |= 0x2000u;
            effect->scale = 2.2f;
        }
        effect = fn_800C513C(0x247, 1, position);
        if (effect) {
            effect->duration = 10.0f;
            effect->flags |= 0x2000u;
            effect->scale = 2.3f;
        }
        *(void **)(p + 0xFE0) = effect;
        *(float *)(p + 0xA4) = 0.0f;
        *(float *)(p + 0xA8) = 0.0f;
        p[0x92]++;
        break;
    case 1:
        *(float *)(p + 0xA8) += step;
        if (*(float *)(p + 0xA8) >= 9.0f) {
            fn_800067D0(*(signed char *)(p + 0x794), *(unsigned int *)(p + 0x8C) & 0x80000u,
                        p + 0x60, p + 0x6C, 0, position, 0, 0);
            effect = fn_800C513C(0x8246, 1, position);
            if (effect) {
                effect->flags |= 0x2004u;
                effect->duration = 10.0f;
                effect->x += 120.0f;
                effect->scale = 2.2f;
            }
            effect = fn_800C513C(0x8246, 1, position);
            if (effect) {
                effect->flags |= 0x2000u;
                effect->duration = 10.0f;
                effect->x -= 120.0f;
                effect->scale = 2.2f;
            }
            *(float *)(p + 0xA8) = 0.0f;
            p[0x92]++;
        }
        break;
    case 2:
        *(float *)(p + 0xA8) += step;
        if (*(float *)(p + 0xA8) >= 6.0f) {
            fn_80129E1C(actor, 4, 0);
            fn_800067D0(*(signed char *)(p + 0x794), *(unsigned int *)(p + 0x8C) & 0x80000u,
                        p + 0x60, p + 0x6C, 0, position, 0, 0);
            effect = fn_800C513C(0x247, 1, position);
            if (effect) {
                effect->flags |= 0x2004u;
                effect->duration = 10.0f;
                effect->x += 60.0f;
                effect->scale = 2.0f;
            }
            *(void **)(p + 0xFEC) = effect;
            effect = fn_800C513C(0x247, 1, position);
            if (effect) {
                effect->flags |= 0x2000u;
                effect->duration = 10.0f;
                effect->x -= 60.0f;
                effect->scale = 2.0f;
            }
            *(void **)(p + 0xFF0) = effect;
            *(float *)(p + 0xA8) = 0.0f;
            p[0x92]++;
        }
        break;
    case 3:
        *(float *)(p + 0xA8) += step;
        if (*(float *)(p + 0xA8) >= 6.0f) {
            fn_80129E1C(actor, 5, 0);
            fn_800067D0(*(signed char *)(p + 0x794), *(unsigned int *)(p + 0x8C) & 0x80000u,
                        p + 0x60, p + 0x6C, 0, position, 0, 0);
            effect = fn_800C513C(0x247, 1, position);
            if (effect) {
                effect->flags |= 0x2004u;
                effect->duration = 10.0f;
                effect->x += 120.0f;
                effect->scale = 2.3f;
            }
            *(void **)(p + 0xFE4) = effect;
            effect = fn_800C513C(0x247, 1, position);
            if (effect) {
                effect->flags |= 0x2000u;
                effect->duration = 10.0f;
                effect->x -= 120.0f;
                effect->scale = 2.3f;
            }
            *(void **)(p + 0xFE8) = effect;
            *(float *)(p + 0xA8) = 0.0f;
            p[0x92]++;
        }
        /* fall through */
    case 4:
        fn_8012A688((int *)(p + 0xB34), 6, actor, 0, 0);
        break;
    }
    *(float *)(p + 0xA4) += step;
    if (*(float *)(p + 0xA4) >= 360.0f) {
        fn_80129E1C(actor, 7, 0);
        fn_800FE8C0(actor, 3, 0);
    }
    rotation[0] = 0.0f;
    rotation[1] = 0.0f;
    rotation[2] = 0.0f;
    translation[0] = 0.0f;
    translation[1] = 60.0f;
    translation[2] = 0.0f;
    bounds[0] = 90.0f;
    bounds[1] = 60.0f;
    bounds[2] = 40.0f;
    if (p[0x92] != 0 && fn_800DE5C4((float *)(player + 0x19C), actor, translation, rotation, bounds))
        fn_8018D940(player, 0, 0);
    if (p[0x92] > 2) {
        translation[0] = 100.0f;
        translation[1] = 60.0f;
        translation[2] = 0.0f;
        if (fn_800DE5C4((float *)(player + 0x19C), actor, translation, rotation, bounds))
            fn_8018D940(player, 0, 0);
        translation[0] = -100.0f;
        translation[1] = 60.0f;
        translation[2] = 0.0f;
        if (fn_800DE5C4((float *)(player + 0x19C), actor, translation, rotation, bounds))
            fn_8018D940(player, 0, 0);
    }
}

void fn_80086D64(void *actor)
{
}

void fn_80086D68(void *actor)
{
    typedef struct {
        unsigned char pad[0xFE0];
        unsigned char *effects[5];
    } ActorEffects;
    extern int fn_80129E1C(void *, int, int);
    unsigned char *bytes = actor;
    ActorEffects *state = actor;
    int i;

    for (i = 0; i < 5; i++) {
        unsigned char *effect = state->effects[i];
        if (effect != 0) {
            *(unsigned int *)(effect + 0xD0) &= ~0x2000u;
            *(float *)(effect + 0xC4) = 0.9f;
            *(unsigned int *)(effect + 0x10C) = 0x01040100;
            *(short *)(effect + 0xD4) = 0;
            *(float *)(effect + 0x9C) = 0.02f;
            effect[0xA4] = 2;
        }
        state->effects[i] = 0;
    }
    *(unsigned int *)(bytes + 0x8C) &= 0xFFFF6FFFu;
    *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
    fn_80129E1C(actor, 8, 0);
}

void fn_80086E20(void *actor)
{
}

void fn_80086E24(void *actor)
{
}

void fn_80086E28(void *actor)
{
}

void fn_80086E2C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8021B724[];
    extern float lbl_80338134;
    extern void (*lbl_8021B75C[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void fn_800A3E60(void *, void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned char *player = lbl_802C6280;
    unsigned short suspended = *(unsigned short *)(lbl_803381B0 + 0x52430);
    unsigned char state;

    lbl_80338134 = *(float *)(lbl_803381B0 + 0x52484);
    if (suspended == 0)
        bytes[0x15B] = 0;
    if (bytes[0x95] == 1)
        state = player[0x15B];
    else
        state = bytes[0x15B];
    if (state == 0) {
        *(float *)(bytes + 0x7EC) -= lbl_80338134 * 1.8f;
        if (*(float *)(bytes + 0x7EC) < -20.0f)
            *(float *)(bytes + 0x7EC) = -20.0f;
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * lbl_80338134;
        if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2E0))
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2E0);
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) + 600.0f) {
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2D4) + 600.0f;
            *(float *)(bytes + 0x7EC) = 0.0f;
        }
        lbl_8021B75C[bytes[0x90]](actor);
    } else if (bytes[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if (bytes[0x95] == 0)
            fn_800A3E60(actor, lbl_8021B724, 1);
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_80086FA4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *state = (unsigned char *)actor + 0x5E8;
    unsigned char *linked;

    if (*(short *)(state + 0x102) == 0)
        return;
    linked = *(unsigned char **)(state + 0xC0);
    if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000u) == 0)
        return;
    if ((*(unsigned int *)(linked + 0x38) & 0x40) == 0)
        return;
    *(float *)((unsigned char *)actor + 0x7EC) = 8.0f;
}

void fn_80086FE4(void *actor)
{
    typedef struct { unsigned int words[14]; } Attachment;
    typedef struct { Attachment item[3]; } Attachments;
    struct ActorModelMotionVectors;
    extern const Attachments lbl_801FD7E8;
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_801A8ABC(struct ActorModelMotionVectors *, float *, float *);
    float position[3];
    float direction[3];
    Attachments attachments = lbl_801FD7E8;
    unsigned char *bytes = actor;
    unsigned char *effect;

    fn_800DD9A0(actor, &attachments.item[0]);
    fn_800DD9A0(actor, &attachments.item[1]);
    fn_800DD9A0(actor, &attachments.item[2]);
    *(unsigned int *)(bytes + 0x8C) |= 0x10110050u;
    *(unsigned int *)(bytes + 0x8C) &= ~0x700u;
    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    if (bytes[0x95] == 1) {
        effect = fn_800C503C(0x125, 0, *(void **)(bytes + 0x84), 0);
        if (effect != 0) {
            *(void **)(bytes + 0xFB8) = effect;
            *(unsigned int *)(effect + 0xD0) |= 0x4000u;
            *(float *)(effect + 0x44) = -640.0f;
            *(short *)(effect + 0xD4) = -1;
            *(float *)(effect + 0x7C) = 3.1415927f;
            *(float *)(effect + 0x98) = 1.0f;
            *(unsigned int *)(effect + 0xD0) |= 0x00100000u;
            *(unsigned int *)(effect + 0x10C) = 0x02000007u;
            *(float *)(effect + 0xB4) = 128.0f;
        }
    }
    position[2] = position[1] = position[0] = 0.0f;
    direction[0] = 300.0f;
    direction[1] = 500.0f;
    direction[2] = 300.0f;
    fn_801A8ABC(actor, position, direction);
    bytes[0x90]++;
}

void fn_80087188(void *actor)
{
    typedef struct { unsigned int first[3]; float y; unsigned int rest[10]; } Attachment;
    typedef struct { unsigned int words[3]; } Vector;
    extern const Attachment lbl_801FD8AC;
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338134;
    extern float fn_8019D6A4(void);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_801208B0(int);
    extern int fn_8012A0C4(unsigned short, int);
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_80005378(int, int, float);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_8018A990(int);
    Attachment attachment = lbl_801FD8AC;
    unsigned char *bytes = actor;
    unsigned char *camera = *(unsigned char **)(lbl_803381B0 + 0x1DDC);
    unsigned char *effect = *(unsigned char **)(bytes + 0xFB8);
    unsigned char *camera_state = camera + 0x1E0;
    short i;
    unsigned char *context;

    if (bytes[0x95] != 0) {
        switch (bytes[0x91]) {
        case 0:
            *(float *)(bytes + 0xA8) = 0.0f;
            *(float *)(bytes + 0xA4) = fn_8019D6A4() * 240.0f + 70.0f;
            *(Vector *)(bytes + 0x7AC) = *(Vector *)(bytes + 0x60);
            if (*(unsigned int *)camera_state & 1) {
                *(float *)(camera_state + 4) = 0.0f;
                *(float *)(camera_state + 0xC) = 0.0f;
                *(float *)(camera_state + 8) = 600.0f;
                fn_800EA618(camera + 0x208, actor, 0);
            }
            bytes[0x91]++;
            break;
        case 1:
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x20000000u) {
                effect = fn_800C503C(0x141, 0x33, *(void **)(bytes + 0x84), 0);
                if (effect != 0) {
                    *(float *)(effect + 0x44) = -640.0f;
                    *(short *)(effect + 0xD4) = -1;
                    *(unsigned int *)(effect + 0xD0) |= 0x00100000u;
                    *(float *)(effect + 0x9C) = 0.5f;
                }
            }
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000u) {
                if (*(int *)(bytes + 0x800) == 0)
                    *(int *)(bytes + 0x800) = fn_80129E1C(actor, 0, 0);
                *(float *)(bytes + 0xA8) += lbl_80338134 * 1.2f;
                if (*(float *)(bytes + 0xA8) > 70.0f)
                    *(float *)(bytes + 0xA8) = 70.0f;
                if (*(float *)(bytes + 0x64) < -7720.0f)
                    *(float *)(bytes + 0x7EC) += lbl_80338134 * 1.9f;
                else
                    *(float *)(bytes + 0x7EC) += lbl_80338134 * 1.7099999f;
            } else {
                *(float *)(bytes + 0xA4) -= lbl_80338134;
            }
            if (*(float *)(bytes + 0xA4) < 0.0f ||
                (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x10000000u)) {
                if (*(int *)(bytes + 0x800) != 0) {
                    fn_801208B0(*(int *)(bytes + 0x800));
                    *(int *)(bytes + 0x800) = 0;
                }
                if (*(float *)(bytes + 0xA8) != 0.0f)
                    fn_80129E1C(actor, 2, 0);
                else
                    fn_80129E1C(actor, 1, 0);
                bytes[0x91] = 2;
                *(float *)(bytes + 0x7EC) = 20.0f;
            } else {
                *(float *)(effect + 0x98) = (*(float *)(bytes + 0xA8) / 70.0f) * 5.0f + 1.0f;
            }
            break;
        case 2:
            if (!fn_8012A0C4((signed char)bytes[0x795], 3))
                fn_80129E1C(actor, 3, 0);
            if (!fn_8012A0C4((signed char)bytes[0x795], 4))
                fn_80129E1C(actor, 4, 0);
            if (*(float *)(bytes + 0x7EC) < 0.0f) {
                *(float *)(bytes + 0x7EC) -= lbl_80338134 * 0.9f;
                for (i = 0; i < 4; i++) {
                    attachment.y += 100.0f;
                    fn_800DD9A0(actor, &attachment);
                }
                *(float *)(effect + 0x98) -= 0.1f;
                if (*(float *)(effect + 0x98) < 1.0f)
                    *(float *)(effect + 0x98) = 1.0f;
            } else {
                *(float *)(bytes + 0x7EC) =
                    (*(float *)(bytes + 0x7EC) + lbl_80338134 * 1.4f) +
                    (*(float *)(bytes + 0xA8) / 70.0f * 0.32f) * lbl_80338134;
            }
            if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) + 600.0f)
                bytes[0x91]++;
            break;
        case 3:
            fn_80129E1C(actor, 5, 0);
            fn_80005378(2, 30, 20.0f);
            *(float *)(bytes + 0x60) = *(float *)(bytes + 0x7AC);
            *(float *)(bytes + 0x68) = *(float *)(bytes + 0x7B4);
            bytes[0x91] = 0;
            break;
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000u) &&
            (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x04000000u)) {
            *(unsigned int *)(lbl_803381B0 + 0xA78) |= 0x00400000u;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(600.0f, *(float *)(bytes + 0x64) - *(float *)(bytes + 0x7B0) + -8450.0f,
                        -84.0f, 0.67f, 11.76f, 550.0f);
            context = lbl_803381B0;
            *(float *)(context + 0x1BFC) = 0.2f;
            *(float *)(context + 0x1C00) = 0.2f;
            *(unsigned int *)(context + 0xA78) |= 0x08000000u;
            *(unsigned int *)(bytes + 0xA14) |= 0x80000000u;
            *(unsigned int *)(context + 0xA78) |= 0x00800000u;
        } else {
            if (*(int *)(bytes + 0xA14) < 0) {
                fn_8018A990(1);
                *(unsigned int *)(bytes + 0xA14) &= 0x7FFFFFFFu;
            }
        }
        *(float *)(effect + 0x44) = -600.0f - *(float *)(effect + 0x98) * 40.0f;
        if (bytes[0x275] <= 250)
            bytes[0x275] += 4;
        if (bytes[0x275] + 4 > 255)
            bytes[0x275] = 255;
        if (bytes[0x276] <= 250)
            bytes[0x276] += 4;
        if (bytes[0x276] + 4 > 255)
            bytes[0x276] = 255;
    }
}

void fn_80087764(void *actor)
{
    typedef struct { unsigned int first[3]; float y; unsigned int rest[10]; } Attachment;
    extern const Attachment lbl_801FD8AC;
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338134;
    extern unsigned char fn_800A3F44(void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_80005378(int, int, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8019BF80(int);
    Attachment attachment = lbl_801FD8AC;
    unsigned char *bytes = actor;
    short i;
    float step;
    unsigned char *context;

    bytes[0x830] = 0;
    fn_800A3F44(actor, 1);
    if (bytes[0x91] == 1) {
        switch (bytes[0x92]) {
        case 0:
            context = lbl_803381B0;
            *(float *)(bytes + 0x7EC) = 16.0f;
            if (*(unsigned int *)(context + 0xAA4) & 0x40000000u)
                *(float *)(bytes + 0x7EC) += 5.0f;
            bytes[0x92]++;
            break;
        case 1:
            if (*(float *)(bytes + 0x7EC) < 0.0f) {
                if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000u)
                    *(float *)(bytes + 0x7EC) += 0.05f;
                step = lbl_80338134;
                *(float *)(bytes + 0x7EC) -= step * 1.4f;
                *(float *)(bytes + 0x7EC) -= step * 1.6f;
                for (i = 0; i < 4; i++) {
                    attachment.y += 100.0f;
                    fn_800DD9A0(actor, &attachment);
                }
            } else {
                if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000u)
                    *(float *)(bytes + 0x7EC) += 0.05f;
                *(float *)(bytes + 0x7EC) += lbl_80338134 * 1.4f;
            }
            if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) + 600.0f)
                bytes[0x92]++;
            break;
        case 2:
            fn_80005378(2, 30, 20.0f);
            fn_80129E1C(actor, 5, 0);
            fn_800FE8C0(actor, 1, 0);
            break;
        }
    } else {
        fn_8019BF80(10);
        fn_800FE8C0(actor, 1, 0);
    }
}

void fn_800879B8(void *actor)
{
}

void fn_800879BC(void *actor) {
}

void fn_800879C0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338138;
    extern void (*lbl_8021B9A8[])(void *);
    extern unsigned char lbl_8021B8C8[], lbl_8021B778[];
    extern void fn_800A28EC(void *, int);
    extern void fn_8019CAC0(void *);
    extern void fn_800A402C(void *);
    extern void fn_8008845C(void *);
    extern void fn_800A3E60(void *, void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned short suspended = *(unsigned short *)(lbl_803381B0 + 0x52430);

    lbl_80338138 = *(float *)(lbl_803381B0 + 0x52484);
    if (suspended == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0)
        lbl_8021B9A8[bytes[0x90]](actor);
    else if (bytes[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_8019CAC0(*(void **)(bytes + 0xFE0));
        fn_800A402C(actor);
    } else {
        *(float *)(bytes + 0x68) += *(float *)(bytes + 0x270) * lbl_80338138;
        if (*(unsigned int *)(bytes + 0x8C) & 4) {
            fn_8008845C(actor);
            if (bytes[0x95] == 2)
                fn_800A3E60(actor, lbl_8021B8C8, 3);
            else
                fn_800A3E60(actor, lbl_8021B778, 2);
        }
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_80087ADC(void *actor)
{
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *state = bytes + 0x5E8;

    if (bytes[0x90] == 3)
        return;
    if (*(short *)(state + 0x102) == 0)
        return;
    if (bytes[0x830] != 0xFF)
        fn_800A270C(actor, 50);
    if (*(short *)(bytes + 0xFAC) <= 0)
        fn_800FE8C0(actor, 3, 0);
}

void fn_80087B50(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_801A8D30(void *, float);
    extern void fn_800DDA94(void *, void *, int);
    extern unsigned char lbl_8021B858[], lbl_8021B890[];
    struct Position { float x, y, z; };
    unsigned char *bytes = actor;
    int amount = 200;
    if (bytes[0x95] == 2)
        amount = 0;
    fn_800A3E34(actor, 300, 8, 1, amount, 10);
    *(unsigned int *)(bytes + 0x8C) &= ~0x300u;
    *(unsigned int *)(bytes + 0x5E4) |= 0x80u;
    if (bytes[0x95] == 2) {
        void *effect = fn_800C503C(0x11F, 0, *(void **)(bytes + 0x84), 0);
        *(void **)(bytes + 0xFE0) = effect;
        if (effect != 0)
            fn_800C52FC(effect, 0, 0xC0, 16, 1.0f, 0, 2.0f, 0.0f, 0.0f);
        *(float *)(bytes + 0x78) = 0.1f;
        *(float *)(bytes + 0x7C) = 0.1f;
        *(float *)(bytes + 0x80) = 0.1f;
        if (*(void **)(bytes + 0x304) != 0)
            **(unsigned int **)(bytes + 0x304) &= ~0x04000000u;
        fn_800FE8C0(actor, 1, 2);
        fn_801A8D30(actor, 0.5f);
    } else {
        *(unsigned int *)(bytes + 0x8C) |= 0x18000u;
        fn_800DDA94(actor, lbl_8021B858, 1);
        fn_800DDA94(actor, lbl_8021B890, 1);
        *(unsigned int *)(bytes + 0x5E4) |= 3;
        *(struct Position *)(bytes + 0x7AC) = *(struct Position *)(bytes + 0x60);
        fn_801A8D30(actor, 2.0f);
        bytes[0x90]++;
    }
}

void fn_80087CE4(void *actor)
{
    extern unsigned char lbl_802C6280[], lbl_8021B7E8[];
    extern float lbl_80338138;
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800DDA94(void *, void *, int);
    extern void fn_8019D93C(unsigned char *);
    unsigned char *bytes = actor;
    unsigned char *player = lbl_802C6280;
    unsigned int flags;

    switch (bytes[0x92]) {
    case 0:
        fn_80129E1C(actor, 0, 5);
        bytes[0x92]++;
        break;
    case 1:
        if (bytes[0x95] == 0) {
            *(float *)(bytes + 0x60) += (0.0f - *(float *)(bytes + 0x7AC)) / 60.0f;
            if (*(float *)(bytes + 0x60) <= 0.0f) {
                *(float *)(bytes + 0x60) = 0.0f;
                bytes[0x92]++;
                *(float *)(bytes + 0xA4) = 0.0f;
            }
        } else {
            *(float *)(bytes + 0x64) += (250.0f - *(float *)(bytes + 0x7B0)) / 60.0f;
            if (*(float *)(bytes + 0x64) >= 250.0f) {
                *(float *)(bytes + 0x64) = 250.0f;
                *(float *)(bytes + 0xA4) = 0.0f;
                bytes[0x92]++;
            }
        }
        break;
    case 2:
        *(float *)(bytes + 0xA4) += lbl_80338138;
        if (*(float *)(bytes + 0xA4) >= 20.0f)
            bytes[0x92]++;
        break;
    case 3:
        *(float *)(bytes + 0x270) -= lbl_80338138;
        if (*(float *)(bytes + 0x270) <= -6.0f) {
            *(float *)(bytes + 0x270) = -6.0f;
            if (*(unsigned int *)(bytes + 0x8C) & 4)
                fn_800DDA94(actor, lbl_8021B7E8, 2);
        }
        if (*(float *)(player + 0x68) - *(float *)(bytes + 0x68) >= 800.0f) {
            *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
            return;
        }
        break;
    }
    flags = *(unsigned int *)(bytes + 0x8C);
    if ((flags & 0x40) == 0 &&
        *(float *)(bytes + 0x68) - *(float *)(player + 0x68) >= 800.0f)
        *(unsigned int *)(bytes + 0x8C) = flags & ~4u;
    else
        *(unsigned int *)(bytes + 0x8C) = flags | 4;
    *(float *)(bytes + 0x9D8) += lbl_80338138;
    if (*(float *)(bytes + 0x9D8) > 10.0f)
        *(float *)(bytes + 0x9D8) = 10.0f;
    fn_8019D93C(bytes);
}

void fn_80087F1C(void *actor)
{
    extern float lbl_80338138;
    extern void fn_8019D960(void *);
    unsigned char *bytes = actor;

    switch (bytes[0x92]) {
    case 0:
        bytes[0x92]++;
        *(float *)(bytes + 0xB0) = 0.0f;
        break;
    case 1:
        *(float *)(bytes + 0x9D8) -= lbl_80338138;
        if (*(float *)(bytes + 0x9D8) < 0.0f)
            *(float *)(bytes + 0x9D8) = 0.0f;
        *(float *)(bytes + 0xB0) += lbl_80338138;
        if (*(float *)(bytes + 0xB0) >= 60.0f) {
            *(float *)(bytes + 0xB0) = 0.0f;
            bytes[0x92]++;
        }
        break;
    case 2:
        *(float *)(bytes + 0x9D8) += lbl_80338138;
        if (*(float *)(bytes + 0x9D8) > 10.0f)
            *(float *)(bytes + 0x9D8) = 10.0f;
        *(float *)(bytes + 0xB0) += lbl_80338138;
        if (*(float *)(bytes + 0xB0) >= 60.0f)
            fn_8019D960(actor);
        break;
    }
    *(float *)(bytes + 0x270) += lbl_80338138;
    if (*(float *)(bytes + 0x270) >= 0.0f)
        *(float *)(bytes + 0x270) = 0.0f;
}

void fn_8008805C(void *actor)
{
    extern unsigned char lbl_802C6280[], lbl_8021B970[];
    extern float lbl_80338138;
    extern void fn_800DDA94(void *, void *, int);
    extern void fn_8019D93C(unsigned char *);
    unsigned char *bytes = actor;
    unsigned char *player = lbl_802C6280;
    unsigned char *linked = *(unsigned char **)(bytes + 0xFE0);
    float distance;

    switch (bytes[0x92]) {
    case 0:
        bytes[0x92]++;
        break;
    case 1:
        *(float *)(bytes + 0x60) -= lbl_80338138 * 6.0f;
        distance = __builtin_fabs(*(float *)(player + 0x68) - *(float *)(player + 0x264)) - 6.5;
        if (distance <= 0.0f)
            distance = 0.0f;
        if (*(float *)(player + 0x68) > *(float *)(player + 0x264))
            *(float *)(bytes + 0x68) -= distance;
        else
            *(float *)(bytes + 0x68) += distance;
        if (linked != 0 && *(float *)(bytes + 0x60) <= -50.0f) {
            *(unsigned int *)(linked + 0xD0) &= ~0x1000u;
            if (*(float *)(linked + 0xB4) > 16.0f) {
                *(float *)(linked + 0xB4) -= 15.0f;
                if (*(float *)(linked + 0xB4) <= 16.0f) {
                    *(unsigned int *)(linked + 0xD0) |= 0x1000u;
                    *(float *)(linked + 0xB4) = 1.0f;
                }
            }
        }
        if (*(float *)(bytes + 0x60) <= -500.0f) {
            *(unsigned int *)(bytes + 0x7A8) |= 0x80000000u;
            return;
        }
        break;
    }
    *(float *)(bytes + 0x9D8) = 10.0f;
    fn_800DDA94(actor, lbl_8021B970, 1);
    fn_8019D93C(bytes);
}

extern void (*lbl_8021B9C4[])(void *actor);

void fn_800881EC(void *actor)
{
    lbl_8021B9C4[((unsigned char *)actor)[0x91]](actor);
}

void fn_80088224(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FA450(void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_802C6280[];
    unsigned char *bytes = actor;
    unsigned char *player = lbl_802C6280;

    bytes[0x830] = 0;
    fn_800A3F44(actor, 4);
    fn_800FA450(player, 1);
    fn_80129E1C(actor, 1, 0);
    if (bytes[0x95] == 2)
        fn_800FE8C0(actor, 1, 2);
    else
        fn_800FE8C0(actor, 1, 1);
}

typedef struct StageFlowEffectPosition { float x, y, z; } StageFlowEffectPosition;

void fn_800882B0(void *actor)
{
    struct EffectIds { int values[8]; };
    extern const struct EffectIds lbl_801FD9D4[];
    extern void fn_80192408(unsigned char *, int, StageFlowEffectPosition *, int *, int, float);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A3FB8(void *, int);
    StageFlowEffectPosition position;
    struct EffectIds effects = lbl_801FD9D4[0];
    unsigned char *bytes = actor;
    void *effect;

    bytes[0x830] = 0;
    if (bytes[0x91] == 0) {
        position.x = *(float *)(bytes + 0x60);
        *(float *)(bytes + 0x64) += 100.0f;
        position.y = *(float *)(bytes + 0x64);
        position.z = *(float *)(bytes + 0x68);
        fn_80192408(bytes, 0, &position, effects.values, 8, *(float *)(bytes + 0x78));
        position = *(StageFlowEffectPosition *)(bytes + 0x19C);
        position.x += 0.0f;
        position.y += 100.0f;
        position.z += 0.0f;
        effect = fn_800C513C(0x126, 0, &position);
        if (effect != 0)
            fn_800C52FC(effect, 0x8000u, 0xFD, 8, 1.0f, 2, *(float *)(bytes + 0x78) * 5.0f, 0.0f, 0.0f);
        fn_80129E1C(actor, 2, 0);
        fn_800A3FB8(actor, 5);
    }
}

void fn_80088454(void *actor)
{
}

void fn_80088458(void *actor)
{
}

void fn_8008845C(void *actor)
{
    extern float lbl_80338138;
    extern void fn_800E9730(void *, float *, int, int);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C83C4(float *, float *, float *);
    extern void fn_801C8DA8(float *, float *);
    extern void *fn_8019D610(void *, int);
    unsigned char *bytes = actor;
    float result[12];
    float rotation[12];
    float temporary[12];
    float delta[3];
    unsigned char *joint;

    delta[0] = *(float *)(bytes + 0x60) - *(float *)(bytes + 0x25C);
    delta[1] = *(float *)(bytes + 0x64) - *(float *)(bytes + 0x260);
    delta[2] = *(float *)(bytes + 0x68) - *(float *)(bytes + 0x264);
    fn_800E9730(*(void **)(bytes + 0x304), delta, 1, 0);
    *(float *)(bytes + 0x9D4) += *(float *)(bytes + 0x9D8) * lbl_80338138;
    if (*(float *)(bytes + 0x9D4) >= 360.0f)
        *(float *)(bytes + 0x9D4) -= 360.0f;
    fn_801C85D8(rotation, 'y', *(float *)(bytes + 0x9D4) * 3.1415927f / 180.0f);
    joint = fn_8019D610(*(void **)(bytes + 0x84), 1);
    if (joint != 0)
        fn_801C8DA8((float *)(joint + 0x90), rotation);
    fn_801C85D8(temporary, 'z', -4.1887903f);
    fn_801C83C4(rotation, temporary, result);
    fn_801C85D8(temporary, 'z', 4.1887903f);
    fn_801C83C4(temporary, result, result);
    joint = fn_8019D610(*(void **)(bytes + 0x84), 2);
    if (joint != 0)
        fn_801C8DA8((float *)(joint + 0x90), result);
    fn_801C85D8(temporary, 'z', 4.1887903f);
    fn_801C83C4(rotation, temporary, result);
    fn_801C85D8(temporary, 'z', -4.1887903f);
    fn_801C83C4(temporary, result, result);
    joint = fn_8019D610(*(void **)(bytes + 0x84), 3);
    if (joint != 0)
        fn_801C8DA8((float *)(joint + 0x90), result);
}

void fn_80088610(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021B9D0[7])(void *);
    extern unsigned char lbl_8021B9FC[], lbl_8021BA34[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char state;
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;

    *(float *)(bytes + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        bytes[0x15B] = 0;
    state = bytes[0x15B];
    if (state == 0) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u) == 0)
            lbl_8021B9D0[bytes[0x90]](actor);
        else
            bytes[0x830] = state;
        *(float *)(bytes + 0x60) = 0.0f;
    } else if (state == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if ((*(unsigned int *)(bytes + 0x7A8) & 0x10u) == 0) {
            fn_800DD9A0(actor, lbl_8021B9FC);
            fn_800DD9A0(actor, lbl_8021BA34);
        }
        fn_800DD4C4(actor);
    }
}

void fn_80088708(void *actor) {
}

void fn_8008870C(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021BA6C[];
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) = (*(unsigned int *)(bytes + 0x8C) & 0xFFFF68FFu) | 0x00100010u;
    *(float *)(bytes + 0x2E8) = 100.0f;
    fn_800DD9A0(actor, lbl_8021BA6C);
    *(short *)(bytes + 0xFAC) = 5000;
    bytes[0x277] = 0;
    fn_800FE8C0(actor, 1, bytes[0x95]);
}

extern void (*lbl_8021B9EC[])(void *actor);

void fn_80088788(void *actor)
{
    lbl_8021B9EC[((unsigned char *)actor)[0x91]](actor);
}

void fn_800887C0(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8021BADC[], lbl_8021BB14[];
    extern float fn_800E9124(float *, float *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float matrix[12];
    Vector movement;
    Vector rotation;

    switch (bytes[0x92]) {
    case 0:
        *(float *)(bytes + 0x7AC) = 0.0f;
        *(float *)(bytes + 0x7B0) = 0.0f;
        *(float *)(bytes + 0x7B4) = 20.0f;
        *(float *)(bytes + 0x6C) = -fn_800E9124((float *)(bytes + 0x60), (float *)(bytes + 0x7B8));
        *(float *)(bytes + 0x70) = 0.0f;
        *(float *)(bytes + 0x74) = 0.0f;
        bytes[0x796] = 0;
        bytes[0x92]++;
        /* fall through */
    case 1:
        if (bytes[0x277] <= 239)
            bytes[0x277] += 2;
        else
            bytes[0x277] = 255;
        rotation = *(Vector *)(bytes + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(bytes + 0x7AC), (float *)&movement);
        *(float *)(bytes + 0x60) += movement.x * step;
        *(float *)(bytes + 0x64) += movement.y * step;
        *(float *)(bytes + 0x68) += movement.z * step;
        if (*(float *)(bytes + 0x64) >= *(float *)(bytes + 0x7BC)) {
            bytes[0x277] = 255;
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x7BC);
            *(float *)(bytes + 0x7C4) = 0.0f;
            bytes[0x92]++;
        }
        break;
    case 2:
        *(float *)(bytes + 0x6C) += *(float *)(bytes + 0x7C4);
        while (*(float *)(bytes + 0x6C) >= 3.1415927f)
            *(float *)(bytes + 0x6C) -= 6.2831855f;
        while (*(float *)(bytes + 0x6C) <= -3.1415927f)
            *(float *)(bytes + 0x6C) += 6.2831855f;
        *(float *)(bytes + 0x7C4) += step * 0.008f;
        if (*(float *)(bytes + 0x7C4) > 0.48f) {
            *(float *)(bytes + 0x7AC) = 0.0f;
            *(float *)(bytes + 0x7B0) = 0.0f;
            *(float *)(bytes + 0x7B4) = 12.0f;
            *(float *)(bytes + 0xA4) = 0.0f;
            bytes[0x92]++;
        }
        break;
    case 3:
        *(float *)(bytes + 0x6C) += *(float *)(bytes + 0x7C4);
        while (*(float *)(bytes + 0x6C) >= 3.1415927f)
            *(float *)(bytes + 0x6C) -= 6.2831855f;
        while (*(float *)(bytes + 0x6C) <= -3.1415927f)
            *(float *)(bytes + 0x6C) += 6.2831855f;
        if (*(float *)(bytes + 0x6C) > 1.5707964f)
            *(float *)(bytes + 0x6C) = 1.5707964f;
        rotation = *(Vector *)(bytes + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(bytes + 0x7AC), (float *)&movement);
        *(float *)(bytes + 0x60) += movement.x * step;
        *(float *)(bytes + 0x64) += movement.y * step;
        *(float *)(bytes + 0x68) += movement.z * step;
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= 120.0f)
            fn_800FE8C0(actor, 3, 0);
        if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x2D4)) {
            fn_80129E1C(actor, 0, 0);
            fn_800FE8C0(actor, 3, 0);
        }
        if (bytes[0x796] == 0) {
            fn_800DD9A0(actor, lbl_8021BADC);
            fn_800DD9A0(actor, lbl_8021BB14);
        } else {
            fn_800FE8C0(actor, 3, 0);
        }
        break;
    }
}

void fn_80088BB4(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8021BADC[], lbl_8021BB14[];
    extern float fn_800E9124(float *, float *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float matrix[12];
    Vector movement;
    Vector rotation;

    switch (bytes[0x92]) {
    case 0:
        *(float *)(bytes + 0x7AC) = 0.0f;
        *(float *)(bytes + 0x7B0) = 0.0f;
        *(float *)(bytes + 0x7B4) = 20.0f;
        *(float *)(bytes + 0x6C) = -fn_800E9124((float *)(bytes + 0x60), (float *)(bytes + 0x7B8));
        *(float *)(bytes + 0x70) = 0.0f;
        *(float *)(bytes + 0x74) = 0.0f;
        bytes[0x796] = 0;
        bytes[0x92]++;
        /* fall through */
    case 1:
        if (bytes[0x277] <= 239)
            bytes[0x277] += 2;
        else
            bytes[0x277] = 255;
        rotation = *(Vector *)(bytes + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(bytes + 0x7AC), (float *)&movement);
        *(float *)(bytes + 0x60) += movement.x * step;
        *(float *)(bytes + 0x64) += movement.y * step;
        *(float *)(bytes + 0x68) += movement.z * step;
        *(float *)(bytes + 0x7B8) = movement.z;
        if (movement.z < 0.0f) {
            if (*(float *)(bytes + 0x68) <= *(float *)(bytes + 0x7C0))
                goto reached;
        } else {
            if (*(float *)(bytes + 0x68) >= *(float *)(bytes + 0x7C0))
                goto reached;
        }
        break;
    reached:
        bytes[0x277] = 255;
        *(float *)(bytes + 0x64) = *(float *)(bytes + 0x7BC);
        *(float *)(bytes + 0x68) = *(float *)(bytes + 0x7C0);
        *(float *)(bytes + 0x7C4) = 0.0f;
        bytes[0x92]++;
        break;
    case 2:
        *(float *)(bytes + 0x6C) += *(float *)(bytes + 0x7C4);
        while (*(float *)(bytes + 0x6C) >= 3.1415927f)
            *(float *)(bytes + 0x6C) -= 6.2831855f;
        while (*(float *)(bytes + 0x6C) <= -3.1415927f)
            *(float *)(bytes + 0x6C) += 6.2831855f;
        *(float *)(bytes + 0x7C4) += step * 0.008f;
        if (*(float *)(bytes + 0x7C4) > 0.48f) {
            *(float *)(bytes + 0x7AC) = 0.0f;
            *(float *)(bytes + 0x7B0) = 0.0f;
            *(float *)(bytes + 0x7B4) = 12.0f;
            *(float *)(bytes + 0xA4) = 0.0f;
            bytes[0x92]++;
        }
        break;
    case 3:
        if (*(float *)(bytes + 0x7B8) < 0.0f) {
            *(float *)(bytes + 0x6C) += *(float *)(bytes + 0x7C4);
            while (*(float *)(bytes + 0x6C) >= 3.1415927f)
                *(float *)(bytes + 0x6C) -= 6.2831855f;
            while (*(float *)(bytes + 0x6C) <= -3.1415927f)
                *(float *)(bytes + 0x6C) += 6.2831855f;
            if (*(float *)(bytes + 0x6C) > 0.0f)
                *(float *)(bytes + 0x6C) = 0.0f;
        } else {
            *(float *)(bytes + 0x6C) -= *(float *)(bytes + 0x7C4);
            while (*(float *)(bytes + 0x6C) >= 3.1415927f)
                *(float *)(bytes + 0x6C) -= 6.2831855f;
            while (*(float *)(bytes + 0x6C) <= -3.1415927f)
                *(float *)(bytes + 0x6C) += 6.2831855f;
            if (*(float *)(bytes + 0x6C) > -3.1415927f)
                *(float *)(bytes + 0x6C) = -3.1415927f;
        }
        rotation = *(Vector *)(bytes + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(bytes + 0x7AC), (float *)&movement);
        *(float *)(bytes + 0x60) += movement.x * step;
        *(float *)(bytes + 0x64) += movement.y * step;
        *(float *)(bytes + 0x68) += movement.z * step;
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= 120.0f)
            fn_800FE8C0(actor, 3, 0);
        if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x2D4)) {
            fn_80129E1C(actor, 0, 0);
            fn_800FE8C0(actor, 3, 0);
        }
        if (bytes[0x796] == 0) {
            fn_800DD9A0(actor, lbl_8021BADC);
            fn_800DD9A0(actor, lbl_8021BB14);
        } else {
            fn_800FE8C0(actor, 3, 0);
        }
        break;
    }
}

void fn_8008908C(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_8021BADC[], lbl_8021BB14[];
    extern float fn_800E9124(float *, float *);
    extern float fn_800E90A4(float *, float *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *bytes = actor;
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float matrix[12];
    Vector movement;
    Vector rotation;

    switch (bytes[0x92]) {
    case 0:
        *(float *)(bytes + 0x7AC) = 0.0f;
        *(float *)(bytes + 0x7B0) = 0.0f;
        *(float *)(bytes + 0x7B4) = 16.0f;
        *(float *)(bytes + 0x6C) = -fn_800E9124((float *)(bytes + 0x60), (float *)(bytes + 0x7B8));
        *(float *)(bytes + 0x70) = 0.0f;
        *(float *)(bytes + 0x74) = 0.0f;
        bytes[0x796] = 0;
        bytes[0x92]++;
        /* fall through */
    case 1:
        if (bytes[0x277] <= 239)
            bytes[0x277] += 2;
        else
            bytes[0x277] = 255;
        rotation = *(Vector *)(bytes + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(bytes + 0x7AC), (float *)&movement);
        *(float *)(bytes + 0x60) += movement.x * step;
        *(float *)(bytes + 0x64) += movement.y * step;
        *(float *)(bytes + 0x68) += movement.z * step;
        if (fn_800E90A4((float *)(bytes + 0x60), (float *)(bytes + 0x7B8)) < 400.0f) {
            bytes[0x277] = 255;
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x7BC);
            *(float *)(bytes + 0x68) = *(float *)(bytes + 0x7C0);
            bytes[0x92]++;
        }
        break;
    case 2:
        *(float *)(bytes + 0x6C) += *(float *)(bytes + 0x7C4);
        while (*(float *)(bytes + 0x6C) >= 3.1415927f)
            *(float *)(bytes + 0x6C) -= 6.2831855f;
        while (*(float *)(bytes + 0x6C) <= -3.1415927f)
            *(float *)(bytes + 0x6C) += 6.2831855f;
        *(float *)(bytes + 0x7C4) += step * 0.008f;
        if (*(float *)(bytes + 0x7C4) > 0.48f) {
            *(float *)(bytes + 0x7AC) = 0.0f;
            *(float *)(bytes + 0x7B0) = 0.0f;
            *(float *)(bytes + 0x7B4) = 10.0f;
            movement.x = *(float *)(target + 0x60);
            movement.y = *(float *)(target + 0x64) + 120.00000762939453f;
            movement.z = *(float *)(target + 0x68);
            *(float *)(bytes + 0x6C) = -fn_800E9124((float *)(bytes + 0x60), (float *)&movement);
            *(float *)(bytes + 0x70) = 0.0f;
            *(float *)(bytes + 0x74) = 0.0f;
            *(float *)(bytes + 0xA4) = 0.0f;
            bytes[0x92]++;
        }
        break;
    case 3:
        rotation = *(Vector *)(bytes + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(bytes + 0x7AC), (float *)&movement);
        *(float *)(bytes + 0x60) += movement.x * step;
        *(float *)(bytes + 0x64) += movement.y * step;
        *(float *)(bytes + 0x68) += movement.z * step;
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= 120.0f)
            fn_800FE8C0(actor, 3, 0);
        if (bytes[0x796] == 0) {
            fn_800DD9A0(actor, lbl_8021BADC);
            fn_800DD9A0(actor, lbl_8021BB14);
        } else {
            fn_800FE8C0(actor, 3, 0);
        }
        break;
    }
}

void fn_80089408(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_800A1D10(void *);
    extern void *fn_8019D610(void *, int);
    extern float fn_800E9124(float *, float *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    unsigned char *bytes = actor;
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *linked = fn_800A1D10(actor);
    float matrix[12];
    Vector movement;
    Vector rotation;

    switch (bytes[0x92]) {
    case 0:
        *(float *)(bytes + 0x7AC) = 0.0f;
        *(float *)(bytes + 0x7B0) = 0.0f;
        *(float *)(bytes + 0x7B4) = 16.0f;
        *(float *)(bytes + 0x6C) = -fn_800E9124((float *)(bytes + 0x60), (float *)(bytes + 0x7B8));
        *(float *)(bytes + 0x70) = 0.0f;
        *(float *)(bytes + 0x74) = 0.0f;
        *(float *)(bytes + 0xA4) = 0.0f;
        bytes[0x796] = 0;
        bytes[0x92]++;
    case 1:
        if (linked != 0) {
            unsigned char *joint = fn_8019D610(*(void **)(linked + 0x84), 0);
            *(float *)(bytes + 0x7B8) = *(float *)(linked + 0x60) + *(float *)(joint + 0x60);
            *(float *)(bytes + 0x7BC) = *(float *)(linked + 0x64) + *(float *)(joint + 0x64);
            *(float *)(bytes + 0x7C0) = *(float *)(linked + 0x68) + *(float *)(joint + 0x68);
        } else {
            *(float *)(bytes + 0x7B8) = *(float *)(target + 0x60);
            *(float *)(bytes + 0x7BC) = *(float *)(target + 0x64) + 100.0f;
            *(float *)(bytes + 0x7C0) = *(float *)(target + 0x68);
        }
        *(float *)(bytes + 0x6C) = -fn_800E9124((float *)(bytes + 0x60), (float *)(bytes + 0x7B8));
        *(float *)(bytes + 0x70) = 0.0f;
        *(float *)(bytes + 0x74) = 0.0f;
        rotation = *(Vector *)(bytes + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(bytes + 0x7AC), (float *)&movement);
        *(float *)(bytes + 0x60) += movement.x * step;
        *(float *)(bytes + 0x64) += movement.y * step;
        *(float *)(bytes + 0x68) += movement.z * step;
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= 120.0f || bytes[0x2C0] != 0)
            fn_800FE8C0(actor, 3, 0);
        else
            fn_800FE970(target, actor, 0, 0, 20.0f, 0x22000, 20);
        break;
    }
}

void fn_80089624(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;

    bytes[0x830] = 0;
    *(unsigned int *)(bytes + 0x7A8) |= 0x10u;
    *(unsigned int *)(bytes + 0x8C) |= 0x10u;
    bytes[0x274] = 0xFF;
    bytes[0x275] = 0x80;
    bytes[0x276] = 0x80;
    bytes[0x277] = 0xFF;
    fn_800FE8C0(actor, 1, 3);
}

void fn_80089688(void *actor)
{
    unsigned char *bytes = actor;
    unsigned int *flags = (unsigned int *)(bytes + 0x7A8);

    *flags |= 0x10;
    bytes[0x277] -= 8;
    if (bytes[0x277] <= 9) {
        *flags |= 0x80000000u;
    }
}

void fn_800896B8(void *actor)
{
}

void fn_800896BC(void *actor) {
}

void fn_800896C0(void *actor) {
}

void fn_800896C4(void *actor)
{
    extern void (*lbl_8021BB4C[7])(void *);
    extern void fn_800A402C(void *);

    lbl_8021BB4C[((unsigned char *)actor)[0x90]](actor);
    if (*(int *)((unsigned char *)actor + 0x7A8) < 0)
        fn_800A402C(actor);
}

void fn_8008971C(void *actor)
{
}

void fn_80089720(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);

    fn_800FE8C0(actor, 1, 0);
}

void fn_80089748(void *actor)
{
    extern void (*lbl_8021BB68[])(void *);

    lbl_8021BB68[((unsigned char *)actor)[0x91]](actor);
}

void fn_80089780(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float func_801B5C1C(float);
    extern float func_801B5D1C(float);
    unsigned char *bytes = actor;
    float component;
    float component_z;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(bytes + 0x7AC) += step * 0.05f;
    while (*(float *)(bytes + 0x7AC) >= 3.1415927f)
        *(float *)(bytes + 0x7AC) -= 6.2831855f;
    while (*(float *)(bytes + 0x7AC) <= (-3.1415927f))
        *(float *)(bytes + 0x7AC) += 6.2831855f;
    component = func_801B5C1C(*(float *)(bytes + 0x7AC));
    component *= 100.0f;
    component *= step;
    *(float *)(bytes + 0x60) = component +
        func_801B5D1C(3.1415927f) * 100.0f * 0.5f;
    component_z = func_801B5D1C(*(float *)(bytes + 0x7AC));
    component_z *= 100.0f;
    component_z *= step;
    component_z -= func_801B5D1C(3.1415927f) * 100.0f * 0.5f;
    *(float *)(bytes + 0x68) = component_z;
}

void fn_800898B4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float func_801B5C1C(float);
    extern float func_801B5D1C(float);
    unsigned char *bytes = actor;
    float value, z;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(bytes + 0x7AC) += step * 0.05f;
    while (*(float *)(bytes + 0x7AC) >= 3.1415927f)
        *(float *)(bytes + 0x7AC) -= 6.2831855f;
    while (*(float *)(bytes + 0x7AC) <= -3.1415927f)
        *(float *)(bytes + 0x7AC) += 6.2831855f;
    value = func_801B5C1C(*(float *)(bytes + 0x7AC)) * 100.0f;
    value *= step;
    *(float *)(bytes + 0x60) = value + func_801B5C1C(3.1415927f) * 100.0f * 0.5f;
    z = func_801B5D1C(*(float *)(bytes + 0x7AC)) * 100.0f;
    z *= step;
    z -= func_801B5D1C(3.1415927f) * 100.0f * 0.5f;
    *(float *)(bytes + 0x68) = z;
}

void fn_800899E8(void *actor) {
}

void fn_800899EC(void *actor)
{
}

void fn_800899F0(void *actor) {
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_80089A00(void *actor)
{
}

void fn_80089A04(void *actor) {
}

void fn_80089A08(void *actor)
{
}

void fn_80089A0C(void *actor)
{
    extern void (*lbl_8021BB74[])(void *);
    extern void fn_800A402C(void *);

    lbl_8021BB74[((unsigned char *)actor)[0x90]](actor);
    if (*(int *)((unsigned char *)actor + 0x7A8) < 0)
        fn_800A402C(actor);
}

void fn_80089A64(void *actor)
{
}

void fn_80089A68(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_80089A90(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *linked = *(unsigned char **)(bytes + 0x250);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if (bytes[0x95] & 1)
        *(float *)(bytes + 0x74) += step * 0.032724924f;
    else
        *(float *)(bytes + 0x74) -= step * 0.032724924f;
    while (*(float *)(bytes + 0x74) >= 3.1415927f)
        *(float *)(bytes + 0x74) -= 6.2831855f;
    while (*(float *)(bytes + 0x74) <= -3.1415927f)
        *(float *)(bytes + 0x74) += 6.2831855f;

    if (bytes[0x95] <= 1) {
        *(unsigned int *)(bytes + 0x8C) |= 4;
    } else {
        switch (bytes[0x92]) {
        case 0:
            if ((*(unsigned int *)(bytes + 0x7D8) & 0xFFFF0000u) !=
                (*(unsigned int *)(linked + 0x90) & 0xFFFF0000u))
                bytes[0x92]++;
            break;
        case 1:
            bytes[0x92]++;
            *(unsigned int *)(bytes + 0x8C) =
                (*(unsigned int *)(bytes + 0x8C) & ~0x700u) | 0x10u;
            /* fall through */
        case 2:
            bytes[0x277] -= 8;
            if (bytes[0x277] <= 7)
                fn_800FE8C0(actor, 3, 0);
            break;
        }
    }
}

void fn_80089C18(void *actor)
{
}

void fn_80089C1C(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_80089C2C(void *actor) {
}

void fn_80089C30(void *actor) {
}

void fn_80089C34(void *actor) {
}

void fn_80089C38(void *actor)
{
    extern void (*lbl_8021BB90[])(void *);
    extern void fn_800A402C(void *);
    extern void fn_800DD4C4(void *);

    lbl_8021BB90[((unsigned char *)actor)[0x90]](actor);
    if (*(int *)((unsigned char *)actor + 0x7A8) < 0)
        fn_800A402C(actor);
    else
        fn_800DD4C4(actor);
}

void fn_80089C9C(void *actor) {
}

void fn_80089CA0(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021BC28[], lbl_8021BC60[];
    unsigned char *bytes = actor;
    unsigned char *effect;

    if (bytes[0x95] != 0) {
        fn_800DD9A0(actor, lbl_8021BC28);
        fn_800DD9A0(actor, lbl_8021BC60);
        fn_80129E1C(actor, 0, 0);
        *(float *)(bytes + 0x6C) = -1.5707964f;
        effect = fn_800C503C(0x11F, 0, *(void **)(bytes + 0x84), 0);
        if (effect != 0) {
            fn_800EA618(effect + 0x258, actor, 0);
            *(unsigned int *)(effect + 0x10C) = 0x01040100u;
            *(float *)(effect + 0x48) = 40.0f;
            *(float *)(effect + 0x98) = 3.5f;
            *(short *)(effect + 0xD4) = -1;
        }
        *(void **)(bytes + 0xFE4) = effect;
    } else {
        *(unsigned int *)(bytes + 0x7A8) |= 0x10u;
    }
    if (bytes[0x95] == 2) {
        *(unsigned int *)(bytes + 0x8C) = (*(unsigned int *)(bytes + 0x8C) & ~0x700u) | 0x10u;
        bytes[0x277] = 100;
    }
    *(short *)(bytes + 0x2CA) = 2;
    fn_800FE8C0(actor, 1, bytes[0x95]);
}

void fn_80089DB4(void *actor)
{
    extern void (*lbl_8021BBAC[])(void *);

    lbl_8021BBAC[((unsigned char *)actor)[0x91]](actor);
}

void fn_80089DEC(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *linked = *(unsigned char **)(bytes + 0x250);

    switch (bytes[0x92]) {
    case 0:
        if ((*(unsigned int *)(bytes + 0x7D8) & 0xFFFF0000u) !=
            (*(unsigned int *)(linked + 0x90) & 0xFFFF0000u))
            bytes[0x92]++;
        break;
    case 1:
        bytes[0x92]++;
        *(unsigned int *)(bytes + 0x8C) =
            (*(unsigned int *)(bytes + 0x8C) & ~0x700u) | 0x10u;
        /* fall through */
    case 2:
        bytes[0x277] -= 8;
        if (bytes[0x277] <= 7)
            fn_800FE8C0(actor, 3, 0);
        break;
    }
}

void fn_80089E98(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned int fn_8019D630(void);
    extern void fn_800A1780(void *, void *, float);
    extern int fn_800C3358(void *, unsigned short);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float values[3];

    if ((*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u) == 0) {
        *(float *)(bytes + 0x7EC) -= step * 1.8f;
        if (*(float *)(bytes + 0x7EC) < -11.0f)
            *(float *)(bytes + 0x7EC) = -11.0f;
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * step;
    }
    {
        float floor = *(float *)(bytes + 0x2D4) + 50.0f;
        if (*(float *)(bytes + 0x64) < floor) {
            *(float *)(bytes + 0x260) = floor;
            *(float *)(bytes + 0x64) = floor;
            *(int *)(bytes + 0x7E8) = 0;
            *(float *)(bytes + 0x7EC) = 0.0f;
            *(float *)(bytes + 0x7F0) = 0.0f;
            bytes[0x7E7] = 0;
        }
    }
    switch (bytes[0x92]) {
    case 0:
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) + 50.0f)
            bytes[0x92]++;
        break;
    case 1:
        bytes[0x93] = fn_8019D630() & 1;
        values[0] = 0.0f;
        if (bytes[0x93])
            values[1] = 50.0f;
        else
            values[1] = -20.0f;
        values[2] = 100.0f;
        fn_800A1780(actor, values, 1.1f);
        values[2] = -100.0f;
        fn_800A1780(actor, values, 1.1f);
        bytes[0x92]++;
        *(float *)(bytes + 0xA4) = 0.0f;
        goto start_delay;
    case 3:
        effect = *(unsigned char **)(bytes + 0xFE4);
        if (effect != 0 && fn_800C3358(effect, 0x11F)) {
            effect[0xC9] = 1;
            effect[0xA4] = 1;
            *(unsigned int *)(effect + 0xD0) &= ~0x2000u;
            *(float *)(effect + 0xC4) = 0.85f;
            *(short *)(effect + 0xD4) = 0;
            *(float *)(effect + 0x9C) = 0.03f;
        }
        *(float *)(bytes + 0xA4) = 0.0f;
        bytes[0x92]++;
        /* fall through */
    case 4:
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= 30.0)
            bytes[0x92]++;
        break;
    case 5:
        if (bytes[0x93] & 1) {
            fn_800F47C8(-1, 0x40007, 150, 1, 0.0f, 255,
                       *(float *)(bytes + 0x60), *(float *)(bytes + 0x64) + 50.0f,
                       *(float *)(bytes + 0x68) + 530.0f, 0x202, 0);
            fn_800F47C8(-1, 0x40007, 150, 1, 3.1415927f, 255,
                       *(float *)(bytes + 0x60), *(float *)(bytes + 0x64) + 50.0f,
                       *(float *)(bytes + 0x68) - 530.0f, 0x202, 0);
        } else {
            fn_800F47C8(-1, 0x40007, 150, 1, 0.0f, 255,
                       *(float *)(bytes + 0x60), *(float *)(bytes + 0x64) - 20.0f,
                       *(float *)(bytes + 0x68) + 530.0f, 0x202, 0);
            fn_800F47C8(-1, 0x40007, 150, 1, 3.1415927f, 255,
                       *(float *)(bytes + 0x60), *(float *)(bytes + 0x64) - 20.0f,
                       *(float *)(bytes + 0x68) - 530.0f, 0x202, 0);
        }
        fn_80129E1C(actor, 3, 0);
        bytes[0x92]++;
        *(float *)(bytes + 0xA4) = 0.0f;
        /* fall through */
    start_delay:
    case 2:
    case 6:
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= 60.0f)
            bytes[0x92]++;
        break;
    case 7:
        bytes[0x92]++;
        *(unsigned int *)(bytes + 0x8C) = (*(unsigned int *)(bytes + 0x8C) & ~0x700u) | 0x10u;
        /* fall through */
    case 8:
        bytes[0x277] -= 8;
        if (bytes[0x277] <= 7)
            fn_800FE8C0(actor, 3, 0);
        break;
    }
    if (bytes[0x95] == 2)
        *(float *)(bytes + 0x7EC) = step * 1.8f;
}

void fn_8008A2D0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *bytes = actor;
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if ((*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u) == 0) {
        *(float *)(bytes + 0x7EC) -= step * 1.8f;
        if (*(float *)(bytes + 0x7EC) < -11.0f)
            *(float *)(bytes + 0x7EC) = -11.0f;
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * step;
    }
    {
        float floor = *(float *)(bytes + 0x2D4) + 50.0f;
        if (*(float *)(bytes + 0x64) < floor) {
            *(float *)(bytes + 0x260) = floor;
            *(float *)(bytes + 0x64) = floor;
            *(int *)(bytes + 0x7E8) = 0;
            *(float *)(bytes + 0x7EC) = 0.0f;
            *(float *)(bytes + 0x7F0) = 0.0f;
            bytes[0x7E7] = 0;
        }
    }
    *(float *)(bytes + 0x7EC) = step * 0.9f;
    switch (bytes[0x92]) {
    case 0:
        bytes[0x92]++;
        *(float *)(bytes + 0xA4) = 0.0f;
        *(unsigned int *)(bytes + 0x8C) = (*(unsigned int *)(bytes + 0x8C) & ~0x700u) | 0x10u;
        /* fall through */
    case 1:
        *(float *)(bytes + 0x7EC) = step * 1.8f;
        bytes[0x277] += 12;
        if (bytes[0x277] > 239) {
            bytes[0x277] = 255;
            *(unsigned int *)(bytes + 0x8C) = (*(unsigned int *)(bytes + 0x8C) | 0x700u) & ~0x10u;
            bytes[0x92]++;
        }
        break;
    case 2:
        if (*(float *)(bytes + 0x68) < *(float *)(target + 0x68) + 300.0f &&
            *(float *)(bytes + 0x68) < *(float *)(target + 0x68) + 400.0f)
            *(float *)(bytes + 0x68) += 4.0f;
        if (*(float *)(bytes + 0x68) > *(float *)(target + 0x68) - 300.0f &&
            *(float *)(bytes + 0x68) > *(float *)(target + 0x68) - 400.0f)
            *(float *)(bytes + 0x68) -= 4.0f;
        if (*(float *)(bytes + 0x64) > *(float *)(target + 0x64) + 100.0f &&
            *(float *)(bytes + 0x64) < *(float *)(target + 0x64) + 200.0f)
            *(float *)(bytes + 0x64) -= 8.0f;
        if (*(float *)(bytes + 0x64) < *(float *)(target + 0x64) - 100.0f &&
            *(float *)(bytes + 0x64) > *(float *)(target + 0x64) - 200.0f)
            *(float *)(bytes + 0x64) += 8.0f;
        *(float *)(bytes + 0xA4) += step;
        if (*(float *)(bytes + 0xA4) >= 240.0f)
            fn_800FE8D8(actor, 1, 1, 3, 1);
        break;
    }
}

void fn_8008A56C(void *actor) {
}

void fn_8008A570(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_8008A580(void *actor) {
}

void fn_8008A584(void *actor)
{
}

void fn_8008A588(void *actor) {
}

void fn_8008A58C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_8033813C;
    extern void (*lbl_8021BC98[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_8019C7CC(void *);
    extern void fn_800A402C(void *);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned short suspended = *(unsigned short *)(lbl_803381B0 + 0x52430);

    lbl_8033813C = *(float *)(lbl_803381B0 + 0x52484);
    if (suspended == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0)
        lbl_8021BC98[bytes[0x90]](actor);
    else if (bytes[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_8019C7CC(*(void **)(bytes + 0x1060));
        fn_8019C7CC(*(void **)(bytes + 0x1064));
        fn_800A402C(actor);
    } else {
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_8008A650(void *actor)
{
}

void fn_8008A654(void *actor)
{
    typedef struct { float x, y, z; } PositionA654;
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    unsigned char *bytes = actor;

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    *(unsigned int *)(bytes + 0x8C) &= ~0x700u;
    *(unsigned int *)(bytes + 0x8C) &= ~0x3000u;
    *(unsigned int *)(bytes + 0x8C) |= 0x10110000u;
    *(void **)(bytes + 0x1060) = fn_800F47C8(-1, 0x40007, 0xDB, 0, -1.5707964f, 255,
        *(float *)(bytes + 0x184) - 135.0f, 0.0f, *(float *)(bytes + 0x18C), 0x202, 0);
    *(void **)(bytes + 0x1064) = fn_800F47C8(-1, 0x40007, 0x1A, 0, 0.0f, 255,
        0.0f, 0.0f, *(float *)(bytes + 0x18C), 0x202, 0);
    *(PositionA654 *)(bytes + 0x7AC) = *(PositionA654 *)(bytes + 0x60);
    bytes[0x90]++;
}

void fn_8008A758(void *actor)
{
    typedef struct { unsigned short values[10]; } EventTable;
    extern const EventTable lbl_801FDB7C;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern float lbl_8033813C;
    extern void *fn_800E99CC(void *, void *, int);
    extern float fn_800E94BC(float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    EventTable events __attribute__((aligned(8))) = lbl_801FDB7C;
    unsigned char *p = actor;
    unsigned char *player = lbl_802C6280;
    struct Linked { unsigned char pad[0x17C]; unsigned int words[0]; };
    struct Linked *linked = *(struct Linked **)(p + 0x1060);
    float previous;
    int old_step, new_step;
    short current, target, i;
    float countdown;

    if ((*(unsigned int *)(player + 0x174) & 0x100000u) &&
        fn_800E99CC(*(void **)(p + 0x304), player, 0)) {
        if (*(float *)(p + 0xA8) <= 0.00000011920928955078125f) {
            if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000u) == 0x010E0000u) {
                unsigned char *context = lbl_803381B0;
                *(float *)(p + 0xAC) = (*(float *)(player + 0x10F8) - *(float *)(p + 0x7B0)) / 1600.0f;
                if ((*(unsigned int *)(context + 0xAA4) & 0x40000000u) == 0)
                    *(float *)(p + 0xAC) *= 0.5f;
            }
            if (*(float *)(p + 0xAC) < 0.1f)
                *(float *)(p + 0xAC) = 0.1f;
            if (*(float *)(p + 0xAC) < 0.0f)
                *(float *)(p + 0xAC) = 0.0f;
            if (*(float *)(p + 0xAC) > 1.0f)
                *(float *)(p + 0xAC) = 1.0f;
            fn_80129E1C(actor, 12, 0);
        }
        countdown = 30.0f;
        goto store_countdown;
    } else {
        *(float *)(p + 0xA8) -= lbl_8033813C;
        if (*(float *)(p + 0xA8) <= 0.00000011920928955078125f) {
            *(float *)(p + 0xAC) = 0.0f;
            countdown = 0.0f;
            goto store_countdown;
        }
    }
    goto movement;
store_countdown:
    *(float *)(p + 0xA8) = countdown;
movement:
    previous = *(float *)(p + 0xB0);
    *(float *)(p + 0xB0) += fn_800E94BC(previous, *(float *)(p + 0xAC), 0.01f);
    old_step = (int)(previous * 10.0f);
    new_step = (int)(*(float *)(p + 0xB0) * 10.0f);
    *(float *)(p + 0x64) = *(float *)(p + 0xB0) * -90.0f + 60.0f;
    if (old_step != new_step) {
        short index = new_step - 1;
        if ((unsigned short)index <= 9)
            fn_80129E1C(actor, events.values[index], 0);
    }
    current = (int)(*(float *)(p + 0xB0) * 10.0f);
    target = (int)(*(float *)(p + 0xAC) * 10.0f);
    for (i = 0; i < 10; i++)
        linked->words[(i + 1) >> 5] &= ~(0x80000000u >> ((i + 1) & 31));
    for (i = current; i < 10; i++)
        linked->words[(i + 1) >> 5] |= 0x80000000u >> ((i + 1) & 31);
    if (current == target && current == 5 && *(int *)(p + 0xA14) >= 0) {
        *(unsigned int *)(p + 0xA14) |= 0x80000000u;
        fn_800FE8C0(actor, 1, 1);
    } else if (current == target && current == 10 &&
               (*(unsigned int *)(p + 0xA14) & 0x40000000u) == 0) {
        *(unsigned int *)(p + 0xA14) |= 0x40000000u;
        fn_800FE8C0(actor, 1, 2);
    }
}

void fn_8008AAA8(void *actor)
{
    extern float lbl_8033813C;
    extern void fn_800F947C(int, void *, unsigned char);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *linked = *(unsigned char **)(bytes + 0x1060);
    float position[3];

    switch (bytes[0x92]) {
    case 0:
        bytes[0x92]++;
        *(float *)(bytes + 0xA4) = 0.0f;
        *(float *)(bytes + 0xA8) = 0.0f;
        break;
    case 1:
        *(float *)(bytes + 0xA8) += lbl_8033813C;
        if ((int)*(float *)(bytes + 0xA8) % 10 <= 4)
            *(unsigned int *)(linked + 0x17C) |= 0x04000000u;
        else
            *(unsigned int *)(linked + 0x17C) &= ~0x04000000u;
        *(float *)(bytes + 0xA4) += lbl_8033813C;
        if (*(float *)(bytes + 0xA4) > 30.0f) {
            position[0] = *(float *)(bytes + 0x60);
            position[1] = *(float *)(bytes + 0x64) + 300.0f;
            position[2] = *(float *)(bytes + 0x68);
            fn_800F947C(0, position, 0);
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_8008ABD0(void *actor)
{
    extern float lbl_8033813C;
    extern unsigned char *lbl_803381B0;
    struct ContextBits { unsigned char pad[0xA90]; unsigned int bits[0]; };
    unsigned char *bytes = actor;
    unsigned char *linked = *(unsigned char **)(bytes + 0x1060);

    switch (bytes[0x92]) {
    case 0:
        bytes[0x92]++;
        *(float *)(bytes + 0xA4) = 0.0f;
        break;
    case 1:
        *(float *)(bytes + 0xA8) += lbl_8033813C;
        if ((int)*(float *)(bytes + 0xA8) % 10 <= 4)
            *(unsigned int *)(linked + 0x17C) |= 0x200000u;
        else
            *(unsigned int *)(linked + 0x17C) &= ~0x200000u;
        *(float *)(bytes + 0xA4) += lbl_8033813C;
        if (*(float *)(bytes + 0xA4) > 30.0f) {
            unsigned short bit = *(unsigned short *)(bytes + 0xA2);
            ((struct ContextBits *)lbl_803381B0)->bits[(short)bit >> 5] |= 0x80000000u >> (bit & 31);
            bytes[0x92]++;
            **(unsigned int **)(bytes + 0x304) &= ~0x04000000u;
            *(unsigned int *)(linked + 0x17C) &= ~0x200000u;
        }
        break;
    }
}

void fn_8008ACEC(void *actor)
{
    extern void (*lbl_8021BCB4[])(void *);
    extern void fn_800E9730(void *, float *, int, int);
    unsigned char *bytes = actor;
    float delta[3];

    lbl_8021BCB4[bytes[0x91]](actor);
    delta[0] = *(float *)(bytes + 0x60) - *(float *)(bytes + 0x25C);
    delta[1] = *(float *)(bytes + 0x64) - *(float *)(bytes + 0x260);
    delta[2] = *(float *)(bytes + 0x68) - *(float *)(bytes + 0x264);
    fn_800E9730(*(void **)(bytes + 0x304), delta, 1, 1);
}

void fn_8008AD74(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8008ADBC(void *actor)
{
}

void fn_8008ADC0(void *actor) {
}
