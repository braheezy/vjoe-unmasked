#include "fn_801A497C.h"
short fn_801A497C(Actor *actor, int offset) {
    Vec position;
    short result;
    Actor *linked = actor->linked;
    if (!linked) return 0;
    {
        fn_801C8A50(linked->matrix, &linked->position, &position);
        result = fn_800D31B8(&position, 1);
        result += offset;
        if (result < 0) result = 0;
        if (result > 0x415) result = 0x415;
    }
    return result;
}
