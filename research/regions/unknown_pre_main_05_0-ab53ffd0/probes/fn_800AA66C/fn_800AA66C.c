#include "fn_800AA66C.h"
void fn_800AA66C(void* actor) {
    if(!W(lbl_803381B0,0x52430)) B(actor,0x15b)=0;
    if(!B(actor,0x15b)) {
        lbl_8021E0E8[B(actor,0x90)](actor);
        if(U(actor,0x7a8)&1) F(actor,0x60)=0.0f;
    } else if(B(actor,0x15b)==2) fn_800A28EC(actor,0);
    if(!(U(actor,0x7a8)&0x10)) {
        fn_800DD9A0(actor,lbl_8021E1E8);fn_800DD9A0(actor,lbl_8021E1B0);
    }
    fn_800DD4C4(actor);
}
