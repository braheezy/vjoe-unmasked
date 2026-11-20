#include "include_asm.h"

void fn_800AC5D4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021E258[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    unsigned char *context = lbl_803381B0;

    *(float *)(a + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0) {
        if (*(float *)(a + 0x64) > *(float *)(a + 0x2E0)) {
            *(float *)(a + 0x260) = *(float *)(a + 0x2E0);
            *(float *)(a + 0x64) = *(float *)(a + 0x2E0);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000))
            lbl_8021E258[a[0x90]](actor);
        else
            a[0x830] = 0;
        if (*(unsigned int *)(a + 0x7A8) & 1)
            *(float *)(a + 0x60) = 0.0f;
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(a + 0x7A8) < 0)
        fn_800A402C(actor);
    else
        fn_800DD4C4(actor);
}

void fn_800AC6C8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    struct ActorState {
        unsigned char pad00[0x90];
        unsigned char state;
        unsigned char pad91[0xF1B];
        short timer;
    };
    struct ActorState *a = actor;
    unsigned char *sub = (unsigned char *)a + 0x5E8;
    unsigned char *context;
    unsigned char *linked;
    unsigned int flags;

    if (a->state != 3 && *(short *)(sub + 0x102) != 0) {
        a->timer = 1000;
        context = lbl_803381B0;
        flags = *(unsigned int *)(context + 0xAA4);
        linked = *(unsigned char **)(sub + 0xC0);
        if ((flags & 0x40000000u) &&
            context[0x52453] != 0) {
            flags = *(unsigned int *)(linked + 0x38);
            if (flags & 0x100000u) {
                fn_800FE8C0(actor, 2, 3);
            } else if (flags & 0x40) {
                fn_800FE8C0(actor, 2, 6);
            } else if (flags & 0x10) {
                fn_800FE8C0(actor, 2, 5);
            } else {
                fn_800FE8C0(actor, 2, 4);
            }
        }
    }
}

