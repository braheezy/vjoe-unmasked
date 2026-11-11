#include "include_asm.h"

struct ActorModelDepthContext;

struct DrawOrderNode;

extern int fn_800EA708(void **, int, int);

extern int fn_800EAA5C(void **, int, int);

extern int fn_8009FCA0(void *, int);

extern void fn_801C8A50(float *, float *, float *);

extern int fn_800D31B8(const float *, int);

extern short fn_801A497C(struct ActorModelDepthContext *, int);

extern void fn_800D3268(struct DrawOrderNode *, void (*)(void *), int, unsigned int);

void fn_801A430C(void)
{
    void *actors[256];
    float position[3];
    int count, i;
    unsigned char *actor, *linked;
    int depth;
    unsigned int flags;

    count = fn_800EA708(actors, 1, 0);
    for (i = 0; i < count; i++) {
        actor = actors[i];
        *(unsigned int *)(actor + 0x178) &= ~0x40000;
    }
    count = fn_800EAA5C(actors, 5, 0x80);
    for (i = 0; i < count; i++) {
        actor = actors[i];
        if (fn_8009FCA0(actor, 4))
            continue;
        if (*(unsigned int *)(actor + 0x178) & 0x80000) {
            unsigned char *parent = *(unsigned char **)(actor + 0x250);
            if (parent && !(*(unsigned int *)(parent + 0x8c) & 4))
                continue;
        }
        fn_801C8A50(*(float **)(actor + 0x254), (float *)(actor + 0x60), position);
        *(unsigned int *)(actor + 0x178) |= 0x40000;
        linked = *(unsigned char **)(actor + 0x250);
        depth = *(unsigned short *)(actor + 0x2c8)
                    ? *(unsigned short *)(actor + 0x2c8)
                    : fn_800D31B8(position, 1);
        if (linked && *(unsigned short *)(linked + 0x2c8))
            depth = *(unsigned short *)(linked + 0x2c8);
        if (*(unsigned int *)(actor + 0x178) & 0x800)
            depth = fn_801A497C((struct ActorModelDepthContext *)actor, -1);
        if (*(unsigned int *)(actor + 0x178) & 0x1000)
            depth = fn_801A497C((struct ActorModelDepthContext *)actor, 1);
        flags = *(unsigned int *)(actor + 0x2c4) | 2;
        linked = *(unsigned char **)(actor + 0x250);
        if (*(unsigned int *)(actor + 0x8c) & 0x10)
            flags |= 0x10000;
        if (linked) {
            unsigned int parent_flags = *(unsigned int *)(linked + 0x2c4);
            if (parent_flags & 0x20000) {
                flags &= ~0x40000;
                flags |= 0x20000;
            }
            if (parent_flags & 0x40000) {
                flags |= 0x40000;
                flags &= ~0x20000;
            }
        }
        fn_800D3268((struct DrawOrderNode *)(actor + 0xb4),
                    *(void (**)(void *))(actor + 0xc4), depth, flags);
        *(unsigned char **)(actor + 0xb4) = actor;
    }
}

extern unsigned char *lbl_803381B0;

struct ActorModelDepthContext;

struct DrawOrderNode;

extern void fn_801C8A50(float *, float *, float *);

extern int fn_800D31B8(const float *, int);

extern short fn_801A497C(struct ActorModelDepthContext *, int);

extern void fn_800D3268(struct DrawOrderNode *, void (*)(void *), int, unsigned int);

