#include "include_asm.h"

void fn_8004147C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F97A0[], lbl_801F97A4[], lbl_801F97A8[];
    extern const float lbl_801F97AC[], lbl_801F97B0[];
    extern void (*lbl_80216B40[])(unsigned char *);
    extern unsigned char lbl_80216BC8[], lbl_80216B90[];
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
        actor[0x15B] = 0;
    if (actor[0x15B] == 0) {
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2E0)) {
            *(float *)(actor + 0x260) = *(float *)(actor + 0x2E0);
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2E0);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000)) {
            *(float *)(actor + 0x7EC) -= step * lbl_801F97A0[0];
            if (*(unsigned int *)(actor + 0x174) & 0x200) {
                *(float *)(actor + 0x7EC) += step * lbl_801F97A4[0];
                if (*(float *)(actor + 0x7EC) < lbl_801F97A8[0])
                    *(float *)(actor + 0x7EC) = lbl_801F97A8[0];
            } else {
                if (*(float *)(actor + 0x7EC) < lbl_801F97AC[0])
                    *(float *)(actor + 0x7EC) = lbl_801F97AC[0];
            }
            *(float *)(actor + 0x64) += *(float *)(actor + 0x7EC) * step;
        }
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4)) {
            *(float *)(actor + 0x260) = *(float *)(actor + 0x2D4);
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2D4);
            *(unsigned int *)(actor + 0x7E8) = 0;
            *(float *)(actor + 0x7EC) = lbl_801F97B0[0];
            *(float *)(actor + 0x7F0) = lbl_801F97B0[0];
            actor[0x7E7] = 0;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000))
            lbl_80216B40[actor[0x90]](actor);
        else
            actor[0x830] = 0;
        if (!(*(unsigned int *)(actor + 0x790) & 0x10) &&
            (*(unsigned int *)(actor + 0x7A8) & 1))
            *(float *)(actor + 0x60) = lbl_801F97B0[0];
    } else if (actor[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(actor + 0x7A8) < 0) {
        if (*(void **)(actor + 0xFEC)) {
            if (fn_800C3358(*(void **)(actor + 0xFEC), 0x823D))
                fn_8019CAC0(*(void **)(actor + 0xFEC));
            *(void **)(actor + 0xFEC) = 0;
        }
        if (*(void **)(actor + 0xFF0)) {
            if (fn_800C3358(*(void **)(actor + 0xFF0), 0x823D))
                fn_8019CAC0(*(void **)(actor + 0xFF0));
            *(void **)(actor + 0xFF0) = 0;
        }
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(actor + 0x7A8) & 0x10)) {
            fn_800DD9A0(actor, lbl_80216BC8);
            fn_800DD9A0(actor, lbl_80216B90);
        }
        fn_800DD4C4(actor);
        fn_800A0A24(actor, 2);
    }
}

