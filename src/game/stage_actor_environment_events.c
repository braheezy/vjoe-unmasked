#include "include_asm.h"

extern void (*lbl_80241CEC[])(void* actor);

void fn_80153E44(void* actor)
{
    lbl_80241CEC[((unsigned char*)actor)[0x90]](actor);
}

INCLUDE_ASM(fn_80153E7C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80153E7C.s"
}

INCLUDE_ASM(fn_80154008)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154008.s"
}

INCLUDE_ASM(fn_801542B8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801542B8.s"
}

INCLUDE_ASM(fn_80154758)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154758.s"
}

INCLUDE_ASM(fn_80154844)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154844.s"
}

INCLUDE_ASM(fn_801548C8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801548C8.s"
}

extern void (*lbl_80241CF4[3])(void*);

void fn_80154938(void* actor)
{
    lbl_80241CF4[((unsigned char*)actor)[0x90]](actor);
}

INCLUDE_ASM(fn_80154970)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154970.s"
}

INCLUDE_ASM(fn_80154B84)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154B84.s"
}

INCLUDE_ASM(fn_80154CAC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154CAC.s"
}

INCLUDE_ASM(fn_80154D28)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154D28.s"
}

INCLUDE_ASM(fn_80154E90)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80154E90.s"
}

extern void (*lbl_80241D00[])(void* actor);

void fn_8015536C(void* actor)
{
    lbl_80241D00[((unsigned char*)actor)[0x90]](actor);
}

void fn_801553A4(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

INCLUDE_ASM(fn_801553B0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801553B0.s"
}

INCLUDE_ASM(fn_801556C4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801556C4.s"
}

INCLUDE_ASM(fn_80155970)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80155970.s"
}

INCLUDE_ASM(fn_80155B7C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80155B7C.s"
}

INCLUDE_ASM(fn_80155C9C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80155C9C.s"
}

void fn_8015600C(void* actor, float x, float y, float z)
{
    if (actor) {
        *(float*)((unsigned char*)actor + 0xa4) = x;
        *(float*)((unsigned char*)actor + 0xa8) = y;
        *(float*)((unsigned char*)actor + 0xac) = z;
    }
}

INCLUDE_ASM(fn_80156024)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156024.s"
}

INCLUDE_ASM(fn_8015607C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015607C.s"
}

INCLUDE_ASM(fn_80156388)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156388.s"
}

INCLUDE_ASM(fn_801565F4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801565F4.s"
}

void fn_80156704(void* actor) {
}

INCLUDE_ASM(fn_80156708)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156708.s"
}

INCLUDE_ASM(fn_80156808)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156808.s"
}

INCLUDE_ASM(fn_80156878)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156878.s"
}

INCLUDE_ASM(fn_8015691C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015691C.s"
}

INCLUDE_ASM(fn_801569C0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801569C0.s"
}

INCLUDE_ASM(fn_80156A64)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156A64.s"
}

void fn_80156B10(void) {
}

INCLUDE_ASM(fn_80156B14)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156B14.s"
}

INCLUDE_ASM(fn_80156BC0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156BC0.s"
}

INCLUDE_ASM(fn_80156D44)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156D44.s"
}

INCLUDE_ASM(fn_80156D94)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156D94.s"
}

INCLUDE_ASM(fn_80156E5C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156E5C.s"
}

INCLUDE_ASM(fn_80156EBC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80156EBC.s"
}

extern void (*lbl_80241D38[])(void* actor);

void fn_80157058(void* actor)
{
    lbl_80241D38[((unsigned char*)actor)[0x90]](actor);
}

void fn_80157090(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

INCLUDE_ASM(fn_8015709C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015709C.s"
}

INCLUDE_ASM(fn_80157100)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80157100.s"
}

INCLUDE_ASM(fn_801571F8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801571F8.s"
}

INCLUDE_ASM(fn_80157400)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80157400.s"
}

INCLUDE_ASM(fn_80157664)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80157664.s"
}

INCLUDE_ASM(fn_801578C0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801578C0.s"
}

INCLUDE_ASM(fn_801580BC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801580BC.s"
}

INCLUDE_ASM(fn_80158554)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80158554.s"
}

void fn_80158A90(void* actor) {
}

extern void (*lbl_80243470[])(void* actor);

void fn_80158A94(void* actor)
{
    lbl_80243470[((unsigned char*)actor)[0x90]](actor);
}

void fn_80158ACC(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

INCLUDE_ASM(fn_80158AD8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80158AD8.s"
}

INCLUDE_ASM(fn_80158B80)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80158B80.s"
}

extern void (*lbl_802437A4[])(void* actor);

void fn_80158BE0(void* actor)
{
    lbl_802437A4[((unsigned char*)actor)[0x90]](actor);
}

void fn_80158C18(void* actor) {
    ((unsigned char*)actor)[0x90] = 1;
}

INCLUDE_ASM(fn_80158C24)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80158C24.s"
}

INCLUDE_ASM(fn_80158C5C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80158C5C.s"
}

