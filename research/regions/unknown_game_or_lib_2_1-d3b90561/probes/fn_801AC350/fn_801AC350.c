#include "fn_801AC350.h"
void fn_801AC350(int index) {
    if ((lbl_803381B0->active[index >> 5] & ~lbl_803381B0->previous[index >> 5]) & (0x80000000u >> (index & 31))) {
        lbl_80338248->e6 = 0;
        lbl_80338248->e2 = 100;
        lbl_80338248->e4 = 80;
        lbl_80338248->e8 = 0;
    }
    if (lbl_80338248->e6 & 0x8000) {
        lbl_80338248->e6 = (fn_8019D630() >> 1) & 255;
        lbl_80338248->e8 ^= 1;
    } else {
        lbl_80338248->e6 -= 1 + lbl_80338248->e8;
    }
    if (lbl_80338248->e8) {
        lbl_80338248->e2 += 3;
        lbl_80338248->e4 -= 2;
    } else {
        lbl_80338248->e2 += 2;
        lbl_80338248->e4 -= 1;
    }
}
