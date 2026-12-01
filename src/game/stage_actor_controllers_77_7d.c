#include "include_asm.h"

void fn_8008DEA0(void *actor)
{
    extern void (*lbl_8021BE6C[])(void *);
    extern void fn_800A402C(void *);

    lbl_8021BE6C[((unsigned char *)actor)[0x90]](actor);
    if (*(int *)((unsigned char *)actor + 0x7a8) < 0)
        fn_800A402C(actor);
}

void fn_8008DEF8(void* actor)
{
}

void fn_8008DEFC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *context = lbl_803381B0;

    *(unsigned int *)((unsigned char *)actor + 0x8c) &= ~0x700U;
    *(unsigned int *)((unsigned char *)actor + 0x8c) &= ~0x40000U;
    *(unsigned int *)(context + 0xaac) &= ~0x08000000U;
    fn_800FE8C0(actor, 1, 0);
}

void fn_8008DF48(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);

    unsigned char *context = lbl_803381B0;

    *(float *)((unsigned char *)actor + 0x60) = 0.0f;
    *(float *)((unsigned char *)actor + 0x64) = 0.0f;
    *(float *)((unsigned char *)actor + 0x68) = 70.0f;
    if (*(unsigned int *)(context + 0xaac) & 0x08000000U)
        fn_800FE8C0(actor, 3, 0);
}

void fn_8008DF9C(void* actor) {
}

void fn_8008DFA0(void *actor)
{
    struct Vector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800A1FE0(void *, void *);
    extern int fn_800A1DF8(void *, void *, int);
    extern void *fn_800C513C(int, int, void *);
    extern int fn_80129D10(int, int);
    extern void fn_8019BF80(int);
    extern void fn_800A1198(void *);
    unsigned char *a = actor;
    unsigned char *parent;
    float matrix[12];
    struct Vector rotation;

    switch (a[0x92]) {
    case 0:
        *(unsigned int *)(a + 0x8c) &= ~0x9000U;
        *(unsigned int *)(a + 0x8c) &= ~4U;
        *(unsigned int *)(a + 0x7a8) |= 0x10U;
        parent = *(unsigned char **)(a + 0x250);
        if (parent) {
            *(unsigned int *)(a + 0x8c) |= 0x40000U;
            a[0x794] = parent[0x794];
            *(float *)(a + 0x70) = *(float *)(parent + 0x70);
            *(float *)(a + 0x64) = 100.0f;
            *(float *)(a + 0x68) = 40.0f;
            rotation = *(struct Vector *)(parent + 0x6c);
            fn_800F89C4(matrix, &rotation);
            fn_801C8A50(matrix, (float *)(a + 0x60), (float *)(a + 0x60));
            fn_801C8C60((float *)(a + 0x60), (float *)(parent + 0x60), (float *)(a + 0x60));
            *(float *)(a + 0x25c) = *(float *)(parent + 0x60);
            *(float *)(a + 0x260) = *(float *)(parent + 0x64);
            *(float *)(a + 0x264) = *(float *)(parent + 0x68);
            fn_800EA618(a + 0x250, 0, 0);
            *(float *)(a + 0x2e0) = *(float *)(parent + 0x2e0);
            *(float *)(a + 0x2d4) = *(float *)(parent + 0x2d4);
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000U)
            a[0x93] = 1;
        if (a[0x93]) {
            *(void **)(a + 0xfe4) = fn_800A1FE0(actor, 0);
            if (*(void **)(a + 0xfe4) == 0)
                *(unsigned int *)(a + 0x7a8) |= 0x80000000U;
            fn_80129D10(0, 0xb3);
            *(float *)(a + 0xa4) = 0.0f;
            a[0x796] = 0;
            ++a[0x92];
        } else {
            register unsigned char *effect asm("r3") = fn_800C513C(0x126, 1, a + 0x19c);
            if (effect) {
                *(unsigned int *)(effect + 0xd0) |= 0x2000U;
                *(float *)(effect + 0x9c) = 0.1f;
            }
            *(unsigned int *)(a + 0x8c) &= ~0x9000U;
            *(unsigned int *)(a + 0x7a8) |= 0x80000000U;
            fn_80129D10(0, 0x70);
            fn_8019BF80(10);
            fn_800A1198(actor);
        }
        break;
    case 1:
        if (fn_800A1DF8(actor, *(void **)(a + 0xfe4), 2)) {
            *(void **)(a + 0xfe4) = 0;
            *(unsigned int *)(a + 0x7a8) |= 0x80000000U;
        }
        break;
    }
}

void fn_8008E1D0(void *actor) {
}

void fn_8008E1D4(void *actor) {
}

void fn_8008E1D8(void* actor)
{
}

