#include "fn_8019BFA8.h"
ModelInfo *fn_8019BFA8(void) {
 short i;
 short count=lbl_803381B0->model_info_count;
 ModelInfo *info;
 for(i=0;i<count;i++) {
  info=&lbl_803381B0->model_info[i];
  if(!(info->flags & 1)) break;
 }
 if(i<count) {
  memset_like(info,0,sizeof(ModelInfo));
  info->flags=1;
 } else {
  debug_printf(lbl_8020D730);
  info=0;
 }
 return info;
}
