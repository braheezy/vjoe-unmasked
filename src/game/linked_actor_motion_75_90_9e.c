#include "include_asm.h"

void fn_8008ADC4(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_8021BD30[])(void*);
    extern void fn_8019C5C0(void*);
    float floor_height = 0.0f;
    float step = *(float*)(lbl_803381B0 + 0x52484);

    if (!(*(unsigned int*)((char*)actor + 0x7a8) & 0x20)) {
        if (*(float*)((char*)actor + 0x64) > *(float*)((char*)actor + 0x2e0)) {
            *(float*)((char*)actor + 0x64) = *(float*)((char*)actor + 0x2e0);
        }
        *(float*)((char*)actor + 0x7ec) -= step * 1.8f;
        if (*(float*)((char*)actor + 0x7ec) < -20.0f) {
            *(float*)((char*)actor + 0x7ec) = -20.0f;
        }
        *(float*)((char*)actor + 0x64) += *(float*)((char*)actor + 0x7ec) * step;
        if (*(unsigned char*)((char*)actor + 0x94) == 0x75) {
            floor_height = *(float*)((char*)actor + 0x2d4) + 50.0f;
        }
        if (*(unsigned char*)((char*)actor + 0x94) == 0x9e) {
            floor_height = *(float*)((char*)actor + 0x2d4) + 50.0f;
        }
        if (*(unsigned char*)((char*)actor + 0x94) == 0x90) {
            floor_height = *(float*)((char*)actor + 0x2d4) + 50.0f;
        }
        if (*(float*)((char*)actor + 0x64) <= floor_height) {
            *(float*)((char*)actor + 0x260) = floor_height;
            *(float*)((char*)actor + 0x7ec) = 0.0f;
            *(unsigned int*)((char*)actor + 0x7e8) = 0;
            *(float*)((char*)actor + 0x64) = floor_height;
            *(unsigned char*)((char*)actor + 0x7e7) = 0;
        }
    }
    lbl_8021BD30[*(unsigned char*)((char*)actor + 0x90)](actor);
    if (*(int*)((char*)actor + 0x7a8) < 0) {
        fn_8019C5C0(actor);
    }
}

void fn_8008AF00(void* actor) {
    extern void* fn_800DD9A0(void*, void*);
    extern unsigned char lbl_8021BCC0[];

    *(unsigned int*)((char*)actor + 0x8c) =
        (*(unsigned int*)((char*)actor + 0x8c) & ~0x700) | 0x10100000;
    fn_800DD9A0(actor, lbl_8021BCC0);
    *(short*)((char*)actor + 0xfac) = 1000;
    *(float*)((char*)actor + 0x9dc) = 300.0f;
    if (*(unsigned char*)((char*)actor + 0x95) == 1) {
        *(unsigned char*)((char*)actor + 0x91) = 4;
    }
    *(unsigned char*)((char*)actor + 0x90) = 1;
    *(float*)((char*)actor + 0xa4) = 1.0f;
}

void fn_8008AF80(void* actor)
{
    typedef struct CallbackTable { void (*entries[7])(void*); } CallbackTable;
    extern const CallbackTable lbl_801FDBE8;
    CallbackTable callbacks = lbl_801FDBE8;

    callbacks.entries[*(unsigned char*)((char*)actor + 0x91)](actor);
    if (*(unsigned char*)((char*)actor + 0x94) == 0x90) {
        *(float*)((char*)actor + 0x9d4) -= 0.08726647f;
        while (*(float*)((char*)actor + 0x9d4) >= 3.1415927f) {
            *(float*)((char*)actor + 0x9d4) -= 6.2831855f;
        }
        while (*(float*)((char*)actor + 0x9d4) <= -3.1415927f) {
            *(float*)((char*)actor + 0x9d4) += 6.2831855f;
        }
        *(float*)((char*)actor + 0x70) = *(float*)((char*)actor + 0x9d4);
    }
}

