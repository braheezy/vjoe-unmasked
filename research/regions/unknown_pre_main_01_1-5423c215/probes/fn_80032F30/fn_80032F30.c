#include "fn_80032F30.h"


int fn_80032F30(Actor *a) {
    if (fn_80032CF8(a) > 0.0f) {
        if (a->heading < 1.5707963705062866f && a->heading > -1.5707963705062866f) return 1;
    } else {
        if (a->heading > 1.5707963705062866f || a->heading < -1.5707963705062866f) return 1;
    }
    return 0;
}
