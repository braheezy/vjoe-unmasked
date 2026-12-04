/* Dolphin SDK C imported from doldecomp/mkdd (CC0-1.0).
 * Revision 1d2918ca577817ba431baddb78dda24831e0e0bb.
 * See research/sdk/mkdd-comparison/imports.md for provenance and exact checks.
 */
#include "include_asm.h"
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct OSThread OSThread;
typedef struct OSThreadQueue {
    OSThread* head;
    OSThread* tail;
} OSThreadQueue;
typedef void* OSMessage;
typedef struct OSMessageQueue {
    OSThreadQueue queueSend;
    OSThreadQueue queueReceive;
    OSMessage* msgArray;
    s32 msgCount;
    s32 firstIndex;
    s32 usedCount;
} OSMessageQueue;
extern void OSInitThreadQueue(OSThreadQueue* queue);

typedef unsigned char u8;

typedef unsigned long SDKu32;

typedef signed long SDKs32;

typedef int BOOL;

extern SDKu32 fn_801C3FD8(void);

extern volatile u16 __DSPRegs[32] : 0xCC005000;

typedef struct HeapCell { struct HeapCell *prev; struct HeapCell *next; u32 size; } HeapCell;

typedef double f64;

typedef struct OSContext {
  SDKu32 gpr[32];
  SDKu32 cr;
  SDKu32 lr;
  SDKu32 ctr;
  SDKu32 xer;

  f64 fpr[32];

  SDKu32 fpscr_pad;
  SDKu32 fpscr;

  SDKu32 srr0;
  SDKu32 srr1;

  u16 mode;
  u16 state;

  SDKu32 gqr[8];
  SDKu32 psf_pad;
  f64 psf[32];

} OSContext;

typedef struct OSMutex OSMutex;

typedef SDKs32 OSPriority;

typedef struct OSThreadLink {
  OSThread* next;
  OSThread* prev;
} OSThreadLink;

typedef struct OSMutexQueue {
  OSMutex* head;
  OSMutex* tail;
} OSMutexQueue;

struct OSThread {
  OSContext context;
  u16 state;
  u16 attr;
  SDKs32 suspend;
  OSPriority priority;
  OSPriority base;
  void* val;
  OSThreadQueue* queue;
  OSThreadLink link;
  OSThreadQueue queueJoin;
  OSMutex* mutex;
  OSMutexQueue queueMutex;
  OSThreadLink linkActive;
  u8* stackBase;
  SDKu32* stackEnd;
  SDKs32 error;
  void* specific[2];
};

extern OSThread* __OSCurrentThread : 0x800000E4;

extern SDKu32 func_801BF808(void);

extern volatile SDKu32 __EXIRegs[16] : 0xCC006800;

/* OSInitMessageQueue — libs/dolphin/os/OSMessage.c */
void OSInitMessageQueue(OSMessageQueue* mq, OSMessage* msgArray, s32 msgCount) {
  OSInitThreadQueue(&mq->queueSend);
  OSInitThreadQueue(&mq->queueReceive);
  mq->msgArray = msgArray;
  mq->msgCount = msgCount;
  mq->firstIndex = 0;
  mq->usedCount = 0;
}

/* OSInitThreadQueue — libs/dolphin/os/OSThread.c */
void OSInitThreadQueue(OSThreadQueue* queue) { queue->head = queue->tail = 0; }


void __OSStopAudioSystem(void) {
  /* MKDD __OSStopAudioSystem — libs/dolphin/os/OSAudioSystem.c; CC0-1.0.
   * Snapshot 04a102e3ddcf8ebbd76c26b5eb870b7b54d44a94e29a770422f4015076091f4c
   * Source SHA256 75a07754baf6c0db92206660b35d7e4532dfb416f001014d0fb3bc45820a8adf */
  SDKu32 r28;

  __DSPRegs[5] = 0x804;
  r28 = __DSPRegs[27];
  __DSPRegs[27] = r28 & ~0x8000;
  r28 = __DSPRegs[5];
  while (r28 & (0x400)) {
    r28 = __DSPRegs[5];
  }
  r28 = __DSPRegs[5];
  while (r28 & (0x200)) {
    r28 = __DSPRegs[5];
  }
  __DSPRegs[5] = 0x8ac;
  __DSPRegs[0] = 0;

  while (((__DSPRegs[2] << 16) | __DSPRegs[3]) & 0x80000000)
    ;
  r28 = fn_801C3FD8();
  while ((SDKs32)(fn_801C3FD8() - r28) < 0x2c)
    ;
  __DSPRegs[5] |= 1;
  r28 = __DSPRegs[5];
  while (r28 & (0x001)) {
    r28 = __DSPRegs[5];
  }

}

HeapCell *DLInsert(HeapCell *list, HeapCell *cell, void *unused /* needed to match OSFreeToHeap */)
{
  /* MKDD DLInsert — libs/dolphin/os/OSAlloc.c; CC0-1.0.
   * Snapshot 04a102e3ddcf8ebbd76c26b5eb870b7b54d44a94e29a770422f4015076091f4c
   * Source SHA256 0ae3ad203646785c57732c5a87d32229190330067addf45d9c9899746493bb4b */
    HeapCell *before = 0;
    HeapCell *after = list;

    while (after != 0)
    {
        if (cell <= after)
            break;
        before = after;
        after = after->next;
    }
    cell->next = after;
    cell->prev = before;
    if (after != 0)
    {
        after->prev = cell;
        if ((u8 *)cell + cell->size == (u8 *)after)
        {
            cell->size += after->size;
            after = after->next;
            cell->next = after;
            if (after != 0)
                after->prev = cell;
        }
    }
    if (before != 0)
    {
        before->next = cell;
        if ((u8 *)before + before->size == (u8 *)cell)
        {
            before->size += cell->size;
            before->next = after;
            if (after != 0)
                after->prev = before;
        }
        return list;
    }
    return cell;
}

void OSClearStack(u8 val) {
  /* MKDD OSClearStack — libs/dolphin/os/OSThread.c; CC0-1.0.
   * Snapshot 04a102e3ddcf8ebbd76c26b5eb870b7b54d44a94e29a770422f4015076091f4c
   * Source SHA256 1bc60152c73182bae99aaf58b1a0575a646533f3b1facb3ae6d054cf1e65ab41
   * Complete OSContext/OSThread layouts and absolute current-thread slot from donor. */
  register SDKu32 sp;
  register SDKu32* p;
  register SDKu32 pattern;

  pattern = ((SDKu32)val << 24) | ((SDKu32)val << 16) | ((SDKu32)val << 8) | (SDKu32)val;
  sp = func_801BF808();
  for (p = __OSCurrentThread->stackEnd + 1; p < (SDKu32*)sp; ++p) {
    *p = pattern;
  }
}



SDKu32 EXIClearInterrupts(SDKs32 chan, BOOL exi, BOOL tc, BOOL ext)
{
  /* MKDD EXIClearInterrupts — libs/dolphin/exi/EXIBios.c; CC0-1.0.
   * Snapshot 04a102e3ddcf8ebbd76c26b5eb870b7b54d44a94e29a770422f4015076091f4c
   * Source SHA256 d38393b0b980a3db7eea4efc21e9a4b60a4c53cbcb16c21e898f5b82512792f6 */
    SDKu32 cpr;
    SDKu32 prev;

    prev = cpr = __EXIRegs[((chan)*5) + (0)];
    cpr &= 0x7f5;
    if (exi)
        cpr |= 2;
    if (tc)
        cpr |= 8;
    if (ext)
        cpr |= 0x800;
    __EXIRegs[((chan)*5) + (0)] = cpr;
    return prev;
}





extern volatile u16 __MEMRegs[64] : 0xCC004000;

extern SDKu32 fn_801C1104(SDKu32 global);

BOOL OnReset(BOOL final) {
  /* MKDD OnReset — libs/dolphin/os/OSMemory.c; CC0-1.0.
   * Snapshot 04a102e3ddcf8ebbd76c26b5eb870b7b54d44a94e29a770422f4015076091f4c
   * Source SHA256 770b49e4e7bdf70d74f43da12141e5cae3515a583c29d64f3d635ca1b1a668b0 */
  if (final != 0) {
    __MEMRegs[8] = 0xFF;
    fn_801C1104(0xf0000000);
  }
  return 1;
}

typedef struct OSMutexLink { OSMutex* next; OSMutex* prev; } OSMutexLink;

struct OSMutex { OSThreadQueue queue; OSThread* thread; SDKs32 count; OSMutexLink link; };

OSPriority __OSGetEffectivePriority(OSThread* thread) {
  /* MKDD __OSGetEffectivePriority — libs/dolphin/os/OSThread.c; CC0-1.0.
   * Snapshot 04a102e3ddcf8ebbd76c26b5eb870b7b54d44a94e29a770422f4015076091f4c
   * Source SHA256 1bc60152c73182bae99aaf58b1a0575a646533f3b1facb3ae6d054cf1e65ab41 */
  OSPriority priority;
  OSMutex* mutex;
  OSThread* blocked;

  priority = thread->base;
  for (mutex = thread->queueMutex.head; mutex; mutex = mutex->link.next) {
    blocked = mutex->queue.head;
    if (blocked && blocked->priority < priority) {
      priority = blocked->priority;
    }
  }
  return priority;
}

extern BOOL fn_801C0D3C(void);

extern void func_801BEFDC(void);

extern BOOL fn_801C0D64(BOOL level);

void LCEnable() {
  /* MKDD LCEnable — libs/dolphin/os/OSCache.c; CC0-1.0.
   * Snapshot 04a102e3ddcf8ebbd76c26b5eb870b7b54d44a94e29a770422f4015076091f4c
   * Source SHA256 3dea78fcadd3511029a709d694920991af5ab89c75d99352b1eff00393ccc51f */
  BOOL enabled;

  enabled = fn_801C0D3C();
  func_801BEFDC();
  fn_801C0D64(enabled);
}



typedef struct OSModuleInfo OSModuleInfo;

typedef struct OSModuleQueue { OSModuleInfo* head; OSModuleInfo* tail; } OSModuleQueue;

extern OSModuleQueue __OSModuleInfoList : 0x800030C8;

extern const void* __OSStringTable : 0x800030D0;

void __OSModuleInit(void) {
  /* MKDD __OSModuleInit — libs/dolphin/os/OSLink.c; CC0-1.0.
   * Snapshot 04a102e3ddcf8ebbd76c26b5eb870b7b54d44a94e29a770422f4015076091f4c
   * Source SHA256 ac503ad04902c5d4a367b11aa93d9ab588088fa628eeb1dec0741ee59ba2c956 */
  __OSModuleInfoList.head = __OSModuleInfoList.tail = 0;
  __OSStringTable = 0;
}

typedef signed long long OSTime;
typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm* alarm, OSContext* context);
struct OSAlarm { OSAlarmHandler handler; SDKu32 tag; OSTime fire; OSAlarm* prev; OSAlarm* next; OSTime period; OSTime start; };

void OSCreateAlarm(OSAlarm *alarm)
{
  /* MKDD OSCreateAlarm — libs/dolphin/os/OSAlarm.c; CC0-1.0.
   * Snapshot 8fd0fec089c6746f0da37c2957ef9c9589e34ef4ae30efa44ef08c1a8d1e065c
   * Source SHA256 f246ae21f085887d357ad08451121d5f467d9683c5bb0756b2abbbe343101ed5 */
    alarm->handler = 0;
    alarm->tag = 0;
}

typedef struct OSInitBootInfo {
    u8 diskID[0x20];
    SDKu32 magic;
    SDKu32 version;
    SDKu32 memorySize;
    SDKu32 consoleType;
    void* arenaLo;
    void* arenaHi;
} OSInitBootInfo;

typedef struct OSInitBI2Debug {
    u8 reserved0[0xc];
    SDKu32 debugFlag;
    u8 reserved10[0x14];
    SDKu32 padSpec;
} OSInitBI2Debug;

typedef signed short SDKInterrupt;

typedef void (*SDKInterruptHandler)(SDKInterrupt interrupt, OSContext* context);

typedef struct sdk_fn_801CC2EC_DVDCommandBlock sdk_fn_801CC2EC_DVDCommandBlock;

typedef struct OSInitDriveStorage { u8 info[0x20]; u8 block[0x30]; } OSInitDriveStorage;

extern OSInitDriveStorage lbl_80316D40;

extern char lbl_8024B680[0x778];

extern char lbl_80337D6C[6];

extern const char* lbl_80337D68;

extern OSInitBootInfo* lbl_80338250;

extern SDKu32* lbl_80338254;

extern SDKu32 lbl_80338258;

extern BOOL lbl_8033825C;

extern BOOL lbl_80338270;

extern BOOL lbl_80338280;

extern OSTime lbl_80338288;

extern SDKu32 lbl_8033836C;

extern SDKu32 lbl_803384B0;

extern u8 __OSInitArenaLo[] : 0x80349dc0;

extern u8 __OSInitArenaHi[] : 0x81780000;

extern u8 __OSInitDBStackEnd[] : 0x80349da0;

extern OSTime fn_801C3FE0(void);

extern void func_801BD66C(SDKu32 value);

extern void func_801BD674(SDKu32 value);

extern void func_801BD67C(SDKu32 value);

extern void func_801BD684(SDKu32 value);

extern void func_801BD68C(SDKu32 value);

extern void func_801BD694(SDKu32 value);

extern void func_801BD6FC(void);

extern void func_801BD724(void);

extern void func_801BEBF0(void* arenaLo);

extern void func_801BEBE8(void* arenaHi);

extern void func_801BDDB8(void);

extern void fn_801C2D8C(void);

extern void func_801BE218(void);

extern void __OSModuleInit(void);

extern void fn_801C0DB8(void);

extern SDKInterruptHandler fn_801C0D88(SDKInterrupt interrupt, SDKInterruptHandler handler);

extern void fn_801C1E90(short interrupt, OSContext* context);

extern void func_801BFC1C(void);

extern void func_801BF300(void);

extern void fn_801C5D4C(void);

extern void fn_801C73A8(void);

extern void fn_801C2394(void);

extern void fn_801C2DF4(void);

extern void func_801BEBF8(void);

extern SDKu32 func_801BD6E4(void);

extern void func_801BD6EC(SDKu32 value);

extern void fn_801C1984(void);

extern void debug_printf(const char* format, ...);

extern void* func_801BEBD8(void);

extern void* func_801BEBE0(void);

extern void func_801BE1EC(const char* version);

extern void func_801B04B8(void);

extern void func_801BD87C(void);

extern BOOL fn_801C0D50(void);

extern void fn_801C9970(void);

extern void func_801BEEA0(void* addr, SDKu32 size);

extern void fn_801BD9A4(SDKs32 result, sdk_fn_801CC2EC_DVDCommandBlock* block);

extern BOOL fn_801CB894(sdk_fn_801CC2EC_DVDCommandBlock* block, void* info,
                      void (*callback)(SDKs32 result, sdk_fn_801CC2EC_DVDCommandBlock* block));

#pragma push /* func_801BD9E0 context */
#pragma peephole off
OSInitDriveStorage lbl_80316D40;

void func_801BD9E0(void)
{
    OSInitBI2Debug* debugInfo;
    void* debugArenaLo;
    SDKu32 consoleType;
    SDKu32 tdev;

    char* strings = lbl_8024B680;

    if (lbl_80338270 == 0) {
        lbl_80338270 = 1;
        lbl_80338288 = fn_801C3FE0();
        fn_801C0D3C();
        func_801BD66C(0);
        func_801BD674(0);
        func_801BD67C(0);
        func_801BD684(0);
        func_801BD68C(0);
        func_801BD694(0);
        func_801BD6FC();
        func_801BD724();

        lbl_80338254 = 0;
        lbl_80338250 = (OSInitBootInfo*)0x80000000;
        lbl_8033836C = 0;
        debugInfo = *(OSInitBI2Debug**)0x800000F4;
        if (debugInfo != 0) {
            lbl_80338254 = &debugInfo->debugFlag;
            lbl_803384B0 = debugInfo->padSpec;
            *(u8*)0x800030E8 = (u8)*lbl_80338254;
            *(u8*)0x800030E9 = (u8)lbl_803384B0;
        } else if (lbl_80338250->arenaHi) {
            lbl_80338258 = *(u8*)0x800030E8;
            lbl_80338254 = &lbl_80338258;
            lbl_803384B0 = *(u8*)0x800030E9;
        }
        lbl_8033836C = 1;
        func_801BEBF0(lbl_80338250->arenaLo == 0 ? __OSInitArenaLo : lbl_80338250->arenaLo);
        if (lbl_80338250->arenaLo == 0 && lbl_80338254 != 0 && *lbl_80338254 < 2) {
            debugArenaLo = (void*)(((SDKu32)__OSInitDBStackEnd + 0x1f) & ~0x1f);
            func_801BEBF0(debugArenaLo);
        }
        func_801BEBE8(lbl_80338250->arenaHi == 0 ? __OSInitArenaHi : lbl_80338250->arenaHi);
        func_801BDDB8();
        fn_801C2D8C();
        func_801BE218();
        __OSModuleInit();
        fn_801C0DB8();
        fn_801C0D88(0x16, fn_801C1E90);
        func_801BFC1C();
        func_801BF300();
        fn_801C5D4C();
        fn_801C73A8();
        fn_801C2394();
        fn_801C2DF4();
        func_801BEBF8();
        func_801BD6EC(func_801BD6E4() & 0xbfffffff);
        if (lbl_80338280 == 0)
            fn_801C1984();

        debug_printf(strings + 0x44);
        debug_printf(strings + 0x54, strings + 0x6c, strings + 0x78);
        debug_printf(strings + 0x84);
        if (lbl_80338250 == 0 || (consoleType = lbl_80338250->consoleType) == 0)
            consoleType = 0x10000002;
        else
            consoleType = lbl_80338250->consoleType;
        switch (consoleType & 0xf0000000) {
        case 0:
            debug_printf(strings + 0x94, consoleType);
            break;
        case 0x10000000:
        case 0x20000000:
            switch (consoleType & 0x0fffffff) {
            case 0x10000000:
                debug_printf(strings + 0xa0);
                break;
            case 0x10000001:
                debug_printf(strings + 0xb0);
                break;
            case 0x10000002:
                debug_printf(strings + 0xc0);
                break;
            case 0x10000003:
                debug_printf(strings + 0xd0);
                break;
            default:
                tdev = (u32)consoleType & 0x0fffffff;
                debug_printf(strings + 0xe0, tdev - 3, consoleType);
                break;
            }
            break;
        default:
            debug_printf(lbl_80337D6C, consoleType);
            break;
        }
        debug_printf(strings + 0xfc, lbl_80338250->memorySize >> 20);
        debug_printf(strings + 0x10c, func_801BEBE0(), func_801BEBD8());
        func_801BE1EC(lbl_80337D68);
        if (lbl_80338254 && *lbl_80338254 >= 2)
            func_801B04B8();
        func_801BD87C();
        fn_801C0D50();
        if (lbl_80338280 == 0) {
            fn_801C9970();
            if (lbl_8033825C) {
                *(u16*)0x800030E6 = 0x9000;
                return;
            }
            func_801BEEA0(lbl_80316D40.info, 0x20);
            fn_801CB894((sdk_fn_801CC2EC_DVDCommandBlock*)(lbl_80316D40.block),
                        lbl_80316D40.info, fn_801BD9A4);
        }
    }
}
#pragma pop

typedef u8 OSException;

typedef void (*OSExceptionHandler)(OSException exception, OSContext* context);

extern OSExceptionHandler* lbl_80338274;

INCLUDE_ASM(fn_801BE05C)
{
#include "asm/nonmatchings/dolphin/os_exi/fn_801BE05C.s"
}

OSExceptionHandler func_801BE060(OSException exception, OSExceptionHandler handler)
{
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

    unsigned int offset = exception;
    OSExceptionHandler *slot = (OSExceptionHandler *)((u8 *)lbl_80338274 + (offset << 2));
    OSExceptionHandler oldHandler = *slot;
    *slot = handler;
    return oldHandler;
}
#pragma pop

OSExceptionHandler func_801BE07C(u8 exception)
{
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

    return lbl_80338274[exception];
}
#pragma pop

extern volatile SDKu32 di[16] : 0xCC006000;

