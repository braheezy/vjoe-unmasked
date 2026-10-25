#include "include_asm.h"

INCLUDE_ASM(fn_80180030)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80180030.s"
}

INCLUDE_ASM(fn_80180668)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80180668.s"
}

INCLUDE_ASM(fn_80180900)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80180900.s"
}

INCLUDE_ASM(fn_80180AA0)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80180AA0.s"
}

INCLUDE_ASM(fn_80180AD8)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80180AD8.s"
}

void fn_80180B10(void* event)
{
}

INCLUDE_ASM(fn_80180B14)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80180B14.s"
}

INCLUDE_ASM(fn_80181C7C)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80181C7C.s"
}

INCLUDE_ASM(fn_80182E2C)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80182E2C.s"
}

INCLUDE_ASM(fn_80182FD4)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80182FD4.s"
}

INCLUDE_ASM(fn_80183054)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80183054.s"
}

INCLUDE_ASM(fn_801830F4)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_801830F4.s"
}

INCLUDE_ASM(fn_801831A4)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_801831A4.s"
}

INCLUDE_ASM(fn_801832C0)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_801832C0.s"
}

INCLUDE_ASM(fn_801836C0)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_801836C0.s"
}

INCLUDE_ASM(fn_80183794)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80183794.s"
}

INCLUDE_ASM(fn_80183830)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80183830.s"
}

extern unsigned char *lbl_803381B0;
extern int fn_80183AD4(void* event, int destination, int subdestination);

void fn_80183AA4(void* event)
{
    fn_80183AD4(*(void **)(lbl_803381B0 + 0x20), 0, 4);
}

INCLUDE_ASM(fn_80183AD4)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80183AD4.s"
}

INCLUDE_ASM(fn_80184040)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80184040.s"
}

void fn_801841C8(void* event)
{
    unsigned char* bytes = event;
    if (bytes[0x90] == 0) {
        bytes[0x90]++;
    }
}

INCLUDE_ASM(fn_801841E0)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_801841E0.s"
}

INCLUDE_ASM(fn_80184218)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80184218.s"
}

INCLUDE_ASM(fn_80184250)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80184250.s"
}

INCLUDE_ASM(fn_80185120)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80185120.s"
}

INCLUDE_ASM(fn_80185230)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80185230.s"
}

extern unsigned char *lbl_803381B0;

void fn_80185440(void)
{
    *(unsigned int *)(lbl_803381B0 + 0xA90) &= 0x07FFFFFFu;
}

int fn_80185454(void)
{
    return (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0xF8000000u) != 0;
}

INCLUDE_ASM(fn_80185470)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80185470.s"
}

INCLUDE_ASM(fn_801857CC)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_801857CC.s"
}

INCLUDE_ASM(fn_80185804)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80185804.s"
}

INCLUDE_ASM(fn_801858D0)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_801858D0.s"
}

INCLUDE_ASM(fn_8018657C)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_8018657C.s"
}

INCLUDE_ASM(fn_80186AE0)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80186AE0.s"
}

INCLUDE_ASM(fn_80187638)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80187638.s"
}

INCLUDE_ASM(fn_801877B0)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_801877B0.s"
}

INCLUDE_ASM(fn_801878B8)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_801878B8.s"
}

INCLUDE_ASM(fn_8018804C)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_8018804C.s"
}

INCLUDE_ASM(fn_801880E0)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_801880E0.s"
}

void fn_80188118(void* event)
{
    *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02000000u;
    ((unsigned char *)event)[0x90] = 1;
}

void fn_80188134(void* event) {
}

INCLUDE_ASM(fn_80188138)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80188138.s"
}

INCLUDE_ASM(fn_80188170)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80188170.s"
}

INCLUDE_ASM(fn_801881A8)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_801881A8.s"
}

void fn_80188264(void* event) {
    unsigned char* state = (unsigned char*)event + 0x90;
    if (*state == 0) {
        ++*state;
    }
}

void fn_8018827C(void* event)
{
    unsigned char* bytes = event;
    switch (bytes[0x90]) {
    case 0:
        ++bytes[0x90];
        break;
    case 1:
        ++bytes[0x90];
        break;
    }
}

INCLUDE_ASM(fn_801882A4)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_801882A4.s"
}

void fn_801885D0(void* event)
{
    unsigned char* state = (unsigned char*)event + 0x90;
    if (*state == 0) {
        ++*state;
    }
}

INCLUDE_ASM(fn_801885E8)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_801885E8.s"
}

INCLUDE_ASM(fn_80188B5C)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80188B5C.s"
}

INCLUDE_ASM(fn_80188BAC)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80188BAC.s"
}

INCLUDE_ASM(fn_80188C30)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80188C30.s"
}

INCLUDE_ASM(fn_80188C68)
{
#include "asm/nonmatchings/game/stage_scene_menu_events/fn_80188C68.s"
}
