#include "include_asm.h"

void fn_80090938(void *entity)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021C100[])(void *);
    extern const float lbl_801FE030[];
    extern unsigned char lbl_8021C148[];
    extern void fn_800A28EC(void *, int);
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019CAC0(void *);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *actor = entity;
    unsigned char *context = lbl_803381B0;

    *(float *)(actor + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        actor[0x15b] = 0;
    if (actor[0x15b] == 0) {
        float ceiling = *(float *)(actor + 0x2e0) -
            (*(float *)(actor + 0x58c) + *(float *)(actor + 0x5a4));
        if (*(float *)(actor + 0x64) > ceiling)
            *(float *)(actor + 0x64) = ceiling;
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000))
            lbl_8021C100[actor[0x90]](entity);
        else
            actor[0x830] = 0;
        if (*(unsigned int *)(actor + 0x7a8) & 1)
            *(float *)(actor + 0x60) = lbl_801FE030[0];
    } else if (actor[0x15b] == 2) {
        fn_800A28EC(entity, 0);
    }
    if (*(unsigned int *)(actor + 0x7a8) & 0x80000000u) {
        if (*(void **)(actor + 0xfe0)) {
            if (fn_800C3358(*(void **)(actor + 0xfe0), 0x104))
                fn_8019CAC0(*(void **)(actor + 0xfe0));
            *(void **)(actor + 0xfe0) = 0;
        }
        fn_800A402C(entity);
    } else {
        if (!(*(unsigned int *)(actor + 0x7a8) & 0x10)) {
            struct Params {
                unsigned int head[7];
                float scale;
                unsigned int tail[6];
            } params;
            __builtin_memcpy(&params, lbl_8021C148, sizeof(params));
            params.scale *= *(float *)(actor + 0x78);
            fn_800DD9A0(entity, &params);
        }
        fn_800DD4C4(entity);
    }
}

void fn_80090AE8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A0C40(void *, void *, int, float);
    extern void fn_8019CAC0(void *);
    extern float func_801B5C1C(float);
    extern const float lbl_801FE034[], lbl_801FE038[], lbl_801FE03C[], lbl_801FE040[], lbl_801FE044[];
    extern const float lbl_801FE048[], lbl_801FE04C[], lbl_801FE050[], lbl_801FE054[];
    extern const float lbl_801FE058[], lbl_801FE05C[], lbl_801FE060[], lbl_801FE064[];
    extern const float lbl_801FE068[], lbl_801FE06C[], lbl_801FE070[];
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    unsigned char *state = bytes + 0x5e8;
    float step = *(float *)(context + 0x52484);
    float position[3];
    unsigned char *effect;

    if (bytes[0x90] == 3)
        return;
    if (*(short *)(state + 0x102) == 0) {
        if (*(unsigned int *)(context + 0xa80) & 0x800000u)
            return;
        if (bytes[0x7d0])
            *(float *)(bytes + 0xb0) -= step;
        if (*(float *)(bytes + 0xb0) < lbl_801FE034[0]) {
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u)
                fn_800FE8C0(actor, 3, 1);
            else
                fn_800FE8C0(actor, 3, 0);
        } else if (*(float *)(bytes + 0xb0) <= lbl_801FE038[0]) {
            if (!(*(unsigned int *)(bytes + 0x7a8) & 0x100)) {
                position[0] = lbl_801FE034[0];
                position[1] = lbl_801FE03C[0];
                position[2] = lbl_801FE034[0];
                *(unsigned int *)(bytes + 0x7a8) |= 0x100;
                *(float *)(bytes + 0x7dc) = lbl_801FE040[0];
                fn_800A0C40(actor, position, 0, lbl_801FE044[0]);
            } else {
                *(unsigned int *)(bytes + 0x7a8) &= ~0x100u;
                *(float *)(bytes + 0x7dc) = lbl_801FE034[0];
            }
            if (bytes[0x275] > 60) {
                bytes[0x275] -= 6;
                if (bytes[0x275] < 60)
                    bytes[0x275] = 60;
            }
            if (bytes[0x276] > 60) {
                bytes[0x276] -= 6;
                if (bytes[0x276] < 60)
                    bytes[0x276] = 60;
            }
            *(float *)(bytes + 0xac) += step * lbl_801FE048[0];
            while (*(float *)(bytes + 0xac) >= lbl_801FE04C[0])
                *(float *)(bytes + 0xac) -= lbl_801FE050[0];
            while (*(float *)(bytes + 0xac) <= lbl_801FE054[0])
                *(float *)(bytes + 0xac) += lbl_801FE050[0];
            *(float *)(bytes + 0x78) = func_801B5C1C(*(float *)(bytes + 0xac)) * lbl_801FE058[0] * step + *(float *)(bytes + 0x7c4);
            *(float *)(bytes + 0x7c) = func_801B5C1C(*(float *)(bytes + 0xac)) * lbl_801FE05C[0] * step + *(float *)(bytes + 0x7c8);
            *(float *)(bytes + 0x80) = func_801B5C1C(*(float *)(bytes + 0xac)) * lbl_801FE058[0] * step + *(float *)(bytes + 0x7cc);
            /* Keep the actor base in bytes while actor temporarily names the effect. */
            if (*(void **)(bytes + 0xfe0)) {
                actor = *(void **)(bytes + 0xfe0);
                effect = actor;
                *(float *)(effect + 0x44) = lbl_801FE060[0];
                *(float *)(effect + 0x48) = lbl_801FE064[0];
            }
            actor = bytes;
            if (*(float *)(bytes + 0xb0) <= lbl_801FE068[0]) {
                if (*(void **)(bytes + 0xfe0)) {
                    fn_8019CAC0(*(void **)(bytes + 0xfe0));
                    *(void **)(bytes + 0xfe0) = 0;
                }
            }
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u)
                fn_800FE8C0(actor, 3, 1);
        } else if (*(float *)(bytes + 0xb0) <= lbl_801FE06C[0]) {
            if (*(void **)(bytes + 0xfe0)) {
                actor = *(void **)(bytes + 0xfe0);
                effect = actor;
                *(float *)(effect + 0x44) = lbl_801FE068[0];
                *(float *)(effect + 0x48) = lbl_801FE070[0];
            }
        }
    } else {
        unsigned char *linked;
        *(short *)(bytes + 0xfac) = 1000;
        linked = *(unsigned char **)(state + 0xc0);
        if ((*(unsigned int *)(context + 0xaa4) & 0x40000000u) && context[0x52453]) {
            if (*(unsigned int *)(linked + 0x38) & 0x100000u)
                fn_800FE8C0(actor, 2, 3);
            else if (*(unsigned int *)(linked + 0x38) & 0x40)
                fn_800FE8C0(actor, 2, 6);
            else if (*(unsigned int *)(linked + 0x38) & 0x10)
                fn_800FE8C0(actor, 2, 5);
            else
                fn_800FE8C0(actor, 2, 4);
        }
        if (*(unsigned int *)(linked + 0x38) & 0x200)
            bytes[0x7d2] = 1;
        else
            bytes[0x7d2] = 0;
    }
}

extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);

extern void *fn_800DD9A0(void *, void *);

extern void fn_800FE8C0(void *, int, int);

extern void fn_8009348C(void *);

extern const float lbl_801FE074[], lbl_801FE078[], lbl_801FE07C[], lbl_801FE080[];

extern unsigned char lbl_8021C180[], lbl_8021C1B8[], lbl_8021C1F0[], lbl_8021C228[];

void fn_80090E94(unsigned char *actor)
{
    *(unsigned int *)(actor + 0x8c) &= ~0x700u;
    if (actor[0x95] == 1 || actor[0x95] == 3)
        *(unsigned int *)(actor + 0x8c) &= ~0x8000u;
    *(unsigned int *)(actor + 0x8c) |= 0x10;
    *(float *)(actor + 0x2e8) = lbl_801FE074[0];
    *(short *)(actor + 0xfac) = 1000;
    actor[0x1267] = 0;
    fn_800E348C(actor, 0, 0, 0x80000401, 0);
    if (actor[0x95] == 3)
        *(unsigned int *)(actor + 0x17c) &= ~0x80000000u;
    else
        *(unsigned int *)(actor + 0x17c) &= ~0x08000000u;
    *(unsigned int *)(actor + 0x17c) &= ~0x70000000u;
    *(float *)(actor + 0xb0) = lbl_801FE078[0];
    if (actor[0x95] == 2) {
        *(float *)(actor + 0x7c4) = lbl_801FE07C[0];
        *(float *)(actor + 0x78) = lbl_801FE07C[0];
        *(float *)(actor + 0x7c8) = lbl_801FE07C[0];
        *(float *)(actor + 0x7c) = lbl_801FE07C[0];
        *(float *)(actor + 0x7cc) = lbl_801FE07C[0];
        *(float *)(actor + 0x80) = lbl_801FE07C[0];
        fn_800DD9A0(actor, lbl_8021C1F0);
        fn_800DD9A0(actor, lbl_8021C228);
        fn_800FE8C0(actor, 1, 0);
    } else {
        fn_8009348C(actor);
        *(float *)(actor + 0x7c4) = lbl_801FE080[0];
        *(float *)(actor + 0x78) = lbl_801FE080[0];
        *(float *)(actor + 0x7c8) = lbl_801FE080[0];
        *(float *)(actor + 0x7c) = lbl_801FE080[0];
        *(float *)(actor + 0x7cc) = lbl_801FE080[0];
        *(float *)(actor + 0x80) = lbl_801FE080[0];
        fn_800DD9A0(actor, lbl_8021C180);
        if (actor[0x95] == 3) {
            *(unsigned int *)(actor + 0x8c) &= ~0x9000u;
            *(unsigned int *)(actor + 0x8c) |= 0x100000;
            *(unsigned int *)(actor + 0x7a8) |= 0x10;
            fn_800FE8C0(actor, 1, 3);
        } else {
            fn_800DD9A0(actor, lbl_8021C1B8);
            fn_800FE8C0(actor, 1, 2);
        }
    }
}

extern void (*lbl_8021C11C[4])(void *actor);

void fn_80091060(void *actor) {
    lbl_8021C11C[((unsigned char *)actor)[0x91]](actor);
}

extern unsigned char *lbl_803381B0;

extern int fn_800E36CC(unsigned char *entity);

typedef struct Actor91098 {
    unsigned char pad0[0x64];
    float y;
    unsigned char pad68[0x260-0x68];
    float floorY;
    unsigned char pad264[0x2d4-0x264];
    float ground;
    unsigned char pad2d8[0x58c-0x2d8];
    float extent;
    unsigned char pad590[0x5a4-0x590];
    float origin;
    unsigned char pad5a8[0x7a8-0x5a8];
    unsigned int flags;
    unsigned char pad7ac[0x7e7-0x7ac];
    unsigned char airborne;
    unsigned int state;
    float velocity;
    float speed;
} Actor91098;

void fn_80091098(void *entity)
{
    Actor91098 *actor = entity;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float floor;

    if ((*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000) == 0) {
        actor->velocity -= step + step;
        if (actor->velocity < -22.0f) {
            actor->velocity = -22.0f;
        }
        actor->y += actor->velocity * step;
    }
    floor = actor->ground - (actor->extent - actor->origin);
    if (actor->y < floor) {
        actor->y = actor->floorY = floor;
        actor->velocity = actor->state = 0;
        actor->airborne = actor->speed = 0;
    }
    actor->flags &= ~0x10u;
    fn_800E36CC(entity);
}

