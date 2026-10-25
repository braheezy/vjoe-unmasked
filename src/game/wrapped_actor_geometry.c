#include "include_asm.h"

extern float lbl_802C62E0[3];

extern float fn_80033188(float *position, float *reference);

float fn_80032CF8(void *actor)
{
    return fn_80033188((float *)((char *)actor + 0x60), lbl_802C62E0);
}

INCLUDE_ASM(fn_80032D24)
{
#include "asm/nonmatchings/game/wrapped_actor_geometry/fn_80032D24.s"
}

INCLUDE_ASM(fn_80032DE0)
{
#include "asm/nonmatchings/game/wrapped_actor_geometry/fn_80032DE0.s"
}

INCLUDE_ASM(fn_80032E28)
{
#include "asm/nonmatchings/game/wrapped_actor_geometry/fn_80032E28.s"
}

INCLUDE_ASM(fn_80032E68)
{
#include "asm/nonmatchings/game/wrapped_actor_geometry/fn_80032E68.s"
}

float fn_80032EF8(float value)
{
    extern unsigned char *lbl_803381B0;
    float period = *(float *)(lbl_803381B0 + 0xc9c);
    float half_period = period * 0.5f;

again:
    if (value > half_period) {
        value -= period;
        goto again;
    }
    if (value < -half_period) {
        value += period;
        goto again;
    }
    return value;
}

INCLUDE_ASM(fn_80032F30)
{
#include "asm/nonmatchings/game/wrapped_actor_geometry/fn_80032F30.s"
}

INCLUDE_ASM(fn_80032FC0)
{
#include "asm/nonmatchings/game/wrapped_actor_geometry/fn_80032FC0.s"
}

INCLUDE_ASM(fn_8003307C)
{
#include "asm/nonmatchings/game/wrapped_actor_geometry/fn_8003307C.s"
}

INCLUDE_ASM(fn_80033188)
{
#include "asm/nonmatchings/game/wrapped_actor_geometry/fn_80033188.s"
}

INCLUDE_ASM(fn_8003320C)
{
#include "asm/nonmatchings/game/wrapped_actor_geometry/fn_8003320C.s"
}

INCLUDE_ASM(fn_800332C4)
{
#include "asm/nonmatchings/game/wrapped_actor_geometry/fn_800332C4.s"
}
