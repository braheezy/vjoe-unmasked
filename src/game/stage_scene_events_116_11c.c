#include "include_asm.h"

void fn_80193110(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F844(int);
    extern void *fn_800F49B4(int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800A1780(void *, void *, float);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern int fn_80129D10(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800E2A5C(int);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_801AF594(int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_801938AC(void *);
    extern void fn_80193C44(void *);
    extern void fn_80193E10(void *);
    extern void fn_80189B14(void);
    extern void fn_8018B500(int, int, int);
    extern void fn_8019CF9C(void *);
    typedef struct { float x, y, z; } Vector;
    extern const Vector lbl_8020D278;
    extern const float lbl_8020D284[];
    Vector position;
    Vector origin = lbl_8020D278;
    unsigned char *e = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned int *bits = (unsigned int *)(context + 0x4C2E0);
    unsigned char *actor;
    unsigned char *sub;
    unsigned char *effect;
    unsigned char *other;
    unsigned char *next_context;
    register unsigned char *setup_context asm("r11");
    register unsigned char *effect_context asm("r11");
    register unsigned char *actor_context asm("r11");
    register unsigned char *flags_context asm("r9");
    register unsigned char *reset_context asm("r11");
    register unsigned char *post_context asm("r11");
    int state = e[0x91];
    int i;
    float delta;
    float zero0;
    float actor_y;
    float zero2;
    register const float *zero asm("r25") = lbl_8020D284;

    switch (state) {
    case 0:
        if (*(int *)(context + 0x104) < 0) break;
        actor = fn_8009F844(0);
        if (!actor) break;
        actor_y = *(float *)(actor + 0x68);
        zero0 = lbl_8020D284[0];
        *(float *)(actor + 0x70) = 3.1415927410125732f;
        *(float *)(actor + 0x2EC) = 3.1415927410125732f;
        delta = actor_y - *(float *)(player + 0x68);
        if (delta < zero0) delta = -delta;
        if (delta < 180.0f && delta > 60.0f) {
            *(float *)(player + 0x18C) = 2400.0f;
            {
                register int one asm("r0") = 1;
                register int two asm("r9") = 2;
                actor[0x91] = two;
                actor[0x90] = one;
                actor[0x92] = one;
                actor[0x93] = one;
            }
            *(float *)(actor + 0x18C) = 2560.0f;
            fn_800E348C(actor, 12, 0, 16, 4);
            position.x = zero0;
            if (actor[0x93] & 1) position.y = 80.0f;
            else position.y = 30.0f;
            if (*(float *)(actor + 0x70) > 1.5707963705062866f) position.z = -95.0f;
            else position.z = 95.0f;
            fn_800A1780(actor, &position, 1.1f);
            setup_context = lbl_803381B0;
            *(unsigned int *)(setup_context + 0xA98) |= 0x200600;
            *(unsigned int *)(setup_context + 0xA70) |= 0x08000000;
            *(unsigned int *)(setup_context + 0xA80) |= 0x02800000;
            fn_8009FEC0(0, 3, 6);
            fn_8009FEC0(0xEA, 4, 6);
            fn_8009FEC0(0xEB, 4, 6);
            fn_80129D10(0, 0xAF);
            ++e[0x91];
        }
        break;
    case 1:
        if (*(short *)(e + 0x9E) == 10) {
            *(int *)(e + 0x198) = fn_800E28FC(0x04000000, 0, 255, 10, 0);
        }
        next_context = lbl_803381B0;
        *(unsigned int *)(next_context + 0xA80) |= 0x00800000;
        if ((*(short *)(e + 0x9E))++ > 20) {
            *(unsigned int *)(next_context + 0xA98) &= 0x7FDF79FF;
            *(unsigned int *)(next_context + 0xA80) |= 0x8000;
            actor = fn_8009F844(0);
            if (actor) {
                sub = *(unsigned char **)(actor + 0x774);
                *(unsigned int *)(sub + 0xD0) |= 0x1000;
            }
            sub = *(unsigned char **)(player + 0x774);
            *(unsigned int *)(sub + 0xD0) |= 0x1000;
            fn_800E348C(player, 0x37, 0, 1, 0);
            *(float *)(player + 0x188) = *(float *)(player + 0x2D4);
            *(float *)(player + 0x64) = *(float *)(player + 0x2D4);
            *(float *)(player + 0x1A0) = *(float *)(player + 0x2D4);
            fn_801938AC(e);
            if (*(short *)(e + 0x9E) > 30) {
                actor = fn_8009F844(0);
                if (!actor) break;
                effect = fn_800C5228(0x64, 0, (float *)&origin, 0x400);
                if (effect) {
                    effect_context = lbl_803381B0;
                    *(float *)(effect + 0x98) = 6.0f;
                    *(void **)(effect_context + 0x52488) = effect;
                }
                {
                    register unsigned int actor_flags asm("r9") = *(unsigned int *)(actor + 0x2C4);
                    actor_context = lbl_803381B0;
                    actor_flags |= 0x40000;
                    *(unsigned int *)(actor + 0x2C4) = actor_flags;
                    *(unsigned int *)(player + 0x2C4) |= 0x40000;
                    {
                        register unsigned char *first asm("r9") = *(unsigned char **)actor_context;
                        *(unsigned int *)(first + 0x2C4) |= 0x40000;
                    }
                }
                {
                    unsigned char *found = fn_800F49B4(0xEA);
                    if (found) *(unsigned int *)(found + 0x2C4) |= 0x40000;
                }
                {
                    unsigned char *found = fn_800F49B4(0xEB);
                    if (found) *(unsigned int *)(found + 0x2C4) |= 0x40000;
                }
                flags_context = lbl_803381B0;
                *(unsigned int *)(flags_context + 0xA98) |= 0x200;
                *(unsigned int *)(flags_context + 0xA98) |= 0x200000;
                fn_801AF594(0);
                *(short *)(actor + 0xFAC) = 800;
                fn_800E2A5C(*(int *)(e + 0x198));
                fn_800E28FC(0x14000000, 255, 0, 30, 0);
                fn_800FE8C0(player, 6, 0);
                if (player[0x10E4] == 0) fn_800E348C(player, 0x37, 0, 1, 0);
                else fn_800E348C(player, 0, 0, 1, 0);
                {
                    register float reset_zero asm("fr0") = 0.0f;
                    reset_context = lbl_803381B0;
                    *(unsigned int *)(reset_context + 0xA80) &= ~0x02000000U;
                    *(unsigned int *)(reset_context + 0xA80) &= ~0x00800000U;
                    *(short *)(e + 0x9E) = 0;
                    ++e[0x91];
                    *(float *)(player + 0x7EC) = reset_zero;
                }
                *(float *)(player + 0x188) = *(float *)(player + 0x2D4);
                post_context = lbl_803381B0;
                *(unsigned int *)(post_context + 0xA80) &= ~0x00800000U;
                i = 0;
                if (i < *(unsigned int *)(post_context + 0x44)) {
                    register unsigned char *loop_context asm("r10") = post_context;
                    do {
                        if ((bits[i >> 5] >> (i & 31)) & 1) {
                            other = *(unsigned char **)(loop_context + 0x10) + i * 0x388;
                            if (*(unsigned short *)(other + 0x222) != 0x64) *(unsigned int *)(other + 0x22C) |= 0x40000;
                        }
                        ++i;
                    } while (i < *(unsigned int *)(loop_context + 0x44));
                }
            }
        }
        break;
    case 2:
        *(unsigned int *)(context + 0xA98) &= ~0x8000U;
        if ((*(short *)(e + 0x9E))++ > 30) {
            actor = fn_8009F844(0);
            if (!actor) break;
            zero2 = *zero;
            delta = *(float *)(actor + 0x68) - *(float *)(player + 0x68);
            if (delta < zero2) delta = -delta;
            if (delta < 180.0f && delta > 60.0f) {
                *(unsigned int *)(actor + 0x2C4) |= 0x40000;
                *(float *)(actor + 0x104) = 0.5f;
                actor[0x91] = 2;
                actor[0x90] = 1;
                actor[0x92] = 1;
                actor[0x93] = 1;
                *(float *)(player + 0x104) = 1.0f;
                if (*(float *)(actor + 0x68) > *(float *)(player + 0x68)) *(float *)(player + 0x2EC) = zero2;
                else *(float *)(player + 0x2EC) = 3.1415927410125732f;
                fn_800FE8C0(player, 6, 0);
                if (player[0x10E4] == 0) fn_800E348C(player, 0x37, 0, 1, 10);
                else fn_800E348C(player, 0, 0, 1, 10);
                *(unsigned int *)(lbl_803381B0 + 0xA70) |= 0x08000000;
                ++e[0x91];
            }
        }
        break;
    case 3:
        *(unsigned int *)(context + 0xA98) &= ~0x8000U;
        if (player[0x10E4] == 0) fn_80189B14();
        fn_801938AC(e);
        fn_80193C44(e);
        fn_80193E10(e);
        for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
            if ((bits[i >> 5] >> (i & 31)) & 1) {
                other = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
                if (*(unsigned short *)(other + 0x222) != 0x64) *(unsigned int *)(other + 0x22C) |= 0x40000;
            }
        }
        break;
    case 4:
        *(unsigned int *)(context + 0xA80) &= ~0x20000000U;
        {
            register unsigned char *loop_context asm("r10");
            i = 0;
            if (i < *(unsigned int *)(context + 0x44)) {
                loop_context = context;
                do {
                    if ((bits[i >> 5] >> (i & 31)) & 1) {
                        other = *(unsigned char **)(loop_context + 0x10) + i * 0x388;
                        if (*(unsigned short *)(other + 0x222) != 0x64) *(unsigned int *)(other + 0x22C) &= ~0x40000U;
                    }
                    ++i;
                } while (i < *(unsigned int *)(loop_context + 0x44));
            }
        }
        *(unsigned int *)(lbl_803381B0 + 0xA88) |= 0x200000;
        fn_80129D10(0, 0x8E);
        *(unsigned int *)(lbl_803381B0 + 0x100) |= 0x10000000;
        fn_8018B500(0x117, 3, 1);
        fn_8019CF9C(e);
        break;
    }
}

void fn_801938AC(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F844(int);
    extern void *fn_8019D610(void *, int);
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern float fn_800E91BC(void *, void *);
    typedef struct { float x, y, z; } Vector;
    extern const Vector lbl_8020D278;
    extern const float lbl_8020D2C0[], lbl_8020D2C4[], lbl_8020D2C8[], lbl_8020D2CC[];
    Vector position;
    unsigned char *e = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *pool = *(unsigned char **)(context + 0x18);
    unsigned char *state = context + 0xDF20;
    Vector origin;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    unsigned char *setup_context;
    unsigned char *next_context;
    unsigned char *context2;
    unsigned char *context3;
    unsigned char *flags_context;
    float delta = lbl_8020D2C0[0];

    origin = lbl_8020D278;
    switch (e[0xCE]) {
    case 0:
        actor = fn_8009F844(0);
        if (actor) {
            setup_context = lbl_803381B0;
            *(unsigned int *)(setup_context + 0xA8C) |= 0x08000000;
            delta = *(float *)(player + 0x18C) - *(float *)(actor + 0x18C);
            *(unsigned int *)(setup_context + 0xA78) |= 0x08000000;
            *(float *)(setup_context + 0x1C00) = *(float *)(setup_context + 0x1BFC) = lbl_8020D2C4[0];
            actor = fn_8019D610(*(void **)(player + 0x84), 1);
            position = *(Vector *)(actor + 0xA0);
            fn_80003480();
            next_context = lbl_803381B0;
            *(Vector *)(next_context + 0x1AF4) = position;
            *(Vector *)(next_context + 0x1B00) = position;
            *(float *)(next_context + 0x1AFC) = position.z - delta * lbl_8020D2C8[0];
            *(float *)(next_context + 0x1B08) = position.z - delta * lbl_8020D2C8[0];
            *(float *)(next_context + 0x1B28) = lbl_8020D2CC[0];
            fn_800050EC(0, 0, 0);
            flags_context = lbl_803381B0;
            *(unsigned int *)(flags_context + 0xA98) |= 0x100;
            *(unsigned int *)state |= 1;
            *(Vector *)(state + 4) = origin;
            *(unsigned int *)(flags_context + 0xA80) |= 0x8000;
            ++e[0xCE];
        }
        break;
    case 1:
        *(short *)(e + 0x9C) = 200;
        ++e[0xCE];
        break;
    case 2:
        actor = fn_8019D610(*(void **)(player + 0x84), 1);
        position = *(Vector *)(actor + 0xA0);
        fn_80003480();
        context2 = lbl_803381B0;
        *(Vector *)(context2 + 0x1AF4) = position;
        *(Vector *)(context2 + 0x1B00) = position;
        *(float *)(context2 + 0x1AFC) = position.z - delta;
        *(float *)(context2 + 0x1B08) = position.z - delta;
        *(float *)(context2 + 0x1B28) = lbl_8020D2CC[0];
        if (e[0x91] > 2) {
            ++e[0xCE];
            fn_800050EC(0, 0, 1);
        }
        /* Fall through to update the timer and tracked actor position. */
    case 3:
        if (--*(short *)(e + 0x9C) < 0) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x20000000;
            *(short *)(e + 0x9C) = 0;
        }
        actor = fn_8009F844(0);
        if (actor) {
            delta = *(float *)(player + 0x18C) - *(float *)(actor + 0x18C);
            actor = fn_8019D610(*(void **)(player + 0x84), 1);
            position = *(Vector *)(actor + 0xA0);
            context3 = lbl_803381B0;
            *(Vector *)(context3 + 0x1AF4) = position;
            *(Vector *)(context3 + 0x1B00) = position;
            *(float *)(context3 + 0x1AFC) = position.z - delta * lbl_8020D2C8[0];
            *(float *)(context3 + 0x1B08) = position.z - delta * lbl_8020D2C8[0];
        }
        break;
    }
    *(float *)(pool + 0x18) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
}

void fn_80193C44(void *event)
{
    extern void *memset_like();
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020D2D0[], lbl_8020D2D4[], lbl_8020D2D8[];
    extern const float lbl_8020D2DC[], lbl_8020D2E0[], lbl_8020D2E4[];
    extern void fn_8019D768(float *, float *);
    extern void *fn_800C5228(int, int, float *, int);
    extern int fn_80129D10(int, int);
    typedef struct { float x, y, z; } Vector;
    Vector origin;
    Vector position;
    Vector projected;
    unsigned char *e = event;
    unsigned char *player;
    Vector *origin_pointer = &origin;
    Vector *position_pointer = &position;
    unsigned char *sub;
    unsigned char *effect;

    memset_like(origin_pointer, 0, 12);
    memset_like(position_pointer, 0, 12);
    player = lbl_802C6280;
    switch (e[0xCC]) {
    case 0:
        if (e[0x92] == 1 && --*(short *)(e + 0xA2) < 0) {
            position = *(Vector *)(player + 0x19C);
            position.y += lbl_8020D2D0[0];
            projected = position;
            fn_8019D768((float *)&projected, (float *)&position);
            effect = fn_800C5228(0x9A, 0x28, (float *)&position, 3);
            if (effect) {
                origin.y = position.y;
                position = *origin_pointer;
                position.x += lbl_8020D2D4[0];
                *(Vector *)(effect + 0x128) = position;
                sub = effect + 0x114;
                *(float *)(sub + 0x2C) = lbl_8020D2D8[0];
                *(float *)(effect + 0x98) = lbl_8020D2DC[0];
                *(float *)(sub + 0x1C) = lbl_8020D2E0[0];
                *(float *)(effect + 0x7C) = lbl_8020D2E4[0];
                *(unsigned int *)(effect + 0xD0) |= 0x4000;
                *(short *)(e + 0xA2) = 30;
                *(unsigned int *)(effect + 0x22C) |= 0x40000;
                fn_80129D10(0, 0xAC);
            }
        }
        break;
    case 1:
        ++e[0xCC];
        break;
    }
}

void fn_80193E10(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E940[], lbl_8024A540[];
    extern const float lbl_8020D2E8[], lbl_8020D2EC[], lbl_8020D2F0[], lbl_8020D2F4[];
    extern const float lbl_8020D2F8[], lbl_8020D2FC[], lbl_8020D300[], lbl_8020D304[], lbl_8020D308[];
    extern void *fn_8009F844(int);
    extern void fn_80194208(void *, float, float);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129D10(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800A1780(void *, void *, float);
    extern float fn_800E9358(void *, void *, float, float);
    typedef struct { float x, y, z; } Vector;
    Vector position;
    unsigned char *e = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned char *input = lbl_8026E940;
    unsigned char *actor;
    float distance = *(float *)(context + 0x52484);
    float delta;

    switch (e[0x92]) {
    case 0:
        actor = fn_8009F844(0);
        if (actor) {
            delta = *(float *)(actor + 0x18C) - *(float *)(player + 0x18C);
            if ((delta < lbl_8020D2E8[0] ? -delta : delta) > lbl_8020D2EC[0]) {
                fn_80194208(actor, distance, *(float *)(actor + 0x194));
            }
            if (actor[0x92] > 2 && fn_800FE6DC(actor, lbl_8024A540 + actor[0x93] * 8, actor[0x796])) {
                *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x00800000;
                ++e[0x92];
            }
        }
        break;
    case 1:
        if (*(unsigned int *)(input + 0x14) & 0x40004) {
            actor = fn_8009F844(0);
            if (actor) {
                *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x00800000U;
                fn_800FE8C0(actor, 6, 0);
                *(float *)(actor + 0x104) = lbl_8020D2F0[0];
                *(float *)(player + 0x104) = lbl_8020D2F4[0];
                fn_800E348C(actor, 0x36, 0, 0x10, 1);
                fn_800FE8C0(player, 1, 0);
                *(unsigned int *)(input + 0x18) = *(unsigned int *)(input + 0x14) = 0x40004;
                *(short *)(e + 0xA0) = 60;
                ++e[0x92];
                ++e[0xCC];
            }
        }
        break;
    case 2:
        *(unsigned int *)(context + 0xA80) &= ~0x02000000U;
        fn_800FE8C0(player, 6, 0);
        if (--*(short *)(e + 0xA0) < 0) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x00800000;
            *(short *)(e + 0xA0) = 60;
            ++e[0x92];
        }
        if (*(short *)(e + 0xA0) == 10 || *(short *)(e + 0xA0) == 14 ||
            *(short *)(e + 0xA0) == 6 || *(short *)(e + 0xA0) == 2) {
            if (*(short *)(e + 0xA0) == 10) {
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        break;
    case 3:
        if (--*(short *)(e + 0xA0) < 0) {
            actor = fn_8009F844(0);
            if (actor) {
                *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x00800000U;
                fn_800E348C(actor, 0x36, 0, 0, 5);
                fn_800FE8C0(actor, 6, 0);
                *(float *)(actor + 0x104) = lbl_8020D2F8[0];
                ++e[0x92];
            }
        }
        break;
    case 4:
        actor = fn_8009F844(0);
        if (actor && *(short *)(actor + 0xD4) >= *(short *)(actor + 0xD6) - 5) {
            ++e[0x91];
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x00800000;
        }
        break;
    }
    if (e[0x92] == 1 && --*(short *)(e + 0xA0) < 0) {
        actor = fn_8009F844(0);
        if (actor) {
            position.x = lbl_8020D2E8[0];
            position.y = lbl_8020D2FC[0];
            position.z = lbl_8020D300[0];
            fn_800A1780(actor, &position, lbl_8020D304[0]);
            *(short *)(e + 0xA0) = 140;
        }
    }
    actor = fn_8009F844(0);
    if (actor) {
        *(float *)(player + 0x194) += fn_800E9358(player + 0x60, actor + 0x60,
            *(float *)(player + 0x70), lbl_8020D308[0]);
    }
}

void fn_80194208(void *actor, float distance, float angle)
{
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    typedef struct { float x, y, z; } Vector;
    Vector input;
    Vector output;
    float matrix[12];
    Vector angles;
    unsigned char *bytes = actor;

    input.x = 0.0f;
    input.y = 0.0f;
    input.z = distance;
    output.x = 0.0f;
    output.y = angle;
    output.z = 0.0f;
    angles = output;
    fn_800F89C4(matrix, &angles);
    fn_801C8A50(matrix, (float *)&input, (float *)&output);
    *(float *)(bytes + 0x184) += output.x;
    *(float *)(bytes + 0x188) += output.y;
    *(float *)(bytes + 0x18C) += output.z;
}

void fn_801942C0(void* event)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_8024A560[])(void*);

    if (*(unsigned int*)(lbl_803381B0 + 0x104) & 0x40000000) {
        *(unsigned int*)((unsigned char*)event + 0x8C) = 0;
    } else {
        lbl_8024A560[((unsigned char*)event)[0x90]](event);
    }
}

void fn_80194314(void* event) {
    ((unsigned char*)event)[0x90] = 1;
}

void fn_80194320(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020D310[], lbl_8020D314[], lbl_8020D318[], lbl_8020D31C[];
    extern const float lbl_8020D320[], lbl_8020D324[], lbl_8020D328[], lbl_8020D32C[];
    extern const float lbl_8020D330[], lbl_8020D334[], lbl_8020D338[];
    extern void *fn_8009F844(int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800A1780(void *, void *, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80189B14(void);
    extern void fn_8019494C(void *);
    extern void fn_80194A78(void *);
    extern void fn_80194C1C(void *);
    extern void fn_80195060(void *);
    extern void fn_800F9D48(void *);
    extern void fn_8019CAC0(void *);
    extern void fn_8009FC30(int, unsigned int, int);
    extern void fn_800A1B68(unsigned char *);
    extern void *fn_800F49B4(int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800FD838(void *);
    extern int fn_80129D10(int, int);
    extern void fn_80189AD4(void);
    extern void fn_8009FC80(void);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    typedef struct { float x, y, z; } Vector;
    Vector position;
    unsigned char *e = event;
    register unsigned char *context asm("r10") = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(context + 0x52488);
    unsigned char *state = context + 0xDF20;
    const float *zero = lbl_8020D310;
    unsigned int *active = (unsigned int *)(context + 0x4C2E0);
    unsigned char *effect;
    unsigned char *found;
    unsigned char *next_context;
    register unsigned char *sub asm("r9");
    register unsigned char *primary_context asm("r11");
    unsigned char *flags_context;
    register unsigned char *handle_context asm("r9");
    register unsigned char *actor_sub asm("r10");
    int handle;
    int i;
    float delta;
    float z;
    float case1_zero;

    {
        int selector = e[0x91];
        /* Keep the entry pointer and selector setup live with the saved actor. */
        asm("" : "+r"(actor)
            : "r"(selector), "r"(context + 0x10000), "r"(player), "r"(e));
        switch (selector) {
        case 0:
            if (*(float *)(player + 0x188) == *(float *)(player + 0x2D4)) {
                actor = fn_8009F844(0);
                if (actor) {
                    z = *zero;
                    *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x800000U;
                    delta = *(float *)(actor + 0x68) - *(float *)(player + 0x68);
                    if (delta < z) delta = -delta;
                    if (delta < lbl_8020D314[0] && delta > lbl_8020D318[0]) {
                        actor[0x90] = 1;
                        actor[0x92] = 1;
                        actor[0x91] = 2;
                        actor[0x93] = 2;
                        ++e[0x91];
                        fn_800E348C(actor, 0xD, 0, 0x10, 15);
                        position.x = z;
                        if (actor[0x93] & 1) position.y = lbl_8020D31C[0];
                        else position.y = lbl_8020D320[0];
                        if (*(float *)(actor + 0x70) > lbl_8020D324[0]) position.z = lbl_8020D328[0];
                        else position.z = lbl_8020D32C[0];
                        fn_800A1780(actor, &position, lbl_8020D330[0]);
                    }
                }
            }
            break;
        case 1:
            actor = fn_8009F844(0);
            if (actor) {
                actor[0x93] = 2;
                case1_zero = lbl_8020D310[0];
                delta = *(float *)(actor + 0x68) - *(float *)(player + 0x68);
                if (delta < case1_zero) delta = -delta;
                if ((*(unsigned int *)(actor + 0x90) & 0xFFFF0000U) == 0x01020000 &&
                    actor[0x92] != 0 && delta < lbl_8020D314[0] && delta > lbl_8020D318[0]) {
                    *(unsigned int *)(actor + 0x2C4) |= 0x40000;
                    *(float *)(actor + 0x104) = lbl_8020D334[0];
                    *(float *)(player + 0x104) = lbl_8020D338[0];
                    fn_800FE8C0(player, 6, 0);
                    if (player[0x10E4] == 0) fn_800E348C(player, 0x37, 0, 1, 10);
                    else fn_800E348C(player, 0, 0, 1, 10);
                    *(unsigned int *)(lbl_803381B0 + 0xA70) |= 0x8000000;
                    ++e[0x91];
                } else {
                    --e[0x91];
                }
            }
            break;
        case 2:
            if (player[0x10E4] == 0) fn_80189B14();
            fn_8019494C(e);
            fn_80194A78(e);
            fn_80194C1C(e);
            for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
                if ((active[i >> 5] >> (i & 31)) & 1) {
                    effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
                    if (*(unsigned short *)(effect + 0x222) != 100) {
                        *(unsigned int *)(effect + 0x22C) |= 0x40000;
                    }
                }
            }
            break;
        case 3:
            fn_80195060(e);
            for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
                if ((active[i >> 5] >> (i & 31)) & 1) {
                    effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
                    if (*(unsigned short *)(effect + 0x222) != 100) {
                        *(unsigned int *)(effect + 0x22C) |= 0x40000;
                    }
                }
            }
            break;
        case 4:
            *(unsigned int *)(context + 0xA70) &= ~0x10U;
            *(unsigned int *)(context + 0xA98) = (*(unsigned int *)(context + 0xA98) | 0x8000) & 0xFFDBF8FF;
            fn_800FE8C0(player, 1, 0);
            fn_800F9D48(player);
            if (actor) fn_8019CAC0(actor);
            fn_8009FC30(0x1D, 6, 1);
            *(unsigned int *)state &= ~2U;
            actor = fn_8009F844(0);
            if (actor) {
                *(float *)(actor + 0x104) = lbl_8020D338[0];
                *(unsigned int *)(actor + 0x2C4) &= ~0x40000U;
                actor_sub = *(unsigned char **)(actor + 0x774);
                *(unsigned int *)(actor_sub + 0xD0) &= ~0x1000U;
                if (actor[0x90] != 6 && (*(unsigned int *)(actor + 0x90) & 0xFFFF0000U) != 0x01070000) {
                    fn_800FE8C0(actor, 1, 0);
                    fn_800A1B68(actor);
                }
            }
            *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
            primary_context = lbl_803381B0;
            sub = *(unsigned char **)primary_context;
            *(unsigned int *)(sub + 0x2C4) &= ~0x40000U;
            found = fn_800F49B4(0xEA);
            if (found) *(unsigned int *)(found + 0x2C4) &= ~0x40000U;
            found = fn_800F49B4(0xEB);
            if (found) *(unsigned int *)(found + 0x2C4) &= ~0x40000U;
            sub = *(unsigned char **)(player + 0x774);
            *(unsigned int *)(sub + 0xD0) &= ~0x1000U;
            handle = fn_800E28FC(0x14000000, 255, 0, 20, 0);
            handle_context = lbl_803381B0;
            *(short *)(e + 0x9C) = handle;
            *(unsigned int *)(handle_context + 0xA88) |= 0x200000;
            fn_800FD838(player);
            fn_80129D10(0, 0x84);
            flags_context = lbl_803381B0;
            *(unsigned int *)(flags_context + 0xA80) &= ~0x20000000U;
            *(unsigned int *)(flags_context + 0xA8C) &= ~0x08000000U;
            *(unsigned int *)(flags_context + 0x104) |= 0x40000000;
            ++e[0x91];
            if (player[0x10E4] == 0) fn_80189AD4();
            fn_8009FC80();
            next_context = lbl_803381B0;
            *(unsigned int *)(next_context + 0xA80) &= 0xFD3FFFFF;
            for (i = 0; i < *(unsigned int *)(next_context + 0x44); ++i) {
                if ((active[i >> 5] >> (i & 31)) & 1) {
                    effect = *(unsigned char **)(next_context + 0x10) + i * 0x388;
                    if (*(unsigned short *)(effect + 0x222) != 100) {
                        *(unsigned int *)(effect + 0x22C) &= ~0x40000U;
                    }
                }
            }
            fn_8018A744(e, 0);
            *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x08000000U;
            fn_8019CF9C(e);
            break;
        }
    }
}

void fn_8019494C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020D33C[];
    extern void *fn_8009F844(int);
    extern void fn_801AF594(int);
    extern void *fn_8019D610(void *, int);
    extern float fn_800E91BC(void *, void *);
    typedef struct { float x, y, z; } Vector;
    unsigned char *e = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *pool = *(unsigned char **)(context + 0x18);
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    unsigned char *next_context;
    Vector position;
    float delta;

    switch (e[0xCE]) {
    case 0:
        if (fn_8009F844(0)) {
            fn_801AF594(1);
            *(short *)(e + 0x9C) = 100;
            ++e[0xCE];
        }
        break;
    case 1:
        if (--*(short *)(e + 0x9C) < 0) {
            *(unsigned int *)(context + 0xA80) |= 0x20000000;
            actor = fn_8009F844(0);
            if (actor) {
                delta = *(float *)(player + 0x18C) - *(float *)(actor + 0x18C);
                position = *(Vector *)((unsigned char *)fn_8019D610(*(void **)(player + 0x84), 1) + 0xA0);
                delta *= lbl_8020D33C[0];
                next_context = lbl_803381B0;
                *(float *)(next_context + 0x1AFC) = position.z - delta;
                *(float *)(next_context + 0x1B08) = position.z - delta;
            }
        }
        break;
    }
    *(float *)(pool + 0x18) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
}

void fn_80194A78(void *event)
{
    extern void *memset_like();
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020D340[], lbl_8020D344[], lbl_8020D348[];
    extern const float lbl_8020D34C[], lbl_8020D350[];
    extern void fn_8019D768(float *, float *);
    extern void *fn_800C5228(int, int, float *, int);
    extern int fn_80129D10(int, int);
    typedef struct { float x, y, z; } Vector;
    typedef struct {
        unsigned char pad[0x98];
        float value98;
    } EffectFields;
    typedef struct {
        unsigned char pad[0x1C];
        float value1C;
        unsigned char pad20[0xC];
        float value2C;
    } EffectSub;
    Vector origin;
    Vector position;
    Vector projected;
    unsigned char *e = event;
    Vector *origin_pointer = &origin;
    Vector *position_pointer = &position;
    unsigned char *player;
    unsigned char *effect;
    unsigned char *sub;

    memset_like(origin_pointer, 0, 12);
    memset_like(position_pointer, 0, 12);
    player = lbl_802C6280;
    if (e[0xCC] == 0 && e[0x92] == 1 && --*(short *)(e + 0xA2) < 0) {
        position = *(Vector *)(player + 0x19C);
        position.y += lbl_8020D340[0];
        projected = position;
        fn_8019D768((float *)&projected, (float *)&position);
        effect = fn_800C5228(0x9A, 0x28, (float *)&position, 3);
        if (effect) {
            origin.y = position.y;
            position = origin;
            position.x += lbl_8020D344[0];
            *(Vector *)(effect + 0x128) = position;
            sub = effect + 0x114;
            ((EffectSub *)sub)->value2C = lbl_8020D348[0];
            ((EffectFields *)effect)->value98 = lbl_8020D34C[0];
            ((EffectSub *)sub)->value1C = lbl_8020D350[0];
            *(unsigned int *)(effect + 0xD0) |= 0x4000;
            *(short *)(e + 0xA2) = 30;
            *(unsigned int *)(effect + 0x22C) |= 0x40000;
            fn_80129D10(0, 0xAC);
        }
    }
}

void fn_80194C1C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E940[], lbl_8024A580[];
    extern const float lbl_8020D354[], lbl_8020D358[], lbl_8020D35C[], lbl_8020D360[];
    extern const float lbl_8020D364[], lbl_8020D368[], lbl_8020D36C[], lbl_8020D370[];
    extern const float lbl_8020D374[], lbl_8020D378[];
    extern void *fn_8009F844(int);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129D10(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800A1780(void *, void *, float);
    typedef struct { float x, y, z; } Vector;
    Vector position;
    unsigned char *e = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned char *input = lbl_8026E940;
    unsigned char *actor;
    unsigned char *setup_context;
    float distance = *(float *)(context + 0x52484);
    float height;

    switch (e[0x92]) {
    case 0:
        actor = fn_8009F844(0);
        if (actor && actor[0x92] > 2 && fn_800FE6DC(actor, lbl_8024A580 + actor[0x93] * 8, actor[0x796])) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x00800000;
            ++e[0x92];
        }
        break;
    case 1:
        if (*(unsigned int *)(input + 0x14) & 0x80008) {
            actor = fn_8009F844(0);
            if (actor) {
                *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x00800000U;
                fn_800FE8C0(actor, 6, 0);
                *(float *)(actor + 0x104) = lbl_8020D354[0];
                *(float *)(player + 0x104) = lbl_8020D358[0];
                fn_800E348C(player, 7, 0, 0x10, 10);
                *(short *)(e + 0xA0) = 60;
                ++e[0x92];
                ++e[0xCC];
            }
        }
        break;
    case 2:
        *(float *)(player + 0x7EC) += distance * lbl_8020D35C[0];
        height = *(float *)(player + 0x2D4) + lbl_8020D360[0];
        if (*(float *)(player + 0x188) > height) {
            *(float *)(player + 0x188) = height;
        }
        if (*(short *)(e + 0xA0) == 15) {
            fn_800E348C(player, 8, 0, 0, 10);
        }
        *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x02000000U;
        fn_800FE8C0(player, 6, 0);
        if (--*(short *)(e + 0xA0) < 0) {
            fn_800E348C(player, 9, 0, 0, 10);
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02800000;
            *(short *)(e + 0xA0) = 100;
            ++e[0x92];
        }
        if (*(short *)(e + 0xA0) == 10 || *(short *)(e + 0xA0) == 14 ||
            *(short *)(e + 0xA0) == 6 || *(short *)(e + 0xA0) == 2) {
            if (*(short *)(e + 0xA0) == 10) {
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        break;
    case 3:
        if (--*(short *)(e + 0xA0) < 0) {
            if (!player[0x10E4]) {
                fn_800E348C(player, 0x37, 0, 1, 10);
            } else {
                fn_800E348C(player, 0, 0, 1, 10);
            }
            ++e[0x92];
        }
        break;
    case 4:
        actor = fn_8009F844(0);
        if (actor) {
            setup_context = lbl_803381B0;
            *(unsigned int *)(setup_context + 0xA80) &= ~0x00800000U;
            *(unsigned int *)(setup_context + 0xA80) &= ~0x02000000U;
            *(float *)(actor + 0x104) = lbl_8020D364[0];
            fn_800E348C(actor, 0x39, 0, 0, 10);
            ++e[0x92];
        }
        /* Fall through. */
    case 5:
        actor = fn_8009F844(0);
        if (actor && *(short *)(actor + 0xD4) >= *(short *)(actor + 0xD6) - 1) {
            ++e[0x92];
        }
        break;
    case 6:
        actor = fn_8009F844(0);
        if (actor) {
            *(float *)(actor + 0x7DC) = lbl_8020D368[0];
            fn_800FE8C0(actor, 1, 0);
            fn_800FE8D8(e, e[0x90], ++e[0x91], 0, 0);
        }
        break;
    }
    if (e[0x92] == 1 && --*(short *)(e + 0xA0) < 0) {
        actor = fn_8009F844(0);
        if (actor) {
            position.x = lbl_8020D36C[0];
            position.y = lbl_8020D370[0];
            position.z = lbl_8020D374[0];
            fn_800A1780(actor, &position, lbl_8020D378[0]);
            *(short *)(e + 0xA0) = 140;
        }
    }
}

void fn_80195060(void *event)
{
    typedef struct { float x, y, z; } Vector;
    extern const Vector lbl_8020D37C, lbl_8020D388;
    extern const float lbl_8020D394[], lbl_8020D398[], lbl_8020D39C[];
    extern const float lbl_8020D3A0[], lbl_8020D3A4[], lbl_8020D3A8[], lbl_8020D3AC[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E940[];
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern void fn_80003FEC(void);
    extern void *fn_8009F844(int);
    extern void fn_800A26D0(void *);
    extern void fn_800A1B68(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_801AF594(int);
    extern void fn_800D7704(void *, void *, int, int);
    extern void fn_800D79D8(void);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    Vector origin = lbl_8020D37C;
    Vector position = lbl_8020D388;
    Vector first;
    Vector second;
    unsigned char *e = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *input = lbl_8026E940;
    unsigned char *actor;
    unsigned char *context;
    unsigned char *sub;

    switch (e[0x92]) {
    case 0:
        *(unsigned int *)(lbl_803381B0 + 0xA88) |= 0x00200000;
        fn_80003480();
        context = lbl_803381B0;
        *(float *)(context + 0x1AF8) = lbl_8020D394[0];
        *(float *)(context + 0x1B04) = lbl_8020D394[0];
        fn_800050EC(0, 2, 1);
        fn_80003FEC();
        fn_80003FEC();
        *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x10000000;
        actor = fn_8009F844(0);
        if (actor) {
            *(float *)(actor + 0x104) = lbl_8020D398[0];
            *(float *)(actor + 0x7DC) = lbl_8020D39C[0];
            *(unsigned int *)(actor + 0x7A8) &= ~0x100U;
            *(unsigned int *)(actor + 0x178) |= 0x10000;
            fn_800A26D0(actor);
            fn_800A1B68(actor);
            *(unsigned int *)(actor + 0x7A8) &= ~0x100U;
            *(void **)(e + 0xD8) = actor;
            *(unsigned int *)(actor + 0x7A8) &= ~0x10U;
            fn_800FE8C0(actor, 1, 7);
        }
        fn_800FE8C0(player, 1, 0);
        *(float *)(player + 0x104) = lbl_8020D398[0];
        fn_801AF594(6);
        *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x20000000U;
        first = position;
        second = origin;
        fn_800D7704(&first, &second, 0, 0);
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xA98) &= ~0x100U;
        *(unsigned int *)(context + 0xA70) |= 0x110;
        *(short *)(e + 0x9E) = 0;
        ++e[0x92];
        break;
    case 1:
        actor = fn_8009F844(0);
        if (!actor) {
            actor = fn_8009F3C4(-1, 0x6B707, 0, 0, lbl_8020D3A0[0], 255,
                lbl_8020D3A4[0], lbl_8020D3A8[0], lbl_8020D3AC[0], 0x100111, 255, 0);
            *(void **)(e + 0xD8) = actor;
            if (actor) {
                *(unsigned int *)(actor + 0x2C4) |= 0x40000;
                *(unsigned int *)(actor + 0x178) |= 0x10000;
                sub = *(unsigned char **)(actor + 0x774);
                *(unsigned int *)(sub + 0xD0) |= 0x1000;
            }
        } else {
            *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xD0) |= 0x1000;
        }
        *(unsigned int *)(player + 0x7A8) &= ~0x10U;
        if (++*(short *)(e + 0x9E) > 59) {
            if (*(unsigned int *)(input + 0x18) & 0x10) {
                ++e[0x92];
            }
            *(short *)(e + 0x9E) = 60;
        }
        break;
    case 2:
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xA80) &= ~0x10000000U;
        *(unsigned int *)(context + 0xA70) &= ~0x100U;
        *(unsigned int *)(context + 0xA80) |= 0x02800000;
        fn_800D79D8();
        ++e[0x91];
        break;
    }
}

void fn_801953A4(void* event)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_8024A5A0[])(void*);

    if (*(unsigned int*)(lbl_803381B0 + 0x104) & 0x20000000) {
        *(unsigned int*)((unsigned char*)event + 0x8C) = 0;
    } else {
        lbl_8024A5A0[((unsigned char*)event)[0x90]](event);
    }
}

