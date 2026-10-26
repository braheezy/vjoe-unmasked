#include "fn_8012DB98.h"

void fn_8012DB98(Event *event)
{
    Actor *actor = &lbl_802C6280;
    switch (event->actor_phase) {
    case 0:
        fn_800F93A4(actor, 0x74, 0, 1, 10);
        event->timer = 60;
        event->actor_phase++;
        break;
    case 1:
        if (--event->timer < 0) {
            fn_800F93A4(actor, 0x77, 0, 1, 10);
            event->actor_phase++;
        }
        break;
    case 2:
        if (event->resource_phase > 1) {
            fn_800F93A4(actor, 0, 0, 1, 240);
            actor->channel104 = 1.0f;
            event->actor_phase++;
        }
        break;
    }
}
