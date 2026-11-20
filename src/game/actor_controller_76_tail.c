#include "include_asm.h"

void fn_8008CB18(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8021BDFC[];
    extern float fn_8019D704(void);
    extern float fn_8019D6A4(void);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    struct Vec { float x, y, z; };
    float matrix[12];
    struct Vec movement, rotation;
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float floor;

    switch (a[0x92]) {
    case 0:
        *(unsigned int *)(a + 0x7a8) |= 0x10;
        switch (a[0x95]) {
        case 0:
            *(float *)(a + 0x7f0) = 0.0f;
            goto default_timer;
        case 1:
            *(float *)(a + 0x7f0) = 0.0f;
            *(float *)(a + 0xa4) = fn_8019D704() * 5.0f + 88.0f;
            break;
        case 2:
            *(float *)(a + 0x7f0) = fn_8019D704() * 5.0f + 16.0f;
            *(float *)(a + 0xa4) = fn_8019D704() * 5.0f + 68.0f;
            break;
        case 3:
            *(float *)(a + 0x7f0) = -(fn_8019D704() * 5.0f + 16.0f);
            *(float *)(a + 0xa4) = fn_8019D704() * 5.0f + 68.0f;
            break;
        default:
        default_timer:
            *(float *)(a + 0xa4) = fn_8019D704() * 5.0f + 38.0f;
            break;
        }
        ++a[0x92];
    case 1:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000)) {
            *(float *)(a + 0x7ec) -= step * 1.8f;
            if (*(float *)(a + 0x7ec) < -14.0f)
                *(float *)(a + 0x7ec) = -14.0f;
            *(float *)(a + 0x64) += *(float *)(a + 0x7ec) * step;
        }
        fn_800FE808(actor, *(float *)(a + 0x7f0) * step, *(float *)(a + 0x70));
        *(float *)(a + 0xa4) -= step;
        if (*(float *)(a + 0xa4) <= 0.0f)
            ++a[0x92];
        break;
    case 2:
        *(float *)(a + 0x7b8) = 0.0f;
        *(float *)(a + 0x7bc) = -(fn_8019D6A4() * 2.5f) * 100.0f * 0.5f;
        *(float *)(a + 0x7c0) = fn_8019D704() * 2.5f * 100.0f * 0.5f;
        *(float *)(a + 0xa4) = 172.0f;
        *(float *)(a + 0xa8) = fn_8019D6A4() * 20.0f * 0.5f + 22.0f;
        *(float *)(a + 0x7f0) = 0.0f;
        ++a[0x92];
    case 3:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000)) {
            movement.x = 0.0f;
            movement.y = 0.0f;
            movement.z = *(float *)(a + 0xa8);
            *(float *)(a + 0xa8) -= step;
            if (*(float *)(a + 0xa8) <= 0.0f)
                *(float *)(a + 0xa8) = 0.0f;
            rotation = *(struct Vec *)(a + 0x7b8);
            fn_800F89C4(matrix, &rotation);
            fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
            *(float *)(a + 0x60) += movement.x * step;
            *(float *)(a + 0x64) += movement.y * step;
            *(float *)(a + 0x68) += movement.z * step;
        }
        *(float *)(a + 0x78) += 0.05f;
        if (*(float *)(a + 0x78) > *(float *)(a + 0x7c4))
            *(float *)(a + 0x78) = *(float *)(a + 0x7c4);
        *(float *)(a + 0x7c) += 0.05f;
        if (*(float *)(a + 0x7c) > *(float *)(a + 0x7c8))
            *(float *)(a + 0x7c) = *(float *)(a + 0x7c8);
        *(float *)(a + 0x80) += 0.05f;
        if (*(float *)(a + 0x80) > *(float *)(a + 0x7cc))
            *(float *)(a + 0x80) = *(float *)(a + 0x7cc);
        *(float *)(a + 0xa4) -= step;
        if (*(float *)(a + 0xa4) <= 0.0f || *(float *)(a + 0xa8) <= 0.0f) {
            fn_800DD9A0(actor, lbl_8021BDFC);
            *(float *)(a + 0x78) = *(float *)(a + 0x7c4);
            *(float *)(a + 0x7c) = *(float *)(a + 0x7c8);
            *(float *)(a + 0x80) = *(float *)(a + 0x7cc);
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
    if ((*(unsigned int *)(a + 0x2fc) & 0xff000000) != 0x7f000000) {
        floor = *(float *)(a + 0x2d4) + 35.0f;
        if (*(float *)(a + 0x64) < floor) {
            *(float *)(a + 0x64) = *(float *)(a + 0x260) = floor;
            *(float *)(a + 0x7ec) = 0.0f;
            a[0x7e7] = *(unsigned int *)(a + 0x7e8) = 0;
        }
    }
}

