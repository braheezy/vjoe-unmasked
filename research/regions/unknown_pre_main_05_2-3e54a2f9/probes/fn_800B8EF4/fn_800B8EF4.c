#include "fn_800B8EF4.h"
void fn_800B8EF4(void* actor) {
    u8* context=lbl_803381B0;
    u8* target=lbl_802C6280;
    F(actor,0x100)=F(context,0x52478);
    if(H(context,0x52430)==0) B(actor,0x15b)=0;
    if(B(actor,0x15b)==0) {
        if(F(actor,0x64)>F(actor,0x2e0)) F(actor,0x64)=F(actor,0x260)=F(actor,0x2e0);
        if(!(U(target,0x7a8)&0x10)) U(actor,0x8c)|=0x8000;
        else U(actor,0x8c)&=~0x8000;
        if(!(U(lbl_803381B0,0xa80)&0x2000)) lbl_8021EB54[B(actor,0x90)](actor);
        else B(actor,0x830)=0;
        if(U(actor,0x7a8)&1) F(actor,0x60)=0.0f;
    } else if(B(actor,0x15b)==2) fn_800A28EC(actor,0);
    if(I(actor,0x7a8)<0) fn_800A402C(actor);
    else {
        if(!(U(actor,0x7a8)&0x10)) {
            fn_800DD9A0(actor,lbl_8021EBFC);fn_800DD9A0(actor,lbl_8021EC34);
            fn_800DD9A0(actor,lbl_8021EC6C);fn_800DD9A0(actor,lbl_8021ECA4);
            fn_800DD9A0(actor,lbl_8021ECDC);fn_800DD9A0(actor,lbl_8021ED14);
            fn_800DD9A0(actor,lbl_8021ED4C);fn_800DD9A0(actor,lbl_8021ED84);
        }
        fn_800DD4C4(actor);
    }
}
