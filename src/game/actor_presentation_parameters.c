#include "include_asm.h"

void func_801B02AC(void *actor, float x, float y, float z)
{
    if (actor != 0) {
        *(float *)((unsigned char *)actor + 0xA8) = x;
        *(float *)((unsigned char *)actor + 0xAC) = y;
        *(float *)((unsigned char *)actor + 0xB0) = z;
    }
}

void func_801B02C4(void *actor_pointer)
{
    typedef unsigned int u32;
    typedef struct RegionParameters {
        unsigned char pad0[0x24];
        float value24, value28;
    } RegionParameters;
    typedef struct RegionActor {
        unsigned char pad0[0x40];
        float x, y;
        unsigned char pad48[0x40];
        float value88;
        unsigned char pad8C[0x0C];
        float value98;
        unsigned char pad9C[0x78];
        RegionParameters parameters;
        unsigned char pad140[0xEC];
        u32 flags22C;
        float offset230, offset234;
    } RegionActor;

    RegionActor *actor = actor_pointer;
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
