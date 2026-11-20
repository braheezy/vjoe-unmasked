#include "include_asm.h"

void fn_80060094(void *actor)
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

void fn_800600F4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FB1C8[], lbl_801FB1CC[];
    extern void (*lbl_80218010[])(void *);
    extern unsigned char lbl_8021806C[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    float height;

    *(float *)(bytes + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        bytes[0x15b] = 0;
    if (bytes[0x15b] == 0) {
        if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2e0)) {
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2e0);
            *(unsigned int *)(bytes + 0x174) = 0x200000;
            *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2e0);
        }
        if (*(unsigned int *)(bytes + 0x8c) & 0x2000) {
            height = *(float *)(bytes + 0x2d4) + lbl_801FB1C8[0];
            if (*(float *)(bytes + 0x64) < height) {
                *(float *)(bytes + 0x260) = height;
                *(float *)(bytes + 0x64) = height;
                *(unsigned int *)(bytes + 0x7e8) = 0;
                *(float *)(bytes + 0x7ec) = lbl_801FB1CC[0];
                *(float *)(bytes + 0x7f0) = lbl_801FB1CC[0];
                bytes[0x7e7] = 0;
                *(unsigned int *)(bytes + 0x174) = 0x100000;
            }
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000))
            lbl_80218010[bytes[0x90]](actor);
        else
            bytes[0x830] = 0;
        *(float *)(bytes + 0x60) = lbl_801FB1CC[0];
    } else if (bytes[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7a8) < 0)
        fn_800A402C(actor);
    else {
        if (!(*(unsigned int *)(bytes + 0x7a8) & 0x10))
            fn_800DD9A0(actor, lbl_8021806C);
        fn_800DD4C4(actor);
    }
}

void fn_80060250(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *work = bytes + 0x5e8;

    if ((unsigned int)(bytes[0x95] - 3) > 12) {
        if (*(short *)(work + 0x102) != 0 ||
            (*(short *)(work + 0x100) != 0 && bytes[0x797] == 0))
            fn_800FE8C0(actor, 3, 0);
    } else if (*(short *)(work + 0x102) != 0) {
        if (*(unsigned int *)(*(unsigned char **)(work + 0xc0) + 0x38) & 0x10)
            fn_800FE8C0(actor, 2, 5);
        else
            fn_800FE8C0(actor, 2, 4);
    }
}

