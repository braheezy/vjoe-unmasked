#include "fn_80012724.h"
void fn_80012724(Actor *actor)
{
    int i;
    actor->flags &= ~0x200u;
    actor->counter = 0;
    fn_801208B0(actor->sound);
    actor->sound = 0;
    for (i=0; i<32; i++) {
        if (actor->effects[i]) {
            actor->effects[i]->parameter = 0.95f;
            actor->effects[i] = 0;
        }
    }
}
