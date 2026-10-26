#include "fn_80117E48.h"
void *fn_80117E48(int id) {
 int i=0;
 Resource *r=lbl_803381B0->objects;
 int count=lbl_8023AEA4[lbl_803381B0->stage][lbl_803381B0->room]->count2;
 for(;i<count;i++,r++) if(r->id==id) return r->value;
 return 0;
}
