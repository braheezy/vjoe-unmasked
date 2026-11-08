#include "include_asm.h"

typedef unsigned int u32;

typedef struct { unsigned char pad[0xA9C]; u32 active[1]; } GameContext;

extern GameContext *lbl_803381B0;

extern unsigned char *lbl_80338248;

void fn_801A8EF0(void) {
    unsigned char *base;
    GameContext *context;
    u32 active;
    lbl_80338248 = (unsigned char *)lbl_803381B0 + 0xdf20;
    if (*(signed char *)(lbl_80338248 + 0xd0) > 4)
        lbl_80338248[0xd0] = 4;
    if (*(signed char *)(lbl_80338248 + 0xd0) < 0)
        lbl_80338248[0xd0] = 0;
    if (*(signed char *)(lbl_80338248 + 0xd6) > 4)
        lbl_80338248[0xd6] = 4;
    if (*(signed char *)(lbl_80338248 + 0xd6) < 0)
        lbl_80338248[0xd6] = 0;
    if (*(signed char *)(lbl_80338248 + 0xdc) > 4)
        lbl_80338248[0xdc] = 4;
    if (*(signed char *)(lbl_80338248 + 0xdc) < 0)
        lbl_80338248[0xdc] = 0;
    if (*(short *)(lbl_80338248 + 0xd4) > 0)
        --*(short *)(lbl_80338248 + 0xd4);
    base = lbl_80338248;
    if (*(signed char *)(base + 0xd0) != *(signed char *)(base + 0xd1)) {
        *(short *)(base + 0xd4) = 16;
        if (*(signed char *)(base + 0xd0) > *(signed char *)(base + 0xd1))
            *(short *)(base + 0xd2) = 1;
        else
            *(short *)(base + 0xd2) = -1;
    }
    if (*(short *)(lbl_80338248 + 0xda) > 0)
        --*(short *)(lbl_80338248 + 0xda);
    base = lbl_80338248;
    if (*(signed char *)(base + 0xd6) != *(signed char *)(base + 0xd7)) {
        *(short *)(base + 0xda) = 16;
        if (*(signed char *)(base + 0xd6) > *(signed char *)(base + 0xd7))
            *(short *)(base + 0xd8) = 1;
        else
            *(short *)(base + 0xd8) = -1;
    }
    if (*(short *)(lbl_80338248 + 0xe0) > 0)
        --*(short *)(lbl_80338248 + 0xe0);
    base = lbl_80338248;
    if (*(signed char *)(base + 0xdc) != *(signed char *)(base + 0xdd)) {
        *(short *)(base + 0xe0) = 16;
        if (*(signed char *)(base + 0xdc) > *(signed char *)(base + 0xdd))
            *(short *)(base + 0xde) = 1;
        else
            *(short *)(base + 0xde) = -1;
    }
    context = lbl_803381B0;
    active = context->active[0];
    *(u32 *)((unsigned char *)context + 0xaa0) = active;
    if (!(active & 0x03c20800) ||
        !((lbl_80338248[0xd0] == 0 && *(short *)(lbl_80338248 + 0xd4) > 0) ||
          (lbl_80338248[0xd6] == 0 && *(short *)(lbl_80338248 + 0xda) > 0) ||
          (lbl_80338248[0xdc] == 0 && *(short *)(lbl_80338248 + 0xe0) > 0))) {
        lbl_803381B0->active[0] = *(u32 *)((unsigned char *)lbl_803381B0 + 0xa98);
    }
    lbl_80338248[0xce] = 0;
}

extern void (*lbl_8024AB1C[26])(int);

void fn_801A910C(void) {
    short i;
    for (i = 0; i < 26; i++) {
        if (lbl_803381B0->active[i >> 5] & (0x80000000U >> (i & 31))) {
            lbl_8024AB1C[i](i);
        }
    }
}

extern void (*lbl_8024AB84[26])(int);
extern void fn_801EDE70(void *, int);
extern void fn_801EDA1C(int, int, int);
extern void fn_801A829C(void);

