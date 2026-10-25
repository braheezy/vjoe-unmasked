#include "fn_80043FB4.h"

void fn_80043FB4(Actor *a) {
    a->flags = (a->flags & 0xFDEFFFEF) | 0x700;
    a->flags2 = (a->flags2 & ~0x100) | 1;
    a->opacity = 255;
    lbl_80216B6C[a->action](a);
}
