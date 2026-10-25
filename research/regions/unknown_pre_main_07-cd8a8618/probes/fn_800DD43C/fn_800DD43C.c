#include "fn_800DD43C.h"
void fn_800DD43C(void) {
 s16 count0;
 ContactRecord *pool0;
 s16 count1;
 ContactRecord *pool1;
 if(B(lbl_803381B0,0x1f00)!=0) B(lbl_803381B0,0x1f00)=0;
 else B(lbl_803381B0,0x1f00)=1;
 fn_800DDBAC(0,0,&pool0,&count0);
 fn_800DDBAC(1,0,&pool1,&count1);
 memset_like(pool0,0,count0*0x60);
 memset_like(pool1,0,count1*0x60);
}