void fn_801953F8(void* event) {
    ((unsigned char*)event)[0x90] = 1;
}

void fn_80195404(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020D3B0[], lbl_8020D3B4[], lbl_8020D3C0[], lbl_8020D3C4[];
    extern void *fn_8009F844(int);
    extern void fn_801AF594(int);
    extern void fn_801AF590(void);
    extern void fn_80189B14(void);
    extern void fn_80189AD4(void);
    extern void fn_801956FC(void *);
    extern void fn_80195844(void *);
    extern void fn_80195848(void *);
    extern void fn_80195A98(void *);
    unsigned char *e = event;
    register unsigned char *context asm("r10") = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned char *state = context + 0xDF20;
    unsigned int *bits = (unsigned int *)(context + 0x4C2E0);
    unsigned char *actor = 0;
    unsigned char *entry;
    unsigned char *restore_context;
    int i;

    switch (e[0x91]) {
    case 0:
        actor = fn_8009F844(0);
        if (actor) {
            *(float *)(actor + 0x104) = lbl_8020D3B0[0];
        }
        *(float *)(player + 0x104) = lbl_8020D3B4[0];
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xA80) &= ~0x00800000U;
        *(float *)(e + 0xA4) = context[0xEC];
        *(float *)(e + 0xA8) = context[0xED];
        fn_801AF594(1);
        fn_801AF590();
        ++e[0x91];
        break;
    case 1:
        if (!player[0x10E4]) {
            fn_80189B14();
        }
        fn_801956FC(e);
        fn_80195844(e);
        fn_80195848(e);
        fn_80195A98(e);
        for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
            if ((bits[i >> 5] >> (i & 31)) & 1) {
                entry = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
                if ((*(unsigned short *)(entry + 0x222) != 0x122 &&
                     *(unsigned short *)(entry + 0x222) != 0x11F &&
                     *(unsigned short *)(entry + 0x222) != 0x63) ||
                     !(*(float *)(entry + 0x98) >= lbl_8020D3C0[0])) {
                    *(unsigned int *)(entry + 0x22C) |= 0x40000;
                }
            }
        }
        break;
    case 2:
        for (i = 0; i < *(unsigned int *)(context + 0x44); ++i) {
            if ((bits[i >> 5] >> (i & 31)) & 1) {
                entry = *(unsigned char **)(context + 0x10) + i * 0x388;
                if ((*(unsigned short *)(entry + 0x222) != 0x122 &&
                     *(unsigned short *)(entry + 0x222) != 0x11F &&
                     *(unsigned short *)(entry + 0x222) != 0x63) ||
                     !(*(float *)(entry + 0x98) >= lbl_8020D3C0[0])) {
                    *(unsigned int *)(entry + 0x22C) &= ~0x40000U;
                }
            }
        }
        ++e[0x91];
        *(unsigned int *)state &= ~1U;
        if (!player[0x10E4]) {
            fn_80189AD4();
        }
        restore_context = lbl_803381B0;
        *(unsigned int *)(*(unsigned char **)(restore_context + 0x20) + 0x16E4) = 3;
        restore_context[0xEC] = (int)*(float *)(e + 0xA4);
        lbl_803381B0[0xED] = (int)*(float *)(e + 0xA8);
        *(unsigned int *)(lbl_803381B0 + 0x104) |= 0x20000000;
        break;
    case 3:
        *(unsigned int *)(e + 0x8C) = 0;
        break;
    }
    *(float *)(player + 0x194) = lbl_8020D3C4[0];
    *(float *)(player + 0x2EC) = lbl_8020D3C4[0];
}

