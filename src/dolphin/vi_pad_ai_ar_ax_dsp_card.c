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

