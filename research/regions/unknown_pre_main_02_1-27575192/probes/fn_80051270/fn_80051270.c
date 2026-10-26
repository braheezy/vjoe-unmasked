#include "fn_80051270.h"
void fn_80051270(Actor *a) {
 float frame=lbl_803381B0->frame;
 a->timer += frame;
 a->count7e0 -= frame;
 switch (a->stage) {
 case 0:
  a->timer=0.0f;
  a->toggle=0;
  a->count7e0=30.0f;
 case 1:
  if (lbl_803381B0->input & 0x01000000u) {
   a->stage=1;
   a->count7e0=30.0f;
  }
  a->toggle ^= 1;
  if (a->toggle) a->z += 5.0f; else a->z -= 5.0f;
  if (a->count7e0<=0.0f) fn_8004D6F4(a,1,0);
  break;
 }
}