void fn_801956FC(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020D3C8[];
    extern const float lbl_8020D3CC[];
    extern void *fn_8009F844(int);
    extern void *fn_8019D610(void *, int);
    extern void fn_800050EC(int, int, int);
    extern float fn_800E91BC(void *, void *);
    typedef struct { float x, y, z; } Vector;
    unsigned char *e = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *pool = *(unsigned char **)(context + 0x18);
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    unsigned char *setup_context;
    unsigned char *next_context;
    Vector position;
    float delta;

    if (e[0xCE] == 0) {
        actor = fn_8009F844(0);
        if (actor) {
            setup_context = lbl_803381B0;
            delta = *(float *)(player + 0x18C) - *(float *)(actor + 0x18C);
            *(unsigned int *)(setup_context + 0xA78) |= 0x08000000;
            *(float *)(setup_context + 0x1C00) = *(float *)(setup_context + 0x1BFC) = lbl_8020D3C8[0];
            position = *(Vector *)((unsigned char *)fn_8019D610(*(void **)(player + 0x84), 1) + 0xA0);
            delta *= lbl_8020D3CC[0];
            next_context = lbl_803381B0;
            *(Vector *)(next_context + 0x1AF4) = position;
            *(Vector *)(next_context + 0x1B00) = position;
            *(float *)(next_context + 0x1AFC) = position.z - delta;
            *(float *)(next_context + 0x1B08) = position.z - delta;
            fn_800050EC(0, 0, 1);
            if (e[0xCD] > 1) {
                ++e[0xCE];
            }
        }
    }
    *(float *)(pool + 0x18) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
}

void fn_80195844(void* event) {
}

void fn_80195848(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020D3D0[], lbl_8020D3D4[], lbl_8020D3D8[], lbl_8020D3DC[];
    extern void *fn_8009F844(int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800A1B68(unsigned char *);
    typedef struct { float x, y, z; } Vector;
    Vector origin;
    Vector position;
    unsigned char *e = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    unsigned char *context;

    switch (e[0x92]) {
    case 0:
        fn_800FE8C0(player, 1, 0);
        *(short *)(e + 0xA0) = 80;
        ++e[0x92];
        break;
    case 1:
        actor = fn_8009F844(0);
        if (actor && --*(short *)(e + 0xA0) < 0) {
            fn_800E348C(actor, 0x2B, 0, 1, 10);
            ++e[0x92];
            origin.x = 0.0f;
            origin.y = 30.0f;
            origin.z = 0.0f;
            position.x = 30.0f;
            position.y = 0.0f;
            position.z = 60.0f;
            fn_8009F844(0);
        }
        break;
    case 2:
        if (e[0xCD] == 255) {
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
            fn_800A1B68(0);
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02800000;
            *(short *)(e + 0xA0) = 120;
            ++e[0x92];
        }
        break;
    case 3:
        if (*(short *)(e + 0xA0) == 116 || *(short *)(e + 0xA0) == 112 || *(short *)(e + 0xA0) == 108) {
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        if (--*(short *)(e + 0xA0) < 0) {
            context = lbl_803381B0;
            *(unsigned int *)(context + 0xA80) &= ~0x00800000;
            *(unsigned int *)(context + 0xA80) &= ~0x02000000;
            actor = fn_8009F844(0);
            if (actor) {
                *(float *)(actor + 0x104) = lbl_8020D3DC[0];
            }
            *(float *)(player + 0x104) = lbl_8020D3DC[0];
            *(short *)(e + 0xA0) = 120;
            fn_800FE8C0(player, 6, 0);
            fn_800E348C(player, 0x37, 0, 1, 15);
            ++e[0x92];
        }
        break;
    case 4:
        if (*(short *)(e + 0xA0) == 30) {
            *(unsigned int *)(lbl_803381B0 + 0xA88) |= 0x00200000;
        }
        if (--*(short *)(e + 0xA0) < 0) {
            ++e[0x91];
        }
        break;
    }
}

void fn_80195A98(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E940[];
    extern const float lbl_8020D408[];
    extern void *fn_8009F844(int);
    extern int fn_8019D630(void);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    typedef struct { int values[5]; } Table;
    extern const Table lbl_8020D3E0, lbl_8020D3F4;
    Table masks = lbl_8020D3E0;
    Table actions = lbl_8020D3F4;
    unsigned char *e = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *input = lbl_8026E940;
    unsigned char *actor;

    actor = fn_8009F844(0);
    if (actor) {
        *(unsigned short *)(actor + 0xFAC) = 400;
        *(unsigned short *)(actor + 0xFAC) += (fn_8019D630() & 1) * 200;
    }
    switch (e[0xCD]) {
    case 0:
        lbl_803381B0[0xEC] = 255;
        lbl_803381B0[0xED] = 255;
        *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x1000;
        actor = fn_8009F844(0);
        if (actor) {
            fn_800FE8C0(actor, 6, 0);
        }
        *(unsigned int *)(input + 0x14) = 0;
        *(unsigned int *)(input + 0x10) = 0;
        *(unsigned int *)(input + 0x1C) = 0;
        *(unsigned int *)(input + 0x20) = 0;
        *(unsigned int *)(input + 0x18) &= masks.values[*(short *)(e + 0xA2)];
        if (*(unsigned int *)(input + 0x18) & masks.values[*(short *)(e + 0xA2)]) {
            ++e[0xCD];
        }
        break;
    case 1:
        *(unsigned int *)(input + 0x18) = 0;
        *(unsigned int *)(input + 0x14) = 0;
        *(unsigned int *)(input + 0x10) = 0;
        *(unsigned int *)(input + 0x1C) = 0;
        *(unsigned int *)(input + 0x20) = 0;
        if (*(unsigned short *)(player + 0x108) == actions.values[*(short *)(e + 0xA2)]) {
            if (player[0x796]) {
                e[0xCD] = 0;
                if (++*(short *)(e + 0xA2) > 4) {
                    e[0xCD] = 255;
                    *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x1000;
                }
            }
        } else {
            fn_800E348C(player, 0x37, 0, 1, 10);
            e[0xCD] = 0;
            *(float *)(e + 0xA4) = lbl_8020D408[0];
        }
        break;
    }
}

void fn_80195CAC(void* event)
{
    extern void (*lbl_8024A5A8[])(void*);
    lbl_8024A5A8[((unsigned char*)event)[0x90]](event);
}

void fn_80195CE4(void* event)
{
    extern unsigned char* lbl_803381B0;
    unsigned char* context = lbl_803381B0;
    *(unsigned int*)(context + 0xDF30) = 0xB0;
    *(unsigned int*)(context + 0xDF20) |= 2;
    ((unsigned char*)event)[0x90] = 1;
}

void fn_80195D0C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E940[];
    extern const float lbl_8020D410[], lbl_8020D414[], lbl_8020D418[], lbl_8020D41C[], lbl_8020D420[];
    extern void *fn_8009F8A4(int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80197504(void);
    extern void fn_8019610C(void *);
    extern void fn_8009FC80(void);
    extern void fn_8019CF9C(void *);
    typedef struct {
        unsigned char padding[0x22C];
        unsigned int flags;
    } EffectFlags;
    unsigned char *e = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned char *state = context + 0xDF20;
    unsigned char *input = lbl_8026E940;
    unsigned int *active = (unsigned int *)(context + 0x4C2E0);
    unsigned char *actor = 0;
    unsigned char *effect;
    int i;
    float distance;

    switch (e[0x91]) {
    case 0:
        if (*(float *)(player + 0x188) == *(float *)(player + 0x2D4)) {
            actor = fn_8009F8A4(0, 2);
            if (actor) {
                *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xD0) |= 0x1000;
                *(unsigned int *)(*(unsigned char **)(player + 0x774) + 0xD0) |= 0x1000;
                *(short *)(e + 0x1A6) = *(short *)(actor + 0x98);
                distance = *(float *)(actor + 0x18C) - *(float *)(player + 0x18C);
                if (distance < lbl_8020D410[0]) distance = -distance;
                *(float *)(actor + 0x2EC) = *(float *)(actor + 0x194) = lbl_8020D414[0];
                input[4] = 0;
                fn_80197504();
                if (distance < lbl_8020D418[0] && distance > lbl_8020D41C[0]) {
                    ++e[0x91];
                }
            }
        }
        break;
    case 1:
        *(unsigned int *)(context + 0xA70) |= 0x08000000;
        fn_800FE8C0(player, 6, 0);
        fn_8009FEC0(0, 3, 6);
        fn_8009FEC0(0x38, 3, 6);
        input[4] = 0;
        fn_80197504();
        if (player[0x10E4] == 0) {
            fn_800E348C(player, 0x37, 0, 1, 10);
        } else {
            fn_800E348C(player, 0, 0, 1, 10);
        }
        ++e[0x91];
        break;
    case 2:
        fn_8019610C(e);
        if (e[0xCE] <= 11) {
            actor = fn_8009F8A4(0, 2);
            if (actor) {
                *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xD0) |= 0x1000;
            }
            for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
                if ((active[i >> 5] >> (i & 31)) & 1) {
                    effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
                    if ((*(unsigned short *)(effect + 0x222) == 0x122 ||
                         *(unsigned short *)(effect + 0x222) == 0x11F ||
                         *(unsigned short *)(effect + 0x222) == 0x63 ||
                         *(unsigned short *)(effect + 0x222) == 0xE) &&
                        *(float *)(effect + 0x98) >= lbl_8020D420[0]) continue;
                    *(unsigned int *)(effect + 0x22C) |= 0x40000;
                }
            }
        } else {
            for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
                if ((active[i >> 5] >> (i & 31)) & 1) {
                    effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
                    if ((*(unsigned short *)(effect + 0x222) == 0x122 ||
                         *(unsigned short *)(effect + 0x222) == 0x11F ||
                         *(unsigned short *)(effect + 0x222) == 0x63 ||
                         *(unsigned short *)(effect + 0x222) == 0xE) &&
                        *(float *)(effect + 0x98) >= lbl_8020D420[0]) continue;
                    *(unsigned int *)(effect + 0x22C) &= ~0x40000U;
                }
            }
        }
        break;
    case 3:
        *(unsigned int *)(context + 0xA8C) &= ~0x08000000U;
        *(unsigned int *)(context + 0xA8C) &= ~0x40000U;
        state[0xD0] = e[0xA3];
        for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
                if ((*(unsigned short *)(effect + 0x222) == 0x122 ||
                     *(unsigned short *)(effect + 0x222) == 0x11F ||
                     *(unsigned short *)(effect + 0x222) == 0x63 ||
                     *(unsigned short *)(effect + 0x222) == 0xE) &&
                    *(float *)(effect + 0x98) >= lbl_8020D420[0]) continue;
                ((EffectFlags *)effect)->flags &= ~0x40000U;
            }
        }
        fn_8009FC80();
        fn_8019CF9C(e);
        break;
    }
}

