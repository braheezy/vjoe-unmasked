#include "include_asm.h"

void fn_800C0264(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    unsigned char* p = actor;
    *(unsigned int*)(p + 0x7A8) |= 0x10;
    if (p[0x95] == 1) {
        fn_800FE8C0(actor, 3, 0);
    } else {
        fn_800FE8C0(actor, 1, 2);
    }
}

void fn_800C02B4(void *actor)
{
    struct Record {
        unsigned int fields[7];
        float value;
        unsigned int fields2[4];
        signed char amount;
        unsigned char tail[7];
    };
    extern const struct Record lbl_80200544;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void *fn_800A1FE0(void *, void *);
    extern void *fn_800A2080(void *, void *);
    extern int fn_800A1DF8(void *, void *, int);
    extern int fn_80129D10(int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    struct Record record = lbl_80200544;
    unsigned char *p = actor;
    unsigned char *context = lbl_803381B0;
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(context + 0x52484);
    void *operation = 0;

    switch (p[0x92]) {
    case 0:
        *(unsigned int *)(p + 0x7A8) |= 0x10;
        *(unsigned int *)(p + 0x8C) &= 0xFFFF6FFBu;
        if (*(unsigned int *)(context + 0xAA4) & 0x40000000u)
            p[0x93] = 1;
        if (p[0x93]) {
            operation = fn_800A1FE0(actor, 0);
            fn_80129D10(0, 0xB3);
        } else {
            operation = fn_800A2080(actor, 0);
            fn_80129D10(0, 0x70);
        }
        if (operation == 0)
            *(unsigned int *)(p + 0x7A8) |= 0x80000000u;
        *(void **)(p + 0xFE0) = operation;
        *(float *)(p + 0xA4) = 0.0f;
        p[0x796] = 0;
        ++p[0x92];
        break;
    case 1:
        if (p[0x93]) {
            if (fn_800A1DF8(actor, *(void **)(p + 0xFE0), 1)) {
                *(void **)(p + 0xFE0) = 0;
                *(unsigned int *)(p + 0x7A8) |= 0x80000000u;
            }
        } else {
            *(float *)(p + 0xA4) += step;
            if (*(float *)(p + 0xA4) < 9.0f) {
                if (p[0x796] == 0) {
                    record.value = 50.0f;
                    fn_800FE970(target, actor, 0, 0, record.value, 0x22800, 10);
                }
            } else {
                *(unsigned int *)(p + 0x7A8) |= 0x80000000u;
            }
        }
        break;
    }
}

void fn_800C04B4(void* actor) {
}

void fn_800C04B8(void) {
}

void fn_800C04BC(void* actor) {
}

void fn_800C04C0(void* actor)
{
    extern void (*lbl_8021F4C4[7])(void*);
    extern void fn_801C8398(void*);
    extern void fn_800A402C(void*);
    unsigned char* p = actor;

    lbl_8021F4C4[p[0x90]](actor);
    fn_801C8398(p + 0x220);
    *(float*)(p + 0x22C) = *(float*)(p + 0xC);
    *(float*)(p + 0x23C) = *(float*)(p + 0x1C);
    *(float*)(p + 0x24C) = *(float*)(p + 0x2C);
    if (*(int*)(p + 0x7A8) < 0) {
        fn_800A402C(actor);
    }
}

void fn_800C0538(void* actor) {
}

void fn_800C053C(void* actor)
{
    unsigned char* p = actor;
    *(void**)(*(unsigned char**)(p + 0x304) + 0xC) = p + 0x220;
    p[0x90] = 1;
    *(unsigned int*)(p + 0x8C) |= 0x10100000u;
}

void fn_800C0560(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800C0CB8(void *, float *, float *, unsigned int);
    extern void *fn_8019D610(void *, int);
    extern void fn_80051888(void *);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8012A094(int, short);
    unsigned char *p = actor;
    float matrix[12];
    Vector movement;
    Vector position;
    unsigned char *other;
    unsigned char *effect;
    /* dz supplies the state-reset zero before being reused for Z distance. */
    float dy, dz = 0.0f;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    int kind;
    short i;
    int sound;

    switch (p[0x91]) {
    case 0:
        if (*(unsigned int *)(p + 0x8C) & 4)
            *(float *)(p + 0x74) += 0.03926991f;
        while (*(float *)(p + 0x74) >= 3.1415927f)
            *(float *)(p + 0x74) -= 6.2831855f;
        while (*(float *)(p + 0x74) <= -3.1415927f)
            *(float *)(p + 0x74) += 6.2831855f;
        *(float *)(p + 0xAC) = 0.0f;
        *(float *)(p + 0xA4) += step;
        if (*(float *)(p + 0xA4) >= 40.0f) {
            ++p[0x91];
            *(float *)(p + 0xA4) = 0.0f;
            *(unsigned int *)(p + 0xA14) ^= 0x80000000u;
        }
        break;
    case 1:
        *(float *)(p + 0xAC) += step * 0.02f;
        if (*(float *)(p + 0xAC) >= 0.6f) {
            *(float *)(p + 0xAC) = 0.6f;
            ++p[0x91];
        }
        break;
    case 2:
        *(float *)(p + 0xA4) += step;
        *(float *)(p + 0xAC) = 0.6f;
        if (*(float *)(p + 0xA4) >= 40.0f) {
            ++p[0x91];
            *(float *)(p + 0xA4) = dz;
        }
        break;
    case 3:
        *(float *)(p + 0xAC) -= step * 0.02f;
        if (*(float *)(p + 0xAC) <= dz) {
            *(float *)(p + 0xAC) = dz;
            p[0x91] = 0;
        }
        break;
    }
    switch (p[0x95]) {
    case 0: case 1:
        break;
    case 2: case 3:
        *(float *)(p + 0x6C) = 3.1415927f;
        *(unsigned int *)(p + 0x178) |= 0x08000000u;
        break;
    case 4: case 5:
        *(float *)(p + 0x6C) = -1.5707964f;
        *(float *)(p + 0x70) = 1.5707964f;
        *(unsigned int *)(p + 0x178) |= 0x08000000u;
        break;
    case 6: case 7:
        *(float *)(p + 0x6C) = 1.5707964f;
        *(float *)(p + 0x70) = -1.5707964f;
        *(unsigned int *)(p + 0x178) |= 0x08000000u;
        break;
    }
    if (*(int *)(p + 0xA14) < 0) {
        switch (p[0x95]) {
        case 0: case 1:
            movement.x = 0.0f;
            movement.y = -(*(float *)(p + 0xAC) * 550.0f);
            movement.z = 0.0f;
            break;
        case 2: case 3:
            movement.x = 0.0f;
            movement.y = *(float *)(p + 0xAC) * 550.0f;
            movement.z = 0.0f;
            break;
        case 4: case 5:
            movement.x = 0.0f;
            movement.y = 0.0f;
            movement.z = *(float *)(p + 0xAC) * 550.0f;
            break;
        case 6: case 7:
            movement.x = 0.0f;
            movement.y = 0.0f;
            movement.z = -(*(float *)(p + 0xAC) * 550.0f);
            break;
        }
        fn_801C8C60((float *)(p + 0x19C), (float *)&movement, (float *)&movement);
        fn_800C0CB8(actor, (float *)(p + 0x19C), (float *)&movement, 0);
        for (other = *(unsigned char **)(lbl_803381B0 + 4);
             other < *(unsigned char **)(lbl_803381B0 + 4) + *(int *)(lbl_803381B0 + 0x38) * 0x1270;
             other += 0x1270) {
            if ((*(unsigned int *)(other + 0x8C) & 3) == 3 && other[0x94] == 13) {
                unsigned char *node = fn_8019D610(*(void **)(other + 0x84), 3);
                dy = *(float *)(p + 0x64) - *(float *)(node + 0xA4);
                if (dy < 0.0f) dy = -dy;
                dz = *(float *)(p + 0x68) - *(float *)(other + 0x68);
                if (dz < 0.0f) dz = -dz;
                if (*(float *)(p + 0x64) > *(float *)(other + 0x64) &&
                    dy < movement.y && dz <= 35.0f)
                    fn_80051888(other);
            }
        }
        if (*(float *)(p + 0xAC) > 0.0f) {
            *(float *)(p + 0xB0) += step;
            if (*(float *)(p + 0xB0) >= 4.0f) {
                *(float *)(p + 0xB0) = 0.0f;
                position = *(Vector *)(p + 0x19C);
                kind = 0x3D1;
                if (p[0x95] & 1) kind = 0x37A;
                for (i = 0; i < 2; ++i) {
                    effect = fn_800C513C(kind, 0, &position);
                    if (effect) {
                        switch (p[0x95]) {
                        case 0: case 1:
                            *(float *)(effect + 0x44) -= 65.0f;
                            break;
                        case 2: case 3:
                            *(float *)(effect + 0x44) += 65.0f;
                            break;
                        case 4: case 5:
                            *(float *)(effect + 0x48) += 65.0f;
                            break;
                        case 6: case 7:
                            *(float *)(effect + 0x48) -= 65.0f;
                            break;
                        }
                        fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 5, *(float *)(p + 0xAC) * 4.0f, *(float *)(p + 0xAC) * 0.02f, 0.0f);
                        movement.x = *(float *)(p + 0xAC) * 0.0f;
                        movement.y = *(float *)(p + 0xAC) * 0.0f;
                        movement.z = *(float *)(p + 0xAC) * -20.0f;
                        fn_801C85D8(matrix, 'x', *(float *)(p + 0x1A8) - 1.5707964f);
                        fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
                        *(Vector *)(effect + 0x58) = movement;
                        movement.x = *(float *)(p + 0xAC) * 0.0f;
                        movement.y = *(float *)(p + 0xAC) * 0.0f;
                        movement.z = *(float *)(p + 0xAC) * 0.0f;
                        *(Vector *)(effect + 0x64) = movement;
                        *(float *)(effect + 0xB4) = 128.0f;
                        *(float *)(effect + 0xC4) = 0.98f;
                        *(unsigned int *)(effect + 0x10C) = 0x1040100;
                        *(unsigned int *)(effect + 0xD0) |= 0x100000;
                        if (fn_8019D630() & 1) *(unsigned int *)(effect + 0xD0) |= 4;
                        if (fn_8019D630() & 1) *(unsigned int *)(effect + 0xD0) |= 2;
                        *(short *)(effect + 0xD4) = -1;
                    }
                }
                if (--*(short *)(p + 0xA2) <= 0) {
                    *(short *)(p + 0xA2) = 3;
                    sound = fn_80129E1C(actor, 0, 0);
                    fn_8012A094(sound, (short)(*(float *)(p + 0xAC) * 120.0f));
                }
            }
        }
    }
}