SDKu32 func_801BE1D8(void) {
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off
 return di[9] & 0xFF; }
#pragma pop

extern char lbl_80337D74[4];

extern void debug_printf(const char* format, ...);

void func_801BE1EC(const char* version) {
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

    debug_printf(lbl_80337D74, version);
}
#pragma pop

typedef u8 SDKException;

typedef void (*SDKExceptionHandler)(SDKException exception, OSContext* context);

extern SDKExceptionHandler func_801BE07C(SDKException exception);

extern SDKExceptionHandler func_801BE060(SDKException exception, SDKExceptionHandler handler);

extern void fn_801BE878(SDKException exception, OSContext* context);

typedef struct OSAlarmQueue { OSAlarm* head; OSAlarm* tail; } OSAlarmQueue;

extern OSAlarmQueue lbl_80338290;

/* SDK alarm initialization; no reset-hook registration in this SDK revision. */
void func_801BE218(void)
{
    if (func_801BE07C(8) != fn_801BE878) {
        lbl_80338290.head = lbl_80338290.tail = 0;
        func_801BE060(8, fn_801BE878);
    }
}





extern OSTime fn_801C3FE0(void);

extern void func_801BD648(SDKu32 value);

/* Cancel an alarm and reprogram the decrementer when the queue head changes. */
void func_801BE52C(OSAlarm* alarm)
{
    OSAlarm* next;
    OSTime delta;
    BOOL enabled;

    enabled = fn_801C0D3C();
    if (alarm->handler == 0) {
        fn_801C0D64(enabled);
        return;
    }
    next = alarm->next;
    if (next == 0) {
        lbl_80338290.tail = alarm->prev;
    } else {
        next->prev = alarm->prev;
    }
    if (alarm->prev) {
        alarm->prev->next = next;
    } else {
        lbl_80338290.head = next;
        if (next) {
            delta = next->fire - fn_801C3FE0();
            if (delta < 0) {
                func_801BD648(0);
            } else if (delta < 0x80000000LL) {
                func_801BD648((SDKu32)delta);
            } else {
                func_801BD648(0x7FFFFFFF);
            }
        }
    }
    alarm->handler = 0;
    fn_801C0D64(enabled);
}




extern int lbl_80337D78;

int func_801BEAEC(int heap)
{
    int previous = lbl_80337D78;
    lbl_80337D78 = heap;
    return previous;
}

typedef struct OSHeapDesc {
    SDKs32 size;
    HeapCell* free;
    HeapCell* allocated;
} OSHeapDesc;

extern OSHeapDesc* lbl_80338298;

extern inline HeapCell* AllocExtract(HeapCell* list, HeapCell* cell)
{
    if (cell->next != 0)
        cell->next->prev = cell->prev;
    if (cell->prev == 0)
        list = cell->next;
    else
        cell->prev->next = cell->next;
    return list;
};

/* Allocate the first fitting free cell, splitting space for a 32-byte header. */
void* func_801BE974(int heap, u32 requestedSize)
{
    s32 size;
    HeapCell* newCell;
    OSHeapDesc* hd;
    HeapCell* cell;
    u32 leftover;

    hd = &lbl_80338298[heap];
    size = (requestedSize + 63) & ~31u;
    for (cell = hd->free; cell != 0; cell = cell->next) {
        if (size <= (s32)cell->size)
            break;
    }
    if (cell == 0)
        return 0;

    leftover = cell->size - size;
    if (leftover < 64) {
        hd->free = AllocExtract(hd->free, cell);
    } else {
        cell->size = size;
        newCell = (HeapCell*)((u8*)cell + size);
        newCell->size = leftover;
        newCell->prev = cell->prev;
        newCell->next = cell->next;
        if (newCell->next != 0)
            newCell->next->prev = newCell;
        if (newCell->prev != 0)
            newCell->prev->next = newCell;
        else
            hd->free = newCell;
    }

    {
        HeapCell* allocated = hd->allocated;
        cell->next = allocated;
        cell->prev = 0;
        if (allocated != 0)
            allocated->prev = cell;
        hd->allocated = cell;
    }
    return (u8*)cell + 32;
}

extern HeapCell* DLInsert(HeapCell* list, HeapCell* cell, void* unused);

/* Return an allocated cell to the heap free list; payload headers are 32 bytes. */
void func_801BEA70(int heap, void* ptr)
{
    HeapCell* cell = (HeapCell*)((u8*)ptr - 32);
    OSHeapDesc* hd = &lbl_80338298[heap];
    HeapCell* allocated = hd->allocated;

    if (cell->next != 0) {
        cell->next->prev = cell->prev;
    }
    if (cell->prev == 0) {
        allocated = cell->next;
    } else {
        cell->prev->next = cell->next;
    }
    hd->allocated = allocated;
    hd->free = DLInsert(hd->free, cell, allocated);
}


extern SDKs32 lbl_8033829C;

extern void* lbl_803382A0;
extern void* lbl_803382A4;

/* Initialize heap descriptors and align the remaining arena to 32 bytes. */
void* func_801BEAFC(void* arenaStart, void* arenaEnd, int maxHeaps)
{
    SDKs32 size = maxHeaps * sizeof(OSHeapDesc);
    SDKs32 i;
    OSHeapDesc* hd;

    lbl_80338298 = arenaStart;
    lbl_8033829C = maxHeaps;
    for (i = 0; i < lbl_8033829C; i++) {
        hd = &lbl_80338298[i];
        hd->size = -1;
        hd->free = hd->allocated = 0;
    }
    lbl_80337D78 = -1;
    arenaStart = (char*)lbl_80338298 + size;
    arenaStart = (void*)(((SDKu32)arenaStart + 31) & ~31u);
    lbl_803382A0 = arenaStart;
    lbl_803382A4 = (void*)((SDKu32)arenaEnd & ~31u);
    return arenaStart;
}

int func_801BEB6C(void* start, void* end)
{
    SDKs32 i;
    OSHeapDesc* hd;
    HeapCell* cell;

    start = (void*)(((SDKu32)start + 31) & ~31u);
    end = (void*)((SDKu32)end & ~31u);
    for (i = 0; i < lbl_8033829C; i++) {
        hd = &lbl_80338298[i];
        if (hd->size < 0) {
            hd->size = (char*)end - (char*)start;
            cell = (HeapCell*)start;
            cell->prev = 0;
            cell->next = 0;
            cell->size = hd->size;
            hd->free = cell;
            hd->allocated = 0;
            return i;
        }
    }
    return -1;
}

extern void *lbl_803382A8;

void *func_801BEBD8(void) {
    return lbl_803382A8;
}

extern void* lbl_80337D80;

void* func_801BEBE0(void) {
    return lbl_80337D80;
}

extern void* lbl_803382A8;

void func_801BEBE8(void* arenaHi) {
    lbl_803382A8 = arenaHi;
}

extern void *lbl_80337D80;

void func_801BEBF0(void *arenaLo)
{
    lbl_80337D80 = arenaLo;
}



extern SDKu32 func_801BD6E4(void);

extern void func_801BD6EC(SDKu32 value);

extern void func_801BD658(void);

extern void func_801BF8F0(OSContext* context);

extern void debug_printf(const char* format, ...);

extern char lbl_8024BE78[];

void func_801BF1A0(u16 error, OSContext* context, ...)
{
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

    char* messages = lbl_8024BE78;
    SDKu32 hid2;
    hid2 = func_801BD6E4();

    debug_printf(messages + 0x2c);
    debug_printf(messages + 0x44, hid2, context->srr1);
    if ((hid2 & 0x00f00000UL) == 0UL || (context->srr1 & 0x00200000UL) == 0UL) {
        debug_printf(messages + 0x60);
        func_801BF8F0(context);
        func_801BD658();
    }
    debug_printf(messages + 0x90);
    debug_printf(messages + 0xcc);
    if ((hid2 & 0x00800000UL) != 0UL) {
        debug_printf(messages + 0x104);
    }
    if ((hid2 & 0x00400000UL) != 0UL) {
        debug_printf(messages + 0x144);
    }
    if ((hid2 & 0x00200000UL) != 0UL) {
        debug_printf(messages + 0x170);
    }
    if ((hid2 & 0x00100000UL) != 0UL) {
        debug_printf(messages + 0x190);
    }
    func_801BD6EC(hid2);
}
#pragma pop

INCLUDE_ASM(func_801BF640)
{
#include "asm/nonmatchings/dolphin/os_exi/func_801BF640.s"
}

extern volatile OSContext* __OSCurrentContext : 0x800000D4;
extern volatile OSContext* __OSFPUContext : 0x800000D8;

OSContext* OSGetCurrentContext(void) {
  /* MKDD OSGetCurrentContext — libs/dolphin/os/OSContext.c; CC0-1.0.
   * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f
   * Source SHA256 4735426915bc1cf9f3549d43d6763a31f5d87f49de3310d92f9517336e34ed52 */
  return (OSContext*)__OSCurrentContext;
}

INCLUDE_ASM(func_801BF808)
{
#include "asm/nonmatchings/dolphin/os_exi/func_801BF808.s"
}

void func_801BF810(register OSContext* context) {
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

    /* MKDD OSClearContext, libs/dolphin/os/OSContext.c (CC0-1.0).
     * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
    context->mode = 0;
    context->state = 0;
    if (context == __OSFPUContext)
        __OSFPUContext = 0;

}
#pragma pop

INCLUDE_ASM(func_801BF834)
{
#include "asm/nonmatchings/dolphin/os_exi/func_801BF834.s"
}

extern char lbl_8024C0A8[];
extern void func_801BF648(OSContext* context);
extern SDKu32 func_801B3124(f64 value);

void func_801BF8F0(OSContext* context) {
#pragma push
#pragma peephole off
  /* MKDD OSDumpContext, libs/dolphin/os/OSContext.c (CC0-1.0).
   * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
   * Retain the original format table and canonical unsigned-conversion helper. */
  SDKu32 i;
  SDKu32* p;
  char* messages = &lbl_8024C0A8[0];

  debug_printf(lbl_8024C0A8, context);

  for (i = 0; i < 16; ++i) {
    debug_printf(messages + 0x44, i, context->gpr[i],
             context->gpr[i], i + 16, context->gpr[i + 16], context->gpr[i + 16]);
  }

  debug_printf(messages + 0x74, context->lr, context->cr);
  debug_printf(messages + 0xa4, context->srr0, context->srr1);

  debug_printf(messages + 0xd4);
  for (i = 0; i < 4; ++i) {
    debug_printf(messages + 0xe8, i, context->gqr[i], i + 4, context->gqr[i + 4]);
  }

  if (context->state & 1UL) {
    OSContext* currentContext;
    OSContext fpuContext;
    BOOL enabled;

    enabled = fn_801C0D3C();
    {
      OSContext* saved = (OSContext*)__OSCurrentContext;
      currentContext = saved;
    }
    fpuContext.mode = 0;
    fpuContext.state = 0;
    if (&fpuContext == __OSFPUContext)
      __OSFPUContext = 0;
    func_801BF648(&fpuContext);

    debug_printf(messages + 0x10c);
    for (i = 0; i < 32; i += 2) {
      debug_printf(messages + 0x120, i, func_801B3124(context->fpr[i]), i + 1,
               func_801B3124(context->fpr[i + 1]));
    }
    debug_printf(messages + 0x13c);
    for (i = 0; i < 32; i += 2) {
      debug_printf(messages + 0x150, i, func_801B3124(context->psf[i]), i + 1,
               func_801B3124(context->psf[i + 1]));
    }

    fpuContext.mode = 0;
    fpuContext.state = 0;
    if (&fpuContext == __OSFPUContext)
      __OSFPUContext = 0;
    func_801BF648(currentContext);
    fn_801C0D64(enabled);
  }

  debug_printf(messages + 0x170);
  for (i = 0, p = (SDKu32*)context->gpr[1]; p && (SDKu32)p != 0xffffffff && i++ < 16; p = (SDKu32*)*p) {
    debug_printf(messages + 0x198, p, p[0], p[1]);
  }
}
#pragma pop

extern void fn_801BFB98(SDKException exception, OSContext* context);

extern char lbl_8024C25C[];

extern void fn_801C8348(const char* format, ...);

void func_801BFC1C(void)
{
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

    func_801BE060(7, fn_801BFB98);
    __OSFPUContext = 0;
    fn_801C8348(lbl_8024C25C);
}
#pragma pop

typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} __va_list[1];

typedef __va_list va_list;

extern int fn_801F6758(const char *format, va_list args);

void debug_printf(const char *format, ...) {
    /* MKDD OSReport, libs/dolphin/os/OSError.c (CC0-1.0).
     * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
     * Expand the SDK stdarg.h va_start; va_end is a no-op. */
    va_list args;
    (void)format;
    __builtin_va_info(&args);
    fn_801F6758(format, args);
}

void debug_panic(const char* file, int line, const char* msg, ...)
{
    va_list marker;
    SDKu32 i;
    SDKu32* p;

    fn_801C0D3C();
    (void)msg;
    __builtin_va_info(&marker);
    fn_801F6758(msg, marker);
    debug_printf(" in \"%s\" on line %d.\n", file, line);
    debug_printf("\nAddress:      Back Chain    LR Save\n");
    for (i = 0, p = (SDKu32*)func_801BF808();
         p && (SDKu32)p != 0xffffffff && i++ < 16;
         p = (SDKu32*)*p) {
        debug_printf("0x%08x:   0x%08x    0x%08x\n", p, p[0], p[1]);
    }
    func_801BD658();
}

extern SDKu32 lbl_80316D90[20];
typedef unsigned long long SDKu64;

typedef u16 SDKError;

typedef void (*SDKErrorHandler)(SDKError error, OSContext* context, ...);



extern SDKu32 lbl_80337D88;

extern SDKu32 func_801BD618(void);

extern void func_801BD620(SDKu32 value);

extern SDKu32 func_801BD69C(void);

extern void func_801BD6BC(SDKu32 value);

/* MKDD OSSetErrorHandler, libs/dolphin/os/OSError.c (CC0-1.0).
 * Revision 1d2918ca577817ba431baddb78dda24831e0e0bb. */
SDKErrorHandler func_801BFE10(SDKError error, SDKErrorHandler handler)
{
    SDKErrorHandler oldHandler;
    BOOL enabled;

    enabled = fn_801C0D3C();
    oldHandler = (SDKErrorHandler)lbl_80316D90[error];
    lbl_80316D90[error] = (SDKu32)handler;
    if (error == 16) {
        SDKu32 msr;
        SDKu32 fpscr;
        OSThread* thread;

        msr = func_801BD618();
        func_801BD620(msr | 0x2000);
        fpscr = func_801BD69C();
        if (handler) {
            for (thread = ((OSThreadQueue*)0x800000DC)->head; thread; thread = thread->linkActive.next) {
                thread->context.srr1 |= 0x900;
                if ((thread->context.state & 1) == 0) {
                    int i;
                    thread->context.state |= 1;
                    for (i = 0; i < 32; ++i) {
                        *(SDKu64*)&thread->context.fpr[i] = (SDKu64)0xffffffffffffffffLL;
                        *(SDKu64*)&thread->context.psf[i] = (SDKu64)0xffffffffffffffffLL;
                    }
                    thread->context.fpscr = 4;
                }
                thread->context.fpscr |= lbl_80337D88 & 0xf8;
                thread->context.fpscr &= 0x6005f8ff;
            }
            fpscr |= lbl_80337D88 & 0xf8;
            msr |= 0x900;
        } else {
            for (thread = ((OSThreadQueue*)0x800000DC)->head; thread; thread = thread->linkActive.next) {
                thread->context.srr1 &= ~0x900;
                thread->context.fpscr &= ~0xf8;
                thread->context.fpscr &= 0x6005f8ff;
            }
            fpscr &= ~0xf8;
            msr &= ~0x900;
        }
        fpscr &= 0x6005f8ff;
        func_801BD6BC(fpscr);
        func_801BD620(msr);
    }
    fn_801C0D64(enabled);
    return oldHandler;
}

extern OSTime fn_801C3FC0(void);

extern void func_801BF640(OSContext* context);

extern SDKs32 fn_801C2F68(void);

extern SDKs32 fn_801C2FA8(void);

extern void fn_801C3474(void);

extern char lbl_8024C280[732];

extern char lbl_80337D8C[2];

extern volatile SDKu32 __DIRegs[16] : 0xCC006000;

typedef signed short SDKInterrupt;

extern volatile OSTime lbl_803382D0;

extern volatile SDKInterrupt lbl_803382C8;

extern volatile SDKu32 lbl_803382C4;

void fn_801C0028(SDKException exception, OSContext* context, SDKu32 dsisr, SDKu32 dar) {
  OSTime now;
  SDKu32* errors = lbl_80316D90;
  char* strings = lbl_8024C280;

  now = fn_801C3FC0();

  if (!(context->srr1 & 2)) {
    debug_printf(strings + 0x5c, exception);
  } else {
    if (exception == 6 && (context->srr1 & (0x80000000 >> 11)) &&
        errors[16] != 0) {
      SDKu32 fpscr;
      SDKu32 msr;

      exception = 16;

      msr = func_801BD618();
      func_801BD620(msr | 0x2000);

      if (__OSFPUContext) {
        func_801BF640((OSContext*)__OSFPUContext);
      }

      fpscr = func_801BD69C();
      fpscr &= 0x6005f8ff;
      func_801BD6BC(fpscr);

      func_801BD620(msr);

      if (__OSFPUContext == context) {
        fn_801C2F68();
        ((SDKErrorHandler)errors[exception])(exception, context, dsisr, dar);
        context->srr1 &= ~0x2000;
        __OSFPUContext = 0;

        context->fpscr &= 0x6005f8ff;
        fn_801C2FA8();
        fn_801C3474();
      } else {
        context->srr1 &= ~0x2000;
        __OSFPUContext = 0;
      }

      func_801BF730(context);
    }

    if (errors[exception]) {
      fn_801C2F68();
      ((SDKErrorHandler)errors[exception])(exception, context, dsisr, dar);
      fn_801C2FA8();
      fn_801C3474();
      func_801BF730(context);
    }

    if (exception == 8) {
      func_801BF730(context);
    }

    debug_printf(strings + 0x7c, exception);
  }

  debug_printf(lbl_80337D8C);
  func_801BF8F0(context);
  debug_printf(strings + 0x94, dsisr, dar);
  debug_printf(strings + 0xc8, now);

  switch (exception) {
  case 2:
    debug_printf(strings + 0xd8,
             context->srr0, dar);
    break;
  case 3:
    debug_printf(strings + 0x138,
             context->srr0);
    break;
  case 5:
    debug_printf(strings + 0x184,
             context->srr0, dar);
    break;
  case 6:
    debug_printf(strings + 0x1e8,
             context->srr0, dar);
    break;
  case 15:
    debug_printf(lbl_80337D8C);
    debug_printf(strings + 0x248, __DSPRegs[0x00000018], __DSPRegs[0x00000018 + 1]);
    debug_printf(strings + 0x268, __DSPRegs[0x00000010], __DSPRegs[0x00000010 + 1]);
    debug_printf(strings + 0x288, __DIRegs[0x00000005]);
    break;
  }

  debug_printf(strings + 0x2a4, lbl_803382C8,
           lbl_803382C4, lbl_803382D0);

  func_801BD658();
}



void fn_801C04AC(u8* input, u8* output)
{
    int maskOffset;
    int back;
    int written;
    int links;
    int literals;
    int size;
    u32 bitsLeft;
    u32 mask;

    size = ((int*)input)[1];
    links = ((int*)input)[2];
    literals = ((int*)input)[3];
    maskOffset = 16;
    bitsLeft = 0;
    written = 0;
    do {
        if (bitsLeft == 0) {
            mask = *(u32*)(input + maskOffset);
            maskOffset += 4;
            bitsLeft = 32;
        }
        if (mask & 0x80000000) {
            output[written++] = input[literals++];
        } else {
            int token = (input[links] << 8) | input[links + 1];
            int length = token >> 12;
            back = written - (token & 0xfff);
            links += 2;
            if (length == 0) {
                length = input[literals++] + 18;
            } else {
                length += 2;
            }
            while (length > 0) {
                output[written] = output[back - 1];
                written++;
                back++;
                length--;
            }
        }
        mask <<= 1;
        bitsLeft--;
    } while (written < size);
}