void fn_8019610C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E940[];
    typedef struct { float x, y, z; } Vector;
    typedef struct { unsigned char bytes[32]; } ActionTable;
    extern const Vector lbl_8020D424[];
    extern const ActionTable lbl_8020D430[];
    extern const float lbl_8020D450[], lbl_8020D454[], lbl_8020D458[], lbl_8020D45C[];
    extern const float lbl_8020D460[], lbl_8020D464[], lbl_8020D468[], lbl_8020D46C[];
    extern void fn_80197504(void);
    extern void *fn_8019D610(void *, int);
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_801AF594(int);
    extern int fn_80129D10(int, int);
    extern int fn_800E2A20(int);
    extern void fn_800E2A5C(int);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80196F44(void *, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80194208(void *, float, float);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern void fn_80197528(void *);
    extern void fn_801979EC(void *);
    extern void fn_8018A744(void *, int);
    extern void fn_80005108(int, int);
    extern void fn_800E0744(int);
    extern void fn_800FA434(void);
    extern void fn_8019CAC0(void *);
    extern void fn_800FC5E0(int);
    extern void *fn_8009F8A4(int, int);
    Vector position;
    unsigned char *e = event;
    unsigned char *context = lbl_803381B0;
    float distance = *(float *)(context + 0x52484);
    unsigned char *actor = *(unsigned char **)(context + 4) + *(short *)(e + 0x1A6) * 0x1270;
    Vector origin = lbl_8020D424[0];
    Vector state_origin = lbl_8020D424[0];
    unsigned char *player = lbl_802C6280;
    unsigned char *state = context + 0xDF20;
    unsigned char *input = lbl_8026E940;
    unsigned char *player_sub = player + 0x5E8;
    ActionTable actions;
    unsigned char *sub;
    register unsigned char *clean_sub asm("r9");
    unsigned char *effect;
    register unsigned char *context0 asm("r11");
    register unsigned char *context1 asm("r10");
    register unsigned char *context2 asm("r10");
    register unsigned char *context3 asm("r10");
    register unsigned char *context4 asm("r10");
    register unsigned char *context5 asm("r11");
    register unsigned char *context7 asm("r9");
    register unsigned char *clear_context asm("r11");
    float delta;

    actions = lbl_8020D430[0];
    switch (e[0xCE]) {
    case 0:
        input[4] = 0;
        fn_80197504();
        context0 = lbl_803381B0;
        delta = *(float *)(player + 0x18C) - *(float *)(actor + 0x18C);
        *(unsigned int *)(context0 + 0xA78) |= 0x08000000;
        *(float *)(context0 + 0x1C00) = lbl_8020D454[0];
        *(float *)(context0 + 0x1BFC) = lbl_8020D454[0];
        sub = fn_8019D610(*(void **)(player + 0x84), 1);
        position = *(Vector *)(sub + 0xA0);
        fn_80003480();
        context1 = lbl_803381B0;
        *(Vector *)(context1 + 0x1AF4) = position;
        *(Vector *)(context1 + 0x1B00) = position;
        *(float *)(context1 + 0x1AFC) = position.z - delta * lbl_8020D454[0];
        *(float *)(context1 + 0x1B08) = position.z - delta * lbl_8020D454[0];
        fn_800050EC(0, 0, 1);
        {
            struct FadeHandle { int value; };
            struct FadeHandle handle = { fn_800E28FC(0x04000000, 0, 255, 20, 0) };
            *(struct FadeHandle *)(e + 0x198) = handle;
            context2 = lbl_803381B0;
        }
        {
            register unsigned int actor_flags asm("r0") = *(unsigned int *)(actor + 0x2C4);
            register unsigned int player_flags asm("r9");
            actor_flags |= 0x40000;
            *(unsigned int *)(actor + 0x2C4) = actor_flags;
            player_flags = *(unsigned int *)(player + 0x2C4);
            player_flags |= 0x40000;
            *(unsigned int *)(player + 0x2C4) = player_flags;
        }
        *(unsigned int *)(*(unsigned char **)context2 + 0x2C4) |= 0x40000;
        *(unsigned int *)(actor + 0x8C) |= 0x10000;
        *(unsigned int *)state |= 1;
        *(Vector *)(state + 4) = state_origin;
        fn_801AF594(2);
        fn_80129D10(0, 0xAF);
        ++e[0xCE];
        break;
    case 1:
        input[4] = 0;
        fn_80197504();
        if (fn_800E2A20(*(int *)(e + 0x198))) {
            fn_800E2A5C(*(int *)(e + 0x198));
            context4 = lbl_803381B0;
            {
                register unsigned int flags80 asm("r9") = *(unsigned int *)(context4 + 0xA80);
                register unsigned int flags8c asm("r11") = *(unsigned int *)(context4 + 0xA8C);
                register unsigned int flags98 asm("r0") = *(unsigned int *)(context4 + 0xA98);
                flags98 |= 0x200000;
                flags80 |= 0x8000;
                flags98 |= 0x300;
                flags8c |= 0x08000000;
                *(unsigned int *)(context4 + 0xA80) = flags80;
                *(unsigned int *)(context4 + 0xA8C) = flags8c;
                *(unsigned int *)(context4 + 0xA98) = flags98;
            }
            effect = fn_800C5228(0x11F, 0, (float *)&origin, 0x400);
            if (effect) {
                *(float *)(effect + 0x98) = lbl_8020D458[0];
                *(void **)(e + 0x158) = effect;
                *(unsigned int *)(effect + 0xD0) |= 8;
            }
            *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x240000;
            *(unsigned int *)(e + 0x8C) |= 0x10000;
            ++e[0xCE];
        }
        break;
    case 2:
        input[4] = 0;
        fn_80197504();
        if (actor[0x90] != 6) {
            fn_800FE8C0(actor, 1, 0x1A);
            *(float *)(actor + 0x2EC) = *(float *)(actor + 0x194) = lbl_8020D45C[0];
            *(short *)(e + 0xA2) = (signed char)state[0xD0];
            ++e[0xCE];
            fn_800FE8C0(player, 1, 0);
        }
        break;
    case 3:
        *(short *)(actor + 0xFAC) = 2000;
        *(short *)(actor + 0x9C) = 3;
        *(short *)(actor + 0x1050) = 12000;
        *(short *)(actor + 0x6EA) = 0;
        if ((*(unsigned int *)(actor + 0x90) & 0xFFFF0000U) != 0x011A0000) fn_800FE8C0(actor, 1, 0x1A);
        *(short *)(player + 0x10D4) = *(short *)(player + 0x10D2) = 0;
        fn_80196F44(e, 1);
        if (input[4] > 80) {
            if (*(short *)(e + 0x1A8) == 0) {
                register unsigned char *speaker_context asm("r11") = lbl_803381B0;
                register int speaker asm("r9");
                *(short *)(e + 0x1A8) = 1;
                speaker = (signed char)speaker_context[0x160];
                switch (speaker) {
                case 0: fn_80129D10(1, 0x21); break;
                case 6: fn_80129D10(1, 0x10); break;
                case 7: fn_80129D10(1, 0x12); break;
                case 8: fn_80129D10(1, 0x14); break;
                }
            }
            actor[0x277] = 250;
            *(unsigned int *)(actor + 0x8C) |= 0x710;
            if (*(unsigned int *)(input + 0x18) & 0xC00) {
                if (*(unsigned int *)(input + 0x18) & 0x400) *(unsigned int *)(input + 0x18) = *(unsigned int *)(input + 0x14) = 0x400;
                if (*(unsigned int *)(input + 0x18) & 0x800) *(unsigned int *)(input + 0x18) = *(unsigned int *)(input + 0x14) = 0x800;
            }
            *(unsigned int *)(input + 0x14) &= 0xC00;
            *(unsigned int *)(input + 0x18) &= 0xC00;
            *(unsigned int *)(input + 0x1C) &= ~0xC00U;
            *(unsigned int *)(input + 0x20) &= ~0xC00U;
            state[0xD0] = 3;
        } else {
            *(unsigned int *)(input + 0x14) &= 0xC00;
            *(unsigned int *)(input + 0x18) &= 0xC00;
            *(unsigned int *)(input + 0x1C) &= ~0xC00U;
            *(unsigned int *)(input + 0x20) &= ~0xC00U;
            actor[0x277] = 180;
            *(unsigned int *)(actor + 0x8C) &= ~16U;
            *(unsigned int *)(actor + 0x8C) &= ~0x700U;
            state[0xD0] = 0;
        }
        /* fall through */
    case 4: {
        if (*(short *)(player_sub + 0x100) > 0) {
            register unsigned char *transition_context asm("r11");
            register unsigned int flags asm("r9");
            struct Timer { short value; };
            struct Timer zero = { 0 };
            *(struct Timer *)(e + 0xA0) = zero;
            transition_context = lbl_803381B0;
            flags = *(unsigned int *)(transition_context + 0xAA4);
            if (flags & 0x40000000) {
                *(short *)(actor + 0x6EA) = 1;
                e[0xCE] = 5;
                *(unsigned int *)(actor + 0x8C) |= 0x700;
            }
        }
        break;
    }
    case 5:
        state[0xD0] = 0;
        fn_80197504();
        if ((*(short *)(e + 0xA0))++ > 80) {
            register unsigned int clear_flags asm("r9");
            clear_context = lbl_803381B0;
            *(short *)(e + 0xA0) = 80;
            clear_flags = *(unsigned int *)(clear_context + 0xA80);
            clear_flags &= ~0x02000000U;
            clear_flags &= ~0x00800000U;
            *(unsigned int *)(clear_context + 0xA80) = clear_flags;
        }
        if (*(short *)(e + 0xA0) == 20) *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02800000;
        if (*(short *)(e + 0xA0) == 21 || *(short *)(e + 0xA0) == 25 || *(short *)(e + 0xA0) == 29 || *(short *)(e + 0xA0) == 33) {
            if (*(short *)(e + 0xA0) == 21) fn_80129D10(0, 0x86);
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        if (actor[0x90] != 2) {
            input[4] = 0;
            actor[0x91] = 2;
            actor[0x90] = 1;
            actor[0x92] = 1;
            actor[0x93] = 1;
            fn_800E348C(actor, 12, 0, 16, 15);
            {
                float scale = lbl_8020D460[0];
                *(float *)(actor + 0x194) = lbl_8020D45C[0];
                *(float *)(actor + 0x104) = scale;
                *(float *)(actor + 0x2EC) = lbl_8020D45C[0];
            }
            fn_800FE8C0(player, 6, 0);
            if (player[0x10E4] == 0) fn_800E348C(player, 0x37, 0, 1, 10);
            else fn_800E348C(player, 0, 0, 1, 10);
            e[0xCE] = 6;
        } else input[4] = 90;
        break;
    case 6: {
        float approach_delta;
        input[4] = 0;
        fn_80197504();
        approach_delta = *(float *)(actor + 0x18C) - *(float *)(player + 0x18C);
        if ((approach_delta < lbl_8020D450[0] ? -approach_delta : approach_delta) > lbl_8020D464[0]) fn_80194208(actor, distance, *(float *)(actor + 0x194));
        if (actor[0x92] > 2 && fn_800FE6DC(actor, actions.bytes + actor[0x93] * 8, actor[0x796])) {
            *(float *)(actor + 0x104) = lbl_8020D460[0];
            *(unsigned int *)(actor + 0x8C) &= ~2U;
            *(short *)(e + 0xA0) = 0;
            ++e[0xCE];
        }
        break;
    }
    case 7:
        fn_80196F44(e, 0);
        if (*(unsigned int *)(input + 0x14) & 0x40004) {
            *(unsigned int *)(actor + 0x8C) |= 2;
            fn_800FE8C0(actor, 6, 0);
            fn_800E348C(actor, 0x36, 0, 16, 1);
            fn_800FE8C0(player, 1, 0);
            *(unsigned int *)(input + 0x18) = *(unsigned int *)(input + 0x14) = 0x40004;
            ++e[0xCE];
            state[0xD0] = 3;
        } else state[0xD0] = 0;
        break;
    case 8:
        fn_80129D10(0, 0x86);
        fn_80197504();
        *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x02000000U;
        fn_800FE8C0(player, 6, 0);
        ++e[0xCE];
        break;
    case 9:
        state[0xD0] = 0;
        fn_80197504();
        if (*(short *)(actor + 0xD4) >= *(short *)(actor + 0xD6) - 1) {
            fn_800FE8C0(actor, 1, 7);
            fn_800FE8C0(player, 1, 0);
            ++e[0xCE];
        }
        break;
    case 10:
        *(unsigned int *)(actor + 0x8C) |= 0x8000;
        *(short *)(actor + 0x1050) = 12000;
        *(float *)(actor + 0x7DC) = lbl_8020D468[0];
        fn_80196F44(e, 1);
        if (input[4] > 80) {
            if (*(unsigned int *)(input + 0x18) & 0xC00) {
                if (*(unsigned int *)(input + 0x18) & 0x800) {
                    *(unsigned int *)(input + 0x18) = *(unsigned int *)(input + 0x14) = 0x800;
                    *(unsigned int *)(input + 0x1C) &= ~0x800U;
                    *(unsigned int *)(input + 0x20) &= ~0x800U;
                    e[0x92] = 0;
                    *(short *)(player + 0x10D2) = 3;
                    *(float *)(player + 0x10D8) = lbl_8020D460[0];
                } else if (*(unsigned int *)(input + 0x18) & 0x400) {
                    *(unsigned int *)(input + 0x18) = *(unsigned int *)(input + 0x14) = 0x400;
                    *(unsigned int *)(input + 0x1C) &= ~0x400U;
                    *(unsigned int *)(input + 0x20) &= ~0x400U;
                    e[0x92] = 1;
                    *(short *)(player + 0x10D4) = 0;
                    *(float *)(player + 0x10D8) = lbl_8020D460[0];
                }
                {
                    register int zero asm("r0") = 0;
                    *(short *)(e + 0xA2) = zero;
                    e[0x93] = zero;
                }
                ++e[0xCE];
            } else fn_80197504();
            state[0xD0] = 3;
        } else {
            state[0xD0] = 0;
            fn_80197504();
        }
        break;
    case 11:
        fn_80197504();
        if (e[0x92] != 0) {
            if (e[0x92] == 1) fn_80197528(e);
        } else fn_801979EC(e);
        break;
    case 12:
        effect = *(unsigned char **)(e + 0x158);
        if (effect) {
            *(float *)(effect + 0xC4) = lbl_8020D46C[0];
            *(unsigned int *)(effect + 0x10C) = 0x01040500;
            *(unsigned int *)(effect + 0x22C) &= ~0x40000U;
        }
        {
            int fade_handle;
            register unsigned int flags80 asm("r10");
            register unsigned int flags8c asm("r0");
            register unsigned int flags98 asm("r9");
            fade_handle = fn_800E28FC(0x04000000, 255, 0, 80, 0);
            context5 = lbl_803381B0;
            *(int *)(e + 0x198) = fade_handle;
            flags80 = *(unsigned int *)(context5 + 0xA80);
            flags80 &= ~0x8000U;
            flags8c = *(unsigned int *)(context5 + 0xA8C);
            flags8c &= ~0x200000U;
            flags98 = *(unsigned int *)(context5 + 0xA98);
            flags98 &= 0xFFDBF8FFU;
            flags80 &= ~0x03800000U;
            *(unsigned int *)(context5 + 0xA8C) = flags8c;
            *(unsigned int *)(context5 + 0xA98) = flags98;
            *(unsigned int *)(context5 + 0xA80) = flags80;
            *(float *)(player + 0x104) = lbl_8020D460[0];
            *(float *)(*(unsigned char **)context5 + 0x104) = lbl_8020D460[0];
            *(unsigned int *)(context5 + 0xA8C) &= ~0x08000000U;
            *(unsigned int *)(context5 + 0xA88) |= 0x200000;
            *(unsigned int *)(context5 + 0xA70) &= ~0x08000000U;
            *(unsigned int *)(context5 + 0xA8C) &= ~0x40000U;
        }
        fn_8018A744(e, 1);
        fn_80129D10(0, 0x84);
        fn_80005108(0, 1);
        *(unsigned int *)(lbl_803381B0 + 0xA78) &= ~0x08000000U;
        fn_800E0744(0);
        clean_sub = *(unsigned char **)(player + 0x774);
        *(unsigned int *)(clean_sub + 0xD0) &= ~0x1000U;
        if (actor) {
            clean_sub = *(unsigned char **)(actor + 0x774);
            if (clean_sub) *(unsigned int *)(clean_sub + 0xD0) &= ~0x1000U;
            *(unsigned int *)(actor + 0x8C) &= ~0x10000U;
            *(short *)(actor + 0xFAC) = *(short *)(actor + 0xFAE);
            *(unsigned int *)(actor + 0x2C4) &= ~0x40000U;
        }
        clean_sub = *(unsigned char **)(e + 0xD8);
        if (clean_sub) {
            clean_sub = *(unsigned char **)(clean_sub + 0x774);
            if (clean_sub) *(unsigned int *)(clean_sub + 0xD0) &= ~0x1000U;
        }
        clean_sub = *(unsigned char **)(e + 0xDC);
        if (clean_sub) {
            clean_sub = *(unsigned char **)(clean_sub + 0x774);
            if (clean_sub) *(unsigned int *)(clean_sub + 0xD0) &= ~0x1000U;
        }
        clean_sub = *(unsigned char **)(e + 0xE0);
        if (clean_sub) {
            clean_sub = *(unsigned char **)(clean_sub + 0x774);
            if (clean_sub) *(unsigned int *)(clean_sub + 0xD0) &= ~0x1000U;
        }
        clean_sub = *(unsigned char **)(e + 0xE4);
        if (clean_sub) {
            clean_sub = *(unsigned char **)(clean_sub + 0x774);
            if (clean_sub) *(unsigned int *)(clean_sub + 0xD0) &= ~0x1000U;
        }
        clean_sub = *(unsigned char **)(e + 0xD8);
        if (clean_sub) *(unsigned int *)(clean_sub + 0x2C4) &= ~0x40000U;
        clean_sub = *(unsigned char **)(e + 0xDC);
        if (clean_sub) *(unsigned int *)(clean_sub + 0x2C4) &= ~0x40000U;
        clean_sub = *(unsigned char **)(e + 0xE0);
        if (clean_sub) *(unsigned int *)(clean_sub + 0x2C4) &= ~0x40000U;
        clean_sub = *(unsigned char **)(e + 0xE4);
        if (clean_sub) {
            *(unsigned int *)(clean_sub + 0x2C4) &= ~0x40000U;
            clean_sub = *(unsigned char **)(e + 0xE4);
            clean_sub = *(unsigned char **)(clean_sub + 0x304);
            if (clean_sub) *(unsigned int *)clean_sub |= 0x04000000;
        }
        *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
        *(unsigned int *)(*(unsigned char **)lbl_803381B0 + 0x2C4) &= ~0x40000U;
        fn_800FA434();
        ++e[0xCE];
        break;
    case 13:
        ++e[0xCE];
        break;
    case 14:
        if (fn_800E2A20(*(int *)(e + 0x198))) {
            fn_800E2A5C(*(int *)(e + 0x198));
            ++e[0xCE];
        }
        break;
    case 15:
        effect = *(unsigned char **)(e + 0x158);
        if (effect && *(unsigned short *)(effect + 0x222) == 0x11F) fn_8019CAC0(effect);
        *(unsigned int *)(lbl_803381B0 + 0x104) |= 0x10000000;
        *(unsigned int *)state &= ~1U;
        ++e[0x91];
        break;
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) fn_800FC5E0(0);
    if ((unsigned int)(e[0xCE] - 2) <= 8 && *(short *)(e + 0x1A0) == 0) {
        actor = fn_8009F8A4(0, 2);
        if (actor) {
            delta = *(float *)(player + 0x18C) - *(float *)(actor + 0x18C);
            sub = fn_8019D610(*(void **)(player + 0x84), 1);
            position = *(Vector *)(sub + 0xA0);
            context7 = lbl_803381B0;
            *(Vector *)(context7 + 0x1AF4) = position;
            *(Vector *)(context7 + 0x1B00) = position;
            *(float *)(context7 + 0x1AF8) += *(float *)(e + 0xB8);
            *(float *)(context7 + 0x1AFC) = position.z - delta * lbl_8020D454[0];
            *(float *)(context7 + 0x1B08) = position.z - delta * lbl_8020D454[0];
        }
    }
}

void fn_80196F44(void *event, int mode)
{
    extern void *memset_like();
    extern unsigned char lbl_802C6280[], lbl_8026E940[];
    extern const float lbl_8020D470[], lbl_8020D474[], lbl_8020D478[], lbl_8020D47C[];
    extern const float lbl_8020D480[], lbl_8020D484[], lbl_8020D488[], lbl_8020D48C[];
    extern const float lbl_8020D490[], lbl_8020D494[];
    extern void fn_8019D768(float *, float *);
    extern void *fn_800C5228(int, int, float *, int);
    extern int fn_80129D10(int, int);
    typedef struct { float x, y, z; } Vector;
    Vector origin;
    Vector position;
    Vector projected;
    unsigned char *e = event;
    unsigned char *player = lbl_802C6280;
    Vector *origin_pointer = &origin;
    Vector *position_pointer = &position;
    unsigned char *effect;
    unsigned char *input;

    memset_like(origin_pointer, 0, 12);
    memset_like(position_pointer, 0, 12);
    effect = 0;
    --*(short *)(e + 0x9E);
    input = lbl_8026E940;
    if (mode) {
        if (input[4] > 80 && e[0x93] < 80 && *(short *)(e + 0x9E) <= 28) {
            *(short *)(e + 0x9E) = 0;
        }
        e[0x93] = input[4];
        if (input[4] > 80) {
            if (*(short *)(e + 0x9E) < 0) {
                position = *(Vector *)(player + 0x19C);
                position.y += lbl_8020D470[0];
                projected = position;
                fn_8019D768((float *)&projected, (float *)&position);
                effect = fn_800C5228(0xC4, 0x28, (float *)&position, 3);
                if (effect) {
                    unsigned char *sub1;
                    position = origin;
                    position.x += lbl_8020D474[0];
                    position.y += lbl_8020D474[0];
                    *(Vector *)(effect + 0x128) = position;
                    sub1 = effect + 0x114;
                    *(float *)(sub1 + 0x2C) = lbl_8020D478[0];
                    *(float *)(effect + 0x98) = lbl_8020D47C[0];
                    *(float *)(sub1 + 0x1C) = lbl_8020D480[0];
                    *(float *)(effect + 0xB4) *= lbl_8020D488[0];
                    *(float *)(effect + 0x9C) = lbl_8020D484[0];
                    *(unsigned int *)(effect + 0x22C) |= 0x40000;
                    *(short *)(e + 0x9E) = 60;
                    *(void **)(e + 0x15C) = effect;
                    fn_80129D10(0, 0xAC);
                }
            }
            if (*(short *)(e + 0x9E) == 29) {
                position = *(Vector *)(player + 0x19C);
                position.y += lbl_8020D470[0];
                projected = position;
                fn_8019D768((float *)&projected, (float *)&position);
                effect = fn_800C5228(0xC5, 0x28, (float *)&position, 3);
                if (effect) {
                    unsigned char *sub2;
                    position = origin;
                    position.x += lbl_8020D474[0];
                    position.y += lbl_8020D474[0];
                    *(Vector *)(effect + 0x128) = position;
                    sub2 = effect + 0x114;
                    *(float *)(sub2 + 0x2C) = lbl_8020D478[0];
                    *(float *)(effect + 0x98) = lbl_8020D47C[0];
                    *(float *)(sub2 + 0x1C) = lbl_8020D480[0];
                    *(float *)(effect + 0xB4) *= lbl_8020D488[0];
                    *(float *)(effect + 0x9C) = lbl_8020D48C[0];
                    *(unsigned int *)(effect + 0x22C) |= 0x40000;
                    *(void **)(e + 0x160) = effect;
                    fn_80129D10(0, 0xAC);
                }
            }
        } else if (*(short *)(e + 0x9E) < 0) {
            position = *(Vector *)(player + 0x19C);
            position.y += lbl_8020D470[0];
            projected = position;
            fn_8019D768((float *)&projected, (float *)&position);
            effect = fn_800C5228(0x9B, 0x28, (float *)&position, 3);
            if (effect) {
                unsigned char *sub3;
                position = origin;
                position.x += lbl_8020D474[0];
                position.y += lbl_8020D474[0];
                *(Vector *)(effect + 0x128) = position;
                sub3 = effect + 0x114;
                *(float *)(sub3 + 0x2C) = lbl_8020D478[0];
                *(float *)(effect + 0x98) = lbl_8020D47C[0];
                *(float *)(sub3 + 0x1C) = lbl_8020D490[0];
                *(unsigned int *)(effect + 0x22C) |= 0x40000;
                *(short *)(e + 0x9E) = 30;
                *(void **)(e + 0x164) = effect;
                fn_80129D10(0, 0xAC);
            }
        }
    } else if (*(short *)(e + 0x9E) < 0) {
        position = *(Vector *)(player + 0x19C);
        position.y += lbl_8020D470[0];
        projected = position;
        fn_8019D768((float *)&projected, (float *)&position);
        effect = fn_800C5228(0x9A, 0x28, (float *)&position, 3);
        if (effect) {
            unsigned char *sub4;
            position = origin;
            position.x += lbl_8020D474[0];
            position.y += lbl_8020D474[0];
            *(Vector *)(effect + 0x128) = position;
            sub4 = effect + 0x114;
            *(float *)(sub4 + 0x2C) = lbl_8020D478[0];
            *(float *)(effect + 0x98) = lbl_8020D47C[0];
            *(float *)(sub4 + 0x1C) = lbl_8020D490[0];
            *(unsigned int *)(effect + 0xD0) |= 0x4000;
            *(float *)(effect + 0x7C) = lbl_8020D494[0];
            *(float *)(effect + 0x9C) = lbl_8020D48C[0];
            *(float *)(effect + 0xB4) *= lbl_8020D488[0];
            *(unsigned int *)(effect + 0x22C) |= 0x40000;
            *(short *)(e + 0x9E) = 30;
            *(void **)(e + 0x168) = effect;
            fn_80129D10(0, 0xAC);
        }
    }
}

void fn_80197504(void)
{
    extern unsigned char lbl_8026E940[];
    unsigned char* input = lbl_8026E940;
    *(unsigned int*)(input + 0x14) = 0;
    *(unsigned int*)(input + 0x10) = 0;
    *(unsigned int*)(input + 0x1C) = 0;
    *(unsigned int*)(input + 0x20) = 0;
    *(unsigned int*)(input + 0x18) = 0;
}

void fn_80197528(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E940[];
    extern const float lbl_8020D498[], lbl_8020D49C[], lbl_8020D4A0[], lbl_8020D4A4[];
    extern const float lbl_8020D4A8[], lbl_8020D4AC[], lbl_8020D4B0[], lbl_8020D4B4[];
    extern const float lbl_8020D4B8[], lbl_8020D4BC[], lbl_8020D4C0[];
    extern int fn_80129D10(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800FA450(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    unsigned char *e = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(context + 4) + *(short *)(e + 0x1A6) * 0x1270;
    unsigned char *input = lbl_8026E940;
    unsigned char *sub;
    unsigned char *flags_context;

    switch (e[0x93]) {
    case 0:
        input[4] = 90;
        *(float *)(player + 0x18C) += lbl_8020D498[0];
        ++*(short *)(e + 0xA2);
        if (actor[0x90] != 1 && actor[0x90] != 7) {
            ++*(short *)(e + 0xA2);
        }
        if (*(short *)(e + 0xA2) == 21) {
            fn_80129D10(0, 0xB6);
        }
        if (*(short *)(e + 0xA2) == 21 || *(short *)(e + 0xA2) == 25 ||
            *(short *)(e + 0xA2) == 29 || *(short *)(e + 0xA2) == 35) {
            if (*(short *)(e + 0xA2) == 61) {
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
            fn_800FA450(player, 1);
        }
        if (*(short *)(e + 0xA2) == 61 || *(short *)(e + 0xA2) == 65 ||
            *(short *)(e + 0xA2) == 69 || *(short *)(e + 0xA2) == 75) {
            if (*(short *)(e + 0xA2) == 61) {
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
            fn_800FA450(player, 1);
        }
        if (*(float *)(player + 0xF4) >= *(float *)(player + 0xFC) - lbl_8020D49C[0]) {
            *(float *)(actor + 0x104) = lbl_8020D4A0[0];
            fn_800FE8C0(actor, 2, 4);
            flags_context = lbl_803381B0;
            *(unsigned int *)(actor + 0x8C) &= ~2U;
            *(unsigned int *)(flags_context + 0xA80) |= 0x03000000;
            actor = fn_8009F3C4(-1, 0x6B707, 0x38, 0, lbl_8020D4AC[0], 0,
                *(float *)(player + 0x184), *(float *)(player + 0x188) + lbl_8020D4A4[0],
                *(float *)(player + 0x18C) + lbl_8020D4A8[0], 0x202, player[0x831], 0);
            if (actor) {
                *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xD0) |= 0x1000;
                *(unsigned int *)(actor + 0x178) |= 0x10000;
                *(unsigned int *)(actor + 0x2C4) |= 0x40000;
                sub = *(unsigned char **)(actor + 0x304);
                if (sub) {
                    *(unsigned int *)sub &= ~0x04000000U;
                }
                *(unsigned char **)(e + 0xE4) = actor;
            }
            actor = fn_8009F3C4(-1, 0x6B707, 0, 0, lbl_8020D4AC[0], 0,
                *(float *)(player + 0x184), *(float *)(player + 0x188),
                *(float *)(player + 0x18C) + lbl_8020D4A8[0], 0x100501, player[0x831], 0);
            if (actor) {
                *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xD0) |= 0x1000;
                fn_800FE8C0(actor, 6, 0);
                *(unsigned int *)(actor + 0x178) |= 0x10000;
                *(unsigned int *)(actor + 0x2C4) |= 0x40000;
                *(unsigned char **)(e + 0xE0) = actor;
            }
            ++e[0x93];
            *(short *)(e + 0x9C) = 0;
            *(short *)(e + 0xA2) = 0;
        }
        break;
    case 1:
        input[4] = 0;
        *(unsigned int *)(context + 0xA78) |= 0x08000000;
        *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = lbl_8020D4B0[0];
        *(float *)(context + 0x1AF4) = *(float *)(player + 0x19C);
        *(float *)(context + 0x1AF8) = *(float *)(player + 0x1A0) + lbl_8020D4B4[0];
        *(float *)(context + 0x1AFC) = *(float *)(player + 0x1A4) + lbl_8020D4B8[0];
        if (*(float *)(context + 0x1B28) < lbl_8020D4BC[0]) {
            *(float *)(context + 0x1B28) += lbl_8020D4C0[0];
        }
        if (--*(short *)(e + 0xA0) < 0) {
            *(short *)(e + 0xA0) = 100;
            *(unsigned int *)(actor + 0x8C) |= 2;
            ++e[0x93];
        }
        break;
    case 2:
        if ((*(unsigned char **)(e + 0xE4))[0x90] == 2) {
            *(short *)(e + 0x9C) = 1;
        }
        if (*(short *)(e + 0x9C)) {
            ++*(short *)(e + 0xA2);
        }
        if (*(short *)(e + 0xA2) == 1 || *(short *)(e + 0xA2) == 5 ||
            *(short *)(e + 0xA2) == 9 || *(short *)(e + 0xA2) == 13) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x00800000;
            if (*(short *)(e + 0xA2) == 1) {
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        if (*(short *)(e + 0xA2) > 20) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x00800000U;
        }
        input[4] = 0;
        if (--*(short *)(e + 0xA0) < 0) {
            ++e[0xCE];
        }
        break;
    }
}

void fn_801979EC(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E940[];
    extern int fn_80129D10(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800FA450(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    unsigned char *e = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(context + 4) + *(short *)(e + 0x1A6) * 0x1270;
    unsigned char *input = lbl_8026E940;
    /* These temporaries have disjoint lifetimes and use the original scratch register. */
    register unsigned char *sub asm("r11");
    register unsigned char *next_context asm("r11");
    unsigned char *camera;

    switch (e[0x93]) {
    case 0:
        input[4] = 90;
        if (actor[0x90] != 1 && actor[0x90] != 7) {
            ++*(short *)(e + 0xA2);
        }
        if (*(short *)(e + 0xA2) == 5) {
            fn_80129D10(0, 0xB4);
        }
        if (*(short *)(e + 0xA2) == 1 || *(short *)(e + 0xA2) == 5 ||
            *(short *)(e + 0xA2) == 9 || *(short *)(e + 0xA2) == 15) {
            /* Preserve the original unsigned check, including its unusual value. */
            if (*(unsigned short *)(e + 0xA2) == 61) {
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
            fn_800FA450(player, 1);
        }
        *(float *)(player + 0x18C) += 1.0f;
        if (*(float *)(player + 0xF4) >= *(float *)(player + 0xFC) - 27.0f) {
            *(float *)(actor + 0x104) = 1.0f;
            fn_800FE8C0(actor, 2, 5);
            next_context = lbl_803381B0;
            *(unsigned int *)(actor + 0x8C) &= ~2U;
            *(unsigned int *)(next_context + 0xA80) |= 0x03000000;
            actor = fn_8009F3C4(-1, 0x6B707, 0, 0, 3.1415927f, 0,
                *(float *)(player + 0x184), *(float *)(player + 0x188),
                *(float *)(player + 0x18C) + 300.0f, 0x100501, player[0x831], 0);
            if (actor) {
                sub = *(unsigned char **)(actor + 0x774);
                *(unsigned int *)(sub + 0xD0) |= 0x1000;
                *(unsigned int *)(actor + 0x178) |= 0x10000;
                fn_800FE8C0(actor, 6, 0);
                *(unsigned int *)(actor + 0x2C4) |= 0x40000;
                *(void **)(e + 0xD8) = actor;
            }
            actor = fn_8009F3C4(-1, 0x6B707, 0, 0, 3.1415927f, 0,
                *(float *)(player + 0x184), *(float *)(player + 0x188),
                *(float *)(player + 0x18C) + 500.0f, 0x100501, player[0x831], 0);
            if (actor) {
                sub = *(unsigned char **)(actor + 0x774);
                *(unsigned int *)(sub + 0xD0) |= 0x1000;
                *(unsigned int *)(actor + 0x178) |= 0x10000;
                fn_800FE8C0(actor, 6, 0);
                *(unsigned int *)(actor + 0x2C4) |= 0x40000;
                *(void **)(e + 0xDC) = actor;
            }
            ++e[0x93];
            *(short *)(e + 0x9C) = 0;
            *(short *)(e + 0xA0) = 60;
            *(short *)(e + 0xA2) = 0;
        }
        break;
    case 1:
        if (--*(short *)(e + 0xA0) < 0) {
            *(short *)(e + 0xA0) = 100;
            *(unsigned int *)(actor + 0x8C) |= 2;
            ++e[0x93];
        }
        break;
    case 2:
        if ((*(unsigned char **)(e + 0xD8))[0x90] != 6) {
            ++*(short *)(e + 0x9C);
        }
        if (*(short *)(e + 0x9C) == 1 || *(short *)(e + 0x9C) == 5 ||
            *(short *)(e + 0x9C) == 9 || *(short *)(e + 0x9C) == 13) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x00800000;
            if (*(short *)(e + 0x9C) == 1) {
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        if (*(short *)(e + 0x9C) > 20) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x00800000U;
        }
        if ((*(unsigned char **)(e + 0xDC))[0x90] != 6) {
            ++*(short *)(e + 0xA2);
        }
        if (*(short *)(e + 0xA2) == 1 || *(short *)(e + 0xA2) == 5 ||
            *(short *)(e + 0xA2) == 9 || *(short *)(e + 0xA2) == 13) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x00800000;
            if (*(short *)(e + 0xA2) == 1) {
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        if (*(short *)(e + 0xA2) > 20) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x00800000U;
        }
        camera = lbl_803381B0;
        input[4] = 0;
        *(unsigned int *)(camera + 0xA78) |= 0x08000000;
        *(float *)(camera + 0x1C00) = *(float *)(camera + 0x1BFC) = 0.5f;
        *(float *)(camera + 0x1AF4) = *(float *)(player + 0x19C);
        *(float *)(camera + 0x1AF8) = *(float *)(player + 0x1A0) + 100.0f;
        *(float *)(camera + 0x1AFC) = *(float *)(player + 0x1A4) + 200.0f;
        if (*(float *)(camera + 0x1B28) < 50.0f) {
            *(float *)(camera + 0x1B28) += 0.33333334f;
        }
        input[4] = 0;
        if (--*(short *)(e + 0xA0) < 0) {
            ++e[0xCE];
        }
        break;
    }
}

void fn_80197EB8(void* event)
{
    extern void (*lbl_8024A5B0[])(void*);
    lbl_8024A5B0[((unsigned char*)event)[0x90]](event);
}

void fn_80197EF0(void* event)
{
    extern unsigned char* lbl_803381B0;
    unsigned char* context = lbl_803381B0;
    unsigned char* state = context + 0xDF20;

    *(unsigned int*)(context + 0xF4) |= 1;
    if (*(unsigned int*)(context + 0xF4) & 8) {
        *(unsigned int*)(context + 0xF4) &= ~8;
        *(unsigned short*)((unsigned char*)event + 0x1A4) = 1;
    }
    *(unsigned int*)state |= 2;
    *(unsigned int*)(state + 0x10) = 0xB0;
    ((unsigned char*)event)[0x90] = 1;
}

void fn_80197F40(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E945[];
    extern const float lbl_8020D4EC[], lbl_8020D4F0[], lbl_8020D4F4[], lbl_8020D4F8[];
    extern void *fn_8009F844(int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8009FC30(int, unsigned int, int);
    extern void fn_8019837C(void *);
    extern void fn_8019874C(void *);
    extern void fn_80198C6C(void *);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800FD838(void *);
    extern int fn_80129D10(int, int);
    extern void fn_8019CAC0(void *);
    extern void fn_80189AD4(void);
    extern void fn_8009FC80(void);
    extern void fn_8018A744(void *, int);
    extern void fn_800FC5E0(int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8019CF9C(void *);
    unsigned char *e = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    float distance = lbl_8020D4EC[0];
    unsigned char *state = context + 0xDF20;
    unsigned int *active = (unsigned int *)(context + 0x4C2E0);
    unsigned char *actor;
    unsigned char *effect;
    register unsigned char *next_context asm("r9");
    unsigned char *primary;
    unsigned char *setup_context;
    unsigned char *final_context;
    int i;
    int handle;

    switch (e[0x91]) {
    case 0:
        actor = fn_8009F844(0);
        if (actor) {
            fn_8009FEC0(0, 3, 6);
            fn_8009FEC0(0x38, 3, 6);
            distance = *(float *)(actor + 0x68) - *(float *)(player + 0x68);
            if (distance < lbl_8020D4EC[0]) distance = -distance;
            if (distance < lbl_8020D4F0[0] && distance > lbl_8020D4F4[0]) {
                fn_800FE8C0(actor, 6, 0);
                fn_800E348C(actor, 0, 0, 0x11, 15);
                *(unsigned int *)(actor + 0x2C4) |= 0x40000;
                fn_800FE8C0(player, 1, 0);
                if (*(float *)(actor + 0x68) > *(float *)(player + 0x68)) {
                    *(float *)(player + 0x2EC) = lbl_8020D4EC[0];
                } else {
                    *(float *)(player + 0x2EC) = lbl_8020D4F8[0];
                }
                *(unsigned int *)(lbl_803381B0 + 0xA70) |= 0x08000010;
                fn_8009FC30(0x1D, 4, 0);
                ++e[0x91];
            }
        }
        break;
    case 1:
        *(unsigned int *)(context + 0xA8C) |= 0x80000;
        if (fn_8009F844(0)) {
            *(float *)(player + 0x2EC) = *(float *)(player + 0x194) = distance;
        }
        fn_8019837C(e);
        fn_8019874C(e);
        fn_80198C6C(e);
        for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
                if (*(unsigned short *)(effect + 0x222) != 0x11E) {
                    *(unsigned int *)(effect + 0x22C) |= 0x40000;
                }
            }
        }
        break;
    case 2:
        *(unsigned int *)(context + 0xA8C) &= ~0x80000U;
        for (i = 0; i < *(unsigned int *)(context + 0x44); ++i) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                effect = *(unsigned char **)(context + 0x10) + i * 0x388;
                if (*(unsigned short *)(effect + 0x222) != 0x11E) {
                    *(unsigned int *)(effect + 0x22C) &= ~0x40000U;
                }
            }
        }
        fn_8009FC30(0x1D, 4, 1);
        setup_context = lbl_803381B0;
        *(unsigned int *)state &= ~2U;
        *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
        primary = *(unsigned char **)setup_context;
        *(unsigned int *)(primary + 0x2C4) &= ~0x40000U;
        handle = fn_800E28FC(0x14000000, 255, 0, 80, 0);
        next_context = lbl_803381B0;
        *(short *)(e + 0x9C) = handle;
        *(unsigned int *)(next_context + 0xA98) |= 0x1000;
        *(unsigned int *)(next_context + 0xA70) &= ~0x10U;
        *(unsigned int *)(next_context + 0xA88) |= 0x200000;
        fn_800FD838(player);
        fn_80129D10(0, 0x84);
        *(unsigned int *)(lbl_803381B0 + 0x104) |= 0x10000000;
        fn_8019CAC0(*(void **)(e + 0x158));
        ++e[0x91];
        if (player[0x10E4] == 0) fn_80189AD4();
        fn_8009FC80();
        fn_8018A744(e, 0);
        *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x08000000U;
        if (lbl_8026E945[0] > 80) {
            fn_800FC5E0(1);
            *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x800000;
        }
        if (*(short *)(e + 0x1A4) > 0) {
            *(unsigned int *)(lbl_803381B0 + 0xF4) |= 8;
        }
        final_context = lbl_803381B0;
        *(unsigned int *)(final_context + 0xA98) &= ~0x200240U;
        *(unsigned int *)(final_context + 0xA8C) &= ~0x400000U;
        fn_8012A1C0(0);
        break;
    case 3:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 1);
            ++e[0x91];
        }
        break;
    case 4:
        fn_8019CF9C(e);
        break;
    }
}

void fn_8019837C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E940[];
    extern void *fn_8009F844(int);
    extern void *fn_8019D610(void *, int);
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_801AF594(int);
    extern int fn_80129D10(int, int);
    extern float fn_800E91BC(void *, void *);
    typedef struct { float x, y, z; } Vector;
    extern const Vector lbl_8020D4FC;
    extern const float lbl_8020D508[], lbl_8020D50C[], lbl_8020D510[];
    Vector position;
    unsigned char *e = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *pool = *(unsigned char **)(context + 0x18);
    unsigned char *state = context + 0xDF20;
    Vector origin = lbl_8020D4FC;
    Vector effect_position = lbl_8020D4FC;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = 0;
    unsigned char *effect;
    unsigned char *setup_context;
    unsigned char *next_context;
    unsigned char *flags_context;
    unsigned char *case1_context;
    unsigned char *update_context;
    struct EventFields { unsigned char pad[0x9C]; short timer; };
    float delta;

    switch (e[0xCE]) {
    case 0:
        actor = fn_8009F844(0);
        if (actor) {
            setup_context = lbl_803381B0;
            delta = *(float *)(player + 0x18C) - *(float *)(actor + 0x18C);
            *(unsigned int *)(setup_context + 0xA78) |= 0x08000000;
            *(float *)(setup_context + 0x1C00) = *(float *)(setup_context + 0x1BFC) = lbl_8020D508[0];
            effect = fn_8019D610(*(void **)(player + 0x84), 4);
            position = *(Vector *)(effect + 0xA0);
            fn_80003480();
            next_context = lbl_803381B0;
            *(Vector *)(next_context + 0x1AF4) = position;
            *(Vector *)(next_context + 0x1B00) = position;
            *(float *)(next_context + 0x1AFC) = position.z - delta * lbl_8020D508[0];
            *(float *)(next_context + 0x1B08) = position.z - delta * lbl_8020D508[0];
            fn_800050EC(0, 0, 1);
            ((struct EventFields *)e)->timer = fn_800E28FC(0x04000000, 0, 255, 20, 0);
            flags_context = lbl_803381B0;
            *(unsigned int *)(player + 0x2C4) |= 0x40000;
            *(unsigned int *)(*(unsigned char **)flags_context + 0x2C4) |= 0x40000;
            *(unsigned int *)(flags_context + 0xA98) |= 0x100;
            *(unsigned int *)state |= 1;
            *(Vector *)(state + 4) = origin;
            fn_801AF594(3);
            fn_80129D10(0, 0xAF);
            ++e[0xCE];
        }
        break;
    case 1:
        if (fn_800E2A20(*(short *)(e + 0x9C))) {
            fn_800E2A5C(*(short *)(e + 0x9C));
            case1_context = lbl_803381B0;
            {
                unsigned int flags = *(unsigned int *)(case1_context + 0xA8C) | 0x00400000;
                *(unsigned int *)(case1_context + 0xA98) |= 0x00200300;
                *(unsigned int *)(case1_context + 0xA8C) = flags;
            }
            effect = fn_800C5228(0x11E, 0, (float *)&effect_position, 0x400);
            if (effect) {
                *(float *)(effect + 0x98) = lbl_8020D50C[0];
                *(unsigned int *)(effect + 0x22C) |= 0x20000;
                *(void **)(e + 0x158) = effect;
            }
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x8000;
            *(short *)(e + 0x9C) = 0;
            ++e[0xCE];
        }
        break;
    case 2:
        if (--*(short *)(e + 0x9C) < 0) {
            ++e[0xCE];
        }
        /* Fall through. */
    case 3:
        actor = fn_8009F844(0);
        if (actor) {
            delta = *(float *)(player + 0x18C) - *(float *)(actor + 0x18C);
            effect = fn_8019D610(*(void **)(player + 0x84), 4);
            position = *(Vector *)(effect + 0xA0);
            update_context = lbl_803381B0;
            *(Vector *)(update_context + 0x1AF4) = position;
            *(Vector *)(update_context + 0x1B00) = position;
            *(float *)(update_context + 0x1AFC) = position.z - delta * lbl_8020D510[0];
            *(float *)(update_context + 0x1B08) = position.z - delta * lbl_8020D510[0];
        }
        break;
    }
    if (e[0xCE] <= 2) {
        *(float *)(lbl_803381B0 + 0x1B28) -= lbl_8020D508[0];
    }
    actor = fn_8009F844(0);
    if (actor && (*(unsigned int *)(actor + 0x790) & 0x10)) {
        unsigned char *input = lbl_8026E940;
        *(unsigned int *)(input + 0x14) = 0;
        *(unsigned int *)(input + 0x18) = 0;
        input[5] = 0;
    }
    *(float *)(pool + 0x18) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
}

void fn_8019874C(void *event)
{
    extern void *memset_like();
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E940[];
    extern const float lbl_8020D514[], lbl_8020D518[], lbl_8020D51C[], lbl_8020D520[];
    extern const float lbl_8020D524[], lbl_8020D528[], lbl_8020D52C[], lbl_8020D530[], lbl_8020D534[];
    extern void fn_8019D768(float *, float *);
    extern void *fn_800C5228(int, int, float *, int);
    extern int fn_80129D10(int, int);
    typedef struct { float x, y, z; } Vector;
    Vector origin;
    Vector position;
    Vector projected;
    unsigned char *e = event;
    Vector *origin_pointer = &origin;
    Vector *position_pointer = &position;
    unsigned char *input;
    unsigned char *player;
    unsigned char *effect;
    register unsigned char *sub asm("r8");
    register unsigned char *context asm("r11");

    memset_like(origin_pointer, 0, 12);
    memset_like(position_pointer, 0, 12);
    input = lbl_8026E940;
    player = lbl_802C6280;
    switch (e[0xCC]) {
    case 0:
        --*(short *)(e + 0x9E);
        if (input[5] > 80) {
            if (*(short *)(e + 0x1A4) == 0) {
                context = lbl_803381B0;
                *(short *)(e + 0x1A4) = 1;
                switch (*(signed char *)(context + 0x160)) {
                case 0: fn_80129D10(1, 0x23); break;
                case 6: fn_80129D10(1, 0x11); break;
                case 7: fn_80129D10(1, 0x13); break;
                case 8: fn_80129D10(1, 0x15); break;
                }
            }
            if (*(short *)(e + 0x9E) < 0) {
                position = *(Vector *)(player + 0x19C);
                position.y += lbl_8020D514[0];
                projected = position;
                fn_8019D768((float *)&projected, (float *)&position);
                effect = fn_800C5228(0xC4, 0x28, (float *)&position, 3);
                if (effect) {
                    position = origin;
                    position.x += lbl_8020D518[0];
                    position.y += lbl_8020D518[0];
                    *(Vector *)(effect + 0x128) = position;
                    sub = effect + 0x114;
                    *(float *)(sub + 0x2C) = lbl_8020D51C[0];
                    *(float *)(effect + 0x98) = lbl_8020D520[0];
                    *(float *)(sub + 0x1C) = lbl_8020D524[0];
                    *(float *)(effect + 0xB4) *= lbl_8020D52C[0];
                    *(float *)(effect + 0x9C) = lbl_8020D528[0];
                    *(unsigned int *)(effect + 0x22C) |= 0x40000;
                    *(short *)(e + 0x9E) = 60;
                    *(void **)(e + 0x15C) = effect;
                    fn_80129D10(0, 0xAC);
                }
            }
            if (*(short *)(e + 0x9E) == 30) {
                position = *(Vector *)(player + 0x19C);
                position.y += lbl_8020D514[0];
                projected = position;
                fn_8019D768((float *)&projected, (float *)&position);
                effect = fn_800C5228(0xC5, 0x28, (float *)&position, 3);
                if (effect) {
                    position = origin;
                    position.x += lbl_8020D518[0];
                    position.y += lbl_8020D518[0];
                    *(Vector *)(effect + 0x128) = position;
                    sub = effect + 0x114;
                    *(float *)(sub + 0x2C) = lbl_8020D51C[0];
                    *(float *)(effect + 0x98) = lbl_8020D520[0];
                    *(float *)(sub + 0x1C) = lbl_8020D524[0];
                    *(float *)(effect + 0xB4) *= lbl_8020D52C[0];
                    *(float *)(effect + 0x9C) = lbl_8020D530[0];
                    *(unsigned int *)(effect + 0x22C) |= 0x40000;
                    *(void **)(e + 0x15C) = effect;
                    fn_80129D10(0, 0xAC);
                }
            }
            context = lbl_803381B0;
            *(unsigned int *)(context + 0xA98) |= 0x40;
            *(unsigned int *)(context + 0xA98) &= ~0x100U;
            *(unsigned int *)(input + 0x14) &= 0xC00;
            *(unsigned int *)(input + 0x10) &= 0xC00;
            *(unsigned int *)(input + 0x18) &= 0xC00;
        } else {
            unsigned char *context;
            context = lbl_803381B0;
            *(unsigned int *)(context + 0xA98) &= ~0x40U;
            *(unsigned int *)(context + 0xA98) &= ~0x00800000U;
            *(unsigned int *)(context + 0xA98) |= 0x100;
            if (*(short *)(e + 0x9E) < 0) {
                position = *(Vector *)(player + 0x19C);
                position.y += lbl_8020D514[0];
                projected = position;
                fn_8019D768((float *)&projected, (float *)&position);
                effect = fn_800C5228(0x9C, 0x28, (float *)&position, 3);
                if (effect) {
                    register unsigned char *sub asm("r6");
                    position = origin;
                    position.x += lbl_8020D518[0];
                    position.y += lbl_8020D518[0];
                    *(Vector *)(effect + 0x128) = position;
                    sub = effect + 0x114;
                    *(float *)(sub + 0x2C) = lbl_8020D51C[0];
                    *(float *)(effect + 0x98) = lbl_8020D520[0];
                    *(float *)(sub + 0x1C) = lbl_8020D534[0];
                    *(unsigned int *)(effect + 0x22C) |= 0x40000;
                    *(short *)(e + 0x9E) = 30;
                    *(void **)(e + 0x15C) = effect;
                    fn_80129D10(0, 0xAC);
                }
            }
            *(unsigned int *)(input + 0x14) = 0;
            *(unsigned int *)(input + 0x10) = 0;
            *(unsigned int *)(input + 0x1C) = 0;
            *(unsigned int *)(input + 0x20) = 0;
            *(unsigned int *)(input + 0x18) = 0;
        }
        break;
    }
}

void fn_80198C6C(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_8009F844(int);
    extern int fn_80129D10(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FC5E0(int);
    unsigned char *e = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *tracked = 0;
    unsigned char *actor;
    unsigned char *context;
    /* Keep the flag-clear temporary in the original volatile register. */
    register unsigned int flags asm("r9");

    switch (e[0x92]) {
    case 0:
        actor = fn_8009F3C4(-1, 0x6B707, 0x38, 0, 0.0f, 255,
            0.0f, *(float *)(player + 0x188) + 270.0f,
            *(float *)(player + 0x18C) - 50.0f, 0x202, 255, 0);
        if (actor) {
            *(unsigned int *)(actor + 0x178) |= 0x10000;
            *(short *)(actor + 0xA2) = 1;
            *(unsigned int *)(actor + 0x2C4) |= 0x40000;
            *(unsigned int *)(actor + 0x7A8) &= ~1U;
            *(float *)(actor + 0x184) = 300.0f;
            *(short *)(e + 0x1A0) = *(short *)(actor + 0x98);
            *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xD0) |= 0x1000;
        }
        actor = fn_8009F3C4(-1, 0x6B707, 0x38, 0, 0.0f, 255,
            0.0f, *(float *)(player + 0x188) + 400.0f,
            *(float *)(player + 0x18C) + 500.0f, 0x202, 255, 0);
        if (actor) {
            *(unsigned int *)(actor + 0x178) |= 0x10000;
            *(short *)(actor + 0xA2) = 1;
            *(unsigned int *)(actor + 0x2C4) |= 0x40000;
            *(unsigned int *)(actor + 0x7A8) &= ~1U;
            *(float *)(actor + 0x184) = 800.0f;
            *(short *)(e + 0x1A2) = *(short *)(actor + 0x98);
            *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xD0) |= 0x1000;
        }
        *(short *)(e + 0xA0) = 0;
        ++e[0x92];
        break;
    case 1:
        actor = fn_8009F844(0);
        if (!actor) {
            ++e[0x91];
            break;
        }
        if (*(short *)(e + 0x1A0) != -1) {
            tracked = *(unsigned char **)(lbl_803381B0 + 4) + *(short *)(e + 0x1A0) * 0x1270;
            if (!(*(unsigned int *)(tracked + 0x8C) & 1)) {
                *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02800000;
                if (*(short *)(e + 0xA0) == 1 || *(short *)(e + 0xA0) == 5 ||
                    *(short *)(e + 0xA0) == 9 || *(short *)(e + 0xA0) == 13) {
                    if (*(short *)(e + 0xA0) == 1) {
                        fn_80129D10(0, 0x86);
                    }
                    fn_800E28FC(0x14000000, 0, -1, 4, 0);
                }
                ++*(short *)(e + 0xA0);
            }
            if (*(short *)(e + 0xA0) > 35) {
                context = lbl_803381B0;
                *(short *)(e + 0x1A0) = -1;
                flags = *(unsigned int *)(context + 0xA80);
                flags &= ~0x02000000U;
                flags &= ~0x00800000U;
                *(unsigned int *)(context + 0xA80) = flags;
            }
            if (actor[0x90] == 1) {
                *(unsigned int *)(actor + 0x8C) |= 0x18000;
                fn_800FE8C0(actor, 6, 0);
                fn_800E348C(actor, 0, 0, 1, 15);
                *(short *)(actor + 0x832) = 150;
                *(short *)(actor + 0xFAC) = 500;
                *(float *)(actor + 0x194) = 3.1415927f;
                *(float *)(actor + 0x2EC) = 3.1415927f;
            }
        }
        if (*(short *)(e + 0x1A2) != -1) {
            tracked = *(unsigned char **)(lbl_803381B0 + 4) + *(short *)(e + 0x1A2) * 0x1270;
            if (!(*(unsigned int *)(tracked + 0x8C) & 1)) {
                *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02800000;
                if (*(short *)(e + 0xA2) == 1 || *(short *)(e + 0xA2) == 5 ||
                    *(short *)(e + 0xA2) == 9 || *(short *)(e + 0xA2) == 13) {
                    /* The original tests the first timer for this sound. */
                    if (*(short *)(e + 0xA0) == 1) {
                        fn_80129D10(0, 0x86);
                    }
                    fn_800E28FC(0x14000000, 0, -1, 4, 0);
                }
                ++*(short *)(e + 0xA2);
            }
            if (*(short *)(e + 0xA2) > 35) {
                context = lbl_803381B0;
                *(short *)(e + 0x1A2) = -1;
                flags = *(unsigned int *)(context + 0xA80);
                flags &= ~0x02000000U;
                flags &= ~0x00800000U;
                *(unsigned int *)(context + 0xA80) = flags;
            }
            *(short *)(actor + 0x832) = 150;
            *(short *)(actor + 0xFAC) = 500;
            if (actor[0x90] == 1) {
                *(unsigned int *)(actor + 0x8C) |= 0x18000;
                fn_800FE8C0(actor, 6, 0);
                fn_800E348C(actor, 0, 0, 1, 15);
                *(short *)(actor + 0x832) = 150;
                *(short *)(actor + 0xFAC) = 500;
                *(float *)(actor + 0x194) = 3.1415927f;
                *(float *)(actor + 0x2EC) = 3.1415927f;
            }
        }
        if (actor[0x90] == 3) {
            break;
        }
        if (actor[0x90] == 1) {
            *(unsigned int *)(actor + 0x8C) |= 0x18000;
            fn_800FE8C0(actor, 6, 0);
            fn_800E348C(actor, 0, 0, 1, 15);
            *(float *)(actor + 0x194) = 3.1415927f;
            *(float *)(actor + 0x2EC) = 3.1415927f;
        }
        break;
    case 2:
        if (!fn_8009F844(0)) {
            ++e[0x91];
        }
        break;
    }
    fn_800FC5E0(0);
}

