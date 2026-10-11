#include "fn_80088610.h"

void fn_80088610(void* actor) {
    u8 state;
    u8* context=lbl_803381B0;
    F(actor,0x100)=F(context,0x52478);
    if(HU(context,0x52430)==0) B(actor,0x15b)=0;
    state=B(actor,0x15b);
    if(state==0) {
        if((U(lbl_803381B0,0xa80)&0x2000)==0) lbl_8021B9D0[B(actor,0x90)](actor);
        else B(actor,0x830)=state;
        F(actor,0x60)=0.0f;
    } else if(state==2) fn_800A28EC(actor,0);
    if((s32)U(actor,0x7a8)<0) fn_800A402C(actor);
    else {
        if((U(actor,0x7a8)&0x10)==0) {
            fn_800DD9A0(actor,lbl_8021B9FC);
            fn_800DD9A0(actor,lbl_8021BA34);
        }
        fn_800DD4C4(actor);
    }
}
