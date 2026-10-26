#include "fn_8011C75C.h"
int fn_8011C75C(Scr *s) {
 Context *c=lbl_803381B0;
 s->current.word=s->original.word;
 s->flags |= 4;
 if(c->flags_a9c & 0x01c00000) {
  if(lbl_80338248->mode) s->flags &= ~4u;
  else s->flags &= ~4u;
  return 1;
 }
 if(c->mode==2) { s->flags &= ~4u; return 1; }
 if(c->flags_a8c & 0x08000000) {
  float scale=c->scale;
  if(scale>0.00000011920928955078125f) s->current.bytes[3]=(int)(s->original.bytes[3]*scale);
  else s->flags &= ~4u;
  return 1;
 }
 { float scale=c->scale;
 if(scale<1.0f) { s->flags |= 4; s->current.bytes[3]=(int)(s->original.bytes[3]*scale); }
 }
 return 0;
}
