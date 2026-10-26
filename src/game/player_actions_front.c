#include "include_asm.h"

INCLUDE_ASM(fn_800F93A4)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800F93A4.s"
}

INCLUDE_ASM(fn_800F93F8)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800F93F8.s"
}

INCLUDE_ASM(fn_800F947C)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800F947C.s"
}

INCLUDE_ASM(fn_800F97A4)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800F97A4.s"
}

INCLUDE_ASM(fn_800F99F0)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800F99F0.s"
}

INCLUDE_ASM(fn_800F9C20)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800F9C20.s"
}

INCLUDE_ASM(fn_800F9D48)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800F9D48.s"
}

INCLUDE_ASM(fn_800F9DD4)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800F9DD4.s"
}

INCLUDE_ASM(fn_800F9F8C)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800F9F8C.s"
}

INCLUDE_ASM(fn_800FA0AC)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FA0AC.s"
}

extern unsigned char *lbl_803381B0;
extern unsigned char lbl_802C8B7F[];

void fn_800FA434(void) {
    lbl_803381B0[0x5245A] = 0;
    lbl_802C8B7F[0] = 0;
}

INCLUDE_ASM(fn_800FA450)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FA450.s"
}

void fn_800FA4B4(void *actor)
{
    *(unsigned int *)(lbl_803381B0 + 0xF8) += *(unsigned int *)((unsigned char *)actor + 0x28E8);
    *(unsigned int *)((unsigned char *)actor + 0x28E8) = 0;
}

INCLUDE_ASM(fn_800FA4D4)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FA4D4.s"
}

INCLUDE_ASM(fn_800FA948)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FA948.s"
}

INCLUDE_ASM(fn_800FAC90)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FAC90.s"
}

INCLUDE_ASM(fn_800FAD58)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FAD58.s"
}

INCLUDE_ASM(fn_800FAE18)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FAE18.s"
}

INCLUDE_ASM(fn_800FB054)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FB054.s"
}

INCLUDE_ASM(fn_800FBCA4)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FBCA4.s"
}

INCLUDE_ASM(fn_800FBD98)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FBD98.s"
}

INCLUDE_ASM(fn_800FBE44)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FBE44.s"
}

INCLUDE_ASM(fn_800FBEAC)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FBEAC.s"
}

INCLUDE_ASM(fn_800FC564)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FC564.s"
}

INCLUDE_ASM(fn_800FC5E0)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FC5E0.s"
}

INCLUDE_ASM(fn_800FC6E8)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FC6E8.s"
}

INCLUDE_ASM(fn_800FD5D8)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FD5D8.s"
}

INCLUDE_ASM(fn_800FD6DC)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FD6DC.s"
}

INCLUDE_ASM(fn_800FD838)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FD838.s"
}

INCLUDE_ASM(fn_800FD890)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FD890.s"
}

INCLUDE_ASM(fn_800FD90C)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FD90C.s"
}

INCLUDE_ASM(fn_800FDAE8)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FDAE8.s"
}

void fn_800FE184(void)
{
    unsigned char *context = lbl_803381B0;
    *(unsigned short *)(context + 0x5245E) = 7;
    *(unsigned short *)(context + 0x52460) = 248;
    *(unsigned short *)(context + 0x52462) = 250;
}

void fn_800FE1A8(void *actor) {
}

INCLUDE_ASM(fn_800FE1AC)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FE1AC.s"
}

void fn_800FE634(void *actor, int mode) {
    unsigned char *bytes = actor;
    if (mode == 0) {
        *(unsigned short *)(bytes + 0x10D6) = 0;
        bytes[0x295E] = 0;
        *(unsigned short *)(bytes + 0x10DC) = 0;
        bytes[0x10EA] = 0;
    }
    lbl_803381B0[0x1EFB] = 0;
    bytes[0x10E6] = 0;
}

INCLUDE_ASM(fn_800FE664)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FE664.s"
}

INCLUDE_ASM(fn_800FE6DC)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FE6DC.s"
}

INCLUDE_ASM(fn_800FE750)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FE750.s"
}

INCLUDE_ASM(fn_800FE808)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FE808.s"
}

void fn_800FE8C0(void *actor, int state, int action) {
    unsigned char *bytes = actor;
    bytes[0x90] = state;
    bytes[0x92] = 0;
    bytes[0x91] = action;
    bytes[0x93] = 0;
}

void fn_800FE8D8(void *actor, int state0, int state1, int state2, int state3) {
    unsigned char *bytes = actor;
    bytes[0x90] = state0;
    bytes[0x91] = state1;
    bytes[0x92] = state2;
    bytes[0x93] = state3;
}

INCLUDE_ASM(fn_800FE8EC)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FE8EC.s"
}

INCLUDE_ASM(fn_800FE970)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FE970.s"
}

INCLUDE_ASM(fn_800FEA9C)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FEA9C.s"
}

INCLUDE_ASM(fn_800FEBC0)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FEBC0.s"
}