extern u16 lbl_80337D90;
extern volatile int __OSTVMode : 0x800000CC;
extern volatile u16 __VIRegs[59] : 0xCC002000;

/* MKDD OSGetFontEncode, libs/dolphin/os/OSFont.c (CC0-1.0).
 * Revision 1d2918ca577817ba431baddb78dda24831e0e0bb.
 * Retain the canonical function name and existing font-encoding cache storage.
 */
u16 fn_801C0620(void)
{
    if (lbl_80337D90 <= 1) {
        return lbl_80337D90;
    }
    switch (__OSTVMode) {
    case 0:
        lbl_80337D90 = (__VIRegs[55] & 2) ? 1 : 0;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    default:
        lbl_80337D90 = 0;
    }
    return lbl_80337D90;
}



typedef struct OSFontHeader {
    u16 fontType;
    u16 firstChar, lastChar, invalChar;
    u16 ascent, descent, width, leading;
    u16 cellWidth, cellHeight;
    SDKu32 sheetSize;
    u16 sheetFormat, sheetColumn, sheetRow;
    u16 sheetWidth, sheetHeight, widthTable;
    SDKu32 sheetImage;
    SDKu32 sheetFullSize;
    u8 colors[4];
} OSFontHeader;

extern OSFontHeader* lbl_803382B0;

extern u8* lbl_803382B8;

extern s32 lbl_803382BC;

extern s32 fn_801C0310(u16 code);

extern inline u16 OSFontEncodeCached(void)
{
    if (lbl_80337D90 <= 1) return lbl_80337D90;
    switch (__OSTVMode) {
    case 0:
        lbl_80337D90 = (__VIRegs[55] & 2) ? 1 : 0;
        break;
    case 1: case 2: case 3: case 4: case 5:
    default:
        lbl_80337D90 = 0;
    }
    return lbl_80337D90;
};

typedef struct OSFontPatch { u16 texels[4]; } OSFontPatch;

extern const OSFontPatch lbl_80339570;

extern void* lbl_803382B4;

extern u16 fn_801C0620(void);

extern void fn_801C0678(void* buffer, SDKs32 length, SDKu32 offset);

extern void fn_801C04AC(u8* input, u8* output);

SDKu32 fn_801C0704(OSFontHeader* fontData, void* temp)
{
    SDKu32 size;
    u8* compressed = temp;

    lbl_803382B4 = 0;
    if (fn_801C0620() == 1) {
        fn_801C0678(temp, 0x4D000, 0x1AFF00);
    } else {
        fn_801C0678(temp, 0x3000, 0x1FCF00);
    }

    if (compressed[0] == 'Y' && compressed[1] == 'a' && compressed[2] == 'y') {
        size = *(SDKu32*)(compressed + 4);
    } else {
        size = 0;
    }

    if (size) {
        fn_801C04AC(temp, (u8*)fontData);
        lbl_803382B0 = fontData;
        lbl_803382B8 = (u8*)fontData + fontData->widthTable;
        lbl_803382BC = fontData->sheetColumn * fontData->sheetRow;

        if (OSFontEncodeCached() == 1) {
            u8* image;
            SDKs32 i;
            OSFontPatch patch = lbl_80339570;
            SDKs32 code = fn_801C0310(0x54);
            SDKs32 tile = code / lbl_803382BC;
            SDKs32 y;
            SDKs32 x;
            SDKs32 row;
            SDKs32 remainder;

            remainder = code - tile * lbl_803382BC;
            row = remainder / lbl_803382B0->sheetColumn;
            x = remainder - row * lbl_803382B0->sheetColumn;
            y = row * lbl_803382B0->cellHeight;
            x *= lbl_803382B0->cellWidth;
            image = (u8*)lbl_803382B0;
            image += lbl_803382B0->sheetImage;
            image += tile * lbl_803382B0->sheetSize / 2;

            for (i = 0; i < 4; ++i) {
                SDKs32 tilePitch = lbl_803382B0->sheetWidth / 8 * 32 / 2;
                u8* address = image + tilePitch * ((y + i + 4) / 8);
                address += (x / 8) * 16;
                address += ((y + i + 4) % 8) * 2;
                address += (x % 8) / 4;
                *(u16*)address = patch.texels[i];
            }
        }
    }
    return size;
}

extern inline BOOL FontTexelSjisLead(u8 c)
{
    return (0x81 <= c && c <= 0x9f) || (0xe0 <= c && c <= 0xfc);
};

void* fn_801C0A38(void* string, void* image, SDKs32 pos, SDKs32 stride, SDKs32* width)
{
    int pitch;
    int dx;
    u16 code;
    int sx;
    u8* dest;
    u8* source;
    int glyph;
    SDKs32 row;
    SDKs32 col;
    SDKs32 x;
    SDKs32 y;
    int shift;

    code = *(u8*)string;
    if (code == 0) {
        return string;
    }
    string = (u8*)string + 1;
    if (OSFontEncodeCached() == 1 && FontTexelSjisLead(code) && *(char*)string) {
        code = (code << 8) | *(u8*)string;
        string = (u8*)string + 1;
    }

    {
        SDKs32 rem;
        u8* color;
        u8* src;

        color = lbl_803382B0->colors;
        glyph = fn_801C0310(code);
        sx = glyph / lbl_803382BC;
        rem = glyph - sx * lbl_803382BC;
        row = rem / lbl_803382B0->sheetColumn;
        col = rem - row * lbl_803382B0->sheetColumn;
        row *= lbl_803382B0->cellHeight;
        col *= lbl_803382B0->cellWidth;
        src = (u8*)lbl_803382B0 + lbl_803382B0->sheetImage;
        src += sx * lbl_803382B0->sheetSize / 2;
        pitch = stride * 4 / 8 * 32;
        for (y = 0; y < lbl_803382B0->cellHeight; y++) {
            SDKs32 sy = row + y;

            for (x = 0; x < lbl_803382B0->cellWidth; x++) {
                int tilePitch = lbl_803382B0->sheetWidth / 8 * 32 / 2;
                source = src + tilePitch * (sy / 8);
                sx = col + x;
                dx = pos + x;
                source += sx / 8 * 16;
                source += sy % 8 * 2;
                source += sx % 8 / 4;
                shift = sx % 4;
                dest = (u8*)image + y / 8 * pitch;
                dest += dx / 8 * 32;
                dest += y % 8 * 4;
                dest += dx % 8 / 2;
                *dest |= color[(*source >> (6 - shift * 2)) & 3] & (dx % 2 ? 0x0f : 0xf0);
            }
        }
        if (width) {
            *width = lbl_803382B8[glyph];
        }
    }
    return string;
}

typedef signed short SDKInterrupt;
typedef void (*SDKInterruptHandler)(SDKInterrupt interrupt, OSContext* context);
extern SDKInterruptHandler* lbl_803382C0;

SDKInterruptHandler fn_801C0D88(SDKInterrupt interrupt, SDKInterruptHandler handler) {
    SDKInterruptHandler oldHandler;

    oldHandler = lbl_803382C0[interrupt];
    lbl_803382C0[interrupt] = handler;
    return oldHandler;
}



extern void* memset_like(void* ptr, int value, SDKu32 count);

extern volatile SDKu32 __PIRegs[12] : 0xCC003000;

extern void fn_801C1558(SDKException exception, OSContext* context);

void fn_801C0DB8(void)
{
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

    lbl_803382C0 = (SDKInterruptHandler*)0x80003040;
    memset_like(lbl_803382C0, 0, 32 * sizeof(SDKInterruptHandler));
    *(SDKu32*)0x800000C4 = 0;
    *(SDKu32*)0x800000C8 = 0;
    __PIRegs[1] = 0xF0;
    fn_801C1104(0xFFFFFFE0);
    func_801BE060(4, fn_801C1558);
}
#pragma pop

extern volatile SDKu32 __AIRegs[8] : 0xCC006C00;

/* MKDD SetInterruptMask (CC0-1.0); SDK interrupt constants expanded. */
SDKu32 fn_801C0E2C(SDKu32 mask, SDKu32 current) {
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

  SDKu32 reg;

  switch (__cntlzw(mask)) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
    reg = 0;
    if (!(current & 0x80000000UL))
      reg |= 0x1;
    if (!(current & 0x40000000UL))
      reg |= 0x2;
    if (!(current & 0x20000000UL))
      reg |= 0x4;
    if (!(current & 0x10000000UL))
      reg |= 0x8;
    if (!(current & 0x08000000UL))
      reg |= 0x10;
    __MEMRegs[0x0000000e] = (u16)reg;
    mask &= ~0xF8000000UL;
    break;
  case 5:
  case 6:
  case 7:
    reg = __DSPRegs[0x00000005];
    reg &= ~0x1F8;
    if (!(current & 0x04000000UL))
      reg |= 0x10;
    if (!(current & 0x02000000UL))
      reg |= 0x40;
    if (!(current & 0x01000000UL))
      reg |= 0x100;
    __DSPRegs[0x00000005] = (u16)reg;
    mask &= ~0x07000000UL;
    break;
  case 8:
    reg = __AIRegs[0];
    reg &= ~0x2C;
    if (!(current & 0x00800000UL))
      reg |= 0x4;
    __AIRegs[0] = reg;
    mask &= ~0x00800000UL;
    break;
  case 9:
  case 10:
  case 11:
    reg = __EXIRegs[0];
    reg &= ~0x2C0F;
    if (!(current & 0x00400000UL))
      reg |= 0x1;
    if (!(current & 0x00200000UL))
      reg |= 0x4;
    if (!(current & 0x00100000UL))
      reg |= 0x400;
    __EXIRegs[0] = reg;
    mask &= ~0x00700000UL;
    break;
  case 12:
  case 13:
  case 14:
    reg = __EXIRegs[5];
    reg &= ~0xC0F;

    if (!(current & 0x00080000UL))
      reg |= 0x1;
    if (!(current & 0x00040000UL))
      reg |= 0x4;
    if (!(current & 0x00020000UL))
      reg |= 0x400;
    __EXIRegs[5] = reg;
    mask &= ~0x000E0000UL;
    break;
  case 15:
  case 16:
    reg = __EXIRegs[10];
    reg &= ~0xF;
    if (!(current & 0x00010000UL))
      reg |= 0x1;
    if (!(current & 0x00008000UL))
      reg |= 0x4;

    __EXIRegs[10] = reg;
    mask &= ~0x00018000UL;
    break;
  case 17:
  case 20:
  case 21:
  case 22:
  case 23:
  case 24:
  case 25:
  case 18:
  case 19:
  case 26:
    reg = 0xF0;

    if (!(current & 0x00004000UL)) {
      reg |= 0x800;
    }
    if (!(current & 0x00000800UL)) {
      reg |= 0x8;
    }
    if (!(current & 0x00000400UL)) {
      reg |= 0x4;
    }
    if (!(current & 0x00000200UL)) {
      reg |= 0x2;
    }
    if (!(current & 0x00000100UL)) {
      reg |= 0x1;
    }
    if (!(current & 0x00000080UL)) {
      reg |= 0x100;
    }
    if (!(current & 0x00000040UL)) {
      reg |= 0x1000;
    }
    if (!(current & 0x00002000UL)) {
      reg |= 0x200;
    }
    if (!(current & 0x00001000UL)) {
      reg |= 0x400;
    }
    if (!(current & 0x00000020UL)) {
      reg |= 0x2000;
    }
    __PIRegs[1] = reg;
    mask &= ~0x00007FE0UL;
    break;
  default:
    break;
  }
  return mask;
}
#pragma pop

extern SDKu32 fn_801C0E2C(SDKu32 mask, SDKu32 current);

SDKu32 fn_801C1104(SDKu32 global) {
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

    BOOL enabled;
    SDKu32 prev;
    SDKu32 local;
    SDKu32 mask;

    enabled = fn_801C0D3C();
    prev = *(SDKu32*)((SDKu32)0xC4 + (0x8000 << 16));
    local = *(SDKu32*)((SDKu32)0xC8 + (0x8000 << 16));
    mask = ~(prev | local) & global;
    global |= prev;
    *(SDKu32*)((SDKu32)0xC4 + (0x8000 << 16)) = global;
    while (mask) {
        mask = fn_801C0E2C(mask, global | local);
    }
    fn_801C0D64(enabled);
    return prev;
}
#pragma pop

extern SDKu32 fn_801C0E2C(SDKu32 mask, SDKu32 current);

SDKu32 fn_801C118C(SDKu32 global) {
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

  /* MKDD __OSUnmaskInterrupts, libs/dolphin/os/OSInterrupt.c (CC0-1.0).
   * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
   * Canonical callee names retained; original mask slots are 0x800000C4/C8. */
  BOOL enabled;
  SDKu32 prev;
  SDKu32 local;
  SDKu32 mask;

  enabled = fn_801C0D3C();
  prev = *(SDKu32*)0x800000C4;
  local = *(SDKu32*)0x800000C8;
  mask = (prev | local) & global;
  global = prev & ~global;
  *(SDKu32*)0x800000C4 = global;
  while (mask) {
    mask = fn_801C0E2C(mask, global | local);
  }
  fn_801C0D64(enabled);
  return prev;
}
#pragma pop

extern void func_801BF730(OSContext* context);

extern SDKu32 lbl_8024D0B0[32];

extern volatile SDKInterrupt lbl_803382C8;

extern volatile OSTime lbl_803382D0;

extern volatile SDKu32 lbl_803382C4;

extern OSTime fn_801C3FC0(void);

extern SDKs32 fn_801C2F68(void);

extern SDKs32 fn_801C2FA8(void);

extern void fn_801C3474(void);

/* Interrupt dispatch reconstructed from the original hardware/status flow. */
void fn_801C1214(SDKException exception, OSContext* context)
{
#pragma push
#pragma peephole off
    SDKu32 cause;
    SDKu32 mask;
    SDKu32 reg;
    SDKu32* priority;
    SDKInterruptHandler handler;
    SDKInterrupt interrupt;
    SDKu32 nonmasked;
    u8 contextFrame[8]; /* Retain the original interrupt-dispatch stack layout. */

    cause = __PIRegs[0];
    cause &= ~0x10000;
    if (cause == 0 || (cause & __PIRegs[1]) == 0)
        func_801BF730(context);

    mask = 0;
    if (cause & 0x80) {
        reg = __MEMRegs[15];
        if (reg & 1) mask |= 0x80000000;
        if (reg & 2) mask |= 0x40000000;
        if (reg & 4) mask |= 0x20000000;
        if (reg & 8) mask |= 0x10000000;
        if (reg & 16) mask |= 0x08000000;
    }
    if (cause & 0x40) {
        reg = __DSPRegs[5];
        if (reg & 8) mask |= 0x04000000;
        if (reg & 32) mask |= 0x02000000;
        if (reg & 128) mask |= 0x01000000;
    }
    if (cause & 0x20) {
        reg = __AIRegs[0];
        if (reg & 8) mask |= 0x00800000;
    }
    if (cause & 0x10) {
        reg = __EXIRegs[0];
        if (reg & 2) mask |= 0x00400000;
        if (reg & 8) mask |= 0x00200000;
        if (reg & 0x800) mask |= 0x00100000;
        reg = __EXIRegs[5];
        if (reg & 2) mask |= 0x00080000;
        if (reg & 8) mask |= 0x00040000;
        if (reg & 0x800) mask |= 0x00020000;
        reg = __EXIRegs[10];
        if (reg & 2) mask |= 0x00010000;
        if (reg & 8) mask |= 0x00008000;
    }
    if (cause & 0x2000) mask |= 0x20;
    if (cause & 0x1000) mask |= 0x40;
    if (cause & 0x400) mask |= 0x1000;
    if (cause & 0x200) mask |= 0x2000;
    if (cause & 0x100) mask |= 0x80;
    if (cause & 8) mask |= 0x800;
    if (cause & 4) mask |= 0x400;
    if (cause & 2) mask |= 0x200;
    if (cause & 0x800) mask |= 0x4000;
    if (cause & 1) mask |= 0x100;

    nonmasked = mask & ~(*(SDKu32*)0x800000C4 | *(SDKu32*)0x800000C8);
    if (nonmasked) {
        for (priority = lbl_8024D0B0; ; ++priority) {
            if (nonmasked & *priority) {
                interrupt = __cntlzw(nonmasked & *priority);
                break;
            }
        }
        if ((handler = lbl_803382C0[interrupt]) != 0) {
            if (interrupt > 4) {
                lbl_803382C8 = interrupt;
                lbl_803382D0 = fn_801C3FC0();
                lbl_803382C4 = context->srr0;
            }
            fn_801C2F68();
            handler(interrupt, context);
            fn_801C2FA8();
            fn_801C3474();
            func_801BF730(context);
        }
    }
    func_801BF730(context);
}
#pragma pop

extern void fn_801C3D24(OSThreadQueue* queue);
extern void fn_801C3E10(OSThreadQueue* queue);

/* MKDD OSSendMessage, libs/dolphin/os/OSMessage.c (CC0-1.0).
 * Donor snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Keep the canonical address-based name and existing queue layout. */
BOOL fn_801C1620(OSMessageQueue* mq, OSMessage msg, s32 flags) {
  BOOL enabled;
  s32 lastIndex;

  enabled = fn_801C0D3C();

  while (mq->msgCount <= mq->usedCount) {
    if (!(flags & 1)) {
      fn_801C0D64(enabled);
      return 0;
    } else {
      fn_801C3D24(&mq->queueSend);
    }
  }

  lastIndex = (mq->firstIndex + mq->usedCount) % mq->msgCount;
  mq->msgArray[lastIndex] = msg;
  mq->usedCount++;

  fn_801C3E10(&mq->queueReceive);

  fn_801C0D64(enabled);
  return 1;
}

/* MKDD OSReceiveMessage, libs/dolphin/os/OSMessage.c (CC0-1.0).
 * Donor snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Canonical helper names and existing queue layout retained. */
BOOL fn_801C16E8(OSMessageQueue* mq, OSMessage* msg, s32 flags) {
  BOOL enabled;

  enabled = fn_801C0D3C();

  while (mq->usedCount == 0) {
    if (!(flags & 1)) {
      fn_801C0D64(enabled);
      return 0;
    } else {
      fn_801C3D24(&mq->queueReceive);
    }
  }

  if (msg != 0) {
    *msg = mq->msgArray[mq->firstIndex];
  }
  mq->firstIndex = (mq->firstIndex + 1) % mq->msgCount;
  mq->usedCount--;

  fn_801C3E10(&mq->queueSend);

  fn_801C0D64(enabled);
  return 1;
}

extern void fn_801C0028(u8 exception, OSContext* context, SDKu32 dsisr, SDKu32 dar);

void fn_801C1800(SDKInterrupt interrupt, OSContext* context)
{
    SDKu32 addr;
    SDKu32 cause;

    cause = __MEMRegs[0xf];
    addr = (((SDKu32)__MEMRegs[0x12] & 0x3ff) << 16) | __MEMRegs[0x11];
    __MEMRegs[0x10] = 0;

    if (lbl_80316D90[15]) {
        ((SDKErrorHandler)lbl_80316D90[15])(15, context, cause, addr);
        return;
    }
    fn_801C0028(15, context, cause, addr);
}

typedef BOOL (*SDKResetFunction)(BOOL final);

typedef struct SDKResetFunctionInfo {
    SDKResetFunction func;
    SDKu32 priority;
    struct SDKResetFunctionInfo* next;
    struct SDKResetFunctionInfo* prev;
} SDKResetFunctionInfo;

extern SDKResetFunctionInfo lbl_8024D130;

extern void OSRegisterResetFunction(SDKResetFunctionInfo* info);

extern void fn_801C1800(SDKInterrupt interrupt, OSContext* context);

extern void fn_801C186C(void);

extern void fn_801C18EC(void);

extern void fn_801C196C(SDKu32 addr);

extern void func_801BEEA0(void* addr, SDKu32 size);

extern SDKu32 fn_801C118C(SDKu32 mask);

