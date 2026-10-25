#include "fn_80141DB8.h"
void fn_80141DB8(Event *event) {
    Event *record = event;
    unsigned char phase = record->phase;
    float step = lbl_803381B0->step;
    switch (phase) {
    case 0:
        record->timer += step;
        if (record->timer > 60.0f) record->phase++;
        break;
    case 1:
        fn_8018A344(1,0);
        lbl_803381B0->flags_a80 |= 0x000c0000;
        lbl_803381B0->flags_a70 |= 8;
        record->phase = 0;
        record->state = phase;
        break;
    }
}