void fn_801A44C0(void)
{
    unsigned int i;
    unsigned char *actor;
    float position[3];
    int depth;
    unsigned int flags;

    if (*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x8000)
        return;
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x40); i++) {
        actor = *(unsigned char **)(lbl_803381B0 + 0xc) + i * 0x7c8;
        if ((*(unsigned int *)(actor + 0x8c) & 5) != 5)
            continue;
        *(unsigned int *)(actor + 0x178) &= ~0x40000;
        if (*(unsigned int *)(actor + 0x8c) & 0x80)
            continue;
        fn_801C8A50(*(float **)(actor + 0x254), (float *)(actor + 0x60), position);
        *(unsigned int *)(actor + 0x178) |= 0x40000;
        depth = *(unsigned short *)(actor + 0x2c8)
                    ? *(unsigned short *)(actor + 0x2c8)
                    : fn_800D31B8(position, 1);
        if (*(unsigned int *)(actor + 0x178) & 0x800)
            depth = fn_801A497C((struct ActorModelDepthContext *)actor, -1);
        if (*(unsigned int *)(actor + 0x178) & 0x1000)
            depth = fn_801A497C((struct ActorModelDepthContext *)actor, 1);
        flags = *(unsigned int *)(actor + 0x2c4) | 0x20004;
        if (*(unsigned int *)(actor + 0x2c4) & 0x40000)
            flags &= ~0x60000;
        if (*(unsigned int *)(actor + 0x8c) & 0x10)
            flags |= 0x10000;
        fn_800D3268((struct DrawOrderNode *)(actor + 0xb4), *(void (**)(void *))(actor + 0xc4), depth, flags);
        *(unsigned char **)(actor + 0xb4) = actor;
    }
}

typedef struct PrimitiveVertexCounts { short values[4]; } PrimitiveVertexCounts;

typedef struct PrimitiveCallbacks { void (*values[4])(void *); } PrimitiveCallbacks;

extern const PrimitiveVertexCounts lbl_8020DC30[];

extern const PrimitiveCallbacks lbl_8020DC38;

typedef struct ActorPrimitiveRecord {
    unsigned char node[0x10];
    unsigned int state;
    int kind;
    float vertices[4][3];
    unsigned char pad48[0x5c - 0x48];
    unsigned int draw_flags;
    short depth;
    unsigned char pad62[0x74 - 0x62];
} ActorPrimitiveRecord;

void fn_801A45EC(void)
{
    short i, j;
    float position[3];
    PrimitiveCallbacks callbacks;
    PrimitiveVertexCounts counts;
    ActorPrimitiveRecord *primitive;
    int depth;
    unsigned int flags;

    counts = lbl_8020DC30[0];
    callbacks = lbl_8020DC38;

    if (*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x4000)
        return;
    if (*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x40)
        return;
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x48); i++) {
        primitive = *(ActorPrimitiveRecord **)(lbl_803381B0 + 0x14) + i;
        if ((primitive->state & 5) != 5)
            continue;
        if (primitive->depth == -1) {
            position[0] = 0.0f;
            position[1] = 0.0f;
            position[2] = 0.0f;
            for (j = 0; j < counts.values[primitive->kind]; j++) {
                position[0] += primitive->vertices[j][0];
                position[1] += primitive->vertices[j][1];
                position[2] += primitive->vertices[j][2];
            }
            position[0] /= j;
            position[1] /= j;
            position[2] /= j;
            depth = fn_800D31B8(position, 1);
        } else {
            depth = primitive->depth;
        }
        flags = primitive->draw_flags;
        if (flags == -1) {
            flags = 1;
            if (((unsigned char *)primitive)[0x4b] != 0xff)
                flags = 0x10001;
        }
        fn_800D3268((struct DrawOrderNode *)primitive,
                    callbacks.values[primitive->kind], depth, flags);
    }
}

extern unsigned char *lbl_803381B0;

extern float fn_800DEFE4(float *, float *, float *, float *, int);

extern void fn_801C8C84(float *, float *, float *);

extern void fn_800EA3D0(float *, float *);

extern void fn_801C8CA8(float *, float *, float);

extern void fn_801C8C60(float *, float *, float *);

extern void fn_8019D768(float *, float *);

typedef struct ActorModelCullVector { float v[3]; } ActorModelCullVector;

