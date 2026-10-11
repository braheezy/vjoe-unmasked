#include "fn_801AE3D8.h"
void fn_801AE3D8(int index) {
    lbl_80338248->phase0 += 0.002f;
    lbl_80338248->phase1 += 0.0001f;
    lbl_80338248->phase2 += 0.001f;
    lbl_80338248->phase3 += 0.0002f;
    if (lbl_80338248->phase0 > 1.0f) lbl_80338248->phase0 = 0.0f;
    if (lbl_80338248->phase1 > 1.0f) lbl_80338248->phase1 = 0.0f;
    if (lbl_80338248->phase2 > 1.0f) lbl_80338248->phase2 = 0.0f;
    if (lbl_80338248->phase3 > 1.0f) lbl_80338248->phase3 = 0.0f;
    lbl_80338248->offset0 += (lbl_803381B0->camera1 - lbl_803381B0->camera0) / 1000.0f;
    lbl_80338248->offset1 += (lbl_803381B0->camera1 - lbl_803381B0->camera0) / 1500.0f;
    if (++lbl_80338248->timer > 180) lbl_80338248->timer = 180;
}
