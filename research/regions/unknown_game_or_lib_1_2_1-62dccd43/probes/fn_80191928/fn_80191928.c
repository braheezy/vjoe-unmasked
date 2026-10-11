#include "fn_80191928.h"
int fn_80191928(StageActor *actor, int next_a, int next_b) {
 switch (actor->substate) {
 case 0:
  fn_8018A744(actor, 0);
  fn_8018A344(3, 3);
  fn_8019CAC0(actor->effect);
  lbl_803381B0->flagsA80 |= 0xF8040;
  actor->substate++;
 case 1:
  if (lbl_803381B0->flagsA74 & 0x04000000) break;
  actor->substate++;
 case 2:
  if (fn_80114120()) {
   lbl_803381B0->pending = 1;
   lbl_803381B0->next_a = next_a;
   lbl_803381B0->next_b = next_b;
   fn_8019CF9C(actor);
   return 1;
  }
  break;
 }
 return 0;
}
