#include "fn_80060250.h"

void fn_80060250(Actor *a) {
    Contact *c = &a->contact;
    if ((unsigned int)(a->subtype - 3) > 12) {
        if (c->hit102 || (c->hit100 && !a->gate797))
            fn_800FE8C0(a,3,0);
    } else if (c->hit102) {
        if (c->other->flags & 0x10) fn_800FE8C0(a,2,5);
        else fn_800FE8C0(a,2,4);
    }
}
