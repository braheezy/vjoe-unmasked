#include "fn_80031868.h"


void fn_80031868(Actor *a, float amount) {
    a->gauge -= amount;
    if (a->gauge <= 0.0f) {
        a->gauge = 0.0f;
        if (a->flags & 1) fn_80032268(a);
    } else if (a->gauge < 333.3333435058594f) {
        a->flags |= 1;
    }
}