void fn_801A9188(void) {
    short i;
    for (i = 0; i < 26; i++) {
        if (lbl_803381B0->active[i >> 5] & (0x80000000U >> (i & 31))) {
            lbl_8024AB84[i](i);
        }
    }
    fn_801EDE70((unsigned char *)lbl_803381B0 + 0x1a18, 0);
    fn_801EDA1C(1, 3, 1);
    fn_801A829C();
}

extern void (*lbl_8024ABEC[26])(int);
extern void fn_801EDE70(void *, int);
extern void fn_801EDA1C(int, int, int);
extern void fn_801A829C(void);

void fn_801A9228(void) {
    short i;
    for (i = 0; i < 26; i++) {
        if (lbl_803381B0->active[i >> 5] & (0x80000000U >> (i & 31))) {
            lbl_8024ABEC[i](i);
        }
    }
    fn_801EDE70((unsigned char *)lbl_803381B0 + 0x1a18, 0);
    fn_801EDA1C(1, 3, 1);
    fn_801A829C();
}

extern void (*lbl_8024AC54[26])(int);

extern void fn_801EDE70(void *, int);

extern void fn_801EDA1C(int, int, int);

extern void fn_801A829C(void);

extern void fn_801A9398(void);

void fn_801A92C8(void) {
    short i;
    for (i = 0; i < 26; i++) {
        if (lbl_803381B0->active[i >> 5] & (0x80000000U >> (i & 31))) {
            lbl_8024AC54[i](i);
        }
    }
    fn_801EDE70((unsigned char *)lbl_803381B0 + 0x1a18, 0);
    fn_801EDA1C(1, 3, 1);
    fn_801A829C();
    fn_801A9398();
}

void fn_801A936C(void) {
    typedef struct { unsigned char pad[0xa98]; u32 words[1]; } EffectMask;
    short i;
    for (i = 0; i < 1; i++) {
        ((EffectMask *)lbl_803381B0)->words[i] = 0;
    }
}

extern unsigned char *lbl_80338248;
extern void fn_801A9BEC(int effect_index, void *source, void *destination, int half_size);

void fn_801A9398(void) {
    lbl_80338248[0xd1] = lbl_80338248[0xd0];
    lbl_80338248[0xd7] = lbl_80338248[0xd6];
    lbl_80338248[0xdd] = lbl_80338248[0xdc];
    if (lbl_80338248[0xce] == 0) {
        fn_801A9BEC(4, lbl_80338248 + 0x2c, (void *)0x80548000, 0);
    }
}

extern const float lbl_8020DD60[];
typedef struct { unsigned char pad[0x1a0]; unsigned char data[49152]; } InitBytes;
typedef struct { unsigned char pad[0x1a1]; unsigned char data[49151]; } InitBytesOdd;

void fn_801A9400(void) {
    short i, j, k;
    unsigned char *table;
    lbl_80338248 = (unsigned char *)lbl_803381B0 + 0xdf20;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 4096; j++) {
            ((InitBytes *)lbl_80338248)->data[j * 2 + i * 8192] = 128;
            ((InitBytesOdd *)lbl_80338248)->data[j * 2 + i * 8192] = 128;
        }
    }
    table = (void *)(lbl_80338248 + 0xc1a0);
    for (k = 0; k < 3; k++) {
        for (i = 0; i < 64; i++) {
            for (j = 0; j < 64; j++) {
                *(float *)(table + (k * 16384 + (i * 64 + j) * 4)) = lbl_8020DD60[0];
            }
        }
    }
    *(float **)(lbl_80338248 + 0x181a0) = (float *)(lbl_80338248 + 0xc1a0);
}

extern void fn_801A7E04(void);

extern void fn_801EE2D4(float, float, float, float, float, float);

extern void fn_801EE330(unsigned int, unsigned int, unsigned int, unsigned int);

extern void fn_801C8BC8(void *, float, float, float, float, float, float);

extern void fn_801EE044(void *, unsigned int);

extern void fn_801EE0E4(unsigned int);

