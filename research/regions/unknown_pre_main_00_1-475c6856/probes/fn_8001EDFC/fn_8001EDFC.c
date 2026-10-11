#include "fn_8001EDFC.h"

void fn_8001EDFC(ActorByte *actor)
{
    ActorByte *player = lbl_802C6280;
    ActorByte *contact = actor + 0x5e8;
    ActorByte *hit;
    ActorByte *context;
    if (actor[0x90] == 3)
        return;
    if (S16(actor, 0x1050) > 0) {
        if (S16(contact, 0x102) == 0)
            return;
        hit = PTR(contact, 0xc0);
        if ((U32(hit, 0x38) & 0x100200) == 0x100000) {
            fn_800FE8C0(actor, 2, 2);
            fn_800A270C(actor, 100);
            return;
        }
        context = lbl_803381B0;
        if ((U32(context, 0xaa4) & 0x40000000) &&
            context[0x52453] && (U32(actor, 0x7a8) & 0x1000)) {
            fn_800FA450(player, 3);
            fn_800FE8C0(actor, 2, 2);
            fn_800A270C(actor, 50);
            return;
        }
        if (actor[0x105d] == 1) {
            fn_800A270C(actor, 100);
            if (S16(actor, 0xfac) <= 0)
                fn_800FE8C0(actor, 6, 0);
            return;
        }
        if (actor[0x1041] == 1)
            fn_800FE8C0(actor, 1, 2);
    } else {
        context = lbl_803381B0;
        if (U16(context, 0x5246e) & 0x8000) {
            U16(actor, 0xfac) += U16(context, 0x5246e);
            U16(context, 0x5246e) = 0;
            if (S16(actor, 0xfac) <= 0) {
                fn_800FE8C0(actor, 6, 0);
                return;
            }
        }
        if (S16(contact, 0x102) == 0)
            return;
        hit = PTR(contact, 0xc0);
        U32(actor, 0x7a8) &= ~0x100u;
        if ((U32(hit, 0x38) & 0x800) || actor[0x7d7]) {
            fn_800FE8C0(actor, 2, 2);
            if ((U32(hit, 0x38) & 0x100200) == 0x100000)
                fn_800A270C(actor, 50);
            else
                fn_800A270C(actor, 10);
        } else {
            fn_800FE8C0(actor, 2, 0);
            fn_800A270C(actor, 10);
        }
        if (S16(actor, 0xfac) <= 0)
            fn_800FE8C0(actor, 6, 0);
    }
}
