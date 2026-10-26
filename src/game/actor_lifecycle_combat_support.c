#include "include_asm.h"

INCLUDE_ASM(fn_8009F0F8)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009F0F8.s"
}

INCLUDE_ASM(fn_8009F25C)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009F25C.s"
}

INCLUDE_ASM(fn_8009F350)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009F350.s"
}

INCLUDE_ASM(fn_8009F3C4)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009F3C4.s"
}

INCLUDE_ASM(fn_8009F4E8)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009F4E8.s"
}

INCLUDE_ASM(fn_8009F5E4)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009F5E4.s"
}

INCLUDE_ASM(fn_8009F65C)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009F65C.s"
}

INCLUDE_ASM(fn_8009F76C)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009F76C.s"
}

INCLUDE_ASM(fn_8009F7C4)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009F7C4.s"
}

INCLUDE_ASM(fn_8009F844)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009F844.s"
}

INCLUDE_ASM(fn_8009F8A4)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009F8A4.s"
}

INCLUDE_ASM(fn_8009F910)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009F910.s"
}

INCLUDE_ASM(fn_8009F984)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009F984.s"
}

INCLUDE_ASM(fn_8009FB28)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009FB28.s"
}

INCLUDE_ASM(fn_8009FBC0)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009FBC0.s"
}

INCLUDE_ASM(fn_8009FC30)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009FC30.s"
}

void fn_8009FC80(void) {
    extern unsigned char *lbl_803381B0;
    unsigned char *context = lbl_803381B0;

    *(short *)(context + 0x52588) = 0;
    *(unsigned int *)(context + 0xA70) &= ~0x80u;
}

INCLUDE_ASM(fn_8009FCA0)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009FCA0.s"
}

INCLUDE_ASM(fn_8009FEC0)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009FEC0.s"
}

INCLUDE_ASM(fn_8009FF1C)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009FF1C.s"
}

INCLUDE_ASM(fn_8009FF98)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_8009FF98.s"
}

INCLUDE_ASM(fn_800A0094)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A0094.s"
}

INCLUDE_ASM(fn_800A00E0)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A00E0.s"
}

INCLUDE_ASM(fn_800A011C)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A011C.s"
}

INCLUDE_ASM(fn_800A016C)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A016C.s"
}

INCLUDE_ASM(fn_800A031C)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A031C.s"
}

void fn_800A0400(void)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(context + 4);

    if (*(unsigned int *)(actor + 0x8C) & 1) {
        *(unsigned int *)(context + 0xA8C) &= ~0x2000u;
        *(unsigned int *)(actor + 0x7A8) |= 0x80000000u;
    }
}

INCLUDE_ASM(fn_800A0430)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A0430.s"
}

INCLUDE_ASM(fn_800A0740)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A0740.s"
}

INCLUDE_ASM(fn_800A0780)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A0780.s"
}

INCLUDE_ASM(fn_800A0A24)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A0A24.s"
}

INCLUDE_ASM(fn_800A0C40)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A0C40.s"
}

INCLUDE_ASM(fn_800A0D00)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A0D00.s"
}

INCLUDE_ASM(fn_800A0DB0)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A0DB0.s"
}

INCLUDE_ASM(fn_800A1198)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A1198.s"
}

INCLUDE_ASM(fn_800A11F8)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A11F8.s"
}

INCLUDE_ASM(fn_800A1240)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A1240.s"
}

INCLUDE_ASM(fn_800A1520)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A1520.s"
}

INCLUDE_ASM(fn_800A1780)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A1780.s"
}

INCLUDE_ASM(fn_800A1924)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A1924.s"
}

INCLUDE_ASM(fn_800A1B68)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A1B68.s"
}

int fn_800A1BEC(int kind)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0xC78);
    int count = 0;

    while (actor != 0) {
        if (actor[0x94] == kind) {
            count++;
        }
        actor = *(unsigned char **)(actor + 0x784);
    }
    return count;
}

