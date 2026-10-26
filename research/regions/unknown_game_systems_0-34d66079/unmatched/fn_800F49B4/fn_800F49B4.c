#include "fn_800F49B4.h"
void *fn_800F49B4(int id) {
 short i;
 OMContext *ctx=(OMContext*)lbl_803381B0;
 for(i=0;i<ctx->count;i++) {
  OMRecord *obj=&ctx->pool[i];
  if((obj->flags&1) && obj->id==id) return obj;
 }
 return 0;
}
