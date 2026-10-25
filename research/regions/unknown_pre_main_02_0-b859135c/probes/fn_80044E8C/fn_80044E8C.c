#include "fn_80044E8C.h"

void fn_80044E8C(Actor *a) {
    int i;
    Effect **link;
    a->flags &= ~0x200;
    a->counter = 0;
    fn_801208B0(a->handle);
    a->handle = 0;
    link = a->effects;
    for (i = 0; i < 6; i++, link++) {
        if (*link) {
            (*link)->fade = 0.95f;
            *link = 0;
        }
    }
}
