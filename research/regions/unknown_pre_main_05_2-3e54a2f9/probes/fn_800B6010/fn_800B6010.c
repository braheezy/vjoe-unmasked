#include "fn_800B6010.h"
void fn_800B6010(void* actor) {
    if(S(actor,0x6ea)) {
        fn_800A270C(actor,100);
        if(S(actor,0xfac)<=0) fn_800FE8C0(actor,3,0);
    }
}