void fn_800416D0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F97B4[], lbl_801F97C0[];
    extern const double lbl_801F97B8[];
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A270C(void *, int);
    extern void fn_8019CAC0(void *);
    unsigned char *work = actor + 0x5e8;
    unsigned char *player = lbl_802C6280;
    unsigned char *hit;
    float distance;
    int flag;
    unsigned int mask;

    if (actor[0x90] == 3) return;
    if (*(short *)(actor + 0x1050) > 0) {
        if (*(short *)(work + 0x102) == 0) goto no_hit;
        hit = *(unsigned char **)(work + 0xc0);
        if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000U) &&
            lbl_803381B0[0x52453]) {
            if (lbl_803381B0[0x5245a] ||
                (*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x02070000U) {
                if (*(unsigned int *)(hit + 0x38) & 0x40)
                    fn_800FE8C0(actor, 2, 6);
                else if (*(unsigned int *)(hit + 0x38) & 0x10)
                    fn_800FE8C0(actor, 2, 5);
                else
                    fn_800FE8C0(actor, 2, 4);
                if (actor[0x7e7]) fn_800A270C(actor, 50);
                else fn_800A270C(actor, 100);
            } else {
                fn_800FE8C0(actor, 2, 7);
            }
        } else if (*(unsigned int *)(hit + 0x38) & 0x400) {
            fn_800FE8C0(actor, 2, 7);
            return;
        }
        if (actor[0x1041] != 1) {
            fn_800FE8C0(actor, 2, 2);
            if (actor[0x830] != 255) {
                if (actor[0x7e7]) fn_800A270C(actor, 50);
                else fn_800A270C(actor, 100);
            }
        }
        return;
    }
    if (*(short *)(work + 0x102) == 0) {
no_hit:
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x01000000U) {
            if (actor[0x90] == 2) return;
            if ((*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x01060000U ||
                (*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x01070000U ||
                (*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x01020000U ||
                (*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x01030000U) return;
            if (*(float *)(actor + 0x7dc) > lbl_801F97B4[0]) return;
            distance = *(float *)(actor + 0x68) - *(float *)(player + 0x68);
            if (distance < lbl_801F97B4[0]) distance = -distance;
            if (distance < lbl_801F97B8[0])
                fn_800FE8C0(actor, 2, 8);
            return;
        }
        if (actor[0x90] == 2 && (unsigned int)(actor[0x91] - 3) <= 3)
            goto check_hit;
        return;
    }
    hit = *(unsigned char **)(work + 0x80);
    flag = hit[0x3e];
    if (flag != 1) flag = 0;
    actor[0x105a] = flag;
    hit = *(unsigned char **)(work + 0xc0);
    {
        unsigned char *context = lbl_803381B0;

        if (!context[0x5245a]) {
            if ((*(unsigned int *)(hit + 0x38) & 0x10000000U) ||
                (mask = (*(unsigned int *)(hit + 0x5c) & 8))) {
                fn_800FE8C0(actor, 2, 2);
            } else if ((mask = (*(unsigned int *)(context + 0xaa4) & 0x40000000U)) ||
                       (*(unsigned int *)(hit + 0x38) & 0x800) ||
                       (mask = *(short *)(actor + 0xa0))) {
                /* Keep the context pointer live through the mask decision. */
                asm("" : : "r"(context));
                fn_800A270C(actor, 100);
                goto select_state;
            } else {
                fn_800FE8C0(actor, 2, 2);
            }
        }
    }
    if (actor[0x830] != 255) {
        if (actor[0x7e7]) fn_800A270C(actor, 50);
        else fn_800A270C(actor, 100);
    }
    if ((*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x02060000U ||
        (*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x02050000U ||
        (*(unsigned int *)(actor + 0x90) & 0xffff0000U) == 0x02040000U)
        goto clear_state;
    if (*(short *)(actor + 0xfac) <= 0 &&
        !(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000U)) {
        fn_800FE8C0(actor, 3, 0);
        return;
    }
    if (*(unsigned int *)(hit + 0x38) & 0x100000U) return;
    if (*(unsigned int *)(hit + 0x38) & 0x400) goto select_state;
    if (actor[0x90] != 2 || (unsigned int)(actor[0x91] - 3) > 3) return;
check_hit:
    hit = *(unsigned char **)(work + 0xc0);
    if (hit && (*(unsigned int *)(hit + 0x38) & 0x400)) {
select_state:
        if (actor[0x1041] == 1) fn_800FE8C0(actor, 2, 1);
        else fn_800FE8C0(actor, 2, 0);
        return;
    }
clear_state:
    actor[0x9a] = 0;
    *(unsigned int *)(actor + 0x7a8) |= 1;
    *(float *)(actor + 0x7c4) = lbl_801F97C0[0];
    *(float *)(actor + 0xb0) = lbl_801F97B4[0];
    if (actor[0x95] <= 1) {
        if (*(void **)(actor + 0xfec)) {
            fn_8019CAC0(*(void **)(actor + 0xfec));
            *(void **)(actor + 0xfec) = 0;
        }
        if (*(void **)(actor + 0xff0)) {
            fn_8019CAC0(*(void **)(actor + 0xff0));
            *(void **)(actor + 0xff0) = 0;
        }
    }
}

void fn_80041B48(unsigned char *actor)
{
    extern const float lbl_801F97C4[], lbl_801F97C8[], lbl_801F97CC[], lbl_801F97D0[];
    extern const float lbl_801F97D4[], lbl_801F97D8[], lbl_801F97DC[], lbl_801F97E0[];
    extern unsigned char lbl_80216C00[], lbl_80216C38[];
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_8019D630(void);
    extern void fn_801A8D30(void *, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_80018CE0(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800A0740(void *, int);
    unsigned char *child;

    *(unsigned int *)(actor + 0x8C) |= 0x1000000;
    *(int *)(actor + 0xA48) = 2;
    *(float *)(actor + 0xA18) = lbl_801F97C4[0];
    *(float *)(actor + 0xA1C) = lbl_801F97C8[0];
    *(float *)(actor + 0xA20) = lbl_801F97CC[0];
    *(int *)(actor + 0xA8C) = 2;
    *(float *)(actor + 0xA5C) = lbl_801F97C4[0];
    *(float *)(actor + 0xA60) = lbl_801F97C8[0];
    *(float *)(actor + 0xA64) = lbl_801F97C4[0];
    *(int *)(actor + 0xAD0) = 3;
    *(float *)(actor + 0xAA0) = lbl_801F97C4[0];
    *(float *)(actor + 0xAA4) = lbl_801F97D0[0];
    *(float *)(actor + 0xAA8) = lbl_801F97CC[0];
    *(int *)(actor + 0xB14) = 2;
    *(float *)(actor + 0xAE4) = lbl_801F97C4[0];
    *(float *)(actor + 0xAE8) = lbl_801F97C4[0];
    *(float *)(actor + 0xAEC) = lbl_801F97D4[0];
    *(float *)(actor + 0x2E8) = lbl_801F97D8[0];
    fn_800DD9A0(actor, lbl_80216C00);
    fn_800DD9A0(actor, lbl_80216C38);
    *(float *)(actor + 0x1048) = lbl_801F97D0[0];
    *(float *)(actor + 0x104C) = lbl_801F97DC[0];
    *(short *)(actor + 0x2CA) = 2;
    actor[0x7E7] = 1;
    actor[0x7D7] = (fn_8019D630() & 1) + 1;
    fn_801A8D30(actor, lbl_801F97E0[0]);
    *(unsigned int *)(actor + 0x17C) &= ~0x1000000U;
    *(unsigned int *)(actor + 0x17C) &= ~0x400000U;
    if (actor[0x95] <= 1) {
        *(unsigned short *)(actor + 0xFAC) = 800;
        *(unsigned short *)(actor + 0xFAC) += (fn_8019D630() & 1) * 100;
        *(unsigned short *)(actor + 0xFAC) += (fn_8019D630() & 1) * 100;
        actor[0x1265] = 1;
        *(short *)(actor + 0x832) = 30;
        *(unsigned int *)(actor + 0x17C) &= ~0x8000U;
    } else {
        *(unsigned short *)(actor + 0xFAC) = 600;
        *(unsigned short *)(actor + 0xFAC) += (fn_8019D630() & 1) * 100;
        *(unsigned short *)(actor + 0xFAC) += (fn_8019D630() & 1) * 100;
        actor[0x1265] = 1;
        *(short *)(actor + 0x832) = 20;
        child = fn_8009F3C4(-1, 0x122007, 0xE, 0, lbl_801F97C4[0], 255,
                           lbl_801F97C4[0], lbl_801F97C4[0], -50.0f, 0x202, actor[0x831], actor[0x794]);
        if (child)
            fn_800EA618(child + 0x250, actor, 1);
        child = fn_8009F3C4(-1, 0x122017, 0x52, 0, lbl_801F97C4[0], 255,
                           lbl_801F97C4[0], lbl_801F97C4[0], -50.0f, 0x202, actor[0x831], actor[0x794]);
        if (child) {
            fn_800EA618(child + 0x250, actor, 1);
            actor[0x277] = 100;
        }
        *(unsigned int *)(actor + 0x17C) &= ~0x10000000U;
    }
    fn_80018CE0(actor);
    fn_800E348C(actor, 0x58, 0, 0x80000401, 0);
    fn_800FE8C0(actor, 1, 1);
    fn_800A0740(actor, *(short *)(actor + 0xFAC));
}

extern unsigned char *lbl_803381B0;

extern int fn_800A214C(void *actor, int amount);

extern void fn_80044E8C(unsigned char *actor);

extern void fn_800A2260(unsigned char *actor);

extern const float lbl_801F97E8[];

extern const float lbl_801F97EC[];

extern void (*lbl_80216B5C[])(unsigned char *);

void fn_80041E0C(unsigned char *actor)
{
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if (fn_800A214C(actor, 20) <= 0)
        fn_80044E8C(actor);
    if (*(short *)(actor + 0x1050) > 0)
        fn_800A2260(actor);
    if (actor[0x95] > 1 && actor[0x91] <= 1 &&
        (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U))
        *(float *)(actor + 0x7EC) += step * lbl_801F97E8[0];
    else
        *(float *)(actor + 0x7EC) = step * lbl_801F97EC[0];
    lbl_80216B5C[actor[0x91]](actor);
}

void fn_80041EE0(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F97F0[], lbl_801F97F4[], lbl_801F97F8[], lbl_801F97FC[];
    extern const float lbl_801F9800[], lbl_801F9804[], lbl_801F9808[], lbl_801F980C[], lbl_801F9810[];
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float func_801B5D1C(float);
    extern void *fn_8019D610(void *, int);
    extern float fn_800E90A4(float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_8019D630(void);
    extern int fn_80045684(void *);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    unsigned char *joint;
    float position[3];

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
        *(float *)(actor + 0x70), step * lbl_801F97F0[0]);
    while (*(float *)(actor + 0x70) >= lbl_801F97F4[0])
        *(float *)(actor + 0x70) -= lbl_801F97F8[0];
    while (*(float *)(actor + 0x70) <= lbl_801F97FC[0])
        *(float *)(actor + 0x70) += lbl_801F97F8[0];
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x58, 0, 1, 3);
        *(float *)(actor + 0xA4) = lbl_801F9800[0];
        actor[0x7E7] = 1;
        *(float *)(actor + 0x7B0) = lbl_801F9800[0];
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x7B0) += step * lbl_801F9804[0];
        while (*(float *)(actor + 0x7B0) >= lbl_801F97F4[0])
            *(float *)(actor + 0x7B0) -= lbl_801F97F8[0];
        while (*(float *)(actor + 0x7B0) <= lbl_801F97FC[0])
            *(float *)(actor + 0x7B0) += lbl_801F97F8[0];
        *(float *)(actor + 0x64) += func_801B5D1C(*(float *)(actor + 0x7B0)) * lbl_801F9808[0];
        *(float *)(actor + 0xA4) += step;
        joint = fn_8019D610(*(void **)(player + 0x84), 1);
        position[0] = *(float *)(joint + 0x60) + *(float *)(player + 0x60);
        position[1] = *(float *)(joint + 0x64) + *(float *)(player + 0x64);
        position[2] = *(float *)(joint + 0x68) + *(float *)(player + 0x68);
        if (fn_800E90A4((float *)(actor + 0x60), position) <= lbl_801F980C[0]) {
            if (actor[0x1041] == 1) {
                if (actor[0x95] & 1)
                    fn_800FE8C0(actor, 1, 3);
                else
                    fn_800FE8C0(actor, 1, 2);
                actor[0x7D7] = (fn_8019D630() & 1) + 1;
            } else {
                fn_800FE8C0(actor, 1, 1);
            }
        }
        if (*(float *)(actor + 0xA4) > lbl_801F9810[0])
            fn_800FE8C0(actor, 1, 1);
        fn_80045684(actor);
        break;
    }
}

void fn_800421B0(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F9814[][2];
    extern const float lbl_801F9854[], lbl_801F9858[], lbl_801F985C[];
    extern const float lbl_801F9868[], lbl_801F986C[], lbl_801F9870[];
    extern const float lbl_801F9874[], lbl_801F9878[], lbl_801F987C[];
    extern const float lbl_801F9880[], lbl_801F9884[], lbl_801F9888[];
    extern const float lbl_801F988C[], lbl_801F9890[], lbl_801F9894[];
    extern const float lbl_801F9898[], lbl_801F989C[], lbl_801F98A0[];
    extern const float lbl_801F98A4[], lbl_801F98A8[], lbl_801F98AC[];
    extern int fn_8019D630(void);
    extern float fn_800E9124(float *, float *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_8019D610(void *, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80045684(void *);
    extern void fn_80045480(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern float fn_800E9358(void *, void *, float, float);
    extern float func_801B5D1C(float);
    extern void fn_800FE8C0(void *, int, int);
    struct Vector { float x, y, z; };
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    struct Vector position, movement;
    float matrix[12];
    struct Vector rotation;
    unsigned char *joint, *effect;
    int index;

    switch (actor[0x92]) {
    case 0:
        index = fn_8019D630() & 7;
        position.x = lbl_801F9854[0];
        position.y = *(float *)(player + 0x64) + lbl_801F9814[index][0];
        position.z = *(float *)(player + 0x68) + lbl_801F9814[index][1];
        *(float *)(actor + 0x7AC) = lbl_801F9854[0];
        *(float *)(actor + 0x7B0) = lbl_801F9854[0];
        *(float *)(actor + 0x7B4) = lbl_801F9858[0];
        *(float *)(actor + 0x7B8) = -fn_800E9124((float *)(actor + 0x60), (float *)&position);
        *(float *)(actor + 0x7BC) = lbl_801F9854[0];
        *(float *)(actor + 0x7C0) = lbl_801F9854[0];
        rotation = *(struct Vector *)(actor + 0x7B8);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(actor + 0x7AC), (float *)&movement);
        if (*(float *)(actor + 0x70) > lbl_801F985C[0]) {
            if (movement.z > lbl_801F9854[0])
                fn_800E348C(actor, 0x5A, 0, 1, 3);
            else
                fn_800E348C(actor, 0x59, 0, 1, 3);
        } else {
            if (movement.z < lbl_801F9854[0])
                fn_800E348C(actor, 0x5A, 0, 1, 3);
            else
                fn_800E348C(actor, 0x59, 0, 1, 3);
        }
        *(float *)(actor + 0xA4) = (float)(int)((*(unsigned short *)(actor + 0x98) & 7) * 10) + lbl_801F9868[0];
        *(float *)(actor + 0xAC) = lbl_801F986C[0];
        if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2EC) = lbl_801F9854[0];
        else
            *(float *)(actor + 0x2EC) = lbl_801F9870[0];
        if (actor[0x95] <= 1) {
            joint = fn_8019D610(*(void **)(actor + 0x84), 1);
            if (*(void **)(actor + 0xFEC) == 0) {
                effect = fn_800C503C(0x823D, 0, *(void **)(actor + 0x84), 1);
                *(void **)(actor + 0xFEC) = effect;
                if (effect) {
                    *(unsigned int *)(effect + 0xD0) |= 0x2000;
                    *(float *)(effect + 0x74) = *(float *)(actor + 0x6C) - *(float *)(joint + 0x6C) + lbl_801F985C[0];
                    *(float *)(effect + 0x78) = *(float *)(actor + 0x70) - *(float *)(joint + 0x70);
                    *(float *)(effect + 0x7C) = *(float *)(actor + 0x74) - *(float *)(joint + 0x74);
                    while (*(float *)(effect + 0x74) >= lbl_801F9870[0])
                        *(float *)(effect + 0x74) -= lbl_801F9874[0];
                    while (*(float *)(effect + 0x74) <= lbl_801F9878[0])
                        *(float *)(effect + 0x74) += lbl_801F9874[0];
                    while (*(float *)(effect + 0x78) >= lbl_801F9870[0])
                        *(float *)(effect + 0x78) -= lbl_801F9874[0];
                    while (*(float *)(effect + 0x78) <= lbl_801F9878[0])
                        *(float *)(effect + 0x78) += lbl_801F9874[0];
                    while (*(float *)(effect + 0x7C) >= lbl_801F9870[0])
                        *(float *)(effect + 0x7C) -= lbl_801F9874[0];
                    while (*(float *)(effect + 0x7C) <= lbl_801F9878[0])
                        *(float *)(effect + 0x7C) += lbl_801F9874[0];
                    *(short *)(effect + 0xD4) = -1;
                    *(float *)(effect + 0x40) += lbl_801F987C[0];
                    *(float *)(effect + 0x44) += lbl_801F9880[0];
                    *(float *)(effect + 0x48) += lbl_801F9884[0];
                }
            }
            if (*(void **)(actor + 0xFF0) == 0) {
                effect = fn_800C503C(0x823D, 0, *(void **)(actor + 0x84), 1);
                *(void **)(actor + 0xFF0) = effect;
                if (effect) {
                    *(unsigned int *)(effect + 0xD0) |= 0x2000;
                    *(float *)(effect + 0x74) = *(float *)(actor + 0x6C) - *(float *)(joint + 0x6C) + lbl_801F985C[0];
                    *(float *)(effect + 0x78) = *(float *)(actor + 0x70) - *(float *)(joint + 0x70);
                    *(float *)(effect + 0x7C) = *(float *)(actor + 0x74) - *(float *)(joint + 0x74);
                    while (*(float *)(effect + 0x74) >= lbl_801F9870[0])
                        *(float *)(effect + 0x74) -= lbl_801F9874[0];
                    while (*(float *)(effect + 0x74) <= lbl_801F9878[0])
                        *(float *)(effect + 0x74) += lbl_801F9874[0];
                    while (*(float *)(effect + 0x78) >= lbl_801F9870[0])
                        *(float *)(effect + 0x78) -= lbl_801F9874[0];
                    while (*(float *)(effect + 0x78) <= lbl_801F9878[0])
                        *(float *)(effect + 0x78) += lbl_801F9874[0];
                    while (*(float *)(effect + 0x7C) >= lbl_801F9870[0])
                        *(float *)(effect + 0x7C) -= lbl_801F9874[0];
                    while (*(float *)(effect + 0x7C) <= lbl_801F9878[0])
                        *(float *)(effect + 0x7C) += lbl_801F9874[0];
                    *(short *)(effect + 0xD4) = -1;
                    *(float *)(effect + 0x40) += lbl_801F9888[0];
                    *(float *)(effect + 0x44) += lbl_801F9880[0];
                    *(float *)(effect + 0x48) += lbl_801F9884[0];
                }
            }
            if (fn_8019D630() & 1)
                fn_80129E1C(actor, 0x29, 0);
            else
                fn_80129E1C(actor, 0x2A, 0);
        } else {
            if (fn_8019D630() & 1)
                fn_80129E1C(actor, 0x31, 0);
            else
                fn_80129E1C(actor, 0x32, 0);
        }
        actor[0x7E7] = 1;
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        if (fn_80045684(actor))
            break;
        fn_80045480(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * lbl_801F988C[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F9870[0])
            *(float *)(actor + 0x70) -= lbl_801F9874[0];
        while (*(float *)(actor + 0x70) <= lbl_801F9878[0])
            *(float *)(actor + 0x70) += lbl_801F9874[0];
        rotation = *(struct Vector *)(actor + 0x7B8);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(actor + 0x7AC), (float *)&movement);
        *(float *)(actor + 0x60) += movement.x * step;
        *(float *)(actor + 0x64) += movement.y * step;
        *(float *)(actor + 0x68) += movement.z * step;
        *(float *)(actor + 0x7B4) -= step * lbl_801F9890[0];
        if (*(float *)(actor + 0x7B4) < lbl_801F9854[0])
            *(float *)(actor + 0x7B4) = lbl_801F9854[0];
        {
            int distance = (int)(*(float *)(actor + 0x68) - *(float *)(player + 0x68));
            distance = __builtin_abs(distance);
            if ((float)distance >= lbl_801F9894[0]) {
                if (*(float *)(actor + 0x68) <= *(float *)(player + 0x68)) {
                    if (*(float *)(actor + 0x7B8) > -1.5707964f && *(float *)(actor + 0x7B8) < 1.5707964f
                        && *(float *)(actor + 0x70) <= 1.5707964f)
                        *(float *)(actor + 0x68) += step * lbl_801F9858[0];
                } else {
                    if ((*(float *)(actor + 0x7B8) < lbl_801F9898[0] || *(float *)(actor + 0x7B8) > lbl_801F985C[0])
                        && (*(float *)(actor + 0x7B8) >= lbl_801F985C[0] || *(float *)(actor + 0x7B8) <= lbl_801F9898[0])
                        && *(float *)(actor + 0x70) >= lbl_801F985C[0])
                        *(float *)(actor + 0x68) -= step * lbl_801F9858[0];
                }
            }
        }
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4)) {
            if (*(float *)(actor + 0x7B8) > lbl_801F9898[0] && *(float *)(actor + 0x7B8) < lbl_801F985C[0])
                *(float *)(actor + 0x7B8) -= lbl_801F985C[0];
            else
                *(float *)(actor + 0x7B8) += lbl_801F985C[0];
            while (*(float *)(actor + 0x7B8) >= lbl_801F9870[0])
                *(float *)(actor + 0x7B8) -= lbl_801F9874[0];
            while (*(float *)(actor + 0x7B8) <= lbl_801F9878[0])
                *(float *)(actor + 0x7B8) += lbl_801F9874[0];
        }
        *(float *)(actor + 0xA4) -= step;
        if (*(float *)(actor + 0xA4) <= lbl_801F9854[0] || *(float *)(actor + 0x7B4) <= lbl_801F9854[0])
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 0x58, 0, 1, 8);
        if (actor[0x95] <= 1)
            fn_80129E1C(actor, 0x2B, 0);
        *(float *)(actor + 0x7B0) += (float)(int)*(unsigned short *)(actor + 0x98) * lbl_801F989C[0];
        *(float *)(actor + 0xA4) = lbl_801F9854[0];
        actor[0x92]++;
    case 3:
        fn_800E36CC(actor);
        if (fn_80045684(actor))
            break;
        *(float *)(actor + 0x7B0) += step * lbl_801F98A0[0];
        while (*(float *)(actor + 0x7B0) >= lbl_801F9870[0])
            *(float *)(actor + 0x7B0) -= lbl_801F9874[0];
        while (*(float *)(actor + 0x7B0) <= lbl_801F9878[0])
            *(float *)(actor + 0x7B0) += lbl_801F9874[0];
        *(float *)(actor + 0x64) += func_801B5D1C(*(float *)(actor + 0x7B0)) * lbl_801F98A4[0];
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60, *(float *)(actor + 0x70), step * lbl_801F988C[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F9870[0])
            *(float *)(actor + 0x70) -= lbl_801F9874[0];
        while (*(float *)(actor + 0x70) <= lbl_801F9878[0])
            *(float *)(actor + 0x70) += lbl_801F9874[0];
        {
            if ((*(float *)(actor + 0xA4))++ > lbl_801F98AC[0]) {
                if (--actor[0x7D7] == 0 || actor[0x1041] == 1) {
                    if (actor[0x95] & 1)
                        fn_800FE8C0(actor, 1, 3);
                    else
                        fn_800FE8C0(actor, 1, 2);
                    actor[0x7D7] = (fn_8019D630() & 1) + 1;
                } else {
                    actor[0x92] = 0;
                }
            }
        }
        break;
    }
}

void fn_80042E64(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern float func_801B5C1C(float);
    extern float func_801B5D1C(float);
    extern void fn_800A26D0(void *);
    extern void fn_80045480(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E93E8(float, float, float);
    extern float fn_800E9124(float *, float *);
    extern float fn_800E90A4(float *, float *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8019D610(void *, int);
    struct Vector { float x, y, z; };
    float position[3];
    struct Vector rotation;
    float target[3];
    float matrix[12];
    struct Vector rotation_copy;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    unsigned char *child;
    /* ProDG register hint preserves the first spawn call setup. */
    register unsigned char *spawn1 asm("r8");
    unsigned char *joint;
    float distance;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x5B, 0, 0, 3);
        (*(float *)(actor + 0x7B0)) += *(unsigned short *)(actor + 0x98) * 0.04f;
        actor[0x7E7] = 1;
        (*(unsigned int *)(actor + 0x8C)) |= 0x2000000;
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor)) {
            spawn1 = fn_8009F4E8(-1, 0x2B707, 0x55, 0, 0.0f, 255,
                0.0f, 35.0f, 0.0f, 2, actor[0x831], actor[0x794]);
            if (spawn1) {
                *(float *)(spawn1 + 0x6C) = -1.5707964f;
                *(float *)(spawn1 + 0x2D4) = (*(float *)(actor + 0x2D4));
                fn_800EA618(spawn1 + 0x250, actor, -1);
            }
            actor[0x92]++;
        }
        (*(float *)(actor + 0x7B0)) += step * 0.1f;
        while ((*(float *)(actor + 0x7B0)) >= 3.1415927f)
            (*(float *)(actor + 0x7B0)) -= 6.2831855f;
        while ((*(float *)(actor + 0x7B0)) <= -3.1415927f)
            (*(float *)(actor + 0x7B0)) += 6.2831855f;
        (*(float *)(actor + 0x64)) += func_801B5D1C((*(float *)(actor + 0x7B0))) * 1.1f * step;
        break;
    case 2:
        fn_800E348C(actor, 0x59, 0, 1, 3);
        (*(unsigned int *)(actor + 0x7A8)) &= ~1U;
        (*(float *)(actor + 0x7AC)) = -3.1415927f;
        if ((*(float *)(actor + 0x70)) > 1.5707964f) {
            actor[0x7D6] = 1;
            (*(float *)(actor + 0x70)) += 0.7853982f;
        } else {
            actor[0x7D6] = 0;
            (*(float *)(actor + 0x70)) -= 0.7853982f;
        }
        while ((*(float *)(actor + 0x70)) >= 3.1415927f)
            (*(float *)(actor + 0x70)) -= 6.2831855f;
        while ((*(float *)(actor + 0x70)) <= -3.1415927f)
            (*(float *)(actor + 0x70)) += 6.2831855f;
        if (actor[0x1041] == 1) fn_800A26D0(actor);
        actor[0x92]++;
        /* fall through */
    case 3:
        fn_80045480(actor);
        fn_800E36CC(actor);
        if (actor[0x7D6]) (*(float *)(actor + 0x7AC)) += step * 0.05f;
        else (*(float *)(actor + 0x7AC)) -= step * 0.05f;
        while ((*(float *)(actor + 0x7AC)) >= 3.1415927f)
            (*(float *)(actor + 0x7AC)) -= 6.2831855f;
        while ((*(float *)(actor + 0x7AC)) <= -3.1415927f)
            (*(float *)(actor + 0x7AC)) += 6.2831855f;
        (*(float *)(actor + 0x60)) += func_801B5C1C((*(float *)(actor + 0x7AC))) * 20.0f * step;
        (*(float *)(actor + 0x68)) += func_801B5D1C((*(float *)(actor + 0x7AC))) * 27.0f * step;
        if ((*(float *)(actor + 0x64)) < (*(float *)(player + 0x2D4)) + 500.0f) {
            (*(float *)(actor + 0x64)) += 8.0f;
            if ((*(float *)(actor + 0x64)) > (*(float *)(player + 0x2D4)) + 500.0f) (*(float *)(actor + 0x64)) = (*(float *)(player + 0x2D4)) + 500.0f;
        } else if ((*(float *)(actor + 0x64)) > (*(float *)(player + 0x2D4)) + 500.0f) {
            (*(float *)(actor + 0x64)) -= 8.0f;
            if ((*(float *)(actor + 0x64)) < (*(float *)(player + 0x2D4)) + 500.0f) (*(float *)(actor + 0x64)) = (*(float *)(player + 0x2D4)) + 500.0f;
        }
        if ((*(float *)(actor + 0x7AC)) > -0.7853982f) {
            (*(float *)(actor + 0x70)) += fn_800E9358(actor + 0x60, player + 0x60, (*(float *)(actor + 0x70)), step * 0.20943952f);
            while ((*(float *)(actor + 0x70)) >= 3.1415927f)
                (*(float *)(actor + 0x70)) -= 6.2831855f;
            while ((*(float *)(actor + 0x70)) <= -3.1415927f)
                (*(float *)(actor + 0x70)) += 6.2831855f;
        }
        if ((*(float *)(actor + 0x60)) >= 0.0f) {
            (*(float *)(actor + 0x60)) = 0.0f;
            (*(unsigned int *)(actor + 0x7A8)) |= 1;
            if ((*(float *)(player + 0x68)) > (*(float *)(actor + 0x68))) (*(float *)(actor + 0x2EC)) = 0.0f;
            else (*(float *)(actor + 0x2EC)) = 3.1415927f;
            (*(float *)(actor + 0xA4)) = 30.0f;
            (*(float *)(actor + 0x7B0)) = 0.0f;
            (*(float *)(actor + 0x7B4)) = 12.0f;
            actor[0x92]++;
        }
        break;
    case 4:
    case 5:
        (*(float *)(actor + 0x70)) += fn_800E93E8((*(float *)(actor + 0x70)), (*(float *)(actor + 0x2EC)), step * 0.10471976f);
        while ((*(float *)(actor + 0x70)) >= 3.1415927f)
            (*(float *)(actor + 0x70)) -= 6.2831855f;
        while ((*(float *)(actor + 0x70)) <= -3.1415927f)
            (*(float *)(actor + 0x70)) += 6.2831855f;
        fn_800E36CC(actor);
        position[0] = (*(float *)(player + 0x60));
        position[1] = (*(float *)(player + 0x64)) + 150.0f;
        position[2] = (*(float *)(player + 0x68));
        rotation.x = -fn_800E9124((float *)(actor + 0x60), position) * step;
        position[0] = 0.0f;
        position[1] = 0.0f;
        rotation.y = 0.0f;
        rotation.z = 0.0f;
        position[2] = step * 2.0f;
        rotation_copy = rotation;
        fn_800F89C4(matrix, &rotation_copy);
        fn_801C8A50(matrix, position, (float *)&rotation);
        (*(float *)(actor + 0x64)) += rotation.y;
        if ((*(unsigned int *)(actor + 0x174)) & 0x20) (*(float *)(actor + 0x64)) += 10.0f;
        if ((*(float *)(actor + 0x64)) >= (*(float *)(actor + 0x2E0))) fn_800FE808(actor, (*(float *)(actor + 0x7B4)) * step * 2.0f, (*(float *)(actor + 0x70)));
        else fn_800FE808(actor, (*(float *)(actor + 0x7B4)) * step, (*(float *)(actor + 0x70)));
        fn_80045480(actor);
        if (actor[0x92] > 4) {
            (*(float *)(actor + 0xA4)) += step;
            if ((unsigned int)(*(float *)(actor + 0xA4)) > 18) {
                (*(float *)(actor + 0xA4)) = 0.0f;
                if (actor[0x93] > 4) {
                    if (actor[0x1041] == 1) fn_800A26D0(actor);
                    *(short *)(actor + 0xFB4) = 0;
                    (*(float *)(actor + 0x7B0)) = 2.0f;
                    actor[0x92]++;
                }
                if (actor[0x93] > 1) {
                    child = fn_8009F3C4(-1, 0x6B707, 0x55, 0, (*(float *)(actor + 0x70)), 255,
                        (*(float *)(actor + 0x60)), (*(float *)(actor + 0x64)) + 35.0f, (*(float *)(actor + 0x68)), 2, actor[0x831], actor[0x794]);
                    if (child) {
                        *(float *)(child + 0x6C) = -1.5707964f;
                        *(struct Vector *)(actor + 0x25C) = *(struct Vector *)(actor + 0x60);
                        *(float *)(child + 0x80) = *(float *)(child + 0x7C) = *(float *)(child + 0x78) = 0.3f;
                        *(float *)(child + 0x2D4) = (*(float *)(actor + 0x2D4));
                        *(float *)(child + 0x7F0) = 3.0f;
                        fn_800FE8C0(child, 1, 1);
                    }
                }
                actor[0x93]++;
            }
        } else {
            distance = (*(float *)(player + 0x68)) - (*(float *)(actor + 0x68));
            if (distance < 0.0f) distance = -distance;
            if (distance < 800.0f) actor[0x92]++;
        }
        break;
    case 6:
        fn_800E36CC(actor);
        (*(float *)(actor + 0x64)) += (*(float *)(actor + 0x7B0));
        (*(float *)(actor + 0x7B0)) += step * 1.8f;
        if ((*(float *)(actor + 0x7B0)) > 15.0f) (*(float *)(actor + 0x7B0)) = 15.0f;
        fn_800FE808(actor, (*(float *)(actor + 0x7B4)) * step, (*(float *)(actor + 0x70)));
        (*(float *)(actor + 0x7B4)) += step;
        if ((*(float *)(actor + 0x7B4)) > 8.0f) (*(float *)(actor + 0x7B4)) = 8.0f;
        joint = fn_8019D610(*(void **)(player + 0x84), 1);
        target[0] = *(float *)(joint + 0x60) + (*(float *)(player + 0x60));
        target[1] = *(float *)(joint + 0x64) + (*(float *)(player + 0x64));
        target[2] = *(float *)(joint + 0x68) + (*(float *)(player + 0x68));
        if (fn_800E90A4((float *)(actor + 0x60), target) >= 202500.0f) actor[0x92]++;
        break;
    case 7:
        fn_800E36CC(actor);
        (*(float *)(actor + 0x64)) += (*(float *)(actor + 0x7B0));
        (*(float *)(actor + 0x7B0)) -= step * 0.5f;
        if ((*(float *)(actor + 0x7B0)) < 0.0f) (*(float *)(actor + 0x7B0)) = 0.0f;
        fn_800FE808(actor, (*(float *)(actor + 0x7B4)) * step, (*(float *)(actor + 0x70)));
        (*(float *)(actor + 0x7B4)) -= step * 0.3f;
        if ((*(float *)(actor + 0x7B4)) < 0.0f) (*(float *)(actor + 0x7B4)) = 0.0f;
        (*(unsigned int *)(actor + 0x8C)) &= ~0x2000000U;
        if ((*(float *)(actor + 0x7B0)) <= 0.0f && (*(float *)(actor + 0x7B4)) <= 0.0f) fn_800FE8C0(actor, 1, 1);
        break;
    }
}