void fn_801C1984(void) {
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

    SDKu32 padding[12];
    SDKu32 simulatedSize;
    BOOL enabled;

    simulatedSize = *(SDKu32*)0x800000F0;
    enabled = fn_801C0D3C();
    __MEMRegs[16] = 0;
    __MEMRegs[8] = 0xFF;
    fn_801C1104(0xf0000000);
    fn_801C0D88(0, fn_801C1800);
    fn_801C0D88(1, fn_801C1800);
    fn_801C0D88(2, fn_801C1800);
    fn_801C0D88(3, fn_801C1800);
    fn_801C0D88(4, fn_801C1800);
    OSRegisterResetFunction(&lbl_8024D130);

    if (*(SDKu32*)0x800000F0 < *(SDKu32*)0x80000028 &&
        *(SDKu32*)0x800000F0 == 0x1800000) {
        func_801BEEA0((void*)0x81800000, 0x1800000);
        __MEMRegs[20] = 2;
    }
    if (simulatedSize <= 0x1800000) {
        fn_801C196C((SDKu32)&fn_801C186C);
    } else if (simulatedSize <= 0x3000000) {
        fn_801C196C((SDKu32)&fn_801C18EC);
    }
    fn_801C118C(0x08000000);
    fn_801C0D64(enabled);
}
#pragma pop

typedef struct SDKResetQueue {
    SDKResetFunctionInfo* first;
    SDKResetFunctionInfo* last;
} SDKResetQueue;

extern SDKResetQueue ResetFunctionQueue;

void OSRegisterResetFunction(SDKResetFunctionInfo* info)
{
    SDKResetFunctionInfo* iter;
    SDKResetFunctionInfo* prev;

    iter = ResetFunctionQueue.first;
    while (iter && iter->priority <= info->priority) {
        iter = iter->next;
    }
    if (iter == 0) {
        prev = ResetFunctionQueue.last;
        if (prev == 0) {
            ResetFunctionQueue.first = info;
        } else {
            prev->next = info;
        }
        info->prev = prev;
        info->next = 0;
        ResetFunctionQueue.last = info;
    } else {
        info->next = iter;
        prev = iter->prev;
        iter->prev = info;
        info->prev = prev;
        if (prev == 0) {
            ResetFunctionQueue.first = info;
        } else {
            prev->next = info;
        }
    }
}

extern void func_801BEFB8(void);

extern void fn_801C1B20(s32 resetCode);

typedef struct VIResetRegs { u16 unused; u16 config; } VIResetRegs;

extern volatile VIResetRegs viResetRegs : 0xCC002000;

void fn_801C1B90(s32 resetCode) {
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

    fn_801C0D3C();
    viResetRegs.config = 0;
    func_801BEFB8();
    fn_801C1B20(resetCode * 8);
}
#pragma pop

extern SDKs32 fn_801C2F68(void);

extern SDKs32 fn_801C2FA8(void);

extern void __OSStopAudioSystem(void);

extern BOOL __PADDisableRecalibration(BOOL disable);

extern BOOL fn_801C28D0(void);

extern void* fn_801C24C8(void);

extern BOOL fn_801C2888(BOOL commit);

extern void func_801BF0E0(void);

extern void fn_801C3770(OSThread* thread);

extern void fn_801C47C4(SDKu32 resetCode, BOOL forceMenu);

extern OSThreadQueue __OSResetActiveThreadQueue : 0x800000DC;



typedef struct ResetSramFlags { u8 prefix[19]; u8 flags; } ResetSramFlags;

extern inline BOOL CallResetFunctions_801C1BD8(BOOL final)
{
    SDKResetFunctionInfo* info;
    s32 err = 0;
    for (info = ResetFunctionQueue.first; info != 0 && err == 0; info = info->next) {
        err |= !info->func(final);
    }
    err |= !fn_801C28D0();
    if (err) return 0;
    return 1;
};

extern inline void KillThreads_801C1BD8(void)
{
    OSThread* thread;
    OSThread* next;
    for (thread = __OSResetActiveThreadQueue.head; thread; thread = next) {
        next = thread->linkActive.next;
        switch (thread->state) {
        case 1:
        case 4:
            fn_801C3770(thread);
            break;
        default:
            break;
        }
    }
};

/* MKDD OSResetSystem, libs/dolphin/os/OSReset.c (CC0-1.0).
 * Revision 1d2918ca577817ba431baddb78dda24831e0e0bb.
 * The original predates the donor's bootThisDol restart handling.
 * Inline helpers above preserve the reset callback and thread traversal code.
 */
void fn_801C1BD8(int reset, SDKu32 resetCode, BOOL forceMenu)
{
#pragma push
#pragma peephole off
    BOOL rc;
    BOOL disableRecalibration;
    SDKu32 unk[3];

    fn_801C2F68();
    __OSStopAudioSystem();
    if (reset == 2) {
        disableRecalibration = __PADDisableRecalibration(1);
    }
    while (!CallResetFunctions_801C1BD8(0)) {
        ;
    }
    if (reset == 1 && forceMenu) {
        ResetSramFlags* sram;
        sram = fn_801C24C8();
        sram->flags |= 0x40;
        fn_801C2888(1);
        while (!fn_801C28D0()) {
            ;
        }
    }
    fn_801C0D3C();
    CallResetFunctions_801C1BD8(1);
    func_801BF0E0();
    if (reset == 1) {
        fn_801C0D3C();
        viResetRegs.config = 0;
        func_801BEFB8();
        fn_801C1B20(resetCode * 8);
    } else if (reset == 0) {
        KillThreads_801C1BD8();
        fn_801C2FA8();
        fn_801C47C4(resetCode, forceMenu);
    }
    KillThreads_801C1BD8();
    memset_like((void*)0x80000040, 0, 0x8C);
    memset_like((void*)0x800000D4, 0, 0x14);
    memset_like((void*)0x800000F4, 0, 4);
    memset_like((void*)0x80003000, 0, 0xC0);
    memset_like((void*)0x800030C8, 0, 0xC);
    memset_like((void*)0x800030E2, 0, 1);
    __PADDisableRecalibration(disableRecalibration);
}
#pragma pop

extern volatile u8 resetBootFlag : 0x800030e2;

typedef struct ResetRegisters {
    u8 pad[0x24];
    SDKu32 resetCode;
} ResetRegisters;

extern volatile ResetRegisters resetRegisters : 0xcc003000;

SDKu32 fn_801C1E60(void) {
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

    volatile ResetRegisters *regs;
    SDKu32 result;
    if (resetBootFlag != 0) return 0x80000000;
    regs = &resetRegisters;
    result = regs->resetCode & ~7UL;
    return result / 8;
}
#pragma pop

typedef signed long long SDKs64;

extern SDKs64 fn_801C3FE0(void);

extern SDKs64 lbl_803382F8;

extern void (*lbl_803382E0)(void);

extern BOOL lbl_803382E4;

extern BOOL lbl_803382E8;


extern SDKu32 __OSBusClock : 0x800000F8;

void fn_801C1E90(short interrupt, OSContext* context)
{
    SDKu32 timeout;
    void (*callback)(void);

    lbl_803382F8 = fn_801C3FE0();
    timeout = (100 * ((__OSBusClock / 4) / 125000)) / 8;
    while (fn_801C3FE0() - lbl_803382F8 < timeout &&
           !(__PIRegs[0] & 0x10000)) {
    }
    if (!(__PIRegs[0] & 0x10000)) {
        lbl_803382E4 = 1;
        lbl_803382E8 = 1;
        fn_801C1104(0x200);
        if (lbl_803382E0) {
            callback = lbl_803382E0;
            lbl_803382E0 = 0;
            callback();
        }
    }
    __PIRegs[0] = 2;
}

extern OSTime lbl_803382F0;
extern OSTime lbl_80338288;
extern u8 GameChoice : 0x800030E3;

BOOL fn_801C1F84(void) {
#define OS_TIMER_CLOCK (__OSBusClock / 4)
#define OSMicrosecondsToTicks(val) (((val) * (OS_TIMER_CLOCK / 125000)) / 8)
#define OSMillisecondsToTicks(val) ((val) * (OS_TIMER_CLOCK / 1000))
#define OSSecondsToTicks(val) ((val) * OS_TIMER_CLOCK)
#define OSTicksToSeconds(val) ((val) / OS_TIMER_CLOCK)
    BOOL enabled = fn_801C0D3C();
    BOOL state;
    OSTime now = fn_801C3FE0();
    u32 reg = __PIRegs[0];

    if (!(reg & 0x00010000)) {
        if (!lbl_803382E4) {
            lbl_803382E4 = 1;
            state = lbl_803382F0 ? 1 : 0;
            lbl_803382F8 = now;
        } else {
            state = lbl_803382F0 || (OSMicrosecondsToTicks(100) < now - lbl_803382F8)
                        ? 1
                        : 0;
        }
    } else if (lbl_803382E4) {
        lbl_803382E4 = 0;
        state = lbl_803382E8;
        if (state) {
            lbl_803382F0 = now;
        } else {
            lbl_803382F0 = 0;
        }
    } else if (lbl_803382F0 && (now - lbl_803382F0 < OSMillisecondsToTicks(40))) {
        state = 1;
    } else {
        state = 0;
        lbl_803382F0 = 0;
    }

    lbl_803382E8 = state;

    if (GameChoice & 0x3F) {
        OSTime fire = (GameChoice & 0x3F) * 60;
        fire = lbl_80338288 + OSSecondsToTicks(fire);
        if (fire < now) {
            now -= fire;
            now = OSTicksToSeconds(now) / 2;
            if ((now & 1) == 0) {
                state = 1;
            } else {
                state = 0;
            }
        }
    }

    fn_801C0D64(enabled);
    return state;
}

#undef OS_TIMER_CLOCK
#undef OSMicrosecondsToTicks
#undef OSMillisecondsToTicks
#undef OSSecondsToTicks
#undef OSTicksToSeconds

void fn_801C221C(SDKs32 chan, OSContext* context);

extern void fn_801C221C(SDKs32 chan, OSContext* context);
extern BOOL fn_801C5F20(SDKs32 chan, SDKu32 dev,
                        void (*callback)(SDKs32 chan, OSContext* context));
extern BOOL fn_801C5760(SDKs32 chan, SDKu32 dev, SDKu32 freq);
extern BOOL fn_801C6014(SDKs32 chan);
extern BOOL fn_801C4BF8(SDKs32 chan, void* buf, SDKs32 len, SDKu32 type,
                       void (*callback)(SDKs32 chan, OSContext* context));
extern BOOL fn_801C4FE0(SDKs32 chan);
extern BOOL fn_801C4E54(SDKs32 chan, void* buf, SDKs32 len, SDKu32 mode);
extern BOOL fn_801C588C(SDKs32 chan);

/* MKDD WriteSram, OSRtc.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Source SHA256 c68dfd8487442d03be75eabb87ca558131abc0f1bc9bc57028c15db84dc7c4e3.
 */
BOOL fn_801C227C(void* buffer, SDKu32 offset, SDKu32 size)
{
    BOOL err;
    SDKu32 cmd;

    if (!fn_801C5F20(0, 1, fn_801C221C)) {
        return 0;
    }
    if (!fn_801C5760(0, 1, 3)) {
        fn_801C6014(0);
        return 0;
    }

    offset <<= 6;
    cmd = 0xa0000000 | (0x100 + offset);
    err = 0;
    err |= !fn_801C4BF8(0, &cmd, 4, 1, 0);
    err |= !fn_801C4FE0(0);
    err |= !fn_801C4E54(0, buffer, (SDKs32)size, 1);
    err |= !fn_801C588C(0);
    fn_801C6014(0);

    return !err;
}

typedef struct OSContext OSContext;

extern void func_801BEEA0(void* addr, SDKu32 nBytes);

extern BOOL fn_801C4EF4(SDKs32 chan, void* buf, SDKs32 len, SDKu32 type,
                       void (*callback)(SDKs32 chan, OSContext* context));

typedef struct SramControlBlock {
    u8 sram[64];                 /* 0x00: SRAM contents */
    SDKu32 offset;              /* 0x40: first dirty byte */
    BOOL enabled;               /* 0x44: saved interrupt state */
    BOOL locked;                /* 0x48: lock state */
    BOOL sync;                  /* 0x4c: last write result */
    void (*callback)(void);     /* 0x50 */
    u8 reserved54[4];           /* Retail storage extends through 0x57. */
} SramControlBlock;

#pragma push /* fn_801C2394 context */
/* Isolated MWCC BSS anchor. */
extern SramControlBlock lbl_80316DE0;

static inline BOOL ReadSram(void* buffer)
{
    BOOL err;
    SDKu32 cmd;

    func_801BEEA0(buffer, 64);
    if (!fn_801C5F20(0, 1, 0)) {
        return 0;
    }
    if (!fn_801C5760(0, 1, 3)) {
        fn_801C6014(0);
        return 0;
    }
    cmd = 0x20000100;
    err = 0;
    err |= !fn_801C4BF8(0, &cmd, 4, 1, 0);
    err |= !fn_801C4FE0(0);
    err |= !fn_801C4EF4(0, buffer, 64, 0, 0);
    err |= !fn_801C4FE0(0);
    err |= !fn_801C588C(0);
    fn_801C6014(0);
    return !err;
}

/* TWW __OSInitSram, OSRtc.c (CC0-1.0).
 * Snapshot 7a39a186f800b0d11ec3fb939fbf5d2b99742663652d0ccbfdc697eeaaf194a8.
 */
void fn_801C2394(void)
{
    lbl_80316DE0.locked = lbl_80316DE0.enabled = 0;
    lbl_80316DE0.sync = ReadSram(lbl_80316DE0.sram);
    lbl_80316DE0.offset = 64;
}
#pragma pop

void* fn_801C24C8(void);



/* Inlined SRAM write path used by UnlockSram. */
extern inline BOOL WriteSram_801C2580(void* buffer, SDKu32 offset, SDKu32 size)
{
    BOOL err;
    SDKu32 cmd;
    if (!fn_801C5F20(0, 1, fn_801C221C)) return 0;
    if (!fn_801C5760(0, 1, 3)) {
        fn_801C6014(0);
        return 0;
    }
    offset <<= 6;
    cmd = 0xa0000000 | (0x100 + offset);
    err = 0;
    err |= !fn_801C4BF8(0, &cmd, 4, 1, 0);
    err |= !fn_801C4FE0(0);
    err |= !fn_801C4E54(0, buffer, (SDKs32)size, 1);
    err |= !fn_801C588C(0);
    fn_801C6014(0);
    return !err;
};

BOOL fn_801C2580(BOOL commit, SDKu32 offset)
{
    /* TWW UnlockSram, src/dolphin/os/OSRtc.c (CC0-1.0), snapshot
     * 7a39a186f800b0d11ec3fb939fbf5d2b99742663652d0ccbfdc697eeaaf194a8.
     * Keep the original inlined write and dirty-offset pointer lifetime.
     */
    typedef struct UnlockSramBase {
        u16 checkSum;
        u16 checkSumInv;
        u32 ead0;
        u32 ead1;
        u32 counterBias;
        s8 displayOffsetH;
        u8 ntd;
        u8 language;
        u8 flags;
    } UnlockSramBase;
    SramControlBlock* scb = &lbl_80316DE0;
    u16* p;
    SDKu32* dirtyOffset;
    if (commit) {
        if (offset == 0) {
            UnlockSramBase* sram = (UnlockSramBase*)scb->sram;
            if (2u < (sram->flags & 3)) {
                sram->flags &= ~3;
            }
            sram->checkSum = sram->checkSumInv = 0;
            for (p = (u16*)&sram->counterBias;
                 p < (u16*)(scb->sram + sizeof(UnlockSramBase)); p++) {
                sram->checkSum += *p;
                sram->checkSumInv += ~*p;
            }
        }
        if (offset < *(dirtyOffset = &scb->offset)) *dirtyOffset = offset;
        scb->sync = WriteSram_801C2580(
            scb->sram + *dirtyOffset,
            *dirtyOffset, 64 - *dirtyOffset);
        if (scb->sync) *dirtyOffset = 64;
    }
    scb->locked = 0;
    fn_801C0D64(scb->enabled);
    return scb->sync;
}

extern BOOL fn_801C2580(BOOL commit, SDKu32 offset);

/* MKDD __OSUnlockSram, libs/dolphin/os/OSRtc.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Source SHA256 c68dfd8487442d03be75eabb87ca558131abc0f1bc9bc57028c15db84dc7c4e3.
 */
BOOL fn_801C2888(BOOL commit)
{
    return fn_801C2580(commit, 0);
}

extern BOOL fn_801C2580(BOOL commit, SDKu32 offset);

/* MKDD __OSUnlockSramEx, libs/dolphin/os/OSRtc.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * OSSram is 0x14 bytes; retain the canonical callee symbol and its ABI.
 */
BOOL fn_801C28AC(BOOL commit)
{
    return fn_801C2580(commit, 0x14);
}

extern BOOL fn_801C227C(void* buffer, SDKu32 offset, SDKu32 size);

/* MKDD WriteSramCallback, OSRtc.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Source SHA256 c68dfd8487442d03be75eabb87ca558131abc0f1bc9bc57028c15db84dc7c4e3.
 */
void fn_801C221C(SDKs32 chan, OSContext* context)
{
    lbl_80316DE0.sync = fn_801C227C(lbl_80316DE0.sram + lbl_80316DE0.offset,
                                 lbl_80316DE0.offset, 64 - lbl_80316DE0.offset);
    if (lbl_80316DE0.sync) {
        lbl_80316DE0.offset = 64;
    }
}


/* MKDD __OSLockSram / inlined LockSram(0), OSRtc.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 */
void* fn_801C24C8(void)
{
    SramControlBlock* scb = &lbl_80316DE0;
    BOOL enabled;
    BOOL* locked;

    enabled = fn_801C0D3C();
    locked = &scb->locked;
    if (*locked != 0) {
        fn_801C0D64(enabled);
        scb = 0;
    } else {
        scb->enabled = enabled;
        *locked = 1;
    }
    return scb;
}

/* MKDD __OSSyncSram — libs/dolphin/os/OSRtc.c; CC0-1.0.
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f
 * Source SHA256 c68dfd8487442d03be75eabb87ca558131abc0f1bc9bc57028c15db84dc7c4e3 */
BOOL fn_801C28D0(void)
{
    return lbl_80316DE0.sync;
}

extern void func_801BEEA0(void* addr, SDKu32 nBytes);
extern BOOL fn_801C4EF4(SDKs32 chan, void* buf, SDKs32 len, SDKu32 type,
                       void (*callback)(SDKs32 chan, OSContext* context));

/* MKDD __OSReadROM, libs/dolphin/os/OSRtc.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Source SHA256 c68dfd8487442d03be75eabb87ca558131abc0f1bc9bc57028c15db84dc7c4e3.
 */
BOOL fn_801C28E0(void* buffer, SDKs32 length, SDKs32 offset)
{
    BOOL err;
    SDKu32 cmd;

    func_801BEEA0(buffer, (SDKu32)length);
    if (!fn_801C5F20(0, 1, 0)) {
        return 0;
    }
    if (!fn_801C5760(0, 1, 3)) {
        fn_801C6014(0);
        return 0;
    }

    cmd = (SDKu32)(offset << 6);
    err = 0;
    err |= !fn_801C4BF8(0, &cmd, 4, 1, 0);
    err |= !fn_801C4FE0(0);
    err |= !fn_801C4EF4(0, buffer, length, 0, 0);
    err |= !fn_801C4FE0(0);
    err |= !fn_801C588C(0);
    fn_801C6014(0);
    return !err;
}

SDKu32 fn_801C2A04(void)
{
    /* MKDD OSGetSoundMode, libs/dolphin/os/OSRtc.c (CC0-1.0).
     * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
     * Expand LockSram(0) as in the original inlined implementation.
     */
    SramControlBlock* scb = &lbl_80316DE0;
    BOOL enabled;
    BOOL* locked;
    SDKu32 mode;
    u8 lockFrame[8]; /* Preserve the original inlined-lock stack frame. */

    enabled = fn_801C0D3C();
    locked = &scb->locked;
    if (*locked != 0) {
        fn_801C0D64(enabled);
        scb = 0;
    } else {
        scb->enabled = enabled;
        *locked = 1;
    }
    mode = (scb->sram[0x13] & 4) ? 1 : 0;
    fn_801C2580(0, 0);
    return mode;
}



