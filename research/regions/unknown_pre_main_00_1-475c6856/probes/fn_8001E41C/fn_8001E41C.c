#include "fn_8001E41C.h"

void fn_8001E41C(ActorByte *actor)
{
    lbl_802149CC[actor[0x91]](actor);
    F32(actor, 0x7dc) -= 1.0f;
    if (F32(actor, 0x7dc) < 0.0f) {
        fn_800A1B68(actor);
        F32(actor, 0x7dc) = 0.0f;
        U32(actor, 0x7a8) &= ~0x100u;
    }
}