void fn_800602EC(void *actor)
{
    typedef struct { float v[3]; } Vector;
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_8006186C(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_802180A4[];
    extern const float lbl_801FB1D0[], lbl_801FB1D4[], lbl_801FB1D8[];
    extern const float lbl_801FB1DC[], lbl_801FB1E0[], lbl_801FB1E4[];
    extern const float lbl_801FB1E8[], lbl_801FB1EC[], lbl_801FB1F0[], lbl_801FB1F4[];
    unsigned char *bytes = actor;

    *(int *)(bytes + 0x7a8) = 1;
    *(short *)(bytes + 0x832) = 10;
    bytes[0x830] = 0;
    *(float *)(bytes + 0x2e8) = lbl_801FB1D0[0];
    fn_800DD9A0(actor, lbl_802180A4);
    *(unsigned int *)(bytes + 0x8c) &= ~0x700u;
    *(short *)(bytes + 0xfac) = 1;
    if (bytes[0x95] == 0) {
        *(float *)(bytes + 0x25c) = lbl_801FB1D4[0];
        *(float *)(bytes + 0x260) = lbl_801FB1D4[0];
        *(float *)(bytes + 0x264) = lbl_801FB1D4[0];
        *(float *)(bytes + 0x2d4) = lbl_801FB1D8[0];
        *(Vector *)(bytes + 0x7ac) = *(Vector *)(bytes + 0x60);
        *(Vector *)(bytes + 0x60) = *(Vector *)(bytes + 0x7c4);
        fn_8006186C(actor);
        *(Vector *)(bytes + 0x60) = *(Vector *)(bytes + 0x7ac);
        fn_800FE8C0(actor, 1, 0);
    } else if (bytes[0x95] == 1 || (unsigned char)(bytes[0x95] - 0x10) <= 9) {
        *(float *)(bytes + 0x2d4) = lbl_801FB1D8[0];
        fn_800FE8C0(actor, 1, 1);
    } else if (bytes[0x95] == 2 || (unsigned char)(bytes[0x95] - 0x20) <= 9) {
        *(unsigned int *)(bytes + 0x8c) |= 0x2000u;
        *(float *)(bytes + 0x60) = lbl_801FB1DC[0];
        fn_800FE8C0(actor, 1, 2);
    } else {
        if (bytes[0x95] == 3)
            *(float *)(bytes + 0x26c) = lbl_801FB1E0[0];
        else if (bytes[0x95] == 4)
            *(float *)(bytes + 0x26c) = lbl_801FB1E4[0];
        else if (bytes[0x95] == 5)
            *(float *)(bytes + 0x26c) = lbl_801FB1E8[0];
        else if (bytes[0x95] == 6)
            *(float *)(bytes + 0x26c) = lbl_801FB1DC[0];
        else if (bytes[0x95] == 7)
            *(float *)(bytes + 0x26c) = lbl_801FB1EC[0];
        else if (bytes[0x95] == 8)
            *(float *)(bytes + 0x26c) = lbl_801FB1F0[0];
        else
            return;
        *(float *)(bytes + 0x268) = lbl_801FB1F4[0];
        *(float *)(bytes + 0x2d4) = lbl_801FB1D8[0];
        fn_800FE8C0(actor, 1, 1);
    }
}

void fn_80060510(void *actor)
{
    extern void (*lbl_8021802C[4])(void *actor);
    lbl_8021802C[((unsigned char *)actor)[0x91]](actor);
}

void fn_80060548(void *actor)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FB1F8[], lbl_801FB1FC[];
    extern unsigned char lbl_802180DC[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_8006186C(void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float movement[3];

    *(float *)(bytes + 0xa4) += step;
    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 0, 0, 0x80000001, 2);
        *(float *)(bytes + 0xa4) = lbl_801FB1F8[0];
        *(Position *)(bytes + 0x25c) = *(Position *)(bytes + 0x60);
        *(unsigned int *)(bytes + 0x174) &= ~0x300000u;
        ++bytes[0x92];
        break;
    case 1:
        fn_800E36CC(bytes);
        fn_800DD9A0(actor, lbl_802180DC);
        fn_801C8CA8((float *)(bytes + 0x7c4), movement, step);
        fn_801C8C60((float *)(bytes + 0x60), movement, (float *)(bytes + 0x60));
        fn_8006186C(actor);
        fn_801C8C60((float *)(bytes + 0x60), movement, movement);
        if (*(unsigned int *)(bytes + 0x174) & 0x300020)
            fn_800FE8C0(actor, 3, 0);
        if (*(float *)(bytes + 0xa4) > lbl_801FB1FC[0])
            fn_800FE8C0(actor, 3, 0);
        break;
    }
}