void fn_80043928(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80045480(unsigned char *);
    extern int fn_800E36CC(unsigned char *);
    extern float func_801B5C1C(float);
    extern float func_801B5D1C(float);
    extern float fn_800E9358(void *, void *, float, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_8019D630(void);
    extern void fn_800A26D0(void *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801F9940[];
    extern const float lbl_801F9944[];
    extern const float lbl_801F9948[];
    extern const float lbl_801F994C[];
    extern const float lbl_801F9950[];
    extern const float lbl_801F9954[];
    extern const float lbl_801F9958[];
    extern const float lbl_801F995C[];
    extern const float lbl_801F9960[];
    extern const float lbl_801F9964[];
    extern const float lbl_801F9968[];
    extern const float lbl_801F996C[];
    extern const float lbl_801F9970[];
    extern const float lbl_801F9974[];
    extern const float lbl_801F9978[];
    extern const float lbl_801F997C[];
    extern const float lbl_801F9980[];
    extern const float lbl_801F9984[];
    extern const float lbl_801F9988[];
    extern const float lbl_801F998C[];
    extern const float lbl_801F9990[];
    extern const float lbl_801F9994[];
    struct Vector { float x, y, z; };
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    unsigned char *child;
    float turn;

    switch (actor[0x92]) {
    case 0:
        if (actor[0x95] <= 1)
            fn_80129E1C(actor, 0x2C, 0);
        else
            fn_80129E1C(actor, 0x33, 0);
        fn_800E348C(actor, 0x5A, 0, 0, 3);
        *(unsigned int *)(actor + 0x7A8) &= ~1U;
        *(float *)(actor + 0xA4) = lbl_801F9940[0];
        *(float *)(actor + 0x7AC) = lbl_801F9944[0];
        *(float *)(actor + 0x7B0) = lbl_801F9940[0];
        actor[0x7E7] = 1;
        actor[0x92]++;
    case 1:
        fn_80045480(actor);
        *(float *)(actor + 0x60) -= *(float *)(actor + 0x7AC) * step;
        *(float *)(actor + 0x7AC) += step * lbl_801F9948[0];
        if (*(float *)(actor + 0x7AC) >= lbl_801F994C[0])
            *(float *)(actor + 0x7AC) = lbl_801F994C[0];
        if (*(float *)(actor + 0x60) <= lbl_801F9950[0])
            actor[0x92] = 2;
        *(float *)(actor + 0x64) -= step * lbl_801F9954[0];
        *(float *)(actor + 0x64) -= func_801B5C1C(*(float *)(actor + 0x7B0)) * lbl_801F9958[0] * step;
        *(float *)(actor + 0x7B0) += step * lbl_801F995C[0];
        turn = fn_800E9358(actor + 0x60, player + 0x60, *(float *)(actor + 0x70), step * lbl_801F9960[0]);
        *(float *)(actor + 0x70) += turn;
        while (*(float *)(actor + 0x70) >= lbl_801F9964[0])
            *(float *)(actor + 0x70) -= lbl_801F9968[0];
        while (*(float *)(actor + 0x70) <= lbl_801F996C[0])
            *(float *)(actor + 0x70) += lbl_801F9968[0];
        if (fn_800E36CC(actor) && turn == lbl_801F9940[0])
            actor[0x92] = 2;
        *(float *)(actor + 0xA4) += step;
        if (*(float *)(actor + 0xA4) > lbl_801F9970[0])
            actor[0x92] = 2;
        break;
    case 2:
        fn_800E348C(actor, 0x5B, 0, 0, 4);
        actor[0x92]++;
    case 3:
        if (fn_800E36CC(actor)) {
            child = fn_8009F3C4(-1, 0x96B007, 0x54, 0, *(float *)(actor + 0x70) - lbl_801F9974[0], 255,
                               *(float *)(actor + 0x60), *(float *)(actor + 0x64) + lbl_801F9978[0], *(float *)(actor + 0x68), 0x202,
                               actor[0x831], actor[0x794]);
            if (child) {
                *(unsigned int *)(child + 0x7A8) &= ~1U;
                *(struct Vector *)(actor + 0x25C) = *(struct Vector *)(actor + 0x60);
                *(float *)(child + 0x80) = *(float *)(child + 0x7C) = *(float *)(child + 0x78) = lbl_801F997C[0];
                *(float *)(child + 0x2D4) = *(float *)(actor + 0x2D4);
            }
            *(float *)(actor + 0xA4) = lbl_801F9980[0];
            *(float *)(actor + 0x7B0) = lbl_801F9984[0];
            actor[0x92]++;
        }
        break;
    case 4:
        *(float *)(actor + 0x7B0) += step * lbl_801F9988[0];
        while (*(float *)(actor + 0x7B0) >= lbl_801F9964[0])
            *(float *)(actor + 0x7B0) -= lbl_801F9968[0];
        while (*(float *)(actor + 0x7B0) <= lbl_801F996C[0])
            *(float *)(actor + 0x7B0) += lbl_801F9968[0];
        *(float *)(actor + 0x64) += func_801B5D1C(*(float *)(actor + 0x7B0)) * lbl_801F998C[0] * step;
        fn_800E36CC(actor);
        *(float *)(actor + 0xA4) -= step;
        if (*(float *)(actor + 0xA4) <= lbl_801F9940[0])
            actor[0x92]++;
        break;
    case 5:
        fn_800E348C(actor, 0x59, 0, 0, 3);
        *(float *)(actor + 0x7B0) = lbl_801F9940[0];
        *(float *)(actor + 0x7B4) = lbl_801F9940[0];
        if (actor[0x95] <= 1) {
            if (fn_8019D630() & 1)
                fn_80129E1C(actor, 0x29, 0);
            else
                fn_80129E1C(actor, 0x2A, 0);
        } else {
            if (fn_8019D630() & 1)
                fn_80129E1C(actor, 0x31, 0);
            else
                fn_80129E1C(actor, 0x32, 0);
        }
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        *(short *)(actor + 0xFB4) = 0;
        actor[0x92]++;
    case 6:
        fn_80045480(actor);
        *(float *)(actor + 0x64) += lbl_801F9990[0];
        *(float *)(actor + 0x64) -= func_801B5C1C(*(float *)(actor + 0x7B0)) * lbl_801F9958[0];
        *(float *)(actor + 0x7B0) += lbl_801F995C[0];
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60, *(float *)(actor + 0x70), step * lbl_801F9960[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F9964[0])
            *(float *)(actor + 0x70) -= lbl_801F9968[0];
        while (*(float *)(actor + 0x70) <= lbl_801F996C[0])
            *(float *)(actor + 0x70) += lbl_801F9968[0];
        *(float *)(actor + 0x7B4) += step;
        if (*(float *)(actor + 0x7B4) > lbl_801F9994[0])
            *(float *)(actor + 0x7B4) = lbl_801F9994[0];
        fn_800FE808(actor, *(float *)(actor + 0x7B4) * step, *(float *)(actor + 0x70));
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x60) >= lbl_801F9940[0]) {
            fn_800FE8C0(actor, 1, 1);
            *(unsigned int *)(actor + 0x7A8) |= 1;
        }
        break;
    }
}

