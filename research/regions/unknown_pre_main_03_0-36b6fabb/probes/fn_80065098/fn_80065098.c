#include "fn_80065098.h"

void fn_80065098(void *a) {
    void *target = lbl_802C6280;
    B(a,0x830)=0;
    fn_800A3F44(a,1);
    fn_800FA450(target,1);
    fn_800FE8C0(a,1,0);
    if (U(a,0xa14)&0x08000000) {
        U(a,0xa14)&=~0x08000000;
        fn_800FE8C0(a,1,6);
    } else fn_8019D960(a);
}
