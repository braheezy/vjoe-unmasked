#include "fn_800F9330.h"
void fn_800F9330(void) {
 if((lbl_803381B4&0x04000000) && (int)U(lbl_803381B0,0xa80)>=0) {
  if(U(lbl_803381B0,0x5242c)) {
   if(--U(lbl_803381B0,0x5242c)) {
    fn_801D03F4(0,1);
    return;
   }
  }
  fn_801D03F4(0,0);
 }
}