void fn_801A94E0(void) {
    float projection[16];
    fn_801A7E04();
    fn_801EE2D4(*(u32 *)((unsigned char *)lbl_803381B0 + 0xa4),
                *(u32 *)((unsigned char *)lbl_803381B0 + 0xa8),
                *(u32 *)((unsigned char *)lbl_803381B0 + 0xac),
                *(u32 *)((unsigned char *)lbl_803381B0 + 0xb0), 0.0f, 1.0f);
    fn_801EE330(*(u32 *)((unsigned char *)lbl_803381B0 + 0xa4),
                *(u32 *)((unsigned char *)lbl_803381B0 + 0xa8),
                *(u32 *)((unsigned char *)lbl_803381B0 + 0xac),
                *(u32 *)((unsigned char *)lbl_803381B0 + 0xb0));
    fn_801C8BC8(projection, 0.0f, 448.0f, 0.0f, 512.0f, 0.0f, -100.0f);
    fn_801EDE70(projection, 1);
    fn_801EE044((unsigned char *)lbl_803381B0 + 0x4e1bc, 0);
    fn_801EE0E4(0);
    fn_801EDA1C(0, 3, 0);
}

typedef struct ActorModelMaterialColor { unsigned char r, g, b, a; } ActorModelMaterialColor;

extern void fn_801ED970(int, int, int, int);

extern void fn_801EB77C(int, ActorModelMaterialColor);

extern void fn_801EB8B4(int, unsigned char, int, int, unsigned int, int, int);

extern void fn_801EB870(unsigned char);

extern void fn_801E9120(void);

extern void fn_801E8730(int, int);

extern void fn_801E9158(int, int, int, int, int);

extern void fn_801ED44C(int, int, int, int);

extern void fn_801A8B38(int, int);

extern void func_801BEECC(void *, unsigned int);

extern void fn_801EBC08(void *, void *, u32, u32, u32, int, int, int);

extern void fn_801ECB78(int, int, int);

extern void fn_801E9BE0(int, int, int, int, int, int);

extern void fn_801EC1F8(void *, int);

extern void fn_801ECCF4(int, int, int);

extern void fn_801ECA18(int, void *, int);

extern void fn_801ECE78(int, int, int, int, int);

extern void fn_800EA148(float *);

extern void fn_801EE11C(float *, int, int);

extern void fn_801ED058(int, int, int, int, int);

extern void fn_801ED0E0(int, int, int, int, int, int);

extern void fn_801ED09C(int, int, int, int, int);

extern void fn_801ED148(int, int, int, int, int, int);

extern void fn_801E9EB0(int);

extern void fn_801ED624(int);

extern void fn_801ECE08(int);

extern const float lbl_8020DD84[], lbl_8020DD88[];

