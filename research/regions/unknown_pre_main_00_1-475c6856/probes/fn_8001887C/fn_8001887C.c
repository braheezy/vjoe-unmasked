#include "fn_8001887C.h"

void fn_8001887C(ActorByte *actor)
{
    float vector[3];
    switch (actor[0x92]) {
    case 0:
        actor[0x7d4] = 1;
        if (U32(actor, 0x7a8) & 0x200)
            fn_80012538(actor);
        fn_800E348C(actor, 0x3a, 0, 0, 0);
        if (actor[0x94] == 0x14)
            fn_80129E1C(actor, 0x39, 0);
        else
            fn_80129E1C(actor, 5, 0);
        if (actor[0x1041] == 1) {
            fn_800A2464(actor);
            fn_80129D10(0, 0x40);
        }
        U32(actor, 0x8c) |= 0x8000;
        vector[1] = F32(actor, 0x7c) * lbl_801F7920[0];
        vector[0] = lbl_801F791C[0];
        vector[2] = lbl_801F791C[0];
        fn_800A0C40(actor, vector, 1, lbl_801F7924[0]);
        actor[0x92]++;
    case 1:
        fn_80018DA8(actor);
        if (!(U32(lbl_803381B0, 0xaa4) & 0x40000000) && actor[0x1041] == 1)
            fn_80129D10(0, 0x40);
        if (fn_800E36CC(actor))
            fn_800FE8C0(actor, 1, 7);
        break;
    }
}
