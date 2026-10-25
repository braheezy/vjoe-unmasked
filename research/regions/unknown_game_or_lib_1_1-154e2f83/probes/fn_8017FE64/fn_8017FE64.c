#include "fn_8017FE64.h"
void fn_8017FE64(EventRecord *event, int mode) {
 GameContext *context = lbl_803381B0;
 Actor *actor = event->actor;
 float delta = context->delta;
 switch (event->subphase) {
 case 0:
  context->flagsA78 |= 0x800000;
  fn_800050EC(0,1,1);
  lbl_803381B0->camera1ba8 = -120.0f;
  lbl_803381B0->camera1bac = -100.0f;
  lbl_803381B0->camera1bb4 = -200.0f;
  lbl_803381B0->camera1bc0 = -0.95f;
  lbl_803381B0->camera1bc8 = 250.0f;
  event->timer = 0.0f;
  event->subphase++;
  break;
 case 1:
  event->timer += delta;
  if (context->flagsAA4 & 0x08000000) {
   event->timer += delta;
   event->timer += delta;
  }
  if (event->timer > 60.0f) {
   if (mode == 0) fn_800E348C(actor,1,0,2,0);
   else fn_800E348C(actor,3,0,2,0);
   event->timer = 0.0f;
   fn_80129D10(1,6);
   event->subphase++;
  }
  break;
 case 2:
  event->timer += delta;
  if (context->flagsAA4 & 0x08000000) {
   event->timer += delta;
   event->timer += delta;
  }
  if (event->timer > 60.0f) {
   fn_80003568();
   fn_800050EC(0,2,1);
   fn_800FE8C0(event,event->state,++event->phase);
  }
  break;
 }
}