int fn_801A47E4(float *position, float radius)
{
    float screen[3];
    ActorModelCullVector direction;
    ActorModelCullVector copy;
    if (*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x1000)
        return 0;
    if (radius >= fn_800DEFE4(position, (float *)(lbl_803381B0 + 0x19e8),
                            (float *)(lbl_803381B0 + 0x1ab8), direction.v, 1))
        return 0;
    fn_801C8C84(direction.v, position, direction.v);
    fn_800EA3D0(direction.v, direction.v);
    fn_801C8CA8(direction.v, direction.v, radius);
    fn_801C8C60(direction.v, position, direction.v);
    copy = direction;
    fn_8019D768(copy.v, screen);
    if (screen[0] > 522.0f || screen[0] < -10.0f ||
        screen[1] > 458.0f || screen[1] < -10.0f)
        return 1;
    return 0;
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

typedef struct ActorModelMaterialState ActorModelMaterialState;

extern void fn_801A7E04(void);

extern void fn_801A9BEC(int effect_index, void *source, void *destination, int half_size);

extern void fn_801A71E4(ActorModelMaterialState *, void *);

extern void fn_801A6E94(void *, void *);

extern void fn_801A6B70(void *, void *, void *);

extern void fn_801A723C(void *, void *, void *, int, int);

extern void fn_800E2288(void);

extern void fn_801A829C(void);

void fn_801A4A6C(void *actor)
{
    unsigned char *data = actor;
    fn_801A7E04();
    if (*(unsigned int *)(data + 0x178) & 0x40)
        fn_801A9BEC(4, data + 0x114, (void *)0x805c8000, 0);
    switch (data[0x2c1]) {
    case 1:
        fn_801A71E4((ActorModelMaterialState *)actor, *(void **)(lbl_803381B0 + 0x18));
        fn_801A723C(actor, *(void **)(data + 0xc8), lbl_803381B0 + 0x1a58, 1, 0);
        break;
    case 2:
        fn_801A6E94(actor, *(void **)(lbl_803381B0 + 0x18));
        fn_801A723C(actor, *(void **)(data + 0xc8), lbl_803381B0 + 0x1a58, 0, 0);
        break;
    default:
        fn_801A6B70(actor, *(void **)(data + 0x84), *(void **)(data + 0xc8));
        fn_801A6E94(actor, *(void **)(lbl_803381B0 + 0x18));
        fn_801A723C(actor, *(void **)(data + 0xc8), lbl_803381B0 + 0x1a58, 0, 0);
        break;
    }
    if (*(unsigned int *)(data + 0x178) & 0x40)
        fn_800E2288();
    fn_801A829C();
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

short fn_801A4C60(void *instance, float *output)
{
    unsigned char *model = *(unsigned char **)((unsigned char *)instance + 4);
    short *positions = *(short **)((unsigned char *)instance + 0x30);
    unsigned char *block = *(unsigned char **)(model + 0x1c);
    unsigned int count = *(unsigned short *)(block + 0x21);
    unsigned char *indices = block + 0x23;
    unsigned int i;
    for (i = 0; i < count && i < 4; i++) {
        short *position = (short *)(*(unsigned short *)indices * 6 + (unsigned int)positions);
        output[0] = (float)(position[0] >> model[0x28]);
        output[1] = (float)(position[1] >> model[0x28]);
        output[2] = (float)(position[2] >> model[0x28]);
        indices += 6;
        output += 3;
    }
    return count;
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

extern void func_801BEF58(void *, unsigned int);

extern void func_801BD650(void);

void fn_801A4E04(void *actor, void *instance)
{
    unsigned char *model = *(unsigned char **)((unsigned char *)instance + 4);
    unsigned short *map = *(unsigned short **)((unsigned char *)instance + 0x3c);
    short *offsets = *(short **)((unsigned char *)instance + 0x38);
    short *output = *(short **)((unsigned char *)instance + 0x34);
    short *base = *(short **)((unsigned char *)instance + 0x30);
    int i;
    for (i = 0; i < *(unsigned short *)(model + 0x38); i++) {
        output[0] = base[0] + (offsets[map[i] * 3] >> (13 - model[0x28]));
        output[1] = base[1] + (offsets[map[i] * 3 + 1] >> (13 - model[0x28]));
        output[2] = base[2] + (offsets[map[i] * 3 + 2] >> (13 - model[0x28]));
        base += 3;
        output += 3;
    }
    func_801BEF58(*(void **)((unsigned char *)instance + 0x34), *(unsigned short *)(model + 0x38) * 6);
    func_801BD650();
}

extern void fn_801A4B78(unsigned int *);
extern void fn_801A4BD8(void *);
extern void fn_801A4D50(void *);

unsigned int fn_801A4EF8(void **link, void *instance, unsigned char *buffer)
{
    unsigned char *node = instance;
    unsigned char *model;
    unsigned int size;

    fn_801A4B78(*(unsigned int **)(node + 4));
    fn_801A4BD8(*(void **)(node + 8));
    while (*link != 0)
        link = (void **)((unsigned char *)*link + 0xc);
    *link = instance;
    *(unsigned char **)(node + 0x30) = buffer;
    model = *(unsigned char **)(node + 4);
    size = (*(unsigned short *)(model + 0x38) * 6 + 31) & ~31;
    *(unsigned char **)(node + 0x34) = buffer + size;
    size += (*(unsigned short *)(model + 0x38) * 6 + 31) & ~31;
    *(unsigned char **)(node + 0x3c) = buffer + size;
    size += (*(unsigned short *)(model + 0x38) * 2 + 31) & ~31;
    *(unsigned char **)(node + 0x38) = buffer + size;
    size += (*(unsigned short *)(model + 0x3a) * 6 + 31) & ~31;
    fn_801A4D50(*link);
    return size;
}

extern void fn_801C8398(void *);

extern void *fn_800DF83C(void *, void *, int);

extern int fn_801A51B4(void *, void *, int);

int fn_801A4FD4(void *object, void *setup, void *extra, void *resource, void *buffer)
{
    unsigned char *actor = object;
    unsigned char *arg = setup;
    unsigned char *data = resource;
    int size = 0;
    int result;
    float scale, other_scale;
    *(unsigned int *)(actor + 0x8c) = *(unsigned int *)(arg + 4);
    actor[0x94] = arg[0xb];
    actor[0x95] = arg[0xf];
    *(unsigned int *)(actor + 0x2d0) = *(unsigned int *)(arg + 0x14);
    *(unsigned int *)(actor + 0x790) = *(unsigned int *)(arg + 0x24);
    actor[0x794] = arg[0x29];
    *(float *)(actor + 0x60) = *(float *)(actor + 0x184) = *(float *)(actor + 0x1f0) = *(float *)(actor + 0x19c) = *(float *)(arg + 0x18);
    *(float *)(actor + 0x64) = *(float *)(actor + 0x188) = *(float *)(actor + 0x1f4) = *(float *)(actor + 0x1a0) = *(float *)(arg + 0x1c);
    *(float *)(actor + 0x68) = *(float *)(actor + 0x18c) = *(float *)(actor + 0x1f8) = *(float *)(actor + 0x1a4) = *(float *)(arg + 0x20);
    *(float *)(actor + 0x25c) = *(float *)(actor + 0x1b4) = *(float *)(actor + 0x1c0) = *(float *)(arg + 0x18);
    *(float *)(actor + 0x260) = *(float *)(actor + 0x1b8) = *(float *)(actor + 0x1c4) = *(float *)(arg + 0x1c);
    *(float *)(actor + 0x264) = *(float *)(actor + 0x1bc) = *(float *)(actor + 0x1c8) = *(float *)(arg + 0x20);
    scale = *(float *)(arg + 0x10);
    *(float *)(actor + 0x1ac) = scale;
    *(float *)(actor + 0x200) = scale;
    *(float *)(actor + 0x194) = scale;
    *(float *)(actor + 0x70) = scale;
    other_scale = *(float *)(arg + 0x10);
    *(float *)(actor + 0x1e8) = other_scale;
    *(float *)(actor + 0x1dc) = other_scale;
    *(float *)(actor + 0x1d0) = other_scale;
    *(float *)(actor + 0x20c) = scale;
    *(float *)(actor + 0x2d4) = *(float *)(actor + 0x64);
    *(unsigned int *)(actor + 0x160) = *(unsigned int *)(data + 4);
    *(unsigned int *)(actor + 0x164) = *(unsigned int *)(data + 8);
    *(unsigned int *)(actor + 0x168) = *(unsigned int *)(data + 12);
    *(unsigned int *)(actor + 0x16c) = *(unsigned int *)(data + 16);
    actor[0x795] = data[3];
    *(float *)(actor + 0x2e0) = 10000.0f;
    if (*(unsigned int *)(actor + 0x8c) & 0x40000000)
        *(unsigned int *)(actor + 0x2c4) |= 0x20000;
    if (*(int *)(actor + 0x8c) < 0)
        *(unsigned int *)(actor + 0x2c4) |= 0x40000;
    fn_801C8398(actor);
    if (*(void **)(actor + 0x16c))
        *(void **)(actor + 0x304) = fn_800DF83C(*(void **)(actor + 0x16c), actor, -1);
    if (*(void **)(actor + 0x160)) {
        result = fn_801A51B4(actor, buffer, 1) + 31;
        size = result & ~31;
        if (result < 0)
            return (int)0x80000000;
        if (extra) {
            *(unsigned char **)(actor + 0x78c) = (unsigned char *)buffer + size;
            size += (int)extra;
        }
    } else {
        *(unsigned int *)(actor + 0x8c) &= ~4;
    }
    return (size + 31) & ~31;
}

struct ActorTextureResource;

int fn_801A51B4(void *object, void *buffer, int textures)
{
    typedef struct SetupVector { float x, y, z; } SetupVector;
    extern void *memset_like(void *, int, int);
    extern void *fn_8019BFA8(void);
    extern void *fn_8019C090(void);
    extern unsigned int fn_801A4EF8(void **, void *, unsigned char *);
    extern void fn_801A5484(void *, int, struct ActorTextureResource *, int);
    extern void *fn_8019D610(void *, int);
    extern void fn_801A596C(void *);
    extern void fn_801A5A08(void *);
    extern void fn_801C86F8(void *, float, float, float);
    extern void fn_801A4A6C(void *);
    extern void fn_801A6D74(void *, void *, void *);
    extern void fn_801A8990(void *);
    unsigned char *actor = object;
    unsigned char *model = 0;
    unsigned char *parts = 0;
    unsigned char *instance = 0;
    unsigned int size = 0;
    unsigned int i;
    unsigned char *table;
    unsigned char *node;

    memset_like(actor + 0x17c, 255, 8);
    if (actor[0x97] != 5) {
        table = *(unsigned char **)(actor + 0x160);
        for (i = 0; i < *(unsigned int *)table; i++) {
            model = (unsigned char *)(*(unsigned int *)(table + 4 + i * 4) + (unsigned int)table);
            if (i == 0)
                parts = *(unsigned char **)model;
            instance = fn_8019BFA8();
            if (!instance)
                return (int)0x80000000;
            *(unsigned char **)(instance + 4) = model;
            *(void **)(instance + 8) = *(void **)(actor + 0x164);
            *(unsigned char **)(instance + 0x40) = parts;
            size += (fn_801A4EF8((void **)(actor + 0xc8), instance,
                                 (unsigned char *)buffer + size) + 31) & ~31;
        }
    } else {
        model = *(unsigned char **)(actor + 0x170);
        parts = *(unsigned char **)model;
        instance = fn_8019BFA8();
        if (!instance)
            return (int)0x80000000;
        *(unsigned char **)(instance + 4) = model;
        *(void **)(instance + 8) = *(void **)(actor + 0x164);
        *(unsigned char **)(instance + 0x40) = parts;
        size = (fn_801A4EF8((void **)(actor + 0xc8), instance, buffer) + 31) & ~31;
    }
    actor[0x96] = model[0x19];
    if (textures)
        fn_801A5484(*(void **)(actor + 0x10c), *(int *)(actor + 0x110),
                   *(struct ActorTextureResource **)(instance + 8), 0);
    node = actor;
    parts = *(unsigned char **)(instance + 0x40);
    for (i = 0; i < actor[0x96]; i++) {
        unsigned char *next = fn_8019C090();
        if (!next)
            return (int)0x80000000;
        *(float *)(next + 0x60) = *(float *)(parts + 4);
        *(float *)(next + 0x64) = *(float *)(parts + 8);
        *(float *)(next + 0x68) = *(float *)(parts + 12);
        parts += 0x10;
        *(unsigned char **)(node + 0x84) = next;
        node = next;
    }
    parts = *(unsigned char **)(instance + 0x40);
    node = *(unsigned char **)(actor + 0x84);
    for (i = 0; i < actor[0x96]; i++) {
        int parent = *(signed char *)(parts + 1);
        parts += 0x10;
        if (parent < 0)
            *(unsigned char **)(node + 0xc8) = actor;
        else
            *(void **)(node + 0xc8) = fn_8019D610(*(void **)(actor + 0x84), parent);
        node = *(unsigned char **)(node + 0x84);
    }
    fn_801C8398(actor);
    fn_801A596C(actor);
    fn_801A5A08(actor);
    node = *(unsigned char **)(actor + 0x84);
    while (node) {
        fn_801C8398(node + 0xcc);
        *(float *)(node + 0xd8) = -*(float *)(node + 0xc);
        *(float *)(node + 0xe8) = -*(float *)(node + 0x1c);
        *(float *)(node + 0xf8) = -*(float *)(node + 0x2c);
        node = *(unsigned char **)(node + 0x84);
    }
    fn_801C86F8(actor, *(float *)(actor + 0x60), *(float *)(actor + 0x64), *(float *)(actor + 0x68));
    fn_801A596C(actor);
    fn_801A5A08(actor);
    node = *(unsigned char **)(actor + 0x84);
    while (node) {
        *(SetupVector *)(node + 0xac) = *(SetupVector *)(node + 0xa0);
        node = *(unsigned char **)(node + 0x84);
    }
    *(void (**)(void *))(actor + 0xc4) = fn_801A4A6C;
    fn_801A6D74(actor, *(void **)(actor + 0x84), *(void **)(actor + 0xc8));
    fn_801A8990(actor);
    return (size + 31) & ~31;
}

typedef struct ActorTextureImage {
    unsigned short height;
    unsigned short width;
    unsigned int format;
    void *image;
    unsigned int reserved_0c[2];
    unsigned int min_filter;
    unsigned int mag_filter;
    float lod_bias;
    unsigned char edge_lod;
    unsigned char min_lod;
    unsigned char max_lod;
    unsigned char unpacked;
} ActorTextureImage;

typedef struct ActorTextureDescriptor {
    ActorTextureImage *image;
    void *palette;
} ActorTextureDescriptor;

extern ActorTextureDescriptor *fn_801EEEB0(void *, unsigned int);

extern void fn_801EBC08(void *, void *, unsigned short, unsigned short, unsigned int, int, int, unsigned char);

extern void fn_801EBEC4(void *, unsigned int, unsigned int, float, float, float, unsigned char, unsigned char, int);

typedef struct ActorTextureResource {
    unsigned char pad[6];
    short count;
    ActorTextureDescriptor *descriptors;
} ActorTextureResource;

void fn_801A5484(void *objects, int limit, ActorTextureResource *resource, int all)
{
    short count = resource->count;
    int i;
    ActorTextureDescriptor *descriptor;
    unsigned char *object = objects;
    if (all == 0 && count > limit)
        count = limit;
    for (i = 0; i < count; i++) {
        descriptor = fn_801EEEB0(resource, i);
        fn_801EBC08(object, descriptor->image->image,
                   descriptor->image->width, descriptor->image->height,
                   descriptor->image->format, descriptor->image->reserved_0c[0],
                   descriptor->image->reserved_0c[1], 0);
        fn_801EBEC4(object, descriptor->image->min_filter,
                   descriptor->image->mag_filter,
                   (float)descriptor->image->min_lod,
                   (float)descriptor->image->max_lod,
                   descriptor->image->lod_bias, 0, descriptor->image->edge_lod, 0);
        object += 0x20;
    }
}
