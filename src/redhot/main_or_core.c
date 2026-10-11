#include "include_asm.h"

extern unsigned char *lbl_803381B0;
extern int fn_800EA708(void **, int, int);
extern void fn_800E01F8(void *);

void fn_800E0178(void) {
    void *objects[256];
    int count;
    short i;
    if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x400)) {
        count = fn_800EA708(objects, 3, 0x80);
        for (i = 0; i < count; i++) {
            if (*(unsigned int *)((unsigned char *)objects[i] + 0x8c) & 0x800)
                fn_800E01F8(objects[i]);
        }
    }
}

typedef struct JointVec { float x, y, z; } JointVec;

typedef struct JointObject {
    float matrix[12];
    unsigned char pad30[0x30];
    JointVec translation;
    JointVec rotation;
    unsigned char pad78[0xc];
    struct JointObject *next;
    unsigned char pad88[0x18];
    JointVec position;
    unsigned char padac[0x18];
    unsigned int flags;
    float *parent_matrix;
    unsigned char padcc[0x30];
    float offset;
    float length;
    float local_matrix[12];
    float direction[3];
    unsigned char pad140[0x638];
    float tolerance;
} JointObject;

extern float fn_800E90A4(float *, float *);

extern float func_801B5900(float);

extern float func_801B5478(float);

extern void fn_801C8AA4(float *, float *, float *);

extern void fn_801C8C84(float *, float *, float *);

extern void fn_800E0550(const float *, const float *, float [3][4]);

extern void fn_801C83C4(float *, float *, float *);

extern void fn_800F89C4(float *, void *);

extern void fn_800EA3D0(float *, float *);

extern void fn_801C8CA8(float *, float *, float);

extern void fn_801C8C60(float *, float *, float *);

void fn_800E01F8(void *arg) {
    float delta[3];
    float direction[3];
    float matrix[3][4];
    float clamp[3];
    JointVec rotation;
    JointObject *root = arg;
    JointObject *a = root->next;
    while (a) {
        if (a->flags & 4) {
            JointObject *b = a->next;
            JointObject *c = b->next;
            if (c->position.y > c->offset + root->tolerance) goto next;
            if (c->position.y < c->offset - root->tolerance) goto next;
            {
                float distance, first, second;
                c->matrix[7] = c->position.y = c->offset + (c->position.y - root->translation.y);
                c->matrix[3] = c->position.x;
                c->matrix[11] = c->position.z;
                b->rotation.x = b->rotation.y = b->rotation.z = 0.0f;
                a->rotation.x = a->rotation.y = a->rotation.z = 0.0f;
                distance = func_801B5900(fn_800E90A4(&a->position.x, &c->position.x));
                first = b->length;
                second = c->length;
                if (distance < first + second) {
                    float d2 = distance * distance;
                    float a2 = first * first;
                    float b2 = second * second;
                    float cos_a = (a2 + d2 - b2) / ((first + first) * distance);
                    float cos_b = (b2 + a2 - d2) / ((second + second) * first);
                    float angle_a, angle_b;
                    if (cos_a < -1.0f) cos_a = -1.0f;
                    if (cos_a > 1.0f) cos_a = 1.0f;
                    if (cos_b < -1.0f) cos_b = -1.0f;
                    if (cos_b > 1.0f) cos_b = 1.0f;
                    angle_a = func_801B5478(cos_a);
                    angle_b = func_801B5478(cos_b) - 3.1415927f;
                    if (!(a->flags & 8)) {
                        angle_a = -angle_a;
                        angle_b = -angle_b;
                    }
                    if (a->flags & 0x20) {
                        a->rotation.x = angle_a;
                        b->rotation.x = angle_b;
                    } else if (a->flags & 0x40) {
                        a->rotation.y = angle_a;
                        b->rotation.y = angle_b;
                    } else {
                        a->rotation.z = angle_a;
                        b->rotation.z = angle_b;
                    }
                }
                fn_801C8AA4(a->matrix, a->direction, direction);
                fn_801C8C84(&c->position.x, &a->position.x, delta);
                fn_800E0550(delta, direction, matrix);
                fn_801C83C4(matrix[0], a->local_matrix, matrix[0]);
                rotation = a->rotation;
                fn_800F89C4(a->matrix, &rotation);
                fn_801C83C4(matrix[0], a->matrix, a->matrix);
                a->matrix[3] = a->position.x;
                a->matrix[7] = a->position.y;
                a->matrix[11] = a->position.z;
                rotation = b->rotation;
                fn_800F89C4(b->matrix, &rotation);
                b->matrix[3] = b->translation.x;
                b->matrix[7] = b->translation.y;
                b->matrix[11] = b->translation.z;
                fn_801C83C4(b->parent_matrix, b->matrix, b->matrix);
                b->position.x = b->matrix[3];
                b->position.y = b->matrix[7];
                b->position.z = b->matrix[11];
                distance = func_801B5900(fn_800E90A4(&c->position.x, &b->position.x));
                if (distance > c->length) {
                    fn_801C8C84(&c->position.x, &b->position.x, clamp);
                    fn_800EA3D0(clamp, clamp);
                    fn_801C8CA8(clamp, clamp, c->length);
                    fn_801C8C60(clamp, &b->position.x, &c->position.x);
                    c->matrix[3] = c->position.x;
                    c->matrix[7] = c->position.y;
                    c->matrix[11] = c->position.z;
                }
            }
        }
next:
        a = a->next;
    }
}