void fn_8008CF78(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021BD70[])(void *);
    typedef struct {
        unsigned char pad_0[0x64];
        float y;
        unsigned char pad_68[0x24];
        unsigned int flags;
        unsigned char pad_90[0x1];
        unsigned char state;
        unsigned char pad_92[0x1ce];
        float ground;
        unsigned char pad_264[0x70];
        float base_y;
        unsigned char pad_2d8[0x8];
        float ceiling;
        unsigned char pad_2e4[0x4ed];
        unsigned char enabled1;
        unsigned char enabled2;
        unsigned char pad_7d3[0x14];
        unsigned char airborne;
        int landing_flags;
        float velocity_y;
        float speed;
    } Actor;
    Actor *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float floor;

    if (a->y > a->ceiling)
        a->y = a->ceiling;
    if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000)) {
        a->velocity_y -= step * 1.8f;
        if (a->velocity_y < -14.0f)
            a->velocity_y = -14.0f;
        a->y += a->velocity_y * step;
    }
    floor = a->base_y + 35.0f;
    if (a->y < floor) {
        a->y = a->ground = floor;
        a->velocity_y = a->landing_flags = 0;
        a->airborne = a->speed = 0.0f;
    }
    a->flags &= ~0x8000u;
    a->enabled2 = a->enabled1 = 1;
    lbl_8021BD70[a->state](actor);
}

void fn_8008D074(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    extern float func_801B5D1C(float);
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x92]) {
    case 0:
        if (*(float *)(a + 0x828) > *(float *)(a + 0x68)) {
            a[0x92] = 2;
            *(float *)(a + 0x7b4) = -18.0f;
        } else {
            a[0x92] = 1;
            *(float *)(a + 0x7b4) = 18.0f;
        }
        break;
    case 1:
        *(float *)(a + 0x68) += *(float *)(a + 0x7b4);
        if (*(unsigned int *)(a + 0x174) & 0x40)
            *(float *)(a + 0x7b4) -= step * 0.5f;
        else
            *(float *)(a + 0x7b4) -= step;
        if (*(float *)(a + 0x7b4) <= 0.0f) {
            *(float *)(a + 0x7b4) = 0.0f;
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    case 2:
        *(float *)(a + 0x68) += *(float *)(a + 0x7b4);
        if (*(unsigned int *)(a + 0x174) & 0x40)
            *(float *)(a + 0x7b4) += step * 0.5f;
        else
            *(float *)(a + 0x7b4) += step;
        if (*(float *)(a + 0x7b4) >= 0.0f) {
            *(float *)(a + 0x7b4) = 0.0f;
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
    if (*(unsigned int *)(a + 0x174) & 0x40) {
        *(float *)(a + 0x7ec) = step * 0.45f;
        *(float *)(a + 0x7ac) += 0.04f;
        while (*(float *)(a + 0x7ac) >= 3.1415927410125732f)
            *(float *)(a + 0x7ac) -= 6.2831854820251465f;
        while (*(float *)(a + 0x7ac) <= -3.1415927410125732f)
            *(float *)(a + 0x7ac) += 6.2831854820251465f;
        *(float *)(a + 0x64) += func_801B5D1C(*(float *)(a + 0x7ac)) * 0.2f * step;
        *(float *)(a + 0x68) += func_801B5D1C(*(float *)(a + 0x7ac)) * 0.5f * step;
    }
}

void fn_8008D2B8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    extern float func_801B5D1C(float);
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x92]) {
    case 0:
        a[0x7e7] = 1;
        *(float *)(a + 0x7ec) = 12.0f;
        *(float *)(a + 0x7f0) = 5.6f;
        *(unsigned int *)(a + 0x7e8) = 0x80000100;
        ++a[0x92];
        break;
    case 1:
        if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4) + 35.0f) {
            fn_800FE8C0(actor, 1, 0);
            break;
        }
        if (*(unsigned int *)(a + 0x174) & 0x40) {
            if (*(float *)(a + 0x7ec) > 0.0f)
                *(float *)(a + 0x7ec) += step * 1.8f;
            else
                *(float *)(a + 0x7ec) += step * 0.9f;
            *(float *)(a + 0x7ac) += 0.04f;
            while (*(float *)(a + 0x7ac) >= 3.1415927410125732f)
                *(float *)(a + 0x7ac) -= 6.2831854820251465f;
            while (*(float *)(a + 0x7ac) <= -3.1415927410125732f)
                *(float *)(a + 0x7ac) += 6.2831854820251465f;
            *(float *)(a + 0x64) += func_801B5D1C(*(float *)(a + 0x7ac)) * 0.2f * step;
            *(float *)(a + 0x68) += func_801B5D1C(*(float *)(a + 0x7ac)) * 0.5f * step;
        }
        break;
    }
}

