#include "include_asm.h"

INCLUDE_ASM(func_801B03C8)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B03C8.s"
}

INCLUDE_ASM(func_801B04B8)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B04B8.s"
}

INCLUDE_ASM(func_801B051C)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B051C.s"
}

void fn_801B076C(void)
{
    register unsigned char *context asm("r3") = (unsigned char *)0x8030E2A0;
    register unsigned int value asm("r4");
    asm("" : "+r"(context) : : "r4");
    value = 1;
    *(unsigned int *)(context + 0x6D4) = value;
}

void fn_801B0894(void) {
}

INCLUDE_ASM(func_801B0D5C)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B0D5C.s"
}



unsigned int fn_801B1D74(void)
{
    register unsigned char *context asm("r3") = (unsigned char *)0x8030E2A0;
    return *(unsigned int *)(context + 0x6D0);
}

INCLUDE_ASM(func_801B1FD8)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B1FD8.s"
}

void func_801B25B0(void)
{
    /* Fixed text patch sites: fn_801B26A0 through fn_801B26F8, stride 8.
     * Startup flushes and invalidates this range after installing traps.
     * Empty constraints retain command-first full-address store setup.
     */
    register unsigned int command asm("r3");
    register volatile unsigned int *veneer asm("r4");
    command = 16;
    asm("" : "+r"(command));
    veneer = (volatile unsigned int *)0x801B26A0u;
    asm("" : "+r"(veneer) : "r"(command));
    *veneer = command;
    command = 17;
    asm("" : "+r"(command));
    veneer = (volatile unsigned int *)0x801B26A8u;
    asm("" : "+r"(veneer) : "r"(command));
    *veneer = command;
    command = 18;
    asm("" : "+r"(command));
    veneer = (volatile unsigned int *)0x801B26B0u;
    asm("" : "+r"(veneer) : "r"(command));
    *veneer = command;
    command = 19;
    asm("" : "+r"(command));
    veneer = (volatile unsigned int *)0x801B26B8u;
    asm("" : "+r"(veneer) : "r"(command));
    *veneer = command;
    command = 20;
    asm("" : "+r"(command));
    veneer = (volatile unsigned int *)0x801B26C0u;
    asm("" : "+r"(veneer) : "r"(command));
    *veneer = command;
    command = 21;
    asm("" : "+r"(command));
    veneer = (volatile unsigned int *)0x801B26C8u;
    asm("" : "+r"(veneer) : "r"(command));
    *veneer = command;
    command = 22;
    asm("" : "+r"(command));
    veneer = (volatile unsigned int *)0x801B26D0u;
    asm("" : "+r"(veneer) : "r"(command));
    *veneer = command;
    command = 23;
    asm("" : "+r"(command));
    veneer = (volatile unsigned int *)0x801B26D8u;
    asm("" : "+r"(veneer) : "r"(command));
    *veneer = command;
    command = 24;
    asm("" : "+r"(command));
    veneer = (volatile unsigned int *)0x801B26E0u;
    asm("" : "+r"(veneer) : "r"(command));
    *veneer = command;
    command = 25;
    asm("" : "+r"(command));
    veneer = (volatile unsigned int *)0x801B26E8u;
    asm("" : "+r"(veneer) : "r"(command));
    *veneer = command;
    command = 26;
    asm("" : "+r"(command));
    veneer = (volatile unsigned int *)0x801B26F0u;
    asm("" : "+r"(veneer) : "r"(command));
    *veneer = command;
    command = 27;
    asm("" : "+r"(command));
    veneer = (volatile unsigned int *)0x801B26F8u;
    asm("" : "+r"(veneer) : "r"(command));
    *veneer = command;
}

INCLUDE_ASM(func_801B2674)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2674.s"
}













































INCLUDE_ASM(func_801B2700)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2700.s"
}

extern void func_801B2854(void) __attribute__((naked));