void fn_800AC784(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8021E2B4[];
    extern int fn_800A0740(void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801A8D30(void *, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    float scale = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(a + 0x2E8) = 100.0f;
    *(unsigned int *)(a + 0x8C) =
        (*(unsigned int *)(a + 0x8C) & ~0x8000u) | 0x10100010u;
    fn_800A0740(actor, 1000);
    fn_800DD9A0(actor, lbl_8021E2B4);
    fn_801A8D30(actor, 1.0f);
    fn_800FE808(actor, *(float *)(a + 0x7F0) * scale, *(float *)(a + 0x70));
    *(float *)(a + 0x7F0) = 56.0f;
    fn_800FE8C0(actor, 1, 1);
}

extern void (*lbl_8021E274[])(void *actor);

void fn_800AC838(void *actor)
{
    lbl_8021E274[((unsigned char *)actor)[0x91]](actor);
}

extern void fn_800FE8C0(void *, int, int);

void fn_800AC870(void *actor)
{
    if (*(float *)((unsigned char *)actor + 0x64) <=
        *(float *)((unsigned char *)actor + 0x2D4) + 30.000002f) {
        fn_800FE8C0(actor, 3, 0);
    }
}

void fn_800AC8B8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_8021E324[];
    extern void fn_800FE808(void *, float, float);
    extern void *fn_800DD9A0(void *, void *);
    struct Actor {
        unsigned char pad00[0x64];
        float y, z, rotation, direction;
        unsigned char pad74[4];
        float scaleX, scaleY, scaleZ;
        unsigned char pad84[8];
        unsigned int flags;
        unsigned char pad90[2];
        unsigned char state, count;
        unsigned char pad94;
        unsigned char variant;
        unsigned char pad96[0xE];
        float timer;
        unsigned char padA8[0xCC];
        unsigned int collision;
        unsigned char pad178[0xE8];
        float groundY;
        unsigned char pad264[0x13];
        unsigned char opacity;
        unsigned char pad278[0x5C];
        float floorY;
        unsigned char pad2D8[0x24];
        unsigned int surface;
        unsigned char pad300[0x496];
        unsigned char flag796, flag797;
        unsigned char pad798[0x14];
        float initialY, initialSpeed, initialTimer;
        unsigned char pad7B8[0x2F];
        unsigned char airborne;
        unsigned int motionFlags;
        float velocityY, speed;
    };
    struct Actor *a = actor;
    struct Actor *player = (struct Actor *)lbl_802C6280;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);
    float distance;

    if (!(*(unsigned int *)(context + 0xA80) & 0x2000)) {
        a->velocityY -= step * 2.0f;
        if (a->velocityY < -22.0f) a->velocityY = -22.0f;
        a->y += a->velocityY * step;
    }
    if ((a->surface & 0xFF000000u) != 0x7F000000u &&
        a->y < a->floorY + 30.000002f) {
        a->groundY = a->floorY + 30.000002f;
        a->y = a->floorY + 30.000002f;
        a->motionFlags = 0;
        a->velocityY = 0.0f;
        a->speed = 0.0f;
        a->airborne = 0;
    }
    switch (a->state) {
    case 0:
        a->airborne = 1;
        if (a->direction >= 1.5707964f)
            a->direction = 3.1415927f;
        else
            a->direction = 0.0f;
        a->motionFlags = 0x80000100u;
        if (a->direction > 1.5707964f)
            a->motionFlags = 0x81000100u;
        else
            a->motionFlags = 0x82000100u;
        a->velocityY = a->initialY;
        a->speed = a->initialSpeed;
        a->timer = a->initialTimer;
        a->flag796 = 0;
        ++a->state;
        /* fall through */
    case 1:
        a->scaleX += step * 0.09f;
        if (a->scaleX > 1.0f) a->scaleX = 1.0f;
        a->scaleY += step * 0.09f;
        if (a->scaleY > 1.0f) a->scaleY = 1.0f;
        a->scaleZ += step * 0.09f;
        if (a->scaleZ > 1.0f) a->scaleZ = 1.0f;
        a->timer -= step;
        if (a->timer > 0.0f)
            a->velocityY = step * 2.0f;
        else
            a->velocityY += step * 1.4f;
        if (a->variant == 1) {
            distance = a->z - player->z;
            if (distance < 0.0f) distance = -distance;
            if (distance < 450.0f) {
                a->timer = 0.0f;
                a->count = 1;
            }
            if (a->count) {
                a->speed -= step * 4.0f;
                if (a->speed < 2.8f) a->speed = 2.8f;
            }
            a->rotation -= step * 0.19634955f;
            while (a->rotation >= 3.1415927f) a->rotation -= 6.2831855f;
            while (a->rotation <= -3.1415927f) a->rotation += 6.2831855f;
        } else {
            a->rotation -= step * 1.5707964f;
            while (a->rotation >= 3.1415927f) a->rotation -= 6.2831855f;
            while (a->rotation <= -3.1415927f) a->rotation += 6.2831855f;
        }
        fn_800FE808(actor, a->speed * step, a->direction);
        if ((a->surface & 0xFF000000u) != 0x7F000000u &&
            a->y <= a->floorY + 30.000002f) {
            a->count = 0;
            ++a->state;
        } else if (a->collision & 0x20) {
            fn_800FE8C0(actor, 3, 0);
        } else if (!a->flag797) {
            if (a->flag796)
                fn_800FE8C0(actor, 3, 0);
            else
                fn_800DD9A0(actor, lbl_8021E324);
        }
        break;
    case 2:
        a->airborne = 1;
        a->velocityY = 12.0f - a->count * 2.0f;
        if (a->velocityY < 1.0f) a->velocityY = 1.0f;
        if (a->variant == 1) {
            a->speed = 8.4f - a->count * 2.0f;
            if (a->speed < 1.0f) a->speed = 1.0f;
        } else {
            a->speed = 22.4f - a->count * 2.0f;
            if (a->speed < 1.0f) a->speed = 1.0f;
        }
        a->timer = 3.1415927f - a->count * 0.19634955f * 2.0f;
        if (a->timer < 0.0f) a->timer = 0.0f;
        a->motionFlags = 0x80000100u;
        if (a->direction > 1.5707964f)
            a->motionFlags = 0x81000100u;
        else
            a->motionFlags = 0x82000100u;
        ++a->state;
        /* fall through */
    case 3:
        fn_800FE808(actor, a->speed * step, a->direction);
        if (a->variant == 1) {
            a->rotation -= step * 0.19634955f;
            while (a->rotation >= 3.1415927f) a->rotation -= 6.2831855f;
            while (a->rotation <= -3.1415927f) a->rotation += 6.2831855f;
        } else {
            a->rotation -= a->timer * step;
            while (a->rotation >= 3.1415927f) a->rotation -= 6.2831855f;
            while (a->rotation <= -3.1415927f) a->rotation += 6.2831855f;
        }
        if (a->collision & 0x20) {
            fn_800FE8C0(actor, 3, 0);
        } else if (a->y <= a->floorY + 30.000002f && !a->airborne) {
            a->opacity = 0x80;
            a->flags = (a->flags & ~0x700u) | 0x10100050u;
            if (++a->count <= 4)
                a->state = 2;
            else
                fn_800FE8C0(actor, 3, 0);
        }
        break;
    }
}

void fn_800AD018(void *actor) {
}