void fn_8008B094(void* actor)
{
    typedef struct Position { float x, y, z; } Position;
    extern unsigned char lbl_802C6280[];
    extern unsigned char* lbl_803381B0;
    /* Original readonly constants: 40.0f and 1.0f. */
    extern const float lbl_801FDC24[], lbl_801FDC28[];
    extern void fn_8008BE04(void*);
    extern int fn_8018A114(float*, int);
    extern int fn_80129D10(int, int);
    extern void fn_8008BE94(float*, float, float);
    unsigned char* player = lbl_802C6280;
    unsigned char* nearest = 0;
    unsigned char* current;
    unsigned char* context;
    float best = 10000.0f;
    float distance, dz, dy;

    if (--*(unsigned short*)((char*)actor + 0xa2) & 0x8000) {
        fn_8008BE04(actor);
        *(unsigned short*)((char*)actor + 0xa2) = 64;
    }
    context = lbl_803381B0;
    *(unsigned int*)((char*)actor + 0x8c) |= 0x3000;
    *(unsigned int*)((char*)actor + 0x7a8) &= ~0x20U;
    if (!(*(unsigned int*)(context + 0xa8c) & 0x2000)) {
        current = *(void**)(context + 0xc78);
        while (current) {
            if ((*(unsigned int*)(current + 0x8c) & 0x140007) == 0x40007 &&
                current != actor && (*(unsigned int*)(current + 0x790) & 1) &&
                *(unsigned char*)(current + 0x94) != 9) {
                distance = *(float*)((char*)actor + 0x68) - *(float*)(current + 0x68);
                if (distance < 0.0f) distance = -distance;
                if (best > distance) {
                    best = distance;
                    nearest = current;
                }
            }
            current = *(void**)(current + 0x784);
        }
        distance = *(float*)((char*)actor + 0x68) - *(float*)(player + 0x68);
        if (distance < 0.0f) distance = -distance;
        if (nearest && best < distance) {
            *(void**)((char*)actor + 0x109c) = nearest;
            *(unsigned short*)((char*)actor + 0x9b4) = *(unsigned short*)(nearest + 0x1260);
        } else {
            *(void**)((char*)actor + 0x109c) = player;
        }
        dz = *(float*)((char*)*(void**)((char*)actor + 0x109c) + 0x68) - *(float*)((char*)actor + 0x68);
        if (dz < 0.0f) dz = -dz;
        dy = *(float*)((char*)*(void**)((char*)actor + 0x109c) + 0x64) - *(float*)((char*)actor + 0x64);
        if (dy < 0.0f) dy = -dy;
        if (*(int*)((char*)actor + 0xa14) < 0 && !fn_8018A114((float*)((char*)*(void**)((char*)actor + 0x109c) + 0x19c), *(short*)((char*)actor + 0x9b8))) return;
        if (dz < 200.0f && dy < 300.0f) {
            *(unsigned char*)((char*)actor + 0x91) = 1;
            if (*(void**)((char*)actor + 0x109c) == player) fn_80129D10(0, 0x60);
            {
                register float duration asm("fr11") = lbl_801FDC24[0];
                float inverse = lbl_801FDC28[0] / duration;
                *(unsigned int*)((char*)actor + 0xa14) &= 0x7fffffff;
                *(float*)((char*)actor + 0x9e0) = *(float*)((char*)*(void**)((char*)actor + 0x109c) + 0x184);
                *(float*)((char*)actor + 0x9e4) = *(float*)((char*)*(void**)((char*)actor + 0x109c) + 0x188);
                *(float*)((char*)actor + 0x9e8) = *(float*)((char*)*(void**)((char*)actor + 0x109c) + 0x18c);
                *(float*)((char*)actor + 0x9ec) = *(float*)((char*)*(void**)((char*)actor + 0x109c) + 0x2d4);
                *(unsigned int*)((char*)actor + 0x790) |= 0x08000000;
                *(float*)((char*)actor + 0xb0) = 0.0f;
                *(float*)((char*)actor + 0xa8) = inverse;
                *(Position*)((char*)actor + 0x7ac) = *(Position*)((char*)actor + 0x60);
                *(Position*)((char*)actor + 0x7c4) = *(Position*)((char*)*(void**)((char*)actor + 0x109c) + 0x60);
                fn_8008BE94((float*)((char*)actor + 0x7c4), -60.0f, *(float*)(player + 0x70));
                if (*(void**)((char*)actor + 0x109c) == player) *(unsigned int*)(lbl_803381B0 + 0xa8c) |= 0x2000;
            }
        }
    }
}

