#include "fn_8006FD88.h"

void fn_8006FD88(void *a) {
    if (!HU(lbl_803381B0,0x52430)) B(a,0x15b)=0;
    if (!B(a,0x15b)) lbl_80219544[B(a,0x90)](a);
    else if (B(a,0x15b)==2) fn_800A28EC(a,0);
    if ((int)U(a,0x7a8)<0) fn_8019C5C0(a);
    else fn_800DD4C4(a);
}
