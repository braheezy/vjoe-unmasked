#include "include_asm.h"

INCLUDE_ASM(fn_800AA66C)
{
#include "asm/nonmatchings/game/actor_controller_a5_front/fn_800AA66C.s"
}

INCLUDE_ASM(fn_800AA73C)
{
#include "asm/nonmatchings/game/actor_controller_a5_front/fn_800AA73C.s"
}

INCLUDE_ASM(fn_800AA864)
{
#include "asm/nonmatchings/game/actor_controller_a5_front/fn_800AA864.s"
}

extern void (*lbl_8021E164[5])(void *actor);

void fn_800AAB48(void *actor)
{
    lbl_8021E164[((unsigned char *)actor)[0x91]](actor);
}

INCLUDE_ASM(fn_800AAB80)
{
#include "asm/nonmatchings/game/actor_controller_a5_front/fn_800AAB80.s"
}

INCLUDE_ASM(fn_800AB000)
{
#include "asm/nonmatchings/game/actor_controller_a5_front/fn_800AB000.s"
}
