#include "fn_80085620.h"

void fn_80085620(void* actor) {
    u16 mode=HU(lbl_803381B0,0x52430);
    lbl_80338130=F(lbl_803381B0,0x52484);
    if(mode==0) B(actor,0x15b)=0;
    if(B(actor,0x15b)==0) lbl_8021B6A8[B(actor,0x90)](actor);
    else if(B(actor,0x15b)==2) fn_800A28EC(actor,0);
    if((s32)U(actor,0x7a8)<0) {
        fn_8019C7CC(P(actor,0x1060));
        fn_800A402C(actor);
    } else {
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}
