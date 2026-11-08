#include "include_asm.h"

extern const float lbl_801FA140[], lbl_801FA144[], lbl_801FA148[];

extern unsigned char lbl_802162E0[], lbl_80216350[];

extern unsigned char *lbl_803381B0;

extern void *fn_800DD9A0(void *, void *);

extern void fn_801A8D30(void *, float);

extern int fn_8004D6D4(unsigned char *, unsigned int, unsigned int, int, unsigned int);

extern int fn_800E36CC(unsigned char *);

extern void fn_800FE8C0(void *, int, int);

void fn_8004C8B8(unsigned char *actor)
{
    *(unsigned int *)(actor + 0xb8c) = *(unsigned int *)(actor + 0x168);
    *(float *)(actor + 0x2e8) = lbl_801FA140[0];
    fn_800DD9A0(actor, lbl_802162E0);
    if (actor[0x95] != 15) {
        fn_800DD9A0(actor, lbl_80216350);
        *(short *)(actor + 0xfac) = 1000;
        fn_801A8D30(actor, lbl_801FA144[0]);
    } else {
        *(short *)(actor + 0xfac) = 0;
        actor[0x277] = 240;
        *(unsigned int *)(actor + 0x8c) |= 0x10;
    }
    *(unsigned int *)(actor + 0x8c) |= 0x1000000;
    *(int *)(actor + 0xad0) = 3;
    *(int *)(actor + 0xb14) = *(int *)(actor + 0xa8c) = *(int *)(actor + 0xa48) = 2;
    *(float *)(actor + 0x80) = *(float *)(actor + 0x7c) = *(float *)(actor + 0x78) = lbl_801FA148[0];
    actor[0x1041] = actor[0x830] = 0;
    fn_8004D6D4(actor, 0x80000000, 0, 17, 0);
    fn_800E36CC(actor);
    *(unsigned int *)(actor + 0x7a8) |= 1;
    fn_800FE8C0(actor, 1, 0);
    if (actor[0x95] == 15) {
        actor[0x90] = 7;
        if (*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x8000000)
            actor[0x90] = 8;
    } else if (actor[0x95] == 14) {
        actor[0x90] = 8;
    } else {
        actor[0x90] = 1;
    }
}

extern void (*lbl_8021708C[])(unsigned char *actor);

void fn_8004CA10(unsigned char *actor)
{
    lbl_8021708C[actor[0x91]](actor);
    if (*(short *)(actor + 0xfac) < 250) {
        *(short *)(actor + 0x9b8) = 2;
    } else if (*(short *)(actor + 0xfac) < 666) {
        *(short *)(actor + 0x9b8) = 1;
    } else {
        *(short *)(actor + 0x9b8) = 0;
    }
}

void fn_8004CA7C(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float fn_8019D6A4(void);
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_8004CC3C(void *);
    extern int fn_8004CC44(unsigned char *);
    extern const float lbl_801FA14C[], lbl_801FA150[], lbl_801FA154[];
    extern const float lbl_801FA158[], lbl_801FA15C[], lbl_801FA160[];
    extern const float lbl_801FA164[], lbl_801FA168[];
    typedef struct { float x, y, z; } Vector;
    unsigned char *target = lbl_802C6280;
    Vector position;

    *(float *)(actor + 0xa4) -= *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x92]) {
    case 0:
        if (fn_8004CC3C(actor))
            return;
        fn_8004D6D4(actor, 0x80000000, 0, 1, 4);
        actor[0x92]++;
    case 1:
        *(float *)(actor + 0xa4) = fn_8019D6A4() * lbl_801FA14C[0] + lbl_801FA150[0];
        actor[0x92]++;
    case 2:
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
            *(float *)(actor + 0x70), lbl_801FA154[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FA158[0])
            *(float *)(actor + 0x70) -= lbl_801FA15C[0];
        while (*(float *)(actor + 0x70) <= lbl_801FA160[0])
            *(float *)(actor + 0x70) += lbl_801FA15C[0];
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xa4) < lbl_801FA164[0])
            fn_8004CC44(actor);
        break;
    }
    position = *(Vector *)(actor + 0x19c);
    position.y += lbl_801FA168[0];
}

int fn_8004CC3C(void *actor) {
    return 0;
}

int fn_8004CC44(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float fn_8019D6A4(void);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *target = lbl_802C6280;
    float random = fn_8019D6A4();
    float distance = *(float *)(actor + 0x68) - *(float *)(target + 0x68);
    if (distance < 0.0f)
        distance = -distance;
    if (*(short *)(actor + 0x9b8) == 0) {
        if (target[0x90] == 2) {
            fn_800FE8C0(actor, 1, 1);
        } else if (distance > 500.0f) {
            fn_800FE8C0(actor, 1, 14);
        } else if (distance > 230.00001525878906f) {
            if (random < 0.2f) {
                fn_800FE8C0(actor, 1, 7);
            } else if (random < 0.4f) {
                fn_800FE8C0(actor, 1, 8);
            } else if (random < 0.6f) {
                fn_800FE8C0(actor, 1, 1);
            }
        } else if (distance > 115.0f) {
            fn_800FE8C0(actor, 1, 2);
        } else {
            fn_800FE8C0(actor, 1, 2);
        }
    }
    return 0;
}

