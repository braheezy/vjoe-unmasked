#include "fn_800733FC.h"

void fn_800733FC(void *a) {
    U(a,0x8c)=(U(a,0x8c)|0x7b707)&~0x700;
    B(a,0x830)=0;
    U(a,0x7a8)=1;
    H(a,0xfac)=20000;
    F(a,0x2e8)=10000.0f;
    fn_800DD9A0(a,lbl_802199C0);
    fn_800DD9A0(a,lbl_802199F8);
    H(a,0x7f6)=0;
    H(a,0x7f4)=0;
    B(a,0x90)++;
}
