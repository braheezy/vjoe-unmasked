#include "include_asm.h"

void fn_800619F0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_8033810C;
    extern const float lbl_801FB338[], lbl_801FB33C[], lbl_801FB340[];
    extern void (*lbl_80218504[])(void *);
    extern unsigned char lbl_80218114[];
    extern void fn_800658EC(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_80003568(void);
    extern void fn_800658AC(void *);
    extern void fn_8019C5C0(void *);
    extern void fn_800A402C(void *);
    extern void fn_800A3E60(void *, void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    unsigned char *context = lbl_803381B0;

    lbl_8033810C = *(float *)(context + 0x52484);
    *(short *)(a + 0x1050) = 100;
    if (*(unsigned short *)(context + 0x52430) == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0) {
        *(float *)(a + 0x7EC) -= lbl_8033810C * lbl_801FB338[0];
        if (*(float *)(a + 0x7EC) < lbl_801FB33C[0])
            *(float *)(a + 0x7EC) = lbl_801FB33C[0];
        *(float *)(a + 0x64) += *(float *)(a + 0x7EC) * lbl_8033810C;
        if (*(float *)(a + 0x64) > *(float *)(a + 0x2E0))
            *(float *)(a + 0x64) = *(float *)(a + 0x2E0);
        if (*(float *)(a + 0x64) <= *(float *)(a + 0x2D4)) {
            *(float *)(a + 0x64) = *(float *)(a + 0x2D4);
            *(float *)(a + 0x7EC) = lbl_801FB340[0];
        }
        lbl_80218504[a[0x90]](actor);
        fn_800658EC(actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(a + 0x7A8) < 0) {
        fn_80003568();
        fn_800658AC(actor);
        fn_8019C5C0(*(void **)(a + 0x1060));
        fn_8019C5C0(*(void **)(a + 0x1064));
        fn_8019C5C0(*(void **)(a + 0x1068));
        fn_8019C5C0(*(void **)(a + 0x106C));
        fn_8019C5C0(*(void **)(a + 0x1070));
        fn_8019C5C0(*(void **)(a + 0x1074));
        fn_800A402C(actor);
    } else {
        fn_800A3E60(actor, lbl_80218114, 15);
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_80061B7C(void *actor)
{
    extern void fn_80061C60(void *);
    extern void fn_800A270C(void *, int);
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *collision = a + 0x5E8;
    unsigned char *hit = *(unsigned char **)(collision + 0xC0);

    if (a[0x90] != 3 && *(short *)(collision + 0x102) != 0) {
        *(unsigned int *)(a + 0xA14) &= ~0x08000000u;
        if (a[0x830] != 0xFF) {
            if (*(unsigned int *)(hit + 0x5C) & 0x10000) {
                if (*(unsigned int *)(hit + 0x38) & 0x08000000) {
                    *(unsigned int *)(a + 0xA14) |= 0x08000000;
                    fn_80061C60(actor);
                    fn_800A270C(actor, 50);
                    fn_800A3F44(actor, 15);
                } else {
                    *(unsigned int *)(a + 0xA14) |= 0x08000000;
                    fn_80061C60(actor);
                    fn_800A270C(actor, 300);
                    fn_800A3F44(actor, 15);
                }
            } else {
                fn_800A270C(actor, 2);
            }
        }
        if (*(short *)(a + 0xFAC) <= 0)
            fn_800FE8C0(actor, 3, 0);
    }
}

void fn_80061C60(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_8019D630(void);
    extern int fn_80129D10(int, int);

    unsigned char *player = lbl_802C6280;

    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
        switch (fn_8019D630() & 3) {
        case 0:
            fn_80129D10(0, 0xB4);
            fn_80129D10(0, 0xB5);
            break;
        case 1:
        case 3:
            fn_80129D10(0, 0xB6);
            fn_80129D10(0, 0xB7);
            break;
        case 2:
        default:
            fn_80129D10(0, 0xB8);
            fn_80129D10(0, 0xB9);
            break;
        }
    } else if (player[0x10E4]) {
        if (fn_8019D630() & 1)
            fn_80129D10(0, 0x94);
        else
            fn_80129D10(0, 0x95);
    } else {
        if (fn_8019D630() & 1)
            fn_80129D10(0, 0x37);
        else
            fn_80129D10(0, 0x38);
    }
}

void fn_80061D7C(void *actor)
{
    struct ChildKinds { int rows[2][7]; };
    extern const struct ChildKinds lbl_801FB344[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80218494[], lbl_802184CC[];
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void fn_800A3118(void *);
    extern void fn_800DDA94(void *, void *, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_8019D93C(unsigned char *);
    struct ChildKinds kinds = lbl_801FB344[0];
    unsigned char *a = actor;
    unsigned char *child, *body, *arm;
    int row = 1;

    if (a[0x94] == 0x17)
        row = 0;
    fn_800A3E34(actor, 3000, 8, 1, 1500, 10);
    if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) != 0x06000000)
        fn_800A3118(actor);
    *(unsigned int *)(a + 0x8C) &= ~0x300u;
    *(unsigned int *)(a + 0x8C) |= 0x20018000u;
    *(unsigned int *)(a + 0x5E4) |= 0x80;
    fn_800DDA94(actor, lbl_80218494, 1);
    *(unsigned int *)(a + 0x8C) |= 0x1000;
    fn_800DDA94(actor, lbl_802184CC, 1);
    child = fn_8009F3C4(-1, 0x407, kinds.rows[row][0], 0,
        0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 255, 0);
    *(void **)(a + 0x1060) = child;
    if (child) {
        fn_800EA618(child + 0x250, a, 0);
        *(unsigned int *)(child + 0x178) |= 0x20000;
    }
    child = fn_8009F3C4(-1, 0x407, kinds.rows[row][1], 0,
        0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 255, 0);
    *(void **)(a + 0x1064) = child;
    if (child) {
        fn_800EA618(child + 0x250, a, 0);
        *(unsigned int *)(child + 0x178) |= 0x20000;
    }
    child = fn_8009F3C4(-1, 0x407, kinds.rows[row][2], 0,
        0.0f, 255, 0.0f, 102.0f, 19.9f, 0x202, 255, 0);
    body = child;
    *(void **)(a + 0x1068) = child;
    if (child) {
        fn_800EA618(child + 0x250, a, 0);
        *(unsigned int *)(child + 0x178) |= 0x20000;
    }
    child = fn_8009F3C4(-1, 0x407, kinds.rows[row][3], 0,
        0.0f, 255, 0.0f, 66.600006f, -87.200005f, 0x202, 255, 0);
    *(void **)(a + 0x1074) = child;
    if (child) {
        fn_800EA618(child + 0x250, body, 0);
        *(unsigned int *)(child + 0x178) |= 0x20000;
    }
    child = fn_8009F3C4(-1, 0x407, kinds.rows[row][4], 0,
        0.0f, 255, -32.0f, 59.6f, 23.0f, 0x202, 255, 0);
    *(void **)(a + 0x1078) = child;
    if (child) {
        fn_800EA618(child + 0x250, body, 0);
        *(unsigned int *)(child + 0x178) |= 0x20000;
    }
    child = fn_8009F3C4(-1, 0x407, kinds.rows[row][5], 0,
        0.0f, 255, 0.0f, 28.0f, 77.6f, 0x202, 255, 0);
    arm = child;
    *(void **)(a + 0x106C) = child;
    if (child) {
        fn_800EA618(child + 0x250, body, 0);
        *(unsigned int *)(child + 0x178) |= 0x20000;
    }
    child = fn_8009F3C4(-1, 0x407, kinds.rows[row][6], 0,
        0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 255, 0);
    *(void **)(a + 0x1070) = child;
    if (child) {
        fn_800EA618(child + 0x250, arm, 0);
        *(unsigned int *)(child + 0x178) |= 0x20000;
    }
    if (!*(void **)(a + 0x1060) || !*(void **)(a + 0x1064) ||
        !*(void **)(a + 0x1068) || !*(void **)(a + 0x106C) ||
        !*(void **)(a + 0x1070) || !*(void **)(a + 0x1074))
        *(unsigned int *)(a + 0x7A8) |= 0x80000000u;
    *(short *)(a + 0x9B4) = -1;
    a[0x90]++;
    fn_8019D93C(a);
}

void fn_8006220C(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float lbl_8033810C;
    extern const float lbl_801FB3A4[], lbl_801FB3AC[];
    extern const float lbl_801FB3B0[], lbl_801FB3B4[], lbl_801FB3B8[];
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800658AC(void *);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern int fn_80192B94(void);
    extern short fn_8018D420(short);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_8019D630(void);
    extern void fn_80063AB4(void *);
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;
    float distance;

    if (a[0x92] == 0) {
        fn_800FE8D8(*(void **)(a + 0x1068), 1, 2, 0, 0);
        fn_800FE8D8(*(void **)(a + 0x106C), 1, 1, 0, 0);
        fn_800FE8D8(*(void **)(a + 0x1078), 1, 2, 0, 0);
        fn_800FE8D8(*(void **)(a + 0x1074), 1, 2, 0, 0);
        a[0x274] = 255;
        a[0x275] = 255;
        a[0x276] = 255;
        *(unsigned int *)(a + 0x8C) &= ~0x10u;
        fn_800658AC(actor);
        fn_80129E1C(actor, 0, 0);
        a[0x92]++;
    }
    distance = func_801B5900(fn_800E90EC(a + 0x60, player + 0x60));
    *(float *)(a + 0x6C) += lbl_801FB3A4[0];
    if (*(float *)(a + 0x6C) > 0.0f)
        *(float *)(a + 0x6C) = 0.0f;
    if (!(distance >= lbl_801FB3AC[0])) {
        switch (*(short *)(a + 0x9B8)) {
        case 0:
            if (fn_8018D420((short)(a[0x94] == 0x17 ? fn_80192B94() : 15)) <= 0)
                fn_800FE8C0(actor, 1, 7);
            *(float *)(a + 0x9E4) = 0.0f;
            (*(short *)(a + 0x9B8))++;
            break;
        case 1:
            *(float *)(a + 0x9E4) += lbl_8033810C;
            if (*(float *)(a + 0x9E4) >= lbl_801FB3B0[0]) {
                *(float *)(a + 0x9E4) = 0.0f;
                (*(short *)(a + 0x9B8))++;
            }
            break;
        case 2:
            fn_800FE8C0(actor, 1, 3);
            *(float *)(a + 0x9E4) = 0.0f;
            (*(short *)(a + 0x9B8))++;
            break;
        case 3:
            *(float *)(a + 0x9E4) += lbl_8033810C;
            if (*(float *)(a + 0x9E4) >= lbl_801FB3B4[0]) {
                *(float *)(a + 0x9E4) = 0.0f;
                (*(short *)(a + 0x9B8))++;
            }
            break;
        case 4:
            fn_800FE8C0(actor, 1, 3);
            *(float *)(a + 0x9E4) = 0.0f;
            (*(short *)(a + 0x9B8))++;
            break;
        case 5:
            if (distance > lbl_801FB3B8[0] ||
                (unsigned char)((unsigned int)fn_8019D630() % 3) == 0)
                fn_80063AB4(actor);
            else
                fn_800FE8C0(actor, 1, 5);
            *(short *)(a + 0x9B8) = 0;
            *(float *)(a + 0x9E4) = 0.0f;
            break;
        }
    }
}

void fn_800624A4(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float lbl_8033810C;
    extern const float lbl_801FB3BC[], lbl_801FB3C4[];
    extern float lbl_801FB3C0[];
    extern const float lbl_801FB3C8[], lbl_801FB3CC[], lbl_801FB3D0[], lbl_801FB3D4[];
    extern void fn_800EA58C(void *, int, float *, int, float);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern void fn_800FE8C0(void *, int, int);
    extern float fn_800E9358(void *, void *, float, float);
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;

    if (*(float *)(a + 0x70) > lbl_801FB3BC[0])
        *(float *)(a + 0x68) -= lbl_8033810C + lbl_8033810C;
    else
        *(float *)(a + 0x68) += lbl_8033810C + lbl_8033810C;
    fn_800EA58C(*(void **)(a + 0x1060), 0,
        (float *)(*(unsigned char **)(a + 0x1060) + 0xAC), 6, lbl_801FB3C0[0]);
    fn_800EA58C(*(void **)(a + 0x1064), 0,
        (float *)(*(unsigned char **)(a + 0x1064) + 0xAC), 6, lbl_801FB3C0[0]);
    if (func_801B5900(fn_800E90EC(a + 0x60, player + 0x60)) < lbl_801FB3C4[0]) {
        fn_800FE8C0(actor, 1, 0);
    } else {
        *(float *)(a + 0x70) += fn_800E9358(a + 0x60, player + 0x60,
            *(float *)(a + 0x70), lbl_8033810C * lbl_801FB3C8[0]);
        while (*(float *)(a + 0x70) >= lbl_801FB3CC[0])
            *(float *)(a + 0x70) -= lbl_801FB3D0[0];
        while (*(float *)(a + 0x70) <= lbl_801FB3D4[0])
            *(float *)(a + 0x70) += lbl_801FB3D0[0];
    }
}

void fn_8006261C(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float lbl_8033810C;
    extern const float lbl_801FB3D8[], lbl_801FB3DC[], lbl_801FB3E0[], lbl_801FB3E4[];
    extern const float lbl_801FB3E8[], lbl_801FB3F0[], lbl_801FB3F4[];
    extern float lbl_801FB3EC[];
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800EA58C(void *, int, float *, int, float);
    extern float fn_800E9510(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;
    float delta, angle;

    if (a[0x92] == 0) {
        fn_80129E1C(actor, 4, 0);
        a[0x92]++;
    }
    delta = fn_800E9358(a + 0x60, player + 0x60,
        *(float *)(a + 0x70), lbl_8033810C * lbl_801FB3D8[0]);
    *(float *)(a + 0x70) += delta;
    while (*(float *)(a + 0x70) >= lbl_801FB3DC[0])
        *(float *)(a + 0x70) -= lbl_801FB3E0[0];
    while (*(float *)(a + 0x70) <= lbl_801FB3E4[0])
        *(float *)(a + 0x70) += lbl_801FB3E0[0];
    if (delta > lbl_801FB3E8[0]) {
        fn_800EA58C(*(void **)(a + 0x1060), 1,
            (float *)(*(unsigned char **)(a + 0x1060) + 0xAC), 6, lbl_801FB3EC[0]);
        fn_800EA58C(*(void **)(a + 0x1064), 0,
            (float *)(*(unsigned char **)(a + 0x1064) + 0xAC), 6, lbl_801FB3EC[0]);
    } else {
        fn_800EA58C(*(void **)(a + 0x1060), 0,
            (float *)(*(unsigned char **)(a + 0x1060) + 0xAC), 6, lbl_801FB3EC[0]);
        fn_800EA58C(*(void **)(a + 0x1064), 1,
            (float *)(*(unsigned char **)(a + 0x1064) + 0xAC), 6, lbl_801FB3EC[0]);
    }
    angle = fn_800E9510(actor, player);
    if (angle > lbl_801FB3F0[0] && angle < lbl_801FB3F4[0]) {
        fn_80129E1C(actor, 5, 0);
        fn_800FE8C0(actor, 1, 4);
    }
}

void fn_800627D4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_8033810C;
    extern const float lbl_801FB3F8[], lbl_801FB3FC[], lbl_801FB400[];
    extern const float lbl_801FB404[], lbl_801FB408[], lbl_801FB40C[];
    extern const float lbl_801FB414[], lbl_801FB424[], lbl_801FB448[], lbl_801FB44C[];
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_800658AC(void *);
    extern void fn_80063B2C(float *, float, float, float);
    extern void fn_80063C74(void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *child = *(unsigned char **)(a + 0x1070);
    unsigned int alpha;

    switch (a[0x92]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) {
            fn_800FE8D8(*(void **)(a + 0x1068), 1, 0, 0, 0);
            fn_800FE8D8(*(void **)(a + 0x106C), 1, 0, 0, 0);
            fn_800FE8D8(*(void **)(a + 0x1078), 1, 0, 0, 0);
            fn_800FE8D8(*(void **)(a + 0x1074), 1, 2, 0, 0);
            *(unsigned int *)(a + 0xA14) |= 0x40000000;
        } else {
            fn_800FE8D8(*(void **)(a + 0x1068), 1, 2, 0, 0);
            fn_800FE8D8(*(void **)(a + 0x106C), 1, 2, 0, 0);
            fn_800FE8D8(*(void **)(a + 0x1078), 1, 2, 0, 0);
            fn_800FE8D8(*(void **)(a + 0x1074), 1, 2, 0, 0);
        }
        fn_80129E1C(actor, 16, 0);
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)
            *(short *)(a + 0xA2) = 0;
        else
            *(short *)(a + 0xA2) = 1;
        *(float *)(a + 0xA4) = lbl_801FB3F8[0];
        a[0x92]++;
        break;
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000)
            *(float *)(a + 0xA4) = lbl_801FB3FC[0];
        *(float *)(a + 0xA4) += lbl_8033810C;
        if ((*(unsigned int *)(a + 0xA14) & 0x40000000) &&
            (*(float *)(a + 0xA4) >= lbl_801FB3FC[0] ||
             ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) && *(short *)(a + 0xA2)))) {
            fn_800FE8D8(*(void **)(a + 0x1068), 1, 0, 0, 0);
            fn_800FE8D8(*(void **)(a + 0x106C), 1, 0, 0, 0);
            fn_800FE8D8(*(void **)(a + 0x1078), 1, 0, 0, 0);
            fn_800FE8D8(*(void **)(a + 0x1074), 1, 2, 0, 0);
            *(short *)(a + 0x9B4) = fn_80005378(2, -1, lbl_801FB400[0]);
            *(float *)(a + 0xA4) = lbl_801FB3F8[0];
            a[0x92]++;
        }
        break;
    case 2:
        *(unsigned int *)(a + 0x8C) |= 0x10;
        a[0x276] = a[0x275] = (int)(lbl_801FB408[0] -
            *(float *)(a + 0xA4) * lbl_801FB404[0] / lbl_801FB3FC[0]);
        *(float *)(a + 0xA4) += lbl_8033810C;
        if (*(float *)(a + 0xA4) >= lbl_801FB3FC[0] ||
            ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) && *(short *)(a + 0xA2))) {
            *(unsigned int *)(a + 0x8C) |= 0x10;
            a[0x276] = a[0x275] = 64;
            fn_800658AC(actor);
            fn_80005378(2, 30, lbl_801FB40C[0]);
            fn_80063B2C((float *)child, 360.0f, 20.0f, 5.0f);
            fn_80063B2C((float *)child, 300.0f, 15.0f, 4.0f);
            fn_80063B2C((float *)child, 240.0f, 10.0f, 3.0f);
            fn_80063B2C((float *)child, 180.0f, 5.0f, 2.0f);
            fn_80063B2C((float *)child, 120.0f, 1.0f, 1.0f);
            fn_80063B2C((float *)child, 120.0f, -3.0f, 2.0f);
            fn_80063C74(actor);
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)
                fn_80129E1C(actor, 14, 0);
            else
                fn_80129E1C(actor, 12, 0);
            a[0x92]++;
        }
        break;
    case 3:
        *(float *)(child + 0x68) -= lbl_8033810C * lbl_801FB448[0];
        if (*(float *)(child + 0x68) <= lbl_801FB44C[0]) {
            *(float *)(child + 0x68) = lbl_801FB44C[0];
            *(float *)(a + 0xA4) = lbl_801FB3F8[0];
            a[0x92]++;
        }
        break;
    case 4:
        *(unsigned int *)(a + 0x8C) |= 0x10;
        alpha = a[0x275];
        alpha += 48;
        if (alpha > 255)
            alpha = 255;
        a[0x276] = a[0x275] = alpha;
        *(float *)(a + 0xA4) += lbl_8033810C;
        if (*(float *)(a + 0xA4) >= lbl_801FB414[0]) {
            a[0x92]++;
            a[0x274] = 255;
            a[0x275] = 255;
            a[0x276] = 255;
            *(unsigned int *)(a + 0x8C) &= ~0x10u;
        }
        break;
    case 5:
        *(float *)(child + 0x68) += lbl_8033810C * lbl_801FB424[0];
        if (*(float *)(child + 0x68) >= lbl_801FB3F8[0]) {
            *(float *)(child + 0x68) = lbl_801FB3F8[0];
            *(float *)(a + 0x9D8) = lbl_801FB3FC[0];
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80062D14(void *actor)
{
    extern unsigned char lbl_802C6280[], lbl_8021845C[];
    extern float lbl_8033810C;
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800EA58C(void *, int, float *, int, float);
    extern void fn_800DDA94(void *, void *, int);
    extern void fn_800DDAF0(void *, void *, int);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    struct Flags { unsigned char pad[0x8C]; unsigned int value; };
    struct Flags *flags = actor;
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;
    struct Vec { float x, y, z; } position;
    unsigned int alpha;
    int fade;
    void *effect;

    switch (a[0x92]) {
    case 0:
        a[0x92]++;
        *(float *)(a + 0xA4) = 0.0f;
        *(float *)(a + 0xA8) = 0.0f;
        *(float *)(a + 0xAC) = 0.0f;
        break;
    case 1:
        *(float *)(a + 0xAC) -= 1.0f;
        if (*(float *)(a + 0xAC) <= 0.0f) {
            *(float *)(a + 0xAC) = 84.0f;
            fn_80129E1C(actor, 1, 0);
        }
        {
            /* Keep float setup after the direction input without emitting instructions. */
            register float limit = 0.0f;
            register int direction asm("r4") = 0;
            asm("" : "+f"(limit) : "r"(direction));
            fn_800EA58C(*(void **)(a + 0x1060), direction, (float *)(*(unsigned char **)(a + 0x1060) + 0xAC), 6, limit);
        }
        {
            register float limit = 0.0f;
            register int direction asm("r4") = 0;
            asm("" : "+f"(limit) : "r"(direction));
            fn_800EA58C(*(void **)(a + 0x1064), direction, (float *)(*(unsigned char **)(a + 0x1064) + 0xAC), 6, limit);
        }
        *(float *)(a + 0x6C) -= 0.0052359881810843945f;
        if (*(float *)(a + 0x6C) < -0.3490658700466156f)
            *(float *)(a + 0x6C) = -0.3490658700466156f;
        *(float *)(a + 0xA8) -= lbl_8033810C;
        if (*(float *)(a + 0xA8) <= 1.1920928955078125e-07f) {
            *(float *)(a + 0xA8) = 5.0f;
            position = *(struct Vec *)(a + 0x19C);
            effect = fn_800C513C(0x128, 0, (float *)&position);
            if (effect)
                fn_800C52FC(effect, 0x8000, 0xF0, 2, 0.9599999785423279f, 2, 10.0f, 0.05999999865889549f, 0.0f);
        }
        fade = (int)(255.0f - *(float *)(a + 0xA4) * 191.0f / 60.0f);
        flags->value |= 0x10;
        a[0x276] = a[0x275] = fade;
        *(float *)(a + 0xA4) += lbl_8033810C;
        if (*(float *)(a + 0xA4) >= 60.0f) {
            fn_80129E1C(actor, 2, 0);
            *(float *)(a + 0x6C) = 0.0f;
            *(float *)(a + 0xA4) = 0.0f;
            a[0x92]++;
        }
        break;
    case 2:
        fn_800EA58C(*(void **)(a + 0x1060), 0, (float *)(*(unsigned char **)(a + 0x1060) + 0xAC), 6, 0.0f);
        fn_800EA58C(*(void **)(a + 0x1064), 0, (float *)(*(unsigned char **)(a + 0x1064) + 0xAC), 6, 0.0f);
        if (*(float *)(a + 0x70) > 1.5707963705062866f)
            *(float *)(a + 0x68) -= lbl_8033810C * 14.0f;
        else
            *(float *)(a + 0x68) += lbl_8033810C * 14.0f;
        *(float *)(a + 0x6C) += 0.0872664675116539f;
        if (*(float *)(a + 0x6C) > 0.0f)
            *(float *)(a + 0x6C) = 0.0f;
        fn_800DDA94(actor, lbl_8021845C, 1);
        fn_800DDAF0(actor, lbl_8021845C, 1);
        *(float *)(a + 0xA4) += lbl_8033810C;
        if (*(float *)(a + 0xA4) >= 30.0f) {
            *(float *)(a + 0xA4) = 14.0f;
            fn_80129E1C(actor, 3, 0);
            a[0x92]++;
            *(float *)(a + 0x6C) = 0.0f;
        }
        break;
    case 3:
        fn_800EA58C(*(void **)(a + 0x1060), 0, (float *)(*(unsigned char **)(a + 0x1060) + 0xAC), 6, 2.0f);
        fn_800EA58C(*(void **)(a + 0x1064), 0, (float *)(*(unsigned char **)(a + 0x1064) + 0xAC), 6, 2.0f);
        if (*(float *)(a + 0x70) > 1.5707963705062866f)
            *(float *)(a + 0x68) -= *(float *)(a + 0xA4) * lbl_8033810C;
        else
            *(float *)(a + 0x68) += *(float *)(a + 0xA4) * lbl_8033810C;
        flags->value |= 0x10;
        alpha = a[0x275];
        alpha += 0x30;
        if (alpha > 255)
            alpha = 255;
        a[0x276] = a[0x275] = alpha;
        *(float *)(a + 0xA4) -= lbl_8033810C;
        if (*(float *)(a + 0xA4) <= 0.0f) {
            flags->value &= ~0x10u;
            a[0x274] = 255;
            a[0x275] = 255;
            a[0x276] = 255;
            *(float *)(a + 0x9DC) = 120.0f;
            fn_800FE8C0(actor, 1, 0);
            return;
        }
        break;
    }
    *(float *)(a + 0x70) += fn_800E9358(a + 0x60, player + 0x60,
        *(float *)(a + 0x70), lbl_8033810C * 0.0017453293548896909f);
    while (*(float *)(a + 0x70) >= 3.1415927410125732f)
        *(float *)(a + 0x70) -= 6.2831854820251465f;
    while (*(float *)(a + 0x70) <= -3.1415927410125732f)
        *(float *)(a + 0x70) += 6.2831854820251465f;
}

void fn_8006321C(void *actor)
{
    extern unsigned char lbl_802C6280[], lbl_8021845C[];
    extern float lbl_8033810C;
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800EA58C(void *, int, float *, int, float);
    extern void fn_800DDA94(void *, void *, int);
    extern void fn_800DDAF0(void *, void *, int);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E9510(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    struct Flags { unsigned char pad[0x8C]; unsigned int value; };
    struct Flags *flags = actor;
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;
    struct Vec { float x, y, z; } position;
    unsigned int alpha;
    void *effect;
    float angle, turn, step;

    switch (a[0x92]) {
    case 0:
        fn_800FE8D8(*(void **)(a + 0x1068), 1, 0, 0, 0);
        fn_800FE8D8(*(void **)(a + 0x106C), 1, 0, 0, 0);
        fn_80129E1C(actor, 8, 0);
        *(float *)(a + 0xA4) = 0.0f;
        *(float *)(a + 0xA8) = 0.0f;
        a[0x92]++;
        break;
    case 1:
        alpha = (int)(255.0f - *(float *)(a + 0xA4) * 191.0f / 60.0f);
        flags->value |= 0x10;
        a[0x276] = a[0x275] = alpha;
        step = lbl_8033810C;
        *(float *)(a + 0x70) -= step * 0.034906585f;
        *(float *)(a + 0xA4) += step;
        if (*(float *)(a + 0xA4) >= 60.0f) {
            a[0x92]++;
            *(float *)(a + 0x6C) = 0.0f;
            *(float *)(a + 0xA4) = 0.0f;
            *(float *)(a + 0xAC) = 0.0f;
        }
        break;
    case 2:
        fn_800EA58C(*(void **)(a + 0x1060), 0, (float *)(*(unsigned char **)(a + 0x1060) + 0xAC), 6, 0.0f);
        fn_800EA58C(*(void **)(a + 0x1064), 1, (float *)(*(unsigned char **)(a + 0x1064) + 0xAC), 6, 0.0f);
        fn_800DDA94(actor, lbl_8021845C, 1);
        fn_800DDAF0(actor, lbl_8021845C, 1);
        turn = lbl_8033810C * 0.5235988f;
        *(float *)(a + 0x70) += turn;
        *(float *)(a + 0xAC) -= turn;
        if (*(float *)(a + 0xAC) <= 0.0f) {
            *(float *)(a + 0xAC) = 6.2831855f;
            fn_80129E1C(actor, 9, 0);
        }
        *(float *)(a + 0xA8) -= lbl_8033810C;
        if (*(float *)(a + 0xA8) <= 0.00000011920929f) {
            *(float *)(a + 0xA8) = 5.0f;
            position = *(struct Vec *)(a + 0x19C);
            effect = fn_800C513C(0x128, 0, (float *)&position);
            if (effect)
                fn_800C52FC(effect, 0x8000, 0xF0, 2, 0.96f, 2, 10.0f, 0.06f, 0.0f);
        }
        *(float *)(a + 0xA4) += lbl_8033810C;
        if (*(float *)(a + 0xA4) >= 30.0f)
            a[0x92]++;
        break;
    case 3:
        fn_800EA58C(*(void **)(a + 0x1060), 0, (float *)(*(unsigned char **)(a + 0x1060) + 0xAC), 6, 2.0f);
        fn_800EA58C(*(void **)(a + 0x1064), 1, (float *)(*(unsigned char **)(a + 0x1064) + 0xAC), 6, 2.0f);
        *(unsigned int *)(a + 0x8C) |= 0x10;
        alpha = a[0x275];
        alpha += 0x30;
        if (alpha > 255)
            alpha = 255;
        a[0x276] = a[0x275] = alpha;
        *(float *)(a + 0x70) += fn_800E9358(a + 0x60, player + 0x60, *(float *)(a + 0x70), lbl_8033810C * 0.06981317f);
        while (*(float *)(a + 0x70) >= 3.1415927f)
            *(float *)(a + 0x70) -= 6.2831855f;
        while (*(float *)(a + 0x70) <= -3.1415927f)
            *(float *)(a + 0x70) += 6.2831855f;
        angle = fn_800E9510(actor, player);
        if (angle > -0.017453292f && angle < 0.017453292f) {
            *(unsigned int *)(a + 0x8C) &= ~0x10u;
            a[0x274] = 255;
            a[0x275] = 255;
            a[0x276] = 255;
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_8006364C(void *actor)
{
    extern int fn_8019D630(void);
    extern void fn_800FE8C0(void *, int, int);
    extern float lbl_8033810C;
    struct Actor6364C {
        unsigned char pad0[0x74];
        float angle;
        unsigned char pad78[0x92 - 0x78];
        unsigned char state;
        unsigned char pad93[0xA4 - 0x93];
        float timer;
    };
    struct Actor6364C *a = actor;
    signed char random;

    switch (a->state) {
    case 0:
        a->state++;
        a->timer = 0.0f;
        break;
    case 1:
        random = fn_8019D630();
        random %= 20;
        a->angle = (float)random * 3.1415927f / 180.0f;
        a->timer += lbl_8033810C;
        if (a->timer >= 5.0f) {
            a->angle = 0.0f;
            a->timer = 0.0f;
            a->state++;
        }
        break;
    case 2:
        a->timer += lbl_8033810C;
        if (a->timer >= 10.0f)
            fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_8006379C(void *actor)
{
    extern float lbl_8033810C;
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80192B94(void);
    extern int fn_8019D630(void);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *child = *(unsigned char **)(a + 0x1068);
    int kind, count;
    float position[3];
    float matrix[12];
    float angle;
    void *spawned;

    switch (a[0x92]) {
    case 0:
        fn_800FE8D8(child, 1, 0, 0, 0);
        fn_800FE8D8(*(void **)(a + 0x106C), 1, 0, 0, 0);
        fn_800FE8D8(*(void **)(a + 0x1078), 1, 2, 0, 0);
        fn_800FE8D8(*(void **)(a + 0x1074), 1, 1, 0, 0);
        *(unsigned int *)(a + 0xA14) &= ~0x10000000u;
        fn_80129E1C(actor, 10, 0);
        ++a[0x92];
        break;
    case 1:
        if (*(unsigned int *)(a + 0xA14) & 0x10000000) {
            *(short *)(a + 0x9C) = 0;
            *(float *)(a + 0xA4) = 0.0f;
            ++a[0x92];
        }
        break;
    case 2:
        if (a[0x94] == 0x17) {
            kind = fn_80192B94();
            count = 5;
        } else {
            kind = 15;
            count = 3;
        }
        *(float *)(a + 0xA4) -= lbl_8033810C;
        if (*(float *)(a + 0xA4) <= 0.0f) {
            position[0] = 0.0f;
            position[1] = 0.0f;
            position[2] = -50.0f;
            fn_801C85D8(matrix, 'y', *(float *)(child + 0x70) + *(float *)(a + 0x70));
            fn_801C8A50(matrix, position, position);
            position[0] += *(float *)(child + 0x60) + *(float *)(a + 0x60);
            position[1] += *(float *)(child + 0x64) + *(float *)(a + 0x64) + 60.0f;
            position[2] += *(float *)(child + 0x68) + *(float *)(a + 0x68);
            if (fn_8019D630() & 1)
                angle = 3.1415927f;
            else
                angle = 0.0f;
            spawned = fn_8009F3C4(-1, 0x6B707, kind, 0, angle, 255,
                position[0], position[1], position[2], 0x100501, 255, 0);
            if (spawned) {
                fn_800FE8D8(spawned, 1, 20, 4, 0);
                fn_80129E1C(actor, 17, 0);
                fn_80129E1C(actor, 18, 0);
            }
            ++*(short *)(a + 0x9C);
            *(float *)(a + 0xA4) = 10.0f;
        }
        if (*(short *)(a + 0x9C) >= count) {
            *(float *)(a + 0xA4) = 0.0f;
            ++a[0x92];
        }
        break;
    case 3:
        *(float *)(a + 0xA4) += lbl_8033810C;
        if (*(float *)(a + 0xA4) >= 20.0f) {
            *(float *)(a + 0x9E0) = 240.0f;
            *(float *)(a + 0x9D8) = 60.0f;
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80063AB4(void *actor)
{
    extern float fn_800E9510(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FB534[];
    extern const float lbl_801FB538[];
    float angle = fn_800E9510(actor, lbl_802C6280);

    if (!(angle > lbl_801FB534[0]) || !(angle < lbl_801FB538[0])) {
        fn_800FE8C0(actor, 1, 2);
    } else {
        fn_800FE8C0(actor, 1, 4);
    }
}

void fn_80063B2C(float *matrix, float distance, float speed, float scale)
{
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern const float lbl_801FB53C[], lbl_801FB540[], lbl_801FB544[];
    float vector[3];
    float rotation[3][4];
    unsigned char *effect;

    vector[0] = lbl_801FB53C[0];
    vector[1] = lbl_801FB53C[0];
    vector[2] = distance;
    fn_801C8A50(matrix, vector, vector);
    __builtin_memcpy(rotation, matrix, sizeof(rotation));
    rotation[0][3] = lbl_801FB53C[0];
    rotation[1][3] = lbl_801FB53C[0];
    rotation[2][3] = lbl_801FB53C[0];
    effect = fn_800C513C(0x128, 0, vector);
    if (effect) {
        fn_800C52FC(effect, 0x8000, 0xF0, 2, lbl_801FB540[0], 2, scale, lbl_801FB544[0], lbl_801FB53C[0]);
        vector[0] = lbl_801FB53C[0];
        vector[1] = lbl_801FB53C[0];
        vector[2] = speed;
        fn_801C8A50(&rotation[0][0], vector, vector);
        *(float *)(effect + 0x58) = vector[0];
        *(float *)(effect + 0x5C) = vector[1];
        *(float *)(effect + 0x60) = vector[2];
    }
}

void fn_80063C74(void *actor)
{
    extern const float lbl_801FB548[], lbl_801FB54C[], lbl_801FB550[];
    extern const float lbl_801FB554[], lbl_801FB558[], lbl_801FB55C[];
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern float fn_800E9124(float *, float *);
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    struct Vec { float x, y, z; } position, angle;
    float matrix[12];
    struct Vec offset, old_position, rotation;
    unsigned char *a = actor;
    unsigned char *child = *(unsigned char **)(a + 0x106C);
    unsigned char *spawned;
    int kind;

    angle.x = lbl_801FB548[0];
    angle.y = *(float *)(a + 0x70) + *(float *)(*(unsigned char **)(a + 0x1068) + 0x70);
    angle.z = lbl_801FB548[0];
    position.x = lbl_801FB548[0];
    position.y = *(float *)(a + 0x64);
    position.z = *(float *)(a + 0x68);
    offset.x = lbl_801FB548[0];
    offset.y = lbl_801FB54C[0];
    offset.z = lbl_801FB550[0];
    rotation = *(struct Vec *)(a + 0x6C);
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, (float *)&offset, (float *)&offset);
    fn_801C8C60((float *)&offset, (float *)&position, (float *)&position);
    offset.x = lbl_801FB548[0];
    offset.y = lbl_801FB554[0];
    offset.z = lbl_801FB558[0];
    rotation = angle;
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, (float *)&offset, (float *)&offset);
    fn_801C8C60((float *)&offset, (float *)&position, (float *)&position);
    kind = 0xD6;
    if (a[0x94] == 0x17)
        kind = 0x2F;
    spawned = fn_8009F4E8(-1, 0x162017, kind, 1, angle.y, 255,
        position.x, position.y, position.z, 0x202, 255, 0);
    if (spawned) {
        *(float *)(spawned + 0x6C) = *(float *)(child + 0x6C);
        *(float *)(spawned + 0x70) = angle.y;
        *(float *)(spawned + 0x74) = lbl_801FB548[0];
        *(void **)(spawned + 0x7A4) = actor;
        offset.x = lbl_801FB548[0];
        offset.y = lbl_801FB548[0];
        offset.z = lbl_801FB55C[0];
        rotation = *(struct Vec *)(spawned + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)&offset, (float *)&offset);
        old_position = *(struct Vec *)(spawned + 0x60);
        *(float *)(spawned + 0x60) += offset.x;
        *(float *)(spawned + 0x64) += offset.y;
        *(float *)(spawned + 0x68) += offset.z;
        *(float *)(spawned + 0x6C) = -fn_800E9124((float *)&old_position, (float *)(spawned + 0x60));
        *(float *)(spawned + 0x70) = lbl_801FB548[0];
        *(float *)(spawned + 0x74) = lbl_801FB548[0];
    }
}

void fn_80063ED0(void *parent, void *child) {
}

void fn_80063ED4(void *actor, void *state)
{
    extern float fn_800E93E8(float, float, float);
    extern float lbl_8033810C;
    extern const float lbl_801FB560[], lbl_801FB564[], lbl_801FB568[];
    extern const float lbl_801FB56C[], lbl_801FB570[];
    unsigned char *a = actor;
    unsigned char *s = state;

    *(float *)(s + 0x70) += fn_800E93E8(*(float *)(a + 0x70),
        lbl_801FB564[0], lbl_8033810C * lbl_801FB560[0]);
    while (*(float *)(s + 0x70) >= lbl_801FB568[0])
        *(float *)(s + 0x70) -= lbl_801FB56C[0];
    while (*(float *)(s + 0x70) <= lbl_801FB570[0])
        *(float *)(s + 0x70) += lbl_801FB56C[0];
}

void fn_80063F98(void *actor, void *state)
{
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E91BC(void *, void *);
    extern float lbl_8033810C;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FB574[], lbl_801FB578[], lbl_801FB57C[];
    extern const float lbl_801FB580[], lbl_801FB584[], lbl_801FB588[];
    unsigned char *a = actor;
    unsigned char *s = state;
    unsigned char *player = lbl_802C6280;
    float angle;

    if (s[0x92] == 0) {
        fn_80129E1C(actor, 6, 0);
        s[0x92]++;
    }
    *(float *)(s + 0x70) += fn_800E9358(a + 0x60, player + 0x60,
        *(float *)(s + 0x70) + *(float *)(a + 0x70),
        lbl_8033810C * lbl_801FB574[0]);
    while (*(float *)(s + 0x70) >= lbl_801FB578[0])
        *(float *)(s + 0x70) -= lbl_801FB57C[0];
    while (*(float *)(s + 0x70) <= lbl_801FB580[0])
        *(float *)(s + 0x70) += lbl_801FB57C[0];
    *(unsigned int *)(a + 0xA14) &= ~0x40000000u;
    angle = fn_800E91BC(a + 0x60, player + 0x60) -
        (*(float *)(a + 0x70) + *(float *)(s + 0x70));
    while (angle >= lbl_801FB578[0])
        angle -= lbl_801FB57C[0];
    while (angle <= lbl_801FB580[0])
        angle += lbl_801FB57C[0];
    if (angle > lbl_801FB584[0] && angle < lbl_801FB588[0])
        *(unsigned int *)(a + 0xA14) |= 0x40000000u;
}

void fn_80064150(void *actor, void *state)
{
    extern void fn_8019CE70(void *);
    extern void fn_800EA618(void *, void *, int);
    extern float lbl_8033810C;
    extern const float lbl_801FB58C[], lbl_801FB590[], lbl_801FB594[];
    extern const float lbl_801FB598[], lbl_801FB59C[], lbl_801FB5A0[];
    extern const float lbl_801FB5A4[];
    extern const float lbl_801FB5A8[];
    unsigned char *a = actor;
    struct State {
        float matrix[12];
        unsigned char pad30[0x30];
        float x, y, z, rx, ry, rz;
        unsigned char pad78[0x14];
        unsigned int flags;
        unsigned char pad90[2];
        unsigned char phase;
        unsigned char pad93[0x11];
        float fade;
        unsigned char padA8[0x1CF];
        unsigned char alpha;
        unsigned char pad278[0x8C];
        void *entry;
        unsigned char pad308[0x4E4];
        float velocity;
    };
    struct State *s = state;

    switch (s->phase) {
    case 0:
        if (s->entry) {
            s->entry = 0;
            fn_8019CE70(s->entry);
        }
        s->flags |= 0x10;
        s->alpha = 255;
        s->x = s->matrix[3];
        s->y = s->matrix[7];
        s->z = s->matrix[11];
        s->rx = lbl_801FB58C[0];
        s->ry = s->ry + *(float *)(a + 0x70);
        s->rz = lbl_801FB58C[0];
        fn_800EA618((unsigned char *)s + 0x250, 0, -2);
        s->fade = lbl_801FB58C[0];
        s->velocity = lbl_801FB590[0];
        s->phase++;
        break;
    case 1:
        s->velocity -= lbl_8033810C * lbl_801FB594[0];
        if (s->velocity < lbl_801FB598[0])
            s->velocity = lbl_801FB598[0];
        s->y += s->velocity * lbl_8033810C;
        s->rx += lbl_8033810C * lbl_801FB59C[0] * lbl_801FB5A0[0] / lbl_801FB5A4[0];
        s->fade += lbl_8033810C + lbl_8033810C;
        s->alpha = (int)(lbl_801FB5A8[0] - s->fade);
        if (s->alpha <= 16)
            s->flags &= ~4u;
        break;
    }
}

void fn_800642E8(void *parent, void *child) {
}

void fn_800642EC(void *actor, void *state)
{
    extern float fn_800E9408(float, float, float);
    extern float lbl_8033810C;
    extern const float lbl_801FB5AC[], lbl_801FB5B0[], lbl_801FB5B4[];
    extern const float lbl_801FB5B8[], lbl_801FB5BC[], lbl_801FB5C0[];
    unsigned char *a = actor;
    unsigned char *s = state;
    unsigned char *linked = *(unsigned char **)(a + 0x1070);

    *(float *)(s + 0x6C) += fn_800E9408(*(float *)(s + 0x6C),
        lbl_801FB5B0[0], lbl_8033810C * lbl_801FB5AC[0]);
    while (*(float *)(s + 0x6C) >= lbl_801FB5B4[0])
        *(float *)(s + 0x6C) -= lbl_801FB5B8[0];
    while (*(float *)(s + 0x6C) <= lbl_801FB5BC[0])
        *(float *)(s + 0x6C) += lbl_801FB5B8[0];
    *(float *)(linked + 0x68) += lbl_8033810C * lbl_801FB5C0[0];
    if (*(float *)(linked + 0x68) >= lbl_801FB5B0[0])
        *(float *)(linked + 0x68) = lbl_801FB5B0[0];
}

void fn_800643E4(void *actor, void *state)
{
    extern unsigned char lbl_802C6280[];
    extern float lbl_8033810C;
    extern const float lbl_801FB5C4[], lbl_801FB5C8[], lbl_801FB5CC[], lbl_801FB5D0[];
    extern const float lbl_801FB5D4[], lbl_801FB5D8[], lbl_801FB5DC[], lbl_801FB5E0[];
    extern const float lbl_801FB5E4[], lbl_801FB5E8[], lbl_801FB5EC[];
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E9124(float *, float *);
    extern float fn_800E9408(float, float, float);
    unsigned char *a = actor;
    unsigned char *s = state;
    unsigned char *player = lbl_802C6280;
    unsigned char *other = *(unsigned char **)(a + 0x1070);
    unsigned char *linked = *(unsigned char **)(a + 0x1068);
    struct Vec { float x, y, z; } from, to;
    float angle;

    if (s[0x92] == 0) {
        fn_80129E1C(actor, 7, 0);
        s[0x92]++;
    }
    from.x = *(float *)(s + 0x60) + *(float *)(linked + 0x60) + *(float *)(a + 0x60);
    from.y = *(float *)(s + 0x64) + *(float *)(linked + 0x64) + *(float *)(a + 0x64);
    from.z = *(float *)(s + 0x68) + *(float *)(linked + 0x68) + *(float *)(a + 0x68);
    to = *(struct Vec *)(player + 0x60);
    to.y += *(float *)(*(unsigned char **)(player + 0x84) + 0x64);
    angle = fn_800E9124((float *)&from, (float *)&to);
    if (angle >= lbl_801FB5C4[0])
        angle = lbl_801FB5C8[0] - angle;
    if (angle <= lbl_801FB5CC[0])
        angle = lbl_801FB5D0[0] - angle;
    if (angle < lbl_801FB5D4[0])
        angle = lbl_801FB5D4[0];
    if (angle > lbl_801FB5D8[0])
        angle = lbl_801FB5D8[0];
    *(float *)(s + 0x6C) += fn_800E9408(*(float *)(s + 0x6C), -angle,
        lbl_8033810C * lbl_801FB5DC[0]);
    *(unsigned int *)(a + 0xA14) &= ~0x20000000u;
    angle += *(float *)(s + 0x6C);
    while (angle >= lbl_801FB5C8[0])
        angle -= lbl_801FB5E0[0];
    while (angle <= lbl_801FB5D0[0])
        angle += lbl_801FB5E0[0];
    if (angle > lbl_801FB5E4[0] && angle < lbl_801FB5E8[0])
        *(unsigned int *)(a + 0xA14) |= 0x20000000u;
    *(float *)(other + 0x68) += lbl_8033810C * lbl_801FB5EC[0];
    if (*(float *)(other + 0x68) >= lbl_801FB5D4[0])
        *(float *)(other + 0x68) = lbl_801FB5D4[0];
}

void fn_80064634(void *actor, void *state)
{
    extern void fn_8019CE70(void *);
    extern void fn_800EA618(void *, void *, int);
    extern float lbl_8033810C;
    extern const float lbl_801FB5F0[], lbl_801FB5F4[], lbl_801FB5F8[];
    extern const float lbl_801FB5FC[], lbl_801FB600[], lbl_801FB604[];
    extern const float lbl_801FB608[], lbl_801FB60C[], lbl_801FB610[];
    extern const float lbl_801FB614[];
    unsigned char *a = actor;
    struct State {
        float matrix[12];
        unsigned char pad30[0x30];
        float x, y, z, rx, ry, rz;
        unsigned char pad78[0x14];
        unsigned int flags;
        unsigned char pad90[2];
        unsigned char phase;
        unsigned char pad93[0x11];
        float fade;
        unsigned char padA8[0x1CF];
        unsigned char alpha;
        unsigned char pad278[0x8C];
        void *entry;
        unsigned char pad308[0x4E4];
        float velocity;
    };
    struct State *s = state;
    unsigned char *other = *(unsigned char **)(a + 0x1070);
    unsigned char *linked = *(unsigned char **)(a + 0x1068);

    switch (s->phase) {
    case 0:
        if (s->entry) {
            s->entry = 0;
            fn_8019CE70(s->entry);
        }
        s->flags |= 0x10;
        s->alpha = 255;
        other[0x277] = 255;
        *(unsigned int *)(other + 0x8C) |= 0x10;
        s->x = s->matrix[3];
        s->y = s->matrix[7];
        s->z = s->matrix[11];
        s->rx = lbl_801FB5F0[0];
        s->ry = s->ry + *(float *)(linked + 0x70) + *(float *)(a + 0x70);
        s->rz = lbl_801FB5F0[0];
        fn_800EA618((unsigned char *)s + 0x250, 0, -2);
        s->fade = lbl_801FB5F0[0];
        s->velocity = lbl_801FB5F4[0];
        s->phase++;
        break;
    case 1:
        s->velocity -= lbl_8033810C * lbl_801FB5F8[0];
        if (s->velocity < lbl_801FB5FC[0])
            s->velocity = lbl_801FB5FC[0];
        s->y += s->velocity * lbl_8033810C;
        if (s->ry < lbl_801FB600[0] && s->ry > lbl_801FB604[0])
            s->z += lbl_801FB608[0];
        else
            s->z -= lbl_801FB608[0];
        s->rx += lbl_8033810C * lbl_801FB608[0] * lbl_801FB60C[0] / lbl_801FB610[0];
        s->fade += lbl_8033810C + lbl_8033810C;
        s->alpha = (int)(lbl_801FB614[0] - s->fade);
        other[0x277] = s->alpha;
        if (s->alpha <= 16)
            s->flags &= ~4u;
        break;
    }
}

void fn_80064840(void* controller, void* actor)
{
}

void fn_80064844(void *actor, void *state)
{
    extern float fn_800E93E8(float, float, float);
    extern float lbl_8033810C;
    extern const float lbl_801FB618[], lbl_801FB61C[], lbl_801FB620[];
    extern const float lbl_801FB624[], lbl_801FB628[];
    unsigned char *a = actor;
    unsigned char *s = state;

    *(float *)(s + 0x70) += fn_800E93E8(
        *(float *)(*(unsigned char **)(a + 0x1068) + 0x64) + *(float *)(a + 0x64),
        lbl_801FB61C[0], lbl_8033810C * lbl_801FB618[0]);
    while (*(float *)(s + 0x70) >= lbl_801FB620[0])
        *(float *)(s + 0x70) -= lbl_801FB624[0];
    while (*(float *)(s + 0x70) <= lbl_801FB628[0])
        *(float *)(s + 0x70) += lbl_801FB624[0];
}

void fn_80064914(void *actor, void *state)
{
    extern float fn_800E9358(void *, void *, float, float);
    extern float lbl_8033810C;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FB62C[], lbl_801FB630[], lbl_801FB634[];
    extern const float lbl_801FB638[];
    unsigned char *a = actor;
    unsigned char *s = state;
    unsigned char *player = lbl_802C6280;

    *(float *)(s + 0x70) += fn_800E9358(a + 0x60, player + 0x60,
        *(float *)(s + 0x70) + *(float *)(*(unsigned char **)(a + 0x1068) + 0x70) + *(float *)(a + 0x70),
        lbl_8033810C * lbl_801FB62C[0]);
    while (*(float *)(s + 0x70) >= lbl_801FB630[0])
        *(float *)(s + 0x70) -= lbl_801FB634[0];
    while (*(float *)(s + 0x70) <= lbl_801FB638[0])
        *(float *)(s + 0x70) += lbl_801FB634[0];
}

void fn_800649F8(void *actor, void *state)
{
    extern void fn_8019CE70(void *);
    extern void fn_800EA618(void *, void *, int);
    extern float lbl_8033810C;
    extern const float lbl_801FB63C[], lbl_801FB640[], lbl_801FB644[];
    extern const float lbl_801FB648[], lbl_801FB64C[], lbl_801FB650[];
    extern const float lbl_801FB654[], lbl_801FB658[];
    unsigned char *a = actor;
    struct State {
        float matrix[12];
        unsigned char pad30[0x30];
        float x, y, z, rx, ry, rz;
        unsigned char pad78[0x14];
        unsigned int flags;
        unsigned char pad90[2];
        unsigned char phase;
        unsigned char pad93[0x11];
        float fade;
        unsigned char padA8[0x1CF];
        unsigned char alpha;
        unsigned char pad278[0x8C];
        void *entry;
        unsigned char pad308[0x4E4];
        float velocity;
    };
    struct State *s = state;
    unsigned char *linked = *(unsigned char **)(a + 0x1068);

    switch (s->phase) {
    case 0:
        if (s->entry) {
            s->entry = 0;
            fn_8019CE70(s->entry);
        }
        s->flags |= 0x10;
        s->alpha = 255;
        s->x = s->matrix[3];
        s->y = s->matrix[7];
        s->z = s->matrix[11];
        s->rx = lbl_801FB63C[0];
        s->ry = s->ry + *(float *)(linked + 0x70) + *(float *)(a + 0x70);
        s->rz = lbl_801FB63C[0];
        fn_800EA618((unsigned char *)s + 0x250, 0, -2);
        s->fade = lbl_801FB63C[0];
        s->velocity = lbl_801FB640[0];
        s->phase++;
        break;
    case 1:
        s->velocity -= lbl_8033810C * lbl_801FB644[0];
        if (s->velocity < lbl_801FB648[0])
            s->velocity = lbl_801FB648[0];
        s->y += s->velocity * lbl_8033810C;
        s->x -= lbl_801FB64C[0];
        s->rx += lbl_8033810C * lbl_801FB64C[0] * lbl_801FB650[0] / lbl_801FB654[0];
        s->fade += lbl_8033810C + lbl_8033810C;
        s->alpha = (int)(lbl_801FB658[0] - s->fade);
        if (s->alpha <= 16)
            s->flags &= ~4u;
        break;
    }
}

void fn_80064BA8(void* actor, void* state)
{
}

void fn_80064BAC(void *actor, void *state)
{
    extern float lbl_8033810C;
    extern const float lbl_801FB65C[], lbl_801FB660[], lbl_801FB664[];
    extern const float lbl_801FB668[], lbl_801FB66C[];
    unsigned char *a = actor;
    unsigned char *s = state;

    *(float *)(s + 0x6C) -= lbl_8033810C * lbl_801FB65C[0];
    while (*(float *)(s + 0x70) >= lbl_801FB660[0])
        *(float *)(s + 0x70) -= lbl_801FB664[0];
    while (*(float *)(s + 0x70) <= lbl_801FB668[0])
        *(float *)(s + 0x70) += lbl_801FB664[0];
    if (*(float *)(s + 0x6C) <= lbl_801FB66C[0]) {
        *(float *)(s + 0x6C) = lbl_801FB66C[0];
        *(unsigned int *)(a + 0xA14) |= 0x10000000;
    }
}

void fn_80064C68(void *actor, void *state)
{
    extern int fn_80129E1C(void *, int, int);
    extern float lbl_8033810C;
    extern const float lbl_801FB670[], lbl_801FB674[], lbl_801FB678[];
    extern const float lbl_801FB67C[], lbl_801FB680[];
    unsigned char *s = state;

    if (s[0x92] == 0) {
        fn_80129E1C(actor, 11, 0);
        s[0x92]++;
    }
    *(float *)(s + 0x6C) += lbl_8033810C * lbl_801FB670[0];
    while (*(float *)(s + 0x70) >= lbl_801FB674[0])
        *(float *)(s + 0x70) -= lbl_801FB678[0];
    while (*(float *)(s + 0x70) <= lbl_801FB67C[0])
        *(float *)(s + 0x70) += lbl_801FB678[0];
    if (*(float *)(s + 0x6C) >= lbl_801FB680[0])
        *(float *)(s + 0x6C) = lbl_801FB680[0];
}

void fn_80064D60(void *actor, void *state)
{
    extern void fn_8019CE70(void *);
    extern void fn_800EA618(void *, void *, int);
    extern float lbl_8033810C;
    extern const float lbl_801FB684[], lbl_801FB688[], lbl_801FB68C[];
    extern const float lbl_801FB690[], lbl_801FB6A0[], lbl_801FB6A4[];
    extern const float lbl_801FB6A8[], lbl_801FB6AC[];
    extern const float lbl_801FB694[], lbl_801FB698[], lbl_801FB69C[];
    unsigned char *a = actor;
    struct State {
        float matrix[12];
        unsigned char pad30[0x30];
        float x, y, z, rx, ry, rz;
        unsigned char pad78[0x14];
        unsigned int flags;
        unsigned char pad90[2];
        unsigned char phase;
        unsigned char pad93[0x11];
        float fade;
        unsigned char padA8[0x1CF];
        unsigned char alpha;
        unsigned char pad278[0x8C];
        void *entry;
        unsigned char pad308[0x4E4];
        float velocity;
    };
    struct State *s = state;
    unsigned char *linked = *(unsigned char **)(a + 0x1068);

    switch (s->phase) {
    case 0:
        if (s->entry) {
            s->entry = 0;
            fn_8019CE70(s->entry);
        }
        s->flags |= 0x10;
        s->alpha = 255;
        s->x = s->matrix[3];
        s->y = s->matrix[7];
        s->z = s->matrix[11];
        s->rx = lbl_801FB684[0];
        s->ry = s->ry + *(float *)(linked + 0x70) + *(float *)(a + 0x70);
        s->rz = lbl_801FB684[0];
        fn_800EA618((unsigned char *)s + 0x250, 0, -2);
        s->fade = lbl_801FB684[0];
        s->velocity = lbl_801FB688[0];
        s->phase++;
        break;
    case 1:
        s->velocity -= lbl_8033810C * lbl_801FB68C[0];
        if (s->velocity < lbl_801FB690[0])
            s->velocity = lbl_801FB690[0];
        s->y += s->velocity * lbl_8033810C;
        if (s->ry < lbl_801FB694[0] && s->ry > lbl_801FB698[0])
            s->z += lbl_801FB69C[0];
        else
            s->z -= lbl_801FB69C[0];
        s->rx += lbl_8033810C * lbl_801FB6A0[0] * lbl_801FB6A4[0] / lbl_801FB6A8[0];
        s->fade += lbl_8033810C + lbl_8033810C;
        s->alpha = (int)(lbl_801FB6AC[0] - s->fade);
        if (s->alpha <= 16)
            s->flags &= ~4u;
        break;
    }
}

void fn_80064F54(void *actor)
{
    extern void (*lbl_80218520[])(void *);
    extern void (*lbl_80218540[])(void *, void *);
    extern void (*lbl_80218550[])(void *, void *);
    extern void (*lbl_80218560[])(void *, void *);
    extern void (*lbl_80218570[])(void *, void *);
    extern float lbl_8033810C;
    extern void fn_8019D93C(unsigned char *);
    unsigned char *a = actor;
    unsigned char *child;

    lbl_80218520[a[0x91]](a);
    child = *(unsigned char **)(a + 0x1068);
    lbl_80218540[child[0x91]](a, child);
    child = *(unsigned char **)(a + 0x106C);
    lbl_80218550[child[0x91]](a, child);
    child = *(unsigned char **)(a + 0x1078);
    lbl_80218560[child[0x91]](a, child);
    child = *(unsigned char **)(a + 0x1074);
    lbl_80218570[child[0x91]](a, child);

    *(float *)(a + 0x9D8) -= lbl_8033810C;
    if (*(float *)(a + 0x9D8) <= 0.0f)
        *(float *)(a + 0x9D8) = 0.0f;
    *(float *)(a + 0x9DC) -= lbl_8033810C;
    if (*(float *)(a + 0x9DC) <= 0.0f)
        *(float *)(a + 0x9DC) = 0.0f;
    *(float *)(a + 0x9E0) -= lbl_8033810C;
    if (*(float *)(a + 0x9E0) <= 0.0f)
        *(float *)(a + 0x9E0) = 0.0f;
    fn_8019D93C(a);
}

void fn_80065098(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FA450(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8019D960(void *);
    extern unsigned char lbl_802C6280[];
    unsigned char *bytes = actor;
    unsigned char *player = lbl_802C6280;

    bytes[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FA450(player, 1);
    fn_800FE8C0(actor, 1, 0);
    if (*(unsigned int *)(bytes + 0xA14) & 0x08000000) {
        *(unsigned int *)(bytes + 0xA14) &= ~0x08000000;
        fn_800FE8C0(actor, 1, 6);
    } else {
        fn_8019D960(actor);
    }
}

void fn_80065124(void *actor)
{
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_80129D10(int, int);
    extern void fn_800658AC(void *);
    extern void fn_800A3FB8(void *, int);
    extern int fn_8019D630(void);
    extern void (*lbl_80218540[])(void *, void *);
    extern void (*lbl_80218550[])(void *, void *);
    extern void (*lbl_80218560[])(void *, void *);
    extern void (*lbl_80218570[])(void *, void *);
    extern unsigned char *lbl_803381B0;
    struct Vec { float x, y, z; } position;
    unsigned char *a = actor, *child, *effect;

    switch (a[0x91]) {
    case 0:
        fn_800FE8D8(*(void **)(a + 0x1068), 1, 3, 0, 0);
        fn_800FE8D8(*(void **)(a + 0x106C), 1, 3, 0, 0);
        fn_800FE8D8(*(void **)(a + 0x1078), 1, 3, 0, 0);
        fn_800FE8D8(*(void **)(a + 0x1074), 1, 3, 0, 0);
        position = *(struct Vec *)(a + 0x19C);
        position.x += 0.0f;
        position.y += 100.0f;
        position.z += 0.0f;
        effect = fn_800C513C(0x126, 0, (float *)&position);
        if (effect)
            fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 2, 15.0f, 0.0f, 0.0f);
        position = *(struct Vec *)(a + 0x19C);
        position.x += 200.0f;
        position.y += 60.0f;
        position.z += 0.0f;
        effect = fn_800C513C(0x126, 0, (float *)&position);
        if (effect)
            fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 2, 10.0f, 0.0f, 0.0f);
        position = *(struct Vec *)(a + 0x19C);
        position.x += -200.0f;
        position.y += 60.0f;
        position.z += 0.0f;
        effect = fn_800C513C(0x126, 0, (float *)&position);
        if (effect)
            fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 2, 10.0f, 0.0f, 0.0f);
        position = *(struct Vec *)(a + 0x19C);
        position.x += 0.0f;
        position.y += 60.0f;
        position.z += 200.0f;
        effect = fn_800C513C(0x126, 0, (float *)&position);
        if (effect)
            fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 2, 10.0f, 0.0f, 0.0f);
        position = *(struct Vec *)(a + 0x19C);
        position.x += 0.0f;
        position.y += 60.0f;
        position.z += -200.0f;
        effect = fn_800C513C(0x126, 0, (float *)&position);
        if (effect)
            fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 2, 10.0f, 0.0f, 0.0f);
        fn_80129D10(0, 0x71);
        fn_800658AC(actor);
        fn_800A3FB8(actor, 5);
        *(float *)(a + 0xA4) = 0.0f;
        a[0x91]++;
        break;
    case 1:
        child = *(unsigned char **)(a + 0x1068);
        lbl_80218540[child[0x91]](actor, child);
        child = *(unsigned char **)(a + 0x106C);
        lbl_80218550[child[0x91]](actor, child);
        child = *(unsigned char **)(a + 0x1078);
        lbl_80218560[child[0x91]](actor, child);
        child = *(unsigned char **)(a + 0x1074);
        lbl_80218570[child[0x91]](actor, child);
        *(float *)(a + 0xA4) += 1.0f;
        if ((unsigned int)*(float *)(a + 0xA4) %
            (unsigned int)(10.0f / *(float *)(lbl_803381B0 + 0x52478)) == 0) {
            position = *(struct Vec *)(a + 0x19C);
            position.x += 0.0f;
            position.y += 100.0f;
            position.z += 0.0f;
            effect = fn_800C513C(0x128, 0, (float *)&position);
            if (effect) {
                fn_800C52FC(effect, 0, 0xF0, 4, 0.93f, 2, 2.0f, 0.1f, 0.0f);
                *(float *)(effect + 0x40) += (signed char)((signed char)fn_8019D630() % 20);
                *(float *)(effect + 0x48) += (signed char)((signed char)fn_8019D630() % 20);
                *(float *)(effect + 0x5C) += 6.0f;
                if (fn_8019D630() & 1)
                    *(unsigned int *)(effect + 0xD0) |= 4;
            }
        }
        break;
    }
}

void fn_800657A0(void *actor) {
}

extern void (*lbl_80218580[])(void *);

void fn_800657A4(void *actor)
{
    lbl_80218580[((unsigned char *)actor)[0x91]](actor);
}

void fn_800657DC(void *actor) {
}

void fn_800657E0(void *actor)
{
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800EA58C(void *, int, float *, int, float);
    extern float lbl_8033810C;
    extern const float lbl_801FB6FC[];
    extern float lbl_801FB700[];
    unsigned char *a = actor;

    switch (a[0x92]) {
    case 0:
        fn_80129E1C(actor, 0, 5);
        a[0x92]++;
    case 1:
        if (*(float *)(a + 0x70) > lbl_801FB6FC[0])
            *(float *)(a + 0x68) -= lbl_8033810C + lbl_8033810C;
        else
            *(float *)(a + 0x68) += lbl_8033810C + lbl_8033810C;
        fn_800EA58C(*(void **)(a + 0x1060), 0,
            (float *)(*(unsigned char **)(a + 0x1060) + 0xAC), 6, lbl_801FB700[0]);
        fn_800EA58C(*(void **)(a + 0x1064), 0,
            (float *)(*(unsigned char **)(a + 0x1064) + 0xAC), 6, lbl_801FB700[0]);
        break;
    }
}

void fn_800658AC(void *actor)
{
    extern void fn_80005490(int);
    unsigned char *bytes = actor;

    if (*(short *)(bytes + 0x9B4) != -1) {
        fn_80005490(*(short *)(bytes + 0x9B4));
        *(short *)(bytes + 0x9B4) = -1;
    }
}

void fn_800658EC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float lbl_8033810C;
    extern const float lbl_801FB704[], lbl_801FB708[], lbl_801FB70C[];
    extern const float lbl_801FB710[], lbl_801FB714[], lbl_801FB718[];
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;
    unsigned char *other;
    unsigned char *context;
    int active = 0;
    float distance;
    short i;

    if (a[0x90] > 5)
        return;
    distance = func_801B5900(fn_800E90EC(player + 0x60, a + 0x60));
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x38); i++) {
        other = *(unsigned char **)(lbl_803381B0 + 4) + i * 0x1270;
        if ((*(unsigned int *)(other + 0x8C) & 3) == 3 && other != a && other[0x94] == a[0x94]) {
            if (distance > func_801B5900(fn_800E90EC(player + 0x60, other + 0x60)))
                return;
            break;
        }
    }
    active = 0;
    if (distance > lbl_801FB704[0] && distance < lbl_801FB708[0])
        active = 1;
    if (active)
        *(float *)(a + 0x9F4) += lbl_8033810C;
    else
        *(float *)(a + 0x9F4) -= lbl_8033810C;
    if (*(float *)(a + 0x9F4) > lbl_801FB70C[0])
        *(float *)(a + 0x9F4) = lbl_801FB70C[0];
    if (*(float *)(a + 0x9F4) < lbl_801FB710[0])
        *(float *)(a + 0x9F4) = lbl_801FB710[0];
    context = lbl_803381B0;
    *(unsigned int *)(context + 0xA78) |= 0x00800000;
    *(float *)(context + 0x1BC8) = *(float *)(a + 0x9F4) * lbl_801FB714[0] / lbl_801FB70C[0];
    *(float *)(context + 0x1BB4) = *(float *)(a + 0x9F4) * lbl_801FB718[0] / lbl_801FB70C[0];
    *(float *)(context + 0x1BA8) = *(float *)(a + 0x9F4) * lbl_801FB718[0] / lbl_801FB70C[0];
}