extern unsigned char *lbl_803381B0;

extern void (*lbl_802170C8[])(unsigned char *actor);

extern float fn_800E9F74(float value, int places);

void fn_8004CD88(unsigned char *actor)
{
    float step = *(float *)(lbl_803381B0 + 0x52484);
    lbl_802170C8[actor[0x92]](actor);
    *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
}

void fn_8004CDF4(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_8019D6A4(void);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801FA188[], lbl_801FA18C[], lbl_801FA190[], lbl_801FA194[];
    extern const float lbl_801FA198[], lbl_801FA19C[], lbl_801FA1A8[], lbl_801FA1AC[], lbl_801FA1B0[];
    int abs(int);
    unsigned char *target = lbl_802C6280;
    int distance = (int)(*(float *)(actor + 0x68) - *(float *)(target + 0x68));
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
        *(float *)(actor + 0x70), step * lbl_801FA188[0]);
    distance = abs(distance);
    while (*(float *)(actor + 0x70) >= lbl_801FA18C[0])
        *(float *)(actor + 0x70) -= lbl_801FA190[0];
    while (*(float *)(actor + 0x70) <= lbl_801FA194[0])
        *(float *)(actor + 0x70) += lbl_801FA190[0];
    switch (actor[0x92]) {
    case 0:
        fn_8004D6D4(actor, 0x80000001, 0, 1, 6);
        *(float *)(actor + 0xb0) = fn_8019D6A4() * lbl_801FA198[0] + lbl_801FA19C[0];
        actor[0x92]++;
    case 1:
        *(float *)(actor + 0xb0) -= step;
        if ((float)distance <= lbl_801FA1A8[0] || *(float *)(actor + 0xb0) < lbl_801FA1AC[0]) {
            fn_800FE8C0(actor, 1, 0);
        } else {
            fn_800FE808(actor, step * lbl_801FA1B0[0], *(float *)(actor + 0x70));
            fn_800E36CC(actor);
        }
        break;
    }
}

void fn_8004CFD8(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_8019D6A4(void);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801FA1B4[], lbl_801FA1B8[], lbl_801FA1BC[], lbl_801FA1C0[];
    extern const float lbl_801FA1C4[], lbl_801FA1D0[], lbl_801FA1D4[], lbl_801FA1D8[];
    int abs(int);
    unsigned char *target = lbl_802C6280;
    int distance = (int)(*(float *)(actor + 0x68) - *(float *)(target + 0x68));
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
        *(float *)(actor + 0x70), step * lbl_801FA1B4[0]);
    distance = abs(distance);
    while (*(float *)(actor + 0x70) >= lbl_801FA1B8[0])
        *(float *)(actor + 0x70) -= lbl_801FA1BC[0];
    while (*(float *)(actor + 0x70) <= lbl_801FA1C0[0])
        *(float *)(actor + 0x70) += lbl_801FA1BC[0];
    switch (actor[0x92]) {
    case 0:
        fn_8004D6D4(actor, 0x80000001, 0, 1, 6);
        *(float *)(actor + 0xb0) = fn_8019D6A4() * lbl_801FA1C4[0] + lbl_801FA1C4[0];
        actor[0x92] = 1;
    case 1:
        *(float *)(actor + 0xb0) -= step;
        if ((float)distance <= lbl_801FA1D0[0] || *(float *)(actor + 0xb0) < lbl_801FA1D4[0]) {
            fn_800FE8C0(actor, 1, 0);
        } else {
            fn_800FE808(actor, step * lbl_801FA1D8[0], *(float *)(actor + 0x70));
            fn_800E36CC(actor);
        }
        break;
    }
}

