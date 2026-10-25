#include "include_asm.h"

INCLUDE_ASM(fn_800300D4)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_800300D4.s"
}

INCLUDE_ASM(fn_800302F8)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_800302F8.s"
}

INCLUDE_ASM(fn_8003049C)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_8003049C.s"
}

INCLUDE_ASM(fn_800305E8)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_800305E8.s"
}

INCLUDE_ASM(fn_80030830)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_80030830.s"
}

INCLUDE_ASM(fn_80030AA0)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_80030AA0.s"
}

INCLUDE_ASM(fn_80030F5C)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_80030F5C.s"
}

extern void (*lbl_802158D0[])(unsigned char *actor);

void fn_80030FC8(unsigned char *actor)
{
    lbl_802158D0[actor[0x91]](actor);
}

INCLUDE_ASM(fn_80031000)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_80031000.s"
}

INCLUDE_ASM(fn_800311A8)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_800311A8.s"
}

INCLUDE_ASM(fn_80031534)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_80031534.s"
}

INCLUDE_ASM(fn_80031700)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_80031700.s"
}

extern void (*lbl_802158F4[])(void *actor);

void fn_8003180C(void *actor)
{
    lbl_802158F4[((unsigned char *)actor)[0x91]](actor);
}

void fn_80031844(void* actor)
{
}

extern int fn_800E36CC(unsigned char *entity);

void fn_80031848(unsigned char *entity)
{
    fn_800E36CC(entity);
}

INCLUDE_ASM(fn_80031868)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_80031868.s"
}

INCLUDE_ASM(fn_800318D8)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_800318D8.s"
}

INCLUDE_ASM(fn_80031A20)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_80031A20.s"
}

extern int fn_80031A20(void *actor);

void fn_80032020(void *actor)
{
    fn_80031A20(actor);
}

extern int fn_80031A20(void *actor);

void fn_80032040(void *actor)
{
    fn_80031A20(actor);
}

INCLUDE_ASM(fn_80032060)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_80032060.s"
}

INCLUDE_ASM(fn_80032268)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_80032268.s"
}

INCLUDE_ASM(fn_800324C0)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_800324C0.s"
}

INCLUDE_ASM(fn_80032CB8)
{
#include "asm/nonmatchings/game/actor_controller_05_tail/fn_80032CB8.s"
}

void fn_80032CF4(void *actor) {
}
