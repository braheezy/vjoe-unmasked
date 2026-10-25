#include "include_asm.h"

/* Wind Waker SDK reuse, revision 8b93b372dc8e841f12ddfb7e0215626f62b05417.
 * Macro constants/types retain upstream semantics; see research/sdk/tww-comparison. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;
typedef int BOOL;
typedef u8 GXBool;
typedef struct _GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor;
typedef struct _GXTexObj {
    /* 0x00 */ u32 texture_filter;
    /* 0x04 */ u32 texture_lod;
    /* 0x08 */ u32 texture_size;
    /* 0x0C */ u32 texture_address;
    /* 0x10 */ u32 user_data;
    /* 0x14 */ u32 texture_format;
    /* 0x18 */ u32 tlut_name;
    /* 0x1C */ u16 texture_time_count;
    /* 0x1E */ u8 texture_tile_type;
    /* 0x1F */ u8 texture_flags;
} GXTexObj;
typedef struct _GXTlutObj {
    /* 0x0 */ u32 format;
    /* 0x4 */ u32 address;
    /* 0x8 */ u32 numEntries;
} GXTlutObj;
typedef struct _GXLightObj {
    /* 0x00 */ u8 field_0x0[0xc];
    /* 0x0C */ GXColor color;
    /* 0x10 */ f32 a0;
    /* 0x14 */ f32 a1;
    /* 0x18 */ f32 a2;
    /* 0x1C */ f32 k0;
    /* 0x20 */ f32 k1;
    /* 0x24 */ f32 k2;
    /* 0x28 */ f32 posX;
    /* 0x2C */ f32 posY;
    /* 0x30 */ f32 posZ;
    /* 0x34 */ f32 dirX;
    /* 0x38 */ f32 dirY;
    /* 0x3C */ f32 dirZ;
} GXLightObj;
typedef struct _GXFifoObj {
    /* 0x00 */ void* base;
    /* 0x04 */ void* end;
    /* 0x08 */ u32 size;
    /* 0x0C */ u32 high_wtrmark;
    /* 0x10 */ u32 low_wtrmark;
    /* 0x14 */ void* read_ptr;
    /* 0x18 */ void* write_ptr;
    /* 0x1C */ s32 rw_dst;
    /* 0x20 */ u8 fifo_wrap;
    /* 0x21 */ u8 cpu_fifo_ready;
    /* 0x22 */ u8 gp_fifo_ready;
    /* 0x23 */ u8 field_0x23[93];
} GXFifoObj;
typedef struct _GXTexRegion {
    u32 unk0;      // _00
    u32 unk4;      // _04
    u32 unk8;      // _08
    u8 unkC;       // _0C
    u8 unkD;       // _0D
} GXTexRegion;
typedef struct _GXTlutRegion {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ GXTlutObj tlutObj;
} GXTlutRegion;
typedef enum _GXTexFmt {
    // Intensities (I) and RGB/RGBA.
    GX_TF_I4 = 0x0,      // 4-bit I
    GX_TF_I8 = 0x1,      // 8-bit I
    GX_TF_IA4 = 0x2,     // 8-bit I + alpha (4+4).
    GX_TF_IA8 = 0x3,     // 16-bit I + alpha (8+8).
    GX_TF_RGB565 = 0x4,  // 16-bit RGB.
    GX_TF_RGB5A3 = 0x5,  // MSB=1, RGB555 (opaque). MSB=0, RGBA4443 (transparent).
    GX_TF_RGBA8 = 0x6,   // 32-bit RGB.
    GX_TF_CI14 = 0x9,
    GX_TF_CMPR = 0xE,  // Compressed 4-bit texel.

    // Z-texture format.
    GX_TF_Z8 = 0x11,     // Unsigned 8-bit Z. For texture copies, specify the upper 8 bits of Z.
    GX_TF_Z16 = 0x13,    // Unsigned 16-bit Z. For texture copies, specify the upper 16 bits of Z.
    GX_TF_Z24X8 = 0x16,  // Unsigned 24-bit (32-bit texture) Z. For texture copies, copy the 24-bit
                         // Z and 0xff.

    // Copy-texture format.
    GX_CTF_R4 = 0x20,   // 4-bit red. For copying 4 bits from red.
    GX_CTF_RA4 = 0x22,  // 4-bit red + 4-bit alpha. For copying 4 bits from red, 4 bits from alpha.
    GX_CTF_RA8 = 0x23,  // 8-bit red + 8-bit alpha. For copying 8 bits from red, 8 bits from alpha.
    GX_CTF_YUVA8 = 0x26,  // 8-bit YUV + alpha. For copying 8 bits from YUV, 8 bits from alpha.
    GX_CTF_A8 = 0x26,     // 8-bit alpha. For copying 8 bits from alpha.
    GX_CTF_R8 = 0x27,     // 8-bit red. For copying 8 bits from red.
    GX_CTF_G8 = 0x28,     // 8-bit green. For copying 8 bits from green.
    GX_CTF_B8 = 0x29,     // 8-bit blue. For copying 8 bits from blue.
    GX_CTF_RG8 = 0x2A,    // 8-bit red +8-bit green. For copying 8 bits from red, 8 bits from green.
    GX_CTF_GB8 = 0x2B,  // 8-bit green +8-bit blue. For copying 8 bits from green, 8 bits from blue.

    // Copy-Z-texture format.
    GX_CTF_Z4 = 0x30,    // 4-bit Z. For copying the 4 upper bits from Z.
    GX_CTF_Z8M = 0x39,   // 8-bit Z (median byte). For copying the middle 8 bits of Z.
    GX_CTF_Z8L = 0x3A,   // 8-bit Z (lower byte). For copying the lower 8 bits of Z.
    GX_CTF_Z16L = 0x3C,  // 16-bit Z (lower portion). For copying the lower 16 bits of Z.
} GXTexFmt;
typedef enum _GXTexCacheSize {
    /* 0x0 */ GX_TEXCACHE_32K,
    /* 0x1 */ GX_TEXCACHE_128K,
    /* 0x2 */ GX_TEXCACHE_512K,
    /* 0x3 */ GX_TEXCACHE_NONE,
} GXTexCacheSize;
typedef enum _GXTlutSize {
    /* 0x001 */ GX_TLUT_16 = 1,
    /* 0x002 */ GX_TLUT_32 = 2,
    /* 0x004 */ GX_TLUT_64 = 4,
    /* 0x008 */ GX_TLUT_128 = 8,
    /* 0x010 */ GX_TLUT_256 = 16,
    /* 0x020 */ GX_TLUT_512 = 32,
    /* 0x040 */ GX_TLUT_1K = 64,
    /* 0x080 */ GX_TLUT_2K = 128,
    /* 0x100 */ GX_TLUT_4K = 256,
    /* 0x200 */ GX_TLUT_8K = 512,
    /* 0x400 */ GX_TLUT_16K = 1024,
} GXTlutSize;
typedef union PPCWGPipe { u8 u8; s8 s8; u32 u32; s32 s32; } PPCWGPipe;
extern BOOL fn_801C0D3C(void);
extern BOOL fn_801C0D64(BOOL level);
extern void GXInitFifoLimits(GXFifoObj* fifo, u32 hi, u32 lo);
extern void GXInitFifoPtrs(GXFifoObj* fifo, void* readPtr, void* writePtr);

