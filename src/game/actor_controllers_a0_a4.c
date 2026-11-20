#include "include_asm.h"

void fn_800A4344(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021D7C8[])(void *);
    extern unsigned char lbl_8021D828[], lbl_8021D860[], lbl_8021D898[];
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
        if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2E0)) {
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2E0);
            *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2E0);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000U))
            lbl_8021D7C8[bytes[0x90]](actor);
        else
            bytes[0x830] = 0;
    } else if (bytes[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(bytes + 0x7A8) & 0x10U)) {
            fn_800DD9A0(actor, lbl_8021D828);
            fn_800DD9A0(actor, lbl_8021D860);
            fn_800DD9A0(actor, lbl_8021D898);
        }
        fn_800DD4C4(actor);
    }
}

void fn_800A4458(void *actor)
{
}

void fn_800A445C(void *actor)
{
    extern unsigned char lbl_8021D8D0[];
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800A5A8C(void *, int);
    extern void fn_800A457C(void *, void (*)(void *, int), float, int, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;

    if ((unsigned int)(bytes[0x95] - 4) <= 3) {
        *(unsigned int *)(bytes + 0x8C) &= ~0x9700U;
        *(unsigned int *)(bytes + 0x8C) |= 0x100014U;
        *(float *)(bytes + 0x2E8) = 100.0f;
        fn_800DD9A0(actor, lbl_8021D8D0);
        *(short *)(bytes + 0xFAC) = 5000;
        bytes[0x277] = 0;
        fn_800A457C(actor, fn_800A5A8C, 3.0f, 0, 0);
        bytes[0x830] = *(short *)(bytes + 0x1050) = 0;
    } else {
        *(unsigned int *)(bytes + 0x8C) &= ~0x48704U;
        *(unsigned int *)(bytes + 0x8C) |= 0x101010U;
        bytes[0x277] = 1;
        *(float *)(bytes + 0x80) = *(float *)(bytes + 0x7C) = *(float *)(bytes + 0x78) = 1.0f;
        *(float *)(bytes + 0x2E8) = 10000.0f;
        *(short *)(bytes + 0xFAC) = 1000;
        *(float *)(bytes + 0xA4) = 0.0f;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
    }
    fn_800FE8C0(actor, 1, bytes[0x95]);
}

void fn_800A457C(void *actor, void (*callback)(void *, int), float scale, int unused1, int unused2)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80129D10(int, int);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *bytes = actor;
    unsigned char *effect;
    if (bytes[0x1041] == 2 && (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000U))
        return;
    if (bytes[0x1041] != 1) {
        callback(actor, 0x11F);
        fn_80129D10(0, 0x3F);
        effect = fn_800C503C(0x127, 0, *(void **)(bytes + 0x84), 0);
        if (effect != 0) {
            *(unsigned int *)(effect + 0x10C) = 0x01040100U;
            *(float *)(effect + 0x98) = scale * *(float *)(bytes + 0x80);
            *(short *)(effect + 0xD4) = -1;
        }
    }
    *(short *)(bytes + 0x1054) = 0;
    bytes[0x1041] = 1;
}

void fn_800A4640(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8021D940[], lbl_8021D978[];
    extern int fn_80129E1C(void *, int, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *bytes = actor;
    unsigned char *child;
    float position[3];
    *(float *)(bytes + 0xA4) += *(float *)(lbl_803381B0 + 0x52484);
    *(unsigned int *)(bytes + 0x8C) |= 4U;
    switch (bytes[0x92]) {
    case 0:
        *(unsigned int *)(bytes + 0x8C) &= ~0x10U;
        bytes[0x277] = 255;
        fn_80129E1C(actor, 1, 0);
        ++bytes[0x92];
    case 1:
        if (*(float *)(bytes + 0xA4) > 1.0f) {
            fn_801C8A50(*(float **)(bytes + 0x254), (float *)(bytes + 0x60), position);
            child = fn_8009F4E8(-1, 0x6B703, 0xA0, 8,
                *(float *)(*(unsigned char **)(bytes + 0x106C) + 0x1AC), 255,
                position[0], position[1], position[2], 0x202, 255, 0);
            if (child)
                *(void **)(child + 0x106C) = actor;
            *(float *)(bytes + 0xA4) = 0.0f;
        }
        if (bytes[0x796] == 0) {
            fn_800DD9A0(actor, lbl_8021D940);
            fn_800DD9A0(actor, lbl_8021D978);
        }
        if (!(*(unsigned short *)(*(unsigned char **)(bytes + 0x106C) + 0x9B4) & 1))
            bytes[0x92] = 2;
        break;
    case 2:
        *(unsigned int *)(bytes + 0x8C) |= 0x10U;
        if (bytes[0x277] < 30) {
            bytes[0x277] = 0;
            ++bytes[0x92];
        } else {
            bytes[0x277] -= 30;
        }
        break;
    case 3:
        *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
        break;
    }
}

void fn_800A47EC(void *actor)
{
    extern void (*lbl_8021D7E8[])(void *);
    lbl_8021D7E8[((unsigned char *)actor)[0x91]](actor);
}

void fn_800A4824(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8021D940[], lbl_8021D978[];
    extern float fn_80032EF8(float);
    extern float fn_800E9124(float *, float *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800A5158(void *);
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
        *(float *)(bytes + 0x7C0) = fn_80032EF8(*(float *)(bytes + 0x7C0));
        *(float *)(bytes + 0x68) = fn_80032EF8(*(float *)(bytes + 0x68));
        *(float *)(bytes + 0x6C) = -fn_800E9124((float *)(bytes + 0x60), (float *)(bytes + 0x7B8));
        *(float *)(bytes + 0x70) = 0.0f;
        *(float *)(bytes + 0x74) = 0.0f;
        bytes[0x796] = 0;
        fn_80129E1C(actor, 1, 0);
        ++bytes[0x92];
        /* fall through */
    case 1:
        if (bytes[0x277] < 240)
            bytes[0x277] += 8;
        else
            bytes[0x277] = 255;
        rotation = *(Vector *)(bytes + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(bytes + 0x7AC), (float *)&movement);
        *(float *)(bytes + 0x60) += movement.x * step;
        *(float *)(bytes + 0x64) += movement.y * step;
        *(float *)(bytes + 0x68) += movement.z * step;
        *(float *)(bytes + 0x7B8) = movement.z;
        if (movement.z < 0.0f ? *(float *)(bytes + 0x68) <= *(float *)(bytes + 0x7C0) :
                               *(float *)(bytes + 0x68) >= *(float *)(bytes + 0x7C0)) {
            bytes[0x277] = 255;
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x7BC);
            *(float *)(bytes + 0x68) = *(float *)(bytes + 0x7C0);
            *(float *)(bytes + 0x7C4) = 0.0f;
            fn_80129E1C(actor, 0, 0);
            ++bytes[0x92];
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
            ++bytes[0x92];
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
        if (*(float *)(bytes + 0xA4) >= 180.0f)
            fn_800FE8C0(actor, 3, 0);
        if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x2D4))
            fn_800FE8C0(actor, 3, 0);
        break;
    }
    if (bytes[0x796] == 0) {
        fn_800DD9A0(actor, lbl_8021D940);
        fn_800DD9A0(actor, lbl_8021D978);
    }
    fn_800A5158(actor);
}

void fn_800A4D18(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8021D940[], lbl_8021D978[];
    extern float fn_800E9124(float *, float *);
    extern float fn_80033188(float *, float *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800A5158(void *);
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
        ++bytes[0x92];
        /* fall through */
    case 1:
        if (bytes[0x277] < 240)
            bytes[0x277] += 8;
        else
            bytes[0x277] = 255;
        rotation = *(Vector *)(bytes + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(bytes + 0x7AC), (float *)&movement);
        *(float *)(bytes + 0x60) += movement.x * step;
        *(float *)(bytes + 0x64) += movement.y * step;
        *(float *)(bytes + 0x68) += movement.z * step;
        if ((fn_80033188((float *)(bytes + 0x60), (float *)(bytes + 0x7B8)) < 0.0f ?
             -fn_80033188((float *)(bytes + 0x60), (float *)(bytes + 0x7B8)) :
             fn_80033188((float *)(bytes + 0x60), (float *)(bytes + 0x7B8))) < 30.0f) {
            bytes[0x277] = 255;
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x7BC);
            *(float *)(bytes + 0x7C4) = 0.0f;
            fn_80129E1C(actor, 0, 0);
            ++bytes[0x92];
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
            ++bytes[0x92];
        }
        break;
    case 3:
        *(float *)(bytes + 0x6C) += *(float *)(bytes + 0x7C4) * step;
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
        if (*(float *)(bytes + 0xA4) >= 180.0f)
            fn_800FE8C0(actor, 3, 0);
        if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x2D4))
            fn_800FE8C0(actor, 3, 0);
        break;
    }
    if (bytes[0x796] == 0) {
        fn_800DD9A0(actor, lbl_8021D940);
        fn_800DD9A0(actor, lbl_8021D978);
    }
    fn_800A5158(actor);
}

void fn_800A5158(void *actor)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *context = lbl_803381B0;
    unsigned char **entry = (unsigned char **)((unsigned char *)actor + 0x8B4);
    int i;
    for (i = 0; i < 32; ++i) {
        unsigned char *child = *entry++;
        if (child != 0) {
            if (*(unsigned int *)(context + 0xAA4) & 0x40000000U) {
                *(unsigned int *)((unsigned char *)actor + 0x7A8) &= ~0x10U;
                *(unsigned int *)(child + 0xD0) |= 0x1000U;
            } else {
                *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x10U;
                *(unsigned int *)(child + 0xD0) &= ~0x1000U;
            }
        }
    }
}

void fn_800A51BC(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_8021D940[];
    extern float fn_800E9124(float *, float *);
    extern float fn_800E90A4(float *, float *);
    extern float fn_80032CF8(void *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800A5158(void *);
    unsigned char *bytes = actor;
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float matrix[12];
    Vector movement;
    Vector rotation;

    *(float *)(bytes + 0xA4) += step;
    switch (bytes[0x92]) {
    case 0:
        *(float *)(bytes + 0x7AC) = 0.0f;
        *(float *)(bytes + 0x7B0) = 0.0f;
        *(float *)(bytes + 0x7B4) = 16.0f;
        *(float *)(bytes + 0x6C) = -fn_800E9124((float *)(bytes + 0x60), (float *)(bytes + 0x7B8));
        *(float *)(bytes + 0x70) = 0.0f;
        *(float *)(bytes + 0x74) = 0.0f;
        bytes[0x796] = 0;
        fn_80129E1C(actor, 1, 0);
        *(float *)(bytes + 0xA4) = 0.0f;
        ++bytes[0x92];
        /* fall through */
    case 1:
        if (bytes[0x277] < 240)
            bytes[0x277] += 8;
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
            fn_80129E1C(actor, 0, 0);
            ++bytes[0x92];
        }
        if (*(float *)(bytes + 0xA4) >= 180.0f)
            fn_800FE8C0(actor, 3, 0);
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
            movement.y = *(float *)(target + 0x64) + 120.00001f;
            movement.z = fn_80032CF8(actor) + *(float *)(bytes + 0x68);
            *(float *)(bytes + 0x6C) = -fn_800E9124((float *)(bytes + 0x60), (float *)&movement);
            *(float *)(bytes + 0x70) = 0.0f;
            *(float *)(bytes + 0x74) = 0.0f;
            *(float *)(bytes + 0xA4) = 0.0f;
            ++bytes[0x92];
        }
        break;
    case 3:
        rotation = *(Vector *)(bytes + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(bytes + 0x7AC), (float *)&movement);
        *(float *)(bytes + 0x60) += movement.x * step;
        *(float *)(bytes + 0x64) += movement.y * step;
        *(float *)(bytes + 0x68) += movement.z * step;
        if (*(float *)(bytes + 0xA4) >= 180.0f)
            fn_800FE8C0(actor, 3, 0);
        break;
    }
    if (bytes[0x796] == 0)
        fn_800DD9A0(actor, lbl_8021D940);
    fn_800A5158(actor);
}

