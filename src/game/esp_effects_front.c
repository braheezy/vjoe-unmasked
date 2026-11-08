#include "include_asm.h"

int fn_800C3358(void *effect, unsigned short code)
{
    return *(unsigned short *)((unsigned char *)effect + 0x222) == (code & 0x7fff);
}

struct DrawOrderNode;

void fn_800C3370(void)
{
    typedef struct Effect3370Vector { float x, y, z; } Effect3370Vector;
    extern unsigned char *lbl_803381B0;
    extern void fn_800C3C08();
    extern int fn_8009FF98(void *, unsigned int);
    extern float fn_800E91BC(void *, void *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern int fn_800D31B8(const float *, int);
    extern int fn_801A49F4(void *, int);
    extern void fn_800D3268(struct DrawOrderNode *, void (*)(void *), int, unsigned int);
    int i;
    unsigned int *bits = (unsigned int *)(lbl_803381B0 + 0x4C2E0);
    Effect3370Vector position, delta;
    float matrix[12];
    Effect3370Vector rotation;
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
        unsigned char *effect;
        unsigned char *parent;
        int order;
        unsigned int flags;
        if (!((bits[i >> 5] >> (i & 31)) & 1)) continue;
        effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
        if (*(unsigned int *)(effect + 0xD0) & 0x1000) continue;
        if ((*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x40) &&
            *(void (**)())(effect + 0x110) == fn_800C3C08) continue;
        if (!(*(unsigned int *)(effect + 0xD0) & 0x04000000) &&
            *(unsigned char **)(effect + 0x258)) {
            parent = *(unsigned char **)(effect + 0x258);
            if (!(*(unsigned int *)(parent + 0x8C) & 4)) continue;
            if (!(*(unsigned int *)(parent + 0x178) & 0x40000)) continue;
        }
        if (fn_8009FF98(effect, 4)) continue;
        if (*(unsigned short *)(effect + 0x226) == 0xFFFF) {
            if (*(unsigned int *)(effect + 0xD0) & 0x200000) continue;
            position = *(Effect3370Vector *)(effect + 0x40);
            if (*(unsigned int *)(effect + 0xD0) & 0x10)
                fn_801C8A50(*(float **)(effect + 0x8C), (float *)(effect + 0x40), (float *)&position);
            if (*(unsigned int *)(effect + 0xD0) & 0x40)
                fn_801C8A50(*(float **)(effect + 0x25C), (float *)(effect + 0x40), (float *)&position);
            delta.y = fn_800E91BC(&position, lbl_803381B0 + 0x19E8);
            delta.x = 0.0f;
            delta.z = 0.0f;
            rotation = delta;
            fn_800F89C4(matrix, &rotation);
            delta.x = *(float *)(effect + 0x230);
            delta.y = *(float *)(effect + 0x234);
            delta.z = *(float *)(effect + 0x238);
            fn_801C8A50(matrix, (float *)&delta, (float *)&delta);
            fn_801C8C60((float *)&delta, (float *)&position, (float *)&position);
            order = fn_800D31B8((float *)&position, 0);
        } else {
            order = *(unsigned short *)(effect + 0x226);
        }
        if (*(unsigned int *)(effect + 0xD0) & 0x1000000)
            order = fn_801A49F4(effect, -1);
        if (*(unsigned int *)(effect + 0xD0) & 0x2000000)
            order = fn_801A49F4(effect, 1);
        flags = *(unsigned int *)(effect + 0x22C) | 1;
        if (!(*(unsigned int *)(effect + 0xD0) & 0x80000)) flags |= 0x10000;
        parent = *(unsigned char **)(effect + 0x258);
        if (parent && (*(unsigned int *)(parent + 0xC0) & 0x20000)) flags |= 0x20000;
        fn_800D3268((struct DrawOrderNode *)effect, *(void (**)(void *))(effect + 0x110), order, flags);
    }
}

extern unsigned char *lbl_803381B0;

extern void fn_801EBC08(void *, void *, unsigned short, unsigned short, unsigned int, int, int, unsigned char);

extern void GXInitTexObjCI(void *, void *, unsigned short, unsigned short, unsigned int, int, int, unsigned char, unsigned int);

extern void fn_801EC24C(void *, void *, unsigned int, unsigned short);

extern void fn_801EBEC4(void *, unsigned int, unsigned int, float, float, float, unsigned char, unsigned char, int);

extern void fn_801C872C(float *, float, float, float);

typedef struct EffectImageF4 {
    unsigned short height, width;
    unsigned int format;
    void *data;
    unsigned int pad[2];
    unsigned int min_filter, mag_filter;
    float lod_bias;
    unsigned char edge_lod, min_lod, max_lod, unpacked;
} EffectImageF4;

typedef struct EffectPaletteF4 {
    unsigned short count, pad;
    unsigned int format;
    void *data;
} EffectPaletteF4;

typedef struct EffectResourceF4 {
    unsigned char pad[12];
    void *descriptors[2];
} EffectResourceF4;

typedef struct EffectSlotF4 {
    unsigned char object[0x20];
    unsigned char palette[0xC];
    float matrix[12];
    EffectImageF4 *image;
    void *resource;
    unsigned short flags, index;
} EffectSlotF4;

typedef struct EffectContextF4 {
    unsigned char pad[0xA0];
    EffectSlotF4 *textures;
    unsigned char padA4[0x4D708 - 0xA4];
    unsigned short slots[0x500];
} EffectContextF4;

void fn_800C35F4(void *resource, int index)
{
    EffectResourceF4 *res = resource;
    EffectContextF4 *context = (EffectContextF4 *)lbl_803381B0;
    EffectSlotF4 *textures = context->textures;
    unsigned int slot = context->slots[index];
    void **images = res->descriptors;
    EffectSlotF4 *texture;
    float *matrix;

    if ((int)res->descriptors[0] >= 0) {
        res->descriptors[0] = (unsigned char *)resource +
                             (unsigned int)res->descriptors[0];
        images[1] = (unsigned char *)resource + (unsigned int)images[1];
        ((EffectImageF4 *)res->descriptors[0])->data =
            (unsigned char *)resource +
            (unsigned int)((EffectImageF4 *)res->descriptors[0])->data;
        ((EffectPaletteF4 *)images[1])->data = (unsigned char *)resource +
            (unsigned int)((EffectPaletteF4 *)images[1])->data;
    }
    texture = &textures[slot];
    texture->image = res->descriptors[0];
    texture->resource = resource;
    matrix = texture->matrix;
    if (((EffectImageF4 *)res->descriptors[0])->format - 8 <= 1) {
        GXInitTexObjCI(texture,
                   ((EffectImageF4 *)res->descriptors[0])->data,
                   ((EffectImageF4 *)res->descriptors[0])->width,
                   ((EffectImageF4 *)res->descriptors[0])->height,
                   ((EffectImageF4 *)res->descriptors[0])->format, 0, 0, 0, 0);
        fn_801EC24C(texture->palette,
                   ((EffectPaletteF4 *)images[1])->data,
                   ((EffectPaletteF4 *)images[1])->format,
                   ((EffectPaletteF4 *)images[1])->count);
    } else {
        fn_801EBC08(texture,
                   ((EffectImageF4 *)res->descriptors[0])->data,
                   ((EffectImageF4 *)res->descriptors[0])->width,
                   ((EffectImageF4 *)res->descriptors[0])->height,
                   ((EffectImageF4 *)res->descriptors[0])->format, 0, 0, 0);
    }
    fn_801EBEC4(texture, 1, 1,
               (float)((EffectImageF4 *)*images)->min_lod,
               (float)((EffectImageF4 *)*images)->max_lod,
               ((EffectImageF4 *)*images)->lod_bias,
               0, ((EffectImageF4 *)*images)->edge_lod, 0);
    fn_801C872C(matrix,
               2.0f / (((EffectImageF4 *)*images)->width * 0.0078125f),
               2.0f / (((EffectImageF4 *)*images)->height * 0.0078125f), 1.0f);
}

void fn_800C37E0(void *effect)
{
    extern void fn_801EA9B8(int);
    extern void fn_801C8BC8(void *, float, float, float, float, float, float);
    extern void fn_801EDE70(void *, int);
    extern void fn_801C8398(void *);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C86F8(float *, float, float, float);
    extern void fn_801C83C4(float *, float *, float *);
    extern void fn_800EA148(float *);
    extern void fn_801EE094(void *, unsigned int);
    extern void fn_801EE044(void *, unsigned int);
    extern void fn_801EE0E4(unsigned int);
    extern void *fn_800C418C(int);
    extern void fn_800C45D4(void *);
    extern void fn_801ED374(int, unsigned char, int, int, unsigned char);
    extern void fn_801ED970(int, int, int, int);
    extern void fn_801E9120(void);
    extern void fn_801E8730(int, int);
    extern void fn_801E9158(int, int, int, int, unsigned char);
    extern void fn_801EA754(int, int, unsigned short);
    typedef struct Fifo37E0 {
        unsigned char pad[0x8000];
        union { float f; unsigned int u; short s; } data;
    } Fifo37E0;
    unsigned char *p = effect;
    float projection[16];
    float translation[12], rotation[12], reverse[12], scaling[12];
    float size[3];
    float *matrix = (float *)(p + 0x10);
    float sx, sy, x, y, width, height;
    unsigned int z;
    short u, v, du, dv, u0, v0, u1, v1;
    unsigned int blend;
    /* Orthographic projection and the optional pivoted effect transform. */
    fn_801EA9B8(0);
    fn_801C8BC8(projection, 0.0f, 448.0f, 0.0f, 512.0f, 0.0f, -100.0f);
    fn_801EDE70(projection, 1);
    fn_801C8398(matrix);
    if (*(unsigned int *)(p + 0xD0) & 0x4000) {
        size[0] = *(float *)(p + 0x23C) * *(float *)(p + 0x244);
        size[1] = *(float *)(p + 0x240) * *(float *)(p + 0x244);
        fn_801C85D8(rotation, 'z', *(float *)(p + 0x7C) * 3.1415927f * 0.00048828125f);
        fn_801C86F8(translation, -*(float *)(p + 0x230), -*(float *)(p + 0x234), 0.0f);
        fn_801C86F8(reverse, *(float *)(p + 0x230), *(float *)(p + 0x234), 0.0f);
        fn_801C872C(scaling, size[0], size[1], 1.0f);
        fn_801C83C4(scaling, translation, matrix);
        fn_801C83C4(rotation, matrix, matrix);
        fn_801C83C4(reverse, matrix, matrix);
        *(float *)(p + 0x1C) += *(float *)(p + 0x40);
        *(float *)(p + 0x2C) += *(float *)(p + 0x44);
        *(float *)(p + 0x3C) += *(float *)(p + 0x48);
    }
    fn_800EA148(matrix);
    fn_801EE094(matrix, 0);
    fn_801EE044(matrix, 0);
    fn_801EE0E4(0);
    fn_800C418C(*(unsigned short *)(p + 0x224));
    fn_800C45D4(p);
    fn_801ED374(4, 1, 1, 4, 1);
    blend = *(unsigned int *)(p + 0x10C);
    fn_801ED970(blend >> 24, (blend >> 16) & 255, (blend >> 8) & 255, blend & 255);
    fn_801E9120();
    fn_801E8730(9, 1);
    fn_801E8730(13, 1);
    fn_801E9158(0, 9, 1, 4, 0);
    fn_801E9158(0, 13, 1, 3, 8);
    sx = *(float *)(p + 0x90) * *(float *)(p + 0x98);
    sy = *(float *)(p + 0x94) * *(float *)(p + 0x98);
    if (*(unsigned int *)(p + 0xD0) & 0x4000) {
        x = -(*(float *)(p + 0xF8) * sx);
        y = -(*(float *)(p + 0xFC) * sy);
    } else {
        x = *(float *)(p + 0x40) - *(float *)(p + 0xF8) * sx;
        y = *(float *)(p + 0x44) - *(float *)(p + 0xFC) * sy;
    }
    width = *(float *)(p + 0xEC) * sx;
    height = *(float *)(p + 0xF0) * sy;
    z = *(unsigned int *)(p + 0x48);
    if (width < 1.0f) {
        width = 1.0f;
    }
    if (height < 1.0f) {
        height = 1.0f;
    }
    u = *(float *)(p + 0xE0);
    v = *(float *)(p + 0xE4);
    du = *(float *)(p + 0xEC);
    dv = *(float *)(p + 0xF0);
    /* Horizontal and vertical texture-coordinate flips. */
    if (*(unsigned int *)(p + 0xD0) & 4) {
        if (*(unsigned int *)(p + 0xD0) & 2) {
            u0 = u + du;
            v0 = v + dv;
            u1 = u;
            v1 = v;
        } else {
            u0 = u + du;
            v0 = v;
            u1 = u;
            v1 = v + dv;
        }
    } else {
        if (*(unsigned int *)(p + 0xD0) & 2) {
            u0 = u;
            v0 = v + dv;
            u1 = u + du;
            v1 = v;
        } else {
            u0 = u;
            v0 = v;
            u1 = u + du;
            v1 = v + dv;
        }
    }
    /* Four interleaved position and signed texture-coordinate vertices. */
    fn_801EA754(0x80, 0, 4);
    ((volatile Fifo37E0 *)0xCC000000)->data.f = x;
    ((volatile Fifo37E0 *)0xCC000000)->data.f = y;
    ((volatile Fifo37E0 *)0xCC000000)->data.u = z;
    ((volatile Fifo37E0 *)0xCC000000)->data.s = u0;
    ((volatile Fifo37E0 *)0xCC000000)->data.s = v0;
    ((volatile Fifo37E0 *)0xCC000000)->data.f = x + width;
    ((volatile Fifo37E0 *)0xCC000000)->data.f = y;
    ((volatile Fifo37E0 *)0xCC000000)->data.u = z;
    ((volatile Fifo37E0 *)0xCC000000)->data.s = u1;
    ((volatile Fifo37E0 *)0xCC000000)->data.s = v0;
    ((volatile Fifo37E0 *)0xCC000000)->data.f = x + width;
    ((volatile Fifo37E0 *)0xCC000000)->data.f = y + height;
    ((volatile Fifo37E0 *)0xCC000000)->data.u = z;
    ((volatile Fifo37E0 *)0xCC000000)->data.s = u1;
    ((volatile Fifo37E0 *)0xCC000000)->data.s = v1;
    ((volatile Fifo37E0 *)0xCC000000)->data.f = x;
    ((volatile Fifo37E0 *)0xCC000000)->data.f = y + height;
    ((volatile Fifo37E0 *)0xCC000000)->data.u = z;
    ((volatile Fifo37E0 *)0xCC000000)->data.s = u0;
    ((volatile Fifo37E0 *)0xCC000000)->data.s = v1;
}

