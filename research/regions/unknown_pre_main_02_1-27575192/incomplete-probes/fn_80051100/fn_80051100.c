#include "fn_80051100.h"
void fn_80051100(Actor *a) {
 float frame=lbl_803381B0->frame;
 switch (a->stage) {
 case 0:
  fn_800DD9A0(a,lbl_80217384);
  fn_800E348C(a,14,0,0,0);
  a->headingGoal=0.0f;
  a->timer8=255;
  a->stage++;
 case 1:
  a->heading += fn_800E93E8(a->heading,a->headingGoal,frame*0.10471976f);
  while (a->heading>=3.1415927f) a->heading -= 6.2831855f;
  while (a->heading<=-3.1415927f) a->heading += 6.2831855f;
  fn_800FE808(a,frame*-19.5f,a->headingGoal);
  if (fn_800E36CC(a)) {
   fn_8004D6F4(a,1,10);
   a->timer8=0;
  }
  break;
 }
}
