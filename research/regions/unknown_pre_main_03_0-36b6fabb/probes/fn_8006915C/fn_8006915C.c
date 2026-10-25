#include "fn_8006915C.h"

void fn_8006915C(void *a) {
    Vec delta;
    lbl_80218924[B(a,0x91)](a);
    F(a,0xa04) -= lbl_80338110;
    if (F(a,0xa04)<=1.1920928955078125e-7f) F(a,0xa04)=0.0f;
    delta.x=F(a,0x60)-F(a,0x25c);
    delta.y=F(a,0x64)-F(a,0x260);
    delta.z=F(a,0x68)-F(a,0x264);
    fn_800E9730(P(a,0x304),&delta,1,0);
    fn_8019D93C(a);
}
