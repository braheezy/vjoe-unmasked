#include "fn_800AC5D4.h"
void fn_800AC5D4(void* actor) {
    u8* context=lbl_803381B0;
    F(actor,0x100)=F(context,0x52478);
    if (!*(u16*)(context+0x52430)) B(actor,0x15b)=0;
    if (!B(actor,0x15b)) {
        if (F(actor,0x64)>F(actor,0x2e0)) { F(actor,0x260)=F(actor,0x2e0); F(actor,0x64)=F(actor,0x2e0); }
        if (!(U(lbl_803381B0,0xa80)&0x2000)) lbl_8021E258[B(actor,0x90)](actor);
        else B(actor,0x830)=0;
        if (U(actor,0x7a8)&1) F(actor,0x60)=0.0f;
    } else if(B(actor,0x15b)==2) fn_800A28EC(actor,0);
    if ((int)U(actor,0x7a8)<0) fn_800A402C(actor);
    else fn_800DD4C4(actor);
}
