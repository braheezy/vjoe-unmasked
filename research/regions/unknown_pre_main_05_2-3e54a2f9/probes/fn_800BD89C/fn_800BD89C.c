#include "fn_800BD89C.h"
void fn_800BD89C(ChildActor* actor) {
    s16 i;
    lbl_8021F20C[B(actor,0x90)](actor);
    if(I(actor,0x7a8)<0) {
        fn_800054D8();
        for(i=0;i<S(actor,0x9ba);i++) fn_8019C5C0(actor->links[i]);
        for(i=0;i<S(actor,0x9b6);i++) {
            void* child=actor->links[S(actor,0x9ba)+i];
            if(child) {
                void* geometry=P(child,0x78c);
                fn_8019CBF4(P(geometry,0));
                fn_8019CBF4(P(geometry,4));
                fn_800A402C(actor->links[S(actor,0x9ba)+i]);
            }
        }
        fn_800A402C(actor);
    }
}
