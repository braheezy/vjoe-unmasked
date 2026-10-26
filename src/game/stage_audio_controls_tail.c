#include "include_asm.h"

INCLUDE_ASM(fn_80129E1C)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_80129E1C.s"
}

extern int fn_801205AC(int handle, int command, int value);

int fn_8012A094(int handle, short value)
{
    return fn_801205AC(handle, 8, value) == 0;
}

extern int fn_801207B0(unsigned short group, int sound);

int fn_8012A0C4(unsigned short group, int sound) {
    return fn_801207B0(group, sound);
}

INCLUDE_ASM(fn_8012A0E4)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A0E4.s"
}

INCLUDE_ASM(fn_8012A1C0)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A1C0.s"
}

INCLUDE_ASM(fn_8012A200)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A200.s"
}

INCLUDE_ASM(fn_8012A260)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A260.s"
}

INCLUDE_ASM(fn_8012A2E8)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A2E8.s"
}

INCLUDE_ASM(fn_8012A32C)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A32C.s"
}

INCLUDE_ASM(fn_8012A368)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A368.s"
}

INCLUDE_ASM(fn_8012A478)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A478.s"
}

INCLUDE_ASM(fn_8012A4B0)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A4B0.s"
}

INCLUDE_ASM(fn_8012A4FC)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A4FC.s"
}

INCLUDE_ASM(fn_8012A548)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A548.s"
}

INCLUDE_ASM(fn_8012A584)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A584.s"
}

INCLUDE_ASM(fn_8012A5D0)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A5D0.s"
}

extern unsigned char *lbl_803381B0;

void fn_8012A620(void)
{
    *(int *)(lbl_803381B0 + 0x52504) = 0;
    fn_8012A478();
}

extern unsigned char *lbl_803381B0;

int fn_8012A650(void)
{
    return *(int *)(lbl_803381B0 + 0x52504) == 0;
}

void fn_8012A668(void) {
    if (*(int *)(lbl_803381B0 + 0x52504) > 0) {
        --*(int *)(lbl_803381B0 + 0x52504);
    }
}

INCLUDE_ASM(fn_8012A688)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A688.s"
}

INCLUDE_ASM(fn_8012A710)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A710.s"
}

INCLUDE_ASM(fn_8012A78C)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A78C.s"
}

INCLUDE_ASM(fn_8012A7CC)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A7CC.s"
}

INCLUDE_ASM(fn_8012A898)
{
#include "asm/nonmatchings/game/stage_audio_controls_tail/fn_8012A898.s"
}