extern void (*lbl_80216B6C[])(unsigned char *);

void fn_80043FB4(unsigned char *actor)
{
    *(unsigned int *)(actor + 0x8C) =
        (*(unsigned int *)(actor + 0x8C) & 0xFDEFFFEFU) | 0x700;
    *(unsigned int *)(actor + 0x7A8) =
        (*(unsigned int *)(actor + 0x7A8) & ~0x100U) | 1;
    actor[0x277] = 0xFF;
    lbl_80216B6C[actor[0x91]](actor);
}

void fn_8004401C(unsigned char *actor)
{
    extern void fn_80044CDC(unsigned char *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_8019CAC0(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801F9998[], lbl_801F999C[], lbl_801F99A0[], lbl_801F99A4[];
    extern const float lbl_801F99A8[], lbl_801F99AC[], lbl_801F99B0[], lbl_801F99B4[];
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        if (*(unsigned int *)(actor + 0x7A8) & 0x200)
            fn_80044CDC(actor);
        fn_800E348C(actor, 0x5C, 0, 0, 1);
        *(unsigned int *)(actor + 0x8C) &= ~0x8000U;
        actor[0x830] = 0;
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801F9998[0];
        else
            *(float *)(actor + 0x70) = lbl_801F999C[0];
        *(float *)(actor + 0xA4) = lbl_801F9998[0];
        actor[0x7E7] = 1;
        *(float *)(actor + 0x7EC) = lbl_801F99A0[0];
        *(float *)(actor + 0x7F0) = lbl_801F99A4[0];
        *(unsigned short *)(actor + 0xA0) = 1;
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x7EC) += step * lbl_801F99A8[0];
        fn_800FE808(actor, *(float *)(actor + 0x7F0) * step, *(float *)(actor + 0x70));
        *(float *)(actor + 0xA4) += step;
        if (*(float *)(actor + 0xA4) > lbl_801F99AC[0])
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 0x5D, 0, 1, 8);
        *(unsigned int *)(actor + 0x8C) |= 0x8000;
        *(float *)(actor + 0x7EC) = lbl_801F99B0[0];
        actor[0x92]++;
    case 3:
        fn_800FE808(actor, *(float *)(actor + 0x7F0) * step, *(float *)(actor + 0x70));
        fn_800E36CC(actor);
        *(float *)(actor + 0x7F0) += step * lbl_801F99B4[0];
        if (*(float *)(actor + 0x7F0) > lbl_801F9998[0])
            *(float *)(actor + 0x7F0) = lbl_801F9998[0];
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4)) {
            if (actor[0x95] <= 1) {
                if (*(void **)(actor + 0xFEC)) {
                    fn_8019CAC0(*(void **)(actor + 0xFEC));
                    *(void **)(actor + 0xFEC) = 0;
                }
                if (*(void **)(actor + 0xFF0)) {
                    fn_8019CAC0(*(void **)(actor + 0xFF0));
                    *(void **)(actor + 0xFF0) = 0;
                }
            }
            *(unsigned int *)(actor + 0x7E8) = 0;
            *(float *)(actor + 0x7EC) = lbl_801F9998[0];
            *(float *)(actor + 0x7F0) = lbl_801F9998[0];
            actor[0x7E7] = 0;
            *(unsigned int *)(actor + 0x7A8) &= ~0x10U;
            actor[0x9A] = 0;
            *(unsigned short *)(actor + 0xA0) = 0;
            if (*(short *)(actor + 0xFAC) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                fn_800FE8D8(actor, 2, 1, 4, 0);
        }
        break;
    }
}

