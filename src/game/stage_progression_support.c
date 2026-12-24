#include "include_asm.h"

void fn_801100B8(unsigned char *state) {
    extern void (*lbl_80227620[])(unsigned char *);
    lbl_80227620[state[0x90]](state);
}

void fn_801100F0(unsigned char *state) {
    extern unsigned char lbl_802C6280[];
    extern void fn_800D741C(void);
    extern int fn_801208B0(int handle);
    unsigned char *player = lbl_802C6280;

    fn_800D741C();
    *(int *)(player + 0x110c) = 0;
    fn_801208B0(*(int *)(player + 0x7fc));
    *(int *)(player + 0x7fc) = 0;
    state[0x90] = 1;
}

void fn_80110140(unsigned char *raw)
{
    struct State {
        unsigned char padding[0x91];
        unsigned char step;
        unsigned char padding2[0x9c - 0x92];
        short timer, delay;
        unsigned char padding3[0x198 - 0xa0];
        int handle;
        unsigned char padding4[4];
        short ready;
    };
    struct State *state = (struct State *)raw;
    typedef struct Vector { float x, y, z; } Vector;
    struct Context {
        unsigned char *actor;
        unsigned char pad[0xe4 - 4];
        short mode;
        unsigned char pad2[0xf2 - 0xe6];
        short lives;
        unsigned char pad3[0xa70 - 0xf4];
        unsigned int flags_a70, flags_a74, flags_a78, flags_a7c;
        unsigned int flags_a80, flags_a84, flags_a88, flags_a8c;
        unsigned int flags_a90, flags_a94, flags_a98, flags_a9c;
        unsigned char pad4[0x1af4 - 0xaa0];
        Vector eye, target;
        unsigned char pad5[4];
        float orbit;
        unsigned char pad6[0x1b24 - 0x1b14];
        float distance;
        unsigned char pad7[0x52478 - 0x1b28];
        float fade;
    };
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void fn_800FC5E0(int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_80120964(void);
    extern void fn_801A936C(void);
    extern int fn_80129D10(int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800054D8(void);
    extern int fn_8012A2E8(int, int, int);
    extern void fn_80111DCC(void);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern int fn_80110EFC(unsigned char *);
    extern const float lbl_80203D00[], lbl_80203D04[], lbl_80203D08[];
    extern const float lbl_80203D0C[], lbl_80203D10[], lbl_80203D14[];
    unsigned char *player = lbl_802C6280;

    fn_800FC5E0(0);
    if (state->step > 2) {
        ((struct Context *)lbl_803381B0)->flags_a80 &= ~0x00080000u;
        ((struct Context *)lbl_803381B0)->flags_a80 &= ~0x02000000u;
    }
    switch (state->step) {
    case 0:
        fn_8018A344(1, 3);
        ((struct Context *)lbl_803381B0)->flags_a8c |= 0x04000000u;
        ((struct Context *)lbl_803381B0)->flags_a74 |= 0x90000000u;
        if (*(float *)(player + 0x1124) >= lbl_80203D00[0])
            *(float *)(player + 0x1124) = lbl_80203D00[0];
        {
            /* ProDG register hints preserve the argument-load ordering. */
            register int action_hint asm("r4") = 4;
            register int mask_hint asm("r5") = 6;
            fn_8009FEC0(8, 4, 6);
        }
        ((struct Context *)lbl_803381B0)->flags_a8c |= 0x08000000;
        fn_80120964();
        fn_801A936C();
        fn_80129D10(0, 0xc2);
        if (((struct Context *)lbl_803381B0)->flags_a70 & 2) {
            if (((struct Context *)lbl_803381B0)->lives > 0)
                fn_800FE8C0(raw, 2, 0);
            else
                fn_800FE8C0(raw, 2, 1);
            fn_800E348C(player, 0, 0, 1, 0);
        } else {
            *(unsigned int *)(player + 0x2c4) |= 0x40000;
            *(unsigned int *)(((struct Context *)lbl_803381B0)->actor + 0x2c4) |= 0x40000;
            fn_800E348C(player, 0x45, 0, 0, 0);
            *(float *)(player + 0x7ec) = lbl_80203D04[0];
            state->step++;
            ((struct Context *)lbl_803381B0)->flags_a98 |= 0x08100000;
        }
        ((struct Context *)lbl_803381B0)->mode = 5;
        ((struct Context *)lbl_803381B0)->flags_a80 |= 0x07000048;
        ((struct Context *)lbl_803381B0)->flags_a80 &= ~0x38000000u;
        fn_800E36CC(player);
        fn_800FE8C0(player, 6, 0);
        fn_800054D8();
        fn_8012A2E8(0, 0x578, 0);
        ((struct Context *)lbl_803381B0)->flags_a88 |= 0x00100000;
        fn_80111DCC();
        ((struct Context *)lbl_803381B0)->flags_a80 |= 0x40;
        break;
    case 1:
        ((struct Context *)lbl_803381B0)->flags_a88 |= 0x00100000;
        if (!(((struct Context *)lbl_803381B0)->flags_a9c & 0x00100000)) {
            state->delay = 20;
            state->step++;
        }
        break;
    case 2:
        if (--state->delay < 0) {
            ((struct Context *)lbl_803381B0)->flags_a98 |= 0x00100000;
            ((struct Context *)lbl_803381B0)->flags_a98 &= ~0x08000000u;
            ((struct Context *)lbl_803381B0)->flags_a80 &= ~0x03000000u;
            state->step++;
        }
        break;
    case 3:
        state->handle = fn_800E28FC(0x04000000, 0, 255, 40, 0);
        ((struct Context *)lbl_803381B0)->fade = lbl_80203D08[0];
        state->timer = 5;
        state->step++;
        break;
    case 4:
        fn_800050EC(0, 0, 1);
        ((struct Context *)lbl_803381B0)->orbit -= lbl_80203D0C[0];
        ((struct Context *)lbl_803381B0)->eye = *(Vector *)(player + 0x60);
        ((struct Context *)lbl_803381B0)->target = *(Vector *)(player + 0x60);
        ((struct Context *)lbl_803381B0)->target.y += lbl_80203D10[0];
        ((struct Context *)lbl_803381B0)->distance -= lbl_80203D14[0];
        if (fn_800E2A20(state->handle)) {
            fn_800E2A5C(state->handle);
            ((struct Context *)lbl_803381B0)->flags_a80 |= 0x8000;
            ((struct Context *)lbl_803381B0)->flags_a80 |= 0x00200000;
            ((struct Context *)lbl_803381B0)->flags_a74 &= ~0x80000000u;
            *(unsigned int *)(player + 0x2c4) &= ~0x40000u;
            *(unsigned int *)(((struct Context *)lbl_803381B0)->actor + 0x2c4) &= ~0x40000u;
            state->ready = 1;
        }
        if (state->ready && --state->timer < 0) {
            ((struct Context *)lbl_803381B0)->flags_a98 |= 0x80200000u;
            state->ready = 2;
        }
        if (fn_80110EFC(player) && state->ready == 2) {
            fn_800FE8C0(player, 6, 0);
            fn_800E348C(player, 0x3a, 0, 1, 5);
            ((struct Context *)lbl_803381B0)->fade = lbl_80203D00[0];
            state->timer = 100;
            ((struct Context *)lbl_803381B0)->flags_a80 |= 0x01000000;
            state->step++;
        }
        break;
    case 5:
        if (--state->timer < 0) {
            ((struct Context *)lbl_803381B0)->flags_a74 &= ~0x80000000u;
            state->step++;
        }
        break;
    case 6:
        if (((struct Context *)lbl_803381B0)->lives > 0)
            fn_800FE8C0(raw, 2, 0);
        else
            fn_800FE8C0(raw, 2, 1);
        break;
    }
}

void fn_80110620(unsigned char *state) {
    extern void (*lbl_8022762C[])(unsigned char *);
    extern unsigned char *lbl_803381B0;

    lbl_8022762C[state[0x91]](state);
    *(unsigned int *)(lbl_803381B0 + 0xa70) |= 0x08000000;
}

void fn_80110668(unsigned char *state)
{
    extern unsigned char lbl_8026E940[];
    extern unsigned int lbl_803381B4;
    extern const float lbl_80203D18[];
    extern void fn_8011172C(unsigned char *);
    extern void fn_801112FC(unsigned char *);
    extern void fn_8011142C(unsigned char *);
    extern void fn_80110B7C(unsigned char *);
    extern void fn_80110BF0(unsigned char *, int, int, int, float, float, float, float);
    extern int fn_80129D10(int, int);
    extern int fn_8012A0C4(unsigned short, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8018A220(int, int, int, float, float, float);
    unsigned char *pad = lbl_8026E940;

    switch (state[0x92]) {
    case 0:
        fn_8011172C(state);
        fn_801112FC(state);
        fn_8011142C(state);
        state[0x93] = 0;
        *(float *)(state + 0xa4) = lbl_80203D18[0];
        state[0x92]++;
    case 1:
        if (*(unsigned int *)(pad + 0x18) & 0x000f000f) {
            fn_80129D10(0, 0x64);
            if (++state[0x93] > 1) state[0x93] = 0;
        }
        switch (state[0x93]) {
        case 0:
            if (*(unsigned int *)(pad + 0x18) & 0x200) {
                fn_80129D10(0, 0x64);
                state[0x93] = 1;
            }
            fn_80110BF0(state, 0, 6, 0, 255.0f, 128.0f, 255.0f, 255.0f);
            fn_80110BF0(state, 6, 6, 1, 255.0f, 255.0f, 255.0f, 255.0f);
            if (*(unsigned int *)(pad + 0x18) & 0x100) {
                fn_80110B7C(state);
                fn_80129D10(0, 0x86);
                state[0x92] = 3;
            }
            break;
        case 1:
            fn_80110BF0(state, 0, 6, 1, 255.0f, 255.0f, 255.0f, 255.0f);
            {
                /* Keep the repeated color values in their call-local FPR chain. */
                register float a asm("fr1") = 255.0f;
                {
                    register float c asm("fr3") = a;
                    asm("" : "+f"(c));
                    {
                        register float d asm("fr4") = c;
                        fn_80110BF0(state, 6, 6, 0, a, 128.0f, c, d);
                    }
                }
            }
            if (*(unsigned int *)(pad + 0x18) & 0x100) {
                fn_80110B7C(state);
                fn_80129D10(0, 0xbc);
                state[0x92] = 2;
            }
            if (*(unsigned int *)(pad + 0x18) & 0x200) {
                fn_80129D10(0, 0x86);
                state[0x92] = 4;
            }
            break;
        }
        break;
    case 2:
        if (!fn_8012A0C4(0, 0xbc)) {
            unsigned int *flags = &lbl_803381B4;
            *flags |= 0x08000000;
        }
        break;
    case 3:
        if (!fn_8012A0C4(0, 0x86)) {
            unsigned int *flags = &lbl_803381B4;
            *flags = (*flags | 0x00200000) & ~0x00080000;
            fn_8018A220(8, 2, 0, 0.0f, 0.0f, 0.0f);
        }
        break;
    case 4:
        fn_800FE8C0(state, state[0x90], 1);
        fn_80110B7C(state);
        break;
    }
}

void fn_80110920(unsigned char *state)
{
    extern unsigned char lbl_8026E940[];
    extern const float lbl_80203D24[];
    extern void fn_80111544(unsigned char *);
    extern void fn_801112FC(unsigned char *);
    extern void fn_8011142C(unsigned char *);
    extern void fn_80110B7C(unsigned char *);
    extern void fn_80110BF0(unsigned char *, int, int, int, float, float, float, float);
    extern int fn_80129D10(int, int);
    extern int fn_8012A0C4(unsigned short, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *pad = lbl_8026E940;

    switch (state[0x92]) {
    case 0:
        fn_80111544(state);
        fn_801112FC(state);
        fn_8011142C(state);
        state[0x93] = 0;
        *(float *)(state + 0xa4) = lbl_80203D24[0];
        state[0x92]++;
    case 1:
        if (*(unsigned int *)(pad + 0x18) & 0x000f000f) {
            fn_80129D10(0, 0x64);
            if (++state[0x93] > 1) state[0x93] = 0;
        }
        switch (state[0x93]) {
        case 0:
            if (*(unsigned int *)(pad + 0x18) & 0x200) {
                fn_80129D10(0, 0x64);
                state[0x93] = 1;
            }
            fn_80110BF0(state, 0, 6, 0, 255.0f, 128.0f, 255.0f, 255.0f);
            fn_80110BF0(state, 6, 6, 1, 255.0f, 255.0f, 255.0f, 255.0f);
            if (*(unsigned int *)(pad + 0x18) & 0x100) {
                fn_80110B7C(state);
                fn_80129D10(0, 0x29);
                fn_80129D10(0, 0x58);
                state[0x92] = 3;
            }
            break;
        case 1:
            fn_80110BF0(state, 0, 6, 1, 255.0f, 255.0f, 255.0f, 255.0f);
            {
                /* Keep the repeated color values in their call-local FPR chain. */
                register float a asm("fr1") = 255.0f;
                {
                    register float c asm("fr3") = a;
                    asm("" : "+f"(c));
                    {
                        register float d asm("fr4") = c;
                        fn_80110BF0(state, 6, 6, 0, a, 128.0f, c, d);
                    }
                }
            }
            if (*(unsigned int *)(pad + 0x18) & 0x100) {
                fn_80129D10(0, 0x86);
                state[0x92] = 2;
            }
            break;
        }
        break;
    case 2:
        fn_800FE8C0(state, state[0x90], 3);
        fn_80110B7C(state);
        break;
    case 3:
        if (!fn_8012A0C4(0, 0x58) && !fn_8012A0C4(0, 0x29)) {
            fn_800FE8C0(state, state[0x90], 4);
        }
        break;
    }
}

void fn_80110B7C(unsigned char *state) {
    struct NodeState {
        unsigned char padding[0x38];
        unsigned short flags;
    };
    struct Node {
        unsigned char padding[0x114];
        struct NodeState state;
    };
    struct PointerTables {
        unsigned char padding[0xd8];
        struct Node *first[32];
        struct Node *second[16];
    };
    struct PointerTables *tables = (struct PointerTables *)state;
    short i;
    struct Node *node;
    struct NodeState *work;

    for (i = 0; i < 16; i++) {
        node = tables->second[i];
        work = (struct NodeState *)((unsigned int)node + 0x114);
        tables->second[i] = 0;
        /* A null node gives the derived work address 0x114. */
        if ((unsigned int)work != 0x114) {
            work->flags = 0;
        }
    }
    for (i = 0; i < 32; i++) {
        node = tables->first[i];
        work = (struct NodeState *)((unsigned int)node + 0x114);
        tables->first[i] = 0;
        if ((unsigned int)work != 0x114) {
            work->flags = 0;
        }
    }
}

void fn_80110BF0(unsigned char *state, int start, int count, int mode, float a, float b, float c, float d) {
    extern float func_801B5C1C(float);
    struct Table { unsigned char padding[0x158]; unsigned char *objects[16]; };
    struct Table *table = (struct Table *)state;
    short i;
    unsigned char *object;
    unsigned char *work;
    *(float *)(state + 0xa4) -= 0.08726646f;
    while (*(float *)(state + 0xa4) >= 3.1415927f)
        *(float *)(state + 0xa4) -= 6.2831855f;
    while (*(float *)(state + 0xa4) <= (-3.1415927f))
        *(float *)(state + 0xa4) += 6.2831855f;
    for (i = 0; i < count; i++) {
        object = table->objects[start + i];
        if (object) {
            work = object + 0x114;
            *(float *)(object + 0xa8) = a;
            *(float *)(object + 0xac) = b;
            *(float *)(object + 0xb0) = c;
            *(float *)(object + 0xb4) = d;
            switch (mode) {
            case 0:
                *(float *)(object + 0x44) = func_801B5C1C((float)i * 0.5235988f + *(float *)(state + 0xa4)) * 10.0f + *(float *)(work + 0x30);
                break;
            case 1:
                *(float *)(object + 0x44) = *(float *)(work + 0x30);
                break;
            }
        }
    }
}

void fn_80110DAC(unsigned char *object) {
    struct Transition {
        unsigned char padding[0x93];
        unsigned char step;
        unsigned char padding2[8];
        short timer;
    };
    struct Transition *state = (struct Transition *)object;
    extern unsigned char *lbl_803381B0;
    extern void *memset_like();
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern const float lbl_80203D50[];
    unsigned char *context = lbl_803381B0;
    unsigned char *work = context + 0x36c;
    switch (state->step) {
    case 0:
        state->timer = 80;
        *(unsigned int *)(context + 0xa98) |= 0x400;
        state->step++;
        break;
    case 1:
        if (--state->timer == 40) {
            fn_800E28FC(0x04000000, 0, 255, 40, 0);
        }
        if (state->timer < 0) {
            unsigned char *context;
            unsigned char *counter_context = lbl_803381B0;
            --*(short *)(counter_context + 0xf2);
            if (*(short *)(counter_context + 0xf2) < 0) {
                *(short *)(counter_context + 0xf2) = 0;
            }
            memset_like(work, 0, 0x208);
            context = lbl_803381B0;
            *(unsigned int *)(context + 0xa80) |= 0x8000;
            *(unsigned int *)(context + 0xa80) |= 0x03ef0000;
            *(float *)(context + 0x52478) = lbl_80203D50[0];
            state->step++;
        }
        break;
    case 2: {
        unsigned char *latest;
        context[0xc97] = 1;
        latest = lbl_803381B0;
        *(unsigned int *)(context + 0xa70) &= ~0x4000u;
        *(unsigned int *)(context + 0xa70) |= 0x8000;
        latest[0x158] = latest[0xc8c];
        lbl_803381B0[0x159] = lbl_803381B0[0xc8d];
        state->step++;
        break;
    }
    }
}

int fn_80110EFC(unsigned char *object)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern int fn_80129D10(int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_801118C4(void);
    extern float fn_800E93E8(float, float, float);
    extern void fn_80111244(unsigned char *, float, float);
    extern const float lbl_80203D54[], lbl_80203D58[], lbl_80203D5C[], lbl_80203D60[];
    extern const float lbl_80203D64[], lbl_80203D68[], lbl_80203D6C[], lbl_80203D70[], lbl_80203D74[];
    float speed = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(object + 0x1100);

    switch (object[0x92]) {
    case 0:
        fn_80129D10(0, 0xc4);
        *(unsigned int *)(object + 0x7a8) &= ~0x20u;
        fn_800E348C(object, 0x45, 0, 4, 1);
        if (*(float *)(object + 0x18c) >= *(float *)(object + 0x828))
            *(float *)(object + 0x2ec) = lbl_80203D54[0];
        else
            *(float *)(object + 0x2ec) = lbl_80203D58[0];
        *(short *)(object + 0x10fc) = 0;
        *(unsigned int *)(object + 0x7e8) = 0x80000100;
        object[0x7e7] = 1;
        *(float *)(object + 0x7ec) = lbl_80203D5C[0];
        *(float *)(object + 0x7f0) = lbl_80203D58[0];
        *(short *)(object + 0x10fe) = 0;
        object[0x830] = 0x80;
        *(unsigned int *)(object + 0x8c) &= ~0xa000u;
        *(float *)(object + 0x7b4) = lbl_80203D60[0];
        *(Vector *)(object + 0x7b8) = *(Vector *)(object + 0x184);
        object[0x92]++;
        /* fall through */
    case 1:
        *(float *)(object + 0x7ec) += speed * lbl_80203D64[0];
        if (fn_800E36CC(object)) object[0x92]++;
        break;
    case 2:
        fn_800E348C(object, 0x46, 0, 4, 1);
        object[0x92]++;
        /* fall through */
    case 3:
        fn_800E36CC(object);
        if ((*(float *)(object + 0x188) <= *(float *)(object + 0x7bc) ||
             *(float *)(object + 0x188) <= *(float *)(object + 0x2d4)) && !object[0x7e7])
            object[0x92]++;
        break;
    case 4:
        fn_80129D10(0, 0x4b);
        fn_800E348C(object, 0x38, 0, 4, 1);
        object[0x92]++;
        /* fall through */
    case 5:
        if (fn_800E36CC(object)) {
            fn_801118C4();
            fn_80129D10(0, 0xbe);
            *(short *)(object + 0x111a) = 0xb4;
            *(short *)(object + 0x111c) = 0;
            *(unsigned int *)(object + 0x7a8) |= 0x10000010;
            return 1;
        }
        break;
    }
    *(float *)(object + 0x194) += fn_800E93E8(*(float *)(object + 0x194), *(float *)(object + 0x2ec), speed * lbl_80203D68[0]);
    while (*(float *)(object + 0x194) >= lbl_80203D54[0])
        *(float *)(object + 0x194) -= lbl_80203D6C[0];
    while (*(float *)(object + 0x194) <= lbl_80203D70[0])
        *(float *)(object + 0x194) += lbl_80203D6C[0];
    *(float *)(object + 0x7b4) += speed * lbl_80203D74[0];
    if (*(float *)(object + 0x7b4) > lbl_80203D58[0])
        *(float *)(object + 0x7b4) = lbl_80203D58[0];
    fn_80111244(object, *(float *)(object + 0x7b4) * speed, *(float *)(object + 0x2ec));
    return 0;
}

void fn_80111244(unsigned char *object, float distance, float angle)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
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
    fn_801C8A50(matrix, (float *)&displacement, (float *)&result);
    *(float *)(object + 0x184) += result.x;
    *(float *)(object + 0x188) += result.y;
    *(float *)(object + 0x18c) += result.z;
}

void fn_801112FC(unsigned char *state)
{
    typedef struct Codes { int values[4][4]; } Codes;
    typedef struct Position { float x, y, z; } Position;
    extern const Codes lbl_80203D7C;
    extern const Position lbl_80203DBC;
    extern const float lbl_80203DC8[];
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_80111C04(unsigned char *);
    Codes codes = lbl_80203D7C;
    Position position = lbl_80203DBC;
    struct Table { unsigned char padding[0x158]; void *effects[16]; };
    struct Table *table = (struct Table *)state;
    short limit = 3;
    short i;
    short row = 0;
    unsigned char *effect;
    for (i = 0; i < limit; i++) {
        if (i > 0) {
            position.x += lbl_80203DC8[0];
        }
        effect = fn_800C5228(codes.values[row][i], 42, (float *)&position, (unsigned short)(21 - i));
        if (effect) {
            fn_80111C04(effect);
            table->effects[i] = effect;
        }
    }
}

void fn_8011142C(unsigned char *state)
{
    typedef struct Codes { int values[6][2]; } Codes;
    typedef struct Position { float x, y, z; } Position;
    extern const Codes lbl_80203DCC;
    extern const Position lbl_80203DFC;
    extern const float lbl_80203E08[];
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_80111C04(unsigned char *);
    Codes codes = lbl_80203DCC;
    Position position = lbl_80203DFC;
    struct Table { unsigned char padding[0x158]; void *effects[16]; };
    struct Table *table = (struct Table *)state;
    short limit = 2;
    short i;
    short row = 0;
    unsigned char *effect;
    for (i = 0; i < limit; i++) {
        if (i > 0) {
            position.x += lbl_80203E08[0];
        }
        effect = fn_800C5228(codes.values[row][i], 42, (float *)&position, (unsigned short)(21 - i));
        if (effect) {
            fn_80111C04(effect);
            table->effects[i + 6] = effect;
        }
    }
}

void fn_80111544(unsigned char *state)
{
    typedef struct Codes { int values[10][10]; } Codes;
    typedef struct Position { float x, y, z; } Position;
    extern const Codes lbl_80203E0C;
    extern const Position lbl_80203F9C;
    extern const float lbl_80203FA8[], lbl_80203FAC[], lbl_80203FB0[];
    extern const float lbl_80203FB4[], lbl_80203FB8[], lbl_80203FBC[], lbl_80203FC0[];
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_80111C04(unsigned char *);
    float spacing = lbl_80203FA8[0];
    float size = lbl_80203FAC[0];
    Codes codes = lbl_80203E0C;
    Position position = lbl_80203F9C;
    struct Table { unsigned char padding[0xd8]; void *effects[10]; };
    struct Table *table = (struct Table *)state;
    short limit = 10;
    short i;
    short row = 0;
    unsigned char *effect;
    unsigned char *work;
    position.x = lbl_80203FB0[0];
    for (i = 0; i < limit; i++) {
        if (i > 0) position.x += spacing;
        if (codes.values[row][i] == 0xba) position.x += lbl_80203FB4[0];
        if (codes.values[row][i] != -1) {
            if (codes.values[row][i] == -65536) {
                position.x -= spacing * lbl_80203FB8[0];
                position.y += lbl_80203FBC[0];
            } else {
                effect = fn_800C5228(codes.values[row][i], 42, (float *)&position, (unsigned short)(21 - i));
                if (effect) {
                    work = effect + 0x114;
                    *(float *)(effect + 0xac) = lbl_80203FC0[0];
                    *(float *)(effect + 0xb0) = lbl_80203FC0[0];
                    fn_80111C04(effect);
                    *(float *)(work + 0x14) = size;
                    table->effects[i] = effect;
                }
            }
        }
    }
}

void fn_8011172C(unsigned char *state)
{
    typedef struct Codes { int values[15][5]; } Codes;
    typedef struct Position { float x, y, z; } Position;
    extern const Codes lbl_80203FC4;
    extern const Position lbl_802040F0;
    extern const float lbl_802040FC[], lbl_80204100[], lbl_80204104[];
    extern const float lbl_80204108[], lbl_8020410C[];
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_80111C04(unsigned char *);
    float spacing = lbl_802040FC[0];
    float size = lbl_80204100[0];
    Codes codes = lbl_80203FC4;
    Position position = lbl_802040F0;
    struct Table { unsigned char padding[0xd8]; void *effects[10]; };
    struct Table *table = (struct Table *)state;
    short limit = 5;
    short i;
    short row = 0;
    unsigned char *effect;
    unsigned char *work;
    position.x = lbl_80204104[0];
    for (i = 0; i < limit; i++) {
        if (i > 0) position.x += spacing;
        if (codes.values[row][i] == 0xbf) position.x += lbl_80204108[0];
        if (codes.values[row][i] != -1) {
            effect = fn_800C5228(codes.values[row][i], 42, (float *)&position, (unsigned short)(21 - i));
            if (effect) {
                work = effect + 0x114;
                *(float *)(effect + 0xac) = lbl_8020410C[0];
                *(float *)(effect + 0xb0) = lbl_8020410C[0];
                fn_80111C04(effect);
                *(float *)(work + 0x14) = size;
                table->effects[i] = effect;
            }
        }
    }
}

void fn_801118C4(void)
{
    typedef struct Codes { int values[4]; } Codes;
    typedef struct Vector { float x, y, z; } Vector;
    typedef struct Positions { Vector values[3]; } Positions;
    typedef struct Colors { int values[3]; } Colors;
    extern const Codes lbl_80204110;
    extern const Positions lbl_80204120;
    extern const Vector lbl_80204144;
    extern const Colors lbl_80204150;
    extern const float lbl_8020415C[], lbl_80204168[], lbl_8020416C[];
    extern const float lbl_80204170[], lbl_80204174[];
    extern void *memset_like();
    extern float fn_8019D704(void);
    extern float fn_8019D6A4(void);
    extern void *fn_800C5228(int, int, float *, int);
    Codes codes = lbl_80204110;
    Positions positions = lbl_80204120;
    Vector initial = lbl_80204144;
    Vector position;
    Colors green;
    Colors red;
    short i, j;
    unsigned char *effect, *work;
    float random, spacing;

    memset_like(&green, 0, sizeof(green));
    red = lbl_80204150;
    for (i = 0; i < 3; i++) {
        random = fn_8019D704() * lbl_8020415C[0];
        position = initial;
        spacing = 48 + i * 16;
        for (j = 0; j < 4; j++) {
            positions.values[i].x += spacing;
            position.x -= spacing;
            effect = fn_800C5228(codes.values[j], 42, (float *)&positions.values[i], (unsigned short)(21 - j - i * 4));
            if (effect) {
                work = effect + 0x114;
                *(float *)(effect + 0x98) = lbl_80204168[0];
                *(float *)(work + 0x14) = i / 2 + lbl_8020416C[0];
                *(float *)(effect + 0xb4) = lbl_80204170[0];
                *(float *)(effect + 0xb0) = green.values[i];
                *(float *)(effect + 0xac) = red.values[i];
                *(float *)(effect + 0x230) = position.x;
                *(float *)(effect + 0x234) = position.y;
                *(float *)(effect + 0x7c) = random;
                *(short *)(work + 0x34) = 10;
                *(short *)(work + 0x36) = fn_8019D6A4() * lbl_80204174[0] + (3 - i) * 10;
                *(short *)(work + 0x3a) = i * 20;
                *(unsigned char *)(effect + 0xa5) = 4;
                *(unsigned int *)(effect + 0xd0) |= 0x4000;
            }
        }
    }
}

void fn_80111C04(unsigned char *object) {
    extern const float lbl_80204178[], lbl_8020417C[], lbl_80204180[];
    extern const float lbl_80204184[], lbl_80204188[];
    unsigned char *work;

    if (object) {
        work = object + 0x114;
        *(float *)(object + 0x98) = lbl_80204178[0];
        *(float *)(work + 0x14) = lbl_8020417C[0];
        *(float *)(object + 0xb4) = lbl_80204180[0];
        *(unsigned int *)(object + 0x22c) |= 0x40000;
        *(float *)(object + 0x230) = lbl_80204184[0];
        *(float *)(object + 0x234) = lbl_80204188[0];
        *(float *)(object + 0x7c) = lbl_80204188[0];
        *(short *)(work + 0x34) = 10;
        *(short *)(work + 0x38) = -1;
        *(short *)(work + 0x36) = 0;
        *(short *)(work + 0x3a) = 0;
        *(unsigned int *)(object + 0xd0) |= 0x4000;
        *(float *)(work + 0x30) = *(float *)(object + 0x44);
        object[0xa5] = 4;
    }
}

void fn_80111C98(unsigned char *object) {
    struct Transition {
        unsigned char padding[0x93];
        unsigned char step;
        unsigned char padding2[8];
        short timer;
    };
    struct Transition *state = (struct Transition *)object;
    extern unsigned char *lbl_803381B0;
    extern void *memset_like();
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8011A468(void);
    extern const float lbl_8020418C[];
    unsigned char *context = lbl_803381B0;
    unsigned char *work = context + 0x36c;
    switch (state->step) {
    case 0:
        state->timer = 80;
        *(unsigned int *)(context + 0xa98) |= 0x400;
        state->step++;
        break;
    case 1:
        if (--state->timer == 40) {
            fn_800E28FC(0x04000000, 0, 255, 40, 0);
        }
        if (state->timer < 0) {
            unsigned char *context;
            memset_like(work, 0, 0x208);
            context = lbl_803381B0;
            *(unsigned int *)(context + 0xa80) |= 0x8000;
            *(unsigned int *)(context + 0xa80) |= 0x03ef0000;
            *(float *)(context + 0x52478) = lbl_8020418C[0];
            state->step++;
        }
        break;
    case 2: {
        unsigned char *latest;
        context[0xc97] = 1;
        latest = lbl_803381B0;
        *(unsigned int *)(context + 0xa70) &= ~0xc000u;
        *(unsigned int *)(context + 0xa70) |= 0x20000;
        latest[0x158] = latest[0x15a];
        lbl_803381B0[0x159] = lbl_803381B0[0x15b];
        fn_8011A468();
        state->step++;
        break;
    }
    }
}

void fn_80111DCC(void) {
    struct Enemy {
        unsigned char pad0[0x250];
        void *owner;
        unsigned char pad1[0x7a8 - 0x254];
        unsigned int flags;
        unsigned char pad2[0x1270 - 0x7ac];
    };
    struct Object {
        unsigned char pad0[0x94];
        unsigned char kind;
        unsigned char pad1[0x250 - 0x95];
        void *owner;
        unsigned char pad2[0xa88 - 0x254];
    };
    struct Context {
        unsigned char pad0[4];
        struct Enemy *enemies;
        struct Object *objects;
        unsigned char pad1[0x38 - 0xc];
        int enemy_count;
        int object_count;
    };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8019C7CC(void *);
    struct Enemy *enemy;
    struct Object *object;

    for (enemy = ((struct Context *)lbl_803381B0)->enemies;
         enemy < ((struct Context *)lbl_803381B0)->enemies + ((struct Context *)lbl_803381B0)->enemy_count;
         enemy++) {
        if (enemy->owner && enemy->owner == lbl_802C6280) {
            enemy->flags |= 0x80000000;
        }
    }
    for (object = ((struct Context *)lbl_803381B0)->objects;
         object < ((struct Context *)lbl_803381B0)->objects + ((struct Context *)lbl_803381B0)->object_count;
         object++) {
        if (object->owner && object->kind != 8 && object->kind != 0x49 &&
            object->kind != 0x4a && object->kind != 0xea && object->kind != 0xeb &&
            object->owner == lbl_802C6280) {
            fn_8019C7CC(object);
        }
    }
}

void fn_80111EE0(unsigned char *state) {
    extern void (*lbl_80227640[])(unsigned char *);
    lbl_80227640[state[0x90]](state);
}

void fn_80111F18(unsigned char *raw)
{
    struct State {
        unsigned char pad[0x91];
        unsigned char step;
        unsigned char pad2[0x9c - 0x92];
        short handle, timer, delay;
    };
    struct State *state = (struct State *)raw;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void fn_80112794(void);
    extern int fn_800FE1AC(void *, int);
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern void fn_80005108(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void fn_801128E0(void);
    extern int fn_801121DC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800E2A5C(int);
    extern void *memset_like();
    unsigned char *player = lbl_802C6280;
    unsigned char *object;
    switch (state->step) {
    case 0: {
        unsigned char *context = lbl_803381B0;
        *(unsigned int *)(context + 0xa80) |= 0xc000;
        *(unsigned int *)(context + 0xa80) &= ~0x00300000u;
        *(unsigned int *)(context + 0xa80) |= 0x030c0000;
        *(unsigned int *)(context + 0xa70) |= 0x08000000;
        fn_80112794();
        object = *(unsigned char **)(player + 0x774);
        if (object) {
            *(unsigned int *)(object + 0xd0) |= 0x1000;
        }
        state->delay = 5;
        if ((*(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000u) == 0 &&
            !(*(unsigned int *)(lbl_803381B0 + 0x114) & 0x04000000)) {
            fn_800FE1AC(player, 0);
        }
        state->step++;
        /* Fall through to start the countdown immediately. */
    }
    case 1:
        fn_80003480();
        fn_800050EC(0, 2, 0);
        if (--state->delay < 0) {
            fn_80005108(0, 1);
            state->step++;
        }
        break;
    case 2: {
        unsigned char *initial = lbl_803381B0;
        unsigned char *context;
        *(unsigned int *)(initial + 0xa80) |= 0x18000000;
        *(unsigned int *)(initial + 0xa80) &= ~0x0003c000u;
        state->handle = fn_800E28FC(0x04000000, 255, 128, 60, 0);
        fn_80129D10(0, 192);
        fn_801128E0();
        *(unsigned int *)(player + 0x2c4) &= ~0x40000u;
        context = lbl_803381B0;
        *(unsigned int *)(*(unsigned char **)context + 0x2c4) &= ~0x40000u;
        state->timer = 120;
        *(unsigned int *)(player + 0x7a8) &= ~1u;
        *(unsigned int *)(player + 0x8c) &= ~0x2000u;
        if ((*(unsigned int *)(context + 0xc8c) & 0xffff0000u) == 0x02000000) {
            state->step = 5;
        } else {
            state->step++;
        }
        break;
    }
    case 3:
        if (--state->timer < 0) {
            state->timer = 0;
            if (fn_801121DC(raw)) {
                state->step++;
            }
        }
        break;
    case 4:
        state->timer = 0;
        state->step++;
        break;
    case 5: {
        unsigned char *context = lbl_803381B0;
        *(unsigned int *)(context + 0xa80) &= 0xa4f3ffffu;
        *(unsigned int *)(context + 0xa70) &= ~0x08000000u;
        *(unsigned int *)(player + 0x7a8) |= 1;
        *(unsigned int *)(player + 0x8c) |= 0x2000;
        if ((*(unsigned int *)(context + 0xc8c) & 0xffff0000u) == 0x02000000) {
            fn_800FE8C0(player, 1, 23);
        }
        {
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)(context + 0xa70) &= ~0xc000u;
            *(unsigned int *)(context + 0xa74) |= 0x01000000;
        }
        fn_800E2A5C(state->handle);
        fn_800E28FC(0x14000000, 128, 0, 30, 0);
        memset_like(state, 0, 0x208);
        break;
    }
    }
}

int fn_801121DC(unsigned char *state)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80204190[], lbl_80204194[], lbl_80204198[];
    extern const float lbl_8020419C[], lbl_802041A0[], lbl_802041A4[];
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8019D630(void);
    extern int fn_80129D10(int, int);
    unsigned char *player = lbl_802C6280;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484) * *(float *)(player + 0x1100);

    switch (state[0x92]) {
    case 0:
        *(unsigned int *)(context + 0xa80) &= ~0x000c0000u;
        *(unsigned int *)(context + 0xa80) &= ~0x03000000u;
        fn_800FE8C0(player, 6, 0);
        fn_800E348C(player, 6, 0, 0, 0);
        *(float *)(player + 0x184) = lbl_80204190[0];
        *(float *)(player + 0x7ec) = lbl_80204194[0];
        if (fn_8019D630() & 1) {
            fn_80129D10(0, 13);
        } else {
            fn_80129D10(0, 14);
        }
        fn_80129D10(0, 69);
        *(unsigned int *)(*(unsigned char **)(player + 0x774) + 0xd0) &= ~0x1000u;
        *(unsigned int *)(player + 0x8c) |= 0x4000;
        state[0x92]++;
    case 1:
        if (*(float *)(player + 0x7ec) < lbl_80204198[0]) {
            *(unsigned int *)(player + 0x8c) |= 0x2000;
            state[0x92]++;
        }
        break;
    case 2:
        if (*(float *)(player + 0x188) == *(float *)(player + 0x2d4)) {
            fn_80129D10(0, 90);
            state[0x92]++;
        }
        break;
    }
    if (*(float *)(player + 0x7ec) < lbl_80204198[0]) {
        *(float *)(player + 0x7ec) += step * lbl_8020419C[0];
    } else {
        *(unsigned int *)(player + 0x8c) |= 0x2000;
        *(float *)(player + 0x7ec) += step * lbl_8020419C[0];
    }
    *(float *)(player + 0x2e0) = *(float *)(player + 0x188) + lbl_802041A0[0];
    *(float *)(player + 0x184) += step * lbl_802041A4[0];
    if (*(float *)(player + 0x184) > lbl_80204198[0]) {
        *(float *)(player + 0x184) = lbl_80204198[0];
        if (*(float *)(player + 0x188) == *(float *)(player + 0x2d4)) {
            fn_800FE8C0(player, 1, 0);
            return 1;
        }
    }
    return 0;
}

void fn_801123EC(void) {
    extern unsigned char *lbl_803381B0;
    extern void fn_80112430(void);
    extern void fn_801125C8(void);

    if (*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x8000) {
        fn_80112430();
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xa74) & 0x01000000) {
        fn_801125C8();
    }
}

void fn_80112430(void) {
    struct Entry { unsigned char id; unsigned char padding[3]; int value; };
    struct Table { int count; struct Entry *entries; };
    extern struct Table *lbl_8022767C[][7];
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    unsigned char *context = lbl_803381B0;
    struct Table *table = lbl_8022767C[(signed char)context[0xc8c]][(signed char)context[0xc8d]];
    struct Actor {
        unsigned char padding0[0x90];
        unsigned char state;
        unsigned char padding1[3];
        unsigned char id;
        unsigned char padding2[0xa14 - 0x95];
        unsigned int bits[(0x1270 - 0xa14) / 4];
    };
    struct Actor *actor;
    struct Entry *entry;
    short i;
    if (table) {
        for (actor = *(struct Actor **)(context + 4);
             actor < *(struct Actor **)(lbl_803381B0 + 4) + *(int *)(lbl_803381B0 + 0x38);
             actor++) {
            for (i = 0; i < table->count; i++) {
                if (actor->bits[i >> 5] & (0x80000000u >> (i & 31))) goto next_actor;
                entry = &table->entries[i];
                if (entry->id == actor->id && actor->state != 0) {
                    fn_800FE8C0(actor, 6, 0);
                    if (entry->value != -1) {
                        if (actor->id == 6 || actor->id == 12 || actor->id == 4 || actor->id == 7 || actor->id == 0xa9) {
                            fn_800A42C4((unsigned char *)actor, entry->value, 0, 1, 0);
                        } else {
                            fn_800E348C((unsigned char *)actor, entry->value, 0, 1, 0);
                        }
                    }
                    actor->bits[i >> 5] |= 0x80000000u >> (i & 31);
                }
            }
        next_actor:;
        }
    }
}

void fn_801125C8(void) {
    struct Entry { unsigned char id; unsigned char padding[3]; int value; };
    struct Table { int count; struct Entry *entries; };
    extern struct Table *lbl_8022767C[][7];
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *context = lbl_803381B0;
    struct Table *table = lbl_8022767C[(signed char)context[0xc8c]][(signed char)context[0xc8d]];
    struct Actor {
        unsigned char padding0[0x90];
        unsigned char state;
        unsigned char padding1[3];
        unsigned char id;
        unsigned char padding2[0xa14 - 0x95];
        unsigned int bits[(0x1270 - 0xa14) / 4];
    };
    struct Actor *actor;
    short i;
    if (table) {
        for (actor = *(struct Actor **)(context + 4);
             actor < *(struct Actor **)(lbl_803381B0 + 4) + *(int *)(lbl_803381B0 + 0x38);
             actor++) {
            for (i = 0; i < table->count; i++) {
                if ((actor->bits[i >> 5] & (0x80000000u >> (i & 31))) &&
                    *(unsigned char *)((int)table->entries + (i << 3)) == actor->id && actor->state == 6) {
                    fn_800FE8C0(actor, 1, 0);
                }
            }
        }
        *(unsigned int *)(lbl_803381B0 + 0xa74) &= ~0x1000000u;
    }
}

int fn_801126EC(void) {
    extern unsigned char *lbl_803381B0;
    extern void fn_80111EE0(unsigned char *state);
    extern void fn_80112758(void);
    unsigned char *context = lbl_803381B0;
    unsigned char *state = context + 0x36c;

    if (*(unsigned int *)(context + 0xa70) & 0x8000) {
        fn_80111EE0(state);
        if (state[0x91] == 0) {
            return 1;
        }
    }
    fn_80112758();
    return lbl_803381B0[0xc97] == 1;
}

void fn_80112758(void) {
    extern unsigned char *lbl_803381B0;
    extern void fn_801100B8(unsigned char *state);
    unsigned char *context = lbl_803381B0;
    unsigned char *state = context + 0x164;

    if (*(unsigned int *)(context + 0xa70) & 0x4000) {
        *(unsigned int *)(context + 0xa70) |= 0x08000000;
        fn_801100B8(state);
    }
}

void fn_80112794(void) {
    typedef struct Vector { float x, y, z; } Vector;
    typedef struct Spawn { Vector position; float angle; } Spawn;
    typedef struct Stage { float padding[2]; float angle, y, z; float last; } Stage;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern Spawn *lbl_80227EC4[][7];
    extern Stage *lbl_8023B7C4[];
    extern float lbl_802041A8[];
    unsigned char *player = lbl_802C6280;
    short index = 0;
    Spawn *spawn = 0;
    Vector position;
    float angle;
    if ((signed char)lbl_803381B0[0x57c] == -1) {
        index = 0;
    } else {
        index = (signed char)lbl_803381B0[0x57c] + 1;
    }
    spawn = lbl_80227EC4[(signed char)lbl_803381B0[0xc8c]][(signed char)lbl_803381B0[0xc8d]] + index;
    if (spawn) {
        position = spawn->position;
        angle = spawn->angle;
    } else {
        Stage *stage = &lbl_8023B7C4[(signed char)lbl_803381B0[0xc8c]][(signed char)lbl_803381B0[0xc8d]];
        position.x = lbl_802041A8[0];
        position.y = stage->y;
        position.z = stage->z;
        angle = stage->angle;
    }
    *(Vector *)(player + 0x25c) = *(Vector *)(player + 0x60) =
        *(Vector *)(player + 0x1b4) = *(Vector *)(player + 0x184) = position;
    player[0x830] = 0;
    *(float *)(player + 0x2ec) = *(float *)(player + 0x194) = angle;
    *(float *)(player + 0x2d4) = *(float *)(player + 0x188);
}

void fn_801128E0(void)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern const Vector lbl_802041AC, lbl_802041B8;
    extern unsigned char *lbl_803381B0;
    extern void *fn_800C5228(int, int, float *, int);
    Vector position = lbl_802041AC;
    Vector target = lbl_802041B8;
    unsigned char *effect;
    unsigned char *work;

    *(unsigned int *)(lbl_803381B0 + 0xa8c) &= ~0x00800000u;
    effect = fn_800C5228(11, 35, (float *)&position, 3);
    if (effect) {
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 0;
        *(float *)(effect + 0x58) = 20.0f;
        *(float *)(effect + 0x98) = 2.0f;
    }
    position.x += 40.0f;
    target.x += 40.0f;
    effect = fn_800C5228(23, 35, (float *)&position, 3);
    if (effect) {
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 5;
        *(float *)(effect + 0x58) = 20.0f;
        *(float *)(effect + 0x98) = 2.0f;
    }
    position.x += 40.0f;
    target.x += 40.0f;
    effect = fn_800C5228(24, 35, (float *)&position, 3);
    if (effect) {
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 10;
        *(float *)(effect + 0x58) = 20.0f;
        *(float *)(effect + 0x98) = 2.0f;
    }
    position.x += 40.0f;
    target.x += 40.0f;
    effect = fn_800C5228(178, 35, (float *)&position, 3);
    if (effect) {
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 15;
        *(float *)(effect + 0x58) = 20.0f;
        *(float *)(effect + 0x98) = 2.0f;
    }
    position.x += 40.0f;
    target.x += 40.0f;
    effect = fn_800C5228(179, 35, (float *)&position, 3);
    if (effect) {
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 20;
        *(float *)(effect + 0x58) = 20.0f;
        *(float *)(effect + 0x98) = 2.0f;
    }
    position.x += 40.0f;
    target.x += 40.0f;
    effect = fn_800C5228(185, 35, (float *)&position, 3);
    if (effect) {
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 25;
        *(float *)(effect + 0x58) = 20.0f;
        *(float *)(effect + 0x98) = 2.0f;
    }
    position.x = -256.0f;
    position.y = 370.0f;
    target.x = -5.0f;
    target.y = 370.0f;
    effect = fn_800C5228(24, 35, (float *)&position, 3);
    if (effect) {
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 50;
        *(float *)(effect + 0x58) = 20.0f;
        *(float *)(effect + 0x98) = 2.0f;
    }
    position.x += 40.0f;
    target.x += 40.0f;
    effect = fn_800C5228(180, 35, (float *)&position, 3);
    if (effect) {
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 55;
        *(float *)(effect + 0x58) = 20.0f;
        *(float *)(effect + 0x98) = 2.0f;
    }
    position.x += 40.0f;
    target.x += 40.0f;
    effect = fn_800C5228(181, 35, (float *)&position, 3);
    if (effect) {
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 60;
        *(float *)(effect + 0x58) = 20.0f;
        *(float *)(effect + 0x98) = 2.0f;
    }
    position.x += 40.0f;
    target.x += 40.0f;
    effect = fn_800C5228(182, 35, (float *)&position, 3);
    if (effect) {
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 65;
        *(float *)(effect + 0x58) = 20.0f;
        *(float *)(effect + 0x98) = 2.0f;
    }
    position.x += 40.0f;
    target.x += 40.0f;
    effect = fn_800C5228(183, 35, (float *)&position, 3);
    if (effect) {
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 70;
        *(float *)(effect + 0x58) = 20.0f;
        *(float *)(effect + 0x98) = 2.0f;
    }
    position.x += 40.0f;
    target.x += 40.0f;
    effect = fn_800C5228(184, 35, (float *)&position, 3);
    if (effect) {
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 75;
        *(float *)(effect + 0x58) = 20.0f;
        *(float *)(effect + 0x98) = 2.0f;
    }
    position.x += 30.0f;
    target.x += 40.0f;
    effect = fn_800C5228(185, 35, (float *)&position, 3);
    if (effect) {
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 80;
        *(float *)(effect + 0x58) = 20.0f;
        *(float *)(effect + 0x98) = 2.0f;
    }
    position.x = -256.0f;
    position.y = 170.0f;
    target.x = 20.0f;
    target.y = 190.0f;
    effect = fn_800C5228(0, 35, (float *)&position, 3);
    if (effect) {
        work = effect + 0x114;
        *(Vector *)(effect + 0x120) = target;
        *(short *)(work + 0x24) = 0;
        *(short *)(work + 0x26) = 100;
        *(float *)(effect + 0x90) = 2.2f;
        *(float *)(effect + 0x94) = 1.3f;
        *(unsigned int *)(effect + 0xd0) |= 0x4000;
        *(float *)(effect + 0x7c) = 3736.0f;
        *(float *)(effect + 0x230) = -256.0f;
        *(float *)(effect + 0x58) = 20.0f;
        effect[0xa5] = 2;
    }
    position.x = -256.0f;
    position.y = 226.0f;
    target.x = 50.0f;
    target.y = 256.0f;
    effect = fn_800C5228(0, 35, (float *)&position, 3);
    if (effect) {
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 0;
        *(float *)(effect + 0x90) = 2.0f;
        *(float *)(effect + 0x94) = 1.3f;
        *(unsigned int *)(effect + 0xd0) |= 0x4000;
        *(float *)(effect + 0x7c) = 2048.0f;
        *(float *)(effect + 0x58) = 20.0f;
        effect[0xa5] = 1;
    }
    position.x = -296.0f;
    position.y = 340.0f;
    effect = fn_800C5228(4, 35, (float *)&position, 3);
    if (effect) {
        target.x = 10.0f;
        *(Vector *)(effect + 0x120) = target;
        *(short *)(effect + 0x138) = 0;
        *(unsigned int *)(effect + 0x10c) = 0x01040500;
        *(float *)(effect + 0xa8) = 48.0f;
        *(float *)(effect + 0xac) = 48.0f;
        *(float *)(effect + 0xb0) = 48.0f;
        *(float *)(effect + 0xb4) = 128.0f;
        *(float *)(effect + 0x94) = 10.0f;
        *(float *)(effect + 0x90) = 10.0f;
        *(float *)(effect + 0x58) = 20.0f;
        effect[0xa5] = 1;
    }
}

