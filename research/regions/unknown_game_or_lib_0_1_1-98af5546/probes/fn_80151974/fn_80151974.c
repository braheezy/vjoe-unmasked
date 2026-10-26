#include "fn_80151974.h"
void fn_80151974(Event *event) {
    Actor *actor=(Actor *)lbl_802C6280;
    switch(event->phase) {
    case 0:
        actor->x=0.0f;
        actor->y=900.0f;
        actor->z=6000.0f;
        lbl_803381B0->flagsa98 &= ~0x80;
        fn_8018A744(event,0);
        fn_800FE8C0(actor,1,0x17);
        lbl_803381B0->flagsc5c |= 0x80000000;
        lbl_803381B0->flagsa78 |= 0x800000;
        fn_8012A1C0(0);
        event->phase++;
    case 1:
        if(fn_8012A200(0)) {
            fn_8012A0E4(0,0);
            lbl_803381B0->progress |= 0x80000000;
            fn_8019CF9C(event);
        }
        break;
    }
}