void fn_800A5578(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_800A1D10(void *);
    extern int fn_80129E1C(void *, int, int);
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
        *(float *)(bytes + 0x7C4) = 0.0f;
        fn_80129E1C(actor, 0, 0);
        *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
        ++bytes[0x92];
        break;
    case 1:
        *(float *)(bytes + 0x6C) += *(float *)(bytes + 0x7C4);
        while (*(float *)(bytes + 0x6C) >= 3.1415927f)
            *(float *)(bytes + 0x6C) -= 6.2831855f;
        while (*(float *)(bytes + 0x6C) <= -3.1415927f)
            *(float *)(bytes + 0x6C) += 6.2831855f;
        *(float *)(bytes + 0x7C4) += step * 0.008f;
        if (*(float *)(bytes + 0x7C4) > 0.48f)
            ++bytes[0x92];
        break;
    case 2:
        *(float *)(bytes + 0x7AC) = 0.0f;
        *(float *)(bytes + 0x7B0) = 0.0f;
        *(float *)(bytes + 0x7B4) = 16.0f;
        *(float *)(bytes + 0x6C) = -fn_800E9124((float *)(bytes + 0x60), (float *)(bytes + 0x7B8));
        *(float *)(bytes + 0x70) = 0.0f;
        *(float *)(bytes + 0x74) = 0.0f;
        *(float *)(bytes + 0xA4) = 0.0f;
        bytes[0x796] = 0;
        fn_80129E1C(actor, 1, 0);
        ++bytes[0x92];
        /* fall through */
    case 3:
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
        if (*(float *)(bytes + 0xA4) >= 240.0f || bytes[0x2C0] != 0) {
            fn_800FE8C0(actor, 3, 0);
        } else {
            unsigned char *effect = fn_800FE970(target, actor, 0, 0, 20.0f, 0x2000, 10);
            *(unsigned int *)(effect + 0x38) |= 0x20000U;
        }
        break;
    }
}

void fn_800A58B0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    *(float *)(bytes + 0xA4) += *(float *)(context + 0x52484);
    if (*(unsigned int *)(context + 0xAA4) & 0x40000000U)
        *(unsigned int *)(bytes + 0x8C) &= ~4U;
    else
        *(unsigned int *)(bytes + 0x8C) |= 4U;
    switch (bytes[0x92]) {
    case 0:
        bytes[0x277] = 100;
        ++bytes[0x92];
        break;
    case 1:
        if (bytes[0x277] < 10) {
            bytes[0x277] = 0;
            ++bytes[0x92];
        } else {
            bytes[0x277] -= 10;
            *(float *)(bytes + 0x78) += 0.1f;
            *(float *)(bytes + 0x7C) += 0.1f;
            *(float *)(bytes + 0x80) += 0.1f;
        }
        break;
    case 2:
        *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
        break;
    }
}

void fn_800A598C(void *actor)
{
    extern void (*lbl_8021D80C[])(void *);
    lbl_8021D80C[((unsigned char *)actor)[0x91]](actor);
}

void fn_800A59C4(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = (unsigned char *)actor;
    bytes[0x830] = 0;
    *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
    *(unsigned int *)(bytes + 0x8C) |= 0x10U;
    bytes[0x274] = 0xFF;
    bytes[0x275] = 0x80;
    bytes[0x276] = 0x80;
    bytes[0x277] = 0xFF;
    fn_800FE8C0(actor, 1, 7);
}

void fn_800A5A28(void *actor) {
    unsigned char *bytes = (unsigned char *)actor;
    bytes[0x277] -= 8;
    if (bytes[0x277] <= 9) {
        *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
    }
}

void fn_800A5A50(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800A5A78(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_800A5A88(void *actor) {
}

void fn_800A5A8C(void *actor, int unused)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *bytes = actor;
    unsigned int i = 0;
    unsigned char **entry = (unsigned char **)(bytes + 0x8B4);
    for (; i < 5; ++i) {
        unsigned char *effect = fn_800C503C(0x11F, 4, *(void **)(bytes + 0x84), 0);
        *entry++ = effect;
        if (effect != 0) {
            fn_800EA618(effect + 0x258, actor, 0);
            *(float *)(effect + 0x98) = 2.0f;
            switch (i) {
            case 0: *(float *)(effect + 0x48) = 35.0f; break;
            case 1: *(float *)(effect + 0x48) = -35.0f; break;
            case 2: *(float *)(effect + 0x48) = 70.0f; break;
            case 3: *(float *)(effect + 0x48) = -70.0f; break;
            case 4: *(float *)(effect + 0x48) = 0.0f; break;
            }
        }
    }
}

void fn_800A5BC0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021D9B0[])(void *);
    extern unsigned char lbl_8021D9F4[];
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
        if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2E0)) {
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2E0);
            *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2E0);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000U))
            lbl_8021D9B0[bytes[0x90]](actor);
        else
            bytes[0x830] = 0;
    } else if (bytes[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(bytes + 0x7A8) & 0x10U))
            fn_800DD9A0(actor, lbl_8021D9F4);
        fn_800DD4C4(actor);
    }
}

void fn_800A5CB4(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    *(unsigned int *)(bytes + 0x8C) &= ~0x40704U;
    *(unsigned int *)(bytes + 0x8C) |= 0x100010U;
    bytes[0x277] = 1;
    *(float *)(bytes + 0x80) = *(float *)(bytes + 0x7C) = *(float *)(bytes + 0x78) = 1.0f;
    *(float *)(bytes + 0x2E8) = 10000.0f;
    *(short *)(bytes + 0xFAC) = 1000;
    *(float *)(bytes + 0xA4) = 0.0f;
    fn_800FE8C0(actor, 1, bytes[0x95]);
}

void fn_800A5D38(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    *(float *)(bytes + 0xA4) += *(float *)(context + 0x52484);
    if (*(unsigned int *)(context + 0xAA4) & 0x40000000U)
        *(unsigned int *)(bytes + 0x8C) &= ~4U;
    else
        *(unsigned int *)(bytes + 0x8C) |= 4U;
    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 0, 0, 1, 3);
        bytes[0x277] += 128;
        if (bytes[0x277] > 128) {
            bytes[0x277] = 128;
            ++bytes[0x92];
        }
    case 1:
        if (!(*(unsigned short *)(*(unsigned char **)(bytes + 0x106C) + 0x9B4) & 2))
            bytes[0x92] = 2;
        break;
    case 2:
        if (bytes[0x277] < 30) {
            bytes[0x277] = 0;
            ++bytes[0x92];
        } else {
            bytes[0x277] -= 30;
        }
        break;
    case 3:
        *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
        break;
    }
    fn_800E36CC(bytes);
}

void fn_800A5E70(void *actor)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    *(float *)(bytes + 0xA4) += *(float *)(context + 0x52484);
    if (*(unsigned int *)(context + 0xAA4) & 0x40000000U)
        *(unsigned int *)(bytes + 0x8C) &= ~4U;
    else
        *(unsigned int *)(bytes + 0x8C) |= 4U;
    switch (bytes[0x92]) {
    case 0:
        bytes[0x277] = 60;
        ++bytes[0x92];
        break;
    case 1:
        if (bytes[0x277] < 10) {
            bytes[0x277] = 0;
            ++bytes[0x92];
        } else {
            bytes[0x277] -= 10;
        }
        break;
    case 2:
        *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
        break;
    }
}

void fn_800A5F20(void *actor)
{
    extern void (*lbl_8021D9D0[])(void *);
    lbl_8021D9D0[*((unsigned char *)actor + 0x91)](actor);
}

void fn_800A5F58(void *actor)
{
    extern void (*lbl_8021D9D8[])(void *);
    unsigned char *bytes = (unsigned char *)actor;
    *(unsigned int *)(bytes + 0x8C) |= 0x1000U;
    lbl_8021D9D8[bytes[0x91]](actor);
}

void fn_800A5FA0(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800A5FC8(void *actor) {
    *(unsigned int *)((char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_800A5FD8(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800A6000(void *actor)
{
    *(unsigned int *)((char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_800A6010(void *actor) {
}

typedef struct ActorControllerEffect {
    unsigned char pad[0x1C];
    float scale;
    unsigned char tail[0x18];
} ActorControllerEffect;

void fn_800A6014(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021DB3C[])(void *);
    extern ActorControllerEffect lbl_8021DB80[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    extern void fn_800A0A24(void *, int);
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52478);

    *(float *)(bytes + 0x100) = step;
    if (*(unsigned short *)(context + 0x52430) == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0) {
        if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2E0)) {
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2E0);
            *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2E0);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000U) &&
            !(*(unsigned int *)(bytes + 0x7A8) & 0x20U)) {
            *(float *)(bytes + 0x7EC) -= step * 1.8f;
            if (*(float *)(bytes + 0x7EC) < -22.0f)
                *(float *)(bytes + 0x7EC) = -22.0f;
            *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * step;
        }
        if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x2D4)) {
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2D4);
            *(int *)(bytes + 0x7E8) = 0;
            *(float *)(bytes + 0x7F0) = *(float *)(bytes + 0x7EC) = 0.0f;
            bytes[0x7E7] = 0;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000U))
            lbl_8021DB3C[bytes[0x90]](actor);
        else
            bytes[0x830] = 0;
    } else if (bytes[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_800FE8C0(actor, 3, 0);
    } else {
        if (!(*(unsigned int *)(bytes + 0x7A8) & 0x10U))
            fn_800DD9A0(actor, lbl_8021DB80);
        fn_800DD4C4(actor);
        fn_800A0A24(actor, 0);
    }
}

void fn_800A61AC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800A270C(void *, int);
    extern void fn_800FA450(void *, int);
    extern void fn_800F947C(int, void *, unsigned char);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *contact = bytes + 0x5E8;

    if (bytes[0x90] == 3 || *(short *)(contact + 0x102) == 0)
        return;
    fn_800A270C(actor, 100);
    if (*(short *)(bytes + 0xFAC) < 0) {
        fn_800FA450(lbl_802C6280, 1);
        fn_800F947C(0, bytes + 0x60, 0);
        *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
    } else if (*(unsigned int *)(bytes + 0x7A8) & 0x20U) {
        unsigned char a = bytes[0xFA8];
        unsigned char b = bytes[0xFA9];
        unsigned char c = bytes[0xFAA];
        unsigned char d = bytes[0xFAB];
        bytes[0x90] = a;
        bytes[0x91] = b;
        bytes[0x92] = c;
        bytes[0x93] = d;
        bytes[0x830] = 0;
    } else if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U) || bytes[0x7E7]) {
        unsigned int flags = *(unsigned int *)(*(unsigned char **)(contact + 0xC0) + 0x38);
        if (flags & 0x40U)
            fn_800FE8C0(actor, 2, 6);
        else if (flags & 0x10U)
            fn_800FE8C0(actor, 2, 5);
        else
            fn_800FE8C0(actor, 2, 4);
    }
}

