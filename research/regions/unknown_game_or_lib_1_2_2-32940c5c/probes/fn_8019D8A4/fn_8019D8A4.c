#include "fn_8019D8A4.h"
void fn_8019D8A4(Vec *position) {
 if(position->x<0.0f) position->x=0.0f;
 if(position->x>(float)lbl_803381B0->width) position->x=(float)lbl_803381B0->width;
 if(position->y<0.0f) position->y=0.0f;
 if(position->y>(float)lbl_803381B0->height) position->y=(float)lbl_803381B0->height;
}
