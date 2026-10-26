#include "include_asm.h"

INCLUDE_ASM(fn_8003D3CC)
{
#include "asm/nonmatchings/game/actor_controller_07_e9/fn_8003D3CC.s"
}

INCLUDE_ASM(fn_8003D574)
{
#include "asm/nonmatchings/game/actor_controller_07_e9/fn_8003D574.s"
}

INCLUDE_ASM(fn_8003D664)
{
#include "asm/nonmatchings/game/actor_controller_07_e9/fn_8003D664.s"
}

INCLUDE_ASM(fn_8003D8B8)
{
#include "asm/nonmatchings/game/actor_controller_07_e9/fn_8003D8B8.s"
}

INCLUDE_ASM(fn_8003D9A8)
{
#include "asm/nonmatchings/game/actor_controller_07_e9/fn_8003D9A8.s"
}

INCLUDE_ASM(fn_8003DD30)
{
#include "asm/nonmatchings/game/actor_controller_07_e9/fn_8003DD30.s"
}

INCLUDE_ASM(fn_8003E024)
{
#include "asm/nonmatchings/game/actor_controller_07_e9/fn_8003E024.s"
}

INCLUDE_ASM(fn_8003E5E4)
{
#include "asm/nonmatchings/game/actor_controller_07_e9/fn_8003E5E4.s"
}

INCLUDE_ASM(fn_8003ECA0)
{
#include "asm/nonmatchings/game/actor_controller_07_e9/fn_8003ECA0.s"
}

INCLUDE_ASM(fn_8003F4E0)
{
#include "asm/nonmatchings/game/actor_controller_07_e9/fn_8003F4E0.s"
}

INCLUDE_ASM(fn_8003F7A0)
{
#include "asm/nonmatchings/game/actor_controller_07_e9/fn_8003F7A0.s"
}

INCLUDE_ASM(fn_8003F9F8)
{
#include "asm/nonmatchings/game/actor_controller_07_e9/fn_8003F9F8.s"
}

extern int fn_800E36CC(unsigned char *entity);

void fn_8003FC34(unsigned char *entity)
{
    fn_800E36CC(entity);
}

extern int fn_800E36CC(unsigned char *entity);

void fn_8003FC54(unsigned char *entity)
{
    fn_800E36CC(entity);
}

extern void fn_800E9668(void *object, float *input);

void fn_8003FC74(unsigned char *entity) {
    fn_800E36CC(entity);
    fn_800E9668(entity, (float *)(entity + 0x268));
}