struct MenuWidgetPositionNode;

int fn_80113124(void *raw)
{
    struct Vector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern signed char lbl_803381B8;
    extern unsigned char lbl_802C6280[];
    extern unsigned int lbl_8026E958[];
    extern const signed char lbl_8020423C[];
    extern const float lbl_80204274[];
    extern int lbl_80228000[][3][5], lbl_8022800C[][3][5], lbl_80228010[][3][5];
    extern int lbl_80227FDC[], lbl_80227FF4[], lbl_8022812C[];
    extern struct Vector lbl_80228150[];
    extern void *memset_like();
    /* ProDG emits memset for the zero-filled suffixes of local strings. */
    extern void *memset(void *, int, unsigned int) __attribute__((alias("memset_like")));
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8011B688(signed char *, int, int, int, float, void **);
    extern void *fn_800D6CE4(int, int, int, int, float);
    extern void fn_80113FE0(void);
    extern void fn_8011B394(struct MenuWidgetPositionNode **, float, int);
    extern void fn_80113D50(void *);
    extern int fn_8012A2E8(int, int, int);

    struct CompletionContext {
        unsigned char pad[0xd4];
        unsigned int flags;
        unsigned char pad2[0xf1 - 0xd8];
        signed char difficulty;
        unsigned char pad3[0x160 - 0xf2];
        signed char character;
    };
    unsigned char *event = raw;
    unsigned char *state = lbl_803381B0 + 0x780;
    struct Records { unsigned char grades[4][10], cleared[4][10]; };
    struct Records *records = (struct Records *)(lbl_803381B0 + 0x730);
    signed char stage[4] = "ST?";
    signed char result_buffer[10] = "RESULT";
    signed char kids_buffer[10] = "KIDS";
    signed char adults_buffer[10] = "ADULTS";
    signed char rated_buffer[10] = "@-RATED";
    signed char super_rated_buffer[10];
    struct Vector position;
    unsigned char i, j;
    int category;
    int use_text_header = 0;

    __builtin_memcpy(super_rated_buffer, lbl_8020423C, 9);
    memset_like(super_rated_buffer + 9, 0, 1);

    {
        float scale = 0.3f;

        switch (state[4]) {
        case 0: {
            unsigned char *player;
            *(unsigned int *)(lbl_803381B0 + 0xa8c) &= ~0x04000000u;
            *(short *)(state + 0x14) = 0;
            *(short *)(state + 0x16) = 0;
            position.x = 256.0f;
            position.y = 224.0f;
            position.z = 0.0f;
            {
                void *created = fn_800C5228(0x340, 0, (float *)&position, 20);
                player = lbl_802C6280;
                *(void **)(player + 0x101c) = created;
            }
            *(float *)(*(unsigned char **)(player + 0x101c) + 0x90) = 64.0f;
            *(unsigned int *)(*(unsigned char **)(player + 0x101c) + 0xd0) |= 0x100000;
            position.x = 256.0f;
            position.y = 224.0f;
            position.z = 0.0f;
            *(void **)(player + 0x1020) = fn_800C5228(0x341, 0, (float *)&position, 19);
            *(unsigned int *)(*(unsigned char **)(player + 0x1020) + 0x10c) = 0x01040100;
            *(float *)(*(unsigned char **)(player + 0x1020) + 0xb4) = 64.0f;
            *(struct Vector *)(*(unsigned char **)(player + 0x1020) + 0x80) = position;
            *(unsigned int *)(*(unsigned char **)(player + 0x1020) + 0xd0) |= 0x100000;
            position.y -= 448.0f;
            *(void **)(player + 0x1024) = fn_800C5228(0x341, 0, (float *)&position, 19);
            *(unsigned int *)(*(unsigned char **)(player + 0x1024) + 0x10c) = 0x01040100;
            *(float *)(*(unsigned char **)(player + 0x1024) + 0xb4) = 64.0f;
            *(struct Vector *)(*(unsigned char **)(player + 0x1024) + 0x80) = position;
            *(unsigned int *)(*(unsigned char **)(player + 0x1024) + 0xd0) |= 0x100000;
            position.x += 512.0f;
            *(void **)(player + 0x1028) = fn_800C5228(0x341, 0, (float *)&position, 19);
            *(unsigned int *)(*(unsigned char **)(player + 0x1028) + 0x10c) = 0x01040100;
            *(float *)(*(unsigned char **)(player + 0x1028) + 0xb4) = 64.0f;
            *(struct Vector *)(*(unsigned char **)(player + 0x1028) + 0x80) = position;
            *(unsigned int *)(*(unsigned char **)(player + 0x1028) + 0xd0) |= 0x100000;
            position.y += 448.0f;
            *(void **)(player + 0x102c) = fn_800C5228(0x341, 0, (float *)&position, 19);
            *(unsigned int *)(*(unsigned char **)(player + 0x102c) + 0x10c) = 0x01040100;
            *(float *)(*(unsigned char **)(player + 0x102c) + 0xb4) = 64.0f;
            *(struct Vector *)(*(unsigned char **)(player + 0x102c) + 0x80) = position;
            *(unsigned int *)(*(unsigned char **)(player + 0x102c) + 0xd0) |= 0x100000;
            fn_8012A0E4(0, 13);
            ++state[4];
        }
        /* fall through */
        case 1:
            fn_8011B688(result_buffer, 56, 64, 2, 0.5f, (void **)(event + 0x158));
            {
                unsigned char *sprite = fn_800D6CE4(
                    (short)(lbl_80228150[(signed char)lbl_803381B0[0x15d]].x + 276.0f),
                    (short)(lbl_80228150[(signed char)lbl_803381B0[0x15d]].y + 40.0f),
                    0, lbl_8022812C[(signed char)lbl_803381B0[0x15d]], 1.0f);
                *(unsigned int *)(sprite + 0x22c) &= ~0x40000u;
            }
            fn_80113FE0();
            if (lbl_803381B0[0xf1] == 0) {
                category = 0;
                fn_8011B688(kids_buffer, lbl_80228000[lbl_803381B8][0][0], 114, 2, 0.3f, 0);
            } else {
                unsigned char *sprite;
                if (*(unsigned int *)(lbl_803381B0 + 0xd4) & 2)
                    category = 2;
                else if (*(unsigned int *)(lbl_803381B0 + 0xd4) & 1)
                    category = 1;
                else
                    category = 0;
                sprite = 0;
                switch (category) {
                case 0:
                    if (use_text_header) {
                        fn_8011B688(adults_buffer, lbl_80228000[lbl_803381B8][0][0], 114, 2, 0.3f, 0);
                    } else {
                        int lang = lbl_803381B8;
                        int (*coordinates)[3][5] = lbl_80228000;
                        int *codes = lbl_80227FF4;
                        register float header_scale asm("fr1") = lbl_80204274[0];
                        sprite = fn_800D6CE4((short)coordinates[lang][0][0], 96, 0, codes[0], header_scale);
                    }
                    break;
                case 1:
                    if (use_text_header) {
                        fn_8011B688(adults_buffer, lbl_80228000[lbl_803381B8][category][0], 114, 2, 0.3f, 0);
                    } else {
                        int lang = lbl_803381B8;
                        int (*coordinates)[3][5] = lbl_80228000;
                        int *codes = lbl_80227FF4;
                        register float header_scale asm("fr1") = lbl_80204274[0];
                        sprite = fn_800D6CE4((short)coordinates[lang][category][0], 96, 0, codes[0], header_scale);
                    }
                    fn_8011B688(rated_buffer, lbl_80228000[lbl_803381B8][category][1], 114, 2, 0.3f, 0);
                    break;
                case 2:
                    if (use_text_header) {
                        fn_8011B688(adults_buffer, lbl_80228000[lbl_803381B8][category][0], 114, 2, scale, 0);
                    } else {
                        int lang = lbl_803381B8;
                        int (*coordinates)[3][5] = lbl_80228000;
                        int *codes = lbl_80227FF4;
                        register float header_scale asm("fr1") = lbl_80204274[0];
                        sprite = fn_800D6CE4((short)coordinates[lang][category][0], 96, 0, codes[0], header_scale);
                    }
                    fn_8011B688(rated_buffer, lbl_80228000[lbl_803381B8][category][1], 114, 2, scale, 0);
                    fn_8011B688(super_rated_buffer, lbl_80228000[lbl_803381B8][category][2] + 16, 114, 2, scale, 0);
                    break;
                }
                if (sprite)
                    *(unsigned int *)(sprite + 0x22c) &= ~0x40000u;
            }
            for (i = 1; i <= 7; ++i) {
                stage[2] = i + '0';
                fn_8011B688(stage, lbl_8022800C[lbl_803381B8][category][0], i * 40 + 122, 2, 0.3f, 0);
                if (lbl_803381B0[0xf1] == 0) {
                    for (j = 0; j < 1; ++j) {
                        unsigned char *sprite;
                        if (records->grades[j][i - 1] != 5) {
                            if (records->grades[j][i - 1] & 0x80) {
                                if (records->cleared[j][i - 1])
                                    sprite = fn_800D6CE4((short)((unsigned short)lbl_80228010[lbl_803381B8][category][0] + j * 128), (short)(i * 40 + 89), 4, 366, 0.9f);
                                else
                                    sprite = fn_800D6CE4((short)((unsigned short)lbl_80228010[lbl_803381B8][category][0] + j * 128), (short)(i * 40 + 89), 4, lbl_80227FDC[records->grades[j][i - 1] & 0x7f], 0.9f);
                                records->grades[j][i - 1] &= 0x7f;
                            } else {
                                if (records->cleared[j][i - 1])
                                    sprite = fn_800D6CE4((short)((unsigned short)lbl_80228010[lbl_803381B8][category][0] + j * 128), (short)(i * 40 + 89), 0, 366, 0.9f);
                                else
                                    sprite = fn_800D6CE4((short)((unsigned short)lbl_80228010[lbl_803381B8][category][0] + j * 128), (short)(i * 40 + 89), 0, lbl_80227FDC[records->grades[j][i - 1]], 0.9f);
                            }
                            *(unsigned int *)(sprite + 0x22c) &= ~0x40000u;
                        }
                    }
                } else {
                    for (j = 0; j < category + 1; ++j) {
                        unsigned char *sprite;
                        if (records->grades[j + 1][i - 1] != 5) {
                            if (records->grades[j + 1][i - 1] & 0x80) {
                                if (records->cleared[j + 1][i - 1])
                                    sprite = fn_800D6CE4((short)((unsigned short)lbl_80228010[lbl_803381B8][category][0] + j * 128), (short)(i * 40 + 89), 4, 366, 0.9f);
                                else
                                    sprite = fn_800D6CE4((short)((unsigned short)lbl_80228010[lbl_803381B8][category][0] + j * 128), (short)(i * 40 + 89), 4, lbl_80227FDC[records->grades[j + 1][i - 1] & 0x7f], 0.9f);
                                records->grades[j + 1][i - 1] &= 0x7f;
                            } else {
                                if (records->cleared[j + 1][i - 1])
                                    sprite = fn_800D6CE4((short)((unsigned short)lbl_80228010[lbl_803381B8][category][0] + j * 128), (short)(i * 40 + 89), 0, 366, 0.9f);
                                else
                                    sprite = fn_800D6CE4((short)((unsigned short)lbl_80228010[lbl_803381B8][category][0] + j * 128), (short)(i * 40 + 89), 0, lbl_80227FDC[records->grades[j + 1][i - 1]], 0.9f);
                            }
                            *(unsigned int *)(sprite + 0x22c) &= ~0x40000u;
                        }
                    }
                }
            }
            asm("" : : "r"(records));
            if (((struct CompletionContext *)lbl_803381B0)->difficulty > 0) {
                for (i = 1; i <= 3; ++i) {
                    int count = 0;
                    for (j = 0; j <= 6; ++j)
                        if (records->cleared[i][j])
                            ++count;
                    if (count == 7) {
                        struct CompletionContext *current = (struct CompletionContext *)lbl_803381B0;
                        if (current->character == 0)
                            current->flags |= 0x1000;
                        else if (current->character == 6)
                            current->flags |= 0x2000;
                        else if (current->character == 7)
                            current->flags |= 0x8000;
                        else if (current->character == 8)
                            current->flags |= 0x4000;
                    }
                }
            }
            ++state[4];
            /* fall through */
        case 2:
            fn_8011B394((struct MenuWidgetPositionNode **)(event + 0x158), 64.0f, 0);
            fn_80113D50(raw);
            if (lbl_8026E958[0] & 0x100) {
                fn_8012A2E8(0, 200, 0);
                state[4] = 0;
                return 1;
            }
            break;
        }
    }
    return 0;
}

