#include "include_asm.h"

void fn_80065A98(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338110;
    extern const float lbl_801FB720[], lbl_801FB724[], lbl_801FB728[], lbl_801FB72C[], lbl_801FB730[], lbl_801FB734[], lbl_801FB738[], lbl_801FB73C[], lbl_801FB740[], lbl_801FB750[], lbl_801FB754[];
    extern const double lbl_801FB748[];
    extern void (*lbl_80218908[])(void *);
    extern unsigned char lbl_80218588[], lbl_802186D8[];
    extern void fn_800686BC(void *);
    extern int fn_80005378(int, int, float);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E9408(float, float, float);
    extern void fn_80068610(void *, float, float);
    extern void fn_80069034(void *);
    extern void fn_800689F4(void *, void *, void *, void *, void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_80068EDC(void *);
    extern void fn_8019C5C0(void *);
    extern void fn_80003568(void);
    extern void fn_800A402C(void *);
    extern void fn_800A3E60(void *, void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    double fabs(double);
    unsigned char *a = actor;

    float time = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int flags = *(unsigned int *)(a + 0xa14);
    lbl_80338110 = time;
    if (flags & 0x20000) {
        if (*(float *)(a + 0x2d4) < *(float *)(a + 0xa0c))
            *(float *)(a + 0x2d4) = *(float *)(a + 0xa0c);
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000)) {
        if (a[0x94] != 0x97)
            *(float *)(a + 0x9e8) = lbl_801FB724[0];
        else
            *(float *)(a + 0x9e8) = lbl_801FB728[0];
        if (*(unsigned int *)(a + 0xa14) & 0x01000000)
            *(float *)(a + 0x9e8) = lbl_801FB720[0];
    } else {
        *(float *)(a + 0x9e8) = lbl_801FB720[0];
    }
    if (a[0x94] == 0x97)
        *(short *)(a + 0x1050) = 100;
    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        a[0x15b] = 0;
    if (a[0x15b] == 0) {
        if (*(unsigned int *)(a + 0x21c) & 1) {
            fn_800686BC(actor);
            *(float *)(a + 0x68) += *(float *)(a + 0x270) * lbl_80338110;
            if (*(float *)(a + 0x64) > *(float *)(a + 0x2e0))
                *(float *)(a + 0x64) = *(float *)(a + 0x2e0);
            if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4)) {
                *(float *)(a + 0x64) = *(float *)(a + 0x2d4);
                *(float *)(a + 0x7ec) = lbl_801FB72C[0];
            }
            *(unsigned int *)(a + 0xa14) &= ~0x08000000u;
            if (!(*(unsigned int *)(a + 0x7a8) & 0x20) &&
                *(float *)(a + 0x64) <= *(float *)(a + 0x2d4)) {
                if (*(float *)(a + 0x64) < *(float *)(a + 0x260)) {
                    fn_80005378(2, 10, lbl_801FB730[0]);
                    fn_80129E1C(actor, 7, 0);
                }
                *(float *)(a + 0x6c) += fn_800E9408(*(float *)(a + 0x6c),
                    lbl_801FB72C[0], lbl_80338110 * lbl_801FB734[0]);
                while (*(float *)(a + 0x6c) >= lbl_801FB738[0])
                    *(float *)(a + 0x6c) -= lbl_801FB73C[0];
                while (*(float *)(a + 0x6c) <= lbl_801FB740[0])
                    *(float *)(a + 0x6c) += lbl_801FB73C[0];
                if (fabs(*(float *)(a + 0x6c)) <= lbl_801FB748[0]) {
                    *(unsigned int *)(a + 0xa14) |= 0x08000000u;
                    fn_80068610(actor, lbl_801FB72C[0], lbl_801FB750[0]);
                    if (*(float *)(a + 0x1cc) - *(float *)(a + 0x6c) > lbl_801FB754[0]) {
                        fn_80005378(2, 10, lbl_801FB730[0]);
                        fn_80129E1C(actor, 7, 0);
                    }
                }
            }
            fn_80069034(actor);
            if (a[0x90] != 0 && a[0x94] != 0x97)
                fn_800689F4(actor, *(void **)(a + 0x1060), *(void **)(a + 0x1068),
                    *(void **)(a + 0x1064), *(void **)(a + 0x106c));
        }
        lbl_80218908[a[0x90]](actor);
    } else if (a[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    fn_80068EDC(actor);
    if (*(int *)(a + 0x7a8) < 0) {
        fn_8019C5C0(*(void **)(a + 0x1060));
        fn_8019C5C0(*(void **)(a + 0x1064));
        fn_8019C5C0(*(void **)(a + 0x1068));
        fn_8019C5C0(*(void **)(a + 0x106c));
        fn_80003568();
        fn_800A402C(actor);
    } else {
        if (a[0x94] != 0x97)
            fn_800A3E60(actor, lbl_80218588, 6);
        else
            fn_800A3E60(actor, lbl_802186D8, 6);
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
        *(float *)(a + 0x9dc) = *(float *)(a + 0x2d4);
    }
}

void fn_80065E50(void *actor)
{
    extern void fn_80061C60(void *);
    extern void fn_800A270C(void *, int);
    extern unsigned char fn_800A3F44(void *, int);
    extern int fn_800A3F1C(void *, int, float);
    extern void fn_80067FD8(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FB758[];
    unsigned char *a = actor;
    unsigned char *collision = a + 0x5e8;
    unsigned char *hit = *(unsigned char **)(collision + 0xc0);

    if (a[0x90] != 3 && *(short *)(collision + 0x102) != 0) {
        *(unsigned int *)(a + 0xa14) &= ~0x10000u;
        if (a[0x830] != 0xff) {
            if (*(unsigned int *)(hit + 0x5c) & 0x10000) {
                if (*(unsigned int *)(hit + 0x38) & 0x08000000) {
                    *(unsigned int *)(a + 0xa14) |= 0x10000;
                    if (a[0x94] == 0x97)
                        fn_80061C60(actor);
                    fn_800A270C(actor, 75);
                    fn_800A3F44(actor, 15);
                } else {
                    *(unsigned int *)(a + 0xa14) |= 0x10000;
                    if (a[0x94] == 0x97)
                        fn_80061C60(actor);
                    fn_800A270C(actor, 300);
                    fn_800A3F44(actor, 15);
                }
            } else if (*(unsigned int *)(hit + 0x38) & 0x10000000) {
                *(unsigned int *)(a + 0xa14) |= 0x10000;
                if (a[0x94] == 0x97)
                    fn_80061C60(actor);
                fn_800A270C(actor, 25);
            } else {
                fn_800A270C(actor, 10);
                if (*(unsigned int *)(hit + 0x5c) & 2) {
                    if (fn_800A3F1C(actor, 5, lbl_801FB758[0])) {
                        fn_800A3F44(actor, 15);
                        fn_80067FD8(actor, 3);
                    }
                } else {
                    if (fn_800A3F1C(actor, 20, lbl_801FB758[0])) {
                        fn_800A3F44(actor, 15);
                        fn_80067FD8(actor, 3);
                    }
                }
            }
        }
        if (*(short *)(a + 0xfac) <= 0)
            fn_800FE8C0(actor, 3, 0);
    }
}

void fn_80065FFC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80218898[], lbl_802188D0[];
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void fn_800A3118(void *);
    extern void fn_800DDA94(void *, void *, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_801A8D30(void *, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8019D93C(unsigned char *);
    unsigned char *a = actor;
    unsigned char *child;
    int flags = 0;
    int value, limit;

    if (a[0x94] == 0x18) {
        limit = 1000;
        value = 2000;
    } else {
        limit = 1500;
        value = 3000;
    }
    *(unsigned int *)(a + 0x8c) |= 0x40;
    *(unsigned int *)(a + 0x8c) |= 0x20000000;
    if (*(unsigned int *)(a + 0x8c) & 0x40)
        flags |= 0x40;
    *(unsigned int *)(a + 0x5e4) |= 0x80;
    fn_800A3E34(actor, value, 8, 1, limit, 10);
    if ((*(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000) != 0x06000000 && a[0x95] != 1)
        fn_800A3118(actor);
    *(unsigned int *)(a + 0x8c) |= 0x18000;
    fn_800DDA94(actor, lbl_80218898, 1);
    fn_800DDA94(actor, lbl_802188D0, 1);
    *(unsigned int *)(a + 0x5e4) |= 3;
    if (a[0x94] != 0x97) {
        child = fn_8009F3C4(-1, flags | 0x407, 0x6a, 0, 0.0f, 255,
            0.0f, 172.28f, 0.0f, 0x202, 255, 0);
        *(void **)(a + 0x1060) = child;
        if (child) {
            fn_800EA618(child + 0x250, actor, 0);
            fn_800FE8D8(child, 1, 0, 0, 0);
        }
        child = fn_8009F3C4(-1, flags | 0x407, 0x6b, 0, 0.0f, 255,
            2.394f, 156.429f, -325.02f, 0x202, 255, 0);
        *(void **)(a + 0x1064) = child;
        if (child) {
            fn_800EA618(child + 0x250, actor, 0);
            fn_800FE8D8(child, 1, 0, 0, 0);
        }
        child = fn_8009F3C4(-1, flags | 0x407, 0x93, 0, 0.0f, 255,
            0.0f, 0.0f, 0.0f, 0x202, 255, 0);
        *(void **)(a + 0x1068) = child;
        if (child) {
            fn_800EA618(child + 0x250, *(void **)(a + 0x1060), 0);
            child[0x277] = 0;
            *(unsigned int *)(child + 0x8c) |= 0x10;
        }
        child = fn_8009F3C4(-1, flags | 0x407, 0x93, 0, 0.0f, 255,
            0.0f, 0.0f, 0.0f, 0x202, 255, 0);
        *(void **)(a + 0x106c) = child;
        if (child) {
            fn_800EA618(child + 0x250, *(void **)(a + 0x1064), 0);
            *(float *)(child + 0x74) = -1.5707964f;
            *(float *)(child + 0x60) = 20.0f;
            *(float *)(child + 0x78) = 0.25f;
            *(float *)(child + 0x7c) = 0.25f;
            *(float *)(child + 0x80) = 0.25f;
            *(unsigned int *)(child + 0x8c) |= 0x10;
            child[0x277] = 0;
        }
        if (!*(void **)(a + 0x1060) || !*(void **)(a + 0x1064) ||
            !*(void **)(a + 0x1068) || !*(void **)(a + 0x106c))
            *(unsigned int *)(a + 0x7a8) |= 0x80000000;
    } else {
        fn_800E348C(a, 0, 0, 0x80000040, 0);
    }
    *(float *)(a + 0x9dc) = *(float *)(a + 0x2d4);
    fn_801A8D30(actor, 2.0f);
    ++a[0x90];
    if (a[0x95] == 3)
        fn_800FE8C0(actor, 6, 3);
    if (a[0x95] == 4)
        fn_800FE8C0(actor, 6, 4);
    fn_8019D93C(a);
}

void fn_800663AC(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FB780[], lbl_801FB790[], lbl_801FB794[];
    extern const float lbl_801FB798[], lbl_801FB79C[], lbl_801FB7A0[], lbl_801FB7A4[], lbl_801FB7A8[], lbl_801FB7AC[];
    extern const double lbl_801FB788[];
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80068FE4(void *);
    extern int fn_800E95A8(void *, void *);
    extern int fn_80192B94(void);
    extern short fn_8018D420(short);
    extern float fn_800E9510(void *, void *);
    extern void fn_80067D0C(void *);
    extern void fn_80067DD0(void *);
    extern void fn_80068610(void *, float, float);
    double fabs(double);
    unsigned char *a = actor;
    unsigned char *work = lbl_802C6280;
    float distance, difference;

    if (*(float *)(a + 0x64) < *(float *)(a + 0x2d4) + lbl_801FB780[0])
        return;
    distance = func_801B5900(fn_800E90EC(a + 0x60, work + 0x60));
    if (*(int *)(a + 0x304) == *(int *)(work + 0x30c) &&
        fabs(*(float *)(work + 0x64) - *(float *)(work + 0x2d4)) < lbl_801FB788[0]) {
        fn_800FE8C0(actor, 1, 5);
        return;
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000u) &&
        fn_80068FE4(work) && fn_80068FE4(actor)) {
        fn_800FE8C0(actor, 1, 6);
        return;
    }
    if (fn_800E95A8(actor, work) == 1 && *(float *)(a + 0xa04) <= lbl_801FB790[0]) {
        switch (*(short *)(a + 0x9b8)) {
        case 0:
        case 1:
            fn_800FE8C0(actor, 1, 3);
            ++*(short *)(a + 0x9b8);
            return;
        case 2:
        case 3:
            if (!(*(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000u) &&
                fn_80068FE4(work) && !fn_80068FE4(actor)) {
                fn_800FE8C0(actor, 1, 10);
                ++*(short *)(a + 0x9b8);
                return;
            }
            if (distance <= lbl_801FB794[0]) {
                fn_800FE8C0(actor, 1, 9);
                ++*(short *)(a + 0x9b8);
                return;
            }
            break;
        case 4:
            if (distance <= lbl_801FB794[0]) {
                if (fn_8018D420((short)(a[0x94] != 0x97 ? fn_80192B94() : 15)) <= 0)
                    fn_800FE8C0(actor, 1, 12);
                else
                    fn_800FE8C0(actor, 1, 7);
                *(short *)(a + 0x9b8) = 0;
                return;
            }
            break;
        }
    }
    difference = fn_800E9510(actor, work);
    if (!(difference > lbl_801FB798[0]) || !(difference < lbl_801FB79C[0])) {
        fn_800FE8C0(actor, 1, 4);
    } else if (distance < lbl_801FB7A0[0] || distance > lbl_801FB7A4[0]) {
        fn_800FE8C0(actor, 1, 2);
    } else {
        fn_80067D0C(actor);
        fn_80067DD0(actor);
        fn_80068610(actor, lbl_801FB7A8[0], lbl_801FB7AC[0]);
    }
}

void fn_8006667C(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float lbl_80338110;
    extern const float lbl_801FB7B0[], lbl_801FB7B4[], lbl_801FB7B8[], lbl_801FB7BC[], lbl_801FB7C0[], lbl_801FB7C4[];
    extern void fn_80067D0C(void *);
    extern void fn_80067DD0(void *);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern int fn_800E95A8(void *, void *);
    extern void fn_80068610(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *work = lbl_802C6280;

    fn_80067D0C(actor);
    fn_80067DD0(actor);
    switch (*((unsigned char *)actor + 0x92)) {
    case 0:
        *(float *)((char *)actor + 0xa4) = lbl_801FB7B0[0];
        ++*((unsigned char *)actor + 0x92);
        break;
    case 1:
        if (func_801B5900(fn_800E90EC((char *)actor + 0x60, work + 0x60)) > lbl_801FB7B4[0] &&
            fn_800E95A8(actor, work) == 1) {
            fn_80068610(actor, lbl_801FB7B8[0], lbl_801FB7BC[0]);
        } else {
            fn_80068610(actor, lbl_801FB7B0[0], lbl_801FB7C0[0]);
        }
        *(float *)((char *)actor + 0xa4) += lbl_80338110;
        if (*(float *)((char *)actor + 0xa4) >= lbl_801FB7C4[0]) {
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80066788(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float lbl_80338110;
    extern const float lbl_801FB7C8[], lbl_801FB7CC[], lbl_801FB7D0[], lbl_801FB7D4[];
    extern void fn_80067DD0(void *);
    extern void fn_80067EB8(void *);
    extern void fn_8012A688(int *, int, void *, int, int);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *work = lbl_802C6280;
    float distance;

    fn_80067DD0(actor);
    switch (*((unsigned char *)actor + 0x92)) {
    case 0:
        if (*((unsigned char *)actor + 0x94) == 0x97) {
            fn_8012A688((int *)((char *)actor + 0xb44), 5, actor, 0, 0);
        }
        *(float *)((char *)actor + 0xa4) = lbl_801FB7C8[0];
        ++*((unsigned char *)actor + 0x92);
        break;
    case 1:
        fn_80067EB8(actor);
        distance = func_801B5900(fn_800E90EC((char *)actor + 0x60, work + 0x60));
        *(float *)((char *)actor + 0xa4) += lbl_80338110;
        if ((distance >= lbl_801FB7CC[0] && distance <= lbl_801FB7D0[0]) ||
            *(float *)((char *)actor + 0xa4) >= lbl_801FB7D4[0]) {
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80066888(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float lbl_80338110;
    extern const float lbl_801FB7D8[], lbl_801FB7DC[], lbl_801FB7E0[], lbl_801FB7E4[], lbl_801FB7E8[];
    extern void fn_80067DD0(void *);
    extern void fn_80067EB8(void *);
    extern void fn_8012A688(int *, int, void *, int, int);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern int fn_800E95A8(void *, void *);
    extern int fn_80068FE4(void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *work = lbl_802C6280;
    float distance;

    if (*(float *)(a + 0x64) < *(float *)(a + 0x2d4) + lbl_801FB7D8[0]) {
        fn_800FE8C0(actor, 1, 0);
        return;
    }
    fn_80067DD0(actor);
    switch (a[0x92]) {
    case 0:
        if (a[0x94] == 0x97)
            fn_8012A688((int *)(a + 0xb44), 5, actor, 0, 0);
        *(float *)(a + 0xa4) = lbl_801FB7DC[0];
        ++a[0x92];
        break;
    case 1:
        fn_80067EB8(actor);
        *(float *)(a + 0xa4) += lbl_80338110;
        if (*(float *)(a + 0xa4) >= lbl_801FB7E0[0]) {
            *(float *)(a + 0xa4) = lbl_801FB7DC[0];
            ++a[0x92];
        }
        break;
    case 2:
        fn_80067EB8(actor);
        distance = func_801B5900(fn_800E90EC(a + 0x60, work + 0x60));
        *(float *)(a + 0xa4) += lbl_80338110;
        if ((!fn_800E95A8(actor, work) && distance >= lbl_801FB7E4[0]) ||
            *(float *)(a + 0xa4) >= lbl_801FB7E8[0] || fn_80068FE4(actor) ||
            (*(unsigned int *)(a + 0x174) & 0x20))
            fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_80066A24(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float lbl_80338110;
    extern const float lbl_801FB7EC[], lbl_801FB7F0[], lbl_801FB7F4[], lbl_801FB7F8[], lbl_801FB7FC[], lbl_801FB800[], lbl_801FB804[], lbl_801FB808[];
    extern void fn_8012A688(int *, int, void *, int, int);
    extern int fn_80126AC0(unsigned int, unsigned int);
    extern void fn_8012A7CC(int *, void *, int, int);
    extern void fn_80067D0C(void *);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_80068610(void *, float, float);
    extern float fn_800E9510(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *work = lbl_802C6280;
    float distance;

    if (*((unsigned char *)actor + 0x94) == 0x97) {
        int *handle = (int *)((char *)actor + 0xb4c);
        void *position;
        fn_8012A688(handle, 0, actor, 0, 0);
        position = (char *)actor + 0x19c;
        fn_8012A7CC(handle, position, 0x80,
            (short)fn_80126AC0((unsigned short)*((signed char *)actor + 0x795), 0));
    }
    fn_80067D0C(actor);
    *(float *)((char *)actor + 0x70) += fn_800E9358(
        (char *)actor + 0x60, work + 0x60,
        *(float *)((char *)actor + 0x70), lbl_80338110 * lbl_801FB7EC[0]);
    while (*(float *)((char *)actor + 0x70) >= lbl_801FB7F0[0]) {
        *(float *)((char *)actor + 0x70) -= lbl_801FB7F4[0];
    }
    while (*(float *)((char *)actor + 0x70) <= lbl_801FB7F8[0]) {
        *(float *)((char *)actor + 0x70) += lbl_801FB7F4[0];
    }
    fn_80068610(actor, lbl_801FB7FC[0], lbl_801FB800[0]);
    distance = fn_800E9510(actor, work);
    if (distance > lbl_801FB804[0] && distance < lbl_801FB808[0]) {
        fn_800FE8C0(actor, 1, 0);
    }
}

void fn_80066BA0(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_80067D0C(void *);
    extern void fn_8012A688(int *, int, void *, int, int);
    extern int fn_80126AC0(unsigned int, unsigned int);
    extern void fn_8012A7CC(int *, void *, int, int);
    extern void fn_80068610(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern float lbl_80338110;
    extern const float lbl_801FB80C[], lbl_801FB810[], lbl_801FB814[], lbl_801FB818[], lbl_801FB81C[], lbl_801FB820[], lbl_801FB824[];

    switch (*((unsigned char *)actor + 0x92)) {
    case 0:
        *(float *)((char *)actor + 0xa4) = lbl_801FB80C[0];
        ++*((unsigned char *)actor + 0x92);
        break;
    case 1:
        fn_800A3F44(actor, 10);
        fn_80067D0C(actor);
        if (*((unsigned char *)actor + 0x94) == 0x97) {
            int *handle = (int *)((char *)actor + 0xb50);
            void *position;
            fn_8012A688(handle, 1, actor, 0, 0);
            position = (char *)actor + 0x19c;
            fn_8012A7CC(handle, position, 0x80,
                (short)fn_80126AC0((unsigned short)*((signed char *)actor + 0x795), 1));
        }
        *(float *)((char *)actor + 0x70) += lbl_801FB810[0];
        while (*(float *)((char *)actor + 0x70) >= lbl_801FB814[0]) {
            *(float *)((char *)actor + 0x70) -= lbl_801FB818[0];
        }
        while (*(float *)((char *)actor + 0x70) <= lbl_801FB81C[0]) {
            *(float *)((char *)actor + 0x70) += lbl_801FB818[0];
        }
        fn_80068610(actor, lbl_801FB80C[0], lbl_801FB820[0]);
        *(float *)((char *)actor + 0xa4) += lbl_80338110;
        if (*(float *)((char *)actor + 0xa4) > lbl_801FB824[0]) {
            fn_800FE8C0(actor, 1, 3);
        }
        break;
    }
}

void fn_80066D2C(void *actor)
{
    extern void fn_80067D0C(void *);
    extern float fn_800E9408(float current, float target, float limit);
    extern int fn_80068FE4(void *);
    extern void fn_80068610(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern float lbl_80338110;
    extern const float lbl_801FB828[], lbl_801FB82C[], lbl_801FB830[], lbl_801FB834[], lbl_801FB838[], lbl_801FB83C[], lbl_801FB840[], lbl_801FB844[];
    float target;

    fn_80067D0C(actor);
    if (*(float *)((char *)actor + 0x68) < lbl_801FB828[0]) {
        target = lbl_801FB82C[0];
    } else {
        target = lbl_801FB830[0];
    }
    *(float *)((char *)actor + 0x70) += fn_800E9408(
        *(float *)((char *)actor + 0x70), target,
        lbl_80338110 * lbl_801FB834[0]);
    while (*(float *)((char *)actor + 0x70) >= lbl_801FB82C[0]) {
        *(float *)((char *)actor + 0x70) -= lbl_801FB838[0];
    }
    while (*(float *)((char *)actor + 0x70) <= lbl_801FB83C[0]) {
        *(float *)((char *)actor + 0x70) += lbl_801FB838[0];
    }
    if (fn_80068FE4(actor)) {
        fn_80068610(actor, lbl_801FB840[0], lbl_801FB844[0]);
    } else {
        fn_800FE8C0(actor, 1, 10);
    }
}

void fn_80066E50(void *actor)
{
    extern void fn_80067FD8(void *, int);
    extern void fn_80067D0C(void *);
    extern void fn_80067DD0(void *);
    extern void fn_80068610(void *, float, float);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern float lbl_80338110;
    unsigned char *a = actor;
    int flags = 0;
    float position[3];
    float matrix[12];
    unsigned char *spawned;

    if (*(float *)(a + 0x64) < *(float *)(a + 0x2d4) + 100.0f) {
        fn_80067FD8(actor, 0);
        return;
    }
    if (*(unsigned int *)(a + 0x8c) & 0x40) {
        flags = 0x40;
    }
    fn_80067D0C(actor);
    fn_80067DD0(actor);
    switch (a[0x92]) {
    case 0:
        if (a[0x94] == 0x97) {
            *(unsigned int *)(a + 0xa14) |= 0x01000000;
        }
        *(short *)(a + 0x9c) = 0;
        *(float *)(a + 0xa4) = 0.0f;
        ++a[0x92];
        break;
    case 1:
        fn_80068610(actor, 0.0f, 0.5f);
        *(float *)(a + 0xa4) += lbl_80338110;
        if (*(float *)(a + 0xa4) >= 0.0f) {
            *(short *)(a + 0x9c) = 0;
            *(float *)(a + 0xa4) = 40.0f;
            ++a[0x92];
        }
        break;
    case 2:
        *(float *)(a + 0xa4) += lbl_80338110;
        if (!(*(float *)(a + 0xa4) < 40.0f)) {
            *(float *)(a + 0xa4) = 0.0f;
            if ((*(short *)(a + 0x9c) & 1) == 0) {
                position[0] = -112.0f;
            } else {
                position[0] = 112.0f;
            }
            position[1] = 73.0f;
            position[2] = 100.0f;
            fn_801C85D8(matrix, 'y', *(float *)(a + 0x70));
            fn_801C8A50(matrix, position, position);
            position[0] += *(float *)(a + 0x60);
            position[1] += *(float *)(a + 0x64);
            position[2] += *(float *)(a + 0x68);
            spawned = fn_8009F3C4(-1, flags + 0x96a007, 0x54, 0, *(float *)(a + 0x70), 255,
                position[0], position[1], position[2], 2, a[0x831], a[0x794]);
            if (spawned) {
                *(float *)(spawned + 0x6c) = *(float *)(a + 0x6c);
                fn_800FE8D8(spawned, 1, 1, 2, 0);
                *(unsigned int *)(spawned + 0x7a8) &= ~1u;
                *(float *)(spawned + 0x7b0) = 3.0f;
                *(float *)(spawned + 0x7b4) = 2.25f;
                *(float *)(spawned + 0x7c4) = 5.0f;
            }
            fn_80129E1C(actor, 11, 0);
            if (++*(short *)(a + 0x9c) > 3) {
                *(float *)(a + 0xa4) = 0.0f;
                fn_80067FD8(actor, -1);
                ++a[0x92];
            }
        }
        break;
    case 3:
        *(float *)(a + 0xa4) += lbl_80338110;
        if (!(*(float *)(a + 0xa4) < 180.0f)) {
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80067154(void *actor)
{
    extern float lbl_80338110;
    extern const float lbl_801FB874[], lbl_801FB878[], lbl_801FB87C[], lbl_801FB880[], lbl_801FB884[], lbl_801FB888[];
    extern float fn_800E9408(float current, float target, float limit);
    extern void fn_80068020(void *, int);
    extern void fn_80067FD8(void *, int);

    switch (*((unsigned char *)actor + 0x92)) {
    case 0:
        *(unsigned int *)((char *)actor + 0xa14) |= 0x04000000;
        if (*((unsigned char *)actor + 0x94) == 0x97) {
            *(unsigned int *)((char *)actor + 0xa14) |= 0x01000000;
        }
        *(short *)((char *)actor + 0x9b4) = 0;
        *(float *)((char *)actor + 0xa4) = lbl_801FB874[0];
        *(float *)((char *)actor + 0xa00) = lbl_801FB874[0];
        ++*((unsigned char *)actor + 0x92);
        break;
    case 1:
        *(float *)((char *)actor + 0xa4) = lbl_801FB874[0];
        ++*((unsigned char *)actor + 0x92);
        break;
    case 2:
        if (*(short *)((char *)actor + 0x9b4) > 2) {
            *(float *)((char *)actor + 0x6c) += fn_800E9408(
                *(float *)((char *)actor + 0x6c), lbl_801FB874[0],
                lbl_80338110 * lbl_801FB878[0]);
            while (*(float *)((char *)actor + 0x6c) >= lbl_801FB87C[0]) {
                *(float *)((char *)actor + 0x6c) -= lbl_801FB880[0];
            }
            while (*(float *)((char *)actor + 0x6c) <= lbl_801FB884[0]) {
                *(float *)((char *)actor + 0x6c) += lbl_801FB880[0];
            }
        }
        fn_80068020(actor, 1);
        *(float *)((char *)actor + 0xa4) += lbl_80338110;
        if (*(float *)((char *)actor + 0xa4) > lbl_801FB888[0]) {
            fn_80067FD8(actor, 3);
        }
        break;
    }
}

void fn_800672E4(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338110;
    extern const float lbl_801FB88C[], lbl_801FB890[], lbl_801FB894[], lbl_801FB898[];
    extern const float lbl_801FB89C[], lbl_801FB8A0[], lbl_801FB8A8[];
    extern const float lbl_801FB8AC[], lbl_801FB8B0[], lbl_801FB8B4[], lbl_801FB8B8[];
    extern const float lbl_801FB8BC[], lbl_801FB8C0[];
    extern void fn_80067DD0(void *);
    extern float fn_800E9408(float, float, float);
    extern void fn_8012A688(int *, int, void *, int, int);
    extern void fn_80068610(void *, float, float);
    extern void fn_80067FD8(void *, int);
    extern void fn_80068020(void *, int);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern int fn_80068FE4(void *);
    extern int fn_800E95A8(void *, void *);
    unsigned char *a = actor;
    unsigned char *work = lbl_802C6280;
    float distance;

    if (*(float *)(a + 0x64) < *(float *)(a + 0x2d4) + lbl_801FB88C[0]) {
        fn_80067FD8(actor, 3);
        return;
    }
    fn_80067DD0(actor);
    if (!(*(unsigned int *)(a + 0xa14) & 0x08000000)) {
        *(float *)(a + 0x6c) += fn_800E9408(*(float *)(a + 0x6c), lbl_801FB894[0],
            lbl_80338110 * lbl_801FB890[0]);
        while (*(float *)(a + 0x6c) >= lbl_801FB898[0])
            *(float *)(a + 0x6c) -= lbl_801FB89C[0];
        while (*(float *)(a + 0x6c) <= lbl_801FB8A0[0])
            *(float *)(a + 0x6c) += lbl_801FB89C[0];
    }
    switch (a[0x92]) {
    case 0:
        if (a[0x94] == 0x97)
            fn_8012A688((int *)(a + 0xb44), 5, actor, 0, 0);
        *(unsigned int *)(a + 0xa14) |= 0x04000000;
        if (a[0x94] == 0x97)
            *(unsigned int *)(a + 0xa14) |= 0x01000000;
        *(short *)(a + 0x9b4) = 0;
        *(float *)(a + 0xa4) = 0.0f;
        *(float *)(a + 0xa00) = 0.0f;
        ++a[0x92];
        break;
    case 1:
        fn_80068610(actor, 0.0f, lbl_801FB8A8[0]);
        *(float *)(a + 0xa4) += lbl_80338110;
        if (*(float *)(a + 0xa4) >= lbl_801FB8AC[0]) {
            fn_80067FD8(actor, 3);
        } else if ((*(unsigned int *)(a + 0xa14) & 0x01000000) &&
            *(float *)(a + 0xa4) >= 0.0f) {
            *(float *)(a + 0xa4) = 0.0f;
            ++a[0x92];
        }
        break;
    case 2:
        if (*(short *)(a + 0x9b4) > 2 && !(*(unsigned int *)(a + 0xa14) & 0x08000000))
            fn_80068610(actor, lbl_801FB8B0[0], lbl_801FB8B4[0]);
        fn_80068020(actor, 0);
        distance = func_801B5900(fn_800E90EC(a + 0x60, work + 0x60));
        *(float *)(a + 0xa4) += lbl_80338110;
        if (*(float *)(a + 0xa4) > lbl_801FB8B8[0] || fn_80068FE4(actor) ||
            ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) && *(short *)(a + 0x9ba) > 4) ||
            (*(float *)(a + 0xa4) > lbl_801FB8BC[0] && distance >= lbl_801FB8C0[0] && !fn_800E95A8(actor, work)) ||
            (*(unsigned int *)(a + 0x174) & 0x20)) {
            fn_80067FD8(actor, 3);
        }
        break;
    }
}

void fn_800675E4(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338110;
    extern const float lbl_801FB8C4[], lbl_801FB8C8[], lbl_801FB8CC[], lbl_801FB8D0[], lbl_801FB8D8[], lbl_801FB8DC[], lbl_801FB8E0[], lbl_801FB8E4[], lbl_801FB8E8[], lbl_801FB8EC[], lbl_801FB8F0[];
    extern float fn_800E9124(float *, float *);
    extern float fn_800E9408(float, float, float);
    extern void fn_80067DD0(void *);
    extern void fn_80067FD8(void *, int);
    extern void fn_80068020(void *, int);
    extern void fn_80068610(void *, float, float);
    extern int fn_80068FE4(void *);
    unsigned char *a = actor;
    unsigned char *work = lbl_802C6280;
    float angle;

    if (*(float *)(a + 0x64) < *(float *)(a + 0x2d4) + lbl_801FB8C4[0]) {
        fn_80067FD8(actor, 0);
        return;
    }
    fn_80067DD0(actor);
    if (*(short *)(a + 0x9b4) > 2) {
        if (!(*(unsigned int *)(a + 0xa14) & 0x08000000)) {
            angle = fn_800E9124((float *)(a + 0x60), (float *)(work + 0x60));
            if (*(float *)(a + 0x68) > *(float *)(work + 0x68))
                angle = lbl_801FB8C8[0] - angle;
            while (angle >= lbl_801FB8C8[0])
                angle -= lbl_801FB8CC[0];
            while (angle <= lbl_801FB8D0[0])
                angle += lbl_801FB8CC[0];
            if (angle > 0.0f)
                angle = 0.0f;
            if (angle < lbl_801FB8D8[0])
                angle = lbl_801FB8D8[0];
            *(float *)(a + 0x6c) += fn_800E9408(*(float *)(a + 0x6c), -angle,
                lbl_80338110 * lbl_801FB8DC[0]);
            while (*(float *)(a + 0x6c) >= lbl_801FB8C8[0])
                *(float *)(a + 0x6c) -= lbl_801FB8CC[0];
            while (*(float *)(a + 0x6c) <= lbl_801FB8D0[0])
                *(float *)(a + 0x6c) += lbl_801FB8CC[0];
        }
    } else {
        if (!(*(unsigned int *)(a + 0xa14) & 0x08000000)) {
            *(float *)(a + 0x6c) += fn_800E9408(*(float *)(a + 0x6c), lbl_801FB8E4[0],
                lbl_80338110 * lbl_801FB8E0[0]);
            while (*(float *)(a + 0x6c) >= lbl_801FB8C8[0])
                *(float *)(a + 0x6c) -= lbl_801FB8CC[0];
            while (*(float *)(a + 0x6c) <= lbl_801FB8D0[0])
                *(float *)(a + 0x6c) += lbl_801FB8CC[0];
        }
    }
    fn_80068610(actor, 0.0f, lbl_801FB8E8[0]);
    switch (a[0x92]) {
    case 0:
        *(unsigned int *)(a + 0xa14) |= 0x04000000;
        if (a[0x94] == 0x97)
            *(unsigned int *)(a + 0xa14) |= 0x01000000;
        *(short *)(a + 0x9b4) = 0;
        *(float *)(a + 0xa4) = 0.0f;
        *(float *)(a + 0xa00) = 0.0f;
        ++a[0x92];
        break;
    case 1:
        *(float *)(a + 0xa4) += lbl_80338110;
        if (*(float *)(a + 0xa4) >= lbl_801FB8EC[0]) {
            fn_80067FD8(actor, 0);
        } else if ((*(unsigned int *)(a + 0xa14) & 0x01000000) &&
            *(float *)(a + 0xa4) >= 0.0f) {
            *(float *)(a + 0xa4) = 0.0f;
            ++a[0x92];
        }
        break;
    case 2:
        fn_80068020(actor, 0);
        *(float *)(a + 0xa4) += lbl_80338110;
        if (*(float *)(a + 0xa4) > lbl_801FB8F0[0] || fn_80068FE4(actor) ||
            ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) && *(short *)(a + 0x9ba) > 4))
            fn_80067FD8(actor, 0);
        break;
    }
}

void fn_80067998(void *actor)
{
    extern void fn_80067D0C(void *);
    extern void fn_80067DD0(void *);
    extern void fn_80068610(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_8019D630(void);
    extern float lbl_80338110;
    signed char random;

    fn_80067D0C(actor);
    fn_80067DD0(actor);
    fn_80068610(actor, 0.0f, 0.5f);
    switch (*((unsigned char *)actor + 0x92)) {
    case 0:
        ++*((unsigned char *)actor + 0x92);
        *(float *)((char *)actor + 0xa4) = 0.0f;
        break;
    case 1:
        random = (signed char)fn_8019D630() % 20;
        {
            register float timer asm("fr13") = *(float *)((char *)actor + 0xa4);
            register float delta asm("fr0") = lbl_80338110;
            timer += delta;
            *(float *)((char *)actor + 0xa4) = timer;
            *(float *)((char *)actor + 0x74) = random * 3.1415927410125732f / 180.0f;
            if (timer >= 5.0f) {
                *(float *)((char *)actor + 0x74) = 0.0f;
                *(float *)((char *)actor + 0xa4) = 0.0f;
                ++*((unsigned char *)actor + 0x92);
            }
        }
        break;
    case 2:
        *(float *)((char *)actor + 0xa4) += lbl_80338110;
        if (*(float *)((char *)actor + 0xa4) >= 10.0f) {
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80067B04(void *actor)
{
    extern void fn_80067D0C(void *);
    extern void fn_80067DD0(void *);
    extern void fn_80068610(void *, float, float);
    extern int fn_80192B94(void);
    extern int fn_8019D630(void);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_80067FD8(void *, int);
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338110;
    int kind, variant, count;
    float position[3];
    float angle;
    void *spawned;

    fn_80067D0C(actor);
    fn_80067DD0(actor);
    fn_80068610(actor, 0.0f, 0.5f);
    switch (*((unsigned char *)actor + 0x92)) {
    case 0:
        *(short *)((char *)actor + 0x9c) = 0;
        *(float *)((char *)actor + 0xa4) = 0.0f;
        ++*((unsigned char *)actor + 0x92);
        break;
    case 1:
        if (*((unsigned char *)actor + 0x94) == 0x18) {
            kind = fn_80192B94();
            if (*(signed char *)(lbl_803381B0 + 0xf1) >= 2) {
                variant = 1;
            } else {
                variant = 0;
            }
            count = 5;
        } else {
            kind = 15;
            variant = 0;
            count = 3;
        }
        *(float *)((char *)actor + 0xa4) -= lbl_80338110;
        if (*(float *)((char *)actor + 0xa4) <= 0.0f) {
            position[0] = *(float *)((char *)actor + 0x60);
            position[1] = *(float *)((char *)actor + 0x64) + 200.0f;
            position[2] = *(float *)((char *)actor + 0x68);
            if (fn_8019D630() & 1) {
                angle = 3.1415927f;
            } else {
                angle = 0.0f;
            }
            spawned = fn_8009F3C4(-1, 0x6b707, kind, variant, angle, 255,
                position[0], position[1], position[2], 0x100501, 255, 0);
            if (spawned) {
                fn_800FE8D8(spawned, 1, 20, 4, 0);
            }
            ++*(short *)((char *)actor + 0x9c);
            *(float *)((char *)actor + 0xa4) = 10.0f;
        }
        if (*(short *)((char *)actor + 0x9c) >= count) {
            *(float *)((char *)actor + 0xa4) = 0.0f;
            ++*((unsigned char *)actor + 0x92);
        }
        break;
    case 2:
        *(float *)((char *)actor + 0xa4) += lbl_80338110;
        if (*(float *)((char *)actor + 0xa4) >= 20.0f) {
            fn_80067FD8(actor, 0);
        }
        break;
    }
}

void fn_80067D0C(void *actor)
{
    extern float fn_800E9408(float current, float target, float limit);
    extern float lbl_80338110;
    extern const float lbl_801FB930[];
    extern const float lbl_801FB934[];
    extern const float lbl_801FB938[];
    extern const float lbl_801FB93C[];
    extern const float lbl_801FB940[];

    *(float *)((char *)actor + 0x6c) += fn_800E9408(
        *(float *)((char *)actor + 0x6c), lbl_801FB934[0],
        lbl_80338110 * lbl_801FB930[0]);
    while (*(float *)((char *)actor + 0x6c) >= lbl_801FB938[0]) {
        *(float *)((char *)actor + 0x6c) -= lbl_801FB93C[0];
    }
    while (*(float *)((char *)actor + 0x6c) <= lbl_801FB940[0]) {
        *(float *)((char *)actor + 0x6c) += lbl_801FB93C[0];
    }
}

void fn_80067DD0(void *actor)
{
    extern float fn_800E9408(float current, float target, float limit);
    extern float lbl_80338110;
    extern const double lbl_801FB948[];
    extern const float lbl_801FB950[], lbl_801FB954[], lbl_801FB958[], lbl_801FB95C[], lbl_801FB960[];
    double fabs(double);
    float target;

    if (fabs(*(float *)((char *)actor + 0x70)) < lbl_801FB948[0]) {
        target = lbl_801FB950[0];
    } else {
        target = lbl_801FB954[0];
    }
    *(float *)((char *)actor + 0x70) += fn_800E9408(
        *(float *)((char *)actor + 0x70), target,
        lbl_80338110 * lbl_801FB958[0]);
    while (*(float *)((char *)actor + 0x70) >= lbl_801FB954[0]) {
        *(float *)((char *)actor + 0x70) -= lbl_801FB95C[0];
    }
    while (*(float *)((char *)actor + 0x70) <= lbl_801FB960[0]) {
        *(float *)((char *)actor + 0x70) += lbl_801FB95C[0];
    }
}

void fn_80067EB8(void *actor)
{
    extern void fn_800FE8C0(void *actor, int state, int action);
    extern float fn_800E9408(float current, float target, float limit);
    extern void fn_80068610(void *actor, float target, float rate);
    extern float lbl_80338110;
    extern const float lbl_801FB964[], lbl_801FB968[], lbl_801FB96C[], lbl_801FB970[], lbl_801FB974[], lbl_801FB978[], lbl_801FB97C[];

    if (*(unsigned int *)((char *)actor + 0xa14) & 0x08000000u) {
        fn_800FE8C0(actor, 1, 0);
    } else {
        *(float *)((char *)actor + 0x6c) += fn_800E9408(
            *(float *)((char *)actor + 0x6c), lbl_801FB968[0],
            lbl_80338110 * lbl_801FB964[0]);
        while (*(float *)((char *)actor + 0x6c) >= lbl_801FB96C[0]) {
            *(float *)((char *)actor + 0x6c) -= lbl_801FB970[0];
        }
        while (*(float *)((char *)actor + 0x6c) <= lbl_801FB974[0]) {
            *(float *)((char *)actor + 0x6c) += lbl_801FB970[0];
        }
        fn_80068610(actor, lbl_80338110 * lbl_801FB978[0], lbl_801FB97C[0]);
    }
}

void fn_80067FB8(void *actor) {
    unsigned int *flags = (unsigned int *)((char *)actor + 0xa14);
    *flags &= ~0x04000000u;
    *flags &= ~0x01000000u;
    *(float *)((char *)actor + 0xa04) = 60.0f;
}

void fn_80067FD8(void *actor, int action)
{
    extern void fn_80067FB8(void *actor);
    extern void fn_800FE8C0(void *actor, int state, int action);

    fn_80067FB8(actor);
    if (action != -1) {
        fn_800FE8C0(actor, 1, action);
    }
}

void fn_80068020(void *actor, int mode)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338110;
    extern const float lbl_801FB994[];
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    unsigned char *a = actor;
    unsigned char *effect;
    int flags = 0;
    short side, n;
    float scale = 1.0f;
    float position[3];
    float matrix[12];
    float offset[3];
    float depth, depth2;
    struct Angles { float x, y, z; } rotation;

    struct EmissionActor {
        unsigned char pad[0x9b4];
        short state;
        unsigned char pad2[0x4a];
        float timer;
    };
    struct EmissionActor *emitter = actor;
    switch (emitter->state) {
    case 0:
        ++emitter->state;
        emitter->timer = 0.0f;
        break;
    case 1:
        emitter->timer += lbl_80338110;
        if (emitter->timer < 20.0f)
            return;
        ++emitter->state;
        emitter->timer = 0.0f;
        break;
    case 2:
        emitter->timer += lbl_80338110;
        if (emitter->timer < 40.0f)
            return;
        scale = lbl_801FB994[0];
        ++emitter->state;
        break;
    case 3:
        {
            float interval;
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
                interval = 15.0f;
            else
                interval = 5.0f;
            if (*(unsigned int *)(lbl_803381B0 + 0xb4) % (unsigned int)(interval / *(float *)(lbl_803381B0 + 0x52478)))
                return;
            scale = 2.0f;
        }
        break;
    }
    if (a[0x94] == 0x18) {
        offset[0] = 20.0f;
        offset[1] = 50.0f;
        offset[2] = 140.0f;
        depth = 60.0f;
        depth2 = 40.0f;
    } else {
        offset[0] = 31.0f;
        offset[1] = 69.0f;
        offset[2] = 65.0f;
        depth = 60.0f;
        depth2 = 40.0f;
    }
    for (side = 0; side < 2; ++side) {
        for (n = 0; n < 2; ++n) {
            effect = fn_800C503C(0x244, 0, *(void **)(a + 0x84), 0);
            if (effect) {
                fn_800C52FC(effect, 0x8000, 0xf0, 0x10, 0.96f, 0, scale, 0.0f, 0.0f);
                *(float *)(effect + 0x90) = ((float)((unsigned char)((unsigned int)fn_8019D630() % 50) + 50) / 100.0f) * 2.0f;
                *(float *)(effect + 0x94) = ((float)((unsigned char)((unsigned int)fn_8019D630() % 50) + 50) / 100.0f) * 2.0f;
                if (side == 0)
                    *(float *)(effect + 0x40) = offset[0];
                else
                    *(float *)(effect + 0x40) = -offset[0];
                *(float *)(effect + 0x44) = offset[1];
                *(float *)(effect + 0x48) = offset[2] + depth * scale;
                *(float *)(effect + 0x78) = 1.5707964f;
                *(unsigned int *)(effect + 0xd0) |= 0x80;
                *(unsigned int *)(effect + 0xd0) |= 0x100000;
                if (n == 0)
                    *(float *)(effect + 0x74) = 1.5707964f;
            }
        }
        effect = fn_800C503C(0x29c, 0, *(void **)(a + 0x84), 0);
        if (effect) {
            fn_800C52FC(effect, 0x8000, 0xf0, 0x10, 0.96f, 0, scale, 0.0f, 0.0f);
            *(float *)(effect + 0x90) = (float)((unsigned char)((unsigned int)fn_8019D630() % 50) + 50) / 100.0f;
            *(float *)(effect + 0x94) = (float)((unsigned char)((unsigned int)fn_8019D630() % 50) + 50) / 100.0f;
            if (side == 0)
                *(float *)(effect + 0x40) = offset[0];
            else
                *(float *)(effect + 0x40) = -offset[0];
            *(float *)(effect + 0x44) = offset[1];
            *(float *)(effect + 0x48) = offset[2] + depth2 * scale;
            *(unsigned int *)(effect + 0xd0) |= 0x80;
            *(unsigned int *)(effect + 0xd0) |= 0x100000;
        }
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
        fn_80129E1C(actor, 4, 0);
    else
        fn_80129E1C(actor, 3, 0);
    if (mode == 0 && *(short *)(a + 0x9b4) > 2) {
        rotation = *(struct Angles *)(a + 0x6c);
        fn_800F89C4(matrix, &rotation);
        position[0] = 0.0f;
        position[1] = 50.0f;
        position[2] = 180.0f;
        fn_801C8A50(matrix, position, position);
        position[0] += *(float *)(a + 0x64);
        position[1] += *(float *)(a + 0x64);
        position[2] += *(float *)(a + 0x68);
        if (*(unsigned int *)(a + 0x8c) & 0x40)
            flags |= 0x40;
        {
            unsigned char *projectile = fn_8009F4E8(-1, flags + 0x162017, 0x2d, 1, 0.0f, 255,
                position[0], position[1], position[2], 0x202, 255, 0);
            if (projectile) {
                float angle;
                if (*(float *)(a + 0x70) <= 1.5707964f)
                    angle = *(float *)(a + 0x6c);
                else
                    angle = 3.1415927f - *(float *)(a + 0x6c);
                *(float *)(projectile + 0x6c) = angle;
                *(void **)(projectile + 0x7a4) = actor;
                *(float *)(projectile + 0x70) = 0.0f;
                *(float *)(projectile + 0x74) = 0.0f;
            }
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
            ++*(short *)(a + 0x9ba);
        else
            *(short *)(a + 0x9ba) = 0;
    } else {
        *(short *)(a + 0x9ba) = 0;
    }
}

void fn_80068610(void *actor, float target, float rate)
{
    extern float lbl_80338110;
    extern float fn_800E94BC(float current, float target, float limit);
    double fabs(double);
    if (*(float *)((char *)actor + 0x70) <= 1.5707963705062866f &&
        *(float *)((char *)actor + 0x70) >= -1.5707963705062866f) {
        *(float *)((char *)actor + 0x270) += fn_800E94BC(
            *(float *)((char *)actor + 0x270), target, rate * lbl_80338110);
    } else {
        *(float *)((char *)actor + 0x270) += fn_800E94BC(
            *(float *)((char *)actor + 0x270), -target, rate * lbl_80338110);
    }
    if (fabs(*(float *)((char *)actor + 0x270)) <= 1.1920928955078125e-7) {
        *(float *)((char *)actor + 0x270) = 1.1920928955078125e-7f;
    }
}

void fn_800686BC(void *actor)
{
    extern float lbl_80338110;
    extern unsigned char *lbl_803381B0;
    extern double func_801B5398(double);
    double fabs(double);
    unsigned char *a = actor;
    float scale = 1.0f;
    float delta;
    if (*(float *)(a + 0x64) < *(float *)(a + 0x2d4) + 100.0f)
        *(unsigned int *)(a + 0x8c) |= 0x8000;
    else
        *(unsigned int *)(a + 0x8c) &= ~0x8000u;
    if (a[0x94] == 0x97) {
        if (*(unsigned int *)(a + 0xa14) & 0x40000000)
            *(unsigned int *)(a + 0xa14) &= ~0x02000000u;
        else
            *(unsigned int *)(a + 0xa14) |= 0x02000000u;
    }
    if (!(*(unsigned int *)(a + 0x7a8) & 0x20)) {
        if (*(unsigned int *)(a + 0xa14) & 0x02000000) {
            int state = 0;
            float target = *(float *)(a + 0x9e8) + *(float *)(a + 0x2d4);
            if (*(float *)(a + 0x64) < target - 50.0f)
                state = 1;
            if (*(float *)(a + 0x64) > target + 50.0f)
                state = 2;
            switch (state) {
            case 0:
                if (*(float *)(a + 0x9e4) > 1.8f) {
                    *(float *)(a + 0x9e4) -= lbl_80338110 * 0.1f;
                    if (*(float *)(a + 0x9e4) < 1.8f)
                        *(float *)(a + 0x9e4) = 1.8f;
                }
                if (*(float *)(a + 0x9e4) < 1.8f) {
                    *(float *)(a + 0x9e4) += lbl_80338110 * 0.1f;
                    if (*(float *)(a + 0x9e4) > 1.8f)
                        *(float *)(a + 0x9e4) = 1.8f;
                }
                break;
            case 1:
                *(float *)(a + 0x9e4) += lbl_80338110 * 0.1f;
                if (*(float *)(a + 0x9e4) > 4.8f)
                    *(float *)(a + 0x9e4) = 4.8f;
                break;
            case 2:
                *(float *)(a + 0x9e4) -= lbl_80338110 * 0.1f;
                if (*(float *)(a + 0x9e4) < -1.2f)
                    *(float *)(a + 0x9e4) = -1.2f;
                break;
            }
            *(float *)(a + 0x7ec) = *(float *)(a + 0x9e4);
            if (state == 1 && *(float *)(a + 0x9e4) >= 0.0f) {
                if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
                    scale = 1.0f;
                else
                    scale = 4.0f;
            }
        }
        *(float *)(a + 0x7ec) -= lbl_80338110 * 1.8f;
        if (*(float *)(a + 0x7ec) > 7.0f)
            *(float *)(a + 0x7ec) = 7.0f;
        if (*(float *)(a + 0x7ec) < -7.0f)
            *(float *)(a + 0x7ec) = -7.0f;
        *(float *)(a + 0x64) += *(float *)(a + 0x7ec) * lbl_80338110 * scale;
    }
    delta = *(float *)(a + 0x2d4) - *(float *)(a + 0x9dc);
    if (fabs(delta) < 80.0)
        *(float *)(a + 0x64) += delta;
    if (!(*(unsigned int *)(a + 0xa14) & 0x10000000)) {
        if (*(float *)(a + 0x64) > *(float *)(a + 0x2d4)) {
            float y;
            *(float *)(a + 0x9d8) += lbl_80338110 + lbl_80338110;
            if (*(float *)(a + 0x9d8) >= 360.0f)
                *(float *)(a + 0x9d8) -= 360.0f;
            y = *(float *)(a + 0x64);
            *(float *)(a + 0x64) = y + func_801B5398(
                *(float *)(a + 0x9d8) * 3.1415927f / 180.0f) * lbl_80338110;
        } else {
            *(float *)(a + 0x9d8) = 0.0f;
        }
    }
}

void fn_800689F4(void *actor, void *part1, void *part2, void *part3, void *part4)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338110;
    extern const float lbl_801FBA34[], lbl_801FBA38[], lbl_801FBA3C[], lbl_801FBA40[];
    extern const float lbl_801FBA44[], lbl_801FBA48[], lbl_801FBA4C[], lbl_801FBA50[];
    extern const float lbl_801FBA54[], lbl_801FBA58[], lbl_801FBA5C[], lbl_801FBA60[], lbl_801FBA64[];
    extern unsigned char lbl_80218828[];
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E94BC(float, float, float);
    extern void fn_800EA56C(void *, unsigned char, unsigned char, unsigned char, unsigned char);
    extern void fn_800DDA94(void *, void *, int);
    extern void fn_80068D0C(void *);
    unsigned char *a = actor;
    float target, rate, time, change;
    if (a[0x94] == 0x97)
        return;
    target = lbl_801FBA34[0];
    rate = lbl_80338110 * lbl_801FBA38[0];
    if (a[0x90] != 6 && (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u)) {
        target = lbl_801FBA3C[0];
        rate = lbl_80338110 * lbl_801FBA40[0];
    }
    if (*(unsigned int *)(a + 0xa14) & 0x04000000u) {
        target = lbl_801FBA44[0];
        rate = lbl_80338110 * lbl_801FBA40[0];
    }
    if (*(unsigned int *)(a + 0xa14) & 0x40000000u) {
        target = lbl_801FBA48[0];
        rate = lbl_80338110 * lbl_801FBA4C[0];
    }
    if (target == lbl_801FBA44[0] && *(float *)(a + 0xa08) != lbl_801FBA44[0])
        fn_80129E1C(actor, 12, 0);
    if (target != lbl_801FBA44[0] && *(float *)(a + 0xa08) == lbl_801FBA44[0])
        fn_80129E1C(actor, 13, 0);
    if (target == lbl_801FBA48[0] && *(float *)(a + 0xa08) != lbl_801FBA48[0])
        fn_80129E1C(actor, 5, 0);
    *(float *)(a + 0xa08) = target;
    change = fn_800E94BC(*(float *)(a + 0x9ec), target, rate);
    time = lbl_80338110;
    *(float *)(a + 0x9ec) += change;
    *(float *)((char *)part1 + 0x70) -= *(float *)(a + 0x9ec) * time * lbl_801FBA50[0] / lbl_801FBA54[0];
    *(float *)((char *)part3 + 0x6c) -= *(float *)(a + 0x9ec) * time * lbl_801FBA50[0] / lbl_801FBA54[0];
    if (*(float *)(a + 0x9ec) > lbl_801FBA34[0]) {
        float amount;
        unsigned char alpha;
        *(unsigned int *)((char *)part2 + 0x8c) |= 4;
        *(unsigned int *)((char *)part4 + 0x8c) |= 4;
        amount = *(float *)(a + 0x9ec) - lbl_801FBA34[0];
        if (amount < lbl_801FBA48[0])
            amount = lbl_801FBA48[0];
        alpha = (int)(amount / lbl_801FBA58[0] * lbl_801FBA5C[0]);
        fn_800EA56C(part2, 255, 255, 255, alpha);
        fn_800EA56C(part4, 255, 255, 255, alpha);
    } else {
        *(unsigned int *)((char *)part2 + 0x8c) &= ~4u;
        *(unsigned int *)((char *)part4 + 0x8c) &= ~4u;
    }
    if (*(float *)(a + 0x9ec) >= lbl_801FBA60[0])
        *(unsigned int *)(a + 0xa14) |= 0x02000000u;
    else
        *(unsigned int *)(a + 0xa14) &= ~0x02000000u;
    if (*(unsigned int *)(a + 0xa14) & 0x04000000u) {
        if (*(float *)(a + 0x9ec) >= lbl_801FBA64[0])
            *(unsigned int *)(a + 0xa14) |= 0x01000000u;
        else
            *(unsigned int *)(a + 0xa14) &= ~0x01000000u;
    }
    if (*(unsigned int *)(a + 0xa14) & 0x01000000u)
        fn_800DDA94(part1, lbl_80218828, 2);
    fn_80068D0C(actor);
    *(float *)(a + 0x9f0) = *(float *)(a + 0x9ec);
}

void fn_80068D0C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8012A78C(int *);
    extern void fn_8012A688(int *, int, void *, int, int);
    extern int fn_80126AC0(unsigned int, unsigned int);
    extern void fn_8012A7CC(int *, void *, int, int);

    if (*(float *)((char *)actor + 0x9ec) < *(float *)((char *)actor + 0x9f0) &&
        *(float *)((char *)actor + 0x9ec) < 14.0f &&
        *(float *)((char *)actor + 0x9f0) >= 14.0f) {
        fn_80129E1C(actor, 5, 0);
    }
    if (*(float *)((char *)actor + 0x9ec) > 4.0f) {
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u) {
            int *handle = (int *)((char *)actor + 0xb34);
            void *position;
            fn_8012A78C((int *)((char *)actor + 0xb38));
            fn_8012A78C((int *)((char *)actor + 0xb3c));
            fn_8012A688(handle, 9, actor, 0, 0);
            position = (char *)actor + 0x19c;
            fn_8012A7CC(handle, position, 0x80,
                (short)fn_80126AC0((unsigned short)*((signed char *)actor + 0x795), 9));
        } else if (*(float *)((char *)actor + 0x9ec) <= 15.0f) {
            int *handle = (int *)((char *)actor + 0xb38);
            void *position;
            fn_8012A78C((int *)((char *)actor + 0xb34));
            fn_8012A78C((int *)((char *)actor + 0xb3c));
            fn_8012A688(handle, 8, actor, 0, 0);
            position = (char *)actor + 0x19c;
            fn_8012A7CC(handle, position, 0x80,
                (short)fn_80126AC0((unsigned short)*((signed char *)actor + 0x795), 8));
        } else {
            int *handle = (int *)((char *)actor + 0xb3c);
            void *position;
            fn_8012A78C((int *)((char *)actor + 0xb34));
            fn_8012A78C((int *)((char *)actor + 0xb38));
            fn_8012A688(handle, 10, actor, 0, 0);
            position = (char *)actor + 0x19c;
            fn_8012A7CC(handle, position, 0x80,
                (short)fn_80126AC0((unsigned short)*((signed char *)actor + 0x795), 10));
        }
    } else {
        fn_8012A78C((int *)((char *)actor + 0xb34));
        fn_8012A78C((int *)((char *)actor + 0xb38));
        fn_8012A78C((int *)((char *)actor + 0xb3c));
    }
}

void fn_80068E90(void *actor, int count)
{
    if (*(short *)((char *)actor + 0xfac) < *(short *)((char *)actor + 0xfae) / 4) {
        *(short *)((char *)actor + 0xb78) = -1;
        *(unsigned int *)((char *)actor + 0xa14) |= 0x40000;
    } else {
        *(short *)((char *)actor + 0xb78) = count;
        *(float *)((char *)actor + 0xb74) = 0.0f;
    }
}

void fn_80068EDC(void *actor)
{
    extern const float lbl_801FBA78[], lbl_801FBA7C[], lbl_801FBA80[], lbl_801FBA84[], lbl_801FBA88[], lbl_801FBA8C[];
    extern double func_801B527C(double);
    int color;
    if (*(short *)((char *)actor + 0xb78) != 0) {
        *(float *)((char *)actor + 0xb74) += lbl_801FBA78[0];
        if (*(float *)((char *)actor + 0xb74) >= lbl_801FBA7C[0]) {
            *(float *)((char *)actor + 0xb74) -= lbl_801FBA7C[0];
            if (*(short *)((char *)actor + 0xb78) != -1) {
                if (--*(short *)((char *)actor + 0xb78) <= 0) {
                    *(short *)((char *)actor + 0xb78) = 0;
                    *(unsigned int *)((char *)actor + 0x8c) &= ~0x10u;
                    *((unsigned char *)actor + 0x277) =
                    *((unsigned char *)actor + 0x276) =
                    *((unsigned char *)actor + 0x275) =
                    *((unsigned char *)actor + 0x274) = 255;
                    return;
                }
            }
        }
        color = (float)func_801B527C(*(float *)((char *)actor + 0xb74) * lbl_801FBA80[0] / lbl_801FBA84[0]) * lbl_801FBA88[0] + lbl_801FBA8C[0];
        *(unsigned int *)((char *)actor + 0x8c) |= 0x10;
        *((unsigned char *)actor + 0x276) = *((unsigned char *)actor + 0x275) = color;
    }
}

extern unsigned char *lbl_803381B0;

int fn_80068FE4(void *actor)
{
    if ((*(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000u) == 0) {
        float position = *(float *)((char *)actor + 0x68);
        if (position <= 22102.0f) {
            return 1;
        }
        if (position >= 27553.0f) {
            return 1;
        }
    }
    return 0;
}

void fn_80069034(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern int fn_8009F76C(int);
    extern float lbl_80338110;
    extern const float lbl_801FBA98[], lbl_801FBA9C[], lbl_801FBAA0[], lbl_801FBAA4[], lbl_801FBAA8[];
    double fabs(double);
    unsigned char *work = lbl_802C6280;
    int active = 0;
    unsigned char *context;

    if (*((unsigned char *)actor + 0x90) <= 5) {
        if (fabs(lbl_801FBA98[0] - func_801B5900(fn_800E90EC(work + 0x60, (char *)actor + 0x60))) > lbl_801FBA98[0]) {
            active = 1;
        }
        if (fn_8009F76C(0x54) > 0) {
            active = 1;
        }
        if (active) {
            *(float *)((char *)actor + 0x9f4) += lbl_80338110;
        } else {
            *(float *)((char *)actor + 0x9f4) -= lbl_80338110;
        }
        if (*(float *)((char *)actor + 0x9f4) > lbl_801FBA9C[0]) {
            *(float *)((char *)actor + 0x9f4) = lbl_801FBA9C[0];
        }
        if (*(float *)((char *)actor + 0x9f4) < lbl_801FBAA0[0]) {
            *(float *)((char *)actor + 0x9f4) = lbl_801FBAA0[0];
        }
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xa78) |= 0x00800000;
        *(float *)(context + 0x1bc8) = *(float *)((char *)actor + 0x9f4) * lbl_801FBAA4[0] / lbl_801FBA9C[0];
        *(float *)(context + 0x1bb4) = *(float *)((char *)actor + 0x9f4) * lbl_801FBAA8[0] / lbl_801FBA9C[0];
        *(float *)(context + 0x1ba8) = *(float *)((char *)actor + 0x9f4) * lbl_801FBAA8[0] / lbl_801FBA9C[0];
    }
}

void fn_8006915C(void *actor)
{
    extern void (*lbl_80218924[])(void *);
    extern float lbl_80338110;
    extern void fn_800E9730(void *, float *, int, int);
    extern void fn_8019D93C(unsigned char *);
    float delta[3];

    lbl_80218924[*((unsigned char *)actor + 0x91)](actor);
    *(float *)((char *)actor + 0xa04) -= lbl_80338110;
    if (*(float *)((char *)actor + 0xa04) <= 1.1920928955078125e-7f) {
        *(float *)((char *)actor + 0xa04) = 0.0f;
    }
    delta[0] = *(float *)((char *)actor + 0x60) - *(float *)((char *)actor + 0x25c);
    delta[1] = *(float *)((char *)actor + 0x64) - *(float *)((char *)actor + 0x260);
    delta[2] = *(float *)((char *)actor + 0x68) - *(float *)((char *)actor + 0x264);
    fn_800E9730(*(void **)((char *)actor + 0x304), delta, 1, 0);
    fn_8019D93C(actor);
}

void fn_8006921C(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80068E90(void *, int);
    extern void fn_800FA450(void *, int);
    extern void fn_80067FB8(void *);
    extern void fn_8019D960(void *);
    extern unsigned char lbl_802C6280[];

    void *work = lbl_802C6280;

    *(unsigned char *)((char *)actor + 0x830) = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 3);
    fn_80068E90(actor, 2);
    fn_800FA450(work, 1);
    if (*(unsigned int *)((char *)actor + 0xa14) & 0x10000) {
        fn_80067FB8(actor);
        fn_80068E90(actor, 10);
        *(unsigned int *)((char *)actor + 0xa14) &= ~0x10000u;
        fn_800FE8C0(actor, 1, 11);
    } else {
        fn_8019D960(actor);
    }
}

void fn_800692CC(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float lbl_80338110;
    extern const float lbl_801FBAB4[], lbl_801FBAB8[], lbl_801FBABC[],
        lbl_801FBAC0[], lbl_801FBAC4[], lbl_801FBAC8[], lbl_801FBACC[],
        lbl_801FBAD0[], lbl_801FBAD4[];
    extern void fn_80067FB8(void *);
    extern void fn_80067D0C(void *);
    extern void fn_8009F65C(int);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_80129D10(int, int);
    extern void fn_800A3FB8(void *, int);
    unsigned char *a = actor;
    unsigned char *work = lbl_802C6280;
    float position[3];
    void *effect;
    struct ControllerContext {
        unsigned char pad0[0xa78];
        unsigned int flags;
        unsigned char pad1[0xc8c - 0xa7c];
        unsigned int mode;
        unsigned char pad2[0x1ba8 - 0xc90];
        float effect_1ba8;
        unsigned char pad3[0x1bb4 - 0x1bac];
        float effect_1bb4;
        unsigned char pad4[0x1bc8 - 0x1bb8];
        float effect_1bc8;
    } *context;

    a[0x830] = 0;
    switch (a[0x91]) {
    case 0:
        *(float *)(a + 0x270) = lbl_801FBAB4[0];
        *(unsigned int *)(a + 0xa14) |= 0x40000000;
        fn_80067FB8(actor);
        context = (void *)lbl_803381B0;
        *(unsigned int *)(a + 0x8c) &= ~0x8000u;
        if (!(context->mode & 0xffff0000))
            work[0x830] = 0xff;
        fn_80067D0C(actor);
        context = (void *)lbl_803381B0;
        context->flags &= ~0x00800000u;
        context->effect_1bc8 = lbl_801FBAB4[0];
        context->effect_1bb4 = lbl_801FBAB4[0];
        context->effect_1ba8 = lbl_801FBAB4[0];
        *(float *)(a + 0x70) += lbl_80338110 * lbl_801FBAB8[0];
        if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4)) {
            if (!(context->mode & 0xffff0000))
                fn_8009F65C(1);
            *(float *)(a + 0x64) = *(float *)(a + 0x2d4);
            *(float *)(a + 0x6c) = lbl_801FBAB4[0];
            a[0x91]++;
        }
        break;
    case 1:
        __builtin_memcpy(position, a + 0x19c, sizeof(position));
        position[0] += lbl_801FBAB4[0];
        position[1] += lbl_801FBABC[0];
        position[2] += lbl_801FBAB4[0];
        effect = fn_800C513C(0x126, 0, position);
        if (effect)
            fn_800C52FC(effect, 0x8000, 0xfd, 8, lbl_801FBAC0[0], 2, lbl_801FBAC4[0], lbl_801FBAB4[0], lbl_801FBAB4[0]);
        __builtin_memcpy(position, a + 0x19c, sizeof(position));
        position[0] += lbl_801FBAC8[0];
        position[1] += lbl_801FBACC[0];
        position[2] += lbl_801FBAB4[0];
        effect = fn_800C513C(0x126, 0, position);
        if (effect)
            fn_800C52FC(effect, 0x8000, 0xfd, 8, lbl_801FBAC0[0], 2, lbl_801FBAD0[0], lbl_801FBAB4[0], lbl_801FBAB4[0]);
        __builtin_memcpy(position, a + 0x19c, sizeof(position));
        position[0] += lbl_801FBAD4[0];
        position[1] += lbl_801FBACC[0];
        position[2] += lbl_801FBAB4[0];
        effect = fn_800C513C(0x126, 0, position);
        if (effect)
            fn_800C52FC(effect, 0x8000, 0xfd, 8, lbl_801FBAC0[0], 2, lbl_801FBAD0[0], lbl_801FBAB4[0], lbl_801FBAB4[0]);
        __builtin_memcpy(position, a + 0x19c, sizeof(position));
        position[0] += lbl_801FBAB4[0];
        position[1] += lbl_801FBACC[0];
        position[2] += lbl_801FBAC8[0];
        effect = fn_800C513C(0x126, 0, position);
        if (effect)
            fn_800C52FC(effect, 0x8000, 0xfd, 8, lbl_801FBAC0[0], 2, lbl_801FBAD0[0], lbl_801FBAB4[0], lbl_801FBAB4[0]);
        __builtin_memcpy(position, a + 0x19c, sizeof(position));
        position[0] += lbl_801FBAB4[0];
        position[1] += lbl_801FBACC[0];
        position[2] += lbl_801FBAD4[0];
        effect = fn_800C513C(0x126, 0, position);
        if (effect)
            fn_800C52FC(effect, 0x8000, 0xfd, 8, lbl_801FBAC0[0], 2, lbl_801FBAD0[0], lbl_801FBAB4[0], lbl_801FBAB4[0]);
        fn_80129D10(0, 0x71);
        fn_800A3FB8(actor, 5);
        a[0x91]++;
        break;
    case 2:
    default:
        break;
    }
}

void fn_800696E4(void* actor) {
}

extern void (*lbl_80218958[])(void *);

void fn_800696E8(void *actor)
{
    lbl_80218958[*((unsigned char *)actor + 0x91)](actor);
}

void fn_80069720(void *actor)
{
}

void fn_80069724(void *actor)
{
    extern float lbl_80338110;
    extern const float lbl_801FBAD8[], lbl_801FBADC[], lbl_801FBAE0[], lbl_801FBAE4[], lbl_801FBAE8[];
    extern float fn_800E9408(float current, float target, float limit);

    *(float *)((char *)actor + 0x6c) += fn_800E9408(
        *(float *)((char *)actor + 0x6c), lbl_801FBADC[0],
        lbl_80338110 * lbl_801FBAD8[0]);
    while (*(float *)((char *)actor + 0x6c) >= lbl_801FBAE0[0]) {
        *(float *)((char *)actor + 0x6c) -= lbl_801FBAE4[0];
    }
    while (*(float *)((char *)actor + 0x6c) <= lbl_801FBAE8[0]) {
        *(float *)((char *)actor + 0x6c) += lbl_801FBAE4[0];
    }
}

void fn_800697E8(void *actor)
{
    extern float lbl_80338110;
    extern const float lbl_801FBAEC[], lbl_801FBAF0[], lbl_801FBAF4[], lbl_801FBAF8[], lbl_801FBAFC[], lbl_801FBB00[];
    extern float fn_800E9408(float current, float target, float limit);

    *(float *)((char *)actor + 0x6c) += fn_800E9408(
        *(float *)((char *)actor + 0x6c), lbl_801FBAF0[0],
        lbl_80338110 * lbl_801FBAEC[0]);
    while (*(float *)((char *)actor + 0x6c) >= lbl_801FBAF4[0]) {
        *(float *)((char *)actor + 0x6c) -= lbl_801FBAF8[0];
    }
    while (*(float *)((char *)actor + 0x6c) <= lbl_801FBAFC[0]) {
        *(float *)((char *)actor + 0x6c) += lbl_801FBAF8[0];
    }
    *(float *)((char *)actor + 0x2d4) = lbl_801FBB00[0];
}

void fn_800698B8(void *actor)
{
    extern float lbl_80338110;
    extern const float lbl_801FBB04[], lbl_801FBB08[], lbl_801FBB0C[], lbl_801FBB10[], lbl_801FBB14[], lbl_801FBB18[], lbl_801FBB1C[];
    extern float fn_800E9408(float current, float target, float limit);
    extern void fn_800FE808(void *actor, float speed, float angle);
    extern void fn_800FE8C0(void *actor, int state, int action);

    *(float *)((char *)actor + 0x6c) += fn_800E9408(
        *(float *)((char *)actor + 0x6c), lbl_801FBB08[0],
        lbl_80338110 * lbl_801FBB04[0]);
    while (*(float *)((char *)actor + 0x6c) >= lbl_801FBB0C[0]) {
        *(float *)((char *)actor + 0x6c) -= lbl_801FBB10[0];
    }
    while (*(float *)((char *)actor + 0x6c) <= lbl_801FBB14[0]) {
        *(float *)((char *)actor + 0x6c) += lbl_801FBB10[0];
    }
    fn_800FE808(actor, lbl_80338110 * lbl_801FBB18[0],
        *(float *)((char *)actor + 0x70));
    if (*(float *)((char *)actor + 0x60) < lbl_801FBB1C[0]) {
        *(float *)((char *)actor + 0x60) = lbl_801FBB1C[0];
        fn_800FE8C0(actor, 1, 3);
    }
}

void fn_800699C0(void *actor)
{
    extern float lbl_80338110;
    extern const float lbl_801FBB20[], lbl_801FBB24[], lbl_801FBB28[], lbl_801FBB2C[], lbl_801FBB30[], lbl_801FBB34[], lbl_801FBB38[];
    extern float fn_800E9408(float current, float target, float limit);
    extern void fn_800FE808(void *actor, float speed, float angle);
    extern void fn_800FE8C0(void *actor, int state, int action);

    *(float *)((char *)actor + 0x6c) += fn_800E9408(
        *(float *)((char *)actor + 0x6c), lbl_801FBB24[0],
        lbl_80338110 * lbl_801FBB20[0]);
    while (*(float *)((char *)actor + 0x6c) >= lbl_801FBB28[0]) {
        *(float *)((char *)actor + 0x6c) -= lbl_801FBB2C[0];
    }
    while (*(float *)((char *)actor + 0x6c) <= lbl_801FBB30[0]) {
        *(float *)((char *)actor + 0x6c) += lbl_801FBB2C[0];
    }
    fn_800FE808(actor, lbl_80338110 * lbl_801FBB34[0],
        *(float *)((char *)actor + 0x70));
    if (*(float *)((char *)actor + 0x60) > lbl_801FBB38[0]) {
        *(float *)((char *)actor + 0x60) = lbl_801FBB38[0];
        fn_800FE8C0(actor, 1, 3);
    }
}
