#include "fn_801A5C4C.h"
void fn_801A5C4C(const Vec *start, const Vec *target, Vec *out, float nominal, float upper, float lower, float damping) {
    Vec delta;
    float distance;
    int changed;
    delta.x = target->x - start->x;
    delta.y = target->y - start->y;
    delta.z = target->z - start->z;
    distance = func_801B5900(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    changed = 0;
    if (distance > nominal * upper) {
        distance = nominal * upper;
        changed = 1;
    }
    if (distance < nominal * lower) {
        distance = nominal * lower;
        changed = 1;
    }
    if (changed) {
        distance = nominal + (distance - nominal) * (1.0f - damping);
        fn_800EA3D0(&delta, &delta);
        out->x = start->x + delta.x * distance;
        out->y = start->y + delta.y * distance;
        out->z = start->z + delta.z * distance;
    }
}
