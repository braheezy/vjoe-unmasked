#include "fn_800276F8.h"
void fn_800276F8(ActorByte *actor)
{
    lbl_80214FC4[actor[0x91]](actor);
    F32(actor,0x7dc) -= 1.0f;
    if (F32(actor,0x7dc) <= 0.0f) {
        fn_800A1B68(actor);
        F32(actor,0x7dc) = 0.0f;
        U32(actor,0x7a8) &= ~0x100u;
    }
}
