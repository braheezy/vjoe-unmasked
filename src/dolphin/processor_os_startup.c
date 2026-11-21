#include "include_asm.h"

INCLUDE_ASM(func_801BD648)
{
#include "asm/nonmatchings/dolphin/processor_os_startup/func_801BD648.s"
}

extern unsigned int func_801BD628(void);
extern void func_801BD630(unsigned int value);

/* PPCDisableSpeculation: disable HID0 speculative execution. */
void func_801BD6FC(void)
{
    func_801BD630(func_801BD628() | 0x200u);
}

typedef struct VJBootInfo {
    unsigned char padding[0x2c];
    unsigned int consoleType;
} VJBootInfo;

extern VJBootInfo *lbl_80338250;

unsigned int func_801BD854(void)
{
/* Reproduce the peephole state after the SDK assembly initializer. */
#pragma push
#pragma peephole off
    if (lbl_80338250 == 0 || lbl_80338250->consoleType == 0) {
        return 0x10000002;
    }
    return lbl_80338250->consoleType;
}
#pragma pop

extern unsigned int fn_801C1E60(void);

extern void *func_801BEBD8(void);

extern void *func_801BEBE0(void);

extern void *memset_like(void *data, int value, unsigned long size);

extern void *lbl_8033827C;

extern void *lbl_80338278;

extern unsigned int BOOT_REGION_START : 0x812FDFF0;

extern unsigned int BOOT_REGION_END : 0x812FDFEC;

void func_801BD87C(void)
{
/* Reproduce the peephole state after the SDK assembly initializer. */
#pragma push
#pragma peephole off
    if ((unsigned int)(fn_801C1E60() + 0x80000000) != 0U)
    {
        lbl_8033827C = 0U;
        lbl_80338278 = 0U;
        memset_like(func_801BEBE0(), 0U, (unsigned int)func_801BEBD8() - (unsigned int)func_801BEBE0());
        return;
    }
    lbl_8033827C = (void *)BOOT_REGION_START;
    lbl_80338278 = (void *)BOOT_REGION_END;
    if (BOOT_REGION_START == 0U)
    {
        memset_like(func_801BEBE0(), 0U, (unsigned int)func_801BEBD8() - (unsigned int)func_801BEBE0());
        return;
    }

    if ((unsigned int)func_801BEBE0() < (unsigned int)lbl_8033827C)
    {
        if ((unsigned int)func_801BEBD8() <= (unsigned int)lbl_8033827C)
        {
            memset_like(func_801BEBE0(), 0U, (unsigned int)func_801BEBD8() - (unsigned int)func_801BEBE0());
            return;
        }
        memset_like(func_801BEBE0(), 0U, (unsigned int)lbl_8033827C - (unsigned int)func_801BEBE0());
        if ((unsigned int)func_801BEBD8() > (unsigned int)lbl_80338278)
        {
            memset_like(lbl_80338278, 0, (unsigned int)func_801BEBD8() - (unsigned int)lbl_80338278);
        }
    }
}
#pragma pop

typedef struct DVDCommandBlock {
    struct DVDCommandBlock *next;
    struct DVDCommandBlock *prev;
    unsigned int command;
    int state;
} DVDCommandBlock;

typedef struct DVDDriveInfo {
    unsigned short revisionLevel;
    unsigned short deviceCode;
    unsigned int releaseDate;
    unsigned char padding[0x18];
} DVDDriveInfo;

extern DVDDriveInfo lbl_80316D40;

extern volatile unsigned short __OSDeviceCode : 0x800030E6;

void fn_801BD9A4(int result, DVDCommandBlock *block)
{
/* Reproduce the peephole state after the SDK assembly initializer. */
#pragma push
#pragma peephole off
    switch (block->state)
    {
    case 0:
        __OSDeviceCode =
            (unsigned short)(0x8000 | lbl_80316D40.deviceCode);
        break;
    default:
        __OSDeviceCode = 1;
        break;
    }
}
#pragma pop