void fn_800C3C08(void *effect)
{
    typedef struct Effect3C08Vector { float x, y, z; } Effect3C08Vector;
    typedef struct Effect3C08Matrix { float m[12]; } Effect3C08Matrix;
    typedef struct Fifo3C08 {
        unsigned char pad[0x8000];
        union { float f; unsigned int u; short s; } data;
    } Fifo3C08;
    extern void fn_801EA9B8(int);
    extern void fn_801C8398(void *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8BC8(void *, float, float, float, float, float, float);
    extern void fn_801EDE70(void *, int);
    extern void fn_801C83C4(float *, float *, float *);
    extern float fn_800E91BC(void *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C85D8(float *, char, float);
    extern unsigned int fn_801C84E0(float *, float *);
    extern void fn_801C8490(float *, float *);
    extern void fn_800EA148(float *);
    extern void fn_801EE094(void *, unsigned int);
    extern void fn_801EE044(void *, unsigned int);
    extern void fn_801EE0E4(unsigned int);
    extern void *fn_800C418C(int);
    extern void fn_800C45D4(void *);
    extern void fn_801ED374(int, unsigned char, int, int, unsigned char);
    extern void fn_801ED970(int, int, int, int);
    extern void fn_801E9120(void);
    extern void fn_801E8730(int, int);
    extern void fn_801E9158(int, int, int, int, unsigned char);
    extern void fn_801EA754(int, int, unsigned short);
    unsigned char *p = effect;
    float projection[16];
    float normal[12];
    Effect3C08Vector delta, position;
    Effect3C08Matrix temp;
    Effect3C08Vector rotation;
    float saved[12];
    float sx, sy, x, y, z, width, height, rawWidth, rawHeight;
    short u, v, du, dv, u0, v0, u1, v1;
    unsigned int blend;

    fn_801EA9B8(0);
    fn_801C8398((float *)(p + 0x10));
    rotation = *(Effect3C08Vector *)(p + 0x74);
    fn_800F89C4((float *)(p + 0x10), &rotation);
    *(float *)(p + 0x1C) = *(float *)(p + 0x40);
    *(float *)(p + 0x2C) = *(float *)(p + 0x44);
    *(float *)(p + 0x3C) = *(float *)(p + 0x48);
    if ((unsigned char)*(unsigned int *)(p + 0x8C) == 0xFD) {
        fn_801C8BC8(projection, 0.0f, 448.0f, 0.0f, 512.0f, 0.0f, -100.0f);
        fn_801EDE70(projection, 1);
    } else {
        fn_801EDE70(lbl_803381B0 + 0x1A18, 0);
        __builtin_memcpy(&temp, (float *)(p + 0x10), sizeof(temp));
        if (*(unsigned int *)(p + 0xD0) & 0x10)
            fn_801C83C4(*(float **)(p + 0x8C), (float *)(p + 0x10), temp.m);
        if (*(unsigned int *)(p + 0xD0) & 0x40)
            fn_801C83C4(*(float **)(p + 0x25C), (float *)(p + 0x10), temp.m);
        position.x = temp.m[3];
        position.y = temp.m[7];
        position.z = temp.m[11];
        delta.y = fn_800E91BC(&position, lbl_803381B0 + 0x19E8);
        delta.x = 0.0f;
        delta.z = 0.0f;
        rotation = delta;
        fn_800F89C4(temp.m, &rotation);
        delta.x = *(float *)(p + 0x230);
        delta.y = *(float *)(p + 0x234);
        delta.z = *(float *)(p + 0x238);
        fn_801C8A50(temp.m, (float *)&delta, (float *)&delta);
        fn_801C8398(temp.m);
        temp.m[3] = delta.x;
        temp.m[7] = delta.y;
        temp.m[11] = delta.z;
        if (*(unsigned int *)(p + 0xD0) & 0x10)
            fn_801C83C4(*(float **)(p + 0x8C), (float *)(p + 0x10), (float *)(p + 0x10));
        if (*(unsigned int *)(p + 0xD0) & 0x40)
            fn_801C83C4(*(float **)(p + 0x25C), (float *)(p + 0x10), (float *)(p + 0x10));
        fn_801C83C4(temp.m, (float *)(p + 0x10), (float *)(p + 0x10));
        fn_801C83C4((float *)(lbl_803381B0 + 0x1A58), (float *)(p + 0x10), (float *)(p + 0x10));
        if (!(*(unsigned int *)(p + 0xD0) & 0x80)) {
            saved[3] = *(float *)(p + 0x1C);
            saved[7] = *(float *)(p + 0x2C);
            saved[11] = *(float *)(p + 0x3C);
            fn_801C8398((float *)(p + 0x10));
            fn_801C85D8((float *)(p + 0x10), 'z', *(float *)(p + 0x7C));
            *(float *)(p + 0x1C) = saved[3];
            *(float *)(p + 0x2C) = saved[7];
            *(float *)(p + 0x3C) = saved[11];
        }
    }
    fn_801C84E0((float *)(p + 0x10), normal);
    fn_801C8490(normal, normal);
    fn_800EA148(normal);
    fn_800EA148((float *)(p + 0x10));
    fn_801EE094(normal, 0);
    fn_801EE044((float *)(p + 0x10), 0);
    fn_801EE0E4(0);
    fn_800C418C(*(unsigned short *)(p + 0x224));
    fn_800C45D4(p);
    if (*(unsigned int *)(p + 0xD0) & 0x2000)
        fn_801ED374(4, 0x80, 1, 4, 0x80);
    else
        fn_801ED374(4, 1, 1, 4, 1);
    blend = *(unsigned int *)(p + 0x10C);
    fn_801ED970(blend >> 24, (blend >> 16) & 255, (blend >> 8) & 255, blend & 255);
    fn_801E9120();
    fn_801E8730(9, 1);
    fn_801E8730(13, 1);
    fn_801E9158(0, 9, 1, 4, 0);
    fn_801E9158(0, 13, 1, 3, 8);
    u = *(float *)(p + 0xE0);
    v = *(float *)(p + 0xE4);
    rawWidth = *(float *)(p + 0xEC);
    rawHeight = *(float *)(p + 0xF0);
    du = rawWidth;
    dv = rawHeight;
    {
        register float scale asm("fr10") = *(float *)(p + 0x98);
        float xs = *(float *)(p + 0x90);
        float ys = *(float *)(p + 0x94);
        register float xx asm("fr13") = *(float *)(p + 0xF8);
        float zz = *(float *)(p + 0x100);
        float yy = *(float *)(p + 0xFC);
        sx = xs * scale;
        z = -zz * scale;
        x = -xx * sx;
        sy = ys * scale;
        width = rawWidth * sx;
        height = rawHeight * sy;
        y = yy * sy;
    }
    if (*(unsigned int *)(p + 0xD0) & 4) {
        if (*(unsigned int *)(p + 0xD0) & 2) {
            u0 = u + du; v0 = v + dv; u1 = u; v1 = v;
        } else {
            u0 = u + du; v0 = v; u1 = u; v1 = v + dv;
        }
    } else {
        if (*(unsigned int *)(p + 0xD0) & 2) {
            u0 = u; v0 = v + dv; u1 = u + du; v1 = v;
        } else {
            u0 = u; v0 = v; u1 = u + du; v1 = v + dv;
        }
    }
    {
        register float scaled_width asm("fr28") = width;
        asm("" : "+f"(scaled_width));
        width = scaled_width;
    }
    fn_801EA754(0x80, 0, 4);
    ((volatile Fifo3C08 *)0xCC000000)->data.f = x;
    ((volatile Fifo3C08 *)0xCC000000)->data.f = y;
    ((volatile Fifo3C08 *)0xCC000000)->data.f = z;
    ((volatile Fifo3C08 *)0xCC000000)->data.s = u0;
    ((volatile Fifo3C08 *)0xCC000000)->data.s = v0;
    ((volatile Fifo3C08 *)0xCC000000)->data.f = x + width;
    ((volatile Fifo3C08 *)0xCC000000)->data.f = y;
    ((volatile Fifo3C08 *)0xCC000000)->data.f = z;
    ((volatile Fifo3C08 *)0xCC000000)->data.s = u1;
    ((volatile Fifo3C08 *)0xCC000000)->data.s = v0;
    ((volatile Fifo3C08 *)0xCC000000)->data.f = x + width;
    ((volatile Fifo3C08 *)0xCC000000)->data.f = y - height;
    ((volatile Fifo3C08 *)0xCC000000)->data.f = z;
    ((volatile Fifo3C08 *)0xCC000000)->data.s = u1;
    ((volatile Fifo3C08 *)0xCC000000)->data.s = v1;
    ((volatile Fifo3C08 *)0xCC000000)->data.f = x;
    ((volatile Fifo3C08 *)0xCC000000)->data.f = y - height;
    ((volatile Fifo3C08 *)0xCC000000)->data.f = z;
    ((volatile Fifo3C08 *)0xCC000000)->data.s = u0;
    ((volatile Fifo3C08 *)0xCC000000)->data.s = v1;
}

extern unsigned char *lbl_803381B0;

extern void fn_801EDA1C(int, int, int);

extern void fn_801EDA50(int);

extern void fn_801ED624(unsigned char);

extern void fn_801A8B38(unsigned char, int);

extern void fn_801ED44C(int, int, int, int);

extern void fn_801E9EB0(int);

extern void fn_801EC294(void *, int);

extern void fn_801EC1F8(void *, int);

extern void fn_800EA148(float *);

extern void fn_801EE11C(float *, int, int);

extern void fn_801E9BE0(int, int, int, int, int, int);

void *fn_800C418C(int index)
{
    typedef struct TextureContext418C {
        unsigned char pad0[0xA0];
        unsigned char *textures;
        unsigned char padA4[0x4D708 - 0xA4];
        unsigned short slots[0x500];
    } TextureContext418C;
    TextureContext418C *context = (TextureContext418C *)lbl_803381B0;
    unsigned char *textures = context->textures;
    unsigned int slot = context->slots[index];
    unsigned char *texture;
    float *matrix;
    if (slot > 0x4FF ||
        *(int *)((texture = (unsigned char *)(slot * 0x68 + (unsigned int)textures)) + 0x60) == 0) {
        return 0;
    }
    fn_801EDA1C(1, 3, 0);
    fn_801EDA50(0);
    fn_801ED624(1);
    fn_801A8B38(0, 0);
    fn_801ED44C(0, 0, 0, 4);
    fn_801E9EB0(1);
    if (*(unsigned int *)(*(unsigned char **)(texture + 0x5C) + 4) - 8 <= 1) {
        fn_801EC294(texture + 0x20, 0);
    }
    fn_801EC1F8(texture, 0);
    matrix = (float *)(texture + 0x2C);
    fn_800EA148(matrix);
    fn_801EE11C(matrix, 30, 1);
    fn_801E9BE0(0, 1, 4, 30, 0, 125);
    return texture;
}

extern unsigned char *lbl_803381B0;

typedef struct EffectPointerTables {
    unsigned char padding[0x4C308];
    void *values[0x500];
    unsigned short slots[0x500];
} EffectPointerTables;

int fn_800C429C(void *value, int index)
{
    EffectPointerTables *tables = (EffectPointerTables *)lbl_803381B0;
    tables->values[tables->slots[index]] = value;
    return 1;
}

void fn_800C42C4(void *effect)
{
    extern void fn_800C4358(void *effect);
    unsigned char *p = effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int parent = *(unsigned int *)(p + 0x8C);
    if (parent == (unsigned int)(lbl_803381B0 + 0x1988) ||
        (unsigned char)parent == 0xFD || parent == 0) {
        return;
    }
    if (*(unsigned short *)(p + 0xD4) != 0xFFFF) {
        if (*(unsigned short *)(p + 0xD4) != 0) {
            *(unsigned short *)(p + 0xD4) -= (short)(step * 10.0f);
        } else {
            fn_800C4358(effect);
        }
    }
}

void fn_800C4358(void *effect)
{
    typedef struct Effect4358Vector { float x, y, z; } Effect4358Vector;
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8398(void *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C83C4(float *, float *, float *);
    extern double func_801B4340(double, double);
    extern double func_801B40E4(double);
    extern const float lbl_802007F4[], lbl_802007F8[], lbl_802007FC[];
    unsigned char *p = effect;
    float matrix[12];
    Effect4358Vector rotation;
    if (*(float **)(p + 0x8C)) {
        *(unsigned int *)(p + 0xD0) &= ~0x10;
        fn_801C8A50(*(float **)(p + 0x8C), (float *)(p + 0x40), (float *)(p + 0x40));
        if (*(unsigned int *)(p + 0xD0) & 0x80) {
            fn_801C8398(matrix);
            rotation = *(Effect4358Vector *)(p + 0x74);
            fn_800F89C4(matrix, &rotation);
            matrix[3] = *(float *)(p + 0x40);
            matrix[7] = *(float *)(p + 0x44);
            matrix[11] = *(float *)(p + 0x48);
            fn_801C83C4(*(float **)(p + 0x8C), matrix, matrix);
            *(float *)(p + 0x74) = -func_801B4340(-matrix[9], matrix[10]);
            *(float *)(p + 0x78) = -func_801B40E4(matrix[8]);
            *(float *)(p + 0x7C) = -func_801B4340(-matrix[4], matrix[0]);
            while (*(float *)(p + 0x74) >= lbl_802007F4[0]) {
                *(float *)(p + 0x74) -= lbl_802007F8[0];
            }
            while (*(float *)(p + 0x74) <= lbl_802007FC[0]) {
                *(float *)(p + 0x74) += lbl_802007F8[0];
            }
            while (*(float *)(p + 0x78) >= lbl_802007F4[0]) {
                *(float *)(p + 0x78) -= lbl_802007F8[0];
            }
            while (*(float *)(p + 0x78) <= lbl_802007FC[0]) {
                *(float *)(p + 0x78) += lbl_802007F8[0];
            }
            while (*(float *)(p + 0x7C) >= lbl_802007F4[0]) {
                *(float *)(p + 0x7C) -= lbl_802007F8[0];
            }
            while (*(float *)(p + 0x7C) <= lbl_802007FC[0]) {
                *(float *)(p + 0x7C) += lbl_802007F8[0];
            }
        }
        *(void **)(p + 0x8C) = lbl_803381B0 + 0x1988;
    }
}

typedef struct ActorModelMaterialColor {
    unsigned char r, g, b, a;
} ActorModelMaterialColor;

extern void fn_801EB870(unsigned char);

extern void fn_801EB8B4(int, unsigned char, int, int, unsigned int, int, int);

extern void fn_801EB77C(int, ActorModelMaterialColor);

void fn_800C45D4(void *effect)
{
    unsigned char *p = effect;
    ActorModelMaterialColor color;
    fn_801EB870(1);
    fn_801EB8B4(4, 0, 0, 0, 0, 0, 2);
    color.r = *(float *)(p + 0xA8);
    color.g = *(float *)(p + 0xAC);
    color.b = *(float *)(p + 0xB0);
    color.a = *(float *)(p + 0xB4);
    fn_801EB77C(4, color);
}

void fn_800C468C(int unused) {
    int i;
    unsigned short *slots = (unsigned short *)(lbl_803381B0 + 0x4D708);
    for (i = 0; i < 0x500; i++) {
        *slots++ = 0xFFFF;
    }
    *(unsigned short *)(lbl_803381B0 + 0x4E108) = 0;
}

void fn_800C46C4(void)
{
    typedef struct Effect46C4Vector { float x, y, z; } Effect46C4Vector;
    extern int fn_8009FF98(void *, unsigned int);
    extern void fn_800C3C08();
    extern void (*lbl_80220F40[])(void *);
    int i;
    unsigned int *bits = (unsigned int *)(lbl_803381B0 + 0x4C2E0);
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
        unsigned char *p;
        unsigned char *parent;
        if (!((bits[i >> 5] >> (i & 31)) & 1)) continue;
        p = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
        if (fn_8009FF98(p, 2)) continue;
        if ((*(unsigned int *)(lbl_803381B0 + 0xA80) & 8) &&
            *(void (**)())(p + 0x110) == fn_800C3C08) continue;
        parent = *(unsigned char **)(p + 0x258);
        if (parent && !(*(unsigned int *)(parent + 0x8C) & 1)) {
            *(unsigned int *)(p + 0xD0) |= 1;
        }
        lbl_80220F40[*(signed char *)(p + 0xC9)](p);
        if (*(unsigned int *)(p + 0xD0) & 0x10000000) continue;
        *(unsigned int *)(p + 0xD0) |= 0x10000000;
        *(Effect46C4Vector *)(p + 0x4C) = *(Effect46C4Vector *)(p + 0x40);
        *(Effect46C4Vector *)(p + 0x2AC) = *(Effect46C4Vector *)(p + 0x74);
        *(Effect46C4Vector *)(p + 0x2A0) = *(Effect46C4Vector *)(p + 0x27C);
        *(Effect46C4Vector *)(p + 0x2C4) = *(Effect46C4Vector *)(p + 0x288);
        *(Effect46C4Vector *)(p + 0x294) = *(Effect46C4Vector *)(p + 0x264);
        *(Effect46C4Vector *)(p + 0x2B8) = *(Effect46C4Vector *)(p + 0x270);
    }
}

void fn_800C4898(void *resource, int flags)
{
    typedef struct EffectResourceEntry {
        unsigned short code;
        unsigned short padding;
        unsigned int data_offset;
        unsigned int table_offset;
        unsigned int unused;
    } EffectResourceEntry;
    extern void fn_800C490C(void *, void *, int, int);
    EffectResourceEntry *entry = resource;

    if (entry->code == 0xFFFF) {
        return;
    }
    do {
        fn_800C490C((unsigned char *)resource + entry->data_offset,
                    (unsigned char *)resource + entry->table_offset,
                    entry->code, flags);
        ++entry;
    } while (entry->code != 0xFFFF);
}

extern void fn_800C35F4(void *, int);
extern int fn_800C429C(void *, int);

void fn_800C490C(void *resource, void *value, int index, int flags)
{
    typedef struct TextureSlot490C {
        unsigned char padding[0x64];
        unsigned short flags;
        unsigned short index;
    } TextureSlot490C;
    typedef struct TextureContext490C {
        unsigned char pad0[0xA0];
        TextureSlot490C *textures;
        unsigned char padA4[0x4D708 - 0xA4];
        unsigned short slots[0x500];
        unsigned short count;
    } TextureContext490C;
    TextureContext490C *context = (TextureContext490C *)lbl_803381B0;
    unsigned short *slots = context->slots;
    int offset = index * 2;
    if (flags == 1) {
        *(unsigned short *)((unsigned char *)slots + offset) = context->count;
        ++context->count;
    }
    ((TextureContext490C *)lbl_803381B0)->textures[
        ((TextureContext490C *)lbl_803381B0)->slots[index]].index = index;
    if (resource) {
        fn_800C35F4(resource, index);
    }
    if (value) {
        fn_800C429C(value, index);
    }
    ((TextureContext490C *)lbl_803381B0)->textures[
        ((TextureContext490C *)lbl_803381B0)->slots[index]].flags |= flags;
}

void fn_800C49D4(void *effect)
{
    extern int fn_800C4AE4(void *effect, int code, int variant);
    extern int fn_8019D630(void);
    unsigned char *p = effect;
    fn_800C4AE4(effect, *(unsigned short *)(p + 0x222), p[0x10A]);
    p[0xD7] = p[0x24D];
    p[0xD7] += fn_8019D630() % (p[0x24E] + 1);
}

extern void fn_800C2610(int x, int y, unsigned int style, unsigned char bank, const char *format, ...);

extern void debug_printf(const char *format, ...);

extern const char lbl_80200800[];

extern const char lbl_80200810[];

extern const char lbl_8020082C[];

int fn_800C4A34(int index)
{
    EffectPointerTables *tables = (EffectPointerTables *)lbl_803381B0;
    int slot = tables->slots[index];
    void *value = tables->values[slot];
    if (slot == 0xFFFF) {
        fn_800C2610(256, 224, 0, 1, lbl_80200800, index);
        debug_printf(lbl_80200810, index);
        return 1;
    }
    if (value == 0) {
        fn_800C2610(256, 224, 0, 1, lbl_8020082C, index);
        debug_printf(lbl_80200810, index);
        return 1;
    }
    return 0;
}

int fn_800C4AE4(void *effect, int code, int variant)
{
    struct EffectAnimation4AE4 {
        unsigned short width, height;
        short x, y;
        unsigned short frames;
        unsigned char padA, flags;
    };
    extern int fn_800C4A34(int);
    extern int fn_800C4C4C(void *);
    unsigned char *p = effect;
    EffectPointerTables *tables = (EffectPointerTables *)lbl_803381B0;
    struct EffectAnimation4AE4 *animation = tables->values[tables->slots[code]];
    int result = fn_800C4A34(code);
    if (result) return result;
    *(struct EffectAnimation4AE4 **)(p + 0xDC) = animation;
    *(float *)(p + 0xEC) = (unsigned int)animation->width;
    *(float *)(p + 0xF0) = (unsigned int)animation->height;
    *(float *)(p + 0xF8) = animation->x;
    *(float *)(p + 0xFC) = animation->y;
    *(unsigned int *)(p + 0xD8) = animation->frames;
    p[0xD6] = 1024 / animation->width;
    *(unsigned int *)(p + 0xD0) |= animation->flags << 8;
    p[0x10A] = variant;
    if (!(*(unsigned int *)(p + 0xD0) & 0x20) && !animation->x && !animation->y) {
        *(float *)(p + 0xF8) = *(float *)(p + 0xEC) * 0.5f;
        *(float *)(p + 0xFC) = *(float *)(p + 0xF0) * 0.5f;
    }
    return fn_800C4C4C(effect);
}

int fn_800C4C4C(void *effect)
{
    extern void fn_8019CAC0(void *);
    extern const char lbl_80200854[];
    unsigned char *p = effect;
    struct EffectAnimation4C4C {
        unsigned char pad[0xC];
        unsigned char variable_duration;
        unsigned char padD[3];
        unsigned char durations[1];
    };
    struct EffectAnimation4C4C *animation = *(struct EffectAnimation4C4C **)(p + 0xDC);
    int result = 0;
    unsigned char x, y;
    unsigned int duration;

    if (!animation) {
        fn_8019CAC0(effect);
        debug_printf(lbl_80200854, *(signed char *)(p + 0xC9),
                     *(unsigned short *)(p + 0x222));
        return 4;
    }
    x = p[0xD7] % p[0xD6];
    y = p[0xD7] / p[0xD6];
    *(float *)(p + 0xE0) = x * *(float *)(p + 0xEC);
    *(float *)(p + 0xE4) = y * *(float *)(p + 0xF0);
    if (*(unsigned int *)(p + 0xD0) & 0x800) {
        if (!animation->variable_duration) {
            duration = 1;
        } else {
            duration = animation->durations[
                p[0x10A] * *(unsigned int *)(p + 0xD8) + p[0xD7]];
        }
        if (!(*(unsigned int *)(p + 0xD0) & 8)) {
            *(float *)(p + 0x104) += (float)(unsigned int)p[0x10B] *
                                   *(float *)(lbl_803381B0 + 0x52478);
        } else {
            *(float *)(p + 0x104) += (float)(unsigned int)p[0x10B];
        }
        *(unsigned short *)(p + 0x108) = *(float *)(p + 0x104);
        while ((*(unsigned short *)(p + 0x108) >> 4) > (unsigned short)duration) {
            *(unsigned short *)(p + 0x108) += duration << 4;
            *(float *)(p + 0x104) = *(unsigned short *)(p + 0x108);
            if (!p[0xD7]) {
                switch ((*(unsigned int *)(p + 0xD0) >> 8) & 3) {
                case 0:
                    p[0xD7] = 0;
                    result = 1;
                    break;
                case 1:
                    p[0xD7] = p[0xDB] - 1;
                    result = 3;
                    break;
                case 2:
                    p[0xD7] = 0;
                    result = 2;
                    break;
                }
            } else {
                --p[0xD7];
            }
        }
    } else {
        if (!animation->variable_duration) {
            duration = 1;
        } else {
            duration = animation->durations[
                p[0x10A] * *(unsigned int *)(p + 0xD8) + p[0xD7]];
        }
        if (!(*(unsigned int *)(p + 0xD0) & 8)) {
            *(float *)(p + 0x104) += (float)(unsigned int)p[0x10B] *
                                   *(float *)(lbl_803381B0 + 0x52478);
        } else {
            *(float *)(p + 0x104) += (float)(unsigned int)p[0x10B];
        }
        *(unsigned short *)(p + 0x108) = *(float *)(p + 0x104);
        while ((*(unsigned short *)(p + 0x108) >> 4) > (unsigned short)duration) {
            ++p[0xD7];
            *(unsigned short *)(p + 0x108) -= duration << 4;
            *(float *)(p + 0x104) = *(unsigned short *)(p + 0x108);
            if (p[0xD7] >= *(unsigned int *)(p + 0xD8)) {
                switch ((*(unsigned int *)(p + 0xD0) >> 8) & 3) {
                case 0:
                    result = 1;
                    break;
                case 1:
                    p[0xD7] -= p[0xDB];
                    result = 3;
                    break;
                case 2:
                    p[0xD7] = p[0xDB] - 1;
                    result = 2;
                    break;
                }
            }
        }
    }
    return result;
}

void *fn_800C503C(int code, int priority, void *model, int joint)
{
    extern void *fn_8019C998(int);
    extern int fn_800C4A34(int);
    extern void fn_8019CAC0(void *);
    extern void *fn_8019D610(void *, int);
    struct ActorModelAncestor;
    extern struct ActorModelAncestor *fn_801A5ADC(struct ActorModelAncestor *);
    extern void fn_800EA618(void *, void *, int);
    extern unsigned char *lbl_803381B0;
    extern const char lbl_80200890[];
    extern void debug_printf(const char *, ...);
    unsigned char *effect;
    void *actor;
    int pool = 0;
    if (code & 0x8000) {
        pool = 1;
        code &= ~0x8000;
    }
    effect = fn_8019C998(pool);
    if (effect) {
        if ((short)fn_800C4A34(code)) {
            fn_8019CAC0(effect);
            return 0;
        }
        if (model == 0) {
            *(void **)(effect + 0x8C) = lbl_803381B0 + 0x1988;
        } else {
            *(void **)(effect + 0x8C) = fn_8019D610(model, joint);
            *(unsigned int *)(effect + 0xD0) |= 0x10;
            actor = fn_801A5ADC(model);
            if (actor) {
                fn_800EA618(effect + 0x258, actor, joint);
            }
        }
        *(short *)(effect + 0x226) = -1;
        effect[0xC9] = priority;
        *(short *)(effect + 0x222) = code;
        *(short *)(effect + 0x224) = code;
        return effect;
    }
    debug_printf(lbl_80200890, priority, code);
    return 0;
}

void *fn_800C513C(int code, int priority, float *position)
{
    extern void *fn_8019C998(int);
    extern int fn_800C4A34(int);
    extern void fn_8019CAC0(void *effect);
    extern const char lbl_80200890[];
    unsigned char *effect;
    int pool = 0;
    if (code & 0x8000) {
        pool = 1;
        code &= ~0x8000;
    }
    effect = fn_8019C998(pool);
    if (effect) {
        if (fn_800C4A34(code)) {
            fn_8019CAC0(effect);
            return 0;
        }
        *(void **)(effect + 0x8C) = lbl_803381B0 + 0x1988;
        *(float *)(effect + 0x294) = *(float *)(effect + 0x4C) =
            *(float *)(effect + 0x264) = *(float *)(effect + 0x40) = position[0];
        *(float *)(effect + 0x298) = *(float *)(effect + 0x50) =
            *(float *)(effect + 0x268) = *(float *)(effect + 0x44) = position[1];
        *(float *)(effect + 0x29C) = *(float *)(effect + 0x54) =
            *(float *)(effect + 0x26C) = *(float *)(effect + 0x48) = position[2];
        *(short *)(effect + 0x226) = -1;
        effect[0xC9] = priority;
        *(short *)(effect + 0x222) = code;
        *(short *)(effect + 0x224) = code;
        return effect;
    }
    debug_printf(lbl_80200890, priority, code);
    return 0;
}

void *fn_800C5228(int code, int priority, float *position, int layer)
{
    extern void *fn_8019C998(int);
    extern int fn_800C4A34(int);
    extern void fn_8019CAC0(void *effect);
    extern void fn_800C37E0();
    extern const char lbl_80200890[];
    unsigned char *effect;
    int pool = 0;
    if (code & 0x8000) {
        pool = 1;
        code &= ~0x8000;
    }
    effect = fn_8019C998(pool);
    if (effect) {
        if (fn_800C4A34(code)) {
            fn_8019CAC0(effect);
            return 0;
        }
        *(void **)(effect + 0x8C) = lbl_803381B0 + 0x1988;
        *(float *)(effect + 0x40) = position[0];
        *(float *)(effect + 0x44) = position[1];
        *(float *)(effect + 0x48) = position[2];
        *(void (**)())(effect + 0x110) = fn_800C37E0;
        *(short *)(effect + 0x226) = layer;
        effect[0xC9] = priority;
        *(short *)(effect + 0x222) = code;
        *(short *)(effect + 0x224) = code;
        return effect;
    }
    debug_printf(lbl_80200890, priority, code);
    return 0;
}

void fn_800C52FC(void *effect, unsigned int flags, unsigned int alpha, int frame, float fade, int range, float scale, float scale_step, float lifetime)
{
    extern int fn_8019D630(void);
    extern int fn_800C4AE4(void *, int, int);
    extern void *fn_800DD838(void *);
    unsigned char *p = effect;
    if (p) {
        *(unsigned int *)(p + 0xD0) |= flags;
        if (alpha != 255) {
            *(unsigned int *)(p + 0x10C) = 0x01040500;
            *(float *)(p + 0xC4) = fade;
            *(float *)(p + 0xB4) = alpha;
        }
        p[0x10B] = frame;
        if (range != 0) {
            p[0x10B] += (unsigned int)fn_8019D630() % range;
        }
        *(float *)(p + 0x98) = scale;
        *(float *)(p + 0x9C) = scale_step;
        *(float *)(p + 0x228) = lifetime;
        *(float *)(p + 0xA0) = 1.0f;
        *(short *)(p + 0xD4) = -1;
        fn_800C4AE4(effect, *(unsigned short *)(p + 0x222), p[0x10A]);
        fn_800DD838(effect);
    }
}

void fn_800C53F8(void *actor)
{
    void **slot = (void **)((unsigned char *)actor + 0x934);
    int count;
    for (count = 0; count < 16; count++, slot++) {
        if (*slot) {
            *(float *)((unsigned char *)*slot + 0xC4) = 0.95f;
            *slot = 0;
        }
    }
}

void fn_800C5430(int code)
{
    extern int fn_800C3358(void *effect, unsigned short code);
    int i;
    unsigned int *active = (unsigned int *)(lbl_803381B0 + 0x4C2E0);
    for (i = 0; (unsigned int)i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
        if ((active[i >> 5] >> (i & 31)) & 1) {
            unsigned char *effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
            if (fn_800C3358(effect, code)) {
                *(unsigned int *)(effect + 0xD0) |= 1;
            }
        }
    }
}

void *fn_800C54D4(int code, unsigned int mask)
{
    extern int fn_800C3358(void *effect, unsigned short code);
    int i;
    unsigned int *active = (unsigned int *)(lbl_803381B0 + 0x4C2E0);
    for (i = 0; (unsigned int)i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
        if ((active[i >> 5] >> (i & 31)) & 1) {
            unsigned char *effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
            if (fn_800C3358(effect, code)) {
                if (*(unsigned int *)(effect + 0xD0) & mask) {
                    return effect;
                }
            }
        }
    }
    return 0;
}

void *fn_800C5588(int code)
{
    extern int fn_800C3358(void *effect, unsigned short code);
    int i;
    unsigned int *active = (unsigned int *)(lbl_803381B0 + 0x4C2E0);
    for (i = 0; (unsigned int)i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
        if ((active[i >> 5] >> (i & 31)) & 1) {
            unsigned char *effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
            if (fn_800C3358(effect, code)) {
                return effect;
            }
        }
    }
    return 0;
}

void fn_800C562C(void)
{
    extern void fn_8019CAC0(void *effect);
    int i;
    unsigned int *active = (unsigned int *)(lbl_803381B0 + 0x4C2E0);
    for (i = 0; (unsigned int)i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
        if ((active[i >> 5] >> (i & 31)) & 1) {
            unsigned char *effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
            if ((unsigned int)(*(unsigned short *)(effect + 0x224) - 0x400) <= 0x8F) {
                fn_8019CAC0(effect);
            }
        }
    }
}

void fn_800C56C0(void)
{
    extern void fn_800C3C08();
    extern void fn_8019CAC0(void *effect);
    int i;
    unsigned int *active = (unsigned int *)(lbl_803381B0 + 0x4C2E0);
    for (i = 0; (unsigned int)i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
        if ((active[i >> 5] >> (i & 31)) & 1) {
            unsigned char *effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
            if (*(unsigned int *)(effect + 0x110) == (unsigned int)fn_800C3C08) {
                fn_8019CAC0(effect);
            }
        }
    }
}

void fn_800C5758(void *effect)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CAC0(void *);
    extern void fn_800C42C4(void *);
    extern void (*lbl_80221014[])(void *);
    unsigned char *p = effect;
    unsigned char *work = p+0x114;
    int remove = 0;
    if (*(unsigned int *)(p+0xD0) & 1) fn_8019CAC0(effect);
    else {
        lbl_80221014[p[0xA4]](effect);
        fn_800C42C4(effect);
        if (*(float *)(p+0x228) >= 0.00000011920928955078125f) {
            if (work[0] == 2) {
                *(float *)(p+0x228) -= 1.0f;
                if (*(float *)(p+0x228) <= 0.00000011920928955078125f) remove = 1;
            } else if (work[0] == 1 || work[0] == 3) {
                *(float *)(p+0x228) -= 1.0f;
                if (*(float *)(p+0x228) <= 0.00000011920928955078125f) p[0xC9] = 1;
            } else {
                *(float *)(p+0x228) -= *(float *)(lbl_803381B0+0x52478);
                if (*(float *)(p+0x228) <= 0.00000011920928955078125f) remove = 1;
            }
        }
        if (*(unsigned int *)(work+4) & 2) *(float *)(work+8) = *(float *)(lbl_803381B0+0x52424);
        if ((*(unsigned int *)(work+4) & 1) && *(float *)(p+0x44) >= *(float *)(work+8)) remove = 1;
        if (work[0] == 3) {
            if (*(unsigned int *)(lbl_803381B0+0xA70) & 0x08000000) *(unsigned int *)(p+0xD0) |= 0x1000;
            else *(unsigned int *)(p+0xD0) &= ~0x1000;
        }
        if (*(float *)(p+0xB4) < 1.0f || (*(float *)(p+0xA8) < 1.0f && *(float *)(p+0xAC) < 1.0f && *(float *)(p+0xB0) < 1.0f)) remove = 1;
        if (remove) fn_8019CAC0(effect);
    }
}

extern void fn_800C49D4(void *effect);

void fn_800C590C(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

void fn_800C5940(void *effect)
{
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern double func_801B45C0(double, double);
    extern int fn_800C4C4C(void *);
    extern const float lbl_802008C8[], lbl_802008CC[];
    unsigned char *p = effect;
    float movement[3];
    int result;
    double decay;
    unsigned char *context;
    if (*(float *)(lbl_803381B0 + 0x52478) != lbl_802008C8[0] &&
        !(*(unsigned int *)(p + 0xD0) & 8)) {
        fn_801C8CA8((float *)(p + 0x58), movement, *(float *)(lbl_803381B0 + 0x52478));
        fn_801C8C60((float *)(p + 0x40), movement, (float *)(p + 0x40));
        fn_801C8CA8((float *)(p + 0x64), movement, *(float *)(lbl_803381B0 + 0x52478));
        fn_801C8C60((float *)(p + 0x58), movement, (float *)(p + 0x58));
        context = lbl_803381B0;
        *(float *)(p + 0x5C) += *(float *)(p + 0x70) * *(float *)(context + 0x52478);
        fn_801C8CA8((float *)(p + 0x80), movement, *(float *)(context + 0x52478));
        fn_801C8C60((float *)(p + 0x74), movement, (float *)(p + 0x74));
        context = lbl_803381B0;
        *(float *)(p + 0x98) += *(float *)(p + 0x9C) * *(float *)(context + 0x52478);
        decay = func_801B45C0(*(float *)(p + 0xA0), *(float *)(context + 0x52478));
        context = lbl_803381B0;
        *(float *)(p + 0x9C) *= decay;
        decay = func_801B45C0(*(float *)(p + 0xB8), *(float *)(context + 0x52478));
        context = lbl_803381B0;
        *(float *)(p + 0xA8) *= decay;
        decay = func_801B45C0(*(float *)(p + 0xBC), *(float *)(context + 0x52478));
        context = lbl_803381B0;
        *(float *)(p + 0xAC) *= decay;
        decay = func_801B45C0(*(float *)(p + 0xC0), *(float *)(context + 0x52478));
        context = lbl_803381B0;
        *(float *)(p + 0xB0) *= decay;
        decay = func_801B45C0(*(float *)(p + 0xC4), *(float *)(context + 0x52478));
        *(float *)(p + 0xB4) *= decay;
    } else {
        fn_801C8C60((float *)(p + 0x40), (float *)(p + 0x58), (float *)(p + 0x40));
        fn_801C8C60((float *)(p + 0x58), (float *)(p + 0x64), (float *)(p + 0x58));
        *(float *)(p + 0x5C) += *(float *)(p + 0x70);
        fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
        *(float *)(p + 0x98) += *(float *)(p + 0x9C);
        *(float *)(p + 0x9C) *= *(float *)(p + 0xA0);
        *(float *)(p + 0xA8) *= *(float *)(p + 0xB8);
        *(float *)(p + 0xAC) *= *(float *)(p + 0xBC);
        *(float *)(p + 0xB0) *= *(float *)(p + 0xC0);
        *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    }
    if (*(unsigned int *)(p + 0xD0) & 0x400000) {
        *(float *)(p + 0x44) = *(float *)(lbl_803381B0 + 0x52424) + lbl_802008CC[0];
    }
    result = fn_800C4C4C(effect);
    if (result == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
    if (result == 2) {
        if (*(unsigned int *)(p + 0xD0) & 0x8000) {
            *(unsigned int *)(p + 0xD0) |= 1;
        }
        if (*(float *)(p + 0x254) != 0.0f) {
            *(float *)(p + 0x250) += *(float *)(lbl_803381B0 + 0x52478);
            if (*(float *)(p + 0x250) >= *(float *)(p + 0x254)) {
                p[0xD7] = p[0x24D];
                *(float *)(p + 0x250) = 0.0f;
                *(float *)(p + 0x104) = 0.0f;
            }
        }
    }
}

void fn_800C5C38(void *effect)
{
    unsigned char *p = effect;
    *(float *)(p + 0xC4) = 0.9f;
    *(unsigned int *)(p + 0x10C) = 0x01040100;
    *(unsigned int *)(p + 0xD0) &= ~0x2000;
    if ((*(unsigned int *)(p + 0x114) & 2) == 0) {
        *(unsigned short *)(p + 0xD4) = 0;
    }
    p[0xA4] = 2;
    *(float *)(p + 0x9C) = 0.02f;
}

extern void fn_8019CAC0(void *effect);

extern void fn_800C42C4(void *effect);

extern void (*lbl_8022101C[])(void *effect);

void fn_800C5C84(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_8022101C[p[0xA4]](effect);
        fn_800C42C4(effect);
        /* bge is branch-if-not-LT: unordered channels skip removal too. */
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

extern void fn_800C49D4(void *effect);

void fn_800C5D38(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

void fn_800C5D6C(void *effect)
{
    typedef struct Effect5D6CVector { float x, y, z; } Effect5D6CVector;
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern double func_801B45C0(double, double);
    extern int fn_800C4C4C(void *);
    extern void fn_800C5C38(void *);
    float movement[3];
    float velocity[3];
    float matrix[12];
    Effect5D6CVector rotation;
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    float step = *(float *)(lbl_803381B0 + 0x52478);
    int change = 0;
    if (step != 1.0f && !(*(unsigned int *)(p + 0xD0) & 8)) {
        rotation = *(Effect5D6CVector *)(p + 0x74);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(p + 0x58), movement);
        fn_801C8CA8(movement, movement, step);
        fn_801C8C60((float *)(p + 0x40), movement, (float *)(p + 0x40));
        fn_801C8CA8((float *)(p + 0x80), velocity, step);
        fn_801C8C60((float *)(p + 0x74), velocity, (float *)(p + 0x74));
        *(float *)(p + 0x98) += *(float *)(p + 0x9C) * step;
        *(float *)(p + 0xB4) *= func_801B45C0(*(float *)(p + 0xC4), step);
        if (fn_800C4C4C(effect) == 2) {
            change = p[0xA4] == 1;
        }
    } else {
        rotation = *(Effect5D6CVector *)(p + 0x74);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(p + 0x58), movement);
        fn_801C8C60((float *)(p + 0x40), movement, (float *)(p + 0x40));
        fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
        *(float *)(p + 0x98) += *(float *)(p + 0x9C);
        *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
        if (fn_800C4C4C(effect) == 2 && p[0xA4] == 1) {
            change = 1;
        }
    }
    if ((*(unsigned int *)work & 1) && *(void **)(p + 0x258) &&
        (*(unsigned int *)(work + 4) & 0xFFFF0000) !=
        (*(unsigned int *)(*(unsigned char **)(p + 0x258) + 0x90) & 0xFFFF0000)) {
        change = 1;
    }
    if (change) {
        fn_800C5C38(effect);
    }
}

void fn_800C5F84(void *effect)
{
    extern void fn_8019CAC0(void *effect);
    extern void fn_800C42C4(void *effect);
    extern void (*lbl_8022102C[])(void *effect);
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_8022102C[p[0xA4]](effect);
        fn_800C42C4(effect);
        if (*(float *)(p + 0x228) != 0.0f) {
            *(float *)(p + 0x228) -= 1.0f;
            if (*(float *)(p + 0x228) == 0.0f) {
                remove = 1;
            }
        }
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800C6068(void *effect) {
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

void fn_800C609C(void *effect)
{
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern double func_801B45C0(double, double);
    extern int fn_800C4C4C(void *);
    typedef struct Effect609C {
        unsigned char pad0[0x40];
        float position[3];
        float pad4C[3];
        float velocity[3];
        float acceleration[3];
        float gravity;
        float rotation[3];
        float spin[3];
        unsigned char pad8C[0x98 - 0x8C];
        float size, size_speed, size_decay;
        unsigned int padA4;
        float red, green, blue, alpha;
        float red_decay, green_decay, blue_decay, alpha_decay;
        unsigned char padC8[8];
        unsigned int flags;
        unsigned char padD4[0x10C - 0xD4];
        unsigned int animation;
    } Effect609C;
    Effect609C *p = effect;
    float movement[3];
    if (*(float *)(lbl_803381B0 + 0x52478) != 1.0f &&
        !(p->flags & 8)) {
        fn_801C8CA8(p->velocity, movement, *(float *)(lbl_803381B0 + 0x52478));
        fn_801C8C60(p->position, movement, p->position);
        fn_801C8CA8(p->acceleration, movement, *(float *)(lbl_803381B0 + 0x52478));
        fn_801C8C60(p->velocity, movement, p->velocity);
        p->velocity[1] += p->gravity * *(float *)(lbl_803381B0 + 0x52478);
        fn_801C8CA8(p->spin, movement, *(float *)(lbl_803381B0 + 0x52478));
        fn_801C8C60(p->rotation, movement, p->rotation);
        p->size += p->size_speed * *(float *)(lbl_803381B0 + 0x52478);
        p->size_speed *= func_801B45C0(p->size_decay, *(float *)(lbl_803381B0 + 0x52478));
        p->red *= func_801B45C0(p->red_decay, *(float *)(lbl_803381B0 + 0x52478));
        p->green *= func_801B45C0(p->green_decay, *(float *)(lbl_803381B0 + 0x52478));
        p->blue *= func_801B45C0(p->blue_decay, *(float *)(lbl_803381B0 + 0x52478));
        p->alpha *= func_801B45C0(p->alpha_decay, *(float *)(lbl_803381B0 + 0x52478));
    } else {
        fn_801C8C60(p->position, p->velocity, p->position);
        fn_801C8C60(p->velocity, p->acceleration, p->velocity);
        p->velocity[1] += p->gravity;
        fn_801C8C60(p->rotation, p->spin, p->rotation);
        p->size += p->size_speed;
        p->size_speed *= p->size_decay;
        p->red *= p->red_decay;
        p->green *= p->green_decay;
        p->blue *= p->blue_decay;
        p->alpha *= p->alpha_decay;
    }
    if (p->alpha < 128.0f) {
        p->animation = 0x01040100;
    }
    if (fn_800C4C4C(effect) == 1) {
        p->flags |= 1;
    }
}

void fn_800C6328(void *effect)
{
    extern void fn_8019CAC0(void *effect);
    extern void fn_800C42C4(void *effect);
    extern void (*lbl_80221034[])(void *effect);
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_80221034[p[0xA4]](effect);
        fn_800C42C4(effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800C63DC(void *effect) {
    fn_800C49D4(effect);
    *(unsigned int *)((unsigned char *)effect + 0x10C) = 0x02000007;
    *(short *)((unsigned char *)effect + 0xD4) = -1;
    ((unsigned char *)effect)[0xA4] = 1;
}

extern int fn_800C4C4C(void *effect);

void fn_800C6424(void *effect)
{
    unsigned char *p = effect;
    *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    if (fn_800C4C4C(effect) == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

void fn_800C6474(void *effect)
{
    extern void fn_8019CAC0(void *effect);
    extern void fn_800C42C4(void *effect);
    extern void (*lbl_8022103C[])(void *effect);
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_8022103C[p[0xA4]](effect);
        fn_800C42C4(effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800C6528(void *effect)
{
    extern int fn_8019D630(void);
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    fn_800C49D4(effect);
    *(unsigned int *)(p + 0x10C) = 0x01040100;
    *(float *)(work + 8) = 0.0f;
    if (*(int *)(work + 0xC) == 0) {
        *(float *)(p + 0xB4) = 128.0f;
        *(short *)(p + 0xD4) = -1;
        ++p[0xA4];
    } else {
        *(short *)(p + 0xD4) = fn_8019D630() & 0x1E;
        *(float *)(p + 0xB4) = 255.0f;
        p[0xA4] = 2;
    }
}

extern int fn_800C3358(void *effect, unsigned short code);

extern float func_801B5C1C(float);

void fn_800C65BC(void *effect)
{
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    unsigned char *parent = *(unsigned char **)(p + 0x258);
    *(float *)(p + 0x98) += *(float *)(p + 0x9C);
    if (fn_800C3358(effect, 0x122)) {
        *(float *)(p + 0xB4) += 24.0f;
        if (*(float *)(p + 0xB4) > 255.0f) {
            *(float *)(p + 0xB4) = 64.0f;
        }
        if (parent && parent[0x97] == 3 &&
            (*(unsigned int *)(*(unsigned char **)(p + 0x258) + 0x7A8) & 0x1000)) {
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                *(unsigned int *)(p + 0xD0) |= 0x1000;
            } else {
                *(unsigned int *)(p + 0xD0) &= ~0x1000;
            }
        }
    } else {
        *(float *)(p + 0xB4) += 2.0f * func_801B5C1C(*(float *)(work + 8));
        *(float *)(work + 8) += 0.03f;
    }
    *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    if (fn_800C4C4C(effect) == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

void fn_800C66E8(void *effect)
{
    extern void fn_801C8C60(float *, float *, float *);
    extern int fn_8019D630(void);
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    fn_801C8C60((float *)(p + 0x40), (float *)(p + 0x58), (float *)(p + 0x40));
    fn_801C8C60((float *)(p + 0x58), (float *)(p + 0x64), (float *)(p + 0x58));
    *(float *)(p + 0x98) += *(float *)(p + 0x9C);
    *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    *(float *)(work + 0x10) += 1.0f;
    if (*(float *)(work + 0x10) >= 20.0f) {
        *(float *)(p + 0x5C) = (fn_8019D630() & 1) * 0.5f;
        *(float *)(p + 0x60) = 0.0f;
        *(float *)(p + 0x68) = 0.0f;
        *(float *)(p + 0x6C) = 0.0f;
        *(float *)(p + 0xC4) = 0.9f;
        ++p[0xA4];
    }
    if (fn_800C4C4C(effect) == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

void fn_800C6804(void *effect)
{
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *p = effect;
    fn_801C8C60((float *)(p + 0x40), (float *)(p + 0x58), (float *)(p + 0x40));
    fn_801C8C60((float *)(p + 0x58), (float *)(p + 0x64), (float *)(p + 0x58));
    *(float *)(p + 0x98) += *(float *)(p + 0x9C);
    *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    if (fn_800C4C4C(effect) == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

void fn_800C688C(void *effect)
{
    extern void fn_8019CAC0(void *effect);
    extern void (*lbl_8022104C[])(void *effect);
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_8022104C[p[0xA4]](effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800C6938(void *effect)
{
    unsigned char *p = effect;
    fn_800C49D4(effect);
    if (p[0xCA] == 0) {
        *(unsigned int *)(p + 0x10C) = 0x01040100;
        *(float *)(p + 0x98) = 2.0f;
        *(float *)(p + 0x9C) = 0.03f;
    }
    ++p[0xA4];
}

void fn_800C69A0(void *effect)
{
    extern unsigned char *lbl_803381B0;
    extern double func_801B45C0(double, double);
    extern int fn_800C4C4C(void *);
    extern void *fn_800C513C(int, int, float *);
    extern int fn_800C4AE4(void *, int, int);
    unsigned char *p = effect;
    float step = *(float *)(lbl_803381B0+0x52484);
    int state;
    if (*(unsigned int *)(lbl_803381B0+0xAA4) & 0x40000000) {
        p[0x10B] = 4;
        *(float *)(p+0x98) += *(float *)(p+0x9C) * step;
    } else {
        p[0x10B] = 16;
        *(float *)(p+0x98) += *(float *)(p+0x9C) * step * 2.0f;
    }
    *(float *)(p+0xB4) *= func_801B45C0(*(float *)(p+0xC4), *(float *)(lbl_803381B0+0x52478));
    state = fn_800C4C4C(effect);
    if (state == 2) {
        int end = 0x14D;
        if (p[0xCA] == 1) end = 0x2AA;
        if (*(unsigned short *)(p+0x222) < end) {
            unsigned char *child = fn_800C513C(*(unsigned short *)(p+0x222), 1, (float *)(p+0x40));
            if (child) {
                *(unsigned int *)(child+0x10C) = 0x1040100;
                p[0x10B] = 4;
                *(float *)(child+0x98) = *(float *)(p+0x98);
                *(float *)(child+0xC4) = 0.9f;
            }
            p[0x24E] = p[0x24D] = 0;
            *(short *)(p+0xD4) = 0;
            *(unsigned short *)(p+0x222) += 1;
            *(float *)(p+0x228) = 0.0f;
            *(unsigned short *)(p+0x224) += 1;
            fn_800C4AE4(effect, *(unsigned short *)(p+0x222), 0);
            p[0xA4] = 1;
        } else if (p[0xA4] == 1) {
            *(unsigned int *)(p+0xD0) &= ~0x2000;
            *(unsigned int *)(p+0x10C) = 0x1040100;
            *(float *)(p+0xC4) = 0.9f;
            *(float *)(p+0x9C) = 0.01f;
            *(short *)(p+0xD4) = 0;
            p[0xA4] = state;
        }
    }
}

void fn_800C6B4C(void *effect)
{
    extern void fn_8019CAC0(void *effect);
    extern void fn_800C42C4(void *effect);
    extern void (*lbl_80221058[])(void *effect);
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_80221058[p[0xA4]](effect);
        fn_800C42C4(effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800C6C00(void *effect)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800C3358(void *effect, unsigned short code);
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    float *work = (float *)(p + 0x114);
    int first, second;
    fn_800C49D4(effect);
    first = fn_800C3358(effect, 0x152);
    second = fn_800C3358(effect, 0x153);
    if (first || second) {
        *(float *)(p + 0xEC) = *(short *)(base + 0x2934);
        if (*(float *)(p + 0xEC) <= 0.0f) {
            *(float *)(p + 0xEC) = 0.0f;
            *(unsigned int *)(p + 0xD0) |= 0x1000;
        }
    }
    *(float *)(p + 0x40) = *(float *)(base + 0x10C4) + work[0];
    *(float *)(p + 0x44) = *(float *)(base + 0x10C8) + work[1] - 20.0f;
    p[0xA4] = 1;
}

extern unsigned char lbl_802C6280[];

void fn_800C6CE8(void *effect)
{
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    *(float *)(p + 0x40) = *(float *)(base + 0x10C4) + *(float *)(p + 0x114);
    *(float *)(p + 0x44) = *(float *)(base + 0x10C8) + *(float *)(p + 0x118) - 20.0f;
    if (fn_800C4C4C(effect) == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

void fn_800C6D6C(void *effect)
{
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *work = p + 0x114;
    switch (p[0xA5]) {
    case 0:
        ++p[0xA5];
    case 1:
        if (*(unsigned short *)(work + 0xC) == 0) {
            *(float *)(p + 0xEC) -= 3.0f;
            if (*(float *)(p + 0xEC) <= *(short *)(base + 0x2934)) {
                p[0xA4] = 1;
                p[0xA5] = 0;
                *(float *)(p + 0xEC) = *(short *)(base + 0x2934);
            }
        } else {
            --*(unsigned short *)(work + 0xC);
        }
        if (*(float *)(p + 0xEC) <= 0.0f) {
            *(float *)(p + 0xEC) = 0.0f;
            *(unsigned int *)(p + 0xD0) |= 0x1000;
        }
        break;
    }
    *(float *)(p + 0x40) = *(float *)(base + 0x10C4) + *(float *)(work + 0);
    *(float *)(p + 0x44) = *(float *)(base + 0x10C8) + *(float *)(work + 4) - 20.0f;
    if (fn_800C4C4C(effect) == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

void fn_800C6EC8(void *effect)
{
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *work = p + 0x114;
    switch (p[0xA5]) {
    case 0:
        *(short *)(work + 0x14) += 18;
        ++p[0xA5];
    case 1:
        if (*(unsigned short *)(work + 0xC) == 0) {
            *(short *)(work + 0x14) -= 3;
            *(float *)(work + 0) -= 3.0f;
            if (*(short *)(work + 0x14) <= 0) {
                *(float *)(work + 0) -= *(short *)(work + 0x14);
                p[0xA4] = 1;
                p[0xA5] = 0;
                *(short *)(work + 0x14) = 0;
            }
        } else {
            --*(unsigned short *)(work + 0xC);
        }
        break;
    }
    *(float *)(p + 0x40) = *(float *)(base + 0x10C4) + *(float *)(work + 0);
    *(float *)(p + 0x44) = *(float *)(base + 0x10C8) + *(float *)(work + 4) - 20.0f;
    if (fn_800C4C4C(effect) == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

void fn_800C6FF8(void *effect)
{
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    switch (p[0xA5]) {
    case 0:
        ++p[0xA5];
    case 1:
        if (*(unsigned short *)(work + 0xC) == 0) {
            *(float *)(p + 0xC4) = 0.92f;
        } else {
            --*(unsigned short *)(work + 0xC);
        }
        break;
    }
    *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    if (fn_800C4C4C(effect) == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

extern void fn_8019CAC0(void *effect);
extern void (*lbl_8022106C[])(void *effect);

void fn_800C7098(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;
    if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) == 0) {
        *(unsigned int *)(p + 0xD0) &= ~0x1000;
    } else {
        *(unsigned int *)(p + 0xD0) |= 0x1000;
    }
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_8022106C[p[0xA4]](effect);
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800C7134(void *effect)
{
    typedef struct Effect7134Work {
        float unused, x, y;
        unsigned char padC[8];
        unsigned char side;
    } Effect7134Work;
    typedef struct Effect7134 {
        unsigned char pad0[0x40];
        float x, y;
        unsigned char pad48[0xA4 - 0x48];
        unsigned char state;
        unsigned char padA5[0x114 - 0xA5];
        Effect7134Work work;
    } Effect7134;
    Effect7134 *p = effect;
    unsigned char *base = lbl_802C6280;
    Effect7134Work *work = &p->work;
    fn_800C49D4(effect);
    if (work->side) p->x = work->x + (float)*(signed char *)(base + 0x28FC);
    else p->x = work->x + (float)*(signed char *)(base + 0x2900);
    p->y = work->y;
    if (work->side) p->y += (float)*(signed char *)(base + 0x28FD);
    else p->y += (float)*(signed char *)(base + 0x2901);
    p->state = 1;
}

void fn_800C7210(void *effect)
{
    typedef struct Effect7210Work {
        float unused, x, y;
        unsigned char padC[5];
        unsigned char update;
        unsigned char pad12[2];
        unsigned char side;
    } Effect7210Work;
    typedef struct Effect7210 {
        unsigned char pad0[0x40];
        float x, y;
        unsigned char pad48[0xD0 - 0x48];
        unsigned int flags;
        unsigned char padD4[0x114 - 0xD4];
        Effect7210Work work;
    } Effect7210;
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800FE1A8(void *actor);
    Effect7210 *p = effect;
    unsigned char *base = lbl_802C6280;
    Effect7210Work *work = &p->work;
    fn_801C8C60((float *)((unsigned char *)p + 0x74),
                (float *)((unsigned char *)p + 0x80),
                (float *)((unsigned char *)p + 0x74));
    if (work->side) p->x = work->x + (float)*(signed char *)(base + 0x28FC);
    else p->x = work->x + (float)*(signed char *)(base + 0x2900);
    p->y = work->y;
    if (work->side) p->y += (float)*(signed char *)(base + 0x28FD);
    else p->y += (float)*(signed char *)(base + 0x2901);
    if (work->update) fn_800FE1A8(effect);
    if (fn_800C4C4C(effect) == 1) p->flags |= 1;
}

void fn_800C7320(void *effect)
{
    typedef struct Effect7320Vector { float x, y, z; } Effect7320Vector;
    typedef struct Effect7320Work {
        float unused, x, y;
        unsigned char padC[8];
        unsigned char side;
    } Effect7320Work;
    typedef struct Effect7320 {
        unsigned char pad0[0x40];
        float position[3];
        unsigned char pad4C[0x74-0x4C];
        Effect7320Vector rotation;
        unsigned char pad80[0x98-0x80];
        float scale, step;
        unsigned char padA0[8];
        float red, green, blue, alpha;
        unsigned char padB8[0xC4-0xB8];
        float decay;
        unsigned char padC8[8];
        unsigned int flags;
        unsigned char padD4[0x114-0xD4];
        Effect7320Work work;
    } Effect7320;
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    float movement[3];
    float matrix[12];
    Effect7320Vector rotation;
    Effect7320 *p = effect;
    unsigned char *base = lbl_802C6280;
    Effect7320Work *work = &p->work;
    if (work->side) p->position[0] = work->x + (float)*(signed char *)(base + 0x28FC);
    else p->position[0] = work->x + (float)*(signed char *)(base + 0x2900);
    p->position[1] = work->y;
    if (work->side) p->position[1] += (float)*(signed char *)(base + 0x28FD);
    else p->position[1] += (float)*(signed char *)(base + 0x2901);
    rotation = p->rotation;
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, (float *)((unsigned char *)p + 0x58), movement);
    fn_801C8C60(p->position, movement, p->position);
    fn_801C8C60((float *)&p->rotation, (float *)((unsigned char *)p + 0x80), (float *)&p->rotation);
    p->scale += p->step;
    p->alpha *= p->decay;
    if (p->alpha < 1.0f || (p->red < 1.0f && p->green < 1.0f && p->blue < 1.0f)) {
        p->flags |= 1;
    }
}

extern void fn_8019CAC0(void *effect);
extern void (*lbl_80221078[])(void *effect);

void fn_800C74B0(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_80221078[p[0xA4]](effect);
        if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) == 0) {
            *(unsigned int *)(p + 0xD0) &= ~0x1000;
        } else {
            *(unsigned int *)(p + 0xD0) |= 0x1000;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800C7548(void *effect)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800C49D4(void *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800FE1A8(void *);
    float value;
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *work = p + 0x114;
    fn_800C49D4(effect);
    fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
    value = *(float *)(work + 4) + (float)*(signed char *)(base + 0x2900);
    *(float *)(p + 0x40) = value;
    if (work[0x10]) {
        *(float *)(p + 0x44) = *(float *)(work + 8) - (float)*(short *)(base + 0x28AC);
    } else {
        *(float *)(p + 0x44) = *(float *)(work + 8) + (float)*(short *)(base + 0x28AC);
    }
    *(float *)(p + 0x44) += (float)*(signed char *)(base + 0x2901);
    if (work[0x11]) fn_800FE1A8(effect);
    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x49000000) {
        *(unsigned int *)(p + 0xD0) |= 0x1000;
        *(unsigned int *)(p + 0x10C) = 0x1040100;
        if (*(unsigned int *)(p + 0xD0) & 0x2000) *(float *)(p + 0xC4) = 0.8f;
        else *(float *)(p + 0xC4) = 0.95f;
        p[0xA4] = 1;
        {
            register float alpha asm("fr12") = 0.0f;
            *(float *)(p + 0xB4) = alpha;
        }
    } else {
        unsigned int flags = *(unsigned int *)(p + 0xD0);
        *(unsigned int *)(p + 0xD0) = flags & ~0x1000U;
        *(unsigned int *)(p + 0x10C) = 0x100;
        *(float *)(p + 0xB4) = 255.0f;
        p[0xA4] = 0;
    }
}

void fn_800C76F4(void *effect)
{
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800FE1A8(void *actor);
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *work = p + 0x114;
    fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
    *(float *)(p + 0x40) = *(float *)(work + 4) + (float)*(signed char *)(base + 0x2900);
    if (work[0x10]) {
        *(float *)(p + 0x44) = *(float *)(work + 8) - (float)*(short *)(base + 0x28AC);
    } else {
        *(float *)(p + 0x44) = *(float *)(work + 8) + (float)*(short *)(base + 0x28AC);
    }
    *(float *)(p + 0x44) += (float)*(signed char *)(base + 0x2901);
    if (work[0x11]) fn_800FE1A8(effect);
    if (p[0xA5] == 0) {
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x49000000) p[0xA5]++;
        *(float *)(p + 0xB4) += 16.0f;
        if (*(float *)(p + 0xB4) >= 255.0f) {
            *(float *)(p + 0xB4) = 255.0f;
            *(unsigned int *)(p + 0x10C) = 0x100;
        }
        *(unsigned int *)(p + 0xD0) &= ~0x1000;
    } else {
        if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x49000000) == 0) p[0xA5] = 0;
        *(unsigned int *)(p + 0x10C) = 0x1040100;
        if (*(unsigned int *)(p + 0xD0) & 0x2000) *(float *)(p + 0xC4) = 0.8f;
        else *(float *)(p + 0xC4) = 0.95f;
        *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
        if (*(float *)(p + 0xB4) < 1.0f) *(unsigned int *)(p + 0xD0) |= 0x1000;
    }
    if (fn_800C4C4C(effect) == 1) *(unsigned int *)(p + 0xD0) |= 1;
}

extern void (*lbl_80221080[])(void *effect);

void fn_800C7908(void *effect)
{
    if (*(unsigned int *)((unsigned char *)effect + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_80221080[((unsigned char *)effect)[0xA4]](effect);
    }
}

void fn_800C7954(void *effect)
{
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *work = p + 0x114;
    fn_800C49D4(effect);
    *(unsigned int *)(p + 0xD0) |= 0x80000;
    *(float *)(p + 0x40) += *(float *)(base + 0x28A8);
    if (*(float *)(p + 0x40) <= -128.0f) {
        *(float *)(p + 0x40) = 640.0f;
    } else if (*(float *)(p + 0x40) >= 640.0f) {
        *(float *)(p + 0x40) = -128.0f;
    }
    if (work[0x10]) {
        *(float *)(p + 0x44) = *(float *)(work + 8) - (float)*(short *)(base + 0x28AC);
    } else {
        *(float *)(p + 0x44) = *(float *)(work + 8) + (float)*(short *)(base + 0x28AC);
    }
    p[0xA4] = 1;
}

void fn_800C7A60(void *effect)
{
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *work = p + 0x114;
    if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x02000000) {
        *(unsigned int *)(p + 0x22C) |= 0x40000;
    } else {
        *(unsigned int *)(p + 0x22C) &= ~0x40000;
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x10000) {
        *(short *)(p + 0x226) = 4;
    } else {
        *(short *)(p + 0x226) = 2;
    }
    *(float *)(p + 0x40) += *(float *)(base + 0x28A8);
    if (*(float *)(p + 0x40) <= -128.0f) {
        *(float *)(p + 0x40) = 640.0f;
    } else if (*(float *)(p + 0x40) >= 640.0f) {
        *(float *)(p + 0x40) = -128.0f;
    }
    if (work[0x10]) {
        *(float *)(p + 0x44) = *(float *)(work + 8) - (float)*(short *)(base + 0x28AC);
    } else {
        *(float *)(p + 0x44) = *(float *)(work + 8) + (float)*(short *)(base + 0x28AC);
    }
    if (fn_800C4C4C(effect) == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

extern void (*lbl_80221088[])(void *effect);

void fn_800C7BB4(void *effect)
{
    lbl_80221088[((unsigned char *)effect)[0xA4]](effect);
}

void fn_800C7BEC(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

extern void fn_8019CAC0(void *effect);

void fn_800C7C20(void *effect)
{
    fn_8019CAC0(effect);
}

void fn_800C7C40(void *effect)
{
    extern void fn_8019CAC0(void *effect);
    extern void fn_800C42C4(void *effect);
    extern void (*lbl_80221090[])(void *effect);
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_80221090[p[0xA4]](effect);
        fn_800C42C4(effect);
        if (*(float *)(p + 0x228) != 0.0f) {
            *(float *)(p + 0x228) -= 1.0f;
            if (*(float *)(p + 0x228) == 0.0f) {
                remove = 1;
            }
        }
        if (*(float *)(p + 0xB4) < 5.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800C7D2C(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

void fn_800C7D60(void *effect)
{
    extern void fn_801C8C60(float *, float *, float *);
    extern double func_801B5398(double);
    extern int fn_8019D630(void);
    extern int fn_800C4C4C(void *);
    unsigned char *p = effect;
    fn_801C8C60((float *)(p+0x40), (float *)(p+0x58), (float *)(p+0x40));
    *(float *)(p+0x60) = func_801B5398(*(float *)(p+0x6C) * 3.1415927f / 180.0f) * 0.5;
    *(float *)(p+0x6C) += (unsigned int)fn_8019D630() % (unsigned int)*(float *)(p+0x64) + 1;
    if (*(float *)(p+0x6C) > 360.0f) *(float *)(p+0x6C) = 0.0f;
    fn_801C8C60((float *)(p+0x74), (float *)(p+0x80), (float *)(p+0x74));
    *(float *)(p+0x98) += *(float *)(p+0x9C);
    *(float *)(p+0x9C) *= *(float *)(p+0xA0);
    *(float *)(p+0xA8) *= *(float *)(p+0xB8);
    *(float *)(p+0xAC) *= *(float *)(p+0xBC);
    *(float *)(p+0xB0) *= *(float *)(p+0xC0);
    *(float *)(p+0xB4) *= *(float *)(p+0xC4);
    if (*(float *)(p+0xB4) < 128.0f) *(unsigned int *)(p+0x10C) = 0x1040100;
    if (fn_800C4C4C(effect) == 1) *(unsigned int *)(p+0xD0) |= 1;
}

extern void (*lbl_80221098[])(void *effect);

void fn_800C7F0C(void *effect)
{
    lbl_80221098[((unsigned char *)effect)[0xA4]](effect);
}

void fn_800C7F44(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

extern unsigned char *lbl_803381B0;

void fn_800C7F78(void *effect)
{
    if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x00200000) == 0) {
        fn_8019CAC0(effect);
    }
}

extern void (*lbl_802210A0[])(void *effect);

void fn_800C7FA8(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_802210A0[p[0xA4]](effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

extern unsigned char lbl_802C6280[];

void fn_800C8054(void *effect)
{
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    float *offset = (float *)(p + 0x114);
    fn_800C49D4(effect);
    *(float *)(p + 0x40) = *(float *)(base + 0x10C4) + offset[0];
    *(float *)(p + 0x44) = *(float *)(base + 0x10C8) + offset[1] - 20.0f;
    p[0xA4] = 1;
}

void fn_800C80C0(void *effect)
{
    extern const float lbl_80200A58[], lbl_80200A68[];
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *work = p + 0x114;
    int step;
    *(float *)(p + 0x40) = *(float *)(base + 0x10C4) + *(float *)work;
    *(float *)(p + 0x44) = *(float *)(base + 0x10C8) + *(float *)(work + 4) - lbl_80200A58[0];
    if (*(unsigned short *)(work + 0x12) == 0) {
        *(float *)(p + 0x98) += *(float *)(p + 0x9C);
        if (*(unsigned short *)(work + 0x14)) {
            if (*(unsigned short *)(work + 0x16)) {
                *(float *)(p + 0x44) += *(float *)(p + 0x70);
            }
            *(unsigned int *)(p + 0x10C) = 0x01040100;
        }
        *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
        if (*(unsigned short *)(work + 0x10)) {
            step = *(short *)(work + 0x1C);
            *(unsigned short *)(work + 0x10) -= step < 0 ? -step : step;
            *(float *)work += step;
            if (*(float *)(work + 0x18) < *(float *)(p + 0x98)) {
                *(float *)(p + 0x98) = *(float *)(work + 0x18);
            }
        }
    } else {
        --*(unsigned short *)(work + 0x12);
    }
    if (*(unsigned short *)(work + 0x12) && *(unsigned short *)(work + 0x14)) {
        if (*(unsigned short *)(work + 0x12) & 1) {
            *(float *)(p + 0x44) -= lbl_80200A68[0];
        } else {
            *(float *)(p + 0x44) += lbl_80200A68[0];
        }
    }
}

extern void (*lbl_802210AC[])(void *effect);

void fn_800C821C(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_802210AC[p[0xA4]](effect);
        if (*(float *)(p + 0xB4) < 80.0f) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800C82A4(void *effect)
{
    extern void *fn_800DD838(void *effect);
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    fn_800C49D4(effect);
    *(short *)(work + 0x1A) = 2;
    *(unsigned int *)(p + 0xD0) |= 0x20000;
    fn_800DD838(effect);
    if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000) == 0x02000000) {
        *(unsigned int *)(p + 0xD0) &= ~0x1000;
        *(float *)(p + 0xA8) = 255.0f;
        *(float *)(p + 0xAC) = 255.0f;
        *(float *)(p + 0xB0) = 255.0f;
        *(float *)(p + 0xB4) = 255.0f;
        *(float *)(p + 0xB8) = 1.0f;
        *(float *)(p + 0xBC) = 1.0f;
        *(float *)(p + 0xC0) = 1.0f;
        *(float *)(p + 0xC4) = 1.0f;
        *(short *)(work + 0x18) = 0;
        p[0xA4] = 4;
    } else {
        p[0xA4] = 1;
    }
}

void fn_800C835C(void *effect)
{
    typedef struct Effect835CVector { float x, y, z; } Effect835CVector;
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern float fn_800E90A4(float *, float *);
    extern int fn_800C4C4C(void *);
    float movement[3];
    float matrix[12];
    Effect835CVector rotation;
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *work = p + 0x114;
    rotation = *(Effect835CVector *)(p + 0x74);
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, (float *)(p + 0x58), movement);
    fn_801C8C60((float *)(p + 0x40), movement, (float *)(p + 0x40));
    *(float *)(p + 0x5C) -= *(float *)(p + 0x70);
    if (*(float *)(p + 0x44) < *(float *)(p + 0x364)) {
        *(float *)(work + 0) -= *(float *)(work + 0) * 0.25f;
        *(float *)(work + 4) -= *(float *)(work + 4) * 0.25f;
        *(float *)(work + 8) -= *(float *)(work + 8) * 0.25f;
        *(float *)(p + 0x58) = *(float *)(work + 0);
        *(float *)(p + 0x5C) = *(float *)(work + 4);
        *(float *)(p + 0x60) = *(float *)(work + 8);
        *(unsigned short *)(work + 0x18) = 360;
        *(float *)(work + 0x10) = 0.0f;
        if (++p[0xA5] > 16) {
            ++p[0xA4];
            p[0xA5] = 0;
            *(unsigned int *)(p + 0xD0) &= ~0x20000;
        }
    }
    if (p[0xA5] > 4) {
        if (fn_800E90A4((float *)(p + 0x27C), (float *)(base + 0x19C)) < 22500.0f) {
            p[0xA4] = 2;
            p[0xA5] = 0;
            *(unsigned int *)(p + 0xD0) &= ~0x1000;
            *(float *)(p + 0xB4) = *(float *)(p + 0xB0) =
                *(float *)(p + 0xAC) = *(float *)(p + 0xA8) = 255.0f;
            *(float *)(p + 0xC4) = *(float *)(p + 0xC0) =
                *(float *)(p + 0xBC) = *(float *)(p + 0xB8) = 1.0f;
            *(unsigned short *)(work + 0x18) = 0;
        } else {
            if (--*(unsigned short *)(work + 0x18) == 0) {
                *(unsigned int *)(p + 0xD0) |= 1;
            }
            if (*(unsigned short *)(work + 0x18) < 120) {
                *(unsigned int *)(p + 0x10C) = 0x01040100;
                *(float *)(p + 0xB4) = *(unsigned short *)(work + 0x18);
            }
        }
    }
    if (*(float *)(p + 0x40) < 0.0f) {
        *(float *)(p + 0x40) += 8.0f;
        if (*(float *)(p + 0x40) > 0.0f) {
            *(float *)(p + 0x40) = 0.0f;
        }
    }
    if (*(float *)(p + 0x40) > 0.0f) {
        *(float *)(p + 0x40) -= 8.0f;
        if (*(float *)(p + 0x40) < 0.0f) {
            *(float *)(p + 0x40) = 0.0f;
        }
    }
    if (fn_800C4C4C(effect) == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

void fn_800C85FC(void *effect)
{
    typedef struct Effect85FCVector { float x, y, z; } Effect85FCVector;
    extern void fn_8019D768(float *, float *);
    extern float fn_800E90A4(float *, float *);
    extern int fn_800C4C4C(void *);
    unsigned char *p = effect;
    Effect85FCVector projected;
    Effect85FCVector copy = *(Effect85FCVector *)(p + 0x27C);
    unsigned char *base = lbl_802C6280;
    unsigned char *work = p + 0x114;
    fn_8019D768((float *)&copy, (float *)&projected);
    if (*(float *)(p + 0x48) > *(float *)(base + 0x68) + 800.0f ||
        *(float *)(p + 0x48) < *(float *)(base + 0x68) - 800.0f ||
        projected.x > 632.0f || projected.x < -120.0f ||
        projected.y > 568.0f || projected.y < -120.0f) {
        ++p[0xA4];
        goto reset;
    }
    if (fn_800E90A4((float *)(p + 0x27C), (float *)(base + 0x19C)) < 22500.0f) {
reset:
        *(unsigned int *)(p + 0xD0) &= ~0x1000;
        *(float *)(p + 0xB4) = *(float *)(p + 0xB0) =
            *(float *)(p + 0xAC) = *(float *)(p + 0xA8) = 255.0f;
        *(float *)(p + 0xC4) = *(float *)(p + 0xC0) =
            *(float *)(p + 0xBC) = *(float *)(p + 0xB8) = 1.0f;
        ++p[0xA4];
        *(unsigned short *)(work + 0x18) = 0;
    } else {
        if (--*(unsigned short *)(work + 0x18) == 0) {
            *(unsigned int *)(p + 0xD0) |= 1;
        }
        if (*(unsigned short *)(work + 0x18) < 120) {
            *(unsigned int *)(p + 0x10C) = 0x01040100;
            *(float *)(p + 0xB4) = *(unsigned short *)(work + 0x18);
        }
    }
    *(float *)(p + 0x5C) -= *(float *)(p + 0x70);
    if (*(float *)(p + 0x40) < 0.0f) {
        *(float *)(p + 0x40) += 8.0f;
        if (*(float *)(p + 0x40) > 0.0f) {
            *(float *)(p + 0x40) = 0.0f;
        }
    }
    if (*(float *)(p + 0x40) > 0.0f) {
        *(float *)(p + 0x40) -= 8.0f;
        if (*(float *)(p + 0x40) < 0.0f) {
            *(float *)(p + 0x40) = 0.0f;
        }
    }
    if (fn_800C4C4C(effect) == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

void fn_800C8834(void *effect)
{
    extern float fn_800E90A4(float *, float *);
    extern int fn_80129D10(int, int);
    extern void fn_800D75D4(int);
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *work = p + 0x114;
    int duration;
    *(float *)(p + 0x44) += func_801B5C1C(*(float *)(work + 0x10)) * 20.0f;
    if (p[0xA4] == 4) {
        *(float *)(work + 0x10) += 0.0016666667f;
        duration = 120;
    } else {
        *(float *)(work + 0x10) += 0.2f;
        duration = 20;
    }
    *(float *)(p + 0x40) += (*(float *)(base + 0x60) - *(float *)(p + 0x40)) / duration * *(unsigned short *)(work + 0x18);
    *(float *)(p + 0x44) += (*(float *)(base + 0x64) - *(float *)(p + 0x44) + 30.0f) / duration * *(unsigned short *)(work + 0x18);
    *(float *)(p + 0x48) += (*(float *)(base + 0x68) - *(float *)(p + 0x48)) / duration * *(unsigned short *)(work + 0x18);
    {
        float distance = fn_800E90A4((float *)(p + 0x27C), (float *)(base + 0x19C));
        if (++*(unsigned short *)(work + 0x18) >= (unsigned int)duration || distance < 6400.0f) {
            fn_80129D10(0, 0x57);
            fn_800D75D4(2);
            if (fn_800C3358(effect, 0xDD)) *(int *)(lbl_803381B0 + 0xF8) += 1;
            if (fn_800C3358(effect, 0xDE)) *(int *)(lbl_803381B0 + 0xF8) += 10;
            if (fn_800C3358(effect, 0xDF)) *(int *)(lbl_803381B0 + 0xF8) += 50;
            if (fn_800C3358(effect, 0xE0)) *(int *)(lbl_803381B0 + 0xF8) += 100;
            if (*(short *)(lbl_803381B0 + 0xE0) > *(short *)(lbl_803381B0 + 0xE2))
                *(short *)(lbl_803381B0 + 0xE0) = *(short *)(lbl_803381B0 + 0xE2);
            *(short *)(base + 0x1112) = 300;
            *(unsigned int *)(p + 0xD0) |= 1;
        }
    }
    *(float *)(p + 0x5C) -= *(float *)(p + 0x70);
    if (*(float *)(p + 0x40) < 0.0f) {
        *(float *)(p + 0x40) += 8.0f;
        if (*(float *)(p + 0x40) > 0.0f) *(float *)(p + 0x40) = 0.0f;
    }
    if (*(float *)(p + 0x40) > 0.0f) {
        *(float *)(p + 0x40) -= 8.0f;
        if (*(float *)(p + 0x40) < 0.0f) *(float *)(p + 0x40) = 0.0f;
    }
    if (fn_800C4C4C(effect) == 1) *(unsigned int *)(p + 0xD0) |= 1;
}

extern void (*lbl_802210C0[])(void *effect);

void fn_800C8B24(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_802210C0[p[0xA4]](effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

extern void *fn_800DD838(void *effect);

void fn_800C8BD0(void *effect)
{
    fn_800C49D4(effect);
    *(unsigned int *)((unsigned char *)effect + 0xD0) |= 0x20000;
    fn_800DD838(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

void fn_800C8C18(void *effect)
{
    typedef struct Effect8C18Vector { float x, y, z; } Effect8C18Vector;
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern double func_801B45C0(double, double);
    extern const float lbl_80200AF4[], lbl_80200AF8[], lbl_80200AFC[];
    extern const float lbl_80200B00[], lbl_80200B04[];
    float movement[3];
    float matrix[12];
    Effect8C18Vector rotation;
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    unsigned char *context;
    float step = *(float *)(lbl_803381B0 + 0x52478);
    if (step != lbl_80200AF4[0] && !(*(unsigned int *)(p + 0xD0) & 8)) {
        rotation = *(Effect8C18Vector *)(p + 0x74);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(p + 0x58), movement);
        fn_801C8CA8(movement, movement, step);
        fn_801C8C60((float *)(p + 0x40), movement, (float *)(p + 0x40));
        context = lbl_803381B0;
        *(float *)(p + 0x5C) -= *(float *)(p + 0x70) * lbl_80200AF8[0] * step;
        *(float *)(p + 0xB4) *= func_801B45C0(*(float *)(p + 0xC4), *(float *)(context + 0x52478));
    } else {
        rotation = *(Effect8C18Vector *)(p + 0x74);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(p + 0x58), movement);
        fn_801C8C60((float *)(p + 0x40), movement, (float *)(p + 0x40));
        *(float *)(p + 0x5C) -= *(float *)(p + 0x70) * lbl_80200AF8[0];
        *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    }
    if (*(float *)(p + 0x44) < *(float *)(p + 0x364)) {
        *(float *)(work + 0) -= *(float *)(work + 0) * lbl_80200AFC[0];
        *(float *)(work + 4) -= *(float *)(work + 4) * lbl_80200AFC[0];
        *(float *)(work + 8) -= *(float *)(work + 8) * lbl_80200AFC[0];
        *(float *)(p + 0x58) = *(float *)(work + 0);
        *(float *)(p + 0x5C) = *(float *)(work + 4);
        *(float *)(p + 0x60) = *(float *)(work + 8);
        *(unsigned short *)(work + 0x18) = 360;
        *(float *)(work + 0x10) = lbl_80200B00[0];
        if (++p[0xA5] > 10) {
            *(unsigned int *)(p + 0xD0) |= 1;
        }
        if (p[0xA5] == 1) {
            *(unsigned int *)(p + 0xD0) &= ~0x2000;
            *(unsigned int *)(p + 0x10C) = 0x01040100;
            *(float *)(p + 0xC4) = lbl_80200B04[0];
        }
    }
    if (*(unsigned short *)(work + 0x1A)) {
        --*(unsigned short *)(work + 0x1A);
    } else {
        if (fn_800C4C4C(effect) == 1) {
            *(unsigned int *)(p + 0xD0) |= 1;
        }
    }
}

extern void (*lbl_802210C8[])(void *effect);

void fn_800C8E90(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;
    if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) == 0) {
        *(unsigned int *)(p + 0xD0) &= ~0x1000;
    } else {
        *(unsigned int *)(p + 0xD0) |= 0x1000;
    }
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_802210C8[p[0xA4]](effect);
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800C8F2C(void *effect)
{
    typedef struct Texture8F2C {
        unsigned short width, height;
        short x, y;
        unsigned short count;
        unsigned char unused, flags;
    } Texture8F2C;
    typedef struct Tables8F2C {
        unsigned char pad[0x4C308];
        Texture8F2C *values[0x500];
        unsigned short slots[0x500];
    } Tables8F2C;
    extern unsigned char *lbl_803381B0;
    unsigned char *p = effect;
    Tables8F2C *tables = (Tables8F2C *)lbl_803381B0;
    Texture8F2C *texture = tables->values[tables->slots[*(unsigned short *)(p+0x222)]];
    unsigned char x, y;
    *(void **)(p+0xDC) = texture;
    *(float *)(p+0xEC) = (unsigned int)texture->width;
    *(float *)(p+0xF0) = (unsigned int)texture->height;
    *(float *)(p+0xF8) = texture->x;
    *(float *)(p+0xFC) = texture->y;
    *(unsigned int *)(p+0xD8) = texture->count;
    p[0xD6] = 1024 / texture->width;
    *(unsigned int *)(p+0xD0) |= texture->flags << 8;
    if (!texture->x && !texture->y) {
        *(float *)(p+0xF8) = *(float *)(p+0xEC) * 0.5f;
        *(float *)(p+0xFC) = *(float *)(p+0xF0) * 0.5f;
    }
    x = p[0xD7] % p[0xD6];
    y = p[0xD7] / p[0xD6];
    *(float *)(p+0xE0) = x * *(float *)(p+0xEC);
    *(float *)(p+0xE4) = y * *(float *)(p+0xF0);
    p[0xA4] = 1;
}

void fn_800C90CC(void *effect)
{
    extern unsigned char lbl_802C6280[];
    int x;
    unsigned char y;
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *work = p+0x114;
    *(float *)(p+0x40) = *(float *)(work+4) + (float)*(signed char *)(base+0x2900);
    if (work[0x10]) *(float *)(p+0x44) = *(float *)(work+8) - (float)*(short *)(base+0x28AC);
    else *(float *)(p+0x44) = *(float *)(work+8) + (float)*(short *)(base+0x28AC);
    *(float *)(p+0x44) += (float)*(signed char *)(base+0x2901);
    ++*(unsigned short *)(work+0x12);
    if (*(signed char *)(p+0xC9) == 16) {
        if (*(unsigned short *)(work+0x12) >= 6000) {
            *(unsigned short *)(work+0x12) = 0;
            --p[0xD7];
            if (p[0xD7] > 9) p[0xD7] = 9;
            x = p[0xD7] % p[0xD6];
            y = p[0xD7] / p[0xD6];
            *(float *)(p+0xE0) = (unsigned char)x * *(float *)(p+0xEC);
            *(float *)(p+0xE4) = y * *(float *)(p+0xF0);
        }
    }
    else if (*(signed char *)(p+0xC9) == 17) {
        if (*(unsigned short *)(work+0x12) >= 600) {
            *(unsigned short *)(work+0x12) = 0;
            --p[0xD7];
            if (p[0xD7] > 9) p[0xD7] = 9;
            x = p[0xD7] % p[0xD6];
            y = p[0xD7] / p[0xD6];
            *(float *)(p+0xE0) = (unsigned char)x * *(float *)(p+0xEC);
            *(float *)(p+0xE4) = y * *(float *)(p+0xF0);
        }
    }
    else if (*(signed char *)(p+0xC9) == 18) {
        if (*(unsigned short *)(work+0x12) >= 60) {
            *(unsigned short *)(work+0x12) = 0;
            --p[0xD7];
            if (p[0xD7] > 9) p[0xD7] = 9;
            x = p[0xD7] % p[0xD6];
            y = p[0xD7] / p[0xD6];
            *(float *)(p+0xE0) = (unsigned char)x * *(float *)(p+0xEC);
            *(float *)(p+0xE4) = y * *(float *)(p+0xF0);
        }
    }
}

void fn_800C9294(void *effect)
{
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;

    fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
    if (base[0x10E4] != 0) {
        *(float *)(p + 0xB4) += 16.0f;
        if (*(float *)(p + 0xB4) >= 255.0f) {
            *(float *)(p + 0xB4) = 255.0f;
            p[0xA4] = 1;
        }
    }
}

extern void (*lbl_802210D4[])(void *effect);

void fn_800C9314(void *effect)
{
    lbl_802210D4[((unsigned char *)effect)[0xA4]](effect);
}

void fn_800C934C(void *effect)
{
    typedef struct Effect934C {
        unsigned char pad0[0x74];
        float angle;
        unsigned char pad78[0xA4 - 0x78];
        unsigned char state;
        unsigned char padA5[0xB4 - 0xA5];
        float alpha;
        unsigned char padB8[0xD0 - 0xB8];
        unsigned int flags;
        unsigned char padD4[0x10C - 0xD4];
        unsigned int value;
    } Effect934C;
    Effect934C *p = effect;
    fn_800C49D4(effect);
    p->flags |= 0x80;
    p->angle = 1.5707963705062866f;
    p->alpha = 128.0f;
    p->value = 0x01040500;
    if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000) == 0x02000000) {
        p->flags |= 0x1000;
    }
    p->state = 1;
}

void fn_800C93D0(void *effect)
{
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    unsigned char *target;
    float alpha;
    if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000) == 0x02000000) {
        *(unsigned int *)(p + 0xD0) |= 0x1000;
    }
    target = *(unsigned char **)(p + 0x258);
    *(float *)(work + 8) = *(float *)(target + 0x2DC);
    *(float *)(p + 0x40) = *(float *)(*(unsigned char **)(target + 0x84) + 0xA0);
    *(float *)(p + 0x44) = *(float *)(work + 8) + 5.0f;
    *(float *)(p + 0x48) = *(float *)(*(unsigned char **)(target + 0x84) + 0xA8);
    alpha = (400.0f - (*(float *)(target + 0x64) - *(float *)(work + 8))) / 400.0f;
    if (alpha < 0.0f) alpha = 0.0f;
    if (alpha > 1.0f) alpha = 1.0f;
    *(float *)(p + 0xB4) = alpha * 64.0f + 64.0f;
}

extern void (*lbl_802210DC[])(void *effect);

void fn_800C9488(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_802210DC[p[0xA4]](effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800C9534(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

void fn_800C9568(void *effect)
{
    extern void fn_801C8C60(float *, float *, float *);
    extern int fn_800C3358(void *effect, unsigned short code);
    unsigned char *p = effect;

    fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
    if (fn_800C3358(effect, 0x59)) {
        *(float *)(p + 0x98) += *(float *)(p + 0x9C);
    }
    p[0xA4]++;
}

void fn_800C95D0(void *effect)
{
    extern void fn_8010EC3C(unsigned char *, unsigned int);
    extern void *fn_800C5228(int, int, float *, int);
    typedef struct Display95 {
        unsigned char pad[0x1048];
        unsigned char *value;
    } Display95;
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    unsigned char *base = lbl_802C6280;
    unsigned char *child;
    unsigned int *bits;
    int group, i;
    float position[3];
    *(float *)(p + 0xB4) = 100.0f;
    *(float *)(p + 0x40) += *(float *)(work + 4);
    *(float *)(p + 0x44) += *(float *)(work + 8);
    *(float *)(p + 0x98) += *(float *)(p + 0x9C);
    if (*(float *)(p + 0x98) < 0.009f) {
        *(unsigned short *)(p + 0x226) = 21 - work[3];
        *(float *)(p + 0x98) = 0.7f;
        *(float *)(p + 0xB4) = 255.0f;
        *(unsigned int *)(p + 0x10C) = 0x100;
        *(float *)(p + 0x9C) = 0.0f;
        *(float *)(p + 0xA0) = 0.0f;
        *(float *)(p + 0x40) = *(float *)(work + 0x10);
        *(float *)(p + 0x44) = *(float *)(work + 0x14) + 5.0f;
        *(float *)(p + 0x48) = *(float *)(work + 0x18);
        group = work[2];
        fn_8010EC3C(p, 0);
        work[0x14] = 0;
        *(float *)(p + 0x40) = *(float *)(work + 4) + (signed char)base[0x2900];
        /* Both modes retain the saved height; preserve the original test. */
        if (work[0x10]) {
            *(float *)(p + 0x44) = *(float *)(work + 8);
        } else {
            *(float *)(p + 0x44) = *(float *)(work + 8);
        }
        *(float *)(p + 0x44) += (signed char)base[0x2901];
        p[0xC9] = 7;
        p[0xA4] = 1;
        if (++*(unsigned short *)(base + 0x28F2) > 9) {
            *(unsigned short *)(base + 0x28F2) = 0;
            bits = (unsigned int *)(lbl_803381B0 + 0x4C2E0);
            if (++*(unsigned short *)(base + 0x28F0) > 99)
                *(unsigned short *)(base + 0x28F0) = 99;
            child = *(unsigned char **)(base + 0x1050);
            if (!child) {
                position[0] = 268.0f;
                position[1] = 128.0f;
                position[2] = 0.0f;
                child = fn_800C5228(0xF2, 7, position, 9);
                if (child) fn_8010EC3C(child, 0);
                *(unsigned char **)(base + 0x1050) = child;
            }
            child = *(unsigned char **)(base + 0x1054);
            if (child) {
                *(unsigned short *)(child + 0x222) = *(unsigned short *)(base + 0x28F0) % 10u + 0xF2;
                *(unsigned short *)(child + 0x224) = *(unsigned short *)(base + 0x28F0) % 10u + 0xF2;
            } else {
                position[0] = 250.0f;
                position[1] = 128.0f;
                position[2] = 0.0f;
                child = fn_800C5228((unsigned short)(*(unsigned short *)(base + 0x28F0) % 10u) + 0xF2, 7, position, 9);
                if (child) fn_8010EC3C(child, 0);
                *(unsigned char **)(base + 0x1054) = child;
            }
            if (*(unsigned short *)(base + 0x28F0) > 9) {
                child = *(unsigned char **)(base + 0x1058);
                if (child) {
                    *(unsigned short *)(child + 0x222) = *(unsigned short *)(base + 0x28F0) / 10u + 0xF2;
                    *(unsigned short *)(child + 0x224) = *(unsigned short *)(base + 0x28F0) / 10u + 0xF2;
                } else {
                    position[0] = 232.0f;
                    position[1] = 128.0f;
                    position[2] = 0.0f;
                    child = fn_800C5228((unsigned short)(*(unsigned short *)(base + 0x28F0) / 10u) + 0xF2, 7, position, 9);
                    if (child) fn_8010EC3C(child, 0);
                    *(unsigned char **)(base + 0x1058) = child;
                }
            }
            child = *(unsigned char **)(base + 0x1048);
            if (!child) {
                position[0] = 250.0f;
                position[1] = 110.0f;
                position[2] = 0.0f;
                child = fn_800C5228(0xC2, 7, position, 10);
                if (child) {
                    *(float *)(child + 0x98) = 1.4f;
                    fn_8010EC3C(child, 0);
                }
            }
            ((Display95 *)base)->value = child;
            for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
                if ((bits[i >> 5] >> (i & 31)) & 1) {
                    child = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
                    if (fn_800C3358(child, 0x89) && group == child[0x116]) {
                        child[0xC9] = 1;
                        child[0xA4] = 1;
                        --*(unsigned short *)(child + 0x226);
                    }
                }
            }
        }
    }
    *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
}

void fn_800C9A68(void *effect)
{
    extern int fn_800C3358(void *effect, unsigned short code);
    extern void fn_800C42C4(void *effect);
    extern void (*lbl_80221104[])(void *effect);
    unsigned char *p = effect;
    unsigned char *target = *(unsigned char **)(p + 0x258);
    int remove = 0;
    if (!target || !(*(unsigned int *)(target + 0x8C) & 1)) {
        *(unsigned int *)(p + 0xD0) |= 1;
    } else if (target[0x97] == 3 && fn_800C3358(p, 6) &&
               *(unsigned short *)(target + 0x1260) != *(unsigned short *)(p + 0x220)) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_80221104[p[0xA4]](effect);
        fn_800C42C4(effect);
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800C9B38(void *effect)
{
    extern void *fn_8019D610(void *, int);
    extern const float lbl_80200B90[];
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(p + 0x258);
    unsigned char *work = p + 0x114;
    unsigned char *joint;
    fn_800C49D4(effect);
    if ((*(unsigned int *)(actor + 0x8C) & 1) == 0) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
    if (actor) {
        joint = fn_8019D610(*(void **)(actor + 0x84), *(int *)(work + 0xC));
        *(float *)(p + 0x40) = *(float *)(joint + 0xA0) + *(float *)(work + 0);
        *(float *)(p + 0x44) = *(float *)(joint + 0xA4) + *(float *)(work + 4);
        *(float *)(p + 0x48) = *(float *)(joint + 0xA8) + *(float *)(work + 8);
        if (actor[0x97] == 3 && fn_800C3358(effect, 6) &&
            *(float *)(actor + 0x7DC) <= lbl_80200B90[0]) {
            *(unsigned int *)(p + 0xD0) |= 1;
        }
    } else {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
    if (fn_800C3358(effect, 6)) {
        if (base[0x10E4]) {
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                *(unsigned int *)(p + 0xD0) |= 0x1000;
            } else {
                *(unsigned int *)(p + 0xD0) &= ~0x1000;
            }
        } else {
            *(unsigned int *)(p + 0xD0) |= 0x1000;
        }
    } else {
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
            *(unsigned int *)(p + 0xD0) |= 0x1000;
        } else {
            *(unsigned int *)(p + 0xD0) &= ~0x1000;
        }
    }
    *(unsigned int *)(p + 0xD0) |= 0x2000;
    if (*(float *)(p + 0x98) > *(float *)(work + 0x14)) {
        *(float *)(p + 0x98) = *(float *)(work + 0x14);
    }
    p[0xA4] = 1;
}

void fn_800C9CAC(void *effect)
{
    extern void *fn_8019D610(void *, int);
    extern const float lbl_80200B94[], lbl_80200B98[];
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(p + 0x258);
    unsigned char *work = p + 0x114;
    unsigned char *joint;
    float step;
    if (!actor) {
        ++p[0xA4];
    } else {
        if (actor[0x97] == 3 && fn_800C3358(p, 6) &&
            *(float *)(actor + 0x7DC) <= lbl_80200B94[0]) {
            *(unsigned int *)(p + 0xD0) |= 1;
        }
        if (*(unsigned int *)(actor + 0x8C) & 1) {
            joint = fn_8019D610(*(void **)(actor + 0x84), *(int *)(work + 0xC));
            *(float *)(p + 0x40) = *(float *)(joint + 0xA0) + *(float *)(work + 0);
            *(float *)(p + 0x44) = *(float *)(joint + 0xA4) + *(float *)(work + 4);
            *(float *)(p + 0x48) = *(float *)(joint + 0xA8) + *(float *)(work + 8);
            if (fn_800C3358(p, 6)) {
                if (base[0x10E4]) {
                    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                        *(unsigned int *)(p + 0xD0) |= 0x1000;
                    } else {
                        *(unsigned int *)(p + 0xD0) &= ~0x1000;
                    }
                } else {
                    *(unsigned int *)(p + 0xD0) |= 0x1000;
                }
            } else {
                if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                    *(unsigned int *)(p + 0xD0) |= 0x1000;
                } else {
                    *(unsigned int *)(p + 0xD0) &= ~0x1000;
                }
            }
            if (*(unsigned short *)(p + 0x222) != 6 &&
                (*(unsigned int *)(work + 0x10) & 0xFFFF0000) !=
                (*(unsigned int *)(actor + 0x90) & 0xFFFF0000)) {
                ++p[0xA4];
            }
            step = *(float *)(lbl_803381B0 + 0x52478);
            if (step != lbl_80200B98[0] && !(*(unsigned int *)(p + 0xD0) & 8)) {
                *(float *)(p + 0x98) += *(float *)(p + 0x9C) * step;
            } else {
                *(float *)(p + 0x98) += *(float *)(p + 0x9C);
            }
            if (*(float *)(p + 0x98) > *(float *)(work + 0x14)) {
                *(float *)(p + 0x98) = *(float *)(work + 0x14);
            }
            if (fn_800C4C4C(p) == 1) {
                ++p[0xA4];
            }
        } else {
            ++p[0xA4];
        }
    }
}

extern unsigned char *lbl_803381B0;

void fn_800C9E94(void *effect)
{
    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0) {
        *(unsigned int *)((unsigned char *)effect + 0xD0) |= 1;
    }
}

void fn_800C9EB8(void *effect)
{
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern double func_801B45C0(double, double);
    extern int fn_800C4C4C(void *);
    extern const float lbl_80200B9C[];
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    float movement[3];
    int result;
    double decay;
    unsigned char *context;
    if (*(float *)(lbl_803381B0 + 0x52478) != lbl_80200B9C[0] &&
        !(*(unsigned int *)(p + 0xD0) & 8)) {
        fn_801C8CA8((float *)(p + 0x58), movement, *(float *)(lbl_803381B0 + 0x52478));
        fn_801C8C60((float *)(p + 0x40), movement, (float *)(p + 0x40));
        fn_801C8CA8((float *)(p + 0x64), movement, *(float *)(lbl_803381B0 + 0x52478));
        fn_801C8C60((float *)(p + 0x58), movement, (float *)(p + 0x58));
        context = lbl_803381B0;
        *(float *)(p + 0x5C) += *(float *)(p + 0x70) * *(float *)(context + 0x52478);
        fn_801C8CA8((float *)(p + 0x80), movement, *(float *)(context + 0x52478));
        fn_801C8C60((float *)(p + 0x74), movement, (float *)(p + 0x74));
        context = lbl_803381B0;
        *(float *)(p + 0x98) += *(float *)(p + 0x9C) * *(float *)(context + 0x52478);
        decay = func_801B45C0(*(float *)(p + 0xA0), *(float *)(context + 0x52478));
        context = lbl_803381B0;
        *(float *)(p + 0x9C) *= decay;
        decay = func_801B45C0(*(float *)(p + 0xB8), *(float *)(context + 0x52478));
        context = lbl_803381B0;
        *(float *)(p + 0xA8) *= decay;
        decay = func_801B45C0(*(float *)(p + 0xBC), *(float *)(context + 0x52478));
        context = lbl_803381B0;
        *(float *)(p + 0xAC) *= decay;
        decay = func_801B45C0(*(float *)(p + 0xC0), *(float *)(context + 0x52478));
        context = lbl_803381B0;
        *(float *)(p + 0xB0) *= decay;
        decay = func_801B45C0(*(float *)(p + 0xC4), *(float *)(context + 0x52478));
        *(float *)(p + 0xB4) *= decay;
    } else {
        fn_801C8C60((float *)(p + 0x40), (float *)(p + 0x58), (float *)(p + 0x40));
        fn_801C8C60((float *)(p + 0x58), (float *)(p + 0x64), (float *)(p + 0x58));
        *(float *)(p + 0x5C) += *(float *)(p + 0x70);
        fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
        *(float *)(p + 0x98) += *(float *)(p + 0x9C);
        *(float *)(p + 0x9C) *= *(float *)(p + 0xA0);
        *(float *)(p + 0xA8) *= *(float *)(p + 0xB8);
        *(float *)(p + 0xAC) *= *(float *)(p + 0xBC);
        *(float *)(p + 0xB0) *= *(float *)(p + 0xC0);
        *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    }
    result = fn_800C4C4C(effect);
    if (result == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
    if (result == 2) {
        if (*(unsigned int *)(p + 0xD0) & 0x8000) {
            *(unsigned int *)(p + 0xD0) |= 1;
        }
        if (*(float *)(p + 0x254) != 0.0f) {
            *(float *)(p + 0x250) += *(float *)(lbl_803381B0 + 0x52478);
            if (*(float *)(p + 0x250) >= *(float *)(p + 0x254)) {
                p[0xD7] = p[0x24D];
                *(float *)(p + 0x250) = 0.0f;
                *(float *)(p + 0x104) = 0.0f;
            }
        }
    }
    if (*(float *)(p + 0xB4) < lbl_80200B9C[0] ||
        (*(float *)(p + 0xA8) < lbl_80200B9C[0] &&
         *(float *)(p + 0xAC) < lbl_80200B9C[0] &&
         *(float *)(p + 0xB0) < lbl_80200B9C[0])) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
    if (fn_800C3358(effect, 6)) {
        if (base[0x10E4] != 0) {
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                *(unsigned int *)(p + 0xD0) |= 0x1000;
            } else {
                *(unsigned int *)(p + 0xD0) &= ~0x1000;
            }
        } else {
            *(unsigned int *)(p + 0xD0) |= 0x1000;
        }
    } else {
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
            *(unsigned int *)(p + 0xD0) |= 0x1000;
        } else {
            *(unsigned int *)(p + 0xD0) &= ~0x1000;
        }
    }
}

extern void (*lbl_80221114[])(void *effect);

void fn_800CA244(void *effect)
{
    lbl_80221114[((unsigned char *)effect)[0xA4]](effect);
    if (*(float *)((unsigned char *)effect + 0xB4) < 80.0f) {
        fn_8019CAC0(effect);
    }
}

void fn_800CA2A4(void *effect)
{
    typedef struct EffectA2A4 {
        unsigned char pad0[0x5C];
        float velocityY;
        unsigned char pad60[0x70 - 0x60];
        float accelerationY;
        float angleX;
        float angleY;
        unsigned char pad7C[0xA4 - 0x7C];
        unsigned char state;
        unsigned char padA5[0xD0 - 0xA5];
        unsigned int flags;
        unsigned char padD4[0x114 - 0xD4];
        float work[2];
    } EffectA2A4;
    EffectA2A4 *p = effect;
    float *work = p->work;
    fn_800C49D4(effect);
    p->flags |= 0x2000;
    p->flags |= 0x20000;
    fn_800DD838(effect);
    p->angleY = -1.5707963705062866f;
    p->velocityY = 20.0f;
    p->accelerationY = -2.0f;
    work[1] = 480.0f;
    if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000) == 0x02000000) {
        p->state = 4;
    } else {
        p->state++;
    }
}

void fn_800CA34C(void *effect)
{
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *p = effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float displacement[3];
    if (step != 1.0f) {
        fn_801C8CA8((float *)(p + 0x58), displacement, step);
        fn_801C8C60((float *)(p + 0x40), displacement, (float *)(p + 0x40));
    } else {
        fn_801C8C60((float *)(p + 0x40), (float *)(p + 0x58), (float *)(p + 0x40));
    }
    *(float *)(p + 0x5C) += *(float *)(p + 0x70) * step;
    if (*(float *)(p + 0x5C) <= 0.0f) {
        p[0xA4] = 2;
    }
    if (*(float *)(p + 0x44) < *(float *)(p + 0x364)) {
        *(float *)(p + 0x50) = *(float *)(p + 0x364);
        p[0xA4] = 2;
        *(float *)(p + 0x44) = *(float *)(p + 0x364);
        *(float *)(p + 0x5C) = 0.0f;
    }
    if (*(float *)(p + 0x40) < 0.0f) {
        *(float *)(p + 0x40) += step * 8.0f;
        if (*(float *)(p + 0x40) > 0.0f) {
            *(float *)(p + 0x40) = 0.0f;
        }
    }
    if (*(float *)(p + 0x40) > 0.0f) {
        *(float *)(p + 0x40) -= step * 8.0f;
        if (*(float *)(p + 0x40) < 0.0f) {
            *(float *)(p + 0x40) = 0.0f;
        }
    }
}

void fn_800CA478(void *effect)
{
    extern void *lbl_802C6304[];
    extern void *fn_8019D610(void *, int);
    extern float fn_800E90A4(float *, float *);
    extern void fn_800CA86C(void *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *p = effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float *work = (float *)(p + 0x114);
    unsigned char *joint = fn_8019D610(lbl_802C6304[0], 1);
    float displacement[3];
    if (step != 1.0f) {
        fn_801C8CA8((float *)(p + 0x58), displacement, step);
        fn_801C8C60((float *)(p + 0x40), displacement, (float *)(p + 0x40));
    } else {
        fn_801C8C60((float *)(p + 0x40), (float *)(p + 0x58), (float *)(p + 0x40));
    }
    *(float *)(p + 0x5C) += *(float *)(p + 0x70) * step;
    if (*(float *)(p + 0x44) < *(float *)(p + 0x364)) {
        *(float *)(p + 0x50) = *(float *)(p + 0x364);
        *(float *)(p + 0x44) = *(float *)(p + 0x364);
        *(float *)(p + 0x5C) = 0.0f;
    }
    if (*(float *)(p + 0x40) < 0.0f) {
        *(float *)(p + 0x40) += step * 8.0f;
        if (*(float *)(p + 0x40) > 0.0f) {
            *(float *)(p + 0x40) = 0.0f;
        }
    }
    if (*(float *)(p + 0x40) > 0.0f) {
        *(float *)(p + 0x40) -= step * 8.0f;
        if (*(float *)(p + 0x40) < 0.0f) {
            *(float *)(p + 0x40) = 0.0f;
        }
    }
    if (fn_800E90A4((float *)(p + 0x27C), (float *)(joint + 0xA0)) <= 6400.0f) {
        fn_800CA86C(effect);
        *(unsigned int *)(p + 0xD0) &= ~0x20000;
        *(unsigned int *)(p + 0xD0) &= ~0x2000;
        *(unsigned int *)(p + 0x10C) = 0x01040100;
        *(float *)(p + 0xB4) = 255.0f;
        *(float *)(p + 0xC4) = 0.96f;
        p[0xA4] = 3;
    } else {
        work[1] -= step;
        if (work[1] <= 0.0f) {
            *(unsigned int *)(p + 0xD0) |= 1;
        }
        if (work[1] < 120.0f) {
            *(unsigned int *)(p + 0xD0) &= ~0x2000;
            *(unsigned int *)(p + 0x10C) = 0x01040100;
            *(float *)(p + 0xB4) = work[1];
        }
    }
}

extern double func_801B45C0(double, double);

void fn_800CA670(void *effect)
{
    unsigned char *p = effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    *(float *)(p + 0x44) += step * 3.0f;
    if (step != 1.0f) {
        *(float *)(p + 0xB4) *= func_801B45C0(*(float *)(p + 0xC4), step);
    } else {
        *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    }
}

void fn_800CA6F0(void *effect)
{
    extern void *lbl_802C6304[];
    extern void *fn_8019D610(void *, int);
    extern float fn_800E90A4(float *, float *);
    extern void fn_800CA86C(void *);
    unsigned char *p = effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float *work = (float *)(p + 0x114);
    unsigned char *joint = fn_8019D610(lbl_802C6304[0], 1);
    if (*(float *)(p + 0x40) < 0.0f) {
        *(float *)(p + 0x40) += step * 8.0f;
        if (*(float *)(p + 0x40) > 0.0f) {
            *(float *)(p + 0x40) = 0.0f;
        }
    }
    if (*(float *)(p + 0x40) > 0.0f) {
        *(float *)(p + 0x40) -= step * 8.0f;
        if (*(float *)(p + 0x40) < 0.0f) {
            *(float *)(p + 0x40) = 0.0f;
        }
    }
    if (fn_800E90A4((float *)(p + 0x27C), (float *)(joint + 0xA0)) <= 6400.0f) {
        fn_800CA86C(effect);
        *(unsigned int *)(p + 0xD0) &= ~0x20000;
        *(unsigned int *)(p + 0xD0) &= ~0x2000;
        *(unsigned int *)(p + 0x10C) = 0x01040100;
        *(float *)(p + 0xB4) = 255.0f;
        *(float *)(p + 0xC4) = 0.96f;
        p[0xA4] = 3;
    } else {
        work[1] -= step;
        if (work[1] <= 0.0f) {
            *(unsigned int *)(p + 0xD0) |= 1;
        }
        if (work[1] < 120.0f) {
            *(unsigned int *)(p + 0xD0) &= ~0x2000;
            *(unsigned int *)(p + 0x10C) = 0x01040100;
            *(float *)(p + 0xB4) = work[1];
        }
    }
}

extern int fn_80129D10(int, int);

extern void fn_800D73B8(int);

extern void fn_800D75D4(int);

extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);

extern void fn_800A0430(void);

extern void *fn_800C5228(int, int, float *, int);

extern void fn_8010EC3C(unsigned char *, unsigned int);

extern int fn_800F93F8(int);

extern const float lbl_80200C00[];

extern const float lbl_80200C04[];

extern const float lbl_80200C08[];

extern const float lbl_80200C0C[];

extern const float lbl_80200C10[];

extern const float lbl_80200C14[];

extern const float lbl_80200C18[];

extern const float lbl_80200C1C[];

extern const float lbl_80200C20[];

extern const float lbl_80200C24[];

extern const float lbl_80200C28[];

extern const float lbl_80200C2C[];

extern const float lbl_80200C30[];

void fn_800CA86C(void *effect)
{
    unsigned char *base = lbl_802C6280;
    unsigned char *child;
    unsigned char *context;
    int amount = 0;
    int count;
    float position[3];
    position[2] = lbl_80200C00[0];
    switch (*(unsigned int *)((unsigned char *)effect + 0x114)) {
    case 0:
        fn_80129D10(0, 0x5D);
        if (base[0x95] != 2) fn_80129D10(0, 8);
        else fn_80129D10(1, 0x1A);
        fn_800D73B8(3);
        amount = 1;
        if (*(short *)(lbl_803381B0 + 0xE6) <= *(short *)(lbl_803381B0 + 0xE4))
            *(unsigned int *)(base + 0x28E8) += 10;
        break;
    case 1:
        fn_80129D10(0, 0x5D);
        if (base[0x95] != 2) fn_80129D10(0, 9);
        else fn_80129D10(1, 0x1A);
        fn_800D73B8(4);
        amount = 3;
        fn_800D75D4(6);
        if (*(short *)(lbl_803381B0 + 0xE6) <= *(short *)(lbl_803381B0 + 0xE4))
            *(unsigned int *)(base + 0x28E8) += 30;
        break;
    case 2:
        fn_80129D10(0, 0x5D);
        if (base[0x95] != 2) fn_80129D10(0, 10);
        else fn_80129D10(1, 0x1A);
        fn_800D73B8(5);
        amount = 5;
        fn_800D75D4(7);
        if (*(short *)(lbl_803381B0 + 0xE6) <= *(short *)(lbl_803381B0 + 0xE4))
            *(unsigned int *)(base + 0x28E8) += 50;
        break;
    case 3:
        fn_80129D10(0, 0x39);
        context = lbl_803381B0;
        if (*(short *)(context + 0xE0) + *(short *)(base + 0x112A) >= 1500) {
            *(unsigned int *)(base + 0x28E8) += 10;
        } else {
            *(short *)(context + 0xE0) += 50;
            if (*(short *)(context + 0xE0) > *(short *)(context + 0xE2)) {
                *(short *)(base + 0x112A) += *(short *)(context + 0xE0) - *(short *)(context + 0xE2);
                *(short *)(context + 0xE0) = *(short *)(context + 0xE2);
            }
            if (*(short *)(lbl_803381B0 + 0xE0) + *(short *)(base + 0x112A) >= 1500)
                *(short *)(base + 0x112A) = 1500 - *(short *)(lbl_803381B0 + 0xE0);
            if (*(short *)(base + 0x112A) < 0) *(short *)(base + 0x112A) = 0;
        }
        break;
    case 4:
        fn_80129D10(0, 0x20);
        fn_80129D10(0, 0x5D);
        context = lbl_803381B0;
        if (*(short *)(context + 0xE0) + *(short *)(base + 0x112A) >= 1500) {
            *(unsigned int *)(base + 0x28E8) += 20;
        } else {
            *(short *)(context + 0xE0) += 400;
            if (*(short *)(context + 0xE0) > *(short *)(context + 0xE2)) {
                *(short *)(base + 0x112A) += *(short *)(context + 0xE0) - *(short *)(context + 0xE2);
                *(short *)(context + 0xE0) = *(short *)(context + 0xE2);
            }
            if (*(short *)(lbl_803381B0 + 0xE0) + *(short *)(base + 0x112A) >= 1500)
                *(short *)(base + 0x112A) = 1500 - *(short *)(lbl_803381B0 + 0xE0);
            if (*(short *)(base + 0x112A) < 0) *(short *)(base + 0x112A) = 0;
        }
        break;
    case 5: {
        unsigned char *full_context;
        fn_80129D10(0, 0x7F);
        fn_80129D10(0, 0x5D);
        full_context = lbl_803381B0;
        *(short *)(full_context + 0xE0) = *(short *)(full_context + 0xE2);
        if (*(short *)(full_context + 0xE0) + *(short *)(base + 0x112A) >= 1500)
            *(short *)(base + 0x112A) = 1500 - *(short *)(full_context + 0xE0);
        if (*(short *)(base + 0x112A) < 0) *(short *)(base + 0x112A) = 0;
        *(unsigned int *)(lbl_803381B0 + 0xF4) |= 0x80000000;
        *(float *)(base + 0x1124) = lbl_80200C04[0];
        *(short *)(base + 0x1128) = 18000;
        break;
    }
    case 6:
        fn_80129D10(0, 0x65);
        fn_800E28FC(0x14000000, -1, 0, 10, 0);
        fn_800A0430();
        break;
    case 7: {
        unsigned char *life_context;
        fn_80129D10(0, 0x22);
        fn_80129D10(0, 0x63);
        life_context = lbl_803381B0;
        ++*(short *)(life_context + 0xF2);
        if (*(short *)(life_context + 0xF2) > 99)
            count = 99;
        else
            count = *(short *)(life_context + 0xF2);
        child = *(unsigned char **)(base + 0x1064);
        if (*(unsigned short *)(child + 0x222) != count / 10 + 0x7F) {
            if (child) {
                child[0xC9] = 1;
                child[0xA4] = 1;
            }
            position[0] = lbl_80200C08[0];
            position[1] = lbl_80200C0C[0];
            position[2] = lbl_80200C00[0];
            child = fn_800C5228(count / 10 + 0x7F, 8, position, 15);
            if (child) {
                fn_8010EC3C(child, 1);
                *(float *)(child + 0x98) = lbl_80200C10[0];
            }
            *(unsigned char **)(base + 0x1064) = child;
        }
        child = *(unsigned char **)(base + 0x1068);
        if (*(unsigned short *)(child + 0x222) != count % 10 + 0x7F) {
            if (child) {
                child[0xC9] = 1;
                child[0xA4] = 1;
            }
            position[0] = lbl_80200C14[0];
            position[1] = lbl_80200C0C[0];
            position[2] = lbl_80200C00[0];
            child = fn_800C5228(count % 10 + 0x7F, 8, position, 15);
            if (child) {
                fn_8010EC3C(child, 1);
                *(float *)(child + 0x98) = lbl_80200C10[0];
            }
            *(unsigned char **)(base + 0x1068) = child;
        }
        break;
    }
    case 0x55:
        fn_80129D10(0, 0x3C);
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xF4) |= 0x8;
        *(short *)(context + 0xFC) += 20;
        if (*(short *)(context + 0xFC) > 99) *(short *)(context + 0xFC) = 99;
        count = *(short *)(lbl_803381B0 + 0xFC);
        child = *(unsigned char **)(base + 0x1074);
        if (!child) {
            position[0] = lbl_80200C18[0];
            position[1] = lbl_80200C0C[0];
            position[2] = lbl_80200C00[0];
            child = fn_800C5228(0x4F, 8, position, 15);
            if (child) {
                *(float *)(child + 0x98) = lbl_80200C1C[0];
                fn_8010EC3C(child, 1);
            }
            *(unsigned char **)(base + 0x1074) = child;
        }
        child = *(unsigned char **)(base + 0x1078);
        if (child) {
            if (*(unsigned short *)(child + 0x222) != count / 10 + 0x7F) {
                --*(unsigned short *)(child + 0x226);
                child[0xC9] = 1;
                child[0xA4] = 1;
                position[0] = lbl_80200C20[0];
                position[1] = lbl_80200C0C[0];
                position[2] = lbl_80200C00[0];
                child = fn_800C5228(count / 10 + 0x7F, 8, position, 14);
                if (child) {
                    fn_8010EC3C(child, 1);
                    *(float *)(child + 0x98) = lbl_80200C10[0];
                }
                *(unsigned char **)(base + 0x1078) = child;
            }
        } else {
            position[0] = lbl_80200C20[0];
            position[1] = lbl_80200C0C[0];
            position[2] = lbl_80200C00[0];
            child = fn_800C5228(count / 10 + 0x7F, 8, position, 14);
            if (child) {
                fn_8010EC3C(child, 1);
                *(float *)(child + 0x98) = lbl_80200C10[0];
            }
            *(unsigned char **)(base + 0x1078) = child;
        }
        child = *(unsigned char **)(base + 0x107C);
        if (child) {
            if (*(unsigned short *)(child + 0x222) != count % 10 + 0x7F) {
                --*(unsigned short *)(child + 0x226);
                child[0xC9] = 1;
                child[0xA4] = 1;
                position[0] = lbl_80200C24[0];
                position[1] = lbl_80200C0C[0];
                position[2] = lbl_80200C00[0];
                child = fn_800C5228(count % 10 + 0x7F, 8, position, 14);
                if (child) {
                    fn_8010EC3C(child, 1);
                    *(float *)(child + 0x98) = lbl_80200C10[0];
                }
                *(unsigned char **)(base + 0x107C) = child;
            }
        } else {
            position[0] = lbl_80200C24[0];
            position[1] = lbl_80200C0C[0];
            position[2] = lbl_80200C00[0];
            child = fn_800C5228(count % 10 + 0x7F, 8, position, 14);
            if (child) {
                fn_8010EC3C(child, 1);
                *(float *)(child + 0x98) = lbl_80200C10[0];
            }
            *(unsigned char **)(base + 0x107C) = child;
        }
        break;
    case 0x56:
        fn_80129D10(0, 0x1F);
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xF4) |= 0x2000;
        *(short *)(context + 0xFE) += 20;
        if (*(short *)(context + 0xFE) > 99) *(short *)(context + 0xFE) = 99;
        count = *(short *)(lbl_803381B0 + 0xFE);
        child = *(unsigned char **)(base + 0x1080);
        if (!child) {
            position[0] = lbl_80200C28[0];
            position[1] = lbl_80200C0C[0];
            position[2] = lbl_80200C00[0];
            child = fn_800C5228(0x4A, 8, position, 15);
            if (child) {
                *(float *)(child + 0x98) = lbl_80200C1C[0];
                fn_8010EC3C(child, 1);
            }
            *(unsigned char **)(base + 0x1080) = child;
        }
        child = *(unsigned char **)(base + 0x1084);
        if (child) {
            if (*(unsigned short *)(child + 0x222) != count / 10 + 0x7F) {
                --*(unsigned short *)(child + 0x226);
                child[0xC9] = 1;
                child[0xA4] = 1;
                position[0] = lbl_80200C2C[0];
                position[1] = lbl_80200C0C[0];
                position[2] = lbl_80200C00[0];
                child = fn_800C5228(count / 10 + 0x7F, 8, position, 14);
                if (child) {
                    fn_8010EC3C(child, 1);
                    *(float *)(child + 0x98) = lbl_80200C10[0];
                }
                *(unsigned char **)(base + 0x1084) = child;
            }
        } else {
            position[0] = lbl_80200C2C[0];
            position[1] = lbl_80200C0C[0];
            position[2] = lbl_80200C00[0];
            child = fn_800C5228(count / 10 + 0x7F, 8, position, 14);
            if (child) {
                fn_8010EC3C(child, 1);
                *(float *)(child + 0x98) = lbl_80200C10[0];
            }
            *(unsigned char **)(base + 0x1084) = child;
        }
        child = *(unsigned char **)(base + 0x1088);
        if (child) {
            if (*(unsigned short *)(child + 0x222) != count % 10 + 0x7F) {
                --*(unsigned short *)(child + 0x226);
                child[0xC9] = 1;
                child[0xA4] = 1;
                position[0] = lbl_80200C30[0];
                position[1] = lbl_80200C0C[0];
                child = fn_800C5228(count % 10 + 0x7F, 8, position, 14);
                if (child) {
                    fn_8010EC3C(child, 1);
                    *(float *)(child + 0x98) = lbl_80200C10[0];
                }
                *(unsigned char **)(base + 0x1088) = child;
            }
        } else {
            position[0] = lbl_80200C30[0];
            position[1] = lbl_80200C0C[0];
            position[2] = lbl_80200C00[0];
            child = fn_800C5228(count % 10 + 0x7F, 8, position, 14);
            if (child) {
                fn_8010EC3C(child, 1);
                *(float *)(child + 0x98) = lbl_80200C10[0];
            }
            *(unsigned char **)(base + 0x1088) = child;
        }
        break;
    }
    fn_800F93F8(amount);
}

void fn_800CB290(void *effect)
{
    extern void (*lbl_80221128[])(void *effect);
    extern void fn_800C42C4(void *effect);
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_80221128[p[0xA4]](effect);
        fn_800C42C4(effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800CB344(void *effect)
{
    unsigned char *p = effect;
    float *vector = (float *)(p + 0x114);
    fn_800C49D4(effect);
    *(unsigned int *)(p + 0x10C) = 0x01040100;
    *(short *)(p + 0xD4) = -1;
    *(float *)(p + 0xB4) = 128.0f;
    vector[2] = 0.0f;
    p[0xA4] = 1;
}

extern float func_801B5C1C(float);

void fn_800CB3A8(void *effect)
{
    unsigned char *p = effect;
    float *vector = (float *)(p + 0x114);
    *(float *)(p + 0x98) += *(float *)(p + 0x9C);
    if (p[0xA4] == 1) {
        *(float *)(p + 0xB4) += 2.0f * func_801B5C1C(vector[2]);
        vector[2] += 0.03f;
    }
    *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    if (fn_800C4C4C(effect) == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

void fn_800CB448(void *effect)
{
    extern void fn_800C42C4(void *effect);
    extern void (*lbl_80221134[])(void *effect);
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_80221134[p[0xA4]](effect);
        fn_800C42C4(effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800CB4FC(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

void fn_800CB530(void *effect)
{
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *p = effect;
    fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
    *(float *)(p + 0x98) += *(float *)(p + 0x9C);
    if (*(float *)(p + 0x98) >= 2.0f) {
        *(float *)(p + 0x98) = 2.0f;
    }
    *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    fn_800C4C4C(effect);
}

extern void fn_800C42C4(void *effect);
extern void (*lbl_80221140[])(void *effect);

void fn_800CB5A8(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_80221140[p[0xA4]](effect);
        fn_800C42C4(effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800CB65C(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

void fn_800CB690(void *effect)
{
    typedef struct RotationCB690 { float x, y, z; } RotationCB690;
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    float movement[3];
    float matrix[12];
    RotationCB690 rotation;
    unsigned char *p = effect;
    unsigned char *context;
    float step = *(float *)(lbl_803381B0 + 0x52478);
    if (step != 1.0f && !(*(unsigned int *)(p + 0xD0) & 8)) {
        fn_801C8CA8((float *)(p + 0x58), movement, step);
        rotation = *(RotationCB690 *)(p + 0x74);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, movement, movement);
        fn_801C8C60((float *)(p + 0x40), movement, (float *)(p + 0x40));
        context = lbl_803381B0;
        *(float *)(p + 0x98) += *(float *)(p + 0x9C) * *(float *)(context + 0x52478);
        *(float *)(p + 0xB4) *= func_801B45C0(*(float *)(p + 0xC4), *(float *)(context + 0x52478));
    } else {
        rotation = *(RotationCB690 *)(p + 0x74);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)(p + 0x58), movement);
        fn_801C8C60((float *)(p + 0x40), movement, (float *)(p + 0x40));
        *(float *)(p + 0x98) += *(float *)(p + 0x9C);
        *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    }
    if (fn_800C4C4C(effect) == 2 && p[0xA4] == 1) {
        *(float *)(p + 0xC4) = 0.86f;
        *(unsigned int *)(p + 0x10C) = 0x01040100;
        *(unsigned int *)(p + 0xD0) &= ~0x2000;
        *(unsigned short *)(p + 0xD4) = 0;
        *(float *)(p + 0x60) *= 0.1f;
        *(float *)(p + 0x9C) = 0.02f;
        p[0xA4] = 2;
    }
}

extern void fn_800C42C4(void *effect);
extern void (*lbl_8022114C[])(void *effect);

void fn_800CB854(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;
    lbl_8022114C[p[0xA4]](effect);
    fn_800C42C4(effect);
    if (*(float *)(p + 0xB4) < 1.0f ||
        (*(float *)(p + 0xA8) < 1.0f &&
         *(float *)(p + 0xAC) < 1.0f &&
         *(float *)(p + 0xB0) < 1.0f)) {
        remove = 1;
    }
    if (remove) {
        fn_8019CAC0(effect);
    }
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    }
}

void fn_800CB904(void *effect)
{
    extern float func_801B5D1C(float);
    extern const float lbl_80200C64[], lbl_80200C68[], lbl_80200C6C[];
    extern const float lbl_80200C70[], lbl_80200C74[], lbl_80200C80[];
    unsigned char *p = effect;
    unsigned char *target = *(unsigned char **)(p + 0x258);
    unsigned char *work;
    fn_800C49D4(effect);
    work = p + 0x114;
    *(unsigned int *)(p + 0xD0) |= 0x2000;
    if (!(*(unsigned int *)(target + 0x8C) & 1)) {
        *(unsigned int *)(p + 0xD0) |= 1;
        return;
    }
    *(float *)(p + 0x40) = *(float *)(target + 0x60) + *(float *)(work + 0);
    *(float *)(p + 0x44) = *(float *)(target + 0x64) + *(float *)(work + 4);
    *(float *)(p + 0x48) = *(float *)(target + 0x68) + *(float *)(work + 8);
    *(float *)(work + 0xC) += lbl_80200C64[0];
    while (*(float *)(work + 0xC) >= lbl_80200C68[0]) {
        *(float *)(work + 0xC) -= lbl_80200C6C[0];
    }
    while (*(float *)(work + 0xC) <= lbl_80200C70[0]) {
        *(float *)(work + 0xC) += lbl_80200C6C[0];
    }
    if (*(float *)(work + 0xC) < lbl_80200C74[0]) {
        *(unsigned int *)(p + 0xD0) |= 4;
    } else {
        *(unsigned int *)(p + 0xD0) &= ~4;
    }
    *(float *)(p + 0x40) += func_801B5C1C(*(float *)(work + 0xC)) * *(short *)(work + 0x14);
    *(float *)(p + 0x48) += func_801B5D1C(*(float *)(work + 0xC)) * *(short *)(work + 0x16);
    if (*(float *)(p + 0x98) >= lbl_80200C80[0]) {
        p[0xA4] = 2;
    } else {
        p[0xA4] = 1;
    }
}

void fn_800CBAD4(void *effect)
{
    extern float func_801B5D1C(float);
    extern void fn_801C8C60(float *, float *, float *);
    extern const float lbl_80200C84[], lbl_80200C88[], lbl_80200C8C[];
    extern const float lbl_80200C90[], lbl_80200C94[], lbl_80200C98[];
    extern const float lbl_80200CA8[], lbl_80200CAC[], lbl_80200CB0[];
    unsigned char *p = effect;
    unsigned char *target = *(unsigned char **)(p + 0x258);
    unsigned char *work = p + 0x114;
    float scale;
    if (!(*(unsigned int *)(target + 0x8C) & 1)) {
        *(unsigned int *)(p + 0xD0) |= 1;
        return;
    }
    *(float *)(p + 0x40) = *(float *)(target + 0x60) + *(float *)(work + 0);
    *(float *)(p + 0x44) = *(float *)(target + 0x64) + *(float *)(work + 4);
    *(float *)(p + 0x48) = *(float *)(target + 0x68) + *(float *)(work + 8);
    *(float *)(work + 0xC) += lbl_80200C84[0];
    while (*(float *)(work + 0xC) >= lbl_80200C88[0]) {
        *(float *)(work + 0xC) -= lbl_80200C8C[0];
    }
    while (*(float *)(work + 0xC) <= lbl_80200C90[0]) {
        *(float *)(work + 0xC) += lbl_80200C8C[0];
    }
    if (*(float *)(work + 0xC) > lbl_80200C94[0] &&
        *(float *)(work + 0xC) <= lbl_80200C98[0]) {
        *(unsigned int *)(p + 0xD0) |= 4;
    } else {
        *(unsigned int *)(p + 0xD0) &= ~4;
    }
    *(float *)(p + 0x40) += func_801B5C1C(*(float *)(work + 0xC)) * *(short *)(work + 0x14);
    *(float *)(p + 0x48) += func_801B5D1C(*(float *)(work + 0xC)) * *(short *)(work + 0x16);
    if (*(float *)(work + 0xC) < lbl_80200CA8[0]) {
        scale = -*(float *)(work + 0xC) * lbl_80200CAC[0] + lbl_80200CB0[0];
    } else {
        scale = *(float *)(work + 0xC) * lbl_80200CAC[0] + lbl_80200CB0[0];
    }
    *(float *)(p + 0x98) = scale;
    fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
    if (fn_800C4C4C(effect) == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

void fn_800CBCF4(void *effect)
{
    extern float func_801B5D1C(float);
    extern const float lbl_80200CB4[], lbl_80200CB8[], lbl_80200CBC[];
    extern const float lbl_80200CC0[], lbl_80200CC4[], lbl_80200CD0[];
    unsigned char *p = effect;
    unsigned char *target = *(unsigned char **)(p + 0x258);
    unsigned char *work;
    work = p + 0x114;
    if (!(*(unsigned int *)(target + 0x8C) & 1)) {
        *(unsigned int *)(p + 0xD0) |= 1;
        return;
    }
    *(float *)(p + 0x40) = *(float *)(target + 0x60) + *(float *)(work + 0);
    *(float *)(p + 0x44) = *(float *)(target + 0x64) + *(float *)(work + 4);
    *(float *)(p + 0x48) = *(float *)(target + 0x68) + *(float *)(work + 8);
    *(float *)(work + 0xC) += lbl_80200CB4[0];
    while (*(float *)(work + 0xC) >= lbl_80200CB8[0]) {
        *(float *)(work + 0xC) -= lbl_80200CBC[0];
    }
    while (*(float *)(work + 0xC) <= lbl_80200CC0[0]) {
        *(float *)(work + 0xC) += lbl_80200CBC[0];
    }
    if (*(float *)(work + 0xC) < lbl_80200CC4[0]) {
        *(unsigned int *)(p + 0xD0) |= 4;
    } else {
        *(unsigned int *)(p + 0xD0) &= ~4;
    }
    *(float *)(p + 0x40) += func_801B5C1C(*(float *)(work + 0xC)) * *(short *)(work + 0x14);
    *(float *)(p + 0x48) += func_801B5D1C(*(float *)(work + 0xC)) * *(short *)(work + 0x16);
    if ((*(unsigned short *)(work + 0x14) -= 2) & 0x8000) {
        *(unsigned short *)(work + 0x14) = 0;
    }
    if ((*(unsigned short *)(work + 0x16) -= 2) & 0x8000) {
        *(unsigned short *)(work + 0x16) = 0;
    }
    *(float *)(p + 0x98) -= lbl_80200CD0[0];
    if (*(float *)(p + 0x98) <= lbl_80200CB4[0]) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

extern void (*lbl_8022115C[])(void *effect);

void fn_800CBEF0(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        lbl_8022115C[p[0xA4]](effect);
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800CBF9C(void *effect)
{
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    unsigned char *context = lbl_803381B0;
    unsigned char *task = *(unsigned char **)(context + 0x30) + *(short *)(work + 0x2C) * 0x120;
    unsigned char *descriptor = ((EffectPointerTables *)context)->values[
        ((EffectPointerTables *)context)->slots[*(unsigned short *)(p + 0x222)]];
    unsigned char *base = lbl_802C6280;
    *(void **)(p + 0xDC) = descriptor;
    *(float *)(p + 0xEC) = *(unsigned short *)(descriptor + 0);
    *(float *)(p + 0xF0) = *(unsigned short *)(descriptor + 2);
    *(float *)(p + 0xF8) = *(short *)(descriptor + 4);
    *(float *)(p + 0xFC) = *(short *)(descriptor + 6);
    *(unsigned int *)(p + 0xD8) = *(unsigned short *)(descriptor + 8);
    p[0xD6] = 0x400 / *(unsigned short *)(descriptor + 0);
    *(unsigned int *)(p + 0xD0) |= descriptor[0xB] << 8;
    if (*(short *)(descriptor + 4) == 0 && *(short *)(descriptor + 6) == 0) {
        *(float *)(p + 0xF8) = *(float *)(p + 0xEC) * 0.5f;
        *(float *)(p + 0xFC) = *(float *)(p + 0xF0) * 0.5f;
    }
    *(float *)(p + 0xE0) = (unsigned char)(p[0xD7] % p[0xD6]) * *(float *)(p + 0xEC);
    *(float *)(p + 0xE4) = (int)(p[0xD7] / p[0xD6]) * *(float *)(p + 0xF0);
    *(unsigned int *)(p + 0x22C) |= 0x40000;
    if (task[0x95] == 1) {
        *(unsigned int *)(p + 0xD0) |= 0x1000;
    }
    *(float *)(work + 0x30) = *(short *)(task + 0xB6) * 48.0f;
    if (p[0xA5] == 5) {
        *(float *)(p + 0x44) = *(float *)(work + 0x1C) - *(short *)(base + 0x28AC);
    }
    p[0xA4] = 1;
}

void fn_800CC1F0(void *effect)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800CC518(void *);
    extern void fn_800CC8A4(void *);
    extern void fn_800CCB94(void *);
    extern void fn_800CCF7C(void *);
    extern void fn_800CCE00(void *);
    extern void fn_800CCE88(void *);
    extern void fn_800CCF10(void *);
    extern void fn_800CCDFC(void *);
    extern void fn_800CD2B0(void *);
    extern int fn_800C4C4C(void *);
    unsigned char *p = effect;
    unsigned char *context = lbl_803381B0;
    unsigned char *base = lbl_802C6280;
    unsigned char *work = p + 0x114;
    unsigned char *task = *(unsigned char **)(context + 0x30) + *(short *)(work + 0x2C) * 0x120;
    switch (p[0xA5]) {
    case 0:
        if (task[0x95] == 1) *(unsigned int *)(p + 0xD0) |= 0x1000;
        fn_800CC518(effect);
        if ((*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x100000) && !p[0xA7]) p[0xA7] = 1;
        break;
    case 1:
        fn_800CC8A4(effect);
        break;
    case 2:
        fn_800CCB94(effect);
        break;
    case 3:
        if (task[0x95] == 1) *(unsigned int *)(p + 0xD0) |= 0x1000;
        fn_800CCF7C(effect);
        if ((*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x100000) && !p[0xA7]) p[0xA7] = 1;
        break;
    case 5:
        if (task[0x95] == 1) *(unsigned int *)(p + 0xD0) |= 0x1000;
        if ((*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x100000) && !p[0xA7]) p[0xA7] = 1;
        *(float *)(p + 0x44) = *(float *)(work + 0x1C) - (float)*(short *)(base + 0x28AC);
        *(float *)(p + 0x44) -= *(float *)(work + 0x30);
        break;
    }
    switch (*(signed char *)(p + 0xC9)) {
    case 0x31: fn_800CCE00(effect); break;
    case 0x1C: fn_800CCE88(effect); break;
    case 0x1D: fn_800CCF10(effect); break;
    case 0:
    default: fn_800CCDFC(effect); break;
    }
    fn_800CD2B0(effect);
    if (!(*(unsigned int *)(task + 0x8C) & 2) && p[0xA5] != 2 && !p[0xA7]) p[0xA7] = 1;
    switch (p[0xA7]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x4000) p[0xA7] = 1;
        if (task[0x91] > 5) {
            if (*(int *)(base + 0xFA8)) {
                *(unsigned int *)(p + 0x10C) = 0x1040100;
                if (*(float *)(p + 0xB4) >= 4.0f) *(float *)(p + 0xB4) -= 4.0f;
            } else {
                if (*(float *)(p + 0xB4) <= 251.0f) *(float *)(p + 0xB4) += 4.0f;
                else *(unsigned int *)(p + 0x10C) = 0;
            }
        }
        break;
    case 1:
        p[0xA7]++;
        *(unsigned int *)(p + 0x10C) = 0x1040100;
        break;
    case 2:
        *(float *)(p + 0x98) += 0.08f;
        *(float *)(p + 0xB4) *= 0.94f;
        break;
    }
    if (fn_800C4C4C(effect) == 1) *(unsigned int *)(p + 0xD0) |= 1;
}

void fn_800CC518(void *effect)
{
    extern double func_801B527C(double);
    extern double func_801B5398(double);
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    unsigned char *base = lbl_802C6280;

    switch (p[0xA6]) {
    case 0:
        if (*(float *)(work + 0) > 0.0f) {
            *(unsigned int *)(p + 0x10C) = 0x01040100;
            *(float *)(work + 8) = 8.5f;
        }
        ++p[0xA6];
        break;
    case 1:
        if (*(float *)(p + 0x58) < 20.0f)
            *(float *)(p + 0x58) += 0.5f;
        *(float *)(p + 0x40) += *(float *)(p + 0x58);
        if (*(float *)(p + 0x40) > *(float *)(work + 0x34) + 0.0f) {
            ++p[0xA6];
            *(float *)(p + 0x40) = *(float *)(work + 0x34) + 0.0f;
        }
        if (*(float *)(work + 0) > 0.0f) {
            if (*(float *)(p + 0xB4) < 255.0f - *(float *)(work + 8))
                *(float *)(p + 0xB4) += *(float *)(work + 8);
            *(float *)(work + 4) += 1.0f;
            if (*(float *)(work + 4) > 30.0f) {
                if (*(float *)(p + 0xB4) != 255.0f)
                    *(float *)(p + 0xB4) = 255.0f;
                *(unsigned int *)(p + 0x10C) = 0;
            }
        }
        break;
    case 2:
        *(float *)(p + 0x40) += *(float *)(p + 0x58);
        *(float *)(p + 0x58) -= 2.0f;
        if (*(float *)(p + 0x58) < 0.0f) {
            *(float *)(work + 8) = (1.0f - *(float *)(p + 0x98)) / (float)*(short *)(work + 0x24);
            ++p[0xA6];
        }
        if (*(float *)(work + 0) > 0.0f) {
            *(float *)(p + 0xB4) += *(float *)(work + 8);
            *(float *)(work + 4) += 1.0f;
            if (*(float *)(work + 4) > 30.0f) {
                if (*(float *)(p + 0xB4) != 255.0f)
                    *(float *)(p + 0xB4) = 255.0f;
                *(unsigned int *)(p + 0x10C) = 0;
            }
        }
        break;
    case 3:
        if (*(float *)(work + 0) > 0.0f) {
            *(unsigned int *)(p + 0x10C) = 0;
            *(float *)(p + 0xB4) = 255.0f;
        }
        {
            double x = *(float *)(p + 0x40);
            double cosine = func_801B527C(1.7453292608261108);
            double y = *(float *)(p + 0x44);
            *(float *)(p + 0x40) = x + cosine * 3.0;
            *(float *)(p + 0x44) = y + func_801B5398(1.7453292608261108) * 3.0;
        }
        *(float *)(p + 0x98) += *(float *)(work + 8);
        if (--*(unsigned short *)(work + 0x24) & 0x8000) {
            *(float *)(work + 0x10) = *(float *)(p + 0x44);
            ++p[0xA6];
        }
        break;
    case 4:
        if (*(float *)(work + 0) > 0.0f)
            ++p[0xA6];
        break;
    case 5:
        if (--*(unsigned short *)(work + 0x26) & 0x8000) {
            if (!p[0xA7]) p[0xA7] = 1;
            ++p[0xA6];
        }
        break;
    case 6:
        break;
    }
    if (p[0xA6] > 3)
        *(float *)(p + 0x44) = *(float *)(work + 0x10) - (float)*(short *)(base + 0x28AC);
}

void fn_800CC8A4(void *effect)
{
    extern double func_801B527C(double);
    extern double func_801B5398(double);
    extern int fn_80129D10(int, int);
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;

    switch (p[0xA6]) {
    case 0:
        *(unsigned int *)(p + 0x10C) = 0x01040100;
        *(float *)(work + 8) = 8.5f;
        p[0xA6]++;
        break;
    case 1:
        if (*(float *)(p + 0x58) < 20.0f)
            *(float *)(p + 0x58) += 0.5f;
        *(float *)(p + 0x40) -= *(float *)(p + 0x58);
        if (*(float *)(p + 0x40) < *(float *)(work + 0x34) + 0.0f) {
            p[0xA6]++;
            *(float *)(p + 0x40) = *(float *)(work + 0x34) + 0.0f;
        }
        if (*(float *)(p + 0xB4) < 255.0f - *(float *)(work + 8))
            *(float *)(p + 0xB4) += *(float *)(work + 8);
        *(float *)(work + 4) += 1.0f;
        if (*(float *)(work + 4) > 30.0f) {
            if (*(float *)(p + 0xB4) != 255.0f)
                *(float *)(p + 0xB4) = 255.0f;
            *(unsigned int *)(p + 0x10C) = 0;
        }
        break;
    case 2:
        *(float *)(p + 0x40) -= *(float *)(p + 0x58);
        *(float *)(p + 0x58) -= 2.0f;
        if (*(float *)(p + 0x58) < 0.0f) {
            *(float *)(work + 8) = (1.0f - *(float *)(p + 0x98)) / (float)*(short *)(work + 0x24);
            p[0xA6]++;
        }
        *(float *)(p + 0xB4) += *(float *)(work + 8);
        *(float *)(work + 4) += 1.0f;
        if (*(float *)(work + 4) > 30.0f) {
            if (*(float *)(p + 0xB4) != 255.0f)
                *(float *)(p + 0xB4) = 255.0f;
            *(unsigned int *)(p + 0x10C) = 0;
        }
        break;
    case 3:
        *(unsigned int *)(p + 0x10C) = 0;
        *(float *)(p + 0xB4) = 255.0f;
        {
            double x = *(float *)(p + 0x40);
            double cosine = func_801B527C(-1.3962634801864624);
            double y = *(float *)(p + 0x44);
            *(float *)(p + 0x40) = x + cosine * 3.0;
            *(float *)(p + 0x44) = y + func_801B5398(-1.3962634801864624) * 3.0;
        }
        *(float *)(p + 0x98) += *(float *)(work + 8);
        if (--*(short *)(work + 0x24) < 0)
            p[0xA6]++;
        break;
    case 4:
        if (--*(short *)(work + 0x26) < 0) {
            fn_80129D10(0, 0x75);
            p[0xA6]++;
            if (!p[0xA7]) p[0xA7] = 1;
        }
        break;
    }
}

void fn_800CCB94(void *effect)
{
    extern double func_801B527C(double);
    extern double func_801B5398(double);
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;

    switch (p[0xA6]) {
    case 0:
        *(unsigned int *)(p + 0x10C) = 0x01040100;
        *(float *)(work + 0) = 255.0f / (float)*(short *)(work + 0x26);
        *(float *)(work + 0xC) = (1.5f - *(float *)(p + 0x98)) / (float)*(short *)(work + 0x26);
        p[0xA6]++;
        break;
    case 1:
        if (*(float *)(p + 0xB4) < 255.0f - *(float *)(work + 0)) {
            *(float *)(p + 0xB4) += *(float *)(work + 0);
        }
        *(float *)(p + 0x98) += *(float *)(work + 0xC);
        if (--*(short *)(work + 0x26) <= 0) {
            *(short *)(work + 0x26) = 30;
            *(unsigned int *)(p + 0x10C) = 0;
            p[0xA6]++;
        }
        break;
    case 2:
        if (--*(short *)(work + 0x26) < 0) {
            *(short *)(work + 0x26) = 4;
            p[0xA6]++;
        }
        break;
    case 3:
        if (--*(short *)(work + 0x26) < 0) {
            p[0xA6]++;
        }
        if (*(float *)(p + 0x58) > 0.0f) {
            double x = *(float *)(p + 0x40);
            double cosine = func_801B527C(1.7453292608261108);
            double y = *(float *)(p + 0x44);
            *(float *)(p + 0x40) = x + cosine * 4.0;
            *(float *)(p + 0x44) = y + func_801B5398(1.7453292608261108) * 4.0;
        } else {
            double x = *(float *)(p + 0x40);
            double cosine = func_801B527C(-1.3962634801864624);
            double y = *(float *)(p + 0x44);
            *(float *)(p + 0x40) = x + cosine * 4.0;
            *(float *)(p + 0x44) = y + func_801B5398(-1.3962634801864624) * 4.0;
        }
        break;
    case 4:
        *(float *)(p + 0x40) += *(float *)(p + 0x58);
        if (*(float *)(p + 0x40) > 800.0f || *(float *)(p + 0x40) < -300.0f) {
            if (!p[0xA7]) p[0xA7] = 1;
        }
        break;
    }
}

void fn_800CCDFC(void* actor) {
}

void fn_800CCE00(void *effect)
{
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    unsigned char *task = *(unsigned char **)(lbl_803381B0 + 0x30)
        + *(short *)(work + 0x2C) * 0x120;
    short value = *(short *)(task + 0xB4) % 1000;
    short digit = value / 100;

    if (*(short *)(work + 0x26) != digit && p[0xA7] == 0) {
        p[0xA7] = 1;
    }
}

void fn_800CCE88(void *effect)
{
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    unsigned char *task = *(unsigned char **)(lbl_803381B0 + 0x30)
        + *(short *)(work + 0x2C) * 0x120;
    short remainder = *(short *)(task + 0xB4) % 100;
    short digit = remainder / 10;

    if (*(short *)(work + 0x26) != digit && p[0xA7] == 0) {
        p[0xA7] = 1;
    }
}

void fn_800CCF10(void *effect)
{
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    unsigned char *task = *(unsigned char **)(lbl_803381B0 + 0x30)
        + *(short *)(work + 0x2C) * 0x120;
    short digit = *(short *)(task + 0xB4) % 10;

    if (*(short *)(work + 0x26) != digit && p[0xA7] == 0) {
        p[0xA7] = 1;
    }
}

void fn_800CCF7C(void *effect)
{
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    unsigned char *context = lbl_803381B0;
    unsigned char *base = lbl_802C6280;
    unsigned char *task = *(unsigned char **)(context + 0x30)
        + *(short *)(work + 0x2C) * 0x120;

    switch (p[0xA6]) {
    case 0:
        if (task[0x95] == 1) {
            *(unsigned int *)(p + 0xD0) |= 0x1000;
        }
        p[0xA6]++;
        break;
    case 1:
        *(float *)(p + 0x40) += *(float *)(p + 0x58);
        if (*(float *)(p + 0x40) > *(float *)(work + 0x34)) {
            p[0xA6]++;
        }
        break;
    case 2:
        *(float *)(p + 0x58) -= 2.0f;
        if (*(float *)(p + 0x58) < 0.0f) {
            p[0xA6]++;
        }
        break;
    case 3:
        ++*(short *)(work + 0x24);
        if (task[0x92] > 1) {
            if (task[0x94] == 0x11 || task[0x94] == 0x12) {
                *(short *)(work + 0x24) = 0;
            } else {
                *(short *)(work + 0x24) = 20;
            }
            p[0xA6]++;
        }
        break;
    case 5:
        if (task[0x95] == 0) {
            *(unsigned int *)(p + 0xD0) &= ~0x1000;
        }
        *(float *)(work + 0xC) = *(float *)(work + 0x18) - *(float *)(p + 0x40);
        *(float *)(work + 0x10) = *(float *)(work + 0x1C) -
            *(float *)(p + 0x44) - *(float *)(work + 0x30);
        *(short *)(work + 0x24) = 10;
        *(float *)(work + 0xC) /= 10.0f;
        *(float *)(work + 0x10) /= 10.0f;
        *(float *)(work + 8) = (*(float *)(p + 0x98) - 1.0f) / 10.0f;
        ++p[0xA6];
        /* Fall through to the initial delay. */
    case 6:
        if (--*(short *)(work + 0x2A) < 0) {
            ++p[0xA6];
        }
        break;
    case 7:
        *(float *)(work + 0xC) = *(float *)(work + 0x18) - *(float *)(p + 0x40);
        *(float *)(work + 0x10) = *(float *)(work + 0x1C) -
            *(float *)(p + 0x44) - (float)*(short *)(base + 0x28AC) -
            *(float *)(work + 0x30);
        *(float *)(work + 0xC) /= (float)*(short *)(work + 0x24);
        *(float *)(work + 0x10) /= (float)*(short *)(work + 0x24);
        *(float *)(p + 0x40) += *(float *)(work + 0xC);
        *(float *)(p + 0x44) += *(float *)(work + 0x10);
        *(float *)(p + 0x98) -= *(float *)(work + 8);
        /* Fall through to the movement countdown. */
    case 4:
        if (--*(short *)(work + 0x24) < 0) {
            ++p[0xA6];
        }
        break;
    case 8:
        *(float *)(p + 0x40) = *(float *)(work + 0x18) + (float)*(signed char *)(base + 0x2900);
        *(float *)(p + 0x44) = *(float *)(work + 0x1C) - (float)*(short *)(base + 0x28AC);
        *(float *)(p + 0x44) += (float)*(signed char *)(base + 0x2901);
        *(float *)(p + 0x44) -= *(float *)(work + 0x30);
        break;
    }
}

void fn_800CD2B0(void *effect)
{
    unsigned char *work = (unsigned char *)effect + 0x114;
    unsigned char *task = *(unsigned char **)(lbl_803381B0 + 0x30)
        + *(short *)(work + 0x2C) * 0x120;
    if (*(unsigned int *)(task + 0x8C) & 2) {
        float minimum;
        *(float *)(work + 0x30) -= 4.0f;
        minimum = (float)*(short *)(task + 0xB6) * 48.0f;
        if (*(float *)(work + 0x30) < minimum) {
            *(float *)(work + 0x30) = minimum;
        }
    }
}

extern void (*lbl_80221164[])(void *effect);

void fn_800CD33C(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_80221164[p[0xA4]](effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800CD3E8(void *effect)
{
    unsigned char *p = effect;
    unsigned char *target = *(unsigned char **)(p + 0x258);
    unsigned char *work = p + 0x114;
    fn_800C49D4(effect);
    *(float *)(p + 0x5C) = (*(float *)(work + 4) - *(float *)(work + 0x10)) / 20.0f;
    *(float *)(p + 0x60) = (*(float *)(work + 8) - *(float *)(work + 0x14)) / 20.0f;
    p[0xA4] = 1;
    if (!target || (*(unsigned int *)(target + 0x8C) & 7) != 7 ||
        (*(unsigned int *)(target + 0x90) & 0xFFFF0000) !=
        (*(unsigned int *)(work + 0x24) & 0xFFFF0000)) {
        p[0xA4] = 4;
    }
}

void fn_800CD48C(void *effect)
{
    extern void fn_801C8C60(float *, float *, float *);
    extern const float lbl_80200DF0[], lbl_80200DF4[], lbl_80200DF8[], lbl_80200DFC[];
    unsigned char *p = effect;
    unsigned char *target = *(unsigned char **)(p + 0x258);
    unsigned char *work = p + 0x114;
    struct { float x, y, z; } position;
    if (!target || (*(unsigned int *)(target + 0x8C) & 7) != 7 ||
        (*(unsigned int *)(target + 0x90) & 0xFFFF0000) !=
        (*(unsigned int *)(work + 0x24) & 0xFFFF0000)) {
        p[0xA4] = 4;
        return;
    }
    *(float *)(p + 0xB4) += lbl_80200DF0[0];
    if (*(float *)(p + 0xB4) > lbl_80200DF4[0]) {
        *(float *)(p + 0xB4) = lbl_80200DF4[0];
    }
    if (++p[0xA5] > 19) {
        ++p[0xA4];
        *(unsigned int *)(p + 0x10C) = 0x100;
        *(float *)(p + 0xB4) = lbl_80200DF4[0];
    } else {
        position.y = *(float *)(target + 0x64) + *(float *)(work + 4);
        position.z = *(float *)(target + 0x68) + *(float *)(work + 8);
        *(float *)(p + 0x5C) = (position.y - *(float *)(work + 0x10)) / lbl_80200DF8[0];
        *(float *)(p + 0x60) = (position.z - *(float *)(work + 0x14)) / lbl_80200DF8[0];
        fn_801C8C60((float *)(p + 0x40), (float *)(p + 0x58), (float *)(p + 0x40));
    }
    if (*(float *)(p + 0x98) <= *(float *)(work + 0x18)) {
        *(float *)(p + 0x98) += lbl_80200DFC[0];
    }
}

void fn_800CD5D0(void *effect)
{
    extern float func_801B5D1C(float);
    extern const float lbl_80200E00[], lbl_80200E04[], lbl_80200E08[], lbl_80200E0C[];
    extern const float lbl_80200E10[], lbl_80200E14[], lbl_80200E18[], lbl_80200E1C[];
    unsigned char *p = effect;
    unsigned char *target = *(unsigned char **)(p + 0x258);
    unsigned char *work = p + 0x114;
    if (!target || (*(unsigned int *)(target + 0x8C) & 7) != 7 ||
        (*(unsigned int *)(target + 0x90) & 0xFFFF0000) !=
        (*(unsigned int *)(work + 0x24) & 0xFFFF0000)) {
        p[0xA4] = 4;
        return;
    }
    if (*(float *)(p + 0x98) <= *(float *)(work + 0x18)) {
        *(float *)(p + 0x98) += lbl_80200E00[0];
    }
    *(float *)(work + 0x20) += lbl_80200E04[0];
    while (*(float *)(work + 0x20) >= lbl_80200E08[0]) {
        *(float *)(work + 0x20) -= lbl_80200E0C[0];
    }
    while (*(float *)(work + 0x20) <= lbl_80200E10[0]) {
        *(float *)(work + 0x20) += lbl_80200E0C[0];
    }
    *(float *)(work + 0x1C) += func_801B5D1C(*(float *)(work + 0x20)) * lbl_80200E14[0];
    *(float *)(p + 0x44) = *(float *)(target + 0x64) + *(float *)(work + 4) + *(float *)(work + 0x1C);
    *(float *)(p + 0x48) = *(float *)(target + 0x68) + *(float *)(work + 8);
    *(float *)(p + 0x98) += *(float *)(p + 0x9C);
    *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    if (fn_800C4C4C(effect) == 2 && p[0xA4] == 2) {
        *(float *)(p + 0xC4) = lbl_80200E18[0];
        *(unsigned int *)(p + 0x10C) = 0x01040100;
        *(unsigned int *)(p + 0xD0) &= ~0x2000;
        *(unsigned short *)(p + 0xD4) = 0;
        *(float *)(p + 0x9C) = lbl_80200E1C[0];
        p[0xA4] = 3;
    }
}

void fn_800CD79C(void *effect)
{
    unsigned char *p = effect;
    *(float *)(p + 0x98) -= 0.1f;
    *(unsigned int *)(p + 0x10C) = 0x01040100;
    if (*(float *)(p + 0x98) <= 0.2f) {
        fn_8019CAC0(effect);
    }
}

void fn_800CD7F0(void *effect)
{
    extern void (*lbl_80221178[])(void *effect);
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_80221178[p[0xA4]](effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800CD89C(void *effect)
{
    typedef struct EffectD89C {
        unsigned char pad0[0x40];
        float position[2];
        unsigned char pad48[0x88 - 0x48];
        float value88;
        unsigned char pad8C[0x98 - 0x8C];
        float scale, step, multiplier;
        unsigned char state;
        unsigned char padA5[3];
        float color[3];
        unsigned char padB4[0xD0 - 0xB4];
        unsigned int flags;
        unsigned char padD4[0x114 - 0xD4];
        float work[2];
    } EffectD89C;
    EffectD89C *p = effect;
    float *work = p->work;
    fn_800C49D4(effect);
    p->flags |= 0x4000;
    p->color[2] = p->color[1] = p->color[0] = 128.0f;
    work[0] = p->position[0];
    work[1] = p->position[1];
    p->scale = 0.3f;
    p->value88 = 351.5625f;
    p->step = 0.01f;
    p->multiplier = 1.2f;
    p->state = 1;
}

void fn_800CD934(void *effect)
{
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *p = effect;
    float *work = (float *)(p + 0x114);
    *(float *)(p + 0x40) = (256.0f - work[0]) / 20.0f * p[0xA5] + work[0];
    *(float *)(p + 0x44) = (224.0f - work[1]) / 20.0f * p[0xA5];
    *(float *)(p + 0x44) += work[1];
    if (++p[0xA5] > 19) {
        ++p[0xA4];
    }
    fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
    *(float *)(p + 0x98) += *(float *)(p + 0x9C);
    if (*(float *)(p + 0x98) > 1.0f) {
        *(float *)(p + 0x98) = 1.1f;
    }
    *(float *)(p + 0x9C) *= *(float *)(p + 0xA0);
}

void fn_800CDA40(void *effect)
{
    extern void *fn_800C5228(int, int, float *, int);
    unsigned char *p = effect;
    float position[3];
    unsigned char *child;
    position[0] = 256.0f;
    position[1] = 224.0f;
    position[2] = 0.0f;
    child = fn_800C5228(0x76, 1, position, 2);
    if (child) {
        *(float *)(child + 0xC4) = 0.9f;
        *(unsigned int *)(child + 0x10C) = 0x01040100;
        *(float *)(child + 0x98) = 1.3f;
    }
    *(float *)(p + 0x40) = 256.0f;
    *(float *)(p + 0x44) = 224.0f;
    *(float *)(p + 0xB0) = *(float *)(p + 0xAC) = *(float *)(p + 0xA8) = 255.0f;
    *(float *)(p + 0x7C) = 0.0f;
    *(float *)(p + 0x98) += *(float *)(p + 0x9C);
    if (*(float *)(p + 0x98) > 1.0f) {
        *(float *)(p + 0x98) = 1.1f;
    }
    *(float *)(p + 0x88) = 70.3125f;
    ++p[0xA4];
    p[0xA5] = 0;
}

void fn_800CDB50(void *effect)
{
  extern void fn_801C8C60(float *, float *, float *);
  unsigned char *p = effect;
  ++p[0xA5];
  if (p[0xA5] > 29)
  {
    fn_801C8C60((float *) (p + 0x74), (float *) (p + 0x80), (float *) (p + 0x74));
    if ((*((float *) (p + 0x7C))) >= 351.5625f)
    {
      *((float *) (p + 0x58)) = 5.0f;
      *((float *) (p + 0x64)) = 1.0f;
      *((float *) (p + 0x7C)) = 351.5625f;
      ++p[0xA4];
      p[0xA5] = 0;
    }
  }
}

void fn_800CDBE8(void *effect)
{
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_801C8C60(float *, float *, float *);
    extern const float lbl_80200E8C[];
    extern const float lbl_80200E90[];
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *child;
    fn_801C8C60((float *)(p + 0x40), (float *)(p + 0x58), (float *)(p + 0x40));
    fn_801C8C60((float *)(p + 0x58), (float *)(p + 0x64), (float *)(p + 0x58));
    if (p[0xA5] > 3) {
        child = fn_800C5228(0x76, 0, (float *)(p + 0x40), 3);
        if (child) {
            *(unsigned int *)(child + 0xD0) |= 0x4000;
            *(float *)(child + 0xC4) = lbl_80200E8C[0];
            *(unsigned int *)(child + 0x10C) = 0x01040100;
            *(unsigned int *)(child + 0xD0) &= ~0x2000;
            *(float *)(child + 0x7C) = *(float *)(p + 0x7C);
        }
        p[0xA5] = 0;
    } else {
        ++p[0xA5];
    }
    if (*(float *)(p + 0x40) >= lbl_80200E90[0]) {
        *(unsigned int *)(p + 0xD0) |= 1;
        base[0x2903] = 2;
    }
}

void fn_800CDCD4(void *effect)
{
    extern int fn_8019D630(void);
    extern void fn_800C5758(void *);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float vector[3];
    float matrix[12];
    if (p[0xA4] == 0) {
        *(unsigned short *)(work + 0xC) = fn_8019D630();
    }
    fn_800C5758(effect);
    *(unsigned short *)(work + 0xC) += step * 20.0f;
    vector[0] = 0.0f;
    vector[1] = 0.0f;
    vector[2] = 10.0f;
    fn_801C85D8(matrix, 'y', *(unsigned short *)(work + 0xC) * 3.1415927f / 180.0f);
    fn_801C8A50(matrix, vector, vector);
    *(float *)(p + 0x40) += vector[0] * step;
    *(float *)(p + 0x44) += vector[1] * step;
    *(float *)(p + 0x48) += vector[2] * step;
}

void fn_800CDE1C(void *effect)
{
    typedef struct EffectDE1CVector { float x, y, z; } EffectDE1CVector;
    extern void fn_800C5758(void *effect);
    extern void (*lbl_8022118C[])(void *effect);
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    if (p[0xA4] == 0) {
        *(unsigned int *)(p + 0xD0) |= 0x4000;
        *(float *)(work + 0xC) = *(float *)(p + 0x40) + *(float *)(p + 0x230);
        *(float *)(work + 0x10) = *(float *)(p + 0x44) + *(float *)(p + 0x234);
        *(EffectDE1CVector *)(work + 0x18) = *(EffectDE1CVector *)(p + 0x230);
    }
    *(float *)(p + 0x40) = *(float *)(work + 0xC) - *(float *)(p + 0x98) * *(float *)(work + 0x18);
    *(float *)(p + 0x44) = *(float *)(work + 0x10) - *(float *)(p + 0x98) * *(float *)(work + 0x1C);
    *(float *)(p + 0x230) = *(float *)(work + 0xC) - *(float *)(p + 0x40);
    *(float *)(p + 0x234) = *(float *)(work + 0x10) - *(float *)(p + 0x44);
    fn_800C5758(effect);
    lbl_8022118C[p[0xA5]](effect);
}

void fn_800CDF0C(void *effect)
{
    typedef struct EffectDF0CVector { float x, y, z; } EffectDF0CVector;
    extern void *memset_like();
    extern int fn_80005378(int, int, float);
    extern int fn_80129D10(int, int);
    extern const float lbl_80200EB8[], lbl_80200EBC[], lbl_80200EC0[], lbl_80200EC4[];
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    EffectDF0CVector zero;
    EffectDF0CVector *zero_ptr = &zero;
    memset_like(&zero, 0, sizeof(zero));
    switch (p[0xA6]) {
    case 0:
        *(float *)(p + 0x98) -= *(float *)(work + 0x28);
        if (*(float *)(p + 0x98) < lbl_80200EB8[0]) {
            *(float *)(p + 0x98) = lbl_80200EB8[0];
        }
        if (*(float *)(p + 0x7C) > *(float *)(work + 0x24)) {
            *(float *)(p + 0x7C) = *(float *)(work + 0x24);
            *(EffectDF0CVector *)(work + 0x2C) = *(EffectDF0CVector *)(p + 0x80);
            *(EffectDF0CVector *)(p + 0x80) = *zero_ptr;
            if (p[0xCA]) {
                fn_80005378(2, 10, lbl_80200EBC[0]);
                fn_80129D10(0, 0xAD);
            }
            *(EffectDF0CVector *)(work + 0x38) = *(EffectDF0CVector *)(p + 0x40);
            *(float *)(work + 0x44) = lbl_80200EC0[0];
            ++p[0xA6];
        }
        break;
    case 1: {
        unsigned char *context = lbl_803381B0;
        *(float *)(p + 0x40) = *(float *)(work + 0x38) + *(float *)(context + 0x524B4);
        *(float *)(p + 0x44) = *(float *)(work + 0x3C) + *(float *)(context + 0x524B8);
        *(float *)(work + 0x44) -= lbl_80200EB8[0];
        if (*(float *)(work + 0x44) < lbl_80200EC4[0]) {
            ++p[0xA6];
        }
        break;
    }
    case 2:
        *(float *)(p + 0x40) = *(float *)(work + 0x38);
        *(float *)(p + 0x44) = *(float *)(work + 0x3C);
        *(float *)(p + 0x48) = *(float *)(work + 0x40);
        p[0xA5] = 1;
        break;
    }
}

extern unsigned char *lbl_803381B0;

void fn_800CE0C0(void* actor) {
    if (*(unsigned int*)(lbl_803381B0 + 0xA88) & 0x00200000) {
        ((unsigned char*)actor)[0xA5] = 2;
    }
}

void fn_800CE0DC(void *effect)
{
    typedef struct EffectE0DCVector { float x, y, z; } EffectE0DCVector;
    extern const float lbl_80200EC8[];
    extern const float lbl_80200ECC[];
    extern const float lbl_80200ED0[];
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    switch (p[0xA7]) {
    case 0:
        *(EffectE0DCVector *)(p + 0x80) = *(EffectE0DCVector *)(work + 0x2C);
        ++p[0xA7];
        break;
    case 1:
        *(float *)(p + 0x98) += *(float *)(work + 0x28);
        if (*(float *)(p + 0x98) < lbl_80200EC8[0]) {
            *(float *)(p + 0x98) = lbl_80200EC8[0];
        }
        if (*(float *)(p + 0x98) > lbl_80200ECC[0]) {
            ++p[0xA7];
        }
        if (*(float *)(p + 0x7C) < lbl_80200ED0[0]) {
            ++p[0xA7];
        }
        break;
    case 2:
        fn_8019CAC0(effect);
        break;
    }
}

void fn_800CE1B4(void *effect)
{
    typedef struct EffectE1B4Vector { float x, y, z; } EffectE1B4Vector;
    extern void fn_800C5758(void *);
    extern int fn_80005378(int, int, float);
    extern int fn_80129D10(int, int);
    typedef struct EffectE1B4Sound { unsigned short first, sound; } EffectE1B4Sound;
    extern const EffectE1B4Sound lbl_80221198[];
    extern const float lbl_80200ED8[], lbl_80200EDC[], lbl_80200EE0[], lbl_80200EE4[], lbl_80200EE8[];
    extern const float lbl_80200EF8[], lbl_80200EFC[], lbl_80200F00[], lbl_80200F04[], lbl_80200F08[];
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    fn_800C5758(effect);
    switch (p[0xCA]) {
    case 1:
        switch (p[0xA5]) {
        case 0:
            *(EffectE1B4Vector *)(work + 0x14) = *(EffectE1B4Vector *)(p + 0x40);
            *(short *)(work + 0xC) = p[0xCA] * 4;
            ++p[0xA5];
            break;
        case 1:
            if (--*(short *)(work + 0xC) <= 0) ++p[0xA5];
            break;
        case 2:
            *(float *)(p + 0x40) += lbl_80200ED8[0];
            if (*(float *)(p + 0x40) >= *(float *)(work + 0x14) + lbl_80200EDC[0]) {
                *(float *)(p + 0x40) = *(float *)(work + 0x14) + lbl_80200EDC[0];
                ++p[0xA5];
            }
            break;
        }
        break;
    case 2:
    case 3:
        switch (p[0xA5]) {
        case 0:
            *(unsigned int *)(p + 0xD0) |= 0x4000;
            *(unsigned short *)(p + 0x226) = 2;
            *(float *)(p + 0x244) = lbl_80200EE0[0];
            *(float *)(p + 0xB4) = lbl_80200EE4[0];
            *(float *)(p + 0x230) = *(float *)(p + 0xEC) * lbl_80200EE8[0];
            *(float *)(p + 0x234) = *(float *)(p + 0xF0) * lbl_80200EE8[0];
            *(short *)(work + 0xC) = 0;
            ++p[0xA5];
            break;
        case 1:
            *(float *)(p + 0x244) = *(short *)(work + 0xC) * lbl_80200EF8[0] / lbl_80200EFC[0] + lbl_80200EE0[0];
            *(float *)(p + 0xB4) = (*(short *)(work + 0xC) * 254) / 20 + 1;
            if (++*(short *)(work + 0xC) >= 20) {
                int index;
                *(float *)(p + 0x244) = lbl_80200EE4[0];
                *(float *)(p + 0xB4) = lbl_80200F00[0];
                fn_80005378(2, 5, lbl_80200EE0[0]);
                index = *(unsigned short *)(p + 0x224) == 0x8B;
                if (*(unsigned short *)(p + 0x224) == 0x8C) index = 2;
                if (*(unsigned short *)(p + 0x224) == 0x8D) index = 3;
                if (*(unsigned short *)(p + 0x224) == 0x8E) index = 4;
                if (p[0xCA] == 2) {
                    fn_80129D10(0, ((const EffectE1B4Sound *)lbl_80221198 + index)->sound);
                    fn_80129D10(0, 0x68);
                } else {
                    fn_80129D10(0, 0x22);
                }
                ++p[0xA5];
            }
            break;
        }
        break;
    case 4:
        switch (p[0xA5]) {
        case 0:
            *(short *)(work + 0xC) = 16;
            *(float *)(p + 0xB4) = lbl_80200F04[0];
            ++p[0xA5];
            break;
        case 1: {
            unsigned char alpha;
            *(float *)(p + 0xB4) += *(signed char *)(work + 0xD);
            alpha = (int)*(float *)(p + 0xB4);
            if (alpha >= 240) *(short *)(work + 0xC) = -16;
            else if (alpha <= 16) *(short *)(work + 0xC) = 16;
            break;
        }
        }
        break;
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x04000000) {
        *(float *)(p + 0xC4) = lbl_80200F08[0];
    }
}

typedef struct EffectCallbackTriple {
    void (*callbacks[3])(void *effect);
} EffectCallbackTriple;

extern const EffectCallbackTriple lbl_80200F10;

extern const float lbl_80200F1C[];

extern const float lbl_80200F20[];

extern void fn_800C5758(void *effect);

void fn_800CE558(void *effect)
{
    EffectCallbackTriple table = lbl_80200F10;
    unsigned char *p = effect;
    if (p[0xA4] == 0) {
        *(unsigned int *)(p + 0x22C) |= 0x40000;
        *(unsigned int *)(p + 0xD0) |= 8;
    }
    fn_800C5758(effect);
    table.callbacks[p[0xA5]](effect);
    if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x800000) {
        *(float *)(p + 0x58) = lbl_80200F1C[0];
        if (*(float *)(p + 0x40) < lbl_80200F20[0]) {
            fn_8019CAC0(effect);
        }
    }
}

extern const float lbl_80200F24[];

extern const float lbl_80200F28[];

extern const float lbl_80200F2C[];

extern const float lbl_80200F30[];

extern const float lbl_80200F34[];

void fn_800CE620(void *effect)
{
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    *(float *)(p + 0xB0) = lbl_80200F24[0];
    switch (p[0xA6]) {
    case 0:
        *(float *)(p + 0x40) -= *(float *)(p + 0x58);
        if (--*(unsigned short *)(work + 0x24) & 0x8000) {
            ++p[0xA6];
        }
        break;
    case 1:
        if (*(float *)(p + 0x40) > *(float *)(work + 0x0C)) {
            *(float *)(p + 0x58) -= lbl_80200F28[0];
        }
        if (*(float *)(p + 0x58) < lbl_80200F24[0]) {
            ++p[0xA6];
        }
        break;
    case 2:
        *(float *)(p + 0x58) = lbl_80200F2C[0];
        *(float *)(work + 0x20) = (*(float *)(p + 0x98) - lbl_80200F28[0]) / lbl_80200F30[0];
        ++p[0xA6];
        break;
    case 3:
        *(float *)(p + 0x98) -= *(float *)(work + 0x20);
        if (*(float *)(p + 0x98) < lbl_80200F28[0]) {
            *(float *)(p + 0x98) = lbl_80200F28[0];
        }
        *(float *)(p + 0x58) += lbl_80200F34[0];
        if (*(float *)(p + 0x58) > lbl_80200F24[0]) {
            *(float *)(p + 0x58) = lbl_80200F24[0];
            ++p[0xA6];
        }
    case 4:
        if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x800000) {
            ++p[0xA6];
        }
        break;
    }
}

void fn_800CE760(void *effect)
{
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    switch (p[0xA6]) {
    case 0:
        *(float *)(p + 0x40) -= *(float *)(p + 0x58);
        if (--*(unsigned short *)(work + 0x24) & 0x8000) {
            p[0xA6]++;
        }
        break;
    case 1:
        if (*(float *)(p + 0x40) > *(float *)(work + 0x0C)) {
            *(float *)(p + 0x58) -= 1.0f;
        }
        if (*(float *)(p + 0x58) < 0.0f) {
            *(float *)(p + 0x58) = 0.0f;
            p[0xA6]++;
        }
        break;
    case 2:
        if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x800000) {
            p[0xA6]++;
        }
        break;
    }
}

extern int fn_80129D10(int, int);

extern const float lbl_80200F40[], lbl_80200F44[], lbl_80200F48[], lbl_80200F4C[];

void fn_800CE824(void *effect)
{
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    switch (p[0xA6]) {
    case 0:
        *(float *)(p + 0x40) -= *(float *)(p + 0x58);
        if (--*(unsigned short *)(work + 0x24) & 0x8000) {
            ++p[0xA6];
        }
        break;
    case 1:
        if (*(float *)(p + 0x40) > *(float *)(work + 0x0C)) {
            *(float *)(p + 0x58) -= lbl_80200F40[0];
        }
        if (*(float *)(p + 0x58) < lbl_80200F44[0]) {
            *(float *)(p + 0x58) = lbl_80200F44[0];
            ++p[0xA6];
        }
        break;
    case 2:
        if (--*(unsigned short *)(work + 0x26) & 0x8000) {
            *(float *)(p + 0x88) += lbl_80200F48[0];
            ++p[0xA6];
        }
        break;
    case 3:
        if (*(float *)(p + 0x7C) > lbl_80200F4C[0]) {
            *(float *)(p + 0x7C) = lbl_80200F4C[0];
            *(float *)(p + 0x88) = lbl_80200F44[0];
            fn_80129D10(0, 0x92);
            *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x800000;
            ++p[0xA6];
        }
        break;
    case 4:
        break;
    }
}

extern void (*lbl_802211AC[])(void *effect);

void fn_800CE970(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_802211AC[p[0xA4]](effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800CEA1C(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

void fn_800CEA50(void *effect)
{
    extern void fn_801C8C60(float *, float *, float *);
    extern const float lbl_80200F54[];
    unsigned char *p = effect;
    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
        *(unsigned int *)(p + 0xD0) &= ~0x1000;
    } else {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
    if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000010) == 0x08000000) {
        *(unsigned int *)(p + 0xD0) &= ~0x1000;
    }
    fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
    *(float *)(p + 0x98) += *(float *)(p + 0x9C);
    if (*(float *)(p + 0x98) < lbl_80200F54[0]) {
        *(float *)(p + 0x98) = lbl_80200F54[0];
    }
    if (++p[0xA5] > 21) {
        ++p[0xA4];
    }
}

void fn_800CEB24(void *effect)
{
    unsigned char *p = effect;
    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
        *(unsigned int *)(p + 0xD0) &= ~0x1000;
    } else {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
    if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000010) == 0x08000000) {
        *(unsigned int *)(p + 0xD0) &= ~0x1000;
    }
    *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
}

void fn_800CEB8C(void *effect)
{
    extern int fn_800EAC14(float *, float);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern void (*lbl_802211B8[])(void *);
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    unsigned char *bounds = p + 0x300;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float displacement[3];
    float floor;
    int state;

    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) {
        *(unsigned int *)(p + 0xD0) |= 0x1000;
        return;
    }
    *(unsigned int *)(p + 0xD0) &= ~0x1000;
    if (fn_800EAC14((float *)(p + 0x27C), 1200.0f)) {
        return;
    }
    if (*(unsigned int *)(work + 0x10) & 0x40000000) {
        fn_801C8CA8((float *)(p + 0x58), displacement, step);
        fn_801C8C60((float *)(p + 0x40), displacement, (float *)(p + 0x40));
        fn_801C8CA8((float *)(p + 0x64), displacement, step);
        fn_801C8C60((float *)(p + 0x58), displacement, (float *)(p + 0x58));
        *(float *)(p + 0x5C) += *(float *)(p + 0x70) * step;
        floor = *(float *)(p + 0x364) -
                (*(float *)(bounds + 8) - *(float *)(bounds + 0x20));
        if (*(float *)(p + 0x44) < floor) {
            *(float *)(p + 0x44) = floor;
            *(unsigned int *)(work + 0x10) &= ~0x40000000;
        }
    }
    *(float *)(p + 0x40) -= 5.0f;
    if (*(float *)(p + 0x40) <= 0.0f) {
        *(float *)(p + 0x40) = 0.0f;
    }
    lbl_802211B8[p[0xA4]](effect);
    state = fn_800C4C4C(effect);
    if (state == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
    if (state == 2) {
        if (*(unsigned int *)(p + 0xD0) & 0x8000) {
            *(unsigned int *)(p + 0xD0) |= 1;
        }
        if (*(float *)(p + 0x254) != 0.0f) {
            unsigned char *context = lbl_803381B0;
            *(float *)(p + 0x250) += *(float *)(context + 0x52478);
            if (*(float *)(p + 0x250) >= *(float *)(p + 0x254)) {
                unsigned int remainder = *(unsigned int *)(context + 0xB4) %
                                         (unsigned int)*(float *)(p + 0x254);
                *(float *)(p + 0x104) = 0.0f;
                p[0xD7] = p[0x24D];
                *(float *)(p + 0x250) = remainder;
            }
        }
    }
    if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000) == 0x03010000) {
        if (*(unsigned int *)(lbl_803381B0 + 0x128) & 0x40000000) {
            if (!(*(unsigned int *)(work + 0x10) & 0x20000000)) {
                *(unsigned int *)(work + 0x10) |= 0x20000000;
                *(float *)(p + 0x44) = 0.0f - (*(float *)(p + 0x44) + 50.0f);
            }
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0x128) & 0x40000000)) {
            if (*(unsigned int *)(work + 0x10) & 0x20000000) {
                *(unsigned int *)(work + 0x10) &= ~0x20000000;
                *(float *)(p + 0x44) = 0.0f - (*(float *)(p + 0x44) + 50.0f);
            }
        }
    }
    if (*(int *)(work + 0x10) < 0) {
        fn_8019CAC0(effect);
    }
}

void fn_800CEE88(void *effect)
{
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    fn_800C49D4(effect);
    *(float *)(p + 0x254) = 30.0f;
    if (p[0xCA] == 2) {
        *(unsigned int *)(p + 0xD0) |= 0x20000;
        fn_800DD838(effect);
    }
    if (*(int *)(work + 8) == 1) {
        *(float *)(p + 0x90) = 1.5f;
        *(float *)(p + 0x98) = 1.0f;
        *(float *)(p + 0x94) = 1.5f;
    }
    if (*(int *)(work + 8) == 2) {
        *(float *)(p + 0x90) = 2.0f;
        *(float *)(p + 0x98) = 1.0f;
        *(float *)(p + 0x94) = 2.0f;
    }
    p[0xA4] = 1;
}

void fn_800CEF3C(void *effect)
{
    extern int fn_800CF254(void *effect, void *target);
    extern int fn_800EA708(void **output, int required, int excluded);
    void *objects[256];
    int count;
    short i;
    if (fn_800CF254(effect, lbl_802C6280)) {
        return;
    }
    count = fn_800EA708(objects, 0x20003, 0x80);
    for (i = 0; i < count; ++i) {
        unsigned char *target = objects[i];
        if (target[0x97] == 3 && target[0x90] == 2 &&
            (unsigned int)(target[0x91] - 4) <= 2) {
            if (fn_800CF254(effect, target)) {
                return;
            }
        }
    }
}

void fn_800CEFF0(void* effect) {
}

extern float fn_800E90A4(float *, float *);

extern float func_801B5900(float);

extern void fn_8000783C(float *, float *);

extern float fn_80007970(float, float);

extern void fn_800EA3D0(float *, float *);

extern void fn_801C8CA8(float *, float *, float);

extern void fn_801C8C60(float *, float *, float *);

extern const float lbl_80200F8C[];

extern const float lbl_80200F98[], lbl_80200F9C[], lbl_80200FA0[];

typedef struct EffectEFF4Context {
    unsigned char pad0[0x7AC];
    short counts[0x112];
    int score;
    int pad9D4;
    unsigned int bits[16][4];
} EffectEFF4Context;

typedef struct EffectEFF4Vector { float x, y, z; } EffectEFF4Vector;

void fn_800CEFF4(void *effect)
{
    unsigned char *p = effect;
    unsigned char *context = lbl_803381B0;
    unsigned char *base = lbl_802C6280;
    unsigned char *work = p + 0x114;
    int stage = *(signed char *)(context + 0xC8D);
    EffectEFF4Vector delta, target;
    if ((*(unsigned int *)(context + 0xC8C) & 0xFFFF0000) == 0x03030000) {
        stage = 0;
    }
    switch (p[0xA5]) {
    case 0:
        if (*(unsigned int *)(context + 0xA70) & 0x4000) {
            break;
        }
        if (func_801B5900(fn_800E90A4((float *)(p + 0x27C),
                (float *)(*(unsigned char **)(base + 0x84) + 0xA0))) < lbl_80200F8C[0]) {
            short amount = 1;
            EffectEFF4Context *current;
            if (*(int *)(work + 8) == 1) {
                amount = 5;
            }
            if (*(int *)(work + 8) == 2) {
                amount = 10;
            }
            current = (EffectEFF4Context *)lbl_803381B0;
            current->score += amount;
            ((EffectEFF4Context *)context)->counts[
                *(signed char *)((unsigned char *)current + 0xC8D)] = amount +
                ((EffectEFF4Context *)context)->counts[
                    *(signed char *)((unsigned char *)current + 0xC8D)];
            if (*(short *)(work + 0xC) != -1) {
                current->bits[stage][*(short *)(work + 0xC) >> 5] |=
                    0x80000000u >> (*(unsigned short *)(work + 0xC) & 31);
            }
            fn_80129D10(0, 0x56);
            *(float *)(p + 0xB4) = 255.0f;
            *(unsigned int *)(p + 0x10C) = 0x01040500;
            *(float *)(p + 0xC4) = 0.96f;
            ++p[0xA5];
        } else {
            target = *(EffectEFF4Vector *)(base + 0x60);
            fn_8000783C((float *)&target, 0);
            target.y += *(float *)(*(unsigned char **)(base + 0x84) + 0xA4) -
                        *(float *)(base + 0x1A0);
            delta.x = target.x - *(float *)(p + 0x40);
            delta.y = target.y - *(float *)(p + 0x44);
            delta.z = fn_80007970(target.z, *(float *)(p + 0x48));
            fn_800EA3D0((float *)&delta, (float *)&delta);
            fn_801C8CA8((float *)&delta, (float *)&delta,
                       *(float *)(lbl_803381B0 + 0x52478) * lbl_80200F98[0]);
            fn_801C8C60((float *)&delta, (float *)(p + 0x40), (float *)(p + 0x40));
        }
        break;
    case 1:
        *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
        *(float *)(p + 0x44) += lbl_80200F9C[0];
        if (*(float *)(p + 0xB4) < lbl_80200FA0[0]) {
            *(unsigned int *)(work + 0x10) |= 0x80000000;
        }
        break;
    }
}

int fn_800CF254(void *effect, void *target)
{
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern void fn_800CF2D0(void *effect);
    unsigned char *p = effect;
    unsigned char *other = *(unsigned char **)((unsigned char *)target + 0x84);
    if (func_801B5900(fn_800E90A4((float *)(p + 0x27C),
                                   (float *)(other + 0xA0))) < 80.0f ||
        ((*(unsigned int *)(lbl_803381B0 + 0xA74) & 0x20000000) && p[0xCA] == 1)) {
        fn_800CF2D0(effect);
        return 1;
    }
    return 0;
}

void fn_800CF2D0(void* effect) {
    ((unsigned char*)effect)[0xA4] = 3;
    ((unsigned char*)effect)[0xA5] = 0;
}

extern void (*lbl_802211C8[])(void *effect);

void fn_800CF2E4(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;
    if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x80) {
        *(unsigned int *)(p + 0xD0) |= 0x100000;
    }
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_802211C8[p[0xA4]](effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            remove = 1;
        }
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800CF3B0(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

void fn_800CF3E4(void *effect)
{
    typedef struct VectorF3E4 { float x, y, z; } VectorF3E4;
    typedef struct WorkF3E4 {
        float target[3], start[3];
        unsigned short frame, timer;
    } WorkF3E4;
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *p = effect;
    float movement[3];
    float matrix[12];
    VectorF3E4 rotation;
    WorkF3E4 *work = (WorkF3E4 *)(p + 0x114);
    if (work->frame < 12) {
        *(float *)(p + 0x40) = ((work->target[0] - work->start[0]) / 12.0f) * work->frame;
        *(float *)(p + 0x40) += work->start[0];
        *(float *)(p + 0x44) = ((work->target[1] - work->start[1]) / 12.0f) * work->frame;
        *(float *)(p + 0x44) += work->start[1];
        *(float *)(p + 0x48) = ((work->target[2] - work->start[2]) / 12.0f) * work->frame;
        *(float *)(p + 0x48) += work->start[2];
        work->frame++;
    } else {
        *(float *)(p + 0x40) = work->target[0];
        *(float *)(p + 0x44) = work->target[1];
        *(float *)(p + 0x48) = work->target[2];
        p[0x10B] = 8;
        work->frame = 12;
    }
    rotation = *(VectorF3E4 *)(p + 0x74);
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, (float *)(p + 0x58), movement);
    fn_801C8C60((float *)(p + 0x40), movement, (float *)(p + 0x40));
    fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
    *(float *)(p + 0x98) += *(float *)(p + 0x9C);
    *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    if (fn_800C4C4C(effect) == 2) {
        if (p[0xA4] == 1) {
            p[0xA4] = 2;
            work->timer = 0;
        } else if (p[0xA4] == 2) {
            if (++work->timer > 4) {
                *(unsigned int *)(p + 0x10C) = 0x01040100;
                *(unsigned int *)(p + 0xD0) &= ~0x2000;
                *(float *)(p + 0xC4) = 0.9f;
                *(unsigned short *)(p + 0xD4) = 0;
                p[0xA4] = 2;
            }
        }
    }
}

extern void (*lbl_802211D8[])(void *effect);

void fn_800CF624(void *effect)
{
    unsigned char *p = effect;
    if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) == 0) {
        *(unsigned int *)(p + 0xD0) &= ~0x1000;
    } else {
        *(unsigned int *)(p + 0xD0) |= 0x1000;
    }
    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_802211D8[p[0xA4]](effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            fn_8019CAC0(effect);
        }
    }
}

void fn_800CF6EC(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
    *(unsigned int *)((unsigned char *)effect + 0xD0) |= 0x6000;
}

void fn_800CF72C(void *effect)
{
    extern float fn_8019D6A4(void);
    extern float func_801B5C1C(float);
    extern float func_801B5D1C(float);
    extern void fn_801C8C60(float *, float *, float *);
    extern int fn_800C4C4C(void *);
    unsigned char *p = effect;
    float *work = (float *)(p+0x114);
    work[0] += 0.25f;
    *(float *)(p+0x58) = fn_8019D6A4() * 1.2f + *(float *)(p+0x5C) * 0.5f;
    *(float *)(p+0x5C) += *(float *)(p+0x70);
    *(float *)(p+0x5C) += fn_8019D6A4() * 0.9f;
    if (*(float *)(p+0x5C) >= 8.0f) *(float *)(p+0x5C) = 8.0f;
    fn_801C8C60((float *)(p+0x40), (float *)(p+0x58), (float *)(p+0x40));
    *(float *)(p+0x40) += func_801B5C1C(work[0]) * 2.0f;
    *(float *)(p+0x88) = func_801B5D1C(work[0]) * 360.0f * 1000.0f * 0.000244140625f;
    fn_801C8C60((float *)(p+0x74), (float *)(p+0x80), (float *)(p+0x74));
    *(float *)(p+0x98) += *(float *)(p+0x9C);
    *(float *)(p+0xB4) *= *(float *)(p+0xC4);
    if (work[1] >= 16.0f) {
        work[1] = 16.0f;
        if (fn_800C4C4C(effect) && p[0xA4] == 1) {
            *(unsigned int *)(p+0xD0) &= ~0x2000;
            *(unsigned int *)(p+0x10C) = 0x1040100;
            *(float *)(p+0xC4) = 0.8f;
            *(float *)(p+0x9C) = 0.02f;
            *(short *)(p+0xD4) = 0;
            p[0xA4] = 2;
        }
    } else work[1] += 1.0f;
}

extern const float lbl_80200FF4[], lbl_80200FF8[], lbl_80200FFC[], lbl_80201000[];

extern const float lbl_80201004[], lbl_80201008[], lbl_8020100C[], lbl_80201010[];

void fn_800CF8E0(void *effect)
{
    unsigned char *p = effect;
    unsigned char *work = p + 0x114;
    if (p[0xA4] == 0 && p[0xA5] == 0) {
        *(unsigned int *)(p + 0x22C) |= 0x40000;
        *(unsigned int *)(p + 0xD0) |= 8;
    }
    fn_800C5758(effect);
    switch (p[0xA5]) {
    case 0:
        switch (p[0xA6]) {
        case 0:
            *(float *)(work + 0x20) = *(float *)(p + 0x40) - *(float *)(work + 0x14);
            *(float *)(work + 0x24) = *(float *)(p + 0x44) - *(float *)(work + 0x18);
            *(float *)(work + 0x28) = *(float *)(work + 0x1C) - *(float *)(p + 0x98);
            *(float *)(work + 0x20) /= *(float *)(work + 0x2C);
            *(float *)(work + 0x24) /= *(float *)(work + 0x2C);
            *(float *)(work + 0x28) /= *(float *)(work + 0x2C);
            ++p[0xA6];
            break;
        case 1:
            *(float *)(p + 0x40) -= *(float *)(work + 0x20);
            *(float *)(p + 0x44) -= *(float *)(work + 0x24);
            *(float *)(p + 0x98) += *(float *)(work + 0x28);
            *(float *)(work + 0x2C) -= lbl_80200FF4[0];
            if (*(float *)(work + 0x2C) < lbl_80200FF8[0]) ++p[0xA6];
            break;
        case 2:
            *(unsigned int *)(p + 0x10C) = 0x01040100;
            ++p[0xA6];
        case 3:
            *(unsigned int *)(p + 0x22C) |= 0x40000;
            *(float *)(p + 0x98) += lbl_80200FFC[0];
            *(float *)(p + 0xB4) *= lbl_80201000[0];
            break;
        }
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x80000) fn_8019CAC0(effect);
        break;
    case 2:
        switch (p[0xA6]) {
        case 0:
            *(float *)(work + 0x20) = *(float *)(work + 0x14) - *(float *)(p + 0x98);
            *(float *)(work + 0x24) = *(float *)(p + 0x44) - *(float *)(work + 0x18);
            *(float *)(work + 0x28) = *(float *)(p + 0x48) - *(float *)(work + 0x1C);
            *(float *)(work + 0x20) /= *(float *)(work + 0x2C);
            *(float *)(work + 0x24) /= *(float *)(work + 0x2C);
            *(float *)(work + 0x28) /= *(float *)(work + 0x2C);
            ++p[0xA6];
            break;
        case 1:
            *(float *)(p + 0x48) -= *(float *)(work + 0x28);
            *(float *)(p + 0x44) -= *(float *)(work + 0x24);
            *(float *)(p + 0x98) += *(float *)(work + 0x20);
            *(float *)(work + 0x2C) -= lbl_80200FF4[0];
            if (*(float *)(work + 0x2C) < lbl_80200FF8[0]) ++p[0xA6];
            break;
        case 2:
            *(unsigned int *)(p + 0x10C) = 0x01040100;
            ++p[0xA6];
        case 3:
            *(unsigned int *)(p + 0x22C) |= 0x40000;
            *(float *)(p + 0x98) += lbl_80200FFC[0];
            *(float *)(p + 0xB4) *= lbl_80201000[0];
            break;
        }
        break;
    case 3:
        switch (p[0xA6]) {
        case 0:
            *(unsigned int *)(p + 0x10C) = 0x01040100;
            *(float *)(p + 0xB4) = lbl_80200FF4[0];
            *(float *)(work + 0x30) -= lbl_80200FF4[0];
            if (*(float *)(work + 0x30) < lbl_80200FF8[0]) {
                *(unsigned int *)(p + 0x10C) = 0;
                *(float *)(p + 0xB4) = lbl_80201004[0];
                ++p[0xA6];
            }
            break;
        case 1:
            *(float *)(work + 0x20) = lbl_80201008[0];
            *(float *)(work + 0x24) = *(float *)(p + 0x44) - *(float *)(work + 0x18);
            *(float *)(work + 0x28) = *(float *)(p + 0x48) - *(float *)(work + 0x1C);
            *(float *)(work + 0x20) /= *(float *)(work + 0x2C);
            *(float *)(work + 0x24) /= *(float *)(work + 0x2C);
            *(float *)(work + 0x28) /= *(float *)(work + 0x2C);
            *(float *)(work + 0x14) = (*(float *)(work + 0x14) - *(float *)(p + 0x98)) / *(float *)(work + 0x2C);
            ++p[0xA6];
            break;
        case 2:
            *(float *)(p + 0x40) -= *(float *)(work + 0x20);
            *(float *)(p + 0x48) -= *(float *)(work + 0x28);
            *(float *)(p + 0x44) -= *(float *)(work + 0x24);
            *(float *)(p + 0x98) += *(float *)(work + 0x14);
            *(float *)(work + 0x2C) -= lbl_80200FF4[0];
            if (*(float *)(work + 0x2C) < lbl_80200FF8[0]) {
                *(float *)(work + 0x2C) = lbl_8020100C[0];
                ++p[0xA6];
            }
            break;
        case 3:
            *(float *)(work + 0x2C) -= lbl_80200FF4[0];
            if (*(float *)(work + 0x2C) < lbl_80200FF8[0]) {
                *(unsigned int *)(p + 0x10C) = 0x01040100;
                ++p[0xA6];
            }
            break;
        case 4:
            *(unsigned int *)(p + 0x10C) = 0x01040100;
            *(float *)(p + 0x98) += lbl_80200FFC[0];
            *(float *)(p + 0xC4) = lbl_80201010[0];
            break;
        }
        {
            unsigned char *parent = *(unsigned char **)(work + 0xC);
            if (parent && (*(unsigned int *)(parent + 0x8C) & 7) == 7 &&
                (*(unsigned int *)(parent + 0x90) & 0xFFFF0000) !=
                (*(unsigned int *)(work + 0x10) & 0xFFFF0000)) {
                if (p[0xA6] > 1) p[0xA6] = 4;
                else fn_8019CAC0(effect);
            }
        }
        break;
    }
}