INCLUDE_ASM(fn_800A1C24)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A1C24.s"
}

INCLUDE_ASM(fn_800A1C74)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A1C74.s"
}

INCLUDE_ASM(fn_800A1CC4)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A1CC4.s"
}

INCLUDE_ASM(fn_800A1D10)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A1D10.s"
}

INCLUDE_ASM(fn_800A1DAC)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A1DAC.s"
}

INCLUDE_ASM(fn_800A1DF8)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A1DF8.s"
}

INCLUDE_ASM(fn_800A1FE0)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A1FE0.s"
}

INCLUDE_ASM(fn_800A2080)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A2080.s"
}

INCLUDE_ASM(fn_800A214C)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A214C.s"
}

INCLUDE_ASM(fn_800A2260)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A2260.s"
}

INCLUDE_ASM(fn_800A22D0)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A22D0.s"
}

void fn_800A23F8(void *actor, void (*callback)(void *, int), int duration,
                 unsigned int threshold, float scale)
{
    extern void fn_800A22D0(void *, void (*)(void *, int), int, unsigned int,
                          int, float);

    fn_800A22D0(actor, callback, duration, threshold, 0, scale);
}

INCLUDE_ASM(fn_800A241C)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A241C.s"
}

INCLUDE_ASM(fn_800A2464)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A2464.s"
}

INCLUDE_ASM(fn_800A26D0)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A26D0.s"
}

INCLUDE_ASM(fn_800A270C)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A270C.s"
}

int fn_800A28B8(int value)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *context = lbl_803381B0;

    if (*(unsigned int *)(context + 0xAA4) & 0x40000000u)
        value += value;
    if (*(unsigned int *)(context + 0x574) & 0x40000000u)
        return 20000;
    return value;
}

int fn_800A28E8(int value)
{
    return value;
}

INCLUDE_ASM(fn_800A28EC)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A28EC.s"
}

INCLUDE_ASM(fn_800A29A8)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A29A8.s"
}

INCLUDE_ASM(fn_800A3118)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A3118.s"
}

INCLUDE_ASM(fn_800A3350)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A3350.s"
}

INCLUDE_ASM(fn_800A3898)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A3898.s"
}

INCLUDE_ASM(fn_800A39E0)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A39E0.s"
}

INCLUDE_ASM(fn_800A3B84)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A3B84.s"
}

INCLUDE_ASM(fn_800A3BF0)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A3BF0.s"
}

void fn_800A3E34(void *actor, int value, int mode, int enabled,
                 int amount, int variant)
{
    unsigned char *data = actor;

    *(short *)(data + 0xFAC) = value;
    *(short *)(data + 0xFAE) = value;
    *(short *)(data + 0x2CA) = mode;
    if (enabled == 0) {
        *(unsigned int *)(data + 0x8C) |= 0x100000;
    }
    *(short *)(data + 0x832) = amount;
    *(unsigned char *)(data + 0x1265) = variant;
}

INCLUDE_ASM(fn_800A3E60)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A3E60.s"
}

INCLUDE_ASM(fn_800A3EB0)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A3EB0.s"
}

int fn_800A3F1C(void *actor, int threshold, float value)
{
    unsigned char *data = actor;
    *(float *)(data + 0x1268) = value;
    return ++*(short *)(data + 0x126C) >= threshold;
}

INCLUDE_ASM(fn_800A3F44)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A3F44.s"
}

INCLUDE_ASM(fn_800A3FB8)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A3FB8.s"
}

INCLUDE_ASM(fn_800A402C)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A402C.s"
}

INCLUDE_ASM(fn_800A407C)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A407C.s"
}

INCLUDE_ASM(fn_800A42C4)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A42C4.s"
}

INCLUDE_ASM(fn_800A4308)
{
#include "asm/nonmatchings/game/actor_lifecycle_combat_support/fn_800A4308.s"
}