void fn_800A62D8(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char lbl_8021DBB8[], lbl_8021DC28[];
    extern Position lbl_8021DB0C[];
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800A0740(void *, int);
    extern void fn_801A8D30(void *, float);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) &= ~0x9700U;
    *(unsigned int *)(bytes + 0x8C) |= 0x110010U;
    bytes[0x277] = 0;
    *(float *)(bytes + 0x2E8) = 10000.0f;
    fn_800DD9A0(actor, lbl_8021DBB8);
    fn_800DD9A0(actor, lbl_8021DC28);
    fn_800A0740(actor, 4000);
    *(float *)(bytes + 0x70) = 0.0f;
    fn_801A8D30(actor, 1.4f);
    *(unsigned int *)(bytes + 0x7A8) |= 0x30U;
    *(short *)(bytes + 0x7F4) = 0;
    *(short *)(bytes + 0x7F6) = 0;
    *(Position *)(bytes + 0x60) = lbl_8021DB0C[bytes[0x95] & 7];
    *(void **)(bytes + 0xFE0) = 0;
    bytes[0x95] = (bytes[0x95] >> 3) & 1;
    fn_800FE8C0(actor, 1, 1);
}

void fn_800A63E4(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern float fn_8019D6A4(void);
    extern float fn_8019D704(void);
    extern void fn_800A764C(void *);
    extern void fn_800A6764(void *);
    extern void *fn_8003B5FC(void *, int, int, int, int, int);
    extern void *fn_800B10A8(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800E9730(void *, float *, int, int);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    Position position;

    if (*(unsigned char **)(bytes + 0xFE0) != 0 &&
        *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) > 80.0f) {
        *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) = 80.0f;
        *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xC4) = 1.0f;
    }
    *(float *)(bytes + 0xA4) += step;
    switch (bytes[0x92]) {
    case 0:
        *(float *)(bytes + 0xA4) = 0.0f - fn_8019D6A4() * 10.0f;
        ++bytes[0x92];
        /* fall through */
    case 1:
        if (*(unsigned short *)(*(unsigned char **)(bytes + 0x1070) + 0x9B4) & 8) {
            *(unsigned short *)(bytes + 0x9B4) |= 1;
            ++*(unsigned short *)(*(unsigned char **)(bytes + 0x1070) + 0x9BC);
            fn_800A764C(actor);
            position = *(Position *)(bytes + 0x19C);
            position.y += 40.0f;
            fn_8003B5FC(&position, 4, 40, 60, 40, 0x34D);
            *(float *)(bytes + 0xA4) = -(fn_8019D6A4() * 60.0f);
            *(float *)(bytes + 0xB0) = 1.0f;
            *(short *)(bytes + 0x9C4) = *(short *)(bytes + 0xFAC);
            ++bytes[0x92];
        } else if (*(float *)(bytes + 0xA4) > 300.0f) {
            fn_800FE8C0(actor, 1, 2);
        }
        break;
    case 2:
        *(short *)(bytes + 0x9C4) = *(short *)(bytes + 0xFAC);
        fn_800A6764(actor);
        if (*(float *)(bytes + 0xA4) > 30.0f) {
            fn_800B10A8(actor, 6);
            *(float *)(bytes + 0xA4) = 0.0f;
            ++bytes[0x92];
        }
        break;
    case 3:
        if (bytes[0x95] == 0)
            *(float *)(bytes + 0x68) -= step * 4.0f + fn_8019D704() * 0.5f;
        else
            *(float *)(bytes + 0x68) += step * 4.0f + fn_8019D704() * 0.5f;
        if (*(float *)(bytes + 0xA4) > 420.0f ||
            *(short *)(bytes + 0x9C4) > *(short *)(bytes + 0xFAC)) {
            *(short *)(bytes + 0x9B4) &= ~4;
            if (*(unsigned char **)(bytes + 0xFE0) != 0) {
                *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xC4) = 0.2f;
                *(void **)(bytes + 0xFE0) = 0;
            }
            if (*(short *)(bytes + 0x9C4) > *(short *)(bytes + 0xFAC))
                bytes[0x95] = !bytes[0x95];
            *(float *)(bytes + 0xA4) = 0.0f;
            *(short *)(bytes + 0x9C4) = *(short *)(bytes + 0xFAC);
            ++bytes[0x92];
        }
        break;
    case 4:
        *(short *)(bytes + 0x9C4) = *(short *)(bytes + 0xFAC);
        if (*(float *)(bytes + 0xA4) > 300.0f) {
            fn_800A764C(actor);
            *(float *)(bytes + 0xA4) = 0.0f;
            bytes[0x92] -= 2;
        }
        break;
    }
    if (!(*(unsigned int *)(bytes + 0x174) & 0x20U)) {
        position.x = *(float *)(bytes + 0x60) - *(float *)(bytes + 0x25C);
        position.y = *(float *)(bytes + 0x64) - *(float *)(bytes + 0x260);
        position.z = *(float *)(bytes + 0x68) - *(float *)(bytes + 0x264);
        fn_800E9730(*(void **)(bytes + 0x304), (float *)&position, 1, 0);
    }
}

void fn_800A6764(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    typedef ActorControllerEffect Effect;
    extern Effect lbl_8021DB80[];
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_8003B5FC(void *, int, int, int, int, int);
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);
    Position position;
    int count;

    if (*(unsigned int *)(context + 0xAA4) & 0x40000000U) {
        *(float *)(bytes + 0xB0) += step;
        if (*(float *)(bytes + 0xB0) > 4.0f)
            *(float *)(bytes + 0xB0) = 4.0f;
        lbl_8021DB80[4].scale = *(float *)(bytes + 0xB0) * 0.7f * 40.0f;
        fn_800DD9A0(actor, &lbl_8021DB80[4]);
    } else {
        *(float *)(bytes + 0xB0) = 1.0f;
    }
    count = (int)(*(float *)(bytes + 0xB0) + 2.0f);
    position = *(Position *)(bytes + 0x19C);
    position.y += 40.0f;
    fn_8003B5FC(&position, count, 40, 60, 40, 0x34D);
}

void fn_800A686C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    *(float *)(bytes + 0xA4) += *(float *)(lbl_803381B0 + 0x52484);
    switch (bytes[0x92]) {
    case 0:
        bytes[0x277] = 10;
        ++bytes[0x92];
        break;
    case 1:
        if (bytes[0x277] > 240) {
            bytes[0x277] = 255;
            *(unsigned int *)(bytes + 0x8C) &= ~0x10U;
            *(unsigned int *)(bytes + 0x8C) &= ~0x1000U;
            *(unsigned int *)(bytes + 0x7A8) &= ~0x10U;
            fn_800FE8C0(actor, 1, 0);
        } else {
            bytes[0x277] += 3;
        }
        break;
    }
}

void fn_800A6920(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8021DBF0[];
    extern int fn_80129E1C(void *, int, int);
    extern float fn_8019D6A4(void);
    extern void *fn_800DD9A0(void *, void *);
    extern float fn_80032EF8(float);
    unsigned char *bytes = actor;
    float value;
    *(float *)(bytes + 0xA4) += *(float *)(lbl_803381B0 + 0x52484);
    switch (bytes[0x92]) {
    case 0:
        if (*(unsigned char **)(bytes + 0xFE0)) {
            *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xC4) = 0.2f;
            *(void **)(bytes + 0xFE0) = 0;
        }
        *(short *)(bytes + 0x9B4) &= ~4;
        if (*(short *)(bytes + 0x9B4) & 1) {
            *(short *)(bytes + 0x9B4) &= ~1;
            --*(short *)(*(unsigned char **)(bytes + 0x1070) + 0x9BC);
        }
        *(unsigned int *)(bytes + 0x7A8) &= ~0x30U;
        ++bytes[0x92];
    case 1:
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4)) {
            fn_80129E1C(actor, 2, 0);
            value = fn_8019D6A4();
            *(float *)(bytes + 0xA4) = -(value * 60.0f + value * 60.0f);
            ++bytes[0x92];
        } else {
            fn_800DD9A0(actor, lbl_8021DBF0);
        }
        break;
    case 2:
        value = fn_80032EF8(*(float *)(bytes + 0x68));
        if (value >= 550.0f && value < 850.0f)
            *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
        break;
    }
}

void fn_800A6A80(void *actor)
{
    extern void (*lbl_8021DB58[])(void *);
    lbl_8021DB58[((unsigned char *)actor)[0x91]](actor);
}

void fn_800A6AB8(void *actor)
{
    extern void (*lbl_8021DB64[])(void *);
    *(unsigned int *)((unsigned char *)actor + 0x8C) |= 0x3000U;
    lbl_8021DB64[((unsigned char *)actor)[0x91]](actor);
}

void fn_800A6B00(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern void *fn_8019D610(void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    unsigned char *bytes = actor;
    void *target = lbl_802C6280;
    switch (bytes[0x92]) {
    case 0:
        *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
        bytes[0x830] = 0;
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) && bytes[0x7E7] == 0) {
            unsigned char *joint = fn_8019D610(*(void **)(bytes + 0x84), 0);
            *(float *)(joint + 0x64) = 0.0f;
            bytes[0x7E7] = 0;
            *(float *)(bytes + 0x7EC) = 8.40000057220459f;
            *(float *)(bytes + 0x7F0) = 0.0f;
            *(unsigned int *)(bytes + 0x7E8) = 0x80000100U;
            *(unsigned int *)(bytes + 0x7A8) &= ~0x10U;
            fn_80129E1C(actor, 2, 0);
            ++bytes[0x92];
        } else if (*(float *)(bytes + 0x7EC) < 0.0f && bytes[0x2C0] == 0) {
            fn_800FE970(target, actor, 0, 0, 45.0f, 0x2800, 10);
        }
        break;
    case 1:
    case 2:
    case 3:
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) + 50.0f && bytes[0x7E7] == 0) {
            if (bytes[0x92] == 1)
                fn_80129E1C(actor, 2, 0);
            if (++bytes[0x92] > 3) {
                *(float *)(bytes + 0x7EC) = 0.0f;
                fn_800FE8C0(actor, 1, 2);
            } else {
                *(float *)(bytes + 0x7EC) *= 0.4f;
            }
        }
        break;
    }
}

void fn_800A6CB8(void *actor)
{
    extern const float lbl_801FEFD0[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8019D610(void *, int);
    extern float fn_80032CF8(void *);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80005378(int, int, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    unsigned char *bytes = actor;
    void *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float direction[3];
    float speed;

    switch (bytes[0x92]) {
    case 0:
        *(float *)((unsigned char *)fn_8019D610(*(void **)(bytes + 0x84), 0) + 0x64) = 0.0f;
        bytes[0x830] = 0;
        *(short *)(bytes + 0xA2) = 0;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
        bytes[0x7E7] = 2;
        *(float *)(bytes + 0x7EC) = 28.0f;
        *(unsigned int *)(bytes + 0x7E8) = 0x80000100U;
        if (fn_80032CF8(actor) >= 0.0f)
            speed = -11.2f;
        else
            speed = 11.2f;
        *(float *)(bytes + 0x7F0) = speed;
        *(unsigned int *)(bytes + 0x7E8) = 0x80000100U;
        ++bytes[0x92];
        *(float *)(bytes + 0x7B4) = speed;
        /* fall through */
    case 1:
        fn_800FE808(actor, *(float *)(bytes + 0x7F0) * step, *(float *)(bytes + 0x70));
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) + *(short *)(bytes + 0xA2) && bytes[0x7E7] == 0) {
            fn_80005378(2, 12, 15.0f);
            bytes[0x7E7] = 0;
            *(unsigned int *)(bytes + 0x7E8) = 0x80000100U;
            *(float *)(bytes + 0x7EC) = 9.8f;
            *(float *)(bytes + 0x7B4) *= 0.5f;
            if (*(short *)(bytes + 0xA2) == 0)
                fn_80129E1C(actor, 2, 0);
            *(short *)(bytes + 0xA2) = 1;
            ++bytes[0x92];
        }
        if (bytes[0x2C0] == 0) {
            direction[0] = 0.0f;
            direction[1] = 45.0f;
            direction[2] = 0.0f;
            if (*(float *)(bytes + 0x7F0) < 0.0f)
                direction[2] = 0.0f - lbl_801FEFD0[0];
            else if (*(float *)(bytes + 0x7F0) > 0.0f)
                direction[2] = lbl_801FEFD0[0];
            fn_800FE970(target, actor, 0, direction, 45.0f, 0x2800, 10);
        }
        break;
    case 2:
    case 3:
    case 4:
        fn_800FE808(actor, *(float *)(bytes + 0x7B4) * step, *(float *)(bytes + 0x70));
        /* fall through */
    case 5:
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) + *(short *)(bytes + 0xA2) && bytes[0x7E7] == 0) {
            if (bytes[0x92] == 2)
                fn_80129E1C(actor, 2, 0);
            if (++bytes[0x92] > 5) {
                if (*(short *)(bytes + 0xA2) == 0)
                    fn_80129E1C(actor, 2, 0);
                fn_800FE8C0(actor, 1, 2);
            } else {
                *(float *)(bytes + 0x7EC) *= 0.4f;
                *(float *)(bytes + 0x7B4) *= 0.6f;
            }
        }
        break;
    }
}