void fn_800606A8(void *actor)
{
    typedef struct { float v[3]; } Vector;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FB200[];
    extern float lbl_802C62E0[];
    extern unsigned char lbl_802180DC[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_801C8C84(float *, float *, float *);
    extern float fn_801C8D08(float *);
    extern void fn_800EA3D0(float *, float *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_8006186C(void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    Vector temp;
    float distance;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(bytes + 0xa4) += step;
    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 0, 0, 0x80000001, 2);
        *(float *)(bytes + 0xa4) = lbl_801FB200[0];
        *(Vector *)(bytes + 0x25c) = *(Vector *)(bytes + 0x60);
        *(unsigned int *)(bytes + 0x174) &= ~0x300000u;
        ++bytes[0x92];
        break;
    case 1:
        fn_800E36CC(bytes);
        fn_801C8C84(lbl_802C62E0, (float *)(bytes + 0x60), temp.v);
        distance = fn_801C8D08(temp.v);
        if (distance < lbl_801FB200[0])
            distance = -distance;
        if (*(float *)(bytes + 0x26c) > distance) {
            fn_801C8C84(lbl_802C62E0, (float *)(bytes + 0x60), (float *)(bytes + 0x7c4));
            fn_800EA3D0((float *)(bytes + 0x7c4), (float *)(bytes + 0x7c4));
            ++bytes[0x92];
        }
        break;
    case 2:
        fn_800DD9A0(actor, lbl_802180DC);
        fn_801C8CA8((float *)(bytes + 0x7c4), temp.v, step * *(float *)(bytes + 0x268));
        fn_801C8C60((float *)(bytes + 0x60), temp.v, (float *)(bytes + 0x60));
        fn_8006186C(actor);
        fn_801C8C60((float *)(bytes + 0x60), temp.v, temp.v);
        if (*(unsigned int *)(bytes + 0x174) & 0x300020u)
            fn_800FE8C0(actor, 3, 0);
        break;
    }
}

void fn_80060868(void *actor)
{
    typedef struct { float v[3]; } Vector;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FB204[], lbl_801FB208[], lbl_801FB20C[];
    extern const float lbl_801FB210[], lbl_801FB214[];
    extern float lbl_802C62E0[];
    extern unsigned char lbl_802180DC[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern float fn_801C8D08(float *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_8006186C(void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    Vector temp;
    float distance;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(bytes + 0xa4) += step;
    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 0, 0, 0x80000001, 2);
        *(float *)(bytes + 0x80) = *(float *)(bytes + 0x7c) = *(float *)(bytes + 0x78) = lbl_801FB204[0];
        *(float *)(bytes + 0xa4) = lbl_801FB208[0];
        *(Vector *)(bytes + 0x25c) = *(Vector *)(bytes + 0x60);
        ++bytes[0x92];
        break;
    case 1:
        fn_800E36CC(bytes);
        *(float *)(bytes + 0x7c4) = *(float *)(bytes + 0x60);
        fn_801C8C84((float *)(bytes + 0x7c4), (float *)(bytes + 0x60), temp.v);
        fn_800EA3D0(temp.v, (float *)(bytes + 0x7ac));
        fn_801C8CA8((float *)(bytes + 0x7ac), temp.v, step * *(float *)(bytes + 0x268) * lbl_801FB20C[0]);
        fn_801C8C60((float *)(bytes + 0x60), temp.v, (float *)(bytes + 0x60));
        fn_801C8C84((float *)(bytes + 0x7c4), (float *)(bytes + 0x60), temp.v);
        distance = fn_801C8D08(temp.v);
        if (*(float *)(bytes + 0x268) * lbl_801FB20C[0] >= (distance < lbl_801FB208[0] ? -distance : distance)) {
            *(float *)(bytes + 0x80) = *(float *)(bytes + 0x7c) = *(float *)(bytes + 0x78) = lbl_801FB210[0];
            *(Vector *)(bytes + 0x60) = *(Vector *)(bytes + 0x7c4);
            *(float *)(bytes + 0x2d4) = lbl_801FB214[0];
            *(unsigned int *)(bytes + 0x8c) &= ~0x2000u;
            *(unsigned int *)(bytes + 0x174) &= ~0x300000u;
            fn_801C8C84(lbl_802C62E0, (float *)(bytes + 0x7c4), temp.v);
            fn_800EA3D0(temp.v, (float *)(bytes + 0x7ac));
            ++bytes[0x92];
        }
        break;
    case 2:
        fn_800E36CC(bytes);
        fn_800DD9A0(actor, lbl_802180DC);
        fn_801C8CA8((float *)(bytes + 0x7ac), temp.v, step * *(float *)(bytes + 0x268));
        fn_801C8C60((float *)(bytes + 0x60), temp.v, (float *)(bytes + 0x60));
        fn_8006186C(actor);
        fn_801C8C60((float *)(bytes + 0x60), temp.v, temp.v);
        if (*(unsigned int *)(bytes + 0x174) & 0x300020u)
            fn_800FE8C0(actor, 3, 0);
        break;
    }
}

extern void (*lbl_8021803C[])(void*);

void fn_80060AF8(void* actor)
{
    lbl_8021803C[((unsigned char*)actor)[0x92]](actor);
}

void fn_80060B30(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FB218[], lbl_801FB21C[], lbl_801FB220[], lbl_801FB224[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern unsigned int fn_8019D630(void);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_800E36CC(unsigned char *);
    unsigned char *bytes = actor;
    unsigned char *player = lbl_802C6280;
    unsigned int delay;

    switch (bytes[0x93]) {
    case 0:
        fn_800E348C(bytes, 0, 0, 0x11, 6);
        delay = (fn_8019D630() & 15) + 30;
        *(unsigned short *)(bytes + 0x9c) = *(unsigned short *)(bytes + 0x98) + delay;
        bytes[0x93] = 1;
    case 1:
        *(float *)(bytes + 0x70) += fn_800E9358(bytes + 0x60, player + 0x60, *(float *)(bytes + 0x70), lbl_801FB218[0]);
        while (*(float *)(bytes + 0x70) >= lbl_801FB21C[0])
            *(float *)(bytes + 0x70) -= lbl_801FB220[0];
        while (*(float *)(bytes + 0x70) <= lbl_801FB224[0])
            *(float *)(bytes + 0x70) += lbl_801FB220[0];
        if (*(unsigned short *)(bytes + 0x9c) == 0)
            fn_800FE8D8(actor, 1, 3, 1, 0);
        else
            --*(unsigned short *)(bytes + 0x9c);
        break;
    }
    fn_800E36CC(bytes);
}

void fn_80060C7C(void *actor)
{
    typedef struct { float v[3]; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_802180DC[];
    extern const Vector lbl_801FB228;
    extern const float lbl_801FB234[], lbl_801FB238[], lbl_801FB23C[];
    extern const float lbl_801FB240[], lbl_801FB244[], lbl_801FB248[], lbl_801FB24C[];
    extern const float lbl_801FB250[], lbl_801FB254[], lbl_801FB258[], lbl_801FB25C[];
    extern const float lbl_801FB260[], lbl_801FB264[], lbl_801FB268[], lbl_801FB26C[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800DD14C(void *, float *, float *, unsigned int *, int);
    extern float fn_800E9F74(float, int);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_8006186C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned int fn_8019D630(void);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_800C513C(int, int, void *);
    unsigned char *bytes = actor;
    unsigned char *player = lbl_802C6280;
    Vector probe, position;
    float speed;
    unsigned int hitFlags;
    unsigned char *effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (bytes[0x93]) {
    case 0:
        fn_800E348C(bytes, 1, 0, 0x11, 2);
        if (*(float *)(player + 0x68) > *(float *)(bytes + 0x68))
            *(float *)(bytes + 0x2ec) = lbl_801FB234[0];
        else
            *(float *)(bytes + 0x2ec) = lbl_801FB238[0];
        *(float *)(bytes + 0xa4) = lbl_801FB23C[0];
        bytes[0x7d0] = 0;
        ++bytes[0x93];
        /* fall through */
    case 1:
        if (*(float *)(bytes + 0xa4) <= lbl_801FB234[0]) {
            probe.v[1] = probe.v[0] = lbl_801FB234[0];
            probe.v[2] = lbl_801FB240[0];
            fn_800DD14C(actor, probe.v, &speed, &hitFlags, 0);
            *(float *)(bytes + 0x7b0) = speed * lbl_801FB244[0];
            if (*(float *)(bytes + 0x7b0) < lbl_801FB248[0])
                *(float *)(bytes + 0x7b0) = lbl_801FB248[0];
            if ((*(unsigned int *)(player + 0x90) & 0xffff0000u) == 0x01050000u)
                *(float *)(bytes + 0x7b0) += lbl_801FB24C[0];
            ++bytes[0x93];
        } else {
            *(float *)(bytes + 0xa4) = fn_800E9F74(*(float *)(bytes + 0xa4) - step, 2);
        }
        break;
    case 2:
        *(float *)(bytes + 0x7ec) = step * lbl_801FB250[0];
        *(float *)(bytes + 0x70) += fn_800E93E8(*(float *)(bytes + 0x70), *(float *)(bytes + 0x2ec), step * lbl_801FB254[0]);
        while (*(float *)(bytes + 0x70) >= lbl_801FB238[0])
            *(float *)(bytes + 0x70) -= lbl_801FB258[0];
        while (*(float *)(bytes + 0x70) <= lbl_801FB25C[0])
            *(float *)(bytes + 0x70) += lbl_801FB258[0];
        fn_800FE808(actor, step * lbl_801FB260[0], *(float *)(bytes + 0x70));
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7b0) * step;
        *(float *)(bytes + 0x7b0) -= step + step;
        fn_8006186C(actor);
        if (*(float *)(bytes + 0x260) - *(float *)(bytes + 0x64) > lbl_801FB234[0])
            fn_800DD9A0(actor, lbl_802180DC);
        if (*(float *)(bytes + 0x7b0) < lbl_801FB234[0] && bytes[0x7d0] == 0) {
            bytes[0x7d0] = 1;
            if (fn_8019D630() & 1) {
                *(float *)(bytes + 0x7b0) = speed * lbl_801FB244[0];
                if (*(float *)(bytes + 0x7b0) < lbl_801FB248[0])
                    *(float *)(bytes + 0x7b0) = lbl_801FB248[0];
            }
        }
        if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x2d4)) {
            position = lbl_801FB228;
            fn_800FE8C0(actor, 1, 0);
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2d4);
            fn_801C8C60((float *)(bytes + 0x19c), position.v, position.v);
            effect = fn_800C513C(0x12e, 1, &position);
            if (effect != 0) {
                *(unsigned int *)(effect + 0x10c) = 0x01040100;
                *(float *)(effect + 0xc4) = lbl_801FB264[0];
                *(float *)(effect + 0x98) = lbl_801FB268[0];
                *(float *)(effect + 0x238) = lbl_801FB26C[0];
            }
            *(float *)(bytes + 0x6c) = lbl_801FB234[0];
        }
        break;
    }
    fn_800E36CC(bytes);
}

extern void (*lbl_80218044[])(void *actor);

void fn_80061020(void *actor)
{
    lbl_80218044[((unsigned char *)actor)[0x91]](actor);
}

void fn_80061058(void *actor)
{
    typedef struct { float v[3]; } Vector;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FB270[], lbl_801FB274[], lbl_801FB278[], lbl_801FB27C[];
    extern const float lbl_801FB280[], lbl_801FB284[], lbl_801FB288[], lbl_801FB28C[];
    extern void fn_80061614(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_8019D768(float *, float *);
    extern void fn_80061674(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    unsigned char *bytes = actor;
    Vector position, projected;
    float margin;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (bytes[0x92]) {
    case 0:
        if (*(unsigned int *)(bytes + 0x7a8) & 0x200)
            fn_80061614(actor);
        fn_800E348C(bytes, 1, 0, 5, 6);
        *(unsigned int *)(bytes + 0x8c) &= ~0x8000u;
        *(unsigned int *)(bytes + 0x7a8) |= 0x10;
        bytes[0x830] = 0;
        if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
            *(float *)(bytes + 0x70) = lbl_801FB270[0];
        else
            *(float *)(bytes + 0x70) = lbl_801FB274[0];
        bytes[0x7e7] = 2;
        *(float *)(bytes + 0x7ec) = lbl_801FB278[0];
        *(float *)(bytes + 0x7f0) = lbl_801FB27C[0];
        *(unsigned int *)(bytes + 0x7e8) = 0x80000100u;
        bytes[0x2c0] = 0;
        ++bytes[0x92];
        /* fall through */
    case 1:
        if (bytes[0x2c0] != 0 || (*(unsigned int *)(bytes + 0x174) & 0x20))
            goto advance;
        fn_800067D0(*(signed char *)(bytes + 0x794),
                    *(unsigned int *)(bytes + 0x8c) & 0x80000u,
                    bytes + 0x60, bytes + 0x6c, 0, &position, 0, 0);
        projected = position;
        fn_8019D768(projected.v, position.v);
        margin = step * lbl_801FB280[0];
        if (lbl_801FB284[0] - margin < position.v[0] || margin > position.v[0]) {
        advance:
            bytes[0x92] = 2;
        }
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2d4) || bytes[0x7e7] == 0)
            bytes[0x92] = 2;
        fn_80061674(actor);
        break;
    case 2:
        fn_800FE8C0(actor, 3, 0);
        break;
    }
    fn_800E36CC(bytes);
    *(float *)(bytes + 0x7ec) += step *
        (*(float *)(bytes + 0x7ec) > lbl_801FB270[0] ? lbl_801FB288[0] : lbl_801FB28C[0]);
    fn_800FE808(actor, *(float *)(bytes + 0x7f0) * step, *(float *)(bytes + 0x70));
}

void fn_8006129C(void *actor)
{
    typedef struct { float v[3]; } Vector;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FB290[], lbl_801FB294[], lbl_801FB298[];
    extern const float lbl_801FB29C[], lbl_801FB2A0[], lbl_801FB2A4[];
    extern void fn_80061614(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_8019D768(float *, float *);
    extern void fn_80061674(void *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    Vector position, projected;
    float speed;
    float margin;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(bytes + 0x7ec) = step * lbl_801FB290[0];
    switch (bytes[0x92]) {
    case 0:
        if (*(unsigned int *)(bytes + 0x7a8) & 0x200)
            fn_80061614(actor);
        fn_800E348C(bytes, 1, 0, 5, 6);
        *(unsigned int *)(bytes + 0x8c) &= ~0x8000u;
        *(unsigned int *)(bytes + 0x7a8) |= 0x10;
        bytes[0x830] = 0;
        if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
            *(float *)(bytes + 0x70) = lbl_801FB294[0];
        else
            *(float *)(bytes + 0x70) = lbl_801FB298[0];
        *(float *)(bytes + 0x7bc) = lbl_801FB294[0];
        *(float *)(bytes + 0x7b0) = *(float *)(bytes + 0x64);
        bytes[0x2c0] = 0;
        ++bytes[0x92];
        /* fall through */
    case 1:
        speed = *(float *)(bytes + 0x7bc);
        *(float *)(bytes + 0x7bc) = speed + step * lbl_801FB29C[0];
        *(float *)(bytes + 0x64) = *(float *)(bytes + 0x7b0) + speed;
        if (*(float *)(bytes + 0x7bc) > lbl_801FB2A0[0])
            *(float *)(bytes + 0x7bc) = lbl_801FB2A0[0];
        *(float *)(bytes + 0x7f0) = lbl_801FB2A4[0];
        fn_800FE808(actor, step * lbl_801FB2A4[0], *(float *)(bytes + 0x70));
        if (bytes[0x2c0] != 0 || (*(unsigned int *)(bytes + 0x174) & 0x20))
            goto advance;
        fn_800067D0(*(signed char *)(bytes + 0x794),
                    *(unsigned int *)(bytes + 0x8c) & 0x80000u,
                    bytes + 0x60, bytes + 0x6c, 0, &position, 0, 0);
        projected = position;
        fn_8019D768(projected.v, position.v);
        margin = step * 20.0f;
        if (512.0f - margin < position.v[0] || margin > position.v[0]) {
        advance:
            ++bytes[0x92];
        }
        fn_80061674(actor);
        fn_800E36CC(bytes);
        break;
    case 2:
        fn_800FE8C0(actor, 3, 0);
        break;
    }
}

void fn_800614C0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FB2B0[], lbl_801FB2B4[], lbl_801FB2B8[];
    extern const float lbl_801FB2BC[], lbl_801FB2C0[];
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(bytes + 0xa4) += step;
    *(float *)(bytes + 0x7e0) -= step;
    switch (bytes[0x92]) {
    case 0:
        *(float *)(bytes + 0xa4) = lbl_801FB2B0[0];
        *(unsigned short *)(bytes + 0x9c) = 0;
        *(float *)(bytes + 0x7e0) = lbl_801FB2B4[0];
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x01000000) {
            bytes[0x92] = 1;
            *(float *)(bytes + 0x7e0) = lbl_801FB2B4[0];
        }
        if ((*(unsigned short *)(bytes + 0x9c) ^= 1) != 0)
            *(float *)(bytes + 0x68) += lbl_801FB2B8[0];
        else
            *(float *)(bytes + 0x68) -= lbl_801FB2B8[0];
        if (*(float *)(bytes + 0x7e0) <= lbl_801FB2B0[0])
            fn_800FE8D8(actor, 1, 3, 0, 0);
        break;
    }
    *(float *)(bytes + 0x7ec) -= step * lbl_801FB2BC[0];
    if (*(float *)(bytes + 0x7ec) < lbl_801FB2C0[0])
        *(float *)(bytes + 0x7ec) = lbl_801FB2C0[0];
    *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7ec) * step;
}

