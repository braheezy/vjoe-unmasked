#include "fn_800D9AB4.h"
void fn_800D9AB4(void) {
 memset_like((u8*)lbl_803381B0+0xa48,0,0x28);
 if(B(lbl_803381B0,0x158)!=8 && (B(lbl_803381B0,0x159)==0 || (U(lbl_803381B0,0x158)&0xffff0000)==0x40000 || (U(lbl_803381B0,0x158)&0xffff0000)==0x5010000)) {
  memset_like((u8*)lbl_803381B0+0x780,0,0x2c8);
  lbl_803381B0->invalid0=-1;
  lbl_803381B0->invalid1=-1;
  fn_8011A244();
 }
 if(lbl_803381B0->saved0) {
  u32 a=lbl_803381B0->saved0;
  u32 b=lbl_803381B0->saved1;
  lbl_803381B0->saved0=0;
  lbl_803381B0->current0=a;
  lbl_803381B0->current1=b;
  lbl_803381B0->saved1=0;
 }
}
