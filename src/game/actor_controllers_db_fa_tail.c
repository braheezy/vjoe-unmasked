#include "include_asm.h"

INCLUDE_ASM(fn_800C0264)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C0264.s"
}

INCLUDE_ASM(fn_800C02B4)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C02B4.s"
}

void fn_800C04B4(void* actor) {
}

void fn_800C04B8(void) {
}

void fn_800C04BC(void* actor) {
}

INCLUDE_ASM(fn_800C04C0)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C04C0.s"
}

void fn_800C0538(void* actor) {
}

void fn_800C053C(void* actor)
{
    unsigned char* p = actor;
    *(void**)(*(unsigned char**)(p + 0x304) + 0xC) = p + 0x220;
    p[0x90] = 1;
    *(unsigned int*)(p + 0x8C) |= 0x10100000u;
}

INCLUDE_ASM(fn_800C0560)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C0560.s"
}

void fn_800C0C94(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_800C0CA0(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_800C0CAC(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

INCLUDE_ASM(fn_800C0CB8)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C0CB8.s"
}

INCLUDE_ASM(fn_800C0EBC)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C0EBC.s"
}

INCLUDE_ASM(fn_800C0FC0)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C0FC0.s"
}

INCLUDE_ASM(fn_800C1018)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C1018.s"
}

void fn_800C10A8(void *actor)
{
    extern void (*lbl_8021F4FC[3])(void *);
    lbl_8021F4FC[((unsigned char *)actor)[0x91]](actor);
}

INCLUDE_ASM(fn_800C10E0)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C10E0.s"
}

INCLUDE_ASM(fn_800C1288)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C1288.s"
}

INCLUDE_ASM(fn_800C1640)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C1640.s"
}

void fn_800C16C0(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    ((unsigned char*)actor)[0x830] = 0;
    fn_800FE8C0(actor, 1, 1);
}

INCLUDE_ASM(fn_800C16F0)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C16F0.s"
}

void fn_800C1A08(void* actor) {
}

INCLUDE_ASM(fn_800C1A0C)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C1A0C.s"
}

void fn_800C1A10(void* actor) {
}

INCLUDE_ASM(fn_800C1A14)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C1A14.s"
}

void fn_800C1A8C(void* actor)
{
    extern int fn_80129D10(int, int);
    if (*(short*)((unsigned char*)actor + 0x6E8) != 0) {
        fn_80129D10(0, 0x6E);
    }
}

INCLUDE_ASM(fn_800C1AC0)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C1AC0.s"
}

INCLUDE_ASM(fn_800C1B68)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C1B68.s"
}

void fn_800C232C(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_800C2338(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

INCLUDE_ASM(fn_800C2344)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C2344.s"
}

void fn_800C239C(void* actor) {
}

INCLUDE_ASM(fn_800C23A0)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C23A0.s"
}

INCLUDE_ASM(fn_800C2454)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C2454.s"
}

void fn_800C2540(void* actor) {
}

void fn_800C2544(void* actor) {
    *(unsigned int*)((unsigned char*)actor + 0x7A8) |= 0x80000000u;
}

void fn_800C2554(void* actor) {
}

void fn_800C2558(void* actor) {
}

void fn_800C255C(void* actor) {
}

INCLUDE_ASM(fn_800C2560)
{
#include "asm/nonmatchings/game/actor_controllers_db_fa_tail/fn_800C2560.s"
}

void fn_800C25B8(void* actor) {
}

void fn_800C25BC(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_800C25C8(void* actor) {
}

void fn_800C25CC(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_800C25D8(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

void fn_800C25E4(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

extern int fn_800E36CC(unsigned char *entity);

void fn_800C25F0(unsigned char *actor)
{
    fn_800E36CC(actor);
}
