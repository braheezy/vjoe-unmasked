#include "fn_8009F844.h"
void* fn_8009F844(int kind) {
    s16 i;
    for(i=0;i<U(lbl_803381B0,0x38);i++) {
        void* actor=(u8*)P(lbl_803381B0,4)+i*0x1270;
        if((U(actor,0x8c)&1) && B(actor,0x94)==kind) return actor;
    }
    return 0;
}
