#include "include_asm.h"

INCLUDE_ASM(fn_8008C3EC)
{
#include "asm/nonmatchings/game/actor_controller_76_front/fn_8008C3EC.s"
}

INCLUDE_ASM(fn_8008C4E4)
{
#include "asm/nonmatchings/game/actor_controller_76_front/fn_8008C4E4.s"
}

INCLUDE_ASM(fn_8008C7F8)
{
#include "asm/nonmatchings/game/actor_controller_76_front/fn_8008C7F8.s"
}

extern void (*lbl_8021BD68[])(void*);

void fn_8008C8BC(void* actor)
{
    if (*(unsigned int*)((unsigned char*)actor + 0x174) & 0x40) {
        *((unsigned char*)actor + 0x7D0) = 1;
    }
    lbl_8021BD68[*((unsigned char*)actor + 0x91)](actor);
}

INCLUDE_ASM(fn_8008C908)
{
#include "asm/nonmatchings/game/actor_controller_76_front/fn_8008C908.s"
}