/* GXInvalidateVtxCache — zeldaret/tww src/dolphin/gx/GXAttr.c CC0-1.0. */
void GXInvalidateVtxCache(void) {
    (*(volatile PPCWGPipe*)0xCC008000).u8 = 0x48;
}

/* GXInitFifoLimits — zeldaret/tww src/dolphin/gx/GXFifo.c CC0-1.0. */
void GXInitFifoLimits(GXFifoObj* fifo, u32 hi_watermark, u32 lo_watermark) {
    fifo->high_wtrmark = hi_watermark;
    fifo->low_wtrmark = lo_watermark;
}

/* GXInitFifoBase — zeldaret/tww src/dolphin/gx/GXFifo.c CC0-1.0. */
void GXInitFifoBase(GXFifoObj* fifo, void* base, u32 size) {
    fifo->base = base;
    fifo->end = (void*)((u32)base + size - 4);
    fifo->size = size;
    fifo->rw_dst = 0;
    GXInitFifoLimits(fifo, size - 0x4000, ((size / 2) & ~(32-1)));
    GXInitFifoPtrs(fifo, base, base);
}

/* GXInitFifoPtrs — zeldaret/tww src/dolphin/gx/GXFifo.c CC0-1.0. */
void GXInitFifoPtrs(GXFifoObj* fifo, void* readPtr, void* writePtr) {
    int interrupts = fn_801C0D3C();
    fifo->read_ptr = readPtr;
    fifo->write_ptr = writePtr;
    fifo->rw_dst = (u32)writePtr - (u32)readPtr;
    if (fifo->rw_dst < 0) {
        fifo->rw_dst += fifo->size;
    }
    fn_801C0D64(interrupts);
}