void fn_8008E1DC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338140;
    extern void (*lbl_8021BE88[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *context = lbl_803381B0;
    unsigned char *data = actor;
    unsigned short suspended = *(unsigned short *)(context + 0x52430);

    lbl_80338140 = *(float *)(context + 0x52484);
    if (!suspended)
        data[0x15b] = 0;
    if (!data[0x15b])
        lbl_8021BE88[data[0x90]](actor);
    else if (data[0x15b] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(data + 0x7a8) < 0)
        fn_800A402C(actor);
    else {
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_8008E290(void* actor) {
}

void fn_8008E294(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    *(unsigned int *)((unsigned char *)actor + 0x17c) &= ~0x70000000U;
    ++((unsigned char *)actor)[0x90];
}

void fn_8008E2EC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_80005378(int, int, float);
    struct Bits { unsigned char pad[0x17c]; unsigned int bits[8]; };
    unsigned char *context;
    unsigned char *a = actor;
    void *effect;
    switch (a[0x91]) {
    case 0:
        *(short *)(a + 0xa2) = 0;
        break;
    case 1:
        context = lbl_803381B0;
        *(float *)(a + 0x60) += 10.0f;
        if (*(unsigned int *)(context + 0xb4) % 5 == 0) {
            effect = fn_800C513C(0x126, 0, a + 0x60);
            if (effect)
                fn_800C52FC(effect, 0x8000, 0xfd, 6, 1.0f, 2, 1.0f, 0.0f, 0.0f);
        }
        break;
    case 2:
        fn_80005378(2, 30, 60.0f);
        effect = fn_800C513C(0x126, 0, a + 0x60);
        if (effect)
            fn_800C52FC(effect, 0x8000, 0xfd, 4, 1.0f, 0, 10.0f, 0.0f, 0.0f);
        *(unsigned int *)(a + 0x7a8) |= 0x80000000U;
        break;
    }
    ((struct Bits *)a)->bits[*(short *)(a + 0xa2) >> 5] &= ~(0x80000000U >> (*(short *)(a + 0xa2) & 31));
    *(short *)(a + 0xa2) = (*(short *)(a + 0xa2) + 1) & 3;
    if (*(short *)(a + 0xa2) == 0)
        ++*(short *)(a + 0xa2);
    ((struct Bits *)a)->bits[*(short *)(a + 0xa2) >> 5] |= 0x80000000U >> (*(short *)(a + 0xa2) & 31);
    *(unsigned int *)(a + 0x17c) |= 0x80000000U;
}

void fn_8008E4B4(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8008E4FC(void* actor)
{
}

void fn_8008E500(void* actor)
{
}

void fn_8008E504(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338144;
    extern void (*lbl_8021BEA4[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern unsigned char fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    unsigned short context_state = *(unsigned short *)(lbl_803381B0 + 0x52430);

    lbl_80338144 = *(float *)(lbl_803381B0 + 0x52484);
    if (context_state == 0)
        a[0x15b] = 0;
    if (a[0x15b] == 0)
        lbl_8021BEA4[a[0x90]](actor);
    else if (a[0x15b] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(a + 0x7a8) < 0)
        fn_800A402C(actor);
    else {
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_8008E5B8(void* actor) {
}

void fn_8008E5BC(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    ++((unsigned char *)actor)[0x90];
}

void fn_8008E608(void *actor)
{
    extern int fn_8019D630(void);
    unsigned char *a = actor;
    switch (a[0x91]) {
    case 0:
        break;
    case 1:
        *(float *)(a + 0x60) -= 3.0f;
        break;
    case 2:
        switch (a[0x92]) {
        case 0:
            *(short *)(a + 0x9c) = 0;
            ++a[0x92];
            break;
        case 1:
            *(float *)(a + 0x60) -= 2.0f;
            *(float *)(a + 0x6c) = (signed char)((signed char)fn_8019D630() % 2) * 3.1415927f / 180.0f;
            break;
        }
        break;
    case 3:
        switch (a[0x92]) {
        case 0:
            *(short *)(a + 0x9c) = 0;
            ++a[0x92];
            break;
        case 1:
            *(float *)(a + 0x60) -= 1.0f;
            *(float *)(a + 0x64) -= 3.0f;
            *(float *)(a + 0x6c) = (signed char)((signed char)fn_8019D630() % 2) * 3.1415927f / 180.0f;
            *(float *)(a + 0x74) -= 0.017453292f;
            if (*(float *)(a + 0x74) < -1.5707964f)
                *(float *)(a + 0x74) = -1.5707964f;
            break;
        }
        break;
    }
}

void fn_8008E7D0(void* actor)
{
    extern unsigned char fn_800A3F44(void*, int);
    extern void fn_800FE8C0(void*, int, int);

    ((unsigned char*)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8008E818(void* actor)
{
}

void fn_8008E81C(void* actor) {
}

void fn_8008E820(void *actor)
{
    extern void (*lbl_8021BF30[])(void *);
    extern unsigned char lbl_8021BEC0[];
    extern unsigned char lbl_8021BEF8[];
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_8019C5C0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    unsigned char *contact = a + 0x5e8;

    lbl_8021BF30[a[0x90]](actor);
    if (*(short *)(contact + 0x100) > 0)
        *(short *)(a + 0x9c) = 60;
    if ((*(short *)(a + 0x9c))-- <= 0) {
        *(short *)(a + 0x9c) = 0;
        fn_800DD9A0(actor, lbl_8021BEC0);
        fn_800DD9A0(actor, lbl_8021BEF8);
    }
    if (*(int *)(a + 0x7a8) < 0)
        fn_8019C5C0(actor);
    else
        fn_800DD4C4(actor);
}

void fn_8008E8DC(void* actor)
{
}

void fn_8008E8E0(void* actor)
{
    *(unsigned int*)((unsigned char*)actor + 0x8c) &= 0xffff48fbU;
    ((unsigned char*)actor)[0x830] = 0;
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_8008E908(void* actor)
{
}

void fn_8008E90C(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_8008E918(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_8008E924(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021C058[])(void *);
    extern void fn_80090000(void *, int);
    extern void fn_8019C7CC(void *);
    extern void fn_800A402C(void *);
    extern void fn_800DD4C4(void *);
    extern void fn_800A0A24(void *, int);
    unsigned char *a = actor;

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        a[0x15b] = 0;
    if (a[0x15b] == 0)
        lbl_8021C058[a[0x90]](actor);
    else if (a[0x15b] == 2)
        fn_80090000(*(void **)(a + 0x250), 0);
    if (*(int *)(a + 0x7a8) < 0) {
        fn_8019C7CC(*(void **)(a + 0x1060));
        fn_800A402C(actor);
    } else {
        fn_800DD4C4(actor);
        fn_800A0A24(actor, 1);
    }
}

void fn_8008E9DC(void* actor)
{
    extern void fn_800A270C(void*, int);
    if (*(short*)((unsigned char*)actor + 0x6EA) != 0)
        fn_800A270C(actor, 100);
}

void fn_8008EA0C(void *actor)
{
    struct Vector { float x, y, z; };
    extern struct Vector lbl_801FDED0;
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *a = actor;
    struct Vector position = lbl_801FDED0;
    void *child = 0;

    *(unsigned int *)(a + 0x8c) &= 0xffff48ffU;
    a[0x830] = 0;
    child = fn_800F47C8(-1, 0x40007, 0xb8, 0, 0.0f,
        *(int *)(a + 0x2d0), *(float *)(a + 0x60), *(float *)(a + 0x64),
        *(float *)(a + 0x68), *(int *)(a + 0x790), a[0x794]);
    if (child) {
        *(struct Vector *)(a + 0x25c) =
        *(struct Vector *)(a + 0x1b4) =
        *(struct Vector *)(a + 0x1c0) =
        *(struct Vector *)(a + 0x60) =
        *(struct Vector *)(a + 0x184) =
        *(struct Vector *)(a + 0x19c) = position;
        *(unsigned int *)(a + 0x8c) &= ~0x40000U;
        fn_800EA618(a + 0x250, child, 0);
        *(void **)(a + 0x1060) = child;
    } else {
        *(unsigned int *)(a + 0x7a8) |= 0x80000000U;
    }
    *(short *)(a + 0xfac) = 500;
    *(short *)(a + 0x7f6) = 0;
    *(short *)(a + 0x7f4) = 0;
    *(short *)(a + 0x9c) = a[0x95] * 10;
    a[0x90] = 1;
}

void fn_8008EB8C(void *actor)
{
    struct Vector { float x, y, z; };
    extern struct Vector lbl_801FDED0;
    extern unsigned char *lbl_803381B0;
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800900E8(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_8021BF40[], lbl_8021BF78[], lbl_8021BFE8[], lbl_8021BFB0[];
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    struct Vector position = lbl_801FDED0;

    *(struct Vector *)(a + 0x60) = position;
    *(unsigned int *)(a + 0x7a8) |= 0x100;
    switch (a[0x91]) {
    case 0:
        if (--*(short *)(a + 0x9c) < 0)
            ++a[0x91];
        break;
    case 1:
        *(float *)(a + 0x270) += step * 1.6f;
        if (*(float *)(a + 0x270) > 20.0f)
            *(float *)(a + 0x270) = 20.0f;
        *(float *)(a + 0x74) += *(float *)(a + 0x270) * step * 3.1415927f / 180.0f;
        if (*(float *)(a + 0x74) > 2.32f) {
            unsigned char *context = lbl_803381B0;
            *(float *)(a + 0x74) = 2.32f;
            if ((*(unsigned int *)(context + 0xab0) & 0x300) &&
                !(*(unsigned int *)(a + 0x8c) & 0x80))
                fn_80129E1C(actor, 2, 0);
            fn_800900E8(actor);
            ++a[0x91];
            *(float *)(a + 0x270) = 0.0f;
        }
        break;
    case 2:
        if (--*(short *)(a + 0x9c) < 0)
            ++a[0x91];
        break;
    case 3:
        *(float *)(a + 0x74) -= step * 6.0f * 3.1415927f / 180.0f;
        if (*(float *)(a + 0x74) < 0.0f) {
            *(float *)(a + 0x74) = 0.0f;
            *(short *)(a + 0x9c) = 60;
            ++a[0x91];
        }
        break;
    case 4:
        if (--*(short *)(a + 0x9c) < 0)
            a[0x91] = 1;
        break;
    }
    if (a[0x91] >= 1 && a[0x91] <= 3) {
        fn_800DD9A0(actor, lbl_8021BF40);
        fn_800DD9A0(actor, lbl_8021BF78);
        fn_800DD9A0(actor, lbl_8021BFE8);
    }
    fn_800DD9A0(actor, lbl_8021BFB0);
}

void fn_8008EDF4(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);

    fn_800FE8C0(actor, 1, 3);
    ((unsigned char *)actor)[0x830] = 0;
    if (*(short *)((unsigned char *)actor + 0xfac) < 0)
        fn_800FE8C0(actor, 3, 0);
}

void fn_8008EE4C(void *actor)
{
    struct Vec { float x, y, z; };
    struct OffsetTable { struct Vec v[3]; };
    extern const struct OffsetTable lbl_801FDEFC;
    extern unsigned char lbl_802C6280[];
    extern void fn_800FA450(void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800C513C(int, int, void *);
    extern int fn_8019D630(void);
    extern float fn_8019D6A4(void);
    extern void fn_800F947C(int, void *, unsigned char);
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;
    struct Vec position;
    struct Vec parent_position = *(struct Vec *)(*(unsigned char **)(a + 0x250) + 0x60);
    struct OffsetTable offsets = lbl_801FDEFC;
    /* Keep the table x base distinct from the conversion-bias address. */
    register struct Vec *offsets_x asm("r20") = offsets.v;
    unsigned char *node;
    unsigned char *effect;
    int direction;
    short i;

    fn_800FA450(player, 1);
    fn_80129E1C(actor, 1, 0);
    if (parent_position.z - 80.0f <= *(float *)(player + 0x68) &&
        *(float *)(player + 0x68) <= parent_position.z + 80.0f) {
        if (*(float *)(player + 0x64) >= parent_position.y) {
            if (*(float *)(player + 0x68) >= parent_position.z)
                direction = 0;
            else
                direction = 1;
        } else {
            if (*(float *)(player + 0x68) >= parent_position.z)
                direction = 0;
            else
                direction = 1;
        }
    } else {
        if (*(float *)(player + 0x68) >= parent_position.z)
            direction = 0;
        else
            direction = 1;
    }
    node = fn_8019D610(*(void **)(a + 0x84), 0);
    position.x = *(float *)(node + 0x60);
    position.y = *(float *)(node + 0x64) + 20.0f;
    position.z = *(float *)(node + 0x68);
    fn_801C8A50((float *)node, (float *)&position, (float *)&position);
    effect = fn_800C513C(0x293, 2, &position);
    if (effect) {
        *(unsigned int *)(effect + 0xd0) |= 0x80U;
        *(float *)(effect + 0xc4) = 0.94f;
        *(float *)(effect + 0x98) = 1.4f;
        *(float *)(effect + 0x70) = -1.0f;
        *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 6u) - 3) * 360.0f * 0.000244140625f;
        *(float *)(effect + 0x84) = ((unsigned char)(fn_8019D630() % 4u) - 2) * 360.0f * 0.000244140625f;
        switch (direction) {
        case 0:
            *(float *)(effect + 0x5c) = (fn_8019D6A4() + 1.0f) * 10.0f;
            *(float *)(effect + 0x60) = -(fn_8019D6A4() * 10.0f);
            *(float *)(effect + 0x58) = -(fn_8019D6A4() * 10.0f);
            break;
        case 1:
            *(float *)(effect + 0x5c) = (fn_8019D6A4() + 1.0f) * 10.0f;
            *(float *)(effect + 0x60) = fn_8019D6A4() * 10.0f;
            *(float *)(effect + 0x58) = fn_8019D6A4() * 10.0f;
            break;
        }
        *(float *)(effect + 0x98) = 1.5f;
    }
    position.x = *(float *)(node + 0x60);
    position.y = *(float *)(node + 0x64) + 80.0f;
    position.z = *(float *)(node + 0x68);
    fn_801C8A50((float *)node, (float *)&position, (float *)&position);
    effect = fn_800C513C(0x292, 2, &position);
    if (effect) {
        *(unsigned int *)(effect + 0xd0) |= 0x80U;
        *(float *)(effect + 0xc4) = 0.94f;
        *(float *)(effect + 0x98) = 1.4f;
        *(float *)(effect + 0x70) = -1.0f;
        *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 4u) - 2) * 360.0f * 0.000244140625f;
        switch (direction) {
        case 0:
            *(float *)(effect + 0x5c) = (fn_8019D6A4() + 1.0f) * 10.0f;
            *(float *)(effect + 0x60) = -(fn_8019D6A4() * 10.0f);
            *(float *)(effect + 0x58) = -(fn_8019D6A4() * 10.0f);
            break;
        case 1:
            *(float *)(effect + 0x5c) = (fn_8019D6A4() + 1.0f) * 10.0f;
            *(float *)(effect + 0x60) = fn_8019D6A4() * 10.0f;
            *(float *)(effect + 0x58) = fn_8019D6A4() * 10.0f;
            break;
        }
        *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 6u) - 3) * 360.0f * 0.000244140625f;
        *(float *)(effect + 0x84) = ((unsigned char)(fn_8019D630() % 4u) - 2) * 360.0f * 0.000244140625f;
        *(float *)(effect + 0x98) = 1.5f;
    }
    for (i = 0; i < 3; ++i) {
        position.x = *(float *)(node + 0x60);
        position.y = *(float *)(node + 0x64) + 80.0f;
        position.z = *(float *)(node + 0x68) + ((unsigned char)(fn_8019D630() % 50u) - 25);
        fn_801C8A50((float *)node, (float *)&position, (float *)&position);
        effect = fn_800C513C(0x294, 2, &position);
        if (effect) {
            *(unsigned int *)(effect + 0xd0) |= 0x80U;
            *(float *)(effect + 0xc4) = 0.94f;
            *(float *)(effect + 0x98) = 1.4f;
            *(float *)(effect + 0x70) = -1.0f;
            *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 4u) - 2) * 360.0f * 0.000244140625f;
            switch (direction) {
            case 0:
                *(float *)(effect + 0x5c) = (fn_8019D6A4() + 1.0f) * 10.0f;
                *(float *)(effect + 0x60) = -(fn_8019D6A4() * 10.0f);
                *(float *)(effect + 0x58) = -(fn_8019D6A4() * 10.0f);
                break;
            case 1:
                *(float *)(effect + 0x5c) = (fn_8019D6A4() + 1.0f) * 10.0f;
                *(float *)(effect + 0x60) = fn_8019D6A4() * 10.0f;
                *(float *)(effect + 0x58) = fn_8019D6A4() * 10.0f;
                break;
            }
            *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 6u) - 3) * 360.0f * 0.000244140625f;
            *(float *)(effect + 0x84) = ((unsigned char)(fn_8019D630() % 4u) - 2) * 360.0f * 0.000244140625f;
            *(float *)(effect + 0x98) = 1.5f;
        }
    }
    fn_8019D610(*(void **)(*(unsigned char **)(a + 0x250) + 0x84), 0);
    position.x = parent_position.x;
    position.y = parent_position.y + 40.0f;
    position.z = parent_position.z;
    effect = fn_800C513C(0x290, 2, &position);
    if (effect) {
        effect[0x24c] = a[0x794];
        *(unsigned int *)(effect + 0x248) |= 0x40000U;
        *(float *)(effect + 0xc4) = 0.94f;
        *(float *)(effect + 0x70) = -1.0f;
        *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 6u) - 3) * 360.0f * 0.000244140625f;
        *(float *)(effect + 0x5c) = ((unsigned char)(fn_8019D630() % 20u) + 5);
        *(float *)(effect + 0x60) = ((unsigned char)(fn_8019D630() % 4u) + 6);
        if (fn_8019D630() & 1)
            *(float *)(effect + 0x60) = -*(float *)(effect + 0x60);
        *(float *)(effect + 0x58) = -(unsigned char)(fn_8019D630() % 4u) - 13;
        *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 10u) - 3) * 360.0f * 0.000244140625f;
        *(float *)(effect + 0x84) = ((unsigned char)(fn_8019D630() % 4u) - 2) * 360.0f * 0.000244140625f;
        *(float *)(effect + 0x98) = 1.8f;
    }
    for (i = 0; i < 3; ++i) {
        position.x = parent_position.x + offsets_x[i].x;
        position.y = parent_position.y + offsets.v[i].y;
        position.z = parent_position.z + offsets.v[i].z;
        effect = fn_800C513C(0x291, 2, &position);
        if (effect) {
            effect[0x24c] = a[0x794];
            *(unsigned int *)(effect + 0x248) |= 0x40000U;
            *(float *)(effect + 0xc4) = 0.94f;
            *(float *)(effect + 0x70) = -1.0f;
            *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 6u) - 3) * 360.0f * 0.000244140625f;
            *(float *)(effect + 0x5c) = ((unsigned char)(fn_8019D630() % 20u) + 5);
            *(float *)(effect + 0x60) = ((unsigned char)(fn_8019D630() % 4u) + 6);
            if (fn_8019D630() & 1)
                *(float *)(effect + 0x60) = -*(float *)(effect + 0x60);
            *(float *)(effect + 0x58) = -(unsigned char)(fn_8019D630() % 4u) - 6;
            *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 10u) - 3) * 360.0f * 0.000244140625f;
            *(float *)(effect + 0x84) = ((unsigned char)(fn_8019D630() % 4u) - 2) * 360.0f * 0.000244140625f;
            *(float *)(effect + 0x98) = 1.3f;
        }
    }
    position.x = parent_position.x;
    position.y = parent_position.y + 100.0f;
    position.z = parent_position.z - 20.0f;
    effect = fn_800C513C(0x291, 2, &position);
    if (effect) {
        effect[0x24c] = a[0x794];
        *(unsigned int *)(effect + 0x248) |= 0x40000U;
        *(float *)(effect + 0xc4) = 0.94f;
        *(float *)(effect + 0x70) = -1.0f;
        *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 6u) - 3) * 360.0f * 0.000244140625f;
        *(float *)(effect + 0x5c) = ((unsigned char)(fn_8019D630() % 20u) + 5);
        *(float *)(effect + 0x60) = ((unsigned char)(fn_8019D630() % 4u) + 6);
        if (fn_8019D630() & 1)
            *(float *)(effect + 0x60) = -*(float *)(effect + 0x60);
        *(float *)(effect + 0x58) = -(unsigned char)(fn_8019D630() % 4u) - 6;
        *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 8u) - 3) * 360.0f * 0.000244140625f;
        *(float *)(effect + 0x84) = ((unsigned char)(fn_8019D630() % 4u) - 2) * 360.0f * 0.000244140625f;
        *(unsigned int *)(effect + 0xd0) |= 4U;
        *(float *)(effect + 0x98) = 1.5f;
    }
    position.x = parent_position.x;
    position.y = parent_position.y + 250.0f;
    position.z = parent_position.z;
    effect = fn_800C513C(0x28e, 2, &position);
    if (effect) {
        effect[0x24c] = a[0x794];
        *(unsigned int *)(effect + 0x248) |= 0x40000U;
        *(float *)(effect + 0xc4) = 0.94f;
        *(float *)(effect + 0x98) = 1.4f;
        *(float *)(effect + 0x70) = -1.0f;
        *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 4u) - 2) * 360.0f * 0.000244140625f;
        *(float *)(effect + 0x5c) = ((unsigned char)(fn_8019D630() % 20u) + 5);
        *(float *)(effect + 0x60) = ((unsigned char)(fn_8019D630() % 4u) + 6);
        if (fn_8019D630() & 1)
            *(float *)(effect + 0x60) = -*(float *)(effect + 0x60);
        *(float *)(effect + 0x58) = -(unsigned char)(fn_8019D630() % 4u) - 6;
        *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 10u) - 3) * 360.0f * 0.000244140625f;
        *(float *)(effect + 0x84) = ((unsigned char)(fn_8019D630() % 4u) - 2) * 360.0f * 0.000244140625f;
        *(float *)(effect + 0x98) = 1.5f;
    }
    position.x = parent_position.x;
    position.y = parent_position.y + 170.0f;
    position.z = parent_position.z;
    effect = fn_800C513C(0x28f, 2, &position);
    if (effect) {
        effect[0x24c] = a[0x794];
        *(unsigned int *)(effect + 0x248) |= 0x40000U;
        *(float *)(effect + 0xc4) = 0.94f;
        *(float *)(effect + 0x98) = 1.4f;
        *(float *)(effect + 0x70) = -1.0f;
        *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 6u) - 3) * 360.0f * 0.000244140625f;
        *(float *)(effect + 0x5c) = ((unsigned char)(fn_8019D630() % 20u) + 5);
        *(float *)(effect + 0x60) = ((unsigned char)(fn_8019D630() % 4u) + 6);
        if (fn_8019D630() & 1)
            *(float *)(effect + 0x60) = -*(float *)(effect + 0x60);
        *(float *)(effect + 0x58) = -(unsigned char)(fn_8019D630() % 4u) - 6;
        *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 12u) - 3) * 360.0f * 0.000244140625f;
        *(float *)(effect + 0x84) = ((unsigned char)(fn_8019D630() % 4u) - 2) * 360.0f * 0.000244140625f;
        *(float *)(effect + 0x98) = 1.8f;
    }
    *(unsigned int *)(a + 0x7a8) = 0x80000000U;
    position = *(struct Vec *)(*(unsigned char **)(a + 0x250) + 0x60);
    position.x = 0.0f;
    fn_800F947C(0, &position, a[0x831]);
}

