#include "fn_8009752C.h"
u16 fn_8009752C(Parent* actor) {
 s16 values[3];
 s16 i,result;
 for(i=0;i<3;i++) {
  Child* child=actor->children[i];
  values[i]=child->entries[child->index];
 }
 for(i=1;i<3;i++) if(values[0]!=values[i]) break;
 if(i>=3) result=values[0];
 else result=-1;
 return result;
}