void fn_800442C0(unsigned char *actor)
{
    extern void fn_80044CDC(unsigned char *);
    extern void fn_800A26D0(void *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800A28E8(int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_8019D630(void);
    extern void *fn_800C503C(int, int, void *, int);
    extern const float lbl_801F99B8[], lbl_801F99BC[], lbl_801F99C0[], lbl_801F99C4[];
    extern const float lbl_801F99C8[], lbl_801F99CC[], lbl_801F99D0[], lbl_801F99D4[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        if (*(unsigned int *)(actor + 0x7A8) & 0x200)
            fn_80044CDC(actor);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        if (actor[0x1041] == 2)
            fn_800A26D0(actor);
        fn_80129E1C(actor, 3, 0);
        if (*(float *)(actor + 0x7DC) <= lbl_801F99B8[0])
            *(unsigned short *)(actor + 0xFB4) += fn_800A28E8(150);
        actor[0x830] = 0;
        fn_800E348C(actor, 0x5C, 0, 0, 1);
        actor[0x7E7] = 1;
        *(float *)(actor + 0x7EC) = lbl_801F99BC[0];
        *(float *)(actor + 0x7F0) = lbl_801F99C0[0];
        *(float *)(actor + 0xA4) = lbl_801F99B8[0];
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801F99B8[0];
        else
            *(float *)(actor + 0x70) = lbl_801F99C4[0];
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x7EC) += step * lbl_801F99C8[0];
        fn_800FE808(actor, *(float *)(actor + 0x7F0) * step, *(float *)(actor + 0x70));
        *(float *)(actor + 0xA4) += step;
        if (*(float *)(actor + 0xA4) > lbl_801F99CC[0]) {
            if (*(short *)(actor + 0x1050) > 0)
                actor[0x830] = 0;
            if (*(short *)(actor + 0xFB4) > 449 || actor[0x1041] == 1) {
                if (actor[0x95] & 1)
                    fn_800FE8C0(actor, 1, 3);
                else
                    fn_800FE8C0(actor, 1, 2);
                actor[0x7D7] = (fn_8019D630() & 1) + 1;
            } else {
                fn_800FE8C0(actor, 1, 1);
            }
        }
        break;
    case 2:
        fn_800E348C(actor, 0x5C, 0, 0, 1);
        if ((fn_8019D630() & 3U) > 1)
            fn_80129E1C(actor, 3, 0);
        effect = fn_800C503C(0x107, 1, *(void **)(actor + 0x84), 4);
        if (effect) {
            *(unsigned int *)(effect + 0xD0) |= 0x2008;
            if (*(float *)(actor + 0x70) >= lbl_801F99D0[0])
                *(unsigned int *)(effect + 0xD0) |= 4;
            *(float *)(effect + 0x238) = lbl_801F99BC[0];
            *(float *)(effect + 0x98) = lbl_801F99D4[0];
        }
        actor[0x92]++;
    case 3:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(short *)(actor + 0xFAC) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_800445D8(unsigned char *actor)
{
    extern void fn_80044CDC(unsigned char *);
    extern void fn_80015054(unsigned char *, int);
    extern void fn_800A26D0(void *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800A28E8(int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_8019D630(void);
    extern void *fn_800C503C(int, int, void *, int);
    extern const float lbl_801F99D8[], lbl_801F99DC[], lbl_801F99E0[];
    extern const float lbl_801F99E4[], lbl_801F99E8[];
    unsigned char *effect;

    *(float *)(actor + 0x7EC) = *(float *)(lbl_803381B0 + 0x52484) * lbl_801F99D8[0];
    switch (actor[0x92]) {
    case 0:
        if (*(unsigned int *)(actor + 0x7A8) & 0x200)
            fn_80044CDC(actor);
        fn_80015054(actor, 0);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        if (actor[0x1041] == 2)
            fn_800A26D0(actor);
        fn_80129E1C(actor, 3, 0);
        if (*(float *)(actor + 0x7DC) <= lbl_801F99DC[0])
            *(unsigned short *)(actor + 0xFB4) += fn_800A28E8(150);
        actor[0x830] = 0;
        fn_800E348C(actor, 0x5C, 0, 0, 1);
        actor[0x7E7] = 1;
        actor[0x92]++;
    case 1:
        if (fn_800E36CC(actor)) {
            if (*(short *)(actor + 0x1050) > 0)
                actor[0x830] = 0;
            if (*(short *)(actor + 0xFB4) > 449 || actor[0x1041] == 1) {
                if (actor[0x95] & 1)
                    fn_800FE8C0(actor, 1, 3);
                else
                    fn_800FE8C0(actor, 1, 2);
                actor[0x7D7] = (fn_8019D630() & 1) + 1;
            } else {
                fn_800FE8C0(actor, 1, 1);
            }
        }
        break;
    case 2:
        fn_800E348C(actor, 0x5C, 0, 0, 1);
        if ((unsigned int)(fn_8019D630() & 3) > 1)
            fn_80129E1C(actor, 3, 0);
        effect = fn_800C503C(0x107, 1, *(void **)(actor + 0x84), 4);
        if (effect) {
            *(unsigned int *)(effect + 0xD0) |= 0x2008;
            if (*(float *)(actor + 0x70) >= lbl_801F99E0[0])
                *(unsigned int *)(effect + 0xD0) |= 4;
            *(float *)(effect + 0x238) = lbl_801F99E4[0];
            *(float *)(effect + 0x98) = lbl_801F99E8[0];
        }
        actor[0x92]++;
    case 3:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(short *)(actor + 0xFAC) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_80044880(unsigned char *actor)
{
    extern void fn_80044CDC(unsigned char *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800A2464(unsigned char *);
    extern int fn_80129D10(int, int);
    extern void fn_8019CAC0(void *);
    extern void fn_80018DA8(unsigned char *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801F99EC[], lbl_801F99F0[], lbl_801F99F4[];
    extern const float lbl_801F99F8[], lbl_801F99FC[], lbl_801F9A00[], lbl_801F9A04[];
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        if (*(unsigned int *)(actor + 0x7A8) & 0x200)
            fn_80044CDC(actor);
        fn_800E348C(actor, 0x5C, 0, 0, 1);
        if (actor[0x1041] == 1) {
            fn_800A2464(actor);
            fn_80129D10(0, 0x40);
        }
        *(unsigned int *)(actor + 0x8C) &= ~0x8000U;
        actor[0x830] = 0;
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801F99EC[0];
        else
            *(float *)(actor + 0x70) = lbl_801F99F0[0];
        *(float *)(actor + 0xA4) = lbl_801F99EC[0];
        actor[0x7E7] = 1;
        *(float *)(actor + 0x7EC) = lbl_801F99F4[0];
        if (actor[0x95] <= 1) {
            if (*(void **)(actor + 0xFEC)) {
                fn_8019CAC0(*(void **)(actor + 0xFEC));
                *(void **)(actor + 0xFEC) = 0;
            }
            if (*(void **)(actor + 0xFF0)) {
                fn_8019CAC0(*(void **)(actor + 0xFF0));
                *(void **)(actor + 0xFF0) = 0;
            }
        }
        fn_80018DA8(actor);
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x7EC) += step * lbl_801F99F8[0];
        *(float *)(actor + 0xA4) += step;
        if (*(float *)(actor + 0xA4) > lbl_801F99FC[0])
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 0x5D, 0, 1, 8);
        *(unsigned int *)(actor + 0x8C) |= 0x8000;
        *(float *)(actor + 0x7EC) = lbl_801F9A00[0];
        actor[0x92]++;
    case 3:
        fn_800FE808(actor, *(float *)(actor + 0x7F0) * step, *(float *)(actor + 0x70));
        fn_800E36CC(actor);
        *(float *)(actor + 0x7F0) += step * lbl_801F9A04[0];
        if (*(float *)(actor + 0x7F0) > lbl_801F99EC[0])
            *(float *)(actor + 0x7F0) = lbl_801F99EC[0];
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4)) {
            *(unsigned int *)(actor + 0x7E8) = 0;
            *(float *)(actor + 0x7EC) = lbl_801F99EC[0];
            actor[0x7E7] = 0;
            actor[0x9A] = 0;
            *(float *)(actor + 0x7F0) = lbl_801F99EC[0];
            fn_800FE8D8(actor, 2, 1, 4, 0);
        }
        break;
    }
}

extern int fn_8019D630(void);

extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);

extern void fn_800A26D0(void *);

extern int fn_800E36CC(unsigned char *);

extern void fn_800FE8C0(void *, int, int);

extern void fn_80018CF0(void *, int, int);

extern const float lbl_801F9A08[], lbl_801F9A0C[], lbl_801F9A10[], lbl_801F9A14[], lbl_801F9A18[];

void fn_80044AEC(unsigned char *actor)
{
    unsigned char *context;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        actor[0x7D4] = 1;
        if (fn_8019D630() & 1)
            fn_800E348C(actor, 0x23, 0, 1, 3);
        else
            fn_800E348C(actor, 0x24, 0, 1, 3);
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
        *(unsigned int *)(actor + 0x8C) |= 0x9000;
        *(unsigned int *)(actor + 0x7A8) &= ~0x10U;
        actor[0x830] = 0;
        if (*(float *)(actor + 0x70) < lbl_801F9A08[0])
            *(float *)(actor + 0x70) = lbl_801F9A0C[0];
        else
            *(float *)(actor + 0x70) = lbl_801F9A10[0];
        actor[0x92]++;
    case 1:
        *(float *)(actor + 0x7E0) = lbl_801F9A14[0];
    case 2:
        fn_800E36CC(actor);
        context = lbl_803381B0;
        *(float *)(actor + 0x7EC) = step * lbl_801F9A18[0];
        if (*(unsigned int *)(context + 0xAA4) & 0x1000000U) {
            actor[0x92] = 1;
            *(float *)(actor + 0x7E0) = lbl_801F9A14[0];
        } else {
            actor[0x92] = 2;
        }
        *(float *)(actor + 0x7E0) -= step;
        if (*(float *)(actor + 0x7E0) <= lbl_801F9A0C[0]) {
            if (*(short *)(actor + 0xFAC) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else if (*(float *)(actor + 0x7DC) <= lbl_801F9A0C[0])
                fn_800FE8C0(actor, 1, 1);
            else
                fn_800FE8C0(actor, 1, 7);
        }
        fn_80018CF0(actor, 1, 1);
        break;
    }
}

void fn_80044CDC(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F9A1C[], lbl_801F9A20[];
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
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F9A1C[0];
        }
    }
    if (!*(void **)(actor + 0x83c)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0xc);
        *(void **)(actor + 0x83c) = effect;
        if (effect) {
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F9A20[0];
        }
    }
    if (!*(void **)(actor + 0x840)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0x8);
        *(void **)(actor + 0x840) = effect;
        if (effect) {
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F9A20[0];
        }
    }
    if (!*(void **)(actor + 0x844)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0x13);
        *(void **)(actor + 0x844) = effect;
        if (effect) {
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F9A20[0];
        }
    }
    if (!*(void **)(actor + 0x848)) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 0x10);
        *(void **)(actor + 0x848) = effect;
        if (effect) {
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F9A20[0];
        }
    }
}

