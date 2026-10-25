#include "fn_80189D78.h"
void fn_80189D78(void) {
    Event *e;
    for (e = lbl_803381B0->events; e < lbl_803381B0->events + lbl_803381B0->count; e++) {
        if (lbl_803381B0->flags & 0x04000000) {
            if ((e->flags & 0x23) == 0x23) lbl_802495CC[e->selector](e);
        } else {
            if ((e->flags & 3) == 3) lbl_802495CC[e->selector](e);
        }
    }
}
