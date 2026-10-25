#include "fn_800B2618.h"
void fn_800B2618(void* actor) {
    float step=F(lbl_803381B0,0x52484);
    switch(B(actor,0x92)) {
    case 0:
        fn_800A42C4(actor,4,0,0,3);
        B(actor,0x7e7)=1;
        U(actor,0x7e8)=0x80000101;
        if(F(actor,0x70)<=1.5707963705062866f) U(actor,0x7e8)=0x82000101;
        else U(actor,0x7e8)=0x81000101;
        F(actor,0x7ec)=9.0f;
        B(actor,0x92)++;
    case 1:
        fn_800E36CC(actor);
        if(F(actor,0x7ec)>0.0f) F(actor,0x7ec)=step*1.4f+F(actor,0x7ec);
        else {
            B(actor,0x7e7)=1;
            U(actor,0x7a8)|=0x20;
            fn_800FE8C0(actor,1,1);
        }
    }
}
