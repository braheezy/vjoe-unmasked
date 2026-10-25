#include "fn_800CEB24.h"
void fn_800CEB24(void* effect) {
    if (U(lbl_803381B0,0xaa4)&0x40000000) U(effect,0xd0)&=~0x1000;
    else U(effect,0xd0)|=1;
    if ((U(lbl_803381B0,0xa70)&0x08000010)==0x08000000) U(effect,0xd0)&=~0x1000;
    F(effect,0xb4)*=F(effect,0xc4);
}