void fn_8008B368(void* actor)
{
    typedef struct Position { float x, y, z; } Position;
    extern unsigned char lbl_802C6280[];
    extern int fn_8008B6A8(void*);
    extern void fn_8008BE94(float*, float, float);
    extern void fn_8009E47C(void*);

    if (*(void**)((char*)actor + 0x109c) == lbl_802C6280 || fn_8008B6A8(actor)) {
        *(Position*)((char*)actor + 0x7c4) = *(Position*)((char*)*(void**)((char*)actor + 0x109c) + 0x60);
        *(float*)((char*)actor + 0x7c8) += *(float*)((char*)*(void**)((char*)actor + 0x109c) + 0x78) * 65.0f;
        fn_8008BE94((float*)((char*)actor + 0x7c4), -60.0f,
            *(float*)((char*)*(void**)((char*)actor + 0x109c) + 0x70));
        fn_8009E47C(actor);
        if (*(float*)((char*)actor + 0xb0) >= 1.0f) {
            *(unsigned int*)((char*)actor + 0x8c) &= ~0x9000U;
            ++*(unsigned char*)((char*)actor + 0x91);
        }
    }
}

void fn_8008B444(void* actor)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern unsigned char lbl_802C6280[];
    extern unsigned char* lbl_803381B0;
    extern int fn_8008B6A8(void*);
    extern void fn_8008B7C8(void*);
    extern int fn_8008C204(void*, void*);
    extern void* fn_8019D610(void*, int);
    extern void fn_8008BE94(float*, float, float);
    extern int fn_80129D10(int, int);
    unsigned char* first;
    unsigned char* second = 0;
    void* matrix;
    /* The original copies stack bytes at +8..+0x10 without initializing them. */
    Vector local;

    if (*(void**)((char*)actor + 0x109c) != lbl_802C6280) {
        if (fn_8008B6A8(actor) == 1) {
            fn_8008B7C8(actor);
        }
        return;
    }
    fn_8008B7C8(actor);
    first = *(void**)(lbl_803381B0 + 0xc78);
    while (first) {
        if ((*(unsigned int*)(first + 0x8c) & 6) == 6 && fn_8008C204(actor, first)) {
            break;
        }
        first = *(void**)(first + 0x784);
    }
    if (*(void**)((char*)actor + 0x1098) == 0) {
        second = *(void**)(lbl_803381B0 + 0xc84);
    }
    while (second) {
        if ((*(unsigned int*)(second + 0x8c) & 6) == 6 && fn_8008C204(actor, second)) {
            break;
        }
        second = *(void**)(second + 0x784);
    }
    if (*(void**)((char*)actor + 0x1098) && (first || second)) {
        *(unsigned int*)((char*)actor + 0x8c) |= 0xc0000;
        matrix = fn_8019D610(*(void**)((char*)*(void**)((char*)actor + 0x109c) + 0x84), 0);
        *(float*)((char*)actor + 0xb0) = *(float*)((char*)actor + 0x64) - *(float*)((char*)matrix + 0xa4);
        *(Vector*)((char*)actor + 0x184) = *(Vector*)((char*)*(void**)((char*)actor + 0x109c) + 0x184);
        *(Vector*)((char*)actor + 0x60) = *(Vector*)((char*)actor + 0x184);
        *(float*)((char*)actor + 0x60) -= 5.0f;
        *(float*)((char*)actor + 0x64) = *(float*)((char*)matrix + 0xa4) + *(float*)((char*)actor + 0xb0);
        fn_8008BE94((float*)((char*)actor + 0x60), -60.0f, *(float*)((char*)*(void**)((char*)actor + 0x109c) + 0x194));
        *(float*)((char*)actor + 0x70) = 0.0f;
        *(float*)((char*)actor + 0xac) = 50.0f;
        *(float*)((char*)actor + 0xa8) = 1.0f / *(float*)((char*)actor + 0xac);
        *(float*)((char*)actor + 0xb0) = 0.0f;
        *(Vector*)((char*)actor + 0x7ac) = *(Vector*)((char*)actor + 0x60);
        *(Vector*)((char*)actor + 0x7c4) = local;
        if (*(unsigned int*)((char*)actor + 0x790) & 0x8000) {
            *(float*)((char*)actor + 0xa10) = 300.0f;
            *(float*)((char*)actor + 0xac) = 70.0f;
        }
        fn_80129D10(0, 0x51);
        ++*(unsigned char*)((char*)actor + 0x91);
        *(unsigned int*)((char*)actor + 0x8c) &= ~0x1000U;
    }
}

