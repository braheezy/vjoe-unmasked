#include "fn_800AA73C.h"
void fn_800AA73C(void* actor) {
    void* contact=(u8*)actor+0x5e8;
    if(B(actor,0x830)!=255 && H(contact,0x102)) {
        int damage=60;
        if(B(actor,0x95)<=1) damage=80;
        if(U(P(contact,0xc0),0x38)&0x200) damage-=10;
        fn_800A270C(actor,damage);
        B(actor,0x830)=0;
        if(H(actor,0xfac)<=0) fn_800FE8C0(actor,3,0);
        else {
            if(B(actor,0x95)<=1) {
                if(H(actor,0xfac)<=749) {
                    if(B(actor,0xfa8)==2) {
                        B(actor,0x90)=B(actor,0xfa8); B(actor,0x91)=B(actor,0xfa9); B(actor,0x92)=B(actor,0xfaa); B(actor,0x93)=B(actor,0xfab);
                    } else fn_800FE8C0(actor,1,2);
                } else {
                    B(actor,0x90)=B(actor,0xfa8); B(actor,0x91)=B(actor,0xfa9); B(actor,0x92)=B(actor,0xfaa); B(actor,0x93)=B(actor,0xfab);
                }
            } else {
                if(H(actor,0xfac)<=749) {
                    if(B(actor,0xfa8)==2) {
                        B(actor,0x90)=B(actor,0xfa8); B(actor,0x91)=B(actor,0xfa9); B(actor,0x92)=B(actor,0xfaa); B(actor,0x93)=B(actor,0xfab);
                    } else fn_800FE8C0(actor,1,2);
                } else {
                    B(actor,0x90)=B(actor,0xfa8); B(actor,0x91)=B(actor,0xfa9); B(actor,0x92)=B(actor,0xfaa); B(actor,0x93)=B(actor,0xfab);
                }
            }
        }
    }
}
