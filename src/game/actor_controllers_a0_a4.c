#include "include_asm.h"

INCLUDE_ASM(fn_800A4344)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A4344.s"
}

void fn_800A4458(void *actor)
{
}

INCLUDE_ASM(fn_800A445C)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A445C.s"
}

INCLUDE_ASM(fn_800A457C)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A457C.s"
}

INCLUDE_ASM(fn_800A4640)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A4640.s"
}

void fn_800A47EC(void *actor)
{
    extern void (*lbl_8021D7E8[])(void *);
    lbl_8021D7E8[((unsigned char *)actor)[0x91]](actor);
}

INCLUDE_ASM(fn_800A4824)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A4824.s"
}

INCLUDE_ASM(fn_800A4D18)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A4D18.s"
}

INCLUDE_ASM(fn_800A5158)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A5158.s"
}

INCLUDE_ASM(fn_800A51BC)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A51BC.s"
}

INCLUDE_ASM(fn_800A5578)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A5578.s"
}

INCLUDE_ASM(fn_800A58B0)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A58B0.s"
}

void fn_800A598C(void *actor)
{
    extern void (*lbl_8021D80C[])(void *);
    lbl_8021D80C[((unsigned char *)actor)[0x91]](actor);
}

INCLUDE_ASM(fn_800A59C4)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A59C4.s"
}

void fn_800A5A28(void *actor) {
    unsigned char *bytes = (unsigned char *)actor;
    bytes[0x277] -= 8;
    if (bytes[0x277] <= 9) {
        *(unsigned int *)(bytes + 0x7A8) |= 0x80000000U;
    }
}

void fn_800A5A50(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800A5A78(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_800A5A88(void *actor) {
}

INCLUDE_ASM(fn_800A5A8C)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A5A8C.s"
}

INCLUDE_ASM(fn_800A5BC0)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A5BC0.s"
}

INCLUDE_ASM(fn_800A5CB4)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A5CB4.s"
}

INCLUDE_ASM(fn_800A5D38)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A5D38.s"
}

INCLUDE_ASM(fn_800A5E70)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A5E70.s"
}

void fn_800A5F20(void *actor)
{
    extern void (*lbl_8021D9D0[])(void *);
    lbl_8021D9D0[*((unsigned char *)actor + 0x91)](actor);
}

INCLUDE_ASM(fn_800A5F58)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A5F58.s"
}

void fn_800A5FA0(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800A5FC8(void *actor) {
    *(unsigned int *)((char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_800A5FD8(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800A6000(void *actor)
{
    *(unsigned int *)((char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_800A6010(void *actor) {
}

INCLUDE_ASM(fn_800A6014)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A6014.s"
}

INCLUDE_ASM(fn_800A61AC)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A61AC.s"
}

INCLUDE_ASM(fn_800A62D8)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A62D8.s"
}

INCLUDE_ASM(fn_800A63E4)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A63E4.s"
}

INCLUDE_ASM(fn_800A6764)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A6764.s"
}

INCLUDE_ASM(fn_800A686C)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A686C.s"
}

INCLUDE_ASM(fn_800A6920)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A6920.s"
}

void fn_800A6A80(void *actor)
{
    extern void (*lbl_8021DB58[])(void *);
    lbl_8021DB58[((unsigned char *)actor)[0x91]](actor);
}

INCLUDE_ASM(fn_800A6AB8)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A6AB8.s"
}

INCLUDE_ASM(fn_800A6B00)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A6B00.s"
}

INCLUDE_ASM(fn_800A6CB8)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A6CB8.s"
}

INCLUDE_ASM(fn_800A7008)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A7008.s"
}

INCLUDE_ASM(fn_800A7384)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A7384.s"
}

INCLUDE_ASM(fn_800A764C)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A764C.s"
}

INCLUDE_ASM(fn_800A7714)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A7714.s"
}