void fn_80113D50(void *unused) {
    extern unsigned char *lbl_803381B0;
    extern unsigned char *lbl_802C72A0[14];
    extern unsigned char *lbl_802C729C[];
    extern unsigned char lbl_802281BC[][3];
    unsigned char *state = lbl_803381B0 + 0x780;
    unsigned char *object;
    unsigned char *color;
    int i;
    int index;
    float t;

    for (i = 0, object = lbl_802C72A0[0]; i < 4 && object; i++, object += 0x388) {
        float x = *(float *)(object + 0x80);
        float y = *(float *)(object + 0x84);
        *(float *)(object + 0x40) = x - *(short *)(state + 0x16) * 512.0f / 600.0f;
        *(float *)(object + 0x44) = y + *(short *)(state + 0x16) * 448.0f / 600.0f;
    }
    if (++*(short *)(state + 0x16) > 600) {
        for (i = 0, object = lbl_802C72A0[0]; i < 4 && object; i++, object += 0x388) {
            *(float *)(object + 0x40) = *(float *)(object + 0x80);
            *(float *)(object + 0x44) = *(float *)(object + 0x84);
        }
        *(short *)(state + 0x16) = 0;
    }
    *(unsigned short *)(state + 0x18) += 3;
    index = (*(unsigned short *)(state + 0x18) >> 8) & 15;
    color = lbl_802C729C[0];
    if (index > 5) {
        *(unsigned short *)(state + 0x18) &= 255;
        index = 0;
    }
    t = (int)state[0x19] * 0.00390625f;
    if (color) {
        *(float *)(color + 0xa8) = (unsigned int)lbl_802281BC[index][0] * (1.0f - t) + (unsigned int)lbl_802281BC[index + 1][0] * t;
        *(float *)(color + 0xac) = (unsigned int)lbl_802281BC[index][1] * (1.0f - t) + (unsigned int)lbl_802281BC[index + 1][1] * t;
        *(float *)(color + 0xb0) = (unsigned int)lbl_802281BC[index][2] * (1.0f - t) + (unsigned int)lbl_802281BC[index + 1][2] * t;
    }
}

