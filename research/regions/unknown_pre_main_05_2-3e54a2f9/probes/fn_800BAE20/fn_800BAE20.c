#include "fn_800BAE20.h"
void fn_800BAE20(void* actor) {
    u16 gate=H(lbl_803381B0,0x52430);
    lbl_80338178=F(lbl_803381B0,0x52484);
    if(gate==0) B(actor,0x15b)=0;
    if(B(actor,0x15b)==0) lbl_8021EF7C[B(actor,0x90)](actor);
    else if(B(actor,0x15b)==2) fn_800A28EC(actor,0);
    if(I(actor,0x7a8)<0) fn_800A402C(actor);
    else { fn_800A3EB0(actor); fn_800DD4C4(actor); }
}