void fn_80044E8C(unsigned char *actor)
{
    extern int fn_801208B0(int handle);
    unsigned char **entry;
    int i;

    *(short *)(actor + 0xFB0) = 0;
    *(unsigned int *)(actor + 0x7A8) &= ~0x200U;
    fn_801208B0(*(int *)(actor + 0x7FC));
    *(int *)(actor + 0x7FC) = 0;
    entry = (unsigned char **)(actor + 0x834);
    for (i = 0; i < 6; i++, entry++) {
        if (*entry) {
            *(float *)(*entry + 0xC4) = 0.95f;
            *entry = 0;
        }
    }
}

void fn_80044F0C(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_800FA450(void *, int);
    extern void fn_800F947C(int, float *, unsigned char);
    extern void fn_800A1198(void *);
    extern float fn_8019D6A4(void);
    extern float fn_8019D704(void);
    extern void *fn_8019D610(void *, int);
    extern void *fn_800C513C(int, int, float *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80129D10(int, int);
    extern void *fn_800A2080(void *, void *);
    extern void fn_8019BF80(int);
    float height;
    float velocity[3];
    unsigned int i;
    unsigned char *effect;
    unsigned char *player = lbl_802C6280;

    if (*(int *)(actor + 0x82C) < 0)
        fn_800FA450(player, 1);
    if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000U) == 0x02000000U) {
        if (*(float *)(actor + 0x64) >= 500.0f) {
            fn_800F947C(0, (float *)(actor + 0x60), actor[0x831]);
            fn_800A1198(actor);
        }
    } else {
        fn_800F947C(0, (float *)(actor + 0x60), actor[0x831]);
        fn_800A1198(actor);
    }
    for (i = 0; i < 6; i++) {
        effect = 0;
        switch (i) {
        case 0:
            velocity[0] = fn_8019D6A4() * 10.0f + 5.0f;
            fn_8019D630();
            velocity[1] = 10.0f;
            velocity[2] = fn_8019D704() * 10.0f;
            effect = fn_800C513C(0xE3, 2,
                (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 2) + 0xA0));
            break;
        case 1:
            velocity[0] = fn_8019D6A4() * 20.0f + 5.0f;
            velocity[1] = ((unsigned int)fn_8019D630() & 3) + 17.0f;
            velocity[2] = fn_8019D704() * 7.0f;
            effect = fn_800C513C(0xE2, 2,
                (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 4) + 0xA0));
            break;
        case 2:
            velocity[0] = fn_8019D6A4() * 8.0f;
            velocity[1] = ((unsigned int)fn_8019D630() & 7) * 2 + 8.0f;
            velocity[2] = -4.0f - ((unsigned int)fn_8019D630() & 3) * 2;
            effect = fn_800C513C(0xE4, 2,
                (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 7) + 0xA0));
            break;
        case 3:
            velocity[0] = fn_8019D6A4() * 12.0f;
            velocity[1] = i * ((unsigned int)fn_8019D630() & 7) + 8.0f;
            velocity[2] = i * ((unsigned int)fn_8019D630() & 3) + 4.0f;
            effect = fn_800C513C(0xE4, 2,
                (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 11) + 0xA0));
            if (effect)
                *(unsigned int *)(effect + 0xD0) |= 4;
            break;
        case 4:
            fn_8019D6A4();
            velocity[0] = 10.0f;
            /* Keep the base height live across the integer random call. */
            height = 15.0f;
            velocity[1] = i * ((unsigned int)fn_8019D630() & 3) + height;
            velocity[2] = fn_8019D704() * i;
            effect = fn_800C513C(0xE5, 2,
                (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 15) + 0xA0));
            break;
        case 5:
            fn_8019D6A4();
            velocity[0] = 10.0f;
            velocity[1] = 10.0f - i * ((unsigned int)fn_8019D630() & 3);
            velocity[2] = fn_8019D704() * 5.0f;
            effect = fn_800C513C(0xE5, 2,
                (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 18) + 0xA0));
            if (effect)
                *(unsigned int *)(effect + 0xD0) |= 4;
            break;
        }
        if (effect) {
            *(float *)(effect + 0xC4) = 0.97f;
            *(float *)(effect + 0x58) = -velocity[0];
            *(float *)(effect + 0x5C) = velocity[1];
            *(float *)(effect + 0x60) = velocity[2] * 1.7f;
            *(float *)(effect + 0x70) = -1.3f;
            *(float *)(effect + 0x88) = (i + 2) * 360.0f * 0.000244140625f;
        }
    }
    i = fn_8019D630() & 3;
    if (i == 0)
        fn_80129E1C(actor, 0x24, 0);
    else if (i <= 2)
        fn_80129E1C(actor, 0x25, 0);
    else
        fn_80129E1C(actor, 0x26, 0);
    fn_80129E1C(actor, 8, 0);
    fn_80129D10(0, 0x5C);
    velocity[0] = 0.0f;
    velocity[1] = 60.0f;
    velocity[2] = 0.0f;
    fn_800A2080(actor, velocity);
    *(unsigned int *)(actor + 0x8C) &= ~0x9000U;
    *(unsigned int *)(actor + 0x7A8) |= 0x80000000U;
    fn_8019BF80(10);
}