extern void fn_801C8CC4(const float *, float *);
extern void fn_801C8D6C(const float *, const float *, float *);
extern void fn_801C8398(void *);

void fn_800E0550(const float *first, const float *second, float matrix[3][4]) {
    float a[3], b[3], c[3];
    fn_801C8CC4(second, a);
    fn_801C8CC4(first, c);
    fn_801C8D6C(c, a, b);
    fn_801C8CC4(b, b);
    fn_801C8D6C(b, c, a);
    fn_801C8CC4(a, a);
    fn_801C8398(matrix);
    matrix[0][0] = a[0];
    matrix[1][0] = a[1];
    matrix[2][0] = a[2];
    matrix[0][1] = b[0];
    matrix[1][1] = b[1];
    matrix[2][1] = b[2];
    matrix[0][2] = c[0];
    matrix[1][2] = c[1];
    matrix[2][2] = c[2];
}

extern void fn_801C8CC4(const float *, float *);

extern void fn_801C8D6C(const float *, const float *, float *);

extern void fn_801C8398(void *);

void fn_800E0624(const float *first, const float *second, float matrix[3][4]) {
    float x[3], y[3], z[3];
    fn_801C8CC4(second, y);
    fn_801C8CC4(first, z);
    fn_801C8D6C(y, z, x);
    fn_801C8CC4(x, x);
    fn_801C8D6C(z, x, y);
    fn_801C8CC4(y, y);
    fn_801C8398(matrix);
    matrix[0][0] = x[0];
    matrix[1][0] = x[1];
    matrix[2][0] = x[2];
    matrix[0][1] = y[0];
    matrix[1][1] = y[1];
    matrix[2][1] = y[2];
    matrix[0][2] = z[0];
    matrix[1][2] = z[1];
    matrix[2][2] = z[2];
}

struct CoreEntry;

void fn_800E06F8(void) {
    extern struct CoreEntry *fn_800E0794(float, int, float, float, float, float);
    fn_800E0794(-45.0f, -1, 97.0f, 117.99999f, 400.0f, 0.0f);
}

void fn_800E0744(int index) {
    extern unsigned char *lbl_803381B0;
    struct Item { unsigned int flags; float x,y,z,w,pad14,value; unsigned char pad1c[8]; int owner; unsigned int pad28; };
    struct Item *item = *(struct Item**)(lbl_803381B0 + 0x18) + index;
    item->x = -45.0f;
    item->y = 97.0f;
    item->z = 117.99999f;
    item->w = 400.0f;
    item->value = 0.0f;
}

typedef struct CoreEntry {
    unsigned int flags;
    float x;
    float y;
    float z;
    float w;
    float reserved14;
    float value;
    unsigned char reserved1c[8];
    int owner;
    unsigned int reserved28;
} CoreEntry;

extern CoreEntry *fn_8019CC28(void);

CoreEntry *fn_800E0794(float x, int owner, float y, float z, float w, float value) {
    CoreEntry *entry = fn_8019CC28();
    if (!entry) return 0;
    entry->flags = 1;
    entry->x = x;
    entry->y = y;
    entry->z = z;
    entry->w = w;
    entry->value = value;
    entry->owner = owner;
    return entry;
}

extern void fn_800F8B00(float *, void *, float *, float *, float *, int);

extern void fn_801C8A50(float *, float *, float *);

extern float lbl_80201A98[], lbl_80201AA8[], lbl_80201AAC[];

void fn_800E0830(unsigned char *object, CoreEntry *entry, float *result) {
    float vector[3];
    float translation[3];
    float matrix[12];
    unsigned char *parent;
    float scale;
    short size;
    if (entry->flags & 1) {
        parent = *(unsigned char **)(object + 0x250);
        if (parent) {
            scale = *(float *)(parent + 0x78);
            if (scale < lbl_80201A98[0]) scale = lbl_80201A98[0];
            size = *(short *)(parent + 0x2ca) * scale;
        } else {
            scale = *(float *)(object + 0x78);
            if (scale < lbl_80201A98[0]) scale = lbl_80201A98[0];
            size = *(short *)(object + 0x2ca) * scale;
        }
        vector[0] = entry->x * size;
        vector[1] = (entry->y + lbl_80201AA8[0]) * size;
        vector[2] = entry->z * size;
        if (*(unsigned int *)(lbl_803381B0 + 0xa70) & 1)
            vector[1] = entry->y * size;
        translation[2] = translation[1] = translation[0] = lbl_80201AAC[0];
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x2000))
            translation[1] = *(float *)(object + 0x70) - *(float *)(object + 0x194);
        translation[1] += entry->value;
        fn_800F8B00(matrix, lbl_803381B0 + 0x4e1bc, 0, translation, 0, 0);
        fn_801C8A50(matrix, vector, result);
    }
}

typedef struct CoreVec3 { float x, y, z; } CoreVec3;

extern const CoreVec3 lbl_80201AB0;

extern const float lbl_80201ABC[], lbl_80201AC0[], lbl_80201AC4[], lbl_80201AC8[], lbl_80201ACC[];

extern void *fn_8019D610(void *, int);

extern void fn_801C8C60(float *, float *, float *);

