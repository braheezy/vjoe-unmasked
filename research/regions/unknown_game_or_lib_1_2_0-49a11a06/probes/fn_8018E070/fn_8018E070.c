#include "fn_8018E070.h"
void fn_8018E070(Vec3 *p, int variant) {
    int ids[2] = { 0x126, 0x129 };
    Effect *e = fn_800C513C(ids[variant], 0, p);
    if (e) {
        fn_800C52FC(e, 0x8000, 240, 5, 5, 0.97f, 1.5f, 0.02f, 0.0f);
        e->motion = 4.0f;
        if (fn_8019D630() & 1) e->flags |= 4;
    }
}
