#include "include_asm.h"

struct ScrSceneContext;

void fn_8011B954(void)
{
    /* Fields used by the scene resource setup; offsets follow the original accesses. */
    struct SceneSetupContext {
        unsigned char pad0[0xc];
        unsigned char *scr;
        unsigned char pad10[0xc];
        unsigned char *parts;
        unsigned char pad20[0x20];
        unsigned int scr_count;
        unsigned char pad44[0xc];
        unsigned int parts_count;
        unsigned char pad54[0xf8];
        float z;
        float x;
        float y;
        unsigned char pad158[0x4];
        unsigned char mode;
        unsigned char pad15d[0x8f3];
        unsigned char *data;
        unsigned char pada54[0x1c];
        unsigned int flags;
        unsigned char pada74[0x200];
        unsigned char *data_c74;
        unsigned char padc78[0x8];
        unsigned char *data_c80;
        unsigned char padc84[0x8];
        union { unsigned int word; signed char bytes[4]; } scene;
        unsigned char *data_c90;
        unsigned char padc94[0xc];
        unsigned int color;
        unsigned char padca4[0x1130];
        unsigned char *object;
        unsigned char *arr1;
        unsigned char *arr2;
        unsigned char *arr3;
        unsigned char *arr0;
        unsigned char pad1de8[0x44];
        unsigned char *data_1e2c;
        unsigned char *data_1e30;
        unsigned char pad1e34[0xc0];
        unsigned char *data_1ef4;
    };
    struct SceneStart {
        unsigned int unused, color;
        float z, x, y, unused14;
    };
    extern struct ScrSceneContext *lbl_803381B0;
    extern struct SceneStart *lbl_8023B7C4[];
    extern unsigned char lbl_802C6280[];
    extern const float lbl_80204E40[];
    extern void GXSetCopyClear(unsigned int *, unsigned int);
    extern void fn_801C8398(void *);
    extern unsigned int fn_800E3114(void);
    extern void *memset_like(void *, int, unsigned int);
    extern void fn_80006DD8(void *);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800DF83C(void *, void *, int);
    extern int fn_8011BCA8(void *, void *, void *, unsigned int);
    extern void *fn_800E2DF8(int, int);
    struct SceneStart *start;
    unsigned int color;
    unsigned int address, size;
    unsigned int base;
    unsigned char *header, *record;
    unsigned char *camera = lbl_802C6280;
#define CTX ((struct SceneSetupContext *)lbl_803381B0)
#define U32(p, o) (*(unsigned int *)((unsigned char *)(p) + (o)))
#define FLT(p, o) (*(float *)((unsigned char *)(p) + (o)))
    size = 0;
    if ((CTX->scene.word & 0xffff0000) == 0x00040000)
        CTX->flags |= 0x80000000;
    if ((CTX->scene.word & 0xffff0000) == 0x03010000)
        CTX->flags |= 0x80000000;
    if ((CTX->scene.word & 0xffff0000) == 0x05050000)
        CTX->flags |= 0x80000000;
    start = &lbl_8023B7C4[CTX->scene.bytes[0]][CTX->scene.bytes[1]];
    if (CTX->mode == 0) {
        CTX->x = start->x;
        CTX->y = start->y;
        CTX->z = start->z;
    }
    if ((unsigned char)CTX->scene.bytes[0] != 8)
        CTX->mode = size;
    FLT(camera, 0x2e0) = lbl_80204E40[0];
    FLT(camera, 0x188) = FLT(camera, 0x64) = FLT(camera, 0x2d4) = CTX->x;
    color = CTX->color = start->color;
    GXSetCopyClear(&color, 0xffffff);
    fn_801C8398((unsigned char *)CTX + 0x1dfc);
    address = fn_800E3114();
    size = 0xa000;
    memset_like(CTX->scr, 0, CTX->scr_count * 0x7c8);
    memset_like(CTX->parts, 0, CTX->parts_count * 0x54);
    /* Resource entries contain byte offsets relative to the resource base. */
    base = (unsigned int)CTX->data;
    header = (unsigned char *)(base + 4);
    CTX->data_c90 = (unsigned char *)(U32(header, 0) + base);
    U32(CTX->data_c90, 0x10) = address;
    fn_80006DD8((void *)address);
    record = CTX->arr0 = (unsigned char *)(U32(header, 8) + base);
    while (record < CTX->arr0 + 0xb00) {
        fn_800EA618(record + 0x20, 0, -2);
        record += 0x2c;
    }
    address += size;
    record = CTX->arr1 = (unsigned char *)(U32(header, 0x10) + base);
    while (record < CTX->arr1 + 0x600) {
        fn_800EA618(record + 0x28, 0, -2);
        record += 0x60;
    }
    record = CTX->arr2 = (unsigned char *)(U32(header, 0x18) + base);
    while (record < CTX->arr2 + 0x1800) {
        fn_800EA618(record + 0x28, 0, -2);
        record += 0x60;
    }
    record = CTX->arr3 = (unsigned char *)(U32(header, 0x20) + base);
    while (record < CTX->arr3 + 0x600) {
        fn_800EA618(record + 0x28, 0, -2);
        record += 0x60;
    }
    CTX->data_c74 = (unsigned char *)(U32(header, 0x28) + base);
    CTX->data_c80 = (unsigned char *)(U32(header, 0x30) + base);
    CTX->data_1ef4 = (unsigned char *)(U32(header, 0x38) + base);
    CTX->data_1e2c = (unsigned char *)(U32(header, 0x40) + base);
    CTX->data_1e30 = (unsigned char *)(U32(header, 0x60) + base);
    CTX->object = fn_800DF83C(CTX->data_1e2c, 0, -2);
    {
        void *list = (void *)(U32(header, 0x48) + base);
        void *scene = (void *)(U32(header, 0x50) + base);
        void *lookup = (void *)(U32(header, 0x58) + base);
        size += fn_8011BCA8(list, lookup, scene, address);
    }
    fn_800E2DF8(8, size);
#undef CTX
#undef U32
#undef FLT
}