void fn_8004D1B0(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float fn_8019D6A4(void);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800369B4(unsigned char *, float, float, void *);
    extern const float lbl_801FA1DC[], lbl_801FA1E0[], lbl_801FA1E4[], lbl_801FA1E8[];
    extern const float lbl_801FA1EC[], lbl_801FA1F0[], lbl_801FA1F4[], lbl_801FA1F8[];
    extern const float lbl_801FA1FC[], lbl_801FA200[], lbl_801FA204[], lbl_801FA208[], lbl_801FA20C[];
    typedef struct { float x, y, z; } Vector;
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float random = fn_8019D6A4();


    switch (actor[0x92]) {
    case 0: {
        float y, z;
        *(float *)(actor + 0xac) = lbl_801FA1DC[0];
        y = *(float *)(actor + 0x2d4);
        if (random < lbl_801FA1E0[0])
            z = *(float *)(target + 0x68) - lbl_801FA1E4[0] - fn_8019D6A4() * lbl_801FA1E8[0];
        else
            z = *(float *)(target + 0x68) + lbl_801FA1E4[0] + fn_8019D6A4() * lbl_801FA1E8[0];
        *(float *)(actor + 0x7c0) = z;
        *(float *)(actor + 0x7bc) = y;
        actor[0x92]++;
        break;
    }
    case 1: {
        float y, z;
        z = *(float *)(actor + 0x7c0) - *(float *)(actor + 0x68);
        y = *(float *)(actor + 0x7bc) - *(float *)(actor + 0x64);
        *(float *)(actor + 0x7bc) = y / *(float *)(actor + 0xac);
        *(float *)(actor + 0x7c0) = z / *(float *)(actor + 0xac);
        fn_8004D6D4(actor, 0x80000001, 0, 1, 6);
        *(unsigned int *)(actor + 0x7a8) |= 0x30;
        *(unsigned int *)(actor + 0x8c) &= ~0x8000;
        *(float *)(actor + 0xa4) = lbl_801FA1EC[0];
        actor[0x92]++;
        break;
    }
    case 2:
        *(float *)(actor + 0x68) += *(float *)(actor + 0x7c0) * step;
        *(float *)(actor + 0x64) += *(float *)(actor + 0x7bc) * step;
        fn_800E36CC(actor);
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60, *(float *)(actor + 0x70), step * lbl_801FA1F0[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FA1F4[0])
            *(float *)(actor + 0x70) -= lbl_801FA1F8[0];
        while (*(float *)(actor + 0x70) <= lbl_801FA1FC[0])
            *(float *)(actor + 0x70) += lbl_801FA1F8[0];
        {
            Vector initial;
            Vector vector;
            initial.x = lbl_801FA1EC[0];
            initial.y = lbl_801FA200[0];
            initial.z = lbl_801FA204[0];
            vector = initial;
            fn_800369B4(actor, lbl_801FA208[0], lbl_801FA20C[0], &vector);
        }
        *(float *)(actor + 0xac) -= step;
        if (*(float *)(actor + 0xac) < lbl_801FA1EC[0])
            actor[0x92]++;
        break;
    case 3:
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        *(unsigned int *)(actor + 0x7a8) &= ~0x30;
        fn_800FE8C0(actor, 1, 0);
        break;
    }
}

extern void (*lbl_802170DC[])(unsigned char *actor);

void fn_8004D4A0(unsigned char *actor)
{
    if (*(unsigned int *)(actor + 0x8c) & 0x10) {
        *(unsigned int *)(actor + 0x8c) |= 0x9700;
        *(unsigned int *)(actor + 0x8c) &= ~0x10;
    }
    *(unsigned int *)(actor + 0x7a8) &= ~0x100;
    *(unsigned int *)(actor + 0x7a8) &= ~0x20;
    lbl_802170DC[actor[0x91]](actor);
}

void fn_8004D508(unsigned char *actor)
{
    extern void fn_8019C444(void *);
    extern void fn_80036B1C(unsigned char *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    extern int fn_80129D10(int, int);
    extern void fn_8019BF80(int);
    extern const float lbl_801FA210[], lbl_801FA214[], lbl_801FA218[], lbl_801FA21C[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float position[3];
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        fn_8019C444(*(void **)(actor + 0xb28));
        fn_80036B1C(actor);
        actor[0x92]++;
        break;
    case 1:
        *(unsigned int *)(actor + 0x8c) &= ~0x9004;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(float *)(actor + 0xac) = lbl_801FA210[0];
        actor[0x92]++;
        if (actor[0x95] == 15)
            actor[0x92]++;
    case 2:
        *(float *)(actor + 0xac) = fn_800E9F74(*(float *)(actor + 0xac) - step, 2);
        if (*(float *)(actor + 0xac) <= lbl_801FA210[0]) {
            position[0] = lbl_801FA210[0];
            position[1] = lbl_801FA214[0];
            position[2] = lbl_801FA210[0];
            fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
                        actor + 0x60, actor + 0x6c, position, position, 0, 0);
            effect = fn_800C513C(0x126, 1, position);
            if (effect) {
                *(void **)(actor + 0x908) = effect;
                *(float *)(effect + 0x9c) = lbl_801FA218[0];
            }
            fn_80129D10(0, 0x70);
            *(float *)(actor + 0xac) = lbl_801FA21C[0];
            fn_8019BF80(12);
            actor[0x92]++;
        }
        break;
    case 3:
        *(unsigned int *)(actor + 0x8c) &= ~0x9000;
        *(unsigned int *)(actor + 0x7a8) |= 0x80000000;
        break;
    }
}

void fn_8004D6AC(void) {
}

void fn_8004D6B0(void) {
}

extern int fn_800E36CC(unsigned char *entity);

void fn_8004D6B4(unsigned char *entity)
{
    fn_800E36CC(entity);
}

extern int fn_800A42C4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);

int fn_8004D6D4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed)
{
    return fn_800A42C4(entity, index, frame, flags, speed);
}