INCLUDE_ASM(fn_800FEE08)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FEE08.s"
}

INCLUDE_ASM(fn_800FF0A0)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FF0A0.s"
}

INCLUDE_ASM(fn_800FF310)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FF310.s"
}

INCLUDE_ASM(fn_800FF638)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FF638.s"
}

INCLUDE_ASM(fn_800FF894)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FF894.s"
}

INCLUDE_ASM(fn_800FFAAC)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FFAAC.s"
}

INCLUDE_ASM(fn_800FFF8C)
{
#include "asm/nonmatchings/game/player_actions_front/fn_800FFF8C.s"
}

INCLUDE_ASM(fn_80100254)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80100254.s"
}

INCLUDE_ASM(fn_801003F0)
{
#include "asm/nonmatchings/game/player_actions_front/fn_801003F0.s"
}

INCLUDE_ASM(fn_80100D68)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80100D68.s"
}

INCLUDE_ASM(fn_80100FAC)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80100FAC.s"
}

INCLUDE_ASM(fn_80101148)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80101148.s"
}

INCLUDE_ASM(fn_80101988)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80101988.s"
}

INCLUDE_ASM(fn_80101C30)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80101C30.s"
}

INCLUDE_ASM(fn_80101DDC)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80101DDC.s"
}

INCLUDE_ASM(fn_80101E54)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80101E54.s"
}

INCLUDE_ASM(fn_80101F30)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80101F30.s"
}

INCLUDE_ASM(fn_80102330)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80102330.s"
}

INCLUDE_ASM(fn_80102548)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80102548.s"
}

INCLUDE_ASM(fn_80102794)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80102794.s"
}

INCLUDE_ASM(fn_80102828)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80102828.s"
}

INCLUDE_ASM(fn_801029F8)
{
#include "asm/nonmatchings/game/player_actions_front/fn_801029F8.s"
}

INCLUDE_ASM(fn_80102C18)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80102C18.s"
}

INCLUDE_ASM(fn_80102F20)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80102F20.s"
}

INCLUDE_ASM(fn_80103408)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80103408.s"
}

void fn_801038C4(void *actor) {
}

INCLUDE_ASM(fn_801038C8)
{
#include "asm/nonmatchings/game/player_actions_front/fn_801038C8.s"
}

INCLUDE_ASM(fn_80103AD0)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80103AD0.s"
}

INCLUDE_ASM(fn_80103BAC)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80103BAC.s"
}

INCLUDE_ASM(fn_80103E8C)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80103E8C.s"
}

INCLUDE_ASM(fn_80104020)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80104020.s"
}

INCLUDE_ASM(fn_801046BC)
{
#include "asm/nonmatchings/game/player_actions_front/fn_801046BC.s"
}

INCLUDE_ASM(fn_801047E4)
{
#include "asm/nonmatchings/game/player_actions_front/fn_801047E4.s"
}

INCLUDE_ASM(fn_80104C00)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80104C00.s"
}

INCLUDE_ASM(fn_80104D78)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80104D78.s"
}

INCLUDE_ASM(fn_80104FE0)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80104FE0.s"
}

INCLUDE_ASM(fn_80105064)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80105064.s"
}

INCLUDE_ASM(fn_80105108)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80105108.s"
}

INCLUDE_ASM(fn_801053C0)
{
#include "asm/nonmatchings/game/player_actions_front/fn_801053C0.s"
}

INCLUDE_ASM(fn_80105D04)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80105D04.s"
}

INCLUDE_ASM(fn_80105DDC)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80105DDC.s"
}

INCLUDE_ASM(fn_80105E44)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80105E44.s"
}

INCLUDE_ASM(fn_801064D4)
{
#include "asm/nonmatchings/game/player_actions_front/fn_801064D4.s"
}

INCLUDE_ASM(fn_801066B0)
{
#include "asm/nonmatchings/game/player_actions_front/fn_801066B0.s"
}

INCLUDE_ASM(fn_80106BD0)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80106BD0.s"
}

INCLUDE_ASM(fn_80106DB4)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80106DB4.s"
}

void fn_801075C8(void* actor)
{
}

INCLUDE_ASM(fn_801075CC)
{
#include "asm/nonmatchings/game/player_actions_front/fn_801075CC.s"
}

INCLUDE_ASM(fn_801079E4)
{
#include "asm/nonmatchings/game/player_actions_front/fn_801079E4.s"
}

INCLUDE_ASM(fn_80107A2C)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80107A2C.s"
}

void fn_80107E1C(void *actor)
{
}

INCLUDE_ASM(fn_80107E20)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80107E20.s"
}

INCLUDE_ASM(fn_80107F64)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80107F64.s"
}

INCLUDE_ASM(fn_8010836C)
{
#include "asm/nonmatchings/game/player_actions_front/fn_8010836C.s"
}

INCLUDE_ASM(fn_80108AD4)
{
#include "asm/nonmatchings/game/player_actions_front/fn_80108AD4.s"
}
