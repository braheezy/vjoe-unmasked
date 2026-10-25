#include "fn_800C0264.h"
void fn_800C0264(void* actor) {
    U(actor,0x7a8)|=0x10;
    if(B(actor,0x95)==1) fn_800FE8C0(actor,3,0);
    else fn_800FE8C0(actor,1,2);
}
