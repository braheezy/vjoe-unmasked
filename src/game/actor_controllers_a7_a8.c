#include "include_asm.h"

INCLUDE_ASM(fn_800AC5D4)
{
#include "asm/nonmatchings/game/actor_controllers_a7_a8/fn_800AC5D4.s"
}

INCLUDE_ASM(fn_800AC6C8)
{
#include "asm/nonmatchings/game/actor_controllers_a7_a8/fn_800AC6C8.s"
}

INCLUDE_ASM(fn_800AC784)
{
#include "asm/nonmatchings/game/actor_controllers_a7_a8/fn_800AC784.s"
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

INCLUDE_ASM(fn_800AC8B8)
{
#include "asm/nonmatchings/game/actor_controllers_a7_a8/fn_800AC8B8.s"
}

void fn_800AD018(void *actor) {
}

INCLUDE_ASM(fn_800AD01C)
{
#include "asm/nonmatchings/game/actor_controllers_a7_a8/fn_800AD01C.s"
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

INCLUDE_ASM(fn_800AD1BC)
{
#include "asm/nonmatchings/game/actor_controllers_a7_a8/fn_800AD1BC.s"
}

void fn_800AD3C4(void *actor) {
    ((unsigned char *)actor)[0x90] = 1;
}

void fn_800AD3D0(void *actor) {
    ((unsigned char *)actor)[0x90] = 1;
}
