#include "include_asm.h"

INCLUDE_ASM(fn_80065A98)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80065A98.s"
}

INCLUDE_ASM(fn_80065E50)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80065E50.s"
}

INCLUDE_ASM(fn_80065FFC)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80065FFC.s"
}

INCLUDE_ASM(fn_800663AC)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_800663AC.s"
}

INCLUDE_ASM(fn_8006667C)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_8006667C.s"
}

INCLUDE_ASM(fn_80066788)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80066788.s"
}

INCLUDE_ASM(fn_80066888)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80066888.s"
}

INCLUDE_ASM(fn_80066A24)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80066A24.s"
}

INCLUDE_ASM(fn_80066BA0)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80066BA0.s"
}

INCLUDE_ASM(fn_80066D2C)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80066D2C.s"
}

INCLUDE_ASM(fn_80066E50)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80066E50.s"
}

INCLUDE_ASM(fn_80067154)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80067154.s"
}

INCLUDE_ASM(fn_800672E4)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_800672E4.s"
}

INCLUDE_ASM(fn_800675E4)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_800675E4.s"
}

INCLUDE_ASM(fn_80067998)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80067998.s"
}

INCLUDE_ASM(fn_80067B04)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80067B04.s"
}

INCLUDE_ASM(fn_80067D0C)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80067D0C.s"
}

INCLUDE_ASM(fn_80067DD0)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80067DD0.s"
}

INCLUDE_ASM(fn_80067EB8)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80067EB8.s"
}

void fn_80067FB8(void *actor) {
    unsigned int *flags = (unsigned int *)((char *)actor + 0xa14);
    *flags &= ~0x04000000u;
    *flags &= ~0x01000000u;
    *(float *)((char *)actor + 0xa04) = 60.0f;
}

INCLUDE_ASM(fn_80067FD8)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80067FD8.s"
}

INCLUDE_ASM(fn_80068020)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80068020.s"
}

INCLUDE_ASM(fn_80068610)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80068610.s"
}

INCLUDE_ASM(fn_800686BC)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_800686BC.s"
}

INCLUDE_ASM(fn_800689F4)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_800689F4.s"
}

INCLUDE_ASM(fn_80068D0C)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80068D0C.s"
}

INCLUDE_ASM(fn_80068E90)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80068E90.s"
}

INCLUDE_ASM(fn_80068EDC)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80068EDC.s"
}

INCLUDE_ASM(fn_80068FE4)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80068FE4.s"
}

INCLUDE_ASM(fn_80069034)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80069034.s"
}

INCLUDE_ASM(fn_8006915C)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_8006915C.s"
}

INCLUDE_ASM(fn_8006921C)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_8006921C.s"
}

INCLUDE_ASM(fn_800692CC)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_800692CC.s"
}

void fn_800696E4(void* actor) {
}

extern void (*lbl_80218958[])(void *);

void fn_800696E8(void *actor)
{
    lbl_80218958[*((unsigned char *)actor + 0x91)](actor);
}

void fn_80069720(void *actor)
{
}

INCLUDE_ASM(fn_80069724)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_80069724.s"
}

INCLUDE_ASM(fn_800697E8)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_800697E8.s"
}

INCLUDE_ASM(fn_800698B8)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_800698B8.s"
}

INCLUDE_ASM(fn_800699C0)
{
#include "asm/nonmatchings/game/actor_controller_18_97/fn_800699C0.s"
}
