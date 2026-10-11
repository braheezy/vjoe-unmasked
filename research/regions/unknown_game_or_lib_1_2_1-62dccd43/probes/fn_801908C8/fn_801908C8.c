#include "fn_801908C8.h"
int fn_801908C8(SequenceRecord *actor, int mode) {
 GameActor *linked = actor->linked;
 switch (actor->substate) {
 case 0:
  fn_8012A1C0(0);
  goto advance;
 case 1:
  if (fn_8012A200(0)) {
   fn_8012A0E4(0, lbl_803381B0->sequence);
advance:
   actor->timer = 0.0f;
   actor->substate++;
  }
  break;
 case 2:
  if (linked->flags790 & 0x40000) {
   linked->flags790 &= ~0x40000;
   actor->timer = 0.0f;
   actor->substate++;
  }
  break;
 case 3: {
  short i;
  fn_800970B0(linked);
  for (i = 0; i <= 2; i++) fn_800F6B54(linked->entries[i], mode);
  linked->flagsA14 = (linked->flagsA14 & ~0x10000000) | 0x45000000;
  actor->marker = -1;
  actor->substate++;
  return 1;
 }
 }
 return 0;
}