struct ActorModelMotionVectors;

struct ActorTextureResource;

int fn_8011BCA8(void *list, void *lookup, void *scene, unsigned int buffer)
{
    extern struct ScrSceneContext *lbl_803381B0;
    extern void fn_801A4BD8(void *);
    extern void fn_801A4B78(unsigned int *);
    extern void *fn_8019C8AC(int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_801A5A78(void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801A8ABC(struct ActorModelMotionVectors *, float *, float *);
    extern int fn_801A51B4(void *, void *, int);
    extern void fn_8019C964(void *);
    extern void fn_801A5484(void *, int, struct ActorTextureResource *, int);
    unsigned char *header = list;
    unsigned char *table = lookup;
    unsigned char *scales;
    unsigned char *entry, *model, *actor, *scale;
    unsigned int *indices;
    int j;
    int used = 0;
    int first = 0;
    int i;
    float position[3], direction[3];
#define U32(p, o) (*(unsigned int *)((unsigned char *)(p) + (o)))
#define U16(p, o) (*(unsigned short *)((unsigned char *)(p) + (o)))
#define S16(p, o) (*(short *)((unsigned char *)(p) + (o)))
#define F32(p, o) (*(float *)((unsigned char *)(p) + (o)))
#define PTR(p, o) (*(unsigned char **)((unsigned char *)(p) + (o)))
    fn_801A4BD8(scene);
    indices = (unsigned int *)(table + 4);
    scales = header + S16(header, 2) * 4;
    entry = header + 4;
    for (i = 0; i < S16(header, 0); i++, entry += 20) {
        unsigned char *work = (unsigned char *)(buffer + used);
        for (j = 0; j < U32(table, 0); j++) {
            if (indices[j * 3 + 2] == U16(entry, 2))
                break;
        }
        model = (unsigned char *)(indices[j * 3] + (unsigned int)table);
        fn_801A4B78((unsigned int *)model);
        scale = scales + j * 8;
        actor = fn_8019C8AC(entry[3], -1);
        F32(actor, 0x60) = S16(entry, 8);
        F32(actor, 0x64) = S16(entry, 10);
        F32(actor, 0x68) = S16(entry, 12);
        if (U16(entry, 4) != 0xffff)
            fn_800EA618(actor + 0x250, PTR(lbl_803381B0, 12) + U16(entry, 4) * 0x7c8, -1);
        else
            fn_800EA618(actor + 0x250, 0, -3);
        fn_801A5A78(actor);
        fn_801C8A50((float *)PTR(actor, 0x254), (float *)(actor + 0x60), (float *)(actor + 0x19c));
        /* Each resource code is tested independently; some codes are rewritten. */
        for (j = 0; j < U16(model, 4); j++) {
            unsigned short *effect = (unsigned short *)(model + 6) + j;
            if ((*effect & 0x3f00) == 0x100) {
                U32(actor, 0x7a8) |= 1;
                F32(actor, 0x7ac) = (float)(*effect >> 14) * 3.1415927410125732f * 0.5f;
            }
            if ((*effect & 0x3f00) == 0x200) {
                U32(actor, 0x7a8) |= 0x10;
                U32(model, 0x20) |= 1;
            }
            if ((*effect & 0x3f00) == 0x300) {
                U32(actor, 0x8c) |= 0x10;
                U32(actor, 0x7a8) |= 0x20;
                F32(actor, 0x7b0) = 1600.0f;
                F32(actor, 0x7b4) = 1000.0f;
            }
            if ((*effect & 0x3f00) == 0x700) {
                U32(actor, 0x8c) |= 0x10;
                U32(actor, 0x7a8) |= 2;
                F32(actor, 0x7ac) = (float)(*effect >> 14) * 3.1415927410125732f * 0.5f;
            }
            if ((*effect & 0x3f00) == 0x1800) {
                U32(actor, 0x8c) |= 0x10;
                U32(actor, 0x7a8) |= 4;
            }
            if ((*effect & 0x3f00) == 0x1200) {
                U32(actor, 0x8c) |= 0x10;
                actor[0x277] = *effect;
            }
            if ((*effect & 0x3f00) == 0x500) {
                U32(actor, 0x8c) |= 0x10;
                U32(actor, 0x7a8) |= 8;
            }
            if ((*effect & 0x3f00) == 0xe00)
                S16(actor, 0x2c8) = ((int)(*effect & 255) << 10) / 255 + 21;
            if ((*effect & 0x3f00) == 0xb00) {
                U32(actor, 0x8c) |= 0x10;
                U32(actor, 0x7a8) |= 0x40;
                *effect = 3;
                F32(actor, 0x7c0) = 2.0f;
            }
            if ((*effect & 0x3f00) == 0x900)
                U32(actor, 0x7a8) |= 0x80;
            if ((*effect & 0x3f00) == 0x800) {
                U32(actor, 0x7a8) |= 0x100;
                U32(actor, 0x8c) |= 0x40;
            }
            if ((*effect & 0x3f00) == 0x400)
                U32(actor, 0x7a8) |= 0x200;
        }
        U32(actor, 0x278) = U32(actor, 0x274);
        position[0] = S16(entry, 14);
        position[1] = S16(entry, 16);
        position[2] = S16(entry, 18);
        direction[0] = S16(scale, 0);
        direction[1] = S16(scale, 2);
        direction[2] = S16(scale, 4);
        fn_801A8ABC((struct ActorModelMotionVectors *)actor, position, direction);
        U16(actor, 0x7b8) = U16(entry, 2);
        PTR(actor, 0x170) = model;
        PTR(actor, 0x164) = scene;
        actor[0x2c1] = 1;
        U32(actor, 0x160) = 0;
        used += (fn_801A51B4(actor, work, 0) + 31) & ~31;
        if (used < 0) {
            fn_8019C964(actor);
            break;
        }
        if (!first) {
            first = 1;
            fn_801A5484(PTR(actor, 0x10c), U32(actor, 0x110), (struct ActorTextureResource *)PTR(PTR(actor, 0xc8), 8), 1);
        }
    }
    return used;
#undef U32
#undef U16
#undef S16
#undef F32
#undef PTR
}

struct ScrSceneRecord;

void fn_8011C268(void)
{
    /* Partial layout views follow the original scene and record accesses. */
    typedef struct { float x, y, z; } SceneVector;
    struct SceneUpdateRecord {
        unsigned char pad0[0x70];
        float angle;
        unsigned char pad74[0x8c-0x74];
        unsigned int flags;
        unsigned char pad90[0x19c-0x90];
        SceneVector position;
        unsigned char pad1a8[0x274-0x1a8];
        union { unsigned int word; unsigned char bytes[4]; } current;
        unsigned int original;
        unsigned char pad27c[0x340-0x27c];
        float radius;
        unsigned char pad344[0x7a8-0x344];
        unsigned int effects;
        float effect_angle, far_distance, near_distance;
        unsigned int unused7b8;
        float phase, step;
        unsigned int unused7c4;
    };
    struct SceneUpdateContext {
        unsigned char pad0[0xc];
        struct SceneUpdateRecord *records;
        unsigned char pad10[0x30];
        unsigned int count;
        unsigned char pad44[0xa70-0x44];
        unsigned int flags_a70;
        unsigned char pada74[0xa8c-0xa74];
        unsigned int flags_a8c;
        unsigned char pada90[0x19e8-0xa90];
        SceneVector camera;
        unsigned char pad19f4[0x1ab8-0x19f4];
        SceneVector target;
        unsigned char pad1ac4[0x1dcc-0x1ac4];
        unsigned char *object;
        unsigned char pad1dd0[0x1df8-0x1dd0];
        float fade;
    };
    extern struct ScrSceneContext *lbl_803381B0;
    extern int fn_8011C75C(struct ScrSceneRecord *);
    extern double func_801B527C(double);
    extern float fn_800E91BC(void *, void *);
    extern float fn_800EA2D4(float);
    extern float fn_800DEFE4(float *, float *, float *, float *, int);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern float fn_801C8D4C(float *, float *);
    extern void fn_801A5A78(void *);
    unsigned char *object = ((struct SceneUpdateContext *)lbl_803381B0)->object;
    struct SceneUpdateRecord *record;
    SceneVector a, b, c, out;
    float matrix[12];
    int update, skip;
    float value;
#define CTX ((struct SceneUpdateContext *)lbl_803381B0)
#define SCENE ((unsigned char *)lbl_803381B0)
#define ALPHA(p) ((p)->current.bytes[3])
    if (CTX->flags_a8c & 0x8000000) {
        if (CTX->fade > 1.1920928955078125e-7f)
            CTX->fade -= 0.02f;
    } else {
        if (CTX->fade < 1.0f)
            CTX->fade += 0.02f;
    }
    for (record = CTX->records;
         record < CTX->records + CTX->count;
         ++record) {
        switch (record->flags & 3) {
        default:
            continue;
        case 3:
            break;
        }
        if (record->flags & 0x80)
            continue;
        update = 0;
        skip = 0;
        if ((CTX->flags_a70 & 0x8000000) && (record->effects & 0x200)) {
            record->current.word = record->original;
            record->flags |= 4;
            skip = 1;
        }
        if (record->effects && !skip) {
            if (record->effects & 0x40) {
                record->phase += record->step;
                record->current.word = record->original;
                if (record->phase >= 360.0f)
                    record->phase -= 360.0f;
                ALPHA(record) = (int)((func_801B527C(record->phase*3.1415927410125732f/180.0f)+1.0)*254.0*0.5);
            }
            if (record->effects & 1) {
                record->angle = fn_800E91BC(SCENE+0x1ab8,SCENE+0x19e8)-record->effect_angle;
                update = 1;
                record->angle = fn_800EA2D4(record->angle);
            }
            if ((record->effects & 8) && !fn_8011C75C((struct ScrSceneRecord *)record)) {
                record->current.word = record->original;
                a = CTX->camera;
                b = *(SceneVector *)(object+0x60);
                c = record->position;
                a.y = 0.0f;
                b.y = 0.0f;
                c.y = 0.0f;
                value = fn_800DEFE4((float *)&c,(float *)&a,(float *)&b,(float *)&out,2);
                if (value != -1.0f && value < record->radius)
                    ALPHA(record) = (int)(value/record->radius*224.0f+32.0f);
                else
                    ALPHA(record) = 254;
            }
            if (record->effects & 0x20) {
                record->current.word = record->original;
                record->flags |= 4;
                value = func_801B5900(fn_800E90EC(&record->position,object+0x60));
                if (value < record->far_distance) {
                    record->flags |= 4;
                    ALPHA(record) = (int)((value-record->near_distance)/(record->far_distance-record->near_distance)*254.0f);
                }
                if (value < record->near_distance) {
                    record->flags &= ~4;
                    ALPHA(record) = 0;
                }
            }
            if (record->effects & 2) {
                record->flags |= 4;
                record->current.word = record->original;
                a.x = 0.0f;
                a.y = 0.0f;
                a.z = 1.0f;
                fn_801C85D8(matrix, 'y', record->effect_angle);
                fn_801C8A50(matrix,(float *)&a,(float *)&a);
                fn_801C8C84((float *)(SCENE+0x19e8),(float *)(SCENE+0x1ab8),(float *)&b);
                a.y = 0.0f;
                b.y = 0.0f;
                fn_800EA3D0((float *)&a,(float *)&a);
                fn_800EA3D0((float *)&b,(float *)&b);
                ALPHA(record) = (int)(__builtin_fabsf(fn_801C8D4C((float *)&b,(float *)&a))*254.0f);
                if (ALPHA(record) < 48) {
                    record->flags &= ~4;
                    ALPHA(record) = 0;
                }
            }
            if (record->effects & 4) {
                record->current.word = record->original;
                record->flags |= 4;
                value = __builtin_fabs(record->position.y-CTX->camera.y);
                if (value < 100.0f) {
                    ALPHA(record) = (int)(value*254.0f/100.0f);
                    if (ALPHA(record) < 48) {
                        record->flags &= ~4;
                        ALPHA(record) = 0;
                    }
                }
            }
            if (record->effects & 0x80)
                fn_8011C75C((struct ScrSceneRecord *)record);
        }
        if (update)
            fn_801A5A78(record);
    }
#undef CTX
#undef SCENE
#undef ALPHA
}

typedef struct ScrSceneRecord {
    unsigned char pad0[0x8c];
    unsigned int flags;
    unsigned char pad90[0x274-0x90];
    union { unsigned int word; unsigned char bytes[4]; } current;
    union { unsigned int word; unsigned char bytes[4]; } original;
} ScrSceneRecord;

typedef struct ScrSceneContext {
    unsigned char pad0[0xa8c];
    unsigned int flags_a8c;
    unsigned char pada90[0xa9c-0xa90];
    unsigned int flags_a9c;
    unsigned char padaa0[0x1bf6-0xaa0];
    unsigned char mode;
    unsigned char pad1bf7[0x1df8-0x1bf7];
    float fade;
} ScrSceneContext;

typedef struct ScrSceneOther {
    unsigned char pad0[0xdc];
    unsigned char state;
} ScrSceneOther;

extern ScrSceneContext *lbl_803381B0;

extern ScrSceneOther *lbl_80338248;

int fn_8011C75C(ScrSceneRecord *record)
{
    ScrSceneContext *context = lbl_803381B0;
    record->current.word = record->original.word;
    record->flags |= 4;
    if (context->flags_a9c & 0x1c00000) {
        /* The original retains this test although both paths clear bit 2. */
        if (lbl_80338248->state != 0) {
            record->flags &= ~4;
        } else {
            record->flags &= ~4;
        }
        return 1;
    }
    if (context->mode == 2) {
        record->flags &= ~4;
        return 1;
    }
    if (context->flags_a8c & 0x8000000) {
        if (context->fade > 0.00000011920928955078125f) {
            record->current.bytes[3] = (int)(record->original.bytes[3] * context->fade);
        } else {
            record->flags &= ~4;
        }
        return 1;
    }
    {
        float fade = context->fade;
        if (fade < 1.0f) {
            record->flags |= 4;
            record->current.bytes[3] = (int)(record->original.bytes[3] * fade);
        }
    }
    return 0;
}