void fn_8008D478(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    extern float func_801B5D1C(float);
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x92]) {
    case 0:
        if (*(float *)(a + 0x828) > *(float *)(a + 0x68)) {
            a[0x92] = 2;
            *(float *)(a + 0x7b4) = -16.0f;
        } else {
            a[0x92] = 1;
            *(float *)(a + 0x7b4) = 16.0f;
        }
        break;
    case 1:
        *(float *)(a + 0x68) += *(float *)(a + 0x7b4);
        if (*(unsigned int *)(a + 0x174) & 0x40)
            *(float *)(a + 0x7b4) -= step * 0.5f;
        else
            *(float *)(a + 0x7b4) -= step;
        if (*(float *)(a + 0x7b4) <= 0.0f) {
            *(float *)(a + 0x7b4) = 0.0f;
            if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4) + 35.0f)
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    case 2:
        *(float *)(a + 0x68) += *(float *)(a + 0x7b4);
        if (*(unsigned int *)(a + 0x174) & 0x40)
            *(float *)(a + 0x7b4) += step * 0.5f;
        else
            *(float *)(a + 0x7b4) += step;
        if (*(float *)(a + 0x7b4) >= 0.0f) {
            *(float *)(a + 0x7b4) = 0.0f;
            if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4) + 35.0f)
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
    if (*(unsigned int *)(a + 0x174) & 0x40) {
        *(float *)(a + 0x7ec) = step * 0.45f;
        *(float *)(a + 0x7ac) += 0.04f;
        while (*(float *)(a + 0x7ac) >= 3.1415927410125732f)
            *(float *)(a + 0x7ac) -= 6.2831854820251465f;
        while (*(float *)(a + 0x7ac) <= -3.1415927410125732f)
            *(float *)(a + 0x7ac) += 6.2831854820251465f;
        *(float *)(a + 0x64) += func_801B5D1C(*(float *)(a + 0x7ac)) * 0.2f * step;
        *(float *)(a + 0x68) += func_801B5D1C(*(float *)(a + 0x7ac)) * 0.5f * step;
    }
}

void fn_8008D6FC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    extern float func_801B5D1C(float);
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x92]) {
    case 0:
        if (*(float *)(a + 0x828) > *(float *)(a + 0x68)) {
            a[0x92] = 2;
            *(float *)(a + 0x7b4) = -18.0f;
        } else {
            a[0x92] = 1;
            *(float *)(a + 0x7b4) = 18.0f;
        }
        break;
    case 1:
        *(float *)(a + 0x68) += *(float *)(a + 0x7b4);
        if (*(unsigned int *)(a + 0x174) & 0x40)
            *(float *)(a + 0x7b4) -= step * 0.5f;
        else
            *(float *)(a + 0x7b4) -= step;
        if (*(float *)(a + 0x7b4) <= 0.0f) {
            *(float *)(a + 0x7b4) = 0.0f;
            if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4) + 35.0f)
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    case 2:
        *(float *)(a + 0x68) += *(float *)(a + 0x7b4);
        if (*(unsigned int *)(a + 0x174) & 0x40)
            *(float *)(a + 0x7b4) += step * 0.5f;
        else
            *(float *)(a + 0x7b4) += step;
        if (*(float *)(a + 0x7b4) >= 0.0f) {
            *(float *)(a + 0x7b4) = 0.0f;
            if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4) + 35.0f)
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
    if (*(unsigned int *)(a + 0x174) & 0x40) {
        *(float *)(a + 0x7ec) = step * 0.45f;
        *(float *)(a + 0x7ac) += 0.04f;
        while (*(float *)(a + 0x7ac) >= 3.1415927410125732f)
            *(float *)(a + 0x7ac) -= 6.2831854820251465f;
        while (*(float *)(a + 0x7ac) <= -3.1415927410125732f)
            *(float *)(a + 0x7ac) += 6.2831854820251465f;
        *(float *)(a + 0x64) += func_801B5D1C(*(float *)(a + 0x7ac)) * 0.2f * step;
        *(float *)(a + 0x68) += func_801B5D1C(*(float *)(a + 0x7ac)) * 0.5f * step;
    }
}