void func_801B2854(void)
{
    typedef struct OSContext OSContext;
    typedef void (*MonitorInterruptHandler)(short interrupt, OSContext *context);
    extern unsigned int fn_801C1104(unsigned int mask);
    extern unsigned int fn_801C118C(unsigned int mask);
    extern MonitorInterruptHandler fn_801C0D88(short interrupt, MonitorInterruptHandler handler);
    extern void func_801B2C80(short interrupt, OSContext *context);
    MonitorInterruptHandler handler;

    /* SNInitInterrupts uses a hand-built eight-byte frame. Save the link
     * in the caller's linkage area before installing the back chain. */
    asm volatile("mflr 0\n\t"
                 "stw 0,4(1)\n\t"
                 "stwu 1,-8(1)"
                 : : : "r0", "r3", "memory");
    fn_801C1104(0x18000u);
    fn_801C1104(0x40u);

    /* The monitor forms the handler address with high and low halves,
     * combining the low half with OR to avoid sign extension. */
    asm("lis %0,%1@h\n\t"
        "ori %0,%0,%1@l"
        : "=r"(handler) : "i"(func_801B2C80) : "r3");
    fn_801C0D88(25, handler);
    fn_801C118C(0x40u);

    asm volatile("lwz 0,12(1)\n\t"
                 "addi 1,1,8\n\t"
                 "mtlr 0\n\t"
                 "blr"
                 : : : "r0", "memory");
}

INCLUDE_ASM(func_801B289C)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B289C.s"
}

INCLUDE_ASM(func_801B2924)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2924.s"
}

INCLUDE_ASM(func_801B2AE0)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2AE0.s"
}

/*
 * lbl_8024AD68[5] (original word at 0x8024AD7C) is this callback.
 * func_801B051C copies that table to 0x8030E2A0+0x694 for mode 4;
 * its indirect call at 0x801B0618 uses slot +0x6A8, prepares no
 * arguments after the preceding init call, and discards the result.
 * See the saved abi-evidence.json and abi-disassembly.txt.
 */
void fn_801B2C78(void) {
}

void fn_801B2C7C(void)
{
}

INCLUDE_ASM(func_801B2C80)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2C80.s"
}

void func_801B2CD4(void)
{
    register volatile unsigned int *base asm("r4") = (volatile unsigned int *)0xCC000000;
    register unsigned int value asm("r3");
    asm("" : "+r"(base));
    value = base[0x6828 / 4];
    asm("" : "+r"(value));
    value = (value & 5u) | 0xD0u;
    asm("" : "+r"(value));
    base[0x6828 / 4] = value;
}



void func_801B2D00(void)
{
    register volatile unsigned int *base asm("r4") = (volatile unsigned int *)0xCC000000;
    register unsigned int value asm("r5");
    unsigned int count;
    register unsigned int cycles asm("r3");
    asm("" : "+r"(base));
    value = base[0x6828 / 4];
    asm("" : "+r"(value));
    value &= 5u;
    base[0x6828 / 4] = value;
    asm volatile("" : : "r"(value) : "r3");
    cycles = 6;
    asm("" : "+r"(cycles));
    count = cycles;
    do {
        asm volatile("");
    } while (--count != 0);
    value |= 0xD0u;
    asm("" : "+r"(value));
    base[0x6828 / 4] = value;
}

INCLUDE_ASM(func_801B2D28)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2D28.s"
}

INCLUDE_ASM(func_801B2D3C)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2D3C.s"
}

INCLUDE_ASM(func_801B2D7C)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2D7C.s"
}

INCLUDE_ASM(func_801B2DB0)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2DB0.s"
}

INCLUDE_ASM(func_801B2DEC)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2DEC.s"
}

INCLUDE_ASM(func_801B2E1C)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2E1C.s"
}

INCLUDE_ASM(func_801B2E6C)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2E6C.s"
}

INCLUDE_ASM(func_801B2EDC)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2EDC.s"
}

INCLUDE_ASM(func_801B2F44)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2F44.s"
}

INCLUDE_ASM(func_801B2FA8)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B2FA8.s"
}

INCLUDE_ASM(func_801B3018)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B3018.s"
}

INCLUDE_ASM(func_801B3080)
{
#include "asm/nonmatchings/runtime/debug_monitor_support/func_801B3080.s"
}





















