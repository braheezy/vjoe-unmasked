#include "fn_8013F024.h"
void fn_8013F024(Event *event) {
    Lookup *object;
    if (event->toggle != 0) {
        object = fn_8011C894(0x4e);
        object->flags &= ~4u;
        object = fn_8011C894(0x142);
        object->flags &= ~4u;
        object = fn_8011C894(0x244);
        object->flags &= ~4u;
    } else {
        object = fn_8011C894(0x4e);
        object->flags |= 4;
        object = fn_8011C894(0x142);
        object->flags |= 4;
        object = fn_8011C894(0x244);
        object->flags |= 4;
    }
    event->timer += 1.0f;
    if ((int)event->timer > 1) {
        event->timer = 0.0f;
        event->toggle = 1 - event->toggle;
    }
}