void fn_80061614(void *actor)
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

void fn_80061674(void *actor)
{
    typedef struct { unsigned int words[14]; } Record;
    extern const Record lbl_801FB2C8;
    extern const float lbl_801FB300[], lbl_801FB304[], lbl_801FB308[];
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800DD9A0(void *, void *);
    Record record = lbl_801FB2C8;
    float position[3];
    float *matrix = fn_8019D610(*(void **)((unsigned char *)actor + 0x84), 0);

    position[0] = matrix[24] + lbl_801FB300[0];
    position[1] = matrix[25] - lbl_801FB304[0];
    position[2] = matrix[26] + lbl_801FB308[0];
    fn_801C8A50(matrix, position, (float *)&record.words[1]);
    fn_800DD9A0(actor, &record);
}

void fn_80061768(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FB30C[];
    extern void *fn_800A1FE0(void *, void *);
    extern void *fn_800A2080(void *, void *);
    extern int fn_80129D10(int, int);
    extern int fn_800A0780(void *, int);
    extern void fn_800F947C(int, void *, unsigned char);
    extern void fn_800A1198(void *);
    unsigned char *bytes = actor;
    unsigned char *effect;

    if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u)
        effect = fn_800A1FE0(actor, 0);
    else
        effect = fn_800A2080(actor, 0);
    fn_80129D10(0, 0x6f);
    if (effect != 0)
        *(float *)(effect + 0x44) += lbl_801FB30C[0];

    if (bytes[0x95] > 9) {
        while (bytes[0x95] > 15)
            bytes[0x95] -= 16;
        if (fn_800A0780(actor, bytes[0x95]) != 0)
            fn_800F947C(0, bytes + 0x60, bytes[0x831]);
    }
    *(unsigned int *)(bytes + 0x8c) &= ~0x9000u;
    *(unsigned int *)(bytes + 0x7a8) |= 0x80000000u;
    fn_800A1198(actor);
}

