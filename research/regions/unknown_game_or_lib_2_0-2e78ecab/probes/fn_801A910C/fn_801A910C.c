#include "fn_801A910C.h"
void fn_801A910C(void) {
    short i;
    for (i = 0; i < 26; i++) {
        if (lbl_803381B0->active[i >> 5] & (0x80000000U >> (i & 31))) {
            lbl_8024AB1C[i](i);
        }
    }
}
