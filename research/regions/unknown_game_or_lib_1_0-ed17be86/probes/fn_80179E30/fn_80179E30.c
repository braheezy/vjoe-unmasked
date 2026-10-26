#include "fn_80179E30.h"
void fn_80179E30(const u16 *ids, int count, int unused_mode, float delta) {
    Context *context = lbl_803381B0;
    u32 *bits = context->active_bits;
    short i;
    for (i=0;i<context->count;i++) {
        if ((bits[i >> 5] >> (i & 31)) & 1) {
            Effect *effect = &context->effects[i];
            short j;
            for (j=0;j<count;j++) {
                if (fn_800C3358(effect,ids[j])) effect->z48 -= delta;
            }
        }
        context = lbl_803381B0;
    }
}
