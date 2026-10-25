#include "fn_8009348C.h"
void fn_8009348C(void* actor) {
 void* effect=fn_800C503C(0x104,0,P(actor,0x84),0);
 if(effect) {
  U(effect,0xd0)|=0x2000;
  F(effect,0x44)=40.0f;
  F(effect,0x48)=-30.0f;
  if(B(actor,0x95)==2) F(effect,0x238)=20.0f;
  else F(effect,0x238)=5.0f;
  B(effect,0x10b)=8;
  H(effect,0xd4)=-1;
 }
 P(actor,0xfe0)=effect;
 B(actor,0x7d0)=1;
}
