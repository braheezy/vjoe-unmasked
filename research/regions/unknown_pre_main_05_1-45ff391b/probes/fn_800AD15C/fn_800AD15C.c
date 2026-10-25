#include "fn_800AD15C.h"

void fn_800AD15C(ActorA8Partial* actor) {
    u32* bits=(u32*)(lbl_803381B0+0x144);
    actor->flags=(actor->flags&~0x300)|0x10100000;
    if (*((u32*)((u8*)bits + ((actor->subtype>>5)<<2))) & (0x80000000u >> (actor->subtype&31))) {
        actor->heading_copy=0.0f;
        actor->heading=0.0f;
    } else {
        actor->heading_copy=3.1415927410125732f;
        actor->heading=3.1415927410125732f;
    }
    actor->major=1;
}
