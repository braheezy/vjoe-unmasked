#include "include_asm.h"

typedef struct PrimitiveVector {
    float x, y, z;
} PrimitiveVector;

typedef struct PrimitiveRecord {
    unsigned char pad00[0x10];
    unsigned int flags;
    int kind;
    PrimitiveVector vertices[4];
    unsigned int color0;
    unsigned int color1;
    unsigned int color2;
    unsigned int color3;
    unsigned int mode;
    int texture;
    short layer;
} PrimitiveRecord;

PrimitiveRecord* fn_80009AB4(PrimitiveRecord* p, const PrimitiveVector* a,
    const PrimitiveVector* b, unsigned int color0, unsigned int color1,
    unsigned int mode, short layer, int texture)
{
    p->flags |= 7;
    p->kind = 0;
    p->layer = layer;
    p->texture = texture;
    p->vertices[0] = *a;
    p->vertices[1] = *b;
    p->color0 = color0;
    p->color1 = color1;
    p->mode = mode;
    return p;
}

PrimitiveRecord* fn_80009B30(PrimitiveRecord* p, const PrimitiveVector* a,
    const PrimitiveVector* b, const PrimitiveVector* c, const PrimitiveVector* d,
    unsigned int color0, unsigned int color1, unsigned int color2,
    unsigned int color3, int layer, int texture)
{
    p->flags |= 7;
    p->kind = 2;
    p->layer = layer;
    p->texture = texture;
    p->vertices[0] = *a;
    p->vertices[1] = *b;
    p->vertices[2] = *c;
    p->vertices[3] = *d;
    p->color0 = color0;
    p->color1 = color1;
    p->color2 = color2;
    p->color3 = color3;
    return p;
}

PrimitiveRecord* fn_80009BF4(PrimitiveRecord* p,
    const PrimitiveVector* a, const PrimitiveVector* b,
    const PrimitiveVector* c, const PrimitiveVector* d,
    unsigned int color0, unsigned int color1, unsigned int color2,
    unsigned int color3, int layer, int texture)
{
    p->flags |= 7;
    p->kind = 3;
    p->layer = layer;
    p->texture = texture;
    p->vertices[0] = *a;
    p->vertices[1] = *b;
    p->vertices[2] = *c;
    p->vertices[3] = *d;
    p->color0 = color0;
    p->color1 = color1;
    p->color2 = color2;
    p->color3 = color3;
    return p;
}