extern void fn_801C87F8(float *, float *, float *, float *);

extern unsigned int fn_801C84E0(float *, float *);

extern void fn_801C8C84(float *, float *, float *);

extern void fn_800EA3D0(float *, float *);

extern float fn_800E92EC(void *, void *);

extern void fn_801C85D8(float *, char, float);

extern void fn_801C8A50(float *, float *, float *);

void fn_800E09D8(unsigned char *object, float *input, float *first, float *second) {
    float matrix[12];
    float rotation[12];
    CoreVec3 up = lbl_80201AB0;
    CoreVec3 delta;
    CoreVec3 direction;
    CoreVec3 angles;
    CoreVec3 normalized;
    CoreVec3 position;
    unsigned char *node = fn_8019D610(*(void **)(object + 0x84), 0);
    position = *(CoreVec3 *)(node + 0xa0);
    if (*(CoreVec3 **)(object + 0x2cc))
        position = **(CoreVec3 **)(object + 0x2cc);
    if (*(unsigned int *)(lbl_803381B0 + 0xa70) & 1)
        fn_801C8C60(input, (float *)(object + 0x60), first);
    else
        fn_801C8C60(input, (float *)&position, first);
    fn_801C87F8(matrix, (float *)&position, (float *)&up, (float *)(lbl_803381B0 + 0x19e8));
    matrix[3] = lbl_80201ABC[0];
    matrix[7] = lbl_80201ABC[0];
    matrix[11] = lbl_80201ABC[0];
    fn_801C84E0(matrix, matrix);
    fn_801C8C84((float *)&position, (float *)(lbl_803381B0 + 0x19e8), (float *)&delta);
    fn_800EA3D0((float *)&delta, (float *)&delta);
    fn_800EA3D0(input, (float *)&normalized);
    angles.y = __builtin_fabsf(fn_800E92EC(&normalized, &delta));
    if (angles.y > lbl_80201AC0[0])
        angles.y = lbl_80201AC4[0] - angles.y;
    angles.y /= lbl_80201AC8[0];
    if (fn_800E92EC(&normalized, &delta) > lbl_80201ABC[0])
        angles.y = -angles.y;
    fn_801C85D8(rotation, 0x79, angles.y);
    direction.x = lbl_80201ABC[0];
    direction.y = lbl_80201ABC[0];
    direction.z = lbl_80201ACC[0];
    fn_801C8A50(matrix, (float *)&direction, (float *)&direction);
    fn_801C8A50(rotation, (float *)&direction, (float *)&direction);
    fn_801C8C60((float *)&direction, (float *)&position, second);
    fn_801C8A50((float *)(lbl_803381B0 + 0x1a58), first, first);
    fn_801C8A50((float *)(lbl_803381B0 + 0x1a58), second, second);
}

void fn_800E0C1C(void) {
    extern volatile int lbl_803381A8, lbl_803381A4, lbl_803381A0;
    extern volatile unsigned char lbl_803381AC;
    lbl_803381A8 = -1;
    lbl_803381A4 = lbl_803381A8;
    lbl_803381A0 = lbl_803381A4;
    lbl_803381AC = 0;
}

void title_data_load(void) {
    extern unsigned char *lbl_803381B0;
    extern volatile int lbl_803381A4;
    extern unsigned char lbl_802D95D0[];
    extern char lbl_80201AD0[];
    extern int fn_8000ACA4(const char*, unsigned int, unsigned int, int);
    unsigned int *work = (unsigned int*)lbl_803381B0;
    work[0x580/4] = 0x808d0000;
    work[0x584/4] = *(unsigned int*)lbl_802D95D0;
    lbl_803381A4 = fn_8000ACA4(lbl_80201AD0, 0x811f8000, 0x600000, 1);
}

extern int fn_8000ACF8(void);

extern int fn_8000AD08(void);

extern volatile int lbl_803381A4;

extern int fn_8000B844(int, int, int, int);

extern void fn_800C468C(int);

extern void *fn_800E1464(void *, int, void *);

extern void fn_800C4898(void *, int);

extern unsigned short lbl_802D9608[];

typedef struct CoreResources { unsigned char reserved[0x10]; void *resource; unsigned char tail[0xc]; } CoreResources;

extern CoreResources lbl_802DDEB4[];

extern void *fn_800E14C0(void *, void *, int, void *);

extern void fn_801269BC(int, void *);

int fn_800E0C94(void) {
    CoreResources *resources;
    int first = fn_8000ACF8();
    int second = fn_8000AD08();
    if (first < 0 || second < 0) {
fail:
        return 0;
    }
    if (fn_8000B844(lbl_803381A4, 0, 0, 0) != 1) goto fail;
    fn_800C468C(0);
    fn_800C4898(fn_800E1464((void *)0x811f8000, 2, 0), 1);
    lbl_802D9608[0] = 0;
    resources = &lbl_802DDEB4[1];
    resources->resource = fn_800E14C0((void *)0x811f8000, (void *)0x600000, 6, 0);
    fn_801269BC(1, fn_800E1464((void *)0x811f8000, 4, 0));
    return 1;
}

