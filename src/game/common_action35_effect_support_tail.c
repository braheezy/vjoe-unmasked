#include "include_asm.h"

INCLUDE_ASM(fn_800800A8)
{
#include "asm/nonmatchings/game/common_action35_effect_support_tail/fn_800800A8.s"
}

INCLUDE_ASM(fn_80080BF4)
{
#include "asm/nonmatchings/game/common_action35_effect_support_tail/fn_80080BF4.s"
}

typedef unsigned char u8;

typedef unsigned int u32;

typedef struct Vec { float x, y, z; } Vec;

typedef struct Actor { u8 pad[0x84]; void* model; } Actor;

typedef struct Effect {
    u8 pad0[0x40];
    Vec position;
    u8 pad1[0x5c-0x4c];
    float field5c;
    u8 pad2[0x98-0x60];
    float field98, field9c;
    u8 pad3[0x10c-0xa0];
    u32 flags;
} Effect;

extern void* fn_800C503C(int, int, void*, int);

void fn_80080DB4(Actor* actor, int joint, Vec* position) {
    Effect* effect=fn_800C503C(0x128,1,actor->model,joint);
    if(effect) {
        effect->flags=0x1040100;
        effect->position.x=position->x;
        effect->position.z=position->z;
        effect->field98=1.2f;
        effect->field5c=1.7f;
        effect->field9c=0.05f;
    }
}

INCLUDE_ASM(fn_80080E3C)
{
#include "asm/nonmatchings/game/common_action35_effect_support_tail/fn_80080E3C.s"
}

INCLUDE_ASM(fn_800811B0)
{
#include "asm/nonmatchings/game/common_action35_effect_support_tail/fn_800811B0.s"
}
