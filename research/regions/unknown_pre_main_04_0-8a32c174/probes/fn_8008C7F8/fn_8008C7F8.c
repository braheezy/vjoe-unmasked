#include "fn_8008C7F8.h"

void fn_8008C7F8(void* actor) {
    F(actor,0x2e8)=10000.0f;
    U(actor,0x8c)=(U(actor,0x8c)&~0x700)|0x10;
    fn_800DD9A0(actor,lbl_8021BDC4);
    fn_801A8D30(actor,1.6f);
    F(actor,0x7cc)=F(actor,0x7c8)=F(actor,0x7c4)=1.0f;
    F(actor,0x80)=F(actor,0x7c)=F(actor,0x78)=0.3f;
    F(actor,0xb0)=180.0f;
    H(actor,0xfac)=4000;
    F(actor,0x70)=0.0f;
    F(actor,0x9d4)=360.0f;
    fn_800FE8C0(actor,1,1);
}
