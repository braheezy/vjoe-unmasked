#include "fn_8013A550.h"

void fn_8013A550(void *unused)
{
    Actor *actor = lbl_803381B0->head;
    while (actor) {
        if (actor->kind == 0x10) {
            actor->state = 6;
            if (actor->flags >= 0) fn_8013B9D0(actor);
        }
        actor = actor->next;
    }
}
