#include "fn_801A3C94.h"
void fn_801A3C94(Menu *menu) {
 if(lbl_803381B0->flags & 4) menu->sprite1->resource=0x39F;
 else menu->sprite1->resource=0x39E;
 if(menu->selection==0) {
  menu->sprite0->red=255.0f;
  menu->sprite0->green=255.0f;
  menu->sprite0->blue=255.0f;
  menu->sprite1->red=80.0f;
  menu->sprite1->green=80.0f;
  menu->sprite1->blue=80.0f;
  menu->sprite2->resource=0x3A0;
 } else if(menu->selection==1) {
  menu->sprite0->red=80.0f;
  menu->sprite0->green=80.0f;
  menu->sprite0->blue=80.0f;
  menu->sprite1->red=255.0f;
  menu->sprite1->green=255.0f;
  menu->sprite1->blue=255.0f;
  menu->sprite2->resource=0x3A0;
 } else if(menu->selection==2) {
  menu->sprite0->red=80.0f;
  menu->sprite0->green=80.0f;
  menu->sprite0->blue=80.0f;
  menu->sprite1->red=80.0f;
  menu->sprite1->green=80.0f;
  menu->sprite1->blue=80.0f;
  menu->sprite2->resource=0x3A1;
 }
}
