#include "fn_8006B878.h"

void fn_8006B878(Actor *a) {
    Contact *c=&a->contact;
    if(c->hit102) {
        Other *other=c->other;
        fn_800A3F44(a,5);
        if((U(lbl_803381B0,0xaa4)&0x40000000) && (other->flags&0x40))
            F(a,0x7ec)=8.0f;
    }
}
