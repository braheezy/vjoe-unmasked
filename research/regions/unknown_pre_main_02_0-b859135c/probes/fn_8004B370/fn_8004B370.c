#include "fn_8004B370.h"

void fn_8004B370(Actor *a) {
    int i;
    Effect **link;
    a->flags &= ~0x200;
    a->counter = 0;
    fn_801208B0(a->handle);
    a->handle = 0;
    link = a->effects;
    for (i = 0; i < 32; i++, link++) {
        if (*link) {
            (*link)->fade = lbl_801F9F74[0];
            *link = 0;
        }
    }
}
