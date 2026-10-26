#include "include_asm.h"

INCLUDE_ASM(fn_8004F998)
{
#include "asm/nonmatchings/game/actor_controller_0d_tail/fn_8004F998.s"
}

INCLUDE_ASM(fn_800502A8)
{
#include "asm/nonmatchings/game/actor_controller_0d_tail/fn_800502A8.s"
}

INCLUDE_ASM(fn_800505D4)
{
#include "asm/nonmatchings/game/actor_controller_0d_tail/fn_800505D4.s"
}

INCLUDE_ASM(fn_80050788)
{
#include "asm/nonmatchings/game/actor_controller_0d_tail/fn_80050788.s"
}

void fn_800508F4(void *actor)
{
}

INCLUDE_ASM(fn_800508F8)
{
#include "asm/nonmatchings/game/actor_controller_0d_tail/fn_800508F8.s"
}

INCLUDE_ASM(fn_8005095C)
{
#include "asm/nonmatchings/game/actor_controller_0d_tail/fn_8005095C.s"
}

void fn_80050B58(void *actor) {
}

extern void (*lbl_8021717C[])(void *actor);

void fn_80050B5C(void *actor)
{
    lbl_8021717C[*((unsigned char *)actor + 0x91)](actor);
}

extern void (*lbl_8021719C[10])(void *actor);

void fn_80050B94(void *actor)
{
    lbl_8021719C[((unsigned char *)actor)[0x91]](actor);
}

INCLUDE_ASM(fn_80050BCC)
{
#include "asm/nonmatchings/game/actor_controller_0d_tail/fn_80050BCC.s"
}

INCLUDE_ASM(fn_80050D78)
{
#include "asm/nonmatchings/game/actor_controller_0d_tail/fn_80050D78.s"
}

INCLUDE_ASM(fn_80051100)
{
#include "asm/nonmatchings/game/actor_controller_0d_tail/fn_80051100.s"
}

INCLUDE_ASM(fn_80051270)
{
#include "asm/nonmatchings/game/actor_controller_0d_tail/fn_80051270.s"
}

INCLUDE_ASM(fn_80051368)
{
#include "asm/nonmatchings/game/actor_controller_0d_tail/fn_80051368.s"
}

void fn_80051880(void *actor) {
}

void fn_80051884(void *actor)
{
}

extern void fn_8004DE90(void *actor);

void fn_80051888(void *actor)
{
    fn_8004DE90(actor);
    *(unsigned short *)((unsigned char *)actor + 0x9BE) = 0;
}

INCLUDE_ASM(fn_800518BC)
{
#include "asm/nonmatchings/game/actor_controller_0d_tail/fn_800518BC.s"
}