void fn_80113FE0(void)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_802042A4[], lbl_802042A8[];
    extern void fn_800D71D0(int, int, int, int, int, float);
    extern void *fn_800D6CE4(int, int, int, int, float);
    unsigned int frames = *(unsigned int *)(lbl_803381B0 + 0xdc);
    unsigned int hours = frames / 216000;
    unsigned int minutes = (frames % 216000) / 3600;
    unsigned int seconds = (frames % 3600) / 60;
    unsigned char *separator;
    float scale;

    if (hours > 99) {
        hours = 99;
        minutes = 59;
        seconds = 59;
    }
    fn_800D71D0(328, 54, 2, (short)hours, 1, lbl_802042A4[0]);
    separator = fn_800D6CE4(367, 50, 2, 1011, lbl_802042A8[0]);
    scale = lbl_802042A4[0];
    *(unsigned int *)(separator + 0x22c) &= ~0x40000u;
    fn_800D71D0(388, 54, 2, (short)minutes, 0, scale);
    separator = fn_800D6CE4(427, 50, 2, 1011, lbl_802042A8[0]);
    scale = lbl_802042A4[0];
    *(unsigned int *)(separator + 0x22c) &= ~0x40000u;
    fn_800D71D0(448, 54, 2, (short)seconds, 0, scale);
}

