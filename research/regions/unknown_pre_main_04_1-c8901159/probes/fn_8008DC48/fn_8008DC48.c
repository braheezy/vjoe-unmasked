#include "fn_8008DC48.h"
void fn_8008DC48(void* actor) {
 float dt=F(lbl_803381B0,0x52484);
 switch(B(actor,0x92)) {
 case 0:
  if(F(actor,0x828)>F(actor,0x68)) F(actor,0x7b4)=-20.0f;
  else F(actor,0x7b4)=20.0f;
  B(actor,0x92)++;
 case 1:
  F(actor,0x68)+=F(actor,0x7b4);
  if(U(actor,0x174)&0x40) F(actor,0x7b4)-=dt*0.5f;
  else F(actor,0x7b4)-=dt;
  if(F(actor,0x7b4)<=0.0f) fn_800FE8C0(actor,1,0);
  break;
 }
}
