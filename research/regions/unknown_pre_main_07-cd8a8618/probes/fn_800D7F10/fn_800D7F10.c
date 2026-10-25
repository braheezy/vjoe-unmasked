#include "fn_800D7F10.h"
void fn_800D7F10(int slot) {
 Route* route=*(Route**)(lbl_803381B0+0xc90);
 short i=0;
 route->points=(Waypoint*)((u8*)route+0x14);
 while(i<route->count) {
  route->points[i].flag1=0;
  route->points[i].flag0=0;
  i++;
 }
 fn_80006DD8(route->samples);
 lbl_8026E910[slot]=fn_800D8108();
}
