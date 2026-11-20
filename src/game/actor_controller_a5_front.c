#include "include_asm.h"

void fn_800AA66C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021E0E8[])(void *);
    extern unsigned char lbl_8021E1E8[], lbl_8021E1B0[];
    extern void fn_800A28EC(void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *data = actor;

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        data[0x15b] = 0;
    if (data[0x15b] == 0) {
        lbl_8021E0E8[data[0x90]](actor);
        if (*(unsigned int *)(data + 0x7a8) & 1)
            *(float *)(data + 0x60) = 0.0f;
    } else if (data[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (!(*(unsigned int *)(data + 0x7a8) & 0x10)) {
        fn_800DD9A0(actor, lbl_8021E1E8);
        fn_800DD9A0(actor, lbl_8021E1B0);
    }
    fn_800DD4C4(actor);
}

void fn_800AA73C(void *actor)
{
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *data = actor;
    void *contact = data + 0x5e8;

    if (data[0x830] != 255 && *(signed short *)((unsigned char *)contact + 0x102)) {
        int damage = 60;
        if (data[0x95] <= 1)
            damage = 80;
        if (*(unsigned int *)((unsigned char *)*(void **)((unsigned char *)contact + 0xc0) + 0x38) & 0x200)
            damage -= 10;
        fn_800A270C(actor, damage);
        data[0x830] = 0;
        if (*(signed short *)(data + 0xfac) <= 0) {
            fn_800FE8C0(actor, 3, 0);
        } else {
            if (data[0x95] <= 1) {
                if (*(signed short *)(data + 0xfac) <= 749) {
                    if (data[0xfa8] == 2) {
                        data[0x90] = data[0xfa8];
                        data[0x91] = data[0xfa9];
                        data[0x92] = data[0xfaa];
                        data[0x93] = data[0xfab];
                    } else {
                        fn_800FE8C0(actor, 1, 2);
                    }
                } else {
                    data[0x90] = data[0xfa8];
                    data[0x91] = data[0xfa9];
                    data[0x92] = data[0xfaa];
                    data[0x93] = data[0xfab];
                }
            } else {
                if (*(signed short *)(data + 0xfac) <= 749) {
                    if (data[0xfa8] == 2) {
                        data[0x90] = data[0xfa8];
                        data[0x91] = data[0xfa9];
                        data[0x92] = data[0xfaa];
                        data[0x93] = data[0xfab];
                    } else {
                        fn_800FE8C0(actor, 1, 2);
                    }
                } else {
                    data[0x90] = data[0xfa8];
                    data[0x91] = data[0xfa9];
                    data[0x92] = data[0xfaa];
                    data[0x93] = data[0xfab];
                }
            }
        }
    }
}

void fn_800AA864(void *actor)
{
    extern void fn_801A8D30(void *, float);
    extern int fn_8019D630(void);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_8002DCF4(unsigned char *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_802C6280[], lbl_8021E178[], lbl_8021E220[];
    extern float lbl_8021E104[4][4], lbl_8021E144[2][4];
    unsigned char *data = actor;
    int group;
    unsigned char *effect;

    *(unsigned int *)(data + 0x8c) = (*(unsigned int *)(data + 0x8c) | 4) & ~0x700;
    *(unsigned int *)(data + 0x17c) &= ~0x60000000;
    *(float *)(data + 0x2e8) = 1000.0f;
    *(short *)(data + 0xfac) = 1000;
    fn_801A8D30(actor, 1.0f);
    *(unsigned int *)(*(unsigned char **)(data + 0x774) + 0xd0) |= 0x1000;
    *(float *)(data + 0x70) = 0.0f;
    switch (data[0x95]) {
    case 0:
    case 1:
        if (fn_8019D630() & 1)
            *(short *)(data + 0x9ba) = 1;
        else
            *(short *)(data + 0x9ba) = 0;
        if (data[0x95] == 0)
            *(short *)(data + 0x9b8) = 0;
        else
            *(short *)(data + 0x9b8) = 1;
        fn_800FE8C0(actor, 1, 4);
        break;
    case 3:
        *(float *)(data + 0x70) = 3.1415927410125732f;
        /* Fall through to the paired subtype's setup. */
    case 2:
        *(short *)(data + 0x9b8) = 0;
        *(unsigned int *)(*(unsigned char **)(data + 0x774) + 0xd0) |= 0x1000;
        fn_800FE8C0(actor, 1, 1);
        break;
    case 5:
        *(float *)(data + 0x70) = 3.1415927410125732f;
        /* Fall through to the paired subtype's setup. */
    case 4:
        *(short *)(data + 0x9b8) = 1;
        data[0x95] -= 2;
        *(unsigned int *)(*(unsigned char **)(data + 0x774) + 0xd0) |= 0x1000;
        fn_800FE8C0(actor, 1, 1);
        break;
    case 7:
        *(float *)(data + 0x70) = 3.1415927410125732f;
        /* Fall through to the paired subtype's setup. */
    case 6:
        *(unsigned int *)(*(unsigned char **)(data + 0x774) + 0xd0) |= 0x1000;
        fn_800FE8C0(actor, 1, 3);
        break;
    }
    if (data[0x95] > 1) {
        group = fn_8002DCF4(lbl_802C6280);
        *(float *)(data + 0x60) = 0.0f;
        if (data[0x95] == 6 || data[0x95] == 7) {
            *(float *)(data + 0x64) = 80.0f;
            *(float *)(data + 0x68) = lbl_8021E144[data[0x95] - 6][group];
        } else {
            *(float *)(data + 0x64) = lbl_8021E104[group][fn_8019D630() & 3];
            *(float *)(data + 0x68) = lbl_8021E144[data[0x95] - 2][group];
        }
        *(short *)(data + 0x9b6) = group;
        data[0x277] = 1;
        *(unsigned int *)(data + 0x7a8) |= 0x10;
    }
    effect = fn_800F47C8(-1, 7, 0xe9, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, data[0x794]);
    if (effect) {
        fn_800EA618(effect + 0x250, actor, 0);
        *(void **)(data + 0x1060) = effect;
    }
    fn_800DD9A0(actor, lbl_8021E178);
    fn_800DD9A0(actor, lbl_8021E220);
}

extern void (*lbl_8021E164[5])(void *actor);

void fn_800AAB48(void *actor)
{
    lbl_8021E164[((unsigned char *)actor)[0x91]](actor);
}

void fn_800AAB80(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_8002DCF4(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern float fn_80032DE0(void *);
    extern void fn_800FE8C0(void *, int, int);
    typedef struct { float v[3]; } Vector;
    typedef struct { unsigned char pad[0x60]; Vector position; } PositionRecord;
    unsigned char *data = actor;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *global;
    int group;
    float distance;

    switch (data[0x92]) {
    case 0:
        group = fn_8002DCF4(lbl_802C6280);
        fn_80129E1C(actor, 5, 0);
        global = lbl_803381B0;
        *(unsigned int *)(data + 0x8c) &= ~0x9000;
        *(float *)(data + 0x78) = 1.2f;
        *(float *)(data + 0x7c) = 1.2f;
        *(float *)(data + 0x80) = 1.2f;
        *(unsigned int *)(data + 0x7a8) &= ~1;
        *(Vector *)(data + 0x60) = ((PositionRecord *)lbl_802C6280)->position;
        *(float *)(data + 0x60) -= 500.0f;
        if (*(unsigned int *)(global + 0xa78) & 0x800000)
            *(float *)(data + 0x60) -= *(float *)(global + 0x1bc8);
        /* Retain the group branches: the original duplicates these height tests. */
        if (*(short *)(data + 0x9ba) == 0) {
            if ((unsigned int)group <= 1) {
                if (*(float *)(data + 0x64) <= 300.0f)
                    *(float *)(data + 0x64) = 380.0f;
                else if (*(float *)(data + 0x64) <= 600.0f)
                    *(float *)(data + 0x64) = 580.0f;
                else
                    *(float *)(data + 0x64) = 880.0f;
            } else {
                if (*(float *)(data + 0x64) <= 300.0f)
                    *(float *)(data + 0x64) = 380.0f;
                else if (*(float *)(data + 0x64) <= 600.0f)
                    *(float *)(data + 0x64) = 580.0f;
                else
                    *(float *)(data + 0x64) = 880.0f;
            }
        } else {
            if ((unsigned int)(group - 1) <= 1) {
                if (*(float *)(data + 0x64) <= 300.0f)
                    *(float *)(data + 0x64) = 380.0f;
                else if (*(float *)(data + 0x64) <= 600.0f)
                    *(float *)(data + 0x64) = 580.0f;
                else
                    *(float *)(data + 0x64) = 880.0f;
            } else {
                if (*(float *)(data + 0x64) <= 300.0f)
                    *(float *)(data + 0x64) = 380.0f;
                else if (*(float *)(data + 0x64) <= 600.0f)
                    *(float *)(data + 0x64) = 680.0f;
                else
                    *(float *)(data + 0x64) = 880.0f;
            }
        }
        if (*(short *)(data + 0x9ba) == 0) {
            *(float *)(data + 0x68) -= 800.0f;
            *(float *)(data + 0x270) = 18.0f;
            *(float *)(data + 0x70) = 0.4537856f;
        } else {
            *(float *)(data + 0x68) += 800.0f;
            *(float *)(data + 0x270) = -18.0f;
            *(float *)(data + 0x70) = 2.687807f;
        }
        *(float *)(data + 0x268) = 6.0f;
        *(float *)(data + 0x26c) = 0.0f;
        *(float *)(data + 0x218) = 0.05f;
        data[0x92]++;
        break;
    case 1: {
        Vector movement = *(Vector *)(data + 0x268);
        fn_801C8CA8(movement.v, movement.v, dt);
        fn_801C8C60((float *)(data + 0x60), movement.v, (float *)(data + 0x60));
        if (*(float *)(data + 0x60) > 0.0f) {
            *(float *)(data + 0x78) = 1.0f;
            *(float *)(data + 0x7c) = 1.0f;
            *(float *)(data + 0x80) = 1.0f;
            *(unsigned int *)(data + 0x7a8) |= 1;
            *(float *)(data + 0x268) = 0.0f;
            if (*(short *)(data + 0x9ba) == 0)
                *(float *)(data + 0x70) = 0.0f;
            else
                *(float *)(data + 0x70) = 3.1415927f;
            *(float *)(data + 0xa4) = 60.0f;
            *(float *)(data + 0x218) = 0.3f;
            data[0x92]++;
        }
        break;
    }
    case 2: {
        Vector movement;
        *(float *)(data + 0xa4) -= dt;
        movement = *(Vector *)(data + 0x268);
        fn_801C8CA8(movement.v, movement.v, dt);
        fn_801C8C60((float *)(data + 0x60), movement.v, (float *)(data + 0x60));
        switch (data[0x95]) {
        case 0:
        case 1:
            distance = *(float *)(lbl_803381B0 + 0xc9c) * 0.5f * 0.9f;
            if ((fn_80032DE0(actor) < 0.0f ? -fn_80032DE0(actor) : fn_80032DE0(actor)) > distance)
                fn_800FE8C0(actor, 1, 0);
            break;
        default:
            if (*(float *)(data + 0xa4) < 0.0f)
                data[0x92] = 0;
            break;
        }
        break;
    }
    }
}

void fn_800AB000(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800AC39C(void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *data = actor;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    float step;
    float distance;
    float traveled;

    *(float *)(data + 0xa4) += dt;
    switch (data[0x92]) {
    case 0:
        *(float *)(data + 0x64) = 1000.0f;
        if (*(short *)(data + 0x9ba) != 0) {
            *(float *)(data + 0x70) = 3.1415927410125732f;
            *(float *)(data + 0x270) = -10.0f;
        } else {
            *(float *)(data + 0x70) = 0.0f;
            *(float *)(data + 0x270) = 10.0f;
        }
        *(unsigned int *)(data + 0x8c) |= 0x9000;
        data[0x92] = 1;
        *(float *)(data + 0xa4) = 0.0f;
        *(float *)(data + 0x9d4) = 0.0f;
        /* Fall through: initialization also performs the first movement step. */
    case 1:
        *(float *)(data + 0x68) += *(float *)(data + 0x270) * dt;
        if (*(short *)(data + 0x9b8) == 0) {
            if (*(float *)(data + 0xa4) > 18.0f) {
                fn_800AC39C(actor);
                *(float *)(data + 0xa4) = 0.0f;
            }
        } else {
            if (*(float *)(data + 0xa4) > 9.0f) {
                fn_800AC39C(actor);
                *(float *)(data + 0xa4) = 0.0f;
            }
        }
        step = *(float *)(data + 0x270) * dt;
        distance = *(float *)(data + 0x9d4);
        if (step < 0.0f)
            traveled = distance - step;
        else
            traveled = distance + step;
        *(float *)(data + 0x9d4) = traveled;
        if (traveled > *(float *)(lbl_803381B0 + 0xc9c) * 2.0f) {
            *(unsigned int *)(data + 0x8c) = (*(unsigned int *)(data + 0x8c) | 0x10) & ~0x9000;
            *(unsigned int *)(data + 0x7a8) |= 0x10;
            *(unsigned int *)(*(unsigned char **)(data + 0x774) + 0xd0) |= 0x1000;
            data[0x92] = 2;
        }
        break;
    case 2:
        *(float *)(data + 0x68) += *(float *)(data + 0x270) * dt * 3.0f;
        *(float *)(data + 0x64) += dt * 10.0f;
        if (data[0x277] <= 6) {
            data[0x277] = 0;
            fn_800FE8C0(actor, 3, 0);
        } else {
            data[0x277] -= 7;
        }
        break;
    case 3:
        *(unsigned int *)(data + 0x7a8) &= ~1;
        *(float *)(data + 0x60) -= dt * 20.0f;
        *(float *)(data + 0x70) += dt * 0.0872664600610733f;
        while (*(float *)(data + 0x70) >= 3.1415927410125732f)
            *(float *)(data + 0x70) -= 6.2831854820251465f;
        while (*(float *)(data + 0x70) <= -3.1415927410125732f)
            *(float *)(data + 0x70) += 6.2831854820251465f;
        if (data[0x277] <= 6) {
            data[0x277] = 0;
            fn_800FE8C0(actor, 3, 0);
        } else {
            data[0x277] -= 7;
        }
        break;
    }
}