typedef struct MonitorPacket3284 {
    unsigned char kind;
    unsigned char reserved1;
    unsigned short length;
    unsigned int reserved4;
    unsigned char command;
    unsigned char reserved9[3];
    unsigned int address;
    unsigned int argument;
    unsigned int size;
} MonitorPacket3284;

extern int lbl_80316B14[];

extern void func_801B2F44(unsigned int size);

extern void func_801B3080(const void *data, unsigned int size);

void func_801B3284(unsigned int address, unsigned int unused, unsigned int size, unsigned int argument)
{
    MonitorPacket3284 packet;
    unsigned char *p = (unsigned char *)&packet;
    unsigned int i;
    for (i = 0; i < sizeof(packet); ++i)
        *p++ = 0;
    {
        unsigned int length = 16;
        asm("" : "+r"(length));
        packet.length = length << 8;
    }
    packet.kind = 9;
    if (lbl_80316B14[0])
        packet.command = 9;
    else
        packet.command = 11;
    packet.address = address;
    packet.argument = argument;
    packet.size = size;
    func_801B2F44(sizeof(packet));
    func_801B3080(&packet, sizeof(packet));
}

extern volatile unsigned int lbl_80316B10[];

extern volatile unsigned int lbl_80316B08[];

extern volatile unsigned int lbl_80316B0C[];

extern volatile int lbl_8024AFD0[];

void func_801B3310(void)
{
    /* The branch uses a separate address setup for the same pending count. */
    extern volatile unsigned int branch_pending[] asm("lbl_80316B10");
    unsigned int current = lbl_80316B10[0];
    register unsigned int limit asm("r0") = 0x1FC00;
    unsigned int amount = 0x1FC00;

    /* Keep the comparison limit distinct from the selected transfer amount. */
    asm("" : "+r"(limit) : "r"(current));
    if (current <= limit)
        amount = branch_pending[0];
    lbl_80316B10[0] -= amount;
    lbl_8024AFD0[0] = 2;
    lbl_80316B08[0] = amount >> 10;
    lbl_80316B0C[0] = amount & 0x3FF;
}

extern volatile unsigned int lbl_80316B04[];

extern void func_801B3310(void);

extern void func_801B2E1C(void);

extern void func_801B2E6C(unsigned int address, unsigned int length);

void func_801B336C(void)
{
    unsigned int address = lbl_80316B04[0];
    unsigned int length;
    *(volatile unsigned int *)0xCC003000 = 0x1000;
    func_801B3310();
    if (lbl_80316B08[0] != 0) {
        register unsigned int next_address asm("r11") = lbl_80316B04[0];
        register unsigned int chunks asm("r9") = lbl_80316B08[0];
        length = 0x400;
        next_address += 0x400;
        chunks--;
        asm("" : "+r"(next_address) : "r"(chunks));
        lbl_80316B04[0] = next_address;
        lbl_80316B08[0] = chunks;
    } else {
        length = lbl_80316B0C[0];
        lbl_80316B0C[0] = 0;
    }
    func_801B2E1C();
    func_801B2E6C(address, length);
}

extern int func_801B3840(void);

extern void func_801B3284(unsigned int address, unsigned int unused, unsigned int size, unsigned int argument);

extern void (*lbl_8024AFD4[])(unsigned int);

extern unsigned int lbl_80316B00[];

int func_801B33F8(unsigned int address, unsigned int buffer, unsigned int size,
                  void (*callback)(unsigned int), unsigned int argument, int mode)
{
    if ((buffer & 31) == 0 && (size & 31) == 0) {
        func_801B3840();
        lbl_80316B14[0] = mode;
        lbl_8024AFD4[0] = callback;
        func_801B3284(address, buffer, size, argument);
        lbl_80316B10[0] = size;
        lbl_80316B00[0] = address;
        /* This setup store uses an ordinary access to the shared cursor. */
        *(unsigned int *)lbl_80316B04 = buffer;
        lbl_8024AFD0[0] = 1;
        return 0;
    }
    return -1;
}

extern int func_801B289C(void);

extern void func_801B2EDC(unsigned int address, unsigned int length);

