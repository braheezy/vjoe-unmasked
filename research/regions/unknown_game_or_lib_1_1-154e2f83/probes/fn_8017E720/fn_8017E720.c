#include "fn_8017E720.h"
void fn_8017E720(EventRecord *event) {
    switch (event->state) {
    case 0:
        fn_8018A344(3, 3);
        event->state++;
        break;
    case 1:
        event->handle = fn_800E28FC(0x04000000, 0, 255, 90, 0);
        event->state++;
        break;
    case 2:
        if (fn_800E2A20(event->handle)) {
            fn_8018A744(event, 0);
            lbl_803381B0->pending = 1;
            lbl_803381B0->next_a = 6;
            lbl_803381B0->next_b = 2;
            event->phase++;
        }
        break;
    }
}
