#include "fn_800D8318.h"
void fn_800D8318(void* actor,CueState* state) {
 if(state->flags&1) {
  if(state->countdown<=0) {
   state->countdown=state->cursor->duration;
   if(state->countdown) {
    u8 kind=fn_800D8224(actor);
    int code=state->cursor->code;
    if(state->countdown>4) {
     if(state->flags<0) {
      B(actor,0x2b5)=lbl_802230B8[kind][code][0];
      B(actor,0x2ad)=lbl_802230B8[kind][code][1];
     } else {
      B(actor,0x2b4)=lbl_802230B8[kind][code][0];
      B(actor,0x2ac)=lbl_802230B8[kind][code][1];
     }
    }
    B(actor,0x2bf)=2;
    state->cursor++;
   } else state->flags=0;
  }
  state->countdown--;
 }
}