int fn_8008B6A8(void* actor)
{
    typedef struct Position { float x, y, z; } Position;

    if (!(*(unsigned int*)((char*)*(void**)((char*)actor + 0x109c) + 0x8c) & 1) ||
        !(*(unsigned int*)((char*)actor + 0x790) & 0x08000000)) {
        *(unsigned int*)((char*)actor + 0x8c) |= 0xc0000;
        *(float*)((char*)actor + 0x60) = *(float*)((char*)actor + 0x9e0);
        *(float*)((char*)actor + 0x64) = *(float*)((char*)actor + 0x9e4);
        *(float*)((char*)actor + 0x68) = *(float*)((char*)actor + 0x9e8);
        *(Position*)((char*)actor + 0x25c) = *(Position*)((char*)actor + 0x60);
        *(Position*)((char*)actor + 0x184) = *(Position*)((char*)actor + 0x25c);
        *(Position*)((char*)actor + 0x1b4) = *(Position*)((char*)actor + 0x184);
        if (*(unsigned char*)((char*)actor + 0x94) == 0x75) {
            *(float*)((char*)actor + 0x2d4) = *(float*)((char*)actor + 0x9ec) + 50.0f;
        }
        if (*(unsigned char*)((char*)actor + 0x94) == 0x9e) {
            *(float*)((char*)actor + 0x2d4) = *(float*)((char*)actor + 0x9ec) + 50.0f;
        }
        if (*(unsigned char*)((char*)actor + 0x94) == 0x90) {
            *(float*)((char*)actor + 0x2d4) = *(float*)((char*)actor + 0x9ec) + 50.0f;
        }
        *(float*)((char*)actor + 0x64) = *(float*)((char*)actor + 0x2d4);
        *(float*)((char*)actor + 0x70) = 0.0f;
        *(float*)((char*)actor + 0x194) = 0.0f;
        *(float*)((char*)actor + 0xb0) = 0.0f;
        *(unsigned char*)((char*)actor + 0x91) = 0;
        return 0;
    }
    return 1;
}

void fn_8008B7C8(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern void *fn_8019D610(void *, int);
    extern void fn_8008BE94(float *, float, float);
    extern double func_801B5398(double);
    extern const float lbl_801FDC78[];
    unsigned char *p = actor;
    unsigned char *linked = *(unsigned char **)(p + 0x109C);
    unsigned char *joint;
    double y;
    float heading;
    if (linked) {
        joint = fn_8019D610(*(void **)(linked + 0x84), 0);
        if (joint) {
            *(unsigned int *)(p + 0x8C) &= ~0x40000U;
            *(Vector *)(p + 0x60) = *(Vector *)(joint + 0xA0);
            *(float *)(p + 0x60) -= 5.0f;
            *(float *)(p + 0x64) += 20.0f;
            if ((*(unsigned char **)(p + 0x109C))[0x94] == 0xB)
                fn_8008BE94((float *)(p + 0x60), -80.0f, *(float *)(*(unsigned char **)(p + 0x109C) + 0x1AC));
            else
                fn_8008BE94((float *)(p + 0x60), -60.0f, *(float *)(*(unsigned char **)(p + 0x109C) + 0x1AC));
            *(short *)(p + 0xA0) += 3;
            if (*(short *)(p + 0xA0) > 360)
                *(short *)(p + 0xA0) = 0;
            y = *(float *)(p + 0x64);
            *(float *)(p + 0x64) = y + func_801B5398((float)*(short *)(p + 0xA0) * lbl_801FDC78[0] / 180.0f) * 10.0;
            *(Vector *)(p + 0x25C) = *(Vector *)(p + 0x60);
            *(Vector *)(p + 0x184) = *(Vector *)(p + 0x25C);
            *(Vector *)(p + 0x1B4) = *(Vector *)(p + 0x184);
            linked = *(unsigned char **)(p + 0x109C);
            *(float *)(p + 0x194) = *(float *)(p + 0x70) = *(float *)(linked + 0x214);
            *(float *)(p + 0x9E0) = *(float *)(linked + 0x184);
            *(float *)(p + 0x9E4) = *(float *)(linked + 0x188);
            *(float *)(p + 0x9E8) = *(float *)(linked + 0x18C);
            *(float *)(p + 0x9EC) = *(float *)(linked + 0x2D4);
        } else {
            *(unsigned int *)(p + 0x8C) |= 0xC0000;
            *(Vector *)(p + 0x184) = *(Vector *)(*(unsigned char **)(p + 0x109C) + 0x184);
            *(Vector *)(p + 0x60) = *(Vector *)(p + 0x184);
            *(Vector *)(p + 0x25C) = *(Vector *)(p + 0x60);
            *(Vector *)(p + 0x184) = *(Vector *)(p + 0x25C);
            *(Vector *)(p + 0x1B4) = *(Vector *)(p + 0x184);
            if (p[0x94] == 0x75)
                *(float *)(p + 0x2D4) = *(float *)(*(unsigned char **)(p + 0x109C) + 0x2D4) + 50.0f;
            if (p[0x94] == 0x9E)
                *(float *)(p + 0x2D4) = *(float *)(*(unsigned char **)(p + 0x109C) + 0x2D4) + 50.0f;
            if (p[0x94] == 0x90)
                *(float *)(p + 0x2D4) = *(float *)(*(unsigned char **)(p + 0x109C) + 0x2D4) + 50.0f;
            linked = *(unsigned char **)(p + 0x109C);
            heading = *(float *)(linked + 0x214);
            *(float *)(p + 0x64) = *(float *)(p + 0x2D4);
            *(float *)(p + 0x194) = *(float *)(p + 0x70) = heading;
        }
    }
}

