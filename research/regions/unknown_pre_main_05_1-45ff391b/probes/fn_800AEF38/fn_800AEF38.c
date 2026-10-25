#include "fn_800AEF38.h"

void fn_800AEF38(void* actor) {
    switch(B(actor,0x92)) {
    case 0:
        fn_800A42C4(actor,0x47,0,0,0);
        fn_800B33B8(actor);
        fn_80129D10(0,0x40);
        B(actor,0x92)++;
    case 1:
        if(fn_800E36CC(actor)) fn_800FE8C0(actor,1,0x19);
        break;
    }
}
