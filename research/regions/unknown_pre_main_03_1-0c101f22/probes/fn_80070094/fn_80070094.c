#include "fn_80070094.h"

void fn_80070094(void *a) {
    if (!HU(lbl_803381B0,0x52430)) B(a,0x15b)=0;
    if (!B(a,0x15b)) lbl_80219598[B(a,0x90)](a);
    else if (B(a,0x15b)==2) fn_800A28EC(a,0);
    if ((int)U(a,0x7a8)<0) fn_8019C5C0(a);
}