void fn_80009CB8(PrimitiveRecord *p)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8000A3F0(void *, float *, float *, float *, unsigned int);
    extern void fn_801EA9B8(int);
    extern void fn_801E9120(void);
    extern void fn_801E8730(int, int);
    extern void fn_801E9158(int, int, int, int, unsigned char);
    extern void fn_801ED970(int, int, int, int);
    extern void fn_801EA754(int, int, unsigned short);
    extern float fn_800E91BC(void *, void *);
    extern float fn_800E9124(float *, float *);
    extern float fn_800E9254(void *, void *);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8398(void *);
    extern void fn_801C83C4(float *, float *, float *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    typedef struct LineBlendSettings {
        unsigned char pad[0x64];
        int type, source, destination, operation;
    } LineBlendSettings;
    typedef struct VertexFifo {
        unsigned char pad[0x8000];
        union { float position; unsigned int color; } data;
    } VertexFifo;
    float offset[4], v0[4], v1[4], v2[4], v3[4], angles[4];
    float x_matrix[12], y_matrix[12], z_matrix[12], matrix[12];

    fn_8000A3F0(lbl_803381B0 + 0x4e1bc, 0, 0, 0, 0);
    fn_801EA9B8(0);
    fn_801E9120();
    fn_801E8730(9, 1);
    fn_801E8730(11, 1);
    fn_801E9158(0, 9, 1, 4, 0);
    fn_801E9158(0, 11, 1, 5, 0);
    if (((unsigned char *)p)[0x4b] != 255) {
        LineBlendSettings *blend = (LineBlendSettings *)p;
        fn_801ED970(blend->type, blend->source, blend->destination, blend->operation);
    }
    angles[1] = fn_800E91BC(lbl_803381B0 + 0x1ab8, lbl_803381B0 + 0x19e8);
    angles[0] = -(fn_800E9124((float *)&p->vertices[1], (float *)&p->vertices[0]) - 1.5707964f);
    angles[2] = fn_800E9254(&p->vertices[1], &p->vertices[0]) - 1.5707964f;
    fn_801C85D8(x_matrix, 'x', angles[0]);
    fn_801C85D8(y_matrix, 'y', angles[1]);
    fn_801C85D8(z_matrix, 'z', angles[2]);
    fn_801C8398(matrix);
    fn_801C83C4(y_matrix, matrix, matrix);
    fn_801C83C4(z_matrix, matrix, matrix);
    fn_801C83C4(x_matrix, matrix, matrix);
    offset[0] = p->mode;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    fn_801C8A50(matrix, offset, offset);
    fn_801C8C84((float *)&p->vertices[0], offset, v0);
    fn_801C8C60((float *)&p->vertices[0], offset, v1);
    fn_801C8C84((float *)&p->vertices[1], offset, v2);
    fn_801C8C60((float *)&p->vertices[1], offset, v3);
    fn_801EA754(0x98, 0, 4);
    /* Keep each next-corner fetch ordered with the preceding color fetch. */
    {
        float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
        unsigned int c0, c1, c2;
        x0 = v0[0];
        y0 = v0[1];
        ((volatile VertexFifo *)0xcc000000)->data.position = x0;
        z0 = v0[2];
        ((volatile VertexFifo *)0xcc000000)->data.position = y0;
        ((volatile VertexFifo *)0xcc000000)->data.position = z0;
        x1 = *(volatile float *)&v1[0];
        c0 = *(volatile unsigned int *)&p->color0;
        y1 = v1[1];
        ((volatile VertexFifo *)0xcc000000)->data.color = c0;
        ((volatile VertexFifo *)0xcc000000)->data.position = x1;
        z1 = v1[2];
        ((volatile VertexFifo *)0xcc000000)->data.position = y1;
        ((volatile VertexFifo *)0xcc000000)->data.position = z1;
        x2 = *(volatile float *)&v2[0];
        c1 = *(volatile unsigned int *)&p->color0;
        y2 = v2[1];
        ((volatile VertexFifo *)0xcc000000)->data.color = c1;
        ((volatile VertexFifo *)0xcc000000)->data.position = x2;
        z2 = v2[2];
        ((volatile VertexFifo *)0xcc000000)->data.position = y2;
        ((volatile VertexFifo *)0xcc000000)->data.position = z2;
        x3 = *(volatile float *)&v3[0];
        c2 = *(volatile unsigned int *)&p->color1;
        y3 = v3[1];
        ((volatile VertexFifo *)0xcc000000)->data.color = c2;
        ((volatile VertexFifo *)0xcc000000)->data.position = x3;
        z3 = v3[2];
        ((volatile VertexFifo *)0xcc000000)->data.position = y3;
        ((volatile VertexFifo *)0xcc000000)->data.position = z3;
        ((volatile VertexFifo *)0xcc000000)->data.color = p->color1;
    }
}

extern unsigned char *lbl_803381B0;

extern void fn_8000A3F0(void *, float *, float *, float *, unsigned int);

extern void fn_801EA9B8(int);

extern void fn_801E9120(void);

extern void fn_801E8730(int, int);

extern void fn_801E9158(int, int, int, int, unsigned char);

extern void fn_801ED970(int, int, int, int);

extern void fn_801EA754(int, int, unsigned short);

typedef struct PrimitiveBlendSettings {
    unsigned char pad[0x64];
    int type, source, destination, operation;
} PrimitiveBlendSettings;