INCLUDE_ASM(fn_80158C94)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80158C94.s"
}

INCLUDE_ASM(fn_80158E48)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80158E48.s"
}

INCLUDE_ASM(fn_80158EA4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80158EA4.s"
}

INCLUDE_ASM(fn_80159040)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80159040.s"
}

INCLUDE_ASM(fn_80159078)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80159078.s"
}

INCLUDE_ASM(fn_8015924C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015924C.s"
}

INCLUDE_ASM(fn_80159458)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80159458.s"
}

INCLUDE_ASM(fn_801594DC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801594DC.s"
}

INCLUDE_ASM(fn_8015966C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015966C.s"
}

INCLUDE_ASM(fn_801597B8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801597B8.s"
}

INCLUDE_ASM(fn_8015988C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015988C.s"
}

INCLUDE_ASM(fn_801598F8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801598F8.s"
}

INCLUDE_ASM(fn_80159964)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80159964.s"
}

INCLUDE_ASM(fn_801599D0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_801599D0.s"
}

INCLUDE_ASM(fn_80159A3C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_80159A3C.s"
}

INCLUDE_ASM(fn_8015A0D4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015A0D4.s"
}

INCLUDE_ASM(fn_8015A3F8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015A3F8.s"
}

INCLUDE_ASM(fn_8015A6E8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015A6E8.s"
}

INCLUDE_ASM(fn_8015A8AC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015A8AC.s"
}

INCLUDE_ASM(fn_8015ACC0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015ACC0.s"
}

INCLUDE_ASM(fn_8015ADAC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015ADAC.s"
}

INCLUDE_ASM(fn_8015AE2C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015AE2C.s"
}

INCLUDE_ASM(fn_8015AEB8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015AEB8.s"
}

INCLUDE_ASM(fn_8015B5E4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015B5E4.s"
}

INCLUDE_ASM(fn_8015B794)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015B794.s"
}

INCLUDE_ASM(fn_8015B7CC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015B7CC.s"
}

INCLUDE_ASM(fn_8015BA88)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015BA88.s"
}

INCLUDE_ASM(fn_8015BBF8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015BBF8.s"
}

INCLUDE_ASM(fn_8015BD7C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015BD7C.s"
}

INCLUDE_ASM(fn_8015BDF8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015BDF8.s"
}

INCLUDE_ASM(fn_8015BFFC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015BFFC.s"
}

INCLUDE_ASM(fn_8015C558)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015C558.s"
}

INCLUDE_ASM(fn_8015C5B8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015C5B8.s"
}

INCLUDE_ASM(fn_8015C60C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015C60C.s"
}

INCLUDE_ASM(fn_8015C6A4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015C6A4.s"
}

INCLUDE_ASM(fn_8015C7A4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015C7A4.s"
}

void fn_8015C854(void* actor)
{
}

INCLUDE_ASM(fn_8015C858)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015C858.s"
}

INCLUDE_ASM(fn_8015C890)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015C890.s"
}

INCLUDE_ASM(fn_8015C9E0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015C9E0.s"
}

INCLUDE_ASM(fn_8015CBD0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015CBD0.s"
}

INCLUDE_ASM(fn_8015D050)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D050.s"
}

INCLUDE_ASM(fn_8015D0B8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D0B8.s"
}

INCLUDE_ASM(fn_8015D0F0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D0F0.s"
}

INCLUDE_ASM(fn_8015D1C0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D1C0.s"
}

INCLUDE_ASM(fn_8015D554)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D554.s"
}

INCLUDE_ASM(fn_8015D5A8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D5A8.s"
}

INCLUDE_ASM(fn_8015D5FC)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D5FC.s"
}

INCLUDE_ASM(fn_8015D664)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D664.s"
}

INCLUDE_ASM(fn_8015D69C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D69C.s"
}

INCLUDE_ASM(fn_8015D92C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D92C.s"
}

INCLUDE_ASM(fn_8015D97C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D97C.s"
}

INCLUDE_ASM(fn_8015D9C4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015D9C4.s"
}

INCLUDE_ASM(fn_8015DB74)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015DB74.s"
}

INCLUDE_ASM(fn_8015DE80)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015DE80.s"
}

INCLUDE_ASM(fn_8015E03C)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015E03C.s"
}

INCLUDE_ASM(fn_8015E410)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015E410.s"
}

INCLUDE_ASM(fn_8015E5D8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015E5D8.s"
}

void fn_8015E89C(void* actor) {
}

INCLUDE_ASM(fn_8015E8A0)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015E8A0.s"
}

INCLUDE_ASM(fn_8015E8D8)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015E8D8.s"
}

INCLUDE_ASM(fn_8015E910)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015E910.s"
}

INCLUDE_ASM(fn_8015FDF4)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015FDF4.s"
}

INCLUDE_ASM(fn_8015FF04)
{
#include "asm/nonmatchings/game/stage_actor_environment_events/fn_8015FF04.s"
}