void fn_800A7008(void *actor)
{
    extern const float lbl_801FF010[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8019D610(void *, int);
    extern float fn_80032CF8(void *);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80005378(int, int, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    unsigned char *bytes = actor;
    void *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float direction[3];
    float speed;

    switch (bytes[0x92]) {
    case 0:
        *(float *)(bytes + 0x2EC) = fn_80032CF8(actor) >= 0.0f ? 3.1415927f : 0.0f;
        *(float *)((unsigned char *)fn_8019D610(*(void **)(bytes + 0x84), 0) + 0x64) = 0.0f;
        *(float *)(bytes + 0x70) = 0.0f;
        bytes[0x830] = 0;
        *(short *)(bytes + 0xA2) = 0;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
        bytes[0x7E7] = 2;
        *(unsigned int *)(bytes + 0x7E8) = 0x80000100U;
        *(float *)(bytes + 0x7EC) = 7.0f;
        if (fn_80032CF8(actor) >= 0.0f)
            speed = -18.48f;
        else
            speed = 18.48f;
        *(float *)(bytes + 0x7F0) = speed;
        ++bytes[0x92];
        /* fall through */
    case 1:
        fn_800FE808(actor, *(float *)(bytes + 0x7F0) * step, *(float *)(bytes + 0x70));
        *(float *)(bytes + 0x7EC) += step * 0.7f;
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) + *(short *)(bytes + 0xA2) && bytes[0x7E7] == 0) {
            fn_80005378(2, 12, 15.0f);
            bytes[0x7E7] = 0;
            *(unsigned int *)(bytes + 0x7E8) = 0x80000100U;
            *(float *)(bytes + 0x7EC) = 9.8f;
            *(float *)(bytes + 0x7B4) = 4.48f;
            if (*(short *)(bytes + 0xA2) == 0)
                fn_80129E1C(actor, 2, 0);
            *(short *)(bytes + 0xA2) = 1;
            bytes[0x92] = 3;
        }
        if (bytes[0x2C0] == 0) {
            direction[0] = 0.0f;
            direction[1] = 45.0f;
            direction[2] = 0.0f;
            if (*(float *)(bytes + 0x7F0) < 0.0f)
                direction[2] = 0.0f - lbl_801FF010[0];
            else if (*(float *)(bytes + 0x7F0) > 0.0f)
                direction[2] = lbl_801FF010[0];
            fn_800FE970(target, actor, 0, direction, 45.0f, 0x2800, 10);
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        fn_800FE808(actor, *(float *)(bytes + 0x7B4) * step, *(float *)(bytes + 0x2EC));
        /* fall through */
    case 6:
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) + *(short *)(bytes + 0xA2) && bytes[0x7E7] == 0) {
            if (bytes[0x92] == 3)
                fn_80129E1C(actor, 2, 0);
            if (++bytes[0x92] > 6) {
                if (*(short *)(bytes + 0xA2) == 0)
                    fn_80129E1C(actor, 2, 0);
                fn_800FE8C0(actor, 1, 2);
            } else {
                *(float *)(bytes + 0x7EC) *= 0.3f;
                *(float *)(bytes + 0x7B4) *= 0.4f;
            }
        }
        break;
    }
}

void fn_800A7384(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8019D610(void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    unsigned char *bytes = actor;
    void *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (bytes[0x92]) {
    case 0:
        *(float *)((unsigned char *)fn_8019D610(*(void **)(bytes + 0x84), 0) + 0x64) = 0.0f;
        bytes[0x830] = 0;
        *(short *)(bytes + 0xA2) = 0;
        bytes[0x7E7] = 1;
        *(float *)(bytes + 0x7EC) = 16.80000114440918f;
        *(float *)(bytes + 0x7F0) = 0.0f;
        *(unsigned int *)(bytes + 0x7E8) = 0x80000100U;
        bytes[0x796] = 0;
        *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
        ++bytes[0x92];
        /* Fall through. */
    case 1:
        if (*(float *)(bytes + 0x7EC) > 0.0f)
            *(float *)(bytes + 0x7EC) += step * 1.4f;
        else
            *(float *)(bytes + 0x7EC) += step * 0.7f;
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) + *(short *)(bytes + 0xA2) &&
            bytes[0x7E7] == 0) {
            bytes[0x7E7] = 0;
            *(float *)(bytes + 0x7EC) = 7.0f;
            *(float *)(bytes + 0x7F0) = 0.0f;
            *(unsigned int *)(bytes + 0x7E8) = 0x80000100U;
            *(unsigned int *)(bytes + 0x7A8) &= ~0x10U;
            if (*(short *)(bytes + 0xA2) == 0)
                fn_80129E1C(actor, 2, 0);
            *(short *)(bytes + 0xA2) = 1;
            ++bytes[0x92];
        } else if (*(float *)(bytes + 0x7EC) < 0.0f && bytes[0x2C0] == 0) {
            fn_800FE970(target, actor, 0, 0, 45.0f, 0x2800, 10);
        }
        break;
    case 2:
    case 3:
    case 4:
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2D4) + *(short *)(bytes + 0xA2) &&
            bytes[0x7E7] == 0) {
            if (bytes[0x92] == 2)
                fn_80129E1C(actor, 2, 0);
            if (++bytes[0x92] > 4) {
                if (*(short *)(bytes + 0xA2) == 0)
                    fn_80129E1C(actor, 2, 0);
                *(float *)(bytes + 0x7EC) = 0.0f;
                fn_800FE8C0(actor, 1, 2);
            } else {
                *(float *)(bytes + 0x7EC) *= 0.4f;
            }
        }
        break;
    }
}

void fn_800A764C(void *actor)
{
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *bytes = actor;
    unsigned char *effect;
    if (*(void **)(bytes + 0xFE0) == 0) {
        fn_80129E1C(actor, 1, 0);
        effect = fn_800C503C(0x2C7, 0, *(void **)(bytes + 0x84), 0);
        if (effect != 0) {
            *(unsigned int *)(effect + 0x10C) = 0x01040100U;
            *(float *)(effect + 0xB4) = 1.0f;
            *(float *)(effect + 0xC4) = 1.1f;
            *(float *)(effect + 0x98) = 6.0f;
            *(float *)(effect + 0x238) = 40.0f;
            *(float *)(effect + 0x44) += 45.0f;
            *(void **)(bytes + 0xFE0) = effect;
            fn_800EA618(effect + 0x258, actor, 0);
            *(short *)(effect + 0xD4) = -1;
        }
    }
}

void fn_800A7714(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FF058[][2];
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C513C(int, int, void *);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern void fn_800A1198(void *);
    extern void fn_800A402C(void *);
    unsigned char *bytes = actor;
    unsigned char *target = lbl_802C6280;
    unsigned char *effect;
    unsigned int direction;
    unsigned int i;

    fn_80129E1C(actor, 3, 0);
    *(short *)(bytes + 0x9B4) &= ~4;
    if (*(short *)(bytes + 0x9B4) & 1) {
        *(short *)(bytes + 0x9B4) &= ~1;
        --*(unsigned short *)(*(unsigned char **)(bytes + 0x1070) + 0x9BC);
    }
    if (*(void **)(bytes + 0xFE0) != 0) {
        *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xC4) = 0.2f;
        *(void **)(bytes + 0xFE0) = 0;
    }
    direction = 1;
    if (*(float *)(bytes + 0x68) - 26.0f <= *(float *)(target + 0x68) &&
        *(float *)(target + 0x68) <= *(float *)(bytes + 0x68) + 26.0f) {
        if (*(float *)(target + 0x64) >= *(float *)(bytes + 0x64))
            direction = 0;
    } else {
        direction = 3;
        if (*(float *)(target + 0x68) >= *(float *)(bytes + 0x68))
            direction = 2;
    }
    for (i = 0; i < 3; ++i) {
        effect = fn_800C513C(i + 0x2C3, 2, bytes + 0x60);
        if (effect != 0) {
            *(unsigned int *)(effect + 0x248) |= 0x40000U;
            effect[0x24C] = bytes[0x794];
            *(float *)(effect + 0xC4) = 0.97f;
            *(float *)(effect + 0x70) = -1.3f;
            *(float *)(effect + 0x98) = 1.5f;
            switch (direction) {
            case 0:
                *(float *)(effect + 0x5C) = -10.0f - (float)(i * (fn_8019D630() & 3U));
                *(float *)(effect + 0x60) = fn_8019D704() * (float)i;
                break;
            case 1:
                *(float *)(effect + 0x5C) = (float)(i * (fn_8019D630() & 3U)) + 15.0f;
                *(float *)(effect + 0x60) = fn_8019D704() * (float)i;
                break;
            case 2:
                *(float *)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7U)) + 8.0f;
                *(float *)(effect + 0x60) = -3.0f - (float)(i * (fn_8019D630() & 3U));
                break;
            case 3:
                *(float *)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7U)) + 8.0f;
                *(float *)(effect + 0x60) = (float)(i * (fn_8019D630() & 3U)) + 3.0f;
                break;
            }
            *(float *)(effect + 0x60) *= 1.5f;
            *(float *)(effect + 0x44) += lbl_801FF058[i][0];
            *(float *)(effect + 0x48) += lbl_801FF058[i][1];
            *(float *)(effect + 0x88) = (float)(i + 2) * 360.0f * 0.000244140625f;
        }
    }
    fn_800A1198(actor);
    fn_800A402C(actor);
}

