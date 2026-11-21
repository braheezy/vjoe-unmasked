#include "func_801B02C4.h"
void func_801B02C4(RegionActor *actor)
{
    if (actor) {
        RegionParameters *parameters = &actor->parameters;
        parameters->value24 = 4096.0f;
        parameters->value28 = 0.1f;
        actor->value88 = 125.0f;
        actor->offset230 = 256.0f - actor->x;
        actor->offset234 = 224.0f - actor->y;
        actor->flags22C |= 0x40000;
        actor->value98 = 3.0f;
    }
}
