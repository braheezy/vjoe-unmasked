#include "include_asm.h"

INCLUDE_ASM(fn_8004C8B8)
{
#include "asm/nonmatchings/game/actor_variant_actions/fn_8004C8B8.s"
}

INCLUDE_ASM(fn_8004CA10)
{
#include "asm/nonmatchings/game/actor_variant_actions/fn_8004CA10.s"
}

INCLUDE_ASM(fn_8004CA7C)
{
#include "asm/nonmatchings/game/actor_variant_actions/fn_8004CA7C.s"
}

int fn_8004CC3C(void *actor) {
    return 0;
}

INCLUDE_ASM(fn_8004CC44)
{
#include "asm/nonmatchings/game/actor_variant_actions/fn_8004CC44.s"
}

INCLUDE_ASM(fn_8004CD88)
{
#include "asm/nonmatchings/game/actor_variant_actions/fn_8004CD88.s"
}

INCLUDE_ASM(fn_8004CDF4)
{
#include "asm/nonmatchings/game/actor_variant_actions/fn_8004CDF4.s"
}

INCLUDE_ASM(fn_8004CFD8)
{
#include "asm/nonmatchings/game/actor_variant_actions/fn_8004CFD8.s"
}

INCLUDE_ASM(fn_8004D1B0)
{
#include "asm/nonmatchings/game/actor_variant_actions/fn_8004D1B0.s"
}

INCLUDE_ASM(fn_8004D4A0)
{
#include "asm/nonmatchings/game/actor_variant_actions/fn_8004D4A0.s"
}

INCLUDE_ASM(fn_8004D508)
{
#include "asm/nonmatchings/game/actor_variant_actions/fn_8004D508.s"
}

void fn_8004D6AC(void) {
}

void fn_8004D6B0(void) {
}

extern int fn_800E36CC(unsigned char *entity);

void fn_8004D6B4(unsigned char *entity)
{
    fn_800E36CC(entity);
}

extern int fn_800A42C4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);

int fn_8004D6D4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed)
{
    return fn_800A42C4(entity, index, frame, flags, speed);
}