void fn_8008D980(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE808(void *, float, float);
    extern int fn_80005378(int, int, float);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;

    switch (a[0x92]) {
    case 0:
        *(unsigned int *)(a + 0x8c) &= ~0x8000u;
        a[0x830] = 0;
        a[0x7e7] = 2;
        *(float *)(a + 0x7ec) = 18.0f;
        if (*(float *)(target + 0x68) > *(float *)(a + 0x68))
            *(float *)(a + 0x7f0) = -19.6f;
        else
            *(float *)(a + 0x7f0) = 19.6f;
        ++a[0x92];
        *(unsigned int *)(a + 0x7e8) = 0x80000100;
    case 1:
        fn_800FE808(actor, *(float *)(a + 0x7f0) * step, *(float *)(a + 0x70));
        if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4) && a[0x7e7] == 0) {
            fn_80005378(2, 12, 15.0f);
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_8008DA90(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE808(void *, float, float);
    extern float fn_800E9F74(float, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;

    switch (a[0x92]) {
    case 0:
        *(unsigned int *)(a + 0x8c) &= ~0x8000u;
        a[0x830] = 0;
        a[0x7e7] = 2;
        *(unsigned int *)(a + 0x7e8) = 0x80000100;
        if (*(float *)(target + 0x68) > *(float *)(a + 0x68)) {
            a[0x92] = 2;
            *(float *)(a + 0x7b4) = -24.64f;
        } else {
            a[0x92] = 1;
            *(float *)(a + 0x7b4) = 24.64f;
        }
        if (*(float *)(target + 0x68) > *(float *)(a + 0x68))
            goto negative;
    case 1:
        fn_800FE808(actor, *(float *)(a + 0x7b4) * step, *(float *)(a + 0x70));
        *(float *)(a + 0x7b4) = fn_800E9F74(*(float *)(a + 0x7b4) - step, 2);
        if (*(float *)(a + 0x7b4) < 0.0f)
            *(float *)(a + 0x7b4) = 0.0f;
        if (*(float *)(a + 0x7b4) <= 0.0f && *(float *)(a + 0x64) <= *(float *)(a + 0x2d4))
            fn_800FE8C0(actor, 1, 0);
        break;
    case 2:
    negative:
        fn_800FE808(actor, *(float *)(a + 0x7b4) * step, *(float *)(a + 0x70));
        *(float *)(a + 0x7b4) = fn_800E9F74(*(float *)(a + 0x7b4) + step, 2);
        if (*(float *)(a + 0x7b4) > 0.0f)
            *(float *)(a + 0x7b4) = 0.0f;
        if (*(float *)(a + 0x7b4) >= 0.0f && *(float *)(a + 0x64) <= *(float *)(a + 0x2d4))
            fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_8008DC48(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x92]) {
    case 0:
        if (*(float *)(a + 0x828) > *(float *)(a + 0x68))
            *(float *)(a + 0x7b4) = -20.0f;
        else
            *(float *)(a + 0x7b4) = 20.0f;
        ++a[0x92];
    case 1:
        *(float *)(a + 0x68) += *(float *)(a + 0x7b4);
        if (*(unsigned int *)(a + 0x174) & 0x40)
            *(float *)(a + 0x7b4) -= step * 0.5f;
        else
            *(float *)(a + 0x7b4) -= step;
        if (*(float *)(a + 0x7b4) <= 0.0f)
            fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_8008DD18(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8021BE34[];
    extern const float lbl_801FDE70[], lbl_801FDE74[], lbl_801FDE78[];
    extern void *fn_800A1FE0(void *, void *);
    extern int fn_800A1DF8(void *, void *, int);
    extern int fn_80129D10(int, int);
    extern void *fn_800C513C(int, int, void *);
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *a = actor;
    int state = a[0x91];
    if (state == 0) {
        switch (a[0x92]) {
        case 0:
            if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) && a[0x7d2])
                a[0x93] = 1;
            if (a[0x93]) {
                *(unsigned int *)(a + 0x7a8) |= 0x10;
                *(unsigned int *)(a + 0x8c) &= ~0x9004u;
                *(void **)(a + 0xfe4) = fn_800A1FE0(actor, 0);
                if (*(void **)(a + 0xfe4) == 0)
                    *(unsigned int *)(a + 0x7a8) |= 0x80000000;
                fn_80129D10(0, 0xb3);
                a[0x796] = 0;
                *(float *)(a + 0xa4) = lbl_801FDE70[0];
            } else {
                void *effect;
                fn_80129D10(0, 0x70);
                effect = fn_800C513C(0x126, 1, a + 0x19c);
                if (effect) {
                    *(float *)((unsigned char *)effect + 0x9c) = lbl_801FDE74[0];
                    *(float *)((unsigned char *)effect + 0x98) = lbl_801FDE78[0];
                }
                fn_800DD9A0(actor, lbl_8021BE34);
            }
            ++a[0x92];
            break;
        case 1:
            if (a[0x93]) {
                if (fn_800A1DF8(actor, *(void **)(a + 0xfe4), 1)) {
                    *(void **)(a + 0xfe4) = (void *)state;
                    *(unsigned int *)(a + 0x7a8) |= 0x80000000;
                }
            } else
                *(unsigned int *)(a + 0x7a8) |= 0x80000000;
            break;
        }
    } else
        *(unsigned int *)(a + 0x7a8) |= 0x80000000;
}

void fn_8008DE94(void) {
}

void fn_8008DE98(void* actor) {
}

void fn_8008DE9C(void) {
}