void fn_800E0D70(void) {
    extern unsigned char *lbl_803381B0;
    extern volatile int lbl_803381A8;
    extern char lbl_80201AE4[];
    extern int fn_8000ACA4(const char*, unsigned int, unsigned int, int);
    *(unsigned int*)(lbl_803381B0 + 0x580) = 0x808d0000;
    lbl_803381A8 = fn_8000ACA4(lbl_80201AE4, 0x811f8000, 0x600000, 1);
}

extern int fn_8000ACF8(void);

extern volatile int lbl_803381A8;

extern int fn_8000B844(int, int, int, int);

extern void fn_800C468C(int);

extern void* fn_800E1464(void*, int, void*);

extern void fn_800C4898(void*, int);

int fn_800E0DB8(void) {
    if (fn_8000ACF8() < 0) {
fail:
        return 0;
    }
    if (fn_8000B844(lbl_803381A8, 0, 0, 0) != 1) goto fail;
    fn_800C468C(0);
    fn_800C4898(fn_800E1464((void*)0x811F8000, 2, 0), 1);
    return 1;
}

void fn_800E0E2C(void) {
    extern volatile unsigned char lbl_803381AC;
    extern unsigned char lbl_802D95D0[];
    extern volatile int lbl_803381A0;
    extern unsigned char *lbl_803381B0;
    volatile struct State *work = (volatile struct State*)lbl_803381B0;
    struct State { unsigned char pad0[0x580]; 
                   unsigned int base, length, a588, a58c, a590, first, second, third, fourth; unsigned char pad5a4[0x4a4];unsigned int a48,a4c; };


    
    lbl_803381AC = 0;
    lbl_803381A0 = -1;
    work->base = 0x808d0000;
    {
    unsigned int length = *(unsigned int*)lbl_802D95D0;
    work->a4c = 0;
    work->length = length;
}

    work->a588 = 0;
    work->a58c = 0;
    work->third = 0;
    work->fourth = 0;
    work->first = 0;
    work->second = 0;
    work->a48 = 0;
}

extern volatile unsigned char lbl_803381AC;

extern volatile int lbl_803381A0;

extern unsigned int lbl_802D95D0[];

extern char lbl_80201AF4[], lbl_80201B04[], lbl_80201B14[], lbl_80201B24[], lbl_80201B34[];

extern void fn_8000BE1C(int);

extern void fn_8000BA48(void);

extern void fn_800E3330(int);

extern int fn_800E0FF0(void);

extern int fn_8000ACA4(const char *, unsigned int, unsigned int, int);

extern int fn_8000AD08(void);

void fn_800E0E7C(int async) {
    unsigned char *base;
    int stage;
    if (lbl_803381AC == 1) {
        fn_8000BE1C(6);
        while (!fn_800E0FF0()) {
            fn_8000BA48();
            fn_800E3330(1);
        }
    } else if (*(int *)(lbl_803381B0 + 0x588) == 0) {
        fn_8000BE1C(7);
        base = lbl_803381B0;
        *(unsigned int *)(base + 0x580) = 0x808D0000;
        *(unsigned int *)(base + 0x584) = lbl_802D95D0[0];
        lbl_803381AC = 1;
        *(unsigned int *)(base + 0x588) = *(unsigned int *)(base + 0x580);
        *(unsigned int *)(base + 0x58c) = *(unsigned int *)(base + 0x584);
        *(int *)(base + 0x59c) = 0;
        *(int *)(base + 0x5a0) = 0;
        stage = (signed char)base[0x15d];
        if (stage == 0)
            lbl_803381A0 = fn_8000ACA4(lbl_80201AF4, *(unsigned int *)(base + 0x580), *(unsigned int *)(base + 0x584), async);
        else if (stage == 6)
            lbl_803381A0 = fn_8000ACA4(lbl_80201B04, *(unsigned int *)(base + 0x580), *(unsigned int *)(base + 0x584), async);
        else if (stage == 7)
            lbl_803381A0 = fn_8000ACA4(lbl_80201B14, *(unsigned int *)(base + 0x580), *(unsigned int *)(base + 0x584), async);
        else if (stage == 8)
            lbl_803381A0 = fn_8000ACA4(lbl_80201B24, *(unsigned int *)(base + 0x580), *(unsigned int *)(base + 0x584), async);
        else if (stage == 4)
            lbl_803381A0 = fn_8000ACA4(lbl_80201B34, *(unsigned int *)(base + 0x580), *(unsigned int *)(base + 0x584), async);
        if (!async) {
            *(unsigned int *)(lbl_803381B0 + 0x580) += (fn_8000ACF8() + 31) & ~31;
            *(unsigned int *)(lbl_803381B0 + 0x584) += (fn_8000AD08() + 31) & ~31;
            lbl_803381AC = 0;
        }
    }
}

extern int fn_8000AD08(void);

extern volatile int lbl_803381A0;

extern volatile unsigned char lbl_803381AC;

int fn_800E0FF0(void) {
    int first = fn_8000ACF8();
    int second = fn_8000AD08();
    unsigned char *base;
    if (first < 0 || second < 0) {
fail:
        return 0;
    }
    if (fn_8000B844(lbl_803381A0, 0, 0, 0) != 1)
        goto fail;
    base = lbl_803381B0;
    *(unsigned int *)(base + 0x580) += (first + 31) & ~31;
    *(unsigned int *)(base + 0x584) += (second + 31) & ~31;
    lbl_803381AC = 0;
    return 1;
}