int fn_80114120(void)
{
    struct Results {
        unsigned char padding[4];
        unsigned char step;
        unsigned char padding2[0x14 - 5];
        short timer, nonempty;
        unsigned char padding3[0x56 - 0x18];
        unsigned char grades[0x22];
        unsigned int skipped[1];
        signed char count, index;
        unsigned char padding4;
        unsigned char rank;
        short reward;
    };
    struct GradeTable {
        unsigned char padding[0x7d6];
        unsigned char grades[0x22];
        unsigned int skipped[1];
    };
    struct Records { unsigned char rank[4][10], cleared[4][10]; };
    extern unsigned char *lbl_803381B0;
    extern void *fn_800D6CE4(int, int, int, int, float);
    extern void fn_800D6DDC(int, int, int, int, float, int);
    extern int fn_80114B28(void);
    extern int fn_80114B70(void);
    extern short lbl_802281D4[];
    extern int lbl_802281E0[], lbl_802281F4[], lbl_80228208[];
    extern int lbl_80228228[], lbl_8022823C[], lbl_80228250[], lbl_8022826C[], lbl_80228288[];
    extern const float lbl_802042B0[];
    extern float lbl_802042C8[], lbl_802042CC[], lbl_802042D0[];
    extern float lbl_802042D4[], lbl_802042D8[], lbl_802042DC[], lbl_802042E0[];
    extern float lbl_802042E4[], lbl_802042E8[], lbl_802042EC[];
    extern double lbl_802042C0[];
    unsigned char *context = lbl_803381B0;
    struct Results *state = (struct Results *)(context + 0x780);
    struct Records *records = (struct Records *)(context + 0x730);
    short i, count;
    float total, average;
    int rank;

    switch (state->step) {
    case 0:
        *(unsigned int *)(context + 0xa8c) &= ~0x04000000u;
        total = lbl_802042B0[0];
        state->reward = state->rank = 0;
        for (i = 0; i < state->count; i++)
            total += (int)state->grades[i];
        if (state->count != 0) {
            average = total / state->count;
            rank = (int)average;
            average -= rank;
            if (average >= lbl_802042C0[0]) rank++;
            state->rank = rank;
            state->reward = lbl_802281D4[state->rank];
        }
        count = 0;
        for (i = 0; i < state->count; i++) {
            if (state->skipped[i >> 5] & (0x80000000u >> (i & 31)))
                count++;
        }
        {
            unsigned char *latest = lbl_803381B0;
            int difficulty = *(signed char *)(latest + 0xf1);
            int stage = *(signed char *)(latest + 0xc8c);
            if (records->rank[difficulty][stage] > state->rank ||
                (records->cleared[difficulty][stage] == 0 && count >= state->count)) {
                if (records->rank[difficulty][stage] == 5)
                    records->rank[difficulty][stage] = state->rank;
                else
                    records->rank[difficulty][stage] = state->rank | 0x80;
            }
        }
        state->index = 0;
        state->timer = 0;
        state->nonempty = 0;
        state->step++;
        break;
    case 1:
        if (--state->timer < 0) {
            state->timer = 10;
            if (((struct GradeTable *)context)->skipped[state->index >> 5] & (0x80000000u >> (state->index & 31))) {
                fn_800D6CE4((short)(state->index * lbl_802042C8[0] + lbl_802042CC[0]), 68, 3, 366, lbl_802042D0[0]);
            } else {
                fn_800D6CE4((short)(state->index * lbl_802042C8[0] + lbl_802042CC[0]), 68, 3, lbl_802281E0[((struct GradeTable *)context)->grades[state->index]], lbl_802042D0[0]);
                state->nonempty++;
            }
            if (++state->index >= state->count) {
                if (state->nonempty == 0) {
                    unsigned char *latest = lbl_803381B0;
                    int difficulty = *(signed char *)(latest + 0xf1);
                    int stage = *(signed char *)(latest + 0xc8c);
                    if (records->cleared[difficulty][stage] == 0)
                        records->cleared[difficulty][stage] = 1;
                }
                state->timer = 0;
                state->step++;
            }
        }
        break;
    case 2:
        if (++state->timer >= 30) {
            fn_800D6CE4(-256, 136, 1, 126, lbl_802042D4[0]);
            fn_800D6CE4(-187, 136, 1, 174, lbl_802042D4[0]);
            fn_800D6CE4(-217, 168, 1, 206, lbl_802042D8[0]);
            state->timer = 0;
            state->step++;
        }
        break;
    case 3:
        if (++state->timer >= 30) {
            if (state->nonempty == 0)
                fn_800D6CE4(234, 120, 2, 366, lbl_802042D4[0]);
            else
                fn_800D6CE4(234, 120, 2, lbl_802281E0[state->rank], lbl_802042D4[0]);
            fn_800D6CE4((short)(lbl_80228228[state->rank] + lbl_802042DC[0]),
                          (short)(lbl_8022823C[state->rank] + lbl_802042E0[0]),
                          0, lbl_802281F4[state->rank], lbl_802042E4[0]);
            state->timer = 0;
            state->step++;
        }
        break;
    case 4:
        switch (++state->timer) {
        case 30:
            if (*(signed char *)(context + 0xc8c) == 6) {
                fn_800D6CE4(-210, 258, 1, lbl_80228208[6], lbl_802042E4[0]);
                fn_800D6CE4(-146, 258, 1, lbl_80228208[*(signed char *)(lbl_803381B0 + 0xc8c) + 1], lbl_802042E4[0]);
            } else {
                fn_800D6CE4(-162, 258, 1, lbl_80228208[*(signed char *)(context + 0xc8c)], lbl_802042E4[0]);
            }
            fn_800D6CE4(-122, 258, 1, 170, lbl_802042E4[0]);
            break;
        case 55:
            fn_800D6DDC(300, 258, 2, (short)lbl_80228288[*(signed char *)(context + 0xc8c)], lbl_802042E4[0], 128);
            fn_800D6CE4(420, 258, 2, 125, lbl_802042E4[0]);
            *(int *)(lbl_803381B0 + 0xf8) += lbl_80228288[*(signed char *)(lbl_803381B0 + 0xc8c)];
            state->timer = 0;
            state->step++;
            break;
        }
        break;
    case 5:
        if (state->timer == 0 && !fn_80114B28()) {
            state->step++;
            break;
        }
        switch (++state->timer) {
        case 30:
            fn_800D6CE4(-232, 308, 1, 485, lbl_802042E4[0]);
            if (state->nonempty == 0)
                fn_800D6CE4(-172, 288, 1, 366, lbl_802042E8[0]);
            else
                fn_800D6CE4(-172, 288, 1, 194, lbl_802042E8[0]);
            fn_800D6CE4(-123, 308, 1, 170, lbl_802042E4[0]);
            break;
        case 55:
            fn_800D6CE4(419, 308, 2, 125, lbl_802042E4[0]);
            if (state->nonempty == 0) {
                fn_800D6DDC(299, 308, 2, (short)(lbl_80228250[*(signed char *)(lbl_803381B0 + 0xc8c)] * 2), lbl_802042E4[0], 128);
                *(int *)(lbl_803381B0 + 0xf8) += lbl_80228250[*(signed char *)(lbl_803381B0 + 0xc8c)] * 2;
            } else {
                fn_800D6DDC(299, 308, 2, (short)lbl_80228250[*(signed char *)(lbl_803381B0 + 0xc8c)], lbl_802042E4[0], 128);
                *(int *)(lbl_803381B0 + 0xf8) += lbl_80228250[*(signed char *)(lbl_803381B0 + 0xc8c)];
            }
            state->timer = 0;
            state->step++;
            break;
        }
        break;
    case 6:
        if (state->timer == 0 && !fn_80114B70()) {
            state->step++;
            break;
        }
        switch (++state->timer) {
        case 30:
            fn_800D6CE4(-272, 398, 1, 219, lbl_802042EC[0]);
            fn_800D6CE4(-242, 358, 1, 486, lbl_802042E4[0]);
            fn_800D6CE4(-122, 358, 1, 170, lbl_802042E4[0]);
            break;
        case 55:
            fn_800D6DDC(298, 358, 2, 3000, lbl_802042E4[0], 128);
            fn_800D6CE4(418, 358, 2, 125, lbl_802042E4[0]);
            *(int *)(lbl_803381B0 + 0xf8) += lbl_8022826C[*(signed char *)(lbl_803381B0 + 0xc8c)];
            state->timer = 0;
            state->step++;
            break;
        }
        break;
    case 7:
        if (++state->timer >= 240) {
            *(int *)(context + 0x9c8) += state->reward;
            *(unsigned int *)(context + 0xa8c) &= ~0x04000000u;
            *(short *)(context + 0xe4) = *(short *)(context + 0xe6);
            return 1;
        }
        break;
    }
    return 0;
}

int fn_80114B28(void) {
    extern unsigned char *lbl_803381B0;
    struct EntryState {
        unsigned char padding[0x7d6];
        unsigned char entries[0x26];
        signed char count;
    };
    struct EntryState *context = (struct EntryState *)lbl_803381B0;
    int i;

    for (i = 0; i < context->count; i++) {
        if (context->entries[i] != 0) {
            return 0;
        }
    }
    return 1;
}

int fn_80114B70(void) {
    extern unsigned char *lbl_803381B0;

    return *(int *)(lbl_803381B0 + 0x9D0) > 0xF9;
}

void fn_80114B88(void) {
    extern unsigned char *lbl_803381B0;
    extern int fn_8018B66C(int character);
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8012A0E4(int channel, int sound);
    struct EntityLookupRecord;
    extern struct EntityLookupRecord *findActiveEntityById(int id);
    extern float lbl_80204300[];
    extern float lbl_80204304[];
    extern float lbl_80204308[];
    extern float lbl_8020430C[];
    extern float lbl_80204310[];
    extern float lbl_80204314[];
    extern float lbl_80204318[];
    extern float lbl_8020431C[];
    extern float lbl_80204320[];
    extern float lbl_80204324[];
    extern float lbl_80204328[];
    extern float lbl_8020432C[];
    extern float lbl_80204330[];
    extern float lbl_80204334[];
    extern float lbl_80204338[];
    extern float lbl_8020433C[];
    extern float lbl_80204340[];
    extern float lbl_80204344[];
    extern float lbl_80204348[];
    extern float lbl_8020434C[];
    extern float lbl_80204350[];
    extern float lbl_80204354[];
    extern float lbl_80204358[];
    unsigned char *object;

    if (!fn_8018B66C(*(signed char *)(lbl_803381B0 + 0x160)))
        *(unsigned int *)(lbl_803381B0 + 0xf4) &= ~5u;

    object = fn_8009F4E8(1, 0x6b707, 0x43, 3, lbl_80204300[0], 1,
                          lbl_80204304[0], lbl_80204300[0], lbl_80204308[0], 0x1004202, 255, 0);
    if (object) {
        unsigned int flags = *(unsigned int *)(object + 0xa14);
        unsigned char *context = lbl_803381B0;
        *(float *)(object + 0xa8) = lbl_8020430C[0];
        *(unsigned int *)(object + 0xa14) = flags | 0x80000000u;
        if (*(unsigned int *)(context + 0x144) & 0x10000000)
            object[0x95] = 3;
    }

    object = fn_8009F4E8(2, 0x6b707, 0x43, 0, lbl_80204300[0], 1,
                          lbl_80204310[0], lbl_80204300[0], lbl_80204314[0], 0x1000202, 255, 0);
    if (object) {
        unsigned int flags = *(unsigned int *)(object + 0xa14);
        unsigned char *context = lbl_803381B0;
        *(float *)(object + 0xa8) = lbl_8020430C[0];
        *(unsigned int *)(object + 0xa14) = flags | 0x80000000u;
        if (*(unsigned int *)(context + 0x144) & 0x8000000)
            object[0x95] = 3;
    }

    object = fn_8009F4E8(3, 0x6b747, 0x43, 4, lbl_80204300[0], 3,
                          lbl_80204318[0], lbl_8020431C[0], lbl_80204320[0], 0x1004202, 255, 0);
    if (object) {
        unsigned int flags = *(unsigned int *)(object + 0xa14);
        unsigned char *context = lbl_803381B0;
        *(float *)(object + 0xa8) = lbl_80204324[0];
        *(unsigned int *)(object + 0xa14) = flags | 0x80000000u;
        if (*(unsigned int *)(context + 0x144) & 0x8000000)
            object[0x95] = 3;
    }

    object = fn_8009F4E8(4, 0x6b747, 0x43, 0, lbl_80204300[0], 2,
                          lbl_80204328[0], lbl_8020432C[0], lbl_80204330[0], 0x1000202, 255, 0);
    if (object) {
        unsigned int flags = *(unsigned int *)(object + 0xa14);
        unsigned char *context = lbl_803381B0;
        *(float *)(object + 0xa8) = lbl_8020430C[0];
        *(unsigned int *)(object + 0xa14) = flags | 0x80000000u;
        if (*(unsigned int *)(context + 0x144) & 0x2000000)
            object[0x95] = 3;
    }

    object = fn_8009F4E8(5, 0x6b747, 0x43, 3, lbl_80204334[0], 7,
                          lbl_80204338[0], lbl_8020433C[0], lbl_80204340[0], 0x1004202, 255, 0);
    if (object) {
        unsigned int flags = *(unsigned int *)(object + 0xa14);
        unsigned char *context = lbl_803381B0;
        *(float *)(object + 0xa8) = lbl_80204344[0];
        *(unsigned int *)(object + 0xa14) = flags | 0x80000000u;
        if (*(unsigned int *)(context + 0x144) & 0x2000000)
            object[0x95] = 3;
    }

    fn_8009F4E8(-1, 0x6b707, 0x8f, 1, lbl_80204300[0], 1,
                          lbl_80204348[0], lbl_8020434C[0], lbl_80204350[0], 0x1000202, 255, 0);
    if (!fn_8018B66C(*(signed char *)(lbl_803381B0 + 0x160)) &&
        !(*(unsigned int *)(lbl_803381B0 + 0x100) & 0x10000000)) {
        object = fn_8009F3C4(-1, 0x6b707, 0, 0, lbl_80204354[0], 255,
                              lbl_80204300[0], lbl_80204300[0], lbl_80204358[0], 0x100301, 255, 0);
        if (object)
            *(unsigned int *)(object + 0x7a8) |= 0x10;
    }
    fn_8012A0E4(0, 0);
    object = (unsigned char *)findActiveEntityById(0x204);
    if (object)
        *(unsigned int *)(object + 0x8c) &= ~4u;
}

void fn_80114F54(void) {
    extern unsigned char *lbl_803381B0;
    extern float lbl_8020436C[], lbl_80204370[], lbl_80204374[];
    extern float lbl_80204378[], lbl_8020437C[], lbl_80204380[];
    extern float lbl_80204384[], lbl_80204388[], lbl_8020438C[];
    extern float lbl_80204390[], lbl_80204394[], lbl_80204398[], lbl_8020439C[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_8018B66C(int character);
    extern void fn_8012A0E4(int channel, int sound);

    unsigned char *context = lbl_803381B0;

    *(unsigned int *)(context + 0x114) &= ~0x8000u;
    if ((*(unsigned int *)(context + 0x100) & 0x40000000) ||
        fn_8018B66C(*(signed char *)(context + 0x160))) {
        fn_8009F3C4(-1, 0x1036b707, 0x1d, 0, lbl_8020436C[0], 255,
                   lbl_8020436C[0], lbl_80204370[0], lbl_80204374[0], 0x202, 255, 0);
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0x144) & 0x20000000)) {
        fn_800F47C8(-1, 0x47, 0x3d, 0, lbl_8020436C[0], 255,
                   lbl_80204378[0], lbl_8020437C[0], lbl_80204380[0], 0x242, 0);
    } else {
        fn_800F47C8(-1, 0x40003, 0x5a, 0, lbl_80204384[0], 255,
                   lbl_8020436C[0], lbl_8020436C[0], lbl_80204388[0], 0, 0);
    }
    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x10000000) {
        fn_800F47C8(-1, 0x40003, 0x74, 0, lbl_8020438C[0], 1,
                   lbl_8020436C[0], lbl_80204390[0], lbl_80204394[0], 0x202, 0);
        fn_8009F3C4(-1, 0x1036b707, 0x3f, 1, lbl_8020436C[0], 255,
                   lbl_8020436C[0], lbl_80204398[0], lbl_8020439C[0], 0x202, 255, 0);
    }
    if (!fn_8018B66C(*(signed char *)(lbl_803381B0 + 0x160))) {
        if (*(unsigned int *)(lbl_803381B0 + 0x100) & 0x40000000) {
            *(unsigned int *)(lbl_803381B0 + 0xf4) &= ~4u;
        } else {
            *(unsigned int *)(lbl_803381B0 + 0xf4) &= ~5u;
        }
    }
    fn_800F47C8(-1, 1, 0x48, 0, 0.0f, 255,
               0.0f, 0.0f, 0.0f, 0x202, 0);
    *(unsigned int *)(lbl_803381B0 + 0xa98) |= 0x1000;
    fn_8012A0E4(0, 1);
    *(unsigned int *)(lbl_803381B0 + 0xa90) &= ~0x02000000u;
}

