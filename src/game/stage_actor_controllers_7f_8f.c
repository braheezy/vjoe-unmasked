#include "include_asm.h"

void fn_80093534(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338148;
    extern void (*lbl_8021C2D0[])(void *);
    extern unsigned char lbl_8021C260[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void fn_800A3E60(void *, void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *context = lbl_803381B0;
    unsigned char *a = actor;
    unsigned short suspended = *(unsigned short *)(context + 0x52430);

    lbl_80338148 = *(float *)(context + 0x52484);
    if (suspended == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0)
        lbl_8021C2D0[a[0x90]](actor);
    else if (a[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(a + 0x7A8) < 0)
        fn_800A402C(actor);
    else {
        fn_800A3E60(actor, lbl_8021C260, 1);
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_800935FC(void *actor)
{
    extern void fn_800A270C(void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *part = a + 0x5E8;

    if (a[0x90] == 3)
        return;
    if (*(short *)(part + 0x102) == 0)
        return;
    if (a[0x90] == 2) {
        fn_800A270C(actor, 100);
        fn_80129E1C(actor, 4, 0);
    } else {
        fn_80129E1C(actor, 5, 0);
    }
    if (*(short *)(a + 0xFAC) <= 0)
        fn_800FE8C0(actor, 3, 0);
}

void fn_80093690(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void fn_800DDA94(void *, void *, int);
    extern unsigned char lbl_8021C298[];
    unsigned char *a = actor;

    fn_800A3E34(actor, 1000, 8, 1, 100, 0);
    *(unsigned int *)(a + 0x8C) &= ~0x700U;
    *(unsigned int *)(a + 0x8C) &= ~0x3000U;
    *(unsigned int *)(a + 0x8C) |= 0x18000U;
    fn_800DDA94(actor, lbl_8021C298, 1);
    *(unsigned int *)(a + 0x178) |= 0x200U;
    a[0x90]++;
}

void fn_80093714(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338148;
    extern const float lbl_801FE208[], lbl_801FE20C[], lbl_801FE210[], lbl_801FE214[];
    extern const float lbl_801FE218[], lbl_801FE21C[], lbl_801FE220[];
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E9510(void *, void *);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *target = lbl_802C6280;
    unsigned char *p;
    float angle, distance;
    int found;

    if (a[0x95] != 1) {
        *(float *)(a + 0x70) += fn_800E9358(a + 0x60, target + 0x60,
            *(float *)(a + 0x70), lbl_80338148 * lbl_801FE208[0]);
        while (*(float *)(a + 0x70) >= lbl_801FE20C[0])
            *(float *)(a + 0x70) -= lbl_801FE210[0];
        while (*(float *)(a + 0x70) <= lbl_801FE214[0])
            *(float *)(a + 0x70) += lbl_801FE210[0];
    }
    angle = fn_800E9510(actor, target);
    distance = func_801B5900(fn_800E90EC(a + 0x60, target + 0x60));
    found = 0;
    for (p = *(unsigned char **)(lbl_803381B0 + 4);
         p < *(unsigned char **)(lbl_803381B0 + 4) + *(int *)(lbl_803381B0 + 0x38) * 0x1270;
         p += 0x1270) {
        if ((*(unsigned int *)(p + 0x8C) & 3) == 3 && p[0x94] == 0x7E &&
            *(void **)(p + 0x1060) == actor) {
            found = 1;
            break;
        }
    }
    if (a[0x95] == 1) {
        found = 0;
        distance = lbl_801FE218[0];
    }
    if (!found && distance < lbl_801FE21C[0] &&
        angle > lbl_801FE220[0] && angle < lbl_801FE208[0])
        fn_800FE8C0(actor, 1, 1);
}

void fn_800938E0(void *actor)
{
    extern int fn_8019D630(void);
    extern float lbl_80338148;
    extern int fn_80129E1C(void *, int, int);
    extern void fn_80093A64(void *);
    extern void fn_800FE8C0(void *, int, int);
    struct Actor938E0 {
        unsigned char pad0[0x74];
        float angle;
        unsigned char pad78[0x92 - 0x78];
        unsigned char state;
        unsigned char pad93[2];
        unsigned char variant;
        unsigned char pad96[0xA4 - 0x96];
        float timer;
    };
    struct Actor938E0 *a = actor;
    signed char random;
    float delay;

    switch (a->state) {
    case 0:
        a->timer = 0.0f;
        a->state++;
        break;
    case 1:
        random = fn_8019D630();
        random %= 3;
        a->angle = (float)random * 3.1415927f / 180.0f;
        a->timer += lbl_80338148;
        if (a->timer >= 30.0f) {
            fn_80129E1C(actor, 0, 0);
            fn_80093A64(actor);
            a->angle = 0.0f;
            a->timer = 0.0f;
            a->state++;
        }
        break;
    case 2:
        a->timer += lbl_80338148;
        delay = a->variant == 1 ? 180.0f : 60.0f;
        if (a->timer >= delay)
            fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_80093A64(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_80005378(int, int, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern void fn_800F89C4(float *, void *);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    struct Rotation93A64 { unsigned int x, y, z; };
    float offset[3];
    float matrix[12];
    struct Rotation93A64 rotation;
    unsigned char *a = actor;
    unsigned char *target = lbl_802C6280;
    unsigned char *spawned;
    void *effect;
    float distance;
    int kind;

    fn_80005378(2, 20, 5.0f);
    offset[0] = 0.0f;
    offset[1] = 160.0f;
    offset[2] = 80.0f;
    fn_801C8A50(actor, offset, offset);
    effect = fn_800C513C(0x128, 0, offset);
    if (effect != 0)
        fn_800C52FC(effect, 0x8000, 0xF0, 8, 0.96f, 2, 2.0f, 0.06f, 0.0f);
    offset[0] = 0.0f;
    offset[1] = 140.0f;
    offset[2] = 80.0f;
    rotation = *(struct Rotation93A64 *)(a + 0x6C);
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, offset, offset);
    fn_801C8C60(offset, (float *)(a + 0x60), offset);
    kind = a[0x95] == 0 ? 0x7E : 0x8D;
    spawned = fn_8009F3C4(-1, 0x6B747, kind, 0, *(float *)(a + 0x70), 255,
        offset[0], offset[1], offset[2], 0x202, 255, a[0x794]);
    if (spawned != 0) {
        fn_800FE8D8(spawned, 1, 1, 1, 0);
        *(void **)(spawned + 0x1060) = actor;
        *(float *)(spawned + 0x2D4) = -32000.0f;
        distance = func_801B5900(fn_800E90A4((float *)(a + 0x60), (float *)(target + 0x60))) / 500.0f;
        if (distance > 1.0f)
            distance = 1.0f;
        if (distance < 0.2f)
            distance = 0.2f;
        *(float *)(spawned + 0x7EC) = distance * 12.0f;
        *(float *)(spawned + 0x7F0) = distance * 10.0f;
        *(unsigned int *)(spawned + 0x7E8) = 0x80000100U;
        if (*(float *)(spawned + 0x70) <= 1.5707964f)
            *(unsigned int *)(spawned + 0x7E8) = 0x82000100U;
        else
            *(unsigned int *)(spawned + 0x7E8) = 0x81000100U;
    }
}

void fn_80093CB0(void *actor)
{
    extern void (*lbl_8021C2EC[])(void *);
    lbl_8021C2EC[((unsigned char *)actor)[0x91]](actor);
}

void fn_80093CE8(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_800FA450(void *, int);
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    fn_800FA450(lbl_802C6280, 1);
    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_80093D44(void *actor)
{
    struct Position93D44 { float x, y, z; } position;
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A3FB8(void *, int);
    unsigned char *a = actor;
    void *effect;

    if (a[0x91] == 0) {
        position = *(struct Position93D44 *)(a + 0x19C);
        position.x += 0.0f;
        position.y += 0.0f;
        position.z += 0.0f;
        effect = fn_800C513C(0x126, 0, &position);
        if (effect)
            fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 2, 10.0f, 0.0f, 0.0f);
        fn_80129E1C(actor, 2, 0);
        fn_800A3FB8(actor, 2);
        *(float *)(a + 0xA4) = 0.0f;
        a[0x91]++;
    }
}

void fn_80093E40(void *actor) {
}

void fn_80093E44(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FE288[], lbl_801FE28C[], lbl_801FE290[];
    extern const float lbl_801FE294[], lbl_801FE298[], lbl_801FE29C[];
    extern void (*lbl_8021C3D4[])(void *);
    extern unsigned char lbl_8021C2F4[];
    extern void fn_8019C5C0(void *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800A28EC(void *, int);
    extern void *fn_800DD9A0(void *, void *);
    struct Actor93E44 {
        unsigned char pad0[0x60];
        float x, y;
        unsigned char pad68[0x70 - 0x68];
        float angle;
        unsigned char pad74[0x90 - 0x74];
        unsigned char state, substate;
        unsigned char pad92[0x9C - 0x92];
        short counter;
        unsigned char pad9e[0x100 - 0x9E];
        float scale;
        unsigned char pad104[0x15B - 0x104];
        unsigned char suspended;
        unsigned char pad15c[0x260 - 0x15C];
        float ground_y;
        unsigned char pad264[0x2D4 - 0x264];
        float floor_y;
        unsigned char pad2d8[0x2E0 - 0x2D8];
        float ceiling_y;
        unsigned char pad2e4[0x7A8 - 0x2E4];
        int flags;
        unsigned char pad7ac[0x7E7 - 0x7AC];
        unsigned char motion_state;
        int motion_timer;
        float vy, speed;
        unsigned char pad7f4[0xA14 - 0x7F4];
        int status;
    };
    struct Actor93E44 *a = actor;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);

    if (*(unsigned int *)(context + 0xA70) & 0x08000000U) {
        int zero = 0;
        a->motion_timer = zero;
        a->vy = lbl_801FE288[0];
        a->motion_state = zero;
    }
    if (a->flags < 0) {
        fn_8019C5C0(actor);
        return;
    }
    a->scale = *(float *)(lbl_803381B0 + 0x52478);
    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        a->suspended = 0;
    if (a->suspended == 0) {
        if (a->y > a->ceiling_y)
            a->y = a->ceiling_y;
        a->vy -= step * lbl_801FE28C[0];
        if (a->vy < lbl_801FE290[0])
            a->vy = lbl_801FE290[0];
        a->y += a->vy * step;
        if (a->y <= a->floor_y + lbl_801FE294[0]) {
            a->vy /= lbl_801FE298[0];
            a->ground_y = a->floor_y + lbl_801FE294[0];
            a->y = a->floor_y + lbl_801FE294[0];
            a->motion_timer = 0;
            a->motion_state = 0;
            if (a->vy < lbl_801FE28C[0])
                a->vy = lbl_801FE288[0];
            a->speed *= lbl_801FE29C[0];
            if (a->speed < lbl_801FE288[0])
                a->speed = lbl_801FE288[0];
        } else {
            fn_800FE808(actor, a->speed * step, a->angle);
        }
        if (a->status < 0)
            return;
        lbl_8021C3D4[a->state](actor);
    } else if (a->suspended == 2) {
        fn_800A28EC(actor, 0);
    }
    if (a->substate != 1 && (a->flags & 1))
        a->x = lbl_801FE288[0];
    if (a->status >= 0 && a->counter == 0)
        fn_800DD9A0(actor, lbl_8021C2F4);
}

void fn_80094050(void *actor)
{
    struct Position94050 { unsigned int x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    unsigned char *a = actor;
    unsigned char *part = a + 0x5E8;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *linked;
    unsigned char *target = lbl_802C6280;

    if (*(short *)(part + 0x102) != 0) {
        linked = *(unsigned char **)(part + 0xC0);
        if (*(void **)(linked + 0x28) != target)
            fn_800FE8C0(actor, 1, 0);
        *(struct Position94050 *)(a + 0x7AC) =
            *(struct Position94050 *)(*(unsigned char **)(linked + 0x28) + 0x60);
        if (*(float *)(a + 0x64) != *(float *)(a + 0x2D4) + 50.0f)
            fn_800FE8C0(actor, 2, 2);
        if (*(float *)(a + 0x68) < *(float *)(a + 0x7B4))
            *(float *)(a + 0x7F0) = -10.0f;
        else
            *(float *)(a + 0x7F0) = 10.0f;
        fn_800FE808(actor, *(float *)(a + 0x7F0) * step, *(float *)(a + 0x70));
        *(float *)(a + 0x7F0) = 0.0f;
    }
}

void fn_80094158(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_8021C32C[];
    extern unsigned char lbl_8021C364[];
    unsigned char *a = actor;

    *(unsigned int *)(a + 0x7A8) = 1;
    *(float *)(a + 0x2E8) = 1000.0f;
    *(unsigned int *)(a + 0x8C) |= 0x6B707;
    *(unsigned int *)(a + 0x8C) &= ~0x700U;
    *(unsigned int *)(a + 0x8C) |= 0x10100000;
    a[0x830] = 0;
    fn_800DD9A0(actor, lbl_8021C32C);
    fn_800DD9A0(actor, lbl_8021C364);
    a[0x90] = 1;
    *(short *)(a + 0xFAC) = 400;
}

void fn_800941DC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800943C4(void *);
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x91]) {
    case 0:
        break;
    case 1:
        fn_800943C4(actor);
        break;
    }
    if (*(float *)(a + 0x7EC) != 0.0f)
        *(float *)(a + 0x7EC) += step * 1.4f;
}

void fn_80094254(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *target = lbl_802C6280;
    float delta;

    *(short *)(a + 0xFAC) = 800;
    switch (a[0x91]) {
    case 1:
        *(float *)(a + 0x7EC) = 12.0f;
        fn_800FE8C0(actor, 1, 0);
        break;
    case 2:
        if (*(float *)(a + 0x68) < *(float *)(a + 0x7B4))
            *(float *)(a + 0x7F0) = -4.0f;
        else
            *(float *)(a + 0x7F0) = 4.0f;
        *(float *)(a + 0x7EC) = 5.0f;
        fn_800FE8C0(actor, 1, 0);
    default:
        if (*(float *)(a + 0x68) < *(float *)(a + 0x7B4))
            *(float *)(a + 0x7F0) = -3.0f;
        else
            *(float *)(a + 0x7F0) = 3.0f;
        *(float *)(a + 0x7EC) = 10.0f;
        fn_800FE8C0(actor, 1, 0);
        break;
    }
    if (*(void **)(a + 0x304) == *(void **)(target + 0x30C)) {
        delta = *(float *)(target + 0x64) - *(float *)(target + 0x2D4);
        if ((delta < 0.0f ? -delta : delta) < 15.0f) {
            *(float *)(a + 0x7F0) = 0.0f;
            *(float *)(a + 0x7EC) = 0.0f;
        }
    }
    a[0x830] = 0;
}

void fn_800943B8(void *actor)
{
    ((unsigned char *)actor)[0x90] = 1;
}

void fn_800943C4(void *actor)
{
    struct Position943C4 { unsigned int x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x92]) {
    case 0:
        *(struct Position943C4 *)(a + 0x7AC) = *(struct Position943C4 *)(a + 0x60);
        *(float *)(a + 0x7AC) /= *(float *)(a + 0xA8);
        *(float *)(a + 0x7EC) = *(float *)(a + 0xA8) * 0.4f * 0.5f;
        *(unsigned int *)(a + 0x7A8) |= 1;
        a[0x92]++;
        break;
    case 1:
        *(float *)(a + 0x60) -= *(float *)(a + 0x7AC) * step;
        *(float *)(a + 0xA8) -= step;
        if (*(float *)(a + 0xA8) < 0.0f)
            a[0x92]++;
        break;
    case 2:
        *(unsigned int *)(a + 0x7A8) &= ~1U;
        fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_800944DC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_8033814C;
    extern void (*lbl_8021C454[])(void *);
    extern unsigned char lbl_8021C3E4[];
    extern void fn_800A28EC(void *, int);
    extern void fn_80094784(void *);
    extern void fn_8019CAC0(void *);
    extern void fn_800A402C(void *);
    extern void fn_800A3E60(void *, void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *context = lbl_803381B0;
    unsigned char *a = actor;
    unsigned short active = *(unsigned short *)(context + 0x52430);

    lbl_8033814C = *(float *)(context + 0x52484);
    if (active == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0)
        lbl_8021C454[a[0x90]](actor);
    else if (a[0x15B] == 2)
        fn_800A28EC(actor, 0);
    fn_80094784(actor);
    if (*(int *)(a + 0x7A8) < 0) {
        if (*(void **)(a + 0xFE0) != 0)
            fn_8019CAC0(*(void **)(a + 0xFE0));
        fn_800A402C(actor);
    } else {
        fn_800A3E60(actor, lbl_8021C3E4, 1);
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_800945BC(void* actor) {
}

void fn_800945C0(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void fn_800DDA94(void *, void *, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern unsigned char lbl_8021C41C[];
    unsigned char *a = actor;
    unsigned char *effect;

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    *(unsigned int *)(a + 0x8C) &= ~0x700U;
    *(unsigned int *)(a + 0x8C) &= ~0x3000U;
    *(unsigned int *)(a + 0x8C) |= 0x18000U;
    fn_800DDA94(actor, lbl_8021C41C, 1);
    effect = fn_800C503C(0x125, 0, *(void **)(a + 0x84), 0);
    if (effect != 0) {
        *(void **)(a + 0xFE0) = effect;
        fn_800C52FC(effect, 0, 0xC0, 0x10, 1.0f, 0, 1.0f, 0.0f, 0.0f);
        *(float *)(effect + 0x40) = -10.0f;
        *(float *)(effect + 0x44) = 120.0f;
    }
    *(float *)(a + 0xAC) = 360.0f;
    *(short *)(a + 0xA2) = 0;
    a[0x90]++;
}

void fn_800946B4(void *actor)
{
}

void fn_800946B8(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129D10(int, int);
    extern void fn_80094978(void *, unsigned short);
    unsigned char *a = actor;
    void *linked;

    a[0x830] = 0;
    linked = *(void **)(a + 0xFE0);
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
    if ((*(unsigned int *)(a + 0x7A8) & 0x200) &&
        *(short *)(a + 0xA2) <= 3) {
        ++*(short *)(a + 0xA2);
        *(float *)(a + 0xB0) = 0.0f;
        fn_80129D10(1, 4);
        if (*(short *)(a + 0xA2) <= 0)
            *(short *)(a + 0xA2) = 0;
        if (*(short *)(a + 0xA2) > 2)
            *(short *)(a + 0xA2) = 3;
        if (linked != 0)
            fn_80094978(actor, *(unsigned short *)(a + 0xA2));
    }
}

void fn_8009477C(void *actor)
{
}

void fn_80094780(void *actor) {
}

void fn_80094784(void *actor)
{
    struct Table94784 { float values[4]; };
    extern const struct Table94784 lbl_801FE304, lbl_801FE314, lbl_801FE324;
    extern const float lbl_801FE334[], lbl_801FE338[];
    extern unsigned char *lbl_803381B0;
    extern float lbl_8033814C;
    extern void fn_80094978(void *, unsigned short);
    struct Table94784 x = lbl_801FE304;
    struct Table94784 y = lbl_801FE314;
    struct Table94784 z = lbl_801FE324;
    unsigned char *a = actor;
    unsigned char *effect = *(unsigned char **)(a + 0xFE0);

    if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000U)) {
        *(float *)(a + 0xB0) += lbl_8033814C;
        if (*(float *)(a + 0xB0) > *(float *)(a + 0xAC)) {
            if (*(short *)(a + 0xA2) > 0) {
                --*(short *)(a + 0xA2);
                *(float *)(a + 0xB0) = lbl_801FE334[0];
                if (effect)
                    fn_80094978(actor, *(unsigned short *)(a + 0xA2));
            }
        }
    }
    if (*(short *)(a + 0xA2) <= 0) {
        *(short *)(a + 0xA2) = 0;
        *(unsigned int *)(a + 0xA14) &= ~0x10000000U;
    }
    if (*(short *)(a + 0xA2) > 2) {
        *(short *)(a + 0xA2) = 3;
        *(unsigned int *)(a + 0xA14) |= 0x10000000U;
    }
    if (effect) {
        *(float *)(effect + 0x90) += (x.values[*(short *)(a + 0xA2)] - *(float *)(effect + 0x90)) / lbl_801FE338[0];
        *(float *)(effect + 0x94) += (y.values[*(short *)(a + 0xA2)] - *(float *)(effect + 0x94)) / lbl_801FE338[0];
        *(float *)(effect + 0x44) += (z.values[*(short *)(a + 0xA2)] - *(float *)(effect + 0x44)) / lbl_801FE338[0];
        if (*(short *)(a + 0xA2) == 0)
            *(unsigned int *)(effect + 0xD0) |= 0x1000;
        else
            *(unsigned int *)(effect + 0xD0) &= ~0x1000U;
    }
}

void fn_80094978(void *actor, unsigned short index)
{
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    struct ScaleTable { float values[4]; };
    extern const struct ScaleTable lbl_801FE33C;
    struct Position { float x, y, z; } position;
    struct ScaleTable scales = lbl_801FE33C;
    void *effect;

    position.x = 0.0f;
    position.y = 90.0f;
    position.z = 0.0f;
    fn_801C8A50(*(float **)((unsigned char *)actor + 0x84), (float *)&position, (float *)&position);
    effect = fn_800C513C(0x126, 0, &position);
    if (effect)
        fn_800C52FC(effect, 0x8000, 0x80, 0x10, 1.0f, 0, scales.values[index], 0.06f, 0.0f);
}

void fn_80094A4C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021C470[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A39E0(unsigned char *);
    extern void fn_801A8DA8(void *);
    extern void fn_8019C5C0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0)
        lbl_8021C470[a[0x90]](actor);
    else if (a[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(a + 0x7A8) < 0) {
        fn_8019C5C0(*(void **)(a + 0x1060));
        fn_8019C5C0(*(void **)(a + 0x1064));
        fn_8019C5C0(*(void **)(a + 0x1068));
        fn_8019C5C0(*(void **)(a + 0x106C));
        fn_800A39E0(a);
        fn_801A8DA8(actor);
        fn_8019C5C0(actor);
    } else {
        fn_800DD4C4(actor);
    }
}

void fn_80094B20(void *actor) {
}

void fn_80094B24(void *actor)
{
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *a = actor;
    unsigned char *child;

    *(short *)(a + 0xFAC) = 1000;
    *(short *)(a + 0x2CA) = 2;
    *(unsigned int *)(a + 0x8C) |= 0x10100000;
    switch (a[0x95]) {
    case 0:
        child = fn_800F47C8(-1, 7, 0xB7, 0, 0.0f, 255,
            0.0f, 0.0f, 0.0f, 0x202, 0);
        *(void **)(a + 0x1060) = child;
        if (child) {
            fn_800EA618(child + 0x250, actor, 4);
            *(unsigned int *)(child + 0x178) |= 0x80000;
        }
        child = fn_800F47C8(-1, 7, 0xBB, 0, 0.0f, 255,
            0.0f, 0.0f, 0.0f, 0x202, 0);
        *(void **)(a + 0x1064) = child;
        if (child) {
            fn_800EA618(child + 0x250, actor, 4);
            *(unsigned int *)(child + 0x178) |= 0x80000;
            child[0x277] = 0x80;
            *(unsigned int *)(child + 0x8C) |= 0x10;
        }
        break;
    case 1:
        break;
    case 2:
        child = fn_800F47C8(-1, 7, 0xED, 0, 0.0f, 255,
            0.0f, 0.0f, 0.0f, 0x202, 0);
        *(void **)(a + 0x1068) = child;
        if (child) {
            fn_800EA618(child + 0x250, actor, 4);
            *(unsigned int *)(child + 0x178) |= 0x80000;
            if (a[0x94] == 0xE7) {
                *(float *)(child + 0x60) = 0.0f;
                *(float *)(child + 0x64) = 0.27f;
                *(float *)(child + 0x68) = -0.16f;
            }
        }
        break;
    }
    a[0x90]++;
}

extern int fn_800E36CC(unsigned char *entity);

void fn_80094CFC(unsigned char *entity)
{
    fn_800E36CC(entity);
}

void fn_80094D1C(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    ((unsigned char *)actor)[0x830] = 0;
    fn_800FE8C0(actor, 1, 0);
}

void fn_80094D4C(void *actor)
{
    extern void fn_80094D1C(void *actor);
    fn_80094D1C(actor);
}

void fn_80094D6C(void *actor)
{
}

extern int fn_800E36CC(unsigned char *entity);

void fn_80094D70(unsigned char *entity)
{
    fn_800E36CC(entity);
}

void fn_80094D90(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021C48C[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A39E0(unsigned char *);
    extern void fn_801A8DA8(void *);
    extern void fn_8019C5C0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0)
        lbl_8021C48C[a[0x90]](actor);
    else if (a[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(a + 0x7A8) < 0) {
        fn_800A39E0(a);
        fn_801A8DA8(actor);
        fn_8019C5C0(actor);
    } else {
        fn_800DD4C4(actor);
    }
}

void fn_80094E44(void *actor)
{
}

struct Stage94E48Actor {
    unsigned char pad0[0x90];
    unsigned char state;
    unsigned char pad91[0x168 - 0x91];
    unsigned int animation;
    unsigned char pad16c[0x2CA - 0x16C];
    short field2ca;
    unsigned char pad2cc[0xFAC - 0x2CC];
    short fieldfac;
};

void fn_80094E48(void *actor_arg)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);

    struct Stage94E48Actor *actor = actor_arg;

    actor->fieldfac = 1000;
    actor->field2ca = 2;
    actor->animation =
        *(unsigned int *)(*(unsigned char **)(lbl_803381B0 + 0x5AC) + 0xC);
    fn_800E348C((unsigned char *)actor, 0x5B, 0, 1, 0);
    actor->state++;
}

extern int fn_800E36CC(unsigned char *entity);

void fn_80094EB0(unsigned char *actor)
{
    fn_800E36CC(actor);
}

void fn_80094ED0(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    ((unsigned char *)actor)[0x830] = 0;
    fn_800FE8C0(actor, 1, 0);
}

void fn_80094F00(void *actor)
{
    extern void fn_80094ED0(void *actor);
    fn_80094ED0(actor);
}

void fn_80094F20(void *actor)
{
}

void fn_80094F24(unsigned char *entity)
{
    fn_800E36CC(entity);
}

void fn_80094F44(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338150;
    extern void (*lbl_8021C4E0[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_8019CBF4(void *);
    extern void fn_800A402C(void *);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    void **parts = *(void ***)(a + 0x78C);
    unsigned char *context = lbl_803381B0;
    unsigned short active = *(unsigned short *)(context + 0x52430);

    lbl_80338150 = *(float *)(context + 0x52484);
    if (active == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0)
        lbl_8021C4E0[a[0x90]](actor);
    else if (a[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(a + 0x7A8) < 0) {
        fn_8019CBF4(parts[0]);
        fn_8019CBF4(parts[1]);
        fn_800A402C(actor);
    } else {
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_8009500C(void *actor) {
}

void fn_80095010(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void fn_800DDA94(void *, void *, int);
    extern void *fn_8019CB30(void);
    extern unsigned char lbl_8021C4A8[];
    unsigned char *a = actor;
    void **parts = *(void ***)(a + 0x78C);

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    fn_800DDA94(actor, lbl_8021C4A8, 1);
    *(unsigned int *)(a + 0x8C) &= ~0x1000U;
    *(float *)(a + 0x9D8) = *(float *)(a + 0x9D4) = 0.0f;
    *(float *)(a + 0x9DC) = -1.0f;
    *(short *)(a + 0x9B4) = 0;
    parts[0] = fn_8019CB30();
    parts[1] = fn_8019CB30();
    a[0x90]++;
}

void fn_800950B4(void *actor)
{
    typedef struct PrimitiveVector { float x, y, z; } PrimitiveVector;
    typedef struct PrimitiveRecord {
        unsigned char pad00[0x10];
        unsigned int flags;
        int kind;
        PrimitiveVector vertices[4];
        unsigned int color0, color1, color2, color3, mode;
        int texture;
        short layer;
    } PrimitiveRecord;
    typedef struct Trail950B4 {
        PrimitiveRecord *first, *second;
        PrimitiveVector points[32];
    } Trail950B4;
    extern unsigned char lbl_802C6280[];
    extern float lbl_80338150;
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern double func_801B5398(double);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern int fn_8012A0C4(unsigned short, int);
    extern void fn_8012A78C(int *);
    extern void fn_8012A688(int *, int, void *, int, int);
    extern int fn_80126AC0(unsigned int, unsigned int);
    extern void fn_8012A7CC(int *, void *, int, int);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_800D31B8(const float *, int);
    extern PrimitiveRecord *fn_80009AB4(PrimitiveRecord *, const PrimitiveVector *, const PrimitiveVector *, unsigned int, unsigned int, unsigned int, short, int);
    extern PrimitiveRecord *fn_80009B30(PrimitiveRecord *, const PrimitiveVector *, const PrimitiveVector *, const PrimitiveVector *, const PrimitiveVector *, unsigned int, unsigned int, unsigned int, unsigned int, int, int);
    extern void fn_800DFE40(void *, float *, float *, unsigned int);
    struct Actor950B4 {
        unsigned char pad0[0x8C];
        unsigned int flags;
        unsigned char pad90[0x9D4 - 0x90];
        float phase, unused9d8, previous;
    };
    struct Actor950B4 *ph = actor;
    unsigned char *a = actor;
    unsigned char *target = lbl_802C6280;
    Trail950B4 *trail = *(Trail950B4 **)(a + 0x78C);
    PrimitiveVector start;
    PrimitiveVector end;
    PrimitiveVector midpoint;
    float matrix[12];
    PrimitiveVector offset;
    float opacity = 1.0f;
    unsigned int color;
    unsigned int alpha;
    unsigned char *effect;
    short i, layer;

    if (func_801B5900(fn_800E90A4((float *)(a + 0x19C),
            (float *)(target + 0x19C))) >= 1200.0f) {
        ph->flags &= ~4U;
        return;
    }
    color = 0xF00C1700U;
    ph->flags |= 4;
    ph->previous = ph->phase;
    ph->phase += lbl_80338150;
    if (ph->phase >= 360.0f)
        ph->phase -= 360.0f;
    start = *(PrimitiveVector *)(a + 0x19C);
    end.x = 0.0f;
    end.y = -1000.0f;
    end.z = 0.0f;
    fn_801C85D8(matrix, 'z', func_801B5398(ph->phase * 3.1415927f / 180.0f) * 0.4363323152065277);
    fn_801C8A50(matrix, (float *)&end, (float *)&end);
    fn_801C85D8(matrix, 'x', *(float *)(a + 0x6C));
    fn_801C8A50(matrix, (float *)&end, (float *)&end);
    fn_801C8C60((float *)(a + 0x19C), (float *)&end, (float *)&end);
    if ((ph->previous < 95.0f && ph->phase >= 95.0f) ||
        (ph->previous < 275.0f && ph->phase >= 275.0f) ||
        !fn_8012A0C4((unsigned short)(signed char)a[0x795], 0)) {
        fn_8012A78C((int *)(a + 0xB34));
        fn_8012A688((int *)(a + 0xB34), 0, actor, 0, 0);
    }
    fn_8012A7CC((int *)(a + 0xB34), a + 0x19C, 0,
        (short)fn_80126AC0((unsigned short)(signed char)a[0x795], 0));
    offset.x = 0.0f;
    offset.y = -20.0f;
    offset.z = 0.0f;
    fn_801C85D8(matrix, 'x', *(float *)(a + 0x6C));
    fn_801C8A50(matrix, (float *)&offset, (float *)&offset);
    fn_801C8C60((float *)&start, (float *)&offset, (float *)&start);
    fn_801C8C60((float *)&end, (float *)&offset, (float *)&end);
    ++*(short *)(a + 0x9B4);
    if ((*(short *)(a + 0x9B4) & 1) == (a[0x95] & 1)) {
        ph->flags |= 0x01000000U;
        *(int *)(a + 0xA48) = 12;
        *(PrimitiveVector *)(a + 0xA24) = start;
        *(PrimitiveVector *)(a + 0xA30) = end;
    } else {
        ph->flags &= ~0x01000000U;
    }
    end = *(PrimitiveVector *)(a + 0xA3C);
    switch (a[0x91]) {
    case 0:
        effect = fn_800C513C(0x22D, 0, &start);
        *(unsigned char **)(a + 0xFE0) = effect;
        if (effect) {
            *(unsigned int *)(effect + 0xD0) |= 0x1000;
            fn_800C52FC(effect, 0, 0xF0, 0x10, 1.0f, 0, 1.5f, 0.0f, 0.0f);
        }
        effect = fn_800C513C(0x296, 0, &end);
        *(unsigned char **)(a + 0xFE4) = effect;
        if (effect) {
            *(unsigned int *)(effect + 0xD0) |= 0x1000;
            fn_800C52FC(effect, 0, 0xF0, 0x10, 1.0f, 0, 2.0f, 0.0f, 0.0f);
        }
        *(short *)(a + 0x9C) = 0;
        ++a[0x91];
        return;
    case 1:
        if ((*(short *)(a + 0x9C))++ <= 2)
            return;
        for (i = 31; i > 0; --i)
            trail->points[i] = end;
        trail->points[0] = end;
        ++a[0x91];
        break;
    case 2:
        for (i = 31; i > 0; --i)
            trail->points[i] = trail->points[i - 1];
        trail->points[0] = end;
        break;
    }
    if (ph->phase < 90.0f) {
        opacity = (ph->phase - 0.0f) / 90.0f;
        opacity = 1.0f - opacity;
    }
    if (ph->phase >= 90.0f && ph->phase < 180.0f)
        opacity = (ph->phase - 90.0f) / 90.0f;
    if (ph->phase >= 180.0f && ph->phase < 270.0f) {
        opacity = (ph->phase - 180.0f) / 90.0f;
        opacity = 1.0f - opacity;
    }
    if (ph->phase >= 270.0f && ph->phase < 360.0f)
        opacity = (ph->phase - 270.0f) / 90.0f;
    alpha = opacity * 192.0f;
    if (alpha == 0)
        alpha = 1;
    midpoint.x = (start.x + end.x) * 0.5f;
    midpoint.y = (start.y + end.y) * 0.5f;
    midpoint.z = (start.z + end.z) * 0.5f;
    layer = fn_800D31B8((float *)&midpoint, 1) - 1;
    if (layer < 0)
        layer = 0;
    fn_80009AB4(trail->first, &start, &end, color | alpha, color | alpha, 3, -1, -1);
    *(int *)((unsigned char *)trail->first + 0x6C) = 1;
    fn_80009B30(trail->second, &start, &trail->points[0], &start, &trail->points[31],
        color | alpha, color | alpha, 0xF00C1700U, color, layer, -1);
    *(int *)((unsigned char *)trail->second + 0x6C) = 1;
    midpoint.x = (start.x + end.x) * 0.5f;
    midpoint.y = (start.y + end.y) * 0.5f;
    midpoint.z = (start.z + end.z) * 0.5f;
    layer = fn_800D31B8((float *)&midpoint, 1);
    effect = *(unsigned char **)(a + 0xFE0);
    if (effect) {
        *(unsigned int *)(effect + 0xD0) &= ~0x1000U;
        *(short *)(effect + 0x226) = layer;
        *(PrimitiveVector *)(effect + 0x40) = start;
        *(float *)(effect + 0xB4) = alpha;
    }
    effect = *(unsigned char **)(a + 0xFE4);
    if (effect) {
        *(unsigned int *)(effect + 0xD0) &= ~0x1000U;
        *(short *)(effect + 0x226) = layer;
        *(PrimitiveVector *)(effect + 0x40) = end;
        *(float *)(effect + 0xB4) = alpha;
    }
    if (opacity >= 0.5f)
        fn_800DFE40(actor, (float *)&start, (float *)&end, 0);
}

void fn_800958FC(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_80095944(void *actor)
{
}

void fn_80095948(void *actor) {
}

void fn_8009594C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021C4FC[])(void *);
    extern unsigned char lbl_8021C518[];
    extern const float lbl_801FE3D0[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    extern void fn_800A0A24(void *, int);
    unsigned char *context = lbl_803381B0;
    unsigned char *a = actor;

    *(float *)(a + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0) {
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000))
            lbl_8021C4FC[a[0x90]](actor);
        else
            a[0x830] = 0;
        if (*(unsigned int *)(a + 0x7A8) & 1)
            *(float *)(a + 0x60) = lbl_801FE3D0[0];
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(a + 0x7A8) & 0x10))
            fn_800DD9A0(actor, lbl_8021C518);
        fn_800DD4C4(actor);
        fn_800A0A24(actor, 0);
    }
}

void fn_80095A4C(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    if (*(short *)((unsigned char *)actor + 0x6EA) != 0) {
        fn_800FE8C0(actor, 3, 0);
    }
}

void fn_80095A80(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021C550[];
    unsigned char *a = actor;

    *(unsigned int *)(a + 0x8C) =
        (*(unsigned int *)(a + 0x8C) & 0xFFFF68FFU) | 0x20100010U;
    *(float *)(a + 0x2E8) = 10000.0f;
    fn_800DD9A0(actor, lbl_8021C550);
    *(short *)(a + 0xA0) = 0;
    *(short *)(a + 0xFAC) = 10;
    if (*(short *)(a + 0xA2) == 0) {
        *(float *)(a + 0x70) = *(unsigned short *)(a + 0x98);
        while (*(float *)(a + 0x70) >= 3.1415927410125732f)
            *(float *)(a + 0x70) -= 6.2831854820251465f;
        while (*(float *)(a + 0x70) <= -3.1415927410125732f)
            *(float *)(a + 0x70) += 6.2831854820251465f;
    } else {
        *(float *)(a + 0x70) = 0.0f;
    }
    if (a[0x95] == 0) {
        *(float *)(a + 0x78) = 0.5f;
        *(float *)(a + 0x7C) = 0.5f;
        *(float *)(a + 0x80) = 0.5f;
    }
    a[0x274] = 247;
    a[0x275] = 214;
    a[0x276] = 27;
    fn_800FE8C0(actor, 1, 0);
}

void fn_80095BE4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    a[0x796] = 0;
    a[0x830] = 0;
    *(unsigned int *)(a + 0x7A8) &= ~0x10U;
    if (*(short *)(a + 0xA0) == 0) {
        if (*(short *)(a + 0x9E) > 1) {
            *(short *)(a + 0xA0) = 1;
            *(unsigned int *)(a + 0x8C) &= ~0x2000U;
        }
        ++*(short *)(a + 0x9E);
    }
    *(float *)(a + 0x70) += step * 0.05235987901687622f;
    while (*(float *)(a + 0x70) >= 3.1415927410125732f)
        *(float *)(a + 0x70) -= 6.2831854820251465f;
    while (*(float *)(a + 0x70) <= (-3.1415927410125732f))
        *(float *)(a + 0x70) += 6.2831854820251465f;
}

void fn_80095CC4(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    *(unsigned int *)((unsigned char *)actor + 0x8C) |= 0x1000;
    fn_800FE8C0(actor, 1, 0);
}

void fn_80095CFC(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FE404[];
    extern void fn_800F947C(int, float *, unsigned char);
    extern void *fn_800C513C(int, int, float *);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern void fn_800A1198(void *);
    struct Effect95CFC {
        unsigned char pad0[0x44];
        float y, z;
        unsigned char pad4c[0x5C-0x4C];
        float vy, vz;
        unsigned char pad64[0x70-0x64];
        float angle;
        unsigned char pad74[0x88-0x74];
        float spin;
        unsigned char pad8c[0x98-0x8C];
        float scale;
        unsigned char pad9c[0xC4-0x9C];
        float fade;
        unsigned char padc8[0x248-0xC8];
        unsigned int flags;
        unsigned char kind;
    };
    unsigned char *a = actor;
    unsigned char *target = lbl_802C6280;
    struct Effect95CFC *effect;
    unsigned int direction = 1;
    unsigned int i;

    fn_800F947C(1, (float *)(a + 0x60), a[0x831]);
    if (*(float *)(a + 0x68) - 26.0f <= *(float *)(target + 0x68) &&
        *(float *)(target + 0x68) <= *(float *)(a + 0x68) + 26.0f) {
        if (*(float *)(target + 0x64) >= *(float *)(a + 0x64))
            direction = 0;
    } else {
        direction = 3;
        if (*(float *)(target + 0x68) >= *(float *)(a + 0x68))
            direction = 2;
    }
    for (i = 0; i < 4; ++i) {
        effect = fn_800C513C(i + 0xE6, 2, (float *)(a + 0x60));
        if (effect) {
            effect->flags |= 0x40000;
            effect->kind = a[0x794];
            effect->fade = 0.97f;
            effect->angle = (-1.3f);
            switch (direction) {
            case 0:
                effect->vy = (-10.0f) - (float)(i * (fn_8019D630() & 3));
                effect->vz = fn_8019D704() * (float)i;
                break;
            case 1:
                effect->vy = (float)(i * (fn_8019D630() & 3)) + 15.0f;
                effect->vz = fn_8019D704() * (float)i;
                break;
            case 2:
                effect->vy = (float)(i * (fn_8019D630() & 7)) + 8.0f;
                effect->vz = (-3.0f) - (float)(i * (fn_8019D630() & 3));
                break;
            case 3:
                effect->vy = (float)(i * (fn_8019D630() & 7)) + 8.0f;
                effect->vz = (float)(i * (fn_8019D630() & 3)) + 3.0f;
                break;
            }
            effect->vz *= 1.5f;
            effect->y += lbl_801FE404[2*i];
            effect->z += lbl_801FE404[2*i+1];
            effect->scale = *(float *)(a + 0x80) * 2.2f;
            effect->spin = (float)(i + 2) * 360.0f * 0.000244140625f;
        }
    }
    *(unsigned int *)(a + 0x7A8) |= 0x80000000U;
    fn_800A1198(actor);
}

void fn_80096068(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_80096090(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_800960A0(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800960C8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338154;
    extern void (*lbl_8021C6A8[])(void *);
    extern unsigned char lbl_8021C600[];
    extern void fn_800A28EC(void *, int);
    extern void fn_8019C7CC(void *);
    extern void fn_8012A78C(int *);
    extern void fn_800A402C(void *);
    extern void fn_800A3E60(void *, void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    extern void fn_800A0A24(void *, int);
    unsigned char *context = lbl_803381B0;
    unsigned char *a = actor;
    unsigned short active = *(unsigned short *)(context + 0x52430);

    lbl_80338154 = *(float *)(context + 0x52484);
    if (active == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0)
        lbl_8021C6A8[a[0x90]](actor);
    else if (a[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(a + 0x7A8) < 0) {
        fn_8019C7CC(*(void **)(a + 0x1060));
        fn_8019C7CC(*(void **)(a + 0x1064));
        fn_8019C7CC(*(void **)(a + 0x1068));
        fn_8012A78C((int *)(a + 0xB38));
        fn_800A402C(actor);
    } else {
        if ((*(unsigned int *)(a + 0x90) & 0xFFFF0000U) == 0x01010000U)
            fn_800A3E60(actor, lbl_8021C600, 2);
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
        fn_800A0A24(actor, 0);
    }
}

void fn_800961D0(void *actor) {
}

void fn_800961D4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800A0D00(void *, void *, int, float);
    extern void fn_8019D93C(unsigned char *);
    unsigned char *a = actor;
    unsigned char *child;
    float position[3];

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    *(unsigned int *)(a + 0x8C) &= ~0x700U;
    *(unsigned int *)(a + 0x8C) &= ~0x3000U;
    *(unsigned int *)(a + 0x8C) |= 0x10920000U;
    *(unsigned int *)(a + 0x178) |= 0x2000U;
    *(void **)(a + 0x1060) = child = fn_800F47C8(-1, 7, 0xBE, 0, 0.0f, 255,
        -28.4f, 78.4f, -59.6f, 0x202, 0);
    if (child)
        fn_800EA618(child + 0x250, actor, 0);
    *(void **)(a + 0x1064) = child = fn_800F47C8(-1, 7, 0xBE, 0, 0.0f, 255,
        -28.4f, 78.4f, 0.0f, 0x202, 0);
    if (child)
        fn_800EA618(child + 0x250, actor, 0);
    *(void **)(a + 0x1068) = child = fn_800F47C8(-1, 7, 0xBE, 0, 0.0f, 255,
        -28.4f, 78.4f, 59.6f, 0x202, 0);
    if (child)
        fn_800EA618(child + 0x250, actor, 0);
    if (!*(void **)(a + 0x1060) || !*(void **)(a + 0x1064) || !*(void **)(a + 0x1068))
        *(unsigned int *)(a + 0x7A8) |= 0x80000000U;
    *(unsigned int *)(a + 0xA14) |= 0x50000000U;
    fn_800FE8C0(actor, 1, 0);
    if (!(*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000U)) {
        position[0] = 0.0f;
        position[1] = 250.0f;
        position[2] = 0.0f;
        *(void **)(a + 0xFE0) = child = fn_800A0D00(actor, position, 0, 2.0f);
        if (child)
            *(unsigned int *)(child + 0xD0) |= 0x1000U;
        *(short *)(a + 0x9B4) = 0;
    }
    if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000U) == 0x06030000U)
        *(unsigned int *)(a + 0xA14) |= 0x00200000U;
    fn_8019D93C(a);
}

void fn_80096408(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021C6C4[])(void *);
    extern unsigned char lbl_8021C670[];
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80097204(void *);
    extern void fn_800DDA94(void *, void *, int);
    extern void fn_8019D93C(unsigned char *);
    unsigned char *a = actor;
    unsigned char *context;
    unsigned char *linked;

    if (*(unsigned int *)(a + 0xA14) & 0x04000000U) {
        *(unsigned int *)(a + 0xA14) &= ~0x04000000U;
        fn_800FE8C0(actor, 1, 4);
    }
    lbl_8021C6C4[a[0x91]](actor);
    if (*(unsigned int *)(a + 0xA14) & 0x08000000U) {
        if (*(unsigned int *)(lbl_803381B0 + 0xB4) % 5 == 0)
            fn_80097204(actor);
        fn_800DDA94(actor, lbl_8021C670, 1);
    } else {
        *(float *)(a + 0x6C) = 0.0f;
    }
    context = lbl_803381B0;
    if (!(*(unsigned int *)(context + 0xC8C) & 0xFFFF0000U)) {
        linked = *(unsigned char **)(a + 0xFE0);
        if (linked != 0) {
            if (*(short *)(a + 0x9B4) > 1 &&
                !(*(unsigned int *)(a + 0xA14) & 0x00800000U) &&
                !(*(unsigned int *)(context + 0xAA4) & 0x40000000U))
                *(unsigned int *)(linked + 0xD0) &= ~0x1000U;
            else
                *(unsigned int *)(linked + 0xD0) |= 0x1000U;
        }
    }
    fn_8019D93C(a);
}

void fn_80096530(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_80096E88(void *, int);
    extern void fn_8019D960(void *);

    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    if (!(*(unsigned int *)((unsigned char *)actor + 0xA14) & 0x40000000U)) {
        fn_80096E88(actor, -1);
    }
    fn_8019D960(actor);
}

void fn_80096588(void *actor)
{
}

void fn_8009658C(void *actor) {
}

void fn_80096590(void *actor) {
}

void fn_80096594(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80126AC0(unsigned int bank, unsigned int index);
    extern void fn_8012A7CC(int *handle, void *position, int flags, int volume);
    extern int fn_8012A094(int handle, short value);
    extern int fn_80096F4C(void *actor);
    unsigned char *a = actor;
    int *sound_record = (int *)(a + 0xB38);
    void *position = a + 0x19C;
    int sound = fn_80126AC0((unsigned short)(signed char)a[0x795], 2);

    fn_8012A7CC(sound_record, position, 0x10, (short)sound);
    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000U) {
        if (!(*(unsigned int *)(a + 0xA14) & 0x00400000U))
            fn_8012A094(*(int *)(a + 0xB38), 0);
    }
    fn_80096F4C(actor);
}

void fn_8009661C(void *actor)
{
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8009681C(void *, int, unsigned short);
    extern void fn_80097028(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FE4A0[], lbl_801FE4A8[];
    unsigned char *a = actor;

    switch (a[0x92]) {
    case 0:
        switch (*(short *)(a + 0xA2)) {
        case 0:
        case 9:
            fn_80129E1C(actor, 3, 0);
            /* Fall through. */
        case 10:
        case 11:
        case 12:
            fn_80129E1C(actor, 7, 0);
            break;
        default:
            fn_80129E1C(actor, 4, 0);
            break;
        }
        *(float *)(a + 0xA4) = lbl_801FE4A0[0];
        a[0x92]++;
        break;
    case 1:
        if (*(short *)(a + 0xA2) == 0 || *(short *)(a + 0xA2) == 9)
            *(unsigned int *)(a + 0xA14) |= 0x08000000U;
        if ((int)*(float *)(a + 0xA4) % 10 < 5) {
            a[0x2BF] = 1;
            a[0x2AC] = 1;
            a[0x2B4] = 2;
        } else {
            a[0x2BF] = 0;
        }
        if ((*(float *)(a + 0xA4))++ > lbl_801FE4A8[0]) {
            a[0x2BF] = 0;
            *(unsigned int *)(a + 0xA14) &= ~0x08000000U;
            fn_8009681C(actor, 0, *(unsigned short *)(a + 0xA2));
            a[0x92]++;
            *(float *)(a + 0xA4) = lbl_801FE4A0[0];
            *(short *)(a + 0x9C) = 0;
        }
        break;
    case 2:
        if (fn_8009681C(actor, 1, *(unsigned short *)(a + 0xA2))) {
            if (!(*(unsigned int *)(a + 0xA14) & 0x10000000U)) {
                fn_80097028(actor);
                fn_800FE8C0(actor, 1, 4);
            } else {
                fn_800FE8C0(actor, 1, 0);
            }
        }
        break;
    }
}

int fn_8009681C(void *actor, int mode, unsigned short event)
{
    struct Entry9681C {
        int kind, id;
        float first[3], second[3];
        float value;
        short a, b;
    };
    extern struct Entry9681C lbl_8021C588[];
    extern const float lbl_801FE4AC[], lbl_801FE4B0[], lbl_801FE4C0[], lbl_801FE4C4[];
    extern const float lbl_801FE4C8[], lbl_801FE4CC[], lbl_801FE4D0[], lbl_801FE4D4[];
    extern const float lbl_801FE4D8[], lbl_801FE4DC[], lbl_801FE4E0[], lbl_801FE4E4[];
    extern void fn_8018D608(void *, float *);
    extern void fn_8018D690(void *, int, int, float *, void *, void *, float, int, int);
    extern void fn_800F947C(int, float *, unsigned char);
    extern void fn_8005D5F4(void *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A0DB0(void *, int, int, float);
    extern void fn_800975D8(void *, float *, float, float, float);
    unsigned char *a = actor;
    float position[3];
    struct Entry9681C *entry;
    int count;

    position[0] = *(float *)(a + 0x184);
    position[1] = *(float *)(a + 0x188) + *(float *)(a + 0x7C) * lbl_801FE4AC[0];
    position[2] = *(float *)(a + 0x18C);
    switch (mode) {
    case 0:
        switch (event) {
        case 7:
            switch (*(short *)(a + 0xA0)) {
            case -1:
                fn_8018D608(actor, position);
                *(unsigned int *)(a + 0xA14) |= 0x02000000U;
                break;
            case -2:
                if (*(unsigned int *)(a + 0xA14) & 0x20000000U)
                    fn_800F947C(0, position, 2);
                else
                    fn_800F947C(0, position, 0);
                break;
            case -3:
                fn_800F947C(0, position, 81);
                break;
            default:
                entry = &lbl_8021C588[*(short *)(a + 0xA0)];
                fn_8018D690(actor, entry->kind, entry->id, position,
                    entry->first, entry->second, entry->value, entry->a, entry->b);
                break;
            }
            break;
        case 8:
            fn_800F947C(0, position, 0);
            break;
        case 11:
            break;
        case 12:
            fn_8005D5F4(actor);
            break;
        }
        break;
    case 1:
        switch (event) {
        case 6:
            if (*(float *)(a + 0xA4) <= lbl_801FE4B0[0] && (unsigned int)*(float *)(a + 0xA4) % 10 == 0) {
                fn_80129E1C(actor, 6, 0);
                count = 1250;
                if (*(unsigned int *)(a + 0xA14) & 0x20000000U)
                    count = 500;
                fn_800A0DB0(position, count, 1, lbl_801FE4C0[0]);
            }
            break;
        case 10:
            if ((unsigned int)*(float *)(a + 0xA4) % 10 == 0) {
                if (*(short *)(a + 0x9C) == 0)
                    fn_800975D8(actor, position, lbl_801FE4C8[0], lbl_801FE4CC[0], lbl_801FE4D0[0]);
                if (*(short *)(a + 0x9C) == 1)
                    fn_800975D8(actor, position, lbl_801FE4C0[0], lbl_801FE4D4[0], lbl_801FE4D8[0]);
                if (*(short *)(a + 0x9C) == 2)
                    fn_800975D8(actor, position, lbl_801FE4C8[0], lbl_801FE4DC[0], lbl_801FE4E0[0]);
                if (*(short *)(a + 0x9C) == 3)
                    fn_800975D8(actor, position, lbl_801FE4C0[0], lbl_801FE4CC[0], lbl_801FE4D0[0]);
                if (*(short *)(a + 0x9C) == 4)
                    fn_800975D8(actor, position, lbl_801FE4C8[0], lbl_801FE4DC[0], lbl_801FE4E0[0]);
                if (*(short *)(a + 0x9C) == 5)
                    fn_800975D8(actor, position, lbl_801FE4C0[0], lbl_801FE4D4[0], lbl_801FE4E4[0]);
                if (*(unsigned short *)(a + 0x9C) == 6)
                    return 1;
                ++*(short *)(a + 0x9C);
            }
            goto increment;
        }
        if (*(float *)(a + 0xA4) > lbl_801FE4C4[0])
            return 1;
increment:
        *(float *)(a + 0xA4) += lbl_801FE4D8[0];
        break;
    case 2:
    default:
        break;
    }
    return 0;
}

void fn_80096C0C(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    switch (a[0x92]) {
    case 0:
        if (*(unsigned int *)(a + 0xA14) & 0x01000000U) {
            if (++*(short *)(a + 0x9B4) > 2)
                *(short *)(a + 0x9B4) = 2;
        }
        *(float *)(a + 0xA4) = 0.0f;
        a[0x92]++;
        break;
    case 1: {
        if ((*(float *)(a + 0xA4))++ > 60.0f) {
            if (!(*(unsigned int *)(a + 0xA14) & 0x10000000U))
                fn_800FE8C0(actor, 1, 4);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
    }
}

void fn_80096CD8(void *actor)
{
    struct Child96CD8 {
        unsigned char pad0[0xAC];
        float scale, value;
    };
    struct Parent96CD8 {
        unsigned char pad0[0x1060];
        struct Child96CD8 *children[3];
    };
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8012A688(int *, int, void *, int, int);
    unsigned char *a = actor;
    struct Parent96CD8 *parent = actor;
    short i;
    int ready;
    unsigned char *values;

    switch (a[0x92]) {
    case 0:
        values = (unsigned char *)parent->children[0] + 0x2B4;
        i = 0;
        goto test_value;
next_value:
        ++i;
        if (i >= 6)
            goto search_done;
test_value:
        if (values[i] == 0)
            goto next_value;
search_done:
        if (i >= 6) {
            *(unsigned int *)(a + 0xA14) |= 0x00800000U;
            fn_800FE8C0(actor, 1, 0);
        } else {
            fn_80129E1C(actor, 1, 0);
            *(short *)(a + 0x9C) = 0;
            *(float *)(a + 0xA4) = 0.0f;
            a[0x92]++;
        }
        break;
    case 1:
        if (*(short *)(a + 0x9C) < 3) {
            if ((*(float *)(a + 0xA4))++ > 1.0f) {
                fn_800FE8C0(parent->children[*(short *)(a + 0x9C)], 1, 1);
                *(float *)(a + 0xA4) = 0.0f;
                ++*(short *)(a + 0x9C);
            }
        }
        if (*(short *)(a + 0x9C) >= 3) {
            ready = 1;
            for (i = 0; i < 3; i++) {
                struct Child96CD8 *child = parent->children[i];
                if (child->value < child->scale * 19.0f)
                    ready = 0;
            }
            if (ready) {
                *(unsigned int *)(a + 0xA14) &= ~0x60000000U;
                fn_800FE8C0(actor, 1, 1);
                fn_8012A688((int *)(a + 0xB38), 2, actor, 0, 0);
            }
        }
        break;
    }
}

void fn_80096E88(void *actor, int value)
{
    struct Child96E88 {
        unsigned char pad0[0x91];
        unsigned char state;
        unsigned char pad92[0xA0 - 0x92];
        short value;
    };
    struct Parent96E88 {
        unsigned char pad0[0x1060];
        struct Child96E88 *children[3];
    };
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char *lbl_803381B0;
    struct Parent96E88 *parent = actor;
    short i;
    struct Child96E88 *child;

    for (i = 0; i < 3; i++) {
        child = parent->children[i];
        if (child->state == 1)
            break;
    }
    if (i < 3) {
        child = parent->children[i];
        if (value != -1) {
            child->value = value;
            fn_800FE8C0(child, 1, 3);
        } else {
            child->value = value;
            fn_800FE8C0(child, 1, 2);
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U)
            *(unsigned int *)((unsigned char *)actor + 0xA14) |= 0x20000000U;
    }
}

int fn_80096F4C(void *actor)
{
    struct Child96F4C {
        unsigned char pad0[0x91];
        unsigned char state;
    };
    struct Parent96F4C {
        unsigned char pad0[0xA2];
        short result;
        unsigned char padA4[0xA14 - 0xA4];
        unsigned int flags;
        unsigned char padA18[0xB38 - 0xA18];
        int sound;
        unsigned char padB3C[0x1060 - 0xB3C];
        struct Child96F4C *children[3];
    };
    extern unsigned short fn_8009752C(void *);
    extern void fn_8012A78C(int *);
    extern void fn_800FE8C0(void *, int, int);
    struct Parent96F4C *parent = actor;
    short i;

    for (i = 0; i < 3; i++) {
        if (parent->children[i]->state != 5)
            break;
    }
    if (i >= 3) {
        parent->flags |= 0x40000000U;
        parent->result = fn_8009752C(actor);
        fn_8012A78C(&parent->sound);
        parent->flags &= ~0x00400000U;
        parent->flags &= ~0x08000000U;
        if (parent->result != -1)
            fn_800FE8C0(actor, 1, 2);
        else
            fn_800FE8C0(actor, 1, 3);
        return 1;
    }
    return 0;
}

void fn_80097028(void *actor)
{
    struct Part97028 {
        unsigned char pad0[0xA2];
        short index;
    };
    extern unsigned short fn_8009752C(void *);
    extern void fn_800970B0(void *);
    short value = fn_8009752C(actor);
    short i;

    switch (value) {
    case -1:
    case 0:
    case 10:
    case 11:
    case 12:
        break;
    default: {
        struct Part97028 **parts;
        i = 0;
        parts = (struct Part97028 **)((unsigned char *)actor + 0x1060);
        for (; i < 3; i++) {
            struct Part97028 *part = parts[i];
            signed char *values = (signed char *)part + 0x2B4;
            values[part->index] = 0;
        }
        fn_800970B0(actor);
        break;
    }
    }
}

void fn_800970B0(void *actor)
{
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern float lbl_801FE500[];
    extern float lbl_801FE508[], lbl_801FE50C[], lbl_801FE510[];
    struct Matrix970B0 { float m[3][4]; };
    float offset[3];
    float position[3];
    struct Matrix970B0 matrix;
    unsigned char **parts = (unsigned char **)((unsigned char *)actor + 0x1060);
    short i;
    for (i = 0; i < 3; i++) {
        unsigned char *part = parts[i];
        void *effect;
        offset[0] = lbl_801FE500[0];
        offset[1] = 0.0f;
        offset[2] = 0.0f;
        matrix = *(struct Matrix970B0 *)actor;
        matrix.m[0][3] = 0.0f;
        matrix.m[1][3] = 0.0f;
        matrix.m[2][3] = 0.0f;
        fn_801C8A50(&matrix.m[0][0], offset, offset);
        fn_801C8A50(*(float **)(part + 0x254), (float *)(part + 0x19C), position);
        fn_801C8C60(position, offset, position);
        effect = fn_800C513C(0x128, 0, position);
        if (effect)
            fn_800C52FC(effect, 0x8000, 0xF0, 0x10, lbl_801FE508[0], 1, lbl_801FE50C[0], lbl_801FE510[0], 0.0f);
    }
}

void fn_80097204(void *actor)
{
    extern int fn_8019D630(void);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    unsigned char *a = actor;
    unsigned char *effect;
    float position[3];
    signed char random;

    random = fn_8019D630();
    random %= 2;
    *(float *)(a + 0x6C) = (float)random * 3.1415927f / 180.0f;
    position[0] = -100.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    fn_801C8A50(actor, position, position);
    random = fn_8019D630();
    random %= 60;
    position[0] += random * *(float *)(a + 0x78);
    random = fn_8019D630();
    random %= 60;
    position[1] += (random + 100) * *(float *)(a + 0x7C);
    random = fn_8019D630();
    random %= 60;
    position[2] += random * *(float *)(a + 0x80);
    effect = fn_800C513C(0x248, 0, position);
    if (effect) {
        fn_800C52FC(effect, 0x8000, 0xF0, 0x10, 0.96f, 0, ((unsigned char)((unsigned int)fn_8019D630() % 3) + 3.0f) * *(float *)(a + 0x80), 0.0f, 0.0f);
        *(unsigned int *)(effect + 0x10C) = 0x01040100U;
        *(float *)(effect + 0x78) = (float)((fn_8019D630() * 2) % 360) * 3.1415927f / 180.0f;
        *(float *)(effect + 0x7C) = (float)((fn_8019D630() * 2) % 360) * 3.1415927f / 180.0f;
        if (fn_8019D630() & 1)
            *(unsigned int *)(effect + 0xD0) |= 4;
    }
}

unsigned short fn_8009752C(void *actor_arg)
{
    struct Child9752C {
        unsigned char pad0[0xA2];
        short index;
    };
    struct Parent9752C {
        unsigned char pad0[0x1060];
        struct Child9752C *children[3];
    };
    struct Parent9752C *actor = actor_arg;
    short values[3];
    short i, result;

    for (i = 0; i < 3; i++) {
        struct Child9752C *child = actor->children[i];
        signed char *entries = (signed char *)child + 0x2B4;
        values[i] = entries[child->index];
    }
    for (i = 1; i < 3; i++)
        if (values[0] != values[i])
            break;
    if (i >= 3)
        result = values[0];
    else
        result = -1;
    return result;
}

void fn_800975D8(void *actor, float *position, float angle, float value1, float value2)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_80129E1C(void *, int, int);
    unsigned char *a = actor;
    unsigned char *spawned;

    spawned = fn_8009F3C4(-1, 0x16B707, 0x7E, 0, angle, 255,
        position[0], position[1], position[2], 0x202, 255, a[0x794]);
    if (spawned != 0) {
        fn_800FE8D8(spawned, 1, 1, 1, 0);
        *(float *)(spawned + 0x2D4) = -32000.0f;
        *(float *)(spawned + 0x7EC) = value1;
        *(float *)(spawned + 0x7F0) = value2;
        *(unsigned int *)(spawned + 0x7E8) = 0x80000100U;
        *(void **)(spawned + 0x1060) = actor;
        *(void **)(spawned + 0x7A4) = actor;
        if (*(float *)(spawned + 0x70) <= 1.5707964f)
            *(unsigned int *)(spawned + 0x7E8) = 0x82000100U;
        else
            *(unsigned int *)(spawned + 0x7E8) = 0x81000100U;
    }
    fn_80129E1C(actor, 8, 0);
}

void fn_800976D0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338158;
    extern void (*lbl_8021C7B8[])(void *);
    extern unsigned char lbl_8021C6D8[];
    extern void fn_800A28EC(void *, int);
    extern void fn_8019C7CC(void *);
    extern void fn_800A402C(void *);
    extern void fn_800A3E60(void *, void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    extern void fn_800A0A24(void *, int);
    unsigned char *context = lbl_803381B0;
    unsigned char *a = actor;
    unsigned short active = *(unsigned short *)(context + 0x52430);

    lbl_80338158 = *(float *)(context + 0x52484);
    if (active == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0)
        lbl_8021C7B8[a[0x90]](actor);
    else if (a[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(a + 0x7A8) < 0) {
        fn_8019C7CC(*(void **)(a + 0x1060));
        fn_800A402C(actor);
    } else {
        if (*(unsigned int *)(a + 0xA14) & 0x02000000U)
            fn_800A3E60(actor, lbl_8021C6D8, 1);
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
        fn_800A0A24(actor, 0);
    }
}

void fn_800977B8(void *actor)
{
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *part = a + 0x5E8;

    if (a[0x90] == 3)
        return;
    if (*(short *)(part + 0x102) == 0)
        return;
    if (!(*(unsigned int *)(*(unsigned char **)(part + 0xC0) + 0x38) & 1))
        return;
    if (a[0x830] != 0xFF)
        fn_800A270C(actor, 50);
    if (*(short *)(a + 0xFAC) <= 0)
        fn_800FE8C0(actor, 3, 0);
}

void fn_8009783C(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void fn_800DDA94(void *, void *, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_801A8D30(void *, float);
    extern unsigned char lbl_8021C710[], lbl_8021C748[];
    unsigned char *a = actor;
    unsigned char *child;

    fn_800A3E34(actor, 200, 1, 0, 0, 0);
    *(unsigned int *)(a + 0x8C) = 0x1017B007;
    fn_800DDA94(actor, lbl_8021C710, 1);
    fn_800DDA94(actor, lbl_8021C748, 1);
    *(unsigned int *)(a + 0x5E4) |= 0x40;
    *(void **)(a + 0x1060) = child = fn_800F47C8(-1, 7, 0xBC, 0, 0.0f,
        *(int *)(a + 0x2D0), 0.0f, 0.0f, 0.0f,
        *(int *)(a + 0x790), a[0x794]);
    if (child)
        fn_800EA618(child + 0x250, actor, 0);
    if (*(void **)(a + 0x1060) == 0)
        *(unsigned int *)(a + 0x7A8) |= 0x80000000U;
    *(float *)(a + 0x9E8) = *(float *)(a + 0x9E4) = *(float *)(a + 0x64);
    *(float *)(a + 0x9EC) = *(float *)(a + 0x68);
    fn_801A8D30(actor, 1.5f);
    *(float *)(a + 0x2E0) = 32000.0f;
    *(float *)(a + 0x2D4) = -32000.0f;
    *(float *)(a + 0x9E0) = a[0x95] * 50.0f;
    a[0x90]++;
}

void fn_800979A4(void *actor)
{
    extern unsigned char lbl_802C6280[], lbl_802C641C[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8021C748[], lbl_8021C780[];
    extern float lbl_80338158;
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern double func_801B5398(double);
    extern void fn_8012A78C(int *);
    extern void fn_8012A688(int *, int, void *, int, int);
    extern int fn_80126AC0(unsigned int, unsigned int);
    extern void fn_8012A7CC(int *, void *, int, int);
    extern int fn_800E9938(void *, int);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_800E9730(void *, float *, int, int);
    struct Position979A4 { float x, y, z; };
    unsigned char *a = actor;
    unsigned char *target = lbl_802C6280;
    unsigned char *child = *(unsigned char **)(a + 0x1060);
    float bob = 0.0f;
    float distance, limit, difference;
    int direction = 0;
    int mode, special, kind;
    unsigned int input;
    unsigned char *other, *bounds, *effect;
    struct Position979A4 position;
    switch (a[0x91]) {
    case 0:
        a[0x91]++;
        break;
    case 1:
        input = (*(unsigned int *)(lbl_803381B0 + 0xAA4));
        mode = 0;
        if (input & 0x08000000U) mode = 1;
        if (input & 0x40000000U) mode = 2;
        other = *(unsigned char **)(target + 0xFB4);
        if (other)
            kind = other[0x94];
        else
            kind = 0;
        if (((*(unsigned int *)(a + 0xA14)) & 0x08000000U) && ((*(unsigned int *)(lbl_803381B0 + 0xA8C)) & 0x2000) && kind == 0xB1) {
            (*(float *)(a + 0x9E8)) = (*(float *)(a + 0x9FC));
            special = 1;
        } else special = 0;
        if (a[0x94] == 0xB7) {
            if (special) {
                (*(unsigned int *)(a + 0x17C)) |= 0x20000000U;
                (*(unsigned int *)(a + 0x17C)) &= ~0x08000000U;
            } else {
                (*(unsigned int *)(a + 0x17C)) &= ~0x20000000U;
                (*(unsigned int *)(a + 0x17C)) |= 0x08000000U;
            }
        }
        if (special) distance = 800.0f;
        else distance = 500.0f;
        if (func_801B5900(fn_800E90EC(lbl_802C641C, a + 0x19C)) > distance)
            mode = 0;
        if ((*(unsigned int *)(lbl_803381B0 + 0xA70)) & 0x08000000U) {
            fn_8012A78C(((int *)(a + 0xB34)));
            fn_8012A78C(((int *)(a + 0xB38)));
            fn_8012A78C(((int *)(a + 0xB3C)));
        } else {
            if (mode == 0) {
                fn_8012A78C(((int *)(a + 0xB38)));
                fn_8012A78C(((int *)(a + 0xB3C)));
                fn_8012A688(((int *)(a + 0xB34)), 4, actor, 2, 0);
                fn_8012A7CC(((int *)(a + 0xB34)), a + 0x19C, 0,
                    (short)fn_80126AC0((unsigned short)(signed char)a[0x795], 4));
            }
            if (mode == 1) {
                fn_8012A78C(((int *)(a + 0xB34)));
                fn_8012A78C(((int *)(a + 0xB3C)));
                fn_8012A688(((int *)(a + 0xB38)), 5, actor, 2, 0);
                fn_8012A7CC(((int *)(a + 0xB38)), a + 0x19C, 0,
                    (short)fn_80126AC0((unsigned short)(signed char)a[0x795], 5));
            }
            if (mode == 2 && ((*(unsigned int *)(lbl_803381B0 + 0xAA4)) & 0x20000000U)) {
                fn_8012A78C(((int *)(a + 0xB34)));
                fn_8012A78C(((int *)(a + 0xB38)));
                fn_8012A688(((int *)(a + 0xB3C)), 1, actor, 2, 0);
                fn_8012A7CC(((int *)(a + 0xB3C)), a + 0x19C, 0,
                    (short)fn_80126AC0((unsigned short)(signed char)a[0x795], 1));
            }
        }
        if (child) {
            switch (mode) {
            case 0: *(float *)(child + 0x70) += 0.17453294f; break;
            case 1: *(float *)(child + 0x70) += 0.34906587f; break;
            case 2: *(float *)(child + 0x70) += 0.0069813174f; break;
            }
        }
        if (fn_800E9938(*(void **)(a + 0x304), 0) == 0)
            bounds = lbl_8021C780;
        else bounds = lbl_8021C748;
        (*(float *)(a + 0x58C)) = *(float *)(bounds + 8);
        (*(float *)(a + 0x5A4)) = *(float *)(bounds + 0x20);
        switch (mode) {
        case 0:
            if ((*(float *)(a + 0x9E4)) < (*(float *)(a + 0x9E8))) {
                direction = 1;
                (*(float *)(a + 0x7EC)) += 0.05f;
            }
            if ((*(float *)(a + 0x9E4)) > (*(float *)(a + 0x9E8))) {
                direction = 2;
                (*(float *)(a + 0x7EC)) -= 0.05f;
            }
            if ((*(float *)(a + 0x7EC)) > 2.0f) (*(float *)(a + 0x7EC)) = 2.0f;
            if ((*(float *)(a + 0x7EC)) < -2.0f) (*(float *)(a + 0x7EC)) = -2.0f;
            break;
        case 1:
            (*(float *)(a + 0x7EC)) += lbl_80338158 * 0.5f;
            if ((*(float *)(a + 0x7EC)) > 6.0f) (*(float *)(a + 0x7EC)) = 6.0f;
            break;
        case 2:
            (*(float *)(a + 0x7EC)) -= lbl_80338158 * 0.5f;
            if ((*(float *)(a + 0x7EC)) < -6.0f) (*(float *)(a + 0x7EC)) = -6.0f;
            break;
        }
        (*(float *)(a + 0x9E4)) += (*(float *)(a + 0x7EC));
        if (mode == 0) {
            if (direction == 1 && (*(float *)(a + 0x9E4)) >= (*(float *)(a + 0x9E8))) {
                (*(float *)(a + 0x9E4)) = (*(float *)(a + 0x9E8));
                (*(float *)(a + 0x9D8)) = (*(float *)(a + 0x7EC)) = 0.0f;
            }
            if (direction == 2 && (*(float *)(a + 0x9E4)) <= (*(float *)(a + 0x9E8))) {
                (*(float *)(a + 0x7EC)) = 0.0f;
                (*(float *)(a + 0x9E4)) = (*(float *)(a + 0x9E8));
                (*(float *)(a + 0x9D8)) = 180.0f;
            }
        }
        if ((*(unsigned int *)(a + 0xA14)) & 0x20000000U) {
            if ((*(float *)(a + 0x9E4)) >= (*(float *)(a + 0x9F0))) (*(float *)(a + 0x9E4)) = (*(float *)(a + 0x9F0));
        } else {
            float upper = (*(float *)(a + 0x9E8));
            upper += 2000.0f;
            if ((*(float *)(a + 0x9E4)) >= upper) (*(float *)(a + 0x9E4)) = upper;
        }
        if ((*(unsigned int *)(a + 0xA14)) & 0x10000000U) {
            if ((*(float *)(a + 0x9E4)) <= (*(float *)(a + 0x9F4))) (*(float *)(a + 0x9E4)) = (*(float *)(a + 0x9F4));
        } else {
            float lower = (*(float *)(a + 0x9E8));
            lower -= 2000.0f;
            if ((*(float *)(a + 0x9E4)) <= lower) (*(float *)(a + 0x9E4)) = lower;
        }
        (*(unsigned int *)(a + 0x174)) &= ~0x00300000U;
        if ((*(float *)(a + 0x9E4)) > (*(float *)(a + 0x2E0))) {
            (*(float *)(a + 0x9E4)) = (*(float *)(a + 0x2E0));
            (*(unsigned int *)(a + 0x174)) |= 0x00200000U;
            (*(float *)(a + 0x7EC)) = 0.0f;
        }
        if ((*(unsigned int *)(a + 0xA14)) & 0x01000000U) {
            (*(unsigned int *)(a + 0xA14)) &= ~0x01000000U;
            if (!((*(unsigned int *)(a + 0x174)) & 0x40)) {
                position.x = (*(float *)(a + 0x19C)) + 50.0f;
                position.y = (*(float *)(a + 0x1A0));
                position.z = (*(float *)(a + 0x1A4));
                effect = fn_800C513C(0x128, 0, &position);
                if (effect) {
                    fn_800C52FC(effect, 0x8000, 0xF0, 8, 0.9f, 1, 2.0f, 0.06f, 0.0f);
                    *(unsigned int *)(effect + 0xD0) |= 8;
                }
                position.x = (*(float *)(a + 0x19C)) - 50.0f;
                position.y = (*(float *)(a + 0x1A0));
                position.z = (*(float *)(a + 0x1A4));
                effect = fn_800C513C(0x128, 0, &position);
                if (effect) {
                    fn_800C52FC(effect, 0x8000, 0xF0, 9, 0.9f, 1, 2.0f, 0.06f, 0.0f);
                    *(unsigned int *)(effect + 0xD0) |= 8;
                }
                position.x = (*(float *)(a + 0x19C));
                position.y = (*(float *)(a + 0x1A0));
                position.z = (*(float *)(a + 0x1A4)) + 50.0f;
                effect = fn_800C513C(0x128, 0, &position);
                if (effect) {
                    fn_800C52FC(effect, 0x8000, 0xF0, 8, 0.9f, 1, 2.0f, 0.06f, 0.0f);
                    *(unsigned int *)(effect + 0xD0) |= 8;
                }
                position.x = (*(float *)(a + 0x19C));
                position.y = (*(float *)(a + 0x1A0));
                position.z = (*(float *)(a + 0x1A4)) - 50.0f;
                effect = fn_800C513C(0x128, 0, &position);
                if (effect) {
                    fn_800C52FC(effect, 0x8000, 0xF0, 9, 0.9f, 1, 2.0f, 0.06f, 0.0f);
                    *(unsigned int *)(effect + 0xD0) |= 8;
                }
            }
        }
        bounds = lbl_8021C748;
        limit = (*(float *)(a + 0x2D4)) - (-((float *)bounds)[8] + ((float *)bounds)[2]);
        if ((*(float *)(a + 0x9E4)) <= limit) {
            (*(unsigned int *)(a + 0x174)) |= 0x00100000U;
            (*(float *)(a + 0x7EC)) = 0.0f;
            (*(float *)(a + 0x9E4)) = limit;
            if (limit <= (*(float *)(a + 0xA00))) {
                if (!((*(unsigned int *)(a + 0xA14)) & 0x40000000U)) {
                    (*(unsigned int *)(a + 0xA14)) |= 0x40000000U;
                    fn_80129E1C(actor, 2, 0);
                    fn_80005378(2, 10, 10.0f);
                    (*(unsigned int *)(a + 0xA14)) |= 0x01000000U;
                }
            }
        } else (*(unsigned int *)(a + 0xA14)) &= ~0x40000000U;
        if (!((*(unsigned int *)(a + 0xA14)) & 0x40000000U)) {
            if ((*(float *)(a + 0x9E4)) == (*(float *)(a + 0x9E8)) && (*(float *)(a + 0x7EC)) == 0.0f && mode == 0) {
                (*(float *)(a + 0x9D8)) += lbl_80338158 * 2.0f;
                if ((*(float *)(a + 0x9D8)) >= 360.0f) (*(float *)(a + 0x9D8)) -= 360.0f;
                bob = func_801B5398((*(float *)(a + 0x9D8)) * 3.1415927f / 180.0f) * 5.0 * lbl_80338158;
            } else bob = 0.0f;
        }
        (*(float *)(a + 0xA00)) = (*(float *)(a + 0x9E4));
        (*(float *)(a + 0x64)) = (*(float *)(a + 0x9E4)) + bob;
        if (!((*(unsigned int *)(a + 0xA14)) & 0x04000000U) && !((*(unsigned int *)(a + 0x174)) & 0x00300000U)) {
            if (!special) {
                float saved;
                (*(float *)(a + 0x9D4)) += lbl_80338158;
                if ((*(float *)(a + 0x9D4)) >= 360.0f) (*(float *)(a + 0x9D4)) -= 360.0f;
                saved = (*(float *)(a + 0x9EC));
                (*(float *)(a + 0x68)) = saved + func_801B5398((*(float *)(a + 0x9D4)) * 3.1415927f / 180.0f) * (*(float *)(a + 0x9E0));
            } else {
                (*(float *)(a + 0xA04)) -= lbl_80338158;
                if ((*(float *)(a + 0xA04)) <= 0.00000011920929f) {
                    (*(float *)(a + 0xA04)) = 180.0f;
                    fn_80129E1C(actor, 0, 0);
                }
                difference = __builtin_fabsf(*(float *)(target + 0x68) - (*(float *)(a + 0x68)));
                if (difference > 150.0f && difference < 800.0f) {
                    if ((*(float *)(a + 0x68)) < *(float *)(target + 0x68)) {
                        (*(float *)(a + 0x270)) += lbl_80338158 * 0.2f;
                        if ((*(float *)(a + 0x270)) > 8.0f) (*(float *)(a + 0x270)) = 8.0f;
                    } else {
                        (*(float *)(a + 0x270)) -= lbl_80338158 * 0.2f;
                        if ((*(float *)(a + 0x270)) < -8.0f) (*(float *)(a + 0x270)) = -8.0f;
                    }
                } else {
                    if (__builtin_fabs((*(float *)(a + 0x270))) > 0.00000011920928955078125) {
                        if ((*(float *)(a + 0x270)) > 0.0f) {
                            (*(float *)(a + 0x270)) -= lbl_80338158 * 0.2f;
                            if ((*(float *)(a + 0x270)) < 0.0f) (*(float *)(a + 0x270)) = 0.0f;
                        } else {
                            (*(float *)(a + 0x270)) += lbl_80338158 * 0.2f;
                            if ((*(float *)(a + 0x270)) > 0.0f) (*(float *)(a + 0x270)) = 0.0f;
                        }
                    }
                }
                (*(float *)(a + 0x68)) += (*(float *)(a + 0x270)) * lbl_80338158;
            }
        }
        if (!((*(unsigned int *)(a + 0x174)) & 0x20)) {
            position.x = (*(float *)(a + 0x60)) - (*(float *)(a + 0x25C));
            position.y = (*(float *)(a + 0x64)) - (*(float *)(a + 0x260));
            position.z = (*(float *)(a + 0x68)) - (*(float *)(a + 0x264));
            fn_800E9730(*(void **)(a + 0x304), &position.x, 1, 0);
        }
        break;
    }
}

void fn_800984D4(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

struct StageFlowEffectPosition { float x, y, z; };

void fn_8009851C(void *actor)
{
    struct EffectIds9851C { int ids[8]; };
    extern const struct EffectIds9851C lbl_801FE5D8;
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern void fn_801921F0(unsigned char *, int, struct StageFlowEffectPosition *, int *, int);
    extern int fn_80129D10(int, int);
    extern void fn_800A3FB8(void *, int);
    struct StageFlowEffectPosition position;
    struct EffectIds9851C effects __attribute__((aligned(8))) = lbl_801FE5D8;
    int *ids = effects.ids;
    unsigned char *a = actor;
    void *effect;

    a[0x830] = 0;
    if (a[0x91] == 0) {
        position = *(struct StageFlowEffectPosition *)(a + 0x19C);
        position.x += 0.0f;
        position.y += 100.0f;
        position.z += 0.0f;
        effect = fn_800C513C(0x126, 0, &position);
        if (effect)
            fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 2, 8.0f, 0.0f, 0.0f);
        *(float *)(a + 0x64) += 100.0f;
        position.x = *(float *)(a + 0x60);
        position.y = *(float *)(a + 0x64);
        position.z = *(float *)(a + 0x68);
        fn_801921F0(a, 0, &position, ids, 8);
        fn_80129D10(0, 0x71);
        fn_800A3FB8(actor, 0);
        a[0x91]++;
    }
}

void fn_800986C0(void *actor)
{
}

void fn_800986C4(void *actor)
{
    extern void (*lbl_8021C7D4[])(void *);
    extern void fn_800A402C(void *);

    lbl_8021C7D4[((unsigned char *)actor)[0x90]](actor);
    if (*(int *)((unsigned char *)actor + 0x7A8) < 0)
        fn_800A402C(actor);
}

void fn_8009871C(void *actor)
{
}

void fn_80098720(void *actor) {
    extern void fn_800FE8C0(void *, int, int);
    ((unsigned char *)actor)[0x277] = 0;
    *(unsigned int *)((unsigned char *)actor + 0x8C) =
        (*(unsigned int *)((unsigned char *)actor + 0x8C) & ~0x700U) | 0x100050U;
    fn_800FE8C0(actor, 1, 0);
}

void fn_80098768(void *actor)
{
    extern void (*lbl_8021C7F0[])(void *);
    lbl_8021C7F0[((unsigned char *)actor)[0x91]](actor);
}

void fn_800987A0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    struct BitActor987A0 {
        unsigned char pad[0x17C];
        unsigned int bits[8];
    };
    struct BitActor987A0 *p = actor;
    unsigned char *a = actor;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);
    if ((*(unsigned int *)(context + 0xAA4) & 0x40000000U) &&
        context[0x52453] != 0)
        *(unsigned int *)(a + 0x8C) &= ~4U;
    else
        *(unsigned int *)(a + 0x8C) |= 4U;
    if ((*(float *)(a + 0xA4) += step) >= 1.0f) {
        unsigned char bit;
        p->bits[0] &= ~0x78000000U;
        bit = a[0x93] + 1;
        p->bits[bit >> 5] |= 0x80000000U >> (bit & 31);
        *(float *)(a + 0xA4) = 0.0f;
        a[0x93] = (a[0x93] + 1) & 3;
    }
    if ((*(float *)(a + 0xA8) += step) >= 3.0f)
        *(float *)(a + 0xA8) = 0.0f;
}

void fn_80098880(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800987A0(void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *linked = *(unsigned char **)(a + 0x250);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    fn_800987A0(actor);
    if ((*(unsigned int *)(linked + 0x90) & 0xFFFF0000U) == 0x01030000U) {
        if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x04000000U))
            fn_800FE8C0(actor, 1, 1);
    } else if (linked[0x90] == 2) {
        *(unsigned int *)(a + 0x7A8) |= 0x80000000U;
    } else {
        fn_800FE8C0(actor, 1, 1);
    }
    if (a[0x277] > 140)
        a[0x277] = 140;
    else
        a[0x277] += step * 8.0f;
}

void fn_80098984(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800987A0(void *);
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    fn_800987A0(actor);
    if (a[0x277] <= 20)
        *(unsigned int *)(a + 0x7A8) |= 0x80000000U;
    else
        a[0x277] -= step * 4.0f;
}

void fn_80098A2C(void *actor) {
}

void fn_80098A30(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_80098A40(void *actor)
{
}

void fn_80098A44(void *actor) {
}

void fn_80098A48(void *actor)
{
}

void fn_80098A4C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021C7F8[])(void *);
    extern unsigned char lbl_8021C81C[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    struct Actor98A4C {
        unsigned char pad0[0x60];
        float x;
        float y;
        unsigned char pad68[0x28];
        unsigned char state;
        unsigned char pad91[0x6F];
        float field100;
        unsigned char pad104[0x57];
        unsigned char suspended;
        unsigned char pad15c[0x104];
        float previousY;
        unsigned char pad264[0x70];
        float lowerY;
        unsigned char pad2d8[0x8];
        float upperY;
        unsigned char pad2e4[0x4C4];
        int flags;
        unsigned char pad7ac[0x3B];
        signed char field7e7;
        unsigned int field7e8;
        float velocityY;
        float velocityX;
        unsigned char pad7f4[0x3C];
        unsigned char field830;
    };
    struct Actor98A4C *a = actor;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);

    a->field100 = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        a->suspended = 0;
    if (a->suspended == 0) {
        if (a->y > a->upperY) {
            a->previousY = a->upperY;
            a->y = a->upperY;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000U)) {
            a->velocityY -= step * 1.8f;
            if (a->velocityY < -20.0f)
                a->velocityY = -20.0f;
            a->y += a->velocityY * step;
        }
        if (a->y <= a->lowerY) {
            a->previousY = a->lowerY;
            a->field7e8 = 0;
            a->velocityY = 0.0f;
            a->y = a->lowerY;
            a->velocityX = 0.0f;
            a->field7e7 = 0;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000U))
            lbl_8021C7F8[a->state](actor);
        else
            a->field830 = 0;
        a->x = 0.0f;
    } else if (a->suspended == 2) {
        fn_800A28EC(actor, 0);
    }
    if (a->flags < 0) {
        fn_800A402C(actor);
    } else {
        if (!(a->flags & 0x10U))
            fn_800DD9A0(actor, lbl_8021C81C);
        fn_800DD4C4(actor);
    }
}

void fn_80098BD8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8019D610(void *, int);
    extern float fn_800E90A4(float *, float *);
    extern void fn_800A0C40(void *, void *, int, float);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *context = lbl_803381B0;
    unsigned char *part = a + 0x5E8;
    float step = *(float *)(context + 0x52484);
    unsigned char *target = lbl_802C6280;
    unsigned char *joint;
    unsigned char *effect;
    float position[3];

    if (a[0x90] == 3)
        return;
    if (*(short *)(part + 0x102) == 0) {
        if (*(unsigned int *)(context + 0xA80) & 0x00800000U)
            return;
        if (*(short *)(a + 0xA2) != 0) {
            *(float *)(a + 0xB0) -= step;
            if (*(float *)(a + 0xB0) < 0.0f) {
                if (*(unsigned int *)(context + 0xAA4) & 0x40000000U)
                    fn_800FE8C0(actor, 3, 1);
                else
                    fn_800FE8C0(actor, 3, 0);
            } else if (*(float *)(a + 0xB0) <= 60.0f) {
                if (*(unsigned int *)(context + 0xAA4) & 0x40000000U)
                    fn_800FE8C0(actor, 3, 1);
            }
        } else if ((*(unsigned int *)(a + 0x90) & 0xFFFF0000U) == 0x01000000U) {
            joint = fn_8019D610(*(void **)(target + 0x84), 1);
            position[0] = *(float *)(joint + 0x60) + *(float *)(target + 0x60);
            position[1] = *(float *)(joint + 0x64) + *(float *)(target + 0x64);
            position[2] = *(float *)(joint + 0x68) + *(float *)(target + 0x68);
            if (fn_800E90A4((float *)(a + 0x60), position) <= 40000.0f) {
                position[0] = 0.0f;
                position[1] = 100.0f;
                position[2] = 0.0f;
                *(unsigned int *)(a + 0x7A8) |= 0x100U;
                *(float *)(a + 0x7DC) = 1000.0f;
                fn_800A0C40(actor, position, 0, 1.8f);
                *(float *)(a + 0xB0) = 30.0f;
                *(short *)(a + 0xA2) = 1;
                effect = fn_800C503C(0x296, 0, *(void **)(a + 0x84), 0);
                if (effect != 0) {
                    *(float *)(effect + 0x238) = 30.0f;
                    *(float *)(effect + 0x44) = 40.0f;
                    *(unsigned int *)(effect + 0x10C) = 0x01040100U;
                    fn_800EA618(effect + 0x258, actor, 0);
                    *(short *)(effect + 0xD4) = -1;
                    *(float *)(effect + 0x98) = 1.5f;
                }
            }
        }
    } else {
        if (*(unsigned int *)(context + 0xAA4) & 0x40000000U)
            fn_800FE8C0(actor, 3, 1);
        else
            fn_800FE8C0(actor, 3, 0);
    }
}

void fn_80098E14(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801A8D30(void *, float);
    extern int fn_800A0740(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021C854[];
    unsigned char *a = actor;

    *(unsigned int *)(a + 0x8C) = (*(unsigned int *)(a + 0x8C) & 0xFFFF68FFU) | 0x100010U;
    *(float *)(a + 0x2E8) = 10000.0f;
    fn_800DD9A0(actor, lbl_8021C854);
    fn_801A8D30(actor, 1.6f);
    fn_800A0740(actor, 0);
    *(float *)(a + 0x7C4) = 1.0f;
    *(float *)(a + 0x78) = 1.0f;
    *(float *)(a + 0x7C8) = 1.0f;
    *(float *)(a + 0x7C) = 1.0f;
    *(float *)(a + 0x7CC) = 1.0f;
    *(float *)(a + 0x80) = 1.0f;
    fn_800FE8C0(actor, 1, 0);
}

void fn_80098EBC(void *actor)
{
    extern void (*lbl_8021C814[])(void *);
    lbl_8021C814[((unsigned char *)actor)[0x91]](actor);
}

void fn_80098EF4(void *actor) {
}

void fn_80098EF8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801A8D30(void *, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800E9668(void *, float *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);
    float rate;

    if (!(*(unsigned int *)(context + 0xA80) & 0x2000U)) {
        *(float *)(a + 0x7EC) -= step * 1.8f;
        if (*(float *)(a + 0x7EC) < -20.0f)
            *(float *)(a + 0x7EC) = -20.0f;
        *(float *)(a + 0x64) += *(float *)(a + 0x7EC) * step;
    }
    if (*(float *)(a + 0x64) < *(float *)(a + 0x2D4) + 0.0f) {
        int zero = 0;
        float floor = *(float *)(a + 0x2D4) + 0.0f;
        *(float *)(a + 0x260) = floor;
        *(float *)(a + 0x64) = floor;
        *(unsigned int *)(a + 0x7E8) = zero;
        a[0x7E7] = zero;
        *(float *)(a + 0x7EC) = 0.0f;
        *(float *)(a + 0x7F0) = 0.0f;
    }
    switch (a[0x92]) {
    case 0:
        a[0x7E7] = 1;
        if (*(float *)(a + 0x70) < 1.5707964f)
            *(float *)(a + 0x70) = 0.0f;
        else
            *(float *)(a + 0x70) = 3.1415927f;
        *(float *)(a + 0x7EC) = 10.0f;
        *(float *)(a + 0x7F0) = 5.6f;
        *(unsigned int *)(a + 0x7E8) = 0x80000100U;
        if (*(float *)(a + 0x70) <= 1.5707964f)
            *(unsigned int *)(a + 0x7E8) = 0x82000100U;
        else
            *(unsigned int *)(a + 0x7E8) = 0x81000100U;
        *(unsigned int *)(a + 0x7A8) |= 1;
        *(unsigned int *)(a + 0x8C) |= 0x9000;
        fn_801A8D30(actor, 1.0f);
        a[0x92]++;
        /* fall through */
    case 1:
        rate = step * 0.03f;
        *(float *)(a + 0x78) += rate;
        if (*(float *)(a + 0x78) > *(float *)(a + 0x7C4))
            *(float *)(a + 0x78) = *(float *)(a + 0x7C4);
        *(float *)(a + 0x7C) += rate;
        if (*(float *)(a + 0x7C) > *(float *)(a + 0x7C8))
            *(float *)(a + 0x7C) = *(float *)(a + 0x7C8);
        *(float *)(a + 0x80) += rate;
        if (*(float *)(a + 0x80) > *(float *)(a + 0x7CC))
            *(float *)(a + 0x80) = *(float *)(a + 0x7CC);
        {
            float vy = *(float *)(a + 0x7EC);
            *(float *)(a + 0x7EC) = vy + step * (vy > 0.0f ? 1.4f : 0.7f);
            fn_800FE808(actor, *(float *)(a + 0x7F0) * step, *(float *)(a + 0x70));
            fn_800E9668(actor, (float *)(a + 0x268));
        }
        if (*(float *)(a + 0x60) < 0.0f) {
            *(float *)(a + 0x60) = 0.0f;
            *(unsigned int *)(a + 0x7A8) &= ~0x10U;
        }
        if (*(float *)(a + 0x64) <= *(float *)(a + 0x2D4) + 0.0f && a[0x7E7] == 0) {
            *(unsigned int *)(a + 0x7A8) |= 1;
            *(unsigned int *)(a + 0x7A8) &= ~0x10U;
            a[0x92]++;
            a[0x93] = 0;
        }
        break;
    case 2:
        a[0x7E7] = 1;
        *(float *)(a + 0x7EC) = 10.0f - (float)(a[0x93] * 2);
        if (*(float *)(a + 0x7EC) < 0.0f)
            *(float *)(a + 0x7EC) = 1.0f;
        *(float *)(a + 0x7F0) = 5.6f - (float)(a[0x93] * 2);
        if (*(float *)(a + 0x7F0) < 0.0f)
            *(float *)(a + 0x7F0) = 1.0f;
        *(unsigned int *)(a + 0x7E8) = 0x80000100U;
        if (*(float *)(a + 0x70) <= 1.5707964f)
            *(unsigned int *)(a + 0x7E8) = 0x82000100U;
        else
            *(unsigned int *)(a + 0x7E8) = 0x81000100U;
        a[0x92]++;
        /* fall through */
    case 3:
        fn_800FE808(actor, *(float *)(a + 0x7F0) * step, *(float *)(a + 0x70));
        if (*(float *)(a + 0x64) <= *(float *)(a + 0x2D4) + 0.0f && a[0x7E7] == 0) {
            a[0x93]++;
            if (a[0x93] <= 4)
                a[0x92] = 2;
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80099300(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);

    unsigned char *context = lbl_803381B0;

    *(unsigned int *)((unsigned char *)actor + 0x8C) |= 0x1000;
    if (*(unsigned int *)(context + 0xAA4) & 0x40000000U) {
        fn_800FE8C0(actor, 3, 1);
    } else {
        fn_800FE8C0(actor, 3, 0);
    }
}

void fn_80099354(void *actor)
{
    struct Record {
        unsigned int fields[7];
        float value;
        unsigned int fields2[4];
        signed char amount;
        unsigned char tail[7];
    };
    extern const struct Record lbl_801FE6A8;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void *fn_800A1FE0(void *, void *);
    extern void *fn_800A2080(void *, void *);
    extern int fn_800A1DF8(void *, void *, int);
    extern int fn_80129D10(int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void *fn_800DD9A0(void *, void *);
    struct Record record = lbl_801FE6A8;
    unsigned char *a = actor;
    unsigned char *target = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    void *operation = 0;
    float offset[3];

    switch (a[0x92]) {
    case 0:
        *(unsigned int *)(a + 0x7A8) |= 0x10;
        *(unsigned int *)(a + 0x8C) &= 0xFFFF6FFBu;
        offset[0] = 0.0f;
        offset[1] = 30.0f;
        offset[2] = 0.0f;
        if (a[0x91]) {
            operation = fn_800A1FE0(actor, offset);
            fn_80129D10(0, 0xB3);
        } else {
            operation = fn_800A2080(actor, offset);
            fn_80129D10(0, 0x70);
        }
        if (operation == 0)
            *(unsigned int *)(a + 0x7A8) |= 0x80000000u;
        *(void **)(a + 0xFE0) = operation;
        *(float *)(a + 0x78) = 1.0f;
        *(float *)(a + 0x7C) = 1.0f;
        *(float *)(a + 0x80) = 1.0f;
        *(float *)(a + 0xA4) = 0.0f;
        a[0x796] = 0;
        **(unsigned int **)(a + 0x304) &= ~0x04000000U;
        ++a[0x92];
        break;
    case 1:
        if (a[0x91]) {
            if (fn_800A1DF8(actor, *(void **)(a + 0xFE0), 1)) {
                *(void **)(a + 0xFE0) = operation;
                *(unsigned int *)(a + 0x7A8) |= 0x80000000u;
            }
        } else {
            *(float *)(a + 0xA4) += step;
            if (*(float *)(a + 0xA4) < 9.0f) {
                if (a[0x796] == 0) {
                    record.value = 70.0f;
                    fn_800DD9A0(actor, &record);
                    fn_800FE970(target, actor, 0, 0, record.value, 0x22800, 10);
                }
            } else {
                *(unsigned int *)(a + 0x7A8) |= 0x80000000u;
            }
        }
        break;
    }
}

void fn_80099590(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 3, 0);
}

void fn_800995B8(void *actor) {
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_800995C8(void *actor) {
}

void fn_800995CC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_8033815C;
    extern void (*lbl_8021C8C4[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    unsigned char *context = lbl_803381B0;

    unsigned short active = *(unsigned short *)(context + 0x52430);

    lbl_8033815C = *(float *)(context + 0x52484);
    if (active == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0)
        lbl_8021C8C4[a[0x90]](actor);
    else if (a[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(a + 0x7A8) < 0)
        fn_800A402C(actor);
    else {
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_80099680(void *actor) {
}

void fn_80099684(void *actor)
{
    struct Actor99684 {
        unsigned char pad0[0x8C];
        unsigned int flags;
        unsigned char state;
        unsigned char pad91[0x7AC - 0x91];
        float x, y, z, a, b, c;
    };
    extern void fn_800A3E34(void *, int, int, int, int, int);
    struct Actor99684 *p = actor;

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    p->x = 0.0f;
    p->y = 0.0f;
    p->z = 0.0f;
    p->a = 100.0f;
    p->state++;
    p->b = 0.0f;
    p->c = 0.0f;
    p->flags = 3;
}

void fn_80099700(void *actor)
{
    struct Vector99700 { float x, y, z; };
    struct Descriptor99700 {
        unsigned int flags;
        struct Vector99700 position;
        unsigned int middle[3];
        struct Vector99700 value;
        unsigned int tail[4];
    };
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FE700[];
    extern struct Descriptor99700 lbl_8021C88C;
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *a = actor;
    unsigned char *target = lbl_802C6280;

    if (func_801B5900(fn_800E90EC(target + 0x19C, a + 0x19C)) > lbl_801FE700[0])
        return;
    if (func_801B5900(*(float *)(target + 0x1A0) - *(float *)(a + 0x1A0)) > lbl_801FE700[0])
        return;
    if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U) &&
        (*(unsigned int *)(a + 0xA14) & 0x48000000U) == 0x48000000U)
        fn_800FE970(target, actor, 0, (float *)(a + 0x7AC), *(float *)(a + 0x7B8), 0x04000000, 10);
    if ((*(unsigned int *)(a + 0xA14) & 0x28000000U) == 0x28000000U) {
        struct Descriptor99700 descriptor = lbl_8021C88C;
        descriptor.position = *(struct Vector99700 *)(a + 0x7AC);
        descriptor.value = *(struct Vector99700 *)(a + 0x7B8);
        fn_800DD9A0(actor, &descriptor);
    }
}

void fn_80099874(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800998BC(void *actor)
{
    extern void fn_80099874(void *actor);
    fn_80099874(actor);
}

void fn_800998DC(void *actor)
{
}

void fn_800998E0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338160;
    extern void (*lbl_8021C918[])(void *);
    extern unsigned char lbl_8021C8E0[];
    extern void fn_800A28EC(void *, int);
    extern void fn_8019C7CC(void *);
    extern void fn_800A402C(void *);
    extern void fn_800A3E60(void *, void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *context = lbl_803381B0;
    unsigned char *a = actor;
    unsigned short suspended = *(unsigned short *)(context + 0x52430);

    lbl_80338160 = *(float *)(context + 0x52484);
    if (!suspended)
        a[0x15B] = 0;
    if (!a[0x15B])
        lbl_8021C918[a[0x90]](actor);
    else if (a[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(a + 0x7A8) < 0) {
        fn_8019C7CC(*(void **)(a + 0x1060));
        fn_800A402C(actor);
    } else {
        if ((*(unsigned int *)(a + 0x90) & 0xFFFF0000U) == 0x01000000U &&
            a[0x95] != 1)
            fn_800A3E60(actor, lbl_8021C8E0, 1);
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_800999D0(void *actor)
{
    unsigned char *a = actor;
    unsigned char *part = a + 0x5E8;
    unsigned char *linked = *(unsigned char **)(part + 0xC0);

    if (a[0x90] == 3)
        return;
    if (*(short *)(part + 0x102) == 0)
        return;
    if (a[0x830] == 0xFF)
        return;
    *(unsigned int *)(a + 0xA14) &= ~0x20000000U;
    if (linked != 0 && (*(unsigned int *)(linked + 0x5C) & 1))
        *(unsigned int *)(a + 0xA14) |= 0x20000000U;
}

void fn_80099A28(void *actor)
{
    struct Position99A28 { float x, y, z; };
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    unsigned char *a = actor;

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    *(unsigned int *)(a + 0x8C) &= ~0x700U;
    *(unsigned int *)(a + 0x8C) &= ~0x3000U;
    *(unsigned int *)(a + 0x8C) |= 0x10110000U;
    *(void **)(a + 0x1060) = fn_800F47C8(-1, 0x40007, 0xC0, 0, 0.0f, 255,
        *(float *)(a + 0x60), *(float *)(a + 0x64), *(float *)(a + 0x68), 0x202, 0);
    *(struct Position99A28 *)(a + 0x7AC) = *(struct Position99A28 *)(a + 0x60);
    a[0x90]++;
}

void fn_80099AE4(void *actor) {
}

void fn_80099AE8(void *actor)
{
    extern void *memset_like();
    extern int fn_80129D10(int, int);
    extern void fn_800E9730(void *, float *, int, int);
    extern int fn_8019D630(void);
    extern void fn_800FE8C0(void *, int, int);
    extern float lbl_80338160;
    unsigned char *a = actor;
    float delta[3];
    signed char random;
    float limit;

    memset_like(delta, 0, sizeof(delta));
    switch (a[0x92]) {
    case 0:
        fn_80129D10(1, 12);
        *(unsigned int *)(a + 0xA14) |= 0x40000000U;
        a[0x92]++;
    case 1:
        delta[1] = -lbl_80338160;
        *(float *)(a + 0x64) += delta[1];
        fn_800E9730(*(void **)(a + 0x304), delta, 1, 0);
        limit = *(float *)(a + 0x7B0) - 30.0f;
        if (*(float *)(a + 0x64) <= limit) {
            *(float *)(a + 0x64) = limit;
            *(float *)(a + 0xA4) = 0.0f;
            a[0x92]++;
        }
        break;
    case 2:
        *(float *)(a + 0xA4) += lbl_80338160;
        random = fn_8019D630();
        random %= 2;
        *(float *)(a + 0x6C) = (float)random * 3.1415927f / 180.0f;
        if (*(float *)(a + 0xA4) > 30.0f) {
            *(float *)(a + 0x6C) = 0.0f;
            fn_800FE8C0(actor, 1, 2);
        }
        break;
    }
}

void fn_80099C78(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338160;
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;

    switch (a[0x92]) {
    case 0:
        if (*(unsigned int **)(a + 0x304) != 0)
            **(unsigned int **)(a + 0x304) &= ~0x04000000U;
        *(float *)(a + 0xA4) = 0.0f;
        a[0x92]++;
        break;
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000U)
            break;
        if ((*(float *)(a + 0xA4) += lbl_80338160) > 900.0f) {
            if (*(unsigned int **)(a + 0x304) != 0)
                **(unsigned int **)(a + 0x304) |= 0x04000000U;
            fn_800FE8C0(actor, 1, 3);
        }
        break;
    }
}

void fn_80099D34(void *actor)
{
    extern void *memset_like();
    extern int fn_80129D10(int, int);
    extern void fn_800E9730(void *, float *, int, int);
    extern int fn_8019D630(void);
    extern void fn_800FE8C0(void *, int, int);
    extern float lbl_80338160;
    unsigned char *a = actor;
    float delta[3];
    signed char random;
    float limit;

    memset_like(delta, 0, sizeof(delta));
    switch (a[0x92]) {
    case 0:
        fn_80129D10(1, 13);
        *(unsigned int *)(a + 0xA14) &= ~0x40000000U;
        a[0x92]++;
    case 1:
        if (*(unsigned int **)(a + 0x304) != 0)
            **(unsigned int **)(a + 0x304) |= 0x04000000U;
        delta[1] = lbl_80338160;
        *(float *)(a + 0x64) += delta[1];
        fn_800E9730(*(void **)(a + 0x304), delta, 1, 0);
        limit = *(float *)(a + 0x7B0);
        if (*(float *)(a + 0x64) >= limit) {
            *(float *)(a + 0x64) = limit;
            *(float *)(a + 0xA4) = 0.0f;
            a[0x92]++;
        }
        break;
    case 2:
        *(float *)(a + 0xA4) += lbl_80338160;
        random = fn_8019D630();
        random %= 2;
        *(float *)(a + 0x6C) = (float)random * 3.1415927f / 180.0f;
        if (*(float *)(a + 0xA4) > 30.0f) {
            *(float *)(a + 0x6C) = 0.0f;
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80099ECC(void *actor)
{
    extern void (*lbl_8021C934[])(void *);
    lbl_8021C934[((unsigned char *)actor)[0x91]](actor);
}

void fn_80099F04(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern int fn_80005378(int, int, float);
    extern void fn_800FE8C0(void *, int, int);
    extern float lbl_801FE74C[];
    unsigned char *a = actor;

    a[0x830] = 0;
    fn_800A3F44(actor, 1);
    if ((*(unsigned int *)(a + 0x7A8) & 0x400U) ||
        (*(unsigned int *)(a + 0xA14) & 0x20000000U)) {
        fn_80005378(2, 10, lbl_801FE74C[0]);
        fn_800FE8C0(actor, 1, 1);
    } else {
        fn_800FE8C0(actor, 1, 0);
    }
}

void fn_80099F8C(void *actor)
{
}

void fn_80099F90(void *actor)
{
}
