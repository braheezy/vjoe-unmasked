#include "fn_801877B0.h"
Effect *fn_801877B0(int mode, float x, float y, float scale) {
    float p[3];
    Effect *e;
    int variant;
    p[0]=x; p[1]=y; p[2]=0.0f;
    if (mode == 0) {
        lbl_8033823C = 0x330;
        e = fn_800C5228(0x330, 0, p, 15);
        variant = 0;
    } else if (mode == 1) {
        lbl_8033823C = 0x32f;
        e = fn_800C5228(0x32f, 0, p, 14);
        variant = 4;
    } else {
        variant = 4;
        if (lbl_8033823C == 0x331) lbl_8033823C = 0x32f;
        else lbl_8033823C++;
        e = fn_800C5228(lbl_8033823C, 0, p, 14);
    }
    e->flags |= 0x8000;
    e->scale = scale;
    e->variant = variant;
    if (mode == 0) e->mode = 3;
    fn_800C4AE4(e, e->resource, 0);
    return e;
}
