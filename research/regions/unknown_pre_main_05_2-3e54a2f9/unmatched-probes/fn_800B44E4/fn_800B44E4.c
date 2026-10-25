#include "fn_800B44E4.h"
void fn_800B44E4(void* actor) {
    if(U(actor,0x8c)&0x10) U(actor,0x8c)=(U(actor,0x8c)|0x9700)&~0x10;
    if(!(U(actor,0x8c)&0x8000)) U(actor,0x8c)|=0x8000;
    if(B(actor,0x1041)==1) fn_800B33B8(actor);
    F(actor,0x7dc)=0.0f;
    fn_800A1B68(actor);
    U(actor,0x7a8)&=~0x100;
    U(actor,0x7a8)&=~0x20;
    U(actor,0x168)=U(P(lbl_803381B0,0x5ac),0xc);
    lbl_8021E524[B(actor,0x91)](actor);
}