void fn_8019910C(void* event)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_8024A5B8[])(void*);

    if (*(unsigned int*)(lbl_803381B0 + 0x104) & 0x04000000) {
        *(unsigned int*)((unsigned char*)event + 0x8C) = 0;
    } else {
        lbl_8024A5B8[((unsigned char*)event)[0x90]](event);
    }
}

void fn_80199160(void* event)
{
    ((unsigned char*)event)[0x90] = 1;
}

void fn_8019916C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    typedef struct { float x, y, z; } Vector;
    extern const Vector lbl_8020D558;
    extern const float lbl_8020D564[], lbl_8020D568[], lbl_8020D56C[];
    extern const float lbl_8020D570[], lbl_8020D574[], lbl_8020D578[], lbl_8020D57C[];
    extern void *fn_8009F844(int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_80199694(void *);
    extern void fn_801AF594(int);
    extern void fn_800E2A5C(int);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_80189B14(void);
    extern void fn_801999EC(void *);
    extern void fn_80199B5C(void *);
    extern void fn_800A39E0(unsigned char *);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    /* Copy the original vector word without violating float aliasing. */
    register unsigned int hint asm("r7") = ({ unsigned int word; __builtin_memcpy(&word, &lbl_8020D558.x, sizeof(word)); word; });
    Vector position = lbl_8020D558;
    unsigned char *e = event;
    register unsigned char *initial_context asm("r11") = lbl_803381B0;
    unsigned char *context = initial_context;
    unsigned char *player = lbl_802C6280;
    float delta = lbl_8020D564[0];
    unsigned int *bits = (initial_context = (void *)((char *)initial_context + 0x50000), (unsigned int *)(initial_context - 0x3D20));
    unsigned char *actor = 0;
    unsigned char *effect = 0;
    unsigned char *next_context;
    register unsigned int actor_flags asm("r0");
    register unsigned char *setup_context asm("r11");
    register unsigned char *flags_context asm("r9");
    register unsigned char *effect_context asm("r11");
    struct ResetFloats {
        unsigned char pad0[0x194];
        float field194;
        unsigned char pad1[0x154];
        float field2EC;
    };
    unsigned char *entry;
    int i;

    switch (e[0x91]) {
    case 0:
        actor = fn_8009F844(0);
        if (!actor) break;
        delta = *(float *)(actor + 0x68) - *(float *)(player + 0x68);
        if (delta < lbl_8020D564[0]) delta = -delta;
        if (delta < lbl_8020D568[0] && delta > lbl_8020D56C[0]) {
            actor[0x91] = 2;
            actor[0x90] = 1;
            actor[0x92] = 1;
            actor[0x93] = 1;
            fn_800FE8C0(actor, 6, 0);
            fn_800E348C(actor, 0, 0, 1, 5);
            *(float *)(actor + 0x104) = lbl_8020D570[0];
            *(float *)(player + 0x104) = lbl_8020D574[0];
            fn_800FE8C0(player, 6, 0);
            ((struct ResetFloats *)player)->field194 = lbl_8020D564[0];
            ((struct ResetFloats *)player)->field2EC = lbl_8020D564[0];
            ((struct ResetFloats *)actor)->field194 = lbl_8020D578[0];
            ((struct ResetFloats *)actor)->field2EC = lbl_8020D578[0];
            setup_context = lbl_803381B0;
            *(unsigned int *)(setup_context + 0xA70) |= 0x08000000;
            *(unsigned int *)(setup_context + 0xA80) |= 0x02000000;
            *(short *)(e + 0xA0) = fn_800E28FC(0x04000000, 0, 255, 20, 0);
            ++e[0x91];
        }
        break;
    case 1:
        *(unsigned int *)(context + 0xA80) |= 0x00800000;
        if ((*(short *)(e + 0x9E))++ > 20) {
            *(unsigned int *)(context + 0xA80) &= ~0x02000000U;
            fn_800E348C(player, 0x37, 0, 1, 0);
            *(float *)(player + 0x188) = *(float *)(player + 0x2D4);
            *(float *)(player + 0x64) = *(float *)(player + 0x2D4);
            *(float *)(player + 0x1A0) = *(float *)(player + 0x2D4);
            fn_80199694(e);
            if (*(short *)(e + 0x9E) > 30) {
                actor = fn_8009F844(0);
                if (actor) {
                    fn_801AF594(0);
                    *(short *)(actor + 0xFAC) = 800;
                    fn_800E2A5C(*(short *)(e + 0xA0));
                    fn_800E28FC(0x14000000, 255, 0, 30, 0);
                    fn_800FE8C0(player, 1, 0);
                    *(short *)(e + 0x9E) = 0;
                    ++e[0x91];
                    *(float *)(player + 0x7EC) = delta;
                    *(float *)(player + 0x188) = *(float *)(player + 0x2D4);
                    flags_context = lbl_803381B0;
                    *(unsigned int *)(flags_context + 0xA80) &= ~0x02000000U;
                    *(unsigned int *)(flags_context + 0xA80) &= ~0x00800000U;
                }
            }
        }
        break;
    case 2:
        if ((*(short *)(e + 0x9E))++ > 30) {
            actor = fn_8009F844(0);
            if (actor) {
                actor_flags = *(unsigned int *)(actor + 0x2C4);
                next_context = lbl_803381B0;
                actor_flags |= 0x40000;
                *(unsigned int *)(actor + 0x2C4) = actor_flags;
                *(unsigned int *)(player + 0x2C4) |= 0x40000;
                *(unsigned int *)(*(unsigned char **)next_context + 0x2C4) |= 0x40000;
                *(unsigned int *)(next_context + 0xA98) |= 0x200;
                *(unsigned int *)(next_context + 0xA98) |= 0x240000;
                effect = fn_800C5228(0x63, 0, (float *)&position, 0x400);
                if (effect) {
                    effect_context = lbl_803381B0;
                    *(float *)(effect + 0x98) = lbl_8020D57C[0];
                    *(void **)(effect_context + 0x52488) = effect;
                }
                ++e[0x91];
            }
        }
        break;
    case 3:
        if (!player[0x10E4]) fn_80189B14();
        fn_80199694(e);
        fn_801999EC(e);
        fn_80199B5C(e);
        for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
            if ((bits[i >> 5] >> (i & 31)) & 1) {
                entry = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
                if ((*(unsigned short *)(entry + 0x222) != 0x122 &&
                     *(unsigned short *)(entry + 0x222) != 0x11F &&
                     *(unsigned short *)(entry + 0x222) != 0x63) ||
                     !(*(float *)(entry + 0x98) >= lbl_8020D57C[0])) {
                    *(unsigned int *)(entry + 0x22C) |= 0x40000;
                }
            }
        }
        break;
    case 4: {
        register unsigned char *loop_context asm("r10");
        i = 0;
        if (i < *(unsigned int *)(context + 0x44)) {
            loop_context = context;
            do {
            if ((bits[i >> 5] >> (i & 31)) & 1) {
                entry = *(unsigned char **)(loop_context + 0x10) + i * 0x388;
                if ((*(unsigned short *)(entry + 0x222) != 0x122 &&
                     *(unsigned short *)(entry + 0x222) != 0x11F &&
                     *(unsigned short *)(entry + 0x222) != 0x63) ||
                     !(*(float *)(entry + 0x98) >= lbl_8020D57C[0])) {
                    *(unsigned int *)(entry + 0x22C) &= ~0x40000U;
                }
            }
                ++i;
            } while (i < *(unsigned int *)(loop_context + 0x44));
        }
        *(unsigned int *)(context + 0xA88) |= 0x00200000;
        *(float *)(player + 0x104) = lbl_8020D574[0];
        *(unsigned int *)(context + 0xA80) &= ~0x02000000U;
        *(unsigned int *)(context + 0xA80) &= ~0x00800000U;
        actor = fn_8009F844(0);
        if (actor) fn_800A39E0(actor);
        {
            register int zero asm("r0") = 0;
            *(short *)(actor + 0x1050) = zero;
            *(short *)(actor + 0x1054) = zero;
            actor[0x1041] = zero;
            actor[0x830] = zero;
        }
        fn_8018A744(e, 0);
        *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x08000000U;
        fn_8019CF9C(e);
        break;
    }
    }
}

