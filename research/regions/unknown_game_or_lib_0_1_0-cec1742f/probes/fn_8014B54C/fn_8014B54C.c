#include "fn_8014B54C.h"
void fn_8014B54C(Event *event) {
    Actor *first = event->actor0;
    Actor *second = event->actor1;
    switch (event->phase) {
    case 0:
        first->node->flags |= 0x04000000;
        second->node->flags |= 0x04000000;
        fn_8018A744(event,1);
        event->phase++;
        break;
    case 1:
        fn_8014B8EC(first);
        fn_8014B8EC(event->actor1);
        if ((lbl_803381B0->flags & 0x30000000) == 0x30000000) event->phase++;
        break;
    case 2:
        fn_8019CF9C(event);
        break;
    }
}