extern void fn_8000BE1C(int);

extern unsigned int fn_8000AC3C(void *, void *, int);

extern void fn_801A4B78(void *);

extern void fn_801A4BD8(void *);

extern void memset_like(void *, int, int, ...);

typedef struct StageResource {
    short id;
    short pad;
    unsigned int *models;
    void *second;
    void *third;
    unsigned int reserved;
    unsigned int size;
} StageResource;

typedef struct StageResources {
    unsigned int a, b;
    StageResource *resource;
} StageResources;

typedef struct StageFiles {
    void *a, *b, *c;
    unsigned int d, e, extra;
} StageFiles;

extern StageFiles lbl_80226650[];

void fn_800E1090(void) {
    unsigned char *base = lbl_803381B0;
    StageResources *work;
    unsigned int size;
    if (base[0x15e] != base[0x15d] || *(unsigned int *)(base + 0x59c) == 0) {
        fn_8000BE1C(5);
        {
            unsigned char *base = lbl_803381B0;
            *(unsigned int *)(base + 0x59c) = *(unsigned int *)(base + 0x580);
            *(unsigned int *)(base + 0x5a0) = *(unsigned int *)(base + 0x584);
            *(unsigned int *)(base + 0x594) = 0;
            *(unsigned int *)(base + 0x598) = 0;
            if (!(base[0x15d] & 0x80)) base[0x15e] = base[0x15d];
        }
        work = (StageResources *)(lbl_803381B0 + 0x5a4);
        memset_like(work, 0, 12);
        memset_like(lbl_803381B0 + 0x5b0, 0, 192);
        {
            unsigned char *base = lbl_803381B0;
            work->resource = (StageResource *)(base + 0x5b0);
            *(short *)(base + 0x5b0) = (signed char)base[0x15d];
            work->resource->models = *(unsigned int **)(base + 0x580);
            size = fn_8000AC3C(lbl_80226650[(signed char)base[0x15d]].a, work->resource->models, 0);
        }
        {
            unsigned char *base = lbl_803381B0;
            *(unsigned int *)(base + 0x580) += (size + 31) & ~31U;
            work->resource->second = *(void **)(base + 0x580);
            size = fn_8000AC3C(lbl_80226650[(signed char)base[0x15d]].b, work->resource->second, 0);
        }
        {
            unsigned char *base = lbl_803381B0;
            *(unsigned int *)(base + 0x580) += (size + 31) & ~31U;
            work->resource->third = *(void **)(base + 0x580);
            size = fn_8000AC3C(lbl_80226650[(signed char)base[0x15d]].c, work->resource->third, 0);
        }
        {
            unsigned char *base = lbl_803381B0;
            *(unsigned int *)(base + 0x580) += (size + 31) & ~31U;
        }
        work->resource->reserved = 0;
        {
            unsigned int *models = work->resource->models;
            unsigned int i;
            if (models) {
                for (i = 0; i < models[0]; i++) fn_801A4B78((unsigned char *)(models[i + 1] + (unsigned int)models));
            }
        }
        if (work->resource->second) fn_801A4BD8(work->resource->second);
        {
            unsigned int *models = work->resource->models;
            unsigned int i;
            work->resource->size = 0;
            if (models) {
                for (i = 0; i < models[0]; i++) {
                    unsigned char *model = (unsigned char *)(models[i + 1] + (unsigned int)models);
                    work->resource->size += (*(unsigned short *)(model + 0x38) * 6 + 31) & ~31U;
                    work->resource->size += (*(unsigned short *)(model + 0x38) * 6 + 31) & ~31U;
                    work->resource->size += (*(unsigned short *)(model + 0x38) * 2 + 31) & ~31U;
                    work->resource->size += (*(unsigned short *)(model + 0x3a) * 6 + 31) & ~31U;
                }
            }
        }
        work->resource->size += lbl_80226650[(signed char)lbl_803381B0[0x15d]].extra;
    }
}

void fn_800E1384(void) {
    extern unsigned char *lbl_803381B0;
    extern void fn_8000BE1C(int);
    extern void fn_80129984(void);
    unsigned int empty = *(unsigned int*)(lbl_803381B0 + 0x594);
    if (empty == 0) {
        volatile unsigned int *work;
        unsigned int start, end;
        fn_8000BE1C(4);
        work = (volatile unsigned int*)lbl_803381B0;
        start = work[0x580/4];
        end = work[0x584/4];
        work[0xa4c/4] = empty;
        work[0x594/4] = start;
        work[0x598/4] = end;
        work[0xa48/4] = empty;
        fn_80129984();
    }
}

/* Four-byte state flag word shared with main_sub.c. */
extern unsigned int lbl_803381B4;

extern void fn_8000BE1C(int);

extern void fn_80117F20(void);

void fn_800E13E0(void) {
    unsigned char *base = lbl_803381B0;
    if (*(int *)(base + 0xa48) == 0) {
        if (base[0xc8c] == 8 && base[0x158] == 8 && base[0xc8d] != base[0x159]) {
            unsigned int *flags = &lbl_803381B4;
            *flags |= 0x400000;
        }
        fn_8000BE1C(4);
        { unsigned char *copy = lbl_803381B0;
          unsigned int a = *(unsigned int *)(copy + 0x580);
          unsigned int b = *(unsigned int *)(copy + 0x584);
          *(unsigned int *)(copy + 0xa48) = a;
          *(unsigned int *)(copy + 0xa4c) = b; }
        fn_80117F20();
    }
}

