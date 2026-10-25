#include "fn_8002E4B0.h"
void fn_8002E4B0(ActorByte *actor)
{
    F32(actor,0x2e8) = 650.0f;
    if (U16(actor,0x9b6) & 1) actor[0x830] = 255;
    lbl_80215864[actor[0x91]](actor);
    if (lbl_802C738C[0] <= 0 && (U16(actor,0x9b6) & 1)) {
        fn_800DD9A0(actor,lbl_802161FC);
        fn_800DD9A0(actor,lbl_8021618C);
        fn_800DD9A0(actor,lbl_802161C4);
        fn_800DD9A0(actor,lbl_802161FC);
        fn_800DD9A0(actor,lbl_80216234);
        fn_800DD9A0(actor,lbl_8021626C);
    }
    if (S16(actor,0xfac) < 1500) U16(actor,0x9ba) = 2;
    else if (S16(actor,0xfac) < 4000) U16(actor,0x9ba) = 1;
    else U16(actor,0x9ba) = 0;
}
