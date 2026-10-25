#include "fn_80091098.h"
void fn_80091098(void* actor) {
 u8* context=lbl_803381B0;
 u32 flags=U(context,0xa80);
 float dt=F(context,0x52484);
 float ground;
 if(!(flags&0x2000)) {
  F(actor,0x7ec)-=dt*2.0f;
  if(F(actor,0x7ec)<-22.0f) F(actor,0x7ec)=-22.0f;
  F(actor,0x64)+=F(actor,0x7ec)*dt;
 }
 ground=F(actor,0x2d4)-(F(actor,0x58c)-F(actor,0x5a4));
 if(F(actor,0x64)<ground) {
  F(actor,0x64)=ground;
  F(actor,0x7ec)=F(actor,0x7f0)=0.0f;
  B(actor,0x7e7)=0;
  F(actor,0x260)=F(actor,0x64);
  U(actor,0x7e8)=0;
 }
 U(actor,0x7a8)&=~0x10;
 fn_800E36CC(actor);
}
