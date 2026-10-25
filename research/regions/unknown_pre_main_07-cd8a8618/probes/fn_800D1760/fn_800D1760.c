#include "fn_800D1760.h"
void fn_800D1760(void* effect) {
 if (U(effect,0xd0)&1) fn_8019CAC0(effect);
 else {
  lbl_802211F8[B(effect,0xa4)](effect);
  fn_800C42C4(effect);
  if(F(effect,0xb4)<1.0f || (F(effect,0xa8)<1.0f && F(effect,0xac)<1.0f && F(effect,0xb0)<1.0f)) fn_8019CAC0(effect);
  if(F(effect,0x98)<=0.0f) fn_8019CAC0(effect);
 }
}