void fn_800C0C94(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_800C0CA0(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_800C0CAC(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_800C0CB8(void *actor, float *start, float *end, unsigned int flags)
{
    typedef struct { float x, y, z; } ContactPosition;
    typedef struct {
        unsigned int kind;
        ContactPosition position;
        unsigned int words[6];
        unsigned int flags;
        unsigned int tail[3];
    } ContactTemplate;
    extern const ContactTemplate lbl_802005D4;
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800DDA94(void *, void *, int);
    ContactTemplate data = lbl_802005D4;
    float direction[3];
    ContactPosition point;
    float distance;
    short i;

    switch (((unsigned char *)actor)[0x95]) {
    case 0: case 2: case 4: case 6:
        data.flags |= 0x02000000u;
        break;
    case 1: case 3: case 5: case 7:
        data.tail[2] |= 0x80;
        break;
    }
    distance = func_801B5900(fn_800E90A4(end, start));
    fn_801C8C84(end, start, direction);
    fn_800EA3D0(direction, direction);
    for (i = 0; i < 32; i++) {
        fn_801C8CA8(direction, (float *)&point, (float)i * 20.0f * 2.0f);
        fn_801C8C60(start, (float *)&point, (float *)&point);
        if (!(func_801B5900(fn_800E90A4((float *)&point, start)) >= distance)) {
            data.position = point;
            data.flags |= flags;
            fn_800DDA94(actor, &data, 1);
        }
    }
}

void fn_800C0EBC(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_8021F4E0[])(void*);
    extern unsigned char lbl_8021F508[];
    extern unsigned char lbl_8021F540[];
    extern void fn_800A28EC(void*, int);
    extern void fn_800A402C(void*);
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_800DD4C4(void*);
    unsigned char* p = actor;
    unsigned char* context = lbl_803381B0;

    *(float*)(p + 0x100) = *(float*)(context + 0x52478);
    if (*(unsigned short*)(context + 0x52430) == 0) {
        p[0x15B] = 0;
    }
    if (p[0x15B] == 0) {
        if (!(*(unsigned int*)(lbl_803381B0 + 0xA80) & 0x2000)) {
            lbl_8021F4E0[p[0x90]](actor);
        } else {
            p[0x830] = 0;
        }
        if (*(unsigned int*)(p + 0x7A8) & 1) {
            *(float*)(p + 0x60) = 0.0f;
        }
    } else if (p[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(p + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int*)(p + 0x7A8) & 0x10)) {
            fn_800DD9A0(actor, lbl_8021F508);
            fn_800DD9A0(actor, lbl_8021F540);
        }
        fn_800DD4C4(actor);
    }
}

void fn_800C0FC0(void* actor)
{
    extern void fn_800A270C(void*, int);
    extern void fn_800FE8C0(void*, int, int);
    unsigned char* p = actor;

    if (*(short*)(p + 0x6EA) != 0) {
        fn_800A270C(actor, 100);
        if (*(short*)(p + 0xFAC) <= 0) {
            fn_800FE8C0(actor, 3, 0);
        }
    }
}

void fn_800C1018(void* actor)
{
    extern void* fn_800DD9A0(void*, void*);
    extern int fn_800A0740(void*, int);
    extern int fn_8019D630(void);
    extern void fn_800FE8C0(void*, int, int);
    extern unsigned char lbl_8021F578[];
    extern unsigned char lbl_8021F5B0[];
    unsigned char* p = actor;

    fn_800DD9A0(actor, lbl_8021F578);
    fn_800DD9A0(actor, lbl_8021F5B0);
    *(unsigned int*)(p + 0x8C) |= 0x10000;
    fn_800A0740(actor, 3000);
    *(float*)(p + 0x2E8) = 500.0f;
    *(float*)(p + 0xA8) = 0.0f;
    *(short*)(p + 0xA2) = fn_8019D630() & 1;
    fn_800FE8C0(actor, 1, 0);
}

void fn_800C10A8(void *actor)
{
    extern void (*lbl_8021F4FC[3])(void *);
    lbl_8021F4FC[((unsigned char *)actor)[0x91]](actor);
}

void fn_800C10E0(void *actor)
{
    extern int fn_80005378(int, int, float);
    extern void fn_8019BF80(int);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *p = actor;
    unsigned char *effect;

    switch (p[0x92]) {
    case 0:
        *(float *)(p + 0xA4) = 0.0f;
        *(float *)(p + 0x7B0) = *(float *)(p + 0x64);
        *(unsigned int *)(p + 0x7A8) |= 0x10;
        fn_80005378(2, 150, 12.0f);
        fn_8019BF80(5);
        fn_80129E1C(actor, 0, 0);
        ++p[0x92];
        /* Fall through. */
    case 1:
        *(float *)(p + 0x64) += 0.5f;
        if (*(float *)(p + 0x64) >= *(float *)(p + 0x7B0) + 110.0f) {
            *(float *)(p + 0x7B0) += 110.0f;
            *(unsigned int *)(p + 0x7A8) &= ~0x10u;
            effect = fn_800C503C(0x128, 1, *(void **)(p + 0x84), 0);
            if (effect) {
                *(unsigned int *)(effect + 0x10C) = 0x1040100;
                *(float *)(effect + 0x238) = 40.0f;
                *(float *)(effect + 0x5C) = 0.5f;
                *(float *)(effect + 0x9C) = 0.04f;
                *(short *)(effect + 0xD4) = 50;
            }
            effect = fn_800C503C(0x128, 1, *(void **)(p + 0x84), 0);
            if (effect) {
                *(unsigned int *)(effect + 0x10C) = 0x1040100;
                *(float *)(effect + 0x44) = 20.0f;
                *(float *)(effect + 0x238) = 40.0f;
                *(unsigned int *)(effect + 0xD0) |= 4;
                *(float *)(effect + 0x5C) = -0.5f;
                *(float *)(effect + 0x9C) = 0.04f;
                *(short *)(effect + 0xD4) = 50;
            }
            fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_800C1288(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *p = actor;
    unsigned char *context = lbl_803381B0;
    unsigned char *effect;
    float step = *(float *)(context + 0x52484);

    if (!(*(unsigned int *)(context + 0xA80) & 0x2000)) {
        *(float *)(p + 0x7EC) -= step * 1.8f;
        if (*(float *)(p + 0x7EC) < -22.0f)
            *(float *)(p + 0x7EC) = -22.0f;
        *(float *)(p + 0x64) += *(float *)(p + 0x7EC) * step;
    }
    if (*(float *)(p + 0x64) < *(float *)(p + 0x2D4)) {
        *(float *)(p + 0x260) = *(float *)(p + 0x2D4);
        *(int *)(p + 0x7E8) = 0;
        *(float *)(p + 0x7EC) = 0.0f;
        *(float *)(p + 0x7F0) = 0.0f;
        *(float *)(p + 0x64) = *(float *)(p + 0x2D4);
        p[0x7E7] = 0;
    }
    switch (p[0x92]) {
    case 0:
        *(float *)(p + 0x7B0) = *(float *)(p + 0x64);
        ++p[0x92];
        /* Fall through. */
    case 1:
        *(float *)(p + 0xAC) += step;
        if (*(float *)(p + 0xAC) >= 40.0f) {
            effect = fn_800C503C(0x342, 1, *(void **)(p + 0x84), 1);
            if (effect) {
                *(unsigned int *)(effect + 0x10C) = 0x1040100;
                *(float *)(effect + 0x98) = 0.3f;
                effect[0x10B] = 4;
                *(float *)(effect + 0x5C) = 1.5f;
                *(float *)(effect + 0x60) = -1.5f;
                *(float *)(effect + 0x9C) = 0.04f;
                *(short *)(effect + 0xD4) = 50;
            }
            effect = fn_800C503C(0x342, 1, *(void **)(p + 0x84), 2);
            if (effect) {
                *(unsigned int *)(effect + 0x10C) = 0x1040100;
                *(float *)(effect + 0x98) = 0.3f;
                effect[0x10B] = 4;
                *(float *)(effect + 0x5C) = 1.5f;
                *(float *)(effect + 0x60) = 1.5f;
                *(unsigned int *)(effect + 0xD0) |= 4;
                *(float *)(effect + 0x9C) = 0.04f;
                *(short *)(effect + 0xD4) = 50;
            }
            *(float *)(p + 0xAC) = 0.0f;
            fn_80129E1C(actor, 1, 0);
        }
        if (*(short *)(p + 0xA0) <= 4) {
            *(float *)(p + 0xA8) += step;
            if (*(float *)(p + 0xA8) >= 5.0f) {
                if (*(short *)(p + 0xA2)) {
                    effect = fn_8009F3C4(-1, 0x1016B707, 0xDB, 1, 0.0f, 4,
                        *(float *)(p + 0x60) + 500.0f,
                        *(float *)(p + 0x64) - 500.0f,
                        (*(float *)(p + 0x68) + 300.0f) - (float)*(short *)(p + 0xA0) * 150.0f,
                        0x202, 255, 0);
                } else {
                    effect = fn_8009F3C4(-1, 0x1016B707, 0xDB, 1, 0.0f, 4,
                        *(float *)(p + 0x60) + 500.0f,
                        *(float *)(p + 0x64) - 500.0f,
                        (*(float *)(p + 0x68) - 300.0f) + (float)*(short *)(p + 0xA0) * 150.0f,
                        0x202, 255, 0);
                }
                if (effect) {
                    effect[0x7D8] = p[0xA1];
                    effect[0x7D9] = p[0xA3];
                    *(float *)(effect + 0x7C4) = 0.0f;
                    *(float *)(effect + 0x7C8) = 0.0f;
                    *(float *)(effect + 0x7CC) = 0.0f;
                }
                *(float *)(p + 0xA8) = 0.0f;
                ++*(short *)(p + 0xA0);
            }
        }
        *(float *)(p + 0xA8) += step;
        if (*(float *)(p + 0xA8) >= 600.0f)
            fn_800FE8C0(actor, 1, 2);
        break;
    }
}

void fn_800C1640(void* actor)
{
    extern unsigned char* lbl_803381B0;
    unsigned char* p = actor;
    float limit;

    switch (p[0x92]) {
    case 0:
        *(float*)(p + 0x7B0) = *(float*)(p + 0x64);
        ++p[0x92];
    case 1:
        *(float*)(p + 0x64) -= 5.0f;
        limit = *(float*)(p + 0x7B0) - 120.00001f;
        if (*(float*)(p + 0x64) <= limit) {
            unsigned char* context = lbl_803381B0;
            *(float*)(p + 0x7B0) = limit;
            *(unsigned int*)(context + 0xAAC) &= ~0x20000000u;
            *(unsigned int*)(p + 0x7A8) |= 0x80000000u;
        }
        break;
    }
}

void fn_800C16C0(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    ((unsigned char*)actor)[0x830] = 0;
    fn_800FE8C0(actor, 1, 1);
}

void fn_800C16F0(void *actor)
{
    extern int fn_80129D10(int, int);
    extern void *fn_800C513C(int, int, void *);
    extern unsigned char *lbl_803381B0;
    extern void fn_800F947C(int, void *, unsigned char);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    unsigned char *p = actor;
    unsigned char *object;
    unsigned int i;

    if (p[0x92] == 0) {
        fn_80129D10(0, 0x70);
        object = fn_800C513C(0x126, 1, p + 0x19C);
        if (object) {
            *(unsigned int *)(object + 0xD0) |= 0x2000;
            *(float *)(object + 0x9C) = 0.2f;
            *(float *)(object + 0x98) = 1.2f;
        }
        ++p[0x92];
        *(unsigned int *)(lbl_803381B0 + 0xAAC) &= ~0x20000000u;
        fn_800F947C(0, p + 0x60, p[0x831]);
        for (i = 0; i < 4; ++i) {
            object = fn_800C513C(i + 0x3D2, 2, p + 0x60);
            if (object) {
                *(unsigned int *)(object + 0x248) |= 0x40000;
                object[0x24C] = p[0x794];
                *(float *)(object + 0xC4) = 0.97f;
                *(float *)(object + 0x70) = -1.3f;
                switch (i) {
                case 0:
                    *(float *)(object + 0x5C) = -10.0f - (float)(i * (fn_8019D630() & 3u));
                    *(float *)(object + 0x60) = fn_8019D704() * (float)i;
                    break;
                case 1:
                    *(float *)(object + 0x5C) = (float)(fn_8019D630() & 3u) + 15.0f;
                    *(float *)(object + 0x60) = fn_8019D704();
                    break;
                case 2:
                    *(float *)(object + 0x5C) = (float)(i * (fn_8019D630() & 7u)) + 8.0f;
                    *(float *)(object + 0x60) = -3.0f - (float)(i * (fn_8019D630() & 3u));
                    break;
                case 3:
                    *(float *)(object + 0x5C) = (float)(i * (fn_8019D630() & 7u)) + 8.0f;
                    *(float *)(object + 0x60) = (float)(i * (fn_8019D630() & 3u)) + 3.0f;
                    break;
                }
                *(float *)(object + 0x60) *= 1.5f;
                *(float *)(object + 0x88) = (float)(i + 2) * 360.0f * 0.000244140625f;
            }
        }
        *(unsigned int *)(p + 0x7A8) |= 0x80000000u;
    }
}

void fn_800C1A08(void* actor) {
}

void fn_800C1A0C(void* actor) {
}

void fn_800C1A10(void* actor) {
}

void fn_800C1A14(void* actor)
{
    extern void (*lbl_8021F5E8[])(void*);
    extern void fn_8019CBF4(void*);
    extern void fn_800A402C(void*);
    extern void fn_800DD4C4(void*);
    unsigned char* p = actor;
    void** links = *(void***)(p + 0x78C);

    lbl_8021F5E8[p[0x90]](actor);
    if (*(int*)(p + 0x7A8) < 0) {
        fn_8019CBF4(links[0]);
        fn_8019CBF4(links[1]);
        fn_800A402C(actor);
    } else {
        fn_800DD4C4(actor);
    }
}

void fn_800C1A8C(void* actor)
{
    extern int fn_80129D10(int, int);
    if (*(short*)((unsigned char*)actor + 0x6E8) != 0) {
        fn_80129D10(0, 0x6E);
    }
}

void fn_800C1AC0(void* actor)
{
    extern void* fn_8019CB30(void);
    extern void* fn_800C513C(int, int, void*);
    extern void fn_800C52FC(void*, unsigned int, unsigned int, int, float, int, float, float, float);
    unsigned char* p = actor;
    void** links;
    void* effect;

    *(short*)(p + 0x9B4) = 0;
    links = *(void***)(p + 0x78C);
    links[0] = fn_8019CB30();
    links[1] = fn_8019CB30();
    *(unsigned int*)(p + 0x8C) =
        (*(unsigned int*)(p + 0x8C) | 0x10100000u) & ~4u;
    effect = fn_800C513C(0x296, 0, p + 0x7AC);
    *(void**)(p + 0xFE4) = effect;
    if (effect != 0) {
        fn_800C52FC(effect, 0, 0xF0, 0x10, 1.0f, 0, 2.0f, 0.0f, 0.0f);
    }
    p[0x90] = 1;
}

void fn_800C1B68(void *actor)
{
    typedef struct PrimitiveVector {
        float x, y, z;
    } PrimitiveVector;
    typedef struct PrimitiveRecord {
        unsigned char pad00[0x10];
        unsigned int flags;
        int kind;
        PrimitiveVector vertices[4];
        unsigned int color0, color1, color2, color3, mode;
        int texture;
        short layer;
    } PrimitiveRecord;
    typedef struct Trail {
        PrimitiveRecord *first, *second;
        PrimitiveVector points[32];
    } Trail;
    struct EffectRecord {
        int kind;
        PrimitiveVector position;
        unsigned int rest[10];
    };
    extern const struct EffectRecord lbl_802006D4;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void *memset_like();
    extern int fn_8012A0C4(unsigned short, int);
    extern int fn_80129E1C(void *, int, int);
    extern double func_801B5398(double);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_800DD9A0(void *, void *);
    extern PrimitiveRecord *fn_80009AB4(PrimitiveRecord *, const PrimitiveVector *, const PrimitiveVector *, unsigned int, unsigned int, unsigned int, short, int);
    extern PrimitiveRecord *fn_80009B30(PrimitiveRecord *, const PrimitiveVector *, const PrimitiveVector *, const PrimitiveVector *, const PrimitiveVector *, unsigned int, unsigned int, unsigned int, unsigned int, int, int);
    unsigned char *p = actor;
    unsigned char *trail = *(unsigned char **)(p + 0x78C);
    unsigned char *target = lbl_802C6280;
    PrimitiveVector start = *(PrimitiveVector *)(*(unsigned char **)(p + 0x1060) + 0x19C);
    PrimitiveVector end;
    PrimitiveVector offset;
    struct EffectRecord effect;
    float step;
    unsigned char *particle;
    short i;
    unsigned int color = 0xF00C1700u;
    memset_like(&end, 0, 12);
    memset_like(&offset, 0, 12);
    effect = lbl_802006D4;
    step = *(float *)(lbl_803381B0 + 0x52484);
    particle = *(unsigned char **)(p + 0xFE4);
    if (particle) {
        if (p[0x91] == 0) *(unsigned int *)(particle + 0xD0) |= 0x1000;
        else *(unsigned int *)(particle + 0xD0) &= ~0x1000u;
    }
    if (p[0x91] && fn_8012A0C4((unsigned short)(signed char)p[0x795], 0) == 0)
        fn_80129E1C(actor, 0, 1);
    switch (p[0x91]) {
    case 0: break;
    case 1:
        switch (p[0x93]) {
        case 0:
            *(float *)(p + 0x7AC) = *(float *)(target + 0x19C);
            *(float *)(p + 0x7B0) = *(float *)(p + 0x7C8);
            *(float *)(p + 0x7B4) += step * 7.0f;
            if (*(float *)(p + 0x7B4) >= *(float *)(p + 0x7C0)) {
                *(float *)(p + 0x7B4) = *(float *)(p + 0x7C0);
                p[0x93] = 1;
            }
            break;
        case 1:
            *(float *)(p + 0x7AC) = *(float *)(target + 0x19C);
            *(float *)(p + 0x7B0) += step * 6.0f;
            if (*(float *)(p + 0x7B0) >= *(float *)(p + 0x7BC)) {
                *(float *)(p + 0x7B0) = *(float *)(p + 0x7BC);
                p[0x93] = 2;
            }
            break;
        case 2:
            *(float *)(p + 0x7AC) = *(float *)(target + 0x19C);
            *(float *)(p + 0x7B0) = *(float *)(p + 0x7BC);
            *(float *)(p + 0x7B4) -= step * 7.0f;
            if (*(float *)(p + 0x7B4) < *(float *)(p + 0x7CC)) {
                *(float *)(p + 0x7B4) = *(float *)(p + 0x7CC);
                p[0x93] = 3;
            }
            break;
        case 3:
            *(float *)(p + 0x7AC) = *(float *)(target + 0x19C);
            *(float *)(p + 0x7B0) -= step * 6.0f;
            if (*(float *)(p + 0x7B0) <= *(float *)(p + 0x7C8)) {
                *(float *)(p + 0x7B0) = *(float *)(p + 0x7C8);
                p[0x93] = 0;
            }
            break;
        }
        break;
    case 2:
        switch (p[0x93]) {
        case 0:
            *(float *)(p + 0x7AC) = *(float *)(target + 0x19C);
            *(float *)(p + 0x7B0) = *(float *)(p + 0x7C8);
            *(float *)(p + 0x7B4) -= step * 7.0f;
            if (*(float *)(p + 0x7B4) <= *(float *)(p + 0x7CC)) {
                *(float *)(p + 0x7B4) = *(float *)(p + 0x7CC);
                p[0x93] = 1;
            }
            break;
        case 1:
            *(float *)(p + 0x7AC) = *(float *)(target + 0x19C);
            *(float *)(p + 0x7B0) += step * 6.0f;
            if (*(float *)(p + 0x7B0) >= *(float *)(p + 0x7BC)) {
                *(float *)(p + 0x7B0) = *(float *)(p + 0x7BC);
                p[0x93] = 2;
            }
            break;
        case 2:
            *(float *)(p + 0x7AC) = *(float *)(target + 0x19C);
            *(float *)(p + 0x7B0) = *(float *)(p + 0x7BC);
            *(float *)(p + 0x7B4) += step * 7.0f;
            if (*(float *)(p + 0x7B4) > *(float *)(p + 0x7C0)) {
                *(float *)(p + 0x7B4) = *(float *)(p + 0x7C0);
                p[0x93] = 3;
            }
            break;
        case 3:
            *(float *)(p + 0x7AC) = *(float *)(target + 0x19C);
            *(float *)(p + 0x7B0) -= step * 6.0f;
            if (*(float *)(p + 0x7B0) <= *(float *)(p + 0x7C8)) {
                *(float *)(p + 0x7B0) = *(float *)(p + 0x7C8);
                p[0x93] = 0;
            }
            break;
        }
        break;
    case 3:
        switch (p[0x93]) {
        case 0:
            *(float *)(p + 0x7B4) += step * 3.0f;
            if (*(float *)(p + 0x7B4) > *(float *)(p + 0x7C0)) p[0x93] = 1;
            break;
        case 1:
            *(float *)(p + 0x7B4) -= step * 3.0f;
            if (*(float *)(p + 0x7B4) < *(float *)(p + 0x7CC)) p[0x93] = 0;
            break;
        }
        *(float *)(p + 0x7BC) += *(float *)(p + 0x7C4) + 1.0f;
        if (*(float *)(p + 0x7BC) >= 360.0f) *(float *)(p + 0x7BC) -= 360.0f;
        {
            double y = *(float *)(p + 0x7B0);
            *(float *)(p + 0x7B0) = y + func_801B5398(*(float *)(p + 0x7BC) * 3.1415927f / 180.0f) * *(float *)(p + 0x7C8);
        }
        break;
    case 4:
        switch (p[0x93]) {
        case 0:
            *(PrimitiveVector *)(p + 0x7AC) = *(PrimitiveVector *)(target + 0x19C);
            *(float *)(p + 0x7AC) += 500.0f;
            p[0x92] = 0;
            ++p[0x93];
            break;
        case 1:
            if (*(float *)(p + 0x7AC) < -100.0f)
                *(short *)(p + 0x9C) -= step * 12.0f;
            *(float *)(p + 0x7AC) -= step * 8.0f;
            break;
        }
        if (*(float *)(p + 0x9E8) < -200.0f || *(short *)(p + 0x9C) <= 0) {
            p[0x93] = *(short *)(p + 0x9C) = 0;
        }
        break;
    }
    if (p[0x91]) {
        if (particle) {
            *(PrimitiveVector *)(particle + 0x40) = *(PrimitiveVector *)(p + 0x7AC);
            *(float *)(particle + 0x40) -= 5.0f;
        }
        *(short *)(p + 0x9C) += 3;
        if (*(short *)(p + 0x9C) > 192) *(short *)(p + 0x9C) = 192;
        offset.x = *(float *)(p + 0x9D4);
        offset.y = *(float *)(p + 0x9D8);
        offset.z = *(float *)(p + 0x9DC);
        fn_801C8C60((float *)&start, (float *)&offset, (float *)&start);
        end = *(PrimitiveVector *)(p + 0x7AC);
        effect.position = *(PrimitiveVector *)(p + 0x7AC);
        fn_800DD9A0(actor, &effect);
        switch (p[0x92]) {
        case 0:
            for (i = 31; i > 0; --i)
                ((Trail *)trail)->points[i] = end;
            *(PrimitiveVector *)(trail + 8) = end;
            ++p[0x92];
            break;
        case 1:
            for (i = 31; i > 0; --i)
                ((Trail *)trail)->points[i] = ((Trail *)trail)->points[i - 1];
            *(PrimitiveVector *)(trail + 8) = end;
            /* Fall through to draw the updated trail. */
        default:
            fn_80009AB4(*(PrimitiveRecord **)trail, &start, &end, color | *(short *)(p + 0x9C), color | *(short *)(p + 0x9C), 12, -1, -1);
            *(int *)(*(unsigned char **)trail + 0x6C) = 1;
            fn_80009B30(*(PrimitiveRecord **)(trail + 4), &start, (PrimitiveVector *)(trail + 8), &start, (PrimitiveVector *)(trail + 0x17C), color | *(short *)(p + 0x9C), color | *(short *)(p + 0x9C), 0xF00C1700u, color, 0, -1);
            *(int *)(*(unsigned char **)(trail + 4)+0x6C) = 1;
            break;
        }
    }
}

void fn_800C232C(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_800C2338(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_800C2344(void* actor)
{
    extern void (*lbl_8021F5F8[7])(void*);
    extern void fn_800A402C(void*);
    unsigned char* p = actor;
    lbl_8021F5F8[p[0x90]](actor);
    if (*(int*)(p + 0x7A8) < 0) {
        fn_800A402C(actor);
    }
}

void fn_800C239C(void* actor) {
}

void fn_800C23A0(void* actor)
{
    extern int fn_800E348C(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80018CF0(void*, int, int);
    extern void fn_800FE8C0(void*, int, int);
    unsigned char* p = actor;

    *(unsigned int*)(p + 0x8C) =
        (*(unsigned int*)(p + 0x8C) & 0xFFEFF8FFu) | 0x50;
    fn_800E348C(p, 0x42, 0, 1, 4);
    *(float*)(p + 0x78) *= 1.5f;
    *(float*)(p + 0x7C) *= 1.5f;
    *(float*)(p + 0x80) *= 1.5f;
    *(unsigned int*)(p + 0x17C) &= 0xFC3F37FFu;
    fn_80018CF0(actor, 0, 0);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800C2454(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern int fn_800E36CC(unsigned char*);
    extern void fn_800FE808(void*, float, float);
    unsigned char* p = actor;
    float step = *(float*)(lbl_803381B0 + 0x52484);
    fn_800E36CC(p);
    fn_800FE808(actor, step * 3.0f, *(float*)(p + 0x70));
    if (!(*(unsigned int*)(lbl_803381B0 + 0xAA4) & 0x40000000u) ||
        !lbl_803381B0[0x52453]) {
        *(unsigned int*)(p + 0x7A8) |= 0x80000000u;
    }
    if (p[0x277] <= 24) {
        *(unsigned int*)(p + 0x7A8) |= 0x80000000u;
    } else {
        p[0x277] = (int)((float)(int)p[0x277] - step * 12.0f);
    }
}

void fn_800C2540(void* actor) {
}

void fn_800C2544(void* actor) {
    *(unsigned int*)((unsigned char*)actor + 0x7A8) |= 0x80000000u;
}

void fn_800C2554(void* actor) {
}

void fn_800C2558(void* actor) {
}

void fn_800C255C(void* actor) {
}

void fn_800C2560(void *actor)
{
    extern void (*lbl_8021F614[7])(void *);
    extern void fn_8019C5C0(void *actor);
    unsigned char *data = actor;

    lbl_8021F614[data[0x90]](actor);
    if (*(int *)(data + 0x7A8) < 0) {
        fn_8019C5C0(actor);
    }
}

void fn_800C25B8(void* actor) {
}

void fn_800C25BC(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_800C25C8(void* actor) {
}

void fn_800C25CC(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_800C25D8(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_800C25E4(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

extern int fn_800E36CC(unsigned char *entity);

void fn_800C25F0(unsigned char *actor)
{
    fn_800E36CC(actor);
}
