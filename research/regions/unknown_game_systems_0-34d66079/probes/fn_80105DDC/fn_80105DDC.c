#include "fn_80105DDC.h"
void fn_80105DDC(void *actor) {
 if(B(actor,0x92)==3) {
  if(lbl_8026E954[0]&0x00010001) F(actor,0x2ec)=3.1415927f;
  else if(lbl_8026E954[0]&0x00020002) F(actor,0x2ec)=0.0f;
  if(!(lbl_8026E954[0]&0x800)) B(actor,0x92)=4;
 }
}
