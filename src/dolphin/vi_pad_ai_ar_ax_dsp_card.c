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