void fn_801151B8(void) {
    extern unsigned char *lbl_803381B0;
    extern float lbl_802043B0[], lbl_802043B4[], lbl_802043B8[], lbl_802043BC[];
    extern float lbl_802043C0[], lbl_802043C4[], lbl_802043C8[], lbl_802043CC[];
    extern float lbl_802043D0[], lbl_802043D4[], lbl_802043D8[], lbl_802043DC[];
    extern float lbl_802043E0[], lbl_802043E4[], lbl_802043E8[], lbl_802043EC[];
    extern float lbl_802043F0[], lbl_802043F4[], lbl_802043F8[], lbl_802043FC[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8012A0E4(int, int);
    extern void fn_801894D8(int);
    extern int fn_8018B66C(int);
    unsigned char *context;

    fn_800F47C8(-1, 7, 0x66, 1, lbl_802043B0[0], 255,
               lbl_802043B4[0], lbl_802043B8[0], lbl_802043BC[0], 0x202, 0);
    fn_800F47C8(-1, 7, 0x66, 0, lbl_802043B0[0], 255,
               lbl_802043B4[0], lbl_802043C0[0], lbl_802043BC[0], 0x202, 0);
    fn_800F47C8(-1, 7, 0x67, 0, lbl_802043B0[0], 255,
               lbl_802043C4[0], lbl_802043C8[0], lbl_802043CC[0], 0x202, 0);
    fn_800F47C8(-1, 7, 0x67, 1, lbl_802043B0[0], 255,
               lbl_802043C4[0], lbl_802043D0[0], lbl_802043CC[0], 0x202, 0);
    if (!(*(unsigned int *)(lbl_803381B0 + 0x118) & 0x04000000)) {
        fn_800F47C8(-1, 0x40007, 0xba, 0, lbl_802043D4[0], 255,
                   lbl_802043B0[0], lbl_802043D8[0], lbl_802043DC[0], 0x202, 0);
    } else {
        fn_800F47C8(-1, 0x40007, 0xba, 0, lbl_802043D4[0], 255,
                   lbl_802043B0[0], lbl_802043E0[0], lbl_802043DC[0], 0x202, 0);
    }
    context = lbl_803381B0;
    *(unsigned int *)(context + 0xa70) |= 0x1000;
    if (*(unsigned int *)(context + 0x118) & 0x08000000) {
        fn_8012A0E4(0, 3);
        fn_8009F3C4(1, 0x1016b707, 0x48, 0, lbl_802043E4[0], 255,
                   lbl_802043E8[0], lbl_802043EC[0], lbl_802043F0[0], 0x202, 255, 0);
        fn_8009F3C4(2, 0x1016b707, 0x49, 0, lbl_802043E4[0], 255,
                   lbl_802043B0[0], lbl_802043EC[0], lbl_802043F4[0], 0x202, 255, 0);
        fn_8009F3C4(-1, 0x6b707, 2, 0, lbl_802043F8[0], 255,
                   lbl_802043E8[0], lbl_802043EC[0], lbl_802043FC[0], 0x300201, 255, 0);
        *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x80000000;
        fn_801894D8(1);
    } else {
        fn_8012A0E4(0, 4);
        fn_8009F3C4(1, 0x1016b707, 0x48, 0, lbl_802043E4[0], 255,
                   lbl_802043E8[0], lbl_802043EC[0], lbl_802043F0[0], 0x202, 255, 0);
        fn_8009F3C4(2, 0x1016b707, 0x49, 0, lbl_802043E4[0], 255,
                   lbl_802043B0[0], lbl_802043EC[0], lbl_802043F4[0], 0x202, 255, 0);
    }
    if (!fn_8018B66C(*(signed char *)(lbl_803381B0 + 0x160))) {
        *(unsigned int *)(lbl_803381B0 + 0xf4) &= ~4u;
    }
}

void fn_80115524(void) {
}

void fn_80115528(void) {
}

void fn_8011552C(void) {
    extern unsigned char *lbl_803381B0;
    extern float lbl_80204430[], lbl_80204434[], lbl_80204438[], lbl_8020443C[];
    extern float lbl_80204440[], lbl_80204444[], lbl_80204448[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_8018B66C(int character);
    extern void fn_8012A0E4(int channel, int sound);
    unsigned char *object;
    unsigned char *context;
    float zero;

    if (!(*(unsigned int *)(lbl_803381B0 + 0x118) & 0x400)) {
        fn_800F47C8(-1, 7, 0x26, 0, lbl_80204430[0], 1,
                      lbl_80204434[0], lbl_80204438[0], lbl_8020443C[0], 0x1000202, 0);
    }
    object = fn_8009F3C4(-1, 0x6b707, 0x8a, 4, lbl_80204430[0], 0,
                          lbl_80204430[0], lbl_80204440[0], lbl_80204444[0], 0x1000202, 255, 0);
    if (object) {
        float value = lbl_80204448[0];
        *(unsigned int *)(object + 0xa14) |= 0x20000000;
        *(float *)(object + 0x9f0) = value;
    }
    if (!fn_8018B66C(*(signed char *)(lbl_803381B0 + 0x160)) &&
        !(*(unsigned int *)(lbl_803381B0 + 0x100) & 0x20000000)) {
        *(unsigned int *)(lbl_803381B0 + 0xf4) &= ~4u;
    }
    context = lbl_803381B0;
    zero = lbl_80204430[0];
    *(float *)(context + 0x524c0) = zero;
    *(float *)(context + 0x524c4) = zero;
    *(float *)(context + 0x524c8) = zero;
    *(float *)(context + 0x524cc) = zero;
    *(float *)(context + 0x524d0) = zero;
    *(float *)(context + 0x524d4) = zero;
    if (!(*(unsigned int *)(context + 0x144) & 0x08000000)) {
        if (*(unsigned int *)(context + 0x118) & 0x400) {
            if (context[0x57c] != 3) {
                fn_8012A0E4(0, 0);
            } else {
                fn_8012A0E4(0, 10);
            }
        }
    } else {
        fn_8012A0E4(0, 8);
    }
    {
        unsigned char *tail_context = lbl_803381B0;
        *(unsigned int *)(tail_context + 0xac0) |= 8;
        if (*(unsigned int *)(tail_context + 0x144) & 0x04000000) {
            *(unsigned int *)(tail_context + 0xac0) |= 0x08000080;
        }
    }
}

void fn_801156D8(void) {
    extern unsigned char *lbl_803381B0;
    extern float lbl_8020445C[], lbl_80204460[], lbl_80204464[], lbl_80204468[];
    extern float lbl_8020446C[], lbl_80204470[], lbl_80204474[], lbl_80204478[];
    extern float lbl_8020447C[], lbl_80204480[], lbl_80204484[];
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8012A0E4(int channel, int sound);
    unsigned char *object;

    object = fn_8009F4E8(-1, 0x1016b707, 0x32, 6, lbl_8020445C[0], 255,
                          lbl_80204460[0], lbl_80204464[0], lbl_80204468[0], 0x1000202, 255, 0);
    if (object) {
        *(float *)(object + 0xa8) = lbl_8020446C[0];
    }
    object = fn_8009F4E8(-1, 0x1016b707, 0x98, 3, lbl_8020445C[0], 0x400,
                          lbl_80204460[0], lbl_80204470[0], lbl_80204474[0], 0x1004202, 255, 0);
    if (object) {
        *(float *)(object + 0xa8) = lbl_8020446C[0];
    }
    object = fn_8009F4E8(-1, 0x1016b707, 0x32, 6, lbl_8020445C[0], 255,
                          lbl_80204460[0], lbl_80204470[0], lbl_80204478[0], 0x1000202, 255, 0);
    if (object) {
        *(float *)(object + 0xa8) = lbl_8020446C[0];
    }
    if (*(int *)(lbl_803381B0 + 0x144) < 0) {
        *(unsigned int *)(lbl_803381B0 + 0xac0) |= 0x20000;
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0x144) & 0x40000000)) {
        object = fn_8009F3C4(-1, 0x1016b747, 0xa6, 0, lbl_8020445C[0], 3,
                              lbl_8020445C[0], lbl_8020447C[0], lbl_80204480[0], 0x1000202, 255, 0);
        if (object) {
            *(float *)(object + 0x9f0) = lbl_80204484[0];
            *(unsigned int *)(object + 0xa14) |= 0x20000000;
            *(unsigned int *)(object + 0x8c) |= 0x40;
        }
    }
    fn_8012A0E4(0, 1);
}

void fn_801158B0(void) {
    extern unsigned char *lbl_803381B0;
    extern float lbl_80204498[], lbl_8020449C[], lbl_802044A0[], lbl_802044A4[];
    extern float lbl_802044A8[], lbl_802044AC[], lbl_802044B0[];
    extern float lbl_802044B4[], lbl_802044B8[], lbl_802044BC[];
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_801894D8(int enabled);
    extern void fn_8012A0E4(int channel, int sound);
    extern int fn_800E28FC(int flags, unsigned int start, unsigned int end, unsigned int duration, unsigned int depth);

    if (*(unsigned int *)(lbl_803381B0 + 0x11c) & 0x8000) {
        fn_8009F3C4(-1, 0x6b707, 1, 0, lbl_80204498[0], 255,
                      lbl_8020449C[0], lbl_802044A0[0], lbl_802044A4[0], 0x300201, 255, 0);
        fn_801894D8(1);
        *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x80000000u;
        fn_8012A0E4(0, 3);
    } else {
        fn_8012A0E4(0, 4);
    }
    fn_800F47C8(-1, 0x40047, 0x2d, 0, lbl_8020449C[0], 255,
                  lbl_802044A8[0], lbl_802044AC[0], lbl_802044B0[0], 0x202, 0);
    fn_800E28FC(0x14000000, 255, 0, 80, 0);
    fn_800F47C8(-1, 0x40007, 0x7e, 1, lbl_8020449C[0], 255,
                  lbl_802044B4[0], lbl_802044B8[0], lbl_802044BC[0], 0x202, 0);
}

void fn_80115A00(void) {
}

void fn_80115A04(void) {
    extern void fn_8012A0E4(int channel, int sound);
    extern unsigned char *lbl_803381B0;
    struct Context {
        unsigned char pad0[0xa74];
        unsigned int flags;
        unsigned char pad1[0x52432 - 0xa78];
        unsigned char enabled;
        unsigned char pad2[0x5248c - 0x52433];
        float value;
    };

    fn_8012A0E4(0, 0);
    ((struct Context *)lbl_803381B0)->enabled = 1;
    ((struct Context *)lbl_803381B0)->flags |= 0x20000000;
    ((struct Context *)lbl_803381B0)->value = 3.0f;
}

void fn_80115A5C(void) {
    extern void fn_8012A0E4(int channel, int sound);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern const float lbl_802044E4[], lbl_802044E8[], lbl_802044EC[];
    extern const float lbl_802044F0[], lbl_802044F4[];
    unsigned char *object;

    fn_8012A0E4(0, 1);
    object = fn_800F47C8(-1, 0x40007, 0xd1, 0, lbl_802044E4[0], 255,
                          lbl_802044E4[0], lbl_802044E8[0], lbl_802044EC[0], 0x202, 0);
    if (object) {
        *(float *)(object + 0xa4) = lbl_802044F0[0];
        *(float *)(object + 0xa8) = lbl_802044F4[0];
    }
}

void fn_80115AE4(void) {
    typedef struct Vector { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_801894D8(int enabled);
    extern void fn_8012A0E4(int channel, int sound);
    extern float lbl_80204508[], lbl_8020450C[], lbl_80204510[], lbl_80204514[];
    extern float lbl_80204518[], lbl_8020451C[], lbl_80204520[], lbl_80204524[];
    extern float lbl_80204528[], lbl_8020452C[], lbl_80204530[], lbl_80204534[], lbl_80204538[];
    unsigned char *object;

    object = fn_800F47C8(-1, 0x40000007, 0x35, 0, lbl_80204508[0], 255,
                          lbl_8020450C[0], lbl_80204510[0], lbl_80204514[0], 0x202, 0);
    if (object) {
        *(Vector *)(object + 0x7ac) = *(Vector *)(object + 0x60);
    }
    object = fn_800F47C8(-1, 0x40000007, 0x34, 0, lbl_80204508[0], 255,
                          lbl_80204518[0], lbl_80204510[0], lbl_80204514[0], 0x202, 0);
    if (object) {
        *(Vector *)(object + 0x7ac) = *(Vector *)(object + 0x60);
    }
    fn_800F47C8(-1, 0x40000007, 0x3b, 0, lbl_80204508[0], 255,
                  lbl_8020451C[0], lbl_80204520[0], lbl_80204524[0], 0x202, 0);
    fn_800F47C8(-1, 0x40000007, 0x3c, 0, lbl_80204508[0], 255,
                  lbl_80204528[0], lbl_8020452C[0], lbl_80204530[0], 0x202, 0);
    if (*(unsigned int *)(lbl_803381B0 + 0x124) & 0x04000000) {
        fn_8009F3C4(-1, 0x6b707, 3, 0, lbl_80204508[0], 255,
                      lbl_80204508[0], lbl_80204534[0], lbl_80204538[0], 0x300201, 255, 0);
        *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x80000000u;
        fn_801894D8(1);
        fn_8012A0E4(0, 3);
    } else {
        fn_8012A0E4(0, 4);
    }
}

void fn_80115CDC(void) {
}

void fn_80115CE0(void) {
    extern void fn_8012A0E4(int channel, int sound);
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020455C[], lbl_80204560[], lbl_80204564[], lbl_80204568[];
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);

    fn_8012A0E4(0, 0);
    if (!(*(unsigned int *)(lbl_803381B0 + 0x128) & 0x08000000)) {
        fn_8009F3C4(-1, 0x6b707, 0xba, 0, lbl_8020455C[0], 255,
                      lbl_80204560[0], lbl_80204564[0], lbl_80204568[0], 0x202, 255, 0);
    }
}

void fn_80115D60(void) {
    extern unsigned char *lbl_803381B0;
    *(unsigned int *)(lbl_803381B0 + 0xa70) |= 0x1000;
}

void fn_80115D74(void) {
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8012A0E4(int channel, int sound);
    extern float lbl_8020458C[], lbl_80204590[], lbl_80204594[], lbl_80204598[];
    extern float lbl_8020459C[], lbl_802045A0[], lbl_802045A4[], lbl_802045A8[], lbl_802045AC[];

    fn_8009F3C4(-1, 0x10160007, 0xaf, 0x80, lbl_8020458C[0], 255,
                  lbl_80204590[0], lbl_80204594[0], lbl_80204598[0], 0x1000202, 255, 0);
    fn_8009F3C4(-1, 0x10160007, 0xaf, 0x80, lbl_8020458C[0], 255,
                  lbl_80204590[0], lbl_80204594[0], lbl_8020459C[0], 0x1000202, 255, 0);
    fn_8009F3C4(-1, 0x10160007, 0xaf, 0x80, lbl_8020458C[0], 255,
                  lbl_80204590[0], lbl_80204594[0], lbl_802045A0[0], 0x1000202, 255, 0);
    fn_8009F3C4(-1, 0x10160007, 0xaf, 0, lbl_8020458C[0], 255,
                  lbl_80204590[0], lbl_802045A4[0], lbl_802045A8[0], 0x1000202, 255, 0);
    fn_8009F3C4(-1, 0x10160007, 0xaf, 0, lbl_8020458C[0], 255,
                  lbl_80204590[0], lbl_802045A4[0], lbl_802045AC[0], 0x1000202, 255, 0);
    fn_8012A0E4(0, 0);
}

void fn_80115EF4(void) {
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8012A0E4(int channel, int sound);
    extern unsigned char *lbl_803381B0;
    extern float lbl_802045C0[], lbl_802045C4[], lbl_802045C8[];
    extern float lbl_802045CC[], lbl_802045D0[];

    unsigned char *context;

    fn_8009F3C4(-1, 0x6b707, 0x60, 1, lbl_802045C0[0], 255,
                  lbl_802045C0[0], lbl_802045C4[0], lbl_802045C8[0], 0x1000202, 255, 0);
    fn_8009F3C4(-1, 0x6b707, 0x60, 0, lbl_802045C0[0], 255,
                  lbl_802045C0[0], lbl_802045C4[0], lbl_802045CC[0], 0x1000202, 255, 0);
    fn_8009F3C4(-1, 0x6b707, 0x60, 0, lbl_802045C0[0], 255,
                  lbl_802045C0[0], lbl_802045C4[0], lbl_802045D0[0], 0x1000202, 255, 0);
    fn_8012A0E4(0, 10);
    context = lbl_803381B0;
    *(unsigned int *)(context + 0x128) |= 0x7c00;
    *(unsigned int *)(context + 0xc5c) |= 0xc0000000;
}

void fn_80116008(void) {
    extern unsigned char *lbl_803381B0;
    extern const float lbl_802045E4[], lbl_802045E8[], lbl_802045EC[], lbl_802045F0[];
    extern const float lbl_802045F4[], lbl_802045F8[], lbl_802045FC[], lbl_80204600[];
    extern const float lbl_80204604[], lbl_80204608[], lbl_8020460C[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    unsigned char *context = lbl_803381B0;
    unsigned char *object;

    *(float *)(context + 0x524c0) = lbl_802045E4[0];
    *(float *)(context + 0x524c4) = lbl_802045E8[0];
    *(float *)(context + 0x524c8) = lbl_802045EC[0];
    *(float *)(context + 0x524cc) = lbl_802045F0[0];
    *(float *)(context + 0x524d0) = lbl_802045E8[0];
    *(float *)(context + 0x524d4) = lbl_802045E8[0];
    object = fn_800F47C8(-1, 7, 0xd8, 0, lbl_802045E8[0], 0,
                          lbl_802045F4[0], lbl_802045F8[0], lbl_802045FC[0], 0x202, 0);
    if (object) {
        object[0x798] = 1;
        *(float *)(object + 0x78) = lbl_80204600[0];
        *(float *)(object + 0x80) = lbl_80204600[0];
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0x144) & 0x20000000)) {
        fn_800F47C8(-1, 0x40007, 0x26, 1, lbl_802045E8[0], 1,
                      lbl_80204604[0], lbl_80204608[0], lbl_8020460C[0], 0x1004202, 0);
    }
    *(unsigned int *)(lbl_803381B0 + 0xac0) |= 0x1000;
}