void fn_801A9614(int operation, int color, int blend_source, int blend_dest, int texture, int flags) {
    u32 saved_color = *(u32 *)(lbl_80338248 + 0xc8);
    int enabled;
    int texgens, indirect, texmap, stages;
    union { u32 word; ActorModelMaterialColor rgba; } material;
    void *texture_obj;
    float matrix[6];
    if ((unsigned char)color != 255)
        fn_801ED970(1, blend_source, blend_dest, 0);
    enabled = 0;
    if (flags & 1) enabled = 1;
    material.word = color;
    fn_801EB77C(4, material.rgba);
    material.word = saved_color;
    fn_801EB77C(5, material.rgba);
    fn_801EB8B4(4, 0, enabled, enabled, 0, 0, 2);
    fn_801EB8B4(5, 0, enabled, enabled, 0, 0, 2);
    if (flags & 4) fn_801EB870(2); else fn_801EB870(1);
    lbl_80338248[0xcf] = 0;
    fn_801E9120();
    if (flags & 1) {
        if (flags & 2) {
            fn_801E8730(9, 1);
            fn_801E8730(11, 1);
            lbl_80338248[0xcf] = 1;
        } else {
            fn_801E8730(9, 1);
            fn_801E8730(11, 1);
            fn_801E8730(13, 1);
        }
    } else {
        if (flags & 2) {
            fn_801E8730(9, 1);
            lbl_80338248[0xcf] = 1;
        } else {
            fn_801E8730(9, 1);
            fn_801E8730(13, 1);
        }
    }
    texgens = 0; indirect = 0; texmap = 0;
    fn_801E9158(0, 9, 1, 3, 0);
    fn_801E9158(0, 11, 1, 5, 0);
    fn_801E9158(0, 13, 1, 3, 8);
    if (flags & 2) {
        fn_801ED44C(0, 255, 255, 4);
        fn_801A8B38(0, operation);
        stages = 1;
    } else {
        if (flags & 16) {
            texmap = 1; indirect = 1; texgens = 1;
            func_801BEECC(*(void **)(lbl_80338248 + 0xc4), lbl_80338248[0xcc] * lbl_80338248[0xcc] * 2);
            fn_801EBC08(lbl_80338248 + 0x6c, *(void **)(lbl_80338248 + 0xc4), lbl_80338248[0xcc], lbl_80338248[0xcc], 3, 0, 0, 0);
            fn_801ECB78(0, 0, 0);
            fn_801E9BE0(0, 1, 4, 60, 0, 125);
            fn_801EC1F8(lbl_80338248 + 0x6c, 0);
            fn_801ECCF4(0, 0, 0);
            matrix[0] = lbl_8020DD84[0]; matrix[1] = lbl_8020DD88[0];
            matrix[2] = lbl_8020DD88[0]; matrix[3] = lbl_8020DD88[0];
            matrix[4] = lbl_8020DD84[0]; matrix[5] = lbl_8020DD88[0];
            fn_801ECA18(1, matrix, 0);
            fn_801ECE78(0, 0, 1, 0, 1);
        }
        if (flags & 128) {
            fn_800EA148((float *)(lbl_80338248 + 0x94));
            fn_801EE11C((float *)(lbl_80338248 + 0x94), 30, 1);
            fn_801E9BE0(texgens, 1, 4, 30, 0, 125);
        } else {
            fn_801E9BE0(texgens, 1, 4, 60, 0, 125);
        }
        texture_obj = lbl_80338248 + (texture * 32 + 0x2c);
        if (flags & 32) texture_obj = *(void **)(lbl_80338248 + 0x8c);
        if (flags & 4) {
            fn_801EC1F8(texture_obj, texmap);
            fn_801ED44C(0, texgens, texmap, 4);
            fn_801ED058(0, 8, 15, 15, 10);
            fn_801ED0E0(0, 0, 0, 0, 1, 0);
            fn_801ED09C(0, 7, 0, 4, 7);
            fn_801ED148(0, 0, 0, 0, 1, 0);
            fn_801ED44C(1, 255, 255, 5);
            fn_801ED058(1, 10, 15, 15, 0);
            fn_801ED0E0(1, 1, 0, 0, 1, 0);
            fn_801ED09C(1, 7, 0, 4, 7);
            fn_801ED148(1, 0, 0, 0, 1, 0);
            stages = 2;
        } else {
            fn_801EC1F8(texture_obj, texmap);
            fn_801ED44C(0, texgens, texmap, 4);
            fn_801A8B38(0, operation);
            stages = 1;
        }
        texgens++;
    }
    fn_801E9EB0((unsigned char)texgens);
    fn_801ED624(stages);
    fn_801ECE08(indirect);
}

extern void fn_801EA754(int, int, unsigned short);

typedef struct ScreenEffectFifo {
    unsigned char pad[0x8000];
    unsigned short data;
} ScreenEffectFifo;

void fn_801A9AE4(int x0, int y0, int x1, int y1, int s0, int t0, int s1, int t1) {
    int z = *(signed char *)(lbl_80338248 + 0xcf);
    if (z == 0) {
        fn_801EA754(0x98, 0, 4);
        ((volatile ScreenEffectFifo *)0xcc000000)->data = x0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = y0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = z;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = s0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = t0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = x1;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = y0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = z;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = s1;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = t0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = x0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = y1;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = z;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = s0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = t1;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = x1;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = y1;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = z;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = s1;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = t1;
    } else {
        fn_801EA754(0x98, 0, 4);
        ((volatile ScreenEffectFifo *)0xcc000000)->data = x0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = y0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = 0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = x1;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = y0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = 0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = x0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = y1;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = 0;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = x1;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = y1;
        ((volatile ScreenEffectFifo *)0xcc000000)->data = 0;
    }
}

extern void fn_800E2288(void);

extern void fn_801EAAF4(u32, u32, u32, u32);

extern void fn_801EABC0(u32, u32, u32, int);

extern void fn_801EB274(void *, int);

extern void fn_801EA33C(void);