typedef unsigned int u32;

typedef struct Entry {
    void* offset;
    u32 output;
} Entry;

typedef struct Table {
    u32 count;
    u32 unused;
    Entry entries[1];
} Table;

void* fn_800E1464(void* arg, int value, void* output_arg) {
    Table* table = arg;
    u32* output = output_arg;
    u32 local;
    u32 index = ((u32)value - 2) >> 1;

    if (output == 0) {
        output = &local;
    }

    if (table->count <= index) {
        *output = 0;
        return 0;
    }

    *output = table->entries[index].output;
    return (void*)((char*)table + (u32)table->entries[index].offset);
}

void *fn_800E14C0(void *table, void *base, int id, void *output) {
    struct Entry { unsigned int offset, size; };
    struct Table { unsigned int first, second; struct Entry entries[1]; };
    struct Table *header = table;
    unsigned int temporary;
    unsigned int index = (unsigned int)(id - 2) >> 1;
    unsigned int *words = table;
    unsigned int *size = output;
    if (!size) size = &temporary;
    if (words[0] > index && words[0] + words[1] >= index) {
        *size = 0;
        return 0;
    }
    *size = header->entries[index].size;
    return (unsigned char *)base + header->entries[index].offset;
}

extern void fn_801A8E04(void *, void *, int);

void fn_800E1528(void) {
    void *resource;
    unsigned char *table;
    lbl_802D9608[0] = 0;
    table = (unsigned char *)lbl_802DDEB4;
    *(void **)(table + 0x10) = fn_800E14C0(
        *(void **)(lbl_803381B0 + 0x588),
        *(void **)(lbl_803381B0 + 0x58c), 14, 0);
    fn_801269BC(0, fn_800E1464(*(void **)(lbl_803381B0 + 0x588), 12, 0));
    fn_801A8E04(fn_800E1464(*(void **)(lbl_803381B0 + 0x588), 4, 0),
        lbl_803381B0 + 0x670, 0);
    fn_801A8E04(fn_800E1464(*(void **)(lbl_803381B0 + 0x588), 6, 0),
        lbl_803381B0 + 0x690, 0);
    fn_801A8E04(fn_800E1464(*(void **)(lbl_803381B0 + 0x588), 8, 0),
        lbl_803381B0 + 0x6f0, 0);
    fn_801A8E04(fn_800E1464(*(void **)(lbl_803381B0 + 0x588), 10, 0),
        lbl_803381B0 + 0x710, 1);
    fn_800C468C(0);
    resource = fn_800E1464(*(void **)(lbl_803381B0 + 0x588), 2, 0);
    *(void **)(lbl_803381B0 + 0x590) = resource;
    fn_800C4898(resource, 1);
}

void fn_800E165C(void) {
}

void fn_800E1660(void) {
}

void fn_800E1664(void) {
    extern unsigned char *lbl_803381B0;
    extern void fn_80129B94(void);
    extern void fn_800C4898(void*, int);
    fn_80129B94();
    fn_800C4898(*(void**)(lbl_803381B0 + 0xa54), 1);
    fn_800C4898(*(void**)(lbl_803381B0 + 0xa58), 1);
}

extern void func_801BC0EC(void);

extern void fn_800E1758(void);

extern void fn_800E4D38(void);

extern void fn_800E19F0(void);

extern void fn_800E32FC(int, void (*)(void));

extern void fn_800E2074(void);

extern void fn_800F8D7C(void);

extern int fn_800E4BE4(void);

extern void fn_800E31E4(void);

extern void fn_80122800(void);

extern void fn_800E2230(void);

extern int fn_8000B650(void);

extern void fn_800E22A8(void);

extern void fn_800E1B1C(void);

extern void fn_800E1D5C(void);

extern void fn_801CE00C(void);

extern unsigned int fn_801CEF14(void);

void game_main_loop(void) {
    func_801BC0EC();
    fn_800E1758();
    fn_800E4D38();
restart:
    fn_800E32FC(0, fn_800E19F0);
    for (;;) {
        fn_800E2074();
        fn_800F8D7C();
        if (fn_800E4BE4()) {
            fn_800E31E4();
            fn_80122800();
            fn_800E2230();
            if (fn_8000B650()) {
                fn_800E22A8();
                fn_800E1B1C();
            }
        }
        if ((lbl_803381B4 & 0x28000000) == 0x08000000) {
            fn_800E1D5C();
            goto restart;
        }
        while (fn_801CEF14() < *(unsigned int *)(lbl_803381B0 + 0xd0) + 1)
            fn_801CE00C();
        {
            unsigned int count = fn_801CEF14();
            unsigned char *base = lbl_803381B0;
            *(unsigned int *)(base + 0xd0) = count;
            *(unsigned int *)(base + 0xb4) += 1;
        }
    }
}