void func_801B349C(void)
{
    /* Cursor accesses are ordinary; transfer counters remain volatile. */
    register unsigned int address asm("r30") = *(unsigned int *)lbl_80316B04;
    unsigned int length;
    while (func_801B289C() == 0) {}
    *(volatile unsigned int *)0xCC003000 = 0x1000;
    func_801B3310();
    if (lbl_80316B08[0] != 0) {
        register unsigned int chunks asm("r11") = lbl_80316B08[0];
        register unsigned int next_address asm("r10") = *(unsigned int *)lbl_80316B04;
        length = 0x400;
        chunks--;
        next_address += 0x400;
        asm("" : "+r"(next_address) : "r"(chunks));
        lbl_80316B08[0] = chunks;
        *(unsigned int *)lbl_80316B04 = next_address;
    } else {
        length = lbl_80316B0C[0];
        lbl_80316B0C[0] = 0;
    }
    func_801B2E1C();
    func_801B2EDC(address, length);
}



extern int lbl_80316B18[];

extern unsigned char lbl_80316B20[];

extern int func_801B289C(void);

extern int func_801B2924(void *buffer, unsigned int size);

extern int func_801B2AE0(void *buffer, unsigned int size);

void func_801B36C0(void)
{
    unsigned char *packet = lbl_80316B20;
    unsigned int size;
    do {
        size = func_801B289C();
    } while (size == 0);
    func_801B2924(packet, size);
    {
        int result = *(int *)(packet + 8);
        *(unsigned short *)(packet + 2) = 0;
        lbl_80316B18[0] = result;
    }
    func_801B2AE0(packet, 8);
    lbl_8024AFD0[0] = 0;
    if (lbl_8024AFD4[0]) {
        lbl_8024AFD4[0](lbl_80316B18[0]);
        lbl_8024AFD4[0] = 0;
    }
    *(volatile unsigned int *)0xCC003000 = 0x1000;
}

extern int func_801B289C(void);

extern int func_801B2924(void *buffer, unsigned int size);

extern int func_801B2AE0(void *buffer, unsigned int size);

extern int lbl_80316B18[];

extern unsigned char lbl_80316B20[];

void func_801B3768(void)
{
    unsigned char *packet = lbl_80316B20;
    if (lbl_80316B14[0]) {
        int size;
        do {
            size = func_801B289C();
        } while (size == 0);
        func_801B2924(packet, size);
        lbl_80316B18[0] = *(int *)(packet + 8);
        *(unsigned short *)(packet + 2) = 0;
        func_801B2AE0(packet, 8);
        lbl_8024AFD0[0] = 0;
        if (lbl_8024AFD4[0]) {
            lbl_8024AFD4[0](lbl_80316B18[0]);
            lbl_8024AFD4[0] = 0;
        }
    }
    lbl_8024AFD4[0] = 0;
    *(volatile unsigned int *)0xCC006828 = 8;
    *(volatile unsigned int *)0xCC003000 = 0x1000;
    lbl_8024AFD0[0] = 0;
}

extern volatile int lbl_8024AFD0[];

extern int lbl_80316B18[];

extern void func_801B3768(void);

extern void func_801B353C(void);

int func_801B3840(void)
{
    if (lbl_8024AFD0[0] == 0)
        return 0;
    if (lbl_8024AFD0[0] == 5)
        func_801B3768();
    else
        func_801B353C();
    return lbl_80316B18[0];
}

extern void func_801B336C(void);
extern void func_801B36C0(void);
extern unsigned int lbl_8024AFDC[];

void func_801B3894(unsigned int state)
{
    switch (state) {
    case 1:
        func_801B336C();
        break;
    case 2:
    case 4:
        lbl_8024AFDC[0]++;
        break;
    case 5:
        func_801B36C0();
        break;
    case 3:
    default:
        break;
    }
}

struct OSContext;

extern unsigned int lbl_8024AFD8[];