void fn_8009115C(unsigned char *actor)
{
    extern void fn_801A8D30(void *, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800E9668(void *, float *);
    extern const float lbl_801FE08C[], lbl_801FE090[], lbl_801FE094[], lbl_801FE098[];
    extern const float lbl_801FE09C[], lbl_801FE0A0[], lbl_801FE0A4[], lbl_801FE0A8[];
    extern const float lbl_801FE0AC[], lbl_801FE0B0[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float floor;

    if ((*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000) == 0) {
        *(float *)(actor + 0x7ec) -= step + step;
        if (*(float *)(actor + 0x7ec) < lbl_801FE08C[0])
            *(float *)(actor + 0x7ec) = lbl_801FE08C[0];
        *(float *)(actor + 0x64) += *(float *)(actor + 0x7ec) * step;
    }
    floor = *(float *)(actor + 0x2d4) - (*(float *)(actor + 0x58c) - *(float *)(actor + 0x5a4));
    if (*(float *)(actor + 0x64) < floor) {
        *(float *)(actor + 0x64) = *(float *)(actor + 0x260) = floor;
        *(float *)(actor + 0x7ec) = *(unsigned int *)(actor + 0x7e8) = 0;
        actor[0x7e7] = *(float *)(actor + 0x7f0) = 0;
    }

    switch (actor[0x92]) {
    case 0:
        actor[0x7e7] = 1;
        if (*(float *)(actor + 0x70) < lbl_801FE094[0])
            *(float *)(actor + 0x70) = lbl_801FE090[0];
        else
            *(float *)(actor + 0x70) = lbl_801FE098[0];
        *(float *)(actor + 0x7ec) = lbl_801FE09C[0];
        *(float *)(actor + 0x7f0) = lbl_801FE0A0[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= lbl_801FE094[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100;
        *(unsigned int *)(actor + 0x7a8) |= 1;
        *(unsigned int *)(actor + 0x8c) |= 0x9000;
        fn_801A8D30(actor, lbl_801FE0A4[0]);
        ++actor[0x92];
        /* fall through */
    case 1:
        *(float *)(actor + 0x78) += step * lbl_801FE0A8[0];
        if (*(float *)(actor + 0x78) > *(float *)(actor + 0x7c4))
            *(float *)(actor + 0x78) = *(float *)(actor + 0x7c4);
        *(float *)(actor + 0x7c) += step * lbl_801FE0A8[0];
        if (*(float *)(actor + 0x7c) > *(float *)(actor + 0x7c8))
            *(float *)(actor + 0x7c) = *(float *)(actor + 0x7c8);
        *(float *)(actor + 0x80) += step * lbl_801FE0A8[0];
        if (*(float *)(actor + 0x80) > *(float *)(actor + 0x7cc))
            *(float *)(actor + 0x80) = *(float *)(actor + 0x7cc);
        if (*(float *)(actor + 0x7ec) > lbl_801FE090[0])
            *(float *)(actor + 0x7ec) += step * lbl_801FE0AC[0];
        else
            *(float *)(actor + 0x7ec) += step * lbl_801FE0B0[0];
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (*(float *)(actor + 0x60) < lbl_801FE090[0]) {
            *(float *)(actor + 0x60) = lbl_801FE090[0];
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        }
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) - (*(float *)(actor + 0x58c) - *(float *)(actor + 0x5a4)) && !actor[0x7e7]) {
            *(unsigned int *)(actor + 0x7a8) |= 1;
            actor[0x93] = 0;
            ++actor[0x92];
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        }
        break;
    case 2:
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = lbl_801FE09C[0] - actor[0x93] * 2;
        if (*(float *)(actor + 0x7ec) < 0.0f)
            *(float *)(actor + 0x7ec) = lbl_801FE0A4[0];
        *(float *)(actor + 0x7f0) = lbl_801FE0A0[0] - actor[0x93] * 2;
        if (*(float *)(actor + 0x7f0) < 0.0f)
            *(float *)(actor + 0x7f0) = lbl_801FE0A4[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= lbl_801FE094[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100;
        ++actor[0x92];
        /* fall through */
    case 3:
        if (!actor[0x7d1])
            fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) - (*(float *)(actor + 0x58c) - *(float *)(actor + 0x5a4)) && !actor[0x7e7]) {
            if (++actor[0x93] <= 4)
                actor[0x92] = 2;
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80091590(unsigned char *actor)
{
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800E9668(void *, float *);
    extern const float lbl_801FE0C0[];
    typedef struct { float x, y, z; } Vec91590;
    unsigned char *linked = *(unsigned char **)(actor + 0x250);
    /* Keep distinct matrix storage for the two detach paths. */
    float matrix2[12];
    float matrix1[12];
    Vec91590 rotation;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0, 0, 0x11, 0);
        *(float *)(actor + 0xb0) = lbl_801FE0C0[0];
        ++actor[0x92];
        /* fall through */
    case 1:
        if (fn_800E36CC(actor)) {
            unsigned char *parent = *(unsigned char **)(actor + 0x250);
            if (parent) {
                *(unsigned int *)(actor + 0x8c) |= 0x40000;
                actor[0x794] = parent[0x794];
                *(float *)(actor + 0x70) = *(float *)(parent + 0x70);
                rotation = *(Vec91590 *)(parent + 0x6c);
                fn_800F89C4(matrix1, &rotation);
                fn_801C8A50(matrix1, (float *)(actor + 0x60), (float *)(actor + 0x60));
                fn_801C8C60((float *)(actor + 0x60), (float *)(parent + 0x60), (float *)(actor + 0x60));
                *(unsigned int *)(actor + 0x8c) |= 0x1000;
                *(float *)(actor + 0x25c) = *(float *)(linked + 0x60);
                *(float *)(actor + 0x260) = *(float *)(linked + 0x64);
                *(float *)(actor + 0x264) = *(float *)(linked + 0x68);
                fn_800EA618(actor + 0x250, 0, 0);
                *(float *)(actor + 0x2e0) = *(float *)(parent + 0x2e0);
                *(float *)(actor + 0x2d4) = *(float *)(parent + 0x2d4);
            }
            fn_800FE8C0(actor, 1, 1);
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (!linked || linked[0x90] == 2 || linked[0x90] == 3) {
            *(unsigned int *)(actor + 0x7a8) |= 1;
            *(unsigned int *)(actor + 0x8c) |= 0x8000;
            if (*(void **)(actor + 0x250)) {
                *(unsigned int *)(actor + 0x8c) |= 0x40000;
                actor[0x794] = linked[0x794];
                *(float *)(actor + 0x70) = *(float *)(linked + 0x70);
                rotation = *(Vec91590 *)(linked + 0x6c);
                fn_800F89C4(matrix2, &rotation);
                fn_801C8A50(matrix2, (float *)(actor + 0x60), (float *)(actor + 0x60));
                fn_801C8C60((float *)(actor + 0x60), (float *)(linked + 0x60), (float *)(actor + 0x60));
                *(unsigned int *)(actor + 0x8c) |= 0x1000;
                *(float *)(actor + 0x25c) = *(float *)(linked + 0x60);
                *(float *)(actor + 0x260) = *(float *)(linked + 0x64);
                *(float *)(actor + 0x264) = *(float *)(linked + 0x68);
                fn_800EA618(actor + 0x250, 0, 0);
                *(float *)(actor + 0x2e0) = *(float *)(linked + 0x2e0);
                *(float *)(actor + 0x2d4) = *(float *)(linked + 0x2d4);
            }
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
                fn_800FE8C0(actor, 3, 1);
            else
                fn_800FE8C0(actor, 3, 0);
        }
        break;
    }
}

void fn_80091810(unsigned char *actor)
{
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800E9668(void *, float *);
    extern int fn_80129D10(int, int);
    extern const float lbl_801FE0C4[];
    typedef struct { float x, y, z; } Vec91810;
    unsigned char *linked = *(unsigned char **)(actor + 0x250);
    float matrix[12];
    Vec91810 rotation;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 1, 0, 0x10, 0);
        *(unsigned int *)(actor + 0x8c) |= 0x00800000;
        *(float *)(actor + 0xb0) = lbl_801FE0C4[0];
        ++actor[0x92];
        /* fall through */
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000) {
            fn_800E36CC(actor);
            fn_800E9668(actor, (float *)(actor + 0x268));
            fn_800E36CC(actor);
            fn_800E9668(actor, (float *)(actor + 0x268));
        }
        if (fn_800E36CC(actor))
            ++actor[0x92];
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    case 2:
        fn_800E348C(actor, 2, 0, 0x11, 0);
        ++actor[0x92];
        /* fall through */
    case 3:
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000) {
            fn_800E36CC(actor);
            fn_800E9668(actor, (float *)(actor + 0x268));
            fn_800E36CC(actor);
            fn_800E9668(actor, (float *)(actor + 0x268));
        }
        fn_800E36CC(actor);
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (*(unsigned int *)(lbl_803381B0 + 0xa8c) & 0x200)
            ++actor[0x92];
        break;
    case 4:
        fn_800E348C(actor, 3, 0, 0x10, 0);
        ++actor[0x92];
        /* fall through */
    case 5:
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000) {
            fn_800E36CC(actor);
            fn_800E9668(actor, (float *)(actor + 0x268));
            fn_800E36CC(actor);
            fn_800E9668(actor, (float *)(actor + 0x268));
        }
        if (fn_800E36CC(actor)) {
            if (*(void **)(actor + 0x250)) {
                *(unsigned int *)(actor + 0x8c) |= 0x40000;
                actor[0x794] = linked[0x794];
                *(float *)(actor + 0x70) = *(float *)(linked + 0x70);
                rotation = *(Vec91810 *)(linked + 0x6c);
                fn_800F89C4(matrix, &rotation);
                fn_801C8A50(matrix, (float *)(actor + 0x60), (float *)(actor + 0x60));
                fn_801C8C60((float *)(actor + 0x60), (float *)(linked + 0x60), (float *)(actor + 0x60));
                *(unsigned int *)(actor + 0x8c) |= 0x1000;
                *(float *)(actor + 0x25c) = *(float *)(linked + 0x60);
                *(float *)(actor + 0x260) = *(float *)(linked + 0x64);
                *(float *)(actor + 0x264) = *(float *)(linked + 0x68);
                fn_800EA618(actor + 0x250, 0, 0);
                *(float *)(actor + 0x2e0) = *(float *)(linked + 0x2e0);
                *(float *)(actor + 0x2d4) = *(float *)(linked + 0x2d4);
            }
            *(unsigned int *)(actor + 0x8c) &= ~0x00800000u;
            fn_80129D10(0, 0x13);
            fn_80129D10(0, 0x1f);
            fn_800FE8C0(actor, 1, 1);
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    }
    if (!linked || (*(unsigned int *)(linked + 0x90) & 0xffff0000u) != 0x011f0000u) {
        *(unsigned int *)(actor + 0x7a8) |= 1;
        *(unsigned int *)(actor + 0x8c) |= 0x9000;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        if (*(void **)(actor + 0x250)) {
            *(unsigned int *)(actor + 0x8c) |= 0x40000;
            actor[0x794] = linked[0x794];
            *(float *)(actor + 0x70) = *(float *)(linked + 0x70);
            rotation = *(Vec91810 *)(linked + 0x6c);
            fn_800F89C4(matrix, &rotation);
            fn_801C8A50(matrix, (float *)(actor + 0x60), (float *)(actor + 0x60));
            fn_801C8C60((float *)(actor + 0x60), (float *)(linked + 0x60), (float *)(actor + 0x60));
            *(unsigned int *)(actor + 0x8c) |= 0x1000;
            *(float *)(actor + 0x25c) = *(float *)(linked + 0x60);
            *(float *)(actor + 0x260) = *(float *)(linked + 0x64);
            *(float *)(actor + 0x264) = *(float *)(linked + 0x68);
            fn_800EA618(actor + 0x250, 0, 0);
            *(float *)(actor + 0x2e0) = *(float *)(linked + 0x2e0);
            *(float *)(actor + 0x2d4) = *(float *)(linked + 0x2d4);
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
            fn_800FE8C0(actor, 3, 1);
        else
            fn_800FE8C0(actor, 3, 0);
    }
}

extern void (*lbl_8021C12C[7])(void *actor);

void fn_80091C40(void *entity)
{
    Actor91098 *actor = entity;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float floor;
    float increment;

    if ((*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000) == 0) {
        actor->velocity -= step + step;
        if (actor->velocity < -22.0f) {
            actor->velocity = -22.0f;
        }
        actor->y += actor->velocity * step;
    }
    floor = actor->ground - (actor->extent - actor->origin);
    if (actor->y < floor) {
        actor->y = actor->floorY = floor;
        actor->velocity = actor->state = 0;
        actor->airborne = actor->speed = 0;
    }
    lbl_8021C12C[((unsigned char *)entity)[0x91]](entity);
    increment = step * 0.03f;
    *(float *)((unsigned char *)entity + 0x78) += increment;
    if (*(float *)((unsigned char *)entity + 0x78) > *(float *)((unsigned char *)entity + 0x7c4))
        *(float *)((unsigned char *)entity + 0x78) = *(float *)((unsigned char *)entity + 0x7c4);
    *(float *)((unsigned char *)entity + 0x7c) += increment;
    if (*(float *)((unsigned char *)entity + 0x7c) > *(float *)((unsigned char *)entity + 0x7c8))
        *(float *)((unsigned char *)entity + 0x7c) = *(float *)((unsigned char *)entity + 0x7c8);
    *(float *)((unsigned char *)entity + 0x80) += increment;
    if (*(float *)((unsigned char *)entity + 0x80) > *(float *)((unsigned char *)entity + 0x7cc))
        *(float *)((unsigned char *)entity + 0x80) = *(float *)((unsigned char *)entity + 0x7cc);
}

void fn_80091D80(unsigned char *actor)
{
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801FE0D4[], lbl_801FE0D8[], lbl_801FE0DC[], lbl_801FE0E0[];
    extern const float lbl_801FE0E4[], lbl_801FE0F0[], lbl_801FE0F4[], lbl_801FE0F8[], lbl_801FE0FC[];
    typedef struct { float x, y, z; } Vec91D80;
    float matrix[12];
    Vec91D80 rotation;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *linked;

    switch (actor[0x92]) {
    case 0:
        linked = *(unsigned char **)(actor + 0x250);
        if (linked) {
            *(unsigned int *)(actor + 0x7a8) |= 1;
            *(unsigned int *)(actor + 0x8c) |= 0x8000;
            *(unsigned int *)(actor + 0x8c) |= 0x40000;
            actor[0x794] = linked[0x794];
            *(float *)(actor + 0x70) = *(float *)(linked + 0x70);
            rotation = *(Vec91D80 *)(linked + 0x6c);
            fn_800F89C4(matrix, &rotation);
            fn_801C8A50(matrix, (float *)(actor + 0x60), (float *)(actor + 0x60));
            fn_801C8C60((float *)(actor + 0x60), (float *)(linked + 0x60), (float *)(actor + 0x60));
            *(unsigned int *)(actor + 0x8c) |= 0x1000;
            *(float *)(actor + 0x25c) = *(float *)(linked + 0x60);
            *(float *)(actor + 0x260) = *(float *)(linked + 0x64);
            *(float *)(actor + 0x264) = *(float *)(linked + 0x68);
            fn_800EA618(actor + 0x250, 0, 0);
            *(float *)(actor + 0x2e0) = *(float *)(linked + 0x2e0);
            *(float *)(actor + 0x2d4) = *(float *)(linked + 0x2d4);
        }
        if ((*(unsigned int *)(actor + 0x7a8) & 0x200) && !actor[0x7d0])
            fn_8009348C(actor);
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801FE0D4[0];
        else
            *(float *)(actor + 0x70) = lbl_801FE0D8[0];
        if (!(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000) && !actor[0x7d2]) {
            actor[0x7e7] = 2;
            *(float *)(actor + 0x7ec) = lbl_801FE0DC[0];
            *(float *)(actor + 0x7f0) = lbl_801FE0E0[0];
            *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        }
        actor[0x2c0] = 0;
        ++actor[0x92];
        /* fall through */
    case 1:
        if (*(float *)(actor + 0x7ec) > lbl_801FE0D8[0])
            *(float *)(actor + 0x7ec) += step * lbl_801FE0E4[0];
        else
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        if (!(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000) && !actor[0x7d2])
            fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) - (*(float *)(actor + 0x58c) - *(float *)(actor + 0x5a4)) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801FE0D8[0]) {
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            if (!actor[0x7d2] && !(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000)) {
                actor[0x93] = 0;
                ++actor[0x92];
            } else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    case 2:
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = lbl_801FE0F0[0] - (float)(actor[0x93] * 2);
        if (*(float *)(actor + 0x7ec) < 0.0f)
            *(float *)(actor + 0x7ec) = lbl_801FE0F4[0];
        *(float *)(actor + 0x7f0) = lbl_801FE0F8[0] - (float)(actor[0x93] * 2);
        if (*(float *)(actor + 0x7f0) < 0.0f)
            *(float *)(actor + 0x7f0) = lbl_801FE0F4[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= lbl_801FE0FC[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100;
        ++actor[0x92];
        /* fall through */
    case 3:
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) - (*(float *)(actor + 0x58c) - *(float *)(actor + 0x5a4)) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801FE0D8[0]) {
            if (++actor[0x93] <= 4)
                actor[0x92] = 2;
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_800921E0(unsigned char *actor)
{
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800EA618(void *, void *, int);
    extern const float lbl_801FE100[], lbl_801FE104[], lbl_801FE108[], lbl_801FE10C[];
    extern const float lbl_801FE118[], lbl_801FE11C[], lbl_801FE120[], lbl_801FE124[];
    typedef struct { float x, y, z; } Vec921E0;
    float matrix[12];
    Vec921E0 rotation;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *linked;

    switch (actor[0x92]) {
    case 0:
        linked = *(unsigned char **)(actor + 0x250);
        if (linked) {
            *(unsigned int *)(actor + 0x7a8) |= 1;
            *(unsigned int *)(actor + 0x8c) |= 0x8000;
            *(unsigned int *)(actor + 0x8c) |= 0x40000;
            actor[0x794] = linked[0x794];
            *(float *)(actor + 0x70) = *(float *)(linked + 0x70);
            rotation = *(Vec921E0 *)(linked + 0x6c);
            fn_800F89C4(matrix, &rotation);
            fn_801C8A50(matrix, (float *)(actor + 0x60), (float *)(actor + 0x60));
            fn_801C8C60((float *)(actor + 0x60), (float *)(linked + 0x60), (float *)(actor + 0x60));
            *(unsigned int *)(actor + 0x8c) |= 0x1000;
            *(float *)(actor + 0x25c) = *(float *)(linked + 0x60);
            *(float *)(actor + 0x260) = *(float *)(linked + 0x64);
            *(float *)(actor + 0x264) = *(float *)(linked + 0x68);
            fn_800EA618(actor + 0x250, 0, 0);
            *(float *)(actor + 0x2e0) = *(float *)(linked + 0x2e0);
            *(float *)(actor + 0x2d4) = *(float *)(linked + 0x2d4);
        }
        if ((*(unsigned int *)(actor + 0x7a8) & 0x200) && !actor[0x7d0])
            fn_8009348C(actor);
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801FE100[0];
        else
            *(float *)(actor + 0x70) = lbl_801FE104[0];
        actor[0x7e7] = 2;
        *(float *)(actor + 0x7ec) = lbl_801FE108[0];
        *(float *)(actor + 0x7f0) = lbl_801FE100[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        actor[0x2c0] = 0;
        ++actor[0x92];
        /* fall through */
    case 1:
        if (*(float *)(actor + 0x7ec) > lbl_801FE100[0])
            *(float *)(actor + 0x7ec) += step * lbl_801FE10C[0];
        else
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) - (*(float *)(actor + 0x58c) - *(float *)(actor + 0x5a4)) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801FE100[0]) {
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            actor[0x93] = 0;
            ++actor[0x92];
        }
        break;
    case 2:
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = lbl_801FE118[0] - (float)(actor[0x93] * 2);
        if (*(float *)(actor + 0x7ec) < 0.0f)
            *(float *)(actor + 0x7ec) = lbl_801FE11C[0];
        *(float *)(actor + 0x7f0) = lbl_801FE120[0] - (float)(actor[0x93] * 2);
        if (*(float *)(actor + 0x7f0) < 0.0f)
            *(float *)(actor + 0x7f0) = lbl_801FE11C[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= lbl_801FE124[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100;
        ++actor[0x92];
        /* fall through */
    case 3:
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) - (*(float *)(actor + 0x58c) - *(float *)(actor + 0x5a4)) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801FE100[0]) {
            ++actor[0x93];
            if (actor[0x93] <= 4)
                actor[0x92] = 2;
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_800925B0(unsigned char *actor)
{
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801FE128[], lbl_801FE12C[], lbl_801FE130[], lbl_801FE134[], lbl_801FE138[];
    typedef struct { float x, y, z; } Vec925B0;
    float matrix[12];
    Vec925B0 rotation;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *linked;

    switch (actor[0x92]) {
    case 0:
        linked = *(unsigned char **)(actor + 0x250);
        if (linked) {
            *(unsigned int *)(actor + 0x8c) |= 0x8000;
            *(unsigned int *)(actor + 0x7a8) |= 1;
            *(unsigned int *)(actor + 0x8c) |= 0x40000;
            actor[0x794] = linked[0x794];
            *(float *)(actor + 0x70) = *(float *)(linked + 0x70);
            rotation = *(Vec925B0 *)(linked + 0x6c);
            fn_800F89C4(matrix, &rotation);
            fn_801C8A50(matrix, (float *)(actor + 0x60), (float *)(actor + 0x60));
            fn_801C8C60((float *)(actor + 0x60), (float *)(linked + 0x60), (float *)(actor + 0x60));
            *(unsigned int *)(actor + 0x8c) |= 0x1000;
            *(float *)(actor + 0x25c) = *(float *)(linked + 0x60);
            *(float *)(actor + 0x260) = *(float *)(linked + 0x64);
            *(float *)(actor + 0x264) = *(float *)(linked + 0x68);
            fn_800EA618(actor + 0x250, 0, 0);
            *(float *)(actor + 0x2e0) = *(float *)(linked + 0x2e0);
            *(float *)(actor + 0x2d4) = *(float *)(linked + 0x2d4);
        }
        if ((*(unsigned int *)(actor + 0x7a8) & 0x200) && !actor[0x7d0])
            fn_8009348C(actor);
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801FE128[0];
        else
            *(float *)(actor + 0x70) = lbl_801FE12C[0];
        actor[0x7e7] = 2;
        *(float *)(actor + 0x7ec) = lbl_801FE130[0];
        *(float *)(actor + 0x7f0) = lbl_801FE134[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        actor[0x2c0] = 0;
        ++actor[0x92];
        /* fall through */
    case 1:
        if (*(float *)(actor + 0x7ec) > lbl_801FE12C[0])
            *(float *)(actor + 0x7ec) += step * lbl_801FE138[0];
        else
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) -
                (*(float *)(actor + 0x58c) - *(float *)(actor + 0x5a4)) &&
            !actor[0x7e7] && *(float *)(actor + 0x7ec) <= lbl_801FE12C[0]) {
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            actor[0x93] = 0;
            ++actor[0x92];
        }
        break;
    case 2:
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = 12.0f - actor[0x93] * 2;
        if (*(float *)(actor + 0x7ec) < 0.0f)
            *(float *)(actor + 0x7ec) = 1.0f;
        *(float *)(actor + 0x7f0) = 5.6f - actor[0x93] * 2;
        if (*(float *)(actor + 0x7f0) < 0.0f)
            *(float *)(actor + 0x7f0) = 1.0f;
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= 1.5707964f)
            *(unsigned int *)(actor + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100;
        ++actor[0x92];
        /* fall through */
    case 3:
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) -
                (*(float *)(actor + 0x58c) - *(float *)(actor + 0x5a4)) &&
            !actor[0x7e7] && *(float *)(actor + 0x7ec) <= lbl_801FE12C[0]) {
            if (++actor[0x93] <= 4)
                actor[0x92] = 2;
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_800929A8(unsigned char *actor)
{
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800EA618(void *, void *, int);
    extern const float lbl_801FE158[], lbl_801FE15C[], lbl_801FE160[], lbl_801FE164[], lbl_801FE168[];
    extern const float lbl_801FE178[], lbl_801FE17C[], lbl_801FE180[], lbl_801FE184[];
    extern void fn_800FE808(void *, float, float);
    typedef struct { float x, y, z; } Vec929A8;
    float matrix[12];
    Vec929A8 rotation;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *linked;

    switch (actor[0x92]) {
    case 0:
        linked = *(unsigned char **)(actor + 0x250);
        if (linked) {
            *(unsigned int *)(actor + 0x8c) |= 0x8000;
            *(unsigned int *)(actor + 0x7a8) |= 1;
            *(unsigned int *)(actor + 0x8c) |= 0x40000;
            actor[0x794] = linked[0x794];
            *(float *)(actor + 0x70) = *(float *)(linked + 0x70);
            rotation = *(Vec929A8 *)(linked + 0x6c);
            fn_800F89C4(matrix, &rotation);
            fn_801C8A50(matrix, (float *)(actor + 0x60), (float *)(actor + 0x60));
            fn_801C8C60((float *)(actor + 0x60), (float *)(linked + 0x60), (float *)(actor + 0x60));
            *(unsigned int *)(actor + 0x8c) |= 0x1000;
            *(float *)(actor + 0x25c) = *(float *)(linked + 0x60);
            *(float *)(actor + 0x260) = *(float *)(linked + 0x64);
            *(float *)(actor + 0x264) = *(float *)(linked + 0x68);
            fn_800EA618(actor + 0x250, 0, 0);
            *(float *)(actor + 0x2e0) = *(float *)(linked + 0x2e0);
            *(float *)(actor + 0x2d4) = *(float *)(linked + 0x2d4);
        }
        if ((*(unsigned int *)(actor + 0x7a8) & 0x200) && !actor[0x7d0])
            fn_8009348C(actor);
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801FE158[0];
        else
            *(float *)(actor + 0x70) = lbl_801FE15C[0];
        actor[0x7e7] = 2;
        *(float *)(actor + 0x7ec) = lbl_801FE160[0];
        *(float *)(actor + 0x7f0) = lbl_801FE164[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        actor[0x2c0] = 0;
        ++actor[0x92];
        /* fall through */
    case 1:
        if (*(float *)(actor + 0x7ec) > lbl_801FE15C[0])
            *(float *)(actor + 0x7ec) += step * lbl_801FE168[0];
        else
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) - (*(float *)(actor + 0x58c) - *(float *)(actor + 0x5a4)) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801FE15C[0]) {
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            actor[0x93] = 0;
            ++actor[0x92];
        }
        break;
    case 2:
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = lbl_801FE178[0] - (float)(actor[0x93] * 2);
        if (*(float *)(actor + 0x7ec) < 0.0f)
            *(float *)(actor + 0x7ec) = lbl_801FE17C[0];
        *(float *)(actor + 0x7f0) = lbl_801FE180[0] - (float)(actor[0x93] * 2);
        if (*(float *)(actor + 0x7f0) < 0.0f)
            *(float *)(actor + 0x7f0) = lbl_801FE17C[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= lbl_801FE184[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100;
        ++actor[0x92];
        /* fall through */
    case 3:
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) - (*(float *)(actor + 0x58c) - *(float *)(actor + 0x5a4)) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801FE15C[0]) {
            ++actor[0x93];
            if (actor[0x93] <= 4)
                actor[0x92] = 2;
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80092DA0(unsigned char *actor)
{
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800EA618(void *, void *, int);
    extern const float lbl_801FE188[], lbl_801FE18C[], lbl_801FE190[], lbl_801FE194[];
    typedef struct { float x, y, z; } Vec92DA0;
    float matrix[12];
    Vec92DA0 rotation;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *linked;

    switch (actor[0x92]) {
    case 0:
        linked = *(unsigned char **)(actor + 0x250);
        if (linked) {
            *(unsigned int *)(actor + 0x8c) |= 0x8000;
            *(unsigned int *)(actor + 0x7a8) |= 1;
            *(unsigned int *)(actor + 0x8c) |= 0x40000;
            actor[0x794] = linked[0x794];
            *(float *)(actor + 0x70) = *(float *)(linked + 0x70);
            rotation = *(Vec92DA0 *)(linked + 0x6c);
            fn_800F89C4(matrix, &rotation);
            fn_801C8A50(matrix, (float *)(actor + 0x60), (float *)(actor + 0x60));
            fn_801C8C60((float *)(actor + 0x60), (float *)(linked + 0x60), (float *)(actor + 0x60));
            *(unsigned int *)(actor + 0x8c) |= 0x1000;
            *(float *)(actor + 0x25c) = *(float *)(linked + 0x60);
            *(float *)(actor + 0x260) = *(float *)(linked + 0x64);
            *(float *)(actor + 0x264) = *(float *)(linked + 0x68);
            fn_800EA618(actor + 0x250, 0, 0);
            *(float *)(actor + 0x2e0) = *(float *)(linked + 0x2e0);
            *(float *)(actor + 0x2d4) = *(float *)(linked + 0x2d4);
        }
        if ((*(unsigned int *)(actor + 0x7a8) & 0x200) && !actor[0x7d0])
            fn_8009348C(actor);
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801FE188[0];
        else
            *(float *)(actor + 0x70) = lbl_801FE18C[0];
        actor[0x7e7] = 2;
        *(float *)(actor + 0x7ec) = lbl_801FE190[0];
        *(float *)(actor + 0x7f0) = lbl_801FE188[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        actor[0x2c0] = 0;
        ++actor[0x92];
        /* fall through */
    case 1:
        if (*(float *)(actor + 0x7ec) > lbl_801FE188[0])
            *(float *)(actor + 0x7ec) += step * lbl_801FE194[0];
        else
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) -
                (*(float *)(actor + 0x58c) - *(float *)(actor + 0x5a4)) &&
            !actor[0x7e7] && *(float *)(actor + 0x7ec) <= lbl_801FE188[0]) {
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            actor[0x93] = 0;
            ++actor[0x92];
        }
        break;
    case 2:
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = 12.0f - actor[0x93] * 2;
        if (*(float *)(actor + 0x7ec) < 0.0f)
            *(float *)(actor + 0x7ec) = 1.0f;
        *(float *)(actor + 0x7f0) = 5.6f - actor[0x93] * 2;
        if (*(float *)(actor + 0x7f0) < 0.0f)
            *(float *)(actor + 0x7f0) = 1.0f;
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        if (*(float *)(actor + 0x70) <= 1.5707964f)
            *(unsigned int *)(actor + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000100;
        ++actor[0x92];
        /* fall through */
    case 3:
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) -
                (*(float *)(actor + 0x58c) - *(float *)(actor + 0x5a4)) &&
            !actor[0x7e7] && *(float *)(actor + 0x7ec) <= lbl_801FE188[0]) {
            if (++actor[0x93] <= 4)
                actor[0x92] = 2;
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80093170(unsigned char *actor)
{
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_8019CAC0(void *);
    extern void *fn_800A1FE0(void *, void *);
    extern void *fn_800A2080(void *, void *);
    extern int fn_800A1DF8(void *, void *, int);
    extern int fn_80129D10(int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FE1E8[], lbl_801FE1EC[], lbl_801FE1F0[];
    typedef struct { unsigned int head[7]; float scale; unsigned int tail[6]; } Params93170;
    typedef struct { float x, y, z; } Vec93170;
    extern const Params93170 lbl_801FE1B0;
    Params93170 params = lbl_801FE1B0;
    float matrix[12];
    Vec93170 rotation;
    unsigned char *player = lbl_802C6280;
    unsigned char *linked = *(unsigned char **)(actor + 0x250);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    void *operation;

    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(unsigned int *)(actor + 0x8c) &= ~0x9004u;
        if (linked) {
            *(unsigned int *)(actor + 0x8c) |= 0x40000;
            actor[0x794] = linked[0x794];
            *(float *)(actor + 0x70) = *(float *)(linked + 0x70);
            rotation = *(Vec93170 *)(linked + 0x6c);
            fn_800F89C4(matrix, &rotation);
            fn_801C8A50(matrix, (float *)(actor + 0x60), (float *)(actor + 0x60));
            fn_801C8C60((float *)(actor + 0x60), (float *)(linked + 0x60), (float *)(actor + 0x60));
            *(unsigned int *)(actor + 0x8c) |= 0x1000;
            *(float *)(actor + 0x25c) = *(float *)(linked + 0x60);
            *(float *)(actor + 0x260) = *(float *)(linked + 0x64);
            *(float *)(actor + 0x264) = *(float *)(linked + 0x68);
            fn_800EA618(actor + 0x250, 0, 0);
            *(float *)(actor + 0x2e0) = *(float *)(linked + 0x2e0);
            *(float *)(actor + 0x2d4) = *(float *)(linked + 0x2d4);
            if (actor[0x95] == 3 && *(void **)(player + 0xfac) == actor)
                *(void **)(player + 0xfac) = 0;
        }
        if (*(void **)(actor + 0xfe0)) {
            fn_8019CAC0(*(void **)(actor + 0xfe0));
            *(void **)(actor + 0xfe0) = 0;
        }
        if (actor[0x91]) {
            operation = fn_800A1FE0(actor, 0);
            fn_80129D10(0, 0xb3);
        } else {
            operation = fn_800A2080(actor, 0);
            fn_80129D10(0, 0x70);
        }
        if (!operation)
            *(unsigned int *)(actor + 0x7a8) |= 0x80000000u;
        *(void **)(actor + 0xfe4) = operation;
        *(float *)(actor + 0x78) = *(float *)(actor + 0x7c4);
        *(float *)(actor + 0x7c) = *(float *)(actor + 0x7c8);
        *(float *)(actor + 0x80) = *(float *)(actor + 0x7cc);
        *(float *)(actor + 0xa4) = lbl_801FE1E8[0];
        actor[0x796] = 0;
        ++actor[0x92];
        break;
    case 1:
        if (actor[0x91]) {
            if (fn_800A1DF8(actor, *(void **)(actor + 0xfe4), 1)) {
                *(void **)(actor + 0xfe4) = 0;
                *(unsigned int *)(actor + 0x7a8) |= 0x80000000u;
            }
        } else {
            *(float *)(actor + 0xa4) += step;
            if (*(float *)(actor + 0xa4) < lbl_801FE1EC[0]) {
                if (!actor[0x796]) {
                    params.scale = lbl_801FE1F0[0];
                    fn_800FE970(player, actor, 0, 0, params.scale, 0x22800, 10);
                    if (actor[0x95] != 3)
                        fn_800DD9A0(actor, &params);
                }
            } else {
                *(unsigned int *)(actor + 0x7a8) |= 0x80000000u;
            }
        }
        break;
    }
}

void fn_80093480(void* actor) {
}

void fn_80093484(void *actor) {
}

void fn_80093488(void* actor) {
}

void fn_8009348C(void *actor) {
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *effect = fn_800C503C(
        0x104, 0, *(void **)((unsigned char *)actor + 0x84), 0);

    if (effect) {
        *(unsigned int *)(effect + 0xd0) |= 0x2000;
        *(float *)(effect + 0x44) = 40.0f;
        *(float *)(effect + 0x48) = -30.0f;
        if (((unsigned char *)actor)[0x95] == 2) {
            *(float *)(effect + 0x238) = 20.0f;
        } else {
            *(float *)(effect + 0x238) = 5.0f;
        }
        effect[0x10b] = 8;
        *(short *)(effect + 0xd4) = -1;
    }
    *(void **)((unsigned char *)actor + 0xfe0) = effect;
    ((unsigned char *)actor)[0x7d0] = 1;
}
