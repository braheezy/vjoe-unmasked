#include "fn_8008131C.h"

void fn_8008131C(void* actor) {
    u16 mode=HU(lbl_803381B0,0x52430);
    lbl_80338128=F(lbl_803381B0,0x52484);
    if(mode==0) B(actor,0x15b)=0;
    if(B(actor,0x15b)==0) lbl_8021AE54[B(actor,0x90)](actor);
    else if(B(actor,0x15b)==2) fn_800A28EC(actor,0);
    if((s32)U(actor,0x7a8)<0) fn_800A402C(actor);
    else {
        fn_800A3E60(actor,lbl_8021AAD4,1);
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}
