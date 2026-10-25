#include "fn_800B7880.h"
void fn_800B7880(void* actor) {
    u8* contact=(u8*)actor+0x5e8;
    if(S(contact,0x102)) {
        u32 flags=U(P(contact,0xc0),0x38);
        if(flags&0x880) fn_800FE8C0(actor,2,7);
        else if(flags&0x40) fn_800FE8C0(actor,2,6);
        else if(flags&0x10) fn_800FE8C0(actor,2,5);
        else fn_800FE8C0(actor,2,4);
    }
}