void fn_800E1758(void) {
    extern void func_801BD9E0(void);
    extern void fn_801CDB5C(void);
    extern void fn_8000A898(void);
    extern int func_801B7E38(const char *, ...);
    extern void fn_80009194(void);
    extern void *func_801BEBE0(void);
    extern void *func_801BEBD8(void);
    extern void *func_801BEAFC(void *, void *, int);
    extern void func_801BEBF0(void *);
    extern int func_801BEB6C(void *, void *);
    extern int func_801BEAEC(int);
    extern void debug_printf(char *, ...);
    extern void memset_like(void *, int, int, ...);
    extern void main_sub_video_init(void);
    extern void fn_800F8D34(void);
    extern void fn_801298D8(void);
    extern void fn_800E3164(void);
    extern void func_801BF0A8(void);
    extern void fn_800DA094(void);
    extern void *lbl_803381BC;
    extern int lbl_803381C0;
    extern unsigned char lbl_8026ED20[];
    extern unsigned char lbl_803381B8;
    extern unsigned char lbl_803381B9;
    extern char lbl_80201B44[], lbl_80201B5C[], lbl_80201B6C[];
    extern char lbl_80201B70[], lbl_80201B80[], lbl_80201B90[], lbl_80201BA0[];
    extern char lbl_80201BB0[], lbl_80201BC0[], lbl_80201BD0[];
    extern char lbl_80201BE0[], lbl_80201BF8[], lbl_80201C10[], lbl_80201C28[];
    extern char lbl_80201C40[], lbl_80201C58[], lbl_80201C70[], lbl_80201C88[];
    extern char lbl_80201CA0[], lbl_80201CB8[], lbl_80201CC8[];
    void *high, *low;

    func_801BD9E0();
    fn_801CDB5C();
    fn_8000A898();
    func_801B7E38(lbl_80201B44);
    func_801B7E38(lbl_80201B5C, lbl_80201B6C);
    func_801B7E38(lbl_80201B70, lbl_80201B6C);
    func_801B7E38(lbl_80201B80, lbl_80201B6C);
    func_801B7E38(lbl_80201B90, lbl_80201B6C);
    func_801B7E38(lbl_80201BA0, lbl_80201B6C);
    func_801B7E38(lbl_80201BB0, lbl_80201B6C);
    func_801B7E38(lbl_80201BC0, lbl_80201B6C);
    func_801B7E38(lbl_80201BD0, lbl_80201B6C);
    func_801B7E38(lbl_80201B44);
    func_801B7E38(lbl_80201BE0, 0x80000000U);
    func_801B7E38(lbl_80201BF8, 0x80000000U);
    func_801B7E38(lbl_80201C10, 0x80400000U);
    func_801B7E38(lbl_80201C28, 0x80508000U);
    func_801B7E38(lbl_80201C40, 0x80548000U);
    func_801B7E38(lbl_80201C58, 0x805c8000U);
    func_801B7E38(lbl_80201C70, 0x80648000U);
    func_801B7E38(lbl_80201C88, 0x808d0000U);
    func_801B7E38(lbl_80201CA0, 0x817f8000U);
    func_801B7E38(lbl_80201B44);
    fn_80009194();
    lbl_803381BC = func_801BEBE0();
    high = func_801BEBD8();
    low = func_801BEAFC(lbl_803381BC, high, 2);
    debug_printf(lbl_80201CB8, (unsigned int)low);
    debug_printf(lbl_80201CC8, (unsigned int)high);
    func_801BEBF0(low);
    lbl_803381C0 = func_801BEB6C((void *)0x80648000, (void *)0x808cffe0);
    func_801BEAEC(lbl_803381C0);
    lbl_803381B0 = lbl_8026ED20;
    /* The clear helper returns its destination; retain the existing declaration. */
    ((void *(*)(void *, int, int, ...))memset_like)(lbl_803381B0, 0, 0x52620);
    {
        unsigned int *flags = &lbl_803381B4;
        *flags &= ~3U;
        *flags |= 0x04040000;
    }
    lbl_803381B8 = 0;
    lbl_803381B9 = 0;
    main_sub_video_init();
    fn_800F8D34();
    fn_801298D8();
    fn_800E3164();
    func_801BF0A8();
    fn_800DA094();
}

typedef struct MainState {
 unsigned char pad0[0xc0];
 unsigned char flag;
 unsigned char pad1;
 unsigned short mode;
 unsigned char pad2[0xc];
 unsigned int value;
 unsigned char pad3[0x4a0];
 unsigned int flags;
 unsigned char pad4[8];
 unsigned int high;
 unsigned int low;
} MainState;

extern unsigned int fn_801CEF14(void);

extern void fn_800E0C1C(void);

extern void fn_8000BF14(void);

extern void fn_800C3194(void);

extern void fn_80129B5C(void);

extern void fn_800D868C(void);

extern void fn_8019D9AC(void);

extern void fn_800E3380(void (*)(void));

void fn_800E19F0(void) {
    unsigned int value = fn_801CEF14();
    MainState *p = (MainState *)lbl_803381B0;
    p->flag = 1;
    p->mode = 0xd37;
    p->value = value;
    ((MainState *)lbl_803381B0)->high = 0x808d0000;
    ((MainState *)lbl_803381B0)->low = 0;
    fn_800E0C1C();
    fn_8000BF14();
    fn_800C3194();
    fn_80129B5C();
    if (((MainState *)lbl_803381B0)->flags & 0x40000)
        fn_800E3380(fn_800D868C);
    else
        fn_800E3380(fn_8019D9AC);
}

