#include "fn_800B3608.h"
void fn_800B3608(ActorLinks* actor) {
    unsigned int i;
    for(i=0;i<32;i++) {
        if(actor->links[i]) { fn_8019CAC0(actor->links[i]); actor->links[i]=0; }
    }
    B(actor,0x1041)=H(actor,0x1050)=B(actor,0x830)=0;
}
