#include "fn_800D31B8.h"
int fn_800D31B8(const Vec* position,int mode) {
 Vec delta;
 float depth;
 fn_801C8C84(position,(const Vec*)(lbl_803381B0+0x19e8),&delta);
 depth=fn_801C8D4C((const Vec*)(lbl_803381B0+0x1b74),&delta);
 if(mode==1 && depth<=1.0f) depth=1.1f;
 if(depth>1.0f) {
  int bucket=(u16)(int)(depth*0.1f);
  if(bucket>0x400) bucket=0x3ff;
  return bucket+0x16;
 }
 return -1;
}