void fn_8008FFFC(void* actor)
{
}

void fn_80090000(void *actor, int index)
{
    extern void *fn_8019D610(void *, int);
    extern unsigned char *lbl_803381B0;
    struct OffsetTable { signed char values[18]; };
    extern struct OffsetTable lbl_801FDF70;
    unsigned char *a = actor;
    unsigned char *node = fn_8019D610(*(void **)(a + 0x84), index);
    struct OffsetTable offsets = lbl_801FDF70;

    *(unsigned int *)(a + 0x8c) &= ~0x8000U;
    if (!(*(unsigned int *)(a + 0x8c) & 0x400000U))
        *(float *)(node + 0x68) += offsets.values[*(unsigned short *)(lbl_803381B0 + 0x52430)];
    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 1) {
        *(unsigned int *)(a + 0x8c) |= 0x8000U;
        *(float *)(node + 0x68) = 0.0f;
    }
}

void fn_800900E8(void *actor)
{
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800C513C(int, int, void *);

    void *matrix = fn_8019D610(*(void **)((unsigned char *)actor + 0x84), 0);
    float position[3];
    void *effect;

    position[0] = *(float *)((unsigned char *)matrix + 0x60) - 80.0f;
    position[1] = *(float *)((unsigned char *)matrix + 0x64) + 200.0f;
    position[2] = *(float *)((unsigned char *)matrix + 0x68);
    fn_801C8A50((float *)matrix, position, position);
    effect = fn_800C513C(0x12a, 1, position);
    if (effect) {
        *(unsigned int *)((unsigned char *)effect + 0xd0) |= 0x2000;
        *(float *)((unsigned char *)effect + 0x9c) = 0.1f;
    }
}

