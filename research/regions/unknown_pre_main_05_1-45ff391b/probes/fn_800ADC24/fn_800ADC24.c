#include "fn_800ADC24.h"
int fn_800ADC24(void* actor) {
    if(U(lbl_803381B0,0xa70)&0x8000) { fn_800FE8C0(actor,1,0); return 1; }
    if(U(actor,0x178)&0x100) { fn_800FE8C0(actor,1,0x10); return 1; }
    return 0;
}
