#include "include_asm.h"

INCLUDE_ASM(fn_80012E44)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80012E44.s"
}

INCLUDE_ASM(fn_80013018)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80013018.s"
}

INCLUDE_ASM(fn_800133F8)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_800133F8.s"
}

int fn_800137E0(void* actor, int unused) {
    float lower = *(volatile float*)((char*)actor + 0x2D4);
    float upper = *(volatile float*)((char*)actor + 0xB1C);
    if (upper < lower) {
        return 0;
    }
    return 1;
}

INCLUDE_ASM(fn_80013800)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80013800.s"
}

INCLUDE_ASM(fn_80013A64)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80013A64.s"
}

INCLUDE_ASM(fn_80013C10)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80013C10.s"
}

INCLUDE_ASM(fn_80013F14)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80013F14.s"
}

INCLUDE_ASM(fn_800141F0)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_800141F0.s"
}

INCLUDE_ASM(fn_800145F8)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_800145F8.s"
}

INCLUDE_ASM(fn_80014A3C)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80014A3C.s"
}

INCLUDE_ASM(fn_80014BD4)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80014BD4.s"
}

INCLUDE_ASM(fn_80014DD0)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80014DD0.s"
}

INCLUDE_ASM(fn_80014EF8)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80014EF8.s"
}

INCLUDE_ASM(fn_80015054)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80015054.s"
}

INCLUDE_ASM(fn_8001560C)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_8001560C.s"
}

INCLUDE_ASM(fn_80015F7C)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80015F7C.s"
}

INCLUDE_ASM(fn_80016638)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80016638.s"
}

INCLUDE_ASM(fn_80016FC0)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80016FC0.s"
}

INCLUDE_ASM(fn_80017588)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80017588.s"
}

INCLUDE_ASM(fn_80017C78)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80017C78.s"
}

INCLUDE_ASM(fn_8001815C)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_8001815C.s"
}

INCLUDE_ASM(fn_8001887C)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_8001887C.s"
}

INCLUDE_ASM(fn_800189E4)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_800189E4.s"
}

void fn_80018CE0(void* actor) {
    *(unsigned int*)((unsigned char*)actor + 0x17C) &= ~0x003F0000U;
}

extern void fn_8005D564(void* actor, int arg1, int arg2);

void fn_80018CF0(void* actor, int arg1, int arg2) {
    unsigned char type = *((unsigned char*)actor + 0x94);
    if (type == 8 || type == 0x81) {
        return;
    }
    if (type == 0x14) {
        fn_8005D564(actor, arg1, arg2);
    } else {
        if (arg2 == 2) {
            *(unsigned int*)((unsigned char*)actor + 0x17C) &= ~0x03000000U;
        } else if (arg2 == 0) {
            *(unsigned int*)((unsigned char*)actor + 0x17C) = (*(unsigned int*)((unsigned char*)actor + 0x17C) | 0x02000000U) & ~0x01000000U;
        } else {
            *(unsigned int*)((unsigned char*)actor + 0x17C) = (*(unsigned int*)((unsigned char*)actor + 0x17C) & ~0x02000000U) | 0x01000000U;
        }
        if (arg1 == 2) {
            *(unsigned int*)((unsigned char*)actor + 0x17C) &= ~0x00C00000U;
        } else if (arg1 == 0) {
            *(unsigned int*)((unsigned char*)actor + 0x17C) = (*(unsigned int*)((unsigned char*)actor + 0x17C) | 0x00800000U) & ~0x00400000U;
        } else {
            *(unsigned int*)((unsigned char*)actor + 0x17C) = (*(unsigned int*)((unsigned char*)actor + 0x17C) & ~0x00800000U) | 0x00400000U;
        }
    }
}

INCLUDE_ASM(fn_80018DA8)
{
#include "asm/nonmatchings/game/actor_common_actions_tail/fn_80018DA8.s"
}