SDKu32 fn_801C2B28(void)
{
    /* MKDD OSGetProgressiveMode, libs/dolphin/os/OSRtc.c (CC0-1.0).
     * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
     * LockSram(0) is expanded to preserve the original inlined lock.
     */
    SramControlBlock* scb = &lbl_80316DE0;
    BOOL enabled;
    BOOL* locked;
    SDKu32 mode;
    u8 lockFrame[8]; /* Retain the measured original 0x18-byte frame. */

    enabled = fn_801C0D3C();
    locked = &scb->locked;
    if (*locked != 0) {
        fn_801C0D64(enabled);
        scb = 0;
    } else {
        scb->enabled = enabled;
        *locked = 1;
    }
    mode = (scb->sram[0x13] & 0x80) >> 7;
    fn_801C2580(0, 0);
    return mode;
}





void fn_801C2CC0(SDKs32 channel, u16 id)
{
    /* MKDD OSSetWirelessID, OSRtc.c (CC0-1.0), snapshot
     * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
     * Expand LockSram(0x14) and UnlockSram to retain the original inlining.
     */
    SramControlBlock* scb = &lbl_80316DE0;
    BOOL enabled;
    BOOL* locked;
    typedef struct WirelessSram {
        u8 reserved[0x1c];
        u16 wirelessPadID[4];
    } WirelessSram;
    WirelessSram* sram;
    u8 lockFrame[8]; /* Retain original inlined lock frame. */

    enabled = fn_801C0D3C();
    locked = &scb->locked;
    if (*locked != 0) {
        fn_801C0D64(enabled);
        sram = 0;
    } else {
        scb->enabled = enabled;
        *locked = 1;
        sram = (WirelessSram*)(scb->sram + 0x14);
    }
    if (sram->wirelessPadID[channel] != id) {
        sram->wirelessPadID[channel] = id;
        fn_801C2580(1, 0x14);
        return;
    }
    fn_801C2580(0, 0x14);
}

void fn_801C2DF0(OSThread* from, OSThread* to) {
}



OSThread* OSGetCurrentThread() {
  /* MKDD OSGetCurrentThread — libs/dolphin/os/OSThread.c; CC0-1.0.
   * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f
   * Source SHA256 1bc60152c73182bae99aaf58b1a0575a646533f3b1facb3ae6d054cf1e65ab41 */ return __OSCurrentThread; }

extern SDKs32 lbl_80338308;

/* Scheduler-disable count update; returns the previous count. */
SDKs32 fn_801C2F68(void)
{
    BOOL enabled;
    SDKs32 count;

    enabled = fn_801C0D3C();
    count = lbl_80338308++;
    fn_801C0D64(enabled);
    return count;
}

extern SDKs32 lbl_80338308;

/* Scheduler-enable counter update; agrees with MKDD OSEnableScheduler. */
SDKs32 fn_801C2FA8(void)
{
    BOOL enabled;
    SDKs32 count;

    enabled = fn_801C0D3C();
    count = lbl_80338308;
    lbl_80338308 = count - 1;
    fn_801C0D64(enabled);
    return count;
}

extern SDKu32 lbl_80338300;

/* Remove a runnable thread and update the priority bitmap. */
void fn_801C2FE8(OSThread* thread)
{
    OSThread* next;
    OSThreadQueue* queue;
    OSThread* prev;

    next = thread->link.next;
    queue = thread->queue;
    prev = thread->link.prev;
    if (next == 0) {
        queue->tail = prev;
    } else {
        next->link.prev = prev;
    }
    if (prev == 0) {
        queue->head = next;
    } else {
        prev->link.next = next;
    }
    if (queue->head == 0) {
        lbl_80338300 &= ~(1u << (31 - thread->priority));
    }
    thread->queue = 0;
}







extern void func_801BF834(OSContext* context, SDKu32 pc, SDKu32 sp);
extern void fn_801C368C(void* val);
/* Opaque handler table; entry 16 controls floating-point exception setup. */
extern SDKu32 lbl_80316D90[20];
extern SDKu32 lbl_80337D88;
/* Alias the SDK low-memory queue without repeating its later absolute declaration. */
extern OSThreadQueue __OSCreateThreadActiveQueue : 0x800000DC;

/* Thread creation; reconstructed from the original SDK assembly. */
BOOL fn_801C34A4(OSThread* thread, void* (*func)(void*), void* param,
                 void* stack, SDKu32 stackSize, OSPriority priority, u16 attr)
{
    BOOL enabled;
    SDKu32* sp;
    OSThread* prev;
    int i;
    OSContext* context;
    u8 frameSpace[8]; /* Retain the original 0x50-byte stack frame. */

    if (priority < 0 || 31 < priority)
        return 0;
    thread->state = 1;
    thread->attr = attr & 1;
    thread->priority = thread->base = priority;
    thread->suspend = 1;
    thread->val = (void*)-1;
    thread->mutex = 0;
    thread->queueJoin.head = thread->queueJoin.tail = 0;
    thread->queueMutex.head = thread->queueMutex.tail = 0;
    sp = (SDKu32*)((SDKu32)stack & ~7);
    sp -= 2;
    sp[0] = 0;
    sp[1] = 0;
    context = &thread->context;
    func_801BF834(context, (SDKu32)func, (SDKu32)sp);
    thread->context.lr = (SDKu32)fn_801C368C;
    thread->context.gpr[3] = (SDKu32)param;
    thread->stackBase = stack;
    thread->stackEnd = (SDKu32*)((u8*)stack - stackSize);
    *thread->stackEnd = 0xDEADBABE;
    thread->error = 0;
    thread->specific[0] = 0;
    thread->specific[1] = 0;
    enabled = fn_801C0D3C();
    if (lbl_80316D90[16]) {
        thread->context.srr1 |= 0x900;
        thread->context.state |= 1;
        thread->context.fpscr = (lbl_80337D88 & 0xF8) | 4;
        for (i = 0; i < 32; ++i) {
            *(unsigned long long*)&thread->context.fpr[i] = -1;
            *(unsigned long long*)&thread->context.psf[i] = -1;
        }
    }
    prev = __OSCreateThreadActiveQueue.tail;
    if (prev == 0)
        __OSCreateThreadActiveQueue.head = thread;
    else
        prev->linkActive.next = thread;
    thread->linkActive.prev = prev;
    thread->linkActive.next = 0;
    __OSCreateThreadActiveQueue.tail = thread;
    fn_801C0D64(enabled);
    return 1;
}

extern void func_801BF810(OSContext* context);

extern void fn_801C4738(OSThread* thread);

extern OSThread* fn_801C324C(BOOL yield);

extern volatile BOOL lbl_80338304;

extern OSThreadQueue __OSActiveThreadQueue : 0x800000DC;

void fn_801C368C(void* val)
{
    OSThread* thread;
    BOOL enabled;

    enabled = fn_801C0D3C();
    thread = __OSCurrentThread;
    func_801BF810(&thread->context);
    if (thread->attr & 1) {
        OSThread* next;
        OSThread* prev;
        next = thread->linkActive.next;
        prev = thread->linkActive.prev;
        if (next == 0)
            __OSActiveThreadQueue.tail = prev;
        else
            next->linkActive.prev = prev;
        if (prev == 0)
            __OSActiveThreadQueue.head = next;
        else
            prev->linkActive.next = next;
        thread->state = 0;
    } else {
        thread->state = 8;
        thread->val = val;
    }
    fn_801C4738(thread);
    fn_801C3E10(&thread->queueJoin);
    lbl_80338304 = 1;
    if (lbl_80338304)
        fn_801C324C(0);
    fn_801C0D64(enabled);
}

extern OSThread* fn_801C308C(OSThread* thread, OSPriority priority);

/* Cancel a thread, detach it from scheduling, and release joiners/mutexes. */
void fn_801C3770(OSThread* thread)
{
    BOOL enabled;
    OSThread* next;
    OSThread* prev;
    OSThread* owner;
    OSPriority priority;

    enabled = fn_801C0D3C();
    switch (thread->state) {
    case 1:
        if (thread->suspend <= 0)
            fn_801C2FE8(thread);
        break;
    case 2:
        lbl_80338304 = 1;
        break;
    case 4:
        next = thread->link.next;
        prev = thread->link.prev;
        if (next == 0)
            thread->queue->tail = prev;
        else
            next->link.prev = prev;
        if (prev == 0)
            thread->queue->head = next;
        else
            prev->link.next = next;
        thread->queue = 0;
        if (thread->suspend <= 0 && thread->mutex != 0) {
            owner = thread->mutex->thread;
            do {
                if (owner->suspend > 0)
                    break;
                priority = __OSGetEffectivePriority(owner);
                if (owner->priority == priority)
                    break;
                owner = fn_801C308C(owner, priority);
            } while (owner != 0);
        }
        break;
    default:
        fn_801C0D64(enabled);
        return;
    }
    func_801BF810(&thread->context);
    if (thread->attr & 1) {
        next = thread->linkActive.next;
        prev = thread->linkActive.prev;
        if (next == 0)
            __OSActiveThreadQueue.tail = prev;
        else
            next->linkActive.prev = prev;
        if (prev == 0)
            __OSActiveThreadQueue.head = next;
        else
            prev->linkActive.next = next;
        thread->state = 0;
    } else {
        thread->state = 8;
    }
    fn_801C4738(thread);
    fn_801C3E10(&thread->queueJoin);
    if (lbl_80338304)
        fn_801C324C(0);
    fn_801C0D64(enabled);
}

extern OSThreadQueue lbl_80316E38[32];

extern OSPriority __OSGetEffectivePriority(OSThread* thread);

extern OSThread* fn_801C308C(OSThread* thread, OSPriority priority);

extern inline OSPriority ResumeThreadEffectivePriority(OSThread* thread) {
    OSPriority priority;
    OSMutex* mutex;
    OSThread* blocked;
    priority = thread->base;
    for (mutex = thread->queueMutex.head; mutex; mutex = mutex->link.next) {
        blocked = mutex->queue.head;
        if (blocked && blocked->priority < priority)
            priority = blocked->priority;
    }
    return priority; }

SDKs32 fn_801C392C(OSThread* thread)
{
    BOOL enabled;
    SDKs32 suspendCount;

    enabled = fn_801C0D3C();
    suspendCount = thread->suspend--;
    if (thread->suspend < 0) {
        thread->suspend = 0;
    } else if (thread->suspend == 0) {
        switch (thread->state) {
        case 1:
        {
            OSThread* prev;
            thread->priority = ResumeThreadEffectivePriority(thread);
            thread->queue = &lbl_80316E38[thread->priority];
            prev = thread->queue->tail;
            if (prev == 0)
                thread->queue->head = thread;
            else
                prev->link.next = thread;
            thread->link.prev = prev;
            thread->link.next = 0;
            thread->queue->tail = thread;
            *(volatile SDKu32*)&lbl_80338300 |= 1u << (31 - thread->priority);
            lbl_80338304 = 1;
            break;
        }
        case 4:
        {
            OSThread* next;
            OSThread* prev;
            OSThread* iter;
            next = thread->link.next;
            prev = thread->link.prev;
            if (next == 0)
                thread->queue->tail = prev;
            else
                next->link.prev = prev;
            if (prev == 0)
                thread->queue->head = next;
            else
                prev->link.next = next;
            thread->priority = ResumeThreadEffectivePriority(thread);
            for (iter = thread->queue->head;
                 iter != 0 && iter->priority <= thread->priority;
                 iter = iter->link.next) {
            }
            if (iter == 0) {
                prev = thread->queue->tail;
                if (prev == 0)
                    thread->queue->head = thread;
                else
                    prev->link.next = thread;
                thread->link.prev = prev;
                thread->link.next = 0;
                thread->queue->tail = thread;
            } else {
                thread->link.next = iter;
                prev = iter->link.prev;
                iter->link.prev = thread;
                thread->link.prev = prev;
                if (prev == 0)
                    thread->queue->head = thread;
                else
                    prev->link.next = thread;
            }
            if (thread->mutex) {
                thread = thread->mutex->thread;
                do {
                    OSPriority priority;
                    if (0 < thread->suspend)
                        break;
                    priority = __OSGetEffectivePriority(thread);
                    if (thread->priority == priority)
                        break;
                    thread = fn_801C308C(thread, priority);
                } while (thread);
            }
            break;
        }
        }
        if (lbl_80338304)
            fn_801C324C(0);
    }
    fn_801C0D64(enabled);
    return suspendCount;
}



void fn_801C3D24(OSThreadQueue* queue)
{
    BOOL enabled;
    OSThread* thread;
    OSThread* iter;
    OSThread* prev;

    enabled = fn_801C0D3C();
    thread = __OSCurrentThread;
    thread->state = 4;
    thread->queue = queue;
    for (iter = queue->head; iter != 0 && iter->priority <= thread->priority;
         iter = iter->link.next) {
    }
    if (iter == 0) {
        prev = queue->tail;
        if (prev == 0)
            queue->head = thread;
        else
            prev->link.next = thread;
        thread->link.prev = prev;
        thread->link.next = 0;
        queue->tail = thread;
    } else {
        thread->link.next = iter;
        prev = iter->link.prev;
        iter->link.prev = thread;
        thread->link.prev = prev;
        if (prev == 0)
            queue->head = thread;
        else
            prev->link.next = thread;
    }
    lbl_80338304 = 1;
    if (lbl_80338304)
        fn_801C324C(0);
    fn_801C0D64(enabled);
}

extern OSThreadQueue lbl_80316E38[32];

void fn_801C3E10(OSThreadQueue* queue)
{
    BOOL enabled;
    OSThread* thread;
    OSThread* next;
    OSThread* prev;

    enabled = fn_801C0D3C();
    while ((thread = queue->head) != 0) {
        next = thread->link.next;
        if (next == 0)
            queue->tail = 0;
        else
            next->link.prev = 0;
        queue->head = next;
        thread->state = 1;
        if (thread->suspend <= 0) {
            thread->queue = &lbl_80316E38[thread->priority];
            prev = thread->queue->tail;
            if (prev == 0)
                thread->queue->head = thread;
            else
                prev->link.next = thread;
            thread->link.prev = prev;
            thread->link.next = 0;
            thread->queue->tail = thread;
            /* Order the ready bitmap update before the reschedule flag. */
            *(volatile SDKu32*)&lbl_80338300 |= 1u << (31 - thread->priority);
            lbl_80338304 = 1;
        }
    }
    if (lbl_80338304)
        fn_801C324C(0);
    fn_801C0D64(enabled);
}

extern OSTime fn_801C3FC0(void);

OSTime fn_801C3FE0(void)
{
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

    BOOL enabled;
    OSTime* timeAdjustAddr = (OSTime*)0x800030D8;
    OSTime result;

    enabled = fn_801C0D3C();
    result = *timeAdjustAddr + fn_801C3FC0();
    fn_801C0D64(enabled);
    return result;
}
#pragma pop

typedef struct OSCalendarTime {
 SDKs32 sec, min, hour, mday, mon, year, wday, yday, msec, usec;
} OSCalendarTime;

extern SDKs32 lbl_8024D950[12];

extern SDKs32 lbl_8024D980[12];

extern inline BOOL IsLeapYear(SDKs32 year) { return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0); }

extern inline SDKs32 GetLeapDays(SDKs32 year) {
 if (year < 1) return 0;
 return (year + 3) / 4 - (year - 1) / 100 + (year - 1) / 400; }

void fn_801C4044(SDKs32 days, OSCalendarTime* cal) {
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

  SDKs32 year;
  SDKs32 totalDays;
  SDKs32* p_days;
  SDKs32 month;
  cal->wday = (days + 6) % 7;

  for (year = days / 365;
       days < (totalDays = year * 365 + GetLeapDays(year));) {
    year--;
  }

  days -= totalDays;
  cal->year = year;
  cal->yday = days;

  p_days = IsLeapYear(year) ? lbl_8024D980 : lbl_8024D950;
  month = 12;
  while (days < p_days[--month]) {
    ;
  }
  cal->mon = month;
  cal->mday = days - p_days[month] + 1;
}
#pragma pop

extern void fn_801C4044(SDKs32 days, OSCalendarTime* cal);

void fn_801C41E0(OSTime ticks, OSCalendarTime* td)
{
#pragma push
#pragma peephole off
    /* There are 730485 days before 1 January 2000 in the SDK calendar. */
    int days;
    int secs;
    OSTime d;

    d = ticks % (__OSBusClock / 4);
    if (d < 0) {
        d += (__OSBusClock / 4);
    }
    td->usec = (int)((d * 8 / ((__OSBusClock / 4) / 125000)) % 1000);
    td->msec = (int)((d / ((__OSBusClock / 4) / 1000)) % 1000);

    ticks -= d;
    days = (int)(ticks / (__OSBusClock / 4) / 86400 + 730485);
    secs = (int)((ticks / (__OSBusClock / 4)) % 86400);
    if (secs < 0) {
        days -= 1;
        secs += 24 * 60 * 60;
    }
    fn_801C4044(days, td);
    td->hour = secs / 60 / 60;
    td->min = (secs / 60) % 60;
    td->sec = secs % 60;
}
#pragma pop



OSTime fn_801C43E4(const OSCalendarTime* time)
{
#pragma push
#pragma peephole off
    SDKs32 dayOfYear;
    SDKs32 year;
    int mon;
    SDKs32 days;
    SDKs32* yearDays;
    OSTime fraction;
    OSTime seconds;

    year = time->mon / 12;
    mon = (int)(time->mon - year * 12);
    if (mon < 0) {
        mon += 12;
        --year;
    }
    year = time->year + year;
    days = GetLeapDays(year);
    yearDays = IsLeapYear(year) ? lbl_8024D980 : lbl_8024D950;

    fraction = ((OSTime)time->usec * ((__OSBusClock / 4) / 125000)) / 8;

    dayOfYear = days + yearDays[mon] + time->mday - 1;
    seconds = (OSTime)year * 31536000 +
              (OSTime)dayOfYear * 86400 +
              (OSTime)time->hour * 3600 + (OSTime)time->min * 60 + time->sec -
              63113904000LL;
    return fraction + (seconds * (__OSBusClock / 4) +
                       (OSTime)time->msec * ((__OSBusClock / 4) / 1000));
}
#pragma pop


extern void fn_801C46E4(void);

void fn_801C46C4(void)
{
    fn_801C46E4();
}

typedef void (*InitCallback)(void);

extern InitCallback lbl_80257C90[];

void fn_801C46E4(void)
{
/* Preserve the SDK source peephole state; restore it after this function. */
#pragma push
#pragma peephole off

    InitCallback *p = lbl_80257C90;
    while (*p != 0) {
        (*p)();
        ++p;
    }
}
#pragma pop

extern void fn_801C3E10(OSThreadQueue* queue);

