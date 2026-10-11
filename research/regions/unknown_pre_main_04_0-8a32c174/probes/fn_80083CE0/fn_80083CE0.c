#include "fn_80083CE0.h"

void fn_80083CE0(Actor* actor) {
    Contact* contact=&actor->contact;
    if(contact->count) {
        u32 flags=contact->other->flags;
        if(flags&0x40) fn_800FE8C0(actor,2,1);
        else if(flags&0x10) fn_800FE8C0(actor,2,5);
        else fn_800FE8C0(actor,2,4);
    }
}
