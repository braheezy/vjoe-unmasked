#include "fn_80154844.h"

short fn_80154844(void) {
    short count = 0;
    short i;
    for (i = 0; (unsigned int)i < lbl_803381B0->count; i++) {
        Actor *actor = &lbl_803381B0->actors[i];
        if ((actor->flags & 1) && actor->kind != 0xc5 && actor->kind != 0x55 && actor->kind != 0xbc && actor->kind != 0x2d && actor->kind != 0x54) count++;
    }
    return count;
}