void fn_8008BAA4(void* actor)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern unsigned char* lbl_803381B0;
    extern void fn_8008BE94(float*, float, float);
    extern void fn_8009E47C(void*);
    extern void fn_800FE8C0(void*, int, int);
    float step = *(float*)(lbl_803381B0 + 0x52484);
    unsigned char* linked = *(void**)((char*)actor + 0x1098);
    Vector position;
    Vector offset;
    Vector rotation;

    if (*(void**)(linked + 0x250) == 0) {
        *(Vector*)((char*)actor + 0x7c4) = *(Vector*)(linked + 0x60);
    } else {
        rotation = *(Vector*)((char*)*(void**)(linked + 0x250) + 0x6c);
        offset = *(Vector*)(linked + 0x60);
        position = *(Vector*)((char*)*(void**)(linked + 0x250) + 0x60);
        fn_8008BE94((float*)&position, offset.z, rotation.y);
        position.y += offset.y;
        *(Vector*)((char*)actor + 0x7c4) = position;
    }
    *(float*)((char*)actor + 0x80) = *(float*)((char*)actor + 0x7c) =
        *(float*)((char*)actor + 0x78) = *(float*)((char*)actor + 0x78) -
        (1.0f - *(float*)((char*)actor + 0xa4)) / *(float*)((char*)actor + 0xac) * step;
    fn_8009E47C(actor);
    if (*(float*)((char*)actor + 0xb0) >= 1.0f) {
        *(unsigned int*)(lbl_803381B0 + 0xa8c) &= ~0x2000U;
        *(unsigned int*)((char*)actor + 0x8c) &= ~0x3000U;
        *(unsigned int*)((char*)*(void**)((char*)actor + 0x1098) + 0x790) |= 0x40000;
        fn_800FE8C0(actor, 3, 0);
        ++*(unsigned char*)((char*)actor + 0x91);
    }
}