void func_801B3908(short interrupt, struct OSContext *context)
{
    unsigned int address = lbl_80316B04[0];
    unsigned int length;
    lbl_8024AFD8[0]++;
    *(volatile unsigned int *)0xCC006828 = 0x88;
    if (lbl_8024AFD0[0] != 0) {
        if (lbl_80316B08[0] != 0) {
            if (lbl_8024AFD0[0] == 4) {
                lbl_80316B04[0] = address + 0x200;
                length = 0x200;
            } else {
                lbl_80316B04[0] = address + 0x400;
                length = 0x400;
            }
            lbl_80316B08[0]--;
        } else if (lbl_80316B0C[0] != 0) {
            length = lbl_80316B0C[0];
            lbl_80316B0C[0] = 0;
        } else {
            *(volatile unsigned int *)0xCC006828 = 0;
            if (lbl_80316B10[0] != 0) {
                if (lbl_8024AFD0[0] != 4)
                    lbl_8024AFD0[0] = 1;
            } else if (lbl_80316B14[0] != 0) {
                lbl_8024AFD0[0] = 5;
            } else {
                lbl_8024AFD0[0] = 0;
                lbl_80316B18[0] = 0;
                if (lbl_8024AFD4[0]) {
                    lbl_8024AFD4[0](0);
                    lbl_8024AFD4[0] = 0;
                }
            }
            return;
        }
        func_801B2E6C(address, length);
    }
}

typedef struct OSContext OSContext;

typedef void (*MonitorInterruptHandler)(short interrupt, OSContext *context);

extern int fn_801C0D3C(void);

extern int fn_801C0D64(int enabled);

extern MonitorInterruptHandler fn_801C0D88(short interrupt, MonitorInterruptHandler handler);

extern unsigned int fn_801C118C(unsigned int mask);

extern void func_801B3908(short interrupt, OSContext *context);

void func_801B3A44(void)
{
    int enabled = fn_801C0D3C();
    fn_801C0D88(16, func_801B3908);
    fn_801C118C(0x8000);
    *(volatile unsigned int *)0xCC006828 |= 8;
    *(volatile unsigned int *)0xCC006828 &= ~4u;
    fn_801C0D64(enabled);
}



extern void func_801B3AB4(void);
extern void func_801B3AD4(void);

void func_801B3B80(void)
{
    func_801B3AB4();
    *(volatile unsigned int *)0xCC006008 = 0;
    *(volatile unsigned int *)0xCC00601C = 1;
    func_801B3AD4();
}



int func_801B3C44(int value)
{
    if (value > 0x5705FFFF)
        return 0x52100;
    return 0;
}

extern void fn_801B3D18(unsigned int exception, void *context, unsigned int dsisr, unsigned int dar) __attribute__((noreturn));

/* Stackless entry; the handler resumes an OS context through rfi. */
extern void fn_801B3D04(void) __attribute__((noreturn, naked));
void fn_801B3D04(void)
{
    fn_801B3D18(0, 0, 0, 0);
}

extern int lbl_8024AFE0[];
extern int lbl_8024AD1C[];

void func_801B3F8C(int value)
{
    if (value == -32768) {
        lbl_8024AFE0[0] = value;
        lbl_8024AD1C[0] = 0;
    }
}

extern int lbl_80316B80[];

extern int lbl_80316B84[];

extern int lbl_80316B8C[];

extern int lbl_80316B40[];

extern unsigned char lbl_80316B90[];

extern unsigned char lbl_80316B91[];

typedef void (*MonitorExceptionHandler)(unsigned char exception, OSContext *context);

extern void fn_801B3C64(unsigned char exception, OSContext *context);

extern MonitorExceptionHandler func_801BE060(unsigned char exception, MonitorExceptionHandler handler);

void func_801B3FAC(void)
{
    if (lbl_8024AFE0[0] == -32768) {
        lbl_80316B40[0] = 0;
        lbl_80316B80[0] = 0;
        lbl_80316B84[0] = -1;
        lbl_80316B8C[0] = 0;
        lbl_80316B91[0] = 1;
        lbl_80316B90[0] = 1;
        func_801B3AD4();
        func_801BE060(2, fn_801B3C64);
    }
}

