#include "fn_8003D574.h"


void fn_8003D574(Actor *a) {
    if (a->contacts) {
        if (fn_8019D630() & 1) {
            switch ((int)(fn_8019D630() & 3)) {
            case 0: fn_80129E1C(a, 0x10, 0); break;
            case 1: fn_80129E1C(a, 0x11, 0); break;
            case 2: fn_80129E1C(a, 0x12, 0); break;
            default: fn_80129E1C(a, 0x10, 0); break;
            }
        }
        if (lbl_803381B0->flags & 0x49000000) fn_800A270C(a, 0xA);
        else fn_800A270C(a, 0x1E);
        if (a->health <= 0) fn_800FE8C0(a, 6, 0);
    }
}
