#include "fn_800B58B0.h"
void fn_800B58B0(void) {
    void* actor=P(lbl_803381B0,0xc78);
    while(actor) {
        if(B(actor,0x94)==0xa2 && (U(actor,0x8c)&1)) U(actor,0x7a8)|=0x80000000;
        actor=P(actor,0x784);
    }
}