void fn_80090180(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021C0E4[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_8019C5C0(void *);
    unsigned char *a = actor;

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        a[0x15b] = 0;
    if (a[0x15b] == 0)
        lbl_8021C0E4[a[0x90]](actor);
    else if (a[0x15b] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(a + 0x7a8) < 0)
        fn_8019C5C0(actor);
}

void fn_80090218(void *actor)
{
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    if (*(short *)((unsigned char *)actor + 0x6ea) != 0)
        fn_800A270C(actor, 100);
    if (*(short *)((unsigned char *)actor + 0xfac) < 0)
        fn_800FE8C0(actor, 3, 0);
}

void fn_80090270(void *actor)
{
    struct Vec { float x, y, z; };
    struct Pair { struct Vec v[2]; };
    extern const struct Pair lbl_801FDFA0;
    extern const struct Vec lbl_801FDFB8;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    unsigned char kinds[2] = {156, 157};
    struct Pair offsets __attribute__((aligned(8))) = lbl_801FDFA0;
    struct Vec scale = lbl_801FDFB8;
    short timers[2] = {0, 0};
    unsigned char *a = actor;
    unsigned char *child;

    timers[0] = 2;
    timers[1] = 3;
    child = fn_8009F3C4(-1, 0x6b707, kinds[a[0x95] & 1], a[0x95],
        0.0f, *(int *)(a + 0x2d0),
        *(float *)(a + 0x60) + 10.0f,
        *(float *)(a + 0x64) + 210.0f,
        *(float *)(a + 0x68) - 10.0f, 0x202, 255, 0);
    if (child) {
        *(struct Vec *)(child + 0x7ac) = offsets.v[a[0x95] & 1];
        *(struct Vec *)(child + 0x7b8) = scale;
        *(short *)(child + 0x9c) = timers[a[0x95] & 1];
        *(short *)(child + 0x9e) = -1;
        *(unsigned int *)(child + 0xa14) |= 0xe0000000U;
        *(unsigned int *)(child + 0x7a8) |= 0x20;
        *(unsigned int *)(child + 0x8c) |= 0x700;
        *(float *)(child + 0x9d8) = -30.0f;
        *(float *)(child + 0xa4) = 0.4f;
        *(short *)(child + 0x9c) = timers[a[0x95] & 1];
        *(short *)(a + 0xfac) = 500;
        *(unsigned int *)(a + 0x8c) &= ~0x700U;
        *(void **)(a + 0x1060) = child;
        ++a[0x90];
    }
}

void fn_80090458(void* actor)
{
    extern void* fn_800DD9A0(void*, void*);
    extern unsigned char lbl_8021C074[];
    extern unsigned char lbl_8021C0AC[];

    fn_800DD9A0(actor, lbl_8021C074);
    fn_800DD9A0(actor, lbl_8021C0AC);
}

void fn_8009049C(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800904C4(void *actor)
{
    struct Vec { float x, y, z; };
    struct Pair { struct Vec v[2]; };
    struct Scales { float v[2]; };
    extern const struct Pair lbl_801FDFD8[];
    extern const struct Scales lbl_801FDFF0[];
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800C513C(int, int, void *);
    extern int fn_8019D630(void);
    extern float fn_8019D6A4(void);
    extern float fn_8019D704(void);
    extern int fn_80129D10(int, int);
    extern const unsigned int lbl_801FE000[];
    struct ActorSlots { unsigned char pad[0xfb8]; void *slots[6]; };
    struct Vec position;
    struct Pair offsets = lbl_801FDFD8[0];
    struct Scales scales = lbl_801FDFF0[0];
    unsigned char *a = actor;
    unsigned char *node = fn_8019D610(*(void **)(a + 0x84), 0);
    unsigned char *effect;
    short i;

    for (i = 0; i < 2; ++i) {
        if (((struct ActorSlots *)a)->slots[i] == 0) {
            position.x = *(float *)(node + 0x60) + offsets.v[i].x;
            position.y = *(float *)(node + 0x64) + offsets.v[i].y;
            position.z = *(float *)(node + 0x68) + offsets.v[i].z;
            fn_801C8A50((float *)node, (float *)&position, (float *)&position);
            effect = fn_800C513C(i + 0x2e9, 2, &position);
            if (effect) {
                *(float *)(effect + 0x98) = scales.v[i];
                *(float *)(effect + 0x78) -= 1.5707964f;
                *(float *)(effect + 0xc4) = 0.94f;
                *(float *)(effect + 0x70) = -1.0f;
                *(unsigned int *)(effect + 0xd0) |= 0x80;
                *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 6u) - 3) * 360.0f * 0.000244140625f;
                *(float *)(effect + 0x84) = ((fn_8019D630() & 3) - 2) * 360.0f * 0.000244140625f;
                *(float *)(effect + 0x5c) = (fn_8019D6A4() + 1.0f) * 10.0f;
                *(float *)(effect + 0x60) = fn_8019D704() * 10.0f;
                *(float *)(effect + 0x58) = fn_8019D704() * 10.0f;
            }
        }
    }
    for (i = 0; i < 6; ++i) {
        if (((struct ActorSlots *)a)->slots[i] == 0) {
            position.x = *(float *)(node + 0x60);
            position.y = *(float *)(node + 0x64) + fn_8019D704() * 50.0f + 100.0f;
            position.z = *(float *)(node + 0x68) + fn_8019D704() * 20.0f;
            fn_801C8A50((float *)node, (float *)&position, (float *)&position);
            effect = fn_800C513C((fn_8019D630() & 1) + 0x2eb, 2, &position);
            if (effect) {
                *(float *)(effect + 0x98) = fn_8019D6A4() * 0.5f + 1.0f;
                *(float *)(effect + 0x78) -= 1.5707964f;
                *(float *)(effect + 0xc4) = 0.94f;
                /* Copy the original -1.0f word without a float temporary. */
                *(unsigned int *)(effect + 0x70) = lbl_801FE000[0];
                *(unsigned int *)(effect + 0xd0) |= 0x80;
                *(float *)(effect + 0x88) = ((unsigned char)(fn_8019D630() % 6u) - 3) * 360.0f * 0.000244140625f;
                *(float *)(effect + 0x84) = ((fn_8019D630() & 3) - 2) * 360.0f * 0.000244140625f;
                *(float *)(effect + 0x5c) = (fn_8019D6A4() + 1.0f) * 10.0f;
                *(float *)(effect + 0x60) = fn_8019D704() * 10.0f;
                *(float *)(effect + 0x58) = fn_8019D704() * 10.0f;
            }
        }
    }
    fn_80129D10(1, 0x22);
    *(unsigned int *)(a + 0x7a8) |= 0x80000000u;
    *(unsigned int *)(*(unsigned char **)(a + 0x1060) + 0xa14) &= ~0x80000000u;
    *(unsigned int *)(*(unsigned char **)(a + 0x1060) + 0x7a8) &= ~0x20u;
}

void fn_80090934(void* actor) {
}