void fn_800A7AAC(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800A7AD4(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_800A7AE4(void* actor) {
}

void fn_800A7AE8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338170;
    extern void (*lbl_8021DE20[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;

    unsigned short suspended = *(unsigned short *)(context + 0x52430);

    lbl_80338170 = *(float *)(context + 0x52484);
    if (suspended == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0)
        lbl_8021DE20[bytes[0x90]](actor);
    else if (bytes[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(bytes + 0x7A8) < 0)
        fn_800A402C(actor);
    else {
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_800A7B9C(void *actor)
{
}

void fn_800A7BA0(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);
    unsigned char *bytes = actor;
    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    *(unsigned int *)(bytes + 0x8C) &= ~0x700U;
    *(unsigned int *)(bytes + 0x8C) &= ~0x3000U;
    *(unsigned int *)(bytes + 0x8C) |= 0x10000U;
    *(unsigned int *)(bytes + 0x8C) &= ~4U;
    ++bytes[0x90];
}

void fn_800A7C04(void *actor)
{
    extern unsigned char lbl_8021DC98[];
    extern void fn_800DDA94(void *, void *, int);
    fn_800DDA94(actor, lbl_8021DC98, 7);
}

void fn_800A7C30(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800A7C78(void *actor) {
}

void fn_800A7C7C(void *actor) {
}

void fn_800A7C80(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021DE3C[])(void *);
    extern unsigned char lbl_8021DF60[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    extern void fn_8019CAC0(void *);
    extern int fn_800A1C74(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);

    *(float *)(bytes + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        bytes[0x15B] = 0;
    if (bytes[0x15B] == 0) {
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000U)) {
            if (!(*(unsigned int *)(bytes + 0x7A8) & 0x20U)) {
                *(float *)(bytes + 0x7EC) -= step * 1.8f;
                if (*(float *)(bytes + 0x7EC) < -22.0f)
                    *(float *)(bytes + 0x7EC) = -22.0f;
                *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7EC) * step;
                if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x2D4)) {
                    *(float *)(bytes + 0x64) = *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2D4);
                    *(int *)(bytes + 0x7E8) = 0;
                    *(float *)(bytes + 0x7F0) = *(float *)(bytes + 0x7EC) = 0.0f;
                    bytes[0x7E7] = 0;
                }
            }
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000U))
            lbl_8021DE3C[bytes[0x90]](actor);
        else
            bytes[0x830] = 0;
    } else if (bytes[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0) {
        if (*(void **)(bytes + 0xFE0)) {
            fn_8019CAC0(*(void **)(bytes + 0xFE0));
            *(void **)(bytes + 0xFE0) = 0;
        }
        if (!fn_800A1C74(actor, 0xA4, 1)) {
            unsigned char *owner = *(unsigned char **)(bytes + 0x1068);
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)(owner + 0xA1C) &= ~1U;
            *(float *)(context + 0x1BBC) = 0.0f;
            *(float *)(context + 0x1BC8) = 0.0f;
            *(unsigned int *)(context + 0xA78) &= ~0x800000U;
        }
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(bytes + 0x7A8) & 0x10U))
            fn_800DD9A0(actor, lbl_8021DF60);
        fn_800DD4C4(actor);
    }
}

void fn_800A7E48(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800A7EF8(void *);
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *contact = bytes + 0x5E8;

    if (bytes[0x90] != 3 && bytes[0x90] != 5 &&
        !fn_800A7EF8(actor) && bytes[0x830] != 0xFF &&
        *(short *)(contact + 0x102)) {
        fn_800A270C(actor, 10);
        *(unsigned short *)(lbl_803381B0 + 0x5246E) +=
            *(unsigned short *)(bytes + 0xFAC);
        if (*(short *)(bytes + 0xFAC) < 0) {
            fn_800FE8C0(actor, 3, 0);
            *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
        }
    }
}

int fn_800A7EF8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *contact = bytes + 0x5E8;
    unsigned char *other;
    unsigned char *context;
    if (*(short *)(contact + 0x100) != 0) {
        if (*(unsigned short *)(bytes + 0x9B6) & 6)
            return 1;
        other = *(unsigned char **)(*(unsigned char **)(contact + 0x40) + 0x28);
        if (other == lbl_802C6280) {
            fn_801C8C84((float *)(bytes + 0x60), (float *)(other + 0x60), (float *)(bytes + 0x7AC));
            context = lbl_803381B0;
            *(unsigned short *)(bytes + 0x9B6) |= 6;
            *(float *)(bytes + 0xA4) = 0.0f;
            *(float *)(context + 0x1BBC) = 0.0f;
            *(float *)(context + 0x1BC8) = -200.0f;
            *(unsigned int *)(context + 0xA78) |= 0x800000U;
            bytes[0x830] = 255;
            *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
            fn_800FE8C0(actor, 1, 7);
            return 1;
        }
    }
    return 0;
}

void fn_800A7FD8(void *actor)
{
    extern unsigned char lbl_8021DF98[], lbl_8021DFD0[];
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_800AA1F0(void *, int, int, int, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *effect;

    *(unsigned int *)(bytes + 0x8C) &= ~0x9700U;
    *(unsigned int *)(bytes + 0x7A8) |= 0x20U;
    fn_800DD9A0(actor, lbl_8021DF98);
    fn_800DD9A0(actor, lbl_8021DFD0);
    effect = fn_800AA1F0(actor, 0, 0x2C8, 0, *(void **)(bytes + 0x84), 0);
    if (effect != 0) {
        *(float *)(effect + 0x98) = 0.5f;
        *(float *)(effect + 0x40) = 0.0f;
        *(float *)(effect + 0x44) = 64.0f;
        *(float *)(effect + 0x48) = 0.0f;
    }
    *(short *)(bytes + 0xFAC) = 1;
    *(float *)(bytes + 0xA4) = 0.0f;
    fn_800FE8C0(actor, 1, bytes[0x95]);
}

void fn_800A80AC(void *actor)
{
    extern void (*lbl_8021DE58[])(void *);
    lbl_8021DE58[((unsigned char *)actor)[0x91]](actor);
}

void fn_800A80E4(void *actor)
{
    extern void fn_800A838C(void *);
    extern void fn_800A8484(void *);
    extern void fn_800A84C4(void *);
    extern void fn_800A8624(void *);
    extern void *fn_800A2080(void *, void *);
    extern int fn_80129D10(int, int);
    unsigned char *bytes = actor;
    int zero = 0;
    if (*(int *)(bytes + 0xA18) != *(int *)(*(unsigned char **)(bytes + 0x1068) + 0xA18)) {
        bytes[0x92] = bytes[0x93] = zero;
    }
    switch (*(unsigned int *)(*(unsigned char **)(bytes + 0x1068) + 0xA18)) {
    case 0:
    default:
        if (bytes[0x91] == 2 || bytes[0x91] == 3)
            fn_800A8484(actor);
        else if (bytes[0x91] == 4 || bytes[0x91] == 5)
            fn_800A84C4(actor);
        break;
    case 1:
        if (bytes[0x830] != 0xFF)
            *(unsigned int *)(bytes + 0x7A8) &= ~0x10U;
        if (bytes[0x91] == 0 || bytes[0x91] == 1 || bytes[0x91] == 6 || bytes[0x91] == 8)
            fn_800A838C(actor);
        else {
            *(unsigned int *)(bytes + 0x7A8) |= 0x20U;
            *(unsigned int *)(bytes + 0x8C) &= ~0x1000U;
            fn_800A8624(actor);
        }
        break;
    case 2:
        fn_800A2080(actor, 0);
        fn_80129D10(0, 0x70);
        *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
        break;
    }
    *(int *)(bytes + 0xA18) = *(int *)(*(unsigned char **)(bytes + 0x1068) + 0xA18);
}

void fn_800A8218(void *actor)
{
    extern void fn_800A82E8(void *);
    extern void *fn_800A2080(void *, void *);
    extern int fn_80129D10(int, int);
    unsigned char *bytes = actor;
    int zero = 0;
    if (*(int *)(bytes + 0xA18) != *(int *)(*(unsigned char **)(bytes + 0x1068) + 0xA18)) {
        bytes[0x92] = bytes[0x93] = zero;
    }
    if (*(int *)(*(unsigned char **)(bytes + 0x1068) + 0xA18) != 2) {
        if (bytes[0x830] != 0xFF)
            *(unsigned int *)(bytes + 0x7A8) &= ~0x10U;
        *(unsigned int *)(bytes + 0x7A8) |= 0x20U;
        *(unsigned int *)(bytes + 0x8C) &= ~0x1000U;
        *(float *)(bytes + 0x26C) = 0.0f;
        fn_800A82E8(actor);
    } else {
        fn_800A2080(actor, 0);
        fn_80129D10(0, 0x70);
        *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
    }
    *(int *)(bytes + 0xA18) = *(int *)(*(unsigned char **)(bytes + 0x1068) + 0xA18);
}

void fn_800A82E8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021DE80[])(void *);
    extern unsigned char lbl_8021E008[], lbl_8021E040[], lbl_8021E078[];
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    *(float *)(bytes + 0xA4) += step;
    *(float *)(bytes + 0xA8) += step;
    lbl_8021DE80[bytes[0x92]](actor);
    if (!(*(unsigned int *)(bytes + 0x7A8) & 0x10U)) {
        fn_800DD9A0(actor, lbl_8021E008);
        fn_800DD9A0(actor, lbl_8021E040);
        fn_800DD9A0(actor, lbl_8021E078);
    }
}

void fn_800A838C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021DE8C[])(void *);
    extern void (*lbl_8021DEA4[])(void *);
    extern void (*lbl_8021DEB8[])(void *);
    extern unsigned char lbl_8021E008[], lbl_8021E040[], lbl_8021E078[];
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    *(float *)(bytes + 0xA4) += step;
    *(float *)(bytes + 0xA8) += step;
    if (bytes[0x91] == 0)
        lbl_8021DE8C[bytes[0x92]](actor);
    else if (bytes[0x91] == 1 || bytes[0x91] == 8)
        lbl_8021DEA4[bytes[0x92]](actor);
    else
        lbl_8021DEB8[bytes[0x92]](actor);
    if (!(*(unsigned int *)(bytes + 0x7A8) & 0x10U)) {
        fn_800DD9A0(actor, lbl_8021E008);
        fn_800DD9A0(actor, lbl_8021E040);
        fn_800DD9A0(actor, lbl_8021E078);
    }
}

void fn_800A8484(void *actor)
{
    unsigned char *bytes = (unsigned char *)actor;
    if (bytes[0x92] == 0) {
        if (bytes[0x830] != 0xFF) {
            *(unsigned int *)(bytes + 0x7A8) &= ~0x30U;
        }
        *(unsigned int *)(bytes + 0x8C) |= 0x9000U;
        ++bytes[0x92];
    }
}

void fn_800A84C4(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern void fn_80032FC0(float *, float *, float *);
    extern void *fn_800AA590(void *, int);
    extern float fn_801C8D08(float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float direction[3];

    *(float *)(bytes + 0xA4) += step;
    switch (bytes[0x92]) {
    case 0:
        *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
        ++bytes[0x92];
        *(float *)(bytes + 0xA4) = 0.0f;
    case 1:
        fn_80032FC0((float *)(bytes + 0x7AC), (float *)(bytes + 0x60), direction);
        fn_800AA590(actor, 0x2C8);
        if (fn_801C8D08(direction) > step * 30.0f) {
            fn_800EA3D0(direction, direction);
            fn_801C8CA8(direction, direction, step * 30.0f);
            fn_801C8C60((float *)(bytes + 0x60), direction, (float *)(bytes + 0x60));
        } else {
            *(unsigned int *)(*(unsigned char **)(bytes + 0x1068) + 0xA1C) |= 0x20U;
            *(Position *)(bytes + 0x60) = *(Position *)(bytes + 0x7AC);
            ++bytes[0x92];
        }
        break;
    case 2:
        if (bytes[0x830] != 0xFF)
            *(unsigned int *)(bytes + 0x7A8) &= ~0x30U;
        *(unsigned int *)(bytes + 0x8C) |= 0x9000U;
        break;
    }
}

void fn_800A8624(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021DECC[])(void *);
    extern unsigned char lbl_8021E008[], lbl_8021E040[], lbl_8021E078[];
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    *(float *)(bytes + 0xA4) += step;
    *(float *)(bytes + 0xA8) += step;
    lbl_8021DECC[bytes[0x92]](actor);
    if (!(*(unsigned int *)(bytes + 0x7A8) & 0x10)) {
        fn_800DD9A0(actor, lbl_8021E008);
        fn_800DD9A0(actor, lbl_8021E040);
        fn_800DD9A0(actor, lbl_8021E078);
    }
}

