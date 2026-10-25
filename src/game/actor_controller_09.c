#include "include_asm.h"

INCLUDE_ASM(fn_8004147C)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_8004147C.s"
}

INCLUDE_ASM(fn_800416D0)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_800416D0.s"
}

INCLUDE_ASM(fn_80041B48)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_80041B48.s"
}

INCLUDE_ASM(fn_80041E0C)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_80041E0C.s"
}

INCLUDE_ASM(fn_80041EE0)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_80041EE0.s"
}

INCLUDE_ASM(fn_800421B0)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_800421B0.s"
}

INCLUDE_ASM(fn_80042E64)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_80042E64.s"
}

INCLUDE_ASM(fn_80043928)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_80043928.s"
}

INCLUDE_ASM(fn_80043FB4)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_80043FB4.s"
}

INCLUDE_ASM(fn_8004401C)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_8004401C.s"
}

INCLUDE_ASM(fn_800442C0)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_800442C0.s"
}

INCLUDE_ASM(fn_800445D8)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_800445D8.s"
}

INCLUDE_ASM(fn_80044880)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_80044880.s"
}

INCLUDE_ASM(fn_80044AEC)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_80044AEC.s"
}

INCLUDE_ASM(fn_80044CDC)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_80044CDC.s"
}

INCLUDE_ASM(fn_80044E8C)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_80044E8C.s"
}

INCLUDE_ASM(fn_80044F0C)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_80044F0C.s"
}

void fn_80045428(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 1);
}

void fn_80045450(void *actor) {
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000U;
}

extern int fn_800E36CC(unsigned char *entity);

void fn_80045460(unsigned char *entity)
{
    fn_800E36CC(entity);
}

INCLUDE_ASM(fn_80045480)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_80045480.s"
}

INCLUDE_ASM(fn_80045684)
{
#include "asm/nonmatchings/game/actor_controller_09/fn_80045684.s"
}
