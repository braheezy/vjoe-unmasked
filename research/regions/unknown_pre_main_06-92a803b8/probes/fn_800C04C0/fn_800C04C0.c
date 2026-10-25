#include "fn_800C04C0.h"
void fn_800C04C0(void* actor) {
    lbl_8021F4C4[B(actor,0x90)](actor);
    fn_801C8398((u8*)actor+0x220);
    F(actor,0x22c)=F(actor,0xc);
    F(actor,0x23c)=F(actor,0x1c);
    F(actor,0x24c)=F(actor,0x2c);
    if ((int)U(actor,0x7a8)<0) fn_800A402C(actor);
}