/* GXInitLightAttn — zeldaret/tww src/dolphin/gx/GXLight.c CC0-1.0. */
void GXInitLightAttn(GXLightObj* obj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    obj->a0 = a0;
    obj->a1 = a1;
    obj->a2 = a2;
    obj->k0 = k0;
    obj->k1 = k1;
    obj->k2 = k2;
}

/* GXInitLightPos — zeldaret/tww src/dolphin/gx/GXLight.c CC0-1.0. */
void GXInitLightPos(GXLightObj* obj, f32 x, f32 y, f32 z) {
    obj->posX = x;
    obj->posY = y;
    obj->posZ = z;
}

/* GXInitLightDir — zeldaret/tww src/dolphin/gx/GXLight.c CC0-1.0. */
void GXInitLightDir(GXLightObj* obj, f32 x, f32 y, f32 z) {
    obj->dirX = -x;
    obj->dirY = -y;
    obj->dirZ = -z;
}

/* GXInitLightColor — zeldaret/tww src/dolphin/gx/GXLight.c CC0-1.0. */
void GXInitLightColor(GXLightObj* obj, GXColor color) {
    *(u32*)&obj->color = *(u32*)&color;
}

/* GXGetTexObjFmt — zeldaret/tww src/dolphin/gx/GXTexture.c CC0-1.0. */
GXTexFmt GXGetTexObjFmt(const GXTexObj* obj) {
    return obj->texture_format;
}

