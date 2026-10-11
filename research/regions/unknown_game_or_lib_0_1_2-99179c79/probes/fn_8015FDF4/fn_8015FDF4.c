#include "fn_8015FDF4.h"

void fn_8015FDF4(Event *event) {
    void *player = lbl_802C6280;
    fn_8018ADAC(event, 0);
    switch (event->state) {
    case 0:
        event->state++;
    case 1:
        if (fn_80188E78(event,3)) event->state = 100;
        break;
    case 100:
        event->state++;
        break;
    case 101:
        if (fn_8018AF60(event,4)) break;
        event->state = 110;
    case 110:
        fn_8019C7CC(event->actor0);
        fn_8019C7CC(event->actor1);
        fn_801894D8(1);
        fn_8018AB50(player,1,0.0f,-320.0f,0.0f);
        fn_8018A744(event,0);
        fn_8019CF9C(event);
        break;
    }
}
