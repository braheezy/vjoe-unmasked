#include "fn_80096594.h"
void fn_80096594(void* actor) {
 void* sound_record=(u8*)actor+0xb38;
 void* position=(u8*)actor+0x19c;
 int sound=fn_80126AC0((u16)(s8)B(actor,0x795),2);
 fn_8012A7CC(sound_record,position,0x10,(s16)sound);
 if(U(lbl_803381B0,0xa70)&0x08000000) {
  if(!(U(actor,0xa14)&0x00400000)) fn_8012A094(U(actor,0xb38),0);
 }
 fn_80096F4C(actor);
}
