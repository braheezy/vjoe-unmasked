#include "fn_8001EB18.h"

void fn_8001EB18(ActionActor *actor, int action)
{
    actor->reset = 0;
    if (actor->active) {
        if ((unsigned int)(action - 6) <= 1) {
            if (actor->sequence67)
                fn_800FE8C0(actor, 1, 7);
            else
                fn_800FE8C0(actor, 1, 6);
            actor->sequence67 = (actor->sequence67 + 1) & 1;
        } else if (action == 5) {
            if (actor->sequence5 > 2) {
                actor->sequence5 = 0;
                fn_800FE8C0(actor, 1, 4);
            } else
                fn_800FE8C0(actor, 1, 5);
        } else
            fn_800FE8C0(actor, 1, action);
    } else {
        if ((unsigned int)(action - 3) <= 1)
            fn_800FE8D8(actor, 1, 2, 0, 2);
        else
            fn_800FE8C0(actor, 1, 11);
    }
}