void fn_80045428(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 1);
}

void fn_80045450(void *actor) {
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000U;
}

extern int fn_800E36CC(unsigned char *entity);

void fn_80045460(unsigned char *entity)
{
    fn_800E36CC(entity);
}

void fn_80045480(unsigned char *actor)
{
    extern void *fn_8019D610(void *, int);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *joint;
    unsigned char *effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if (actor[0x95] <= 1) {
        *(float *)(actor + 0xAC) += step;
        if ((unsigned int)*(float *)(actor + 0xAC) > 3) {
            joint = fn_8019D610(*(void **)(actor + 0x84), 1);
            effect = fn_800C503C(0x823B, 0x19, *(void **)(actor + 0x84), 1);
            if (effect) {
                *(unsigned int *)(effect + 0xD0) |= 0x2000;
                *(float *)(effect + 0x74) = *(float *)(actor + 0x6C) - *(float *)(joint + 0x6C) - 1.5707964f;
                *(float *)(effect + 0x78) = *(float *)(actor + 0x70) - *(float *)(joint + 0x70);
                *(float *)(effect + 0x7C) = *(float *)(actor + 0x74) - *(float *)(joint + 0x74);
                *(float *)(effect + 0x40) = -6.8f;
                *(float *)(effect + 0x44) = -14.0f;
                *(float *)(effect + 0x48) = -17.2f;
                *(float *)(effect + 0x60) = -10.0f;
                *(short *)(effect + 0xD4) = -1;
                *(float *)(effect + 0x9C) = 0.2f;
            }
            effect = fn_800C503C(0x823B, 0x19, *(void **)(actor + 0x84), 1);
            if (effect) {
                *(unsigned int *)(effect + 0xD0) |= 0x2000;
                *(float *)(effect + 0x74) = *(float *)(actor + 0x6C) - *(float *)(joint + 0x6C) - 1.5707964f;
                *(float *)(effect + 0x78) = *(float *)(actor + 0x70) - *(float *)(joint + 0x70);
                *(float *)(effect + 0x7C) = *(float *)(actor + 0x74) - *(float *)(joint + 0x74);
                *(float *)(effect + 0x40) = 6.8f;
                *(float *)(effect + 0x44) = -14.0f;
                *(float *)(effect + 0x48) = -17.2f;
                *(float *)(effect + 0x60) = -10.0f;
                *(short *)(effect + 0xD4) = -1;
                *(float *)(effect + 0x9C) = 0.2f;
            }
            *(float *)(actor + 0xAC) = 0.0f;
        }
    }
}

int fn_80045684(void *actor_arg)
{
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *actor = actor_arg;
    unsigned char *effect;

    if (actor[0x95] <= 1) return 0;
    if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U)) return 0;
    if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4)) {
        fn_800FE8C0(actor, 1, 1);
        actor[0x9A] = 0;
        *(float *)(actor + 0x7C4) = 10.0f;
        *(float *)(actor + 0xB0) = 0.0f;
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 0x10);
        if (effect) {
            *(unsigned int *)(effect + 0x10C) = 0x01040100;
            *(float *)(effect + 0x98) = 0.5f;
            *(float *)(effect + 0x5C) = 0.5f;
            *(float *)(effect + 0x9C) = 0.01f;
            *(short *)(effect + 0xD4) = 50;
        }
        effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 0x13);
        if (effect) {
            *(unsigned int *)(effect + 0x10C) = 0x01040100;
            *(float *)(effect + 0x98) = 0.5f;
            *(float *)(effect + 0x5C) = 0.5f;
            *(float *)(effect + 0x9C) = 0.01f;
            *(short *)(effect + 0xD4) = 50;
        }
        return 1;
    }
    return 0;
}