void fn_8008BC4C(void* actor) {
    extern unsigned char* lbl_803381B0;
    extern void fn_800FE8C0(void*, int, int);
    float step = *(float*)(lbl_803381B0 + 0x52484);

    switch (*(unsigned char*)((char*)actor + 0x92)) {
    case 0:
        *(unsigned char*)((char*)actor + 0x7e7) = 1;
        ++*(unsigned char*)((char*)actor + 0x92);
    case 1:
        if (*(unsigned char*)((char*)actor + 0x7e7) == 0) {
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
    if (*(float*)((char*)actor + 0x7ec) > 0.0f) {
        *(float*)((char*)actor + 0x7ec) += step * 1.4f;
    }
}

void fn_8008BCF4(void* actor) {
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 0, 0);
}

void fn_8008BD1C(void* actor) {
    extern void fn_800D75D4(int group);
    extern void* fn_800A2080(void*, float*);
    extern int fn_80129D10(int, int);
    float position[3];

    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    if (*(unsigned int*)((char*)actor + 0x790) & 0x1000) {
        fn_800D75D4(12);
    }
    if (*(unsigned char*)((char*)actor + 0x94) == 0x9e) {
        fn_800D75D4(16);
    }
    fn_800A2080(actor, position);
    fn_80129D10(0, 0x5f);
    *(unsigned int*)((char*)actor + 0x8c) &= ~0x9000U;
    *(unsigned int*)((char*)actor + 0x7a8) |= 0x80000000U;
}

void fn_8008BDB8(void* actor) {
}

void fn_8008BDBC(void* actor, void* linked_actor) {
    extern void fn_800FE8C0(void*, int, int);
    *(void**)((char*)actor + 0x109c) = linked_actor;
    *(unsigned short*)((char*)actor + 0x9b4) =
        *(unsigned short*)((char*)linked_actor + 0x1260);
    *(unsigned int*)((char*)actor + 0x790) |= 0x08000000;
    fn_800FE8C0(actor, 1, 2);
}

void fn_8008BE04(void* actor) {
    extern void* fn_8019D610(void*, int);
    extern void fn_801C8A50(float*, float*, float*);
    extern void* fn_800C513C(int, int, void*);
    void* matrix = fn_8019D610(*(void**)((char*)actor + 0x84), 0);
    float position[3];
    void* effect;

    position[0] = *(float*)((char*)matrix + 0x60);
    position[1] = *(float*)((char*)matrix + 0x64) + 40.0f;
    position[2] = *(float*)((char*)matrix + 0x68) + 40.0f;
    fn_801C8A50((float*)matrix, position, position);
    effect = fn_800C513C(0x22c, 1, position);
    if (effect) {
        *(unsigned int*)((char*)effect + 0xd0) |= 0x2000;
        *(float*)((char*)effect + 0x9c) = 0.1f;
    }
}

void fn_8008BE94(float* position, float distance, float angle)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern void fn_800F89C4(float*, void*);
    extern void fn_801C8A50(float*, float*, float*);
    Vector displacement;
    Vector result;
    float matrix[12];
    Vector rotation;

    displacement.x = 0.0f;
    displacement.y = 0.0f;
    displacement.z = distance;
    result.x = 0.0f;
    result.y = angle;
    result.z = 0.0f;
    rotation = result;
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, (float*)&displacement, (float*)&result);
    position[0] += result.x;
    position[1] += result.y;
    position[2] += result.z;
}

void fn_8008BF4C(void* actor)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern unsigned char lbl_802C6280[];
    extern unsigned char* lbl_803381B0;
    extern void fn_801C8C84(float*, float*, float*);
    extern void fn_800EA3D0(float*, float*);
    extern void fn_801C8CA8(float*, float*, float);
    extern void fn_801C8C60(float*, float*, float*);
    extern float fn_800E90A4(float*, float*);
    extern void fn_800FE8C0(void*, int, int);
    unsigned char* linked = lbl_802C6280;
    Vector target;
    Vector delta;

    *(unsigned int*)((char*)actor + 0x8c) &= ~0xf000U;
    *(unsigned int*)((char*)actor + 0x7a8) |= 0x20;
    target = *(Vector*)(linked + 0x60);
    target.y += 30.0f;
    fn_801C8C84((float*)&target, (float*)((char*)actor + 0x60), (float*)&delta);
    fn_800EA3D0((float*)&delta, (float*)&delta);
    fn_801C8CA8((float*)&delta, (float*)&delta, *(float*)(lbl_803381B0 + 0x52478) * 20.0f);
    fn_801C8C60((float*)&delta, (float*)((char*)actor + 0x60), (float*)((char*)actor + 0x60));
    if (fn_800E90A4((float*)((char*)actor + 0x19c), (float*)(linked + 0x19c)) < 6400.0f) {
        *(void**)((char*)actor + 0x109c) = linked;
        *(unsigned int*)((char*)actor + 0x8c) |= 0x1000;
        fn_800FE8C0(actor, 1, 2);
    }
}

