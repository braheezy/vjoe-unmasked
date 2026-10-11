#include "include_asm.h"

INCLUDE_ASM(fn_801A8EF0)
{
#include "asm/nonmatchings/game/screen_effects_front/fn_801A8EF0.s"
}

typedef unsigned int u32;

typedef struct { unsigned char pad[0xA9C]; u32 active[1]; } GameContext;

extern GameContext *lbl_803381B0;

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

INCLUDE_ASM(fn_801A936C)
{
#include "asm/nonmatchings/game/screen_effects_front/fn_801A936C.s"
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

INCLUDE_ASM(fn_801A9400)
{
#include "asm/nonmatchings/game/screen_effects_front/fn_801A9400.s"
}

INCLUDE_ASM(fn_801A94E0)
{
#include "asm/nonmatchings/game/screen_effects_front/fn_801A94E0.s"
}

INCLUDE_ASM(fn_801A9614)
{
#include "asm/nonmatchings/game/screen_effects_front/fn_801A9614.s"
}

INCLUDE_ASM(fn_801A9AE4)
{
#include "asm/nonmatchings/game/screen_effects_front/fn_801A9AE4.s"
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

INCLUDE_ASM(fn_801A9D14)
{
#include "asm/nonmatchings/game/screen_effects_front/fn_801A9D14.s"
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
