#include "include_asm.h"

INCLUDE_ASM(fn_80099F94)
{
#include "asm/nonmatchings/game/actor_controller_91_96_b9_front/fn_80099F94.s"
}

INCLUDE_ASM(fn_8009A108)
{
#include "asm/nonmatchings/game/actor_controller_91_96_b9_front/fn_8009A108.s"
}

INCLUDE_ASM(fn_8009A240)
{
#include "asm/nonmatchings/game/actor_controller_91_96_b9_front/fn_8009A240.s"
}

INCLUDE_ASM(fn_8009A2F0)
{
#include "asm/nonmatchings/game/actor_controller_91_96_b9_front/fn_8009A2F0.s"
}

INCLUDE_ASM(fn_8009A450)
{
#include "asm/nonmatchings/game/actor_controller_91_96_b9_front/fn_8009A450.s"
}

extern void (*lbl_8021C960[])(void *);

void fn_8009A500(void *actor)
{
    lbl_8021C960[((unsigned char *)actor)[0x91]](actor);
}
