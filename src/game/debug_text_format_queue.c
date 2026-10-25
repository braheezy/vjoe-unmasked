#include "include_asm.h"

INCLUDE_ASM(fn_800C2610)
{
#include "asm/nonmatchings/game/debug_text_format_queue/fn_800C2610.s"
}

INCLUDE_ASM(fn_800C26B8)
{
#include "asm/nonmatchings/game/debug_text_format_queue/fn_800C26B8.s"
}

typedef struct DebugTextFormatState {
    unsigned char buffer[0x1000];
    unsigned short x;
    unsigned short y;
    unsigned int style;
    unsigned int options;
    unsigned char reserved;
    unsigned char bank;
} DebugTextFormatState;

extern DebugTextFormatState lbl_80263680;

void fn_800C2770(unsigned short x, unsigned short y, unsigned int style,
                 unsigned char bank, unsigned int options)
{
    lbl_80263680.x = x;
    lbl_80263680.y = y;
    lbl_80263680.bank = bank;
    lbl_80263680.options = options;
    lbl_80263680.style = style;
}

INCLUDE_ASM(fn_800C2790)
{
#include "asm/nonmatchings/game/debug_text_format_queue/fn_800C2790.s"
}

INCLUDE_ASM(fn_800C2ED4)
{
#include "asm/nonmatchings/game/debug_text_format_queue/fn_800C2ED4.s"
}

INCLUDE_ASM(fn_800C3194)
{
#include "asm/nonmatchings/game/debug_text_format_queue/fn_800C3194.s"
}

INCLUDE_ASM(fn_800C3294)
{
#include "asm/nonmatchings/game/debug_text_format_queue/fn_800C3294.s"
}
