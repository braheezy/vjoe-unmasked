#include "fn_800585F4.h"

void fn_800585F4(Actor *a) {
 switch (a->stage) {
 case 0:
  a->timer8=16;
  fn_800C503C(0x124,0,a->model,0);
  a->stage=1;
 case 1:
  if (a->timer8) a->timer8--;
  else {
   a->timer8=0;
   a->y=a->floor+40.0f;
   fn_800FE8C0(a,1,0);
  }
  break;
 }
}
