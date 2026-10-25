#include "fn_80006D98.h"

void fn_80006D98(float position, float threshold, float scale)
{
    float distance = __builtin_fabsf(lbl_803381B0->target->z - position);
    if (distance > threshold)
        lbl_803381B0->amount = 0.0f;
    else
        lbl_803381B0->amount = scale * (threshold - distance) / threshold;
}
