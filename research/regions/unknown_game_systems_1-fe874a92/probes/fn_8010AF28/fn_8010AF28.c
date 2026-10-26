#include "fn_8010AF28.h"
int fn_8010AF28(Player *p) {
 Context *c=lbl_803381B0;
 float step=c->step;
 if(c->flags_aa4&0x08000000) return 0;
 if((c->unlocks&0x2000) && !(c->flags_a70&0x08000000) && p->mode && c->count>0 && (lbl_8026E954[0]&0x400) && ((p->state&0xffff0000)!=0x011f0000)) {
  p->timer+=step;
  if(p->timer>30.0f) { fn_800FE8C0(p,1,31); return 1; }
  return 0;
 }
 p->timer=0.0f;
 return 0;
}