typedef struct PrimitiveVertexFifo {
    unsigned char pad[0x8000];
    union { float position; unsigned int color; } data;
} PrimitiveVertexFifo;

void fn_80009F60(PrimitiveRecord *p)
{
    inline void position(float x, float y, float z)
    {
        ((volatile PrimitiveVertexFifo *)0xcc000000)->data.position = x;
        ((volatile PrimitiveVertexFifo *)0xcc000000)->data.position = y;
        ((volatile PrimitiveVertexFifo *)0xcc000000)->data.position = z;
    }
    fn_8000A3F0(lbl_803381B0 + 0x4e1bc, 0, 0, 0, 0);
    fn_801EA9B8(0);
    fn_801E9120();
    fn_801E8730(9, 1);
    fn_801E8730(11, 1);
    fn_801E9158(0, 9, 1, 4, 0);
    fn_801E9158(0, 11, 1, 5, 0);
    if (((unsigned char *)p)[0x4b] != 255) {
        PrimitiveBlendSettings *blend = (PrimitiveBlendSettings *)p;
        fn_801ED970(blend->type, blend->source, blend->destination, blend->operation);
    }
    fn_801EA754(0x98, 0, 3);
    position(p->vertices[0].x, p->vertices[0].y, p->vertices[0].z);
    ((volatile PrimitiveVertexFifo *)0xcc000000)->data.color = p->color0;
    position(p->vertices[1].x, p->vertices[1].y, p->vertices[1].z);
    ((volatile PrimitiveVertexFifo *)0xcc000000)->data.color = p->color1;
    position(p->vertices[2].x, p->vertices[2].y, p->vertices[2].z);
    ((volatile PrimitiveVertexFifo *)0xcc000000)->data.color = p->color2;
}

void fn_8000A090(PrimitiveRecord *p)
{
    inline void position(float x, float y, float z)
    {
        ((volatile PrimitiveVertexFifo *)0xcc000000)->data.position = x;
        ((volatile PrimitiveVertexFifo *)0xcc000000)->data.position = y;
        ((volatile PrimitiveVertexFifo *)0xcc000000)->data.position = z;
    }
    fn_8000A3F0(lbl_803381B0 + 0x4e1bc, 0, 0, 0, 0);
    fn_801EA9B8(0);
    fn_801E9120();
    fn_801E8730(9, 1);
    fn_801E8730(11, 1);
    fn_801E9158(0, 9, 1, 4, 0);
    fn_801E9158(0, 11, 1, 5, 0);
    if (((unsigned char *)p)[0x4b] != 255) {
        PrimitiveBlendSettings *blend = (PrimitiveBlendSettings *)p;
        fn_801ED970(blend->type, blend->source, blend->destination, blend->operation);
    }
    fn_801EA754(0x98, 0, 4);
    position(p->vertices[0].x, p->vertices[0].y, p->vertices[0].z);
    ((volatile PrimitiveVertexFifo *)0xcc000000)->data.color = p->color0;
    position(p->vertices[1].x, p->vertices[1].y, p->vertices[1].z);
    ((volatile PrimitiveVertexFifo *)0xcc000000)->data.color = p->color1;
    position(p->vertices[2].x, p->vertices[2].y, p->vertices[2].z);
    ((volatile PrimitiveVertexFifo *)0xcc000000)->data.color = p->color2;
    position(p->vertices[3].x, p->vertices[3].y, p->vertices[3].z);
    ((volatile PrimitiveVertexFifo *)0xcc000000)->data.color = p->color3;
}

