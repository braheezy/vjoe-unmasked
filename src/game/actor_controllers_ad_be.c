#include "include_asm.h"

INCLUDE_ASM(fn_800B5BF0)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B5BF0.s"
}

void fn_800B5CA0(void *actor) {
}

INCLUDE_ASM(fn_800B5CA4)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B5CA4.s"
}

INCLUDE_ASM(fn_800B5D00)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B5D00.s"
}

void fn_800B5D64(void) {
}

INCLUDE_ASM(fn_800B5D68)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B5D68.s"
}

void fn_800B5EBC(void* actor) {
}

void fn_800B5EC0(void *actor) {
}

void fn_800B5EC4(void *actor) {
}

INCLUDE_ASM(fn_800B5EC8)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B5EC8.s"
}

INCLUDE_ASM(fn_800B6010)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B6010.s"
}

INCLUDE_ASM(fn_800B6068)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B6068.s"
}

INCLUDE_ASM(fn_800B6250)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B6250.s"
}

INCLUDE_ASM(fn_800B62E8)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B62E8.s"
}

INCLUDE_ASM(fn_800B63A4)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B63A4.s"
}

INCLUDE_ASM(fn_800B6460)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B6460.s"
}

INCLUDE_ASM(fn_800B6588)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B6588.s"
}

void fn_800B6904(void *actor) {
    extern void (*lbl_8021E6FC[])(void *);
    lbl_8021E6FC[((unsigned char *)actor)[0x91]](actor);
}

INCLUDE_ASM(fn_800B693C)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B693C.s"
}

INCLUDE_ASM(fn_800B6ECC)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B6ECC.s"
}

void fn_800B7138(void *actor) {
}

void fn_800B713C(void *actor) {
}

void fn_800B7140(void *actor) {
}

INCLUDE_ASM(fn_800B7144)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B7144.s"
}

INCLUDE_ASM(fn_800B7214)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B7214.s"
}

INCLUDE_ASM(fn_800B72E4)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B72E4.s"
}

INCLUDE_ASM(fn_800B7490)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B7490.s"
}

void fn_800B7728(void *actor) {
    ((unsigned char *)actor)[0x90] = 1;
}

void fn_800B7734(void *actor) {
    ((unsigned char *)actor)[0x90] = 1;
}

void fn_800B7740(void *actor) {
    ((unsigned char *)actor)[0x90] = 1;
}

INCLUDE_ASM(fn_800B774C)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B774C.s"
}

INCLUDE_ASM(fn_800B7880)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B7880.s"
}

INCLUDE_ASM(fn_800B7908)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B7908.s"
}

INCLUDE_ASM(fn_800B7A80)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B7A80.s"
}

INCLUDE_ASM(fn_800B7CB0)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B7CB0.s"
}

INCLUDE_ASM(fn_800B7FA8)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B7FA8.s"
}

void fn_800B807C(void *actor) {
}

INCLUDE_ASM(fn_800B8080)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B8080.s"
}

void fn_800B8188(void *actor) {
}

INCLUDE_ASM(fn_800B818C)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B818C.s"
}

void fn_800B8240(void *actor) {
}

INCLUDE_ASM(fn_800B8244)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B8244.s"
}

void fn_800B82C4(void *actor) {
}

INCLUDE_ASM(fn_800B82C8)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B82C8.s"
}

void fn_800B8310(void *actor) {
}

void fn_800B8314(void *actor) {
}

INCLUDE_ASM(fn_800B8318)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B8318.s"
}

INCLUDE_ASM(fn_800B83CC)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B83CC.s"
}

void fn_800B841C(void *actor) {
    struct ActorFields {
        unsigned char pad0[0x8c];
        unsigned int flags;
        signed char state;
        unsigned char pad91[0x7a8 - 0x91];
        int active;
        unsigned char pad7ac[0x830 - 0x7ac];
        signed char field830;
        unsigned char pad831[0xfac - 0x831];
        short timer;
    } *a = actor;
    int one = 1;
    a->active = one;
    a->field830 = 0;
    a->timer = 400;
    a->flags = (a->flags & ~0x700u) | 0x10100000u;
    a->state = one;
}

INCLUDE_ASM(fn_800B844C)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B844C.s"
}

void fn_800B8528(void *actor) {
    ((unsigned char *)actor)[0x90] = 1;
}

INCLUDE_ASM(fn_800B8534)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B8534.s"
}

void fn_800B85D0(void *actor) {
    ((unsigned char *)actor)[0x90] = 1;
}

INCLUDE_ASM(fn_800B85DC)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B85DC.s"
}

INCLUDE_ASM(fn_800B8724)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B8724.s"
}

INCLUDE_ASM(fn_800B877C)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B877C.s"
}

INCLUDE_ASM(fn_800B87F0)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B87F0.s"
}

void fn_800B8918(void *actor) {
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

INCLUDE_ASM(fn_800B8940)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B8940.s"
}

void fn_800B8BB0(void *actor) {
}

void fn_800B8BB4(void *actor) {
}

void fn_800B8BB8(void *actor) {
}

void fn_800B8BBC(void *actor) {
    extern void (*lbl_8021EB10[3])(void *);
    lbl_8021EB10[((unsigned char *)actor)[0x90]](actor);
}

INCLUDE_ASM(fn_800B8BF4)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B8BF4.s"
}

INCLUDE_ASM(fn_800B8C54)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B8C54.s"
}

INCLUDE_ASM(fn_800B8E1C)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B8E1C.s"
}

INCLUDE_ASM(fn_800B8EF4)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B8EF4.s"
}

INCLUDE_ASM(fn_800B90A0)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B90A0.s"
}

INCLUDE_ASM(fn_800B9118)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B9118.s"
}

INCLUDE_ASM(fn_800B91B8)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B91B8.s"
}

INCLUDE_ASM(fn_800B927C)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B927C.s"
}

void fn_800B93CC(void *actor) {
    if (((unsigned char *)actor)[0x92] == 0) {
        ((unsigned char *)actor)[0x92]++;
    }
}

INCLUDE_ASM(fn_800B93E4)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B93E4.s"
}

INCLUDE_ASM(fn_800B9DBC)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800B9DBC.s"
}

INCLUDE_ASM(fn_800BA65C)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800BA65C.s"
}

INCLUDE_ASM(fn_800BA6A8)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800BA6A8.s"
}

void fn_800BA834(void *actor) {
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800BA85C(void *actor) {
    extern void (*lbl_8021EB84[])(void *);
    lbl_8021EB84[((unsigned char *)actor)[0x91]](actor);
}

INCLUDE_ASM(fn_800BA894)
{
#include "asm/nonmatchings/game/actor_controllers_ad_be/fn_800BA894.s"
}

void fn_800BAE10(void *actor) {
}

void fn_800BAE14(void *actor) {
}

void fn_800BAE18(void *actor) {
}

void fn_800BAE1C(void *actor) {
}
