#include "fn_800A270C.h"
void fn_800A270C(void* actor,int amount) {
    void* player=lbl_802C6280;
    void* contact=(u8*)actor+0x5e8;
    if(H(contact,0x102)) {
        int damage=fn_800A28B8((W(actor,0x1058)*amount)/100);
        if(B(lbl_803381B0,0x160)==6) damage-=damage/4;
        if(B(lbl_803381B0,0x5244e)>1) damage+=damage/2;
        if(U(actor,0x7a8)&0x100) {
            if(U(lbl_803381B0,0xaa4)&0x40000000) damage*=3;
            else damage*=2;
        } else if(B(lbl_803381B0,0x5245a)) {
            unsigned i, multiplier=1;
            for(i=0;i<H(contact,0x102);i++) {
                void* other=P(contact,0xc0+i*4);
                if(U(other,0x38)&0x10) multiplier=3;
                if(U(other,0x38)&0x20) multiplier=3;
            }
            damage*=multiplier;
        }
        if(B(actor,0x90)==2 && (B(actor,0x91)==4 || B(actor,0x91)==6 || B(actor,0x91)==5)) damage*=2;
        W(actor,0xfac)-=damage;
        W(actor,0x1056)+=damage;
        W(actor,0x1054)+=damage;
        if(P(player,0xfa8)==actor) B(player,0x28fe)=10;
    }
}