void fn_8000A1E0(PrimitiveRecord *p)
{
    typedef struct ShortVertexFifo {
        unsigned char pad[0x8000];
        union { short position; unsigned int color; } data;
    } ShortVertexFifo;
    extern void fn_8000A54C(int);
    inline void position(short x, short y, short z)
    {
        ((volatile ShortVertexFifo *)0xcc000000)->data.position = x;
        ((volatile ShortVertexFifo *)0xcc000000)->data.position = y;
        ((volatile ShortVertexFifo *)0xcc000000)->data.position = z;
    }
    fn_8000A54C(0);
    fn_801E9120();
    fn_801E8730(9, 1);
    fn_801E8730(11, 1);
    fn_801E9158(0, 9, 1, 3, 0);
    fn_801E9158(0, 11, 1, 5, 0);
    if (((unsigned char *)p)[0x4b] != 255) {
        PrimitiveBlendSettings *blend = (PrimitiveBlendSettings *)p;
        fn_801ED970(blend->type, blend->source, blend->destination, blend->operation);
    }
    fn_801EA754(0x98, 0, 4);
    position(p->vertices[0].x, p->vertices[0].y, p->vertices[0].z);
    ((volatile ShortVertexFifo *)0xcc000000)->data.color = p->color0;
    position(p->vertices[1].x, p->vertices[1].y, p->vertices[1].z);
    ((volatile ShortVertexFifo *)0xcc000000)->data.color = p->color1;
    position(p->vertices[2].x, p->vertices[2].y, p->vertices[2].z);
    ((volatile ShortVertexFifo *)0xcc000000)->data.color = p->color2;
    position(p->vertices[3].x, p->vertices[3].y, p->vertices[3].z);
    ((volatile ShortVertexFifo *)0xcc000000)->data.color = p->color3;
}

void fn_8000A3F0(void *base, float *translation, float *rotation, float *scale, unsigned int color)
{
    typedef struct ActorModelMaterialColor {
        unsigned char r, g, b, a;
    } ActorModelMaterialColor;
    extern void fn_801A7E04(void);
    extern void fn_801EDE70(void *, int);
    extern void fn_801EB77C(int, ActorModelMaterialColor);
    extern void fn_801EB8B4(int, unsigned char, int, int, unsigned int, int, int);
    extern void fn_801EB870(unsigned char);
    extern void fn_801E9EB0(int);
    extern void fn_801ED624(unsigned char);
    extern void fn_801ED44C(int, int, int, int);
    extern void fn_801A8B38(unsigned char, int);
    extern void fn_800F8B00(float *, void *, float *, float *, float *, int);
    extern void fn_801C83C4(float *, float *, float *);
    extern void fn_800EA148(float *);
    extern void fn_801EE044(void *, unsigned int);
    extern void fn_801EE0E4(unsigned int);
    float matrix[12];

    fn_801A7E04();
    fn_801EDE70(lbl_803381B0 + 0x1a18, 0);
    if (color) {
        union { unsigned int word; ActorModelMaterialColor rgba; } material;
        material.word = color;
        fn_801EB77C(4, material.rgba);
        fn_801EB8B4(4, 0, 0, 0, 0, 0, 2);
        fn_801EB870(1);
        if ((unsigned char)color != 255)
            fn_801ED970(1, 4, 5, 0);
    } else {
        fn_801EB8B4(4, 0, 1, 1, 0, 0, 2);
        fn_801EB870(1);
    }
    fn_801E9EB0(0);
    fn_801ED624(1);
    fn_801ED44C(0, 255, 255, 4);
    fn_801A8B38(0, 4);
    fn_801EA9B8(2);
    fn_800F8B00(matrix, base, translation, rotation, scale, 1);
    fn_801C83C4((float *)(lbl_803381B0 + 0x1a58), matrix, matrix);
    fn_800EA148(matrix);
    fn_801EE044(matrix, 0);
    fn_801EE0E4(0);
}