void fn_800AD01C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FF514[], lbl_801FF518[], lbl_801FF51C[];
    extern void *fn_800A2080(void *, void *);
    extern int fn_80129D10(int, int);
    struct Actor {
        unsigned char pad00[0x78];
        float scaleX, scaleY, scaleZ;
        unsigned char pad84[8];
        unsigned int flags;
        unsigned char pad90[2];
        unsigned char state;
        unsigned char pad93[0x11];
        float timer;
        unsigned char padA8[0x6EE];
        unsigned char flag796;
        unsigned char pad797[0x11];
        unsigned int status;
        unsigned char pad7AC[0x838];
        void *effect;
    };
    struct Actor *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    void *effect;

    switch (a->state) {
    case 0:
        a->status |= 0x10;
        a->flags &= ~0x9004u;
        effect = fn_800A2080(actor, 0);
        fn_80129D10(0, 0x70);
        if (effect == 0)
            a->status |= 0x80000000u;
        a->scaleX = lbl_801FF514[0];
        a->effect = effect;
        a->scaleY = lbl_801FF514[0];
        a->scaleZ = lbl_801FF514[0];
        a->timer = lbl_801FF518[0];
        a->flag796 = 0;
        ++a->state;
        break;
    case 1:
        a->timer += step;
        if (!(a->timer < lbl_801FF51C[0]))
            a->status |= 0x80000000u;
        break;
    }
}

void fn_800AD118(void* actor)
{
}

void fn_800AD11C(void *actor)
{
}

void fn_800AD120(void *actor) {
}

extern void (*lbl_8021E35C[4])(void *actor);

void fn_800AD124(void *actor)
{
    lbl_8021E35C[((unsigned char *)actor)[0x90]](actor);
}

extern unsigned char *lbl_803381B0;

typedef struct ActorA8Init {
    unsigned char pad00[0x70];
    float angle;
    unsigned char pad74[0x18];
    unsigned int flags;
    unsigned char state;
    unsigned char pad91[4];
    unsigned char bit;
    unsigned char pad96[0xFE];
    float angle194;
} ActorA8Init;

typedef struct ActorA8Context {
    unsigned char pad00[0x144];
    unsigned int bits[8];
} ActorA8Context;

void fn_800AD15C(void *actor)
{
    ActorA8Init *a = actor;
    ActorA8Context *context = (ActorA8Context *)lbl_803381B0;
    unsigned int bit;

    a->flags = (a->flags & ~0x300u) | 0x10100000u;
    bit = a->bit;
    if (context->bits[bit >> 5] & (0x80000000u >> (bit & 31))) {
        a->angle194 = 0.0f;
        a->angle = 0.0f;
    } else {
        a->angle194 = 3.1415927410125732f;
        a->angle = 3.1415927410125732f;
    }
    a->state = 1;
}

void fn_800AD1BC(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FF528[], lbl_801FF52C[], lbl_801FF530[];
    extern const float lbl_801FF534[], lbl_801FF538[], lbl_801FF53C[], lbl_801FF540[];
    extern void fn_800D75D4(int);
    extern int fn_80129D10(int, int);
    extern int abs(int);
    struct Actor {
        unsigned char pad00[0x64];
        float y, z;
        unsigned char pad6C[4];
        float angle;
        unsigned char pad74[0x1D];
        unsigned char state;
        unsigned char pad92[3];
        unsigned char direction;
        unsigned char pad96[0xE];
        float timer, speed;
    };
    struct Actor *a = actor;
    struct Actor *player = (struct Actor *)lbl_802C6280;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);
    unsigned int bit;
    int dz, dy;

    switch (a->state) {
    case 0:
        bit = a->direction;
        if (((ActorA8Context *)context)->bits[bit >> 5] & (0x80000000u >> (bit & 31)))
            break;
        dz = (int)(a->z - player->z);
        dy = (int)(a->y - player->y);
        dz = abs(dz);
        dy = abs(dy);
        if (dz >= 100 || dy >= 100)
            break;
        ++a->state;
        a->timer = lbl_801FF528[0];
        if (a->z > player->z)
            a->direction = 0;
        else
            a->direction = 1;
        fn_800D75D4(15);
        fn_80129D10(1, 22);
        break;
    case 1:
        if (a->direction == 0)
            a->angle += ((lbl_801FF52C[0] - a->speed) * lbl_801FF530[0] / lbl_801FF534[0]) * step;
        else if (a->direction == 1)
            a->angle -= ((lbl_801FF52C[0] - a->speed) * lbl_801FF530[0] / lbl_801FF534[0]) * step;
        a->speed += step * lbl_801FF538[0];
        if (a->speed >= lbl_801FF52C[0])
            a->speed = lbl_801FF53C[0];
        a->timer -= lbl_801FF52C[0] - a->speed * step;
        if (a->timer < lbl_801FF540[0]) {
            a->angle = lbl_801FF540[0];
            a->timer = lbl_801FF540[0];
            ++a->state;
        }
        break;
    }
}

void fn_800AD3C4(void *actor) {
    ((unsigned char *)actor)[0x90] = 1;
}

void fn_800AD3D0(void *actor) {
    ((unsigned char *)actor)[0x90] = 1;
}