void fn_8011612C(void) {
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern int fn_8012A0C4(unsigned short, int);
    extern int fn_80129D10(int, int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8018B180(unsigned int, int);
    extern unsigned char *lbl_803381B0;
    extern float lbl_80204620[];
    extern float lbl_80204624[];
    extern float lbl_80204628[];
    extern float lbl_8020462C[];
    extern float lbl_80204630[];
    extern float lbl_80204634[];
    extern float lbl_80204638[];
    extern float lbl_8020463C[];
    extern float lbl_80204640[];
    extern float lbl_80204644[];
    extern float lbl_80204648[];
    extern float lbl_8020464C[];
    extern float lbl_80204650[];
    extern float lbl_80204654[];
    extern float lbl_80204658[];
    extern float lbl_8020465C[];
    extern float lbl_80204660[];
    extern float lbl_80204664[];
    extern float lbl_80204668[];
    extern float lbl_8020466C[];
    extern float lbl_80204670[];
    extern float lbl_80204674[];
    extern float lbl_80204678[];
    extern float lbl_8020467C[];
    extern float lbl_80204680[];
    extern float lbl_80204684[];
    extern float lbl_80204688[];
    extern float lbl_8020468C[];
    extern float lbl_80204690[];
    extern float lbl_80204694[];
    extern float lbl_80204698[];
    extern float lbl_8020469C[];
    extern float lbl_802046A0[];
    extern float lbl_802046A4[];
    extern float lbl_802046A8[];
    extern float lbl_802046AC[];
    extern float lbl_802046B0[];
    extern float lbl_802046B4[];
    extern float lbl_802046B8[];
    extern float lbl_802046BC[];
    extern float lbl_802046C0[];
    extern float lbl_802046C4[];
    extern float lbl_802046C8[];
    extern float lbl_802046CC[];
    extern float lbl_802046D0[];
    extern float lbl_802046D4[];
    extern float lbl_802046D8[];
    unsigned char *object;

    fn_8009F3C4(-1, 0x20007, 0x37, 0, lbl_80204620[0], 0xff,
                  lbl_80204624[0], lbl_80204628[0], lbl_8020462C[0], 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x47, 0x4b, 0, lbl_80204620[0], 0xff,
                  lbl_80204630[0], lbl_80204634[0], lbl_80204638[0], 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x47, 0x4b, 0, lbl_80204620[0], 0xff,
                  lbl_80204630[0], lbl_80204634[0], lbl_8020463C[0], 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x47, 0x4b, 0, lbl_80204620[0], 0xff,
                  lbl_80204630[0], lbl_80204634[0], lbl_80204640[0], 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x47, 0x4b, 0, lbl_80204620[0], 0xff,
                  lbl_80204630[0], lbl_80204634[0], lbl_80204644[0], 0x202, 0xff, 0);
    fn_800F47C8(-1, 0x47, 0x5f, 0, lbl_80204620[0], 0xff,
                  lbl_80204648[0], lbl_8020464C[0], lbl_80204638[0], 0x202, 0);
    fn_800F47C8(-1, 0x47, 0x5f, 0, lbl_80204620[0], 0xff,
                  lbl_80204648[0], lbl_8020464C[0], lbl_80204640[0], 0x202, 0);
    fn_800F47C8(-1, 7, 0x63, 0, lbl_80204620[0], 0xff,
                  lbl_80204650[0], lbl_80204654[0], lbl_80204658[0], 0x1000202, 0);
    fn_800F47C8(-1, 7, 0x63, 1, lbl_80204620[0], 0xff,
                  lbl_8020465C[0], lbl_80204654[0], lbl_80204658[0], 0x1000202, 0);
    fn_800F47C8(-1, 0x40007, 0xd9, 0, lbl_80204620[0], 0xff,
                  lbl_80204660[0], lbl_80204664[0], lbl_80204668[0], 0x1004202, 0);
    fn_800F47C8(-1, 0x40007, 0xd9, 1, lbl_80204620[0], 0xff,
                  lbl_80204660[0], lbl_80204664[0], lbl_8020466C[0], 0x1004202, 0);
    fn_800F47C8(-1, 0x40007, 0xd9, 2, lbl_80204620[0], 0xff,
                  lbl_80204660[0], lbl_80204664[0], lbl_80204670[0], 0x1004202, 0);
    fn_800F47C8(-1, 0x40007, 0x64, 0, lbl_80204620[0], 0xff,
                  lbl_80204674[0], lbl_80204678[0], lbl_8020467C[0], 0x1000202, 0);
    fn_800F47C8(-1, 0x40007, 0x64, 0, lbl_80204620[0], 0xff,
                  lbl_80204674[0], lbl_80204678[0], lbl_80204680[0], 0x1000202, 0);
    fn_800F47C8(-1, 0x40007, 0x64, 0, lbl_80204620[0], 0xff,
                  lbl_80204674[0], lbl_80204678[0], lbl_80204684[0], 0x1000202, 0);
    fn_800F47C8(-1, 0x40007, 0x64, 0, lbl_80204620[0], 0xff,
                  lbl_80204674[0], lbl_80204678[0], lbl_80204688[0], 0x1000202, 0);
    fn_800F47C8(-1, 0x40007, 0x64, 0, lbl_80204620[0], 0xff,
                  lbl_80204674[0], lbl_80204678[0], lbl_8020468C[0], 0x1000202, 0);
    fn_800F47C8(-1, 0x40007, 0x64, 0, lbl_80204620[0], 0xff,
                  lbl_80204674[0], lbl_80204678[0], lbl_80204690[0], 0x1000202, 0);
    fn_800F47C8(-1, 0x40007, 0x64, 0, lbl_80204620[0], 0xff,
                  lbl_80204674[0], lbl_80204678[0], lbl_80204694[0], 0x1000202, 0);
    fn_800F47C8(-1, 0x40007, 0x64, 0, lbl_80204620[0], 0xff,
                  lbl_80204674[0], lbl_80204678[0], lbl_80204698[0], 0x1000202, 0);
    fn_8009F3C4(-1, 0x60007, 0x4a, 0, lbl_80204620[0], 0xff,
                  lbl_80204620[0], lbl_8020469C[0], lbl_802046A0[0], 0x202, 0, 0);
    object = fn_8009F3C4(-1, 0x60007, 0x4a, 1, lbl_80204620[0], 0xff,
                  lbl_80204620[0], lbl_802046A4[0], lbl_802046A8[0], 0x202, 0xff, 0);
    if (object)
        *(short *)(object + 0x9b4) = 7;
    fn_8009F3C4(-1, 0x60007, 0x47, 0, lbl_80204620[0], 0xff,
                  lbl_802046AC[0], lbl_802046B0[0], lbl_802046B4[0], 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x60007, 0x47, 0, lbl_80204620[0], 0xff,
                  lbl_802046AC[0], lbl_802046B8[0], lbl_802046B4[0], 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x60007, 0x47, 0, lbl_80204620[0], 0xff,
                  lbl_802046AC[0], lbl_802046B0[0], lbl_802046BC[0], 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x60007, 0x47, 0, lbl_80204620[0], 0xff,
                  lbl_802046AC[0], lbl_802046B0[0], lbl_802046C0[0], 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x60007, 0x47, 0, lbl_80204620[0], 0xff,
                  lbl_802046AC[0], lbl_802046B8[0], lbl_802046C0[0], 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x60007, 0x47, 0, lbl_80204620[0], 0xff,
                  lbl_802046AC[0], lbl_802046B8[0], lbl_802046C4[0], 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x60007, 0x4a, 0, lbl_80204620[0], 0xff,
                  lbl_80204620[0], lbl_802046A4[0], lbl_802046C8[0], 0x202, 0, 0);
    fn_8009F3C4(-1, 0x60007, 0x4a, 0, lbl_80204620[0], 0xff,
                  lbl_80204620[0], lbl_802046A4[0], lbl_802046CC[0], 0x202, 5, 0);
    fn_8009F3C4(-1, 0x60007, 0x47, 0, lbl_80204620[0], 0xff,
                  lbl_802046AC[0], lbl_802046B0[0], lbl_802046D0[0], 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x60007, 0x47, 0, lbl_80204620[0], 0xff,
                  lbl_802046AC[0], lbl_802046B8[0], lbl_802046D0[0], 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x60007, 0x47, 0, lbl_80204620[0], 0xff,
                  lbl_802046AC[0], lbl_802046B8[0], lbl_802046D4[0], 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x60007, 0x47, 0, lbl_80204620[0], 0xff,
                  lbl_802046AC[0], lbl_802046B0[0], lbl_802046D8[0], 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x60007, 0x47, 0, lbl_80204620[0], 0xff,
                  lbl_802046AC[0], lbl_802046B8[0], lbl_802046D8[0], 0x202, 0xff, 0);
    if (fn_8012A0C4(1, 4) == 0)
        fn_80129D10(1, 4);
    if (*(unsigned int *)(lbl_803381B0 + 0x12c) & 0x8000)
        fn_8012A0E4(0, 5);
    fn_8018B180(1, 0);
    fn_8018B180(2, 0);
    fn_8018B180(4, 0);
}

void fn_801169FC(void) {
    extern const float lbl_802046EC[], lbl_802046F0[], lbl_802046F4[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern unsigned char *lbl_803381B0;

    fn_800F47C8(-1, 7, 0x6c, 0, lbl_802046EC[0], 255,
                  lbl_802046F0[0], lbl_802046F4[0], lbl_802046EC[0], 0x202, 0);
    *(unsigned int *)(lbl_803381B0 + 0xa70) |= 0x1000;
}

void fn_80116A64(void) {
}

void fn_80116A68(void) {
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern unsigned char *lbl_803381B0;

    fn_800F47C8(-1, 7, 0x66, 1, 0.0f, 255,
                  4600.0f, -2550.0f, 9200.0f, 0x202, 0);
    fn_800F47C8(-1, 7, 0x66, 0, 0.0f, 255,
                  4600.0f, -2570.0f, 9200.0f, 0x202, 0);
    fn_800F47C8(-1, 7, 0x67, 0, 0.0f, 255,
                  4000.0f, -2520.0f, 11000.0f, 0x202, 0);
    fn_800F47C8(-1, 7, 0x67, 1, 0.0f, 255,
                  4000.0f, -2540.0f, 11000.0f, 0x202, 0);
    *(unsigned int *)(lbl_803381B0 + 0xa70) |= 0x1000;
    fn_800F47C8(-1, 1, 0x48, 0, 0.0f, 255,
                  0.0f, 0.0f, 0.0f, 0x202, 0);
}

void fn_80116BB0(void) {
    extern const float lbl_8020474C[], lbl_80204750[], lbl_80204754[], lbl_80204758[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8012A0E4(int channel, int sound);

    fn_800F47C8(-1, 0x40007, 0x80, 1, lbl_8020474C[0], 255,
                  lbl_80204750[0], lbl_80204754[0], lbl_80204758[0], 0x202, 0);
    fn_8012A0E4(0, 0);
}

void fn_80116C1C(void) {
    typedef struct Vector { float x, y, z; } Vector;
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8012A0E4(int channel, int sound);
    extern float lbl_8020476C[], lbl_80204770[], lbl_80204774[];
    extern float lbl_80204778[], lbl_8020477C[];
    unsigned char *object;

    object = fn_800F47C8(-1, 7, 0x35, 0, lbl_8020476C[0], 255,
                          lbl_80204770[0], lbl_80204774[0], lbl_80204778[0], 0x202, 0);
    if (object) {
        *(Vector *)(object + 0x7ac) = *(Vector *)(object + 0x60);
    }
    object = fn_800F47C8(-1, 7, 0x34, 0, lbl_8020476C[0], 255,
                          lbl_8020477C[0], lbl_80204774[0], lbl_80204778[0], 0x202, 0);
    if (object) {
        *(Vector *)(object + 0x7ac) = *(Vector *)(object + 0x60);
    }
    fn_8012A0E4(0, 0);
}

void fn_80116D10(void) {
    extern void fn_8012A0E4(int channel, int sound);
    extern unsigned char *lbl_803381B0;

    fn_8012A0E4(0, 0);
    *(unsigned int *)(lbl_803381B0 + 0xa70) |= 0x1000;
}

void fn_80116D48(void) {
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800DDA94(void *, void *, int);
    extern unsigned char lbl_80235620[], lbl_80235690[];
    extern unsigned char *lbl_803381B0;
    unsigned char *object;

    fn_800F47C8(-1, 0x10100047, 0x6d, 0, 0.0f, 255,
                  0.0f, 0.0f, 0.0f, 0x202, 0);
    fn_800F47C8(-1, 0x10100047, 0x6e, 0, 0.0f, 255,
                  0.0f, 525.0f, 0.0f, 0x202, 0);
    fn_800F47C8(-1, 0x10100047, 0x6f, 0, 0.0f, 255,
                  0.0f, 250.0f, 0.0f, 0x202, 0);
    fn_800F47C8(-1, 0x10100047, 0x70, 0, 0.0f, 255,
                  0.0f, 40.0f, 0.0f, 0x202, 0);
    fn_800F47C8(-1, 0x10100047, 0x78, 0, 0.0f, 255,
                  0.0f, -130.0f, 0.0f, 0x202, 0);
    fn_800F47C8(-1, 0x10100047, 0x79, 0, 0.0f, 255,
                  0.0f, 750.0f, 0.0f, 0x202, 0);
    object = fn_800F47C8(-1, 0x10100047, 0x71, 0, 0.0f, 255,
                           0.0f, 150.0f, -600.0f, 0x202, 0);
    *(unsigned int *)(object + 0x8c) |= 0x18000;
    fn_800DDA94(object, lbl_80235620, 2);
    object = fn_800F47C8(-1, 0x10100047, 0x72, 0, 0.0f, 255,
                           0.0f, 150.0f, 600.0f, 0x202, 0);
    *(unsigned int *)(object + 0x8c) |= 0x18000;
    fn_800DDA94(object, lbl_80235690, 2);
    *(unsigned int *)(lbl_803381B0 + 0xa70) |= 0x1000;
}

void fn_80116F88(void) {
    extern void fn_8012A0E4(int channel, int sound);
    fn_8012A0E4(0, 0);
}

void fn_80116FB0(void) {
}

void fn_80116FB4(void) {
}

void fn_80116FB8(void) {
}

void fn_80116FBC(void) {
    extern void fn_8012A0E4(int channel, int sound);
    fn_8012A0E4(0, 11);
}

void fn_80116FE4(void) {
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);

    fn_800F47C8(-1, 7, 0xb3, 0, 0.0f, 255,
                  0.0f, 0.0f, 0.0f, 0x202, 0);
    fn_800F47C8(-1, 7, 0xb3, 0, 1.5707963705062866f, 255,
                  0.0f, 0.0f, 0.0f, 0x202, 0);
    fn_800F47C8(-1, 7, 0xb3, 0, 3.1415927410125732f, 255,
                  0.0f, 0.0f, 0.0f, 0x202, 0);
    fn_800F47C8(-1, 7, 0xb3, 0, -1.5707963705062866f, 255,
                  0.0f, 0.0f, 0.0f, 0x202, 0);
    fn_800F47C8(-1, 7, 0x89, 0, 0.0f, 255,
                  0.0f, 25.0f, 0.0f, 0x202, 0);
}

void fn_8011710C(void) {
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80204838[], lbl_80204848[], lbl_80204858[];
    extern void *fn_8011825C(unsigned int index);
    extern void fn_80118274(unsigned int index, unsigned char *address);
    extern unsigned int fn_8000AC3C(void *name, void *destination, int mode);
    unsigned char *data;
    int character = (signed char)lbl_803381B0[0x160];

    if (character == 6 || character == 8) {
        data = fn_8011825C(0x8e);
        fn_8000AC3C(lbl_80204838, data, 0);
        data += 0x20;
        fn_80118274(0x8e, data + *(unsigned int *)(data + 8));
        fn_80118274(0x90, data + *(unsigned int *)(data + 0x10));
    } else if (character == 7) {
        data = fn_8011825C(0x96);
        fn_8000AC3C(lbl_80204848, data, 0);
        data += 0x20;
        fn_80118274(0x96, data + *(unsigned int *)(data + 8));
        fn_80118274(0x98, data + *(unsigned int *)(data + 0x10));
        data = fn_8011825C(0x8e);
        fn_8000AC3C(lbl_80204858, data, 0);
        data += 0x20;
        fn_80118274(0x8e, data + *(unsigned int *)(data + 8));
        fn_80118274(0x90, data + *(unsigned int *)(data + 0x10));
    }
}

void fn_80117224(void) {
}

void fn_80117228(void) {
}

void fn_8011722C(void) {
    extern void fn_8012A0E4(int channel, int sound);
    extern unsigned char *lbl_803381B0;

    fn_8012A0E4(0, 0);
    *(unsigned int *)(lbl_803381B0 + 0xa70) |= 0x08000000;
}

void fn_80117264(void) {
}

void fn_80117268(void) {
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);

    fn_8009F3C4(-1, 0x6b707, 0x88, 0, 0.0f, 0xff,
                  0.0f, 100.0f, 29500.0f, 0x202, 3, 0);
    fn_8009F3C4(-1, 0x6b707, 0x88, 0, 0.0f, 0xff,
                  0.0f, 100.0f, 29600.0f, 0x202, 4, 0);
    fn_8009F3C4(-1, 0x6b707, 0x88, 0, 0.0f, 0xff,
                  0.0f, 100.0f, 29700.0f, 0x202, 5, 0);
    fn_8009F3C4(-1, 0x6b707, 0x88, 0, 0.0f, 0xff,
                  0.0f, 100.0f, 30100.0f, 0x202, 0x56, 0);
    fn_8009F3C4(-1, 0x6b707, 0x88, 0, 0.0f, 0xff,
                  0.0f, 100.0f, 30200.0f, 0x202, 0x55, 0);
    fn_8009F3C4(-1, 0x6b707, 0x88, 0, 0.0f, 0xff,
                  0.0f, 100.0f, 30300.0f, 0x202, 0x56, 0);
    fn_8009F3C4(-1, 0x6b707, 0x88, 0, 0.0f, 0xff,
                  0.0f, 100.0f, 30400.0f, 0x202, 0x55, 0);
    fn_8009F3C4(-1, 0x6b707, 0x88, 0, 0.0f, 0xff,
                  0.0f, 100.0f, 30500.0f, 0x202, 0x56, 0);
    fn_8009F3C4(-1, 0x6b707, 0x88, 0, 0.0f, 0xff,
                  0.0f, 100.0f, 30600.0f, 0x202, 0x55, 0);
    fn_8009F3C4(-1, 0x6b707, 0x88, 0, 0.0f, 0xff,
                  0.0f, 100.0f, 30700.0f, 0x202, 0x56, 0);
    fn_8009F3C4(-1, 0x6b707, 0x88, 0, 0.0f, 0xff,
                  0.0f, 100.0f, 30800.0f, 0x202, 0x55, 0);
    fn_8009F3C4(-1, 0x6b707, 0x88, 0, 0.0f, 0xff,
                  0.0f, 100.0f, 30900.0f, 0x202, 0x56, 0);
    fn_8009F3C4(-1, 0x6b707, 0xf, 0, 0.0f, 0xff,
                  0.0f, 0.0f, 30200.0f, 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x6b707, 0xf, 0, 0.0f, 0xff,
                  0.0f, 0.0f, 30200.0f, 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x6b707, 0xf, 0, 0.0f, 0xff,
                  0.0f, 0.0f, 30200.0f, 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x6b707, 0xb, 1, 0.0f, 0xff,
                  0.0f, 0.0f, 30200.0f, 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x6b707, 0xc, 1, 0.0f, 0xff,
                  0.0f, 0.0f, 30200.0f, 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x6b707, 0, 0, 0.0f, 0xff,
                  0.0f, 0.0f, 30200.0f, 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x6b707, 0, 0, 0.0f, 0xff,
                  0.0f, 0.0f, 30200.0f, 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x6b707, 0, 0, 0.0f, 0xff,
                  0.0f, 0.0f, 30200.0f, 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x6b707, 0, 0, 0.0f, 0xff,
                  0.0f, 0.0f, 30200.0f, 0x202, 0xff, 0);
    fn_8009F3C4(-1, 0x6b707, 0x38, 0, 0.0f, 0xff,
                  0.0f, 1200.0f, 30100.0f, 0x202, 0xff, 0);
}

void fn_80117798(void) {
}

void fn_8011779C(void) {
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern unsigned char *lbl_803381B0;

    fn_8009F3C4(-1, 0x6b707, 12, 0, 3.1415927410125732f, 255,
                  0.0f, 0.0f, 30200.0f, 0x100201, 255, 0);
    fn_8009F3C4(-1, 0x6b707, 12, 0, 3.1415927410125732f, 255,
                  0.0f, 0.0f, 30200.0f, 0x100201, 255, 0);
    *(unsigned int *)(lbl_803381B0 + 0xa70) |= 0x100;
}

void fn_80117854(void) {
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);

    fn_8009F3C4(-1, 0x6b707, 0xd, 2, 0.0f, 255,
                  0.0f, 0.0f, 30500.0f, 0x202, 255, 0);
    fn_8009F3C4(-1, 0x6b707, 0xd, 3, 0.0f, 255,
                  0.0f, 0.0f, 28200.0f, 0x202, 255, 0);
}