extern void fn_801EBC08(void *, void *, u32, u32, u32, int, int, int);

extern void func_801BEF58(void *, u32);

void fn_801A9BEC(int effect_index, void *source, void *destination, int half_size) {
    u32 width, height;
    fn_800E2288();
    if (half_size == 1) {
        width = 256;
        height = 224;
    } else {
        width = 512;
        height = 448;
    }
    fn_801EAAF4(0, 0, 512, 448);
    fn_801EABC0(width, height, effect_index, half_size);
    fn_801EB274(destination, 0);
    fn_801EA33C();
    fn_801EBC08(source, destination, width, height, effect_index, 0, 0, 0);
    func_801BEF58((void *)0x805C8000, 0x80000);
}

void fn_801A9CAC(int effect_index) {
}

void fn_801A9CB0(int effect_index) {
}

extern void fn_801A94E0(void);

extern void fn_801A9614(int, int, int, int, int, int);

extern void fn_801A9AE4(int, int, int, int, int, int, int, int);

void fn_801A9CB4(int effect_index) {
    fn_801A94E0();
    fn_801A9614(0, -128, 4, 5, 0, 0);
    fn_801A9AE4(0, 0, 512, 448, 0, 0, 256, 256);
}

extern int fn_8019D630(void);

typedef struct { unsigned char pad[0xaa0]; u32 previous[1]; } ScreenEffectPrevious;

void fn_801A9D14(int effect_index) {
    int y, x, offset;
    unsigned char *base;
    if ((lbl_803381B0->active[effect_index >> 5] &
         ~((ScreenEffectPrevious *)lbl_803381B0)->previous[effect_index >> 5]) &
        (0x80000000U >> (effect_index & 31))) {
        *(short *)(lbl_80338248 + 0x10a) = 160;
    }
    base = lbl_80338248;
    base[0xcc] = 16;
    *(unsigned char **)(base + 0xc4) = base + 0x1a0;
    for (y = 0; y < lbl_80338248[0xcc]; y++) {
        for (x = 0; x < lbl_80338248[0xcc]; x++) {
            offset = (x % 4 + (x / 4) * 16 + (y % 4) * 4 + ((y / 4) << 2) * lbl_80338248[0xcc]) * 2;
            *(unsigned char *)(offset + *(int *)(lbl_80338248 + 0xc4)) += (signed char)fn_8019D630() % 2;
            (*(unsigned char **)(lbl_80338248 + 0xc4))[offset + 1] += (signed char)fn_8019D630() % 2;
            if (*(unsigned char *)(offset + *(int *)(lbl_80338248 + 0xc4)) > 130)
                *(unsigned char *)(offset + *(int *)(lbl_80338248 + 0xc4)) = 130;
            if (*(unsigned char *)(offset + *(int *)(lbl_80338248 + 0xc4)) < 126)
                *(unsigned char *)(offset + *(int *)(lbl_80338248 + 0xc4)) = 126;
            if ((*(unsigned char **)(lbl_80338248 + 0xc4))[offset + 1] > 130)
                (*(unsigned char **)(lbl_80338248 + 0xc4))[offset + 1] = 130;
            if ((*(unsigned char **)(lbl_80338248 + 0xc4))[offset + 1] < 126)
                (*(unsigned char **)(lbl_80338248 + 0xc4))[offset + 1] = 126;
        }
    }
}

void fn_801A9F00(int effect_index) {
    unsigned char *base = lbl_80338248;
    base[0xcc] = 16;
    *(void **)(base + 0xc4) = base + 0x1a0;
    fn_801A94E0();
    fn_801A9614(0, (int)*(short *)(lbl_80338248 + 0x10a) | 0xffffff00, 4, 5, 0, 16);
    fn_801A9AE4(0, 0, 512, 448, 0, 0, 256, 256);
}

extern void fn_800E2288(void);

void fn_801A9F80(int effect_index) {
    fn_801A9BEC(1, lbl_80338248 + 0x4c, (void *)0x805c8000, 0);
    fn_801A94E0();
    fn_801A9614(3, -1, 1, 0, 1, 0);
    fn_801A9AE4(0, 0, 512, 448, 0, 0, 256, 256);
    fn_800E2288();
}
