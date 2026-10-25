#include "fn_8019BEFC.h"
void fn_8019BEFC(void) {
 short i;
 u32 *bits = lbl_803381B0->effect_bits;
 for(i=0; (u32)i < lbl_803381B0->effect_count; i++) {
  if ((bits[i >> 5] >> (i & 31)) & 1) {
   Effect *e = &lbl_803381B0->effects[i];
   if (e->resource == 0x120 || e->resource == 0x126) e->flagsD0 |= 0x1000;
  }
 }
}
