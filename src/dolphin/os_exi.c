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
