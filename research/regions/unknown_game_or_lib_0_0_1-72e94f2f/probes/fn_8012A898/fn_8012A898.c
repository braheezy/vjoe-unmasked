#include "fn_8012A898.h"

float fn_8012A898(const Vec3 *position, unsigned int flags)
{
    Actor *actor = &lbl_802C6280;
    float result = 0.0f;
    float near_distance = 500.0f;
    float far_distance = 1500.0f;
    float distance;
    if (flags & 0x80) {
        near_distance += near_distance;
        far_distance += far_distance;
    }
    if (flags & 0x100) {
        near_distance *= 4.0f;
        far_distance *= 4.0f;
    }
    if (flags & 0x20)
        distance = func_801B5900(fn_800E90EC(&actor->position, position));
    else
        distance = func_801B5900(fn_800E90A4(&actor->position, position));
    if (distance < near_distance) result = 1.0f;
    if (distance >= near_distance && distance < far_distance)
        result = ((far_distance-near_distance)-(distance-near_distance))/(far_distance-near_distance);
    if (distance >= far_distance) result = 0.0f;
    return result;
}