void fn_80061860(void* actor) {
}

void fn_80061864(void* actor)
{
}

void fn_80061868(void* actor) {
}

void fn_8006186C(void *actor)
{
    typedef struct { float v[3]; } Vector;
    extern const Vector lbl_801FB310;
    extern const float lbl_801FB31C[], lbl_801FB320[], lbl_801FB324[];
    extern const float lbl_801FB328[], lbl_801FB32C[], lbl_801FB330[];
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern float fn_801C8D4C(float *, float *);
    extern float func_801B5478(float);
    unsigned char *bytes = actor;
    Vector axis = lbl_801FB310;
    Vector direction;
    float dot;

    fn_801C8C84((float *)(bytes + 0x60), (float *)(bytes + 0x25c), direction.v);
    fn_800EA3D0(direction.v, direction.v);
    dot = fn_801C8D4C(axis.v, direction.v);
    if (dot < lbl_801FB31C[0])
        dot = lbl_801FB31C[0];
    if (dot > lbl_801FB320[0])
        dot = lbl_801FB320[0];
    if (*(float *)(bytes + 0x260) - *(float *)(bytes + 0x64) > lbl_801FB324[0]) {
        *(float *)(bytes + 0x70) = lbl_801FB328[0];
        *(float *)(bytes + 0x6c) = func_801B5478(dot);
    } else {
        *(float *)(bytes + 0x70) = lbl_801FB324[0];
        *(float *)(bytes + 0x6c) = -func_801B5478(dot);
    }
    if (*(float *)(bytes + 0x70) > lbl_801FB324[0])
        *(float *)(bytes + 0x6c) = -*(float *)(bytes + 0x6c) + lbl_801FB328[0];
    while (*(float *)(bytes + 0x6c) >= lbl_801FB328[0])
        *(float *)(bytes + 0x6c) -= lbl_801FB32C[0];
    while (*(float *)(bytes + 0x6c) <= lbl_801FB330[0])
        *(float *)(bytes + 0x6c) += lbl_801FB32C[0];
}
