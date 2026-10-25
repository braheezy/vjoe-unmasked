#include "fn_800BF258.h"
void fn_800BF258(void* actor) {
    if(H(lbl_803381B0,0x52430)==0) B(actor,0x15b)=0;
    if(B(actor,0x15b)==0) {
        if(!(U(lbl_803381B0,0xa80)&0x2000)) lbl_8021F264[B(actor,0x90)](actor);
        else B(actor,0x830)=0;
    } else if(B(actor,0x15b)==2) fn_800A28EC(actor,0);
    if(I(actor,0x7a8)<0) fn_800A402C(actor);
    else {
        if(!(U(actor,0x7a8)&0x10)) {
            fn_800DD9A0(actor,lbl_8021F294);fn_800DD9A0(actor,lbl_8021F2CC);
            fn_800DD9A0(actor,lbl_8021F304);fn_800DD9A0(actor,lbl_8021F33C);
            fn_800DD9A0(actor,lbl_8021F374);fn_800DD9A0(actor,lbl_8021F3AC);
        }
        fn_800DD4C4(actor);
    }
}
