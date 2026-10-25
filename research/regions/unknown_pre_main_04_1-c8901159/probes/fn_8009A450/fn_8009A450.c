#include "fn_8009A450.h"
void fn_8009A450(void* actor,int variant) {
 void* effect;
 int id=0x11f;
 if(!variant) id=0x11c;
 effect=fn_800C503C(id,0,P(actor,0x84),0);
 P(actor,0xfe4)=effect;
 if(effect) {
  H(effect,0xd4)=-1;
  F(effect,0x98)=6.0f;
  F(effect,0x238)=80.0f;
  U(effect,0x10c)=0x1040100;
  if(!variant) {F(effect,0xb0)=0.0f;F(effect,0xb4)=128.0f;}
  P(actor,0xfe4)=effect;
 }
}
