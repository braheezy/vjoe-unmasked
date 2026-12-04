/* Dolphin SDK C imported from doldecomp/mkdd (CC0-1.0).
 * Revision 1d2918ca577817ba431baddb78dda24831e0e0bb.
 * See research/sdk/mkdd-comparison/imports.md for provenance and exact checks.
 */
#include "include_asm.h"
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

/* ClampStick — libs/dolphin/pad/Padclamp.c */
void ClampStick(s8 *px, s8 *py, s8 max, s8 xy, s8 min)
{
    int x = *px;
    int y = *py;
    int signX;
    int signY;
    int d;

    if (0 <= x)
    {
        signX = 1;
    }
    else
    {
        signX = -1;
        x = -x;
    }

    if (0 <= y)
    {
        signY = 1;
    }
    else
    {
        signY = -1;
        y = -y;
    }

    if (x <= min)
    {
        x = 0;
    }
    else
    {
        x -= min;
    }
    if (y <= min)
    {
        y = 0;
    }
    else
    {
        y -= min;
    }

    if (x == 0 && y == 0)
    {
        *px = *py = 0;
        return;
    }

    if (xy * y <= xy * x)
    {
        d = xy * x + (max - xy) * y;
        if (xy * max < d)
        {
            x = (s8)(xy * max * x / d);
            y = (s8)(xy * max * y / d);
        }
    }
    else
    {
        d = xy * y + (max - xy) * x;
        if (xy * max < d)
        {
            x = (s8)(xy * max * x / d);
            y = (s8)(xy * max * y / d);
        }
    }

    *px = (s8)(signX * x);
    *py = (s8)(signY * y);
}

/* __CARDCheckSum — libs/dolphin/card/CARDCheck.c */
void __CARDCheckSum(void* ptr, int length, u16* checksum, u16* checksumInv) {
  u16* p;
  int i;

  length /= sizeof(u16);
  *checksum = *checksumInv = 0;
  for (i = 0, p = ptr; i < length; i++, p++) {
    *checksum += *p;
    *checksumInv += ~*p;
  }
  if (*checksum == 0xffff) {
    *checksum = 0;
  }
  if (*checksumInv == 0xffff) {
    *checksumInv = 0;
  }
}

/* bitrev — libs/dolphin/card/CARDUnlock.c */
u32 bitrev(u32 data) {
  u32 wk;
  u32 i;
  u32 k = 0;
  u32 j = 1;

  wk = 0;
  for (i = 0; i < 32; i++) {
    if (i > 15) {
      if (i == 31) {
        wk |= (((data & (0x01 << 31)) >> 31) & 0x01);
      } else {
        wk |= ((data & (0x01 << i)) >> j);
        j += 2;
      }
    } else {
      wk |= ((data & (0x01 << i)) << (31 - i - k));
      k++;
    }
  }
  return wk;
}

/* Wind Waker SDK reuse, revision 8b93b372dc8e841f12ddfb7e0215626f62b05417.
 * Macro constants/types retain upstream semantics; see research/sdk/tww-comparison. */
typedef unsigned char u8;
typedef int BOOL;
typedef struct CARDDir {
    u8 gameName[4];
    u8 company[2];
    u8 _padding0;
    u8 bannerFormat;
    u8 fileName[32];
    u32 time;     // seconds since 01/01/2000 midnight
    u32 iconAddr; // 0xffffffff if not used
    u16 iconFormat;
    u16 iconSpeed;
    u8 permission;
    u8 copyTimes;
    u16 startBlock;
    u16 length;
    u8 _padding1[2];
    u32 commentAddr; // 0xffffffff if not used
} CARDDir;
extern BOOL fn_801C0D3C(void);
extern BOOL fn_801C0D64(BOOL level);

/* __CARDIsPublic — zeldaret/tww src/dolphin/card/CARDOpen.c CC0-1.0. */
s32 __CARDIsPublic(CARDDir* ent) {
    if (ent->gameName[0] == 0xFF)
        return -4;
    if (ent->permission & 4)
        return 0;
    return -10;
}

/* __PADDisableRecalibration — zeldaret/tww src/dolphin/pad/Pad.c CC0-1.0. */
BOOL __PADDisableRecalibration(BOOL disable) {
    BOOL enabled;
    BOOL prev;
    enabled = fn_801C0D3C();
    prev = ((*(u8*)0x800030E3) & 0x40) ? 1 : 0;
    (*(u8*)0x800030E3) &= (u8)~0x40;
    if (disable) {
        (*(u8*)0x800030E3) |= 0x40;
    }
    fn_801C0D64(enabled);
    return prev;
}

typedef unsigned long SDKu32;
typedef struct SDKCARDDir {
  u8 gameName[4];
  u8 company[2];
  u8 _padding0;
  u8 bannerFormat;
  u8 fileName[32];
  SDKu32 time; // seconds since 01/01/2000 midnight

  SDKu32 iconAddr; // 0xffffffff if not used
  u16 iconFormat;
  u16 iconSpeed;

  u8 permission;
  u8 copyTimes;
  u16 startBlock;
  u16 length;
  u8 _padding1[2];

  SDKu32 commentAddr; // 0xffffffff if not used
} SDKCARDDir;
typedef struct SDKCARDStat {
  char fileName[32];
  SDKu32 length;
  SDKu32 time; // seconds since 01/01/2000 midnight
  u8 gameName[4];
  u8 company[2];

  u8 bannerFormat;
  u8 __padding;
  SDKu32 iconAddr; // offset to the banner, bannerTlut, icon, iconTlut data set.
  u16 iconFormat;
  u16 iconSpeed;
  SDKu32 commentAddr; // offset to the pair of 32 byte character strings.

  SDKu32 offsetBanner;
  SDKu32 offsetBannerTlut;
  SDKu32 offsetIcon[8];
  SDKu32 offsetIconTlut;
  SDKu32 offsetData;
} SDKCARDStat;

void UpdateIconOffsets(SDKCARDDir* ent, SDKCARDStat* stat) {
  SDKu32 offset;
  BOOL iconTlut;
  int i;

  offset = ent->iconAddr;
  if (offset == 0xffffffff) {
    stat->bannerFormat = 0;
    stat->iconFormat = 0;
    stat->iconSpeed = 0;
    offset = 0;
  }

  iconTlut = 0;
  switch ((((ent)->bannerFormat) & 3)) {
  case 1:
    stat->offsetBanner = offset;
    offset += 96 * 32;
    stat->offsetBannerTlut = offset;
    offset += 2 * 256;
    break;
  case 2:
    stat->offsetBanner = offset;
    offset += 2 * 96 * 32;
    stat->offsetBannerTlut = 0xffffffff;
    break;
  default:
    stat->offsetBanner = 0xffffffff;
    stat->offsetBannerTlut = 0xffffffff;
    break;
  }
  for (i = 0; i < 8; ++i) {
    switch ((((ent)->iconFormat >> (2 * (i))) & 3)) {
    case 1:
      stat->offsetIcon[i] = offset;
      offset += 32 * 32;
      iconTlut = 1;
      break;
    case 2:
      stat->offsetIcon[i] = offset;
      offset += 2 * 32 * 32;
      break;
    default:
      stat->offsetIcon[i] = 0xffffffff;
      break;
    }
  }
  if (iconTlut) {
    stat->offsetIconTlut = offset;
    offset += 2 * 256;
  } else {
    stat->offsetIconTlut = 0xffffffff;
  }
  stat->offsetData = offset;
}

typedef signed short s16;
typedef signed long long OSTime;
typedef void (*DSPCallback)(void* task);
typedef struct STRUCT_DSP_TASK {
  volatile u32 state;
  volatile u32 priority;
  volatile u32 flags;
  u16* iram_mmem_addr;
  u32 iram_length;
  u32 iram_addr;

  u16* dram_mmem_addr;
  u32 dram_length;
  u32 dram_addr;

  u16 dsp_init_vector;
  u16 dsp_resume_vector;

  DSPCallback init_cb;
  DSPCallback res_cb;
  DSPCallback done_cb;
  DSPCallback req_cb;

  struct STRUCT_DSP_TASK* next;
  struct STRUCT_DSP_TASK* prev;

  OSTime t_context;
  OSTime t_task;

} DSPTaskInfo;
typedef struct PADStatus
    {
        u16 button;
        s8 stickX;
        s8 stickY;
        s8 substickX;
        s8 substickY;
        u8 triggerLeft;
        u8 triggerRight;
        u8 analogA;
        u8 analogB;
        s8 err;
    } PADStatus;
typedef struct CARDStat {
  char fileName[32];
  u32 length;
  u32 time; // seconds since 01/01/2000 midnight
  u8 gameName[4];
  u8 company[2];

  u8 bannerFormat;
  u8 __padding;
  u32 iconAddr; // offset to the banner, bannerTlut, icon, iconTlut data set.
  u16 iconFormat;
  u16 iconSpeed;
  u32 commentAddr; // offset to the pair of 32 byte character strings.

  u32 offsetBanner;
  u32 offsetBannerTlut;
  u32 offsetIcon[8];
  u32 offsetIconTlut;
  u32 offsetData;
} CARDStat;
typedef void (*CARDCallback)(s32 chan, s32 result);
typedef struct OSThread OSThread;
typedef struct OSThreadQueue { OSThread* head; OSThread* tail; } OSThreadQueue;
typedef struct OSContext OSContext;
typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm* alarm, OSContext* context);
struct OSAlarm {
 OSAlarmHandler handler;
 u32 tag;
 OSTime fire;
 OSAlarm* prev;
 OSAlarm* next;
 OSTime period;
 OSTime start;
};
typedef struct DVDDiskID DVDDiskID;
typedef struct CARDFileInfo {
  s32 chan;
  s32 fileNo;

  s32 offset;
  s32 length;
  u16 iBlock;
  u16 __padding;
} CARDFileInfo;
typedef struct CARDControl {
  BOOL attached;
  s32 result;
  u16 size;
  u16 pageSize;
  s32 sectorSize;
  u16 cBlock;
  u16 vendorID;
  s32 latency;
  u8 id[12];
  int mountStep;
  int formatStep;
  u32 scramble;
  DSPTaskInfo task;
  void* workArea;
  CARDDir* currentDir;
  u16* currentFat;
  OSThreadQueue threadQueue;
  u8 cmd[9];
  s32 cmdlen;
  volatile u32 mode;
  int retry;
  int repeat;
  u32 addr;
  void* buffer;
  s32 xferred;
  u16 freeNo;
  u16 startBlock;
  CARDFileInfo* fileInfo;
  CARDCallback extCallback;
  CARDCallback txCallback;
  CARDCallback exiCallback;
  CARDCallback apiCallback;
  CARDCallback xferCallback;
  CARDCallback eraseCallback;
  CARDCallback unlockCallback;
  OSAlarm alarm;
  u32 cid;
  const DVDDiskID* diskID;
} CARDControl;
extern void DSPSendMailToDSP(u32 mail);
extern u32 DSPCheckMailToDSP(void);

void __DSP_exec_task(DSPTaskInfo *curr, DSPTaskInfo *next)
{
    if (curr)
    {
        DSPSendMailToDSP((u32)(curr->dram_mmem_addr));
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP((u32)(curr->dram_length));
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP((u32)(curr->dram_addr));
        while (DSPCheckMailToDSP())
            ;
    }
    else
    {

        DSPSendMailToDSP((u32)(0));
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP((u32)(0));
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP((u32)(0));
        while (DSPCheckMailToDSP())
            ;
    }

    DSPSendMailToDSP((u32)(next->iram_mmem_addr));
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP((u32)(next->iram_length));
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP((u32)(next->iram_addr));
    while (DSPCheckMailToDSP())
        ;

    if (0 == next->state)
    {
        DSPSendMailToDSP((u32)(next->dsp_init_vector));
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP((u32)(0));
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP((u32)(0));
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP((u32)(0));
        while (DSPCheckMailToDSP())
            ;
    }
    else
    {
        DSPSendMailToDSP((u32)(next->dsp_resume_vector));
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP((u32)(next->dram_mmem_addr));
        while (DSPCheckMailToDSP())
            ;

        DSPSendMailToDSP((u32)(next->dram_length));
        while (DSPCheckMailToDSP())
            ;

        DSPSendMailToDSP((u32)(next->dram_addr));
        while (DSPCheckMailToDSP())
            ;
    }
}

void SPEC0_MakeStatus(s32 chan, PADStatus *status, u32 data[2])
{
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0008) ? 0x0100 : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? 0x0200 : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? 0x0400 : 0;
    status->button |= ((data[0] >> 16) & 0x0001) ? 0x0800 : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? 0x1000 : 0;
    status->stickX = (s8)(data[1] >> 16);
    status->stickY = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);
    status->triggerLeft = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];
    status->analogA = 0;
    status->analogB = 0;
    if (170 <= status->triggerLeft)
    {
        status->button |= 0x0040;
    }
    if (170 <= status->triggerRight)
    {
        status->button |= 0x0020;
    }
    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

void SPEC1_MakeStatus(s32 chan, PADStatus *status, u32 data[2])
{

    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0080) ? 0x0100 : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? 0x0200 : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? 0x0400 : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? 0x0800 : 0;
    status->button |= ((data[0] >> 16) & 0x0200) ? 0x1000 : 0;

    status->stickX = (s8)(data[1] >> 16);
    status->stickY = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);

    status->triggerLeft = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];

    status->analogA = 0;
    status->analogB = 0;

    if (170 <= status->triggerLeft)
    {
        status->button |= 0x0040;
    }
    if (170 <= status->triggerRight)
    {
        status->button |= 0x0020;
    }

    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

extern volatile u16 __DSPRegs[32] : 0xCC005000;

void ARStartDMA(u32 type, u32 mainmem_addr, u32 aram_addr, u32 length)
{
    BOOL enabled;

    enabled = fn_801C0D3C();

    __DSPRegs[16] = (u16)(__DSPRegs[16] & ~0x3ff) | (u16)(mainmem_addr >> 16);
    __DSPRegs[17] = (u16)(__DSPRegs[17] & ~0xffe0) | (u16)(mainmem_addr & 0xffff);
    __DSPRegs[18] = (u16)(__DSPRegs[18] & ~0x3ff) | (u16)(aram_addr >> 16);
    __DSPRegs[19] = (u16)(__DSPRegs[19] & ~0xffe0) | (u16)(aram_addr & 0xffff);
    __DSPRegs[20] = (u16)((__DSPRegs[20] & ~0x8000) | (type << 15));
    __DSPRegs[20] = (u16)(__DSPRegs[20] & ~0x3ff) | (u16)(length >> 16);
    __DSPRegs[21] = (u16)(__DSPRegs[21] & ~0xffe0) | (u16)(length & 0xffff);
    fn_801C0D64(enabled);
}

void AIInitDMA(u32 addr, u32 length)
{
    s32 oldInts;
    oldInts = fn_801C0D3C();
    __DSPRegs[24] = (u16)((__DSPRegs[24] & ~0x3FF) | (addr >> 16));
    __DSPRegs[25] = (u16)((__DSPRegs[25] & ~0xFFE0) | (0xffff & addr));
    __DSPRegs[27] = (u16)((__DSPRegs[27] & ~0x7FFF) | (u16)((length >> 5) & 0xFFFF));
    fn_801C0D64(oldInts);
}

BOOL __CARDCompareFileName(CARDDir *ent, const char *fileName)
{
    char *entName;
    char c1;
    char c2;
    int n;

    entName = (char *)ent->fileName;
    n = 32;
    while (0 <= --n)
    {
        if ((c1 = *entName++) != (c2 = *fileName++))
        {
            return 0;
        }
        else if (c2 == '\0')
        {
            return 1;
        }
    }

    if (*fileName == '\0')
    {
        return 1;
    }

    return 0;
}

s32 __CARDPutControlBlock(CARDControl *card, s32 result)
{
    BOOL enabled;

    enabled = fn_801C0D3C();
    if (card->attached)
    {
        card->result = result;
    }
    else if (card->result == -1)
    {
        card->result = result;
    }
    fn_801C0D64(enabled);
    return result;
}

u32 VIGetDTVStatus(void)
{
    u32 stat;
    int interrupt;

    interrupt = fn_801C0D3C();
    stat      = (((volatile u16*)0xCC002000)[55] & 3);
    fn_801C0D64(interrupt);
    return (stat & 1);
}

extern volatile u32 __AIRegs[8] : 0xCC006C00;

void AISetStreamVolLeft(u8 volume) { __AIRegs[1] = (__AIRegs[1] & ~0xFF) | (volume & 0xFF); }

void AISetStreamVolRight(u8 volume)
{
    __AIRegs[1] = (__AIRegs[1] & ~0xFF00) | ((volume & 0xFF) << 8);
}

void AIStartDMA() { __DSPRegs[27] |= 0x8000; }

u32 DSPReadMailFromDSP()
{
    u16 reg1;
    u16 reg2;
    reg1 = __DSPRegs[2];
    reg2 = __DSPRegs[3];
    return reg1 << 16 | reg2;
}

u32 AIGetDSPSampleRate() { return ((((volatile u32*)0xCC006C00)[0] >> 6) & 1) ^ 1; }

void DSPSendMailToDSP(u32 mail)
{
    __DSPRegs[0] = mail >> 16;
    __DSPRegs[1] = mail;
}

u32 AIGetStreamPlayState() { return ((volatile u32*)0xCC006C00)[0] & 1; }

u32 AIGetStreamSampleRate() { return (((volatile u32*)0xCC006C00)[0] >> 1) & 1; }

u8 AIGetStreamVolLeft() { return ((volatile u32*)0xCC006C00)[1]; }

u8 AIGetStreamVolRight() { return ((volatile u32*)0xCC006C00)[1] >> 8; }

u32 DSPCheckMailToDSP(void) { return (((volatile u16*)0xCC005000)[0] >> 0xF) & 1; }

u32 DSPCheckMailFromDSP(void) { return (((volatile u16*)0xCC005000)[2] >> 0xF) & 1; }

u32 ARGetBaseAddress(void) { return 0x4000; }

CARDDir* __CARDGetDirBlock(CARDControl* card) { /* MKDD __CARDGetDirBlock; libs/dolphin/card/CARDDir.c; CC0-1.0. */ return card->currentDir; }

u16* __CARDGetFatBlock(CARDControl* card) { /* MKDD __CARDGetFatBlock; libs/dolphin/card/CARDBlock.c; CC0-1.0. */ return card->currentFat; }




typedef struct CARDDirCheck {
 u8 padding0[56];
 u16 padding1;
 s16 checkCode;
 u16 checkSum;
 u16 checkSumInv;
} CARDDirCheck;

extern void* func_801B89C8(void* dst, const void* src, unsigned int length);

/* MKDD __CARDCheckSum, libs/dolphin/card/CARDCheck.c; CC0-1.0.
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Source SHA256 f480ee9253c5072d5db8e70e76b7de5d2e33813fcd5ae8f1fc91d7fa0af97d4d.
 * Inline copy retains donor inlining in standalone replacements. */
extern inline void SDKCardCheckSumInline(void* ptr, int length, u16* checksum, u16* checksumInv) {
  u16* p;
  int i;

  length /= sizeof(u16);
  *checksum = *checksumInv = 0;
  for (i = 0, p = ptr; i < length; i++, p++) {
    *checksum += *p;
    *checksumInv += ~*p;
  }
  if (*checksum == 0xffff) {
    *checksum = 0;
  }
  if (*checksumInv == 0xffff) {
    *checksumInv = 0;
  }
};

s32 VerifyFAT(CARDControl* card, int* outCurrent) {
  /* MKDD VerifyFAT — libs/dolphin/card/CARDCheck.c; CC0-1.0. */
  u16* fat[2];
  u16* fatp;
  u16 nBlock;
  u16 cFree;
  int i;
  u16 checkSum;
  u16 checkSumInv;
  int errors;
  int current;

  current = errors = 0;
  for (i = 0; i < 2; i++) {
    fatp = fat[i] = (u16*)((u8*)card->workArea + (3 + i) * 8192);

    SDKCardCheckSumInline(&fatp[2], 8192 - sizeof(u32), &checkSum,
                   &checkSumInv);
    if (fatp[0] != checkSum || fatp[1] != checkSumInv) {
      ++errors;
      current = i;
      card->currentFat = 0;
      continue;
    }

    cFree = 0;
    for (nBlock = 5; nBlock < card->cBlock; nBlock++) {
      if (fatp[nBlock] == 0x0000u) {
        cFree++;
      }
    }
    if (cFree != fatp[3]) {
      ++errors;
      current = i;
      card->currentFat = 0;
      continue;
    }
  }

  if (0 == errors) {
    if (card->currentFat == 0) {
      if (((s16)fat[0][2] - (s16)fat[1][2]) < 0) {
        current = 0;
      } else {
        current = 1;
      }
      card->currentFat = fat[current];
      func_801B89C8(fat[current], fat[current ^ 1], 8192);
    } else {
      current = (card->currentFat == fat[0]) ? 0 : 1;
    }
  }
  if (outCurrent) {
    *outCurrent = current;
  }
  return errors;
}








s32 VerifyDir(CARDControl* card, int* outCurrent) {
  /* MKDD VerifyDir — libs/dolphin/card/CARDCheck.c; CC0-1.0. */
  CARDDir* dir[2];
  CARDDirCheck* check[2];
  u16 checkSum;
  u16 checkSumInv;
  int i;
  int errors;
  int current;

  current = errors = 0;
  for (i = 0; i < 2; i++) {
    dir[i] = (CARDDir*)((u8*)card->workArea + (1 + i) * 8192);
    check[i] = ((CARDDirCheck*)&(dir[i])[127]);
    SDKCardCheckSumInline(dir[i], 8192 - sizeof(u32), &checkSum, &checkSumInv);
    if (check[i]->checkSum != checkSum || check[i]->checkSumInv != checkSumInv) {
      ++errors;
      current = i;
      card->currentDir = 0;
    }
  }

  if (0 == errors) {
    if (card->currentDir == 0) {
      if ((check[0]->checkCode - check[1]->checkCode) < 0) {
        current = 0;
      } else {
        current = 1;
      }
      card->currentDir = dir[current];
      func_801B89C8(dir[current], dir[current ^ 1], 8192);
    } else {
      current = (card->currentDir == dir[0]) ? 0 : 1;
    }
  }
  if (outCurrent) {
    *outCurrent = current;
  }
  return errors;
}






struct DVDDiskID {
 char gameName[4]; char company[2]; u8 diskNumber; u8 gameVersion;
 u8 streaming; u8 streamingBufSize; u8 padding[22];
};

extern unsigned long func_801B8C2C(const char*);

extern int fn_801F678C(const void*, const void*, unsigned long);

extern char* fn_801F69E8(char*, const char*, unsigned long);

extern s32 fn_801E153C(s32, CARDControl**);

extern CARDDir* __CARDGetDirBlock(CARDControl*);

extern u16* __CARDGetFatBlock(CARDControl*);

extern BOOL __CARDCompareFileName(CARDDir*, const char*);

extern s32 __CARDPutControlBlock(CARDControl*, s32);

extern void fn_801E05DC(s32, s32);

extern void fn_801E44EC(s32, s32);

extern s32 fn_801E1A64(s32, u32, CARDCallback);

s32 CARDCreateAsync(s32 chan, const char* fileName, u32 size, CARDFileInfo* fileInfo,
CARDCallback callback) {
    /* MKDD CARDCreateAsync — libs/dolphin/card/CARDCreate.c (CC0-1.0).
     * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
     * Source SHA256 3b037ad3bd2edacf952a65b7673aa5db2018acfec14d2085ed3f3ac1c24e62b4. */
    CARDControl* card;
    CARDDir* dir;
    CARDDir* ent;
    s32 result;
    u16 fileNo;
    u16 freeNo;
    u16* fat;
    if (func_801B8C2C(fileName) > (u32)32 ) {
        return -12 ;
    }
    result = fn_801E153C(chan, &card);
    if (result < 0) {
        return result;
    }
    if (size <= 0 || (size % card->sectorSize) != 0) {
        return -128 ;
    }
    freeNo = (u16)-1;
    dir = __CARDGetDirBlock(card);
    for (fileNo = 0; fileNo < 127 ; fileNo++) {
        ent = &dir[fileNo];
        if (ent->gameName[0] == 0xff) {
            if (freeNo == (u16)-1) {
                freeNo = fileNo;
            }
        } else if (fn_801F678C(ent->gameName, card->diskID->gameName, sizeof(ent->gameName)) == 0 &&
        fn_801F678C(ent->company, card->diskID->company, sizeof(ent->company)) == 0 &&
        __CARDCompareFileName(ent, fileName)) {
            return __CARDPutControlBlock(card, -7 );
        }
    }
    if (freeNo == (u16)-1) {
        return __CARDPutControlBlock(card, -8 );
    }
    fat = __CARDGetFatBlock(card);
    if (card->sectorSize * fat[0x0003u ] < size) {
        return __CARDPutControlBlock(card, -9 );
    }
    card->apiCallback = callback ? callback : fn_801E05DC;
    card->freeNo = freeNo;
    ent = &dir[freeNo];
    ent->length = (u16)(size / card->sectorSize);
    fn_801F69E8((char*)ent->fileName, fileName, 32 );
    card->fileInfo = fileInfo;
    fileInfo->chan = chan;
    fileInfo->fileNo = freeNo;
    result = fn_801E1A64(chan, size / card->sectorSize, fn_801E44EC);
    if (result < 0) {
        return __CARDPutControlBlock(card, result);
    }
    return result;
}

typedef enum
{
VI_TVMODE_NTSC_INT = (((0) << 2) + (0)) ,
VI_TVMODE_NTSC_DS = (((0) << 2) + (1)) ,
VI_TVMODE_NTSC_PROG = (((0) << 2) + (2)) ,
VI_TVMODE_NTSC_3D = (((0) << 2) + (3)) ,
VI_TVMODE_PAL_INT = (((1) << 2) + (0)) ,
VI_TVMODE_PAL_DS = (((1) << 2) + (1)) ,
VI_TVMODE_MPAL_INT = (((2) << 2) + (0)) ,
VI_TVMODE_MPAL_DS = (((2) << 2) + (1)) ,
VI_TVMODE_DEBUG_INT = (((3) << 2) + (0)) ,
VI_TVMODE_DEBUG_PAL_INT = (((4) << 2) + (0)) ,
VI_TVMODE_DEBUG_PAL_DS = (((4) << 2) + (1)) ,
VI_TVMODE_EURGB60_INT = (((5) << 2) + (0)) ,
VI_TVMODE_EURGB60_DS = (((5) << 2) + (1)) ,
VI_TVMODE_GCA_INT = (((6) << 2) + (0)) ,
VI_TVMODE_GCA_DS = (((6) << 2) + (1)) ,
VI_TVMODE_GCA_PROG = (((6) << 2) + (2)) ,
} VITVMode;

typedef struct VITimingInfo
{
u8 equ;
u16 acv;
u16 prbOdd;
u16 prbEven;
u16 psbOdd;
u16 psbEven;
u8 bs1;
u8 bs2;
u8 bs3;
u8 bs4;
u16 be1;
u16 be2;
u16 be3;
u16 be4;
u16 numHalfLines;
u16 hlw;
u8 hsy;
u8 hcs;
u8 hce;
u8 hbe640;
u16 hbs640;
u8 hbeCCIR656;
u16 hbsCCIR656;
} VITimingInfo;

extern VITimingInfo* fn_801CD8BC(VITVMode mode);

extern volatile u16 __VIRegs[59] : 0xCC002000;

typedef volatile u32 vu32;

void __VIInit(VITVMode mode)
{
    /* MKDD __VIInit — libs/dolphin/vi/vi.c (CC0-1.0).
     * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
     * Source SHA256 a9273b2ddbf71e14f4ded26071377e36de8ca6d5f5182980bd32cc39d2004a33. */
    VITimingInfo* tm;
    u32 nonInter;
    vu32 a;
    u32 tv, tvForReg;
    u16 hct, vct;
    nonInter = mode & 2;
    tv = (u32)mode >> 2;
    *(u32*)((void *)((u32)(0xCC) + (0x8000 << 16))) = tv;
    tm = fn_801CD8BC(mode);
    __VIRegs[(1) ] = 2;
    for (a = 0; a < 1000; a++) {
        ;
    }
    __VIRegs[(1) ] = 0;
    __VIRegs[(3) ] = tm->hlw << 0;
    __VIRegs[(2) ] = (tm->hce << 0) | (tm->hcs << 8);
    __VIRegs[(5) ] = (tm->hsy << 0) | ((tm->hbe640 & ((1 << 9) - 1)) << 7);
    __VIRegs[(4) ] = ((tm->hbe640 >> 9) << 0) | (tm->hbs640 << 1);
    __VIRegs[(0) ] = (tm->equ << 0) | (0 << 4);
    __VIRegs[(7) ] = (tm->prbOdd + tm->acv * 2 - 2) << 0;
    __VIRegs[(6) ] = tm->psbOdd + 2 << 0;
    __VIRegs[(9) ] = (tm->prbEven + tm->acv * 2 - 2) << 0;
    __VIRegs[(8) ] = tm->psbEven + 2 << 0;
    __VIRegs[(11) ] = (tm->bs1 << 0) | (tm->be1 << 5);
    __VIRegs[(10) ] = (tm->bs3 << 0) | (tm->be3 << 5);
    __VIRegs[(13) ] = (tm->bs2 << 0) | (tm->be2 << 5);
    __VIRegs[(12) ] = (tm->bs4 << 0) | (tm->be4 << 5);
    __VIRegs[(36) ] = (40 << 0) | (40 << 8);
    __VIRegs[(27) ] = 1;
    __VIRegs[(26) ] = (1 << 0) | (1 << 12) | (0 << 15);
    hct = (tm->hlw + 1);
    vct = (tm->numHalfLines / 2 + 1) | (1 << 12) | (0 << 15);
    __VIRegs[(25) ] = hct << 0;
    __VIRegs[(24) ] = vct;
    if (mode != VI_TVMODE_NTSC_PROG && mode != VI_TVMODE_NTSC_3D && mode != VI_TVMODE_GCA_PROG) {
        __VIRegs[(1) ] = (1 << 0) | (0 << 1) | (nonInter << 2) | (0 << 3) | (0 << 4) | (0 << 6) | (tv << 8);
        __VIRegs[(54) ] = 0;
    } else {
        __VIRegs[(1) ] = (1 << 0) | (0 << 1) | (1 << 2) | (0 << 3) | (0 << 4) | (0 << 6) | (tv << 8);
        __VIRegs[(54) ] = 1;
    }
}

extern s32 fn_801E153C(s32 chan, CARDControl** card);

extern s32 __CARDPutControlBlock(CARDControl*, s32);

extern CARDDir* __CARDGetDirBlock(CARDControl*);

extern u16* __CARDGetFatBlock(CARDControl*);

s32 __CARDSeek(CARDFileInfo* fileInfo, s32 length, s32 offset, CARDControl** pcard) {
    /* MKDD __CARDSeek — libs/dolphin/card/CARDRead.c (CC0-1.0).
     * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
     * Source SHA256 7f8c6bdf7f401d93b9b45cf1b1a839477cf7bc1909c9b54245d8de0290cc0a28. */
    CARDControl* card;
    CARDDir* dir;
    CARDDir* ent;
    s32 result;
    u16* fat;
    result = fn_801E153C(fileInfo->chan, &card);
    if (result < 0) {
        return result;
    }
    if (!(5 <= (fileInfo->iBlock) && (fileInfo->iBlock) < (card)->cBlock) ||
    card->cBlock * card->sectorSize <= fileInfo->offset) {
        return __CARDPutControlBlock(card, -128 );
    }
    dir = __CARDGetDirBlock(card);
    ent = &dir[fileInfo->fileNo];
    if (ent->length * card->sectorSize <= offset ||
    ent->length * card->sectorSize < offset + length) {
        return __CARDPutControlBlock(card, -11 );
    }
    card->fileInfo = fileInfo;
    fileInfo->length = length;
    if (offset < fileInfo->offset) {
        fileInfo->offset = 0;
        fileInfo->iBlock = ent->startBlock;
        if (!(5 <= (fileInfo->iBlock) && (fileInfo->iBlock) < (card)->cBlock) ) {
            return __CARDPutControlBlock(card, -6 );
        }
    }
    fat = __CARDGetFatBlock(card);
    while (fileInfo->offset < (((u32)(offset)) & ~((card->sectorSize)-1)) ) {
        fileInfo->offset += card->sectorSize;
        fileInfo->iBlock = fat[fileInfo->iBlock];
        if (!(5 <= (fileInfo->iBlock) && (fileInfo->iBlock) < (card)->cBlock) ) {
            return __CARDPutControlBlock(card, -6 );
        }
    }
    fileInfo->offset = offset;
    *pcard = card;
    return 0 ;
}








extern inline s32 SDKCardPutControlBlockInline(CARDControl *card, s32 result)
{
/* MKDD __CARDPutControlBlock, libs/dolphin/card/CARDBios.c; CC0-1.0. */
BOOL enabled;
enabled = fn_801C0D3C();
if (card->attached)
{
card->result = result;
}
else if (card->result == -1 )
{
card->result = result;
}
fn_801C0D64(enabled);
return result;
};

s32 CARDFreeBlocks(s32 chan, s32 *byteNotUsed, s32 *filesNotUsed)
{
    /* MKDD CARDFreeBlocks — libs/dolphin/card/CARDBios.c (CC0-1.0).
     * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
     * Source SHA256 d46ee0cb8a73be6a6466d30f3a4d25da69c150a802a00d88f506e2d47052d13f. */
    CARDControl *card;
    s32 result;
    u16 *fat;
    CARDDir *dir;
    CARDDir *ent;
    u16 fileNo;
    result = fn_801E153C(chan, &card);
    if (result < 0)
    {
        return result;
    }
    fat = __CARDGetFatBlock(card);
    dir = __CARDGetDirBlock(card);
    if (fat == 0 || dir == 0)
    {
        return SDKCardPutControlBlockInline(card, -6 );
    }
    if (byteNotUsed)
    {
        *byteNotUsed = (s32)(card->sectorSize * fat[0x0003u ]);
    }
    if (filesNotUsed)
    {
        *filesNotUsed = 0;
        for (fileNo = 0; fileNo < 127 ; fileNo++)
        {
            ent = &dir[fileNo];
            if (ent->fileName[0] == 0xff)
            {
                ++*filesNotUsed;
            }
        }
    }
    return SDKCardPutControlBlockInline(card, 0 );
}

typedef struct VITimingData {
    u8 version[0x44];
    VITimingInfo timing[10];
    u16 taps[25];
} VITimingData;

extern VITimingData lbl_8024E858;

VITimingInfo* fn_801CD8BC(VITVMode mode)
{
    VITimingData* data = &lbl_8024E858;
    switch (mode) {
    case VI_TVMODE_NTSC_INT:
        return &data->timing[0];
    case VI_TVMODE_NTSC_DS:
        return &data->timing[1];

    case VI_TVMODE_PAL_INT:
        return &data->timing[2];
    case VI_TVMODE_PAL_DS:
        return &data->timing[3];

    case VI_TVMODE_EURGB60_INT:
        return &data->timing[0];
    case VI_TVMODE_EURGB60_DS:
        return &data->timing[1];

    case VI_TVMODE_MPAL_INT:
        return &data->timing[4];
    case VI_TVMODE_MPAL_DS:
        return &data->timing[5];

    case VI_TVMODE_NTSC_PROG:
        return &data->timing[6];
    case VI_TVMODE_NTSC_3D:
        return &data->timing[7];

    case VI_TVMODE_DEBUG_PAL_INT:
        return &data->timing[2];
    case VI_TVMODE_DEBUG_PAL_DS:
        return &data->timing[3];

    case VI_TVMODE_GCA_INT:
        return &data->timing[8];
    case VI_TVMODE_GCA_PROG:
        return &data->timing[9];
    }

    return 0;
}

extern volatile u32 lbl_80338434;
extern OSThreadQueue lbl_8033843C;
extern void fn_801C3D24(OSThreadQueue *queue);

void fn_801CE00C(void)
{
    BOOL enabled;
    u32 retrace;

    enabled = fn_801C0D3C();
    retrace = lbl_80338434;
    do {
        fn_801C3D24(&lbl_8033843C);
    } while (retrace == lbl_80338434);
    fn_801C0D64(enabled);
}

typedef struct VIPositionInfo
{
    u16 dispPosX;         // _00
    u16 dispPosY;         // _02
    u16 dispSizeX;        // _04
    u16 dispSizeY;        // _06
    u16 adjDispPosX;      // _08
    u16 adjDispPosY;      // _0A
    u16 adjDispSizeY;     // _0C
    u16 adjPanPosY;       // _0E
    u16 adjPanSizeY;      // _10
    u16 fbSizeX;          // _12
    u16 fbSizeY;          // _14
    u16 panPosX;          // _16
    u16 panPosY;          // _18
    u16 panSizeX;         // _1A
    u16 panSizeY;         // _1C
    u32 xfbMode;    // _20
    u32 nonInter;         // _24
    u32 tv;               // _28
    u8 wordPerLine;       // _2C
    u8 std;               // _2D
    u8 wpl;               // _2E
    u32 bufAddr;          // _30
    u32 tfbb;             // _34
    u32 bfbb;             // _38
    u8 xof;               // _3C
    BOOL isBlack;         // _40
    BOOL is3D;            // _44
    u32 rbufAddr;         // _48
    u32 rtfbb;            // _4C
    u32 rbfbb;            // _50
    VITimingInfo* timing; // _54
} VIPositionInfo;

typedef struct VIRegisterState {
    u8 registerShadows[0xf0];
    VIPositionInfo HorVer;
} VIRegisterState;

extern VIRegisterState lbl_80318D18;

typedef unsigned long long VIFlushMask;

extern volatile VIFlushMask lbl_80338458;

extern inline void VJCalcFbbs(u32 bufAddr, u16 panPosX, u16 panPosY, u8 wordPerLine, int xfbMode, u16 dispPosY, u32* tfbb, u32* bfbb)
{
    u32 bytesPerLine, xoffInWords;
    xoffInWords  = (u32)panPosX / 16;
    bytesPerLine = (u32)wordPerLine * 32;

    *tfbb = bufAddr + xoffInWords * 32 + bytesPerLine * panPosY;
    *bfbb = (xfbMode == 0) ? *tfbb : (*tfbb + bytesPerLine);

    if (dispPosY % 2 == 1) {
        u32 tmp = *tfbb;
        *tfbb   = *bfbb;
        *bfbb   = tmp;
    }

    *tfbb = (*tfbb & 0x3FFFFFFF);
    *bfbb = (*bfbb & 0x3FFFFFFF);
};

/* MKDD setFbbRegs, libs/dolphin/vi/vi.c, CC0-1.0. */
void fn_801CE060(VIPositionInfo* hv, u32* tfbb, u32* bfbb, u32* rtfbb, u32* rbfbb)
{
    u32 shifted;
    volatile u16* regs = (volatile u16*)lbl_80318D18.registerShadows;
    VJCalcFbbs(hv->bufAddr, hv->panPosX, hv->adjPanPosY, hv->wordPerLine, hv->xfbMode, hv->adjDispPosY, tfbb, bfbb);

    if (hv->is3D) {
        VJCalcFbbs(hv->rbufAddr, hv->panPosX, hv->adjPanPosY, hv->wordPerLine, hv->xfbMode, hv->adjDispPosY, rtfbb, rbfbb);
    }

    if ((*tfbb < 16 * 1024 * 1024) && (*bfbb < 16 * 1024 * 1024) && (*rtfbb < 16 * 1024 * 1024) && (*rbfbb < 16 * 1024 * 1024)) {
        shifted = 0;
    } else {
        shifted = 1;
    }

    if (shifted) {
        *tfbb >>= 5;
        *bfbb >>= 5;
        *rtfbb >>= 5;
        *rbfbb >>= 5;
    }

    regs[15] = (u16)(*tfbb & 0xFFFF);
    lbl_80338458 |= (1ull << (63 - 15));

    regs[14] = (u16)((((*tfbb >> 16))) | hv->xof << 8 | shifted << 12);
    lbl_80338458 |= (1ull << (63 - 14));

    regs[19] = (u16)(*bfbb & 0xFFFF);
    lbl_80338458 |= (1ull << (63 - 19));

    regs[18] = (u16)(*bfbb >> 16);
    lbl_80338458 |= (1ull << (63 - 18));

    if (hv->is3D) {
        regs[17] = *rtfbb & 0xffff;
        lbl_80338458 |= (1ull << (63 - 17));

        regs[16] = *rtfbb >> 16;
        lbl_80338458 |= (1ull << (63 - 16));

        regs[21] = *rbfbb & 0xFFFF;
        lbl_80338458 |= (1ull << (63 - 21));

        regs[20] = *rbfbb >> 16;
        lbl_80338458 |= (1ull << (63 - 20));
    }
}



typedef struct VIConfigureMode {
    VITVMode viTVmode;
    u16 fbWidth;
    u16 efbHeight;
    u16 xfbHeight;
    u16 viXOrigin;
    u16 viYOrigin;
    u16 viWidth;
    u16 viHeight;
    u32 xFBmode;
} VIConfigureMode;

extern char lbl_80337E84[5];

extern u32 lbl_80338484;

extern volatile u32 lbl_80338454;

extern s16 lbl_80338450;

extern s16 lbl_80338452;

extern u32 lbl_8033844C;

extern u32 lbl_80338480;

extern void debug_printf(const char*, ...);

extern void debug_panic(const char*, int, const char*, ...);

extern void fn_801CE334(u16, u16, u8, u16, u16, u16, u16, u16, BOOL);

extern void fn_801CE060(VIPositionInfo *, u32 *, u32 *, u32 *, u32 *);

extern volatile u32 lbl_80338460;

extern volatile VIFlushMask lbl_80338468;

extern VITimingInfo *lbl_80338470;

extern u32 lbl_80338474;

extern u32 lbl_80338478;

extern u32 lbl_8033847C;

#pragma push /* context for fn_801CDB5C VIConfigure */
/* MKDD Dolphin vi.c, CC0-1.0. The earlier VISetRegs and getTiming definitions
 * establish the register-shadow and timing-table layout used by VIConfigure.
 * The relinker validates both pools against retail and installs only .text. */
static const char *viConfigureVersion = "<< Dolphin SDK - VI\trelease build: Sep  5 2002 05:33:13 (0x2301) >>";
static volatile u16 viConfigureRegs[59];
static volatile u16 viConfigureShadowRegs[59];
static VIPositionInfo viConfigurePosition;
static VITimingInfo viConfigureTimings[10] = {
    {
        6, 240, 24, 25, 3, 2, 12, 13, 12, 13, 520, 519, 520, 519, 525, 429, 64, 71, 105, 162, 373, 122, 412,
    },
    {
        6, 240, 24, 24, 4, 4, 12, 12, 12, 12, 520, 520, 520, 520, 526, 429, 64, 71, 105, 162, 373, 122, 412,
    },
    {
        5, 287, 35, 36, 1, 0, 13, 12, 11, 10, 619, 618, 617, 620, 625, 432, 64, 75, 106, 172, 380, 133, 420,
    },
    {
        5, 287, 33, 33, 2, 2, 13, 11, 13, 11, 619, 621, 619, 621, 624, 432, 64, 75, 106, 172, 380, 133, 420,
    },
    {
        6, 240, 24, 25, 3, 2, 16, 15, 14, 13, 518, 517, 516, 519, 525, 429, 64, 78, 112, 162, 373, 122, 412,
    },
    {
        6, 240, 24, 24, 4, 4, 16, 14, 16, 14, 518, 520, 518, 520, 526, 429, 64, 78, 112, 162, 373, 122, 412,
    },
    {
        12, 480, 48, 48, 6, 6, 24, 24, 24, 24, 1038, 1038, 1038, 1038, 1050, 429, 64, 71, 105, 162, 373, 122, 412,
    },
    {
        12, 480, 44, 44, 10, 10, 24, 24, 24, 24, 1038, 1038, 1038, 1038, 1050, 429, 64, 71, 105, 168, 379, 122, 412,
    },
    {
        6, 241, 24, 25, 1, 0, 12, 13, 12, 13, 520, 519, 520, 519, 525, 429, 64, 71, 105, 159, 370, 122, 412,
    },
    {
        12, 480, 48, 48, 6, 6, 24, 24, 24, 24, 1038, 1038, 1038, 1038, 1050, 429, 64, 71, 105, 180, 391, 122, 412,
    },
};
static u16 viConfigureTaps[25] = { 496, 476, 430, 372, 297, 219, 142, 70, 12, 226, 203, 192, 196, 207, 222, 236, 252, 8, 15, 19, 19, 15, 12, 8, 1 };

#pragma push
#pragma section code_type ".vi_context"
static inline int viConfigureCountLeadingZeros(VIFlushMask bit)
{
    u32 hi, lo;
    int value;
    hi = (u32)(bit >> 32);
    lo = (u32)(bit & 0xFFFFFFFF);
    value = __cntlzw(hi);
    if (value < 32) {
        return value;
    }
    return (32 + __cntlzw(lo));
}
static inline void viConfigureGetDisplayPosition(u32* hct, u32* vct)
{
    u32 hcount, vcount0, vcount;
    vcount = __VIRegs[(22)] & 0x7FF;
    do {
        vcount0 = vcount;
        hcount = __VIRegs[(23)] & 0x7FF;
        vcount = __VIRegs[(22)] & 0x7FF;
    } while (vcount0 != vcount);
    *hct = hcount;
    *vct = vcount;
}
static inline u32 viConfigureGetHalfLine(void)
{
    u32 hcount, vcount;
    viConfigureGetDisplayPosition(&hcount, &vcount);
    return ((vcount - 1) << 1) + ((hcount - 1) / lbl_80338470->hlw);
}
static inline u32 viConfigureGetFieldEvenOdd() { return (viConfigureGetHalfLine() < lbl_80338470->numHalfLines) ? 1 : 0; }

static BOOL viConfigureSetRegsContext(void)
{
    int regIndex;
    if (!((lbl_80338460 == 1) && (viConfigureGetFieldEvenOdd() == 0))) {
        while (lbl_80338468) {
            regIndex = viConfigureCountLeadingZeros(lbl_80338468);
            __VIRegs[regIndex] = viConfigureShadowRegs[regIndex];
            lbl_80338468 &= ~((1ULL << (63 - (regIndex))));
        }
        lbl_80338460 = 0;
        lbl_80338470 = viConfigurePosition.timing;
        lbl_80338474 = viConfigurePosition.tv;
        lbl_8033847C = lbl_80338478;
        return 1;
    }
    return 0;
}
static VITimingInfo* viConfigureTimingContext(VITVMode mode)
{
    switch (mode) {
    case VI_TVMODE_NTSC_INT:
        return &viConfigureTimings[0];
    case VI_TVMODE_NTSC_DS:
        return &viConfigureTimings[1];
    case VI_TVMODE_PAL_INT:
        return &viConfigureTimings[2];
    case VI_TVMODE_PAL_DS:
        return &viConfigureTimings[3];
    case VI_TVMODE_EURGB60_INT:
        return &viConfigureTimings[0];
    case VI_TVMODE_EURGB60_DS:
        return &viConfigureTimings[1];
    case VI_TVMODE_MPAL_INT:
        return &viConfigureTimings[4];
    case VI_TVMODE_MPAL_DS:
        return &viConfigureTimings[5];
    case VI_TVMODE_NTSC_PROG:
        return &viConfigureTimings[6];
    case VI_TVMODE_NTSC_3D:
        return &viConfigureTimings[7];
    case VI_TVMODE_DEBUG_PAL_INT:
        return &viConfigureTimings[2];
    case VI_TVMODE_DEBUG_PAL_DS:
        return &viConfigureTimings[3];
    case VI_TVMODE_GCA_INT:
        return &viConfigureTimings[8];
    case VI_TVMODE_GCA_PROG:
        return &viConfigureTimings[9];
    }
    return 0;
}
#pragma pop

#define VI_CONFIG_MIN(x, y) ((x) < (y) ? (x) : (y))
#define VI_CONFIG_MAX(x, y) ((x) > (y) ? (x) : (y))
#define VI_CONFIG_CLAMP(low, high, x) ((x) > (high) ? (high) : (x) < (low) ? (low) : (x))
static inline void viConfigureAdjustPosition(u16 acv)
{
    signed long coeff, frac;

    viConfigurePosition.adjDispPosX = (u16)VI_CONFIG_CLAMP(0, 720 - viConfigurePosition.dispSizeX, (s16)viConfigurePosition.dispPosX + lbl_80338450);

    coeff = ((int)viConfigurePosition.xfbMode == 0) ? 2 : 1;
    frac  = viConfigurePosition.dispPosY & 1;

    viConfigurePosition.adjDispPosY = (u16)VI_CONFIG_MAX((s16)viConfigurePosition.dispPosY + lbl_80338452, frac);

    viConfigurePosition.adjDispSizeY = (u16)(viConfigurePosition.dispSizeY + VI_CONFIG_MIN((s16)viConfigurePosition.dispPosY + lbl_80338452 - frac, 0)
                                - VI_CONFIG_MAX((s16)viConfigurePosition.dispPosY + (s16)viConfigurePosition.dispSizeY + lbl_80338452 - ((s16)acv * 2 - frac), 0));

    viConfigurePosition.adjPanPosY = (u16)(viConfigurePosition.panPosY - VI_CONFIG_MIN((s16)viConfigurePosition.dispPosY + lbl_80338452 - frac, 0) / coeff);

    viConfigurePosition.adjPanSizeY = (u16)(viConfigurePosition.panSizeY + VI_CONFIG_MIN((s16)viConfigurePosition.dispPosY + lbl_80338452 - frac, 0) / coeff
                               - VI_CONFIG_MAX((s16)viConfigurePosition.dispPosY + (s16)viConfigurePosition.dispSizeY + lbl_80338452 - ((s16)acv * 2 - frac), 0) / coeff);
}
#undef VI_CONFIG_MIN
#undef VI_CONFIG_MAX
#undef VI_CONFIG_CLAMP
#pragma pop

extern u32 lbl_80338438;

extern BOOL lbl_80338430;

extern void (*lbl_80338444)(u32);

extern void (*lbl_80338448)(u32);

extern const char* lbl_80337E80;

extern void func_801BE1EC(const char* version);

extern void* fn_801C24C8(void);

extern BOOL fn_801C2888(BOOL commit);

extern void OSInitThreadQueue(OSThreadQueue* queue);

typedef void (*VIInitInterruptHandler)(s16 interrupt, OSContext* context);

extern VIInitInterruptHandler fn_801C0D88(s16 interrupt, VIInitInterruptHandler handler);

extern void fn_801CD68C(s16 interrupt, OSContext* context);

extern u32 fn_801C118C(u32 mask);

extern void __VIInit(VITVMode mode);

void fn_801CDB5C(void)
{
    u16 dspCfg;
    u32 value, tv, tvInBootrom;

    if (lbl_80338430) {
        return;
    }

    func_801BE1EC(lbl_80337E80);
    lbl_80338430 = 1;
    lbl_8033844C = 1;

    if (!(__VIRegs[1] & 1)) {
        __VIInit(VI_TVMODE_NTSC_INT);
    }

    lbl_80338434 = 0;
    lbl_80338458 = 0;
    lbl_80338468 = 0;
    lbl_80338454 = 0;
    lbl_80338460 = 0;
    lbl_80338438 = 0;

    __VIRegs[39] = viConfigureTaps[0] | ((viConfigureTaps[1] & 0x3F) << 10);
    __VIRegs[38] = (viConfigureTaps[1] >> 6) | (viConfigureTaps[2] << 4);
    __VIRegs[41] = viConfigureTaps[3] | ((viConfigureTaps[4] & 0x3F) << 10);
    __VIRegs[40] = (viConfigureTaps[4] >> 6) | (viConfigureTaps[5] << 4);
    __VIRegs[43] = viConfigureTaps[6] | ((viConfigureTaps[7] & 0x3F) << 10);
    __VIRegs[42] = (viConfigureTaps[7] >> 6) | (viConfigureTaps[8] << 4);
    __VIRegs[45] = viConfigureTaps[9] | (viConfigureTaps[10] << 8);
    __VIRegs[44] = viConfigureTaps[11] | (viConfigureTaps[12] << 8);
    __VIRegs[47] = viConfigureTaps[13] | (viConfigureTaps[14] << 8);
    __VIRegs[46] = viConfigureTaps[15] | (viConfigureTaps[16] << 8);
    __VIRegs[49] = viConfigureTaps[17] | (viConfigureTaps[18] << 8);
    __VIRegs[48] = viConfigureTaps[19] | (viConfigureTaps[20] << 8);
    __VIRegs[51] = viConfigureTaps[21] | (viConfigureTaps[22] << 8);
    __VIRegs[50] = viConfigureTaps[23] | (viConfigureTaps[24] << 8);
    __VIRegs[56] = 640;
    lbl_80338450 = *(s8 *)((u8 *)fn_801C24C8() + 0x10);
    lbl_80338452 = 0;
    fn_801C2888(0);
    tvInBootrom = *(u32*)0x800000CC;
    dspCfg = __VIRegs[1];

    viConfigurePosition.nonInter = (dspCfg >> 2) & 1;
    viConfigurePosition.tv = (dspCfg & 0x300) >> 8;

    if ((tvInBootrom == 1) && (viConfigurePosition.tv == 0)) {
        viConfigurePosition.tv = 5;
    }

    tv = (viConfigurePosition.tv == 3) ? 0 : viConfigurePosition.tv;
    viConfigurePosition.timing = fn_801CD8BC((VITVMode)((tv << 2) + viConfigurePosition.nonInter));
    viConfigureRegs[1] = dspCfg;

    lbl_80338470 = viConfigurePosition.timing;
    lbl_80338474 = viConfigurePosition.tv;

    viConfigurePosition.dispSizeX = 640;
    viConfigurePosition.dispSizeY = (u16)(lbl_80338470->acv * 2);
    viConfigurePosition.dispPosX = (u16)((720 - viConfigurePosition.dispSizeX) / 2);
    viConfigurePosition.dispPosY = 0;

    viConfigureAdjustPosition(lbl_80338470->acv);

    viConfigurePosition.fbSizeX = 640;
    viConfigurePosition.fbSizeY = (u16)(lbl_80338470->acv * 2);
    viConfigurePosition.panPosX = 0;
    viConfigurePosition.panPosY = 0;
    viConfigurePosition.panSizeX = 640;
    viConfigurePosition.panSizeY = (u16)(lbl_80338470->acv * 2);
    viConfigurePosition.xfbMode = 0;
    viConfigurePosition.wordPerLine = 40;
    viConfigurePosition.std = 40;
    viConfigurePosition.wpl = 40;
    viConfigurePosition.xof = 0;
    viConfigurePosition.isBlack = 1;
    viConfigurePosition.is3D = 0;

    OSInitThreadQueue(&lbl_8033843C);

    value = __VIRegs[24];
    value = (u16)(value & ~0x8000);
    __VIRegs[24] = (u16)value;

    value = __VIRegs[26];
    value = (u16)(value & ~0x8000);
    __VIRegs[26] = (u16)value;

    lbl_80338444 = 0;
    lbl_80338448 = 0;

    fn_801C0D88(24, fn_801CD68C);
    fn_801C118C(0x80);
}

#pragma push /* VIConfigure context */
static inline void viConfigureSetInterruptRegs(VITimingInfo* tm)
{
    u16 vct, hct, borrow;
    vct = (u16)(tm->numHalfLines / 2);
    borrow = (u16)(tm->numHalfLines % 2);
    hct = (u16)((borrow) ? tm->hlw : (u16)0);
    vct++;
    hct++;
    viConfigureRegs[(25)] = (u16)hct;
    lbl_80338458 |= (1ull << (63 - ((25))));
    viConfigureRegs[(24)] = (u16)((((u32)(vct))) | (((u32)(1)) << 12) | (((u32)(0)) << 15));
    lbl_80338458 |= (1ull << (63 - ((24))));
}
static inline void viConfigureSetPicConfig(u16 fbSizeX, int xfbMode, u16 panPosX, u16 panSizeX, u8* wordPerLine, u8* std, u8* wpl, u8* xof)
{
    *wordPerLine = (u8)((fbSizeX + 15) / 16);
    *std = (u8)((xfbMode == 0) ? *wordPerLine : (u8)(2 * *wordPerLine));
    *xof = (u8)(panPosX % 16);
    *wpl = (u8)((*xof + panSizeX + 15) / 16);
    viConfigureRegs[(36)] = (u16)((((u32)(*std))) | (((u32)(*wpl)) << 8));
    lbl_80338458 |= (1ull << (63 - ((36))));
}
static inline void viConfigureSetBBIntervalRegs(VITimingInfo* tm)
{
    u16 val;
    val = (u16)((((u32)(tm->bs1))) | (((u32)(tm->be1)) << 5));
    viConfigureRegs[(11)] = val;
    lbl_80338458 |= (1ull << (63 - ((11))));
    val = (u16)((((u32)(tm->bs3))) | (((u32)(tm->be3)) << 5));
    viConfigureRegs[(10)] = val;
    lbl_80338458 |= (1ull << (63 - ((10))));
    val = (u16)((((u32)(tm->bs2))) | (((u32)(tm->be2)) << 5));
    viConfigureRegs[(13)] = val;
    lbl_80338458 |= (1ull << (63 - ((13))));
    val = (u16)((((u32)(tm->bs4))) | (((u32)(tm->be4)) << 5));
    viConfigureRegs[(12)] = val;
    lbl_80338458 |= (1ull << (63 - ((12))));
}
static inline void viConfigureSetScalingRegs(u16 panSizeX, u16 dispSizeX, BOOL is3D)
{
    u32 scale;
    panSizeX = (u16)(is3D ? panSizeX * 2 : panSizeX);
    if (panSizeX < dispSizeX) {
        scale = (256 * (u32)panSizeX + (u32)dispSizeX - 1) / (u32)dispSizeX;
        viConfigureRegs[(37)] = (u16)((((u32)(scale))) | (((u32)(1)) << 12));
        lbl_80338458 |= (1ull << (63 - ((37))));
        viConfigureRegs[(56)] = (u16)((((u32)(panSizeX))));
        lbl_80338458 |= (1ull << (63 - ((56))));
    } else {
        viConfigureRegs[(37)] = (u16)((((u32)(256))) | (((u32)(0)) << 12));
        lbl_80338458 |= (1ull << (63 - ((37))));
    }
}
static inline void viConfigureSetHorizontalRegs(VITimingInfo* tm, u16 dispPosX, u16 dispSizeX)
{
    u32 hbe, hbs, hbeLo, hbeHi;
    viConfigureRegs[(3)] = (u16)tm->hlw;
    lbl_80338458 |= (1ull << (63 - ((3))));
    viConfigureRegs[(2)] = (u16)(tm->hce | tm->hcs << 8);
    lbl_80338458 |= (1ull << (63 - ((2))));
    hbe = (u32)(tm->hbe640 - 40 + dispPosX);
    hbs = (u32)(tm->hbs640 + 40 + dispPosX - (720 - dispSizeX));
    hbeLo = hbe & ((1 << (9)) - 1);
    hbeHi = hbe >> 9;
    viConfigureRegs[(5)] = (u16)(tm->hsy | hbeLo << 7);
    lbl_80338458 |= (1ull << (63 - ((5))));
    viConfigureRegs[(4)] = (u16)(hbeHi | hbs << 1);
    lbl_80338458 |= (1ull << (63 - ((4))));
}
static inline void viConfigurePrintDebugPalCaution(void)
{

    if (lbl_80338484 == 0) {
        lbl_80338484 = 1;
        debug_printf("***************************************\n");
        debug_printf(" ! ! ! C A U T I O N ! ! !             \n");
        debug_printf("This TV format \"DEBUG_PAL\" is only for \n");
        debug_printf("temporary solution until PAL DAC board \n");
        debug_printf("is available. Please do NOT use this   \n");
        debug_printf("mode in real games!!!                  \n");
        debug_printf("***************************************\n");
    }
}
#define VI_CONFIG_MODE ((const VIConfigureMode *)mode)
void VIConfigure(void *mode)
{
    VITimingInfo* tm;
    u32 regDspCfg;
    BOOL enabled;
    u32 newNonInter, tvInBootrom, tvInGame;
    enabled = fn_801C0D3C();
    newNonInter = (u32)VI_CONFIG_MODE->viTVmode & 3;
    if (viConfigurePosition.nonInter != newNonInter) {
        lbl_80338454 = 1;
        viConfigurePosition.nonInter = newNonInter;
    }
    tvInGame = (u32)VI_CONFIG_MODE->viTVmode >> 2;
    tvInBootrom = *(u32*)((void *)((u32)(0xCC) + (0x8000 << 16)));
    if (tvInGame == 4) {
        viConfigurePrintDebugPalCaution();
    }
    switch (tvInBootrom) {
    case 2:
    case 0:
    case 6:
        if (tvInGame == 0 || tvInGame == 2 || tvInGame == 6) {
            break;
        }
        goto panic;
    case 1:
    case 5:
        if (tvInGame == 1 || tvInGame == 5) {
            break;
        }
    default:
    panic:
        debug_panic(lbl_80337E84, 1884, "VIConfigure(): Tried to change mode from (%d) to (%d), which is forbidden\n", tvInBootrom, tvInGame);
    }
    if ((tvInGame == 0) || (tvInGame == 2)) {
        viConfigurePosition.tv = tvInBootrom;
    } else {
        viConfigurePosition.tv = tvInGame;
    }
    viConfigurePosition.dispPosX = VI_CONFIG_MODE->viXOrigin;
    viConfigurePosition.dispPosY = (u16)((viConfigurePosition.nonInter == 1) ? (u16)(VI_CONFIG_MODE->viYOrigin * 2) : VI_CONFIG_MODE->viYOrigin);
    viConfigurePosition.dispSizeX = VI_CONFIG_MODE->viWidth;
    viConfigurePosition.fbSizeX = VI_CONFIG_MODE->fbWidth;
    viConfigurePosition.fbSizeY = VI_CONFIG_MODE->xfbHeight;
    viConfigurePosition.xfbMode = VI_CONFIG_MODE->xFBmode;
    viConfigurePosition.panSizeX = viConfigurePosition.fbSizeX;
    viConfigurePosition.panSizeY = viConfigurePosition.fbSizeY;
    viConfigurePosition.panPosX = 0;
    viConfigurePosition.panPosY = 0;
    viConfigurePosition.dispSizeY = (u16)((viConfigurePosition.nonInter == 2) ? viConfigurePosition.panSizeY
                             : (viConfigurePosition.nonInter == 3) ? viConfigurePosition.panSizeY
                             : ((int)viConfigurePosition.xfbMode == 0) ? (u16)(2 * viConfigurePosition.panSizeY)
                                                                 : viConfigurePosition.panSizeY);
    viConfigurePosition.is3D = (viConfigurePosition.nonInter == 3) ? 1 : 0;
    tm = fn_801CD8BC((VITVMode)(((viConfigurePosition.tv) << 2) + (viConfigurePosition.nonInter)));
    viConfigurePosition.timing = tm;
    viConfigureAdjustPosition(tm->acv);
    if (lbl_8033844C == 0) {
        viConfigurePosition.tv = 3;
    }
    viConfigureSetInterruptRegs(tm);
    regDspCfg = viConfigureRegs[(1)];
    if ((viConfigurePosition.nonInter == 2) || (viConfigurePosition.nonInter == 3)) {
        regDspCfg = (((u32)(regDspCfg)) & ~0x00000004) | (((u32)(1)) << 2);
    } else {
        regDspCfg = (((u32)(regDspCfg)) & ~0x00000004) | (((u32)(viConfigurePosition.nonInter & 1)) << 2);
    }
    regDspCfg = (((u32)(regDspCfg)) & ~0x00000008) | (((u32)(viConfigurePosition.is3D)) << 3);
    if ((viConfigurePosition.tv == 4) || (viConfigurePosition.tv == 5) || (viConfigurePosition.tv == 6)) {
        regDspCfg = (((u32)(regDspCfg)) & ~0x00000300);
    } else {
        regDspCfg = (((u32)(regDspCfg)) & ~0x00000300) | (((u32)(viConfigurePosition.tv)) << 8);
    }
    viConfigureRegs[(1)] = (u16)regDspCfg;
    lbl_80338458 |= (1ull << (63 - (0x01)));
    regDspCfg = viConfigureRegs[(54)];
    if (VI_CONFIG_MODE->viTVmode == VI_TVMODE_NTSC_PROG || VI_CONFIG_MODE->viTVmode == VI_TVMODE_NTSC_3D || VI_CONFIG_MODE->viTVmode == VI_TVMODE_GCA_PROG) {
        regDspCfg = (u32)(regDspCfg & ~0x1) | 1;
    } else {
        regDspCfg = (u32)(regDspCfg & ~0x1);
    }
    viConfigureRegs[(54)] = (u16)regDspCfg;
    lbl_80338458 |= 0x200;
    viConfigureSetScalingRegs(viConfigurePosition.panSizeX, viConfigurePosition.dispSizeX, viConfigurePosition.is3D);
    viConfigureSetHorizontalRegs(tm, viConfigurePosition.adjDispPosX, viConfigurePosition.dispSizeX);
    viConfigureSetBBIntervalRegs(tm);
    viConfigureSetPicConfig(viConfigurePosition.fbSizeX, viConfigurePosition.xfbMode, viConfigurePosition.panPosX, viConfigurePosition.panSizeX, &viConfigurePosition.wordPerLine, &viConfigurePosition.std, &viConfigurePosition.wpl,
                 &viConfigurePosition.xof);
    if (lbl_80338480) {
        fn_801CE060(&viConfigurePosition, &viConfigurePosition.tfbb, &viConfigurePosition.bfbb, &viConfigurePosition.rtfbb, &viConfigurePosition.rbfbb);
    }
    fn_801CE334(viConfigurePosition.adjDispPosY, viConfigurePosition.adjDispSizeY, tm->equ, tm->acv, tm->prbOdd, tm->prbEven, tm->psbOdd, tm->psbEven,
                    viConfigurePosition.isBlack);
    fn_801C0D64(enabled);
#undef VI_CONFIG_MODE
}
#pragma pop

extern volatile u32 lbl_80338454;

extern volatile u32 lbl_80338460;

extern volatile VIFlushMask lbl_80338468;

extern u32 lbl_80338438;

extern u32 lbl_80338478;

extern VIFlushMask fn_801B316C(VIFlushMask value, int shift);

extern VIFlushMask fn_801B3174(u32 high, u32 low, int shift);

extern inline int VIFlushCountLeadingZeroes(VIFlushMask bit)
{
    u32 hi, lo;
    int value;
    hi = (u32)fn_801B316C(bit, 32);
    lo = (u32)(bit & 0xFFFFFFFF);
    value = __cntlzw(hi);
    if (value < 32) {
        return value;
    }
    return 32 + __cntlzw(lo);
};

/* VIFlush — MKDD libs/dolphin/vi/vi.c, CC0-1.0.
 * The runtime shift thunks use r3:r4 for high:low and r5 for the count. */
void fn_801CECFC(void)
{
    BOOL enabled;
    s32 regIndex;
    u32 val;
    VIRegisterState* state = &lbl_80318D18;

    enabled = fn_801C0D3C();
    lbl_80338460 |= lbl_80338454;
    lbl_80338454 = 0;
    lbl_80338468 |= lbl_80338458;
    while (lbl_80338458) {
        regIndex = VIFlushCountLeadingZeroes(lbl_80338458);
        ((u16*)(state->registerShadows + 0x78))[regIndex] =
            ((u16*)state->registerShadows)[regIndex];
        lbl_80338458 &= ~(fn_801B3174(0, 1, 63 - regIndex));
    }
    lbl_80338438 = 1;
    lbl_80338478 = state->HorVer.bufAddr;
    fn_801C0D64(enabled);
}

extern u32 lbl_80338480;

extern void fn_801CE060(VIPositionInfo* hv, u32* tfbb, u32* bfbb,
                        u32* rtfbb, u32* rbfbb);

/* VISetNextFrameBuffer — MKDD libs/dolphin/vi/vi.c, CC0-1.0. */
void fn_801CEE2C(void* fb)
{
    VIRegisterState* state = &lbl_80318D18;
    BOOL enabled = fn_801C0D3C();
    state->HorVer.bufAddr = (u32)fb;
    lbl_80338480 = 1;
    fn_801CE060(&state->HorVer, &state->HorVer.tfbb,
                &state->HorVer.bfbb, &state->HorVer.rtfbb,
                &state->HorVer.rbfbb);
    fn_801C0D64(enabled);
}

extern void fn_801CE334(u16 dispPosY, u16 dispSizeY, u8 equ, u16 acv,
                        u16 prbOdd, u16 prbEven, u16 psbOdd, u16 psbEven,
                        BOOL black);

/* VISetBlack — MKDD libs/dolphin/vi/vi.c, CC0-1.0. */
void fn_801CEE98(BOOL isBlack)
{
    VIRegisterState* state = &lbl_80318D18;
    int interrupt;
    VITimingInfo* tm;

    interrupt = fn_801C0D3C();
    state->HorVer.isBlack = isBlack;
    tm = state->HorVer.timing;
    fn_801CE334(state->HorVer.adjDispPosY, state->HorVer.dispSizeY,
               tm->equ, tm->acv, tm->prbOdd, tm->prbEven,
               tm->psbOdd, tm->psbEven, state->HorVer.isBlack);
    fn_801C0D64(interrupt);
}

unsigned int fn_801CEF14(void)
{
    extern volatile unsigned int lbl_80338434;
    return lbl_80338434;
}

extern VITimingInfo* lbl_80338470;

BOOL fn_801CEF1C(void)
{
    u32 counts[3];
    u32 hcount;

    counts[0] = __VIRegs[22] & 0x7ff;
    do {
        hcount = __VIRegs[23] & 0x7ff;
        counts[1] = counts[0];
        counts[0] = __VIRegs[22] & 0x7ff;
    } while (counts[1] != counts[0]);
    counts[2] = ((counts[0] - 1) << 1) + (hcount - 1) / lbl_80338470->hlw;
    if (counts[2] < lbl_80338470->numHalfLines) {
        return 1;
    } else {
        return 0;
    }
}

u32 fn_801CEF84(void)
{
    extern VIPositionInfo lbl_80318E08;
    BOOL enabled;
    BOOL field;
    u32 counts[3];
    u32 hcount;

    enabled = fn_801C0D3C();
    counts[0] = __VIRegs[22] & 0x7ff;
    do {
        hcount = __VIRegs[23] & 0x7ff;
        counts[1] = counts[0];
        counts[0] = __VIRegs[22] & 0x7ff;
    } while (counts[1] != counts[0]);
    counts[2] = ((counts[0] - 1) << 1) + (hcount - 1) / lbl_80338470->hlw;
    if (counts[2] < lbl_80338470->numHalfLines) {
        field = 1;
    } else {
        field = 0;
    }
    fn_801C0D64(enabled);
    return (field ^ 1) ^ (lbl_80318E08.adjDispPosY & 1);
}

/* VIGetCurrentLine and counter logic adapted from MKDD libs/dolphin/vi/vi.c
 * (CC0-1.0); reference snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 */
static inline unsigned long fn_801CF02C_HalfLine(void)
{
    unsigned long hcount, vcount0, vcount;
    vcount = __VIRegs[22] & 0x7ff;
    do {
        vcount0 = vcount;
        hcount = __VIRegs[23] & 0x7ff;
        vcount = __VIRegs[22] & 0x7ff;
    } while (vcount0 != vcount);
    return ((vcount - 1) << 1) + ((hcount - 1) / lbl_80338470->hlw);
}

unsigned long fn_801CF02C(void)
{
    unsigned long line;
    VITimingInfo* tm;
    int enabled;

    tm = lbl_80338470;
    enabled = fn_801C0D3C();
    line = fn_801CF02C_HalfLine();
    fn_801C0D64(enabled);
    if (line >= tm->numHalfLines) {
        line -= tm->numHalfLines;
    }
    return line >> 1;
}

extern u32 lbl_80338474;

u32 fn_801CF0C4(void)
{
    u32 fmt;
    int interrupt;

    interrupt = fn_801C0D3C();
    switch (lbl_80338474) {
    case 0:
    case 3:
    case 6:
        fmt = 0;
        break;
    case 1:
    case 4:
        fmt = 1;
        break;
    case 5:
    case 2:
        fmt = lbl_80338474;
        break;
    }
    fn_801C0D64(interrupt);
    return fmt;
}

/* PADClamp — MKDD libs/dolphin/pad/Padclamp.c (CC0-1.0). */
typedef struct PADClampRegion {
    u8 minTrigger;
    u8 maxTrigger;
    s8 minStick;
    s8 maxStick;
    s8 xyStick;
    s8 minSubstick;
    s8 maxSubstick;
    s8 xySubstick;
    s8 radStick;
    s8 radSubstick;
} PADClampRegion;

extern const PADClampRegion lbl_8020E350;

extern void ClampStick(s8 *px, s8 *py, s8 max, s8 xy, s8 min);

extern inline void SDKPadClampTrigger(u8 *trigger, u8 min, u8 max)
{
    if (*trigger <= min) {
        *trigger = 0;
        return;
    } else {
        if (max < *trigger) {
            *trigger = max;
        }
        *trigger -= min;
    }
};

void fn_801CF298(PADStatus *status)
{
    int i;
    for (i = 0; i < 4; i++, status++) {
        if (status->err != 0) {
            continue;
        }
        ClampStick(&status->stickX, &status->stickY,
                   lbl_8020E350.maxStick, lbl_8020E350.xyStick,
                   lbl_8020E350.minStick);
        ClampStick(&status->substickX, &status->substickY,
                   lbl_8020E350.maxSubstick, lbl_8020E350.xySubstick,
                   lbl_8020E350.minSubstick);
        SDKPadClampTrigger(&status->triggerLeft,
                           lbl_8020E350.minTrigger, lbl_8020E350.maxTrigger);
        SDKPadClampTrigger(&status->triggerRight,
                           lbl_8020E350.minTrigger, lbl_8020E350.maxTrigger);
    }
}



extern signed long lbl_80337E94;

extern u32 lbl_80337E9C;

extern u32 lbl_8033848C;

extern unsigned long lbl_80338490;

typedef struct PADOriginStorage {
    PADStatus origin[4];
    u32 probe[4];
    u8 reserved[0x30];
} PADOriginStorage;

extern u32 lbl_80318E60[4];
extern PADOriginStorage lbl_80318E70;

extern void fn_801CF3AC(s32 chan);

extern BOOL fn_801C7950(s32 chan, void* data);

extern void SISetCommand(signed long chan, unsigned long command);

extern unsigned long fn_801C7774(unsigned long mask);

extern void* memset_like(void* data, int value, unsigned long size);

extern void fn_801CF7AC(s32 chan, u32 type);

extern u32 fn_801C8068(s32 chan, void (*callback)(s32, u32));

extern inline void fn_801CF550_Enable(s32 chan)
{
    u32 cmd;
    u32 chanBit;
    u32 data[2];
    chanBit = 0x80000000u >> chan;
    lbl_8033848C |= chanBit;
    fn_801C7950(chan, &data);
    cmd = lbl_80337E9C | 0x00400000u;
    SISetCommand(chan, cmd);
    fn_801C7774(lbl_8033848C);
};

extern inline void fn_801CF550_Reset(void)
{
    u32 chanBit;
    lbl_80337E94 = __cntlzw(lbl_80338490);
    if (lbl_80337E94 != 32) {
        chanBit = 0x80000000u >> lbl_80337E94;
        lbl_80338490 &= ~chanBit;
        memset_like(&lbl_80318E70.origin[lbl_80337E94], 0, sizeof(PADStatus));
        fn_801C8068(lbl_80337E94, fn_801CF7AC);
    }
};

void fn_801CF550(s32 chan, u32 error, OSContext* context)
{
    if (!(error & 0xf)) {
        fn_801CF3AC(lbl_80337E94);
        fn_801CF550_Enable(lbl_80337E94);
    }
    fn_801CF550_Reset();
}

/* PADOriginUpdateCallback and its inlined PADDisable operation.
 * zeldaret/tww Pad.c, CC0-1.0, revision
 * 8b93b372dc8e841f12ddfb7e0215626f62b05417.
 */
extern u32 lbl_8033848C;

extern u32 lbl_80338498;

extern u32 lbl_8033849C;

extern u32 lbl_803384A0;

extern void fn_801CF3AC(s32 chan);

extern u32 fn_801C7810(u32 mask);

extern void fn_801C2CC0(signed long chan, u16 id);

extern inline void fn_801CF614_Disable(s32 chan)
{
    BOOL enabled;
    u32 chanBit;
    enabled = fn_801C0D3C();
    chanBit = 0x80000000u >> chan;
    fn_801C7810(chanBit);
    lbl_8033848C &= ~chanBit;
    lbl_80338498 &= ~chanBit;
    lbl_8033849C &= ~chanBit;
    lbl_803384A0 &= ~chanBit;
    fn_801C2CC0(chan, 0);
    fn_801C0D64(enabled);
};

void fn_801CF614(s32 chan, u32 error, OSContext* context)
{
    if (!(lbl_8033848C & (0x80000000u >> chan)))
        return;
    if (!(error & 0xf))
        fn_801CF3AC(chan);
    if (error & 8)
        fn_801CF614_Disable(chan);
}

void fn_801CF6D4(s32 chan, u32 error, OSContext* context)
{
    if (!(error & 0xf)) {
        fn_801CF550_Enable(lbl_80337E94);
        lbl_80338498 |= 0x80000000u >> lbl_80337E94;
    }
    fn_801CF550_Reset();
}

extern u32 lbl_80338494;
extern u32 lbl_80337EA0;
extern u32 lbl_80337EA8;
extern u32 lbl_80337EAC;
extern BOOL fn_801C7AA0(s32 chan, void* output, u32 outputBytes, void* input,
                       u32 inputBytes, void (*callback)(s32, u32, OSContext*), signed long long time);
extern void fn_801CF550(s32 chan, u32 error, OSContext* context);
extern void fn_801CF6D4(s32 chan, u32 error, OSContext* context);

#pragma push /* fn_801CF7AC context */
/* Isolated MWCC BSS array [4]. */
static u32 *const PadType = lbl_80318E60;
/* Isolated MWCC BSS array [4]. */
static PADStatus *const PadOrigin = lbl_80318E70.origin;
/* Isolated MWCC BSS array [4]. */
static u32 *const PadProbe = lbl_80318E70.probe;

static inline void SDKPadStaticReset(void)
{
    unsigned long chanBit;
    lbl_80337E94 = __cntlzw(lbl_80338490);
    if (lbl_80337E94 != 32) {
        chanBit = 0x80000000u >> lbl_80337E94;
        lbl_80338490 &= ~chanBit;
        memset_like(&PadOrigin[lbl_80337E94], 0, sizeof(PADStatus));
        fn_801C8068(lbl_80337E94, fn_801CF7AC);
    }
}

void fn_801CF7AC(s32 chan, u32 type)
{
    unsigned long chanBit;
    u32 recalibrate;
    BOOL rc = 1;
    u32 error;

    chanBit = 0x80000000u >> lbl_80337E94;
    error = type & 0xFF;
    recalibrate = lbl_80338494 & chanBit;
    lbl_80338494 &= ~chanBit;
    if (error & 0xF) {
        SDKPadStaticReset();
        return;
    }
    type &= ~0xFF;
    PadType[lbl_80337E94] = type;
    if ((type & 0x18000000u) != 0x08000000u || !(type & 0x01000000u)) {
        SDKPadStaticReset();
        return;
    }
    if (lbl_80337EA0 < 2) {
        fn_801CF550_Enable(lbl_80337E94);
        SDKPadStaticReset();
        return;
    }
    if (!(type & 0x80000000u) || (type & 0x04000000u)) {
        if (recalibrate) {
            rc = fn_801C7AA0(lbl_80337E94, &lbl_80337EAC, 3,
                &PadOrigin[lbl_80337E94], 10, fn_801CF550, 0);
        } else {
            rc = fn_801C7AA0(lbl_80337E94, &lbl_80337EA8, 1,
                &PadOrigin[lbl_80337E94], 10, fn_801CF550, 0);
        }
    } else if ((type & 0x00100000u) && !(type & 0x00080000u) && !(type & 0x00040000u)) {
        if (type & 0x40000000u) {
            rc = fn_801C7AA0(lbl_80337E94, &lbl_80337EA8, 1,
                &PadOrigin[lbl_80337E94], 10, fn_801CF550, 0);
        } else {
            rc = fn_801C7AA0(lbl_80337E94, &PadProbe[lbl_80337E94], 3,
                &PadOrigin[lbl_80337E94], 8, fn_801CF6D4, 0);
        }
    }
    if (!rc) {
        lbl_803384A0 |= chanBit;
        SDKPadStaticReset();
        return;
    }
}
#pragma pop

/* PADReceiveCheckCallback: original SDK variant without BarrelBits. */
extern u32 lbl_80337EA8;
extern void fn_801CF614(s32 chan, u32 error, OSContext* context);
extern BOOL fn_801C7AA0(s32 chan, void* output, u32 outputBytes,
                       void* input, u32 inputBytes,
                       void (*callback)(s32, u32, OSContext*), signed long long time);

void fn_801CFAD8(s32 chan, u32 type)
{
    u32 error;
    u32 chanBit;

    chanBit = 0x80000000u >> chan;
    if (!(lbl_8033848C & chanBit)) {
        return;
    }
    error = type & 0xFF;
    type &= ~0xFF;
    lbl_80338498 &= ~chanBit;
    lbl_8033849C &= ~chanBit;
    if (!(error & 0xF) && (type & 0x80000000u) &&
        (type & 0x00100000u) && (type & 0x40000000u) &&
        !(type & 0x04000000u) && !(type & 0x00080000u) &&
        !(type & 0x00040000u)) {
        fn_801C7AA0(chan, &lbl_80337EA8, 1, &lbl_80318E70.origin[chan], 10,
                     fn_801CF614, 0);
    } else {
        fn_801CF614_Disable(chan);
    }
}

extern u32 lbl_80337EA0;

extern u32 lbl_80338494;

/* PADReset: queued channel reset with interrupts disabled. */
BOOL fn_801CFC0C(u32 mask)
{
    BOOL enabled;
    u32 bits;

    enabled = fn_801C0D3C();
    mask |= lbl_803384A0;
    lbl_803384A0 = 0;
    mask &= ~(lbl_80338498 | lbl_8033849C);
    lbl_80338490 |= mask;
    bits = lbl_80338490 & lbl_8033848C;
    lbl_8033848C &= ~mask;
    if (lbl_80337EA0 == 4) {
        lbl_80338494 |= mask;
    }
    fn_801C7810(bits);
    if (lbl_80337E94 == 32) {
        fn_801CF550_Reset();
    }
    fn_801C0D64(enabled);
    return 1;
}

extern u8 PADFlagByte : 0x800030E3;

/* PADRecalibrate: request reset and recalibration unless disabled. */
BOOL fn_801CFD0C(u32 mask)
{
    u32 bits;
    BOOL enabled;

    enabled = fn_801C0D3C();
    mask |= lbl_803384A0;
    lbl_803384A0 = 0;
    mask &= ~(lbl_80338498 | lbl_8033849C);
    lbl_80338490 |= mask;
    bits = lbl_80338490 & lbl_8033848C;
    lbl_8033848C &= ~mask;
    if (!(PADFlagByte & 0x40)) {
        lbl_80338494 |= mask;
    }
    fn_801C7810(bits);
    if (lbl_80337E94 == 32) {
        fn_801CF550_Reset();
    }
    fn_801C0D64(enabled);
    return 1;
}

/* PADInit, reconstructed from the original September 2002 SDK variant.
 * Reference: MKDD Pad.c, CC0-1.0; no BarrelBits in this revision. */
extern BOOL lbl_80338488;
extern const char *lbl_80337E90;
extern u32 lbl_803384B0;
extern u32 lbl_80338340;
extern void func_801BE1EC(const char *version);
extern void fn_801D0498(u32 spec);
extern OSTime fn_801C3FC0(void);
extern OSTime fn_801B317C(OSTime value, int shift);
extern u16 PADWirelessFixMode : 0x800030E0;
struct SDKResetFunctionInfo;
extern struct SDKResetFunctionInfo lbl_8024EC70;
extern void OSRegisterResetFunction(struct SDKResetFunctionInfo *info);
extern void fn_801C8288(void);

#pragma push /* fn_801CFE10 context */
/* Isolated MWCC BSS array [4]. */
static u32 *const PADInitType = lbl_80318E60;
/* Isolated MWCC BSS array [4]. */
static PADStatus *const PADInitOrigin = lbl_80318E70.origin;
/* Isolated MWCC BSS array [4]. */
static u32 *const PADInitProbe = lbl_80318E70.probe;
BOOL fn_801CFE10(void)
{
    s32 chan;
    long enabled;
    unsigned int mask;

    if (lbl_80338488) {
        return 1;
    }
    func_801BE1EC(lbl_80337E90);
    if (lbl_803384B0) {
        fn_801D0498(lbl_803384B0);
    }
    lbl_80338488 = 1;
    if (lbl_80338340 != 0) {
        OSTime time = fn_801C3FC0();
        PADWirelessFixMode = (u16)((((time >> 48) & 0xffff) +
            (((time >> 32) & 0xffff) +
             ((time & 0xffff) + ((time >> 16) & 0xffff)))) & 0x3fffu);
        lbl_80338494 = 0xf0000000;
    }
    for (chan = 0; chan < 4; ++chan) {
        PADInitProbe[chan] = (0x4d << 24) | (chan << 22) |
            ((PADWirelessFixMode & 0x3fffu) << 8);
    }
    fn_801C8288();
    OSRegisterResetFunction(&lbl_8024EC70);
    {

        u32 bits;
        mask = 0xf0000000;
        enabled = fn_801C0D3C();
        mask |= lbl_803384A0;
        lbl_803384A0 = 0;
        mask &= ~(lbl_80338498 | lbl_8033849C);
        lbl_80338490 |= mask;
        bits = lbl_80338490 & lbl_8033848C;
        lbl_8033848C &= ~mask;
        if (lbl_80337EA0 == 4) {
            lbl_80338494 |= mask;
        }
        fn_801C7810(bits);
        if (lbl_80337E94 == 32) {
            unsigned int chanBit;
            unsigned int pending = lbl_80338490;
            lbl_80337E94 = __cntlzw(pending);
            if (lbl_80337E94 != 32) {
                chanBit = 0x80000000ul >> lbl_80337E94;
                lbl_80338490 = pending & ~chanBit;
                memset_like(&PADInitOrigin[lbl_80337E94], 0, sizeof(PADStatus));
                fn_801C8068(lbl_80337E94, fn_801CF7AC);
            }
        }
        fn_801C0D64(enabled);
        return 1;
    }
}
#pragma pop

extern BOOL fn_801C6AD4(signed long chan);

extern unsigned long fn_801C7668(signed long chan);

extern unsigned long fn_801C7EA4(signed long chan);

extern void (*lbl_80337EA4)(s32, PADStatus *, u32[2]);

extern void fn_801CFAD8(s32 chan, u32 type);

extern inline void fn_801D0028_DoReset(void)
{
    unsigned long chanBit;
    lbl_80337E94 = __cntlzw(lbl_80338490);
    if (lbl_80337E94 != 32) {
        chanBit = 0x80000000u >> lbl_80337E94;
        lbl_80338490 &= ~chanBit;
        memset_like(&lbl_80318E70.origin[lbl_80337E94], 0, sizeof(PADStatus));
        fn_801C8068(lbl_80337E94, fn_801CF7AC);
    }
};

extern inline BOOL fn_801D0028_Reset(u32 mask)
{
    BOOL enabled;
    u32 bits;

    enabled = fn_801C0D3C();
    mask |= lbl_803384A0;
    lbl_803384A0 = 0;
    mask &= ~(lbl_80338498 | lbl_8033849C);
    lbl_80338490 |= mask;
    bits = lbl_80338490 & lbl_8033848C;
    lbl_8033848C &= ~mask;
    if (lbl_80337EA0 == 4) {
        lbl_80338494 |= mask;
    }
    fn_801C7810(bits);
    if (lbl_80337E94 == 32) {
        fn_801D0028_DoReset();
    }
    fn_801C0D64(enabled);
    return 1;
}
;

/* PADRead — adapted from the preserved MKDD Pad.c, CC0-1.0.
 * Reset helpers above retain the original inlined operations and scalar types.
 */
u32 fn_801D0028(PADStatus *status)
{
    BOOL enabled;
    s32 chan;
    u32 data[2];
    u32 chanBit;
    u32 sr;
    int chanShift;
    u32 motor;

    enabled = fn_801C0D3C();

    motor = 0;
    for (chan = 0; chan < 4; chan++, status++)
    {
        chanBit = 0x80000000u >> chan;
        chanShift = 8 * (4 - 1 - chan);

        if (lbl_803384A0 & chanBit)
        {
            fn_801D0028_Reset(0);
            status->err = -2;
            memset_like(status, 0, 10);
            continue;
        }

        if ((lbl_80338490 & chanBit) || lbl_80337E94 == chan)
        {
            status->err = -2;
            memset_like(status, 0, 10);
            continue;
        }

        if (!(lbl_8033848C & chanBit))
        {
            status->err = (s8)-1;
            memset_like(status, 0, 10);
            continue;
        }

        if (fn_801C6AD4(chan))
        {
            status->err = -3;
            memset_like(status, 0, 10);
            continue;
        }

        sr = fn_801C7668(chan);
        if (sr & 8)
        {
            fn_801C7950(chan, data);

            if (lbl_80338498 & chanBit)
            {
                status->err = (s8)0;
                memset_like(status, 0, 10);

                if (!(lbl_8033849C & chanBit))
                {
                    lbl_8033849C |= chanBit;
                    fn_801C8068(chan, fn_801CFAD8);
                }
                continue;
            }

            fn_801CF614_Disable(chan);

            status->err = (s8)-1;
            memset_like(status, 0, 10);
            continue;
        }

        if (!(fn_801C7EA4(chan) & 0x20000000u))
        {
            motor |= chanBit;
        }

        if (!fn_801C7950(chan, data))
        {
            status->err = -3;
            memset_like(status, 0, 10);
            continue;
        }

        if (data[0] & 0x80000000)
        {
            status->err = -3;
            memset_like(status, 0, 10);
            continue;
        }

        lbl_80337EA4(chan, status, data);

        // Check and clear PAD_ORIGIN bit
        if (status->button & 0x2000)
        {
            status->err = -3;
            memset_like(status, 0, 10);

            // Get origin. It is okay if the following transfer fails
            // since the PAD_ORIGIN bit remains until the read origin
            // command complete.
            fn_801C7AA0(chan, &lbl_80337EA8, 1, &lbl_80318E70.origin[chan], 10, fn_801CF614, 0);
            continue;
        }

        status->err = 0;

        // Clear PAD_INTERFERE bit
        status->button &= ~0x0080;
    }

    fn_801C0D64(enabled);
    return motor;
}

extern void fn_801C81A4(unsigned int msec);

void fn_801D03D4(unsigned int msec)
{
    fn_801C81A4(msec);
}



extern u32 lbl_803384B0;
extern u32 lbl_80337EA0;
extern void (*lbl_80337EA4)(s32, PADStatus *, u32[2]);
extern void SPEC0_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);
extern void SPEC1_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);
extern void fn_801D07E0(s32 chan, PADStatus *status, u32 data[2]);

/* PADSetSpec — MKDD libs/dolphin/pad/Pad.c (CC0-1.0). */
void fn_801D0498(u32 spec)
{
    lbl_803384B0 = 0;
    switch (spec)
    {
    case 0:
        lbl_80337EA4 = SPEC0_MakeStatus;
        break;
    case 1:
        lbl_80337EA4 = SPEC1_MakeStatus;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        lbl_80337EA4 = fn_801D07E0;
        break;
    }
    lbl_80337EA0 = spec;
}

/* SPEC2_MakeStatus and clamp helpers: MKDD libs/dolphin/pad/Pad.c
 * (CC0-1.0), adapted to the original pre-BarrelBits SDK behavior. */
extern inline s8 fn_801D07E0_ClampS8(s8 var, s8 org)
{
    if (0 < org)
    {
        s8 min = (s8)(-128 + org);
        if (var < min)
        {
            var = min;
        }
    }
    else if (org < 0)
    {
        s8 max = (s8)(127 + org);
        if (max < var)
        {
            var = max;
        }
    }
    return var -= org;
};

extern inline u8 fn_801D07E0_ClampU8(u8 var, u8 org)
{
    if (var < org)
    {
        var = org;
    }
    return var -= org;
};

void fn_801D07E0(s32 chan, PADStatus *status, u32 data[2])
{
    PADStatus *origin;

    status->button = (u16)((data[0] >> 16) & 0x3fff);
    status->stickX = (s8)(data[0] >> 8);
    status->stickY = (s8)(data[0]);

    switch (lbl_80337E9C & 0x00000700)
    {
    case 0x00000000:
    case 0x00000500:
    case 0x00000600:
    case 0x00000700:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerLeft = (u8)(((data[1] >> 12) & 0x0f) << 4);
        status->triggerRight = (u8)(((data[1] >> 8) & 0x0f) << 4);
        status->analogA = (u8)(((data[1] >> 4) & 0x0f) << 4);
        status->analogB = (u8)(((data[1] >> 0) & 0x0f) << 4);
        break;
    case 0x00000100:
        status->substickX = (s8)(((data[1] >> 28) & 0x0f) << 4);
        status->substickY = (s8)(((data[1] >> 24) & 0x0f) << 4);
        status->triggerLeft = (u8)(data[1] >> 16);
        status->triggerRight = (u8)(data[1] >> 8);
        status->analogA = (u8)(((data[1] >> 4) & 0x0f) << 4);
        status->analogB = (u8)(((data[1] >> 0) & 0x0f) << 4);
        break;
    case 0x00000200:
        status->substickX = (s8)(((data[1] >> 28) & 0x0f) << 4);
        status->substickY = (s8)(((data[1] >> 24) & 0x0f) << 4);
        status->triggerLeft = (u8)(((data[1] >> 20) & 0x0f) << 4);
        status->triggerRight = (u8)(((data[1] >> 16) & 0x0f) << 4);
        status->analogA = (u8)(data[1] >> 8);
        status->analogB = (u8)(data[1] >> 0);
        break;
    case 0x00000300:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerLeft = (u8)(data[1] >> 8);
        status->triggerRight = (u8)(data[1] >> 0);
        status->analogA = 0;
        status->analogB = 0;
        break;
    case 0x00000400:
        status->substickX = (s8)(data[1] >> 24);
        status->substickY = (s8)(data[1] >> 16);
        status->triggerLeft = 0;
        status->triggerRight = 0;
        status->analogA = (u8)(data[1] >> 8);
        status->analogB = (u8)(data[1] >> 0);
        break;
    }

    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;

    origin = &lbl_80318E70.origin[chan];
    status->stickX = fn_801D07E0_ClampS8(status->stickX, origin->stickX);
    status->stickY = fn_801D07E0_ClampS8(status->stickY, origin->stickY);
    status->substickX = fn_801D07E0_ClampS8(status->substickX, origin->substickX);
    status->substickY = fn_801D07E0_ClampS8(status->substickY, origin->substickY);
    status->triggerLeft = fn_801D07E0_ClampU8(status->triggerLeft, origin->triggerLeft);
    status->triggerRight = fn_801D07E0_ClampU8(status->triggerRight, origin->triggerRight);
}



/* SamplingHandler, SDK reference: doldecomp/mkdd Pad.c, CC0-1.0.
 * Uses the existing canonical callback and context helper symbols. */
struct OSContext {
    u32 gpr[32];
    u32 cr, lr, ctr, xer;
    double fpr[32];
    u32 fpscr_pad, fpscr;
    u32 srr0, srr1;
    u16 mode, state;
    u32 gqr[8];
    u32 psf_pad;
    double psf[32];
};
extern void (*lbl_803384A8)(void);
extern void func_801BF810(OSContext* context);
extern void func_801BF648(OSContext* context);

void fn_801D0D6C(s16 interrupt, OSContext* context)
{
    OSContext exceptionContext;

    if (lbl_803384A8)
    {
        func_801BF810(&exceptionContext);
        func_801BF648(&exceptionContext);
        lbl_803384A8();
        func_801BF810(&exceptionContext);
        func_801BF648(context);
    }
}

typedef void (*PADSamplingCallback)(void);

typedef void (*PADPollingHandler)(s16 interrupt, OSContext* context);

extern PADSamplingCallback lbl_803384A8;

extern void fn_801D0D6C(s16 interrupt, OSContext* context);

extern BOOL fn_801C71E8(PADPollingHandler handler);

extern BOOL fn_801C72B4(PADPollingHandler handler);

PADSamplingCallback fn_801D0DCC(PADSamplingCallback callback)
{
    PADSamplingCallback prev;

    prev = lbl_803384A8;
    lbl_803384A8 = callback;
    if (callback)
    {
        fn_801C71E8(fn_801D0D6C);
    }
    else
    {
        fn_801C72B4(fn_801D0D6C);
    }
    return prev;
}

typedef void (*AIDMACallback)(void);
extern AIDMACallback lbl_803384BC;

AIDMACallback fn_801D0E9C(AIDMACallback callback)
{
    AIDMACallback oldCallback = lbl_803384BC;
    BOOL enabled = fn_801C0D3C();
    lbl_803384BC = callback;
    fn_801C0D64(enabled);
    return oldCallback;
}

/* AISetStreamPlayState — MKDD libs/dolphin/ai/ai.c; CC0-1.0. */
extern u32 AIGetStreamPlayState(void);
extern u32 AIGetStreamSampleRate(void);
extern u8 AIGetStreamVolRight(void);
extern u8 AIGetStreamVolLeft(void);
extern void AISetStreamVolRight(u8 volume);
extern void AISetStreamVolLeft(u8 volume);
extern void fn_801D1584(void);

void fn_801D0F80(u32 state)
{
    s32 oldInts;
    u8 volRight;
    u8 volLeft;

    if (state == AIGetStreamPlayState())
    {
        return;
    }
    if ((AIGetStreamSampleRate() == 0U) && (state == 1))
    {
        volRight = AIGetStreamVolRight();
        volLeft = AIGetStreamVolLeft();
        AISetStreamVolRight(0);
        AISetStreamVolLeft(0);
        oldInts = fn_801C0D3C();
        fn_801D1584();
        __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
        __AIRegs[0] = (__AIRegs[0] & ~1) | 1;
        fn_801C0D64(oldInts);
        AISetStreamVolLeft(volRight);
        AISetStreamVolRight(volLeft);
    }
    else
    {
        __AIRegs[0] = (__AIRegs[0] & ~1) | state;
    }
}

/* AISetDSPSampleRate — MKDD libs/dolphin/ai/ai.c (CC0-1.0). */
extern u32 AIGetDSPSampleRate(void);

void fn_801D1068(u32 rate)
{
    u32 state;
    s32 oldInts;
    u8 left;
    u8 right;
    u32 sampleRate;

    if (rate == AIGetDSPSampleRate())
    {
        return;
    }

    __AIRegs[0] &= ~0x40;
    if (rate == 0)
    {
        left = AIGetStreamVolLeft();
        right = AIGetStreamVolRight();
        state = __AIRegs[0] & 1;
        sampleRate = AIGetStreamSampleRate();
        AISetStreamVolLeft(0);
        AISetStreamVolRight(0);
        oldInts = fn_801C0D3C();
        fn_801D1584();
        __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
        __AIRegs[0] = (__AIRegs[0] & ~2) | (sampleRate * 2);
        __AIRegs[0] = (__AIRegs[0] & ~1) | state;
        __AIRegs[0] |= 0x40;
        fn_801C0D64(oldInts);
        AISetStreamVolLeft(left);
        AISetStreamVolRight(right);
    }
}

/* __AI_set_stream_sample_rate — doldecomp/mkdd ai.c (CC0-1.0). */
extern u32 AIGetStreamSampleRate(void);

extern u8 AIGetStreamVolLeft(void);

extern u8 AIGetStreamVolRight(void);

extern void AISetStreamVolLeft(u8 volume);

extern void AISetStreamVolRight(u8 volume);

extern void fn_801D1584(void);

extern inline u32 SDKAIGetStreamPlayState(void) { return __AIRegs[0] & 1; }

void fn_801D115C(u32 rate)
{
    s32 oldInts;
    s32 state;
    u8 left;
    u8 right;
    s32 dspRate;
    extern void fn_801D0F80(u32 state);

    if (rate == AIGetStreamSampleRate())
    {
        return;
    }
    state = SDKAIGetStreamPlayState();
    left = AIGetStreamVolLeft();
    right = AIGetStreamVolRight();
    AISetStreamVolRight(0);
    AISetStreamVolLeft(0);
    dspRate = __AIRegs[0] & 0x40;
    __AIRegs[0] &= ~0x40;
    oldInts = fn_801C0D3C();
    fn_801D1584();
    __AIRegs[0] |= dspRate;
    __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
    __AIRegs[0] = (__AIRegs[0] & ~2) | (rate * 2);
    fn_801C0D64(oldInts);
    fn_801D0F80(state);
    AISetStreamVolLeft(left);
    AISetStreamVolRight(right);
}



/* __AISHandler, SDK reference: doldecomp/mkdd ai.c (CC0-1.0). */
typedef void (*AISCallback)(u32 samples);
extern AISCallback lbl_803384B8;

void fn_801D1404(s16 interrupt, OSContext* context)
{
    OSContext tmpContext;
    __AIRegs[0] |= 8;
    func_801BF810(&tmpContext);
    func_801BF648(&tmpContext);
    if (lbl_803384B8 != 0)
    {
        lbl_803384B8(__AIRegs[2]);
    }
    func_801BF810(&tmpContext);
    func_801BF648(context);
}

/* Audio DMA interrupt handler; alternate-stack callback helper is original asm. */
extern void* lbl_803384C0;
extern BOOL lbl_803384CC;
extern void fn_801D152C(AIDMACallback callback);

void fn_801D1480(s16 interrupt, OSContext* context)
{
    OSContext exceptionContext;
    u16 control;

    control = __DSPRegs[5];
    __DSPRegs[5] = (control & ~0xA0) | 8;
    func_801BF810(&exceptionContext);
    func_801BF648(&exceptionContext);
    if (lbl_803384BC && !lbl_803384CC)
    {
        lbl_803384CC = 1;
        if (lbl_803384C0)
        {
            fn_801D152C(lbl_803384BC);
        }
        else
        {
            lbl_803384BC();
        }
        lbl_803384CC = 0;
    }
    func_801BF810(&exceptionContext);
    func_801BF648(context);
}

INCLUDE_ASM(fn_801D152C)
{
#include "asm/nonmatchings/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D152C.s"
}

extern OSTime fn_801C3FC0(void);

extern OSTime lbl_803384D0;

extern OSTime lbl_803384D8;

extern OSTime lbl_803384E0;

extern OSTime lbl_803384E8;

extern OSTime lbl_803384F0;

void fn_801D1584(void)
{
#pragma push
#pragma peephole off

    OSTime rising_32khz = 0;
    OSTime rising_48khz = 0;
    OSTime diff = 0;
    OSTime t1 = 0;
    OSTime temp = 0;
    u32 temp0 = 0;
    u32 temp1 = 0;
    u32 done = 0;
    u32 volume = 0;
    u32 Init_Cnt = 0;
    u32 walking = 0;

    walking = 0;
    Init_Cnt = 0;
    temp = 0;

    while (!done)
    {
        __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
        __AIRegs[0] &= ~2;
        __AIRegs[0] = (__AIRegs[0] & ~1) | 1;

        temp0 = __AIRegs[2];

        while (temp0 == __AIRegs[2])
            ;
        rising_32khz = fn_801C3FC0();

        __AIRegs[0] = (__AIRegs[0] & ~2) | 2;
        __AIRegs[0] = (__AIRegs[0] & ~1) | 1;

        temp1 = __AIRegs[2];
        while (temp1 == __AIRegs[2])
            ;

        rising_48khz = fn_801C3FC0();

        diff = rising_48khz - rising_32khz;
        __AIRegs[0] &= ~2;
        __AIRegs[0] &= ~1;

        if (diff < (lbl_803384D0 - lbl_803384F0))
        {
            temp = lbl_803384E0;
            done = 1;
            ++Init_Cnt;
        }
        else if (diff >= (lbl_803384D0 + lbl_803384F0) && diff < (lbl_803384D8 - lbl_803384F0))
        {
            temp = lbl_803384E8;
            done = 1;
            ++Init_Cnt;
        }
        else
        {
            done = 0;
            walking = 1;
            ++Init_Cnt;
        }
    }

    while ((rising_48khz + temp) > fn_801C3FC0())
        ;
    }
#pragma pop

typedef void (*ARCallback)(void);
extern ARCallback lbl_80338508;

ARCallback fn_801D1768(ARCallback callback)
{
    ARCallback previous = lbl_80338508;
    BOOL enabled = fn_801C0D3C();
    lbl_80338508 = callback;
    fn_801C0D64(enabled);
    return previous;
}

extern BOOL lbl_80338524;

extern const char* lbl_80337EB8;

extern void func_801BE1EC(const char* version);

extern u32 lbl_80338518;

extern u32 lbl_8033851C;

extern u32* lbl_80338520;

typedef void (*ARInterruptHandler)(s16 interrupt, OSContext* context);

extern ARInterruptHandler fn_801C0D88(s16 interrupt, ARInterruptHandler handler);

extern u32 fn_801C118C(u32 mask);

extern void fn_801D1968(s16 interrupt, OSContext* context);

extern void fn_801D19E0(void);

u32 fn_801D189C(u32* stack, u32 entries)
{
    BOOL enabled;
    if (lbl_80338524 == 1)
        return 0x4000;

    func_801BE1EC(lbl_80337EB8);
    enabled = fn_801C0D3C();
    lbl_80338508 = 0;
    fn_801C0D88(6, fn_801D1968);
    fn_801C118C(0x02000000);
    lbl_80338518 = 0x4000;
    lbl_8033851C = entries;
    lbl_80338520 = stack;
    /* Keep the first read's high byte and the second read's low byte.
     * The intrinsic retains the original MWCC load/mask allocation. */
    __DSPRegs[13] = __rlwinm(__DSPRegs[13], 0, 0, 23) | (__DSPRegs[13] & 0xff);
    fn_801D19E0();
    lbl_80338524 = 1;
    fn_801C0D64(enabled);
    return lbl_80338518;
}

void fn_801D1968(s16 interrupt, OSContext* context)
{
    OSContext exceptionContext;
    u16 control;

    control = __DSPRegs[5];
    __DSPRegs[5] = (control & ~0x88) | 0x20;
    func_801BF810(&exceptionContext);
    func_801BF648(&exceptionContext);
    if (lbl_80338508)
    {
        lbl_80338508();
    }
    func_801BF810(&exceptionContext);
    func_801BF648(context);
}

extern u32 lbl_80338510, lbl_80338514, lbl_8033850C;

extern void func_801BEECC(void* address, u32 length);

extern void func_801BEEA0(void* address, unsigned long length);

extern void func_801BD650(void);

extern inline void Fn801D19E0_ReadDMA(u32 mainmem, u32 aram, u32 length)
{
    __DSPRegs[16] = (u16)(__DSPRegs[16] & ~0x3ff) | (u16)(mainmem >> 16);
    __DSPRegs[17] = (u16)(__DSPRegs[17] & ~0xffe0) | (u16)(mainmem & 0xffff);
    __DSPRegs[18] = (u16)(__DSPRegs[18] & ~0x3ff) | (u16)(aram >> 16);
    __DSPRegs[19] = (u16)(__DSPRegs[19] & ~0xffe0) | (u16)(aram & 0xffff);
    __DSPRegs[20] |= 0x8000;
    __DSPRegs[20] = (u16)(__DSPRegs[20] & ~0x3ff) | (u16)(length >> 16);
    __DSPRegs[21] = (u16)(__DSPRegs[21] & ~0xffe0) | (u16)(length & 0xffff);
    while (__DSPRegs[5] & 0x200) {}
    __DSPRegs[5] = (__DSPRegs[5] & ~0x88) | 0x20;
};

extern inline void Fn801D19E0_WriteDMA(u32 mainmem, u32 aram, u32 length)
{
    __DSPRegs[16] = (u16)(__DSPRegs[16] & ~0x3ff) | (u16)(mainmem >> 16);
    __DSPRegs[17] = (u16)(__DSPRegs[17] & ~0xffe0) | (u16)(mainmem & 0xffff);
    __DSPRegs[18] = (u16)(__DSPRegs[18] & ~0x3ff) | (u16)(aram >> 16);
    __DSPRegs[19] = (u16)(__DSPRegs[19] & ~0xffe0) | (u16)(aram & 0xffff);
    __DSPRegs[20] &= ~0x8000;
    __DSPRegs[20] = (u16)(__DSPRegs[20] & ~0x3ff) | (u16)(length >> 16);
    __DSPRegs[21] = (u16)(__DSPRegs[21] & ~0xffe0) | (u16)(length & 0xffff);
    while (__DSPRegs[5] & 0x200) {}
    __DSPRegs[5] = (__DSPRegs[5] & ~0x88) | 0x20;
};

void fn_801D19E0(void)
{
    u8 testBlock[63], otherBlock[63], readBlock[63];
    u8 save0Block[63], save2Block[63], save16Block[63];
    u8 save512Block[63], save4Block[63];
    u32 *test, *other, *readback;
    u32 *save0, *save2, *save16, *save512, *save4;
    u32 total, i;
    u16 mode;

    while (!(__DSPRegs[11] & 1)) {}
    total = lbl_80338510 = 0x1000000;
    __DSPRegs[9] = (__DSPRegs[9] & ~0x3f) | 0x23;
    mode = 3;
    test = (u32*)(((u32)testBlock + 31) & ~31);
    other = (u32*)(((u32)otherBlock + 31) & ~31);
    readback = (u32*)(((u32)readBlock + 31) & ~31);
    save0 = (u32*)(((u32)save0Block + 31) & ~31);
    save2 = (u32*)(((u32)save2Block + 31) & ~31);
    save16 = (u32*)(((u32)save16Block + 31) & ~31);
    save512 = (u32*)(((u32)save512Block + 31) & ~31);
    save4 = (u32*)(((u32)save4Block + 31) & ~31);
    for (i = 0; i < 8; ++i) {
        test[i] = 0xdeadbeef;
        other[i] = 0xbad0bad0;
    }
    func_801BEECC(test, 32);
    func_801BEECC(other, 32);
    lbl_80338514 = 0;
    func_801BEEA0(save0, 32);
    Fn801D19E0_ReadDMA((u32)save0, total, 32);
    func_801BD650();
    Fn801D19E0_WriteDMA((u32)test, total, 32);
    memset_like(readback, 0, 32);
    func_801BEECC(readback, 32);
    Fn801D19E0_ReadDMA((u32)readback, total, 32);
    func_801BD650();
    if (*readback == *test) {
        func_801BEEA0(save2, 32);
        Fn801D19E0_ReadDMA((u32)save2, total + 0x200000, 32);
        func_801BD650();
        func_801BEEA0(save16, 32);
        Fn801D19E0_ReadDMA((u32)save16, total + 0x1000000, 32);
        func_801BD650();
        func_801BEEA0(save512, 32);
        Fn801D19E0_ReadDMA((u32)save512, total + 0x200, 32);
        func_801BD650();
        func_801BEEA0(save4, 32);
        Fn801D19E0_ReadDMA((u32)save4, total + 0x400000, 32);
        func_801BD650();
        Fn801D19E0_WriteDMA((u32)other, total + 0x200000, 32);
        Fn801D19E0_WriteDMA((u32)test, total, 32);
        memset_like(readback, 0, 32);
        func_801BEECC(readback, 32);
        Fn801D19E0_ReadDMA((u32)readback, total + 0x200000, 32);
        func_801BD650();
        if (*readback == *test) {
            Fn801D19E0_WriteDMA((u32)save0, total, 32);
            total += 0x200000;
            lbl_80338514 = 0x200000;
            goto configure;
        }
        Fn801D19E0_WriteDMA((u32)other, total + 0x1000000, 32);
        Fn801D19E0_WriteDMA((u32)test, total, 32);
        memset_like(readback, 0, 32);
        func_801BEECC(readback, 32);
        Fn801D19E0_ReadDMA((u32)readback, total + 0x1000000, 32);
        func_801BD650();
        if (*readback == *test) {
            Fn801D19E0_WriteDMA((u32)save0, total, 32);
            Fn801D19E0_WriteDMA((u32)save2, total + 0x200000, 32);
            total += 0x400000;
            lbl_80338514 = 0x400000;
            mode |= 8;
            goto configure;
        }
        Fn801D19E0_WriteDMA((u32)other, total + 0x200, 32);
        Fn801D19E0_WriteDMA((u32)test, total, 32);
        memset_like(readback, 0, 32);
        func_801BEECC(readback, 32);
        Fn801D19E0_ReadDMA((u32)readback, total + 0x200, 32);
        func_801BD650();
        if (*readback == *test) {
            Fn801D19E0_WriteDMA((u32)save0, total, 32);
            Fn801D19E0_WriteDMA((u32)save2, total + 0x200000, 32);
            Fn801D19E0_WriteDMA((u32)save16, total + 0x1000000, 32);
            total += 0x800000;
            lbl_80338514 = 0x800000;
            mode |= 0x10;
            goto configure;
        }
        Fn801D19E0_WriteDMA((u32)other, total + 0x400000, 32);
        Fn801D19E0_WriteDMA((u32)test, total, 32);
        memset_like(readback, 0, 32);
        func_801BEECC(readback, 32);
        Fn801D19E0_ReadDMA((u32)readback, total + 0x400000, 32);
        func_801BD650();
        if (*readback == *test) {
            Fn801D19E0_WriteDMA((u32)save0, total, 32);
            Fn801D19E0_WriteDMA((u32)save2, total + 0x200000, 32);
            Fn801D19E0_WriteDMA((u32)save16, total + 0x1000000, 32);
            Fn801D19E0_WriteDMA((u32)save512, total + 0x200, 32);
            total += 0x1000000;
            lbl_80338514 = 0x1000000;
            mode |= 0x18;
            goto configure;
        }
        Fn801D19E0_WriteDMA((u32)save0, total, 32);
        Fn801D19E0_WriteDMA((u32)save2, total + 0x200000, 32);
        Fn801D19E0_WriteDMA((u32)save16, total + 0x1000000, 32);
        Fn801D19E0_WriteDMA((u32)save512, total + 0x200, 32);
        Fn801D19E0_WriteDMA((u32)save4, total + 0x400000, 32);
        total += 0x2000000;
        lbl_80338514 = 0x2000000;
        mode |= 0x20;
configure:
        __DSPRegs[9] = (__DSPRegs[9] & ~0x3f) | mode;
    }
    *(u32*)0xc00000d0 = total;
    lbl_8033850C = total;
}

void fn_801D31D4(void)
{
    typedef struct ARQLowRequest {
        struct ARQLowRequest* next;
        u32 owner;
        u32 type;
        u32 priority;
        u32 source;
        u32 dest;
        u32 length;
        void (*callback)(u32);
    } ARQLowRequest;
    extern void* lbl_80338530;
    extern void* lbl_80338544;
    extern u32 lbl_80338550;
    extern void (*lbl_8033854C)(u32);

    if (lbl_80338544 == 0 && lbl_80338530) {
        lbl_80338544 = lbl_80338530;
        lbl_80338530 = ((ARQLowRequest*)lbl_80338530)->next;
    }
    if (lbl_80338544) {
        if (((ARQLowRequest*)lbl_80338544)->length <= lbl_80338550) {
            if (((ARQLowRequest*)lbl_80338544)->type == 0) {
                ARStartDMA(((ARQLowRequest*)lbl_80338544)->type,
                           ((ARQLowRequest*)lbl_80338544)->source,
                           ((ARQLowRequest*)lbl_80338544)->dest,
                           ((ARQLowRequest*)lbl_80338544)->length);
            } else {
                ARStartDMA(((ARQLowRequest*)lbl_80338544)->type,
                           ((ARQLowRequest*)lbl_80338544)->dest,
                           ((ARQLowRequest*)lbl_80338544)->source,
                           ((ARQLowRequest*)lbl_80338544)->length);
            }
            lbl_8033854C = ((ARQLowRequest*)lbl_80338544)->callback;
        } else {
            if (((ARQLowRequest*)lbl_80338544)->type == 0) {
                ARStartDMA(((ARQLowRequest*)lbl_80338544)->type,
                           ((ARQLowRequest*)lbl_80338544)->source,
                           ((ARQLowRequest*)lbl_80338544)->dest,
                           lbl_80338550);
            } else {
                ARStartDMA(((ARQLowRequest*)lbl_80338544)->type,
                           ((ARQLowRequest*)lbl_80338544)->dest,
                           ((ARQLowRequest*)lbl_80338544)->source,
                           lbl_80338550);
            }
        }
        ((ARQLowRequest*)lbl_80338544)->length -= lbl_80338550;
        ((ARQLowRequest*)lbl_80338544)->source += lbl_80338550;
        ((ARQLowRequest*)lbl_80338544)->dest += lbl_80338550;
    }
}

void fn_801D32D4(unsigned int request)
{
    (void)request;
}

/* ARQ interrupt completion handler, adapted from MKDD ar/arq.c
 * (CC0-1.0), revision 1d2918ca577817ba431baddb78dda24831e0e0bb.
 * High-priority queue servicing retains the original inlining. */
typedef struct ARQRequest {
    struct ARQRequest* next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    void (*callback)(u32);
} ARQRequest;
extern void* lbl_80338528;
extern void* lbl_80338540;
extern void* lbl_80338544;
extern void (*lbl_80338548)(u32);
extern void (*lbl_8033854C)(u32);
extern void fn_801D31D4(void);

void fn_801D32D8(void)
{
    if (lbl_80338548) {
        lbl_80338548((u32)lbl_80338540);
        lbl_80338540 = 0;
        lbl_80338548 = 0;
    } else if (lbl_8033854C) {
        lbl_8033854C((u32)lbl_80338544);
        lbl_80338544 = 0;
        lbl_8033854C = 0;
    }

    if (lbl_80338528) {
        if (((ARQRequest*)lbl_80338528)->type == 0) {
            ARStartDMA(((ARQRequest*)lbl_80338528)->type,
                       ((ARQRequest*)lbl_80338528)->source,
                       ((ARQRequest*)lbl_80338528)->dest,
                       ((ARQRequest*)lbl_80338528)->length);
        } else {
            ARStartDMA(((ARQRequest*)lbl_80338528)->type,
                       ((ARQRequest*)lbl_80338528)->dest,
                       ((ARQRequest*)lbl_80338528)->source,
                       ((ARQRequest*)lbl_80338528)->length);
        }
        lbl_80338548 = ((ARQRequest*)lbl_80338528)->callback;
        lbl_80338540 = lbl_80338528;
        lbl_80338528 = ((ARQRequest*)lbl_80338528)->next;
    }
    if (lbl_80338540 == 0)
        fn_801D31D4();
}

extern const char *lbl_80337EC0;

extern void func_801BE1EC(const char *version);

extern ARCallback fn_801D1768(ARCallback callback);

extern void fn_801D32D8(void);

extern BOOL lbl_80338554;

extern void *lbl_80338530;

extern void *lbl_80338528;

extern u32 lbl_80338550;

extern void *lbl_80338540;

extern void *lbl_80338544;

extern void (*lbl_80338548)(u32);

extern void (*lbl_8033854C)(u32);

void fn_801D33A4(void)
{
    if (lbl_80338554 == 1)
        return;

    func_801BE1EC(lbl_80337EC0);
    lbl_80338530 = 0;
    lbl_80338528 = 0;
    lbl_80338550 = 0x1000;
    fn_801D1768(fn_801D32D8);
    lbl_80338540 = 0;
    lbl_80338544 = 0;
    lbl_80338548 = 0;
    lbl_8033854C = 0;
    lbl_80338554 = 1;
}



extern void *lbl_80338528;
extern void *lbl_8033852C;
extern void *lbl_80338530;
extern void *lbl_80338534;

void fn_801D3570(void)
{
    BOOL enabled = fn_801C0D3C();
    lbl_80338528 = 0;
    lbl_8033852C = 0;
    lbl_80338530 = 0;
    lbl_80338534 = 0;
    fn_801C0D64(enabled);
}

extern const char *lbl_80337EC8;
extern void func_801BE1EC(const char *version);
extern void fn_801D3670(void);
extern void fn_801D5B74(void);
extern void fn_801D50F4(void);
extern void fn_801D3AA0(void);
extern void fn_801D4624(void);
extern void fn_801D49A8(void);

void fn_801D35A8(void)
{
    func_801BE1EC(lbl_80337EC8);
    fn_801D3670();
    fn_801D5B74();
    fn_801D50F4();
    fn_801D3AA0();
    fn_801D4624();
    fn_801D49A8();
}

extern void *lbl_80318EE0[32];

void *fn_801D35E4(unsigned int priority)
{
    return lbl_80318EE0[priority];
}

extern void *fn_801D3754(void);

extern void fn_801D3770(void *node);

extern void fn_801D3724(void *node);

typedef struct AXCallbackNode {
    void *next;
    void *prev;
    void *callbackNext;
    u32 priority;
    void (*callback)(void *);
} AXCallbackNode;

void fn_801D35FC(void)
{
    AXCallbackNode *node = fn_801D3754();
    while (node != 0) {
        if (node->priority != 0) {
            if (node->callback != 0)
                node->callback(node);
            fn_801D3770(node);
            fn_801D3724(node);
        }
        node = fn_801D3754();
    }
}

extern void *lbl_80338558;
extern void *lbl_80318F60[32];

void fn_801D3670(void)
{
    u32 i;
    lbl_80338558 = 0;
    for (i = 0; i < 32; i++) {
        lbl_80318F60[i] = 0;
        lbl_80318EE0[i] = 0;
    }
}

void fn_801D3724(void *node)
{
    *(void **)node = lbl_80318EE0[0];
    lbl_80318EE0[0] = node;
    *(unsigned int *)((char *)node + 0xc) = 0;
}

extern void *lbl_80338558;

void fn_801D3744(void *node) {
    *(void **)((char *)node + 8) = lbl_80338558;
    lbl_80338558 = node;
}

void *fn_801D3754(void)
{
    void *node = lbl_80338558;
    if (node != 0) {
        lbl_80338558 = *(void **)((char *)node + 8);
    }
    return node;
}



extern void fn_801D5B38(void *voice);

void fn_801D3804(void *voice)
{
    BOOL enabled = fn_801C0D3C();
    fn_801D3770(voice);
    if (*(u16 *)((u8 *)voice + 0x146) == 1)
        *(u32 *)((u8 *)voice + 0x20) = 1;
    fn_801D5B38(voice);
    *(void **)voice = lbl_80318EE0[0];
    lbl_80318EE0[0] = voice;
    *(u32 *)((u8 *)voice + 0xc) = 0;
    fn_801C0D64(enabled);
}

struct SDKVoiceCallbackInput;
typedef struct AXAcquireNode {
    struct AXAcquireNode *next;
    struct AXAcquireNode *prev;
    void *callbackNext;
    u32 priority;
    void (*callback)(struct SDKVoiceCallbackInput *);
    void *userContext;
} AXAcquireNode;

unsigned char *fn_801D3884(u32 priority, void (*callback)(struct SDKVoiceCallbackInput *), void *user_context)
{
    /* Retained locals preserve the SDK compiler's original stack layout. */
    u32 previousPriority, newPriority;
    AXAcquireNode *voice;
    AXAcquireNode *candidate;
    BOOL enabled;
    AXAcquireNode **head;
    AXAcquireNode **tail;
    u32 i;
    AXAcquireNode **stack = (AXAcquireNode **)lbl_80318EE0;

    enabled = fn_801C0D3C();
    if ((candidate = stack[0]) != 0)
        stack[0] = candidate->next;
    voice = candidate;
    if (voice == 0) {
        head = stack + 1;
        tail = stack + 33;
        for (i = 1; i < priority; i++, head++, tail++) {
            AXAcquireNode *first;
            candidate = 0;
            if ((first = *head) != 0) {
                AXAcquireNode *last;
                if (first == (last = *tail)) {
                    candidate = first;
                    *tail = 0;
                    *head = 0;
                } else if (last != 0) {
                    candidate = last;
                    *tail = candidate->prev;
                    (*tail)->next = 0;
                }
            }
            voice = candidate;
            if (voice != 0) {
                if (*(u16 *)((u8 *)voice + 0x146) == 1)
                    *(u32 *)((u8 *)voice + 0x20) = 1;
                if (voice->callback != 0)
                    voice->callback((struct SDKVoiceCallbackInput *)voice);
                break;
            }
        }
    }
    if (voice != 0) {
        {
            AXAcquireNode **head;
            head = stack + priority;
            voice->next = *head;
            voice->prev = 0;
            if (voice->next != 0) {
                ((AXAcquireNode *)*head)->prev = voice;
                *head = voice;
            } else {
                *(AXAcquireNode **)((u8 *)head + 0x80) = voice;
                *head = voice;
            }
            voice->priority = priority;
        }
        voice->callback = callback;
        voice->userContext = user_context;
        fn_801D5B38(voice);
    }
    fn_801C0D64(enabled);
    return (unsigned char *)voice;
}

extern void *lbl_80318F60[32];

void fn_801D39F8(void *voice, u32 priority)
{
    BOOL enabled = fn_801C0D3C();
    fn_801D3770(voice);
    ((AXCallbackNode *)voice)->next = lbl_80318EE0[priority];
    ((AXCallbackNode *)voice)->prev = 0;
    if (((AXCallbackNode *)voice)->next != 0) {
        ((AXCallbackNode *)lbl_80318EE0[priority])->prev = voice;
        lbl_80318EE0[priority] = voice;
    } else {
        lbl_80318F60[priority] = voice;
        lbl_80318EE0[priority] = voice;
    }
    ((AXCallbackNode *)voice)->priority = priority;
    fn_801C0D64(enabled);
}

extern void (*lbl_80338560)(void *, void *);

extern void (*lbl_80338564)(void *, void *);

extern void *lbl_80338568;

extern void *lbl_8033856C;

extern u32 lbl_80338580, lbl_80338584, lbl_80338588, lbl_8033858C, lbl_80338590;

extern u8 lbl_80318FE0[3][0x780];

extern u8 lbl_8031A660[3][0x780];

void fn_801D3AA0(void)
{
    u32 i;
    s32 *a;
    s32 *b;
    lbl_80338560 = 0;
    lbl_80338564 = 0;
    lbl_80338568 = 0;
    lbl_8033856C = 0;
    lbl_80338580 = 0;
    lbl_80338584 = 1;
    lbl_80338588 = 0;
    lbl_8033858C = 1;
    lbl_80338590 = 2;
    a = (s32 *)lbl_80318FE0;
    b = (s32 *)lbl_8031A660;
    for (i = 0; i < 480; i++) {
        *a++ = 0;
        *b++ = 0;
    }
}



extern u32 lbl_80338580;
extern unsigned char lbl_8031A660[3][0x780];

void fn_801D3BB8(u32 *address)
{
    *address = (u32)&lbl_8031A660[lbl_80338580][0x500];
}

extern u32 lbl_80338584;
extern u8 lbl_80318FE0[3][0x780];

void fn_801D3BD8(u32 *address)
{
    *address = (u32)&lbl_80318FE0[lbl_80338584][0];
}

void fn_801D3BF4(u32 *address)
{
    *address = (u32)&lbl_80318FE0[lbl_80338584][0x280];
}

void fn_801D3C14(u32 *address)
{
    *address = (u32)&lbl_80318FE0[lbl_80338584][0x500];
}

extern u8 lbl_8031A660[3][0x780];

void fn_801D3C34(u32 *address)
{
    *address = (u32)&lbl_8031A660[lbl_80338584][0x500];
}



extern unsigned int lbl_80338584;
extern unsigned char lbl_8031A660[3][0x780];

void fn_801D3C88(void **out)
{
    *out = lbl_8031A660[lbl_80338584];
}

extern unsigned char lbl_8031A660[3][0x780];

extern u32 lbl_80338588;

void fn_801D3CA4(void **buffer)
{
    *buffer = lbl_8031A660[lbl_80338588];
}

extern u32 lbl_8033858C;
extern unsigned char lbl_8031A660[][0x780];

void fn_801D3CC0(void **buffer)
{
    *buffer = lbl_8031A660[lbl_8033858C];
}

extern unsigned int lbl_803385A8;
extern void *lbl_80338570, *lbl_80338574, *lbl_80338578, *lbl_8033857C;
extern void func_801BEF2C(void *, unsigned long);

void fn_801D3CDC(void)
{
    unsigned char *base = (unsigned char *)lbl_80318FE0;
    lbl_80338570 = base + lbl_80338580 * 0x780;
    lbl_80338574 = base + lbl_80338584 * 0x780;
    lbl_80338578 = base + lbl_80338580 * 0x780 + 0x1680;
    lbl_8033857C = base + lbl_80338584 * 0x780 + 0x1680;
    if (lbl_80338560) {
        if (lbl_803385A8 == 2) {
            void *channels[4];
            channels[0] = base + lbl_80338590 * 0x780;
            channels[1] = base + lbl_80338590 * 0x780 + 0x280;
            channels[2] = base + lbl_80338590 * 0x780 + 0x500;
            channels[3] = base + lbl_80338590 * 0x780 + 0x1B80;
            func_801BEEA0(channels[0], 0x780);
            func_801BEEA0(channels[3], 0x280);
            lbl_80338560(channels, lbl_80338568);
            func_801BEF2C(channels[0], 0x780);
            func_801BEF2C(channels[3], 0x280);
        } else {
            void *channels[3];
            channels[0] = base + lbl_80338590 * 0x780;
            channels[1] = base + lbl_80338590 * 0x780 + 0x280;
            channels[2] = base + lbl_80338590 * 0x780 + 0x500;
            func_801BEEA0(channels[0], 0x780);
            lbl_80338560(channels, lbl_80338568);
            func_801BEF2C(channels[0], 0x780);
        }
    }
    if (lbl_80338564 && lbl_803385A8 != 2) {
        void *channels[3];
        unsigned char *auxB = base + lbl_80338590 * 0x780;
        channels[0] = (auxB += 0x1680);
        channels[1] = auxB + 0x280;
        channels[2] = auxB + 0x500;
        func_801BEEA0(channels[0], 0x780);
        lbl_80338564(channels, lbl_8033856C);
        func_801BEF2C(channels[0], 0x780);
    }
    lbl_80338580++;
    lbl_80338584++;
    lbl_80338588++;
    lbl_8033858C++;
    lbl_80338580 %= 3;
    lbl_80338590++;
    lbl_80338584 %= 3;
    lbl_80338588 &= 1;
    lbl_8033858C &= 1;
    lbl_80338590 %= 3;
}

extern void (*lbl_80338560)(void *, void *);
extern void *lbl_80338568;

void fn_801D3F18(void (*callback)(void *, void *), void *context)
{
    lbl_80338560 = callback;
    lbl_80338568 = context;
}

extern void (*lbl_80338564)(void *, void *);
extern void *lbl_8033856C;

void fn_801D3F24(void (*callback)(void *, void *), void *context)
{
    lbl_80338564 = callback;
    lbl_8033856C = context;
}

extern u32 lbl_803385A0;

u32 fn_801D3F30(void)
{
    return lbl_803385A0;
}

extern u16 lbl_8031BCE0[0x300];
extern u32 lbl_80338598;
extern u16 *lbl_8033859C;

u16 *fn_801D3F38(void)
{
    u16 *buffer = &lbl_8031BCE0[lbl_80338598++ * 0x180];
    lbl_80338598 &= 1;
    lbl_8033859C = &lbl_8031BCE0[lbl_80338598 * 0x180];
    return buffer;
}

/* AX DSP command-list construction. Inline writes retain separate store/increment order. */
extern inline void fn_801D3F74_WriteHalf(u16 word) { *lbl_8033859C = word; lbl_8033859C++; }

void fn_801D3F74(u32 input, u32 output)
{
    extern u32 lbl_803385A0;
    extern u32 lbl_803385A8;
    extern u32 lbl_803385A4;
    extern u16 lbl_8024EE80[];
    extern void *fn_801D4CF0(void);
    extern void *fn_801D5B2C(void);
    extern void fn_801D3B84(u32 *address);
    extern void fn_801D3BB8(u32 *address);
    extern void fn_801D3BD8(u32 *address);
    extern void fn_801D3BF4(u32 *address);
    extern void fn_801D3C14(u32 *address);
    extern void fn_801D3C34(u32 *address);
    extern void fn_801D3C54(u32 *address);
    extern void fn_801D3C88(void **address);
    extern void fn_801D3CA4(void **address);
    extern void fn_801D3CC0(void **address);
    extern void func_801BEECC(void *address, u32 length);
    u32 address;
    u16 *base = lbl_8033859C;
    lbl_803385A0 = 425;
    address = (u32)fn_801D4CF0();
    fn_801D3F74_WriteHalf(0);
    fn_801D3F74_WriteHalf(address >> 16);
    fn_801D3F74_WriteHalf(address);
    lbl_803385A0 += 11844;
    switch (lbl_803385A8) {
    case 0:
        fn_801D3F74_WriteHalf(7);
        fn_801D3F74_WriteHalf(input >> 16);
        fn_801D3F74_WriteHalf(input);
        lbl_803385A0 += 1350;
        break;
    case 1:
        fn_801D3F74_WriteHalf(17);
        fn_801D3F74_WriteHalf(input >> 16);
        fn_801D3F74_WriteHalf(input);
        lbl_803385A0 += 1510;
        break;
    case 2: break;
    default: break;
    }
    address = (u32)fn_801D5B2C();
    fn_801D3F74_WriteHalf(2);
    fn_801D3F74_WriteHalf(address >> 16);
    fn_801D3F74_WriteHalf(address);
    fn_801D3F74_WriteHalf(3);
    if (lbl_803385A8 == 2) {
        fn_801D3B84(&address);
        if (address) {
            fn_801D3F74_WriteHalf(19);
            fn_801D3F74_WriteHalf(address >> 16);
            fn_801D3F74_WriteHalf(address);
            fn_801D3BB8(&address);
            fn_801D3F74_WriteHalf(address >> 16);
            fn_801D3F74_WriteHalf(address);
            fn_801D3BD8(&address);
            fn_801D3F74_WriteHalf(address >> 16);
            fn_801D3F74_WriteHalf(address);
            fn_801D3BF4(&address);
            fn_801D3F74_WriteHalf(address >> 16);
            fn_801D3F74_WriteHalf(address);
            fn_801D3C14(&address);
            fn_801D3F74_WriteHalf(address >> 16);
            fn_801D3F74_WriteHalf(address);
            fn_801D3C34(&address);
            fn_801D3F74_WriteHalf(address >> 16);
            fn_801D3F74_WriteHalf(address);
            lbl_803385A0 += 3565;
        }
        fn_801D3F74_WriteHalf(16);
        fn_801D3CA4((void **)&address);
        fn_801D3F74_WriteHalf(address >> 16);
        fn_801D3F74_WriteHalf(address);
        fn_801D3CC0((void **)&address);
        fn_801D3F74_WriteHalf(address >> 16);
        fn_801D3F74_WriteHalf(address);
        lbl_803385A0 += 3565;
    } else {
        fn_801D3B84(&address);
        if (address) {
            fn_801D3F74_WriteHalf(4);
            fn_801D3F74_WriteHalf(address >> 16);
            fn_801D3F74_WriteHalf(address);
            fn_801D3BD8(&address);
            fn_801D3F74_WriteHalf(address >> 16);
            fn_801D3F74_WriteHalf(address);
            lbl_803385A0 += 3565;
        }
        fn_801D3C54(&address);
        if (address) {
            fn_801D3F74_WriteHalf(5);
            lbl_803385A0 += 3565;
            fn_801D3F74_WriteHalf(address >> 16);
            fn_801D3F74_WriteHalf(address);
            fn_801D3C88((void **)&address);
            fn_801D3F74_WriteHalf(address >> 16);
            fn_801D3F74_WriteHalf(address);
        }
    }
    if (lbl_803385A4) {
        fn_801D3F74_WriteHalf(18);
        fn_801D3F74_WriteHalf(0x8000);
        fn_801D3F74_WriteHalf(10);
        fn_801D3F74_WriteHalf((u32)lbl_8024EE80 >> 16);
        fn_801D3F74_WriteHalf((u32)lbl_8024EE80);
        lbl_803385A0 += 3000;
    }
    fn_801D3F74_WriteHalf(14);
    fn_801D3F74_WriteHalf(input >> 16);
    fn_801D3F74_WriteHalf(input);
    fn_801D3F74_WriteHalf(output >> 16);
    fn_801D3F74_WriteHalf(output);
    lbl_803385A0 += 10000;
    fn_801D3F74_WriteHalf(15);
    lbl_803385A0 += 2;
    func_801BEECC(base, 0x300);
}

extern u16 lbl_8031BCE0[0x300];
extern u32 lbl_803385A8;
extern u32 lbl_80338598;
extern u16 *lbl_8033859C;
extern u32 lbl_803385A4;

void fn_801D4624(void)
{
    lbl_803385A8 = 0;
    lbl_80338598 = 0;
    lbl_8033859C = lbl_8031BCE0;
    lbl_803385A4 = 1;
}





void fn_801D47E4(void)
{
    extern volatile u32 lbl_803385B4;
    extern volatile OSTime lbl_803385B8;
    extern OSTime fn_801C3FC0(void);
    extern void fn_801D465C(u32 ticks);
    extern DSPTaskInfo lbl_8031CA60;
    extern DSPTaskInfo *fn_801DFC40(DSPTaskInfo *task);

    if (lbl_803385B4 == 0) {
        lbl_803385B8 = fn_801C3FC0();
    }
    if (lbl_803385B4 == 1) {
        lbl_803385B4 = 0;
        fn_801D465C(0);
    } else {
        lbl_803385B4 = 2;
        fn_801DFC40(&lbl_8031CA60);
    }
}

extern volatile s32 lbl_803385C4;

void fn_801D484C(void *task)
{
    lbl_803385C4 = 1;
}

extern volatile u32 lbl_803385B4;

extern volatile OSTime lbl_803385B8;

extern OSTime fn_801C3FC0(void);

void fn_801D4858(void *task)
{
    extern void fn_801D465C(u32 ticks);
    if (lbl_803385B4 == 2) {
        lbl_803385B4 = 0;
        fn_801D465C((u32)(fn_801C3FC0() - lbl_803385B8) / 4);
    } else {
        lbl_803385B4 = 1;
    }
}



typedef struct AXOutDSPState {
    u8 output[0x780];
    DSPTaskInfo task;
    u8 dram[0x2000];
} AXOutDSPState;
extern AXOutDSPState lbl_8031C2E0;

void fn_801D48DC(void)
{
    extern u16 lbl_802508C0[];
    extern u16 lbl_80337ED0;
    extern volatile u32 lbl_803385C8;
    extern OSThreadQueue lbl_803385D0;
    extern void fn_801D484C(void *task);
    extern void fn_801D4858(void *task);
    extern void fn_801D48B0(void *task);
    extern void OSInitThreadQueue(OSThreadQueue *queue);
    extern BOOL fn_801DFBC8(void);
    extern void fn_801DFB04(void);
    extern DSPTaskInfo *fn_801DFBD0(DSPTaskInfo *task);

    AXOutDSPState *state = &lbl_8031C2E0;

    state->task.iram_mmem_addr = lbl_802508C0;
    state->task.iram_length = lbl_80337ED0;
    state->task.iram_addr = 0;
    state->task.dram_mmem_addr = (u16 *)state->dram;
    state->task.dram_length = 0x2000;
    state->task.dram_addr = 0;
    state->task.dsp_init_vector = 0x10;
    state->task.dsp_resume_vector = 0x30;
    state->task.init_cb = fn_801D484C;
    state->task.res_cb = fn_801D4858;
    state->task.done_cb = fn_801D48B0;
    state->task.req_cb = 0;
    state->task.priority = 0;
    lbl_803385C4 = 0;
    lbl_803385C8 = 0;
    OSInitThreadQueue(&lbl_803385D0);
    if (!fn_801DFBC8()) {
        fn_801DFB04();
    }
    fn_801DFBD0(&state->task);
    while (!lbl_803385C4) {}
}

#pragma push /* fn_801D49A8 context */
/* Isolated MWCC BSS array [320]. */
static u32 *const axOutputWords = (u32 *)lbl_8031C2E0.output;
/* Isolated MWCC BSS array [160]. */
static u32 *const axSurroundWords = (u32 *)lbl_8031C2E0.output + 320;

void fn_801D49A8(void)
{
    extern volatile u32 lbl_803385B0;
    extern volatile u32 lbl_803385CC;
    extern void (*lbl_803385C0)(void);
    extern void func_801BEECC(void *address, u32 size);
    extern void fn_801D48DC(void);
    extern void fn_801D47E4(void);
    extern AIDMACallback fn_801D0E9C(AIDMACallback callback);
    extern void fn_801D3F74(u32 input, u32 output);
    extern void AIInitDMA(u32 address, u32 length);
    extern void AIStartDMA(void);
    u32 i;

    lbl_803385B0 = 0;
    lbl_803385CC = 0;
    for (i = 0; i < 320; i++) {
        axOutputWords[i] = 0;
    }
    func_801BEECC(axOutputWords, 0x500);

    for (i = 0; i < 160; i++) {
        axSurroundWords[i] = 0;
    }
    func_801BEECC(axSurroundWords, 0x280);
    fn_801D48DC();
    fn_801D0E9C(fn_801D47E4);
    fn_801D3F74((u32)axSurroundWords, (u32)(axOutputWords + 160));
    lbl_803385B4 = 1;
    lbl_803385C0 = 0;
    AIInitDMA((u32)(axOutputWords + lbl_803385B0 * 160), 0x280);
    AIStartDMA();
}
#pragma pop

extern void (*lbl_803385C0)(void);

void fn_801D4CE8(void (*callback)(void))
{
    lbl_803385C0 = callback;
}

void* fn_801D4CF0(void)
{
    extern unsigned char lbl_80320B00[0x40];
    return lbl_80320B00;
}

void fn_801D4CFC(void)
{
    extern unsigned char lbl_80320B00[0x40];
    extern void func_801BEECC(void *, unsigned int);
    extern s32 lbl_803385D8;
    extern s32 lbl_803385DC;
    extern s32 lbl_803385E0;
    extern s32 lbl_803385E4;
    extern s32 lbl_803385E8;
    extern s32 lbl_803385EC;
    extern s32 lbl_803385F0;
    extern s32 lbl_803385F4;
    extern s32 lbl_803385F8;
    s32 delta;
    struct {
        s32 correction;
        s32 shifted;
    } quotient;
    unsigned char *buffer = lbl_80320B00;
    {
        struct { s32 sample; s16 step; } *record = (void *)buffer;

        s32 value = lbl_803385D8;
        quotient.shifted = __mulhw(0x66666667, value) >> 6;
        delta = quotient.shifted + (quotient.correction = ((unsigned int)quotient.shifted >> 31));
        if (delta != 0) {
            if (delta > 20) delta = 20;
            if (delta < -20) delta = -20;
            record->sample = value;
            lbl_803385D8 -= delta * 160;
            record->step = (s16)-delta;
        } else {
            lbl_803385D8 = 0;
            record->sample = 0;
            record->step = 0;
        }
    }
    {
        s32 value = lbl_803385DC;
        delta = value / 160;
        if (delta != 0) {
            if (delta > 20) delta = 20;
            if (delta < -20) delta = -20;
            *(s32 *)(buffer + 6) = value;
            lbl_803385DC -= delta * 160;
            *(s16 *)(buffer + 10) = (s16)-delta;
        } else {
            lbl_803385DC = 0;
            *(s32 *)(buffer + 6) = 0;
            *(s16 *)(buffer + 10) = 0;
        }
    }
    {
        s32 value = lbl_803385E0;
        delta = value / 160;
        if (delta != 0) {
            if (delta > 20) delta = 20;
            if (delta < -20) delta = -20;
            *(s32 *)(buffer + 12) = value;
            lbl_803385E0 -= delta * 160;
            *(s16 *)(buffer + 16) = (s16)-delta;
        } else {
            lbl_803385E0 = 0;
            *(s32 *)(buffer + 12) = 0;
            *(s16 *)(buffer + 16) = 0;
        }
    }
    {
        s32 value = lbl_803385E4;
        delta = value / 160;
        if (delta != 0) {
            if (delta > 20) delta = 20;
            if (delta < -20) delta = -20;
            *(s32 *)(buffer + 18) = value;
            lbl_803385E4 -= delta * 160;
            *(s16 *)(buffer + 22) = (s16)-delta;
        } else {
            lbl_803385E4 = 0;
            *(s32 *)(buffer + 18) = 0;
            *(s16 *)(buffer + 22) = 0;
        }
    }
    {
        s32 value = lbl_803385E8;
        delta = value / 160;
        if (delta != 0) {
            if (delta > 20) delta = 20;
            if (delta < -20) delta = -20;
            *(s32 *)(buffer + 24) = value;
            lbl_803385E8 -= delta * 160;
            *(s16 *)(buffer + 28) = (s16)-delta;
        } else {
            lbl_803385E8 = 0;
            *(s32 *)(buffer + 24) = 0;
            *(s16 *)(buffer + 28) = 0;
        }
    }
    {
        s32 value = lbl_803385EC;
        delta = value / 160;
        if (delta != 0) {
            if (delta > 20) delta = 20;
            if (delta < -20) delta = -20;
            *(s32 *)(buffer + 30) = value;
            lbl_803385EC -= delta * 160;
            *(s16 *)(buffer + 34) = (s16)-delta;
        } else {
            lbl_803385EC = 0;
            *(s32 *)(buffer + 30) = 0;
            *(s16 *)(buffer + 34) = 0;
        }
    }
    {
        s32 value = lbl_803385F0;
        delta = value / 160;
        if (delta != 0) {
            if (delta > 20) delta = 20;
            if (delta < -20) delta = -20;
            *(s32 *)(buffer + 36) = value;
            lbl_803385F0 -= delta * 160;
            *(s16 *)(buffer + 40) = (s16)-delta;
        } else {
            lbl_803385F0 = 0;
            *(s32 *)(buffer + 36) = 0;
            *(s16 *)(buffer + 40) = 0;
        }
    }
    {
        s32 value = lbl_803385F4;
        delta = value / 160;
        if (delta != 0) {
            if (delta > 20) delta = 20;
            if (delta < -20) delta = -20;
            *(s32 *)(buffer + 42) = value;
            lbl_803385F4 -= delta * 160;
            *(s16 *)(buffer + 46) = (s16)-delta;
        } else {
            lbl_803385F4 = 0;
            *(s32 *)(buffer + 42) = 0;
            *(s16 *)(buffer + 46) = 0;
        }
    }
    {
        s32 value = lbl_803385F8;
        delta = value / 160;
        if (delta != 0) {
            if (delta > 20) delta = 20;
            if (delta < -20) delta = -20;
            *(s32 *)(buffer + 48) = value;
            lbl_803385F8 -= delta * 160;
            *(s16 *)(buffer + 52) = (s16)-delta;
        } else {
            lbl_803385F8 = 0;
            *(s32 *)(buffer + 48) = 0;
            *(s16 *)(buffer + 52) = 0;
        }
    }
    func_801BEECC(buffer, 54);
}



extern s32 lbl_803385D8;
extern s32 lbl_803385E4;
extern s32 lbl_803385F0;
extern s32 lbl_803385DC;
extern s32 lbl_803385E8;
extern s32 lbl_803385F4;
extern s32 lbl_803385E0;
extern s32 lbl_803385EC;
extern s32 lbl_803385F8;

void fn_801D5120(void *voice)
{
    lbl_803385D8 += *(s16 *)((u8 *)voice + 0x52);
    lbl_803385E4 += *(s16 *)((u8 *)voice + 0x54);
    lbl_803385F0 += *(s16 *)((u8 *)voice + 0x56);
    lbl_803385DC += *(s16 *)((u8 *)voice + 0x58);
    lbl_803385E8 += *(s16 *)((u8 *)voice + 0x5A);
    lbl_803385F4 += *(s16 *)((u8 *)voice + 0x5C);
    lbl_803385E0 += *(s16 *)((u8 *)voice + 0x5E);
    lbl_803385EC += *(s16 *)((u8 *)voice + 0x60);
    lbl_803385F8 += *(s16 *)((u8 *)voice + 0x62);
}

extern u32 lbl_80338608;

u32 fn_801D51B4(void)
{
    return lbl_80338608;
}

extern u32 lbl_80338608;
extern u16 lbl_80320B40[];

void fn_801D51BC(void *voice)
{
    u8 *v = voice;
    u8 *base = (u8 *)lbl_80320B40;
    u8 *dst;
    u8 *src;
    u32 sync;
    lbl_80338608++;
    dst = base + *(u32 *)(v + 0x18) * 0xec;
    src = v + 0x138;
    sync = *(u32 *)(v + 0x1c);
    /* With no updates, read back the DSP-owned live fields. */
    if (sync == 0) {
        *(u16 *)(src + 0xe) = *(u16 *)(dst + 0xe);
        *(u16 *)(src + 0x64) = *(u16 *)(dst + 0x64);
        *(u16 *)(src + 0x7a) = *(u16 *)(dst + 0x7a);
        *(u16 *)(src + 0x7c) = *(u16 *)(dst + 0x7c);
        return;
    }
    /* Full synchronization copies the original 0xd0-byte PB prefix. */
    if (sync & 0x80000000) {
        *(u32 *)(dst + 0x0) = *(u32 *)(src + 0x0);
        *(u32 *)(dst + 0x4) = *(u32 *)(src + 0x4);
        *(u32 *)(dst + 0x8) = *(u32 *)(src + 0x8);
        *(u32 *)(dst + 0xc) = *(u32 *)(src + 0xc);
        *(u32 *)(dst + 0x10) = *(u32 *)(src + 0x10);
        *(u32 *)(dst + 0x14) = *(u32 *)(src + 0x14);
        *(u32 *)(dst + 0x18) = *(u32 *)(src + 0x18);
        *(u32 *)(dst + 0x1c) = *(u32 *)(src + 0x1c);
        *(u32 *)(dst + 0x20) = *(u32 *)(src + 0x20);
        *(u32 *)(dst + 0x24) = *(u32 *)(src + 0x24);
        *(u32 *)(dst + 0x28) = *(u32 *)(src + 0x28);
        *(u32 *)(dst + 0x2c) = *(u32 *)(src + 0x2c);
        *(u32 *)(dst + 0x30) = *(u32 *)(src + 0x30);
        *(u32 *)(dst + 0x34) = *(u32 *)(src + 0x34);
        *(u32 *)(dst + 0x38) = *(u32 *)(src + 0x38);
        *(u32 *)(dst + 0x3c) = *(u32 *)(src + 0x3c);
        *(u32 *)(dst + 0x40) = *(u32 *)(src + 0x40);
        *(u32 *)(dst + 0x44) = *(u32 *)(src + 0x44);
        *(u32 *)(dst + 0x48) = *(u32 *)(src + 0x48);
        *(u32 *)(dst + 0x4c) = *(u32 *)(src + 0x4c);
        *(u32 *)(dst + 0x50) = *(u32 *)(src + 0x50);
        *(u32 *)(dst + 0x54) = *(u32 *)(src + 0x54);
        *(u32 *)(dst + 0x58) = *(u32 *)(src + 0x58);
        *(u32 *)(dst + 0x5c) = *(u32 *)(src + 0x5c);
        *(u32 *)(dst + 0x60) = *(u32 *)(src + 0x60);
        *(u32 *)(dst + 0x64) = *(u32 *)(src + 0x64);
        *(u32 *)(dst + 0x68) = *(u32 *)(src + 0x68);
        *(u32 *)(dst + 0x6c) = *(u32 *)(src + 0x6c);
        *(u32 *)(dst + 0x70) = *(u32 *)(src + 0x70);
        *(u32 *)(dst + 0x74) = *(u32 *)(src + 0x74);
        *(u32 *)(dst + 0x78) = *(u32 *)(src + 0x78);
        *(u32 *)(dst + 0x7c) = *(u32 *)(src + 0x7c);
        *(u32 *)(dst + 0x80) = *(u32 *)(src + 0x80);
        *(u32 *)(dst + 0x84) = *(u32 *)(src + 0x84);
        *(u32 *)(dst + 0x88) = *(u32 *)(src + 0x88);
        *(u32 *)(dst + 0x8c) = *(u32 *)(src + 0x8c);
        *(u32 *)(dst + 0x90) = *(u32 *)(src + 0x90);
        *(u32 *)(dst + 0x94) = *(u32 *)(src + 0x94);
        *(u32 *)(dst + 0x98) = *(u32 *)(src + 0x98);
        *(u32 *)(dst + 0x9c) = *(u32 *)(src + 0x9c);
        *(u32 *)(dst + 0xa0) = *(u32 *)(src + 0xa0);
        *(u32 *)(dst + 0xa4) = *(u32 *)(src + 0xa4);
        *(u32 *)(dst + 0xa8) = *(u32 *)(src + 0xa8);
        *(u32 *)(dst + 0xac) = *(u32 *)(src + 0xac);
        *(u32 *)(dst + 0xb0) = *(u32 *)(src + 0xb0);
        *(u32 *)(dst + 0xb4) = *(u32 *)(src + 0xb4);
        *(u32 *)(dst + 0xb8) = *(u32 *)(src + 0xb8);
        *(u32 *)(dst + 0xbc) = *(u32 *)(src + 0xbc);
        *(u32 *)(dst + 0xc0) = *(u32 *)(src + 0xc0);
        *(u32 *)(dst + 0xc4) = *(u32 *)(src + 0xc4);
        *(u32 *)(dst + 0xc8) = *(u32 *)(src + 0xc8);
        *(u32 *)(dst + 0xcc) = *(u32 *)(src + 0xcc);
        {
            u32 count = *(u32 *)(v + 0x28);
            if (count) {
                u32 *local = (u32 *)(v + 0x34);
                u32 *patch = (u32 *)(base + (*(u32 *)(v + 0x18) << 8));
                patch += 0x12c0;
                {
                    u32 n = count;
                    while (n--)
                        *local++ = *patch++;
                }
            }
        }
        return;
    }
    /* Otherwise update only the fields selected by the sync mask. */
    if (sync & 0x1) {
        *(u16 *)(dst + 0x8) = *(u16 *)(src + 0x8);
        *(u16 *)(dst + 0xa) = *(u16 *)(src + 0xa);
    }
    if (sync & 0x2) {
        *(u16 *)(dst + 0xc) = *(u16 *)(src + 0xc);
    }
    if (sync & 4) {
        *(u16 *)(dst + 0xe) = *(u16 *)(src + 0xe);
    } else {
        *(u16 *)(src + 0xe) = *(u16 *)(dst + 0xe);
    }
    if (sync & 0x8) {
        *(u16 *)(dst + 0x10) = *(u16 *)(src + 0x10);
    }
    if (sync & 0x10) {
        *(u16 *)(dst + 0x12) = *(u16 *)(src + 0x12);
        *(u16 *)(dst + 0x14) = *(u16 *)(src + 0x14);
        *(u16 *)(dst + 0x16) = *(u16 *)(src + 0x16);
        *(u16 *)(dst + 0x18) = *(u16 *)(src + 0x18);
        *(u16 *)(dst + 0x1a) = *(u16 *)(src + 0x1a);
        *(u16 *)(dst + 0x1c) = *(u16 *)(src + 0x1c);
        *(u16 *)(dst + 0x1e) = *(u16 *)(src + 0x1e);
        *(u16 *)(dst + 0x20) = *(u16 *)(src + 0x20);
        *(u16 *)(dst + 0x22) = *(u16 *)(src + 0x22);
        *(u16 *)(dst + 0x24) = *(u16 *)(src + 0x24);
        *(u16 *)(dst + 0x26) = *(u16 *)(src + 0x26);
        *(u16 *)(dst + 0x28) = *(u16 *)(src + 0x28);
        *(u16 *)(dst + 0x2a) = *(u16 *)(src + 0x2a);
        *(u16 *)(dst + 0x2c) = *(u16 *)(src + 0x2c);
        *(u16 *)(dst + 0x2e) = *(u16 *)(src + 0x2e);
        *(u16 *)(dst + 0x30) = *(u16 *)(src + 0x30);
        *(u16 *)(dst + 0x32) = *(u16 *)(src + 0x32);
        *(u16 *)(dst + 0x34) = *(u16 *)(src + 0x34);
    }
    /* Updating all ITD parameters also clears the delay buffer. */
    if (sync & 0x40) {
        *(u16 *)(dst + 0x40) = *(u16 *)(src + 0x40);
        *(u16 *)(dst + 0x42) = *(u16 *)(src + 0x42);
    } else if (sync & 0x20) {
        *(u16 *)(dst + 0x36) = *(u16 *)(src + 0x36);
        *(u16 *)(dst + 0x38) = *(u16 *)(src + 0x38);
        *(u16 *)(dst + 0x3a) = *(u16 *)(src + 0x3a);
        *(u16 *)(dst + 0x3c) = *(u16 *)(src + 0x3c);
        *(u16 *)(dst + 0x3e) = *(u16 *)(src + 0x3e);
        *(u16 *)(dst + 0x40) = *(u16 *)(src + 0x40);
        *(u16 *)(dst + 0x42) = *(u16 *)(src + 0x42);
        {
            u32 *itd = *(u32 **)(v + 0x134);
            itd[0] = 0;
            itd[1] = 0;
            itd[2] = 0;
            itd[3] = 0;
            itd[4] = 0;
            itd[5] = 0;
            itd[6] = 0;
            itd[7] = 0;
            itd[8] = 0;
            itd[9] = 0;
            itd[10] = 0;
            itd[11] = 0;
            itd[12] = 0;
            itd[13] = 0;
            itd[14] = 0;
            itd[15] = 0;
        }
    }
    if (sync & 0x80) {
        *(u16 *)(dst + 0x44) = *(u16 *)(src + 0x44);
        *(u16 *)(dst + 0x46) = *(u16 *)(src + 0x46);
        *(u16 *)(dst + 0x48) = *(u16 *)(src + 0x48);
        *(u16 *)(dst + 0x4a) = *(u16 *)(src + 0x4a);
        *(u16 *)(dst + 0x4c) = *(u16 *)(src + 0x4c);
        {
            u32 count = *(u32 *)(v + 0x28);
            if (count) {
                u32 *local = (u32 *)(v + 0x34);
                u32 *patch = (u32 *)(base + (*(u32 *)(v + 0x18) << 8));
                patch += 0x12c0;
                {
                    u32 n = count;
                    while (n--)
                        *patch++ = *local++;
                }
            }
        }
    }
    if (sync & 0x100) {
        *(u16 *)(dst + 0x52) = *(u16 *)(src + 0x52);
        *(u16 *)(dst + 0x54) = *(u16 *)(src + 0x54);
        *(u16 *)(dst + 0x56) = *(u16 *)(src + 0x56);
        *(u16 *)(dst + 0x58) = *(u16 *)(src + 0x58);
        *(u16 *)(dst + 0x5a) = *(u16 *)(src + 0x5a);
        *(u16 *)(dst + 0x5c) = *(u16 *)(src + 0x5c);
        *(u16 *)(dst + 0x5e) = *(u16 *)(src + 0x5e);
        *(u16 *)(dst + 0x60) = *(u16 *)(src + 0x60);
        *(u16 *)(dst + 0x62) = *(u16 *)(src + 0x62);
    }
    /* A delta-only envelope update retains the DSP current volume. */
    if (sync & 0x400) {
        *(u16 *)(src + 0x64) = *(u16 *)(dst + 0x64);
        *(s16 *)(dst + 0x66) = *(s16 *)(src + 0x66);
    } else if (sync & 0x200) {
        *(u16 *)(dst + 0x64) = *(u16 *)(src + 0x64);
        *(s16 *)(dst + 0x66) = *(s16 *)(src + 0x66);
    }
    if (sync & 0x800) {
        *(u16 *)(dst + 0x68) = *(u16 *)(src + 0x68);
        *(u16 *)(dst + 0x6a) = *(u16 *)(src + 0x6a);
        *(u16 *)(dst + 0x6c) = *(u16 *)(src + 0x6c);
    }
    /* Address subfields may be updated individually or as one group. */
    if (sync & 0x1e000) {
        if (sync & 0x2000) {
            *(u16 *)(dst + 0x6e) = *(u16 *)(src + 0x6e);
        }
        if (sync & 0x4000) {
            *(u32 *)(dst + 0x72) = *(u32 *)(src + 0x72);
        }
        if (sync & 0x8000) {
            *(u32 *)(dst + 0x76) = *(u32 *)(src + 0x76);
        }
        if (sync & 0x10000) {
            *(u32 *)(dst + 0x7a) = *(u32 *)(src + 0x7a);
        } else {
            *(u32 *)(src + 0x7a) = *(u32 *)(dst + 0x7a);
        }
    } else if (sync & 0x1000) {
        *(u32 *)(dst + 0x6e) = *(u32 *)(src + 0x6e);
        *(u32 *)(dst + 0x72) = *(u32 *)(src + 0x72);
        *(u32 *)(dst + 0x76) = *(u32 *)(src + 0x76);
        *(u32 *)(dst + 0x7a) = *(u32 *)(src + 0x7a);
    } else {
        *(u16 *)(src + 0x7a) = *(u16 *)(dst + 0x7a);
        *(u16 *)(src + 0x7c) = *(u16 *)(dst + 0x7c);
    }
    if (sync & 0x20000) {
        *(u32 *)(dst + 0x7e) = *(u32 *)(src + 0x7e);
        *(u32 *)(dst + 0x82) = *(u32 *)(src + 0x82);
        *(u32 *)(dst + 0x86) = *(u32 *)(src + 0x86);
        *(u32 *)(dst + 0x8a) = *(u32 *)(src + 0x8a);
        *(u32 *)(dst + 0x8e) = *(u32 *)(src + 0x8e);
        *(u32 *)(dst + 0x92) = *(u32 *)(src + 0x92);
        *(u32 *)(dst + 0x96) = *(u32 *)(src + 0x96);
        *(u32 *)(dst + 0x9a) = *(u32 *)(src + 0x9a);
        *(u32 *)(dst + 0x9e) = *(u32 *)(src + 0x9e);
        *(u32 *)(dst + 0xa2) = *(u32 *)(src + 0xa2);
    }
    if (sync & 0x80000) {
        *(u16 *)(dst + 0xa6) = *(u16 *)(src + 0xa6);
        *(u16 *)(dst + 0xa8) = *(u16 *)(src + 0xa8);
    } else if (sync & 0x40000) {
        *(u16 *)(dst + 0xa6) = *(u16 *)(src + 0xa6);
        *(u16 *)(dst + 0xa8) = *(u16 *)(src + 0xa8);
        *(u16 *)(dst + 0xaa) = *(u16 *)(src + 0xaa);
        *(u16 *)(dst + 0xac) = *(u16 *)(src + 0xac);
        *(u16 *)(dst + 0xae) = *(u16 *)(src + 0xae);
        *(u16 *)(dst + 0xb0) = *(u16 *)(src + 0xb0);
        *(u16 *)(dst + 0xb2) = *(u16 *)(src + 0xb2);
    }
    if (sync & 0x100000) {
        *(u16 *)(dst + 0xb4) = *(u16 *)(src + 0xb4);
        *(u16 *)(dst + 0xb6) = *(u16 *)(src + 0xb6);
        *(u16 *)(dst + 0xb8) = *(u16 *)(src + 0xb8);
    }
}

typedef u16 AXSyncPB[0x76];

#pragma push /* fn_801D58C4 context */
static u32 srcCycles[5] = {
    3576, 3960, 5304, 6648, 6648,
};
static u32 mixCycles[16] = {
    0, 760, 760, 1470, 760, 1520, 1520, 2230,
    0, 1265, 1265, 2470, 1265, 2530, 2530, 3735,
};
static u32 auxCycles[32] = {
    0, 760, 760, 1470, 0, 1265, 1265, 2470,
    760, 1520, 1520, 2230, 760, 2025, 2025, 3230,
    0, 760, 760, 1470, 0, 1265, 1265, 2470,
    1265, 2025, 2025, 2735, 1265, 2530, 2530, 3735,
};

/* Isolated MWCC BSS array [64]. */
static AXSyncPB *const syncPBs = (AXSyncPB *)lbl_80320B40;
/* Isolated MWCC BSS array [0x1000]. */
static u8 *const syncITD = (u8 *)lbl_80320B40 + 0x3B00;
/* Isolated MWCC BSS array [0x4000]. */
static u8 *const syncUpdates = (u8 *)lbl_80320B40 + 0x4B00;

void fn_801D58C4(u32 commandCycles)
{
    typedef struct AXSyncVoice {
        struct AXSyncVoice *next;
        u8 pad04[0x14];
        u32 index;
        u32 sync;
        u32 depop;
        u32 updateRead;
        u32 updateCount;
        u32 pad2c;
        void *updateWrite;
        u8 updateData[0x100];
        void *itd;
        u16 pb[0x76];
    } AXSyncVoice;
    extern u32 lbl_80338600;
    extern u32 lbl_80338604;
    extern u32 lbl_80338608;
    extern void func_801BEEA0(void *, unsigned long);
    extern void func_801BEECC(void *, unsigned long);
    extern u32 fn_801D3F30(void);
    extern void *fn_801D35E4(unsigned int priority);
    extern void fn_801D5120(void *voice);
    extern void fn_801D51BC(void *voice);
    extern void fn_801D3744(void *node);

    u32 cycles;
    u32 priority;
    AXSyncVoice *voice;
    u16 *pb;

    lbl_80338608 = 0;
    func_801BEEA0(syncPBs, 0x3b00);
    func_801BEEA0(syncITD, 0x1000);
    cycles = 0xaa10 + fn_801D3F30() + commandCycles;
    for (priority = 31; priority != 0; --priority) {
        voice = fn_801D35E4(priority);
        while (voice != 0) {
            if (voice->depop != 0)
                fn_801D5120(syncPBs[voice->index]);
            if (voice->pb[7] == 1 || voice->updateCount != 0) {
                if (voice->pb[4] != 2)
                    cycles += srcCycles[voice->pb[0x53]];
                cycles += ((auxCycles[(voice->pb[6] >> 9) & 31] + (mixCycles[voice->pb[6] & 15] + auxCycles[(voice->pb[6] >> 4) & 31])) + 0x8c);
                if (lbl_80338600 > cycles) {
                    fn_801D51BC(voice);
                } else {
                    if ((pb = syncPBs[voice->index])[7] == 1)
                        fn_801D5120(pb);
                    pb[7] = pb[0x22] = pb[0x23] = pb[0x24] = pb[0x25] = pb[0x26] = 0;
                    voice->pb[7] = 0;
                    fn_801D3744(voice);
                }
            } else {
                fn_801D51BC(voice);
            }
            voice->sync = 0;
            voice->depop = 0;
            voice->updateCount = 0;
            voice->updateRead = 0;
            voice->updateWrite = voice->updateData;
            voice = voice->next;
        }
    }
    lbl_80338604 = cycles;
    voice = fn_801D35E4(0);
    while (voice != 0) {
        if (voice->depop != 0)
            fn_801D5120(syncPBs[voice->index]);
        voice->depop = 0;
        syncPBs[voice->index][0x26] = 0;
        syncPBs[voice->index][0x25] = 0;
        syncPBs[voice->index][0x24] = 0;
        syncPBs[voice->index][0x23] = 0;
        syncPBs[voice->index][0x22] = 0;
        syncPBs[voice->index][0x7] = 0;
        voice = voice->next;
    }
    func_801BEECC(syncPBs, 0x3b00);
    func_801BEECC(syncITD, 0x1000);
    func_801BEECC(syncUpdates, 0x4000);
}
#pragma pop

extern u16 lbl_80320B40[];

void* fn_801D5B2C(void)
{
    return lbl_80320B40;
}

void fn_801D5B38(void *voice)
{
    u8 *p = voice;
    *(u16 *)(p + 0x146) = 0;
    *(u16 *)(p + 0x16E) = 0;
    *(u32 *)(p + 0x1C) = 0xA4;
    *(u32 *)(p + 0x28) = 0;
    *(u32 *)(p + 0x24) = 0;
    *(void **)(p + 0x30) = p + 0x34;
    *(u16 *)(p + 0x184) = 0;
    *(u16 *)(p + 0x182) = 0;
    *(u16 *)(p + 0x180) = 0;
    *(u16 *)(p + 0x17E) = 0;
    *(u16 *)(p + 0x17C) = 0;
}

typedef struct AXInitStorage {
    u8 pb[0x3B00];
    u8 itd[0x1000];
    u8 update[0x4000];
    u8 voice[0x8900];
} AXInitStorage;

extern u32 lbl_80338600;

extern u32 lbl_80338604;

#pragma push /* fn_801D5B74 context */
u16 lbl_80320B40[0x8A00];
void fn_801D5B74(void)
{
  u32 *clear;
  u8 *pb;
  int zero;
  u8 *itd;
  unsigned short pbSize;
  u8 *update;
  u8 *voice;
  u32 i;
  u8 *voiceParams;
  int itdLowOffset;
  u32 count;
  zero = 0;
  lbl_80338600 = (*((u32 *) 0x800000F8)) / 400;
  lbl_80338604 = zero;
  clear = (u32*)((AXInitStorage *)lbl_80320B40)->pb;
  for (count = 0x3B00 / 4; count != zero; count--)
  {
    *(clear++) = zero;
  }

  itdLowOffset = 0x3A;
  clear = (u32*)((u8*)lbl_80320B40+0x3b00);
  for (count = 0x1000 / 4; count != zero; count--)
  {
    *(clear++) = zero;
  }

  clear = (u32*)((u8*)lbl_80320B40+0x8b00);
  for (count = 0x8900 / 4; count != zero; count--)
  {
    *(clear++) = zero;
  }

  pb = ((AXInitStorage *)lbl_80320B40)->pb;
  itd = ((AXInitStorage *)lbl_80320B40)->itd;
  update = ((AXInitStorage *)lbl_80320B40)->update;
  voice = ((AXInitStorage *)lbl_80320B40)->voice;
  for (i = zero; i < 64; i++, pb += 0xEC, itd += 0x40, update += 0x100, voice += 0x224)
  {
    *((u32 *) (voice + 0x18)) = i;
    *((void **) (voice + 0x30)) = voice + 0x34;
    *((void **) (voice + 0x134)) = itd;
    *((u16 *) (voice + 0x146)) = zero;
    voiceParams = voice;
    *((u16 *) (voiceParams + 0x16E)) = zero;
    *((u32 *) (voiceParams + 0x1C)) = 0xA4;
    *((u32 *) (voiceParams + 0x28)) = zero;
    *((u32 *) (voiceParams + 0x24)) = zero;
    *((void **) (voiceParams + 0x30)) = voiceParams + 0x34;
    *((u16 *) (voiceParams + 0x184)) = zero;
    pbSize = 0xEC;
    *((u16 *) (voiceParams + 0x182)) = zero;
    *((u16 *) (voiceParams + 0x180)) = zero;
    *((u16 *) (voiceParams + 0x17E)) = zero;
    *((u16 *) (voiceParams + 0x17C)) = zero;
    if (i == 63)
    {
      *((u16 *) (voiceParams + 0x138)) = (*((u16 *) (voiceParams + 0x13A)) = (*((u16 *) (pb + zero)) = (*((u16 *) (pb + 2)) = zero)));
    }
    else
    {
      *((u16 *) (voiceParams + 0x138)) = ((u32) (pb + pbSize)) >> 16;
      *((u16 *) (voiceParams + 0x13A)) = (u32) (pb + pbSize);
      *((u16 *) (pb + zero)) = ((u32) (pb + pbSize)) >> 16;
      *((u16 *) (pb + 2)) = (u32) (pb + pbSize);
    }
    *((u16 *) (voiceParams + 0x13C)) = ((u32) pb) >> 16;
    *((u16 *) (voiceParams + 0x13E)) = (u32) pb;
    *((u16 *) (pb + 4)) = ((u32) pb) >> 16;
    *((u16 *) (pb + 6)) = (u32) pb;
    *((u16 *) (voiceParams + 0x170)) = ((u32) itd) >> 16;
    *((u16 *) (voiceParams + 0x172)) = (u32) itd;
    *((u16 *) (pb + 0x38)) = ((u32) itd) >> 16;
    *((u16 *) (pb + itdLowOffset)) = (u32) itd;
    *((u16 *) (voiceParams + 0x186)) = ((u32) update) >> 16;
    *((u16 *) (voiceParams + 0x188)) = (u32) update;
    *((u16 *) (pb + 0x4E)) = ((u32) update) >> 16;
    *((u16 *) (pb + 0x50)) = (u32) update;
    *((u32 *) (voiceParams + 0xC)) = 1;
    fn_801D3724(voiceParams);
  }

  func_801BEECC(((AXInitStorage *)lbl_80320B40)->pb, 0x3B00);
}
#pragma pop

void fn_801D5D70(void *voice, u32 type)
{
    BOOL enabled = fn_801C0D3C();
    u16 *pb = (u16 *)((u8 *)voice + 0x138);

    switch (type) {
    case 0:
        pb[4] = 2;
        break;
    case 1:
        pb[4] = 1;
        break;
    case 2:
        pb[4] = 0;
        pb[5] = 0;
        break;
    case 3:
        pb[4] = 0;
        pb[5] = 1;
        break;
    case 4:
        pb[4] = 0;
        pb[5] = 2;
        break;
    }
    *(u32 *)((u8 *)voice + 0x1C) |= 1;
    fn_801C0D64(enabled);
}

void fn_801D5E34(void *voice, u16 active)
{
    BOOL enabled = fn_801C0D3C();
    *(u16 *)((u8 *)voice + 0x146) = active;
    *(u32 *)((u8 *)voice + 0x1C) |= 4;
    if (active == 0)
        *(u32 *)((u8 *)voice + 0x20) = 1;
    fn_801C0D64(enabled);
}

void fn_801D5E90(void *voice, u16 type)
{
    BOOL enabled = fn_801C0D3C();
    *(u16 *)((u8 *)voice + 0x148) = type;
    *(u32 *)((u8 *)voice + 0x1C) |= 8;
    fn_801C0D64(enabled);
}

void fn_801D5EDC(void *voice)
{
    BOOL enabled = fn_801C0D3C();
    *(u16 *)((u8 *)voice + 0x16E) = 1;
    *(u16 *)((u8 *)voice + 0x17A) = 0;
    *(u16 *)((u8 *)voice + 0x178) = 0;
    *(u16 *)((u8 *)voice + 0x176) = 0;
    *(u16 *)((u8 *)voice + 0x174) = 0;
    *(u32 *)((u8 *)voice + 0x1C) &= ~0x40;
    *(u32 *)((u8 *)voice + 0x1C) |= 0x20;
    fn_801C0D64(enabled);
}

void fn_801D5F40(void *voice, u16 volume, u16 delta)
{
    BOOL enabled = fn_801C0D3C();
    *(u16 *)((u8 *)voice + 0x178) = volume;
    *(u16 *)((u8 *)voice + 0x17A) = delta;
    *(u32 *)((u8 *)voice + 0x1C) |= 0x40;
    fn_801C0D64(enabled);
}

void fn_801D5F9C(void *voice, const u32 *source)
{
    u32 *destination = (u32 *)((u8 *)voice + 0x1A6);
    BOOL enabled = fn_801C0D3C();

    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
    destination[3] = source[3];

    switch (((const u16 *)source)[1]) {
    case 0:
        break;
    case 10:
        destination[4] = 0;
        destination[5] = 0;
        destination[6] = 0;
        destination[7] = 0;
        destination[8] = 0;
        destination[9] = 0;
        destination[10] = 0;
        destination[11] = 0;
        destination[12] = 0x08000000;
        destination[13] = 0;
        break;
    case 25:
        destination[4] = 0;
        destination[5] = 0;
        destination[6] = 0;
        destination[7] = 0;
        destination[8] = 0;
        destination[9] = 0;
        destination[10] = 0;
        destination[11] = 0;
        destination[12] = 0x01000000;
        destination[13] = 0;
        break;
    }
    *(u32 *)((u8 *)voice + 0x1C) &= ~0x1E000;
    *(u32 *)((u8 *)voice + 0x1C) |= 0x21000;
    fn_801C0D64(enabled);
}

void fn_801D60AC(void *voice, u16 value)
{
    BOOL enabled = fn_801C0D3C();
    *(u16 *)((u8 *)voice + 0x1a6) = value;
    *(u32 *)((u8 *)voice + 0x1c) |= 0x2000;
    fn_801C0D64(enabled);
}

void fn_801D60F8(void *voice, u32 address)
{
    BOOL enabled = fn_801C0D3C();
    *(u16 *)((u8 *)voice + 0x1aa) = address >> 16;
    *(u16 *)((u8 *)voice + 0x1ac) = address;
    *(u32 *)((u8 *)voice + 0x1c) |= 0x4000;
    fn_801C0D64(enabled);
}

void fn_801D614C(void *voice, u32 address)
{
    BOOL enabled = fn_801C0D3C();
    *(u16 *)((u8 *)voice + 0x1AE) = address >> 16;
    *(u16 *)((u8 *)voice + 0x1B0) = address;
    *(u32 *)((u8 *)voice + 0x1C) |= 0x8000;
    fn_801C0D64(enabled);
}

void fn_801D61A0(void *voice, const u32 *source)
{
    u32 *destination = (u32 *)((u8 *)voice + 0x1B6);
    BOOL enabled = fn_801C0D3C();

    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
    destination[3] = source[3];
    destination[4] = source[4];
    destination[5] = source[5];
    destination[6] = source[6];
    destination[7] = source[7];
    destination[8] = source[8];
    destination[9] = source[9];

    *(u32 *)((u8 *)voice + 0x1C) |= 0x20000;
    fn_801C0D64(enabled);
}

void fn_801D6244(void *voice, const u16 *source)
{
    u16 *destination = (u16 *)((u8 *)voice + 0x1DE);
    BOOL enabled = fn_801C0D3C();

    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
    destination[3] = source[3];
    destination[4] = source[4];
    destination[5] = source[5];
    destination[6] = source[6];

    *(u32 *)((u8 *)voice + 0x1C) &= ~0x80000;
    *(u32 *)((u8 *)voice + 0x1C) |= 0x40000;
    fn_801C0D64(enabled);
}

extern const float lbl_80339738;

extern unsigned int func_801B3124(double value);

void fn_801D62DC(void *voice, float ratio)
{
    u32 fixed;
    BOOL enabled;

    enabled = fn_801C0D3C();
    ratio = lbl_80339738 * ratio;
    fixed = func_801B3124(ratio);
    if (func_801B3124(ratio) > 0x40000)
        fixed = 0x40000;
    *(u16 *)((u8 *)voice + 0x1DE) = fixed >> 16;
    *(u16 *)((u8 *)voice + 0x1E0) = fixed;
    *(u32 *)((u8 *)voice + 0x1C) |= 0x80000;
    fn_801C0D64(enabled);
}



u32 fn_801D63E0(void)
{
    extern u32 lbl_80338600;
    return lbl_80338600;
}

extern u32 lbl_80338604;

u32 fn_801D63E8(void) {
    return lbl_80338604;
}

extern unsigned char *lbl_80338610;
extern u32 lbl_80338614;
extern u32 lbl_80338618;
extern u32 lbl_8033861C;

void *fn_801D63F0(void)
{
    void *slot;
    if (lbl_8033861C) {
        slot = lbl_80338610 + lbl_80338618++ * 0x38;
        lbl_80338618 %= lbl_80338614;
        return slot;
    }
    return 0;
}

typedef struct AXFXHiDelayLine {
    int input;
    int output;
    int length;
    float *buffer;
    float last;
} AXFXHiDelayLine;

typedef struct AXFXHiState {
    AXFXHiDelayLine allpass[9];
    AXFXHiDelayLine comb[9];
    float coloration;
    float combCoef[9];
    float lpLast[3];
    float mix;
    float damping;
    int preDelayTime;
    float crosstalk;
    float *preDelayLine[3];
    float *preDelayPtr[3];
} AXFXHiState;

extern void* (*lbl_80337ED8)(u32 size);
extern float fn_801F5AD8(float base, float exponent);

extern inline void reverbSetDelay(AXFXHiDelayLine* dl, long lag)
{
    dl->output = dl->input - lag * 4;
    while (dl->output < 0) {
        dl->output += dl->length;
    }
};

extern inline void reverbCreateDelay(AXFXHiDelayLine* dl, long maxLength)
{
    dl->length = maxLength * 4;
    dl->buffer = lbl_80337ED8(maxLength << 2);
    memset_like(dl->buffer, 0, maxLength << 2);
    dl->last = 0.0f;
    reverbSetDelay(dl, maxLength >> 1);
    dl->input = 0;
    dl->output = 0;
};

extern int lbl_802527E0[];

BOOL fn_801D6438(AXFXHiState* rv, float coloration,
                          float time, float mix, float damping, float preDelay,
                          float crosstalk)
{
    u8 i;
    u8 k;

    if ((coloration < 0.0f) || (coloration > 1.0f) || (time < 0.01f) ||
        (time > 10.0f) || (mix < 0.0f) || (mix > 1.0f) || (crosstalk < 0.0f) ||
        (crosstalk > 1.0f) || (damping < 0.0f) || (damping > 1.0f) ||
        (preDelay < 0.0f) || (preDelay > 0.1f))
    {
        return 0;
    }
    memset_like(rv, 0, sizeof(AXFXHiState));
    for (k = 0; k < 3; k++) {
        for (i = 0; i < 3; i++) {
            reverbCreateDelay(&rv->comb[i + k * 3], lbl_802527E0[i] + 2);
            reverbSetDelay(&rv->comb[i + k * 3], lbl_802527E0[i]);
            rv->combCoef[i + k * 3] =
                fn_801F5AD8(10.0f, (lbl_802527E0[i] * -3) / (32000.0f * time));
        }
        for (i = 0; i < 2; i++) {
            reverbCreateDelay(&rv->allpass[i + k * 3], lbl_802527E0[i + 3] + 2);
            reverbSetDelay(&rv->allpass[i + k * 3], lbl_802527E0[i + 3]);
        }
        reverbCreateDelay(&rv->allpass[2 + k * 3], lbl_802527E0[k + 5] + 2);
        reverbSetDelay(&rv->allpass[2 + k * 3], lbl_802527E0[k + 5]);
        rv->lpLast[k] = 0.0f;
    }
    rv->coloration = coloration;
    rv->mix = mix;
    rv->crosstalk = crosstalk;
    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = (1.0f - (0.05f + (0.8f * rv->damping)));
    if (0.0f != preDelay) {
        rv->preDelayTime = (32000.0f * preDelay);
        for (i = 0; i < 3; i++) {
            rv->preDelayLine[i] = lbl_80337ED8(rv->preDelayTime * 4);
            memset_like(rv->preDelayLine[i], 0, rv->preDelayTime * 4);
            rv->preDelayPtr[i] = rv->preDelayLine[i];
        }
    } else {
        rv->preDelayTime = 0;
        for (i = 0; i < 3; i++) {
            rv->preDelayPtr[i] = 0;
            rv->preDelayLine[i] = 0;
        }
    }
    return 1;
}

extern void (*lbl_80337EDC)(void *);

extern BOOL fn_801D6438(AXFXHiState *, float, float, float, float, float, float);

BOOL fn_801D6924(AXFXHiState *rv, float coloration, float time, float mix,
                 float damping, float preDelay, float crosstalk)
{
    u8 i;
    if (coloration < 0.0f || coloration > 1.0f ||
        time < 0.01f || time > 10.0f ||
        mix < 0.0f || mix > 1.0f ||
        crosstalk < 0.0f || crosstalk > 1.0f ||
        damping < 0.0f || damping > 1.0f ||
        preDelay < 0.0f || preDelay > 100.0f)
        return 0;

    rv->coloration = coloration;
    rv->mix = mix;
    rv->crosstalk = crosstalk;
    rv->damping = damping;
    if (rv->damping < 0.05f)
        rv->damping = 0.05f;
    rv->damping = 1.0f - (0.05f + 0.8f * rv->damping);

    for (i = 0; i < 9; i++)
        lbl_80337EDC(rv->allpass[i].buffer);
    for (i = 0; i < 9; i++)
        lbl_80337EDC(rv->comb[i].buffer);
    if (rv->preDelayTime != 0) {
        for (i = 0; i < 3; i++)
            lbl_80337EDC(rv->preDelayLine[i]);
    }
    return fn_801D6438(rv, coloration, time, mix, damping, preDelay, crosstalk);
}

INCLUDE_ASM(fn_801D6CC0)
{
#include "asm/nonmatchings/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D6CC0.s"
}

typedef struct AXFXReverbHIDelayLine {
    s32 inPoint;
    s32 outPoint;
    s32 length;
    float *inputs;
    float lastOutput;
} AXFXReverbHIDelayLine;

typedef struct AXFXReverbHIWork {
    AXFXReverbHIDelayLine allpass[9];
    AXFXReverbHIDelayLine comb[9];
    unsigned char remaining[0x3C];
    s32 preDelayTime;
    unsigned char padding[4];
    float *preDelayLine[3];
} AXFXReverbHIWork;

extern void (*lbl_80337EDC)(void* ptr);

void fn_801D71CC(AXFXReverbHIWork *rv)
{
#pragma push
#pragma peephole off

    u8 i;
    for (i = 0; i < 9; i++)
        lbl_80337EDC(rv->allpass[i].inputs);
    for (i = 0; i < 9; i++)
        lbl_80337EDC(rv->comb[i].inputs);
    if (rv->preDelayTime != 0) {
        for (i = 0; i < 3; i++)
            lbl_80337EDC(rv->preDelayLine[i]);
    }
}
#pragma pop

typedef struct AXFXHiInitSettings {
    AXFXHiState work;
    u8 disabled;
    float coloration, mix, time, damping, preDelay, crosstalk;
} AXFXHiInitSettings;

BOOL fn_801D72C8(AXFXHiInitSettings *state)
{
#pragma push
#pragma peephole off

    BOOL result;
    BOOL enabled;

    enabled = fn_801C0D3C();
    state->disabled = 0;

    result = fn_801D6438(&state->work,
        state->coloration,
        state->time,
        state->mix,
        state->damping,
        state->preDelay,
        state->crosstalk);
    fn_801C0D64(enabled);
    return result;
}
#pragma pop

BOOL fn_801D7338(void *object)
{
#pragma push
#pragma peephole off

    extern void fn_801D71CC(void *object);
    BOOL enabled = fn_801C0D3C();
    fn_801D71CC(object);
    return fn_801C0D64(enabled), 1;
}
#pragma pop

typedef struct ReverbHISettings {
    u32 internal[0x1c4 / 4];
    u8 disable;
    float coloration;
    float mix;
    float time;
    float damping;
    float preDelay;
    float crosstalk;
} ReverbHISettings;

extern BOOL fn_801D6924(void *state, float coloration, float time,
                       float mix, float damping, float preDelay, float crosstalk);

BOOL fn_801D7384(ReverbHISettings * const state)
{
#pragma push
#pragma peephole off

    BOOL enabled = fn_801C0D3C();
    state->disable = 1;
    fn_801D6924(state, state->coloration, state->time, state->mix,
               state->damping, state->preDelay, state->crosstalk);
    state->disable = 0;
    fn_801C0D64(enabled);
    return 1;
}
#pragma pop

typedef struct AXFXHiBuffers {
    s32 *left;
    s32 *right;
    s32 *surround;
} AXFXHiBuffers;

typedef struct AXFXReverbHiWork {
    AXFXHiState work;
    unsigned char disabled;
} AXFXReverbHiWork;

extern void fn_801D6B30(int *left, int *right, float a, float b);

extern void fn_801D6CC0(int *buffer, AXFXHiState *work, s32 channel);

void fn_801D73F8(AXFXHiBuffers *buffers, AXFXReverbHiWork *state)
{
#pragma push
#pragma peephole off

    unsigned char channel;
    int *left;
    int *right;
    int *surround;
    if (state->disabled != 0)
        return;
    surround = buffers->surround;
    right = buffers->right;
    left = buffers->left;
    for (channel = 0; channel < 3; channel++) {
        switch (channel) {
        case 0:
            if (0.0f != state->work.crosstalk)
                fn_801D6B30(left, right,
                    0.5f * state->work.crosstalk,
                    1.0f - 0.5f * state->work.crosstalk);
            fn_801D6CC0(left, &state->work, 0);
            break;
        case 1:
            fn_801D6CC0(right, &state->work, 1);
            break;
        case 2:
            fn_801D6CC0(surround, &state->work, 2);
            break;
        }
    }
}
#pragma pop

typedef struct AXFXStdDelayLine {
    s32 input;
    s32 output;
    s32 length;
    float* buffer;
    float lastOutput;
} AXFXStdDelayLine;

typedef struct AXFXStdWork {
    AXFXStdDelayLine allpass[6];
    AXFXStdDelayLine comb[6];
    float coloration;
    float combCoef[6];
    float lpLastout[3];
    float mix;
    float damping;
    s32 preDelayTime;
    float* preDelayLine[3];
    float* preDelayPtr[3];
} AXFXStdWork;


extern s32 lbl_80252800[4];


s32 fn_801D74FC(AXFXStdWork *rv, float coloration, float time, float mix, float damping, float preDelay)
{
    u8 i, k;
    float timeSamples;
    if (coloration < 0.0f || coloration > 1.0f || time < 0.01f || time > 10.0f ||
        mix < 0.0f || mix > 1.0f || damping < 0.0f || damping > 1.0f ||
        preDelay < 0.0f || preDelay > 0.1f)
        return 0;
    memset_like(rv, 0, sizeof(AXFXStdWork));
    timeSamples = 32000.0f * time;
    for (k = 0; k < 3; k++) {
        for (i = 0; i < 2; i++) {
            {
                struct { int length, lag; } delay;
                delay.length = lbl_80252800[i] + 2;
                rv->comb[i + k * 2].length = delay.length * 4;
                rv->comb[i + k * 2].buffer = lbl_80337ED8(delay.length * 4);
                memset_like(rv->comb[i + k * 2].buffer, 0, delay.length * 4);
                rv->comb[i + k * 2].lastOutput = 0.0f;
                delay.lag = delay.length >> 1;
                rv->comb[i + k * 2].output = rv->comb[i + k * 2].input - delay.lag * sizeof(float);
                while (rv->comb[i + k * 2].output < 0)
                    rv->comb[i + k * 2].output += rv->comb[i + k * 2].length;
            }
            rv->comb[i + k * 2].input = 0;
            rv->comb[i + k * 2].output = 0;
            {
                rv->comb[i + k * 2].output = rv->comb[i + k * 2].input - lbl_80252800[i] * sizeof(float);
                while (rv->comb[i + k * 2].output < 0)
                    rv->comb[i + k * 2].output += rv->comb[i + k * 2].length;
            }
            rv->combCoef[i + k * 2] = fn_801F5AD8(10.0f, (float)(lbl_80252800[i] * -3) / timeSamples);
        }
        for (i = 0; i < 2; i++) {
            {
                int length;
                length = lbl_80252800[i + 2] + 2;
                rv->allpass[i + k * 2].length = length * 4;
                rv->allpass[i + k * 2].buffer = lbl_80337ED8(length * 4);
                memset_like(rv->allpass[i + k * 2].buffer, 0, length * 4);
                rv->allpass[i + k * 2].lastOutput = 0.0f;
                rv->allpass[i + k * 2].output = rv->allpass[i + k * 2].input - (length >> 1) * sizeof(float);
                while (rv->allpass[i + k * 2].output < 0)
                    rv->allpass[i + k * 2].output += rv->allpass[i + k * 2].length;
            }
            rv->allpass[i + k * 2].input = 0;
            rv->allpass[i + k * 2].output = 0;
            {
                rv->allpass[i + k * 2].output = rv->allpass[i + k * 2].input - lbl_80252800[i + 2] * sizeof(float);
                while (rv->allpass[i + k * 2].output < 0)
                    rv->allpass[i + k * 2].output += rv->allpass[i + k * 2].length;
            }
        }
        rv->lpLastout[k] = 0.0f;
    }
    rv->coloration = coloration;
    rv->mix = mix;
    rv->damping = damping;
    if (rv->damping < 0.05f)
        rv->damping = 0.05f;
    rv->damping = 1.0f - (0.05f + 0.8f * rv->damping);
    if (preDelay != 0.0f) {
        rv->preDelayTime = (s32)(32000.0f * preDelay);
        for (i = 0; i < 3; i++) {
            rv->preDelayLine[i] = lbl_80337ED8(rv->preDelayTime * sizeof(float));
            memset_like(rv->preDelayLine[i], 0, rv->preDelayTime * sizeof(float));
            rv->preDelayPtr[i] = rv->preDelayLine[i];
        }
    } else {
        rv->preDelayTime = 0;
        for (i = 0; i < 3; i++) {
            rv->preDelayLine[i] = rv->preDelayPtr[i] = 0;
        }
    }
    return 1;
}

extern void (*lbl_80337EDC)(void* ptr);

extern BOOL fn_801D74FC(AXFXStdWork* work, float coloration, float time, float mix, float damping, float preDelay);

BOOL fn_801D7908(AXFXStdWork* work, float coloration, float time, float mix, float damping, float preDelay)
{
    u8 i;
    if (coloration < 0.0f || coloration > 1.0f ||
        time < 0.01f || time > 10.0f ||
        mix < 0.0f || mix > 1.0f ||
        damping < 0.0f || damping > 1.0f ||
        preDelay < 0.0f || preDelay > 100.0f) {
        return 0;
    }
    work->coloration = coloration;
    work->mix = mix;
    work->damping = damping;
    if (work->damping < 0.05f) {
        work->damping = 0.05f;
    }
    work->damping = 1.0f - (0.05f + 0.8f * work->damping);
    for (i = 0; i < 6; i++) {
        lbl_80337EDC(work->allpass[i].buffer);
    }
    for (i = 0; i < 6; i++) {
        lbl_80337EDC(work->comb[i].buffer);
    }
    if (work->preDelayTime != 0) {
        for (i = 0; i < 3; i++) {
            lbl_80337EDC(work->preDelayLine[i]);
        }
    }
    return fn_801D74FC(work, coloration, time, mix, damping, preDelay);
}

INCLUDE_ASM(fn_801D7AF0)
{
#include "asm/nonmatchings/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D7AF0.s"
}

void fn_801D7EA4(void *work)
{
#pragma push
#pragma peephole off

    AXFXStdWork *state = work;
    u8 i;
    for (i = 0; i < 6; i++) {
        lbl_80337EDC(state->allpass[i].buffer);
    }
    for (i = 0; i < 6; i++) {
        lbl_80337EDC(state->comb[i].buffer);
    }
    if (state->preDelayTime != 0) {
        for (i = 0; i < 3; i++) {
            lbl_80337EDC(state->preDelayLine[i]);
        }
    }
}
#pragma pop

typedef struct SDKReverbStdWork {
    u8 state[0x13C];
    u8 tempDisable;
    float coloration;
    float mix;
    float time;
    float damping;
    float preDelay;
} SDKReverbStdWork;

typedef struct AXFXStdWork AXFXStdWork;

BOOL fn_801D7FA0(SDKReverbStdWork *work)
{
#pragma push
#pragma peephole off

    BOOL result;
    BOOL enabled;

    enabled = fn_801C0D3C();
    work->tempDisable = 0;
    result = fn_801D74FC((AXFXStdWork*)work, work->coloration, work->time,
                         work->mix, work->damping, work->preDelay);
    fn_801C0D64(enabled);
    return result;
}
#pragma pop

extern void fn_801D7EA4(void* work);

BOOL fn_801D800C(void* work)
{
#pragma push
#pragma peephole off

    register BOOL enabled = fn_801C0D3C();
    fn_801D7EA4(work);
    fn_801C0D64(enabled);
    return 1;
}
#pragma pop

extern BOOL fn_801D7908(AXFXStdWork *work, float coloration, float time,
                        float mix, float damping, float preDelay);

BOOL fn_801D8058(SDKReverbStdWork *reverb)
{
#pragma push
#pragma peephole off

    BOOL enabled = fn_801C0D3C();
    reverb->tempDisable = 1;
    fn_801D7908((AXFXStdWork *)reverb, reverb->coloration, reverb->time,
                reverb->mix, reverb->damping, reverb->preDelay);
    reverb->tempDisable = 0;
    fn_801C0D64(enabled);

    return 1;
}
#pragma pop



INCLUDE_ASM(fn_801D80F8)
{
#include "asm/nonmatchings/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D80F8.s"
}

INCLUDE_ASM(fn_801D8290)
{
#include "asm/nonmatchings/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D8290.s"
}

typedef struct AXFXChorusInitView {
    s32* buffer[3][3];
    u8 lastBlock;
    s32 history[3][4];
    u8 parameters[0x30];
    u32 currentSize;
    u32 currentPosition;
    u32 baseDelay;
    u32 variation;
    u32 period;
} AXFXChorusInitView;

extern void* (*lbl_80337ED8)(u32 size);

typedef struct AXFXChorusState AXFXChorusState;

extern BOOL fn_801D86CC(AXFXChorusState* chorus);

BOOL fn_801D847C(AXFXChorusInitView* chorus)
{
#pragma push
#pragma peephole off

    BOOL enabled;
    s32* samples[3];
    u32 i;

    enabled = fn_801C0D3C();
    chorus->buffer[0][0] = lbl_80337ED8(0x1680);
    if (chorus->buffer[0][0] != 0) {
        chorus->buffer[1][0] = chorus->buffer[0][0] + 480;
        chorus->buffer[2][0] = chorus->buffer[1][0] + 480;
        chorus->buffer[0][1] = chorus->buffer[0][0] + 160;
        chorus->buffer[1][1] = chorus->buffer[1][0] + 160;
        chorus->buffer[2][1] = chorus->buffer[2][0] + 160;
        chorus->buffer[0][2] = chorus->buffer[0][0] + 320;
        chorus->buffer[1][2] = chorus->buffer[1][0] + 320;
        chorus->buffer[2][2] = chorus->buffer[2][0] + 320;
        samples[0] = chorus->buffer[0][0];
        samples[1] = chorus->buffer[1][0];
        samples[2] = chorus->buffer[2][0];
        for (i = 0; i < 320; i++) {
            *samples[0]++ = 0;
            *samples[1]++ = 0;
            *samples[2]++ = 0;
        }
        chorus->lastBlock = 1;
        chorus->history[0][0] = chorus->history[0][1] = chorus->history[0][2] = chorus->history[0][3] = 0;
        chorus->history[1][0] = chorus->history[1][1] = chorus->history[1][2] = chorus->history[1][3] = 0;
        chorus->history[2][0] = chorus->history[2][1] = chorus->history[2][2] = chorus->history[2][3] = 0;
        chorus->currentSize = 480;
        chorus->currentPosition = 0;
        fn_801C0D64(enabled);
        return fn_801D86CC((AXFXChorusState*)chorus);
    }
    fn_801C0D64(enabled);
    return 0;
}
#pragma pop

typedef struct Effect867C { void* allocation; } Effect867C;

BOOL fn_801D867C(Effect867C* effect)
{
#pragma push
#pragma peephole off

    BOOL enabled;
    enabled = fn_801C0D3C();
    lbl_80337EDC(effect->allocation);
    fn_801C0D64(enabled);
    return 1;
}
#pragma pop

typedef struct AXFXChorusState {
    u8 buffers[0x24];
    u8 currentLast;
    u8 history[0x33];
    u32 readPosHi;
    u32 readPosLo;
    u32 pitchOffset;
    u32 pitchOffsetPeriodCount;
    u32 pitchOffsetPeriod;
    u8 resample[0x24];
    u32 baseDelay;
    u32 variation;
    u32 period;
} AXFXChorusState;

BOOL fn_801D86CC(AXFXChorusState* chorus)
{
#pragma push
#pragma peephole off

    BOOL enabled;
    enabled = fn_801C0D3C();
    chorus->readPosLo = 320 - ((chorus->baseDelay - 5) << 5);
    chorus->readPosHi = 0;
    chorus->readPosLo = (chorus->readPosLo + (chorus->currentLast - 1) * 160) % 480;
    chorus->pitchOffsetPeriod = ((chorus->period / 5) + 1) & ~1;
    chorus->pitchOffsetPeriodCount = chorus->pitchOffsetPeriod / 2;
    chorus->pitchOffset = (chorus->variation << 16) / (chorus->pitchOffsetPeriod * 5);
    fn_801C0D64(enabled);
    do { return 1; } while (0);
}
#pragma pop

typedef struct ChorusChannels {
    s32 *left, *right, *surround;
} ChorusChannels;
typedef struct ChorusResampleWork {
    s32 *dest;
    s32 *src;
    s32 *history;
    u32 frac;
    u32 pos;
    u32 pitchLo;
    s32 pitchHi;
    u32 end;
    u32 base;
} ChorusResampleWork;
typedef struct ChorusState {
    s32 *last[3][3];
    unsigned char current;
    unsigned char pad[3];
    s32 old[3][4];
    u32 frac;
    u32 pos;
    s32 pitch;
    u32 pitchCount;
    u32 pitchPeriod;
    ChorusResampleWork work;
} ChorusState;
extern void fn_801D80F8(ChorusResampleWork *work);
extern void fn_801D8290(ChorusResampleWork *work);

void fn_801D8790(ChorusChannels *buffer, ChorusState *chorus)
{
#pragma push
#pragma peephole off
    unsigned char current = (chorus->current + 1) % 3;
    s32 *leftDest = chorus->last[0][current];
    s32 *rightDest = chorus->last[1][current];
    s32 *surroundDest = chorus->last[2][current];
    s32 *left = buffer->left;
    s32 *right = buffer->right;
    s32 *surround = buffer->surround;
    u32 i;
    for (i = 0; i < 160; ++i) {
        *leftDest++ = *left++;
        *rightDest++ = *right++;
        *surroundDest++ = *surround++;
    }
    chorus->work.pitchHi = (chorus->pitch >> 16) + 1;
    chorus->work.pitchLo = (chorus->pitch & 0xffff) << 16;
    if (--chorus->pitchCount == 0) {
        chorus->pitchCount = chorus->pitchPeriod;
        chorus->pitch = -chorus->pitch;
    }
    for (i = 0; i < 3; ++i) {
        chorus->work.pos = chorus->pos;
        chorus->work.frac = chorus->frac;
        switch (i) {
        case 0:
            chorus->work.src = chorus->last[0][0];
            chorus->work.dest = buffer->left;
            chorus->work.history = chorus->old[0];
            break;
        case 1:
            chorus->work.src = chorus->last[1][0];
            chorus->work.dest = buffer->right;
            chorus->work.history = chorus->old[1];
            break;
        case 2:
            chorus->work.src = chorus->last[2][0];
            chorus->work.dest = buffer->surround;
            chorus->work.history = chorus->old[2];
            break;
        }
        switch (chorus->work.pitchHi) {
        case 0: fn_801D80F8(&chorus->work); break;
        case 1: fn_801D8290(&chorus->work); break;
        }
    }
    chorus->pos = chorus->work.pos % 480;
    chorus->frac = chorus->work.frac;
    chorus->current = current;
}
#pragma pop

typedef struct DelayBufferUpdate {
    unsigned int length[3];
    unsigned int position[3];
    int feedback[3];
    int output[3];
    int *buffer[3];
} DelayBufferUpdate;

typedef struct DelayChannels {
    int *left;
    int *right;
    int *surround;
} DelayChannels;

void fn_801D8AE0(DelayChannels *channels, DelayBufferUpdate *delay)
{
    int *left = delay->buffer[0] + delay->position[0] * 160;
    int *right = delay->buffer[1] + delay->position[1] * 160;
    int *surround = delay->buffer[2] + delay->position[2] * 160;
    int *inLeft = channels->left;
    int *inRight = channels->right;
    int *inSurround = channels->surround;
    int i;
    for (i = 0; i < 160; ++i) {
        int l = *left;
        int r = *right;
        int s = *surround;
        *left++ = *inLeft + ((l * delay->feedback[0]) >> 7);
        *right++ = *inRight + ((r * delay->feedback[1]) >> 7);
        *surround++ = *inSurround + ((s * delay->feedback[2]) >> 7);
        *inLeft++ = (l * delay->output[0]) >> 7;
        *inRight++ = (r * delay->output[1]) >> 7;
        *inSurround++ = (s * delay->output[2]) >> 7;
    }
    delay->position[0] = (delay->position[0] + 1) % delay->length[0];
    delay->position[1] = (delay->position[1] + 1) % delay->length[1];
    delay->position[2] = (delay->position[2] + 1) % delay->length[2];
}

struct AXFXDelayState;

extern BOOL fn_801D8EFC(struct AXFXDelayState* delay);

extern void* (*lbl_80337ED8)(u32 size);

BOOL fn_801D8CB0(struct AXFXDelayState* state)
{
    typedef struct {
        u32 size[3];
        u32 position[3];
        u32 feedbackGain[3];
        u32 outputGain[3];
        s32* buffer[3];
        u32 delay[3];
        u32 feedback[3];
        u32 output[3];
    } DelayLayout;
    DelayLayout* p = (DelayLayout*)state;
    BOOL enabled;
    u32 i;
    s32 *left, *right, *surround;

    fn_801D8EFC(state);
    enabled = fn_801C0D3C();
    for (i = 0; i < 3; i++) {
        p->size[i] = ((p->delay[i] - 5) * 32 + 159) / 160;
        p->position[i] = 0;
        p->feedbackGain[i] = (p->feedback[i] * 128) / 100;
        p->outputGain[i] = (p->output[i] * 128) / 100;
    }
    p->buffer[0] = lbl_80337ED8(p->size[0] * 640);
    p->buffer[1] = lbl_80337ED8(p->size[1] * 640);
    p->buffer[2] = lbl_80337ED8(p->size[2] * 640);
    left = p->buffer[0];
    right = p->buffer[1];
    surround = p->buffer[2];
    for (i = 0; i < p->size[0] * 160; i++) *left++ = 0;
    for (i = 0; i < p->size[1] * 160; i++) *right++ = 0;
    for (i = 0; i < p->size[2] * 160; i++) *surround++ = 0;
    fn_801C0D64(enabled);
    return 1;
}



/* Reconstructed from original assembly: interrupt-protected buffer cleanup. */
typedef struct AXFXDelayState {
    unsigned char state[0x30];
    void* left;
    void* right;
    void* surround;
} AXFXDelayState;

extern void (*lbl_80337EDC)(void* ptr);

BOOL fn_801D8EFC(AXFXDelayState* delay)
{
    BOOL enabled = fn_801C0D3C();
    if (delay->left != 0) {
        lbl_80337EDC(delay->left);
    }
    if (delay->right != 0) {
        lbl_80337EDC(delay->right);
    }
    if (delay->surround != 0) {
        lbl_80337EDC(delay->surround);
    }
    fn_801C0D64(enabled);
    return 1;
}

extern int lbl_80337D78;
extern void* func_801BE974(int heap, unsigned int size);

void* fn_801D8F8C(u32 size)
{
    return func_801BE974(lbl_80337D78, size);
}

extern int lbl_80337D78;
extern void func_801BEA70(int heap, void* ptr);

void fn_801D8FB4(void* ptr)
{
    func_801BEA70(lbl_80337D78, ptr);
}

extern void* (*lbl_80337ED8)(u32 size);
extern void (*lbl_80337EDC)(void* ptr);

void fn_801D8FDC(void* (*alloc)(u32 size), void (*free)(void* ptr))
{
    lbl_80337ED8 = alloc;
    lbl_80337EDC = free;
}

typedef struct AXFXReverbQuadState {
    AXFXHiDelayLine allpass[12];
    AXFXHiDelayLine comb[12];
    float coloration;
    float combCoef[12];
    float filterState[4];
    float level;
    float damping;
    int preDelayTime;
    float crosstalk;
    float* preDelayLine[4];
    float* preDelayPtr[4];
} AXFXReverbQuadState;

extern int lbl_80253010[];

BOOL fn_801D8FE8(AXFXReverbQuadState* rv, float coloration,
                          float time, float mix, float damping, float preDelay)
{
    u8 i;
    u8 k;

    if ((coloration < 0.0f) || (coloration > 1.0f) || (time < 0.01f) ||
        (time > 10.0f) || (mix < 0.0f) || (mix > 1.0f) || (damping < 0.0f) || (damping > 1.0f) ||
        (preDelay < 0.0f) || (preDelay > 0.1f))
    {
        return 0;
    }
    memset_like(rv, 0, sizeof(AXFXReverbQuadState));
    for (k = 0; k < 4; k++) {
        for (i = 0; i < 3; i++) {
            reverbCreateDelay(&rv->comb[i + k * 3], lbl_80253010[i] + 2);
            reverbSetDelay(&rv->comb[i + k * 3], lbl_80253010[i]);
            rv->combCoef[i + k * 3] =
                fn_801F5AD8(10.0f, (lbl_80253010[i] * -3) / (32000.0f * time));
        }
        for (i = 0; i < 2; i++) {
            reverbCreateDelay(&rv->allpass[i + k * 3], lbl_80253010[i + 3] + 2);
            reverbSetDelay(&rv->allpass[i + k * 3], lbl_80253010[i + 3]);
        }
        reverbCreateDelay(&rv->allpass[2 + k * 3], lbl_80253010[k + 5] + 2);
        reverbSetDelay(&rv->allpass[2 + k * 3], lbl_80253010[k + 5]);
        rv->filterState[k] = 0.0f;
    }
    rv->coloration = coloration;
    rv->level = mix;

    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = (1.0f - (0.05f + (0.8f * rv->damping)));
    if (0.0f != preDelay) {
        rv->preDelayTime = (32000.0f * preDelay);
        for (i = 0; i < 4; i++) {
            rv->preDelayLine[i] = lbl_80337ED8(rv->preDelayTime * 4);
            memset_like(rv->preDelayLine[i], 0, rv->preDelayTime * 4);
            rv->preDelayPtr[i] = rv->preDelayLine[i];
        }
    } else {
        rv->preDelayTime = 0;
        for (i = 0; i < 4; i++) {
            rv->preDelayPtr[i] = 0;
            rv->preDelayLine[i] = 0;
        }
    }
    return 1;
}

extern int fn_801D8FE8(AXFXReverbQuadState*, float, float, float, float, float);

int fn_801D94BC(AXFXReverbQuadState* rv, float coloration, float time,
               float level, float damping, float preDelay)
{
    unsigned char i;
    if (coloration < 0.0f || coloration > 1.0f ||
        time < 0.01f || time > 10.0f ||
        level < 0.0f || level > 1.0f ||
        damping < 0.0f || damping > 1.0f ||
        preDelay < 0.0f || preDelay > 100.0f) {
        return 0;
    }
    rv->coloration = coloration;
    rv->level = level;
    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = 1.0f - (0.05f + 0.8f * rv->damping);
    for (i = 0; i < 12; i++) {
        lbl_80337EDC(rv->allpass[i].buffer);
    }
    for (i = 0; i < 12; i++) {
        lbl_80337EDC(rv->comb[i].buffer);
    }
    if (rv->preDelayTime != 0) {
        for (i = 0; i < 4; i++) {
            lbl_80337EDC(rv->preDelayLine[i]);
        }
    }
    return fn_801D8FE8(rv, coloration, time, level, damping, preDelay);
}

INCLUDE_ASM(fn_801D96A4)
{
#include "asm/nonmatchings/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D96A4.s"
}

typedef struct ReverbInitState {
    AXFXReverbQuadState work;
    u8 active;
    float parameter0;
    float parameter1;
    float parameter2;
    float parameter3;
    float parameter4;
} ReverbInitState;

BOOL fn_801D9BB0(ReverbInitState* state)
{
#pragma push
#pragma peephole off
    BOOL result;
    BOOL enabled;

    enabled = fn_801C0D3C();
    state->active = 0;
    result = fn_801D8FE8(&state->work, state->parameter0, state->parameter2,
                        state->parameter1, state->parameter3, state->parameter4);
    fn_801C0D64(enabled);
    return result;
}
#pragma pop

typedef struct AXFXCleanupLine {
    unsigned char state[0x0c];
    void* buffer;
    unsigned char tail[4];
} AXFXCleanupLine;

typedef struct AXFXCleanupState {
    AXFXCleanupLine lines[24];
    unsigned char state[0x4c];
    int extraEnabled;
    unsigned char reserved[4];
    void* extra[4];
} AXFXCleanupState;

BOOL fn_801D9C1C(AXFXCleanupState* state)
{
#pragma push
#pragma peephole off

    BOOL enabled = fn_801C0D3C();
    lbl_80337EDC(state->lines[0].buffer);
    lbl_80337EDC(state->lines[1].buffer);
    lbl_80337EDC(state->lines[2].buffer);
    lbl_80337EDC(state->lines[3].buffer);
    lbl_80337EDC(state->lines[4].buffer);
    lbl_80337EDC(state->lines[5].buffer);
    lbl_80337EDC(state->lines[6].buffer);
    lbl_80337EDC(state->lines[7].buffer);
    lbl_80337EDC(state->lines[8].buffer);
    lbl_80337EDC(state->lines[9].buffer);
    lbl_80337EDC(state->lines[10].buffer);
    lbl_80337EDC(state->lines[11].buffer);
    lbl_80337EDC(state->lines[12].buffer);
    lbl_80337EDC(state->lines[13].buffer);
    lbl_80337EDC(state->lines[14].buffer);
    lbl_80337EDC(state->lines[15].buffer);
    lbl_80337EDC(state->lines[16].buffer);
    lbl_80337EDC(state->lines[17].buffer);
    lbl_80337EDC(state->lines[18].buffer);
    lbl_80337EDC(state->lines[19].buffer);
    lbl_80337EDC(state->lines[20].buffer);
    lbl_80337EDC(state->lines[21].buffer);
    lbl_80337EDC(state->lines[22].buffer);
    lbl_80337EDC(state->lines[23].buffer);
    if (state->extraEnabled != 0) {
        lbl_80337EDC(state->extra[0]);
        lbl_80337EDC(state->extra[1]);
        lbl_80337EDC(state->extra[2]);
        lbl_80337EDC(state->extra[3]);
    }
    fn_801C0D64(enabled);
    return 1;
}
#pragma pop

extern BOOL fn_801D94BC(AXFXReverbQuadState* work, float coloration, float time,
                       float mix, float damping, float preDelay);

BOOL fn_801D9E30(ReverbInitState* params)
{
#pragma push
#pragma peephole off

    BOOL enabled = fn_801C0D3C();
    params->active = 1;
    fn_801D94BC(&params->work, params->parameter0, params->parameter2, params->parameter1,
                params->parameter3, params->parameter4);
    params->active = 0;
    fn_801C0D64(enabled);

    return 1;
}
#pragma pop

typedef struct AXFXQuadBuffers {
    s32 *left;
    s32 *right;
    s32 *surroundLeft;
    s32 *surroundRight;
} AXFXQuadBuffers;

extern void fn_801D96A4(s32 *buffer, AXFXReverbQuadState *work, s32 channel);

void fn_801D9EA0(AXFXQuadBuffers *buffers, ReverbInitState *state)
{
#pragma push
#pragma peephole off

    if (state->active == 0) {
        fn_801D96A4(buffers->left, &state->work, 0);
        fn_801D96A4(buffers->right, &state->work, 1);
        fn_801D96A4(buffers->surroundLeft, &state->work, 2);
        fn_801D96A4(buffers->surroundRight, &state->work, 3);
    }
}
#pragma pop

typedef struct MixTableContext { u16 gain[966]; s32 pan[128]; signed short dpl[128]; signed short dpl2[128]; u8 stream[52]; } MixTableContext;
extern unsigned char lbl_80253038[];

typedef struct MixerPanEntry {
    unsigned char prefix[0x14];
    unsigned int pan;
    unsigned int span;
    unsigned int reserved;
    int left;
    int right;
    int front;
    int back;
    int surroundLeft;
    int surroundRight;
} MixerPanEntry;

extern unsigned int lbl_80338628;

void fn_801D9F20(void *entry)
{
    MixTableContext *table = (MixTableContext *)lbl_80253038;
    MixerPanEntry *p = entry;
    unsigned int pan = p->pan;
    unsigned int span = p->span;
    unsigned int invPan = 127 - pan;
    unsigned int invSpan = 127 - span;

    if (lbl_80338628 == 3) {
        p->left = table->dpl[pan];
        p->right = table->dpl[invPan];
        p->front = table->dpl[invSpan];
        p->back = table->dpl[span];
        p->surroundLeft = table->dpl2[invPan];
        p->surroundRight = table->dpl2[pan];
    } else {
        p->left = table->pan[pan];
        p->right = table->pan[invPan];
        p->front = table->pan[invSpan];
        p->back = table->pan[span];
    }
}

/* Reconstructed mixer-record initialization; exact MWCC 1.2.5n check. */
extern unsigned char lbl_80331F40[];
extern void fn_801D9F20(void* entry);
extern u32 lbl_80338620;
extern u32 lbl_80338624;
extern u32 lbl_80338628;

void fn_801D9FDC(void)
{
    int i;
    for (i = 0; i < 64; i++) {
        *(u32*)(lbl_80331F40 + i * 0x60 + 0x04) = 0x50000000;
        *(u32*)(lbl_80331F40 + i * 0x60 + 0x08) = 0;
        *(s32*)(lbl_80331F40 + i * 0x60 + 0x0c) = -960;
        *(s32*)(lbl_80331F40 + i * 0x60 + 0x10) = -960;
        *(u32*)(lbl_80331F40 + i * 0x60 + 0x1c) = 0;
        *(u32*)(lbl_80331F40 + i * 0x60 + 0x14) = 64;
        *(u32*)(lbl_80331F40 + i * 0x60 + 0x18) = 127;
        *(u16*)(lbl_80331F40 + i * 0x60 + 0x38) = *(u16*)(lbl_80331F40 + i * 0x60 + 0x3c) =
        *(u16*)(lbl_80331F40 + i * 0x60 + 0x40) = *(u16*)(lbl_80331F40 + i * 0x60 + 0x44) =
        *(u16*)(lbl_80331F40 + i * 0x60 + 0x48) = *(u16*)(lbl_80331F40 + i * 0x60 + 0x4c) =
        *(u16*)(lbl_80331F40 + i * 0x60 + 0x50) = *(u16*)(lbl_80331F40 + i * 0x60 + 0x54) =
        *(u16*)(lbl_80331F40 + i * 0x60 + 0x58) = *(u16*)(lbl_80331F40 + i * 0x60 + 0x5c) = 0;
        fn_801D9F20(lbl_80331F40 + i * 0x60);
    }
    lbl_80338620 = 0;
    lbl_80338624 = 0;
    lbl_80338628 = 1;
}

extern unsigned int lbl_80338628;

void fn_801DA0A4(unsigned int mode)
{
    lbl_80338628 = mode;
}

u32 fn_801DA0AC(void)
{
    return lbl_80338628;
}

/* Mixer channel initialization reconstructed from the original assembly. */
typedef struct MixChannelInit {
    void *voice;
    u32 mode;
    s32 input, auxA, auxB;
    u32 pan, span;
    s32 fader;
    s32 left, right, front, rear, surroundLeft, surroundRight;
    u16 inputGain, inputDelta;
    u16 mainLeft, mainLeftDelta;
    u16 mainRight, mainRightDelta;
    u16 mainSurround, mainSurroundDelta;
    u16 auxALeft, auxALeftDelta;
    u16 auxARight, auxARightDelta;
    u16 auxASurround, auxASurroundDelta;
    u16 auxBLeft, auxBLeftDelta;
    u16 auxBRight, auxBRightDelta;
    u16 auxBSurround, auxBSurroundDelta;
} MixChannelInit;


extern void fn_801D9F20(void *entry);

extern inline u32 SDKMixInitGain(u16 *table, s32 db)
{
    u32 result;
    if (db <= -904) result = 0;
    else if (db >= 60) result = 65380;
    else result = table[db + 904];
    return result;
};

void fn_801DA0B4(void *voice, u32 mode, s32 volume, s32 auxA,
                 s32 auxB, u32 pan, u32 span, s32 fader)
{
    u16 *table = (u16 *)lbl_80253038;
    MixChannelInit *channel = (MixChannelInit *)(lbl_80331F40 + *(u32 *)((unsigned char *)voice + 0x18) * 0x60);
    u32 mixerCtrl;
    BOOL enabled;
    u16 *p;

    channel->voice = voice;
    channel->mode = mode & 7;
    channel->input = volume;
    channel->auxA = auxA;
    channel->auxB = auxB;
    channel->pan = pan;
    channel->span = span;
    channel->fader = fader;
    fn_801D9F20(channel);
    if (channel->mode & 4) channel->inputGain = 0;
    else channel->inputGain = SDKMixInitGain(table, volume);

    mixerCtrl = 0;
    switch (lbl_80338628) {
    case 0:
        channel->mainLeft = SDKMixInitGain(table, channel->fader + channel->front);
        channel->mainRight = SDKMixInitGain(table, channel->fader + channel->front);
        channel->mainSurround = SDKMixInitGain(table, channel->fader + channel->rear - 30);
        if (channel->mode & 1) {
            channel->auxALeft = SDKMixInitGain(table, channel->auxA + channel->front);
            channel->auxARight = SDKMixInitGain(table, channel->auxA + channel->front);
            channel->auxASurround = SDKMixInitGain(table, channel->auxA + channel->rear - 30);
        } else {
            channel->auxALeft = SDKMixInitGain(table, channel->fader + channel->auxA + channel->front);
            channel->auxARight = SDKMixInitGain(table, channel->fader + channel->auxA + channel->front);
            channel->auxASurround = SDKMixInitGain(table, channel->fader + channel->auxA + channel->rear - 30);
        }
        if (channel->mode & 2) {
            channel->auxBLeft = SDKMixInitGain(table, channel->auxB + channel->front);
            channel->auxBRight = SDKMixInitGain(table, channel->auxB + channel->front);
            channel->auxBSurround = SDKMixInitGain(table, channel->auxB + channel->rear - 30);
        } else {
            channel->auxBLeft = SDKMixInitGain(table, channel->fader + channel->auxB + channel->front);
            channel->auxBRight = SDKMixInitGain(table, channel->fader + channel->auxB + channel->front);
            channel->auxBSurround = SDKMixInitGain(table, channel->fader + channel->auxB + channel->rear - 30);
        }
        break;
    case 1:
    case 2:
        channel->mainLeft = SDKMixInitGain(table, channel->fader + channel->left + channel->front);
        channel->mainRight = SDKMixInitGain(table, channel->fader + channel->right + channel->front);
        channel->mainSurround = SDKMixInitGain(table, channel->fader + channel->rear - 30);
        if (channel->mode & 1) {
            channel->auxALeft = SDKMixInitGain(table, channel->auxA + channel->left + channel->front);
            channel->auxARight = SDKMixInitGain(table, channel->auxA + channel->right + channel->front);
            channel->auxASurround = SDKMixInitGain(table, channel->auxA + channel->rear - 30);
        } else {
            channel->auxALeft = SDKMixInitGain(table, channel->fader + channel->auxA + channel->left + channel->front);
            channel->auxARight = SDKMixInitGain(table, channel->fader + channel->auxA + channel->right + channel->front);
            channel->auxASurround = SDKMixInitGain(table, channel->fader + channel->auxA + channel->rear - 30);
        }
        if (channel->mode & 2) {
            channel->auxBLeft = SDKMixInitGain(table, channel->auxB + channel->left + channel->front);
            channel->auxBRight = SDKMixInitGain(table, channel->auxB + channel->right + channel->front);
            channel->auxBSurround = SDKMixInitGain(table, channel->auxB + channel->rear - 30);
        } else {
            channel->auxBLeft = SDKMixInitGain(table, channel->fader + channel->auxB + channel->left + channel->front);
            channel->auxBRight = SDKMixInitGain(table, channel->fader + channel->auxB + channel->right + channel->front);
            channel->auxBSurround = SDKMixInitGain(table, channel->fader + channel->auxB + channel->rear - 30);
        }
        break;
    case 3:
        channel->mainLeft = SDKMixInitGain(table, channel->fader + channel->left + channel->front);
        channel->mainRight = SDKMixInitGain(table, channel->fader + channel->right + channel->front);
        channel->auxBLeft = SDKMixInitGain(table, channel->fader + channel->surroundLeft + channel->rear);
        channel->auxBRight = SDKMixInitGain(table, channel->fader + channel->surroundRight + channel->rear);
        if (channel->mode & 1) {
            channel->auxALeft = SDKMixInitGain(table, channel->auxA + channel->left + channel->front);
            channel->auxARight = SDKMixInitGain(table, channel->auxA + channel->right + channel->front);
            channel->auxASurround = SDKMixInitGain(table, channel->auxA + channel->surroundLeft + channel->rear);
            channel->auxBSurround = SDKMixInitGain(table, channel->auxA + channel->surroundRight + channel->rear);
        } else {
            channel->auxALeft = SDKMixInitGain(table, channel->fader + channel->auxA + channel->left + channel->front);
            channel->auxARight = SDKMixInitGain(table, channel->fader + channel->auxA + channel->right + channel->front);
            channel->auxASurround = SDKMixInitGain(table, channel->fader + channel->auxA + channel->surroundLeft + channel->rear);
            channel->auxBSurround = SDKMixInitGain(table, channel->fader + channel->auxA + channel->surroundRight + channel->rear);
        }
        mixerCtrl |= 0x4000;
        break;
    }
    enabled = fn_801C0D3C();
    *(u16 *)((unsigned char *)voice + 0x19c) = channel->inputGain;
    *(u16 *)((unsigned char *)voice + 0x19e) = 0;
    p = (u16 *)((unsigned char *)voice + 0x14a);
    if ((*p++ = channel->mainLeft) != 0) mixerCtrl |= 0x1;
    *p++ = 0;
    if ((*p++ = channel->mainRight) != 0) mixerCtrl |= 0x2;
    *p++ = 0;
    if ((*p++ = channel->auxALeft) != 0) mixerCtrl |= 0x10;
    *p++ = 0;
    if ((*p++ = channel->auxARight) != 0) mixerCtrl |= 0x20;
    *p++ = 0;
    if ((*p++ = channel->auxBLeft) != 0) mixerCtrl |= 0x200;
    *p++ = 0;
    if ((*p++ = channel->auxBRight) != 0) mixerCtrl |= 0x400;
    *p++ = 0;
    if ((*p++ = channel->auxBSurround) != 0) mixerCtrl |= 0x1000;
    *p++ = 0;
    if ((*p++ = channel->mainSurround) != 0) mixerCtrl |= 0x4;
    *p++ = 0;
    if ((*p++ = channel->auxASurround) != 0) mixerCtrl |= 0x80;
    *p++ = 0;
    *(u16 *)((unsigned char *)voice + 0x144) = mixerCtrl;
    *(u32 *)((unsigned char *)voice + 0x1c) |= 0x212;
    fn_801C0D64(enabled);
}

extern unsigned char lbl_80331F40[];

void fn_801DAF30(void *voice)
{
    unsigned int index = *(unsigned int *)((unsigned char *)voice + 0x18);
    *(unsigned int *)(lbl_80331F40 + index * 0x60) = 0;
}

void fn_801DAF50(void *voice, unsigned int volume) {
    unsigned int index = *(unsigned int *)((unsigned char *)voice + 0x18);
    unsigned char *entry = lbl_80331F40 + index * 0x60;
    *(unsigned int *)(entry + 0x08) = volume;
    *(unsigned int *)(entry + 0x04) |= 0x10000000;
}

void fn_801DAF78(void *voice, unsigned int value)
{
    unsigned int index = *(unsigned int *)((unsigned char *)voice + 0x18);
    unsigned char *entry = lbl_80331F40 + index * 0x60;
    *(unsigned int *)(entry + 0x0c) = value;
    *(unsigned int *)(entry + 0x04) |= 0x40000000;
}


void fn_801DAFA0(void *voice, int value)
{
    unsigned int index;
    unsigned char *entry;

    if (lbl_80338628 == 3)
        return;

    index = *(unsigned int *)((unsigned char *)voice + 0x18);
    entry = lbl_80331F40 + index * 0x60;
    *(int *)(entry + 0x10) = value;
    *(unsigned int *)(entry + 0x04) |= 0x40000000;
}


extern void fn_801D9F20(void *entry);

void fn_801DAFD4(void *voice, int value)
{
    unsigned char *entry = lbl_80331F40 + *(unsigned int *)((unsigned char *)voice + 0x18) * 0x60;

    if (value < 0) {
        value = 0;
    } else if (value > 127) {
        value = 127;
    }
    *(int *)(entry + 0x14) = value;
    fn_801D9F20(entry);
    *(unsigned int *)(entry + 0x04) |= 0x40000000;
}



void fn_801DB0AC(void *voice, int value)
{
    unsigned int index = *(unsigned int *)((unsigned char *)voice + 0x18);
    unsigned char *entry = lbl_80331F40 + index * 0x60;

    *(int *)(entry + 0x1c) = value;
    *(unsigned int *)(entry + 0x4) |= 0x40000000;
}


extern inline u16 fn_801DB0D4_Gain(s32 db, MixTableContext *table) { if (db <= -904) return 0; if (db >= 60) return 65380; return table->gain[db + 904]; }

void fn_801DB0D4(void)
{
#define W(n) (*(u32*)(entry+(n)))
#define S(n) (*(s32*)(entry+(n)))
#define H(n) (*(u16*)(entry+(n)))
#define V(n) (*(u16*)(voice+(n)))

    unsigned char *entry;
    MixTableContext *table = (MixTableContext*)lbl_80253038;
    /* Keep each gain result local to its update: MWCC preserves the original
     * inline-result stack slots with these lifetimes. */
    int i;
    for (i = 0; i < 64; i++) {
        unsigned char *voice;
        int mix;
        int envelope;
        u32 control;
        u16 *out;
        u16 value;
        u32 delta;
        envelope = 0;
        mix = 0;
        entry = lbl_80331F40 + i * 0x60;
        voice = *(unsigned char**)entry;
        if (voice == 0) continue;
        control = 0;
        if (W(4) & 0x20000000) {
            H(0x38) = H(0x3a);
            envelope = 1;
            W(4) &= ~0x20000000;
        }
        if (W(4) & 0x10000000) {
            if (W(4) & 4) H(0x3a) = 0;
            else { u32 gain = fn_801DB0D4_Gain(S(8), table); H(0x3a) = gain; }
            envelope = 1;
            W(4) &= ~0x10000000;
            W(4) |= 0x20000000;
        }
        if (W(4) & 0x80000000) {
            H(0x3c) = H(0x3e);
            H(0x40) = H(0x42);
            H(0x44) = H(0x46);
            H(0x48) = H(0x4a);
            H(0x4c) = H(0x4e);
            H(0x50) = H(0x52);
            H(0x54) = H(0x56);
            H(0x58) = H(0x5a);
            H(0x5c) = H(0x5e);
            mix = 1;
            W(4) &= ~0x80000000;
        }
        if (W(4) & 0x40000000) {
            switch (lbl_80338628) {
            case 0:
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x28), table); H(0x3e) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x28), table); H(0x42) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x2c) - 30, table); H(0x46) = gain; }
                if (W(4) & 1) {
                { u32 gain = fn_801DB0D4_Gain(S(0xc) + S(0x28), table); H(0x4a) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0xc) + S(0x28), table); H(0x4e) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0xc) + S(0x2c) - 30, table); H(0x52) = gain; }
                } else {
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0xc) + S(0x28), table); H(0x4a) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0xc) + S(0x28), table); H(0x4e) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0xc) + S(0x2c) - 30, table); H(0x52) = gain; }
                }
                if (W(4) & 2) {
                { u32 gain = fn_801DB0D4_Gain(S(0x10) + S(0x28), table); H(0x56) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x10) + S(0x28), table); H(0x5a) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x10) + S(0x2c) - 30, table); H(0x5e) = gain; }
                } else {
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x10) + S(0x28), table); H(0x56) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x10) + S(0x28), table); H(0x5a) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x10) + S(0x2c) - 30, table); H(0x5e) = gain; }
                }
                break;
            case 1:
            case 2:
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x20) + S(0x28), table); H(0x3e) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x24) + S(0x28), table); H(0x42) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x2c) - 30, table); H(0x46) = gain; }
                if (W(4) & 1) {
                { u32 gain = fn_801DB0D4_Gain(S(0xc) + S(0x20) + S(0x28), table); H(0x4a) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0xc) + S(0x24) + S(0x28), table); H(0x4e) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0xc) + S(0x2c) - 30, table); H(0x52) = gain; }
                } else {
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0xc) + S(0x20) + S(0x28), table); H(0x4a) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0xc) + S(0x24) + S(0x28), table); H(0x4e) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0xc) + S(0x2c) - 30, table); H(0x52) = gain; }
                }
                if (W(4) & 2) {
                { u32 gain = fn_801DB0D4_Gain(S(0x10) + S(0x20) + S(0x28), table); H(0x56) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x10) + S(0x24) + S(0x28), table); H(0x5a) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x10) + S(0x2c) - 30, table); H(0x5e) = gain; }
                } else {
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x10) + S(0x20) + S(0x28), table); H(0x56) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x10) + S(0x24) + S(0x28), table); H(0x5a) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x10) + S(0x2c) - 30, table); H(0x5e) = gain; }
                }
                break;
            case 3:
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x20) + S(0x28), table); H(0x3e) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x24) + S(0x28), table); H(0x42) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x30) + S(0x2c), table); H(0x56) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0x34) + S(0x2c), table); H(0x5a) = gain; }
                if (W(4) & 1) {
                { u32 gain = fn_801DB0D4_Gain(S(0xc) + S(0x20) + S(0x28), table); H(0x4a) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0xc) + S(0x24) + S(0x28), table); H(0x4e) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0xc) + S(0x30) + S(0x2c), table); H(0x52) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0xc) + S(0x34) + S(0x2c), table); H(0x5e) = gain; }
                } else {
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0xc) + S(0x20) + S(0x28), table); H(0x4a) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0xc) + S(0x24) + S(0x28), table); H(0x4e) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0xc) + S(0x30) + S(0x2c), table); H(0x52) = gain; }
                { u32 gain = fn_801DB0D4_Gain(S(0x1c) + S(0xc) + S(0x34) + S(0x2c), table); H(0x5e) = gain; }
                }
                control |= 0x4000;
                break;
            }
            mix = 1;
            W(4) &= ~0x40000000;
            W(4) |= 0x80000000;
        }
        if (envelope) {
            V(0x19c) = H(0x38);
            V(0x19e) = (signed short)((H(0x3a) - H(0x38)) / 160);
            *(u32*)(voice+0x1c) |= 0x200;
        }
        if (mix) {
            out = (u16*)(voice+0x14a);
            value = H(0x3c);
            *out++ = value;
            if (value) control |= 0x1;
            delta = (H(0x3e) - H(0x3c)) / 160;
            *out++ = delta;
            if ((u16)delta) control |= 0x8;
            value = H(0x40);
            *out++ = value;
            if (value) control |= 0x2;
            delta = (H(0x42) - H(0x40)) / 160;
            *out++ = delta;
            if ((u16)delta) control |= 0x8;
            value = H(0x48);
            *out++ = value;
            if (value) control |= 0x10;
            delta = (H(0x4a) - H(0x48)) / 160;
            *out++ = delta;
            if ((u16)delta) control |= 0x40;
            value = H(0x4c);
            *out++ = value;
            if (value) control |= 0x20;
            delta = (H(0x4e) - H(0x4c)) / 160;
            *out++ = delta;
            if ((u16)delta) control |= 0x40;
            value = H(0x54);
            *out++ = value;
            if (value) control |= 0x200;
            delta = (H(0x56) - H(0x54)) / 160;
            *out++ = delta;
            if ((u16)delta) control |= 0x800;
            value = H(0x58);
            *out++ = value;
            if (value) control |= 0x400;
            delta = (H(0x5a) - H(0x58)) / 160;
            *out++ = delta;
            if ((u16)delta) control |= 0x800;
            value = H(0x5c);
            *out++ = value;
            if (value) control |= 0x1000;
            delta = (H(0x5e) - H(0x5c)) / 160;
            *out++ = delta;
            if ((u16)delta) control |= 0x2000;
            value = H(0x44);
            *out++ = value;
            if (value) control |= 0x4;
            delta = (H(0x46) - H(0x44)) / 160;
            *out++ = delta;
            if ((u16)delta) control |= 0x8;
            value = H(0x50);
            *out++ = value;
            if (value) control |= 0x80;
            delta = (H(0x52) - H(0x50)) / 160;
            *out++ = delta;
            if ((u16)delta) control |= 0x100;
            V(0x144) = control;
            *(u32*)(voice+0x1c) |= 0x12;
        }
    }
    if ((s32)lbl_80338624 > (s32)lbl_80338620) {
        lbl_80338620++;
        AISetStreamVolLeft(table->stream[lbl_80338620]);
        AISetStreamVolRight(table->stream[lbl_80338620]);
    } else if ((s32)lbl_80338624 < (s32)lbl_80338620) {
        lbl_80338620--;
        AISetStreamVolLeft(table->stream[lbl_80338620]);
        AISetStreamVolRight(table->stream[lbl_80338620]);
    }
#undef W
#undef S
#undef H
#undef V
}



extern void *lbl_80338630;
extern void fn_801DC484(void *entry);

void fn_801DC184(void)
{
    void *entry = lbl_80338630;

    while (entry != 0)
    {
        fn_801DC484(entry);
        entry = *(void **)entry;
    }
}

typedef int s32;

extern void fn_801D5EDC(void *voice);

extern void fn_801D5D70(void *voice, u32 type);

extern void fn_801D62DC(void *voice, float ratio);

extern void fn_801D5F40(void *voice, u16 volume, u16 delta);

extern void fn_801DA0B4(void *voice, u32 mode, s32 volume, s32 auxA, s32 auxB, u32 pan, u32 span, s32 fader);

extern float fn_801DC75C(int cents);

extern void fn_801DC9D4(void *control);

extern const float lbl_80339880;

void fn_801DC1C4(void *entry)
{
    u8 *sound = entry;
    u8 *control;
    void *voice;
    float ratio;
    s32 pitch, volume, aux_a, aux_b;
    u8 pan, span, type;
    u16 env_volume, env_delta;
    BOOL enabled;

    fn_801D5EDC(*(void **)(sound + 8));
    ratio = *(float *)(sound + 12) / lbl_80339880;
    control = *(u8 **)(sound + 16);
    pitch = volume = aux_a = aux_b = 0;
    pan = 64;
    span = 127;
    type = 1;
    env_volume = env_delta = 0;

    while (control != 0) {
        switch (*(u32 *)(control + 4)) {
        case 1:
            fn_801DC9D4(control);
            ratio += *(float *)(control + 0x24);
            pan = control[0x1c];
            span = control[0x1d];
            volume += *(s32 *)(control + 0x28);
            env_volume = *(u16 *)(control + 0x20);
            env_delta = *(u16 *)(control + 0x22);
            type = control[0x1e];
            break;
        case 2:
            pan = control[8];
            span = control[9];
            break;
        case 3:
            env_volume = *(u16 *)(control + 8);
            env_delta = *(u16 *)(control + 10);
            break;
        case 4:
            type = control[8];
            break;
        case 5:
            pitch += *(s32 *)(control + 8);
            break;
        case 6:
            pitch += *(s32 *)(control + 16);
            break;
        case 7:
            pitch += (s32)(*(s32 *)(control + 0x28) * *(float *)(control + 0x24));
            break;
        case 8:
            volume += *(s32 *)(control + 8);
            break;
        case 9:
            aux_a += *(s32 *)(control + 8);
            break;
        case 10:
            aux_b += *(s32 *)(control + 8);
            break;
        case 11:
            volume += *(s32 *)(control + 16);
            break;
        case 12:
            aux_a += *(s32 *)(control + 16);
            break;
        case 13:
            aux_b += *(s32 *)(control + 16);
            break;
        case 14:
            volume += (s32)(*(s32 *)(control + 0x28) * *(float *)(control + 0x24));
            break;
        case 15:
            aux_a += (s32)(*(s32 *)(control + 0x28) * *(float *)(control + 0x24));
            break;
        case 16:
            aux_b += (s32)(*(s32 *)(control + 0x28) * *(float *)(control + 0x24));
            break;
        }
        control = *(u8 **)control;
    }
    ratio *= fn_801DC75C(pitch >> 16);
    voice = *(void **)(sound + 8);
    fn_801D5D70(voice, type);
    fn_801D62DC(voice, ratio);
    fn_801D5F40(voice, env_volume, env_delta);
    fn_801DA0B4(*(void **)(sound + 8), 0, volume >> 16, aux_a, aux_b, pan, span, 0);
    enabled = fn_801C0D3C();
    if (lbl_80338630 != 0) {
        *(void **)((u8 *)lbl_80338630 + 4) = sound;
        *(void **)sound = lbl_80338630;
    } else {
        *(void **)sound = 0;
    }
    *(void **)(sound + 4) = 0;
    lbl_80338630 = sound;
    fn_801C0D64(enabled);
}

extern const float lbl_80339898;

struct AudioTableInterpolation;

extern void fn_801DC9D4(void *entry);

extern void fn_801DC858(void *entry);

extern void fn_801DC8B4(s32 *entry);

extern void fn_801DC910(struct AudioTableInterpolation *state);

extern float fn_801DC75C(int cents);

extern void fn_801DAFA0(void *voice, unsigned int value);

extern void fn_801DB040(void *voice, int value);

extern void fn_801D5D70(void *voice, u32 type);

extern void fn_801D62DC(void *voice, float ratio);

extern void fn_801D5F40(void *voice, u16 volume, u16 delta);

extern void fn_801DAF50(void *voice, unsigned int volume);

extern void fn_801DAF78(void *voice, unsigned int value);

extern void fn_801DAFD4(void *voice, int value);

void fn_801DC484(void *entry)
{
    unsigned char *sound = entry;
    unsigned char *control;
    void *voice;
    float ratio;
    int pitch;
    int volume;
    int auxA;
    int auxB;
    unsigned char pan;
    unsigned char span;
    unsigned char type;
    u16 level;
    u16 delta;

    auxB = 0;
    auxA = 0;
    volume = 0;
    pitch = 0;
    pan = 64;
    span = 127;
    type = 1;
    delta = 0;
    level = 0;

    ratio = *(float *)(sound + 0xc) / lbl_80339898;
    control = *(unsigned char **)(sound + 0x10);
    while (control != 0) {
        switch (*(u32 *)(control + 4)) {
        case 1:
            fn_801DC9D4(control);
            ratio += *(float *)(control + 0x24);
            volume += *(int *)(control + 0x28);
            pan = control[0x1c];
            span = control[0x1d];
            level = *(u16 *)(control + 0x20);
            delta = *(u16 *)(control + 0x22);
            type = control[0x1e];
            break;
        case 2: pan = control[8]; span = control[9]; break;
        case 3: level = *(u16 *)(control + 8); delta = *(u16 *)(control + 10); break;
        case 4: type = control[8]; break;
        case 5: pitch += *(int *)(control + 8); break;
        case 6:
            fn_801DC858(control);
            pitch += *(int *)(control + 0x10); break;
        case 7:
            fn_801DC910((struct AudioTableInterpolation *)(control + 8));
            pitch += (int)(*(int *)(control + 0x28) * *(float *)(control + 0x24)); break;
        case 8: volume += *(int *)(control + 8); break;
        case 9: auxA += *(int *)(control + 8); break;
        case 10: auxB += *(int *)(control + 8); break;
        case 11:
            fn_801DC8B4((s32 *)control);
            volume += *(int *)(control + 0x10); break;
        case 12:
            fn_801DC8B4((s32 *)control);
            auxA += *(int *)(control + 0x10); break;
        case 13:
            fn_801DC8B4((s32 *)control);
            auxB += *(int *)(control + 0x10); break;
        case 14:
            fn_801DC910((struct AudioTableInterpolation *)(control + 8));
            volume += (int)(*(int *)(control + 0x28) * *(float *)(control + 0x24)); break;
        case 15:
            fn_801DC910((struct AudioTableInterpolation *)(control + 8));
            auxA += (int)(*(int *)(control + 0x28) * *(float *)(control + 0x24)); break;
        case 16:
            fn_801DC910((struct AudioTableInterpolation *)(control + 8));
            auxB += (int)(*(int *)(control + 0x28) * *(float *)(control + 0x24)); break;
        }
        control = *(unsigned char **)control;
    }
    ratio *= fn_801DC75C(pitch >> 16);
    voice = *(void **)(sound + 8);
    fn_801D5D70(voice, type);
    fn_801D62DC(voice, ratio);
    fn_801D5F40(voice, level, delta);
    fn_801DAF50(voice, volume >> 16);
    fn_801DAF78(voice, auxA);
    fn_801DAFA0(voice, auxB);
    fn_801DAFD4(voice, pan);
    fn_801DB040(voice, span);
}

extern float lbl_80253C88[636];
extern const float lbl_803398A8;

float fn_801DC75C(int cents)
{
    float *table = lbl_80253C88;

    if (cents > 0) {
        int octave = cents / 1200;
        int semitone = (cents % 1200) / 100;

        cents -= (cents / 100) * 100;
        return table[100 + octave] * table[112 + semitone] * table[cents];
    } else if (cents < 0) {
        int semitone = cents / 100;

        cents %= 100;
        if (cents != 0) {
            cents += 100;
            --semitone;
        }
        semitone *= -1;
        return table[124 + semitone] * table[cents];
    }
    return lbl_803398A8;
}

void fn_801DC858(void *entry)
{
    int *state = entry;

    if (state[4] != state[3])
    {
        state[4] += state[2];
        if (state[2] > 0)
        {
            if (state[4] > state[3])
                state[4] = state[3];
        }
        else if (state[2] < 0)
        {
            if (state[4] < state[3])
                state[4] = state[3];
        }
    }
}

void fn_801DC8B4(s32 *entry)
{
    if (entry[4] != entry[3])
    {
        entry[4] += entry[2];
        if (entry[2] > 0)
        {
            if (entry[4] > entry[3])
                entry[4] = entry[3];
        }
        else if (entry[2] < 0)
        {
            if (entry[4] < entry[3])
                entry[4] = entry[3];
        }
    }
}

typedef struct AudioTableInterpolation {
    float *table;
    u32 count;
    float step;
    u32 index;
    float phase;
    float previous;
    float next;
    float output;
} AudioTableInterpolation;

extern const float lbl_803398B0;

void fn_801DC910(AudioTableInterpolation *state)
{
    state->phase += state->step;
    if (state->phase >= lbl_803398B0) {
        float phase = state->phase;
        state->phase -= phase;
        state->index += func_801B3124(phase);
        state->index %= state->count;
        state->previous = state->next;
        state->next = state->table[state->index];
    }
    state->output = state->previous - state->phase * (state->previous - state->next);
}

extern float lbl_80338638;

void fn_801DC9C4(float value)
{
    lbl_80338638 = value;
}

extern float lbl_8033863C;

void fn_801DC9CC(float value)
{
    lbl_8033863C = value;
}





typedef struct SDKAudioListNode {
    struct SDKAudioListNode *next;
} SDKAudioListNode;

extern SDKAudioListNode *lbl_80338640;

extern void fn_801DF27C(int index);

extern void fn_801DDDF8(void *node);

void fn_801DCCF0(void)
{
    int i;
    SDKAudioListNode *node;

    for (i = 0; i < 64; ++i) {
        fn_801DF27C(i);
    }
    for (node = lbl_80338640; node != 0; node = node->next) {
        fn_801DDDF8(node);
    }
}

struct SynthInitState {
    SDKAudioListNode *next;
    void *percussion;
    void *melodic;
    void *articulation;
    void *samples;
    void *adpcm;
    void *sampleData;
    unsigned int halfSamples;
    unsigned int sampleCount;
    unsigned int doubleSamples;
    unsigned int halfZeroSamples;
    unsigned int zeroSampleCount;
    unsigned int doubleZeroSamples;
    unsigned int priority;
    unsigned int maxVoices;
    unsigned int volume;
    unsigned int instrument[16];
    unsigned int field80;
    unsigned char pad84[0xa34 - 0x84];
    unsigned char messageBuffer[0x300];
    unsigned char *writePointer;
    unsigned int messageCount;
    unsigned int activeVoices;
    unsigned int keys[16][16];
    void *voices[16][128];
};

extern void fn_801DD7BC(unsigned char *object);

void fn_801DCD48(struct SynthInitState *synth, unsigned char *table,
                 unsigned int samples, unsigned int zeroSamples,
                 unsigned int priority, unsigned int maxVoices,
                 unsigned int volume)
{
    unsigned int i;
    unsigned int j;
    int enabled;

    synth->percussion = table + ((unsigned int *)table)[0];
    synth->melodic = table + ((unsigned int *)table)[1];
    synth->articulation = table + ((unsigned int *)table)[2];
    synth->samples = table + ((unsigned int *)table)[3];
    synth->adpcm = table + ((unsigned int *)table)[4];
    synth->sampleData = table + ((unsigned int *)table)[5];
    synth->halfSamples = samples / 2;
    synth->sampleCount = samples;
    synth->doubleSamples = samples * 2;
    synth->halfZeroSamples = zeroSamples / 2;
    synth->zeroSampleCount = zeroSamples;
    synth->doubleZeroSamples = zeroSamples * 2;
    synth->priority = priority;
    synth->maxVoices = maxVoices;
    synth->volume = volume;
    synth->field80 = 0;
    fn_801DD7BC((unsigned char *)synth);
    synth->writePointer = synth->messageBuffer;
    synth->messageCount = 0;
    synth->activeVoices = 0;
    for (i = 0; i < 16; ++i)
        for (j = 0; j < 16; ++j)
            synth->keys[i][j] = 0;
    for (i = 0; i < 16; ++i)
        for (j = 0; j < 128; ++j)
            synth->voices[i][j] = 0;
    enabled = fn_801C0D3C();
    if (lbl_80338640)
        synth->next = lbl_80338640;
    else
        synth->next = 0;
    lbl_80338640 = (SDKAudioListNode *)synth;
    fn_801C0D64(enabled);
}

extern void fn_801DCB58(void *object);

typedef struct SDKVoiceOwnerEntry {
    unsigned int reserved;
    void *voice;
    void *owner;
    unsigned char tail[0x88];
} SDKVoiceOwnerEntry;
extern SDKVoiceOwnerEntry lbl_80333740[];

void fn_801DCBDC(void)
{
    int i;

    for (i = 0; i < 64; ++i) {
        lbl_80333740[i].owner = 0;
    }
    lbl_80338640 = 0;
}

void fn_801DD014(void *object)
{
    int i;
    int enabled;

    enabled = fn_801C0D3C();
    if (*(unsigned int *)((unsigned char *)object + 0xd3c) != 0) {
        for (i = 0; i < 64; ++i) {
            if (lbl_80333740[i].owner == object) {
                fn_801DAF30(lbl_80333740[i].voice);
                fn_801D3804(lbl_80333740[i].voice);
                lbl_80333740[i].owner = 0;
            }
        }
    }
    fn_801DCB58(object);
    fn_801C0D64(enabled);
}

void fn_801DD0A0(unsigned char *object, unsigned char *message)
{
    **(unsigned char **)(object + 0xD34) = message[0];
    ++*(unsigned char **)(object + 0xD34);
    **(unsigned char **)(object + 0xD34) = message[1];
    ++*(unsigned char **)(object + 0xD34);
    **(unsigned char **)(object + 0xD34) = message[2];
    ++*(unsigned char **)(object + 0xD34);
    ++*(unsigned int *)(object + 0xD38);
}

void fn_801DD0F8(unsigned char *object, unsigned int value)
{
    *(unsigned int *)(object + 0x80) = value << 16;
}

unsigned int fn_801DD104(unsigned char *object) {
    return *(unsigned int *)(object + 3388);
}

void fn_801DD10C(unsigned char *object, unsigned char channel)
{
    struct ParameterState {
        unsigned char reserved[0x84];
        unsigned char controls[16][128];
        unsigned char registered[16];
        unsigned char reserved2[0x20];
        unsigned int range[16];
    };
    struct ParameterState *state = (struct ParameterState *)object;
    if (state->registered[channel] == 0)
        return;
    switch ((unsigned short)((state->controls[channel][101] << 8) + state->controls[channel][100])) {
    case 0:
        state->range[channel] =
            (state->controls[channel][6] * 100 + state->controls[channel][38]) << 16;
        break;
    case 1:
    case 2:
        break;
    }
}

extern u32 lbl_80255210[128];

extern void fn_801DF24C(void *entry, u32 priority);

extern void fn_801DD10C(unsigned char *object, unsigned char channel);

extern void fn_801DD414(unsigned char *object, unsigned char channel);

extern void fn_801DD5F4(unsigned char *object, unsigned char channel);

#pragma push /* fn_801DD16C context */
struct SynthControllerState {
    u8 pad0[0x3c];
    u32 releasePriority;
    u8 pad1[0x44];
    u8 controls[16][128];
    u8 registered[16];
    u8 pad2[0xa0];
    u32 volume[16];
    u32 expression[16];
    u32 reverb[16];
    u32 chorus[16];
    u8 pad3[0x70c];
    void *notes[16][128];
};
struct SynthControllerVoice {
    u8 pad0[8];
    struct SynthControllerState *owner;
    u8 channel;
    u8 key;
    u8 pad1[0x16];
    u32 held;
};

static inline void synthSetSustainPedal(struct SynthControllerState *synth, u8 channel, u8 data)
{
    int i;
    struct SynthControllerVoice *voice;





    if (data < 64) {
        for (i = 0; i < 128; i++) {
            voice = synth->notes[channel][i];
            if (voice && voice->held) {
                fn_801DF24C(voice, synth->releasePriority);
                voice->owner->notes[voice->channel][voice->key] = 0;
            }
        }
    }
}

static inline void synthReleaseChannelNotes(struct SynthControllerState *synth, u8 channel)
{
    int i;
    struct SynthControllerVoice *voice;



    for (i = 0; i < 128; i++) {
        voice = synth->notes[channel][i];
        if (voice) {
            fn_801DF24C(voice, synth->releasePriority);
            synth->notes[channel][i] = 0;
        }
    }
}

void fn_801DD16C(unsigned char *object, u8 channel, u8 function, u8 value)
{





    struct SynthControllerState *synth = (struct SynthControllerState *)object;

    synth->controls[channel][function] = value;
    switch (function) {
    case 6:
        fn_801DD10C(object, channel);
        break;
    case 7:
        synth->volume[channel] = lbl_80255210[value];
        break;
    case 11:
        synth->expression[channel] = lbl_80255210[value];
        break;
    case 0x26:
        fn_801DD10C(object, channel);
        break;
    case 0x40:
        synthSetSustainPedal(synth, channel, value);
        break;
    case 0x5B:
        synth->reverb[channel] = lbl_80255210[value];
        break;
    case 0x5C:
        synth->chorus[channel] = lbl_80255210[value];
        break;
    case 0x5D:
        break;
    case 0x62:
    case 0x63:
        synth->registered[channel] = 0;
        break;
    case 0x64:
    case 0x65:
        synth->registered[channel] = 1;
        break;
    case 0x78:
        synthReleaseChannelNotes(synth, channel);
        break;
    case 0x79:
        if (value == 0) {
            fn_801DD414(object, channel);
        } else {
            fn_801DD5F4(object, channel);
        }
        break;
    case 0x7B:
    case 0x7C:
    case 0x7D:
    case 0x7E:
    case 0x7F:
        synthReleaseChannelNotes(synth, channel);
        break;
    default:
        break;
    }
}
#pragma pop

void fn_801DD414(unsigned char *object, unsigned char channel)
{
    extern void fn_801DD16C(unsigned char *object, unsigned char channel,
                            unsigned char controller, unsigned char value);
    struct ChannelState {
        unsigned char reserved[0x84];
        unsigned char controls[16][128];
        unsigned char reserved2[0x30];
        unsigned int range[16];
        unsigned int bend[16];
    };
    struct ChannelState *state = (struct ChannelState *)object;
    unsigned char volume, pan, expression;
    int i;

    state->range[channel] = 200 << 16;
    state->bend[channel] = 0;
    volume = state->controls[channel][7];
    pan = state->controls[channel][10];
    expression = state->controls[channel][11];
    for (i = 0; i < 128; ++i)
        state->controls[channel][i] = 0;
    fn_801DD16C(object, channel, 7, volume);
    fn_801DD16C(object, channel, 10, pan);
    fn_801DD16C(object, channel, 11, expression);
    fn_801DD16C(object, channel, 91, 0);
    fn_801DD16C(object, channel, 92, 0);
}

void fn_801DD5F4(unsigned char *object, unsigned char channel)
{
    struct ControllerState {
        unsigned char reserved[0x84];
        unsigned char controls[16][128];
        unsigned char registered[16];
        unsigned char reserved2[0x20];
        unsigned int range[16];
        unsigned int pitch[16];
    };
    struct ControllerState *state = (struct ControllerState *)object;
    int i;
    extern void fn_801DD16C(unsigned char *, unsigned char, unsigned char, unsigned char);

    state->range[channel] = 200 << 16;
    state->pitch[channel] = 0;
    for (i = 0; i < 128; i++) {
        state->controls[channel][i] = 0;
    }
    fn_801DD16C(object, channel, 7, 100);
    fn_801DD16C(object, channel, 10, 64);
    fn_801DD16C(object, channel, 11, 127);
    fn_801DD16C(object, channel, 91, 0);
    fn_801DD16C(object, channel, 92, 0);
}

void fn_801DD7BC(unsigned char *object)
{
    struct ChannelState {
        unsigned int unknown;
        unsigned int percussion;
        unsigned int melodic;
        unsigned char pad0[0x34];
        unsigned int instrument[16];
        unsigned char pad1[4];
        unsigned char controls[16][128];
        unsigned char pad2[0x30];
        unsigned int range[16];
        unsigned int pitch[16];
    };
    unsigned char channel;
    struct ChannelState *state = (struct ChannelState *)object;
    unsigned int controller;
    extern void fn_801DD16C(unsigned char *, unsigned char, unsigned char, unsigned char);

    for (channel = 0; channel < 16; channel++) {
        if (channel == 9)
            state->instrument[channel] = state->percussion;
        else
            state->instrument[channel] = state->melodic;
        state->range[channel] = 200 << 16;
        state->pitch[channel] = 0;
        for (controller = 0; controller < 128; controller++)
            state->controls[channel][controller] = 0;
        fn_801DD16C(object, channel, 7, 100);
        fn_801DD16C(object, channel, 10, 64);
        fn_801DD16C(object, channel, 11, 127);
        fn_801DD16C(object, channel, 91, 0);
        fn_801DD16C(object, channel, 92, 0);
    }
}

struct SDKVoiceCallbackInput;

extern void fn_801DF19C(struct SDKVoiceCallbackInput *voice);

extern unsigned char *fn_801D3884(u32 priority, void (*callback)(struct SDKVoiceCallbackInput *), void *owner);

extern void fn_801DF24C(void *entry, u32 priority);

extern int fn_801DF3C8(void *context);

extern void fn_801DEB00(void *state);

extern void fn_801DE84C(void *state);

extern void fn_801DE878(void *state);

extern void fn_801DE6C8(void *state);

extern void fn_801DDE60(void *state);

extern void fn_801DE144(void *state);

extern s32 fn_801DE8C8(void *state);

extern s32 fn_801DE8AC(void *state);

extern void fn_801DA0B4(void *voice, u32 mode, s32 volume, s32 auxA, s32 auxB, u32 pan, u32 span, s32 fader);

extern void fn_801DF140(void *state);

extern void fn_801DEB70(void *state);

struct NoteState {
    unsigned char pad0[0x34];
    u32 allocationPriority;
    u32 activePriority;
    u32 releasePriority;
    unsigned char pad1[0x44];
    unsigned char controls[16][128];
    unsigned char pad2[0x130];
    s32 auxA[16];
    s32 auxB[16];
    unsigned char pad3[0x308];
    u32 count;
    SDKVoiceOwnerEntry *keys[16][16];
    SDKVoiceOwnerEntry *notes[16][128];
};

void fn_801DD9B4(struct NoteState *state, unsigned char channel, unsigned char key, unsigned char velocity)
{
    unsigned char *voice;
    SDKVoiceOwnerEntry *entry;

    if (velocity != 0) {
        if (state->notes[channel][key] != 0) {
            fn_801DF24C(state->notes[channel][key], state->releasePriority);
            state->notes[channel][key] = 0;
        }
        voice = fn_801D3884(state->allocationPriority, fn_801DF19C, state);
        if (voice != 0) {
            entry = &lbl_80333740[*(u32 *)(voice + 0x18)];
            entry->voice = voice;
            entry->owner = state;
            entry->tail[0] = channel;
            entry->tail[1] = key;
            entry->tail[2] = velocity;
            *(u32 *)(entry->tail + 0x18) = 0;
            if (fn_801DF3C8(entry)) {
                state->notes[channel][key] = entry;
                ++state->count;
                entry->tail[4] = (*(unsigned char **)(entry->tail + 8))[1];
                if (entry->tail[4] != 0) {
                    SDKVoiceOwnerEntry *old = state->keys[channel][entry->tail[4]];
                    if (old != 0) {
                        old->owner = 0;
                        fn_801DAF30(old->voice);
                        fn_801D3804(old->voice);
                        state->notes[channel][old->tail[1]] = 0;
                        --state->count;
                    }
                    state->keys[channel][entry->tail[4]] = entry;
                }
                fn_801DEB00(entry);
                fn_801DE84C(entry);
                fn_801DE878(entry);
                fn_801DE6C8(entry);
                fn_801DDE60(entry);
                fn_801DE144(entry);
                if (channel == 9) {
                    fn_801DA0B4(voice, 0, fn_801DE8AC(entry), state->auxA[channel] >> 16,
                                state->auxB[channel] >> 16, entry->tail[3], 127, fn_801DE8C8(entry));
                } else {
                    fn_801DA0B4(voice, 0, fn_801DE8AC(entry), state->auxA[channel] >> 16,
                                state->auxB[channel] >> 16, state->controls[channel][10], 127, fn_801DE8C8(entry));
                }
                fn_801DF140(entry);
                fn_801DEB70(entry);
                *(u16 *)(voice + 0x146) = 1;
                *(u32 *)(voice + 0x1c) |= 4;
                fn_801D39F8(voice, state->activePriority);
            } else {
                entry->owner = 0;
                fn_801DAF30(voice);
                fn_801D3804(voice);
            }
        }
    } else {
        entry = state->notes[channel][key];
        if (entry != 0) {
            if (state->controls[channel][64] > 64) {
                *(u32 *)(entry->tail + 0x18) = 1;
            } else {
                fn_801DF24C(entry, state->releasePriority);
                state->notes[channel][key] = 0;
            }
        }
    }
}

void fn_801DDC70(void *object, unsigned char *message)
{
    struct MidiState {
        unsigned char reserved0[4];
        unsigned char *percussion;
        unsigned char *melodic;
        unsigned char reserved1[0x30];
        unsigned int release;
        unsigned char *program[16];
        unsigned char reserved2[4];
        unsigned char controls[16][128];
        unsigned char reserved3[0x30];
        int range[16];
        int bend[16];
        unsigned char reserved4[0x80c];
        void *voices[16][128];
    };
    struct MidiState *state = object;
    unsigned char command = message[0] >> 4;
    unsigned char channel = message[0] & 15;
    unsigned char value = message[1];
    extern void fn_801DF24C(void *, unsigned int);
    extern void fn_801DD9B4(struct NoteState *, unsigned char, unsigned char, unsigned char);
    extern void fn_801DD16C(unsigned char *, unsigned char, unsigned char, unsigned char);
    switch (command) {
    case 8: {
        struct NoteState *synth = object;
        SDKVoiceOwnerEntry *entry;
        if ((entry = synth->notes[channel][value]) != 0) {
            if (synth->controls[channel][64] > 64) {
                *(u32 *)(entry->tail + 0x18) = 1;
            } else {
                fn_801DF24C(entry, synth->releasePriority);
                synth->notes[channel][value] = 0;
            }
        }
        break;
    }
    case 9:
        fn_801DD9B4((struct NoteState *)object, channel, value, message[2]);
        break;
    case 11:
        fn_801DD16C((unsigned char *)object, channel, value, message[2]);
        break;
    case 12:
        if (channel == 9)
            state->program[channel] = state->percussion;
        else
            state->program[channel] = state->melodic;
        state->program[channel] += value << 8;
        break;
    case 14:
        {
            int position = value + (message[2] << 7) - 8192;
            long span = state->range[channel];
            state->bend[channel] = (long)(span * ((float)position / 8192.0f));
        }
        break;
    }
}

void fn_801DDDF8(void *node)
{
    extern void fn_801DDC70(void *, unsigned char *);
    unsigned char *message;
    unsigned char *object = node;
    message = object + 0xA34;

    while (*(unsigned int *)(object + 0xD38) != 0) {
        fn_801DDC70(object, message);
        message += 3;
        --*(unsigned int *)(object + 0xD38);
    }
    *(unsigned char **)(object + 0xD34) = object + 0xA34;
}

typedef struct SynthEnvelopeParams {
    int prefix[6];
    int attack, decay, sustain, release;
    int velocityAttack, keyDecay;
    int pitchAttack, pitchDecay, pitchSustain, pitchRelease;
    int velocityPitchAttack, keyPitchDecay, depth;
} SynthEnvelopeParams;

typedef struct SynthEnvelopeVoice {
    unsigned char prefix[13];
    unsigned char key, velocity;
    unsigned char reserved[9];
    SynthEnvelopeParams *params;
    unsigned char reserved1[0x40];
    unsigned int stage;
    int value, attackProgress, attackStep, decayStep, sustain, release;
    unsigned int pitchStage;
    int pitchValue, pitchAttackStep, pitchDecayStep, pitchSustain, pitchRelease, pitchDepth;
} SynthEnvelopeVoice;

extern float fn_801F5AD8(float base, float exponent);

extern float lbl_80254EF0[128];

void fn_801DDE60(void *state)
{
    SynthEnvelopeVoice *voice = state;
    long index, modulation, time;
    long frames;
    time = voice->params->attack;
    if (time == (int)0x80000000) {
        voice->stage = 1;
        voice->value = 0;
        if (voice->params->decay == (int)0x80000000) {
            voice->stage = 2;
            voice->value = voice->params->sustain;
        }
    } else {
        long milliseconds;
        index = voice->velocity;
        modulation = voice->params->velocityAttack;
        if (time == (int)0x80000000)
            milliseconds = 0;
        else if (modulation == (int)0x80000000)
            milliseconds = (long)(1000.0f * fn_801F5AD8(2.0f, time / 78643200.0f));
        else
            milliseconds = (long)(1000.0f * fn_801F5AD8(2.0f,
                (time + modulation * lbl_80254EF0[index]) / 78642000.0f));
        frames = milliseconds / 5;
        if (frames) {
            voice->attackProgress = 0;
            voice->attackStep = 0x640000 / frames;
            voice->value = -0x3c00000;
            voice->stage = 0;
        } else {
            voice->attackProgress = 0;
            voice->attackStep = 0x640000;
            voice->value = -0x3c00000;
            voice->stage = 0;
        }
    }
    if (voice->stage < 2) {
        long index = voice->key;
        long modulation = voice->params->keyDecay;
        long time = voice->params->decay;
        long milliseconds;
        if (time == (int)0x80000000)
            milliseconds = 0;
        else if (modulation == (int)0x80000000)
            milliseconds = (long)(1000.0f * fn_801F5AD8(2.0f, time / 78643200.0f));
        else
            milliseconds = (long)(1000.0f * fn_801F5AD8(2.0f,
                (time + modulation * lbl_80254EF0[index]) / 78642000.0f));
        frames = milliseconds / 5;
        if (frames)
            voice->decayStep = -0x3c00000 / frames;
        else
            voice->decayStep = -0x3c00000;
    }
    voice->sustain = voice->params->sustain;
    voice->release = voice->params->release;
}

void fn_801DE144(void *state)
{
    SynthEnvelopeVoice *voice = state;
    long milliseconds, attackTime, modulation;
    long frames;
    voice->pitchValue = 0;
    voice->pitchDepth = voice->params->depth;
    if (voice->pitchDepth == 0)
        return;
    if ((attackTime = voice->params->pitchAttack) == (int)0x80000000) {
        voice->pitchStage = 1;
        voice->pitchValue = voice->pitchDepth;
        if (voice->params->pitchDecay == (int)0x80000000) {
            voice->pitchStage = 2;
            voice->pitchValue = voice->params->pitchSustain;
        }
    } else {
        milliseconds = voice->velocity;
        modulation = voice->params->velocityPitchAttack;
        if (attackTime == (int)0x80000000)
            milliseconds = 0;
        else if (modulation == (int)0x80000000)
            milliseconds = (long)(1000.0f * fn_801F5AD8(2.0f, attackTime / 78643200.0f));
        else
            milliseconds = (long)(1000.0f * fn_801F5AD8(2.0f,
                (attackTime + modulation * lbl_80254EF0[milliseconds]) / 78642000.0f));
        frames = milliseconds / 5;
        if (frames) {
            voice->pitchAttackStep = voice->pitchDepth / frames;
            voice->pitchStage = 0;
        } else {
            voice->pitchAttackStep = voice->pitchDepth;
            voice->pitchStage = 0;
        }
    }
    if (voice->pitchStage < 2) {
        long milliseconds = voice->key;
        long modulation = voice->params->keyPitchDecay;
        long time = voice->params->pitchDecay;
        if (time == (int)0x80000000)
            milliseconds = 0;
        else if (modulation == (int)0x80000000)
            milliseconds = (long)(1000.0f * fn_801F5AD8(2.0f, time / 78643200.0f));
        else
            milliseconds = (long)(1000.0f * fn_801F5AD8(2.0f,
                (time + modulation * lbl_80254EF0[milliseconds]) / 78642000.0f));
        frames = milliseconds / 5;
        if (frames)
            voice->pitchDecayStep = voice->pitchDepth / frames;
        else
            voice->pitchDecayStep = voice->pitchDepth;
        voice->pitchDecayStep = -voice->pitchDecayStep;
    }
    voice->pitchSustain = voice->params->pitchSustain;
    voice->pitchRelease = voice->params->pitchRelease;
}

void fn_801DE438(void *object)
{
    struct Owner {
        unsigned char reserved[0x1140];
        void *voices[16][128];
    };
    struct Envelope {
        unsigned char reserved0[8];
        struct Owner *owner;
        unsigned char channel;
        unsigned char key;
        unsigned char reserved1[0x4e];
        int state;
        int attenuation;
        int attack;
        int attackDelta;
        int decayDelta;
        int sustain;
        int releaseDelta;
    };
    struct Envelope *voice = object;
    extern int lbl_80255410[100];

    switch (voice->state) {
    case 0:
        voice->attack += voice->attackDelta;
        if (voice->attack >= 0x630000)
            voice->attenuation = 0;
        else
            voice->attenuation = lbl_80255410[voice->attack >> 16];
        if (voice->attenuation == 0)
            voice->state = 1;
        break;
    case 1:
        voice->attenuation += voice->decayDelta;
        if (voice->attenuation <= voice->sustain) {
            voice->attenuation = voice->sustain;
            voice->state = 2;
        }
        if (voice->attenuation <= -0x2d00000) {
            voice->state = 4;
            voice->owner->voices[voice->channel][voice->key] = 0;
        }
        break;
    case 2:
        break;
    case 3:
        if (voice->attenuation <= -0x2d00000)
            voice->state = 4;
        else
            voice->attenuation += voice->releaseDelta;
        break;
    }
}



void fn_801DE6C8(void* state)
{
    s32* words = state;
    words[0x38 / 4] = words[0x3c / 4] = words[0x40 / 4] = 0;
    words[0x44 / 4] = ((s32**)state)[0x18 / 4][0];
    words[0x48 / 4] = ((s32**)state)[0x18 / 4][1];
    words[0x4c / 4] = ((s32**)state)[0x18 / 4][2];
    words[0x40 / 4] = ((s32**)state)[0x18 / 4][3];
    words[0x54 / 4] = ((s32**)state)[0x18 / 4][4];
    words[0x58 / 4] = ((s32**)state)[0x18 / 4][5];
}

extern float lbl_80255110[64];

extern float lbl_80254EF0[128];

void fn_801DE724(void *state)
{
    struct SynthControls {
        unsigned char reserved[0x84];
        unsigned char controller[16][128];
    };
    struct SynthLfoVoice {
        unsigned char reserved[8];
        struct SynthControls *synth;
        unsigned char channel;
        unsigned char padding[0x2b];
        signed long phase, attenuation, cents, frequency, delay;
        signed long baseAttenuation, baseCents, modAttenuation, modCents;
    };
    struct SynthLfoVoice *voice = state;
    float wave;
    float scale;
    if (voice->delay != 0) {
        voice->delay--;
    } else {
        voice->phase += voice->frequency;
        wave = lbl_80255110[(voice->phase >> 16) % 64];
        scale = lbl_80254EF0[voice->synth->controller[voice->channel][1]];
        voice->attenuation = wave * (voice->baseAttenuation + voice->modAttenuation * scale);
        voice->cents = wave * (voice->baseCents + voice->modCents * scale);
    }
}





s32 fn_801DE8AC(void* state)
{
    s32* words = state;
    return (words[0x34 / 4] + words[0x3c / 4] + words[0x60 / 4]) >> 16;
}



extern void fn_801DAF50(void *voice, unsigned int volume);

extern void fn_801DAF78(void *voice, unsigned int value);

extern void fn_801DAFA0(void *voice, unsigned int value);

extern void fn_801DB0AC(void *voice, int value);

extern void fn_801DAFD4(void *voice, int value);

typedef struct AudioOwnerFixedFields {
    unsigned char reserved0[0x80];
    int common;
    unsigned char reserved84[0x934 - 0x84];
    int values934[16];
    int values974[16];
    int values9b4[16];
    int values9f4[16];
} AudioOwnerFixedFields;

void fn_801DE8F4(void *state)
{
    unsigned char *s = state;
    fn_801DAF50(*(void **)(s + 4),
        (*(int *)(s + 0x34) + *(int *)(s + 0x3c) + *(int *)(s + 0x60)) >> 16);
    fn_801DAF78(*(void **)(s + 4),
        (*(AudioOwnerFixedFields **)(s + 8))->values9b4[s[0xc]] >> 16);
    fn_801DAFA0(*(void **)(s + 4),
        (*(AudioOwnerFixedFields **)(s + 8))->values9f4[s[0xc]] >> 16);
    fn_801DB0AC(*(void **)(s + 4),
        ((*(AudioOwnerFixedFields **)(s + 8))->values934[s[0xc]] +
         (*(AudioOwnerFixedFields **)(s + 8))->values974[s[0xc]] +
         (*(AudioOwnerFixedFields **)(s + 8))->common) >> 16);
    if (s[0xc] != 9) {
        fn_801DAFD4(*(void **)(s + 4),
            *(*(unsigned char **)(s + 8) + 0x8e + s[0xc] * 0x80));
    }
}

extern struct PitchRatioTable {
    float fine[100];
    float octave[12];
    float note[12];
    float negative[128];
} lbl_802555A0;

extern const float lbl_803399B8;

typedef struct PitchOwner {
    unsigned char pad[0x8f4];
    int pitch[16];
} PitchOwner;

float fn_801DE9D0(void *context)
{
    unsigned char *s = context;
    struct PitchRatioTable *table = &lbl_802555A0;
    int cents = *(int *)(s + 0x30) + *(int *)(s + 0x40) +
        *(int *)(s + 0x7c) + (*(PitchOwner **)(s + 8))->pitch[s[0xc]];
    cents /= 65536;
    if (cents > 0) {
        int octave = cents / 1200;
        int note = (cents % 1200) / 100;
        cents %= 100;
        return table->fine[cents] * (table->octave[octave] * table->note[note]);
    } else if (cents < 0) {
        int note = cents / 100;
        cents %= 100;
        if (cents != 0) {
            cents += 100;
            note -= 1;
        }
        note *= -1;
        return table->negative[note] * table->fine[cents];
    }
    return lbl_803399B8;
}

void fn_801DEB00(void *state)
{
    unsigned char *p = state;
    *(float *)(p + 0x2c) = (float)*(u16 *)(*(unsigned char **)(p + 0x1c) + 2) / 32000.0f;
    *(s32 *)(p + 0x30) = (p[0x0d] - **(unsigned char **)(p + 0x14)) * 100;
    *(s32 *)(p + 0x30) += *(s16 *)(*(unsigned char **)(p + 0x14) + 2);
    *(s32 *)(p + 0x30) <<= 16;
}

extern float fn_801DE9D0(void *context);
extern const float lbl_803399C8;
extern const float lbl_803399CC;

void fn_801DEB70(void *context)
{
    float ratio;
    u32 fixed;
    u16 *src;

    ratio = *(float *)((u8 *)context + 0x2C) * fn_801DE9D0(context);
    if (ratio > lbl_803399C8)
        fixed = 0x40000;
    else
        fixed = func_801B3124(lbl_803399CC * ratio);

    *(u16 *)(*(u8 **)((u8 *)context + 4) + 0x140) = 1;
    src = (u16 *)(*(u8 **)((u8 *)context + 4) + 0x1DE);
    src[0] = fixed >> 16;
    src[1] = fixed;
    src[2] = 0;
    src[3] = 0;
    src[4] = 0;
    src[5] = 0;
    src[6] = 0;
    *(u32 *)(*(u8 **)((u8 *)context + 4) + 0x1C) &= ~0x80000;
    *(u32 *)(*(u8 **)((u8 *)context + 4) + 0x1C) |= 0x40001;
}

extern float fn_801DE9D0(void *context);
extern unsigned int func_801B3124(double value);
extern const float lbl_803399CC;

void fn_801DEC1C(void *context)
{
    unsigned int ratio;
    ratio = func_801B3124(lbl_803399CC * (*(float *)((unsigned char *)context + 0x2C) * fn_801DE9D0(context)));
    if (ratio > 0x40000)
        ratio = 0x40000;
    *(unsigned int *)(*(unsigned char **)((unsigned char *)context + 4) + 0x1DE) = ratio;
    *(unsigned int *)(*(unsigned char **)((unsigned char *)context + 4) + 0x1C) |= 0x80000;
}

typedef struct { u8 prefix[8]; u32 loopStart, loopLength; } SampleAdpcmRegion;

typedef struct { u16 format, sampleRate; u32 offset, length; } SampleAdpcmEntry;

typedef struct { u8 prefix[0x24]; u32 aramBaseNibble, zeroBaseWord, zeroBaseByte, zeroBaseNibble; } SampleAdpcmSynth;

typedef struct { u8 prefix[0x1c]; u32 sync; u8 padding[0x186]; u16 addr[35]; u16 loop_pred_scale, loop_yn1, loop_yn2; } SampleAdpcmPB;

typedef struct { u16 words[23]; } SampleAdpcmDecoder;

typedef struct { void *next; SampleAdpcmPB *axvpb; SampleAdpcmSynth *synth; u8 keys[8]; SampleAdpcmRegion *region; void *art; SampleAdpcmEntry *sample; SampleAdpcmDecoder *adpcm; u32 hold, type; } SampleAdpcmVoice;

void fn_801DEC84(void *context)
{
    /* SDK reference: dolsdk2004 src/syn/synsample.c. */
    SampleAdpcmVoice *voice = context;
    SampleAdpcmPB* axvpb = voice->axvpb;

    if ((voice->region->loopStart + voice->region->loopLength) != 0) {
        u32 sampleStart;
        u32 sampleLoop;
        u32 sampleEnd;
        u32* p;
        u32* adpcm;
        u16* adpcmloop;

        adpcm = (void*)&voice->adpcm->words;
        voice->type = 1;
        sampleStart = voice->synth->aramBaseNibble + voice->sample->offset;
        {
            struct { unsigned long samples, frames, left; } position;
            position.samples = voice->region->loopStart;
            position.frames = position.samples / 14;
            position.left = position.samples % 14;
            sampleLoop = sampleStart + (position.frames * 16 + 2 + position.left);
        }
        {
            struct { unsigned long samples, frames, left; } position;
            position.samples = voice->region->loopStart + voice->region->loopLength - 1;
            position.frames = position.samples / 14;
            position.left = position.samples % 14;
            sampleEnd = sampleStart + (position.frames * 16 + 2 + position.left);
        }

        sampleStart = sampleStart + 2;
        p = (u32*)&axvpb->addr;
        *(p) = 0x10000; p += 1;
        *(p) = sampleLoop; p += 1;
        *(p) = sampleEnd; p += 1;
        *(p) = sampleStart; p += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        adpcmloop = (void*)(adpcm);
        axvpb->loop_pred_scale = *(adpcmloop); adpcmloop += 1;
        axvpb->loop_yn1 = *(adpcmloop); adpcmloop += 1;
        axvpb->loop_yn2 = *(adpcmloop); adpcmloop += 1;
        axvpb->sync &= 0xFFFE1FFF;
        axvpb->sync |= 0x121000;
    } else {
        u32 sampleStart;
        u32 sampleLoop;
        u32 sampleEnd;
        u32* p;
        u32* adpcm;

        adpcm = (void*)&voice->adpcm->words;
        voice->type = 0;
        sampleStart = voice->synth->aramBaseNibble + voice->sample->offset;
        {
            struct { unsigned long samples, frames, left; } position;
            position.samples = voice->synth->zeroBaseNibble;
            position.frames = position.samples / 14;
            position.left = position.samples % 14;
            sampleLoop = sampleStart + (position.frames * 16 + 2 + position.left);
        }
        {
            struct { unsigned long samples, frames, left; } position;
            position.samples = voice->sample->length - 1;
            position.frames = position.samples / 14;
            position.left = position.samples % 14;
            sampleEnd = sampleStart + (position.frames * 16 + 2 + position.left);
        }

        sampleStart = sampleStart + 2;
        p = (void*)&axvpb->addr;
        *(p) = 0; p += 1;
        *(p) = sampleLoop; p += 1;
        *(p) = sampleEnd; p += 1;
        *(p) = sampleStart; p += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        *(p) = *(adpcm); p += 1, adpcm += 1;
        axvpb->sync &= 0xFFFE1FFF;
        axvpb->sync |= 0x21000;
    }
}

void fn_801DEEF8(void *context)
{
    u8 *state = context;
    u8 *voice = *(u8 **)(state + 4);
    u32 start, end, current;
    u32 length;
    if ((*(u32 **)(state + 0x14))[2] + (*(u32 **)(state + 0x14))[3]) {
        *(u32 *)(state + 0x28) = 1;
        current = (*(u32 **)(state + 8))[7] + (*(u32 **)(state + 0x1c))[1];
        start = (*(u32 **)(state + 0x14))[2];
        length = (*(u32 **)(state + 0x14))[3];
        start = current + start;
        end = start + length - 1;
        *(u32 *)(voice + 0x1a6) = 0x1000a;
        *(u32 *)(voice + 0x1aa) = start;
        *(u32 *)(voice + 0x1ae) = end;
        *(u32 *)(voice + 0x1b2) = current;
        *(u32 *)(voice + 0x1b6) = 0;
        *(u32 *)(voice + 0x1ba) = 0;
        *(u32 *)(voice + 0x1be) = 0;
        *(u32 *)(voice + 0x1c2) = 0;
        *(u32 *)(voice + 0x1c6) = 0;
        *(u32 *)(voice + 0x1ca) = 0;
        *(u32 *)(voice + 0x1ce) = 0;
        *(u32 *)(voice + 0x1d2) = 0;
        *(u32 *)(voice + 0x1d6) = 0x08000000;
        *(u32 *)(voice + 0x1da) = 0;
    } else {
        *(u32 *)(state + 0x28) = 0;
        current = (*(u32 **)(state + 8))[7] + (*(u32 **)(state + 0x1c))[1];
        end = (*(u32 **)(state + 0x1c))[2] - 1;
        start = (*(u32 **)(state + 8))[10];
        end = current + end;
        *(u32 *)(voice + 0x1a6) = 0xa;
        *(u32 *)(voice + 0x1aa) = start;
        *(u32 *)(voice + 0x1ae) = end;
        *(u32 *)(voice + 0x1b2) = current;
        *(u32 *)(voice + 0x1b6) = 0;
        *(u32 *)(voice + 0x1ba) = 0;
        *(u32 *)(voice + 0x1be) = 0;
        *(u32 *)(voice + 0x1c2) = 0;
        *(u32 *)(voice + 0x1c6) = 0;
        *(u32 *)(voice + 0x1ca) = 0;
        *(u32 *)(voice + 0x1ce) = 0;
        *(u32 *)(voice + 0x1d2) = 0;
        *(u32 *)(voice + 0x1d6) = 0x08000000;
        *(u32 *)(voice + 0x1da) = 0;
    }
    *(u32 *)(voice + 0x1c) &= ~0x1e000;
    *(u32 *)(voice + 0x1c) |= 0x21000;
}



extern void fn_801DEC84(void *context);
extern void fn_801DEEF8(void *context);
extern void fn_801DF01C(void *context);

void fn_801DF140(void *context)
{
    switch (**(u16 **)((u8 *)context + 0x1C)) {
    case 0:
        fn_801DEC84(context);
        break;
    case 1:
        fn_801DEEF8(context);
        break;
    case 2:
        fn_801DF01C(context);
        break;
    }
}

typedef struct SDKVoiceCallbackOwner {
    unsigned char padding[0xD3C];
    unsigned int count;
    SDKVoiceOwnerEntry *keys[16][16];
    SDKVoiceOwnerEntry *notes[16][128];
} SDKVoiceCallbackOwner;

typedef struct SDKVoiceCallbackInput {
    unsigned char padding[0x14];
    SDKVoiceCallbackOwner *owner;
    unsigned int index;
} SDKVoiceCallbackInput;

void fn_801DF19C(SDKVoiceCallbackInput *voice)
{
    SDKVoiceCallbackInput *v = voice;
    SDKVoiceOwnerEntry *entry = &lbl_80333740[v->index];
    SDKVoiceCallbackOwner *owner = v->owner;

    fn_801DAF30(v);
    if (entry->tail[4] != 0)
        owner->keys[entry->tail[0]][entry->tail[4]] = 0;
    if (owner->notes[entry->tail[0]][entry->tail[1]] == entry)
        owner->notes[entry->tail[0]][entry->tail[1]] = 0;
    entry->owner = 0;
    --owner->count;
}



extern void fn_801DE438(void *object);
extern void fn_801DE724(void *object);
extern void fn_801DE55C(void *object);
extern void fn_801DE8F4(void *state);
extern void fn_801DEC1C(void *context);
extern void fn_801DAF30(void *voice);
extern void fn_801D3804(void *voice);

void fn_801DF27C(int index)
{
    struct VoiceOwnerLink {
        unsigned char reserved[8];
        SDKVoiceCallbackOwner *owner;
    };
    SDKVoiceOwnerEntry *entry = &lbl_80333740[index];
    SDKVoiceCallbackOwner *owner = entry->owner;

    if (owner != 0) {
        if (*(unsigned int *)(entry->tail + 0x1C) == 0 &&
            *(unsigned short *)((unsigned char *)entry->voice + 0x146) == 0) {
            if (entry->tail[4] != 0)
                owner->keys[entry->tail[0]][entry->tail[4]] = 0;
            if (owner->notes[entry->tail[0]][entry->tail[1]] == entry)
                owner->notes[entry->tail[0]][entry->tail[1]] = 0;
            *(unsigned int *)(entry->tail + 0x50) = 4;
        }
        fn_801DE438(entry);
        if (*(unsigned int *)(entry->tail + 0x50) == 4) {
            if (entry->tail[4] != 0)
                ((struct VoiceOwnerLink *)entry)->owner->keys[entry->tail[0]][entry->tail[4]] = 0;
            entry->owner = 0;
            fn_801DAF30(entry->voice);
            fn_801D3804(entry->voice);
            --owner->count;
        } else {
            fn_801DE724(entry);
            fn_801DE55C(entry);
            fn_801DE8F4(entry);
            fn_801DEC1C(entry);
        }
    }
}

int fn_801DF3C8(void *context)
{
    unsigned char *state = context;
    unsigned char *bank = *(unsigned char **)(state + 8);
    unsigned short index = ((unsigned short **)(bank + 0x40))[state[0xC]][state[0xD]];

    if (index == 0xFFFF)
        return 0;
    *(unsigned char **)(state + 0x14) = *(unsigned char **)(bank + 0xC) + index * 0x18;
    *(unsigned char **)(state + 0x18) = *(unsigned char **)(bank + 0x10) + *(unsigned int *)(*(unsigned char **)(state + 0x14) + 0x10) * 0x50;
    *(unsigned char **)(state + 0x1C) = *(unsigned char **)(bank + 0x14) + *(unsigned int *)(*(unsigned char **)(state + 0x14) + 0x14) * 0x10;
    *(unsigned char **)(state + 0x20) = *(unsigned char **)(bank + 0x18) + *(unsigned short *)(*(unsigned char **)(state + 0x1C) + 0xC) * 0x2E;
    return 1;
}

extern unsigned char lbl_80255990[];

extern void fn_801DD0A0(unsigned char *object, unsigned char *message);

typedef struct EventTrack {
    unsigned char *sequence;
    unsigned char padding[8];
    unsigned char *cursor;
    unsigned char status;
} EventTrack;

void fn_801DF458(unsigned char *object, EventTrack *track)
{
    unsigned char message[3];
    unsigned char count;
    void (*callback)(unsigned char *, unsigned char);

    count = lbl_80255990[track->status - 0x80];
    message[0] = track->status;
    switch (count) {
    case 0:
        break;
    case 1:
        message[1] = *track->cursor;
        ++track->cursor;
        break;
    case 2:
        message[1] = *track->cursor;
        ++track->cursor;
        message[2] = *track->cursor;
        ++track->cursor;
        break;
    }
    if ((message[0] & 0xF0) == 0xB0) {
        callback = ((void (**)(unsigned char *, unsigned char))track->sequence)[0x3154 / 4 + message[1]];
        if (callback != 0)
            callback((unsigned char *)track, message[1]);
    }
    fn_801DD0A0(object, message);
}

extern void fn_801DF458(unsigned char *object, EventTrack *track);

extern const float lbl_80339A30;

extern const float lbl_80339A34;

extern const float lbl_80339A38;

extern const float lbl_80339A48;

void fn_801DF54C(unsigned char *object, EventTrack *track)
{
    struct {
        unsigned int length;
        unsigned int tempo;
        unsigned char * tempoSequence;
        float bpm;
        unsigned char meta;
    } event;
    unsigned char * sequence;

    if (*track->cursor >= 0x80) {
        track->status = *track->cursor;
        ++track->cursor;
    }
    switch (track->status) {
    case 0xF0:
    case 0xF7:
        event.length = *track->cursor & 0x7F;
        while (*track->cursor & 0x80) {
            ++track->cursor;
            event.length = (event.length << 7) + (*track->cursor & 0x7F);
        }
        ++track->cursor;
        track->cursor += event.length;
        break;
    case 0xFF:
        event.meta = *track->cursor;
        ++track->cursor;
        switch (event.meta) {
        case 0x2F:
            sequence = track->sequence;
            --*(unsigned int *)(sequence + 0xC);
            *(unsigned int *)((unsigned char *)track + 0x24) = 0;
            if (*(unsigned int *)(sequence + 0xC) == 0)
                *(unsigned int *)(sequence + 0x10) = 1;
            break;
        case 0x51:
            event.length = *track->cursor & 0x7F;
            while (*track->cursor & 0x80) {
                ++track->cursor;
                event.length = (event.length << 7) + (*track->cursor & 0x7F);
            }
            ++track->cursor;
            event.tempo = *track->cursor;
            ++track->cursor;
            event.tempo = (event.tempo << 8) + *track->cursor;
            ++track->cursor;
            event.tempo = (event.tempo << 8) + *track->cursor;
            ++track->cursor;
            event.tempoSequence = track->sequence;
            event.bpm = lbl_80339A48 / event.tempo;
            *(float *)((unsigned char *)track + 0x14) = event.bpm;
            *(unsigned int *)((unsigned char *)track + 0x1C) = func_801B3124(lbl_80339A30 * (lbl_80339A34 / ((lbl_80339A38 / event.bpm) / *(signed short *)(event.tempoSequence + 0xA))));
            break;
        default:
            event.length = *track->cursor & 0x7F;
            while (*track->cursor & 0x80) {
                ++track->cursor;
                event.length = (event.length << 7) + (*track->cursor & 0x7F);
            }
            ++track->cursor;
            track->cursor += event.length;
            break;
        }
        break;
    default:
        fn_801DF458(object, track);
        break;
    }
    if (track->cursor >= *(unsigned char **)((unsigned char *)track + 8)) {
        sequence = track->sequence;
        --*(unsigned int *)(sequence + 0xC);
        *(unsigned int *)((unsigned char *)track + 0x24) = 0;
        if (*(unsigned int *)(sequence + 0xC) == 0)
            *(unsigned int *)(sequence + 0x10) = 1;
    }
}

extern void* lbl_80338648;

void fn_801DF7FC(void)
{
    lbl_80338648 = 0;
}



struct SDKSeqStateTrack {
    void *sequence;
    unsigned char *start;
    unsigned int reserved8;
    unsigned char *cursor;
    unsigned int reserved10[2];
    unsigned int initialTicks;
    unsigned int ticks;
    unsigned int delay;
    unsigned int state;
};

extern inline unsigned int SDKSeqReadDelta(struct SDKSeqStateTrack *track)
{
    unsigned int delta;
    delta = *track->cursor & 0x7F;
    while (*track->cursor & 0x80) {
        ++track->cursor;
        delta = (delta << 7) + (*track->cursor & 0x7F);
    }
    ++track->cursor;
    return delta;
};

void fn_801DF978(void *object, int state)
{
    unsigned char *sequence = object;
    int i;

    switch (state) {
    case 1:
    case 2: {
        BOOL enabled;
        if (*(unsigned int *)(sequence + 4) == 0) {
            enabled = fn_801C0D3C();
            for (i = 0; i < *(unsigned short *)(sequence + 8); ++i) {
                struct SDKSeqStateTrack *track = (struct SDKSeqStateTrack *)(sequence + 0x3354 + i * 0x28);
                track->cursor = track->start;
                track->ticks = track->initialTicks;
                track->delay = SDKSeqReadDelta(track) << 16;
                track->state = 1;
            }
            *(unsigned int *)(sequence + 0xC) = *(unsigned short *)(sequence + 8);
            fn_801C0D64(enabled);
        }
        *(unsigned int *)(sequence + 0x10) = 0;
        break;
    }
    case 0:
    case 3: {
        unsigned char message[3];
        for (i = 0; i < 16; ++i) {
            BOOL enabled;
            enabled = fn_801C0D3C();
            message[0] = 0xB0 | i;
            message[1] = 0x7B;
            message[2] = 0;
            fn_801DD0A0(sequence + 0x14, message);
            fn_801C0D64(enabled);
        }
        break;
    }
    }
    *(unsigned int *)(sequence + 4) = state;
}

/* DSPInit, adapted from MKDD libs/dolphin/dsp/dsp.c (CC0-1.0). */
extern char lbl_80255A10[];
extern const char *lbl_80337EE0;
extern s32 lbl_80338650;
extern DSPTaskInfo *lbl_8033866C;
extern DSPTaskInfo *lbl_80338678;
extern DSPTaskInfo *lbl_80338670;
extern DSPTaskInfo *lbl_80338674;
extern void fn_801DFD08(const char *format, ...);
extern void func_801BE1EC(const char *version);
extern void fn_801DFD58(s16 interrupt, OSContext *context);
typedef void (*DSPInterruptHandler)(s16 interrupt, OSContext *context);
extern DSPInterruptHandler fn_801C0D88(s16 interrupt, DSPInterruptHandler handler);
extern u32 fn_801C118C(u32 mask);

void fn_801DFB04(void)
{
    u32 oldInt;
    u16 reg;
    fn_801DFD08(lbl_80255A10 + 0x48, lbl_80255A10 + 0x68, lbl_80255A10 + 0x74);
    if (lbl_80338650 == 1) {
        return;
    }
    func_801BE1EC(lbl_80337EE0);
    oldInt = fn_801C0D3C();
    fn_801C0D88(7, fn_801DFD58);
    fn_801C118C(0x1000000);
    reg = __DSPRegs[5];
    reg = (reg & ~0xA8) | 0x800;
    __DSPRegs[5] = reg;
    reg = __DSPRegs[5];
    reg = reg & ~0xAC;
    __DSPRegs[5] = reg;
    lbl_8033866C = 0;
    lbl_80338678 = 0;
    lbl_80338670 = 0;
    lbl_80338674 = 0;
    lbl_80338650 = 1;
    fn_801C0D64(oldInt);
}

BOOL fn_801DFBC8(void)
{
    extern BOOL lbl_80338650;
    return lbl_80338650;
}

DSPTaskInfo *fn_801DFBD0(DSPTaskInfo *task)
{
    BOOL enabled;
    extern void fn_801E04A8(DSPTaskInfo *task);
    extern void fn_801E031C(DSPTaskInfo *task);
    extern DSPTaskInfo *lbl_80338674;

    enabled = fn_801C0D3C();
    fn_801E04A8(task);
    task->state = 0;
    task->flags = 1;
    fn_801C0D64(enabled);
    if (task == lbl_80338674) {
        fn_801E031C(task);
    }
    return task;
}

extern DSPTaskInfo *lbl_80338668;

extern BOOL lbl_80338664;

extern inline void SDKAssertIntInline(void)
{
    BOOL old;
    u16 tmp;
    old = fn_801C0D3C();
    tmp = __DSPRegs[5];
    __DSPRegs[5] = (tmp & ~0xA8) | 2;
    fn_801C0D64(old);
};

DSPTaskInfo *fn_801DFC40(DSPTaskInfo *task)
{
    BOOL enabled;
    enabled = fn_801C0D3C();
    if (lbl_80338678 == task) {
        lbl_80338668 = task;
        lbl_80338664 = 1;
        fn_801C0D64(enabled);
        return task;
    }
    if (task->priority < lbl_80338678->priority) {
        lbl_80338668 = task;
        lbl_80338664 = 1;
        if (lbl_80338678->state == 1) {
            SDKAssertIntInline();
        }
        fn_801C0D64(enabled);
        return task;
    }
    fn_801C0D64(enabled);
    return 0;
}

/* Release-build variadic DSP debug output; arguments are intentionally unused. */
void fn_801DFD08(const char *format, ...)
{
}

extern u32 DSPCheckMailFromDSP(void);

extern u32 DSPReadMailFromDSP(void);

extern void __DSP_exec_task(DSPTaskInfo *curr, DSPTaskInfo *next);

extern void fn_801E0548(DSPTaskInfo *task);

void fn_801DFD58(s16 interrupt, OSContext *context)
{
    /* Unused timing storage retains the original SDK stack layout. */
    OSTime unusedTime;
    OSContext exceptionContext;
    u16 reg;
    u32 mail;

    reg = __DSPRegs[5];
    reg = (reg & ~0x28) | 0x80;
    __DSPRegs[5] = reg;
    func_801BF810(&exceptionContext);
    func_801BF648(&exceptionContext);
    while (!DSPCheckMailFromDSP()) {}
    mail = DSPReadMailFromDSP();
    if ((lbl_80338678->flags & 2) && mail == 0xDCD10002) {
        mail = 0xDCD10003;
    }
    switch (mail) {
    case 0xDCD10000:
        lbl_80338678->state = 1;
        if (lbl_80338678->init_cb) {
            lbl_80338678->init_cb(lbl_80338678);
        }
        break;
    case 0xDCD10001:
        lbl_80338678->state = 1;
        if (lbl_80338678->res_cb) {
            lbl_80338678->res_cb(lbl_80338678);
        }
        break;
    case 0xDCD10002:
        if (lbl_80338664) {
            if (lbl_80338678 == lbl_80338668) {
                DSPSendMailToDSP(0xCDD10003);
                while (DSPCheckMailToDSP()) {}
                lbl_80338668 = 0;
                lbl_80338664 = 0;
                if (lbl_80338678->res_cb) {
                    lbl_80338678->res_cb(lbl_80338678);
                }
                break;
            }
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP()) {}
            __DSP_exec_task(lbl_80338678, lbl_80338668);
            lbl_80338678->state = 2;
            lbl_80338678 = lbl_80338668;
            lbl_80338664 = 0;
            lbl_80338668 = 0;
            break;
        }
        if (lbl_80338678->next == 0) {
            if (lbl_80338678 == lbl_80338674) {
                DSPSendMailToDSP(0xCDD10003);
                while (DSPCheckMailToDSP()) {}
                if (lbl_80338678->res_cb) {
                    lbl_80338678->res_cb(lbl_80338678);
                }
                break;
            }
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP()) {}
            __DSP_exec_task(lbl_80338678, lbl_80338674);
            lbl_80338678->state = 2;
            lbl_80338678 = lbl_80338674;
        } else {
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP()) {}
            __DSP_exec_task(lbl_80338678, lbl_80338678->next);
            lbl_80338678->state = 2;
            lbl_80338678 = lbl_80338678->next;
        }
        break;
    case 0xDCD10003:
        if (lbl_80338664) {
            if (lbl_80338678->done_cb) {
                lbl_80338678->done_cb(lbl_80338678);
            }
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP()) {}
            __DSP_exec_task(0, lbl_80338668);
            fn_801E0548(lbl_80338678);
            lbl_80338678 = lbl_80338668;
            lbl_80338664 = 0;
            lbl_80338668 = 0;
            break;
        }
        if (lbl_80338678->next == 0) {
            if (lbl_80338678 == lbl_80338674) {
                if (lbl_80338678->done_cb) {
                    lbl_80338678->done_cb(lbl_80338678);
                }
                DSPSendMailToDSP(0xCDD10002);
                while (DSPCheckMailToDSP()) {}
                lbl_80338678->state = 3;
                fn_801E0548(lbl_80338678);
            } else {
                if (lbl_80338678->done_cb) {
                    lbl_80338678->done_cb(lbl_80338678);
                }
                DSPSendMailToDSP(0xCDD10001);
                while (DSPCheckMailToDSP()) {}
                lbl_80338678->state = 3;
                __DSP_exec_task(0, lbl_80338674);
                lbl_80338678 = lbl_80338674;
                fn_801E0548(lbl_80338670);
            }
        } else {
            if (lbl_80338678->done_cb) {
                lbl_80338678->done_cb(lbl_80338678);
            }
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP()) {}
            lbl_80338678->state = 3;
            __DSP_exec_task(0, lbl_80338678->next);
            lbl_80338678 = lbl_80338678->next;
            fn_801E0548(lbl_80338678->prev);
        }
        break;
    case 0xDCD10004:
        if (lbl_80338678->req_cb) {
            lbl_80338678->req_cb(lbl_80338678);
        }
        break;
    }
    func_801BF810(&exceptionContext);
    func_801BF648(context);
}

void fn_801E031C(DSPTaskInfo *task)
{

    volatile u32 mail;

    while (!DSPCheckMailFromDSP())
        ;

    mail = DSPReadMailFromDSP();

    DSPSendMailToDSP(0x80F30000 | 0xA001);
    while (DSPCheckMailToDSP())
    {
    }
    DSPSendMailToDSP((u32)(task->iram_mmem_addr));
    while (DSPCheckMailToDSP())
    {
    }

    DSPSendMailToDSP(0x80F30000 | 0xC002);
    while (DSPCheckMailToDSP())
    {
    }
    DSPSendMailToDSP((u32)(task->iram_addr & 0xffff));
    while (DSPCheckMailToDSP())
    {
    }

    DSPSendMailToDSP(0x80F30000 | 0xA002);
    while (DSPCheckMailToDSP())
    {
    }
    DSPSendMailToDSP(task->iram_length);
    while (DSPCheckMailToDSP())
    {
    }

    DSPSendMailToDSP(0x80F30000 | 0xB002);
    while (DSPCheckMailToDSP())
    {
    }
    DSPSendMailToDSP(0x00000000);
    while (DSPCheckMailToDSP())
    {
    }

    DSPSendMailToDSP(0x80F30000 | 0xD001);
    while (DSPCheckMailToDSP())
    {
    }
    DSPSendMailToDSP((u32)(0xffff & task->dsp_init_vector));
    while (DSPCheckMailToDSP())
    {
    }

    fn_801DFD08("DSP is booting task: 0x%08X\n", task);
    fn_801DFD08("__DSP_boot_task()  : IRAM MMEM ADDR: 0x%08X\n", (u32)(task->iram_mmem_addr));
    fn_801DFD08("__DSP_boot_task()  : IRAM DSP ADDR : 0x%08X\n", (u32)(task->iram_addr));
    fn_801DFD08("__DSP_boot_task()  : IRAM LENGTH   : 0x%08X\n", (u32)(task->iram_length));
    fn_801DFD08("__DSP_boot_task()  : DRAM MMEM ADDR: 0x%08X\n", (u32)(task->dram_length));
    fn_801DFD08("__DSP_boot_task()  : Start Vector  : 0x%08X\n", (u32)(task->dsp_init_vector));
}





void fn_801E05DC(s32 chan, s32 result)
{
}



/* __CARDExtHandler — MKDD CARDBios.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
void fn_801E0614(s32 chan, OSContext *context)
{
    CARDControl *card;
    CARDCallback callback;
    extern CARDControl lbl_80335C40[2];
    typedef void (*TimeoutEXICallback)(signed long chan, OSContext *context);
    extern TimeoutEXICallback fn_801C5274(signed long chan, TimeoutEXICallback callback);
    extern void func_801BE52C(OSAlarm *alarm);

    card = &lbl_80335C40[chan];
    if (card->attached)
    {
        card->attached = 0;
        fn_801C5274(chan, 0);
        func_801BE52C(&card->alarm);
        callback = card->exiCallback;
        if (callback)
        {
            card->exiCallback = 0;
            callback(chan, -3);
        }
        if (card->result != -1)
        {
            card->result = -3;
        }
        callback = card->extCallback;
        if (callback && 7 <= card->mountStep)
        {
            card->extCallback = 0;
            callback(chan, -3);
        }
    }
}

/* __CARDExiHandler — MKDD CARDBios.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
void fn_801E06EC(s32 chan, OSContext *context)
{
    CARDControl *card;
    CARDCallback callback;
    u8 status;
    s32 result;
    extern CARDControl lbl_80335C40[2];
    extern void func_801BE52C(OSAlarm *alarm);
    extern BOOL fn_801C5F20(signed long chan, unsigned long dev,
                           void (*callback)(signed long, OSContext *));
    extern s32 fn_801E09F0(s32 chan, u8 *status);
    extern s32 fn_801E0AE0(s32 chan);
    extern s32 fn_801E0C30(s32 chan);
    extern BOOL fn_801C6014(s32 chan);

    card = &lbl_80335C40[chan];
    func_801BE52C(&card->alarm);
    if (!card->attached)
    {
        return;
    }
    if (!fn_801C5F20(chan, 0, 0))
    {
        result = -128;
        goto fatal;
    }
    if ((result = fn_801E09F0(chan, &status)) < 0 ||
        (result = fn_801E0AE0(chan)) < 0)
    {
        goto error;
    }
    if ((result = (status & 0x18) ? -5 : 0) == -5 && --card->retry > 0)
    {
        result = fn_801E0C30(chan);
        if (result >= 0)
        {
            return;
        }
        goto fatal;
    }
error:
    fn_801C6014(chan);
fatal:
    callback = card->exiCallback;
    if (callback)
    {
        card->exiCallback = 0;
        callback(chan, result);
    }
}

/* __CARDTxHandler — MKDD libs/dolphin/card/CARDBios.c (CC0-1.0). */
void fn_801E0804(s32 chan, OSContext *context)
{
    CARDControl *card;
    CARDCallback callback;
    BOOL err;
    extern CARDControl lbl_80335C40[2];
    extern BOOL fn_801C588C(s32 chan);
    extern BOOL fn_801C6014(s32 chan);
    extern BOOL fn_801C5464(s32 chan);

    card = &lbl_80335C40[chan];
    err = !fn_801C588C(chan);
    fn_801C6014(chan);
    callback = card->txCallback;
    if (callback)
    {
        card->txCallback = 0;
        callback(chan, (!err && fn_801C5464(chan)) ? 0 : -3);
    }
}


void fn_801E08AC(s32 chan, OSContext *context)
{
    extern CARDControl lbl_80335C40[2];
    extern BOOL fn_801C5464(s32 chan);
    CARDControl *card;
    CARDCallback callback;

    card = &lbl_80335C40[chan];
    callback = card->unlockCallback;
    if (callback)
    {
        card->unlockCallback = 0;
        callback(chan, fn_801C5464(chan) ? 1 : -3);
    }
}


/* __CARDEnableInterrupt — MKDD CARDBios.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
s32 fn_801E0930(s32 chan, BOOL enable)
{
    BOOL err;
    u32 cmd;
    extern BOOL fn_801C5760(signed long chan, unsigned long dev, unsigned long freq);
    extern BOOL fn_801C4BF8(signed long chan, void *buf, signed long len,
                           unsigned long type,
                           void (*callback)(signed long chan, OSContext *context));
    extern BOOL fn_801C4FE0(signed long chan);
    extern BOOL fn_801C588C(s32 chan);

    if (!fn_801C5760(chan, 0, 4))
    {
        return -3;
    }

    cmd = enable ? 0x81010000 : 0x81000000;
    err = 0;
    err |= !fn_801C4BF8(chan, &cmd, 2, 1, 0);
    err |= !fn_801C4FE0(chan);
    err |= !fn_801C588C(chan);
    return err ? -3 : 0;
}

/* __CARDReadStatus — MKDD CARDBios.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
s32 fn_801E09F0(s32 chan, u8 *status)
{
    BOOL err;
    u32 cmd;
    extern BOOL fn_801C5760(signed long chan, unsigned long dev, unsigned long freq);
    extern BOOL fn_801C4BF8(signed long chan, void *buf, signed long len,
                           unsigned long type,
                           void (*callback)(signed long chan, OSContext *context));
    extern BOOL fn_801C4FE0(signed long chan);
    extern BOOL fn_801C588C(s32 chan);

    if (!fn_801C5760(chan, 0, 4))
    {
        return -3;
    }

    cmd = 0x83000000;
    err = 0;
    err |= !fn_801C4BF8(chan, &cmd, 2, 1, 0);
    err |= !fn_801C4FE0(chan);
    err |= !fn_801C4BF8(chan, status, 1, 0, 0);
    err |= !fn_801C4FE0(chan);
    err |= !fn_801C588C(chan);
    return err ? -3 : 0;
}

/* __CARDClearStatus — MKDD CARDBios.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
s32 fn_801E0AE0(s32 chan)
{
    BOOL err;
    u32 cmd;
    extern BOOL fn_801C5760(signed long chan, unsigned long dev, unsigned long freq);
    extern BOOL fn_801C4BF8(signed long chan, void *buf, signed long len,
                           unsigned long type,
                           void (*callback)(signed long chan, OSContext *context));
    extern BOOL fn_801C4FE0(signed long chan);
    extern BOOL fn_801C588C(s32 chan);

    if (!fn_801C5760(chan, 0, 4))
    {
        return -3;
    }

    cmd = 0x89000000;
    err = 0;
    err |= !fn_801C4BF8(chan, &cmd, 1, 1, 0);
    err |= !fn_801C4FE0(chan);
    err |= !fn_801C588C(chan);

    return err ? -3 : 0;
}

extern CARDControl lbl_80335C40[2];
typedef void (*TimeoutEXICallback)(signed long chan, OSContext* context);
extern TimeoutEXICallback fn_801C5274(signed long chan, TimeoutEXICallback callback);

/* MKDD TimeoutHandler, CARDBios.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
void fn_801E0B8C(OSAlarm *alarm, OSContext *context)
{
    s32 chan;
    CARDControl *card;
    CARDCallback callback;
    for (chan = 0; chan < 2; ++chan)
    {
        card = &lbl_80335C40[chan];
        if (alarm == &card->alarm)
        {
            break;
        }
    }
    if (!card->attached)
    {
        return;
    }
    fn_801C5274(chan, 0);
    callback = card->exiCallback;
    if (callback)
    {
        card->exiCallback = 0;
        callback(chan, -5);
    }
}



/* UnlockedCallback — MKDD libs/dolphin/card/CARDBios.c, CC0-1.0.
 * Reference snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
extern BOOL fn_801C5F20(signed long chan, unsigned long dev,
                           void (*callback)(signed long, OSContext*));
extern void fn_801E08AC(signed long chan, OSContext* context);
extern s32 fn_801E0C30(s32 chan);

void fn_801E0E5C(s32 chan, s32 result)
{
    CARDCallback callback;
    CARDControl *card;

    card = &lbl_80335C40[chan];
    if (result >= 0)
    {
        card->unlockCallback = fn_801E0E5C;
        if (!fn_801C5F20(chan, 0, fn_801E08AC))
        {
            result = 0;
        }
        else
        {
            card->unlockCallback = 0;
            result = fn_801E0C30(chan);
        }
    }

    if (result < 0)
    {
        switch (card->cmd[0])
        {
        case 0x52:
            callback = card->txCallback;
            if (callback)
            {
                card->txCallback = 0;
                callback(chan, result);
            }

            break;
        case 0xF2:
        case 0xF4:
        case 0xF1:
            callback = card->exiCallback;
            if (callback)
            {
                card->exiCallback = 0;
                callback(chan, result);
            }
            break;
        }
    }
}



/* __CARDReadSegment — MKDD CARDBios.c, CC0-1.0.
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
s32 fn_801E1120(s32 chan, CARDCallback callback)
{
    CARDControl *card;
    s32 result;
    extern CARDControl lbl_80335C40[2];
    extern s32 fn_801E0F6C(s32 chan, CARDCallback txCallback, CARDCallback exiCallback);
    extern BOOL fn_801C4E54(signed long chan, void *buf, signed long len, unsigned long type);
    extern BOOL fn_801C4EF4(signed long chan, void *buf, signed long len, unsigned long type, TimeoutEXICallback callback);
    extern void fn_801E0804(s32 chan, OSContext *context);
    extern BOOL fn_801C588C(s32 chan);
    extern BOOL fn_801C6014(s32 chan);

    card = &lbl_80335C40[chan];
    card->cmd[0] = 0x52;
    card->cmd[1] = (u8)((card->addr >> 17) & 0x7f);
    card->cmd[2] = (u8)((card->addr >> 9) & 0xff);
    card->cmd[3] = (u8)((card->addr >> 7) & 0x03);
    card->cmd[4] = (u8)(card->addr & 0x7f);
    card->cmdlen = 5;
    card->mode = 0;
    card->retry = 0;

    result = fn_801E0F6C(chan, callback, 0);
    if (result == -1)
    {
        result = 0;
    }
    else if (result >= 0)
    {
        if (!fn_801C4E54(chan, card->cmd, card->cmdlen, 1) ||
            !fn_801C4E54(chan, (u8 *)card->workArea + 512, card->latency, 1) ||
            !fn_801C4EF4(chan, card->buffer, 512, card->mode, (TimeoutEXICallback)fn_801E0804))
        {
            card->txCallback = 0;
            fn_801C588C(chan);
            fn_801C6014(chan);
            result = -3;
        }
        else
        {
            result = 0;
        }
    }
    return result;
}

s32 fn_801E1254(s32 chan, CARDCallback callback)
{
    /* MKDD __CARDWritePage, CARDBios.c (CC0-1.0), snapshot
     * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
    CARDControl *card;
    s32 result;
    extern CARDControl lbl_80335C40[2];
    extern s32 fn_801E0F6C(s32 chan, CARDCallback txCallback, CARDCallback exiCallback);
    extern BOOL fn_801C4E54(signed long chan, void *buf, signed long len, unsigned long type);
    extern BOOL fn_801C4EF4(signed long chan, void *buf, signed long len, unsigned long type, TimeoutEXICallback callback);
    extern void fn_801E0804(s32 chan, OSContext *context);
    extern BOOL fn_801C588C(s32 chan);
    extern BOOL fn_801C6014(s32 chan);

    card = &lbl_80335C40[chan];
    card->cmd[0] = 0xF2;
    card->cmd[1] = (u8)((card->addr >> 17) & 0x7f);
    card->cmd[2] = (u8)((card->addr >> 9) & 0xff);
    card->cmd[3] = (u8)((card->addr >> 7) & 0x03);
    card->cmd[4] = (u8)(card->addr & 0x7f);
    card->cmdlen = 5;
    card->mode = 1;
    card->retry = 3;

    result = fn_801E0F6C(chan, 0, callback);
    if (result == -1)
    {
        result = 0;
    }
    else if (result >= 0)
    {
        if (!fn_801C4E54(chan, card->cmd, card->cmdlen, 1) ||
            !fn_801C4EF4(chan, card->buffer, 128, card->mode, (TimeoutEXICallback)fn_801E0804))
        {
            card->exiCallback = 0;
            fn_801C588C(chan);
            fn_801C6014(chan);
            result = -3;
        }
        else
        {
            result = 0;
        }
    }
    return result;
}

s32 fn_801E1370(s32 chan, u32 addr, CARDCallback callback)
{
    /* MKDD __CARDEraseSector, libs/dolphin/card/CARDBios.c; CC0-1.0.
     * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
    CARDControl *card;
    s32 result;
    extern CARDControl lbl_80335C40[2];
    extern s32 fn_801E0F6C(s32 chan, CARDCallback txCallback, CARDCallback exiCallback);
    extern BOOL fn_801C4E54(signed long chan, void *buf, signed long len, unsigned long type);
    extern BOOL fn_801C588C(s32 chan);
    extern BOOL fn_801C6014(s32 chan);

    card = &lbl_80335C40[chan];
    card->cmd[0] = 0xF1;
    card->cmd[1] = (u8)((addr >> 17) & 0x7f);
    card->cmd[2] = (u8)((addr >> 9) & 0xff);
    card->cmdlen = 3;
    card->mode = -1;
    card->retry = 3;

    result = fn_801E0F6C(chan, 0, callback);
    if (result == -1)
    {
        result = 0;
    }
    else if (result >= 0)
    {
        if (!fn_801C4E54(chan, card->cmd, card->cmdlen, 1))
        {
            card->exiCallback = 0;
            result = -3;
        }
        else
        {
            result = 0;
        }
        fn_801C588C(chan);
        fn_801C6014(chan);
    }
    return result;
}

struct SDKResetFunctionInfo;

#pragma push /* fn_801E1450 context */
/* Isolated MWCC BSS anchor. */
extern CARDControl lbl_80335C40[2];

/* CARDInit — MKDD libs/dolphin/card/CARDBios.c (CC0-1.0).
 * Revision 1d2918ca577817ba431baddb78dda24831e0e0bb. */
void fn_801E1450(void)
{
    int chan;
    CARDControl *card;
    extern u16 fn_801C0620(void);
    extern u16 lbl_80338680;
    extern const char *lbl_80337EE8;
    extern void fn_801DFB04(void);
    extern void func_801BE218(void);
    extern void OSInitThreadQueue(OSThreadQueue *queue);
    extern void OSCreateAlarm(OSAlarm *alarm);
    extern void fn_801E1504(const DVDDiskID *id);
    extern struct SDKResetFunctionInfo lbl_80255C18;
    extern void OSRegisterResetFunction(struct SDKResetFunctionInfo *info);

    card = lbl_80335C40;
    if (card[0].diskID && card[1].diskID)
        return;
    lbl_80338680 = fn_801C0620();
    func_801BE1EC(lbl_80337EE8);
    fn_801DFB04();
    func_801BE218();
    for (card = lbl_80335C40, chan = 0; chan < 2; ++chan, ++card)
    {
        card->result = -3;
        OSInitThreadQueue(&card->threadQueue);
        OSCreateAlarm(&card->alarm);
    }
    fn_801E1504((const DVDDiskID *)0x80000000);
    OSRegisterResetFunction(&lbl_80255C18);
}
#pragma pop

extern u16 lbl_80338680;

u16 fn_801E14FC(void)
{
    return lbl_80338680;
}

/* MKDD __CARDSetDiskID, libs/dolphin/card/CARDBios.c; CC0-1.0.
 * The empty disk ID follows the two 0x110-byte control blocks. */
extern CARDControl lbl_80335C40[2];

void fn_801E1504(const DVDDiskID *id)
{
    CARDControl *cards = lbl_80335C40;
    cards[0].diskID = id ? id : (const DVDDiskID *)(cards + 2);
    cards[1].diskID = id ? id : (const DVDDiskID *)(cards + 2);
}

/* MKDD __CARDGetControlBlock, libs/dolphin/card/CARDBios.c; CC0-1.0. */
s32 fn_801E153C(s32 chan, CARDControl **pcard)
{
    BOOL enabled;
    s32 result;
    CARDControl *card;

    card = &lbl_80335C40[chan];
    if (chan < 0 || chan >= 2 || card->diskID == 0)
    {
        return -128;
    }

    enabled = fn_801C0D3C();
    if (!card->attached)
    {
        result = -3;
    }
    else if (card->result == -1)
    {
        result = -1;
    }
    else
    {
        card->result = -1;
        result = 0;
        card->apiCallback = 0;
        *pcard = card;
    }
    fn_801C0D64(enabled);
    return result;
}



/* Based on MKDD __CARDSync, libs/dolphin/card/CARDBios.c (CC0-1.0).
 * The result-code range check is expanded here. */
s32 fn_801E17D8(s32 channel)
{
    CARDControl *card;
    long result;
    BOOL enabled;
    s32 value;

    card = &lbl_80335C40[channel];
    enabled = fn_801C0D3C();
    goto check;
sleep:
    fn_801C3D24(&card->threadQueue);
check:
    if (channel < 0 || channel >= 2)
        value = -128;
    else
        value = card->result;
    result = value;
    if (result == -1)
        goto sleep;
    fn_801C0D64(enabled);
    return result;
}

/* OnReset — MKDD libs/dolphin/card/CARDBios.c (CC0-1.0). */
BOOL fn_801E1870(BOOL final)
{
    extern s32 fn_801E385C(s32 channel);

    if (!final)
    {
        if (fn_801E385C(0) == -1 || fn_801E385C(1) == -1)
        {
            return 0;
        }
    }
    return 1;
}

/* MKDD WriteCallback, libs/dolphin/card/CARDBlock.c; CC0-1.0. */
void fn_801E18C8(s32 chan, s32 result) {
  CARDControl* card;
  CARDCallback callback;
  u16* fat;
  u16* fatBack;

  card = &lbl_80335C40[chan];

  if (result >= 0) {
    fat = (u16*)((u8*)card->workArea + 0x6000);
    fatBack = (u16*)((u8*)card->workArea + 0x8000);

    if (card->currentFat == fat) {
      card->currentFat = fatBack;
      func_801B89C8(fatBack, fat, 0x2000);
    } else {
      card->currentFat = fat;
      func_801B89C8(fat, fatBack, 0x2000);
    }
  }

  if (card->apiCallback == 0) {
    __CARDPutControlBlock(card, result);
  }

  callback = card->eraseCallback;
  if (callback) {
    card->eraseCallback = 0;
    callback(chan, result);
  }
}

/* MKDD EraseCallback, libs/dolphin/card/CARDBlock.c; CC0-1.0. */
void fn_801E199C(s32 chan, s32 result)
{
    extern void fn_801E18C8(s32 chan, s32 result);
    extern s32 fn_801E6A68(s32 chan, u32 addr, s32 length, void* dst, CARDCallback callback);
    CARDControl* card;
    CARDCallback callback;
    u32 temp[2]; /* Retain the donor's stack layout. */
    u16* fat;
    u32 addr;

    card = &lbl_80335C40[chan];
    if (result < 0) {
        goto error;
    }
    {
        /* The scoped copy retains the inlined getter's register allocation. */
        u16* localFat = card->currentFat;
        fat = localFat;
        addr = ((u32)fat - (u32)card->workArea) / 8192u * card->sectorSize;
        result = fn_801E6A68(chan, addr, 8192, fat, fn_801E18C8);
    }
    if (result < 0) {
        goto error;
    }
    return;
error:
    if (card->apiCallback == 0) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        callback(chan, result);
    }
}

s32 fn_801E1A64(s32 chan, u32 cBlock, CARDCallback callback) {
  /* MKDD __CARDAllocBlock, libs/dolphin/card/CARDBlock.c; CC0-1.0.
   * The array and scoped getter copy retain MWCC's original registers. */
  extern s32 fn_801E1C18(s32 chan, u16* fat, CARDCallback callback);
  u16* fat[1];
  CARDControl* card;
  u16 iBlock;
  u16 startBlock;
  u16 prevBlock;
  u16 count;

  card = &lbl_80335C40[chan];
  if (!card->attached) {
    return -3;
  }

  {
    u16* localFat = card->currentFat;
    fat[0] = localFat;
  }
  if (fat[0][3] < cBlock) {
    return -9;
  }

  fat[0][3] -= cBlock;
  startBlock = 0xFFFF;
  iBlock = fat[0][4];
  count = 0;
  while (0 < cBlock) {
    if (card->cBlock - 5 < ++count) {
      return -6;
    }

    iBlock++;
    if (!(5 <= iBlock && iBlock < card->cBlock)) {
      iBlock = 5;
    }

    if (fat[0][iBlock] == 0x0000u) {
      if (startBlock == 0xFFFF) {
        startBlock = iBlock;
      } else {
        fat[0][prevBlock] = iBlock;
      }
      prevBlock = iBlock;
      fat[0][iBlock] = 0xFFFF;
      --cBlock;
    }
  }
  fat[0][4] = iBlock;
  card->startBlock = startBlock;

  return fn_801E1C18(chan, fat[0], callback);
}

/* MKDD __CARDFreeBlock, libs/dolphin/card/CARDBlock.c; CC0-1.0.
 * A one-element pointer array preserves the original MWCC register allocation. */
extern s32 fn_801E1C18(s32 chan, u16* fat, CARDCallback callback);

s32 fn_801E1B7C(s32 chan, u16 nBlock, CARDCallback callback)
{
    CARDControl* card;
    u16* fat[1];
    u16 nextBlock;

    card = &lbl_80335C40[chan];
    if (!card->attached) {
        return -3;
    }
    fat[0] = card->currentFat;
    while (nBlock != 0xFFFF) {
        if (!(5 <= nBlock && nBlock < card->cBlock)) {
            return -6;
        }
        nextBlock = fat[0][nBlock];
        fat[0][nBlock] = 0;
        nBlock = nextBlock;
        ++fat[0][3];
    }
    return fn_801E1C18(chan, fat[0], callback);
}

/* MKDD __CARDUpdateFatBlock, libs/dolphin/card/CARDBlock.c; CC0-1.0. */
s32 fn_801E1C18(s32 chan, u16* fat, CARDCallback callback)
{
    extern void __CARDCheckSum(void* ptr, int length, u16* checksum, u16* checksumInv);
    extern void func_801BEEFC(void* address, u32 size);
    extern void fn_801E199C(s32 chan, s32 result);
    extern s32 fn_801E1370(s32 chan, u32 addr, CARDCallback callback);
    CARDControl* card;

    card = &lbl_80335C40[chan];
    ++fat[2];
    __CARDCheckSum(fat + 2, 0x1FFC, fat, fat + 1);
    func_801BEEFC(fat, 0x2000);
    card->eraseCallback = callback;
    return fn_801E1370(chan, (((u32)fat - (u32)card->workArea) / 8192u) * card->sectorSize,
                       fn_801E199C);
}

/* MKDD WriteCallback, libs/dolphin/card/CARDDir.c; CC0-1.0. */
void fn_801E1CCC(s32 chan, s32 result) {
  CARDControl* card;
  CARDCallback callback;

  card = &lbl_80335C40[chan];
  if (0 <= result) {
    CARDDir* dir0 = (CARDDir*)((u8*)card->workArea + 0x2000);
    CARDDir* dir1 = (CARDDir*)((u8*)card->workArea + 0x4000);

    if (card->currentDir == dir0) {
      card->currentDir = dir1;
      func_801B89C8(dir1, dir0, 0x2000);
    } else {
      card->currentDir = dir0;
      func_801B89C8(dir0, dir1, 0x2000);
    }
  }

error:
  if (card->apiCallback == 0) {
    __CARDPutControlBlock(card, result);
  }
  callback = card->eraseCallback;
  if (callback) {
    card->eraseCallback = 0;
    callback(chan, result);
  }
}

void fn_801E1D9C(s32 chan, s32 result)
{
    /* MKDD EraseCallback, CARDDir.c; CC0-1.0. */
    extern void fn_801E1CCC(s32 chan, s32 result);
    extern s32 fn_801E6A68(s32 chan, u32 addr, s32 length, void* src, CARDCallback callback);
    CARDControl* card;
    CARDCallback callback;
    CARDDir* dir;
    /* Retain the donor scratch words for the original stack layout. */
    u32 tmp[2];
    u32 addr;
    CARDDir* data;

    card = &lbl_80335C40[chan];
    if (result < 0) {
        goto error;
    }

    dir = card->currentDir;
    addr = ((u32)dir - (u32)card->workArea) / 0x2000 * card->sectorSize;
    /* Preserve the directory pointer copy used for the write argument. */
    data = dir;
    result = fn_801E6A68(chan, addr, 0x2000, data, fn_801E1CCC);
    if (result < 0) {
        goto error;
    }
    return;

error:
    if (card->apiCallback == 0) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        callback(chan, result);
    }
}

s32 fn_801E1E64(s32 chan, CARDCallback callback)
{
    /* MKDD __CARDUpdateDir, libs/dolphin/card/CARDDir.c; CC0-1.0. */
    extern void __CARDCheckSum(void* ptr, int length, u16* checksum, u16* checksumInv);
    extern void func_801BEEFC(void* address, u32 size);
    extern void fn_801E1D9C(s32 chan, s32 result);
    extern s32 fn_801E1370(s32 chan, u32 addr, CARDCallback callback);
    CARDControl* card;
    CARDDirCheck* check;
    u32 addr;
    /* One pointer slot preserves the original MWCC register allocation. */
    CARDDir* dir[1];

    card = &lbl_80335C40[chan];
    if (!card->attached) {
        return -3;
    }

    dir[0] = card->currentDir;
    ++((CARDDirCheck*)&dir[0][127])->checkCode;
    check = (CARDDirCheck*)&dir[0][127];
    __CARDCheckSum(dir[0], 0x2000 - sizeof(u32), &check->checkSum, &check->checkSumInv);
    func_801BEEFC(dir[0], 0x2000);

    card->eraseCallback = callback;
    addr = ((u32)dir[0] - (u32)card->workArea) / 0x2000 * card->sectorSize;
    return fn_801E1370(chan, addr, fn_801E1D9C);
}

typedef struct CARDID {
    u8 serial[32];
    u16 deviceID;
    u16 size;
    u16 encode;
    u8 padding[470];
    u16 checkSum;
    u16 checkSumInv;
} CARDID;

typedef struct OSSramEx {
    u8 flashID[2][12];
} OSSramEx;

extern void* fn_801C2524(void);

extern BOOL fn_801C28AC(BOOL commit);

extern u16 fn_801E14FC(void);

s32 fn_801E20D8(CARDControl* card) {
  CARDID* id;
  u16 checksum;
  u16 checksumInv;
  OSSramEx* sramEx;
  OSTime rand;
  int i;

  id = card->workArea;

  if (id->deviceID != 0 || id->size != card->size) {
    return -6;
  }

  SDKCardCheckSumInline(id, sizeof(CARDID) - sizeof(u32), &checksum, &checksumInv);
  if (id->checkSum != checksum || id->checkSumInv != checksumInv) {
    return -6;
  }

  rand = *(OSTime*)&id->serial[12];
  sramEx = fn_801C2524();

  for (i = 0; i < 12; i++) {
    rand = (rand * 1103515245 + 12345) >> 16;
    if (id->serial[i] != (u8)(sramEx->flashID[card - lbl_80335C40][i] + rand)) {
      fn_801C28AC(0);
      return -6;
    }
    rand = ((rand * 1103515245 + 12345) >> 16) & 0x7FFF;
  }

  fn_801C28AC(0);
  if (id->encode != fn_801E14FC()) {
    return -13;
  }

  return 0;
}

/* MKDD __CARDVerify, libs/dolphin/card/CARDCheck.c; CC0-1.0.
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * VerifyID retains its canonical address-based name. */
extern s32 fn_801E20D8(CARDControl* card);

s32 fn_801E2820(CARDControl* card) {
    s32 result;
    int errors;

    result = fn_801E20D8(card);
    if (result < 0) {
        return result;
    }

    errors = VerifyDir(card, 0);
    errors += VerifyFAT(card, 0);
    switch (errors) {
    case 0:
        return 0;
    case 1:
        return -6;
    default:
        return -6;
    }
}

extern s32 VerifyDir(CARDControl*, int*);
extern s32 VerifyFAT(CARDControl*, int*);
extern s32 fn_801E1E64(s32, CARDCallback);

s32 fn_801E28AC(s32 chan, s32* xferBytes, CARDCallback callback) {
  /* MKDD CARDCheckExAsync, libs/dolphin/card/CARDCheck.c; CC0-1.0.
   * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
  CARDControl* card;
  CARDDir* dir[2];
  u16* fat[2];
  u16* map;
  s32 result;
  int errors;
  int currentFat;
  int currentDir;
  s32 fileNo;
  u16 iBlock;
  u16 cBlock;
  u16 cFree;
  BOOL updateFat = 0;
  BOOL updateDir = 0;
  BOOL updateOrphan = 0;

  if (xferBytes) {
    *xferBytes = 0;
  }

  result = fn_801E153C(chan, &card);
  if (result < 0) {
    return result;
  }

  result = fn_801E20D8(card);
  if (result < 0) {
    return __CARDPutControlBlock(card, result);
  }

  errors = VerifyDir(card, &currentDir);
  errors += VerifyFAT(card, &currentFat);
  if (1 < errors) {
    return __CARDPutControlBlock(card, -6);
  }

  dir[0] = (CARDDir*)((u8*)card->workArea + (1 + 0) * 8192);
  dir[1] = (CARDDir*)((u8*)card->workArea + (1 + 1) * 8192);
  fat[0] = (u16*)((u8*)card->workArea + (3 + 0) * 8192);
  fat[1] = (u16*)((u8*)card->workArea + (3 + 1) * 8192);

  switch (errors) {
  case 0:
    break;
  case 1:
    if (!card->currentDir) {
      card->currentDir = dir[currentDir];
      func_801B89C8(dir[currentDir], dir[currentDir ^ 1], 8192);
      updateDir = 1;
    } else {
      card->currentFat = fat[currentFat];
      func_801B89C8(fat[currentFat], fat[currentFat ^ 1], 8192);
      updateFat = 1;
    }
    break;
  }

  map = fat[currentFat ^ 1];
  memset_like(map, 0, 8192);

  for (fileNo = 0; fileNo < 127; fileNo++) {
    CARDDir* ent;

    ent = &card->currentDir[fileNo];
    if (ent->gameName[0] == 0xff) {
      continue;
    }

    for (iBlock = ent->startBlock, cBlock = 0; iBlock != 0xFFFF && cBlock < ent->length;
         iBlock = card->currentFat[iBlock], ++cBlock) {
      if (!(5 <= iBlock && iBlock < card->cBlock) || 1 < ++map[iBlock]) {
        return __CARDPutControlBlock(card, -6);
      }
    }
    if (cBlock != ent->length || iBlock != 0xFFFF) {
      return __CARDPutControlBlock(card, -6);
    }
  }

  cFree = 0;
  for (iBlock = 5; iBlock < card->cBlock; iBlock++) {
    u16 nextBlock;

    nextBlock = card->currentFat[iBlock];
    if (map[iBlock] == 0) {
      if (nextBlock != 0) {
        card->currentFat[iBlock] = 0;
        updateOrphan = 1;
      }
      cFree++;
    } else if (!(5 <= nextBlock && nextBlock < card->cBlock) && nextBlock != 0xFFFF) {
      return __CARDPutControlBlock(card, -6);
    }
  }
  if (cFree != card->currentFat[3]) {
    card->currentFat[3] = cFree;
    updateOrphan = 1;
  }
  if (updateOrphan) {
    SDKCardCheckSumInline(&card->currentFat[2], 8192 - sizeof(u32),
                   &card->currentFat[0], &card->currentFat[1]);
  }

  func_801B89C8(fat[currentFat ^ 1], fat[currentFat], 8192);

  if (updateDir) {
    if (xferBytes) {
      *xferBytes = 8192;
    }
    return fn_801E1E64(chan, callback);
  }

  if (updateFat | updateOrphan) {
    if (xferBytes) {
      *xferBytes = 8192;
    }
    return fn_801E1C18(chan, card->currentFat, callback);
  }

  __CARDPutControlBlock(card, 0);
  if (callback) {
    BOOL enabled = fn_801C0D3C();
    callback(chan, 0);
    fn_801C0D64(enabled);
  }
  return 0;
}

/* MKDD CARDCheck, libs/dolphin/card/CARDCheck.c; CC0-1.0. */
extern s32 fn_801E28AC(s32 chan, s32* xferBytes, CARDCallback callback);
extern void fn_801E05E0(s32 chan, s32 result);
extern s32 fn_801E17D8(s32 chan);

s32 fn_801E2E3C(s32 channel)
{
    s32 result;
    s32 xferBytes;

    result = fn_801E28AC(channel, &xferBytes, fn_801E05E0);
    if (result < 0 || &xferBytes == 0) {
        return result;
    }
    return fn_801E17D8(channel);
}

/* MKDD IsCard, libs/dolphin/card/CARDMount.c; CC0-1.0.
 * Revision 1d2918ca577817ba431baddb78dda24831e0e0bb. */
extern u16 lbl_80337EF0;
extern u32 lbl_80255C28[8];

BOOL fn_801E2E90(u32 id) {
  u32 size;
  s32 sectorSize;
  if (id & (0xFFFF0000) && (id != 0x80000004 || lbl_80337EF0 == 0xFFFF)) {
    return 0;
  }

  if ((id & 3) != 0) {
    return 0;
  }

  size = id & 0xfc;
  switch (size) {
  case 4:
  case 8:
  case 16:
  case 32:
  case 64:
  case 128:
    break;
  default:
    return 0;
    break;
  }

  sectorSize = lbl_80255C28[(id & 0x00003800) >> 11];
  if (sectorSize == 0) {
    return 0;
  }

  if ((size * 1024 * 1024 / 8) / sectorSize < 8) {
    return 0;
  }

  return 1;
}



typedef struct MountSramEx {
    u8 flashID[2][12];
    u8 reserved[14];
    u8 flashIDCheckSum[2];
} MountSramEx;

extern void* fn_801C2524(void);

extern void fn_801E06EC(s32 chan, OSContext* context);

extern BOOL fn_801C5464(s32 chan);

extern BOOL fn_801C6014(s32 chan);

extern s32 fn_801E0AE0(s32 chan);

extern s32 fn_801E09F0(s32 chan, u8* status);

extern s32 fn_801E0930(s32 chan, BOOL enable);

extern BOOL fn_801E2E90(u32 id);

extern BOOL fn_801C28AC(BOOL commit);

extern signed long fn_801C6130(signed long chan, unsigned long dev, unsigned long* id);

extern s32 fn_801E5960(s32 chan, u8* id);

extern u32 lbl_80255C48[8];

extern s32 fn_801E6928(s32 chan, u32 addr, s32 length, void* dst, CARDCallback callback);

extern void fn_801E34E8(s32 chan, s32 result);

extern void fn_801E37C0(s32 chan, s32 result);

extern void func_801BEEA0(void* addr, unsigned long length);

s32 fn_801E30D8(s32 chan)
{
    CARDControl* card;
    s32 result;
    unsigned long id;
    u8 status;
    MountSramEx* sram;
    u8 checkSum;
    int i;
    u16 vendorID;

    card = &lbl_80335C40[chan];
    if (card->mountStep == 0) {
        if (!fn_801C6130(chan, 0, &id)) {
            result = -3;
        } else {
            if (fn_801E2E90(id)) result = 0;
            else result = -2;
        }
        if (result < 0) goto error;
        card->cid = id;
        card->size = id & 0xfc;
        card->sectorSize = lbl_80255C28[(id & 0x3800) >> 11];
        card->cBlock = (card->size * 1024 * 1024 / 8) / card->sectorSize;
        card->latency = lbl_80255C48[(id & 0x0700) >> 8];
        result = fn_801E0AE0(chan);
        if (result < 0) goto error;
        result = fn_801E09F0(chan, &status);
        if (result < 0) goto error;
        if (!fn_801C5464(chan)) {
            result = -3;
            goto error;
        }
        if (!(status & 0x40)) {
            result = fn_801E5960(chan, card->id);
            if (result < 0) goto error;
            sram = fn_801C2524();
            for (i = 0, checkSum = 0; i < 12; ++i) {
                sram->flashID[chan][i] = card->id[i];
                checkSum += card->id[i];
            }
            sram->flashIDCheckSum[chan] = ~checkSum;
            fn_801C28AC(1);
            return result;
        }
        card->mountStep = 1;
        sram = fn_801C2524();
        for (i = 0, checkSum = 0; i < 12; ++i) {
            checkSum += sram->flashID[chan][i];
        }
        fn_801C28AC(0);
        if (sram->flashIDCheckSum[chan] != (u8)~checkSum) {
            result = -5;
            goto error;
        }
    }
    if (card->mountStep == 1) {
        if (card->cid == 0x80000004) {
            sram = fn_801C2524();
            vendorID = *(u16*)sram->flashID[chan];
            fn_801C28AC(0);
            if (lbl_80337EF0 == 0xffff || vendorID != lbl_80337EF0) {
                result = -2;
                goto error;
            }
        }
        card->mountStep = 2;
        result = fn_801E0930(chan, 1);
        if (result < 0) goto error;
        /* EXI uses SDK long; this unit uses int. Both are 32-bit on Gekko. */
        fn_801C5274(chan, (TimeoutEXICallback)fn_801E06EC);
        fn_801C6014(chan);
        func_801BEEA0(card->workArea, 5 * 8192);
    }
    result = fn_801E6928(chan, card->sectorSize * (card->mountStep - 2), 8192,
        (u8*)card->workArea + 8192 * (card->mountStep - 2), fn_801E34E8);
    if (result < 0) __CARDPutControlBlock(card, result);
    return result;
error:
    fn_801C6014(chan);
    fn_801E37C0(chan, result);
    return result;
}

/* MKDD __CARDMountCallback, libs/dolphin/card/CARDMount.c; CC0-1.0.
 * Reference snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
extern s32 fn_801E30D8(s32 chan);
extern s32 fn_801E2820(CARDControl* card);
extern void fn_801E37C0(s32 chan, s32 result);

void fn_801E34E8(s32 chan, s32 result) {
  CARDControl* card;
  CARDCallback callback;

  card = &lbl_80335C40[chan];

  switch (result) {
  case 0:
    if (++card->mountStep < 7) {
      result = fn_801E30D8(chan);
      if (0 <= result) {
        return;
      }
    } else {
      result = fn_801E2820(card);
    }
    break;
  case 1:
    card->unlockCallback = fn_801E34E8;
    if (!fn_801C5F20(chan, 0, fn_801E08AC)) {
      return;
    }
    card->unlockCallback = 0;

    result = fn_801E30D8(chan);
    if (0 <= result) {
      return;
    }
    break;
  case -5:
  case -3:
    fn_801E37C0(chan, result);
    break;
  }

  callback = card->apiCallback;
  card->apiCallback = 0;
  __CARDPutControlBlock(card, result);
  callback(chan, result);
}





/* CARDUnmount and its DoUnmount inline — MKDD CARDMount.c, CC0-1.0. */
extern BOOL fn_801C56A4(signed long chan);

extern void func_801BE52C(OSAlarm* alarm);

static inline void SDKCardDoUnmount(s32 chan, s32 result)
{
    CARDControl* card;
    BOOL enabled;
    card = &lbl_80335C40[chan];
    enabled = fn_801C0D3C();
    if (card->attached) {
        fn_801C5274(chan, 0);
        fn_801C56A4(chan);
        func_801BE52C(&card->alarm);
        card->attached = 0;
        card->result = result;
        card->mountStep = 0;
    }
    fn_801C0D64(enabled);
};

s32 fn_801E385C(s32 chan)
{
    CARDControl* card;
    s32 result;

    result = fn_801E153C(chan, &card);
    if (result < 0) {
        return result;
    }
    SDKCardDoUnmount(chan, -3);
    return 0;
}

void fn_801E3908(s32 chan, s32 result) {
    /* MKDD FormatCallback, CARDFormat.c (CC0-1.0), snapshot
     * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
    extern s32 fn_801E6A68(s32 chan, u32 addr, s32 length, void* dst, CARDCallback callback);
    CARDControl* card;
    CARDCallback callback;

    card = &lbl_80335C40[chan];
    if (result < 0) {
        goto error;
    }

    ++card->formatStep;
    if (card->formatStep < 5) {
        result = fn_801E1370(chan, (u32)card->sectorSize * card->formatStep, fn_801E3908);
        if (0 <= result) {
            return;
        }
    } else if (card->formatStep < 2 * 5) {
        int step = card->formatStep - 5;
        result = fn_801E6A68(chan, (u32)card->sectorSize * step, 8192,
                            (u8*)card->workArea + (8192 * step), fn_801E3908);
        if (result >= 0) {
            return;
        }
    } else {
        card->currentDir = (CARDDir*)((u8*)card->workArea + (1 + 0) * 8192);
        func_801B89C8(card->currentDir, (u8*)card->workArea + (1 + 1) * 8192, 8192);
        card->currentFat = (u16*)((u8*)card->workArea + (3 + 0) * 8192);
        func_801B89C8(card->currentFat, (u8*)card->workArea + (3 + 1) * 8192, 8192);
    }

error:
    callback = card->apiCallback;
    card->apiCallback = 0;
    __CARDPutControlBlock(card, result);
    callback(chan, result);
}

typedef struct CARDFormatID {
  u8 serial[32];
  u16 deviceID;
  u16 size;
  u16 encode;
  u8 padding[470];
  u16 checkSum;
  u16 checkSumInv;
} CARDFormatID;

typedef struct CARDFormatSram {
  u16 checkSum;
  u16 checkSumInv;
  u32 ead0;
  u32 ead1;
  u32 counterBias;
  s8 displayOffsetH;
  u8 ntd;
  u8 language;
  u8 flags;
} CARDFormatSram;

extern void* fn_801C24C8(void);

extern BOOL fn_801C2888(BOOL commit);

extern void func_801BEEFC(void* address, u32 size);

extern void fn_801E3908(s32 chan, s32 result);

s32 fn_801E3A4C(s32 chan, u16 encode, CARDCallback callback) {
  /* MKDD __CARDFormatRegionAsync, CARDFormat.c (CC0-1.0). */
  CARDControl* card;
  CARDFormatID* id;
  CARDDir* dir;
  u16* fat;
  s16 i;
  s32 result;
  CARDFormatSram* sram;
  MountSramEx* sramEx;
  u16 viDTVStatus;
  OSTime time;
  OSTime rand;

  result = fn_801E153C(chan, &card);
  if (result < 0) {
    return result;
  }

  id = (CARDFormatID*)card->workArea;
  memset_like(id, 0xff, 8192);
  viDTVStatus = __VIRegs[55];

  id->encode = encode;

  sram = fn_801C24C8();
  *(u32*)&id->serial[20] = sram->counterBias;
  *(u32*)&id->serial[24] = sram->language;
  fn_801C2888(0);

  rand = time = fn_801C3FC0();

  sramEx = fn_801C2524();
  for (i = 0; i < 12; i++) {
    rand = (rand * 1103515245 + 12345) >> 16;
    id->serial[i] = (u8)(sramEx->flashID[chan][i] + rand);
    rand = ((rand * 1103515245 + 12345) >> 16) & 0x7FFF;
  }
  fn_801C28AC(0);

  *(u32*)&id->serial[28] = viDTVStatus;
  *(OSTime*)&id->serial[12] = time;

  id->deviceID = 0;
  id->size = card->size;
  __CARDCheckSum(id, sizeof(CARDFormatID) - sizeof(u32), &id->checkSum, &id->checkSumInv);

  for (i = 0; i < 2; i++) {
    CARDDirCheck* check;

    dir = (CARDDir*)((u8*)card->workArea + (1 + i) * 8192);
    memset_like(dir, 0xff, 8192);
    check = ((CARDDirCheck*)&dir[127]);
    check->checkCode = i;
    __CARDCheckSum(dir, 8192 - sizeof(u32), &check->checkSum,
                   &check->checkSumInv);
  }
  for (i = 0; i < 2; i++) {
    fat = (u16*)((u8*)card->workArea + (3 + i) * 8192);
    memset_like(fat, 0x00, 8192);
    fat[2] = (u16)i;
    fat[3] = (u16)(card->cBlock - 5);
    fat[4] = 5 - 1;
    __CARDCheckSum(&fat[2], 8192 - sizeof(u32),
                   &fat[0], &fat[1]);
  }

  card->apiCallback = callback ? callback : fn_801E05DC;
  func_801BEEFC(card->workArea, 40960);

  card->formatStep = 0;
  result = fn_801E1370(chan, (u32)card->sectorSize * card->formatStep, fn_801E3908);
  if (result < 0) {
    __CARDPutControlBlock(card, result);
  }
  return result;
}



/* TWW __CARDAccess, CARDOpen.c; CC0-1.0.
 * Snapshot 7a39a186f800b0d11ec3fb939fbf5d2b99742663652d0ccbfdc697eeaaf194a8. */
extern const DVDDiskID lbl_80335E60;

s32 fn_801E4154(CARDControl* card, CARDDir* ent) {
    if (ent->gameName[0] == 0xFF)
        return -4;
    if (card->diskID == &lbl_80335E60 ||
        (fn_801F678C(ent->gameName, card->diskID->gameName, sizeof(ent->gameName)) == 0 &&
         fn_801F678C(ent->company, card->diskID->company, sizeof(ent->company)) == 0))
        return 0;
    return -10;
}

/* TWW CARDOpen.c, CC0-1.0; snapshot 7a39a186f800b0d11ec3fb939fbf5d2b99742663652d0ccbfdc697eeaaf194a8.
 * Local inline copies retain the donor helper boundaries and existing ABI. */
extern const DVDDiskID lbl_80335E60;

extern inline BOOL SDKCardFileNoCompare(CARDDir* ent, const char* fileName) {
    char* entName = (char*)ent->fileName;
    char c1;
    char c2;
    int n = 32;
    while (--n >= 0) {
        if ((c1 = *entName++) != (c2 = *fileName++))
            return 0;
        else if (c2 == '\0')
            return 1;
    }
    if (*fileName == '\0')
        return 1;
    return 0;
};

extern inline s32 SDKCardFileNoAccess(CARDControl* card, CARDDir* ent) {
    if (ent->gameName[0] == 0xFF)
        return -4;
    if (card->diskID == &lbl_80335E60 ||
        (fn_801F678C(ent->gameName, card->diskID->gameName, sizeof(ent->gameName)) == 0 &&
         fn_801F678C(ent->company, card->diskID->company, sizeof(ent->company)) == 0))
        return 0;
    return -10;
};

s32 fn_801E421C(CARDControl* card, const char* fileName, s32* pfileNo) {
    /* TWW __CARDGetFileNo, CARDOpen.c (CC0-1.0), with local inline helpers. */
    CARDDir* dir;
    CARDDir* ent;
    s32 fileNo;
    s32 result;

    if (!card->attached)
        return -3;
    dir = __CARDGetDirBlock(card);
    for (fileNo = 0; fileNo < 127; fileNo++) {
        ent = &dir[fileNo];
        result = SDKCardFileNoAccess(card, ent);
        if (result < 0)
            continue;
        if (SDKCardFileNoCompare(ent, fileName)) {
            *pfileNo = fileNo;
            return 0;
        }
    }
    return -4;
}

#pragma push /* CARDOpen context */
static inline s32 SDKCardOpenGetFileNo(CARDControl* card, const char* fileName, s32* pfileNo) {
    CARDDir* dir;
    CARDDir* ent;
    s32 fileNo;
    if (!card->attached)
        return -3;
    dir = __CARDGetDirBlock(card);
    for (fileNo = 0; fileNo < 127; fileNo++) {
        ent = &dir[fileNo];
        if (SDKCardFileNoAccess(card, ent) < 0)
            continue;
        if (__CARDCompareFileName(ent, fileName)) {
            *pfileNo = fileNo;
            return 0;
        }
    }
    return -4;
}

s32 CARDOpen(s32 chan, const char* fileName, CARDFileInfo* fileInfo) {
    /* CARDOpen — TWW CARDOpen.c (CC0-1.0), snapshot
     * 7a39a186f800b0d11ec3fb939fbf5d2b99742663652d0ccbfdc697eeaaf194a8. */
    CARDControl* card;
    s32 fileNo;
    s32 result;
    CARDDir* dir;
    CARDDir* ent;

    fileInfo->chan = -1;
    result = fn_801E153C(chan, &card);
    if (result < 0)
        return result;
    result = SDKCardOpenGetFileNo(card, fileName, &fileNo);
    if (result >= 0) {
        dir = __CARDGetDirBlock(card);
        ent = &dir[fileNo];
        if (!(5 <= ent->startBlock && ent->startBlock < card->cBlock))
            result = -6;
        else {
            fileInfo->chan = chan;
            fileInfo->fileNo = fileNo;
            fileInfo->offset = 0;
            fileInfo->iBlock = ent->startBlock;
        }
    }
    return __CARDPutControlBlock(card, result);
}
#pragma pop

s32 fn_801E44E4(CARDControl* card, s32 fileNo) {
    return 0;
}

void fn_801E44EC(s32 chan, s32 result) {
  /* MKDD CreateCallbackFat, libs/dolphin/card/CARDCreate.c; CC0-1.0.
   * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
   * Use the existing signed 64-bit division thunk for tick conversion. */
  extern OSTime fn_801B3170(OSTime dividend, OSTime divisor);
  CARDControl* card;
  CARDDir* dir;
  CARDDir* ent;
  CARDCallback callback;
  u32 ticksPerSecond;

  card = &lbl_80335C40[chan];
  callback = card->apiCallback;
  card->apiCallback = 0;
  if (result < 0) {
    goto error;
  }

  dir = __CARDGetDirBlock(card);
  ent = &dir[card->freeNo];
  func_801B89C8(ent->gameName, card->diskID->gameName, sizeof(ent->gameName));
  func_801B89C8(ent->company, card->diskID->company, sizeof(ent->company));
  ent->permission = 4;
  ent->copyTimes = 0;
  ent->startBlock = card->startBlock;

  ent->bannerFormat = 0;
  ent->iconAddr = 0xffffffff;
  ent->iconFormat = 0;
  ent->iconSpeed = 0;
  ent->commentAddr = 0xffffffff;

  ent->iconSpeed = (ent->iconSpeed & ~3) | 1;

  card->fileInfo->offset = 0;
  card->fileInfo->iBlock = ent->startBlock;

  ticksPerSecond = *(u32*)0x800000f8 / 4;
  ent->time = (u32)fn_801B3170(fn_801C3FC0(), ticksPerSecond);
  result = fn_801E1E64(chan, callback);
  if (result < 0) {
    goto error;
  }
  return;

error:
  __CARDPutControlBlock(card, result);
  if (callback) {
    callback(chan, result);
  }
}

void fn_801E49F4(s32 chan, s32 result) {
    /* MKDD ReadCallback, libs/dolphin/card/CARDRead.c; CC0-1.0.
     * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
    extern s32 fn_801E6928(s32 chan, u32 addr, s32 length, void* dst, CARDCallback callback);
    CARDControl* card;
    CARDCallback callback;
    u16* fat;
    CARDFileInfo* fileInfo;
    s32 length;

    card = &lbl_80335C40[chan];
    if (result < 0) {
        goto error;
    }
    fileInfo = card->fileInfo;
    if (fileInfo->length < 0) {
        result = -14;
        goto error;
    }
    length = (s32)((u32)(fileInfo->offset + card->sectorSize) & ~(card->sectorSize - 1)) - fileInfo->offset;
    fileInfo->length -= length;
    if (fileInfo->length <= 0) {
        goto error;
    }
    fat = __CARDGetFatBlock(card);
    fileInfo->offset += length;
    fileInfo->iBlock = fat[fileInfo->iBlock];
    if (!(5 <= fileInfo->iBlock && fileInfo->iBlock < card->cBlock)) {
        result = -6;
        goto error;
    }
    result = fn_801E6928(chan, card->sectorSize * (u32)fileInfo->iBlock,
                         (fileInfo->length < card->sectorSize) ? fileInfo->length : card->sectorSize,
                         card->buffer, fn_801E49F4);
    if (result < 0) {
        goto error;
    }
    return;
error:
    callback = card->apiCallback;
    card->apiCallback = 0;
    __CARDPutControlBlock(card, result);
    callback(chan, result);
}

s32 fn_801E4B24(CARDFileInfo* fileInfo, void* buf, s32 length, s32 offset, CARDCallback callback) {
    /* CARDReadAsync — TWW src/dolphin/card/CARDRead.c (CC0-1.0),
     * snapshot 7a39a186f800b0d11ec3fb939fbf5d2b99742663652d0ccbfdc697eeaaf194a8. */
    extern s32 __CARDSeek(CARDFileInfo*, s32, s32, CARDControl**);
    extern s32 fn_801E4154(CARDControl*, CARDDir*);
    extern s32 __CARDIsPublic(CARDDir*);
    extern void func_801BEEA0(void*, unsigned long);
    extern void fn_801E49F4(s32, s32);
    extern s32 fn_801E6928(s32, u32, s32, void*, CARDCallback);
    CARDControl* card;
    s32 result;
    CARDDir* dir;
    CARDDir* ent;

    if (((u32)offset & 511) != 0 || ((u32)length & 511) != 0)
        return -128;
    result = __CARDSeek(fileInfo, length, offset, &card);
    if (result < 0)
        return result;
    dir = __CARDGetDirBlock(card);
    ent = &dir[fileInfo->fileNo];
    result = fn_801E4154(card, ent);
    if (result == -10) {
        result = __CARDIsPublic(ent);
    }
    if (result < 0)
        return __CARDPutControlBlock(card, result);
    func_801BEEA0(buf, (u32)length);
    card->apiCallback = callback ? callback : fn_801E05DC;
    offset = (s32)((u32)fileInfo->offset & (card->sectorSize - 1));
    length = (length < card->sectorSize - offset) ? length : card->sectorSize - offset;
    result = fn_801E6928(fileInfo->chan, card->sectorSize * (u32)fileInfo->iBlock + offset, length, buf, fn_801E49F4);
    if (result < 0)
        __CARDPutControlBlock(card, result);
    return result;
}



/* MKDD EraseCallback, libs/dolphin/card/CARDWrite.c; CC0-1.0. */
extern void fn_801E4C6C(s32 chan, s32 result);
extern s32 fn_801E6A68(s32 chan, u32 addr, s32 length, void *dst, CARDCallback callback);

void fn_801E4DDC(s32 chan, s32 result)
{
    CARDControl *card;
    CARDCallback callback;
    CARDFileInfo *fileInfo;

    card = &lbl_80335C40[chan];
    if (result < 0) {
        goto error;
    }

    fileInfo = card->fileInfo;
    result = fn_801E6A68(chan, card->sectorSize * (u32)fileInfo->iBlock,
                         card->sectorSize, card->buffer, fn_801E4C6C);
    if (result < 0) {
        goto error;
    }
    return;

error:
    callback = card->apiCallback;
    card->apiCallback = 0;
    __CARDPutControlBlock(card, result);
    callback(chan, result);
}

s32 fn_801E4E8C(CARDFileInfo *fileInfo, const void *buf, s32 length, s32 offset,
                   CARDCallback callback)
{
    /* MKDD CARDWriteAsync, libs/dolphin/card/CARDWrite.c; CC0-1.0.
     * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
    extern s32 __CARDSeek(CARDFileInfo*, s32, s32, CARDControl**);
    extern s32 fn_801E4154(CARDControl*, CARDDir*);
    extern void func_801BEEFC(void*, u32);
    extern s32 fn_801E1370(s32, u32, CARDCallback);
    extern void fn_801E4DDC(s32, s32);
    CARDControl *card;
    s32 result;
    CARDDir *dir;
    CARDDir *ent;

    result = __CARDSeek(fileInfo, length, offset, &card);
    if (result < 0)
    {
        return result;
    }

    if ((offset & (card->sectorSize - 1)) != 0 || (length & (card->sectorSize - 1)) != 0)
    {
        return __CARDPutControlBlock(card, -128);
    }

    dir = __CARDGetDirBlock(card);
    ent = &dir[fileInfo->fileNo];
    result = fn_801E4154(card, ent);
    if (result < 0)
    {
        return __CARDPutControlBlock(card, result);
    }

    func_801BEEFC((void *)buf, (u32)length);
    card->apiCallback = callback ? callback : fn_801E05DC;
    card->buffer = (void *)buf;
    result =
        fn_801E1370(fileInfo->chan, card->sectorSize * (u32)fileInfo->iBlock, fn_801E4DDC);
    if (result < 0)
    {
        __CARDPutControlBlock(card, result);
    }
    return result;
}

/* MKDD DeleteCallback, libs/dolphin/card/CARDDelete.c; CC0-1.0. */
extern s32 fn_801E1B7C(s32 chan, u16 nBlock, CARDCallback callback);

void fn_801E4FA0(s32 chan, s32 result)
{
    CARDControl* card;
    CARDCallback callback;

    card = &lbl_80335C40[chan];
    callback = card->apiCallback;
    card->apiCallback = 0;

    if (result < 0) {
        goto error;
    }

    result = fn_801E1B7C(chan, card->startBlock, callback);
    if (result < 0) {
        goto error;
    }
    return;

error:
    __CARDPutControlBlock(card, result);
    if (callback) {
        callback(chan, result);
    }
}

extern s32 fn_801E421C(CARDControl* card, const char* fileName, s32* fileNo);
extern BOOL fn_801E44E4(CARDControl* card, s32 fileNo);
extern s32 fn_801E1E64(s32 chan, CARDCallback callback);
extern void fn_801E4FA0(s32 chan, s32 result);

s32 fn_801E5044(s32 chan, const char* fileName, CARDCallback callback) {
  /* MKDD CARDDeleteAsync, libs/dolphin/card/CARDDelete.c; CC0-1.0.
   * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
  CARDControl* card;
  s32 fileNo;
  s32 result;
  CARDDir* dir;
  CARDDir* ent;

  result = fn_801E153C(chan, &card);
  if (result < 0) {
    return result;
  }
  result = fn_801E421C(card, fileName, &fileNo);
  if (result < 0) {
    return __CARDPutControlBlock(card, result);
  }
  if (fn_801E44E4(card, fileNo)) {
    return __CARDPutControlBlock(card, -1);
  }

  dir = __CARDGetDirBlock(card);
  ent = &dir[fileNo];
  card->startBlock = ent->startBlock;
  memset_like(ent, 0xff, sizeof(CARDDir));

  card->apiCallback = callback ? callback : fn_801E05DC;
  result = fn_801E1E64(chan, fn_801E4FA0);
  if (result < 0) {
    __CARDPutControlBlock(card, result);
  }
  return result;
}

s32 fn_801E534C(s32 chan, s32 fileNo, CARDStat* stat) {
    /* CARDGetStatus — zeldaret/tww src/dolphin/card/CARDStat.c, CC0-1.0.
     * Snapshot 7a39a186f800b0d11ec3fb939fbf5d2b99742663652d0ccbfdc697eeaaf194a8.
     * Existing SDKCARD layouts are used only at UpdateIconOffsets's interface.
     */
    extern s32 fn_801E4154(CARDControl*, CARDDir*);
    extern s32 __CARDIsPublic(CARDDir*);
    extern void UpdateIconOffsets(SDKCARDDir*, SDKCARDStat*);
    CARDControl* card;
    CARDDir* dir;
    CARDDir* ent;
    s32 result;

    if (fileNo < 0 || 127 <= fileNo)
        return -128;

    result = fn_801E153C(chan, &card);
    if (result < 0)
        return result;

    dir = __CARDGetDirBlock(card);
    ent = &dir[fileNo];
    result = fn_801E4154(card, ent);
    if (result == -10) {
        result = __CARDIsPublic(ent);
    }

    if (result >= 0) {
        func_801B89C8(stat->gameName, ent->gameName, sizeof(stat->gameName));
        func_801B89C8(stat->company, ent->company, sizeof(stat->company));
        stat->length = (u32)ent->length * card->sectorSize;
        func_801B89C8(stat->fileName, ent->fileName, 32);
        stat->time = ent->time;
        stat->bannerFormat = ent->bannerFormat;
        stat->iconAddr = ent->iconAddr;
        stat->iconFormat = ent->iconFormat;
        stat->iconSpeed = ent->iconSpeed;
        stat->commentAddr = ent->commentAddr;
        UpdateIconOffsets((SDKCARDDir*)ent, (SDKCARDStat*)stat);
    }

    return __CARDPutControlBlock(card, result);
}



/* ReadArrayUnlock — MKDD CARDUnlock.c, CC0-1.0.
 * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
s32 fn_801E5758(s32 chan, u32 data, void* rbuf, s32 rlen, s32 mode)
{
    CARDControl* card;
    BOOL err;
    u8 cmd[5];
    extern BOOL fn_801C5760(signed long chan, unsigned long dev, unsigned long freq);
    extern BOOL fn_801C4E54(signed long chan, void* buf, signed long len, unsigned long type);
    extern BOOL fn_801C588C(s32 chan);

    card = &lbl_80335C40[chan];
    if (!fn_801C5760(chan, 0, 4)) {
        return -3;
    }

    data &= 0xfffff000;
    memset_like(cmd, 0, 5);
    cmd[0] = 0x52;
    if (mode == 0) {
        cmd[1] = (u8)((data >> 29) & 0x03);
        cmd[2] = (u8)((data >> 21) & 0xff);
        cmd[3] = (u8)((data >> 19) & 0x03);
        cmd[4] = (u8)((data >> 12) & 0x7f);
    } else {
        cmd[1] = (u8)((data & 0xff000000) >> 24);
        cmd[2] = (u8)((data & 0x00ff0000) >> 16);
    }

    err = 0;
    err |= !fn_801C4E54(chan, cmd, 5, 1);
    err |= !fn_801C4E54(chan, (u8*)card->workArea + 512, card->latency, 1);
    err |= !fn_801C4E54(chan, rbuf, rlen, 0);
    err |= !fn_801C588C(chan);
    return err ? -3 : 0;
}

extern volatile u32 lbl_80337EF8;

extern SDKu32 fn_801C3FD8(void);

extern inline void SDKCardUnlockSeed(u32 seed)
{
    lbl_80337EF8 = seed;
};

extern inline int SDKCardUnlockRandom(void)
{
    int result;
    lbl_80337EF8 = lbl_80337EF8 * 1103515245u + 12345u;
    result = (lbl_80337EF8 >> 16) & 0x7fff;
    return result;
};

s32 fn_801E589C(void)
{
    s32 latency;
    u32 shift = 1;
    u32 retries = 0;

    SDKCardUnlockSeed(fn_801C3FD8());
    latency = (SDKCardUnlockRandom() & 31) + 1;
    while (latency < 4 && retries < 10) {
        u32 seed = fn_801C3FD8() << shift;
        if (++shift > 16) {
            shift = 1;
        }
        SDKCardUnlockSeed(seed);
        ++retries;
        latency = (SDKCardUnlockRandom() & 31) + 1;
    }
    if (latency < 4) {
        latency = 4;
    }
    return latency;
}

extern u8 lbl_80255C80[];

extern void fn_801E64B8(void*);

extern void fn_801E6528(void*);

extern s32 fn_801E589C(void);

extern s32 fn_801E5758(s32 chan, u32 data, void* rbuf, s32 rlen, s32 mode);

extern DSPTaskInfo* fn_801DFBD0(DSPTaskInfo*);

extern void func_801BEECC(void*, u32);

extern u32 bitrev(u32);

extern inline u32 Unlock5960InitVal(void) {
  u32 tmp;
  u32 tick;

  tick = fn_801C3FD8();
  SDKCardUnlockSeed(tick);
  tmp = 0x7fec8000;
  tmp |= SDKCardUnlockRandom();
  tmp &= 0xfffff000;
  return tmp;
};

extern inline u32 Unlock5960First(u32 data, u32 rshift) {
  u32 wk;
  u32 w;
  u32 i;

  w = data;
  for (i = 0; i < rshift; i++) {
    wk = ~(w ^ (w >> 7) ^ (w >> 15) ^ (w >> 23));
    w = (w >> 1) | ((wk << 30) & 0x40000000);
  }
  return w;
};

extern inline u32 Unlock5960Exnor(u32 data, u32 lshift) {
  u32 wk;
  u32 w;
  u32 i;

  w = data;
  for (i = 0; i < lshift; i++) {
    // 1bit Left Shift
    wk = ~(w ^ (w << 7) ^ (w << 15) ^ (w << 23));
    w = (w << 1) | ((wk >> 30) & 0x00000002);
    // printf("i=%d, w=%8x\n", i, w);
  }
  return w;
};

s32 fn_801E5960(s32 chan, u8 flashID[12]) {
  /* MKDD CARDUnlock.c, CC0-1.0; preserved snapshot 2f58d65b. */
  typedef struct Unlock5960Parameters {
    u8* inputAddr;
    u32 inputLength;
    u32 aramAddr;
    u8* outputAddr;
  } DecodeParameters;
  u32 init_val;
  u32 data;

  s32 dummy;
  s32 rlen;
  u32 rshift;

  u8 fsts;
  u32 wk, wk1;
  u32 Ans1 = 0;
  u32 Ans2 = 0;
  u32* dp;
  u8 rbuf[64];
  u32 para1A = 0;
  u32 para1B = 0;
  u32 para2A = 0;
  u32 para2B = 0;

  CARDControl* card;
  DSPTaskInfo* task;
  DecodeParameters* param;
  u8* input;
  u8* output;

  card = &lbl_80335C40[chan];
  task = &card->task;
  param = (DecodeParameters*)card->workArea;
  input = (u8*)((u8*)param + sizeof(DecodeParameters));
  input = (u8*)(((u32)input + 31) & ~31u);
  output = input + 32;

  fsts = 0;
  init_val = Unlock5960InitVal();

  dummy = fn_801E589C();
  rlen = dummy;
  if (fn_801E5758(chan, init_val, rbuf, rlen, 0) < 0) {
    return (-3);
  }

  rshift = (u32)(dummy * 8 + 1);
  wk = Unlock5960First(init_val, rshift);
  wk1 = ~(wk ^ (wk >> 7) ^ (wk >> 15) ^ (wk >> 23));
  card->scramble = (wk | ((wk1 << 31) & 0x80000000));
  card->scramble = bitrev(card->scramble);
  dummy = fn_801E589C();
  rlen = 20 + dummy;
  data = 0;
  if (fn_801E5758(chan, data, rbuf, rlen, 1) < 0) {
    return (-3);
  }
  dp = (u32*)rbuf;
  para1A = *dp++;
  para1B = *dp++;
  Ans1 = *dp++;
  para2A = *dp++;
  para2B = *dp++;
  para1A = (para1A ^ card->scramble);
  rshift = 32;
  wk = Unlock5960Exnor(card->scramble, rshift);
  wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
  card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
  para1B = (para1B ^ card->scramble);
  rshift = 32;
  wk = Unlock5960Exnor(card->scramble, rshift);
  wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
  card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
  Ans1 ^= card->scramble;
  rshift = 32;
  wk = Unlock5960Exnor(card->scramble, rshift);
  wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
  card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
  para2A = (para2A ^ card->scramble);
  rshift = 32;
  wk = Unlock5960Exnor(card->scramble, rshift);
  wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
  card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
  para2B = (para2B ^ card->scramble);
  rshift = (u32)(dummy * 8);
  wk = Unlock5960Exnor(card->scramble, rshift);
  wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
  card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
  rshift = 32 + 1;
  wk = Unlock5960Exnor(card->scramble, rshift);
  wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
  card->scramble = (wk | ((wk1 >> 31) & 0x00000001));

  *(u32*)&input[0] = para2A;
  *(u32*)&input[4] = para2B;

  param->inputAddr = input;
  param->inputLength = 8;
  param->outputAddr = output;
  param->aramAddr = 0;

  func_801BEECC(input, 8);
  func_801BEEA0(output, 4);
  func_801BEECC(param, sizeof(DecodeParameters));

  task->priority = 255;
  task->iram_mmem_addr = (u16*)((u32)lbl_80255C80 + 0x80000000u);
  task->iram_length = 0x160;
  task->iram_addr = 0;
  task->dsp_init_vector = 0x10;
  task->init_cb = fn_801E64B8;
  task->res_cb = 0;
  task->done_cb = fn_801E6528;
  task->req_cb = 0;
  fn_801DFBD0(task);

  dp = (u32*)flashID;
  *dp++ = para1A;
  *dp++ = para1B;
  *dp = Ans1;

  return 0;
}

/* InitCallback — MKDD libs/dolphin/card/CARDUnlock.c (CC0-1.0). */
void fn_801E64B8(void* _task)
{
    s32 chan;
    CARDControl* card;
    DSPTaskInfo* task;
    void* param;

    task = _task;
    for (chan = 0; chan < 2; ++chan) {
        card = &lbl_80335C40[chan];
        if (&card->task == task) {
            break;
        }
    }
    param = card->workArea;

    DSPSendMailToDSP(0xff000000);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP((u32)param);
    while (DSPCheckMailToDSP())
        ;
}

typedef struct DecodeParameters {
    u8* inputAddr;
    u32 inputLength;
    u32 aramAddr;
    u8* outputAddr;
} DecodeParameters;

extern s32 fn_801E589C(void);

extern s32 fn_801E5758(s32 chan, u32 data, void* rbuf, s32 rlen, s32 mode);

extern BOOL fn_801C6014(s32 chan);

extern void fn_801E34E8(s32 chan, s32 result);

extern s32 fn_801E09F0(s32 chan, u8* status);

extern BOOL fn_801C5464(s32 chan);

extern inline u32 SDKCardUnlockExnor(u32 data, u32 lshift) {
    u32 wk;
    u32 w;
    u32 i;
    w = data;
    for (i = 0; i < lshift; i++) {
        wk = ~(w ^ (w << 7) ^ (w << 15) ^ (w << 23));
        w = (w << 1) | ((wk >> 30) & 0x00000002);
    }
    return w;
};

/* DoneCallback — MKDD CARDUnlock.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
void fn_801E6528(void* _task) {
  u8 rbuf[64];
  u32 data;
  s32 dummy;
  s32 rlen;
  u32 rshift;

  u8 unk;
  u32 wk, wk1;
  u32 Ans2;

  s32 chan;
  CARDControl* card;
  s32 result;
  DSPTaskInfo* task;
  DecodeParameters* param;

  u8* input;
  u8* output;
  task = _task;
  for (chan = 0; chan < 2; ++chan) {
    card = &lbl_80335C40[chan];
    if ((DSPTaskInfo*)&card->task == task) {
      break;
    }
  }

  param = (DecodeParameters*)card->workArea;
  input = (u8*)((u8*)param + sizeof(DecodeParameters));
  input = (u8*)(((u32)(input) + 31) & ~31u);
  output = input + 32;

  Ans2 = *(u32*)output;
  dummy = fn_801E589C();
  rlen = dummy;
  data = ((Ans2 ^ card->scramble) & 0xffff0000);
  if (fn_801E5758(chan, data, rbuf, rlen, 1) < 0) {
    fn_801C6014(chan);
    fn_801E34E8(chan, (-3));
    return;
  }

  rshift = (u32)((dummy + 4 + card->latency) * 8 + 1);
  wk = SDKCardUnlockExnor(card->scramble, rshift);
  wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
  card->scramble = (wk | ((wk1 >> 31) & 0x00000001));

  dummy = fn_801E589C();
  rlen = dummy;
  data = (((Ans2 << 16) ^ card->scramble) & 0xffff0000);
  if (fn_801E5758(chan, data, rbuf, rlen, 1) < 0) {
    fn_801C6014(chan);
    fn_801E34E8(chan, (-3));
    return;
  }
  result = fn_801E09F0(chan, &unk);
  if (!fn_801C5464(chan)) {
    fn_801C6014(chan);
    fn_801E34E8(chan, (-3));
    return;
  }
  if (result == 0 && !(unk & 0x40)) {
    fn_801C6014(chan);
    result = (-5);
  }
  fn_801E34E8(chan, result);
}

extern s32 fn_801E1120(s32 chan, CARDCallback callback);

/* MKDD BlockReadCallback, libs/dolphin/card/CARDRdwr.c; CC0-1.0. */
void fn_801E684C(s32 chan, s32 result)
{
    CARDControl* card;
    CARDCallback callback;

    card = &lbl_80335C40[chan];
    if (result < 0) {
        goto error;
    }
    card->xferred += 512;
    card->addr += 512;
    card->buffer = (u8*)card->buffer + 512;
    if (--card->repeat <= 0) {
        goto error;
    }
    result = fn_801E1120(chan, fn_801E684C);
    if (result < 0) {
        goto error;
    }
    return;

error:
    if (card->apiCallback == 0) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->xferCallback;
    if (callback) {
        card->xferCallback = 0;
        callback(chan, result);
    }
}

extern void fn_801E684C(s32 chan, s32 result);

extern s32 fn_801E1120(s32 chan, CARDCallback callback);

s32 fn_801E6928(s32 chan, u32 addr, s32 length, void *dst, CARDCallback callback)
{
    /* MKDD __CARDRead, libs/dolphin/card/CARDRdwr.c (CC0-1.0). */
    CARDControl *card;
    card = &lbl_80335C40[chan];
    if (!card->attached) {
        return -3;
    }
    card->xferCallback = callback;
    card->repeat = (int)(length / 512u);
    card->addr = addr;
    card->buffer = dst;
    return fn_801E1120(chan, fn_801E684C);
}

extern s32 fn_801E1254(s32 chan, CARDCallback callback);

/* MKDD BlockWriteCallback; CARDRdwr.c; CC0-1.0. */
void fn_801E698C(s32 chan, s32 result) {
  CARDControl* card;
  CARDCallback callback;

  card = &lbl_80335C40[chan];
  if (result < 0) {
    goto error;
  }

  card->xferred += 128;

  card->addr += 128;
  (u8*)card->buffer += 128;
  if (--card->repeat <= 0) {
    goto error;
  }

  result = fn_801E1254(chan, fn_801E698C);
  if (result < 0) {
    goto error;
  }
  return;

error:
  if (card->apiCallback == 0) {
    __CARDPutControlBlock(card, result);
  }
  callback = card->xferCallback;
  if (callback) {
    card->xferCallback = 0;
    callback(chan, result);
  }
}

extern void fn_801E698C(s32 chan, s32 result);
extern s32 fn_801E1254(s32 chan, CARDCallback callback);

/* MKDD __CARDWrite; CARDRdwr.c; CC0-1.0. */
s32 fn_801E6A68(s32 chan, u32 addr, s32 length, void* dst, CARDCallback callback)
{
    CARDControl* card;
    card = &lbl_80335C40[chan];
    if (!card->attached) {
        return -3;
    }

    card->xferCallback = callback;
    card->repeat = (int)((u32)length / 128u);
    card->addr = addr;
    card->buffer = dst;

    return fn_801E1254(chan, fn_801E698C);
}

typedef enum _GXTexFmt {
    // Intensities (I) and RGB/RGBA.
    GX_TF_I4 = 0x0,      // 4-bit I
    GX_TF_I8 = 0x1,      // 8-bit I
    GX_TF_IA4 = 0x2,     // 8-bit I + alpha (4+4).
    GX_TF_IA8 = 0x3,     // 16-bit I + alpha (8+8).
    GX_TF_RGB565 = 0x4,  // 16-bit RGB.
    GX_TF_RGB5A3 = 0x5,  // MSB=1, RGB555 (opaque). MSB=0, RGBA4443 (transparent).
    GX_TF_RGBA8 = 0x6,   // 32-bit RGB.
    GX_TF_CI14 = 0x9,
    GX_TF_CMPR = 0xE,  // Compressed 4-bit texel.

    // Z-texture format.
    GX_TF_Z8 = 0x11,     // Unsigned 8-bit Z. For texture copies, specify the upper 8 bits of Z.
    GX_TF_Z16 = 0x13,    // Unsigned 16-bit Z. For texture copies, specify the upper 16 bits of Z.
    GX_TF_Z24X8 = 0x16,  // Unsigned 24-bit (32-bit texture) Z. For texture copies, copy the 24-bit
                         // Z and 0xff.

    // Copy-texture format.
    GX_CTF_R4 = 0x20,   // 4-bit red. For copying 4 bits from red.
    GX_CTF_RA4 = 0x22,  // 4-bit red + 4-bit alpha. For copying 4 bits from red, 4 bits from alpha.
    GX_CTF_RA8 = 0x23,  // 8-bit red + 8-bit alpha. For copying 8 bits from red, 8 bits from alpha.
    GX_CTF_YUVA8 = 0x26,  // 8-bit YUV + alpha. For copying 8 bits from YUV, 8 bits from alpha.
    GX_CTF_A8 = 0x26,     // 8-bit alpha. For copying 8 bits from alpha.
    GX_CTF_R8 = 0x27,     // 8-bit red. For copying 8 bits from red.
    GX_CTF_G8 = 0x28,     // 8-bit green. For copying 8 bits from green.
    GX_CTF_B8 = 0x29,     // 8-bit blue. For copying 8 bits from blue.
    GX_CTF_RG8 = 0x2A,    // 8-bit red +8-bit green. For copying 8 bits from red, 8 bits from green.
    GX_CTF_GB8 = 0x2B,  // 8-bit green +8-bit blue. For copying 8 bits from green, 8 bits from blue.

    // Copy-Z-texture format.
    GX_CTF_Z4 = 0x30,    // 4-bit Z. For copying the 4 upper bits from Z.
    GX_CTF_Z8M = 0x39,   // 8-bit Z (median byte). For copying the middle 8 bits of Z.
    GX_CTF_Z8L = 0x3A,   // 8-bit Z (lower byte). For copying the lower 8 bits of Z.
    GX_CTF_Z16L = 0x3C,  // 16-bit Z (lower portion). For copying the lower 16 bits of Z.
} GXTexFmt;

typedef struct _GXTexRegion {
    unsigned long unk0;
    unsigned long unk4;
    unsigned long unk8;
    u8 unkC;
    u8 unkD;
} GXTexRegion;

typedef struct _GXTexObj GXTexObj;

extern GXTexFmt GXGetTexObjFmt(const GXTexObj* obj);

extern u8* const gx;

typedef struct GXDefaultRegionState {
    u8 padding[0x208];
    GXTexRegion regions[8];
    GXTexRegion ciRegions[4];
    unsigned long nextRegion;
    unsigned long nextCIRegion;
} GXDefaultRegionState;

GXTexRegion* fn_801E6ACC(const GXTexObj* obj, int mapID)
{
#pragma push
#pragma peephole off

    GXTexFmt format;
    format = GXGetTexObjFmt(obj);
    if (format != 8 && format != 9 && format != 10) {
        return &((GXDefaultRegionState*)gx)->regions[((GXDefaultRegionState*)gx)->nextRegion++ % 8];
    } else {
        return &((GXDefaultRegionState*)gx)->ciRegions[((GXDefaultRegionState*)gx)->nextCIRegion++ % 4];
    }
}
#pragma pop

extern u8* const gx;

typedef struct _GXTlutRegion GXTlutRegion;

GXTlutRegion* fn_801E6B48(u32 index)
{
#pragma push
#pragma peephole off

    if (index >= 20) return 0;
    return (GXTlutRegion*)(gx + 0x2d0 + index * 16);
}
#pragma pop

typedef void (*GXBreakPtCallback)(void);

typedef void (*GXDrawSyncCallback)(u16 token);

typedef void (*GXDrawDoneCallback)(void);

extern GXBreakPtCallback fn_801E82F4(GXBreakPtCallback cb);

extern GXDrawSyncCallback fn_801EA4A0(GXDrawSyncCallback cb);

extern GXDrawDoneCallback fn_801EA56C(GXDrawDoneCallback cb);

extern void fn_801E9FE0(void);

extern volatile u16 *__memReg;

extern volatile u16 *__cpReg;

extern u8 * const gx;

extern u32 lbl_80338698;

extern OSTime lbl_803386A0;

extern u32 lbl_803386A8;

extern inline u32 ReadCounter(u32 high, u32 low) { volatile u16 *highReg = &__memReg[high]; volatile u16 *lowReg = &__memReg[low]; u32 h0, h1, l; h0 = *highReg; do { h1 = h0; h0 = *highReg; l = *lowReg; } while (h0 != h1); return (h0 << 16) | l; }

BOOL fn_801E6B6C(BOOL final)
{
#pragma push
#pragma peephole off

    u32 count;
    OSTime time;
    if (!final) {
        if (!lbl_803386A8) {
            lbl_80338698 = ReadCounter(39, 40);
            lbl_803386A0 = fn_801C3FC0();
            lbl_803386A8 = 1;
            return 0;
        }
        time = fn_801C3FC0();
        count = ReadCounter(39, 40);
        if (time - lbl_803386A0 < 10) return 0;
        if (count != lbl_80338698) {
            lbl_803386A0 = time;
            lbl_80338698 = count;
            return 0;
        }
    } else {
        fn_801E82F4(0);
        fn_801EA4A0(0);
        fn_801EA56C(0);
        *(volatile u32*)0xCC008000 = 0;
        *(volatile u32*)0xCC008000 = 0;
        *(volatile u32*)0xCC008000 = 0;
        *(volatile u32*)0xCC008000 = 0;
        *(volatile u32*)0xCC008000 = 0;
        *(volatile u32*)0xCC008000 = 0;
        *(volatile u32*)0xCC008000 = 0;
        *(volatile u32*)0xCC008000 = 0;
        func_801BD650();
        __cpReg[1] = 0;
        __cpReg[2] = 3;
        gx[0x4F2] = 1;
        fn_801E9FE0();
    }
    return 1;
}
#pragma pop

struct VIRegisterState;
extern struct VIRegisterState lbl_80318D18;
extern volatile unsigned long long lbl_80338458;

/* setVerticalRegs — MKDD libs/dolphin/vi/vi.c, CC0-1.0. */
void fn_801CE334(u16 dispPosY, u16 dispSizeY, u8 equ, u16 acv, u16 prbOdd, u16 prbEven, u16 psbOdd, u16 psbEven, BOOL black)
{
    volatile u16* regs = (volatile u16*)&lbl_80318D18;
    u16 actualPrbOdd, actualPrbEven, actualPsbOdd, actualPsbEven, actualAcv, c, d;

    if (regs[54] & 1) {
        c = 1;
        d = 2;
    } else {
        c = 2;
        d = 1;
    }

    if (dispPosY % 2 == 0) {
        actualPrbOdd  = (u16)(prbOdd + d * dispPosY);
        actualPsbOdd  = (u16)(psbOdd + d * ((c * acv - dispSizeY) - dispPosY));
        actualPrbEven = (u16)(prbEven + d * dispPosY);
        actualPsbEven = (u16)(psbEven + d * ((c * acv - dispSizeY) - dispPosY));
    } else {
        actualPrbOdd  = (u16)(prbEven + d * dispPosY);
        actualPsbOdd  = (u16)(psbEven + d * ((c * acv - dispSizeY) - dispPosY));
        actualPrbEven = (u16)(prbOdd + d * dispPosY);
        actualPsbEven = (u16)(psbOdd + d * ((c * acv - dispSizeY) - dispPosY));
    }

    actualAcv = (u16)(dispSizeY / c);

    if (black) {
        actualPrbOdd += 2 * actualAcv - 2;
        actualPsbOdd += 2;
        actualPrbEven += 2 * actualAcv - 2;
        actualPsbEven += 2;
        actualAcv = 0;
    }

    regs[0] = (u16)(equ | actualAcv << 4);
    lbl_80338458 |= (1ULL << (63 - 0));

    regs[7] = (u16)actualPrbOdd << 0;
    lbl_80338458 |= (1ULL << (63 - 7));

    regs[6] = (u16)actualPsbOdd << 0;
    lbl_80338458 |= (1ULL << (63 - 6));

    regs[9] = (u16)actualPrbEven << 0;
    lbl_80338458 |= (1ULL << (63 - 9));

    regs[8] = (u16)actualPsbEven << 0;
    lbl_80338458 |= (1ULL << (63 - 8));
}



extern u32 lbl_80337E98;


void fn_801CF3AC(s32 chan)
{
    PADStatus* origin = &lbl_80318E70.origin[chan];
    u32 mode = lbl_80337E9C & 0x700;
    u32 chanBit = 0x80000000u >> chan;

    switch (mode) {
    case 0x000:
    case 0x500:
    case 0x600:
    case 0x700:
        origin->triggerLeft &= ~0x0f;
        origin->triggerRight &= ~0x0f;
        origin->analogA &= ~0x0f;
        origin->analogB &= ~0x0f;
        break;
    case 0x100:
        origin->substickX &= ~0x0f;
        origin->substickY &= ~0x0f;
        origin->analogA &= ~0x0f;
        origin->analogB &= ~0x0f;
        break;
    case 0x200:
        origin->substickX &= ~0x0f;
        origin->substickY &= ~0x0f;
        origin->triggerLeft &= ~0x0f;
        origin->triggerRight &= ~0x0f;
        break;
    case 0x300:
    case 0x400:
        break;
    }
    origin->stickX -= 128;
    origin->stickY -= 128;
    origin->substickX -= 128;
    origin->substickY -= 128;
    if ((lbl_80337E98 & chanBit) && origin->stickX > 64 &&
        (fn_801C7EA4(chan) & 0xffff0000u) == 0x09000000u) {
        origin->stickX = 0;
    }
}





extern PADSamplingCallback fn_801D0DCC(PADSamplingCallback callback);

extern BOOL lbl_803384AC;

extern BOOL fn_801C6AB4(void);

extern inline BOOL fn_801D0BD8_Recalibrate(u32 mask)
{
    u32 bits;
    BOOL enabled;
    enabled = fn_801C0D3C();
    mask |= lbl_803384A0;
    lbl_803384A0 = 0;
    mask &= ~(lbl_80338498 | lbl_8033849C);
    lbl_80338490 |= mask;
    bits = lbl_80338490 & lbl_8033848C;
    lbl_8033848C &= ~mask;
    if (!(PADFlagByte & 0x40)) {
        lbl_80338494 |= mask;
    }
    fn_801C7810(bits);
    if (lbl_80337E94 == 32) {
        fn_801CF550_Reset();
    }
    fn_801C0D64(enabled);
    return 1;
};

extern inline BOOL fn_801D0BD8_Sync(void)
{
    return (lbl_80338490 == 0 && lbl_80337E94 == 32 && !fn_801C6AB4());
};

/* PAD OnReset, adapted from zeldaret/tww Pad.c (CC0-1.0),
 * revision 8b93b372dc8e841f12ddfb7e0215626f62b05417. */
BOOL fn_801D0BD8(BOOL final)
{
    BOOL sync;

    if (lbl_803384A8)
        fn_801D0DCC(0);

    if (!final) {
        sync = fn_801D0BD8_Sync();
        if (!lbl_803384AC && sync) {
            lbl_803384AC = fn_801D0BD8_Recalibrate(0xf0000000);
            return 0;
        }
        return sync;
    } else {
        lbl_803384AC = 0;
    }
    return 1;
}

/* AIInit — doldecomp/mkdd libs/dolphin/ai/ai.c (CC0-1.0),
 * revision 1d2918ca577817ba431baddb78dda24831e0e0bb.
 * Keep the SDK volume helpers inline to preserve constant-call codegen. */
typedef void (*AIInitInterruptHandler)(s16 interrupt, OSContext* context);

extern u32 SDKAIInitBusClock : 0x800000F8;

extern volatile BOOL lbl_803384C8;

extern const char* lbl_80337EB0;











extern void (*lbl_803384B8)(u32 samples);





extern void fn_801D115C(u32 rate);

extern void fn_801D1068(u32 rate);

extern void fn_801D1480(s16 interrupt, OSContext* context);

extern void fn_801D1404(s16 interrupt, OSContext* context);

extern AIInitInterruptHandler fn_801C0D88(s16 interrupt, AIInitInterruptHandler handler);



extern inline void SDKAIInitVolRight(u8 volume) {
    __AIRegs[1] = (__AIRegs[1] & ~0xFF00) | ((volume & 0xFF) << 8);
};

extern inline void SDKAIInitVolLeft(u8 volume) {
    __AIRegs[1] = (__AIRegs[1] & ~0xFF) | (volume & 0xFF);
};

void fn_801D1298(u8* stack)
{
    if (lbl_803384C8 == 1)
    {
        return;
    }
    func_801BE1EC(lbl_80337EB0);
    lbl_803384D0 = ((31524 * ((SDKAIInitBusClock / 4) / 125000)) / 8000);
    lbl_803384D8 = ((42024 * ((SDKAIInitBusClock / 4) / 125000)) / 8000);
    lbl_803384E0 = ((42000 * ((SDKAIInitBusClock / 4) / 125000)) / 8000);
    lbl_803384E8 = ((63000 * ((SDKAIInitBusClock / 4) / 125000)) / 8000);
    lbl_803384F0 = ((3000 * ((SDKAIInitBusClock / 4) / 125000)) / 8000);
    SDKAIInitVolRight(0);
    SDKAIInitVolLeft(0);
    __AIRegs[3] = 0;
    __AIRegs[0] = (__AIRegs[0] & ~0x20) | 0x20;
    fn_801D115C(1);
    fn_801D1068(0);
    lbl_803384B8 = 0;
    lbl_803384BC = 0;
    lbl_803384C0 = stack;
    fn_801C0D88(5, fn_801D1480);
    fn_801C118C(0x04000000);
    fn_801C0D88(8, fn_801D1404);
    fn_801C118C(0x00800000);
    lbl_803384C8 = 1;
}



extern void fn_801D32D4(u32 request);

void fn_801D3414(ARQRequest *request, u32 owner, u32 type, u32 priority,
                 u32 source, u32 dest, u32 length, void (*callback)(u32))
{
    BOOL enabled;

    request->next = 0;
    request->owner = owner;
    request->type = type;
    request->source = source;
    request->dest = dest;
    request->length = length;
    if (callback)
        request->callback = callback;
    else
        request->callback = fn_801D32D4;

    enabled = fn_801C0D3C();
    switch (priority) {
    case 0:
        if (lbl_80338530)
            ((ARQRequest *)lbl_80338534)->next = request;
        else
            lbl_80338530 = request;
        lbl_80338534 = request;
        break;
    case 1:
        if (lbl_80338528)
            ((ARQRequest *)lbl_8033852C)->next = request;
        else
            lbl_80338528 = request;
        lbl_8033852C = request;
        break;
    }

    if (lbl_80338540 == 0 && lbl_80338544 == 0) {
        if (lbl_80338528) {
            if (((ARQRequest *)lbl_80338528)->type == 0) {
                ARStartDMA(((ARQRequest *)lbl_80338528)->type,
                           ((ARQRequest *)lbl_80338528)->source,
                           ((ARQRequest *)lbl_80338528)->dest,
                           ((ARQRequest *)lbl_80338528)->length);
            } else {
                ARStartDMA(((ARQRequest *)lbl_80338528)->type,
                           ((ARQRequest *)lbl_80338528)->dest,
                           ((ARQRequest *)lbl_80338528)->source,
                           ((ARQRequest *)lbl_80338528)->length);
            }
            lbl_80338548 = ((ARQRequest *)lbl_80338528)->callback;
            lbl_80338540 = lbl_80338528;
            lbl_80338528 = ((ARQRequest *)lbl_80338528)->next;
        }
        if (lbl_80338540 == 0)
            fn_801D31D4();
    }
    fn_801C0D64(enabled);
}

void fn_801D3770(void *voice)
{
    AXCallbackNode *node = voice;
    u32 priority = node->priority;
    AXCallbackNode *head = lbl_80318EE0[priority];
    AXCallbackNode *tail = lbl_80318F60[priority];
    if (head == tail) {
        lbl_80318F60[priority] = 0;
        lbl_80318EE0[priority] = 0;
    } else if (voice == head) {
        lbl_80318EE0[priority] = node->next;
        ((AXCallbackNode *)lbl_80318EE0[priority])->prev = 0;
    } else if (voice == tail) {
        lbl_80318F60[priority] = node->prev;
        ((AXCallbackNode *)lbl_80318F60[priority])->next = 0;
    } else {
        AXCallbackNode *prev = node->prev;
        AXCallbackNode *next = node->next;
        prev->next = next;
        next->prev = prev;
    }
}





void fn_801D3B84(void **buffer)
{
    if (lbl_80338560) {
        *buffer = lbl_80318FE0[lbl_80338580];
    } else {
        *buffer = 0;
    }
}



void fn_801D3C54(void **buffer)
{
    if (lbl_80338564 != 0) {
        *buffer = lbl_8031A660[lbl_80338580];
    } else {
        *buffer = 0;
    }
}



void fn_801D4648(u32 mode)
{
    if (lbl_803385A8 != mode) {
        lbl_803385A8 = mode;
    }
}

void fn_801D465C(u32 ticks)
{
    extern volatile u32 lbl_803385B0;
    extern void (*lbl_803385C0)(void);
    extern OSTime fn_801C3FC0(void);
    extern void AIInitDMA(u32 addr, u32 length);
    extern void fn_801D58C4(u32 ticks);
    extern void fn_801D4CFC(void);
    extern u16 *fn_801D3F38(void);
    extern void fn_801D35FC(void);
    extern void fn_801D3CDC(void);
    extern void fn_801D3F74(u32 input, u32 output);
    extern u32 fn_801D51B4(void);
    extern void *fn_801D63F0(void);
    /* The original anchors several BSS objects at the output-buffer address.
     * Use address arithmetic for accesses beyond the declared state prefix. */
    u32 base = (u32)&lbl_8031C2E0;
    u16 *commandList;
    void *profile;

    *(OSTime *)(base + 0x47D0) = fn_801C3FC0();
    fn_801D58C4(ticks);
    fn_801D4CFC();
    commandList = fn_801D3F38();
    DSPSendMailToDSP(0xBABE0180);
    while (DSPCheckMailToDSP()) {}
    DSPSendMailToDSP((u32)commandList);
    while (DSPCheckMailToDSP()) {}
    fn_801D35FC();
    *(OSTime *)(base + 0x47D8) = fn_801C3FC0();
    fn_801D3CDC();
    *(OSTime *)(base + 0x47E0) = fn_801C3FC0();
    *(OSTime *)(base + 0x47E8) = fn_801C3FC0();
    if (lbl_803385C0) {
        lbl_803385C0();
    }
    *(OSTime *)(base + 0x47F0) = fn_801C3FC0();
    fn_801D3F74(base + 0x500, base + lbl_803385B0 * 0x280);
    lbl_803385B0++;
    lbl_803385B0 &= 1;
    AIInitDMA(base + lbl_803385B0 * 0x280, 0x280);
    *(OSTime *)(base + 0x47F8) = fn_801C3FC0();
    *(u32 *)(base + 0x4800) = fn_801D51B4();
    profile = fn_801D63F0();
    if (profile) {
        u8 *dst = profile;
        u8 *src = (u8 *)(base + 0x47D0);
        u32 size = 0x38;
        while (size--) {
            *dst++ = *src++;
        }
    }
}

extern volatile s32 lbl_803385C8;
extern unsigned char lbl_803385D0[8];
extern void fn_801C3E10(void *queue);

/* DSP task completion callback; the task argument is unused. */
void fn_801D48B0(void *task)
{
    lbl_803385C8 = 1;
    fn_801C3E10(lbl_803385D0);
}

void fn_801D50F4(void)
{
    extern s32 lbl_803385F8;
    extern s32 lbl_803385F4;
    extern s32 lbl_803385F0;
    extern s32 lbl_803385EC;
    extern s32 lbl_803385E8;
    extern s32 lbl_803385E4;
    extern s32 lbl_803385E0;
    extern s32 lbl_803385DC;
    extern s32 lbl_803385D8;

    lbl_803385F8 = 0;
    lbl_803385F4 = 0;
    lbl_803385F0 = 0;
    lbl_803385EC = 0;
    lbl_803385E8 = 0;
    lbl_803385E4 = 0;
    lbl_803385E0 = 0;
    lbl_803385DC = 0;
    lbl_803385D8 = 0;
}

void fn_801D6374(void *voice, u16 *values)
{
    u16 *destination = (u16 *)((u8 *)voice + 0x1EC);
    BOOL enabled = fn_801C0D3C();
    destination[0] = values[0];
    destination[1] = values[1];
    destination[2] = values[2];
    *(u32 *)((u8 *)voice + 0x1C) |= 0x100000;
    fn_801C0D64(enabled);
}

extern void fn_801D7AF0(s32* samples, void* state);

void fn_801D80C8(void* buffers, void* state)
{
    if (((u8*)state)[0x13C] == 0) {
        fn_801D7AF0(*(s32**)buffers, state);
    }
}

extern BOOL fn_801D8CB0(void* state);

BOOL fn_801D8EB4(void* state)
{
    BOOL enabled = fn_801C0D3C();
    ((void**)state)[12] = 0;
    ((void**)state)[13] = 0;
    ((void**)state)[14] = 0;
    fn_801C0D64(enabled);
    return fn_801D8CB0(state);
}



void fn_801DB040(void *voice, int value)
{
    unsigned char *entry = lbl_80331F40 + *(unsigned int *)((unsigned char *)voice + 0x18) * 0x60;

    if (value < 0)
        value = 0;
    else if (value > 127)
        value = 127;
    *(int *)(entry + 0x18) = value;
    fn_801D9F20(entry);
    *(unsigned int *)(entry + 0x04) |= 0x40000000;
}



extern const float lbl_80339870;

extern const float lbl_80339874;

extern void fn_801DC9CC(float value);

extern void fn_801DC9C4(float value);

void fn_801DC150(void)
{
    lbl_80338630 = 0;
    fn_801DC9CC(lbl_80339870);
    fn_801DC9C4(lbl_80339874);
}

typedef struct AudioSpatialState {
    void *next;
    u32 type;
    float angle;
    float surroundAngle;
    float pitch;
    float volume;
    u32 dirty;
    u8 pan;
    u8 span;
    u8 surround;
    u8 pad;
    u16 auxA;
    u16 auxB;
    float volumeScale;
    s32 pitchFixed;
} AudioSpatialState;

extern u8 lbl_80254678[];

extern const float lbl_803398B8;

extern const float lbl_803398BC;

extern const float lbl_803398C0;

extern const float lbl_803398C4;





extern u32 fn_801DA0AC(void);

void fn_801DC9D4(void *object)
{
    AudioSpatialState *state = object;
    u8 *table = lbl_80254678;
    u32 angle, surroundAngle;

    if (state->dirty != 0) {
        if (state->angle > lbl_803398B8)
            angle = func_801B3124(lbl_803398BC * (state->angle / lbl_803398C0));
        else if (state->angle < lbl_803398B8)
            angle = func_801B3124(lbl_803398BC + lbl_803398BC * (state->angle / lbl_803398C0));
        else
            angle = 0;

        if (state->surroundAngle > lbl_803398B8)
            surroundAngle = func_801B3124(lbl_803398BC * (state->surroundAngle / lbl_803398C0));
        else if (state->surroundAngle < lbl_803398B8)
            surroundAngle = func_801B3124(lbl_803398BC + lbl_803398BC * (state->surroundAngle / lbl_803398C0));
        else
            surroundAngle = 0;

        state->dirty = 0;
        if (fn_801DA0AC() == 3)
            state->pan = table[0x2d0 + angle];
        else
            state->pan = table[angle];
        state->span = table[0x168 + angle];
        state->auxA = table[0x438 + angle];
        state->auxB = table[0x5a0 + angle];
        state->surround = table[0x708 + surroundAngle];
        state->volumeScale = state->volume / lbl_80338638;
        state->pitchFixed = (s32)(lbl_803398C4 * (state->pitch / lbl_8033863C));
    }
}

void fn_801DE55C(void *object)
{
    struct PitchEnvelope {
        unsigned char reserved[0x78];
        int state;
        int value;
        int attackDelta;
        int decayDelta;
        int sustain;
        int releaseDelta;
        int target;
    };
    struct PitchEnvelope *env = object;

    if (env->target == 0)
        return;
    switch (env->state) {
    case 0:
        env->value += env->attackDelta;
        if (env->target > 0) {
            if (env->value >= env->target) {
                env->target = env->value;
                env->state = 1;
            }
        } else {
            if (env->value <= env->target) {
                env->target = env->value;
                env->state = 1;
            }
        }
        break;
    case 1:
        env->value += env->decayDelta;
        if (env->target > 0) {
            if (env->value <= 0) {
                env->value = 0;
                env->target = 0;
            } else if (env->value <= env->sustain) {
                env->value = env->sustain;
                env->state = 2;
            }
        } else {
            if (env->value >= 0) {
                env->value = 0;
                env->target = 0;
            } else if (env->value >= env->sustain) {
                env->value = env->sustain;
                env->state = 2;
            }
        }
        break;
    case 2:
        break;
    case 3:
        env->value += env->releaseDelta;
        if (env->target > 0) {
            if (env->value <= 0) {
                env->value = 0;
                env->target = 0;
            }
        } else {
            if (env->value >= 0) {
                env->value = 0;
                env->target = 0;
            }
        }
        break;
    }
}

extern u32 lbl_80255210[128];

void fn_801DE84C(void* state)
{
    unsigned char* bytes = state;
    u32* source = *(u32**)(bytes + 0x14);
    *(u32*)(bytes + 0x34) = source[1] + lbl_80255210[bytes[0x0e]];
}

s32 fn_801DE8C8(void* state)
{
    u8* object = state;
    s32* base = *(s32**)(object + 8);
    u32 index = object[0xc];
    return (base[0x934 / 4 + index] + base[0x974 / 4 + index] + base[0x80 / 4]) >> 16;
}

typedef struct SampleSetupRegion {
    u8 prefix[8];
    u32 loopStart, loopLength;
} SampleSetupRegion;

typedef struct SampleSetupSample {
    u16 format, sampleRate;
    u32 offset, length;
    u16 adpcmIndex;
} SampleSetupSample;

typedef struct SampleSetupSynth {
    u8 prefix[0x20];
    u32 aramBaseByte, aramBaseNibble, zeroBaseWord, zeroBaseByte;
} SampleSetupSynth;

typedef struct SampleSetupPB {
    u8 prefix[0x1c];
    u32 sync;
    u8 gap[0x1a6 - 0x20];
    struct { u16 addr[28]; } pb;
} SampleSetupPB;

typedef struct SampleSetupVoice {
    void *next;
    SampleSetupPB *axvpb;
    SampleSetupSynth *synth;
    u8 bytes[8];
    SampleSetupRegion *region;
    void *art;
    SampleSetupSample *sample;
    void *adpcm;
    u32 hold, type;
} SampleSetupVoice;

/* __SYNSetupPcm8, dolsdk2004 src/syn/synsample.c,
 * revision 2328b4164b1a98422a2255d83ce9a5a7548990cc. */
void fn_801DF01C(void *context)
{
    SampleSetupVoice *voice = context;
    SampleSetupPB* axvpb = voice->axvpb;

    if ((voice->region->loopStart + voice->region->loopLength) != 0) {
        u32 sampleStart;
        u32 sampleLoop;
        u32 sampleEnd;
        u32* p;

        voice->type = 1;
        sampleStart = voice->synth->aramBaseByte + voice->sample->offset;
        sampleLoop = sampleStart + voice->region->loopStart;
        sampleEnd = sampleLoop + voice->region->loopLength - 1;
        p = (u32*)&axvpb->pb.addr;
        *(p) = 0x10019; p += 1;
        *(p) = sampleLoop; p += 1;
        *(p) = sampleEnd; p += 1;
        *(p) = sampleStart; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0x01000000; p += 1;
        *(p) = 0; p += 1;
    } else {
        u32 sampleStart;
        u32 sampleLoop;
        u32 sampleEnd;
        u32* p;

        voice->type = 0;
        sampleStart = voice->synth->aramBaseByte + voice->sample->offset;
        sampleLoop = voice->synth->zeroBaseByte;
        sampleEnd = sampleStart + voice->sample->length - 1;

        p = (u32*)&axvpb->pb.addr;
        *(p) = 0x19; p += 1;
        *(p) = sampleLoop; p += 1;
        *(p) = sampleEnd; p += 1;
        *(p) = sampleStart; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0; p += 1;
        *(p) = 0x01000000; p += 1;
        *(p) = 0; p += 1;
    }

    axvpb->sync &= 0xFFFE1FFF;
    axvpb->sync |= 0x21000;
}

extern void fn_801D39F8(void* voice, u32 priority);

void fn_801DF24C(void* context, u32 priority)
{
    *(u32*)((u8*)context + 0x5C) = 3;
    *(u32*)((u8*)context + 0x78) = 3;
    fn_801D39F8(*(void**)((u8*)context + 4), priority);
}

/* MKDD __DSP_insert_task, libs/dolphin/dsp/dsp_task.c (CC0-1.0). */




void fn_801E04A8(DSPTaskInfo *task)
{

    DSPTaskInfo *temp;

    if (lbl_80338674 == 0)
    {
        lbl_80338674 = lbl_80338670 = lbl_80338678 = task;
        task->next = task->prev = 0;
    }
    else
    {
        temp = lbl_80338674;

        while (temp)
        {
            if (task->priority < temp->priority)
            {
                task->prev = temp->prev;
                temp->prev = task;
                task->next = temp;
                if (task->prev == 0)
                {
                    lbl_80338674 = task;
                }
                else
                {
                    (task->prev)->next = task;
                }
                break;
            }
            temp = temp->next;
        }

        if (temp == 0)
        {
            lbl_80338670->next = task;
            task->next = 0;
            task->prev = lbl_80338670;
            lbl_80338670 = task;
        }
    }
}

void fn_801E0548(DSPTaskInfo *task)
{
    task->flags = 0;
    task->state = 3;
    if (lbl_80338674 == task) {
        if (task->next) {
            lbl_80338674 = task->next;
            task->next->prev = 0;
        } else {
            lbl_80338674 = lbl_80338670 = lbl_80338678 = 0;
        }
    } else if (lbl_80338670 == task) {
        lbl_80338670 = task->prev;
        task->prev->next = 0;
        lbl_80338678 = lbl_80338674;
    } else {
        lbl_80338678 = task->next;
        task->prev->next = task->next;
        task->next->prev = task->prev;
    }
}

/* Retry — MKDD CARDBios.c, CC0-1.0, snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * SetupTimeoutAlarm is expanded at its original inlined call site. */
s32 fn_801E0C30(s32 chan)
{
    CARDControl *card;
    extern BOOL fn_801C5760(signed long chan, unsigned long dev, unsigned long freq);
    extern BOOL fn_801C6014(s32 chan);
    extern BOOL fn_801C588C(s32 chan);
    extern void func_801BE52C(OSAlarm *alarm);
    extern void func_801BE4C4(OSAlarm *alarm, OSTime tick, OSAlarmHandler handler);
    extern void fn_801E0B8C(OSAlarm *alarm, OSContext *context);
    extern void fn_801E0804(s32 chan, OSContext *context);
    extern BOOL fn_801C4E54(signed long chan, void *buf, signed long len, unsigned long type);
    extern BOOL fn_801C4EF4(signed long chan, void *buf, signed long len, unsigned long type, TimeoutEXICallback callback);

    card = &lbl_80335C40[chan];
    if (!fn_801C5760(chan, 0, 4))
    {
        fn_801C6014(chan);
        return -3;
    }

    func_801BE52C(&card->alarm);
    switch (card->cmd[0])
    {
    case 0xF2:
        func_801BE4C4(&card->alarm, (OSTime)(100 * ((*(u32 *)0x800000F8 / 4) / 1000)), fn_801E0B8C);
        break;
    case 0xF3:
        break;
    case 0xF4:
    case 0xF1:
        func_801BE4C4(&card->alarm, ((*(u32 *)0x800000F8 / 4) * (OSTime)2) * (card->sectorSize / 0x2000), fn_801E0B8C);
        break;
    }
    if (!fn_801C4E54(chan, card->cmd, card->cmdlen, 1))
    {
        fn_801C588C(chan);
        fn_801C6014(chan);
        return -3;
    }
    if (card->cmd[0] == 0x52 &&
        !fn_801C4E54(chan, (u8 *)card->workArea + 512, card->latency, 1))
    {
        fn_801C588C(chan);
        fn_801C6014(chan);
        return -3;
    }
    if (card->mode == 0xffffffff)
    {
        fn_801C588C(chan);
        fn_801C6014(chan);
        return 0;
    }
    if (!fn_801C4EF4(chan, card->buffer, (s32)((card->cmd[0] == 0x52) ? 512 : 128), card->mode,
                    (TimeoutEXICallback)fn_801E0804))
    {
        fn_801C588C(chan);
        fn_801C6014(chan);
        return -3;
    }
    return 0;
}

/* __CARDStart — MKDD CARDBios.c, CC0-1.0; snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f.
 * Timeout setup follows the inlined original. */
s32 fn_801E0F6C(s32 chan, CARDCallback txCallback, CARDCallback exiCallback)
{
    BOOL enabled;
    CARDControl *card;
    s32 result;
    extern void fn_801E0E5C(s32 chan, s32 result);
    extern void fn_801E0B8C(OSAlarm *alarm, OSContext *context);
    extern BOOL fn_801C5760(signed long chan, unsigned long dev, unsigned long freq);
    extern BOOL fn_801C6014(s32 chan);
    extern void func_801BE52C(OSAlarm *alarm);
    extern void func_801BE4C4(OSAlarm *alarm, OSTime tick, OSAlarmHandler handler);

    enabled = fn_801C0D3C();
    card = &lbl_80335C40[chan];
    if (!card->attached)
    {
        result = -3;
    }
    else
    {
        if (txCallback)
        {
            card->txCallback = txCallback;
        }
        if (exiCallback)
        {
            card->exiCallback = exiCallback;
        }
        card->unlockCallback = fn_801E0E5C;
        if (!fn_801C5F20(chan, 0, fn_801E08AC))
        {
            result = -1;
        }
        else
        {
            card->unlockCallback = 0;
            if (!fn_801C5760(chan, 0, 4))
            {
                fn_801C6014(chan);
                result = -3;
            }
            else
            {
                func_801BE52C(&card->alarm);
                switch (card->cmd[0])
                {
                case 0xF2:
                    func_801BE4C4(&card->alarm, ((*(u32*)0x800000F8 / 4) / 1000) * 100, fn_801E0B8C);
                    break;
                case 0xF3:
                    break;
                case 0xF4:
                case 0xF1:
                    func_801BE4C4(&card->alarm, ((*(u32*)0x800000F8 / 4) * (OSTime)2) * (card->sectorSize / 0x2000), fn_801E0B8C);
                    break;
                }
                result = 0;
            }
        }
    }
    fn_801C0D64(enabled);
    return result;
}



/* CARDGetResultCode — MKDD libs/dolphin/card/CARDBios.c, CC0-1.0. */
s32 fn_801E1658(s32 chan)
{
    CARDControl *card;
    if (chan < 0 || chan >= 2)
    {
        return -128;
    }
    card = &lbl_80335C40[chan];
    return card->result;
}

/* CARDProbeEx — MKDD CARDMount.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
extern signed long fn_801C54E4(signed long chan);
extern SDKu32 fn_801C60F0(signed long chan);
extern signed long fn_801C6130(signed long chan, SDKu32 dev, SDKu32 *id);


s32 fn_801E2F5C(s32 chan, s32* memSize, s32* sectorSize) {
  SDKu32 id;
  CARDControl* card;
  BOOL enabled;
  s32 result;
  int probe;

  if (chan < 0 || 2 <= chan) {
    return -128;
  }

  if ((*(u8*)0x800030E3) & 0x80) {
    return -3;
  }

  card = &lbl_80335C40[chan];
  enabled = fn_801C0D3C();

  probe = fn_801C54E4(chan);
  if (probe == -1) {
    result = -3;
  } else if (probe == 0) {
    result = -1;
  } else if (card->attached) {
    if (card->mountStep < 1) {
      result = -1;
    } else {
      if (memSize) {
        *memSize = card->size;
      }
      if (sectorSize) {
        *sectorSize = card->sectorSize;
      }
      result = 0;
    }
  } else if ((fn_801C60F0(chan) & 8)) {
    result = -2;
  } else if (!fn_801C6130(chan, 0, &id)) {
    result = -1;
  } else if (fn_801E2E90(id)) {
    if (memSize) {
      *memSize = (s32)(id & 0xfc);
    }
    if (sectorSize) {
      *sectorSize = lbl_80255C28[(id & 0x00003800) >> 11];
    }
    result = 0;
  } else {
    result = -2;
  }

  fn_801C0D64(enabled);
  return result;
}

/* CARDMountAsync — MKDD CARDMount.c (CC0-1.0), snapshot
 * 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
extern unsigned long fn_801C60F0(signed long chan);

extern BOOL fn_801C5598(signed long chan, TimeoutEXICallback callback);

extern void fn_801E0614(s32 chan, OSContext *context);





s32 fn_801E3620(s32 chan, void *workArea, CARDCallback detachCallback,
                   CARDCallback attachCallback)
{
  CARDControl* card;
  BOOL enabled;

  if (chan < 0 || 2 <= chan) {
    return -128;
  }
  if (PADFlagByte & 0x80) {
    return -3;
  }
  card = &lbl_80335C40[chan];

  enabled = fn_801C0D3C();
  if (card->result == -1) {
    fn_801C0D64(enabled);
    return -1;
  }

  if (!card->attached && (fn_801C60F0(chan) & 0x08)) {
    fn_801C0D64(enabled);
    return -2;
  }

  card->result = -1;
  card->workArea = workArea;
  card->extCallback = detachCallback;
  card->apiCallback = attachCallback ? attachCallback : fn_801E05DC;
  card->exiCallback = 0;

  if (!card->attached && !fn_801C5598(chan, (TimeoutEXICallback)fn_801E0614)) {
    card->result = -3;
    fn_801C0D64(enabled);
    return -3;
  }

  card->mountStep = 0;
  card->attached = 1;
  fn_801C5274(chan, 0);
  func_801BE52C(&card->alarm);

  card->currentDir = 0;
  card->currentFat = 0;

  fn_801C0D64(enabled);

  card->unlockCallback = fn_801E34E8;
  if (!fn_801C5F20(chan, 0, fn_801E08AC)) {
    return 0;
  }
  card->unlockCallback = 0;

  return fn_801E30D8(chan);
}

typedef void (*EXICallback)(signed long chan, OSContext* context);

extern EXICallback fn_801C5274(signed long chan, EXICallback callback);





/* MKDD DoUnmount, libs/dolphin/card/CARDMount.c (CC0-1.0). */
void fn_801E37C0(s32 chan, s32 result) {
    CARDControl* card;
    BOOL enabled;

    card = &lbl_80335C40[chan];
    enabled = fn_801C0D3C();
    if (card->attached) {
        fn_801C5274(chan, 0);
        fn_801C56A4(chan);
        func_801BE52C(&card->alarm);
        card->attached = 0;
        card->result = result;
        card->mountStep = 0;
    }
    fn_801C0D64(enabled);
}

/* CARDFormatAsync — MKDD libs/dolphin/card/CARDFormat.c (CC0-1.0).
 * Calls mapped from the original assembly; keep canonical symbol names.
 */

extern s32 fn_801E3A4C(s32 chan, u16 encode, CARDCallback callback);

s32 fn_801E40A4(s32 chan, CARDCallback callback)
{
    return fn_801E3A4C(chan, fn_801E14FC(), callback);
}

void fn_801E4C6C(s32 chan, s32 result)
{
    /* MKDD WriteCallback, libs/dolphin/card/CARDWrite.c; CC0-1.0.
     * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
    extern OSTime fn_801B3170(OSTime dividend, OSTime divisor);
    extern s32 fn_801E1E64(s32 chan, CARDCallback callback);
    extern s32 fn_801E1370(s32 chan, u32 addr, CARDCallback callback);
    extern void fn_801E4DDC(s32 chan, s32 result);
    u32 ticksPerSecond;
    CARDControl *card;
    CARDCallback callback;
    u16 *fat;
    CARDDir *dir;
    CARDDir *ent;
    CARDFileInfo *fileInfo;

    card = &lbl_80335C40[chan];
    if (result < 0)
    {
        goto error;
    }

    fileInfo = card->fileInfo;
    if (fileInfo->length < 0)
    {
        result = -14;
        goto error;
    }

    fileInfo->length -= card->sectorSize;
    if (fileInfo->length <= 0)
    {
        dir = __CARDGetDirBlock(card);
        ent = &dir[fileInfo->fileNo];
        ticksPerSecond = *(u32*)0x800000f8 / 4;
        ent->time = (u32)fn_801B3170(fn_801C3FC0(), ticksPerSecond);
        callback = card->apiCallback;
        card->apiCallback = 0;
        result = fn_801E1E64(chan, callback);
    }
    else
    {
        fat = __CARDGetFatBlock(card);
        fileInfo->offset += card->sectorSize;
        fileInfo->iBlock = fat[fileInfo->iBlock];
        if (!(5 <= fileInfo->iBlock && fileInfo->iBlock < card->cBlock))
        {
            result = -6;
            goto error;
        }
        result = fn_801E1370(chan, card->sectorSize * (u32)fileInfo->iBlock, fn_801E4DDC);
    }

    if (result < 0)
    {
        goto error;
    }
    return;

error:
    callback = card->apiCallback;
    card->apiCallback = 0;
    __CARDPutControlBlock(card, result);
    callback(chan, result);
}

s32 fn_801E5478(s32 chan, s32 fileNo, CARDStat* stat, CARDCallback callback) {
  /* MKDD CARDSetStatusAsync, libs/dolphin/card/CARDStat.c; CC0-1.0.
   * Snapshot 2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f. */
  extern s32 fn_801E4154(CARDControl*, CARDDir*);
  extern OSTime fn_801B3170(OSTime dividend, OSTime divisor);
  CARDControl* card;
  CARDDir* dir;
  CARDDir* ent;
  s32 result;
  u32 ticksPerSecond;

  if (fileNo < 0 || 127 <= fileNo ||
      (stat->iconAddr != 0xffffffff && 512 <= stat->iconAddr) ||
      (stat->commentAddr != 0xffffffff &&
       8192 - 64 < stat->commentAddr % 8192)) {
    return -128;
  }
  result = fn_801E153C(chan, &card);
  if (result < 0) {
    return result;
  }

  dir = __CARDGetDirBlock(card);
  ent = &dir[fileNo];
  result = fn_801E4154(card, ent);
  if (result < 0) {
    return __CARDPutControlBlock(card, result);
  }

  ent->bannerFormat = stat->bannerFormat;
  ent->iconAddr = stat->iconAddr;
  ent->iconFormat = stat->iconFormat;
  ent->iconSpeed = stat->iconSpeed;
  ent->commentAddr = stat->commentAddr;
  UpdateIconOffsets((SDKCARDDir*)ent, (SDKCARDStat*)stat);

  if (ent->iconAddr == 0xffffffff) {
    ent->iconSpeed = (ent->iconSpeed & ~3) | 1;
  }

  ticksPerSecond = *(u32*)0x800000f8 / 4;
  ent->time = (u32)fn_801B3170(fn_801C3FC0(), ticksPerSecond);
  result = fn_801E1E64(chan, callback);
  if (result < 0) {
    __CARDPutControlBlock(card, result);
  }
  return result;
}


void fn_801D03F4(s32 chan, u32 command)
{
    BOOL enabled;
    u32 chanBit;

    enabled = fn_801C0D3C();
    chanBit = 0x80000000u >> chan;
    if ((lbl_8033848C & chanBit) && !(fn_801C7EA4(chan) & 0x20000000)) {
        if (lbl_80337EA0 < 2 && command == 2)
            command = 0;
        SISetCommand(chan, (0x40 << 16) | lbl_80337E9C | (command & 3));
        SITransferCommands();
    }
    fn_801C0D64(enabled);
}



void fn_801DF808(void)
{
    unsigned char *sequence;
    unsigned int i;
    struct SDKSeqStateTrack *track;
    unsigned int ticks;
    unsigned int delta;

    for (sequence = lbl_80338648; sequence != 0; sequence = *(unsigned char **)sequence) {
        if (*(unsigned int *)(sequence + 4) == 1 || *(unsigned int *)(sequence + 4) == 2) {
            for (i = 0; i < *(unsigned short *)(sequence + 8); ++i) {
                track = (struct SDKSeqStateTrack *)(sequence + 0x3354 + i * 0x28);
                if (track->state == 1 || track->state == 2) {
                    ticks = track->ticks;
                    if (track->delay > ticks) {
                        track->delay -= ticks;
                    } else {
                        while (ticks >= track->delay) {
                            ticks -= track->delay;
                            fn_801DF54C(sequence + 0x14, track);
                            if (track->state == 0)
                                break;
                            delta = SDKSeqReadDelta(track);
                            track->delay = delta << 16;
                        }
                        track->delay -= ticks;
                    }
                }
            }
        }
        if (*(unsigned int *)(sequence + 0x10)) {
            if (*(unsigned int *)(sequence + 4) == 2) {
                fn_801DF978(sequence, 0);
                fn_801DF978(sequence, 2);
            } else {
                fn_801DF978(sequence, 0);
            }
        }
    }
}



void fn_801E05E0(s32 channel, s32 result)
{
    fn_801C3E10(&lbl_80335C40[channel].threadQueue);
}



void fn_801DCB58(void *opaque)
{
    SDKAudioListNode *remove = opaque;
    BOOL enabled;
    SDKAudioListNode *head;
    SDKAudioListNode *tail;
    SDKAudioListNode *node;

    enabled = fn_801C0D3C();
    node = lbl_80338640;
    head = 0;
    tail = 0;
    while (node != 0) {
        if (node != remove) {
            if (head != 0) {
                tail->next = node;
                tail = node;
            } else {
                head = tail = node;
            }
        }
        node = node->next;
    }
    if (tail != 0)
        tail->next = 0;
    lbl_80338640 = head;
    fn_801C0D64(enabled);
}



void fn_801DE878(void *opaque)
{
    unsigned char *state = opaque;
    if (state[0xc] == 9) {
        state[0xf] = *(unsigned int*)(*(unsigned char**)(state + 0x18) + 0x4c);
    } else {
        state[0xf] = (*(unsigned char**)(state + 8))[0x8e + state[0xc] * 0x80];
    }
}