void fn_8000A54C(int color)
{
    typedef struct ActorModelMaterialColor {
        unsigned char r, g, b, a;
    } ActorModelMaterialColor;
    extern void fn_801A7E04(void);
    extern void fn_801EE2D4(float, float, float, float, float, float);
    extern void fn_801EE330(unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_801C8BC8(void *, float, float, float, float, float, float);
    extern void fn_801EDE70(void *, int);
    extern void fn_801EB77C(int, ActorModelMaterialColor);
    extern void fn_801EB8B4(int, unsigned char, int, int, unsigned int, int, int);
    extern void fn_801EB870(unsigned char);
    extern void fn_801C8398(void *);
    extern void fn_800EA148(float *);
    extern void fn_801EE044(void *, unsigned int);
    extern void fn_801EE0E4(unsigned int);
    extern void fn_801ED44C(int, int, int, int);
    extern void fn_801A8B38(unsigned char, int);
    extern void fn_801E9EB0(int);
    extern void fn_801ED624(unsigned char);
    extern void fn_801ECE08(int);
    float matrix[12];
    float projection[16];

    fn_801A7E04();
    fn_801EE2D4(*(unsigned int *)(lbl_803381B0 + 0xa4),
                *(unsigned int *)(lbl_803381B0 + 0xa8),
                *(unsigned int *)(lbl_803381B0 + 0xac),
                *(unsigned int *)(lbl_803381B0 + 0xb0), 0.0f, 1.0f);
    fn_801EE330(*(unsigned int *)(lbl_803381B0 + 0xa4),
                *(unsigned int *)(lbl_803381B0 + 0xa8),
                *(unsigned int *)(lbl_803381B0 + 0xac),
                *(unsigned int *)(lbl_803381B0 + 0xb0));
    fn_801C8BC8(projection, 0.0f, 448.0f, 0.0f, 512.0f, 0.0f, -100.0f);
    fn_801EDE70(projection, 1);
    if (color) {
        union { unsigned int word; ActorModelMaterialColor rgba; } material;
        material.word = color;
        fn_801EB77C(4, material.rgba);
        fn_801EB8B4(4, 0, 0, 0, 0, 0, 2);
        fn_801EB870(1);
        if ((unsigned char)color != 255)
            fn_801ED970(1, 4, 5, 0);
    } else {
        fn_801EB8B4(4, 0, 1, 1, 0, 0, 2);
        fn_801EB870(1);
    }
    fn_801C8398(matrix);
    fn_800EA148(matrix);
    fn_801EE044(matrix, 0);
    fn_801EE0E4(0);
    fn_801E9120();
    fn_801E8730(9, 1);
    fn_801E9158(0, 9, 1, 3, 0);
    fn_801ED44C(0, 255, 255, 4);
    fn_801A8B38(0, 4);
    fn_801E9EB0(0);
    fn_801ED624(1);
    fn_801ECE08(0);
}

extern void fn_8000A54C(int);

extern void fn_801EDA1C(int, int, int);

extern void fn_801EA754(int, int, unsigned short);

typedef struct PrimitiveFifo {
    unsigned char pad[0x8000];
    unsigned short data;
} PrimitiveFifo;

void fn_8000A76C(int color)
{
    fn_8000A54C(color);
    fn_801EDA1C(1, 7, 1);
    fn_801EA754(0x98, 0, 4);
    ((volatile PrimitiveFifo*)0xCC000000)->data = 0;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 0;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 100;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 512;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 0;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 100;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 0;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 448;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 100;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 512;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 448;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 100;
}

extern void fn_801ED9C4(int);

extern void fn_801ED9F0(int);

void fn_8000A7F0(void)
{
    fn_8000A54C(-1);
    fn_801EDA1C(1, 7, 1);
    fn_801ED9C4(0);
    fn_801ED9F0(0);
    fn_801EA754(0x98, 0, 4);
    ((volatile PrimitiveFifo*)0xCC000000)->data = 0;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 0;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 100;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 512;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 0;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 100;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 0;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 448;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 100;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 512;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 448;
    ((volatile PrimitiveFifo*)0xCC000000)->data = 100;
    fn_801ED9C4(1);
    fn_801ED9F0(1);
}
