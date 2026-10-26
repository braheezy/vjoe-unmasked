#include "fn_801500D0.h"
void fn_801500D0(Event *event) {
    fn_8018ADAC(event,0);
    switch(event->state) {
    case 0:
        event->state++;
    case 1:
        if(fn_80188E78(event,1)) event->state=100;
        break;
    case 100:
        lbl_803381B0->flags |= 0x80000000;
        event->state++;
        break;
    case 101:
        if(fn_8018AF60(event,4)) break;
        fn_8019C7CC(event->actor0);
        fn_8019C7CC(event->actor1);
        fn_801894D8(1);
        fn_8018A744(event,0);
        fn_8019CF9C(event);
        break;
    }
}