void fn_801178F4(void) {
}

void fn_801178F8(unsigned char *table, int count, int old_id, int new_id) {
    int i;

    for (i = 0; i < count; i++) {
        if (*(unsigned short *)(*(unsigned char **)(table + 8) + i * 0x18) == old_id) {
            *(unsigned short *)(*(unsigned char **)(table + 8) + i * 0x18) = new_id;
            return;
        }
    }
}

void fn_80117934(unsigned char *table, unsigned char *entries, int count)
{
    struct Resource {
        unsigned short id, bank;
        unsigned int *models;
        void *second, *third, *fourth;
        unsigned int size;
    };
    struct Table { int count, reserved; struct Resource *resources; };
    struct Entry {
        unsigned short unused, id;
        int models, second, third, fourth, sound_data, sound_header;
        unsigned int extra;
    };
    extern unsigned char *lbl_803381B0;
    struct Bank {
        unsigned char pad[0x10];
        void *sound_data;
        unsigned char pad2[0x0c];
    };
    extern struct Bank lbl_802DDEB4[];
    extern void fn_801A4B78(unsigned int *);
    extern void fn_801A4BD8(void *);
    extern void fn_801269BC(int, void *);
    unsigned int *offsets = *(unsigned int **)(lbl_803381B0 + 0xa5c);
    unsigned char *sound_base = *(unsigned char **)(lbl_803381B0 + 0xa60);
    struct Table *work = (struct Table *)table;
    struct Entry *source = (struct Entry *)entries;
    int i;
    work->count = count;
    for (i = 0; i < count; i++) {
        struct Entry *entry = &source[i];
        work->resources[i].id = entry->id;
        work->resources[i].models = entry->models ? (unsigned int *)(offsets[entry->models] + (unsigned int)offsets) : 0;
        work->resources[i].second = entry->second ? (void *)(offsets[entry->second] + (unsigned int)offsets) : 0;
        work->resources[i].third = entry->third ? (void *)(offsets[entry->third] + (unsigned int)offsets) : 0;
        work->resources[i].fourth = entry->fourth ? (void *)(offsets[entry->fourth] + (unsigned int)offsets) : 0;
        {
            unsigned int *models = work->resources[i].models;
            unsigned int j;
            if (models) {
                for (j = 0; j < models[0]; j++)
                    fn_801A4B78((unsigned int *)(models[j + 1] + (unsigned int)models));
            }
        }
        if (work->resources[i].second) fn_801A4BD8(work->resources[i].second);
        if (entry->sound_header && entry->sound_data && lbl_803381B0[0x52433] < 32) {
            struct Bank *bank = &lbl_802DDEB4[lbl_803381B0[0x52433]];
            bank->sound_data = (void *)(offsets[entry->sound_data] + (unsigned int)sound_base);
            fn_801269BC(lbl_803381B0[0x52433], (void *)(offsets[entry->sound_header] + (unsigned int)offsets));
            work->resources[i].bank = lbl_803381B0[0x52433];
            lbl_803381B0[0x52433]++;
        }
        {
            unsigned int *models = work->resources[i].models;
            unsigned int j;
            work->resources[i].size = 0;
            if (models) {
                for (j = 0; j < models[0]; j++) {
                    unsigned char *model = (unsigned char *)(models[j + 1] + (unsigned int)models);
                    work->resources[i].size += (*(unsigned short *)(model + 0x38) * 6 + 31) & ~31U;
                    work->resources[i].size += (*(unsigned short *)(model + 0x38) * 6 + 31) & ~31U;
                    work->resources[i].size += (*(unsigned short *)(model + 0x38) * 2 + 31) & ~31U;
                    work->resources[i].size += (*(unsigned short *)(model + 0x3a) * 6 + 31) & ~31U;
                }
            }
        }
        work->resources[i].size += entry->extra;
    }
}

void fn_80117C3C(unsigned char *data) {
    extern unsigned char *lbl_803381B0;
    extern void *memset_like();
    extern void fn_80117934(unsigned char *table, unsigned char *entries, int count);
    extern void fn_8009F25C(void);
    extern void fn_800F4C28(void);
    extern void fn_801178F8(unsigned char *table, int count, int old_id, int new_id);

    unsigned char *context;

    lbl_803381B0[0x52433] = 3;
    memset_like(lbl_803381B0 + 0xcb0, 0, 0xc);
    memset_like(lbl_803381B0 + 0x12c8, 0, 0x540);
    context = lbl_803381B0;
    *(unsigned char **)(context + 0xcb8) = context + 0x12c8;
    fn_80117934(context + 0xcb0, *(unsigned char **)(data + 4), *(int *)data);
    fn_8009F25C();
    if ((*(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000u) == 0x06040000) {
        int character = *(signed char *)(lbl_803381B0 + 0x160);
        if (character == 6 || character == 8) {
            fn_801178F8(lbl_803381B0 + 0xcb0, *(int *)data, 0xe8, 0xe6);
        } else if (character == 7) {
            fn_801178F8(lbl_803381B0 + 0xcb0, *(int *)data, 0xe8, 0xe7);
            fn_801178F8(lbl_803381B0 + 0xcb0, *(int *)data, 0xe2, 0xe3);
        }
    }
    memset_like(lbl_803381B0 + 0xca4, 0, 0xc);
    memset_like(lbl_803381B0 + 0xcc8, 0, 0x600);
    context = lbl_803381B0;
    *(unsigned char **)(context + 0xcac) = context + 0xcc8;
    fn_80117934(context + 0xca4, *(unsigned char **)(data + 0xc), *(int *)(data + 8));
    fn_800F4C28();
    memset_like(lbl_803381B0 + 0xcbc, 0, 0xc);
    memset_like(lbl_803381B0 + 0x1808, 0, 0x180);
    context = lbl_803381B0;
    *(unsigned char **)(context + 0xcc4) = context + 0x1808;
    fn_80117934(context + 0xcbc, *(unsigned char **)(data + 0x14), *(int *)(data + 0x10));
}

void *fn_80117DDC(int id) {
    extern unsigned char *lbl_803381B0;
    extern int *lbl_8023AEA4[][7];
    unsigned char *context = lbl_803381B0;
    unsigned char *entry = *(unsigned char **)(context + 0xcb8);
    int count = *lbl_8023AEA4[*(signed char *)(context + 0xc8c)][*(signed char *)(context + 0xc8d)];
    int i;

    for (i = 0; i < count; i++, entry += 0x18) {
        if (*(unsigned short *)entry == id) {
            return *(void **)(entry + 0x14);
        }
    }
    return 0;
}

void *fn_80117E48(int id) {
    struct Resource {
        unsigned short id;
        unsigned char padding[0x12];
        void *value;
    };
    struct Counts {
        int count0;
        int padding;
        int count2;
    };
    struct Context {
        unsigned char padding[0xc8c];
        signed char stage;
        signed char room;
        unsigned char padding2[0xcac - 0xc8e];
        struct Resource *objects;
    };
    extern unsigned char *lbl_803381B0;
    extern struct Counts *lbl_8023AEA4[][7];
    int i = 0;
    struct Resource *resource = ((struct Context *)lbl_803381B0)->objects;
    int count = lbl_8023AEA4[((struct Context *)lbl_803381B0)->stage]
                          [((struct Context *)lbl_803381B0)->room]->count2;

    for (; i < count; i++, resource++) {
        if (resource->id == id) {
            return resource->value;
        }
    }
    return 0;
}

void *fn_80117EB4(short id) {
    extern unsigned char *lbl_803381B0;
    extern unsigned char *lbl_8023AEA4[][7];
    unsigned char *context = lbl_803381B0;
    unsigned char *entry = *(unsigned char **)(context + 0xcc4);
    int count = *(int *)(lbl_8023AEA4[*(signed char *)(context + 0xc8c)][*(signed char *)(context + 0xc8d)] + 0x10);
    int i;

    for (i = 0; i < count; i++, entry += 0x18) {
        if (*(unsigned short *)entry == id) {
            return *(void **)(entry + 0x14);
        }
    }
    return 0;
}

void fn_80117F20(void) {
    extern unsigned char *lbl_803381B0;
    extern unsigned char *lbl_8023AEA4[][7];
    extern const char lbl_8020494C[];
    extern char *func_801B8BA8(char *, const char *);
    extern int func_801B7EE4(char *, const char *, ...);
    extern unsigned int fn_8000ACA4(void *, void *, int, int);
    extern int fn_8000ACF8(void);
    extern int fn_8000AD08(void);
    extern void *fn_8011825C(unsigned int index);
    extern void fn_8011710C(void);
    extern unsigned int fn_8000AC3C(void *, void *, int);
    unsigned char *context = lbl_803381B0;
    unsigned char *entry;
    char name[32];
    char message[32];
    unsigned int stage;
    unsigned int size;

    entry = lbl_8023AEA4[*(signed char *)(context + 0xc8c)][*(signed char *)(context + 0xc8d)];
    *(unsigned int *)(context + 0xa5c) = *(unsigned int *)(context + 0x580);
    *(unsigned int *)(context + 0xa60) = *(unsigned int *)(context + 0x584);
    *(unsigned int *)(context + 0xa50) = 0;
    *(unsigned int *)(context + 0xa54) = 0;
    *(unsigned int *)(context + 0xa58) = 0;
    if (entry) {
        if (!*(char **)(entry + 0x18))
            return;
        stage = *(unsigned int *)(context + 0xc8c) & 0xffff0000u;
        if (stage == 0 || stage == 0x40000 || stage == 0x6000000 || stage == 0x8000000 || stage == 0x8010000) {
            func_801B8BA8(name, *(char **)(entry + 0x18));
            name[7] = lbl_803381B0[0x160] + '0';
            fn_8000ACA4(name, *(void **)(lbl_803381B0 + 0x580), *(int *)(lbl_803381B0 + 0x584), 0);
        } else {
            fn_8000ACA4(*(char **)(entry + 0x18), *(void **)(context + 0x580), *(int *)(context + 0x584), 0);
        }
        *(unsigned int *)(lbl_803381B0 + 0x580) += fn_8000ACF8();
        *(unsigned int *)(lbl_803381B0 + 0x584) += fn_8000AD08();
        if (*(unsigned int *)(entry + 0x1c))
            *(void **)(lbl_803381B0 + 0xa50) = fn_8011825C(*(unsigned int *)(entry + 0x1c));
        if (*(unsigned int *)(entry + 0x20))
            *(void **)(lbl_803381B0 + 0xa54) = fn_8011825C(*(unsigned int *)(entry + 0x20));
        if (*(unsigned int *)(entry + 0x28)) {
            *(void **)(*(unsigned char **)(lbl_803381B0 + 0x5ac) + 0x24) = fn_8011825C(*(unsigned int *)(entry + 0x28));
            *(void **)(lbl_803381B0 + 0xa50) = fn_8011825C(*(unsigned int *)(entry + 0x1c));
        }
    }
    if ((*(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000u) == 0x6040000)
        fn_8011710C();
    func_801B7EE4(message, lbl_8020494C, *(signed char *)(lbl_803381B0 + 0x160), *(signed char *)(lbl_803381B0 + 0xc8c), *(signed char *)(lbl_803381B0 + 0xc8d));
    {
        unsigned char *base = lbl_803381B0;
        *(unsigned int *)(base + 0xa58) = *(unsigned int *)(base + 0x580);
        size = fn_8000AC3C(message, *(void **)(base + 0x580), 0);
    }
    *(unsigned int *)(lbl_803381B0 + 0x580) += (size + 31) & ~31u;
}

void fn_80118124(void) {
    extern unsigned char *lbl_803381B0;
    extern unsigned char *lbl_8023AEA4[][7];
    extern unsigned char *lbl_8023AD8C[][7];
    extern void fn_80117C3C(unsigned char *data);
    extern void fn_800D7520(void);
    extern void fn_80189C28(unsigned char *data);
    unsigned char *data;

    data = lbl_8023AEA4[*(signed char *)(lbl_803381B0 + 0xc8c)]
                       [*(signed char *)(lbl_803381B0 + 0xc8d)];
    if (data) {
        fn_80117C3C(data);
    }
    fn_800D7520();
    data = lbl_8023AD8C[*(signed char *)(lbl_803381B0 + 0xc8c)]
                       [*(signed char *)(lbl_803381B0 + 0xc8d)];
    if (data) {
        fn_80189C28(data);
    }
}

void fn_801181B4(void) {
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8023AC74[][7])(void);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_800E28FC(int flags, unsigned int start, unsigned int end, unsigned int duration, unsigned int depth);
    void (*callback)(void);

    callback = lbl_8023AC74[*(signed char *)(lbl_803381B0 + 0xc8c)]
                          [*(signed char *)(lbl_803381B0 + 0xc8d)];
    if (callback) {
        callback();
        fn_8009F3C4(-1, 3, 0xc5, 0, 0.0f, 255,
                      0.0f, 0.0f, 0.0f, 0x202, 255, 0);
        fn_800E28FC(0x54000000, 255, 0, 20, 0);
    }
}

void *fn_8011825C(unsigned int index) {
    extern unsigned char *lbl_803381B0;
    unsigned char *base = *(unsigned char **)(lbl_803381B0 + 0xa5c);
    return (void *)(((unsigned int *)base)[index] + (unsigned int)base);
}

void fn_80118274(unsigned int index, unsigned char *address) {
    extern unsigned char *lbl_803381B0;
    unsigned char *base = *(unsigned char **)(lbl_803381B0 + 0xa5c);
    ((unsigned int *)base)[index & ~1u] = address - base;
}
