#include "include_asm.h"

INCLUDE_ASM(fn_80007A40)
{
#include "asm/nonmatchings/game/save_card_service/fn_80007A40.s"
}

INCLUDE_ASM(fn_80007A84)
{
#include "asm/nonmatchings/game/save_card_service/fn_80007A84.s"
}

INCLUDE_ASM(fn_80007AC8)
{
#include "asm/nonmatchings/game/save_card_service/fn_80007AC8.s"
}

INCLUDE_ASM(fn_80007B0C)
{
#include "asm/nonmatchings/game/save_card_service/fn_80007B0C.s"
}

int fn_80007FB8(int channel, int result)
{
    switch (result) {
    case 0:
    case -1:
        return 0;
    case -3:
        return -3;
    default:
        return result;
    }
}

INCLUDE_ASM(fn_80007FE8)
{
#include "asm/nonmatchings/game/save_card_service/fn_80007FE8.s"
}

INCLUDE_ASM(fn_80008058)
{
#include "asm/nonmatchings/game/save_card_service/fn_80008058.s"
}

INCLUDE_ASM(fn_800081F4)
{
#include "asm/nonmatchings/game/save_card_service/fn_800081F4.s"
}

extern signed char *lbl_80338100;

void fn_80008264(int state, int substate)
{
    lbl_80338100[0] = state;
    lbl_80338100[1] = substate;
}

INCLUDE_ASM(fn_80008278)
{
#include "asm/nonmatchings/game/save_card_service/fn_80008278.s"
}

INCLUDE_ASM(fn_8000831C)
{
#include "asm/nonmatchings/game/save_card_service/fn_8000831C.s"
}

INCLUDE_ASM(fn_80008360)
{
#include "asm/nonmatchings/game/save_card_service/fn_80008360.s"
}

INCLUDE_ASM(fn_800086A4)
{
#include "asm/nonmatchings/game/save_card_service/fn_800086A4.s"
}

INCLUDE_ASM(fn_800086F0)
{
#include "asm/nonmatchings/game/save_card_service/fn_800086F0.s"
}

INCLUDE_ASM(fn_80008820)
{
#include "asm/nonmatchings/game/save_card_service/fn_80008820.s"
}

INCLUDE_ASM(fn_80008980)
{
#include "asm/nonmatchings/game/save_card_service/fn_80008980.s"
}

INCLUDE_ASM(fn_80008AAC)
{
#include "asm/nonmatchings/game/save_card_service/fn_80008AAC.s"
}

INCLUDE_ASM(fn_80008B30)
{
#include "asm/nonmatchings/game/save_card_service/fn_80008B30.s"
}

INCLUDE_ASM(fn_80008C38)
{
#include "asm/nonmatchings/game/save_card_service/fn_80008C38.s"
}

INCLUDE_ASM(fn_80008D30)
{
#include "asm/nonmatchings/game/save_card_service/fn_80008D30.s"
}

INCLUDE_ASM(fn_80008E1C)
{
#include "asm/nonmatchings/game/save_card_service/fn_80008E1C.s"
}

INCLUDE_ASM(fn_80008F38)
{
#include "asm/nonmatchings/game/save_card_service/fn_80008F38.s"
}

int fn_80009050(void)
{
    int *status = *(int **)(lbl_80338100 + 0x60);
    if (status[0x30 / 4] == -1 || status[0x38 / 4] == -1)
        return 0;
    return 1;
}

unsigned int fn_80009080(unsigned int *data, int size)
{
    unsigned int checksum = 0x20030528;
    int i;
    for (i = 0; i < size / 4; i++) {
        checksum ^= *data++;
    }
    return checksum;
}

INCLUDE_ASM(fn_800090C0)
{
#include "asm/nonmatchings/game/save_card_service/fn_800090C0.s"
}

void fn_80009194(void)
{
    extern signed char lbl_80261D0C[];
    extern void memset_like(void *, int, int, ...);
    extern void fn_801E1450(void);

    lbl_80338100 = lbl_80261D0C;
    memset_like(lbl_80338100, 0, 0x6c);
    fn_801E1450();
}

INCLUDE_ASM(fn_800091D4)
{
#include "asm/nonmatchings/game/save_card_service/fn_800091D4.s"
}

INCLUDE_ASM(fn_800092BC)
{
#include "asm/nonmatchings/game/save_card_service/fn_800092BC.s"
}

INCLUDE_ASM(fn_80009314)
{
#include "asm/nonmatchings/game/save_card_service/fn_80009314.s"
}

INCLUDE_ASM(fn_80009384)
{
#include "asm/nonmatchings/game/save_card_service/fn_80009384.s"
}

INCLUDE_ASM(fn_80009728)
{
#include "asm/nonmatchings/game/save_card_service/fn_80009728.s"
}

extern void *fn_80009314(int id, float x, float y, int layer);

void fn_80009A7C(void)
{
    fn_80009314(0x3F4, 100.0f, 200.0f, 11);
}
