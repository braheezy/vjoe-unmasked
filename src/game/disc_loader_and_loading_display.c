#include "include_asm.h"

void fn_8000A898(void)
{
    extern void fn_801C9970(void);
    extern void fn_8000A8D8(void);
    extern void fn_8000C078(void);
    extern void *fn_801C9960(void);
    extern void debug_printf(const char *, ...);
    extern const char lbl_801F6ED8[];

    fn_801C9970();
    fn_8000A8D8();
    fn_8000C078();
    debug_printf(lbl_801F6ED8, (unsigned int)fn_801C9960());
}

INCLUDE_ASM(fn_8000A8D8)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000A8D8.s"
}

INCLUDE_ASM(fn_8000A99C)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000A99C.s"
}

extern unsigned int fn_8000A99C(void *, void *, int, int);

unsigned int fn_8000AC3C(void *name, void *destination, int mode)
{
    int flags = 0x101;
    if (mode != 0)
        flags = 1;
    return fn_8000A99C(name, destination, 0, flags);
}

unsigned int fn_8000AC70(void *name, void *destination, int mode)
{
    int flags = 0x4101;
    if (mode != 0)
        flags = 0x4001;
    return fn_8000A99C(name, destination, 0, flags);
}

INCLUDE_ASM(fn_8000ACA4)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000ACA4.s"
}

extern volatile int lbl_802630A0[];

int fn_8000ACF8(void)
{
    return lbl_802630A0[2];
}

INCLUDE_ASM(fn_8000AD08)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000AD08.s"
}

INCLUDE_ASM(fn_8000AD18)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000AD18.s"
}

typedef struct DiscTransferState {
    unsigned int flags;
    unsigned char padding[0x8a];
    unsigned char completion_index;
} DiscTransferState;

typedef struct DiscCompletionRecord {
    unsigned int field0;
    unsigned int field4;
    unsigned int aram_bytes;
    unsigned int fieldC;
} DiscCompletionRecord;

typedef struct DiscAramRequest {
    unsigned int fields[6];
    unsigned int length;
} DiscAramRequest;

extern DiscTransferState *lbl_80261D90[];

extern DiscCompletionRecord lbl_802630C0[];

void fn_8000AD88(DiscAramRequest *request)
{
    DiscTransferState *state = lbl_80261D90[0];
    state->flags &= ~0x40000000;
    lbl_802630C0[state->completion_index].aram_bytes += request->length;
}

INCLUDE_ASM(fn_8000ADC4)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000ADC4.s"
}

INCLUDE_ASM(fn_8000AE3C)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000AE3C.s"
}

INCLUDE_ASM(fn_8000AE90)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000AE90.s"
}

INCLUDE_ASM(fn_8000B110)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000B110.s"
}

INCLUDE_ASM(fn_8000B350)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000B350.s"
}

INCLUDE_ASM(fn_8000B3CC)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000B3CC.s"
}

INCLUDE_ASM(fn_8000B460)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000B460.s"
}

INCLUDE_ASM(fn_8000B4BC)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000B4BC.s"
}

INCLUDE_ASM(fn_8000B5AC)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000B5AC.s"
}

INCLUDE_ASM(fn_8000B650)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000B650.s"
}

extern unsigned short lbl_80261D80[];

void fn_8000B6AC(void)
{
    lbl_80261D80[2] &= ~1;
}

INCLUDE_ASM(fn_8000B6C4)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000B6C4.s"
}

INCLUDE_ASM(fn_8000B780)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000B780.s"
}

INCLUDE_ASM(fn_8000B844)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000B844.s"
}

INCLUDE_ASM(fn_8000B8B8)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000B8B8.s"
}

INCLUDE_ASM(fn_8000BA48)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000BA48.s"
}

INCLUDE_ASM(fn_8000BD5C)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000BD5C.s"
}

INCLUDE_ASM(fn_8000BE1C)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000BE1C.s"
}

INCLUDE_ASM(fn_8000BF14)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000BF14.s"
}

INCLUDE_ASM(fn_8000BF5C)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000BF5C.s"
}

INCLUDE_ASM(fn_8000C078)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000C078.s"
}

INCLUDE_ASM(fn_8000C14C)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000C14C.s"
}

INCLUDE_ASM(fn_8000C1A8)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000C1A8.s"
}

INCLUDE_ASM(fn_8000C398)
{
#include "asm/nonmatchings/game/disc_loader_and_loading_display/fn_8000C398.s"
}
