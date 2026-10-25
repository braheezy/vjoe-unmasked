#include "fn_8019CAC0.h"
void fn_8019CAC0(Effect *effect) {
 u32 *bits=lbl_803381B0->effect_bits;
 if(effect) {
  Effect *cur=lbl_803381B0->effects;
  u32 i;
  for(i=0;i<lbl_803381B0->effect_count;i++,cur++) {
   if(cur==effect) {
    cur->resource=0;
    bits[i >> 5] &= ~(1U << (i & 31));
    return;
   }
  }
 }
}
