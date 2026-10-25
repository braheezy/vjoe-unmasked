#include "fn_800B5BF0.h"
void fn_800B5BF0(void* actor) {
    if(H(lbl_803381B0,0x52430)==0) B(actor,0x15b)=0;
    if(B(actor,0x15b)==0) {
        if(!(U(lbl_803381B0,0xa80)&0x2000)) lbl_8021E6B4[B(actor,0x90)](actor);
        else B(actor,0x830)=0;
    } else if(B(actor,0x15b)==2) fn_800A28EC(actor,0);
    if(I(actor,0x7a8)<0) fn_800A402C(actor);
}
