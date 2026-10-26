#include "fn_8005D4C4.h"
int fn_8005D4C4(Actor *a) {
 Actor *target=&lbl_802C6280;
 float distance2=fn_800E90A4(&a->x,&target->x);
 if ((lbl_803381B0->input & 0x40000000u) && distance2<32400.0f) {
  if (target->heading<1.5707964f) {
   if (a->heading>=1.5707964f) return 1;
  } else {
   if (a->heading<=1.5707964f) return 1;
  }
 }
 return 0;
}