void fn_80199694(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F844(int);
    extern void *fn_8019D610(void *, int);
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern float fn_800E91BC(void *, void *);
    typedef struct { float x, y, z; } Vector;
    extern const Vector lbl_8020D558;
    extern const float lbl_8020D580[], lbl_8020D584[], lbl_8020D588[], lbl_8020D58C[];
    Vector position;
    unsigned char *e = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *pool = *(unsigned char **)(context + 0x18);
    unsigned char *state = context + 0xDF20;
    Vector origin;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    unsigned char *setup_context;
    unsigned char *next_context;
    unsigned char *context2;
    unsigned char *context3;
    unsigned char *flags_context;
    float delta = lbl_8020D580[0];

    origin = lbl_8020D558;
    switch (e[0xCE]) {
    case 0:
        actor = fn_8009F844(0);
        if (actor) {
            setup_context = lbl_803381B0;
            delta = *(float *)(player + 0x18C) - *(float *)(actor + 0x18C);
            *(unsigned int *)(setup_context + 0xA78) |= 0x08000000;
            *(float *)(setup_context + 0x1C00) = *(float *)(setup_context + 0x1BFC) = lbl_8020D584[0];
            actor = fn_8019D610(*(void **)(player + 0x84), 1);
            position = *(Vector *)(actor + 0xA0);
            fn_80003480();
            next_context = lbl_803381B0;
            *(Vector *)(next_context + 0x1AF4) = position;
            *(Vector *)(next_context + 0x1B00) = position;
            *(float *)(next_context + 0x1AFC) = position.z - delta * lbl_8020D588[0];
            *(float *)(next_context + 0x1B08) = position.z - delta * lbl_8020D588[0];
            *(float *)(next_context + 0x1B28) = lbl_8020D58C[0];
            fn_800050EC(0, 0, 0);
            flags_context = lbl_803381B0;
            *(unsigned int *)(flags_context + 0xA98) |= 0x100;
            *(unsigned int *)state |= 1;
            *(Vector *)(state + 4) = origin;
            *(unsigned int *)(flags_context + 0xA80) |= 0x8000;
            ++e[0xCE];
        }
        break;
    case 1:
        ++e[0xCE];
        break;
    case 2:
        actor = fn_8019D610(*(void **)(player + 0x84), 1);
        position = *(Vector *)(actor + 0xA0);
        fn_80003480();
        context2 = lbl_803381B0;
        *(Vector *)(context2 + 0x1AF4) = position;
        *(Vector *)(context2 + 0x1B00) = position;
        *(float *)(context2 + 0x1AFC) = position.z - delta;
        *(float *)(context2 + 0x1B08) = position.z - delta;
        *(float *)(context2 + 0x1B28) = lbl_8020D58C[0];
        if (e[0x91] > 2) {
            ++e[0xCE];
            fn_800050EC(0, 0, 1);
        }
        /* Fall through to update the tracked actor position. */
    case 3:
        actor = fn_8009F844(0);
        if (actor) {
            delta = *(float *)(player + 0x18C) - *(float *)(actor + 0x18C);
            actor = fn_8019D610(*(void **)(player + 0x84), 1);
            position = *(Vector *)(actor + 0xA0);
            context3 = lbl_803381B0;
            *(Vector *)(context3 + 0x1AF4) = position;
            *(Vector *)(context3 + 0x1B00) = position;
            *(float *)(context3 + 0x1AFC) = position.z - delta * lbl_8020D588[0];
            *(float *)(context3 + 0x1B08) = position.z - delta * lbl_8020D588[0];
        }
        break;
    }
    *(float *)(pool + 0x18) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
}

void fn_801999EC(void *event)
{
    extern void *memset_like();
    extern void *fn_800C5228(int, int, float *, int);
    extern const float lbl_8020D590[];
    extern const float lbl_8020D594[];
    extern const float lbl_8020D598[];
    typedef struct { float x, y, z; } Vector;
    Vector origin;
    Vector position;
    Vector *origin_pointer;
    Vector *position_pointer;
    register Vector *argument asm("r3");
    register unsigned char *e = event;
    struct Effect {
        unsigned char pad0[0x98];
        float scale;
        unsigned char pad1[0x228 - 0x9C];
        float value;
        unsigned int flags;
    };
    struct Effect *effect;

    argument = &origin;
    origin_pointer = argument;
    memset_like(argument, 0, 12);
    argument = &position;
    position_pointer = argument;
    memset_like(argument, 0, 12);
    if (--*(short *)(e + 0x9E) < 0) {
        {
            unsigned int x = *(unsigned int *)&origin;
            unsigned int y = ((unsigned int *)origin_pointer)[1];
            unsigned int z = ((unsigned int *)origin_pointer)[2];
            *(unsigned int *)&position = x;
            ((unsigned int *)position_pointer)[1] = y;
            ((unsigned int *)position_pointer)[2] = z;
        }
        position.x += lbl_8020D590[0];
        position.y += lbl_8020D590[0];
        effect = fn_800C5228(0x14E, 0, (float *)position_pointer, 3);
        if (effect) {
            effect->value = lbl_8020D594[0];
            effect->scale = lbl_8020D598[0];
            effect->flags |= 0x40000;
            *(short *)(e + 0x9E) = 60;
        }
    }
    if (*(short *)(e + 0x9E) == 30) {
        {
            unsigned int x = *(unsigned int *)&origin;
            unsigned int y = ((unsigned int *)origin_pointer)[1];
            unsigned int z = ((unsigned int *)origin_pointer)[2];
            *(unsigned int *)&position = x;
            ((unsigned int *)position_pointer)[1] = y;
            ((unsigned int *)position_pointer)[2] = z;
        }
        position.x += lbl_8020D590[0];
        position.y += lbl_8020D590[0];
        effect = fn_800C5228(0x14F, 0, (float *)position_pointer, 3);
        if (effect) {
            effect->scale = lbl_8020D598[0];
            effect->value = lbl_8020D594[0];
            effect->flags |= 0x40000;
        }
    }
}

void fn_80199B5C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E940[];
    extern const float lbl_8020D59C[], lbl_8020D5A0[], lbl_8020D5A4[];
    extern void *fn_8009F844(int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800A23F8(void *, void (*)(void *, int), int, unsigned int, float);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_80199E94(void *, int);
    unsigned char *e = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *sub = player + 0x5E8;
    unsigned char *input = lbl_8026E940;
    unsigned char *actor = 0;

    switch (e[0x92]) {
    case 0:
        *(unsigned int *)(input + 0x14) = 0;
        *(unsigned int *)(input + 0x10) = 0;
        *(unsigned int *)(input + 0x1C) = 0;
        *(unsigned int *)(input + 0x20) = 0;
        *(unsigned int *)(input + 0x18) &= 0xC00;
        actor = fn_8009F844(0);
        if (actor) {
            *(short *)(actor + 0xFAC) = 800;
            if (actor[0x90] == 1) {
                fn_800FE8C0(actor, 6, 0);
                fn_800E348C(actor, 0, 0, 1, 5);
            }
            fn_800A23F8(actor, fn_80199E94, 12000, 400, lbl_8020D59C[0]);
            *(float *)(player + 0x194) += fn_800E9358(player + 0x184, actor + 0x184,
                *(float *)(player + 0x194), lbl_8020D5A0[0]);
        }
        if (*(short *)(sub + 0x100) > 0) {
            ++*(short *)(e + 0xA2);
        }
        if (*(short *)(e + 0xA2) > 3) {
            fn_80199E94(actor, 0x122);
            ++e[0x92];
        }
        break;
    case 1:
        *(unsigned int *)(input + 0x14) = 0;
        *(unsigned int *)(input + 0x10) = 0;
        *(unsigned int *)(input + 0x1C) = 0;
        *(unsigned int *)(input + 0x20) = 0;
        *(unsigned int *)(input + 0x18) &= 0xC00;
        actor = fn_8009F844(0);
        if (actor) {
            *(short *)(actor + 0xFAC) = 800;
            *(unsigned int *)(actor + 0x8C) |= 0x8000;
            if ((*(unsigned int *)(actor + 0x90) & 0xFFFF0000) != 0x010A0000) {
                fn_800FE8C0(actor, 1, 10);
            }
            fn_800A23F8(actor, fn_80199E94, 12000, 200, lbl_8020D59C[0]);
            *(float *)(player + 0x194) += fn_800E9358(player + 0x184, actor + 0x184,
                *(float *)(player + 0x194), lbl_8020D5A0[0]);
        }
        if (*(short *)(player + 0x6E8)) {
            fn_800FE8C0(player, 1, 11);
            *(float *)(player + 0x104) = lbl_8020D5A4[0];
            *(short *)(e + 0xA0) = 0;
            ++e[0x92];
        }
        break;
    case 2:
        if (++*(short *)(e + 0xA0) == 20 || *(short *)(e + 0xA0) == 24 ||
            *(short *)(e + 0xA0) == 28 || *(short *)(e + 0xA0) == 32) {
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        if (player[0x92] == 1 && *(short *)(player + 0xD4) > 15) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02800000;
            *(short *)(e + 0xA0) = 40;
            ++e[0x92];
        }
        actor = fn_8009F844(0);
        if (actor && (*(unsigned int *)(actor + 0x90) & 0xFFFF0000) != 0x010A0000) {
            fn_800FE8C0(actor, 1, 10);
        }
        break;
    case 3:
        if (--*(short *)(e + 0xA0) < 0) {
            ++e[0x92];
        }
        break;
    case 4:
        if (*(unsigned int *)(input + 0x14)) {
            ++e[0x91];
        }
        break;
    }
}

