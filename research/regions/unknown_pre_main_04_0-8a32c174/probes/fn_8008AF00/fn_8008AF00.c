#include "fn_8008AF00.h"

void fn_8008AF00(void* actor) {
    U(actor,0x8c)=(U(actor,0x8c)&~0x700)|0x10100000;
    fn_800DD9A0(actor,lbl_8021BCC0);
    H(actor,0xfac)=1000;
    F(actor,0x9dc)=300.0f;
    if(B(actor,0x95)==1) B(actor,0x91)=4;
    B(actor,0x90)=1;
    F(actor,0xa4)=1.0f;
}