void *main_work_alloc(unsigned int size, char *name) {
    extern int lbl_803381C0;
    extern void *func_801BE974(int, unsigned int);
    extern void debug_printf(char *, ...);
    extern void debug_panic(char *, int, char *, ...);
    extern void memset_like(void *, int, int, ...);
    extern char lbl_80201CD8[], lbl_80201CF8[], lbl_80201D14[];
    void *work;
    size = (size + 31) & ~31U;
    work = func_801BE974(lbl_803381C0, size);
    if (work == 0) {
        debug_printf(lbl_80201CD8);
        debug_panic(lbl_80201CF8, 0x17b, lbl_80201CD8);
    } else {
        ((void (*)(void *, int, int))memset_like)(work, 0, size);
    }
    debug_printf(lbl_80201D14, work, size, name);
    return work;
}

void fn_800E1B18(void) {
}

extern int fn_800091D4(void);

extern int fn_801C1F84(void);

extern unsigned int lbl_8026EC34[59];

extern unsigned char lbl_803381B9;

void fn_800E1B1C(void) {
    unsigned int *flags = &lbl_803381B4;
    fn_800091D4();
    if ((lbl_803381B4 & 0x40000000) && fn_801C1F84() == 0) {
        *flags = (*flags & ~0x40000000U) | 0x80000000U;
        *(unsigned int *)(lbl_803381B0 + 0xa80) |= 0x1000;
    }
    if (lbl_803381B4 & 0x80000000U) {
        *flags = (lbl_803381B4 & ~0x80000000U) | 0x18000200;
    } else {
        if (fn_801C1F84() == 1)
            *flags |= 0x40000000;
        if ((lbl_8026EC34[0] & 0x1600) == 0x1600) {
            if (lbl_803381B9++ > 30) {
                lbl_803381B9 = 0;
                *flags |= 0x18000200;
            } else {
                *flags &= ~0x10000000U;
            }
        } else {
            lbl_803381B9 = 0;
        }
    }
}

extern int fn_8000B6C4(void);

extern void fn_8000A8D8(void);

extern void fn_801CECFC(void);

extern void fn_801CE00C(void);

extern void fn_801EA2BC(void);

extern void fn_800D9AB4(void);

extern void fn_800D9B70(void);

extern void fn_80125EA4(void);

extern void fn_80124248(void);

extern void fn_801CEE98(int);

extern void fn_801CFD0C(unsigned int);

extern int fn_80120964(void);

extern void fn_801EAE6C(unsigned int *, unsigned int);

extern void fn_801D03F4(int, int);

extern void fn_800E341C(int);

extern void fn_800DA2FC(int);

extern void fn_80125EE4(int, int);

extern void memset_like(void *, int, int, ...);

extern unsigned char lbl_803381B9;

void fn_800E1C04(void) {
    unsigned int *flags = &lbl_803381B4;
    unsigned int saved;
    fn_8000B6C4();
    fn_801CEE98(1);
    fn_801CECFC();
    fn_801CE00C();
    fn_801EA2BC();
    fn_8000B6C4();
    fn_8000A8D8();
    saved = *(unsigned int *)(lbl_803381B0 + 0xca0);
    fn_801EAE6C(&saved, 0xffffff);
    fn_801D03F4(0, 2);
    fn_801D03F4(1, 2);
    fn_801D03F4(2, 2);
    fn_801D03F4(3, 2);
    *flags = (*flags & 0x7f07e1ff) | 0x10000000;
    if (*flags & 0x10000000) {
        fn_801CFD0C(0xf0000000);
        *flags &= ~0x10000000U;
    }
    fn_80120964();
    fn_80124248();
    fn_800E341C(0);
    fn_800E341C(1);
    fn_800D9AB4();
    fn_800DA2FC(*(signed char *)(lbl_803381B0 + 0x158));
    fn_800D9B70();
    ((void (*)(void *, int, int))memset_like)(lbl_803381B0 + 0xe0, 0, 0x990);
    lbl_803381B9 = 0;
    lbl_803381B0[0xc0] = 1;
    lbl_803381B0[0xc1] = 0;
    *(unsigned int *)(lbl_803381B0 + 0xd4) = *(unsigned short *)(lbl_803381B0 + 0xd6);
    fn_80125EE4(1, 0x78);
    fn_80125EA4();
    fn_801CEE98(0);
    *flags &= ~0x08000000U;
}

extern int fn_801CBF40(void);

extern void fn_800E1C04(void);

extern void fn_801CEE98(int);

extern void fn_801CECFC(void);

extern void fn_801CE00C(void);

extern void fn_801EA14C(void);

extern void fn_801EA2BC(void);

extern void fn_801CFD0C(unsigned int);

extern void fn_801C1BD8(int, int, int);

void fn_800E1D5C(void) {
    if (!(lbl_803381B4 & 0x200) ||
        (fn_801CBF40() == 1 && !(lbl_803381B4 & 0x2000000))) {
        fn_800E1C04();
    } else {
        fn_801CEE98(1);
        fn_801CECFC();
        fn_801CE00C();
        fn_801EA14C();
        fn_801EA2BC();
        fn_801CFD0C(0xf0000000);
        if (lbl_803381B4 & 0x2000000)
            fn_801C1BD8(1, 0, 1);
        else
            fn_801C1BD8(1, 0, 0);
    }
}
