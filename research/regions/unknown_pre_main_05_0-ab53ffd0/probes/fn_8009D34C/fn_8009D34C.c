#include "fn_8009D34C.h"
void fn_8009D34C(void* actor) {
    u8* contact=(u8*)actor+0x5e8;
    void* other=P(contact,0xc0);
    if(B(actor,0x90)!=3 && B(actor,0x95)!=4 && H(contact,0x102)) {
        if(B(actor,0x830)!=255) {
            if(B(actor,0x95)<=1) {
                if(U(other,0x38)&0x10000000) fn_800A270C(actor,50);
            } else if(U(other,0x5c)&3) fn_800A270C(actor,50);
        }
        if(H(actor,0xfac)<=0) fn_800FE8C0(actor,3,0);
    }
}
