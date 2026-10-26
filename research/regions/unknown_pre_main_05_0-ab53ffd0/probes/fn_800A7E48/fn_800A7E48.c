#include "fn_800A7E48.h"
void fn_800A7E48(void* actor) {
    void* contact=(u8*)actor+0x5e8;
    if(B(actor,0x90)!=3 && B(actor,0x90)!=5 && !fn_800A7EF8(actor) && B(actor,0x830)!=255 && H(contact,0x102)) {
        fn_800A270C(actor,10);
        W(lbl_803381B0,0x5246e)+=W(actor,0xfac);
        if(H(actor,0xfac)<0) {
            fn_800FE8C0(actor,3,0);
            U(actor,0x7a8)|=0x10;
        }
    }
}
