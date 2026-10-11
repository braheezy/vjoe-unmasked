#include "include_asm.h"

INCLUDE_ASM(fn_801A55DC)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A55DC.s"
}

INCLUDE_ASM(fn_801A5810)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A5810.s"
}

typedef struct ActorModelScaleVector {
    float x, y, z;
} ActorModelScaleVector;

typedef struct ActorModelLocalLink {
    float matrix[12];
    float local_matrix[12];
    float position[3];
    unsigned char reserved_6c[0xc];
    ActorModelScaleVector scale;
    struct ActorModelLocalLink *next;
    unsigned char reserved_88[8];
    float quaternion[4];
    unsigned char reserved_a0[0x24];
    unsigned int flags;
} ActorModelLocalLink;

extern void fn_801C8754(float *, float *);
extern void fn_800F8AB4(float *, ActorModelScaleVector *);

void fn_801A596C(void *actor)
{
    ActorModelLocalLink *link = ((ActorModelLocalLink *)actor)->next;
    ActorModelScaleVector scale;
    while (link != 0) {
        if (!(link->flags & 2)) {
            fn_801C8754(link->local_matrix, link->quaternion);
            link->local_matrix[3] = link->position[0];
            link->local_matrix[7] = link->position[1];
            link->local_matrix[11] = link->position[2];
            scale = link->scale;
            fn_800F8AB4(link->local_matrix, &scale);
        }
        link = link->next;
    }
}

typedef struct ActorModelTransformLink {
    float matrix[12];
    float local_matrix[12];
    unsigned char reserved_60[0x24];
    struct ActorModelTransformLink *next;
    unsigned char reserved_88[0x18];
    float translation[3];
    unsigned char reserved_ac[0x18];
    unsigned int flags;
    float *parent_matrix;
} ActorModelTransformLink;

extern void fn_801C83C4(float *, float *, float *);

void fn_801A5A08(void *actor)
{
    ActorModelTransformLink *link = ((ActorModelTransformLink *)actor)->next;
    while (link != 0) {
        if (!(link->flags & 2)) {
            fn_801C83C4(link->parent_matrix, link->local_matrix, link->matrix);
            link->translation[0] = link->matrix[3];
            link->translation[1] = link->matrix[7];
            link->translation[2] = link->matrix[11];
        }
        link = link->next;
    }
}

extern void fn_801A5810(void *actor);
extern void fn_801A596C(void *actor);
extern void fn_801A5A08(void *actor);

void fn_801A5A78(void *actor)
{
    fn_801A5810(actor);
    fn_801A596C(actor);
    fn_801A5A08(actor);
}

typedef struct ActorModelChainLink {
    unsigned char reserved[0x84];
    struct ActorModelChainLink* next;
} ActorModelChainLink;

int fn_801A5AB4(ActorModelChainLink* actor) {
    ActorModelChainLink* link = actor->next;
    short count = 0;

    while (link != 0) {
        link = link->next;
        ++count;
    }
    return count;
}

typedef struct ActorModelAncestor {
    unsigned char reserved_00[0x88];
    unsigned char kind;
    unsigned char reserved_89[0x3F];
    struct ActorModelAncestor* parent;
} ActorModelAncestor;

ActorModelAncestor* fn_801A5ADC(ActorModelAncestor* actor)
{
    if (actor != 0) {
        short count = 0;
        while (count < 32 && actor->kind == 1) {
            actor = actor->parent;
            ++count;
        }
        if (count >= 32)
            goto limit_reached;
        if (actor->kind == 2)
            return actor;
    }
    return 0;
limit_reached:
    return 0;
}

INCLUDE_ASM(fn_801A5B34)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A5B34.s"
}

INCLUDE_ASM(fn_801A5C4C)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A5C4C.s"
}

INCLUDE_ASM(fn_801A5D70)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A5D70.s"
}

INCLUDE_ASM(fn_801A5F10)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A5F10.s"
}

INCLUDE_ASM(fn_801A6B70)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A6B70.s"
}

INCLUDE_ASM(fn_801A6D74)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A6D74.s"
}

INCLUDE_ASM(fn_801A6E94)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A6E94.s"
}

typedef struct ActorModelMaterialColor {
    unsigned char r, g, b, a;
} ActorModelMaterialColor;

typedef struct ActorModelMaterialState {
    unsigned char reserved[0x274];
    ActorModelMaterialColor material_color;
} ActorModelMaterialState;

extern void fn_801EB77C(int, ActorModelMaterialColor);

extern void fn_801EB870(unsigned char);

extern void fn_801EB8B4(int, unsigned char, int, int, unsigned int, int, int);

