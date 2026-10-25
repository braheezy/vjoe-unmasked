#include "fn_8000783C.h"
void fn_8000783C(Vector *position, Vector *paired)
{
    if (lbl_803381B0->flags & 0x40000000u) {
        if (position->z >= lbl_803381B0->period) {
            position->z -= lbl_803381B0->period;
            if (paired) paired->z -= lbl_803381B0->period;
        }
        if (position->z < 0.0f) {
            position->z += lbl_803381B0->period;
            if (paired) paired->z += lbl_803381B0->period;
        }
    }
}