void fn_800A86C8(void *actor)
{
    ++*(unsigned char *)((unsigned char *)actor + 0x92);
    *(unsigned char *)((unsigned char *)actor + 0x93) = 0;
    *(float *)((unsigned char *)actor + 0xA4) = 5.0f;
}

void fn_800A86EC(void *actor)
{
    extern void fn_800AA2FC(void *, int, int);
    unsigned char *bytes = (unsigned char *)actor;
    fn_800AA2FC(actor, 1, 1);
    if (*(float *)(bytes + 0xA4) > 300.0f) {
        ++bytes[0x92];
        bytes[0x93] = 0;
    }
}

void fn_800A8748(void *actor)
{
    unsigned char *bytes = (unsigned char *)actor;
    *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
    *(unsigned int *)(*(unsigned char **)(bytes + 0xFE0) + 0x10C) = 0x01040100U;
    *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) = 200.0f;
    bytes[0x93] = 0;
    *(float *)(bytes + 0xA4) = 0.0f;
    bytes[0x92]++;
}

void fn_800A8798(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern void fn_80032FC0(float *, float *, float *);
    extern float fn_801C8D08(float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float direction[3];

    *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
    fn_80032FC0((float *)(bytes + 0x7AC), (float *)(bytes + 0x60), direction);
    if (fn_801C8D08(direction) > step * 4.0f) {
        fn_800EA3D0(direction, direction);
        fn_801C8CA8(direction, direction, step * 4.0f);
        fn_801C8C60((float *)(bytes + 0x60), direction, (float *)(bytes + 0x60));
    } else {
        *(Position *)(bytes + 0x60) = *(Position *)(bytes + 0x7AC);
        if (bytes[0x830] != 0xFF)
            *(unsigned int *)(bytes + 0x7A8) &= ~0x10U;
        *(unsigned int *)(*(unsigned char **)(bytes + 0xFE0) + 0x10C) = 0;
        *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) = 255.0f;
        bytes[0x93] = 0;
        *(float *)(bytes + 0xA4) = 0.0f;
        ++bytes[0x92];
    }
}

void fn_800A88AC(void *actor)
{
    extern int fn_80129E1C(void *, int, int);
    unsigned char *bytes = (unsigned char *)actor;
    if (*(float *)(bytes + 0xA4) > 60.0f) {
        *(float *)(bytes + 0x268) = 0.0f;
        *(float *)(bytes + 0x26C) = 20.0f;
        *(float *)(bytes + 0x270) = 0.0f;
        fn_80129E1C(actor, 0x2E, 1);
        ++bytes[0x92];
        bytes[0x93] = 0;
    }
}

void fn_800A8924(void *actor)
{
    unsigned char *bytes = (unsigned char *)actor;
    *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
    *(unsigned int *)(*(unsigned char **)(bytes + 0xFE0) + 0x10C) = 0x01040100U;
    *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) = 200.0f;
    bytes[0x93] = 0;
    *(float *)(bytes + 0xA4) = 0.0f;
    bytes[0x92]++;
}

void fn_800A8974(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern void fn_80032FC0(float *, float *, float *);
    extern float fn_801C8D08(float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float direction[3];

    *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
    fn_80032FC0((float *)(bytes + 0x7AC), (float *)(bytes + 0x60), direction);
    if (fn_801C8D08(direction) > step * 8.0f) {
        fn_800EA3D0(direction, direction);
        fn_801C8CA8(direction, direction, step * 8.0f);
        fn_801C8C60((float *)(bytes + 0x60), direction, (float *)(bytes + 0x60));
    } else {
        if (bytes[0x830] != 0xFF)
            *(unsigned int *)(bytes + 0x7A8) &= ~0x10U;
        *(unsigned int *)(*(unsigned char **)(bytes + 0xFE0) + 0x10C) = 0;
        *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) = 255.0f;
        *(Position *)(bytes + 0x60) = *(Position *)(bytes + 0x7AC);
        *(Position *)(bytes + 0x7AC) = *(Position *)(*(unsigned char **)(bytes + 0x1068) + 0x60);
        bytes[0x93] = 0;
        *(float *)(bytes + 0x9D4) = 0.0f;
        *(float *)(bytes + 0xA8) = 0.0f;
        ++bytes[0x92];
    }
}

void fn_800A8AAC(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern float lbl_802C62E0[];
    extern float fn_80032CF8(void *);
    extern void fn_80032FC0(float *, float *, float *);
    extern float fn_801C8D08(float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_800AA2FC(void *, int, int);
    extern int fn_800A9F7C(void *);
    extern void *fn_800AA1F0(void *, int, int, int, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float stop = 0.0f;
    float angle;
    float direction[3];
    float matrix[12];

    if (bytes[0x91] == 8) {
        *(Position *)(bytes + 0x7AC) = *(Position *)(*(unsigned char **)(bytes + 0x1068) + 0x60);
        fn_801C8C60((float *)(*(unsigned char **)(bytes + 0x1068) + 0x60),
            (float *)(bytes + 0x7B8), (float *)(bytes + 0x60));
    }
    if (bytes[0x93] <= 5) {
        float distance = fn_80032CF8(*(void **)(bytes + 0x1068));
        float limit = *(float *)(lbl_803381B0 + 0xC9C) * 0.5f * 0.5f;
        if ((distance < 0.0f ? -distance : distance) > limit)
            bytes[0x93] = 6;
    }
    switch (bytes[0x93]) {
    case 0:
    case 2:
    case 4:
    default:
        angle = -1.5707964f;
        if (*(float *)(bytes + 0xA8) > 60.0f) {
            *(float *)(bytes + 0xA8) = 0.0f;
            ++bytes[0x93];
        }
        break;
    case 1:
        angle = -1.3962634f;
        fn_80032FC0((float *)(bytes + 0x7AC), (float *)(bytes + 0x60), direction);
        if (fn_801C8D08(direction) < 100.0f) {
            *(float *)(bytes + 0xA8) = 0.0f;
            ++bytes[0x93];
        }
        break;
    case 5:
        angle = -1.3962634f;
        fn_80032FC0((float *)(bytes + 0x7AC), (float *)(bytes + 0x60), direction);
        if (fn_801C8D08(direction) < 350.0f) {
            *(float *)(bytes + 0xA8) = 10.0f;
            ++bytes[0x93];
        }
        break;
    case 3:
        angle = -1.7453293f;
        fn_80032FC0((float *)(bytes + 0x7AC), (float *)(bytes + 0x60), direction);
        if (fn_801C8D08(direction) > 600.0f) {
            *(float *)(bytes + 0xA8) = 0.0f;
            ++bytes[0x93];
        }
        break;
    case 6:
        stop = 300.0f;
        fn_800AA2FC(actor, 1, 1);
        angle = -1.5707964f;
        if (*(float *)(bytes + 0xA8) > stop) {
            if (*(float *)(bytes + 0x64) > 50.0f) {
                *(float *)(bytes + 0xA8) = 0.0f;
                ++bytes[0x93];
            } else {
                fn_800FE8C0(actor, 5, 0);
                return;
            }
        }
        break;
    case 7:
        *(unsigned int *)(*(unsigned char **)(bytes + 0x1068) + 0xA1C) |= 4U;
        fn_800AA2FC(actor, 0, 1);
        fn_800AA1F0(actor, 3, fn_800A9F7C(actor), 0, *(void **)(bytes + 0x84), 0);
        fn_80032FC0(lbl_802C62E0, (float *)(bytes + 0x60), direction);
        fn_800EA3D0(direction, direction);
        fn_801C8CA8(direction, (float *)(bytes + 0x7AC), 20.0f);
        *(float *)(bytes + 0xA4) = 0.0f;
        fn_80129E1C(actor, 0x2E, 1);
        ++bytes[0x92];
        bytes[0x93] = 0;
        return;
    }
    fn_80032FC0((float *)(bytes + 0x7AC), (float *)(bytes + 0x60), direction);
    fn_801C85D8(matrix, 'x', angle);
    fn_801C8A50(matrix, direction, direction);
    fn_800EA3D0(direction, direction);
    fn_801C8CA8(direction, direction, step * 9.0f);
    if (stop <= 0.0f)
        fn_801C8C60((float *)(bytes + 0x60), direction, (float *)(bytes + 0x60));
}

void fn_800A8E34(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_802C62E0[];
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_801C8C84(float *, float *, float *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float direction[3];

    *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
    *(float *)(bytes + 0x9D4) += step * 8.0f;
    if (*(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) < 3.0f) {
        fn_800EA3D0((float *)(bytes + 0x7C4), direction);
        fn_801C8CA8(direction, direction, 1000.0f);
        fn_801C8C60(lbl_802C62E0, direction, (float *)(bytes + 0x60));
        fn_801C8C84((float *)(bytes + 0x60), lbl_802C62E0, (float *)(bytes + 0x7B8));
        *(unsigned int *)(*(unsigned char **)(bytes + 0x1068) + 0xA1C) |= 0x40U;
        *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) = 1.0f;
        bytes[0x93] = 0;
        *(float *)(bytes + 0xA8) = 0.0f;
        ++bytes[0x92];
    } else {
        fn_800EA3D0((float *)(bytes + 0x7C4), direction);
        fn_801C8CA8(direction, direction, *(float *)(bytes + 0x9D4));
        fn_801C8C60((float *)(*(unsigned char **)(bytes + 0x1068) + 0x60), direction, (float *)(bytes + 0x60));
        *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) -= 3.0f;
    }
}

void fn_800A8F74(void *actor)
{
    typedef struct { float x, y, z; } Position;
    typedef struct { unsigned char pad[0x60]; Position position; } ReferenceActor;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float lbl_802C62E0[];
    extern void fn_80032FC0(float *, float *, float *);
    extern float fn_801C8D08(float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_800AA2FC(void *, int, int);
    extern int fn_800A9F7C(void *);
    extern void *fn_800AA1F0(void *, int, int, int, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8019D630(void);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float angle;
    float direction[3];
    float matrix[12];

    *(Position *)(bytes + 0x7AC) = ((ReferenceActor *)lbl_802C6280)->position;
    fn_801C8C60((float *)&((ReferenceActor *)lbl_802C6280)->position, (float *)(bytes + 0x7B8), (float *)(bytes + 0x60));
    switch (bytes[0x93]) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
    default:
        angle = -1.5707964f;
        if (*(float *)(bytes + 0xA8) > 60.0f) {
            *(float *)(bytes + 0xA8) = 0.0f;
            ++bytes[0x93];
        }
        break;
    case 0:
        *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) += 3.0f;
        if (*(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) > 255.0f) {
            if (bytes[0x830] != 0xFF)
                *(unsigned int *)(bytes + 0x7A8) &= ~0x10U;
            *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) = 255.0f;
            *(unsigned int *)(*(unsigned char **)(bytes + 0xFE0) + 0x10C) = 0;
        }
        angle = -1.0471976f;
        fn_80032FC0((float *)(bytes + 0x7AC), (float *)(bytes + 0x60), direction);
        if (fn_801C8D08(direction) < 200.0f) {
            *(float *)(bytes + 0xA8) = 0.0f;
            ++bytes[0x93];
        }
        break;
    case 2:
        angle = -1.3962634f;
        fn_80032FC0((float *)(bytes + 0x7AC), (float *)(bytes + 0x60), direction);
        if (fn_801C8D08(direction) < 200.0f) {
            *(float *)(bytes + 0xA8) = 0.0f;
            ++bytes[0x93];
        }
        break;
    case 6:
        angle = -1.3962634f;
        fn_80032FC0((float *)(bytes + 0x7AC), (float *)(bytes + 0x60), direction);
        if (fn_801C8D08(direction) < 400.0f) {
            *(float *)(bytes + 0xA8) = 0.0f;
            if (fn_8019D630() & 1U)
                bytes[0x93] = 9;
            else
                ++bytes[0x93];
        }
        break;
    case 4:
    case 8:
        angle = -1.7453293f;
        fn_80032FC0((float *)(bytes + 0x7AC), (float *)(bytes + 0x60), direction);
        if (fn_801C8D08(direction) > 450.0f) {
            *(float *)(bytes + 0xA8) = 0.0f;
            if (fn_8019D630() & 1U)
                bytes[0x93] = 9;
            else
                ++bytes[0x93];
        }
        break;
    case 10:
        fn_800AA2FC(actor, 1, 1);
        angle = -1.5707964f;
        if (*(float *)(bytes + 0xA8) > 210.0f) {
            if (*(float *)(bytes + 0x64) > 50.0f) {
                *(float *)(bytes + 0xA8) = 0.0f;
                ++bytes[0x93];
            } else {
                fn_800FE8C0(actor, 5, 0);
                return;
            }
        }
        break;
    case 11:
        *(unsigned int *)(*(unsigned char **)(bytes + 0x1068) + 0xA1C) |= 4U;
        fn_800AA2FC(actor, 0, 1);
        fn_800AA1F0(actor, 3, fn_800A9F7C(actor), 0, *(void **)(bytes + 0x84), 0);
        fn_80032FC0((float *)&((ReferenceActor *)lbl_802C6280)->position, (float *)(bytes + 0x60), direction);
        fn_800EA3D0(direction, direction);
        fn_801C8CA8(direction, (float *)(bytes + 0x7AC), 20.0f);
        *(float *)(bytes + 0xA4) = 0.0f;
        fn_80129E1C(actor, 0x2E, 1);
        ++bytes[0x92];
        bytes[0x93] = 0;
        return;
    }
    fn_80032FC0(lbl_802C62E0, (float *)(bytes + 0x60), direction);
    fn_801C85D8(matrix, 'x', angle);
    fn_801C8A50(matrix, direction, direction);
    fn_800EA3D0(direction, direction);
    fn_801C8CA8(direction, direction, step * 12.0f);
    if (bytes[0x93] <= 9) {
        fn_801C8C60((float *)(bytes + 0x60), direction, (float *)(bytes + 0x60));
        fn_801C8C84((float *)(bytes + 0x60), lbl_802C62E0, (float *)(bytes + 0x7B8));
    }
}