void fn_801A71E4(ActorModelMaterialState* actor, void* unused)
{
    ActorModelMaterialColor color = actor->material_color;
    fn_801EB77C(4, color);
    fn_801EB8B4(4, 0, 0, 0, 0, 0, 2);
    fn_801EB870(1);
}

INCLUDE_ASM(fn_801A723C)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A723C.s"
}

INCLUDE_ASM(fn_801A7560)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A7560.s"
}

INCLUDE_ASM(fn_801A7C94)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A7C94.s"
}

extern unsigned char* lbl_803381B0;
extern void fn_801EDE70(void *, int);
extern void fn_801EDA1C(int, int, int);
extern void fn_801EDA50(int);
extern void fn_801EA9B8(int);
extern void fn_801ED374(int, unsigned char, int, unsigned char, int);
extern void fn_801ED970(int, int, int, int);

void fn_801A7E04(void)
{
    fn_801EDE70(lbl_803381B0 + 0x1A18, 0);
    fn_801EDA1C(1, 3, 1);
    fn_801EDA50(1);
    fn_801EA9B8(0);
    fn_801ED374(7, 0, 0, 7, 0);
    fn_801ED970(0, 1, 0, 0);
}

INCLUDE_ASM(fn_801A7E7C)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A7E7C.s"
}

INCLUDE_ASM(fn_801A80F8)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A80F8.s"
}

INCLUDE_ASM(fn_801A829C)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A829C.s"
}

INCLUDE_ASM(fn_801A82D0)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A82D0.s"
}

INCLUDE_ASM(fn_801A8614)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A8614.s"
}

INCLUDE_ASM(fn_801A86EC)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A86EC.s"
}

extern int fn_800DDBAC(int, void*, void**, short*);

extern unsigned char* lbl_803381B0;

void fn_801A8898(int index)
{
    void* table;
    short count;
    unsigned char* entry;

    fn_800DDBAC(6, 0, &table, &count);
    entry = (unsigned char*)table + index * 0x60;
    if (*(unsigned int*)entry & 1) {
        unsigned char* state = lbl_803381B0;
        *(void**)(state + 0x1DE8) = entry;
        state[0x1DF0] = index;
        lbl_803381B0[0x1DF2] = 1;
    }
}

void fn_801A8904(int index)
{
    struct SelectionState {
        unsigned char reserved[0x1DE8];
        void* entries[2];
        signed char indices[2];
        signed char used;
    };
    void* table;
    short count;
    unsigned char* entry;

    fn_800DDBAC(6, 0, &table, &count);
    entry = (unsigned char*)table + index * 0x60;
    if (*(unsigned int*)entry & 1) {
        struct SelectionState* state = (struct SelectionState*)lbl_803381B0;
        state->entries[state->used] = entry;
        state->indices[state->used] = index;
        ++((struct SelectionState*)lbl_803381B0)->used;
    }
}

INCLUDE_ASM(fn_801A8990)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A8990.s"
}

typedef struct ActorModelMotionVectors {
    unsigned char reserved[0x324];
    float position[3];
    float direction[3];
    float length;
    float horizontal_length;
} ActorModelMotionVectors;

extern float fn_800E906C(float *vector);

extern float func_801B5900(float value);

void fn_801A8ABC(ActorModelMotionVectors *actor, float *position, float *direction)
{
    actor->position[0] = position[0];
    actor->position[1] = position[1];
    actor->position[2] = position[2];
    actor->direction[0] = direction[0];
    actor->direction[1] = direction[1];
    actor->direction[2] = direction[2];
    actor->length = fn_800E906C(actor->direction);
    actor->horizontal_length = func_801B5900(actor->direction[0] * actor->direction[0] +
                                           actor->direction[2] * actor->direction[2]);
}

INCLUDE_ASM(fn_801A8B38)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A8B38.s"
}

extern void *fn_800C513C(int, int, void *);

extern void fn_800EA618(void *, void *, int);

void fn_801A8D30(void *actor, float value)
{
    float position[3];
    unsigned char *effect;
    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    effect = fn_800C513C(14, 19, position);
    if (effect != 0) {
        fn_800EA618(effect + 0x258, actor, -1);
        *(float *)(effect + 0x98) = value;
        *(void **)((char *)actor + 0x774) = effect;
    }
}

extern void fn_8019CAC0(void *);

void fn_801A8DA8(void *actor)
{
    void *effect = *(void **)((char *)actor + 0x774);
    if (effect) {
        *(void **)((char *)actor + 0x774) = 0;
        fn_8019CAC0(effect);
    }
}

extern void fn_800D3580(void);
extern void fn_801A9400(void);

void fn_801A8DE0(void)
{
    fn_800D3580();
    fn_801A9400();
}

INCLUDE_ASM(fn_801A8E04)
{
#include "asm/nonmatchings/game/actor_model_render/fn_801A8E04.s"
}
