#include "fn_800A7BA0.h"
void fn_800A7BA0(void* actor) {
    fn_800A3E34(actor,30000,1,0,0,0);
    U(actor,0x8c)&=~0x700;
    U(actor,0x8c)&=~0x3000;
    U(actor,0x8c)|=0x10000;
    B(actor,0x90)++;
    U(actor,0x8c)&=~4;
}
