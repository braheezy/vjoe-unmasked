#include "fn_800232C4.h"
void fn_800232C4(Actor *actor)
{
    if (actor->active) {
        if (fn_800A1BEC(30))
            fn_800FE8C0(actor, 1, 0);
        else {
            if (actor->alternating)
                fn_800FE8C0(actor, 1, 5);
            else
                fn_800FE8C0(actor, 1, 4);
            actor->alternating = (actor->alternating + 1) & 1;
        }
    } else
        fn_800FE8C0(actor, 1, 0);
}