void fn_800A9390(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_802C62E0[];
    extern float fn_80032DE0(void *);
    extern void fn_80032FC0(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *bytes = actor;
    float direction[3];

    fn_801C8CA8((float *)(bytes + 0x7AC), direction, *(float *)(lbl_803381B0 + 0x52484));
    fn_801C8C60((float *)(bytes + 0x60), direction, (float *)(bytes + 0x60));
    if (bytes[0x91] >= 2 && bytes[0x91] <= 5) {
        if ((fn_80032DE0(actor) < 0.0f ? -fn_80032DE0(actor) : fn_80032DE0(actor)) > 300.0f) {
            fn_80032FC0(lbl_802C62E0, (float *)(bytes + 0x60), direction);
            fn_800EA3D0(direction, direction);
            fn_801C8CA8(direction, (float *)(bytes + 0x7AC), 20.0f);
        } else if (bytes[0x95] == 9) {
            bytes[0x95] = 10;
        } else {
            bytes[0x91] = 0;
        }
    } else if (bytes[0x95] == 9) {
        if ((fn_80032DE0(actor) < 0.0f ? -fn_80032DE0(actor) : fn_80032DE0(actor)) > 800.0f) {
            fn_80032FC0(lbl_802C62E0, (float *)(bytes + 0x60), direction);
            fn_800EA3D0(direction, direction);
            fn_801C8CA8(direction, (float *)(bytes + 0x7AC), 20.0f);
        } else {
            bytes[0x95] = 10;
        }
    }
    if (*(float *)(bytes + 0xA4) > 360.0f || *(float *)(bytes + 0x64) > 1500.0f || *(float *)(bytes + 0x64) < -200.0f) {
        *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
        *(unsigned int *)(bytes + 0x8C) &= ~0x1000U;
        *(unsigned int *)(*(unsigned char **)(bytes + 0xFE0) + 0x10C) = 0x01040100U;
        bytes[0x93] = 0;
        *(float *)(bytes + 0xA4) = 0.0f;
        ++bytes[0x92];
    }
}

void fn_800A9568(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern const Position lbl_801FF1E4;
    extern float fn_8019D6A4(void);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_800C513C(int, int, void *);
    extern int fn_80129E1C(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *effect;
    Position position;
    *(unsigned int *)(bytes + 0x8C) &= ~0x8000U;
    if (bytes[0x830] != 0xFF)
        *(unsigned int *)(bytes + 0x7A8) &= ~0x10U;
    *(unsigned int *)(*(unsigned char **)(bytes + 0xFE0) + 0x10C) = 0;
    *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) = 255.0f;
    *(float *)(bytes + 0x268) = 0.0f;
    *(float *)(bytes + 0x26C) = fn_8019D6A4() * 5.0f + 20.0f;
    *(float *)(bytes + 0x270) = 0.0f;
    position = lbl_801FF1E4;
    fn_801C8C60((float *)(bytes + 0x19C), (float *)&position, (float *)&position);
    effect = fn_800C513C(0x12E, 1, &position);
    if (effect != 0) {
        *(unsigned int *)(effect + 0x10C) = 0x01040100U;
        *(float *)(effect + 0xC4) = 0.9f;
        *(float *)(effect + 0x98) = 3.0f;
        *(float *)(effect + 0x238) = 10.0f;
    }
    fn_80129E1C(actor, 0xB, 1);
    ++bytes[0x92];
    bytes[0x93] = 0;
}

void fn_800A96A0(void *actor)
{
    extern float lbl_802C62E0[];
    extern int fn_800A9F7C(void *);
    extern void *fn_800AA1F0(void *, int, int, int, void *, int);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_80032FC0(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    unsigned char *bytes = actor;
    float direction[3];
    int effect_id;

    *(float *)(bytes + 0xA4) = 0.0f;
    *(float *)(bytes + 0xA8) = 0.0f;
    effect_id = fn_800A9F7C(actor);
    fn_800AA1F0(actor, 3, effect_id, 0, *(void **)(bytes + 0x84), 0);
    fn_80129E1C(actor, (unsigned char)(fn_8019D630() % 7U), 1);
    fn_80032FC0(lbl_802C62E0, (float *)(bytes + 0x60), direction);
    fn_800EA3D0(direction, direction);
    fn_801C8CA8(direction, (float *)(bytes + 0x7AC), 20.0f);
    fn_80129E1C(actor, 0x2E, 1);
    *(unsigned int *)(bytes + 0x8C) &= ~0x8000U;
    ++bytes[0x92];
    bytes[0x93] = 0;
}

void fn_800A979C(void *actor)
{
    extern float lbl_802C62E0[];
    extern void fn_800AA2FC(void *, int, int);
    extern int fn_800A9F7C(void *);
    extern void *fn_800AA1F0(void *, int, int, int, void *, int);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_80032FC0(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *bytes = actor;
    float direction[3];
    int effect_id;

    fn_800AA2FC(actor, 0, 1);
    fn_801C8C60((float *)(bytes + 0x60), (float *)(bytes + 0x268), (float *)(bytes + 0x60));
    *(float *)(bytes + 0x26C) -= 0.3f;
    if (*(float *)(bytes + 0x26C) <= 0.0f) {
        *(float *)(bytes + 0xA4) = 0.0f;
        *(float *)(bytes + 0xA8) = 0.0f;
        effect_id = fn_800A9F7C(actor);
        fn_800AA1F0(actor, 3, effect_id, 0, *(void **)(bytes + 0x84), 0);
        fn_80129E1C(actor, (unsigned char)(fn_8019D630() % 7U), 1);
        fn_80032FC0(lbl_802C62E0, (float *)(bytes + 0x60), direction);
        fn_800EA3D0(direction, direction);
        fn_801C8CA8(direction, (float *)(bytes + 0x7AC), 20.0f);
        fn_80129E1C(actor, 0x2E, 1);
        *(unsigned int *)(bytes + 0x8C) &= ~0x8000U;
        ++bytes[0x92];
        bytes[0x93] = 0;
    }
}

void fn_800A98DC(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 5, 0);
}

void fn_800A9904(void *actor)
{
    typedef struct { unsigned int words[14]; } EffectRecord;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8021DF60[];
    extern float lbl_802C62E0[];
    extern int fn_800A9F7C(void *);
    extern void *fn_800AA1F0(void *, int, int, int, void *, int);
    extern void fn_800AA2FC(void *, int, int);
    extern void *fn_800A2080(void *, void *);
    extern int fn_80129D10(int, int);
    extern int fn_800A9BA0(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *bytes = actor;
    EffectRecord record;

    *(float *)(bytes + 0xA4) += *(float *)(lbl_803381B0 + 0x52484);
    switch (bytes[0x92]) {
    case 0:
        if (*(unsigned short *)(*(unsigned char **)(bytes + 0xFE0) + 0x222) == 0x2C8) {
            int id = fn_800A9F7C(actor);
            fn_800AA1F0(actor, 3, id, 0, *(void **)(bytes + 0x84), 0);
        }
        *(float *)(bytes + 0xA4) = 0.0f;
        ++bytes[0x92];
        /* fall through */
    case 1:
        fn_800AA2FC(actor, 1, 0);
        if (*(float *)(bytes + 0xA4) > 20.0f)
            ++bytes[0x92];
        fn_801C8C60(lbl_802C62E0, (float *)(bytes + 0x7AC), (float *)(bytes + 0x60));
        break;
    case 2:
        (*(unsigned char **)(bytes + 0xFE0))[0x10B] = 0x10;
        fn_800A2080(actor, 0);
        fn_80129D10(0, 0x70);
        {
            EffectRecord *table = (EffectRecord *)lbl_8021DF60;
            record = table[6];
        }
        if (fn_800A9BA0(actor) == 0)
            record.words[13] = 0x44;
        fn_800DD9A0(actor, &record);
        *(short *)(bytes + 0x9B6) &= ~2;
        fn_801C8C60(lbl_802C62E0, (float *)(bytes + 0x7AC), (float *)(bytes + 0x60));
        *(float *)(bytes + 0xA4) = 0.0f;
        ++bytes[0x92];
        /* fall through */
    case 3:
        if (*(float *)(bytes + 0xA4) > 10.0f) {
            if (fn_800A9BA0(actor) == 0) {
                unsigned char *context = lbl_803381B0;
                *(float *)(context + 0x1BC8) = 0.0f;
                *(float *)(context + 0x1BBC) = 0.0f;
                *(unsigned int *)(context + 0xA78) &= ~0x800000U;
            }
            *(unsigned int *)(*(unsigned char **)(bytes + 0xFE0) + 0x10C) = 0x01040100U;
            *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) = 200.0f;
            ++bytes[0x92];
        }
        break;
    case 4:
        if (*(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) > 10.0f)
            *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) -= 10.0f;
        else
            *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
        break;
    }
}

int fn_800A9BA0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *entry = *(unsigned char **)(lbl_803381B0 + 0xC78);
    int count = 0;
    while (entry != 0) {
        if (entry != actor && entry[0x94] == 0xA4 &&
            (*(unsigned int *)(entry + 0x8C) & 1) &&
            (*(unsigned short *)(entry + 0x9B6) & 2)) {
            ++count;
        }
        entry = *(unsigned char **)(entry + 0x784);
    }
    return count;
}

