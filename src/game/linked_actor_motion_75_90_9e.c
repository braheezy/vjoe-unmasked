#include "include_asm.h"

INCLUDE_ASM(fn_8008ADC4)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008ADC4.s"
}

void fn_8008AF00(void* actor) {
    extern void* fn_800DD9A0(void*, void*);
    extern unsigned char lbl_8021BCC0[];

    *(unsigned int*)((char*)actor + 0x8c) =
        (*(unsigned int*)((char*)actor + 0x8c) & ~0x700) | 0x10100000;
    fn_800DD9A0(actor, lbl_8021BCC0);
    *(short*)((char*)actor + 0xfac) = 1000;
    *(float*)((char*)actor + 0x9dc) = 300.0f;
    if (*(unsigned char*)((char*)actor + 0x95) == 1) {
        *(unsigned char*)((char*)actor + 0x91) = 4;
    }
    *(unsigned char*)((char*)actor + 0x90) = 1;
    *(float*)((char*)actor + 0xa4) = 1.0f;
}

INCLUDE_ASM(fn_8008AF80)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008AF80.s"
}

INCLUDE_ASM(fn_8008B094)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008B094.s"
}

INCLUDE_ASM(fn_8008B368)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008B368.s"
}

INCLUDE_ASM(fn_8008B444)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008B444.s"
}

INCLUDE_ASM(fn_8008B6A8)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008B6A8.s"
}

INCLUDE_ASM(fn_8008B7C8)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008B7C8.s"
}

INCLUDE_ASM(fn_8008BAA4)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008BAA4.s"
}

INCLUDE_ASM(fn_8008BC4C)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008BC4C.s"
}

void fn_8008BCF4(void* actor) {
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 0, 0);
}

INCLUDE_ASM(fn_8008BD1C)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008BD1C.s"
}

void fn_8008BDB8(void* actor) {
}

void fn_8008BDBC(void* actor, void* linked_actor) {
    extern void fn_800FE8C0(void*, int, int);
    *(void**)((char*)actor + 0x109c) = linked_actor;
    *(unsigned short*)((char*)actor + 0x9b4) =
        *(unsigned short*)((char*)linked_actor + 0x1260);
    *(unsigned int*)((char*)actor + 0x790) |= 0x08000000;
    fn_800FE8C0(actor, 1, 2);
}

INCLUDE_ASM(fn_8008BE04)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008BE04.s"
}

INCLUDE_ASM(fn_8008BE94)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008BE94.s"
}

INCLUDE_ASM(fn_8008BF4C)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008BF4C.s"
}

INCLUDE_ASM(fn_8008C05C)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008C05C.s"
}

INCLUDE_ASM(fn_8008C204)
{
#include "asm/nonmatchings/game/linked_actor_motion_75_90_9e/fn_8008C204.s"
}
