#include "fn_80018CF0.h"

void fn_80018CF0(ActorFlags *actor, int first, int second)
{
    if (actor->type == 8 || actor->type == 0x81)
        return;
    if (actor->type == 0x14) {
        fn_8005D564(actor);
        return;
    }
    if (second == 2)
        actor->flags &= ~0x03000000u;
    else if (second == 0)
        actor->flags = (actor->flags | 0x02000000u) & ~0x01000000u;
    else
        actor->flags = (actor->flags & ~0x02000000u) | 0x01000000u;
    if (first == 2)
        actor->flags &= ~0x00c00000u;
    else if (first == 0)
        actor->flags = (actor->flags | 0x00800000u) & ~0x00400000u;
    else
        actor->flags = (actor->flags & ~0x00800000u) | 0x00400000u;
}
