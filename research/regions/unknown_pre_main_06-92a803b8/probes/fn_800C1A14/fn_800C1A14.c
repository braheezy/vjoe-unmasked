#include "fn_800C1A14.h"
void fn_800C1A14(void* actor) {
    void** links=P(actor,0x78c);
    lbl_8021F5E8[B(actor,0x90)](actor);
    if ((int)U(actor,0x7a8)<0) {
        fn_8019CBF4(links[0]);
        fn_8019CBF4(links[1]);
        fn_800A402C(actor);
    } else fn_800DD4C4(actor);
}