void fn_801C4738(OSThread* thread) {
    /* MKDD __OSUnlockAllMutex, libs/dolphin/os/OSMutex.c (CC0-1.0).
     * Donor snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
    OSMutex* mutex;

    while (thread->queueMutex.head) {
        OSMutex* next;
        mutex = thread->queueMutex.head;
        next = mutex->link.next;
        if (next == 0)
            thread->queueMutex.tail = 0;
        else
            next->link.prev = 0;
        thread->queueMutex.head = next;
        mutex->count = 0;
        mutex->thread = 0;
        fn_801C3E10(&mutex->queue);
    }
}

typedef struct DVDCommandBlock DVDCommandBlock;
extern volatile BOOL lbl_80338318;

/* Completion callback registered by fn_801C47C4 with DVD reset preparation. */
void fn_801C47B8(SDKs32 result, DVDCommandBlock* block) {
    lbl_80338318 = 1;
}

struct DVDCommandBlock {
    DVDCommandBlock *next, *prev;
    SDKu32 command;
    SDKs32 state;
    SDKu32 offset, length;
    void *addr;
    SDKu32 currTransferSize, transferredSize;
    struct RebootDiskID *id;
    void (*callback)(SDKs32, DVDCommandBlock*);
    void *userData;
};

typedef struct RebootDiskID { u8 gameName[4], company[2], diskNumber, gameVersion, streaming, rest[23]; } RebootDiskID;

typedef struct RebootHeader {
    char date[16];
    SDKu32 entry, size, rebootSize, reserved;
} RebootHeader;

extern SDKu32 lbl_80338310, lbl_80338314;

extern BOOL fn_801CBAA0(BOOL enable);

extern void fn_801CBAB0(void);

extern void fn_801CC038(void (*callback)(SDKs32, DVDCommandBlock*));

extern BOOL fn_801CBF40(void);

extern RebootDiskID* DVDGetCurrentDiskID(void);

extern void AISetStreamVolLeft(u8 volume);

extern void AISetStreamVolRight(u8 volume);

extern BOOL fn_801CB7D8(DVDCommandBlock* block, void (*callback)(SDKs32, DVDCommandBlock*));

extern SDKs32 DVDGetCommandBlockStatus(const DVDCommandBlock* block);

extern void fn_801D0F80(u32 state);

extern BOOL fn_801CB558(DVDCommandBlock* block, void* addr, SDKs32 length, SDKs32 offset, void (*callback)(SDKs32, DVDCommandBlock*), SDKs32 prio);

extern void func_801BEF84(void* addr, SDKu32 size);

extern void fn_801C47A8(void* entry);

extern void fn_801C47B8(SDKs32 result, DVDCommandBlock* block);

extern SDKu32 RebootBusClock : 0x800000F8;

extern SDKu32 rebootCode : 0x817FFFFC;

extern SDKu32 rebootFlag : 0x817FFFF8;

extern u8 rebooting : 0x800030E2;

extern SDKu32 savedRegionStart : 0x812FDFF0;

extern SDKu32 savedRegionEnd : 0x812FDFEC;

extern void fn_801C1B90(s32 resetCode);

#pragma push /* fn_801C47C4 context */
#pragma peephole off
/* Isolated MWCC BSS anchor. */
extern RebootHeader lbl_80317840;

static inline void rebootCheckDisk(OSTime start)
{
    if (!fn_801CBF40() || fn_801C3FC0() - start > RebootBusClock / 4) {
        fn_801C1B90(rebootCode);
    }
}

static inline BOOL rebootStreaming(void)
{
    if (DVDGetCurrentDiskID()->streaming) {
        return 1;
    }
    return 0;
}

void fn_801C47C4(SDKu32 resetCode, BOOL forceMenu)
{
    OSContext exceptionContext;
    OSTime time;
    DVDCommandBlock streamBlock;
    DVDCommandBlock headerBlock;
    DVDCommandBlock loaderBlock;
    SDKu32 numBytes;
    SDKu32 offset;

    fn_801C0D3C();
    rebootCode = 0;
    rebootFlag = 0;
    rebooting = 1;
    savedRegionStart = (SDKu32)lbl_80338310;
    savedRegionEnd = (SDKu32)lbl_80338314;
    func_801BF810(&exceptionContext);
    func_801BF648(&exceptionContext);
    fn_801C9970();
    fn_801CBAA0(1);
    fn_801CBAB0();
    lbl_80338318 = 0;
    fn_801CC038(fn_801C47B8);
    fn_801C1104(0xFFFFFFE0);
    fn_801C118C(0x400);
    fn_801C0D50();

    time = fn_801C3FC0();
    while (lbl_80338318 != 1) {
        rebootCheckDisk(time);
    }

    if (!lbl_8033825C && rebootStreaming()) {
        AISetStreamVolLeft(0);
        AISetStreamVolRight(0);
        fn_801CB7D8(&streamBlock, 0);
        time = fn_801C3FC0();
        while (DVDGetCommandBlockStatus(&streamBlock)) {
            rebootCheckDisk(time);
        }
        fn_801D0F80(0);
    }

    fn_801CB558(&headerBlock, &lbl_80317840, 32, 0x2440, 0, 0);
    time = fn_801C3FC0();
    while (DVDGetCommandBlockStatus(&headerBlock)) {
        rebootCheckDisk(time);
    }

    offset = lbl_80317840.size + 0x20;
    numBytes = (lbl_80317840.rebootSize + 31U) & ~31U;
    fn_801CB558(&loaderBlock, (void*)(0x81300000), numBytes, offset + 0x2440, 0, 0);
    time = fn_801C3FC0();
    while (DVDGetCommandBlockStatus(&loaderBlock)) {
        rebootCheckDisk(time);
    }

    func_801BEF84((void*)(0x81300000), numBytes);
    fn_801C0D3C();
    func_801BEFB8();
    fn_801C47A8((void*)0x81300000);
}
#pragma pop



/* fn_801C4BF8 is defined below with the shared EXI channel layout. */

extern BOOL fn_801C4BF8(SDKs32 chan, void* buf, SDKs32 len, SDKu32 type,
                       void (*callback)(SDKs32 chan, OSContext* context));
extern BOOL fn_801C4FE0(SDKs32 chan);

/* MKDD EXIImmEx, EXIBios.c (CC0-1.0), revision
 * 1d2918ca577817ba431baddb78dda24831e0e0bb.
 * Keep scheduling disabled through epilogue generation, then restore it.
 */
BOOL fn_801C4E54(SDKs32 chan, void* buf, SDKs32 len, SDKu32 mode)
{
#pragma push
#pragma scheduling off
    SDKs32 xLen;

    while (len)
    {
        xLen = (len < 4) ? len : 4;
        if (!fn_801C4BF8(chan, buf, xLen, mode, 0))
        {
            return 0;
        }
        if (!fn_801C4FE0(chan))
        {
            return 0;
        }
        (u8*)buf += xLen;
        len -= xLen;
    }
    return 1;
}

#pragma pop











BOOL fn_801C56A4(SDKs32 chan);

/* fn_801C5760 is defined below with the shared EXI channel layout. */

BOOL fn_801C588C(SDKs32 chan);

void fn_801C599C(SDKInterrupt interrupt, OSContext* context);

void fn_801C5A64(SDKInterrupt interrupt, OSContext* context);

void fn_801C5C7C(SDKInterrupt interrupt, OSContext* context);

void fn_801C5D4C(void);




/* MKDD EXIBios.c: three channels, 0x40-byte control blocks. */
typedef struct EXIStateControl {
    u8 callbacks[12];
    volatile SDKu32 state;
    u8 remaining[48];
} EXIStateControl;
extern EXIStateControl lbl_80317860[3];

/* MKDD EXIDetach, EXIBios.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Source SHA256 d38393b0b980a3db7eea4efc21e9a4b60a4c53cbcb16c21e898f5b82512792f6.
 * dev is the unsigned word at +0x18 in the existing channel control block.
 */
BOOL fn_801C56A4(SDKs32 chan)
{
#pragma push
#pragma scheduling off
    EXIStateControl* exi = &lbl_80317860[chan];
    BOOL enabled;

    enabled = fn_801C0D3C();
    if (!(exi->state & 8)) {
        fn_801C0D64(enabled);
        return 1;
    }
    if ((exi->state & 16) && *(SDKu32*)(exi->remaining + 8) == 0) {
        fn_801C0D64(enabled);
        return 0;
    }
    exi->state &= ~8;
    fn_801C1104(0x00500000u >> (3 * chan));
    fn_801C0D64(enabled);
    return 1;
}
#pragma pop

typedef void (*EXICallback)(SDKs32 chan, OSContext* context);
extern void fn_801C4B04(SDKs32 chan, EXIStateControl* exi);

/* MKDD EXISetExiCallback, EXIBios.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Source SHA256 d38393b0b980a3db7eea4efc21e9a4b60a4c53cbcb16c21e898f5b82512792f6.
 * The first word of the existing callback storage is the EXI callback.
 */
EXICallback fn_801C5274(SDKs32 chan, EXICallback exiCallback)
{
#pragma push
#pragma scheduling off
    EXIStateControl* exi = &lbl_80317860[chan];
    EXICallback prev;
    BOOL enabled;

    enabled = fn_801C0D3C();
    prev = *(EXICallback*)exi->callbacks;
    *(EXICallback*)exi->callbacks = exiCallback;
    if (chan != 2) {
        fn_801C4B04(chan, exi);
    } else {
        fn_801C4B04(0, &lbl_80317860[0]);
    }
    fn_801C0D64(enabled);
    return prev;
}
#pragma pop

/* EXIGetState — MKDD EXIBios.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
SDKu32 fn_801C60F0(SDKs32 chan)
{
#pragma push
#pragma scheduling off
    EXIStateControl *exi = &lbl_80317860[chan];
    return (SDKu32)exi->state;
}
#pragma pop

extern SDKs32 fn_801C6130(SDKs32 chan, SDKu32 dev, SDKu32* id);

extern BOOL fn_801C52F0(SDKs32 chan);
extern SDKs32 __EXIProbeStartTime[2] : 0x800030C0;

/* MKDD EXIProbeEx with EXIProbe inlined, EXIBios.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * idTime is at +0x20 within the existing 0x40-byte channel control block.
 */
SDKs32 fn_801C54E4(SDKs32 chan)
{
#pragma push
#pragma scheduling off
    EXIStateControl* exi = &lbl_80317860[chan];
    BOOL rc;
    SDKu32 id;

    rc = fn_801C52F0(chan);
    if (rc && *(SDKs32*)(exi->remaining + 16) == 0) {
        rc = fn_801C6130(chan, 0, &id) ? 1 : 0;
    }
    if (rc) {
        return 1;
    } else if (__EXIProbeStartTime[chan] != 0) {
        return 0;
    } else {
        return -1;
    }
}
#pragma pop

/* MKDD UnlockedHandler, EXIBios.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Channel unlock callback; the context argument is unused upstream.
 */
void fn_801C6108(SDKs32 chan, OSContext* context)
{
#pragma push
#pragma scheduling off
    SDKu32 id;

    fn_801C6130(chan, 0, &id);
}
#pragma pop

extern SDKu32 lbl_80338320;

extern SDKu32 EXIClearInterrupts(SDKs32 chan, BOOL exi, BOOL tc, BOOL ext);

extern void fn_801C6108(SDKs32 chan, OSContext* context);

extern void* fn_801F681C(void* dst, const void* src, SDKu32 size);

static inline BOOL EXIGetIDAttachInline(SDKs32 chan) {
    EXIStateControl* exi = &lbl_80317860[chan];
    BOOL enabled;
    enabled = fn_801C0D3C();
    if ((exi->state & 8) || !fn_801C52F0(chan)) {
        fn_801C0D64(enabled);
        return 0;
    }
    EXIClearInterrupts(chan, 1, 0, 0);
    *(EXICallback*)(exi->callbacks + 8) = 0;
    fn_801C118C(0x00100000u >> (3 * chan));
    exi->state |= 8;
    fn_801C0D64(enabled);
    return 1;
};

SDKs32 fn_801C6130(SDKs32 chan, SDKu32 dev, SDKu32* id)
{
#pragma push
#pragma scheduling off
    EXIStateControl* exi = &lbl_80317860[chan];
    BOOL err;
    SDKs32 startTime;
    BOOL enabled;
    SDKu32 cmd;

    if (chan == 0 && dev == 2 && lbl_80338320) {
        *id = lbl_80338320;
        return 1;
    }
    if (chan < 2 && dev == 0) {
        BOOL attached;
        if (!fn_801C52F0(chan)) {
            return 0;
        }
        if (*(SDKs32*)(exi->remaining + 16) == __EXIProbeStartTime[chan]) {
            *id = *(SDKu32*)(exi->remaining + 12);
            return *(SDKs32*)(exi->remaining + 16);
        }
        attached = EXIGetIDAttachInline(chan);
        if (!attached) {
            return 0;
        }
        startTime = __EXIProbeStartTime[chan];
    }
    enabled = fn_801C0D3C();
    err = !fn_801C5F20(chan, dev, (chan < 2 && dev == 0) ? fn_801C6108 : 0);
    if (!err) {
        err = !fn_801C5760(chan, dev, 0);
        if (!err) {
            cmd = 0;
            err |= !fn_801C4BF8(chan, &cmd, 2, 1, 0);
            err |= !fn_801C4FE0(chan);
            err |= !fn_801C4BF8(chan, id, 4, 0, 0);
            err |= !fn_801C4FE0(chan);
            err |= !fn_801C588C(chan);
        }
        {
            EXICallback unlockedCallback;
            BOOL level;
            level = fn_801C0D3C();
            if (!(exi->state & 16)) {
                fn_801C0D64(level);
            } else {
                exi->state &= ~16;
                fn_801C4B04(chan, exi);
                if (0 < *(int*)(exi->remaining + 20)) {
                    unlockedCallback = *(EXICallback*)(exi->remaining + 28);
                    if (0 < --*(int*)(exi->remaining + 20)) {
                        fn_801F681C(exi->remaining + 24, exi->remaining + 32,
                                    8 * *(int*)(exi->remaining + 20));
                    }
                    unlockedCallback(chan, 0);
                }
                fn_801C0D64(level);
            }
        }
    }
    fn_801C0D64(enabled);
    if (chan < 2 && dev == 0) {
        {
            BOOL level;
            level = fn_801C0D3C();
            if (!(exi->state & 8)) {
                fn_801C0D64(level);
            } else if ((exi->state & 16) && *(SDKu32*)(exi->remaining + 8) == 0) {
                fn_801C0D64(level);
            } else {
                exi->state &= ~8;
                fn_801C1104(0x00500000u >> (3 * chan));
                fn_801C0D64(level);
            }
        }
        enabled = fn_801C0D3C();
        err |= __EXIProbeStartTime[chan] != startTime;
        if (!err) {
            *(SDKu32*)(exi->remaining + 12) = *id;
            *(SDKs32*)(exi->remaining + 16) = startTime;
        }
        fn_801C0D64(enabled);
        return err ? 0 : *(SDKs32*)(exi->remaining + 16);
    }
    return err ? 0 : 1;
}





extern SDKu32 func_801BD854(void);

extern SDKu32 lbl_80338334;

extern SDKu32 lbl_80338330;

extern SDKs32 lbl_80338328;

extern SDKu32 lbl_8033832C;

SDKs32 fn_801C6828(SDKu32 baudRate)
{
    if (lbl_80338334 == 0xA5FF005A) {
        return 0;
    }
    if (!(func_801BD854() & 0x10000000)) {
        lbl_80338330 = 0;
        return 2;
    }
    lbl_80338330 = 0xA5FF005A;
    lbl_80338328 = 0;
    lbl_8033832C = 1;
    return 0;
}

SDKs32 fn_801C6898(char* buf, SDKu32 length)
{
    char* p;
    SDKu32 command;
    BOOL enabled;
    SDKs32 available;
    SDKs32 error;
    SDKu32 chunk;

    if (lbl_80338330 != 0xA5FF005A)
        return 2;
    enabled = fn_801C0D3C();
    if (!fn_801C5F20(lbl_80338328, lbl_8033832C, 0)) {
        fn_801C0D64(enabled);
        return 0;
    }
    for (p = buf; p - buf < length; ++p) {
        if (*p == 10)
            *p = 13;
    }
    command = 0xA0010000;
    error = 0;
    while (length) {
        SDKs32 result;
        {
            SDKu32 query;
            if (!fn_801C5760(lbl_80338328, lbl_8033832C, 3)) {
                result = -1;
            } else {
                query = 0x20010000;
                fn_801C4BF8(lbl_80338328, &query, 4, 1, 0);
                fn_801C4FE0(lbl_80338328);
                fn_801C4BF8(lbl_80338328, &query, 1, 0, 0);
                fn_801C4FE0(lbl_80338328);
                fn_801C588C(lbl_80338328);
                result = 16 - (query >> 24);
            }
            available = result;
        }
        if (result < 0) {
            error = 3;
            break;
        }
        if (result < 12 && result < length)
            continue;
        if (!fn_801C5760(lbl_80338328, lbl_8033832C, 3)) {
            error = 3;
            break;
        }
        fn_801C4BF8(lbl_80338328, &command, 4, 1, 0);
        fn_801C4FE0(lbl_80338328);
        while (available && length) {
            if (available < 4 && available < length)
                break;
            chunk = length < 4 ? length : 4;
            fn_801C4BF8(lbl_80338328, buf, chunk, 1, 0);
            buf += chunk;
            length -= chunk;
            available -= chunk;
            fn_801C4FE0(lbl_80338328);
        }
        fn_801C588C(lbl_80338328);
    }
    fn_801C6014(lbl_80338328);
    fn_801C0D64(enabled);
    return error;
}

typedef struct SIControl {
    SDKs32 chan;
    SDKu32 poll;
    SDKu32 inputBytes;
    void* input;
    void (*callback)(SDKs32 chan, SDKu32 error, OSContext* context);
} SIControl;
extern SIControl lbl_8024DB04;

/* MKDD SIBusy, libs/dolphin/si/SIBios.c (CC0-1.0).
 * Donor snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Retain canonical function and data symbol names.
 */
BOOL fn_801C6AB4(void)
{
    return lbl_8024DB04.chan != -1 ? 1 : 0;
}

typedef struct SIChannelPacket {
    SDKs32 chan;
    u8 remaining[28];
} SIChannelPacket;

extern SIChannelPacket lbl_80317920[4];

BOOL fn_801C6AD4(SDKs32 chan)
{
    return lbl_80317920[chan].chan != -1 || lbl_8024DB04.chan == chan;
}

extern void func_801BF810(OSContext* context);
extern void func_801BF648(OSContext* context);

/* MKDD EXIIntrruptHandler, EXIBios.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 */
void fn_801C599C(SDKInterrupt interrupt, OSContext* context)
{
#pragma push
#pragma scheduling off
    SDKs32 chan;
    EXIStateControl* exi;
    EXICallback callback;

    chan = (interrupt - 9) / 3;
    exi = &lbl_80317860[chan];
    /* EXIClearInterrupts(chan, TRUE, FALSE, FALSE), inlined upstream. */
    __EXIRegs[chan * 5] = (__EXIRegs[chan * 5] & 0x7f5) | 2;
    callback = *(EXICallback*)exi->callbacks;
    if (callback) {
        OSContext exceptionContext;
        u8 contextFrame[8]; /* Preserve the original temporary-context stack placement. */

        func_801BF810(&exceptionContext);
        func_801BF648(&exceptionContext);
        callback(chan, context);
        func_801BF810(&exceptionContext);
        func_801BF648(context);
    }
}
#pragma pop

/* MKDD EXTIntrruptHandler, EXIBios.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 */
void fn_801C5C7C(SDKInterrupt interrupt, OSContext* context)
{
#pragma push
#pragma scheduling off
    SDKs32 chan;
    EXIStateControl* exi;
    EXICallback callback;

    chan = (interrupt - 11) / 3;
    fn_801C1104(0x00500000u >> (3 * chan));
    exi = &lbl_80317860[chan];
    callback = *(EXICallback*)(exi->callbacks + 8);
    exi->state &= ~8;
    if (callback) {
        OSContext exceptionContext;

        func_801BF810(&exceptionContext);
        func_801BF648(&exceptionContext);
        *(EXICallback*)(exi->callbacks + 8) = 0;
        callback(chan, context);
        func_801BF810(&exceptionContext);
        func_801BF648(context);
    }
}
#pragma pop

extern void* fn_801F681C(void* dst, const void* src, SDKu32 size);

/* MKDD EXIUnlock, EXIBios.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Use the existing 0x40-byte control block and helper declaration.
 * items is +0x24; the three 8-byte queue entries begin at +0x28. */
BOOL fn_801C6014(SDKs32 chan)
{
#pragma push
#pragma scheduling off
    EXIStateControl* exi = &lbl_80317860[chan];
    BOOL enabled;
    EXICallback unlockedCallback;

    enabled = fn_801C0D3C();
    if (!(exi->state & 16)) {
        fn_801C0D64(enabled);
        return 0;
    }
    exi->state &= ~16;
    fn_801C4B04(chan, exi);

    if (0 < *(int*)(exi->remaining + 20)) {
        unlockedCallback = *(EXICallback*)(exi->remaining + 28);
        if (0 < --*(int*)(exi->remaining + 20)) {
            fn_801F681C(exi->remaining + 24, exi->remaining + 32,
                        8 * *(int*)(exi->remaining + 20));
        }
        unlockedCallback(chan, 0);
    }
    fn_801C0D64(enabled);
    return 1;
}
#pragma pop

extern SDKu32 fn_801C118C(SDKu32 mask);

/* MKDD EXIDma, EXIBios.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * The transfer-complete callback occupies callback storage +4.
 */
BOOL fn_801C4EF4(SDKs32 chan, void* buf, SDKs32 len, SDKu32 type, EXICallback callback)
{
#pragma push
#pragma scheduling off
    EXIStateControl* exi = &lbl_80317860[chan];
    BOOL enabled;

    enabled = fn_801C0D3C();
    if ((exi->state & 3) || !(exi->state & 4)) {
        fn_801C0D64(enabled);
        return 0;
    }

    *(EXICallback*)(exi->callbacks + 4) = callback;
    if (*(EXICallback*)(exi->callbacks + 4)) {
        EXIClearInterrupts(chan, 0, 1, 0);
        fn_801C118C(0x00200000u >> (3 * chan));
    }

    exi->state |= 1;
    __EXIRegs[chan * 5 + 1] = (SDKu32)buf & 0x03ffffe0;
    __EXIRegs[chan * 5 + 2] = (SDKu32)len;
    __EXIRegs[chan * 5 + 3] = 3 | (type << 2);

    fn_801C0D64(enabled);
    return 1;
}
#pragma pop

/* MKDD EXIDeselect, libs/dolphin/exi/EXIBios.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Reuse the unit's existing channel control blocks and canonical helper names.
 */
BOOL fn_801C588C(SDKs32 chan)
{
#pragma push
#pragma scheduling off
    EXIStateControl* exi = &lbl_80317860[chan];
    SDKu32 cpr;
    BOOL enabled;

    enabled = fn_801C0D3C();
    if (!(exi->state & 4)) {
        fn_801C0D64(enabled);
        return 0;
    }
    exi->state &= ~4;
    cpr = __EXIRegs[chan * 5];
    __EXIRegs[chan * 5] = cpr & 0x405;

    if (exi->state & 8) {
        switch (chan) {
        case 0:
            fn_801C118C(0x00100000);
            break;
        case 1:
            fn_801C118C(0x00020000);
            break;
        }
    }

    fn_801C0D64(enabled);
    if (chan != 2 && (cpr & 0x80)) {
        return fn_801C52F0(chan) ? 1 : 0;
    }
    return 1;
}
#pragma pop

/* MKDD EXISelect, libs/dolphin/exi/EXIBios.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * dev is the unsigned word at +0x18 in the existing 0x40-byte control block.
 */
BOOL fn_801C5760(SDKs32 chan, SDKu32 dev, SDKu32 freq)
{
#pragma push
#pragma scheduling off
    EXIStateControl* exi = &lbl_80317860[chan];
    SDKu32 cpr;
    BOOL enabled;

    enabled = fn_801C0D3C();
    if ((exi->state & 4) ||
        chan != 2 && (dev == 0 && !(exi->state & 8) && !fn_801C52F0(chan) ||
                      !(exi->state & 16) || (*(SDKu32*)(exi->remaining + 8) != dev))) {
        fn_801C0D64(enabled);
        return 0;
    }

    exi->state |= 4;
    cpr = __EXIRegs[chan * 5];
    cpr &= 0x405;
    cpr |= ((1 << dev) << 7) | (freq << 4);
    __EXIRegs[chan * 5] = cpr;

    if (exi->state & 8) {
        switch (chan) {
        case 0:
            fn_801C1104(0x00100000);
            break;
        case 1:
            fn_801C1104(0x00020000);
            break;
        }
    }

    fn_801C0D64(enabled);
    return 1;
}
#pragma pop

void* fn_801C2524(void)
{
    SramControlBlock* scb = &lbl_80316DE0;
    BOOL enabled;
    BOOL* locked;
    enabled = fn_801C0D3C();
    locked = &scb->locked;
    if (*locked != 0) {
        fn_801C0D64(enabled);
        return 0;
    }
    scb->enabled = enabled;
    *locked = 1;
    return scb->sram + 0x14;
}


extern SDKInterruptHandler fn_801C0DA4(SDKInterrupt);
extern SDKu32 fn_801C118C(SDKu32);
void fn_801C4B04(SDKs32 chan, EXIStateControl* exi)
{
#pragma push
#pragma scheduling off
    EXIStateControl* exi2;

    exi2 = &lbl_80317860[2];
    switch (chan) {
    case 0:
        if ((*(EXICallback*)exi->callbacks == 0 &&
             *(EXICallback*)exi2->callbacks == 0) || (exi->state & 16)) {
            fn_801C1104(0x00410000);
        } else {
            fn_801C118C(0x00410000);
        }
        break;
    case 1:
        if (*(EXICallback*)exi->callbacks == 0 || (exi->state & 16)) {
            fn_801C1104(0x00080000);
        } else {
            fn_801C118C(0x00080000);
        }
        break;
    case 2:
        if (fn_801C0DA4(25) == 0 || (exi->state & 16)) {
            fn_801C1104(0x40);
        } else {
            fn_801C118C(0x40);
        }
        break;
    }
}

#pragma pop


/* MKDD EXIImm, EXIBios.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
BOOL fn_801C4BF8(SDKs32 chan, void* buf, SDKs32 len, SDKu32 type, EXICallback callback)
{
#pragma push
#pragma scheduling off
    EXIStateControl* exi = &lbl_80317860[chan];
    BOOL enabled;

    enabled = fn_801C0D3C();
    if ((exi->state & 3) || !(exi->state & 4)) {
        fn_801C0D64(enabled);
        return 0;
    }
    *(EXICallback*)(exi->callbacks + 4) = callback;
    if (*(EXICallback*)(exi->callbacks + 4)) {
        EXIClearInterrupts(chan, 0, 1, 0);
        fn_801C118C(0x00200000u >> (3 * chan));
    }
    exi->state |= 2;
    if (type != 0) {
        SDKu32 data;
        int i;
        data = 0;
        for (i = 0; i < len; i++) {
            data |= ((u8*)buf)[i] << ((3 - i) * 8);
        }
        __EXIRegs[chan * 5 + 4] = data;
    }
    *(u8**)(exi->remaining + 4) = buf;
    *(int*)exi->remaining = (type != 1) ? len : 0;
    __EXIRegs[chan * 5 + 3] = 1 | (type << 2) | ((len - 1) << 4);
    fn_801C0D64(enabled);
    return 1;
}
#pragma pop


extern SDKu32 EXIClearInterrupts(SDKs32 chan, BOOL exi, BOOL tc, BOOL ext);

extern inline BOOL EXIAttach_probe(SDKs32 chan)
{
    EXIStateControl* exi = &lbl_80317860[chan];
    BOOL rc;
    SDKu32 id;
    rc = fn_801C52F0(chan);
    if (rc && *(SDKs32*)(exi->remaining + 16) == 0) {
        rc = fn_801C6130(chan, 0, &id) ? 1 : 0;
    }
    return rc; }
extern inline BOOL EXIAttach_attach(SDKs32 chan, EXICallback extCallback)
{
    EXIStateControl* exi = &lbl_80317860[chan];
    BOOL enabled;
    enabled = fn_801C0D3C();
    if ((exi->state & 8) || fn_801C52F0(chan) == 0) {
        fn_801C0D64(enabled);
        return 0;
    }
    EXIClearInterrupts(chan, 1, 0, 0);
    *(EXICallback*)(exi->callbacks + 8) = extCallback;
    fn_801C118C(0x00100000u >> (3 * chan));
    exi->state |= 8;
    fn_801C0D64(enabled);
    return 1; }
BOOL fn_801C5598(SDKs32 chan, EXICallback extCallback)
{
#pragma push
#pragma scheduling off
    EXIStateControl* exi = &lbl_80317860[chan];
    BOOL enabled;
    BOOL rc;
    EXIAttach_probe(chan);
    enabled = fn_801C0D3C();
    if (*(SDKs32*)(exi->remaining + 16) == 0) {
        fn_801C0D64(enabled);
        return 0;
    }
    rc = EXIAttach_attach(chan, extCallback);
    fn_801C0D64(enabled);
    return rc;
}
#pragma pop


/* MKDD TCIntrruptHandler, EXIBios.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Retain the inlined CompleteTransfer helper using the existing channel layout.
 */
extern u16 fn_801C0620(void);

extern u16 lbl_8024C5A0[];

extern u16 lbl_8024C720[];

extern inline BOOL FontIsSjisTrail(u8 c)
{
    return (0x40 <= c && c <= 0xFC) && c != 0x7F;
};

/* Map a character code to the active SDK font glyph index. */
s32 fn_801C0310(u16 code)
{
    if (fn_801C0620() == 1) {
        if (0x20 <= code && code <= 0xDF) {
            return lbl_8024C5A0[code - 0x20];
        }
        if (0x889E < code && code <= 0x9872) {
            s32 lead = ((code >> 8) - 0x88) * 188;
            s32 trail = code & 0xFF;
            s32 column;
            if (!(FontIsSjisTrail(trail))) {
                return 0;
            }
            column = trail - 0x40;
            if (column >= 0x40) {
                --column;
            }
            return lead + column + 0x2BE;
        }
        if (0x8140 <= code && code < 0x879E) {
            s32 lead = ((code >> 8) - 0x81) * 188;
            s32 trail = code & 0xFF;
            s32 column;
            if (!(FontIsSjisTrail(trail))) {
                return 0;
            }
            column = trail - 0x40;
            if (column >= 0x40) {
                --column;
            }
            return lbl_8024C720[lead + column];
        }
    } else if (0x20 < code && code <= 0xFF) {
        return code - 0x20;
    }
    return 0;
}

extern BOOL fn_801C28E0(void* buffer, SDKs32 length, SDKu32 offset);

/* Read ROM in chunks, retrying each chunk until the EXI operation succeeds. */
void fn_801C0678(void* buffer, SDKs32 length, SDKu32 offset)
{
    SDKs32 chunk;

    while (length > 0) {
        chunk = length <= 256 ? length : 256;
        length -= chunk;
        while (!fn_801C28E0(buffer, chunk, offset)) {
        }
        offset += chunk;
        buffer = (u8*)buffer + chunk;
    }
}

typedef signed short __OSInterrupt;

typedef void (*__OSInterruptHandler)(__OSInterrupt interrupt, OSContext* context);

extern __OSInterruptHandler* lbl_803382C0;

/* __OSGetInterruptHandler — MKDD libs/dolphin/os/OSInterrupt.c. */
__OSInterruptHandler fn_801C0DA4(__OSInterrupt interrupt) {
    return lbl_803382C0[interrupt];
}

/* MKDD OSSetSoundMode, OSRtc.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Expand LockSram(0), retaining its measured stack frame and helper ABI.
 */
void fn_801C2A84(SDKu32 mode)
{
    SramControlBlock* scb = &lbl_80316DE0;
    BOOL enabled;
    BOOL* locked;
    u8 lockFrame[8]; /* Preserve the inlined lock stack frame. */

    mode <<= 2;
    mode &= 4;
    enabled = fn_801C0D3C();
    locked = &scb->locked;
    if (*locked != 0) {
        fn_801C0D64(enabled);
        scb = 0;
    } else {
        scb->enabled = enabled;
        *locked = 1;
    }
    if (mode == (scb->sram[0x13] & 4)) {
        fn_801C2580(0, 0);
        return;
    }
    scb->sram[0x13] &= ~4;
    scb->sram[0x13] |= mode;
    fn_801C2580(1, 0);
}

void fn_801C2B98(SDKu32 mode)
{
    SramControlBlock* scb = &lbl_80316DE0;
    BOOL enabled;
    BOOL* locked;
    u8 lockFrame[8]; /* Retain the original inlined-lock stack frame. */

    mode <<= 7;
    mode &= 0x80;
    enabled = fn_801C0D3C();
    locked = &scb->locked;
    if (*locked != 0) {
        fn_801C0D64(enabled);
        scb = 0;
    } else {
        scb->enabled = enabled;
        *locked = 1;
    }
    if (mode == (scb->sram[0x13] & 0x80)) {
        fn_801C2580(0, 0);
        return;
    }
    scb->sram[0x13] &= ~0x80;
    scb->sram[0x13] |= mode;
    fn_801C2580(1, 0);
}

u16 fn_801C2C3C(SDKs32 channel)
{
    /* MKDD OSGetWirelessID, OSRtc.c (CC0-1.0), snapshot
     * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
     * Expand LockSram(0x14) and UnlockSram(FALSE, 0x14).
     */
    typedef struct WirelessSramEx {
        u8 reserved[0x1c];
        u16 wirelessPadID[4];
    } WirelessSramEx;
    SramControlBlock* scb = &lbl_80316DE0;
    WirelessSramEx* sram;
    BOOL enabled;
    BOOL* locked;
    u16 id;
    u8 lockFrame[8]; /* Preserve the original inlined-lock stack frame. */

    enabled = fn_801C0D3C();
    locked = &scb->locked;
    if (*locked != 0) {
        fn_801C0D64(enabled);
        sram = 0;
    } else {
        scb->enabled = enabled;
        *locked = 1;
        sram = (WirelessSramEx*)(scb->sram + 0x14);
    }
    id = sram->wirelessPadID[channel];
    fn_801C2580(0, 0x14);
    return id;
}

extern void fn_801C2FE8(OSThread* thread);



OSThread* fn_801C308C(OSThread* thread, OSPriority priority)
{
    /* MKDD SetEffectivePriority — libs/dolphin/os/OSThread.c; CC0-1.0.
     * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f
     * Preserve queue membership and propagate priority inheritance to a mutex owner. */
    switch (thread->state) {
    case 1:
        fn_801C2FE8(thread);
        thread->priority = priority;
        thread->queue = &lbl_80316E38[thread->priority];
        {
            OSThread* prev;
            prev = thread->queue->tail;
            if (prev == 0)
                thread->queue->head = thread;
            else
                prev->link.next = thread;
            thread->link.prev = prev;
            thread->link.next = 0;
            thread->queue->tail = thread;
        }
        /* SDK RunQueueBits is volatile; retain its store before RunQueueHint. */
        *(volatile SDKu32*)&lbl_80338300 |= 1u << (31 - thread->priority);
        lbl_80338304 = 1;
        break;
    case 4:
        {
            OSThread *next, *prev;
            next = thread->link.next;
            prev = thread->link.prev;
            if (next == 0)
                thread->queue->tail = prev;
            else
                next->link.prev = prev;
            if (prev == 0)
                thread->queue->head = next;
            else
                prev->link.next = next;
        }
        thread->priority = priority;
        {
            OSThread *prev, *next;
            for (next = thread->queue->head;
                 next && next->priority <= thread->priority;
                 next = next->link.next)
                ;
            if (next == 0) {
                OSThread* prev;
                prev = thread->queue->tail;
                if (prev == 0)
                    thread->queue->head = thread;
                else
                    prev->link.next = thread;
                thread->link.prev = prev;
                thread->link.next = 0;
                thread->queue->tail = thread;
            } else {
                thread->link.next = next;
                prev = next->link.prev;
                next->link.prev = thread;
                thread->link.prev = prev;
                if (prev == 0)
                    thread->queue->head = thread;
                else
                    prev->link.next = thread;
            }
        }
        if (thread->mutex)
            return thread->mutex->thread;
        break;
    case 2:
        lbl_80338304 = 1;
        thread->priority = priority;
        break;
    }
    return 0;
}

extern OSContext* OSGetCurrentContext(void);
extern SDKu32 func_801BF6B0(OSContext* context);



extern BOOL fn_801C0D50(void);
extern void (*lbl_80337D98)(OSThread* from, OSThread* to);



/* SDK SelectThread, adapted from MKDD OSThread.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
OSThread* fn_801C324C(BOOL yield)
{
    struct SchedulerStorage {
        OSThreadQueue queues[32];
        u8 reserved[0x630];
        OSContext idle;
    };
    struct SchedulerStorage* runQueue = (struct SchedulerStorage*)lbl_80316E38;
    OSContext* currentContext;
    OSThread* currentThread;
    OSContext* threadContext;
    OSThread* nextThread;
    OSPriority priority;
    OSThreadQueue* queue;

    if (0 < lbl_80338308)
        return 0;
    currentContext = OSGetCurrentContext();
    currentThread = __OSCurrentThread;
    threadContext = &currentThread->context;
    if (currentContext != threadContext)
        return 0;
    if (currentThread) {
        if (currentThread->state == 2) {
            if (!yield) {
                priority = __cntlzw(*(volatile SDKu32*)&lbl_80338300);
                if (currentThread->priority <= priority)
                    return 0;
            }
            currentThread->state = 1;
            currentThread->queue = &runQueue->queues[currentThread->priority];
            {
                OSThread* prev = currentThread->queue->tail;
                if (prev == 0)
                    currentThread->queue->head = currentThread;
                else
                    prev->link.next = currentThread;
                currentThread->link.prev = prev;
                currentThread->link.next = 0;
                currentThread->queue->tail = currentThread;
            }
            *(volatile SDKu32*)&lbl_80338300 |= 1u << (31 - currentThread->priority);
            lbl_80338304 = 1;
        }
        if (!(currentThread->context.state & 2) && func_801BF6B0(threadContext))
            return 0;
    }
    if (*(volatile SDKu32*)&lbl_80338300 == 0) {
        lbl_80337D98(__OSCurrentThread, 0);
        __OSCurrentThread = 0;
        func_801BF648(&runQueue->idle);
        do {
            fn_801C0D50();
            while (*(volatile SDKu32*)&lbl_80338300 == 0)
                ;
            fn_801C0D3C();
        } while (*(volatile SDKu32*)&lbl_80338300 == 0);
        func_801BF810(&runQueue->idle);
    }
    lbl_80338304 = 0;
    priority = __cntlzw(*(volatile SDKu32*)&lbl_80338300);
    queue = &runQueue->queues[priority];
    {
        OSThread* next;
        nextThread = queue->head;
        next = nextThread->link.next;
        if (next == 0)
            queue->tail = 0;
        else
            next->link.prev = 0;
        queue->head = next;
    }
    if (queue->head == 0)
        *(volatile SDKu32*)&lbl_80338300 &= ~(1u << (31 - priority));
    nextThread->queue = 0;
    nextThread->state = 2;
    lbl_80337D98(__OSCurrentThread, nextThread);
    __OSCurrentThread = nextThread;
    func_801BF648(&nextThread->context);
    func_801BF730(&nextThread->context);
    return nextThread;
}







/* MKDD OSSuspendThread, libs/dolphin/os/OSThread.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Queue macros, UpdatePriority and __OSReschedule expanded in place.
 */
SDKs32 fn_801C3BB4(OSThread* thread)
{
    BOOL enabled;
    SDKs32 suspendCount;

    enabled = fn_801C0D3C();
    suspendCount = thread->suspend++;
    if (suspendCount == 0) {
        switch (thread->state) {
        case 2:
            lbl_80338304 = 1;
            thread->state = 1;
            break;
        case 1:
            fn_801C2FE8(thread);
            break;
        case 4:
            {
                OSThread* next;
                OSThread* prev;
                next = thread->link.next;
                prev = thread->link.prev;
                if (next == 0)
                    thread->queue->tail = prev;
                else
                    next->link.prev = prev;
                if (prev == 0)
                    thread->queue->head = next;
                else
                    prev->link.next = next;
            }
            thread->priority = 32;
            {
                OSThread* prev;
                prev = thread->queue->tail;
                if (prev == 0)
                    thread->queue->head = thread;
                else
                    prev->link.next = thread;
                thread->link.prev = prev;
                thread->link.next = 0;
                thread->queue->tail = thread;
            }
            if (thread->mutex) {
                OSPriority priority;
                thread = thread->mutex->thread;
                do {
                    if (0 < thread->suspend)
                        break;
                    priority = __OSGetEffectivePriority(thread);
                    if (thread->priority == priority)
                        break;
                    thread = fn_801C308C(thread, priority);
                } while (thread);
            }
            break;
        }
        if (lbl_80338304)
            fn_801C324C(0);
    }
    fn_801C0D64(enabled);
    return suspendCount;
}

extern BOOL fn_801C5598(SDKs32 chan, EXICallback callback);

/* MKDD ProbeBarnacle, libs/dolphin/exi/EXIUart.c (CC0-1.0).
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Preserve canonical helper names and the existing SDK word types.
 */
BOOL fn_801C64E0(SDKs32 chan, SDKu32 dev, SDKu32 *revision)
{
    BOOL err;
    SDKu32 cmd;

    if (chan != 2 && dev == 0 && !fn_801C5598(chan, 0))
    {
        return 0;
    }

    err = !fn_801C5F20(chan, dev, 0);
    if (!err)
    {
        err = !fn_801C5760(chan, dev, 0);
        if (!err)
        {
            cmd = 0x20011300;
            err = 0;
            err |= !fn_801C4BF8(chan, &cmd, 4, 1, 0);
            err |= !fn_801C4FE0(chan);
            err |= !fn_801C4BF8(chan, revision, 4, 0, 0);
            err |= !fn_801C4FE0(chan);
            err |= !fn_801C588C(chan);
        }
        fn_801C6014(chan);
    }

    if (chan != 2 && dev == 0)
    {
        fn_801C56A4(chan);
    }

    if (err)
    {
        return 0;
    }

    return (*revision != 0xFFFFFFFF) ? 1 : 0;
}

extern BOOL fn_801C64E0(SDKs32 chan, SDKu32 dev, SDKu32* revision);





/* MKDD __OSEnableBarnacle, EXIUart.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Known EXI IDs bypass the Barnacle probe; successful probes enable UART. */
void fn_801C666C(SDKs32 chan, SDKu32 dev)
{
    SDKu32 id;

    if (fn_801C6130(chan, dev, &id)) {
        switch (id) {
        case 0xffffffff:
        case 0x00000004:
        case 0x00000008:
        case 0x00000010:
        case 0x00000020:
        case 0x01010000:
        case 0x01020000:
        case 0x02020000:
        case 0x03010000:
        case 0x04220000:
        case 0x04020100:
        case 0x04020200:
        case 0x04020300:
        case 0x04040404:
        case 0x04060000:
        case 0x04120000:
        case 0x04130000:
        case 0x80000004:
        case 0x80000008:
        case 0x80000010:
        case 0x80000020:
            break;
        default:
            if (fn_801C64E0(chan, dev, &id)) {
                lbl_80338328 = chan;
                lbl_8033832C = dev;
                lbl_80338330 = lbl_80338334 = 0xa5ff005a;
            }
            break;
        }
    }
}



extern OSTime fn_801B3170(OSTime numerator, OSTime denominator);

/* MKDD InsertAlarm, libs/dolphin/os/OSAlarm.c (CC0-1.0).
 * Revision 1d2918ca577817ba431baddb78dda24831e0e0bb.
 * Use the canonical signed-division veneer and retain period across its call.
 */
void func_801BE274(OSAlarm* alarm, OSTime fire, OSAlarmHandler handler)
{
    OSAlarm* next;
    OSAlarm* prev;

    if (0 < alarm->period) {
        OSTime time = fn_801C3FE0();

        fire = alarm->start;
        if (alarm->start < time) {
            OSTime period = alarm->period;
            fire += period * (fn_801B3170(time - alarm->start, period) + 1);
        }
    }

    alarm->handler = handler;
    alarm->fire = fire;

    for (next = lbl_80338290.head; next; next = next->next) {
        if (next->fire <= fire) {
            continue;
        }

        alarm->prev = next->prev;
        next->prev = alarm;
        alarm->next = next;
        prev = alarm->prev;
        if (prev) {
            prev->next = alarm;
        } else {
            OSTime delta;
            lbl_80338290.head = alarm;
            delta = alarm->fire - fn_801C3FE0();
            if (delta < 0) {
                func_801BD648(0);
            } else if (delta < 0x80000000LL) {
                func_801BD648((SDKu32)delta);
            } else {
                func_801BD648(0x7fffffff);
            }
        }
        return;
    }
    alarm->next = 0;
    prev = lbl_80338290.tail;
    lbl_80338290.tail = alarm;
    alarm->prev = prev;
    if (prev) {
        prev->next = alarm;
    } else {
        OSTime delta;
        lbl_80338290.head = lbl_80338290.tail = alarm;
        delta = alarm->fire - fn_801C3FE0();
        if (delta < 0) {
            func_801BD648(0);
        } else if (delta < 0x80000000LL) {
            func_801BD648((SDKu32)delta);
        } else {
            func_801BD648(0x7fffffff);
        }
    }
}


extern void func_801BE274(OSAlarm* alarm, OSTime fire, OSAlarmHandler handler);

/* MKDD OSSetAlarm — libs/dolphin/os/OSAlarm.c; CC0-1.0.
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Source SHA256 f246ae21f085887d357ad08451121d5f467d9683c5bb0756b2abbbe343101ed5.
 */
void func_801BE4C4(OSAlarm *alarm, OSTime tick, OSAlarmHandler handler)
{
    BOOL enabled;
    enabled = fn_801C0D3C();
    alarm->period = 0;
    func_801BE274(alarm, fn_801C3FE0() + tick, handler);
    fn_801C0D64(enabled);
}









/* Dispatch an expired alarm with a temporary context and scheduler protection. */
void func_801BE648(SDKException exception, OSContext* context)
{
    OSAlarm* alarm;
    OSAlarmHandler handler;
    OSTime time;
    OSContext exceptionContext;
    u8 contextFrame[8]; /* Preserve the original temporary-context stack placement. */
    OSAlarm* next;
    OSTime delta;

    time = fn_801C3FE0();
    alarm = lbl_80338290.head;
    if (alarm == 0) {
        func_801BF730(context);
    }
    if (time < alarm->fire) {
        delta = alarm->fire - fn_801C3FE0();
        if (delta < 0) {
            func_801BD648(0);
        } else if (delta < 0x80000000LL) {
            func_801BD648((SDKu32)delta);
        } else {
            func_801BD648(0x7fffffff);
        }
        func_801BF730(context);
    }
    next = alarm->next;
    lbl_80338290.head = next;
    if (next == 0) {
        lbl_80338290.tail = 0;
    } else {
        next->prev = 0;
    }
    handler = alarm->handler;
    alarm->handler = 0;
    if (0 < alarm->period) {
        func_801BE274(alarm, 0, handler);
    }
    next = lbl_80338290.head;
    if (next) {
        delta = next->fire - fn_801C3FE0();
        if (delta < 0) {
            func_801BD648(0);
        } else if (delta < 0x80000000LL) {
            func_801BD648((SDKu32)delta);
        } else {
            func_801BD648(0x7fffffff);
        }
    }
    fn_801C2F68();
    func_801BF810(&exceptionContext);
    func_801BF648(&exceptionContext);
    handler(alarm, context);
    func_801BF810(&exceptionContext);
    func_801BF648(context);
    fn_801C2FA8();
    fn_801C3474();
    func_801BF730(context);
}

extern void* func_801BEBD8(void);

extern void* func_801B89C8(void* dst, const void* src, unsigned int size);

extern void func_801BEECC(void* ptr, unsigned int size);

extern u8 lbl_8024BDF8[128];

void func_801BEBF8(void) {
  /* MKDD __OSInitAudioSystem — libs/dolphin/os/OSAudioSystem.c (CC0-1.0).
   * Revision 1d2918ca577817ba431baddb78dda24831e0e0bb; snapshot
   * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
  SDKu32 r28;
  u16 r3;
  SDKu32 padding; /* Retains the original 0x30-byte stack frame. */


  func_801B89C8((void*)((u8*)func_801BEBD8() - 128), ((void*)0x81000000), 128);
  func_801B89C8(((void*)0x81000000), (void*)lbl_8024BDF8, 128);

  func_801BEECC(((void*)0x81000000), 128);

  __DSPRegs[9] = 0x43;
  __DSPRegs[5] = 0x8AC;
  __DSPRegs[5] |= 1;
  while (__DSPRegs[5] & 1)
    ;
  __DSPRegs[0] = 0;
  while (((__DSPRegs[2] << 16) | __DSPRegs[3]) & 0x80000000)
    ;
  *(SDKu32*)&__DSPRegs[16] = 0x1000000;
  *(SDKu32*)&__DSPRegs[18] = 0;
  *(SDKu32*)&__DSPRegs[20] = 0x20;

  r3 = __DSPRegs[5];
  while (!(r3 & 0x20))
    r3 = __DSPRegs[5];
  __DSPRegs[5] = r3;

  r28 = fn_801C3FD8();
  while ((SDKs32)(fn_801C3FD8() - r28) < 0x892)
    ;

  *(SDKu32*)&__DSPRegs[16] = 0x1000000;
  *(SDKu32*)&__DSPRegs[18] = 0;
  *(SDKu32*)&__DSPRegs[20] = 0x20;

  r3 = __DSPRegs[5];
  while (!(r3 & 0x20))
    r3 = __DSPRegs[5];
  __DSPRegs[5] = r3;

  __DSPRegs[5] &= ~0x800;
  while ((__DSPRegs[5]) & 0x400)
    ;
  __DSPRegs[5] &= ~4;

  r3 = __DSPRegs[2];

  while (!(r3 & 0x8000))
    r3 = __DSPRegs[2];

  (void)__DSPRegs[3];
  /* Retain the donor's no-effect mailbox comparison: its temporary
   * lifetime preserves the original clrlwi into r5. */
  r3 != 42069;
  __DSPRegs[5] |= 4;
  __DSPRegs[5] = 0x8AC;
  __DSPRegs[5] |= 1;
  while (__DSPRegs[5] & 1)
    ;
  func_801B89C8(((void*)0x81000000), (void*)((u8*)func_801BEBD8() - 128), 128);
}

extern void OSClearStack(u8 val);
extern u8 _stack_addr[] : 0x80349DA0;
extern SDKu32 _stack_end[] : 0x80339DA0;
void fn_801C2DF4(void)
{
    u8* base = (u8*)lbl_80316E38;
    OSThread* thread;
    int i;
    OSThread* prev;

    thread = (OSThread*)(base + 0x418);
    thread->state = 2;
    thread->attr = 1;
    thread->priority = thread->base = 16;
    thread->suspend = 0;
    thread->val = (void*)-1;
    thread->mutex = 0;
    OSInitThreadQueue(&thread->queueJoin);
    ((OSThread*)(base + 0x418))->queueMutex.head = ((OSThread*)(base + 0x418))->queueMutex.tail = 0;
    __OSFPUContext = &thread->context;
    func_801BF810(&thread->context);
    func_801BF648(&thread->context);
    ((OSThread*)(base + 0x418))->stackBase = _stack_addr;
    ((OSThread*)(base + 0x418))->stackEnd = _stack_end;
    *((OSThread*)(base + 0x418))->stackEnd = 0xDEADBABE;
    lbl_80337D98(__OSCurrentThread, thread);
    __OSCurrentThread = thread;
    OSClearStack(0);
    *(volatile SDKu32*)&lbl_80338300 = 0;
    lbl_80338304 = 0;
    for (i = 0; i <= 31; i++) {
        OSInitThreadQueue(&((OSThreadQueue*)base)[i]);
    }
    OSInitThreadQueue(&__OSActiveThreadQueue);
    prev = __OSActiveThreadQueue.tail;
    if (prev == 0) {
        __OSActiveThreadQueue.head = thread;
    } else {
        prev->linkActive.next = thread;
    }
    thread->linkActive.prev = prev;
    thread->linkActive.next = 0;
    __OSActiveThreadQueue.tail = thread;
    func_801BF810((OSContext*)(base + 0x730));
    lbl_80338308 = 0;
}

extern inline void CompleteTCTransfer(SDKs32 chan)
{
#pragma push
#pragma scheduling off
    EXIStateControl* exi = &lbl_80317860[chan];
    u8* buf;
    SDKu32 data;
    int i;
    int len;

    if (exi->state & 3) {
        if ((exi->state & 2) && (len = *(int*)exi->remaining)) {
            buf = *(u8**)(exi->remaining + 4);
            data = __EXIRegs[chan * 5 + 4];
            for (i = 0; i < len; i++) {
                *buf++ = (u8)((data >> ((3 - i) * 8)) & 0xff);
            }
        }
        exi->state &= ~3;
    }
};
#pragma pop

void fn_801C5A64(SDKInterrupt interrupt, OSContext* context)
{
#pragma push
#pragma scheduling off
    OSContext exceptionContext;
    u8 contextFrame[8]; /* Preserve the original temporary-context stack placement. */
    SDKs32 chan;
    EXIStateControl* exi;
    EXICallback callback;

    chan = (interrupt - 10) / 3;
    exi = &lbl_80317860[chan];
    fn_801C1104(0x80000000u >> interrupt);
    __EXIRegs[chan * 5] = (__EXIRegs[chan * 5] & 0x7f5) | 8;
    callback = *(EXICallback*)(exi->callbacks + 4);
    if (callback) {
        *(EXICallback*)(exi->callbacks + 4) = 0;
        CompleteTCTransfer(chan);
        func_801BF810(&exceptionContext);
        func_801BF648(&exceptionContext);
        callback(chan, context);
        func_801BF810(&exceptionContext);
        func_801BF648(context);
    }
}
#pragma pop


extern SDKInterruptHandler fn_801C0D88(SDKInterrupt interrupt, SDKInterruptHandler handler);
extern void fn_801C599C(SDKInterrupt interrupt, OSContext* context);
extern void fn_801C5A64(SDKInterrupt interrupt, OSContext* context);
extern void fn_801C5C7C(SDKInterrupt interrupt, OSContext* context);
extern void fn_801C666C(SDKs32 chan, SDKu32 dev);
extern void func_801BE1EC(const char* version);
extern SDKu32 lbl_80338320;
extern BOOL lbl_80338280;
extern const char* lbl_80337DA0;

/* EXIInit, reconstructed against the original bytes using MKDD EXIBios.c.
 * CC0-1.0, revision 1d2918ca577817ba431baddb78dda24831e0e0bb. */
void fn_801C5D4C(void)
{
#pragma push
#pragma scheduling off
    SDKu32 id;

    while (((__EXIRegs[3] & 1) == 1) ||
           ((__EXIRegs[8] & 1) == 1) ||
           ((__EXIRegs[13] & 1) == 1)) {
        continue;
    }
    fn_801C1104(0x007f8000);
    __EXIRegs[0] = 0;
    __EXIRegs[5] = 0;
    __EXIRegs[10] = 0;
    __EXIRegs[0] = 0x2000;

    fn_801C0D88(9, fn_801C599C);
    fn_801C0D88(10, fn_801C5A64);
    fn_801C0D88(11, fn_801C5C7C);
    fn_801C0D88(12, fn_801C599C);
    fn_801C0D88(13, fn_801C5A64);
    fn_801C0D88(14, fn_801C5C7C);
    fn_801C0D88(15, fn_801C599C);
    fn_801C0D88(16, fn_801C5A64);

    fn_801C6130(0, 2, &lbl_80338320);
    if (lbl_80338280) {
        __EXIProbeStartTime[0] = __EXIProbeStartTime[1] = 0;
        *(SDKs32*)(lbl_80317860[0].remaining + 16) =
            *(SDKs32*)(lbl_80317860[1].remaining + 16) = 0;
        fn_801C52F0(0);
        fn_801C52F0(1);
    } else if (fn_801C6130(0, 0, &id) && id == 0x07010000) {
        fn_801C666C(1, 0);
    } else if (fn_801C6130(1, 0, &id) && id == 0x07010000) {
        fn_801C666C(0, 2);
    }
    func_801BE1EC(lbl_80337DA0);
}
#pragma pop


BOOL fn_801C5F20(SDKs32 chan, SDKu32 dev, EXICallback unlockedCallback)
{
#pragma push
#pragma scheduling off
    typedef struct EXILockLayout {
        u8 callbacks[12];
        volatile SDKu32 state;
        u8 reserved[8];
        SDKu32 dev;
        u8 id[8];
        int items;
        struct {
            SDKu32 dev;
            EXICallback callback;
        } queue[3];
    } EXILockLayout;
    EXILockLayout* exi = (EXILockLayout*)&lbl_80317860[chan];
    BOOL enabled;
    int i;

    enabled = fn_801C0D3C();
    if (exi->state & 16) {
        if (unlockedCallback) {
            for (i = 0; i < exi->items; i++) {
                if (exi->queue[i].dev == dev) {
                    fn_801C0D64(enabled);
                    return 0;
                }
            }
            exi->queue[exi->items].callback = unlockedCallback;
            exi->queue[exi->items].dev = dev;
            exi->items++;
        }
        fn_801C0D64(enabled);
        return 0;
    }
    exi->state |= 16;
    exi->dev = dev;
    fn_801C4B04(chan, (EXIStateControl*)exi);
    fn_801C0D64(enabled);
    return 1;
}

#pragma pop


void fn_801C3474(void)
{
    if (lbl_80338304) {
        fn_801C324C(0);
    }
}


extern SDKu32 func_801BE1D8(void);
extern volatile u16 __OSDeviceCode : 0x800030E6;
BOOL fn_801C4FE0(SDKs32 chan)
{
#pragma push
#pragma scheduling off
    EXIStateControl* exi = &lbl_80317860[chan];
    BOOL rc = 0;
    BOOL enabled;

    while (exi->state & 4) {
        if ((__EXIRegs[chan * 5 + 3] & 1) == 0) {
            enabled = fn_801C0D3C();
            if (exi->state & 4) {
                {
                    EXIStateControl* exi = &lbl_80317860[chan];
                    int len;
                    int i;
                    u8* buf;
                    SDKu32 data;
                    if (exi->state & 3) {
                        if ((exi->state & 2) && (len = *(int*)exi->remaining)) {
                            buf = *(u8**)(exi->remaining + 4);
                            data = __EXIRegs[chan * 5 + 4];
                            for (i = 0; i < len; i++) {
                                *buf++ = (u8)((data >> ((3 - i) * 8)) & 0xff);
                            }
                        }
                        exi->state &= ~3;
                    }
                }
                if (func_801BE1D8() != 0xff ||
                    ((func_801BD854() & 0xf0000000) == 0x20000000) ||
                    *(int*)exi->remaining != 4 ||
                    (__EXIRegs[chan * 5] & 0x70) != 0 ||
                    (__EXIRegs[chan * 5 + 4] != 0x01010000 &&
                     __EXIRegs[chan * 5 + 4] != 0x05070000 &&
                     __EXIRegs[chan * 5 + 4] != 0x04220001) ||
                    __OSDeviceCode == 0x8200) {
                    rc = 1;
                }
            }
            fn_801C0D64(enabled);
            break;
        }
    }
    return rc;
}
#pragma pop



BOOL fn_801C52F0(SDKs32 chan)
{
#pragma push
#pragma scheduling off
    EXIStateControl *exi = &lbl_80317860[chan];
    BOOL enabled;
    BOOL rc;
    SDKu32 cpr;
    SDKs32 t;

    if (chan == 2)
    {
        return 1;
    }

    rc = 1;
    enabled = fn_801C0D3C();
    cpr = __EXIRegs[chan * 5];
    if (!(exi->state & 8))
    {
        if (cpr & 0x00000800)
        {
            __EXIRegs[chan * 5] = (__EXIRegs[chan * 5] & 0x7f5) | 0x800;
            __EXIProbeStartTime[chan] = *(SDKs32*)(exi->remaining + 16) = 0;
        }

        if (cpr & 0x00001000)
        {
            SDKu32 timerClock = (__OSBusClock / 4) / 1000;
            OSTime milliseconds = fn_801B3170(fn_801C3FC0(), timerClock);
            SDKu32 divisor = 100;
            t = (SDKs32)fn_801B3170(milliseconds, divisor) + 1;
            if (__EXIProbeStartTime[chan] == 0)
            {
                __EXIProbeStartTime[chan] = t;
            }
            if (t - __EXIProbeStartTime[chan] < 300 / 100)
            {
                rc = 0;
            }
        }
        else
        {
            __EXIProbeStartTime[chan] = *(SDKs32*)(exi->remaining + 16) = 0;
            rc = 0;
        }
    }
    else if (!(cpr & 0x00001000) || (cpr & 0x00000800))
    {
        __EXIProbeStartTime[chan] = *(SDKs32*)(exi->remaining + 16) = 0;
        rc = 0;
    }
    fn_801C0D64(enabled);

    return rc;
}
#pragma pop



BOOL fn_801C5464(SDKs32 chan)
{
#pragma push
#pragma scheduling off
    EXIStateControl* exi = &lbl_80317860[chan];
    BOOL rc;
    SDKu32 id;

    rc = fn_801C52F0(chan);
    if (rc && *(SDKs32*)(exi->remaining + 16) == 0) {
        rc = fn_801C6130(chan, 0, &id) ? 1 : 0;
    }
    return rc;
}
#pragma pop

