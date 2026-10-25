#include "fn_80028980.h"
void fn_80028980(ActorByte *actor)
{
    lbl_80215618[actor[0x91]](actor);
    if (S16(actor,0xfac) < 1333) {
        if (S16(actor,0x9b4) != 2) {
            S16(actor,0x9b4) = 2;
            S16(actor,0x9b6) = 0;
        }
    } else if (S16(actor,0xfac) < 2666) {
        if (S16(actor,0x9b4) != 1) {
            S16(actor,0x9b4) = 1;
            S16(actor,0x9b6) = 0;
        }
    } else S16(actor,0x9b4) = 0;
}
