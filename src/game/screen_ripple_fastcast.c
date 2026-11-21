#include "include_asm.h"

typedef unsigned char u8;

typedef unsigned int u32;

typedef struct Vector { float x,y,z; } Vector;

typedef struct RippleState {
    u32 flags;
    Vector origin;
    u8 pad10[0xC4-0x10];
    u8 *texture;
    u8 padC8[4];
    u8 width;
    u8 padCD[0x21A0-0xCD];
    u8 texture_storage[64 * 64 * 2];
    u8 pad41A0[0x8000];
    float grid0[4096];
    float grid1[4096];
    u8 pad141A0[0x4000];
    float *current;
} RippleState;

typedef struct ActorPrefix {
    u8 pad0[0x60]; Vector position;
    u8 pad6C[0x84-0x6C]; u8 *model;
} ActorPrefix;

extern RippleState *lbl_80338248;

extern u8 *lbl_803381B0;

extern ActorPrefix lbl_802C6280;

extern void fn_8019D768(float *, float *);

extern void fn_8019D8A4(float *);

extern float func_801B5D1C(float);

typedef struct EffectContext {
    u8 padA9C[0xA9C]; u32 active[1],previous[1];
} EffectContext;

extern const float lbl_8020DDA0[];

void fn_801AA158(int index)
{
    const float pi = 3.1415927f;
    Vector position, origin, projected;
    float *source, *destination;
    short y,x;
    RippleState *base = lbl_80338248;
    base->width = 64;
    base->texture = base->texture_storage;
    if (((((EffectContext *)lbl_803381B0)->active[index>>5] ^
         ((EffectContext *)lbl_803381B0)->previous[index>>5]) &
         ((EffectContext *)lbl_803381B0)->active[index>>5]) &
         (0x80000000U >> (index&31))) {
        short sx, sy;
        if (lbl_80338248->flags & 1) {
            origin = lbl_80338248->origin;
        } else {
            position = lbl_802C6280.position;
            position.y += *(float *)(lbl_802C6280.model+0x64);
            projected = position;
            fn_8019D768(&projected.x, &origin.x);
        }
        fn_8019D8A4(&origin.x);
        sx = origin.x * (1.0f/512.0f) * lbl_80338248->width;
        sy = origin.y * (1.0f/512.0f) * lbl_80338248->width;
        lbl_80338248->current[sy*lbl_80338248->width+sx] = 180.0f;
    }
    if (lbl_80338248->current == lbl_80338248->grid0) {
        lbl_80338248->current=lbl_80338248->grid1;
        source=lbl_80338248->grid0;
        destination=lbl_80338248->grid1;
    } else {
        lbl_80338248->current=lbl_80338248->grid0;
        source=lbl_80338248->grid1;
        destination=lbl_80338248->grid0;
    }
    for (y=0; y<lbl_80338248->width; ++y) {
        for (x=0; x<lbl_80338248->width; ++x) {
            float sum=0.0f;
            if (y-1>=0) sum += source[(y-1)*lbl_80338248->width+x];
            if (y+1<lbl_80338248->width) sum += source[(y+1)*lbl_80338248->width+x];
            if (x-1>=0) sum += source[y*lbl_80338248->width+x-1];
            if (x+1<lbl_80338248->width) sum += source[y*lbl_80338248->width+x+1];
            sum = sum*lbl_8020DDA0[0]-destination[y*lbl_80338248->width+x];
            sum = sum * 99.0f;
            sum = sum / 100.0f;
            if (__builtin_fabs(sum)<=0.5) sum*=lbl_8020DDA0[0];
            destination[y*lbl_80338248->width+x]=sum;
        }
    }
    /* Hardware fast-cast setup. GQR2..5 select unsigned 8/16 and signed
     * 8/16-bit conversions at scale zero. r3 is the scratch register. */
    asm volatile("li 3,4\n\toris 3,3,4\n\tmtspr 914,3\n\t"
                 "li 3,5\n\toris 3,3,5\n\tmtspr 915,3\n\t"
                 "li 3,6\n\toris 3,3,6\n\tmtspr 916,3\n\t"
                 "li 3,7\n\toris 3,3,7\n\tmtspr 917,3" ::: "r3");
    for(y=0;y<lbl_80338248->width;++y) {
        for(x=0;x<lbl_80338248->width;++x) {
            short tile_x=x/4,sub_x=x%4;
            int tile_offset_x = sub_x+tile_x*16;
            short tile_y=y/4,sub_y=y%4;
            int tile_y_scaled=tile_y*4;
            int offset;
            float f;
            u8 quantized;
            offset=tile_offset_x+sub_y*4;
            /* Empty lifetime constraint; emits no machine instruction.
             * Removing it changes scalar tile-index scheduling. */
            asm("" : "+r"(sub_y));
            offset += tile_y_scaled*lbl_80338248->width;
            f=func_801B5D1C(lbl_80338248->current[y*lbl_80338248->width+x]*pi/180.0f)*128.0f+128.0f;
            /* One unsigned byte through GQR2; the explicit memory output
             * describes the store to the C compiler. */
            asm volatile("psq_st %1,0(%2),1,2" : "=m"(quantized) : "f"(f),"b"(&quantized));
            lbl_80338248->texture[offset*2]=quantized;
            lbl_80338248->texture[offset*2+1]=quantized;
        }
    }
}