void fn_80199E94(void *event, int id)
{
    extern void fn_800A3B84(void *);
    extern void *fn_800C503C(int, int, void *, int);
    typedef struct { signed char values[10]; } JointTable;
    extern const JointTable lbl_8020D5A8[];
    extern const float lbl_8020D5B4[], lbl_8020D5B8[], lbl_8020D5BC[], lbl_8020D5C0[];
    extern const float lbl_8020D5C4[], lbl_8020D5C8[], lbl_8020D5CC[], lbl_8020D5D0[];
    JointTable table = lbl_8020D5A8[0];
    unsigned char *actor = event;
    unsigned char *effect;
    int i = 0;
    int joint = table.values[0];

    fn_800A3B84(actor);
    while (table.values[i] >= 0) {
        effect = fn_800C503C(id, 4, *(void **)(actor + 0x84), joint);
        ((void **)(actor + 0x8B4))[i] = effect;
        if (effect) {
            if (joint == 4) {
                *(float *)(effect + 0x44) = lbl_8020D5B4[0];
                *(float *)(effect + 0x48) = lbl_8020D5B8[0];
                *(float *)(effect + 0x98) = lbl_8020D5BC[0];
            } else if (joint == 2) {
                *(float *)(effect + 0x44) = lbl_8020D5B8[0];
                *(float *)(effect + 0x98) = lbl_8020D5C0[0];
            } else if (joint == 1) {
                *(float *)(effect + 0x44) = lbl_8020D5C4[0];
                *(float *)(effect + 0x98) = lbl_8020D5C8[0];
            } else {
                *(float *)(effect + 0x98) = lbl_8020D5CC[0];
            }
            if (actor[0x94] == 8) *(float *)(effect + 0x98) *= lbl_8020D5D0[0];
        }
        ++i;
        joint = table.values[i];
    }
}

extern void (*lbl_8024A5C0[])(void*);

void fn_8019A01C(void* event)
{
    lbl_8024A5C0[((unsigned char*)event)[0x90]](event);
}

void fn_8019A054(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    typedef struct { float x, y, z; } Vector;
    extern const Vector lbl_8020D5D8;
    extern const float lbl_8020D5E4[], lbl_8020D5E8[], lbl_8020D5EC[];
    extern const float lbl_8020D5F0[], lbl_8020D5F4[], lbl_8020D5F8[];
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_800A0094(int, unsigned int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_801AF594(int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8019A968(void);
    extern void fn_800FE8C0(void *, int, int);
    Vector position = lbl_8020D5D8;
    unsigned char *e = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor;
    unsigned char *first_actor;
    unsigned char *next_context;
    unsigned char *effect_context;
    unsigned char *sub;
    unsigned char *player_sub;
    unsigned char *effect;

    *(unsigned int *)(context + 0xA80) |= 0x1000;
    switch (e[0x91]) {
    case 0:
        fn_8012A1C0(0);
        ++e[0x91];
    case 1:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 6);
            ++e[0x91];
        }
        break;
    case 2:
        *(float *)(player + 0x194) = lbl_8020D5E4[0];
        *(float *)(player + 0x2EC) = lbl_8020D5E4[0];
        *(unsigned int *)(context + 0xA70) |= 0x08000000;
        *(unsigned int *)(player + 0x2C4) |= 0x40000;
        first_actor = *(unsigned char **)context;
        *(unsigned int *)(first_actor + 0x2C4) |= 0x40000;
        player_sub = *(unsigned char **)(player + 0x774);
        *(unsigned int *)(player_sub + 0xD0) |= 0x1000;
        fn_800A0094(0x11D, 6);
        fn_800A0094(0x120, 2);
        fn_800A0094(0x126, 2);
        fn_800A0094(0x107, 6);
        *(int *)(e + 0x198) = fn_800E28FC(0x04000000, 0, 255, 20, 0);
        fn_801AF594(4);
        actor = fn_8009F3C4(-1, 0x6B707, 0x4C, 0, lbl_8020D5F0[0], 255,
            lbl_8020D5F4[0], *(float *)(player + 0x188) - lbl_8020D5E8[0],
            *(float *)(player + 0x18C) + lbl_8020D5EC[0], 0x100511, 255, 0);
        *(void **)(e + 0xD8) = actor;
        if (actor) {
            *(unsigned int *)(actor + 0x178) |= 0x10000;
            *(unsigned int *)(actor + 0x2C4) |= 0x40000;
            *(unsigned int *)(actor + 0x8C) |= 0x10000;
            sub = *(unsigned char **)(actor + 0x774);
            if (sub) {
                *(unsigned int *)(sub + 0xD0) |= 0x1000;
            }
            *(unsigned short *)(e + 0x9C) = *(unsigned short *)(actor + 0xFAC);
        }
        effect = fn_800C5228(0x11D, 0, (float *)&position, 0x400);
        if (effect) {
            effect_context = lbl_803381B0;
            *(float *)(effect + 0x98) = lbl_8020D5F8[0];
            *(unsigned int *)(effect_context + 0xDF20) &= ~6U;
            *(unsigned int *)(effect + 0x22C) |= 0x20000;
            *(void **)(e + 0x158) = effect;
        }
        next_context = lbl_803381B0;
        *(unsigned int *)(next_context + 0xA98) |= 0x200200;
        *(unsigned int *)(next_context + 0xA70) |= 0x110;
        fn_8019A968();
        *(unsigned int *)(lbl_803381B0 + 0xF4) &= ~0x60U;
        fn_8019A968();
        fn_800FE8C0(e, ++e[0x90], 0);
        break;
    }
}

void fn_8019A308(void* event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char* lbl_803381B0;
    extern void fn_8019A968(void);
    extern void fn_800FE8C0(void*, int, int);
    unsigned char* player = lbl_802C6280;

    fn_8019A968();
    *(unsigned int*)(lbl_803381B0 + 0xA98) &= ~0x100;
    *(float*)(player + 0x194) = 0.0f;
    *(float*)(player + 0x2EC) = 0.0f;
    fn_800FE8C0(event, 3, 0);
}

void fn_8019A36C(void* event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char* lbl_803381B0;
    extern void fn_8019A968(void);
    extern void fn_801AF594(int);
    extern void fn_800FE8C0(void*, int, int);
    unsigned char* player = lbl_802C6280;

    unsigned char* context;
    unsigned char* next_context;

    fn_8019A968();
    context = lbl_803381B0;
    *(unsigned int*)(context + 0xA98) &= ~0x100;
    *(unsigned int*)(context + 0xA88) |= 0x200000;
    fn_801AF594(5);
    next_context = lbl_803381B0;
    *(float*)(player + 0x194) = 0.0f;
    *(float*)(player + 0x2EC) = 0.0f;
    *(float*)(next_context + 0x52478) = 1.0f;
    *(unsigned int*)(next_context + 0xF4) |= 0x60;
    fn_800FE8C0(event, 5, 0);
}

void fn_8019A404(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020D608[];
    extern void fn_8019A968(void);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8019CAC0(void *);
    extern void fn_80003568(void);
    extern void fn_8018A744(void *, int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8019CF9C(void *);
    unsigned char *e = event;
    register unsigned char *context asm("r10") = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned int *bits = (unsigned int *)(context + 0x4C2E0);
    unsigned char **actors;
    register unsigned char *scene_values asm("r10");
    unsigned char *setup_context;
    unsigned char *next_context;
    unsigned char *final_context;
    register unsigned char **list asm("r7");
    unsigned char *actor;
    unsigned char *sub;
    short i;

    switch (e[0x91]) {
    case 0:
        actors = (unsigned char **)(e + 0xD8);
        for (i = 0; i < *(unsigned int *)(context + 0x44); ++i) {
            if ((bits[i >> 5] >> (i & 31)) & 1) {
                actor = *(unsigned char **)(context + 0x10) + i * 0x388;
                if (*(unsigned short *)(actor + 0x222) != 0x11D) {
                    *(unsigned int *)(actor + 0x22C) &= ~0x40000U;
                }
            }
        }
        fn_8019A968();
        setup_context = lbl_803381B0;
        *(unsigned int *)(setup_context + 0xA98) &= ~0x200000U;
        *(unsigned int *)(setup_context + 0x104) |= 0x4000000U;
        *(unsigned int *)(setup_context + 0xA98) &= ~0x300U;
        *(int *)(e + 0x198) = fn_800E28FC(0x04000000, 255, 0, 10, 0);
        fn_8019CAC0(*(void **)(e + 0x158));
        next_context = lbl_803381B0;
        *(unsigned int *)(next_context + 0xA88) |= 0x200000U;
        scene_values = next_context + 0x50000;
        *(float *)(scene_values + 0x2478) = lbl_8020D608[0];
        *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
        actor = *(unsigned char **)next_context;
        *(unsigned int *)(actor + 0x2C4) &= ~0x40000U;
        sub = *(unsigned char **)(player + 0x774);
        *(unsigned int *)(sub + 0xD0) &= ~0x1000U;
        list = actors;
        for (i = 0; i < 4; ++i) {
            actor = list[i];
            if (actor && (*(unsigned int *)(actor + 0x8C) & 1)) {
                *(unsigned int *)(actor + 0x2C4) &= ~0x40000U;
                sub = *(unsigned char **)(actor + 0x774);
                if (sub) {
                    *(unsigned int *)(sub + 0xD0) &= ~0x1000U;
                }
            }
        }
        *(unsigned int *)(lbl_803381B0 + 0xF4) |= 0x60;
        fn_80003568();
        final_context = lbl_803381B0;
        *(unsigned int *)(final_context + 0xA70) &= ~0x10U;
        *(unsigned int *)(final_context + 0xA70) &= ~0x100U;
        *(unsigned int *)(final_context + 0xA8C) &= ~0x20000U;
        *(unsigned int *)(final_context + 0xA8C) &= ~0x100000U;
        fn_8018A744(e, 0);
        *(unsigned int *)(lbl_803381B0 + 0xDF20) |= 6;
        fn_8012A1C0(0);
        ++e[0x91];
    case 1:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}

void fn_8019A63C(void *event, int mode)
{
    extern void *memset_like();
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void fn_8019D768(float *, float *);
    extern void *fn_800C5228(int, int, float *, int);
    extern int fn_80129D10(int, int);
    typedef struct { float x, y, z; } Vector;
    typedef struct {
        unsigned char pad[0x98];
        float value98;
    } EffectFields;
    typedef struct {
        unsigned char pad[0x1C];
        float value1C;
        unsigned char pad20[0xC];
        float value2C;
    } EffectSub;
    Vector origin;
    Vector position;
    Vector projected;
    unsigned char *e = event;
    Vector *origin_pointer = &origin;
    Vector *position_pointer = &position;
    unsigned char *first = 0;
    unsigned char *second = 0;
    unsigned char *sub;
    unsigned char *player;
    unsigned char *second_sub;

    memset_like(origin_pointer, 0, 12);
    memset_like(position_pointer, 0, 12);
    player = lbl_802C6280;
    if (--*(short *)(e + 0xA2) < 0) {
        position = *(Vector *)(player + 0x19C);
        position.y += 50.0f;
        projected = position;
        fn_8019D768((float *)&projected, (float *)&position);
        if (mode != 0x80 && (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x1000000)) {
            switch (mode) {
            case 0:
                first = fn_800C5228(0xC4, 0x28, (float *)&position, 3);
                break;
            case 1:
                first = fn_800C5228(0xC5, 0x28, (float *)&position, 3);
                break;
            case 2:
                first = fn_800C5228(0xC3, 0x28, (float *)&position, 3);
                break;
            }
        } else {
            second = fn_800C5228(0xF1, 0x28, (float *)&position, 3);
            first = fn_800C5228(0xF0, 0x28, (float *)&position, 3);
        }
        if (first) {
            origin.y = position.y;
            position = origin;
            position.x += 128.0f;
            position.y = 100.0f;
            *(Vector *)(first + 0x128) = position;
            sub = first + 0x114;
            ((EffectSub *)sub)->value2C = 30.0f;
            ((EffectFields *)first)->value98 = 0.3f;
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x1000000) {
                ((EffectSub *)sub)->value1C = 2.0f;
            } else {
                ((EffectSub *)sub)->value1C = 1.0f;
            }
            *(short *)(e + 0xA2) = 30;
            *(unsigned int *)(first + 0x22C) |= 0x40000;
            fn_80129D10(0, 0xAC);
            if (mode == 0x80) {
                ((EffectSub *)sub)->value1C = 1.0f;
            }
        }
        if (second) {
            origin.y = position.y;
            position = origin;
            position.x += 88.0f;
            position.y = 100.0f;
            *(Vector *)(second + 0x128) = position;
            second_sub = second + 0x114;
            ((EffectSub *)second_sub)->value2C = 30.0f;
            /* The original also writes this field through the first effect. */
            ((EffectFields *)first)->value98 = 0.3f;
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x1000000) {
                ((EffectSub *)second_sub)->value1C = 2.0f;
            } else {
                ((EffectSub *)second_sub)->value1C = 1.0f;
            }
            *(short *)(e + 0xA2) = 30;
            *(unsigned int *)(second + 0x22C) |= 0x40000;
            if (mode == 0x80) {
                *(unsigned int *)(second + 0xD0) |= 2;
                ((EffectSub *)second_sub)->value1C = 1.0f;
            }
        }
    }
}

void fn_8019A968(void) {
    extern unsigned char lbl_8026E940[];
    unsigned char* input = lbl_8026E940;
    *(unsigned int*)(input + 0x14) = 0;
    *(unsigned int*)(input + 0x18) = 0;
}

void fn_8019A980(int unused)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FC5E0(int);
    unsigned int *bits = (unsigned int *)(lbl_803381B0 + 0x4C2E0);
    typedef struct {
        unsigned char pad[0x22C];
        unsigned int flags;
    } ObjectFlags;
    typedef struct {
        unsigned char pad[0x2C4];
        unsigned int flags;
    } ActorFlags;
    unsigned char *entry;
    int i;

    fn_800FC5E0(0);
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
        if ((bits[i >> 5] >> (i & 31)) & 1) {
            entry = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
            if (*(unsigned short *)(entry + 0x222) != 0x11D)
                ((ObjectFlags *)entry)->flags |= 0x40000;
        }
    }
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x3C); ++i) {
        entry = *(unsigned char **)(lbl_803381B0 + 8) + i * 0xA88;
        if (*(unsigned int *)(entry + 0x8C) & 1) {
            if (entry[0x94] == 1 || entry[0x94] == 9 || entry[0x94] == 10 ||
                entry[0x94] == 11 || entry[0x94] == 0x65)
                ((ActorFlags *)entry)->flags |= 0x40000;
        }
    }
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x38); ++i) {
        entry = *(unsigned char **)(lbl_803381B0 + 4) + i * 0x1270;
        if (*(unsigned int *)(entry + 0x8C) & 1) {
            if (entry[0x94] == 0xE0 || entry[0x94] == 0x52)
                ((ActorFlags *)entry)->flags |= 0x40000;
        }
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x01000000)
        *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x100;
    else
        *(unsigned int *)(lbl_803381B0 + 0xA98) &= ~0x100U;
}

void fn_8019AB3C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E940[];
    extern const float lbl_8020D62C[], lbl_8020D630[];
    extern void fn_8019A980(int);
    extern void fn_8019A968(void);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129D10(int, int);
    extern void fn_8019CAC0(void *);
    extern void fn_8019A63C(void *, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned char *e = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(e + 0xD8);
    unsigned char *input = lbl_8026E940;
    unsigned char *context;
    float scale;

    fn_8019A980(0);
    context = lbl_803381B0;
    if (!(*(unsigned int *)(context + 0xAA4) & 0x01C00000)) {
        scale = lbl_8020D62C[0];
    } else {
        scale = lbl_8020D630[0];
    }
    *(float *)(context + 0x1BB4) = scale;
    *(float *)(context + 0x1BA8) = scale;
    switch (e[0x91]) {
    case 0:
        fn_8019A968();
        if (fn_800E2A20(*(unsigned int *)(e + 0x198))) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x8000;
            fn_800E2A5C(*(int *)(e + 0x198));
            *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x120000;
            ++e[0x91];
        }
        break;
    case 1:
        fn_8019A968();
        if (!(*(unsigned int *)(actor + 0x790) & 0x10)) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x1000U;
            fn_800FE8C0(actor, 1, 0x1C);
            ++e[0x91];
        }
        break;
    case 2:
        context = lbl_803381B0;
        *(unsigned int *)(actor + 0x8C) |= 0x18000;
        if (!(*(unsigned int *)(context + 0xAA4) & 0x01000000)) {
            *(short *)(actor + 0x9C) = 0;
            *(short *)(actor + 0x1050) = 12000;
            *(short *)(actor + 0x9E) = 0;
            *(short *)(actor + 0x1054) = 0;
            actor[0x1041] = 1;
            actor[0x830] = 255;
            *(unsigned int *)(input + 0x14) &= 0x00C00A00;
            *(unsigned int *)(input + 0x18) &= 0x00C00A00;
        } else {
            if (*(short *)(e + 0x1A8) == 0) {
                *(short *)(e + 0x1A8) = 1;
                switch (*(signed char *)(context + 0x160)) {
                case 0: fn_80129D10(1, 0x25); break;
                case 6: fn_80129D10(1, 0x27); break;
                case 7: fn_80129D10(1, 0x28); break;
                case 8: fn_80129D10(1, 0x29); break;
                }
            }
            if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x01000000) {
                *(unsigned int *)(input + 0x14) &= 0x00C00A00;
                *(unsigned int *)(input + 0x18) &= 0x00C00A00;
            } else {
                *(unsigned int *)(input + 0x14) &= 0x800;
                *(unsigned int *)(input + 0x18) &= 0x800;
            }
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x00400000) {
            fn_8019CAC0(*(void **)(actor + 0xFE8));
            fn_800FE8C0(actor, 1, 0x1C);
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x00800000) {
            fn_800FE8C0(actor, 2, 8);
        }
        fn_8019A63C(e, 0);
        if (actor[0x90] == 3) {
            fn_8019A968();
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x00800000;
            ++e[0x91];
        }
        break;
    case 3:
        fn_8019A968();
        if (++*(short *)(e + 0x9E) == 14 || *(short *)(e + 0x9E) == 10 ||
            *(short *)(e + 0x9E) == 6 || *(short *)(e + 0x9E) == 2) {
            if (*(short *)(e + 0x9E) == 10) {
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        if (*(short *)(e + 0x9E) > 20) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x00800000U;
            *(short *)(e + 0x9E) = 0;
            ++e[0x91];
        }
        break;
    case 4:
        fn_8019A968();
        if (++*(short *)(e + 0x9E) > 60) {
            ++e[0x91];
        }
        break;
    case 5:
        fn_8019A63C(e, 0x80);
        *(unsigned int *)(input + 0x14) &= 0x00400000;
        *(unsigned int *)(input + 0x18) &= 0x200;
        if (*(unsigned int *)(input + 0x14) || *(unsigned int *)(input + 0x18)) {
            *(unsigned int *)(input + 0x14) = 0x00400000;
            *(unsigned int *)(input + 0x18) = 0x200;
            *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x02000000U;
            fn_800FE8C0(e, 2, 0);
        }
        break;
    }
}

