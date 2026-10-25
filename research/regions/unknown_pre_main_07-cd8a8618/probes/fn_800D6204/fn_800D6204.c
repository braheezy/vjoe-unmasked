#include "fn_800D6204.h"
Etask* fn_800D6204(int type) {
 short i=0;
 short count=S(lbl_803381B0,0x66);
 if(i<count) {
  Etask* base=(Etask*)P(lbl_803381B0,0x30);
  do {
   Etask* obj=&base[i];
   if((obj->flags&3)==3 && obj->type==type) return obj;
   i++;
  } while(i<count);
 }
 return 0;
}
