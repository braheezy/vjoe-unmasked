#include "fn_8008ACEC.h"
void fn_8008ACEC(void* actor) {
    Vec delta;
    lbl_8021BCB4[B(actor,0x91)](actor);
    delta.x=F(actor,0x60)-F(actor,0x25c);
    delta.y=F(actor,0x64)-F(actor,0x260);
    delta.z=F(actor,0x68)-F(actor,0x264);
    fn_800E9730(P(actor,0x304),&delta,1,1);
}