unsigned int func_801B4028(int command)
{
    unsigned int changed = 0;
    if (lbl_8024AFE0[0] != -32768)
        return 0;
    switch (command) {
    case 0:
        lbl_80316B91[0] = 0;
        break;
    case 1:
        lbl_80316B91[0] = 1;
        break;
    case 2:
        lbl_80316B90[0] = 0;
        func_801B3AB4();
        changed = 0x80000000u;
        break;
    case 3:
        lbl_80316B90[0] = 1;
        func_801B3AD4();
        changed = 0x80000000u;
        break;
    }
    return changed | (lbl_80316B90[0] << 8) | lbl_80316B91[0];
}

/*
 * Assembly entry: r3 points to the DVD status register. The caller at
 * 0x801B0DE4 also consumes the acknowledged status in r4 at 0x801B0DEC.
 * Keep that extra register result live through the return; the empty asm
 * emits no instructions. No fixed monitor-context register is used here.
 */
void func_801B0D74(volatile unsigned int *status_register)
{
    register unsigned int status asm("r4");
    do {
        status = *status_register & 0x14;
    } while (status == 0);
    *status_register = status;
    asm("" : : "r"(status));
}

void func_801B2CEC(void)
{
    register volatile unsigned char *base asm("r4") = (volatile unsigned char *)0xCC000000;
    register unsigned int value asm("r3");
    value = *(volatile unsigned int *)(base + 0x6828);
    value &= 5;
    *(volatile unsigned int *)(base + 0x6828) = value;
}

extern void func_801B349C(void);

extern void func_801B2EDC(unsigned int address, unsigned int length);



void func_801B353C(void)
{
    if (lbl_8024AFD0[0] == 1)
        func_801B349C();
    while (*(volatile unsigned int *)0xCC006834 & 1) {}
    /* The cursor uses ordinary accesses here; transfer counts stay volatile. */
    while (--lbl_80316B08[0] != (unsigned int)-1) {
        func_801B2EDC(*(unsigned int *)lbl_80316B04, 0x400);
        *(unsigned int *)lbl_80316B04 += 0x400;
    }
    if (lbl_80316B0C[0] != 0) {
        func_801B2EDC(*(unsigned int *)lbl_80316B04, lbl_80316B0C[0]);
        lbl_80316B0C[0] = 0;
    }
    *(volatile unsigned int *)0xCC006828 = 0;
    while (lbl_80316B10[0] != 0) {
        func_801B349C();
        while (--lbl_80316B08[0] != (unsigned int)-1) {
            func_801B2EDC(*(unsigned int *)lbl_80316B04, 0x400);
            *(unsigned int *)lbl_80316B04 += 0x400;
        }
        if (lbl_80316B0C[0] != 0) {
            func_801B2EDC(*(unsigned int *)lbl_80316B04, lbl_80316B0C[0]);
            lbl_80316B0C[0] = 0;
        }
        *(volatile unsigned int *)0xCC006828 = 0;
    }
    func_801B3768();
}




void func_801B3AF8(void *buffer)
{
    func_801B3AB4();
    *(volatile unsigned int *)0xCC006008 = 0x12000000;
    *(volatile unsigned int *)0xCC00600C = 0;
    *(volatile unsigned int *)0xCC006010 = 0x20;
    *(volatile unsigned int *)0xCC006018 = 0x20;
    *(volatile unsigned int *)0xCC006014 = (unsigned int)buffer;
    *(volatile unsigned int *)0xCC00601C = 3;
    func_801B3AD4();
}





extern unsigned int lbl_80316B88[];

extern unsigned char lbl_80316B60[];

extern void func_801B3AF8(void *buffer);

extern void func_801B3B80(void);

void func_801B3BC4(unsigned int length)
{
    unsigned int rounded = (length + 31u) & ~31u;
    if (rounded == lbl_80316B88[0]) {
        lbl_80316B80[0] = 0;
        lbl_80316B84[0] += rounded;
        func_801B3AF8(lbl_80316B60);
    } else {
        lbl_80316B84[0] = -1;
        lbl_80316B80[0] = 0x31100;
        func_801B3B80();
    }
}