/* GXInitTexCacheRegion — zeldaret/tww src/dolphin/gx/GXTexture.c CC0-1.0. */
void GXInitTexCacheRegion(GXTexRegion* region, GXBool is32bMIPmap, u32 memEven,
                          GXTexCacheSize sizeEven, u32 memOdd, GXTexCacheSize sizeOdd) {
    GXTexRegion* internal = (GXTexRegion*)region;
    u32 reg;
    switch (sizeEven) {
    case 0:
        reg = 3;
        break;
    case 1:
        reg = 4;
        break;
    case 2:
        reg = 5;
        break;
    }
    internal->unk0 = 0;
    (internal->unk0) = (internal->unk0 & ~(((1 << ((31 -17 +1))) - 1) << (31 - (17) - ((31 -17 +1)) + 1))) | ((int)(memEven >> 5) << (31 - (17) - ((31 -17 +1)) + 1));
    (internal->unk0) = (internal->unk0 & ~(((1 << ((16 -14 +1))) - 1) << (31 - (14) - ((16 -14 +1)) + 1))) | ((int)(reg) << (31 - (14) - ((16 -14 +1)) + 1));
    (internal->unk0) = (internal->unk0 & ~(((1 << ((13 -11 +1))) - 1) << (31 - (11) - ((13 -11 +1)) + 1))) | ((int)(reg) << (31 - (11) - ((13 -11 +1)) + 1));
    (internal->unk0) = (internal->unk0 & ~(((1 << ((10 -10 +1))) - 1) << (31 - (10) - ((10 -10 +1)) + 1))) | ((int)(0) << (31 - (10) - ((10 -10 +1)) + 1));
    switch (sizeOdd) {
    case 0:
        reg = 3;
        break;
    case 1:
        reg = 4;
        break;
    case 2:
        reg = 5;
        break;
    case 3:
        reg = 0;
        break;
    }
    internal->unk4 = 0;
    (internal->unk4) = (internal->unk4 & ~(((1 << ((31 -17 +1))) - 1) << (31 - (17) - ((31 -17 +1)) + 1))) | ((int)(memOdd >> 5) << (31 - (17) - ((31 -17 +1)) + 1));
    (internal->unk4) = (internal->unk4 & ~(((1 << ((16 -14 +1))) - 1) << (31 - (14) - ((16 -14 +1)) + 1))) | ((int)(reg) << (31 - (14) - ((16 -14 +1)) + 1));
    (internal->unk4) = (internal->unk4 & ~(((1 << ((13 -11 +1))) - 1) << (31 - (11) - ((13 -11 +1)) + 1))) | ((int)(reg) << (31 - (11) - ((13 -11 +1)) + 1));
    internal->unkC = is32bMIPmap;
    internal->unkD = 1;
}

/* GXInitTlutRegion — zeldaret/tww src/dolphin/gx/GXTexture.c CC0-1.0. */
void GXInitTlutRegion(GXTlutRegion* region, u32 memAddr, GXTlutSize tlutSize) {
    GXTlutRegion* internal = (GXTlutRegion*)region;
    internal->unk0 = 0;
    (internal->unk0) = (internal->unk0 & ~(((1 << ((31 -22 +1))) - 1) << (31 - (22) - ((31 -22 +1)) + 1))) | ((int)((memAddr - 0x80000) >> 9) << (31 - (22) - ((31 -22 +1)) + 1));
    (internal->unk0) = (internal->unk0 & ~(((1 << ((21 -11 +1))) - 1) << (31 - (11) - ((21 -11 +1)) + 1))) | ((int)(tlutSize) << (31 - (11) - ((21 -11 +1)) + 1));
    (internal->unk0) = (internal->unk0 & ~(((1 << ((7 -0 +1))) - 1) << (31 - (0) - ((7 -0 +1)) + 1))) | ((int)(0x65) << (31 - (0) - ((7 -0 +1)) + 1));
}

/* __GXSetTmemConfig — zeldaret/tww src/dolphin/gx/GXTexture.c CC0-1.0. */
void __GXSetTmemConfig(u32 config) {
    switch (config) {
    case 1:
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x8c0d8000);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x900dc000);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x8d0d8800);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x910dc800);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x8e0d9000);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x920dd000);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x8f0d9800);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x930dd800);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xac0da000);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xb00de000);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xad0da800);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xb10de800);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xae0db000);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xb20df000);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xaf0db800);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xb30df800);
        break;
    case 0:
    default:
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x8c0d8000);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x900dc000);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x8d0d8400);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x910dc400);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x8e0d8800);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x920dc800);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x8f0d8c00);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0x930dcc00);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xac0d9000);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xb00dd000);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xad0d9400);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xb10dd400);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xae0d9800);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xb20dd800);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xaf0d9c00);
        (*(volatile PPCWGPipe*)0xCC008000).s8 = 0x61; (*(volatile PPCWGPipe*)0xCC008000).s32 = (0xb30ddc00);
        break;
    }
}
