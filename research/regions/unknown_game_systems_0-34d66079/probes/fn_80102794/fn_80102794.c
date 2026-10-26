#include "fn_80102794.h"
void fn_80102794(void *actor) {
 if((lbl_8026E958[0]&0x100) && !(U(actor,0x7e8)&0x200) && !(U(lbl_803381B0,0xa88)&0x40000000)) {
  fn_800FE634(actor,0);
  fn_800FF638(actor,1);
 } else {
  if(!fn_800FFF8C(actor) && (lbl_8026E958[0]&0x400)) fn_80100D68(actor);
 }
}
