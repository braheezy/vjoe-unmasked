#include "include_asm.h"

INCLUDE_ASM(fn_801298D8)
{
#include "asm/nonmatchings/game/stage_audio_controls_front/fn_801298D8.s"
}

INCLUDE_ASM(fn_80129984)
{
#include "asm/nonmatchings/game/stage_audio_controls_front/fn_80129984.s"
}

extern unsigned short lbl_802D9608[];

extern void fn_80129C20(void);

extern int fn_8011FD58(int bus, int effect);

void fn_80129B5C(void)
{
    lbl_802D9608[0] = 0;
    fn_80129C20();
    fn_8011FD58(1, 0);
}

INCLUDE_ASM(fn_80129B94)
{
#include "asm/nonmatchings/game/stage_audio_controls_front/fn_80129B94.s"
}

INCLUDE_ASM(fn_80129C20)
{
#include "asm/nonmatchings/game/stage_audio_controls_front/fn_80129C20.s"
}

INCLUDE_ASM(fn_80129C9C)
{
#include "asm/nonmatchings/game/stage_audio_controls_front/fn_80129C9C.s"
}

INCLUDE_ASM(fn_80129D10)
{
#include "asm/nonmatchings/game/stage_audio_controls_front/fn_80129D10.s"
}

INCLUDE_ASM(fn_80129DC8)
{
#include "asm/nonmatchings/game/stage_audio_controls_front/fn_80129DC8.s"
}
