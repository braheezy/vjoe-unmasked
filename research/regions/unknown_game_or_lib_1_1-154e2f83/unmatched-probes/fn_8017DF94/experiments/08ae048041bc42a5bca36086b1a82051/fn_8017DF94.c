#include "fn_8017DF94.h"
void fn_8017DF94(EventRecord *event) {
    ZLanes lanes = lbl_8020C394;
    Actor *shared = &lbl_802C6280;
    float min = 30000.0f;
    int best = 0;
    event->timer += lbl_803381B0->delta;
    if (event->timer > 180.0f) {
        short i;
        for (i = 0; i < 3; i++) {
            float d = shared->z - lanes.z[i];
            float absolute = d;
            if (absolute < 0.0f) absolute = -absolute;
            if (min > absolute) {
                best = i;
                min = shared->z - lanes.z[i];
                if (min < 0.0f) min = -min;
            }
        }
        fn_8009F3C4(-1, 0x1016b707, 0xdb, 0, 0.0f, 4, 0.0f, 700.0f, lanes.z[best], 0x202, 0xff, 0);
        event->timer = 0.0f;
    }
}
