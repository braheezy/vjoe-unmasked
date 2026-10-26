#include "fn_8005E190.h"

void fn_8005E190(Actor *a) {
 float frame=lbl_803381B0->frame;
 switch (a->stage) {
 case 0:
  fn_800E348C(a,0,0,0x11,6);
  a->stage++;
 case 1:
  fn_800E36CC(a);
  a->y += a->vy*frame;
  fn_800FE808(a,a->vx*frame,a->heading);
  a->vx -= frame;
  if (a->vx < 5.0f) {
   a->pitch=0.0f;
   fn_800FE8C0(a,1,3);
  }
  break;
 }
}
