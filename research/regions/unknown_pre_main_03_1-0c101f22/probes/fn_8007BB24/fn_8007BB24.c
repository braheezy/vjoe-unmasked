#include "fn_8007BB24.h"
void fn_8007BB24(void *a) {
    u8 *target=lbl_802C6280;
    if (H(a,0x6ea)) {
        float delta=F(target,0x18c)-F(a,0x18c);
        if (delta<0.0f) delta=-delta;
        if ((double)(float)delta<=150.0) {
            H(a,0xfac)-=101;
            if (H(a,0xfac)<0) fn_800FE8C0(a,3,0);
            else fn_800FE8C0(a,1,0);
        }
    }
}
