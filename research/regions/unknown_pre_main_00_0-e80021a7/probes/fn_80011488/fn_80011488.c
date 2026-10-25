#include "fn_80011488.h"

void fn_80011488(Actor *actor)
{
    switch (actor->stage) {
    case 0:
        if (actor->kind == 8 || actor->kind == 0x81)
            fn_800E348C(actor, 0x44, 0, 1, 4);
        else
            fn_800E348C(actor, 8, 0, 1, 4);
        actor->stage++;
    case 1:
        fn_800E36CC(actor);
    }
}
