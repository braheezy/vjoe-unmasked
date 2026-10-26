#include "include_asm.h"

INCLUDE_ASM(fn_8009A538)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009A538.s"
}

INCLUDE_ASM(fn_8009A99C)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009A99C.s"
}

INCLUDE_ASM(fn_8009AE8C)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009AE8C.s"
}

INCLUDE_ASM(fn_8009B300)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009B300.s"
}

INCLUDE_ASM(fn_8009B938)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009B938.s"
}

INCLUDE_ASM(fn_8009BD64)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009BD64.s"
}

INCLUDE_ASM(fn_8009C30C)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009C30C.s"
}

INCLUDE_ASM(fn_8009C61C)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009C61C.s"
}

INCLUDE_ASM(fn_8009CA88)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009CA88.s"
}

INCLUDE_ASM(fn_8009CDC4)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009CDC4.s"
}

void fn_8009CE0C(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8009CE34(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_8009CE44(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8009CE6C(void *actor) {
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_8009CE7C(void *actor) {
}

INCLUDE_ASM(fn_8009CE80)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009CE80.s"
}

void fn_8009CED8(void *actor)
{
}

INCLUDE_ASM(fn_8009CEDC)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009CEDC.s"
}

INCLUDE_ASM(fn_8009D08C)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009D08C.s"
}

void fn_8009D180(void* actor)
{
}

void fn_8009D184(void *actor)
{
    *(unsigned int *)((char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_8009D194(void *actor) {
}

void fn_8009D198(void *actor) {
}

void fn_8009D19C(void *actor)
{
}

INCLUDE_ASM(fn_8009D1A0)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009D1A0.s"
}

INCLUDE_ASM(fn_8009D34C)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009D34C.s"
}

INCLUDE_ASM(fn_8009D400)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009D400.s"
}

void fn_8009D460(void *actor) {
}

INCLUDE_ASM(fn_8009D464)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009D464.s"
}

INCLUDE_ASM(fn_8009D4CC)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009D4CC.s"
}

void fn_8009D754(void *actor)
{
}

INCLUDE_ASM(fn_8009D758)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009D758.s"
}

void fn_8009D8BC(void *actor)
{
    extern void fn_800A270C(void *, int);
    if (*(short *)((unsigned char *)actor + 0x6EA) != 0)
        fn_800A270C(actor, 100);
}

INCLUDE_ASM(fn_8009D8EC)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009D8EC.s"
}

void fn_8009DA08(void *actor)
{
    extern void (*lbl_8021CEB0[])(void *);
    lbl_8021CEB0[*((unsigned char *)actor + 0x91)](actor);
}

INCLUDE_ASM(fn_8009DA40)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009DA40.s"
}

INCLUDE_ASM(fn_8009DA7C)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009DA7C.s"
}

INCLUDE_ASM(fn_8009E168)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009E168.s"
}

void fn_8009E3D4(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 0, 0);
}

INCLUDE_ASM(fn_8009E3FC)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009E3FC.s"
}

void fn_8009E478(void *actor) {
}

INCLUDE_ASM(fn_8009E47C)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009E47C.s"
}

extern unsigned char *lbl_803381B0;

extern void *lbl_802C7234[];

void fn_8009E528(void *actor)
{
    *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x2000;
    lbl_802C7234[0] = actor;
}

void fn_8009E544(void *actor) {
    *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x2000U;
    lbl_802C7234[0] = 0;
}

void fn_8009E564(void *actor, void *parent)
{
    *(void **)((unsigned char *)actor + 0x1060) = parent;
    *(unsigned int *)((unsigned char *)actor + 0xA14) |= 0x88000000U;
    *(unsigned int *)((unsigned char *)actor + 0x790) |= 0x08000000U;
    if (*(unsigned int **)((unsigned char *)actor + 0x304))
        **(unsigned int **)((unsigned char *)actor + 0x304) &= ~0x04000000U;
}

INCLUDE_ASM(fn_8009E59C)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009E59C.s"
}

INCLUDE_ASM(fn_8009E680)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009E680.s"
}

INCLUDE_ASM(fn_8009E8E4)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009E8E4.s"
}

INCLUDE_ASM(fn_8009E9A4)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009E9A4.s"
}

void fn_8009EAC0(void *actor) {
}

INCLUDE_ASM(fn_8009EAC4)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009EAC4.s"
}

void fn_8009ECA8(void *actor)
{
    extern void (*lbl_8021CFB8[])(void *);
    lbl_8021CFB8[*(unsigned char *)((unsigned char *)actor + 0x91)](actor);
}

void fn_8009ECE0(void *actor) {
}

INCLUDE_ASM(fn_8009ECE4)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009ECE4.s"
}

INCLUDE_ASM(fn_8009ED88)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009ED88.s"
}

INCLUDE_ASM(fn_8009EEB4)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009EEB4.s"
}

INCLUDE_ASM(fn_8009F020)
{
#include "asm/nonmatchings/game/actor_controllers_91_tail_9f/fn_8009F020.s"
}

void fn_8009F0F0(void *actor) {
}

void fn_8009F0F4(void *actor) {
}
