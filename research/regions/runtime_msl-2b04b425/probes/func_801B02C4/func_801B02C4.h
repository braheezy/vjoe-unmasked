#ifndef REGION_ACTOR_PARAMETERS_H
#define REGION_ACTOR_PARAMETERS_H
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
#endif
