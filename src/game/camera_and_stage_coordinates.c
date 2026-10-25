#include "include_asm.h"

extern void fn_800034A4(void);
extern void fn_80003568(void);

void fn_80003480(void)
{
    fn_800034A4();
    fn_80003568();
}

INCLUDE_ASM(fn_800034A4)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_800034A4.s"
}

INCLUDE_ASM(fn_80003568)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80003568.s"
}

INCLUDE_ASM(fn_800035B0)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_800035B0.s"
}

INCLUDE_ASM(fn_8000365C)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_8000365C.s"
}

extern unsigned char *lbl_803381B0;

void fn_800036B8(int mode, float value)
{
    unsigned char *state;
    lbl_803381B0[0x1cac] = mode;
    state = lbl_803381B0;
    *(float *)(state + 0x1bfc) = value;
    *(float *)(state + 0x1c00) = value;
    *(unsigned int *)(state + 0xa78) &= ~0x08000000u;
}

extern unsigned char *lbl_803381B0;

void fn_800036DC(int index)
{
    *(int *)(lbl_803381B0 + 0x1ca4) = index;
}

INCLUDE_ASM(fn_800036E8)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_800036E8.s"
}

int fn_800037B4(void)
{
    return *(unsigned int *)(lbl_803381B0 + 0x1CA0) == 0;
}

extern unsigned char *lbl_803381B0;

void fn_800037C8(void)
{
    *(unsigned int *)(lbl_803381B0 + 0x1CA0) = 0;
}

INCLUDE_ASM(fn_800037D8)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_800037D8.s"
}

void fn_80003B90(void)
{
    struct History {
        unsigned char padding[0x1c04];
        float first[10];
        float second[10];
        int counter;
    };
    struct History *state = (struct History *)lbl_803381B0;
    short i;

    for (i = 0; i < 10; i++) {
        state->first[i] = 0.0f;
        state->second[i] = 0.0f;
    }
    ((struct History *)lbl_803381B0)->counter = 0;
}

INCLUDE_ASM(fn_80003BD4)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80003BD4.s"
}

INCLUDE_ASM(fn_80003FEC)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80003FEC.s"
}

INCLUDE_ASM(fn_800041B8)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_800041B8.s"
}

INCLUDE_ASM(fn_80004214)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80004214.s"
}

INCLUDE_ASM(fn_80004FF8)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80004FF8.s"
}

INCLUDE_ASM(fn_80005078)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80005078.s"
}

void fn_800050EC(int arg0, int arg1, int arg2)
{
    lbl_803381B0[0x1bf6] = arg0;
    lbl_803381B0[0x1bf7] = arg1;
    lbl_803381B0[0x1bf8] = arg2;
}

INCLUDE_ASM(fn_80005108)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80005108.s"
}

INCLUDE_ASM(fn_80005378)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80005378.s"
}

INCLUDE_ASM(fn_80005490)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80005490.s"
}

INCLUDE_ASM(fn_800054D8)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_800054D8.s"
}

INCLUDE_ASM(fn_80005530)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80005530.s"
}

INCLUDE_ASM(fn_8000583C)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_8000583C.s"
}

INCLUDE_ASM(fn_800058E8)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_800058E8.s"
}

INCLUDE_ASM(fn_800059C8)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_800059C8.s"
}

INCLUDE_ASM(fn_80005C8C)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80005C8C.s"
}

INCLUDE_ASM(fn_80005DB0)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80005DB0.s"
}

INCLUDE_ASM(fn_80005E84)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80005E84.s"
}

INCLUDE_ASM(fn_80006260)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80006260.s"
}

INCLUDE_ASM(fn_800067D0)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_800067D0.s"
}

INCLUDE_ASM(fn_80006A60)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80006A60.s"
}

void fn_80006D98(float position, float radius, float strength)
{
    unsigned char *state = lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(state + 0x1dcc);
    float distance = __builtin_fabsf(*(float *)(actor + 0x18c) - position);
    if (distance > radius) {
        *(float *)(state + 0x1bcc) = 0.0f;
    } else {
        *(float *)(state + 0x1bcc) = strength * (radius - distance) / radius;
    }
}

INCLUDE_ASM(fn_80006DD8)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80006DD8.s"
}

INCLUDE_ASM(fn_80007034)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80007034.s"
}

INCLUDE_ASM(fn_80007464)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80007464.s"
}

INCLUDE_ASM(fn_80007738)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80007738.s"
}

INCLUDE_ASM(fn_8000783C)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_8000783C.s"
}

INCLUDE_ASM(fn_800078C0)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_800078C0.s"
}

INCLUDE_ASM(fn_80007970)
{
#include "asm/nonmatchings/game/camera_and_stage_coordinates/fn_80007970.s"
}