void fn_800A7AAC(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800A7AD4(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_800A7AE4(void* actor) {
}

INCLUDE_ASM(fn_800A7AE8)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A7AE8.s"
}

void fn_800A7B9C(void *actor)
{
}

INCLUDE_ASM(fn_800A7BA0)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A7BA0.s"
}

void fn_800A7C04(void *actor)
{
    extern unsigned char lbl_8021DC98[];
    extern void fn_800DDA94(void *, void *, int);
    fn_800DDA94(actor, lbl_8021DC98, 7);
}

INCLUDE_ASM(fn_800A7C30)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A7C30.s"
}

void fn_800A7C78(void *actor) {
}

void fn_800A7C7C(void *actor) {
}

INCLUDE_ASM(fn_800A7C80)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A7C80.s"
}

INCLUDE_ASM(fn_800A7E48)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A7E48.s"
}

INCLUDE_ASM(fn_800A7EF8)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A7EF8.s"
}

INCLUDE_ASM(fn_800A7FD8)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A7FD8.s"
}

void fn_800A80AC(void *actor)
{
    extern void (*lbl_8021DE58[])(void *);
    lbl_8021DE58[((unsigned char *)actor)[0x91]](actor);
}

INCLUDE_ASM(fn_800A80E4)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A80E4.s"
}

INCLUDE_ASM(fn_800A8218)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A8218.s"
}

INCLUDE_ASM(fn_800A82E8)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A82E8.s"
}

INCLUDE_ASM(fn_800A838C)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A838C.s"
}

INCLUDE_ASM(fn_800A8484)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A8484.s"
}

INCLUDE_ASM(fn_800A84C4)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A84C4.s"
}

INCLUDE_ASM(fn_800A8624)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A8624.s"
}

void fn_800A86C8(void *actor)
{
    ++*(unsigned char *)((unsigned char *)actor + 0x92);
    *(unsigned char *)((unsigned char *)actor + 0x93) = 0;
    *(float *)((unsigned char *)actor + 0xA4) = 5.0f;
}

INCLUDE_ASM(fn_800A86EC)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A86EC.s"
}

INCLUDE_ASM(fn_800A8748)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A8748.s"
}

INCLUDE_ASM(fn_800A8798)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A8798.s"
}

INCLUDE_ASM(fn_800A88AC)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A88AC.s"
}

INCLUDE_ASM(fn_800A8924)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A8924.s"
}

INCLUDE_ASM(fn_800A8974)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A8974.s"
}

INCLUDE_ASM(fn_800A8AAC)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A8AAC.s"
}

INCLUDE_ASM(fn_800A8E34)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A8E34.s"
}

INCLUDE_ASM(fn_800A8F74)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A8F74.s"
}

INCLUDE_ASM(fn_800A9390)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A9390.s"
}

INCLUDE_ASM(fn_800A9568)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A9568.s"
}

INCLUDE_ASM(fn_800A96A0)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A96A0.s"
}

INCLUDE_ASM(fn_800A979C)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A979C.s"
}

void fn_800A98DC(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 5, 0);
}

INCLUDE_ASM(fn_800A9904)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A9904.s"
}

INCLUDE_ASM(fn_800A9BA0)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A9BA0.s"
}

void fn_800A9BF8(void *actor)
{
    extern void (*lbl_8021DEE4[])(void *);
    lbl_8021DEE4[((unsigned char *)actor)[0x91]](actor);
}

INCLUDE_ASM(fn_800A9C30)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A9C30.s"
}

INCLUDE_ASM(fn_800A9D38)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A9D38.s"
}

void fn_800A9ECC(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

INCLUDE_ASM(fn_800A9EF4)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A9EF4.s"
}

void fn_800A9F78(void *actor) {
}

INCLUDE_ASM(fn_800A9F7C)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800A9F7C.s"
}

INCLUDE_ASM(fn_800AA1F0)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800AA1F0.s"
}

INCLUDE_ASM(fn_800AA2FC)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800AA2FC.s"
}

INCLUDE_ASM(fn_800AA590)
{
#include "asm/nonmatchings/game/actor_controllers_a0_a4/fn_800AA590.s"
}
