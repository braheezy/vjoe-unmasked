#include "fn_800F3D74.h"
void fn_800F3D74(Object *obj) {
 short i;
 if(obj->variant==0) return;
 if(obj->flags&16) {
  for(i=0;i<3;i++) {
   if(obj->children[i]) {
    obj->children[i]->flags|=16;
    obj->children[i]->parameter=obj->parameter;
    { Object *child=obj->children[i];
      float scale=obj->scaleX;
      child->scaleZ=scale;
      child->scaleY=scale;
      child->scaleX=scale;
    }
   }
  }
 } else {
  for(i=0;i<3;i++) obj->children[i]->flags&=~16;
 }
}