void fn_8008C05C(void* actor)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern unsigned char* lbl_803381B0;
    float step = *(float*)(lbl_803381B0 + 0x52484);
    unsigned char* p = actor;
    switch (p[0x92]) {
    case 0:
        *(unsigned int*)(p + 0x7a8) |= 0x20;
        *(float*)(p + 0x7b8) = 0.0f;
        *(float*)(p + 0xa8) = 1.0f / *(float*)(p + 0xa8);
        if (*(float*)(p + 0x64) > *(float*)(p + 0x7c8))
            *(float*)(p + 0x7bc) = *(float*)(p + 0x64) + 600.0f;
        else
            *(float*)(p + 0x7bc) = *(float*)(p + 0x7c8) + 600.0f;
        *(float*)(p + 0x7c0) = (*(float*)(p + 0x7cc) - *(float*)(p + 0x68)) * 0.5f + *(float*)(p + 0x68);
        *(Vector*)(p + 0x7ac) = *(Vector*)(p + 0x60);
        ++p[0x92];
        break;
    case 1:
    {
        float t = *(float*)(p + 0xb0);
        float u = 1.0f - t;
        float v = (t + t) * u;
        float w = u * u;
        float q = t * t;
        *(unsigned int*)(p + 0x7a8) |= 0x20;
        *(float*)(p + 0x60) = 0.0f;
        *(float*)(p + 0x64) = q * *(float*)(p + 0x7c8) + (w * *(float*)(p + 0x7b0) + v * *(float*)(p + 0x7bc));
        *(float*)(p + 0x68) = q * *(float*)(p + 0x7cc) + (w * *(float*)(p + 0x7b4) + v * *(float*)(p + 0x7c0));
        *(float*)(p + 0xb0) += *(float*)(p + 0xa8) * step;
        if (*(float*)(p + 0xb0) >= 1.0f)
            ++p[0x92];
        break;
    }
    case 2:
        if (*(unsigned int*)(lbl_803381B0 + 0xa8c) & 0x100)
            *(unsigned int*)(lbl_803381B0 + 0xaac) |= 0x800000;
        else
            *(unsigned int*)(lbl_803381B0 + 0xaac) |= 0x2000000;
        *(unsigned int*)(p + 0x7a8) |= 0x80000000;
        break;
    }
}

int fn_8008C204(void* actor, void* other)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern unsigned char lbl_802C6280[];
    extern float lbl_801FDCC4[];
    extern float lbl_801FDCC8[];
    extern void fn_8008BE94(float*, float, float);
    extern void fn_800067D0(int, unsigned int, void*, void*, void*, void*, void*, void*);
    extern float fn_800E90A4(float*, float*);
    extern float func_801B5900(float);
    unsigned char* player = lbl_802C6280;
    Vector offset;
    Vector position;
    Vector target;
    Vector rotation;

    if (*(unsigned int*)((char*)actor + 0x790) & 0x1000) {
        if (*(unsigned int*)((char*)other + 0x790) & 0x4000) {
            if (*(void**)((char*)other + 0x250) == 0) {
                target = *(Vector*)((char*)other + 0x19c);
                position = *(Vector*)((char*)other + 0x60);
            } else {
                rotation = *(Vector*)((char*)*(void**)((char*)other + 0x250) + 0x6c);
                offset = *(Vector*)((char*)other + 0x60);
                position = *(Vector*)((char*)*(void**)((char*)other + 0x250) + 0x60);
                fn_8008BE94((float*)&position, offset.z, rotation.y);
                position.y += offset.y;
                fn_800067D0(*(signed char*)(player + 0x794), 0x80000, &position,
                    (char*)*(void**)((char*)other + 0x250) + 0x6c, 0, &target, 0, 0);
            }
            if (func_801B5900(fn_800E90A4((float*)((char*)*(void**)((char*)actor + 0x109c) + 0x19c), (float*)&target)) < lbl_801FDCC4[0]) {
                *(void**)((char*)actor + 0x1098) = other;
                return 1;
            }
        }
    } else if (*(unsigned int*)((char*)actor + 0x790) & 0x8000) {
        if (*(unsigned int*)((char*)other + 0x790) & 0x20000) {
            if (func_801B5900(fn_800E90A4((float*)((char*)*(void**)((char*)actor + 0x109c) + 0x19c), (float*)((char*)other + 0x19c))) < lbl_801FDCC8[0]) {
                *(void**)((char*)actor + 0x1098) = other;
                position = *(Vector*)((char*)other + 0x60);
                return 1;
            }
        }
    }
    return 0;
}
