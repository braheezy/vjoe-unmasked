#include "fn_800BBE50.h"
void fn_800BBE50(void* actor) {
    U(actor,0x8c)&=~0x700;
    U(actor,0x7a8)|=0x20;
    H(actor,0xfac)=1;
    U(actor,0x2c4)|=0x40000;
    if(B(actor,0x95)==0) fn_800FE8C0(actor,1,0);
    else fn_800FE8C0(actor,1,2);
}