void fn_8019AF30(void *event)
{
    typedef struct { float values[6]; } FloatTable;
    typedef struct { unsigned char *slots[6]; } ActorTable;
    extern const FloatTable lbl_8020D634[], lbl_8020D64C[];
    extern const float lbl_8020D664[], lbl_8020D668[], lbl_8020D66C[], lbl_8020D670[];
    extern const float lbl_8020D674[], lbl_8020D678[], lbl_8020D67C[], lbl_8020D680[];
    extern const float lbl_8020D690[], lbl_8020D694[], lbl_8020D698[], lbl_8020D69C[];
    extern const float lbl_8020D6A0[], lbl_8020D6A4[], lbl_8020D6A8[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E940[];
    extern void fn_800FC5E0(int);
    extern void fn_8019A980(int);
    extern void fn_8019A968(void);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern float fn_8019D6A4(void);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_8009F844(int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8019A63C(void *, int);
    extern void fn_8019BEFC(void);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    float rotation = lbl_8020D664[0];
    FloatTable z_offsets = lbl_8020D634[0];
    FloatTable y_positions = lbl_8020D64C[0];
    unsigned char *e = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *input = lbl_8026E940;
    unsigned char *player_sub = player + 0x5E8;
    unsigned char *context;
    unsigned char *sub;
    unsigned char **actors;
    short i;


    fn_800FC5E0(0);
    fn_8019A980(1);
    context = lbl_803381B0;
    if (!(*(unsigned int *)(context + 0xAA4) & 0x01C00000)) {
        *(float *)(context + 0x1BA8) = *(float *)(context + 0x1BB4) = lbl_8020D668[0];
        *(float *)(context + 0x1BAC) = lbl_8020D66C[0];
        *(float *)(context + 0x1BC8) = lbl_8020D670[0];
    } else {
        *(float *)(context + 0x1BA8) = *(float *)(context + 0x1BB4) = lbl_8020D674[0];
        *(float *)(context + 0x1BAC) = *(float *)(context + 0x1BB8) = lbl_8020D678[0];
        *(float *)(context + 0x1BC8) = lbl_8020D67C[0];
    }
    switch (e[0x91]) {
    case 0: {
        unsigned char *actor;
        register unsigned char *created asm("r3");
        const float *zero;
        float scale;
        fn_8019A968();
        scale = lbl_8020D680[0];
        i = 0;
        for (; i < 6; ++i) {
            actors = (unsigned char **)(e + 0xD8);
            if (i > 2) rotation = lbl_8020D670[0];
            created = fn_8009F3C4(-1, 0x6B707, 0x10, 0, rotation, 255,
                lbl_8020D670[0], y_positions.values[i],
                *(float *)(player + 0x18C) + z_offsets.values[i], 0x502, 255, 0);
            actor = created;
            ((ActorTable *)actors)->slots[i] = created;
            if (created) {
                fn_800FE8C0(created, 6, 0);
                fn_800E348C(actor, 1, (unsigned int)(fn_8019D6A4() * scale), 1, 0);
                *(unsigned int *)(actor + 0x178) |= 0x10000;
                *(unsigned int *)(actor + 0x2C4) |= 0x40000;
                *(unsigned int *)(actor + 0x8C) |= 0x10000;
                *(unsigned int *)(actor + 0x8C) &= ~0x1000U;
                sub = *(unsigned char **)(actor + 0x774);
                if (sub) *(unsigned int *)(sub + 0xD0) |= 0x1000;
            }
        }
        {
            /* Preserve the loop-invariant table lifetime through the exit. */
            unsigned char **saved_actors = actors;
            asm("" : : "r"(saved_actors));
        }
        *(float *)(e + 0xA8) = fn_8019D6A4() * lbl_8020D690[0];
        *(float *)(e + 0xAC) = fn_8019D6A4() * lbl_8020D694[0];
        ++e[0x91];
        break;
    }
    case 1: {
        unsigned char *actor;
        register unsigned char **case1_actors asm("r27");
        register unsigned char **list asm("r10");
        if ((*(float *)(e + 0xA8) -= lbl_8020D698[0]) < lbl_8020D670[0]) {
            actor = fn_8009F844(0x10);
            if (actor) fn_80129E1C(actor, 0, 0);
            *(float *)(e + 0xA8) = fn_8019D6A4() * lbl_8020D690[0];
        }
        fn_8019A968();
        case1_actors = (unsigned char **)(e + 0xD8);
        list = case1_actors;
        for (i = 0; i < 3; ++i) {
            actor = list[i];
            *(float *)(actor + 0x18C) -= lbl_8020D69C[0];
            if (*(float *)(actor + 0x18C) - *(float *)(player + 0x18C) < lbl_8020D6A0[0]) ++e[0x91];
            { int index = i + 3; actor = case1_actors[index]; }
            *(float *)(actor + 0x18C) += lbl_8020D69C[0];
        }
        *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x1000U;
        break;
    }
    case 2: {
        unsigned char *actor;
        fn_8019A63C(e, 1);
        if ((*(float *)(e + 0xA8) -= lbl_8020D698[0]) < lbl_8020D670[0]) {
            actor = fn_8009F844(0x10);
            if (actor) fn_80129E1C(actor, 0, 0);
            *(float *)(e + 0xA8) = fn_8019D6A4() * lbl_8020D690[0];
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x01000000) {
            *(unsigned int *)(input + 0x18) &= 0x00C00600;
            *(unsigned int *)(input + 0x14) &= 0x00C00600;
            if (*(unsigned int *)(input + 0x18) & 0x400) {
                *(unsigned int *)(input + 0x18) = *(unsigned int *)(input + 0x14) = 0x400;
                ++e[0x91];
                *(float *)(lbl_803381B0 + 0x52478) = lbl_8020D6A4[0];
            }
        } else {
            *(unsigned int *)(input + 0x14) &= 0x00C00200;
            *(unsigned int *)(input + 0x18) &= 0x00C00200;
        }
        break;
    }
    case 3: {
        register unsigned char *actor asm("r3");
        fn_8019A968();
        fn_8019BEFC();
        actor = *(unsigned char **)(e + 0xEC);
        if (actor && actor[0x94] == 0x10 && actor[0x90] != 6) {
            actor = *(unsigned char **)(e + 0xE0);
            if (actor && actor[0x94] == 0x10 && (*(unsigned int *)(actor + 0x8C) & 1))
                *(unsigned int *)(actor + 0x7A8) &= ~0x10U;
            actor = *(unsigned char **)(e + 0xE4);
            if (actor && actor[0x94] == 0x10 && (*(unsigned int *)(actor + 0x8C) & 1))
                *(unsigned int *)(actor + 0x7A8) &= ~0x10U;
        }
        if (*(short *)(player_sub + 0x100) > 0) {
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
            *(float *)(e + 0xA4) = lbl_8020D6A8[0];
        }
        if ((*(float *)(e + 0xA4) -= lbl_8020D698[0]) > lbl_8020D670[0]) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02000000;
        } else {
            *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x02000000U;
        }
        actor = fn_8009F844(0x10);
        if (!actor || player[0x91] != 0x18) ++e[0x91];
        break;
    }
    case 4:
        fn_8019BEFC();
        fn_8019A63C(e, 0x80);
        *(unsigned int *)(input + 0x14) &= 0x00400000;
        *(unsigned int *)(input + 0x18) &= 0x200;
        if (*(unsigned int *)(input + 0x14) || *(unsigned int *)(input + 0x18)) {
            unsigned char *final_context = lbl_803381B0;
            *(unsigned int *)(final_context + 0xA74) &= ~0x02000000U;
            *(unsigned int *)(input + 0x14) = 0x00400000;
            *(unsigned int *)(input + 0x18) = 0x200;
            *(float *)(final_context + 0x1BC8) = lbl_8020D670[0];
            *(unsigned int *)(final_context + 0xA80) &= ~0x02000000U;
            fn_800FE8C0(e, 4, 0);
        }
        break;
    }
}

void fn_8019B58C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8026E940[];
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_8009F844(int);
    extern void fn_8019A980(int);
    extern void fn_8019A968(void);
    extern void fn_8019A63C(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    struct ActorLinks { unsigned char pad0[0x2C4]; unsigned int flags; unsigned char pad1[0x774-0x2C8]; unsigned char *sub; };
    struct ResetContext {
        unsigned char pad0[0xA78]; unsigned int flags;
        unsigned char pad1[0x1BA8-0xA7C];
        float v1BA8,v1BAC,v1BB0,v1BB4,v1BB8,v1BBC,v1BC0,v1BC4,v1BC8;
        unsigned char pad2[0x1BFC-0x1BCC]; float v1BFC,v1C00;
    };
    struct InputFields { unsigned char pad[0x14]; unsigned int held, pressed; };

    typedef struct { float v[4]; } Offsets;
    extern const Offsets lbl_8020D6AC[];
    Offsets offsets;
    float step;
    const Offsets *source;
    Offsets *dst;
    register Offsets *spawn_offsets asm("r23");
    unsigned char *player;
    unsigned char *input;
    unsigned char *actor;
    unsigned char *event_data;
    int mode;
    unsigned char *context_page;
    unsigned int input_hi;
    unsigned int player_hi;
    unsigned int offset0;
    register unsigned int offset1 asm("r8");
    register unsigned int offset2 asm("r7");
    register unsigned int offset3 asm("r6");
    unsigned char *context8;
    unsigned char *context7;
    unsigned char *context6;
    unsigned char *context5;
    unsigned char *context4;
    unsigned char *context3;
    unsigned char *context2;
    unsigned char *sub;
    unsigned char *sub_loop;
    unsigned char *sub7;
    unsigned char *sub0;
    float delta;
    float angle;
    short i;

    /* Copy the four spawn offsets to the stack before entering the event state machine. */
    context_page = lbl_803381B0;
    asm volatile("lis %0,lbl_8020D6AC@ha\n\t"
        "lwz %1,lbl_8020D6AC@l(%0)"
        : "=&b"(source), "=r"(offset0));
    dst = &offsets;
    asm volatile("addi %0,%0,lbl_8020D6AC@l"
        : "+b"(source));
    step = *(float *)(context_page + 0x52484);
    asm volatile("mr %0,%1"
        : "=r"(event_data)
        : "r"(event), "f"(step));
    asm volatile("lwz %0,12(%3)\n\t"
        "lis %1,lbl_8026E940@ha\n\t"
        "lwz %2,4(%3)"
        : "=&r"(offset3), "=&b"(input_hi), "=r"(offset1)
        : "b"(source));
    asm volatile("mr %0,%2\n\t"
        "lwz %1,8(%3)"
        : "=&b"(spawn_offsets), "=r"(offset2)
        : "b"(dst), "b"(source));
    asm volatile("addi %0,%1,lbl_8026E940@l"
        : "=b"(input)
        : "b"(input_hi));
    __builtin_memcpy(&offsets.v[0], &offset0, sizeof(offset0));
    asm volatile("lis %0,lbl_802C6280@ha\n\t"
        "addi %1,%0,lbl_802C6280@l"
        : "=&b"(player_hi), "=b"(player));
    asm volatile("stw %2,4(%1)\n\t"
        "li %0,2\n\t"
        "stw %3,8(%1)\n\t"
        "stw %4,12(%1)"
        : "=&r"(mode)
        : "b"(dst), "r"(offset1), "r"(offset2), "r"(offset3)
        : "memory");
    asm volatile("addi %0,%1,0x5e8"
        : "=b"(actor)
        : "b"(player));
    { register float zero asm("fr0") = 0.0f; }
    fn_8019A980(mode);
    if (event_data[0x91] <= 5) {
        register unsigned char *context asm("r10") = lbl_803381B0;
        if (!(*(unsigned int *)(context + 0xAA4) & 0x01C00000)) {
            *(float *)(context + 0x1BB4) = -100.0f;
            *(float *)(context + 0x1BB8) = -110.0f;
            *(float *)(context + 0x1BA8) = -100.0f;
            *(float *)(context + 0x1BAC) = -110.0f;
        } else {
            *(float *)(context + 0x1BB4) = -250.0f;
            *(float *)(context + 0x1BB8) = -250.0f;
            *(float *)(context + 0x1BA8) = -250.0f;
            *(float *)(context + 0x1BAC) = -250.0f;
        }
    } else {
        register unsigned char *context asm("r5") = lbl_803381B0;
        if (!(*(unsigned int *)(context + 0xAA4) & 0x01C00000)) {
            *(float *)(context + 0x1BB4) = -100.0f;
            *(float *)(context + 0x1BA8) = -170.0f;
            *(float *)(context + 0x1BAC) = -100.0f;
            *(float *)(context + 0x1BBC) = -0.4f;
            *(float *)(context + 0x1BC0) = -0.3f;
            *(float *)(context + 0x1BC8) = 200.0f;
        } else {
            *(float *)(context + 0x1BB4) = -100.0f;
            *(float *)(context + 0x1BA8) = -220.0f;
            *(float *)(context + 0x1BAC) = -300.0f;
            *(float *)(context + 0x1BBC) = -1.0f;
            *(float *)(context + 0x1BC0) = -0.3f;
            *(float *)(context + 0x1BC8) = 500.0f;
        }
    }
    switch (event_data[0x91]) {
    case 0:
        fn_8019A968();
        actor = fn_8009F3C4(-1, 0x6B707, 9, 2, 3.1415927f, 255,
            0.0f, 230.0f, *(float *)(player + 0x18C) + 300.0f, 0x502, player[0x831], 0);
        if (actor) {
            fn_800FE8C0(actor, 6, 0);
            fn_800E348C(actor, 0x59, 0, 1, 0);
            sub0 = ((struct ActorLinks *)actor)->sub;
            ((struct ActorLinks *)actor)->flags |= 0x40000;
            if (sub0) *(unsigned int *)(sub0 + 0xD0) |= 0x1000;
            ++event_data[0x91];
        }
        break;
    case 1:
        fn_8019A968();
        actor = fn_8009F844(9);
        if (actor) {
            *(float *)(actor + 0x18C) -= 4.5;
            *(float *)(actor + 0x7EC) += step * 1.8f;
        }
        delta = *(float *)(player + 0x18C) - *(float *)(actor + 0x18C);
        if ((delta < 0.0f ? -delta : delta) < 30.0f) {
            fn_800E348C(actor, 0x58, 0, 1, 6);
            ++event_data[0x91];
        }
        break;
    case 2:
        fn_8019A63C(event_data, 2);
        actor = fn_8009F844(9);
        if (!actor) break;
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x01000000) {
            *(unsigned int *)(input + 0x18) &= 0x00C00300;
            *(unsigned int *)(input + 0x14) &= 0x00C00300;
            if (*(unsigned int *)(input + 0x18) & 0x100) {
                *(unsigned int *)(input + 0x14) = 0x100;
                *(unsigned int *)(input + 0x18) = 0x100;
                *(unsigned int *)(actor + 0x178) |= 0x10000;
                ++event_data[0x91];
                context2 = lbl_803381B0;
                *(unsigned int *)(context2 + 0xA78) |= 0x08000000;
                *(float *)(context2 + 0x1BFC) = 0.5f;
                *(float *)(context2 + 0x1C00) = 0.5f;
                *(float *)(context2 + 0x52478) = 0.2f;
                *(float *)(actor + 0x188) = 350.0f;
            }
        } else {
            *(unsigned int *)(input + 0x14) &= 0x00C00200;
            *(unsigned int *)(input + 0x18) &= 0x00C00200;
            *(unsigned int *)(actor + 0x178) &= ~0x10000U;
        }
        *(float *)(actor + 0x7EC) += step * 1.8f;
        break;
    case 3:
        fn_8019A968();
        fn_8009F844(9);
        if (*(short *)(actor + 0x100) > 0) {
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
            *(float *)(event_data + 0xA4) = 70.0f;
            ++event_data[0x91];
        }
        context3 = lbl_803381B0;
        *(float *)(context3 + 0x1BB4) = 120.0f;
        *(float *)(context3 + 0x1BA8) = 120.0f;
        *(float *)(context3 + 0x1BBC) = 2.0f;
        *(float *)(context3 + 0x1BC8) = 500.0f;
        break;
    case 4:
        fn_8019A968();
        actor = fn_8009F844(9);
        if (actor) *(float *)(actor + 0x7EC) += step * 1.8f;
        context4 = lbl_803381B0;
        *(float *)(context4 + 0x1BB4) = 120.0f;
        *(float *)(context4 + 0x1BA8) = 120.0f;
        *(float *)(context4 + 0x1BBC) = 2.0f;
        *(float *)(context4 + 0x1BC8) = 500.0f;
        *(float *)(event_data + 0xA4) -= 1.0f;
        if (*(float *)(event_data + 0xA4) < 0.0f) {
            *(unsigned int *)(context4 + 0xA80) &= ~0x00800000U;
            actor = fn_8009F844(9);
            if (actor) fn_800FE8C0(actor, 2, 3);
            *(float *)(event_data + 0xA4) = 30.0f;
            ++event_data[0x91];
        }
        break;
    case 5:
        *(float *)(event_data + 0xA4) -= 1.0f;
        if (*(float *)(event_data + 0xA4) < 0.0f) {
            context5 = lbl_803381B0;
            *(float *)(context5 + 0x52478) = 1.0f;
            *(unsigned int *)(context5 + 0xA80) &= ~0x02000000U;
        }
        fn_8019A968();
        if (player[0x91] != 13 || player[0x92] > 6) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02000000;
            actor = fn_8009F844(9);
            if (actor) *(unsigned int *)(actor + 0x7A8) |= 0x80000000;
            ++event_data[0x91];
        }
        break;
    case 6:
        fn_8019A63C(event_data, 0x80);
        ((struct InputFields *)input)->held &= 0x00400000;
        ((struct InputFields *)input)->pressed &= 0x200;
        if (((struct InputFields *)input)->held || ((struct InputFields *)input)->pressed) {
            ((struct InputFields *)input)->pressed = 0x200;
            ((struct InputFields *)input)->held = 0x00400000;
            context6 = lbl_803381B0;
            ((struct ResetContext *)context6)->flags |= 0x08000000;
            ((struct ResetContext *)context6)->v1BB4 = 0.0f;
            ((struct ResetContext *)context6)->v1BB8 = 0.0f;
            ((struct ResetContext *)context6)->v1BA8 = 0.0f;
            ((struct ResetContext *)context6)->v1BAC = 0.0f;
            ((struct ResetContext *)context6)->v1BBC = 0.0f;
            ((struct ResetContext *)context6)->v1BC8 = 0.0f;
            ((struct ResetContext *)context6)->v1BFC = 1.0f;
            ((struct ResetContext *)context6)->v1C00 = 1.0f;
            ((struct InputFields *)input)->held = 0x00400000;
            ((struct InputFields *)input)->pressed = 0x00400000;
            ++event_data[0x91];
        }
        break;
    case 7:
        fn_8019A968();
        actor = fn_8009F3C4(-1, 0x6B707, 9, 0, 3.1415927f, 255,
            0.0f, 0.0f, *(float *)(player + 0x18C), 0x502, 255, 0);
        if (actor) {
            *(unsigned int *)(actor + 0x17C) &= ~0x10000000U;
            *(unsigned int *)(actor + 0x17C) |= 0x8000;
            *(short *)(actor + 0xFAC) = 30;
            *(unsigned int *)(actor + 0x178) |= 0x10000;
            *(unsigned int *)(actor + 0x2C4) |= 0x40000;
            sub7 = *(unsigned char **)(actor + 0x774);
            if (sub7) *(unsigned int *)(sub7 + 0xD0) |= 0x1000;
            fn_800FE8C0(actor, 6, 0);
            fn_800E348C(actor, 0x2D, 0, 1, 0);
        }
        {
            void **children;
            i = 0;
            children = (void **)(event_data + 0xD8);
            for (; i < 4; ++i) {
                if (i <= 1) angle = 0.0f;
                else angle = 3.1415927f;
                actor = fn_8009F3C4(-1, 0x6B707, 0, 0, angle, 255,
                    0.0f, 0.0f, *(float *)(player + 0x18C) + spawn_offsets->v[i], 0x502, 1, 0);
                { void **destination = children + i; *destination = actor; }
                if (actor) {
                    *(unsigned int *)(actor + 0x178) |= 0x10000;
                    *(unsigned int *)(actor + 0x2C4) |= 0x40000;
                    sub_loop = *(unsigned char **)(actor + 0x774);
                    if (sub_loop) *(unsigned int *)(sub_loop + 0xD0) |= 0x1000;
                    fn_800FE8C0(actor, 6, 0);
                    fn_800E348C(actor, 0, 0, 1, 0);
                }
            }
        }
        context7 = lbl_803381B0;
        *(unsigned int *)(context7 + 0xA78) |= 0x08000000;
        *(float *)(context7 + 0x1BFC) = 0.5f;
        *(float *)(context7 + 0x1C00) = 0.5f;
        ++event_data[0x91];
        break;
    case 8:
        fn_8019A63C(event_data, 3);
        *(unsigned int *)(input + 0x18) &= 0x00800200;
        *(unsigned int *)(input + 0x14) &= 0x00800200;
        if ((*(unsigned int *)(input + 0x14) & 0x00800000) ||
            (*(unsigned int *)(input + 0x18) & 0x200)) {
            *(unsigned int *)(input + 0x14) = 0x00800000;
            *(unsigned int *)(input + 0x18) = 0;
            fn_800FE8C0(player, 1, 14);
            context8 = lbl_803381B0;
            *(unsigned int *)(context8 + 0xA80) &= ~0x02000000U;
            *(unsigned int *)(context8 + 0xA78) |= 0x08000000;
            *(float *)(context8 + 0x1BFC) = 0.2f;
            *(float *)(context8 + 0x1C00) = 0.2f;
            *(float *)(context8 + 0x52478) = 0.33f;
            ++event_data[0x91];
        }
        break;
    case 9:
        fn_8019A968();
        if (!fn_8009F844(9)) {
            *(unsigned int *)(input + 0x14) = 0x00400000;
            *(unsigned int *)(input + 0x18) = 0x00400000;
            *(float *)(event_data + 0xA4) = 80.0f;
            ++event_data[0x91];
        }
        break;
    case 10:
        fn_8019A968();
        *(float *)(event_data + 0xA4) -= 1.0f;
        if (*(float *)(event_data + 0xA4) < 0.0f) fn_800FE8C0(event_data, 6, 0);
        break;
    }
}

void fn_8019BEFC(void)
{
    struct Entry {
        unsigned char pad0[0xD0];
        unsigned int flags;
        unsigned char pad1[0x222 - 0xD4];
        unsigned short id;
        unsigned char pad2[0x388 - 0x224];
    };
    extern unsigned char *lbl_803381B0;
    unsigned char *context = lbl_803381B0;
    unsigned int *bits = (unsigned int *)(context + 0x4C2E0);
    short i;

    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
        if ((bits[i >> 5] >> (i & 31)) & 1) {
            struct Entry *entry = *(struct Entry **)(lbl_803381B0 + 0x10) + i;
            if (entry->id == 0x120 ||
                entry->id == 0x126) {
                entry->flags |= 0x1000;
            }
        }
    }
}
