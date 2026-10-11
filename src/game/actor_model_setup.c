#include "include_asm.h"

INCLUDE_ASM(fn_801A430C)
{
#include "asm/nonmatchings/game/actor_model_setup/fn_801A430C.s"
}

INCLUDE_ASM(fn_801A44C0)
{
#include "asm/nonmatchings/game/actor_model_setup/fn_801A44C0.s"
}

INCLUDE_ASM(fn_801A45EC)
{
#include "asm/nonmatchings/game/actor_model_setup/fn_801A45EC.s"
}

INCLUDE_ASM(fn_801A47E4)
{
#include "asm/nonmatchings/game/actor_model_setup/fn_801A47E4.s"
}

extern unsigned char *lbl_803381B0;

extern void fn_801C8C84(float *, float *, float *);

extern void fn_800EA3D0(float *, float *);

extern void fn_801C8CA8(float *, float *, float);

extern void fn_801C8C60(float *, float *, float *);

void fn_801A4904(float *position, float *output, float distance)
{
    float direction[3];
    fn_801C8C84((float *)(lbl_803381B0 + 0x1ab8),
                (float *)(lbl_803381B0 + 0x19e8), direction);
    fn_800EA3D0(direction, direction);
    fn_801C8CA8(direction, direction, distance);
    fn_801C8C60(position, direction, output);
}

typedef struct ActorModelDepthContext ActorModelDepthContext;

struct ActorModelDepthContext {
    unsigned char pad0[0x60];
    float position[3];
    unsigned char pad1[0x250 - 0x6C];
    ActorModelDepthContext *linked;
    float *matrix;
};

extern void fn_801C8A50(float *, float *, float *);

extern int fn_800D31B8(const float *, int);

short fn_801A497C(ActorModelDepthContext *actor, int offset)
{
    float position[3];
    short result;
    ActorModelDepthContext *linked = actor->linked;

    if (!linked)
        return 0;

    fn_801C8A50(linked->matrix, linked->position, position);
    result = fn_800D31B8(position, 1);
    result += offset;
    if (result < 0)
        result = 0;
    if (result > 0x415)
        result = 0x415;
    return result;
}

int fn_801A49F4(void *actor, int offset)
{
    int result;
    void *model = *(void **)((char *)actor + 0x258);
    float position[3];

    if (model == 0)
        return 0;
    fn_801C8A50(*(float **)((char *)model + 0x254),
                (float *)((char *)model + 0x60), position);
    result = (short)fn_800D31B8(position, 1);
    result = (short)(result + offset);
    if (result < 0)
        result = 0;
    if (result > 0x415)
        result = 0x415;
    return result;
}

INCLUDE_ASM(fn_801A4A6C)
{
#include "asm/nonmatchings/game/actor_model_setup/fn_801A4A6C.s"
}

void fn_801A4B78(unsigned int* data)
{
    if ((int)data[3] < 0)
        return;
    data[3] += (unsigned int)data;
    data[4] += (unsigned int)data;
    data[0] += (unsigned int)data;
    data[5] += (unsigned int)data;
    data[7] += (unsigned int)data;
    data[12] += (unsigned int)data;
    data[13] += (unsigned int)data;
}

void fn_801A4BD8(void *resource)
{
    unsigned int *data = resource;
    unsigned int i;
    if ((int)data[2] < 0)
        return;
    data[2] += (unsigned int)data;
    for (i = 0; i < data[1]; i++) {
        if (((unsigned int *)data[2])[i * 2] != 0) {
            ((unsigned int *)data[2])[i * 2] += (unsigned int)data;
            if (((unsigned char *)((unsigned int *)data[2])[i * 2])[0x23] == 0) {
                ((unsigned int *)((unsigned int *)data[2])[i * 2])[2] += (unsigned int)data;
                ((unsigned char *)((unsigned int *)data[2])[i * 2])[0x23] = 1;
            }
        }
    }
}

INCLUDE_ASM(fn_801A4C60)
{
#include "asm/nonmatchings/game/actor_model_setup/fn_801A4C60.s"
}

void fn_801A4D50(void *instance)
{
    unsigned char *model = *(unsigned char **)((unsigned char *)instance + 4);
    unsigned short *map = *(unsigned short **)((unsigned char *)instance + 0x3c);
    unsigned int count = *(unsigned short *)(model + 0x1a);
    unsigned char *block = *(unsigned char **)(model + 0x1c);
    unsigned int i;
    for (i = 0; i < count; i++) {
        unsigned char *start = block + 0x20;
        unsigned char *cursor = start;
        while (cursor < start + *(unsigned int *)(block + 0x18) && *cursor != 0) {
            unsigned short vertices;
            unsigned int j;
            cursor++;
            vertices = *(unsigned short *)cursor;
            cursor += 2;
            for (j = 0; j < vertices; j++) {
                map[*(unsigned short *)cursor] = *(unsigned short *)(cursor + 2);
                cursor += 6;
            }
        }
        block = start + *(unsigned int *)(block + 0x18);
    }
}

INCLUDE_ASM(fn_801A4E04)
{
#include "asm/nonmatchings/game/actor_model_setup/fn_801A4E04.s"
}

INCLUDE_ASM(fn_801A4EF8)
{
#include "asm/nonmatchings/game/actor_model_setup/fn_801A4EF8.s"
}

INCLUDE_ASM(fn_801A4FD4)
{
#include "asm/nonmatchings/game/actor_model_setup/fn_801A4FD4.s"
}

INCLUDE_ASM(fn_801A51B4)
{
#include "asm/nonmatchings/game/actor_model_setup/fn_801A51B4.s"
}

INCLUDE_ASM(fn_801A5484)
{
#include "asm/nonmatchings/game/actor_model_setup/fn_801A5484.s"
}
