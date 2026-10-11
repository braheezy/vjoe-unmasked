#include "fn_80089CA0.h"

void fn_80089CA0(void* actor) {
    if(B(actor,0x95)) {
        void* effect;
        fn_800DD9A0(actor,lbl_8021BC28);
        fn_800DD9A0(actor,lbl_8021BC60);
        fn_80129E1C(actor,0,0);
        F(actor,0x6c)=-1.5707963705062866f;
        effect=fn_800C503C(0x11f,0,P(actor,0x84),0);
        if(effect) {
            fn_800EA618((u8*)effect+0x258,actor,0);
            U(effect,0x10c)=0x1040100;
            F(effect,0x48)=40.0f;
            F(effect,0x98)=3.5f;
            H(effect,0xd4)=-1;
        }
        P(actor,0xfe4)=effect;
    } else U(actor,0x7a8)|=0x10;
    if(B(actor,0x95)==2) {
        B(actor,0x277)=100;
        U(actor,0x8c)=(U(actor,0x8c)&~0x700)|0x10;
    }
    H(actor,0x2ca)=2;
    fn_800FE8C0(actor,1,B(actor,0x95));
}
