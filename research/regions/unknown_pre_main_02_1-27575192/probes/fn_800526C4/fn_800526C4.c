#include "fn_800526C4.h"

void fn_800526C4(Actor *a) {
 float frame = lbl_803381B0->frame;
 int variant = a->params & 7;
 switch (a->stage) {
 case 0:
  fn_800E348C(a,3,variant,0,3);
  a->airborne=1;
  if (a->heading < 1.5707964f) a->heading=0.0f; else a->heading=3.1415927f;
  a->velocityY=12.0f;
  a->speed=8.0f;
  a->motionFlags=0x80000100u;
  if (a->heading<=1.5707964f) a->motionFlags=0x82000100u;
  else a->motionFlags=0x81000100u;
  a->stage++;
 case 1:
  fn_800E36CC(a);
  fn_800FE808(a,a->speed*frame,a->heading);
  if (a->velocityY > 0.0f) a->velocityY += frame * 1.4f;
  if (a->y <= a->floor && a->airborne == 0) {
   if (a->y > a->floor+20.0f) a->airborne |= 1;
   if (a->y > a->floor+20.0f && a->airborne == 0) fn_800FE8C0(a,1,8);
   else if (a->mode1042) fn_800FE8C0(a,1,0);
   else fn_800FE8D8(a,1,1,1,0);
  }
  break;
 }
}
