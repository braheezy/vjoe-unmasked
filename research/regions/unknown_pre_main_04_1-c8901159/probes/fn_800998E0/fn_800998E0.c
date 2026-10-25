#include "fn_800998E0.h"
void fn_800998E0(void* actor) {
 u8* context=lbl_803381B0;
 u16 suspended=HU(context,0x52430);
 lbl_80338160=F(context,0x52484);
 if(!suspended) B(actor,0x15b)=0;
 if(!B(actor,0x15b)) lbl_8021C918[B(actor,0x90)](actor);
 else if(B(actor,0x15b)==2) fn_800A28EC(actor,0);
 if((int)U(actor,0x7a8)<0) {
  fn_8019C7CC(P(actor,0x1060));
  fn_800A402C(actor);
 } else {
  if((U(actor,0x90)&0xffff0000)==0x01000000 && B(actor,0x95)!=1)
   fn_800A3E60(actor,lbl_8021C8E0,1);
  fn_800A3EB0(actor);
  fn_800DD4C4(actor);
 }
}