void fn_800A9BF8(void *actor)
{
    extern void (*lbl_8021DEE4[])(void *);
    lbl_8021DEE4[((unsigned char *)actor)[0x91]](actor);
}

void fn_800A9C30(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    extern float fn_8019D704(void);
    unsigned char *bytes = actor;
    *(float *)(bytes + 0xB0) -= *(float *)(lbl_803381B0 + 0x52484);
    switch (bytes[0x92]) {
    case 0:
        bytes[0x830] = 0;
        if (++*(short *)(bytes + 0xFB4) > 9) {
            *(short *)(bytes + 0xFB4) = 0;
            fn_800FE8C0(actor, bytes[0xFA8], bytes[0xFA9]);
            return;
        }
        *(float *)(bytes + 0xB0) = 30.0f;
        ++bytes[0x92];
    case 1:
        if (*(float *)(bytes + 0xB0) < 0.0f) {
            bytes[0x830] = 0;
            if (*(short *)(bytes + 0xFAC) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                fn_800FE8C0(actor, bytes[0xFA8], bytes[0xFA9]);
        }
        break;
    }
    *(float *)(bytes + 0x68) += fn_8019D704() * 50.0f;
}

void fn_800A9D38(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800A1C74(void *, int, int);
    extern void fn_800A0DB0(void *, int, int, float);
    extern void fn_800F947C(int, void *, unsigned char);
    extern void *fn_800A1FE0(void *, void *);
    extern void *fn_800A2080(void *, void *);
    extern int fn_800A1DF8(void *, void *, int);
    extern int fn_80129D10(int, int);
    extern void fn_8019CAC0(void *);
    unsigned char *bytes = actor;
    unsigned char *effect = 0;
    float position[3];
    switch (bytes[0x91]) {
    case 0:
        bytes[0x796] = 0;
        *(short *)(bytes + 0x9B6) &= ~6;
        if (fn_800A1C74(actor, 0xA4, 1)) {
            position[0] = *(float *)(bytes + 0x60);
            position[1] = *(float *)(bytes + 0x64) + 200.0f;
            position[2] = *(float *)(bytes + 0x68);
            fn_800A0DB0(position, 100, 1, 3.1415927f);
        } else {
            fn_800F947C(0, bytes + 0x60, bytes[0x831]);
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U) {
            effect = fn_800A1FE0(actor, 0);
            fn_80129D10(0, 0xB3);
            *(void **)(bytes + 0xFE4) = effect;
            ++bytes[0x91];
        } else {
            effect = fn_800A2080(actor, 0);
            fn_80129D10(0, 0x70);
            *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
        }
        if (effect)
            *(float *)(effect + 0x44) += 64.0f;
        else
            *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
        if (*(void **)(bytes + 0xFE0)) {
            fn_8019CAC0(*(void **)(bytes + 0xFE0));
            *(void **)(bytes + 0xFE0) = 0;
        }
        break;
    case 1:
        if (fn_800A1DF8(actor, *(void **)(bytes + 0xFE4), 1)) {
            *(void **)(bytes + 0xFE4) = 0;
            *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
        }
        break;
    }
}

void fn_800A9ECC(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800A9EF4(void *actor)
{
    extern void fn_8019CAC0(void *effect);
    unsigned char *bytes = actor;
    *(unsigned int *)(bytes + 0x7A8) |= 0x10U;
    *(unsigned int *)(*(unsigned char **)(bytes + 0xFE0) + 0x10C) = 0x01040100U;
    *(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xC4) = 0.9f;
    if (*(float *)(*(unsigned char **)(bytes + 0xFE0) + 0xB4) < 10.0f) {
        fn_8019CAC0(*(void **)(bytes + 0xFE0));
        *(void **)(bytes + 0xFE0) = 0;
        *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
    }
}

void fn_800A9F78(void *actor) {
}

int fn_800A9F7C(void *actor)
{
    typedef struct Position {
        float x, y, z;
    } Position;
    extern unsigned char lbl_802C6280[];
    extern int lbl_8021DF00[];
    extern float fn_8003307C(void *, void *);
    extern int fn_8019D630(void);
    typedef struct ReferenceActor {
        unsigned char pad[0x60];
        Position position;
    } ReferenceActor;
    Position position = ((ReferenceActor *)lbl_802C6280)->position;
    float angle;

    position.y += 80.0f;
    angle = fn_8003307C(&position, (unsigned char *)actor + 0x60);

    if (angle < -2.8797932f)
        goto fallback;
    else if (angle < -2.3561945f)
        return lbl_8021DF00[(fn_8019D630() & 1U) + 2];
    else if (angle < -1.8325957f)
        return lbl_8021DF00[(fn_8019D630() & 1U) + 4];
    else if (angle < -1.3089969f)
        return lbl_8021DF00[(fn_8019D630() & 1U) + 6];
    else if (angle < -0.7853982f)
        return lbl_8021DF00[(fn_8019D630() & 1U) + 8];
    else if (angle < -0.2617994f)
        return lbl_8021DF00[(fn_8019D630() & 1U) + 10];
    else if (angle < 0.2617994f)
        return lbl_8021DF00[(fn_8019D630() & 1U) + 12];
    else if (angle < 0.7853982f)
        return lbl_8021DF00[(fn_8019D630() & 1U) + 14];
    else if (angle < 1.3089969f)
        return lbl_8021DF00[(fn_8019D630() & 1U) + 16];
    else if (angle < 1.8325957f)
        return lbl_8021DF00[(fn_8019D630() & 1U) + 18];
    else if (angle < 2.3561945f)
        return lbl_8021DF00[(fn_8019D630() & 1U) + 20];
    else if (angle < 3.054326f)
        return lbl_8021DF00[(fn_8019D630() & 1U) + 22];

fallback:
    return lbl_8021DF00[fn_8019D630() & 1U];
}

void *fn_800AA1F0(void *actor, int flags, int id, int mode, void *model, int joint)
{
    typedef struct { float x, y, z; } Position;
    extern void fn_8019CAC0(void *);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *bytes = actor;
    unsigned char *effect = *(unsigned char **)(bytes + 0xFE0);
    int effect_id = id & 0x7FFFFFFF;
    Position position;
    if (effect != 0) {
        position = *(Position *)(effect + 0x40);
        fn_8019CAC0(effect);
        *(void **)(bytes + 0xFE0) = 0;
    }
    effect = fn_800C503C(effect_id, mode, model, joint);
    if (effect != 0) {
        *(unsigned int *)(effect + 0xD0) |= 0x4000U;
        *(float *)(effect + 0x98) = 0.5f;
        *(short *)(effect + 0xD4) = 1;
        *(float *)(effect + 0x238) = 20.0f;
        *(unsigned int *)(effect + 0x10C) = 0;
        *(void **)(bytes + 0xFE0) = effect;
        effect[0x10B] = 0;
        if (flags & 2) {
            *(Position *)(effect + 0x40) = position;
            if (id < 0)
                *(unsigned int *)(effect + 0xD0) |= 4U;
        }
    }
    return effect;
}

void fn_800AA2FC(void *actor, int mode, int animate)
{
    extern unsigned char *lbl_803381B0;
    extern float func_801B5C1C(float);
    unsigned char *bytes = actor;
    unsigned char *effect = *(unsigned char **)(bytes + 0xFE0);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    if (mode == 0) {
        if (*(float *)(effect + 0xA8) < 255.0f) {
            *(float *)(effect + 0xA8) += 3.0f;
            if (*(float *)(effect + 0xA8) > 255.0f)
                *(float *)(effect + 0xA8) = 255.0f;
        }
        if (*(float *)(effect + 0xAC) < 255.0f) {
            *(float *)(effect + 0xAC) += 3.0f;
            if (*(float *)(effect + 0xAC) > 255.0f)
                *(float *)(effect + 0xAC) = 255.0f;
        }
        if (*(float *)(effect + 0xB0) < 255.0f) {
            *(float *)(effect + 0xB0) += 3.0f;
            if (*(float *)(effect + 0xB0) > 255.0f)
                *(float *)(effect + 0xB0) = 255.0f;
        }
    } else if (mode == 1) {
        if (*(float *)(effect + 0xAC) > 60.0f) {
            *(float *)(effect + 0xAC) -= 3.0f;
            if (*(float *)(effect + 0xAC) < 60.0f)
                *(float *)(effect + 0xAC) = 60.0f;
        }
        if (*(float *)(effect + 0xB0) > 60.0f) {
            *(float *)(effect + 0xB0) -= 3.0f;
            if (*(float *)(effect + 0xB0) < 60.0f)
                *(float *)(effect + 0xB0) = 60.0f;
        }
    } else if (mode == 2) {
        if (*(float *)(effect + 0xA8) > 60.0f) {
            *(float *)(effect + 0xA8) -= 3.0f;
            if (*(float *)(effect + 0xA8) < 60.0f)
                *(float *)(effect + 0xA8) = 60.0f;
        }
        if (*(float *)(effect + 0xB0) > 60.0f) {
            *(float *)(effect + 0xB0) -= 3.0f;
            if (*(float *)(effect + 0xB0) < 60.0f)
                *(float *)(effect + 0xB0) = 60.0f;
        }
    } else if (mode == 3) {
        if (*(float *)(effect + 0xA8) > 60.0f) {
            *(float *)(effect + 0xA8) -= 3.0f;
            if (*(float *)(effect + 0xA8) < 60.0f)
                *(float *)(effect + 0xA8) = 60.0f;
        }
        if (*(float *)(effect + 0xAC) > 60.0f) {
            *(float *)(effect + 0xAC) -= 3.0f;
            if (*(float *)(effect + 0xAC) < 60.0f)
                *(float *)(effect + 0xAC) = 60.0f;
        }
    }
    if (animate != 0) {
        *(float *)(bytes + 0xAC) += step * 0.6f;
        while (*(float *)(bytes + 0xAC) >= 3.1415927f)
            *(float *)(bytes + 0xAC) -= 6.2831855f;
        while (*(float *)(bytes + 0xAC) <= -3.1415927f)
            *(float *)(bytes + 0xAC) += 6.2831855f;
        *(float *)(effect + 0x98) = func_801B5C1C(*(float *)(bytes + 0xAC)) * 0.15f * step + 0.5f;
    }
}

void *fn_800AA590(void *actor, int id)
{
    extern void *fn_800C513C(int, int, void *);
    extern float fn_80032E28(void *);
    unsigned char *bytes = actor;
    unsigned char *effect = fn_800C513C(id, 0, bytes + 0x19C);
    if (effect != 0) {
        *(unsigned int *)(effect + 0xD0) |= 0x4000U;
        *(unsigned int *)(effect + 0xD0) &= ~0x2000U;
        *(float *)(effect + 0x98) = 0.5f;
        *(unsigned int *)(effect + 0x10C) = 0x01040100U;
        *(float *)(effect + 0xB4) = 255.0f;
        *(float *)(effect + 0xC4) = 0.7f;
        *(float *)(effect + 0x40) += 0.0f;
        *(float *)(effect + 0x44) += 64.0f;
        *(float *)(effect + 0x48) += 0.0f;
        if (fn_80032E28(actor) > 1.5707963705062866f)
            *(unsigned int *)(effect + 0xD0) |= 4U;
    }
    return effect;
}
