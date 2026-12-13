#include "include_asm.h"

extern unsigned char *lbl_80338248;

extern void fn_801A9BEC(int effect_index, void *source, void *destination, int half_size);

extern void fn_801A94E0(void);

extern void fn_801A9614(int, int, int, int, int, int);

extern void fn_801A9AE4(int, int, int, int, int, int, int, int);

extern void fn_800E2288(void);

typedef struct ScreenEffect610 {
    unsigned char pad0[0xc4];
    void *texture_data;
    unsigned char padc8[4];
    unsigned char texture_size;
    unsigned char padcd[0x21a0 - 0xcd];
    unsigned char buffer[64 * 64 * 2];
} ScreenEffect610;

void fn_801AA610(int effect_index)
{
    ScreenEffect610 *base = (ScreenEffect610 *)lbl_80338248;
    base->texture_size = 64;
    base->texture_data = base->buffer;
    fn_801A9BEC(4, lbl_80338248 + 0x4c, (void *)0x805c8000, 0);
    fn_801A94E0();
    fn_801A9614(3, -1, 1, 0, 1, 16);
    fn_801A9AE4(0, 0, 512, 448, 0, 0, 256, 256);
    fn_800E2288();
}

void fn_801AA6A4(int index)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_8019D630(void);
    extern void fn_8019D768(float *, float *);
    extern void fn_8019D8A4(float *);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    struct Vector { float x, y, z; };
    struct Player {
        unsigned char pad0[0x60];
        struct Vector position;
        unsigned char pad6c[0x84 - 0x6c];
        unsigned char *model;
    };
    struct Particle {
        short x, y, alpha;
        unsigned char pad6[6];
        struct Vector velocity;
        float matrix[12];
        unsigned char pad48[4];
    };
    struct State {
        unsigned int flags;
        struct Vector origin;
        unsigned char pad10[0xd0 - 0x10];
        signed char mode, previous;
        short fieldd2, extra;
        unsigned char padd6[0x181a4 - 0xd6];
        struct Particle particles[256];
        unsigned char pad1cda4[0x395a4 - 0x1cda4];
        struct Particle sparks[256];
    };
    struct Context {
        unsigned char pad[0xa9c];
        unsigned int active[1], prior[1];
    };
    struct Vector origin, direction;
    short i, count;
    unsigned char distance;
    struct Particle *p;

    if (((struct State *)lbl_80338248)->flags & 1) {
        origin = ((struct State *)lbl_80338248)->origin;
    } else {
        struct Vector position = ((struct Player *)lbl_802C6280)->position;
        struct Vector projected;
        position.y += *(float *)(((struct Player *)lbl_802C6280)->model + 0x64);
        projected = position;
        fn_8019D768(&projected.x, &origin.x);
    }
    fn_8019D8A4(&origin.x);
    direction.x = 20.0f;
    direction.y = 0.0f;
    direction.z = 0.0f;
    for (i = 0; i < (((struct State *)lbl_80338248)->mode + 1) * 30; ++i) {
        if (i >= 256) break;
        p = &((struct State *)lbl_80338248)->particles[i];
        if ((unsigned short)p->x > 512 || p->y < 0 || p->y > 448 ||
            ((struct State *)lbl_80338248)->previous != ((struct State *)lbl_80338248)->mode ||
            ((((struct Context *)lbl_803381B0)->active[index >> 5] ^
              ((struct Context *)lbl_803381B0)->prior[index >> 5]) &
             ((struct Context *)lbl_803381B0)->active[index >> 5] &
             (0x80000000U >> (index & 31)))) {
            p->alpha = 0;
            fn_801C85D8(p->matrix, 'z', (float)((fn_8019D630() * 2) % 360) * 3.1415927f / 180.0f);
            fn_801C8A50(p->matrix, &direction.x, &p->velocity.x);
            distance = (unsigned int)fn_8019D630() % 10;
            p->x = origin.x + p->velocity.x * distance;
            p->y = origin.y + p->velocity.y * distance;
        }
        p->x += p->velocity.x;
        p->y += p->velocity.y;
        p->alpha += 32;
        if (p->alpha > 176) p->alpha = 176;
    }
    direction.x = 20.0f;
    direction.y = 0.0f;
    direction.z = 0.0f;
    if (((struct State *)lbl_80338248)->extra != 0)
        count = ((struct State *)lbl_80338248)->mode * 30 + 286;
    else
        count = (((struct State *)lbl_80338248)->mode + 1) * 30;
    if (((struct Context *)lbl_803381B0)->active[0] & 0x800000)
        count /= 2;
    for (i = 0; i < count; ++i) {
        if (i >= 256) break;
        p = &((struct State *)lbl_80338248)->sparks[i];
        fn_801C85D8(p->matrix, 'z', (float)((fn_8019D630() * 2) % 360) * 3.1415927f / 180.0f);
        fn_801C8A50(p->matrix, &direction.x, &p->velocity.x);
        distance = (unsigned int)fn_8019D630() % 30 + 5;
        p->x = origin.x + p->velocity.x * distance;
        p->y = origin.y + p->velocity.y * distance;
    }
}

void fn_801AABAC(int effect_index)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8019D768(float *, float *);
    extern void fn_8019D8A4(float *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801E9158(int, int, int, int, unsigned char);
    extern void fn_801EA754(int, int, unsigned short);
    extern const float lbl_8020DDFC[], lbl_8020DE00[];
    struct Vector { float x, y, z; };
    struct Player {
        unsigned char pad0[0x60];
        struct Vector position;
        unsigned char pad6c[0x84 - 0x6c];
        unsigned char *model;
    };
    struct Particle {
        short x, y, alpha;
        unsigned char pad6[6];
        struct Vector velocity;
        float matrix[12];
        unsigned char pad48[4];
    };
    struct State {
        unsigned int flags;
        struct Vector origin;
        unsigned char pad10[0xd0 - 0x10];
        signed char mode, previous;
        short direction, extra;
        unsigned char padd6[0x181a4 - 0xd6];
        struct Particle particles[256];
    };
    struct Context {
        unsigned char pad[0xa70];
        unsigned int flags;
        unsigned char pada74[0xa9c - 0xa74];
        unsigned int active;
    };
    struct Port { float scalar; };
    union UPort { float scalar; unsigned int word; };
    struct ColorPort { unsigned int word; };
    float offsets[4][3], texture_offsets[4][3];
    float vertices[4][3], texcoords[4][3];
    struct Vector position, origin;
    float dx, dy;
    unsigned int alpha;
    int mask;
    short left, top, right, bottom, u0, v0, u1, v1;
    short i, j;
    unsigned int color;
    struct Particle *p;
    volatile struct Port *fifo;

    if (((struct State *)lbl_80338248)->previous != ((struct State *)lbl_80338248)->mode &&
        !(((struct Context *)lbl_803381B0)->flags & 0x08000000))
        fn_800E28FC(0x14000000, -192, 0, 20, 0);
    if (((struct State *)lbl_80338248)->flags & 1) {
        origin = ((struct State *)lbl_80338248)->origin;
    } else {
        struct Vector projected;
        position = ((struct Player *)lbl_802C6280)->position;
        position.y += *(float *)(((struct Player *)lbl_802C6280)->model + 0x64);
        projected = position;
        fn_8019D768(&projected.x, &origin.x);
    }
    fn_8019D8A4(&origin.x);
    dx = origin.x / 512.0f * 10.0f;
    dy = origin.y / 448.0f * 10.0f;
    mask = -256;
    fn_801A94E0();
    alpha = ((struct State *)lbl_80338248)->mode * 16 + 176;
    if (alpha > 255) alpha = 255;
    if (((struct Context *)lbl_803381B0)->active & 0x00c00000) alpha = 16;
    fn_801A9614(0, alpha | mask, 4, 5, 0, 0);
    left = top = 0; right = 512; bottom = 448;
    u0 = (left + dx) * 256.0f / 512.0f;
    v0 = (top + dy) * 256.0f / 448.0f;
    u1 = (right - (10.0f - dx)) * 256.0f / 512.0f;
    v1 = (bottom - (10.0f - dy)) * 256.0f / 448.0f;
    fn_801A9AE4(left, top, right, bottom, u0, v0, u1, v1);
    fn_801A9614(0, 0, 4, 5, 0, 1);
    fn_801E9158(0, 9, 1, 4, 0);
    fn_801E9158(0, 11, 1, 5, 0);
    fn_801E9158(0, 13, 1, 4, 0);
    offsets[0][0] = 0.0f;
    offsets[0][1] = -20.0f;
    offsets[0][2] = 0.0f;
    offsets[1][0] = 0.0f;
    offsets[1][1] = 20.0f;
    offsets[1][2] = 0.0f;
    offsets[2][0] = lbl_8020DDFC[0];
    offsets[2][1] = -20.0f;
    offsets[2][2] = 0.0f;
    offsets[3][0] = lbl_8020DDFC[0];
    offsets[3][1] = 20.0f;
    offsets[3][2] = 0.0f;
    texture_offsets[0][0] = 0.0f;
    texture_offsets[0][1] = 0.0f;
    texture_offsets[0][2] = 0.0f;
    texture_offsets[1][0] = 0.0f;
    texture_offsets[1][1] = 0.0f;
    texture_offsets[1][2] = 0.0f;
    texture_offsets[2][0] = -lbl_8020DDFC[0] / lbl_8020DE00[0];
    texture_offsets[2][1] = 0.0f;
    texture_offsets[2][2] = 0.0f;
    texture_offsets[3][0] = -lbl_8020DDFC[0] / lbl_8020DE00[0];
    texture_offsets[3][1] = 0.0f;
    texture_offsets[3][2] = 0.0f;
    for (i = 0; i < (((struct State *)lbl_80338248)->mode + 1) * 30; ++i) {
        if (i >= 256) break;
        p = &((struct State *)lbl_80338248)->particles[i];
        for (j = 0; j < 4; ++j) {
            fn_801C8A50(p->matrix, offsets[j], vertices[j]);
            fn_801C8A50(p->matrix, texture_offsets[j], texcoords[j]);
            fifo = (void *)0xcc010000;
            vertices[j][0] += p->x;
            vertices[j][1] += p->y;
            texcoords[j][0] = (texcoords[j][0] + vertices[j][0]) / 512.0f;
            texcoords[j][1] = (texcoords[j][1] + vertices[j][1]) / 448.0f;
        }
        alpha = color = p->alpha;
        fn_801EA754(0x98, 0, 6);
        mask = -256;
        {

            float p1x, p1y, t0x, t0y, t1x, t1y, t3x, t3y;
            register float t2x asm("fr2"), t2y asm("fr3"), p3x asm("fr4"), p3y asm("fr5");
            register float p0x asm("fr0"), p0y asm("fr11");
            register float p2x asm("fr31");
            register float p2y asm("fr1");
            p0x = vertices[0][0];
            p0y = vertices[0][1];
            *(volatile float *)(fifo - 0x2000) = p0x;
            *(volatile float *)(fifo - 0x2000) = p0y;
            *(volatile float *)(fifo - 0x2000) = 0.0f;
            t0x = texcoords[0][0];
            ((volatile struct ColorPort *)fifo)[-0x2000].word = (color >> 2) | mask;
            t0y = texcoords[0][1];
            *(volatile float *)(fifo - 0x2000) = t0x;
            p1x = vertices[1][0];
            *(volatile float *)(fifo - 0x2000) = t0y;
            p1y = vertices[1][1];
            *(volatile float *)(fifo - 0x2000) = p1x;
            *(volatile float *)(fifo - 0x2000) = p1y;
            *(volatile float *)(fifo - 0x2000) = 0.0f;
            t1x = texcoords[1][0];
            p2x = vertices[2][0];
            ((volatile struct ColorPort *)fifo)[-0x2000].word = (color >> 2) | mask;
            t1y = texcoords[1][1];
            p2y = vertices[2][1];
            *(volatile float *)(fifo - 0x2000) = t1x;
            *(volatile float *)(fifo - 0x2000) = t1y;
            *(volatile float *)(fifo - 0x2000) = (p2x - p0x) * 0.25f + p0x;
            t2x = texcoords[2][0];
            *(volatile float *)(fifo - 0x2000) = (p2y - p0y) * 0.25f + p0y;
            t2y = texcoords[2][1];
            *(volatile float *)(fifo - 0x2000) = 0.0f;
            p3x = vertices[3][0];
            ((volatile struct ColorPort *)fifo)[-0x2000].word = color | mask;
            p3y = vertices[3][1];
            {
                register float middle_u asm("fr0") = (t2x - t0x) * 0.25f + t0x;
                *(volatile float *)(fifo - 0x2000) = middle_u;
            }
            *(volatile float *)(fifo - 0x2000) = (t2y - t0y) * 0.25f + t0y;
            *(volatile float *)(fifo - 0x2000) = (p3x - p1x) * 0.25f + p1x;
            *(volatile float *)(fifo - 0x2000) = (p3y - p1y) * 0.25f + p1y;
            t3x = texcoords[3][0];
            t3y = texcoords[3][1];
            *(volatile float *)(fifo - 0x2000) = 0.0f;
            ((volatile struct ColorPort *)fifo)[-0x2000].word = color | mask;
            ((volatile union UPort *)fifo)[-0x2000].scalar = (t3x - t1x) * 0.25f + t1x;
            {
                register float mid asm("fr13") = (t3y - t1y) * 0.25f + t1y;
                /* Retain the call-free result/FIFO scheduling dependency. */
                asm("" : "+f"(mid) : "m"(*(volatile float *)(fifo - 0x2000)));
                *(volatile float *)(fifo - 0x2000) = mid;
            }
            *(volatile float *)(fifo - 0x2000) = p2x;
            *(volatile float *)(fifo - 0x2000) = p2y;
            *(volatile float *)(fifo - 0x2000) = 0.0f;
            ((volatile struct ColorPort *)fifo)[-0x2000].word = (color >> 1) | mask;
            *(volatile float *)(fifo - 0x2000) = t2x;
            *(volatile float *)(fifo - 0x2000) = t2y;
            *(volatile float *)(fifo - 0x2000) = p3x;
            *(volatile float *)(fifo - 0x2000) = p3y;
            *(volatile float *)(fifo - 0x2000) = 0.0f;
            ((volatile struct ColorPort *)fifo)[-0x2000].word = (color >> 1) | mask;
            *(volatile float *)(fifo - 0x2000) = t3x;
            *(volatile float *)(fifo - 0x2000) = t3y;
        }
    }
    if (((struct State *)lbl_80338248)->extra != 0) {
        dx = origin.x / 512.0f * 80.0f;
        dy = origin.y / 448.0f * 80.0f;
        mask = -256;
        fn_801A94E0();
        alpha = ((struct State *)lbl_80338248)->extra * 255 / 16;
        fn_801A9614(0, alpha | mask, 4, 5, 0, 0);
        left = top = 0; right = 512; bottom = 448;
        u0 = (left + ((struct State *)lbl_80338248)->direction * dx) * 256.0f / 512.0f;
        v0 = (top + ((struct State *)lbl_80338248)->direction * dy) * 256.0f / 448.0f;
        u1 = (right - ((struct State *)lbl_80338248)->direction * (80.0f - dx)) * 256.0f / 512.0f;
        v1 = (bottom - ((struct State *)lbl_80338248)->direction * (80.0f - dy)) * 256.0f / 448.0f;
        fn_801A9AE4(left, top, right, bottom, u0, v0, u1, v1);
    }
}

void fn_801AB364(int effect_index)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019D768(float *, float *);
    extern void fn_8019D8A4(float *);
    extern void fn_801E9158(int, int, int, int, unsigned char);
    extern void fn_801EA754(int, int, unsigned short);
    extern void fn_801C8A50(float *, float *, float *);
    struct Vec { float x, y, z; };
    struct Camera { unsigned char pad[0x60]; struct Vec position; unsigned char pad6c[0x84-0x6c]; unsigned char *object; };
    extern unsigned char lbl_802C6280[];
    struct Particle { short x, y; unsigned char pad[0x18-4]; float matrix[12]; unsigned char tail[4]; };
    struct Fifo { unsigned char pad[0x8000]; float data; };
    struct ColorFifo { unsigned char pad[0x8000]; unsigned int data; };
    struct Vec vertices[4];
    struct Vec output[4];
    struct Vec position;
    struct Vec projected;
    struct Vec temporary;
    short i, j, count;
    unsigned int alpha;
    int mask;
    if (*(unsigned int *)lbl_80338248 & 1) {
        projected = *(struct Vec *)(lbl_80338248 + 4);
    } else {
        position = ((struct Camera *)lbl_802C6280)->position;
        position.y += *(float *)(((struct Camera *)lbl_802C6280)->object + 0x64);
        temporary = position;
        fn_8019D768((float *)&temporary, (float *)&projected);
    }
    fn_8019D8A4((float *)&projected);
    fn_801A94E0();
    fn_801A9614(4, 0, 4, 5, 0, 3);
    fn_801E9158(0, 9, 1, 4, 0);
    fn_801E9158(0, 11, 1, 5, 0);
    vertices[0].x = 0.0f;
    vertices[0].y = -1.0f;
    vertices[0].z = 0.0f;
    vertices[1].x = 0.0f;
    vertices[1].y = 1.0f;
    vertices[1].z = 0.0f;
    vertices[2].x = 400.0f;
    vertices[2].y = -((signed char)lbl_80338248[0xd0] * 2 + 8);
    vertices[2].z = 0.0f;
    vertices[3].x = 400.0f;
    vertices[3].y = (signed char)lbl_80338248[0xd0] * 2 + 8;
    vertices[3].z = 0.0f;
    if (*(short *)(lbl_80338248 + 0xd4))
        count = (signed char)lbl_80338248[0xd0] * 30 + 286;
    else
        count = ((signed char)lbl_80338248[0xd0] + 1) * 30;
    if (*(unsigned int *)(lbl_803381B0 + 0xa9c) & 0x800000)
        count /= 2;
    for (i = 0; i < count && i <= 255; ++i) {
        {
        struct Particle *p = (struct Particle *)(lbl_80338248 + 0x395a4 + i * 0x4c);
        for (j = 0; j <= 3; ++j) {
            {
                unsigned int fifo_base = 0xcc010000;
                struct Particle *particle = p;
                /* Keep the FIFO-base and particle lifetimes paired before the call. */
                asm("" : : "r"(fifo_base), "r"(particle));
            }
            fn_801C8A50(p->matrix, (float *)&vertices[j], (float *)&output[j]);
            output[j].x += p->x;
            output[j].y += p->y;
        }
        mask = -256;
        alpha = 128;
        if (*(short *)(lbl_80338248 + 0xd4))
            alpha = 255;
        fn_801EA754(0x98, 0, 4);
        {
            float x0 = output[0].x, y0 = output[0].y;
            float x, y;
            ((volatile struct Fifo *)0xcc000000)->data = x0;
            ((volatile struct Fifo *)0xcc000000)->data = y0;
            ((volatile struct Fifo *)0xcc000000)->data = 0.0f;
            x = output[1].x;
            ((volatile struct ColorFifo *)0xcc000000)->data = (alpha >> 2) | mask;
            y = output[1].y;
            ((volatile struct Fifo *)0xcc000000)->data = x;
            ((volatile struct Fifo *)0xcc000000)->data = y;
            ((volatile struct Fifo *)0xcc000000)->data = 0.0f;
            x = output[2].x;
            ((volatile struct ColorFifo *)0xcc000000)->data = (alpha >> 2) | mask;
            y = output[2].y;
            ((volatile struct Fifo *)0xcc000000)->data = x;
            ((volatile struct Fifo *)0xcc000000)->data = y;
            ((volatile struct Fifo *)0xcc000000)->data = 0.0f;
            x = output[3].x;
            ((volatile struct ColorFifo *)0xcc000000)->data = alpha | mask;
            y = output[3].y;
            ((volatile struct Fifo *)0xcc000000)->data = x;
            ((volatile struct Fifo *)0xcc000000)->data = y;
            ((volatile struct Fifo *)0xcc000000)->data = 0.0f;
            ((volatile struct ColorFifo *)0xcc000000)->data = alpha | mask;
        }
        }
    }
}

void fn_801AB704(int index)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8019D630(void);
    struct Context {
        unsigned char pad[0xa9c];
        unsigned int active[1], prior[1];
        unsigned char padaa4[0x1bf4 - 0xaa4];
        unsigned char direction;
    };
    struct Strip { short x, y, direction; unsigned char pad[0x4c - 6]; };
    struct State {
        unsigned char pad[0xd6];
        signed char mode, previous_mode;
        short direction, alpha;
        unsigned char paddc[0x1cda4 - 0xdc];
        struct Strip strips[256], strips2[256], strips3[256];
    };
    short i, spawn;
    int reset, direction;
    struct Strip *strip;
    for (i = 0; i < 60; ++i) {
        if (i >= 256)
            break;
        strip = &((struct State *)lbl_80338248)->strips[i];
        reset = 0;
        if (strip->direction == 0) {
            spawn = fn_8019D630() * 2 + 712;
            direction = 1;
            if (strip->x < -200)
                reset = 1;
        } else {
            spawn = -(fn_8019D630() * 2 + 200);
            direction = -1;
            if (strip->x > 712)
                reset = 1;
        }
        if (reset ||
            ((((struct Context *)lbl_803381B0)->active[index >> 5] ^
              ((struct Context *)lbl_803381B0)->prior[index >> 5]) &
             ((struct Context *)lbl_803381B0)->active[index >> 5] &
             (0x80000000U >> (index & 31)))) {
            strip->x = spawn;
            strip->y = (signed char)fn_8019D630() * 2 + 224;
            strip->direction = ((struct Context *)lbl_803381B0)->direction;
        }
        strip->x -= direction * 50 * 1.4f;
    }
    for (i = 0; i < 60; ++i) {
        if (i >= 256)
            break;
        strip = &((struct State *)lbl_80338248)->strips2[i];
        reset = 0;
        if (strip->direction == 0) {
            spawn = fn_8019D630() * 2 + 912;
            direction = 1;
            if (strip->x < -200)
                reset = 1;
        } else {
            spawn = -(fn_8019D630() * 2 + 400);
            direction = -1;
            if (strip->x > 712)
                reset = 1;
        }
        if (reset ||
            ((struct State *)lbl_80338248)->previous_mode !=
                ((struct State *)lbl_80338248)->mode ||
            ((((struct Context *)lbl_803381B0)->active[index >> 5] ^
              ((struct Context *)lbl_803381B0)->prior[index >> 5]) &
             ((struct Context *)lbl_803381B0)->active[index >> 5] &
             (0x80000000U >> (index & 31)))) {
            strip->x = spawn;
            strip->y = (signed char)fn_8019D630() * 2 + 224;
            strip->direction = ((struct Context *)lbl_803381B0)->direction;
        }
        strip->x -= direction * 30 * 1.4f;
    }
    if (((((struct State *)lbl_80338248)->mode == 0 &&
          ((struct State *)lbl_80338248)->direction == -1) ||
         (((struct State *)lbl_80338248)->mode == 2 &&
          ((struct State *)lbl_80338248)->direction == 1)) &&
        ((struct State *)lbl_80338248)->alpha != 0) {
        for (i = 0; i < 20; ++i) {
            if (i >= 256)
                break;
            strip = &((struct State *)lbl_80338248)->strips3[i];
            reset = 0;
            if (strip->direction == 0) {
                direction = 1;
                if (strip->x < -200)
                    reset = 1;
            } else {
                direction = -1;
                if (strip->x > 712)
                    reset = 1;
            }
            if (reset ||
                ((struct State *)lbl_80338248)->previous_mode !=
                    ((struct State *)lbl_80338248)->mode ||
                ((((struct Context *)lbl_803381B0)->active[index >> 5] ^
                  ((struct Context *)lbl_803381B0)->prior[index >> 5]) &
                 ((struct Context *)lbl_803381B0)->active[index >> 5] &
                 (0x80000000U >> (index & 31)))) {
                strip->x = (signed char)fn_8019D630() * 4 + 256;
                strip->y = (signed char)fn_8019D630() * 2 + 224;
                strip->direction = ((struct Context *)lbl_803381B0)->direction;
            }
            strip->x -= direction * 30 * 1.4f;
        }
    }
}

void fn_801ABBA4(int index)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_801EA754(int, int, unsigned short);
    struct Context {
        unsigned char pad[0xa70];
        unsigned int flags;
        unsigned char pada74[0xa9c - 0xa74];
        unsigned int active[1], prior[1];
        unsigned char padaa4[0x1bf4 - 0xaa4];
        unsigned char direction;
    };
    struct Strip { short x, y, direction; unsigned char pad[0x4c - 6]; };
    struct State {
        unsigned char pad[0xd6];
        signed char mode;
        unsigned char padd7;
        short direction, alpha;
        unsigned char paddc[0x1cda4 - 0xdc];
        struct Strip strips[256];
    };
    struct Fifo {
        unsigned char pad[0x8000];
        union { unsigned short half; unsigned int word; } data;
    };
    struct Context *context = (struct Context *)lbl_803381B0;
    short i;
    volatile struct Fifo *fifo = (void *)0xcc000000;
    struct Port { union { unsigned short half; unsigned int word; } data; };
    short x0, y0, x1, y1, s0, t0, s1, t1;
    int inset0, inset1;
    if ((context->active[index >> 5] & ~context->prior[index >> 5]) &
        (0x80000000U >> (index & 31))) {
        if (!(context->flags & 0x08000000))
            fn_800E28FC(0x14000000, -192, 0, 30, 0);
    }
    fn_801A94E0();
    fn_801A9614(0, -128, 4, 5, 0, 0);
    if (((struct Context *)lbl_803381B0)->direction == 0) {
        s0 = 2;
        s1 = 258;
    } else {
        s0 = -2;
        s1 = 253;
    }
    fn_801A9AE4(0, 0, 512, 448, s0, 0, s1, 256);
    fn_801A9614(2, 0, 4, 5, 0, 1);
    i = 0;
    {
        /* Both FIFO views address 0xcc008000. Port is four bytes wide;
         * -0x2000 ports is the signed -0x8000-byte offset from the bank end. */
        volatile struct Port *fifo_end = (void *)0xcc010000;
        for (; i < 60; ++i) {
            if (i >= 256)
                break;
            {
                struct Strip *strip = &((struct State *)lbl_80338248)->strips[i];
                if (strip->direction == 0) {
                    inset0 = 10;
                    inset1 = 0;
                } else {
                    inset0 = 0;
                    inset1 = 10;
                }
                x0 = strip->x - 200;
                y0 = strip->y - 20;
                x1 = strip->x + 200;
                y1 = strip->y + 20;
                s0 = (x0 + inset0) / 2;
                t0 = (y0 << 8) / 448;
                s1 = (x1 - inset1) / 2;
                t1 = (y1 << 8) / 448;
                fn_801EA754(0x98, 0, 6);
                fifo->data.half = x0;
                fifo->data.half = y0;
                fifo->data.half = 0;
                fifo->data.word = 0x1010102c;
                fifo->data.half = s0;
                fifo->data.half = t0;
                fifo->data.half = x0;
                fifo->data.half = y1;
                fifo->data.half = 0;
                fifo->data.word = 0x1010102c;
                fifo->data.half = s0;
                fifo->data.half = t1;
                {
                    short middle_x = x0 + (x1 - x0) / 4;
                    fifo_end[-0x2000].data.half = middle_x;
                    fifo_end[-0x2000].data.half = y0;
                    fifo_end[-0x2000].data.half = 0;
                    fifo_end[-0x2000].data.word = 0x101010b0;
                    {
                        short middle_s = s0 + (s1 - s0) / 4;
                        short right_x = x0 + (x1 - x0);
                        short right_s = s0 + (s1 - s0);
                        fifo_end[-0x2000].data.half = middle_s;
                        fifo_end[-0x2000].data.half = t0;
                        fifo_end[-0x2000].data.half = middle_x;
                        fifo_end[-0x2000].data.half = y1;
                        fifo_end[-0x2000].data.half = 0;
                        fifo_end[-0x2000].data.word = 0x101010b0;
                        fifo_end[-0x2000].data.half = middle_s;
                        fifo_end[-0x2000].data.half = t1;
                        fifo_end[-0x2000].data.half = right_x;
                        fifo_end[-0x2000].data.half = y0;
                        fifo_end[-0x2000].data.half = 0;
                        fifo_end[-0x2000].data.word = 0x10101058;
                        fifo_end[-0x2000].data.half = right_s;
                        fifo_end[-0x2000].data.half = t0;
                        fifo_end[-0x2000].data.half = right_x;
                        fifo_end[-0x2000].data.half = y1;
                        fifo_end[-0x2000].data.half = 0;
                        fifo_end[-0x2000].data.word = 0x10101058;
                        fifo_end[-0x2000].data.half = right_s;
                        fifo_end[-0x2000].data.half = t1;
                    }
                }
            }
        }
    }
    {
        if (((((struct State *)lbl_80338248)->mode == 0 &&
              ((struct State *)lbl_80338248)->direction == -1) ||
             (((struct State *)lbl_80338248)->mode == 2 &&
              ((struct State *)lbl_80338248)->direction == 1)) &&
            ((struct State *)lbl_80338248)->alpha != 0) {
            if (((struct Context *)lbl_803381B0)->direction == 0) {
                inset0 = 10;
                inset1 = 0;
            } else {
                inset0 = 0;
                inset1 = 10;
            }
            fn_801A94E0();
            {
                int mask = -256;
                fn_801A9614(0, (((struct State *)lbl_80338248)->alpha << 3) | mask, 4, 5, 0, 0);
            }
            fn_801A9AE4(0, 0, 512, 448, inset0 / 2, 0, (512 - inset1) / 2, 256);
        }
    }
}

void fn_801ABF58(void)
{
    extern void fn_801E9158(int, int, int, int, unsigned char);
    extern void fn_801EA754(int, int, unsigned short);
    struct Strip { short x, y; unsigned char pad[0x4c - 4]; };
    struct State {
        unsigned char pad[0xd6];
        signed char mode;
        unsigned char padd7;
        short direction, alpha;
        unsigned char paddc[0x219a4 - 0xdc];
        struct Strip strips[256];
    };
    /* Four-byte FIFO views keep the signed offset from 0xcc010000. */
    struct Port { float scalar; };
    struct ColorPort { unsigned int word; };
    float vertices[4][3];
    float offsets[4][3];
    struct Strip *strip;
    short i, j;

    fn_801A94E0();
    fn_801A9614(4, 0, 4, 5, 0, 3);
    fn_801E9158(0, 9, 1, 4, 0);
    fn_801E9158(0, 11, 1, 5, 0);
    offsets[0][0] = -200.0f;
    offsets[0][1] = 0.0f;
    offsets[0][2] = 0.0f;
    offsets[1][0] = 0.0f;
    offsets[1][1] = 2.0f;
    offsets[1][2] = 0.0f;
    offsets[2][0] = 0.0f;
    offsets[2][1] = -2.0f;
    offsets[2][2] = 0.0f;
    offsets[3][0] = 200.0f;
    offsets[3][1] = 0.0f;
    offsets[3][2] = 0.0f;
    for (i = 0; i < 60; ++i) {
        if (i >= 256) break;
        {
            j = 0;
            strip = &((struct State *)lbl_80338248)->strips[i];
            for (; j < 4; ++j) {
                vertices[j][0] = offsets[j][0] + strip->x;
                vertices[j][1] = offsets[j][1] + strip->y;
            }
        }
        {
            volatile struct Port *fifo = (void *)0xcc010000;
            float x, y;
            fn_801EA754(0x98, 0, 4);
            x = vertices[0][0];
            y = vertices[0][1];
            fifo[-0x2000].scalar = x;
            fifo[-0x2000].scalar = y;
            fifo[-0x2000].scalar = 0.0f;
            /* Prefetch the next x before finishing this vertex color. */
            x = vertices[1][0];
            ((volatile struct ColorPort *)fifo)[-0x2000].word = -240;
            y = vertices[1][1];
            fifo[-0x2000].scalar = x;
            fifo[-0x2000].scalar = y;
            fifo[-0x2000].scalar = 0.0f;
            x = vertices[2][0];
            ((volatile struct ColorPort *)fifo)[-0x2000].word = -192;
            y = vertices[2][1];
            fifo[-0x2000].scalar = x;
            fifo[-0x2000].scalar = y;
            fifo[-0x2000].scalar = 0.0f;
            x = vertices[3][0];
            ((volatile struct ColorPort *)fifo)[-0x2000].word = -192;
            y = vertices[3][1];
            fifo[-0x2000].scalar = x;
            fifo[-0x2000].scalar = y;
            fifo[-0x2000].scalar = 0.0f;
            ((volatile struct ColorPort *)fifo)[-0x2000].word = -240;
        }
    }
    offsets[0][0] = -400.0f;
    offsets[0][1] = 0.0f;
    offsets[0][2] = 0.0f;
    offsets[1][0] = 0.0f;
    offsets[1][1] = 4.0f;
    offsets[1][2] = 0.0f;
    offsets[2][0] = 0.0f;
    offsets[2][1] = -4.0f;
    offsets[2][2] = 0.0f;
    offsets[3][0] = 400.0f;
    offsets[3][1] = 0.0f;
    offsets[3][2] = 0.0f;
    if (((((struct State *)lbl_80338248)->mode == 0 &&
          ((struct State *)lbl_80338248)->direction == -1) ||
         (((struct State *)lbl_80338248)->mode == 2 &&
          ((struct State *)lbl_80338248)->direction == 1)) &&
        ((struct State *)lbl_80338248)->alpha != 0) {
        for (i = 0; i < 20; ++i) {
            if (i >= 256) break;
            {
                j = 0;
                strip = (struct Strip *)(lbl_80338248 + 0x265a4) + i;
                for (; j < 4; ++j) {
                    vertices[j][0] = offsets[j][0] + strip->x;
                    vertices[j][1] = offsets[j][1] + strip->y;
                }
            }
            {
                volatile struct Port *fifo = (void *)0xcc010000;
                float x, y;
                fn_801EA754(0x98, 0, 4);
                x = vertices[0][0];
                y = vertices[0][1];
                fifo[-0x2000].scalar = x;
                fifo[-0x2000].scalar = y;
                fifo[-0x2000].scalar = 0.0f;
                x = vertices[1][0];
                ((volatile struct ColorPort *)fifo)[-0x2000].word = -204;
                y = vertices[1][1];
                fifo[-0x2000].scalar = x;
                fifo[-0x2000].scalar = y;
                fifo[-0x2000].scalar = 0.0f;
                x = vertices[2][0];
                ((volatile struct ColorPort *)fifo)[-0x2000].word = -48;
                y = vertices[2][1];
                fifo[-0x2000].scalar = x;
                fifo[-0x2000].scalar = y;
                fifo[-0x2000].scalar = 0.0f;
                x = vertices[3][0];
                ((volatile struct ColorPort *)fifo)[-0x2000].word = -48;
                y = vertices[3][1];
                fifo[-0x2000].scalar = x;
                fifo[-0x2000].scalar = y;
                fifo[-0x2000].scalar = 0.0f;
                ((volatile struct ColorPort *)fifo)[-0x2000].word = -204;
            }
        }
    }
}

void fn_801AC350(int index)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8019D630(void);
    struct Context {
        unsigned char pad[0xa9c];
        unsigned int active[1];
        unsigned int prior[1];
    };
    struct Context *context = (struct Context *)lbl_803381B0;
    unsigned char *base;
    if ((context->active[index >> 5] & ~context->prior[index >> 5]) &
        (0x80000000U >> (index & 31))) {
        unsigned char *reset = lbl_80338248;
        *(short *)(reset + 0xe6) = 0;
        *(short *)(reset + 0xe2) = 100;
        *(short *)(reset + 0xe4) = 80;
        *(short *)(reset + 0xe8) = 0;
    }
    {
        unsigned char *timer = lbl_80338248;
        if (*(short *)(timer + 0xe6) & 0x8000) {
            int value = (fn_8019D630() >> 1) & 255;
            unsigned char *random_base = lbl_80338248;
            *(short *)(random_base + 0xe6) = value;
            *(short *)(random_base + 0xe8) ^= 1;
        } else {
            *(short *)(timer + 0xe6) -= 1 + *(short *)(timer + 0xe8);
        }
    }
    base = lbl_80338248;
    if (*(short *)(base + 0xe8)) {
        *(short *)(base + 0xe2) += 3;
        *(short *)(base + 0xe4) -= 2;
    } else {
        *(short *)(base + 0xe2) += 2;
        *(short *)(base + 0xe4) -= 1;
    }
}

extern void fn_801AD060(int);

void fn_801AC43C(int index)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_801E9158(int, int, int, int, unsigned char);
    extern void fn_801EA754(int, int, unsigned short);
    extern float lbl_8024A5DC[];
    struct Context {
        unsigned char pad[0xa70];
        unsigned int flags;
        unsigned char pada74[0xa9c - 0xa74];
        unsigned int active[1], prior[1];
    };
    struct Port { float scalar; };
    struct Context *context = (struct Context *)lbl_803381B0;
    float x[4], y[4], u[4], v[4];
    short row, col;
    short phase;
    if ((context->active[index >> 5] & ~context->prior[index >> 5]) &
        (0x80000000U >> (index & 31))) {
        if (!(context->flags & 0x08000000))
            fn_800E28FC(0x14000000, 0x8080ff40, 0, 30, 0);
    }
    fn_801A94E0();
    fn_801A9614(0, 0xd0d0ffd0, 4, 5, 0, 0);
    fn_801E9158(0, 9, 1, 4, 0);
    fn_801E9158(0, 13, 1, 4, 0);
    for (row = 0; row < 10; ++row) {
        for (col = 0; col < 10; ++col) {
            float left = (float)col * 512.0f / 10.0f;
            float right = (float)(col + 1) * 512.0f / 10.0f;
            float top = (float)row * 448.0f / 10.0f;
            float bottom = (float)(row + 1) * 448.0f / 10.0f;
            phase = *(short *)(lbl_80338248 + 0xe2) / 10;
            x[0] = left + lbl_8024A5DC[(unsigned char)(phase + row * 10)] * 10.0f;
            phase = *(short *)(lbl_80338248 + 0xe4) / 10;
            y[0] = top + lbl_8024A5DC[(unsigned char)(phase + row * 10)] * 10.0f;
            phase = *(short *)(lbl_80338248 + 0xe2) / 10;
            x[1] = right + lbl_8024A5DC[(unsigned char)(phase + row * 10)] * 10.0f;
            phase = *(short *)(lbl_80338248 + 0xe4) / 10;
            y[1] = top + lbl_8024A5DC[(unsigned char)(phase + row * 10)] * 10.0f;
            phase = *(short *)(lbl_80338248 + 0xe2) / 10;
            x[2] = left + lbl_8024A5DC[(unsigned char)(phase + (row + 1) * 10)] * 10.0f;
            phase = *(short *)(lbl_80338248 + 0xe4) / 10;
            y[2] = bottom + lbl_8024A5DC[(unsigned char)(phase + (row + 1) * 10)] * 10.0f;
            phase = *(short *)(lbl_80338248 + 0xe2) / 10;
            x[3] = right + lbl_8024A5DC[(unsigned char)(phase + (row + 1) * 10)] * 10.0f;
            phase = *(short *)(lbl_80338248 + 0xe4) / 10;
            y[3] = bottom + lbl_8024A5DC[(unsigned char)(phase + (row + 1) * 10)] * 10.0f;
            if (col == 0) { x[0] = 0.0f; x[2] = 0.0f; }
            if (col == 9) { x[1] = 512.0f; x[3] = 512.0f; }
            if (row == 0) { y[0] = 0.0f; y[1] = 0.0f; }
            if (row == 9) { y[2] = 448.0f; y[3] = 448.0f; }
            u[0] = (float)col / 10.0f;
            u[1] = (float)(col + 1) / 10.0f;
            u[2] = (float)col / 10.0f;
            u[3] = (float)(col + 1) / 10.0f;
            v[0] = (float)row / 10.0f;
            v[1] = (float)row / 10.0f;
            v[2] = (float)(row + 1) / 10.0f;
            v[3] = (float)(row + 1) / 10.0f;
            {
                volatile struct Port *fifo = (void *)0xcc010000;
                /* Call-free FIFO snapshots retain the observed FPR lifetimes. */
                register float nx asm("fr11");
                double py;
                double pu;
                double pv;
                float pxfirst;
                double pyfirst;
                register float pufirst asm("fr13");
                double pvfirst;
                fn_801EA754(0x98, 0, 4);
                pxfirst = x[0];
                pyfirst = y[0];
                fifo[-0x2000].scalar = pxfirst;
                fifo[-0x2000].scalar = pyfirst;
                pufirst = u[0];
                fifo[-0x2000].scalar = 0.0f;
                pvfirst = v[0];
                fifo[-0x2000].scalar = pufirst;
                nx = x[1];
                fifo[-0x2000].scalar = pvfirst;
                py = y[1];
                fifo[-0x2000].scalar = nx;
                fifo[-0x2000].scalar = py;
                pu = u[1];
                fifo[-0x2000].scalar = 0.0f;
                pv = v[1];
                fifo[-0x2000].scalar = pu;
                nx = x[2];
                fifo[-0x2000].scalar = pv;
                py = y[2];
                fifo[-0x2000].scalar = nx;
                fifo[-0x2000].scalar = py;
                pu = u[2];
                fifo[-0x2000].scalar = 0.0f;
                pv = v[2];
                fifo[-0x2000].scalar = pu;
                nx = x[3];
                fifo[-0x2000].scalar = pv;
                py = y[3];
                fifo[-0x2000].scalar = nx;
                fifo[-0x2000].scalar = py;
                {
                    register float lastv asm("fr0") = v[3];
                    register float lastu asm("fr13") = u[3];
                    fifo[-0x2000].scalar = 0.0f;
                    fifo[-0x2000].scalar = lastu;
                    fifo[-0x2000].scalar = lastv;
                }
            }
        }
    }
    fn_801AD060(4);
    fn_800E2288();
}

void fn_801AC8E0(void)
{
    extern void fn_801C8398(void *);
    extern void fn_801C86F8(void *, float, float, float);
    extern void fn_801C872C(float *, float, float, float);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C83C4(float *, float *, float *);
    extern void fn_800EA148(float *);
    extern void fn_801EE11C(float *, int, int);
    extern void fn_801AD060(int);
    float temporary[12];
    float matrix[12];

    fn_801A94E0();
    fn_801A9614(0, -48, 4, 5, 0, 0);
    fn_801C8398(matrix);
    fn_801C86F8(temporary, -0.5f, -0.5f, 0.0f);
    fn_801C83C4(temporary, matrix, matrix);
    fn_801C872C(temporary, 1.01f, 1.01f, 0.0f);
    fn_801C83C4(temporary, matrix, matrix);
    fn_801C85D8(temporary, 'z', 0.34906587f);
    fn_801C83C4(temporary, matrix, matrix);
    fn_801C86F8(temporary, 0.5f, 0.5f, 0.0f);
    fn_801C83C4(temporary, matrix, matrix);
    fn_800EA148(matrix);
    fn_801EE11C(matrix, 30, 1);
    fn_801A9AE4(0, 0, 512, 448, 0, 0, 256, 256);
    fn_801AD060(4);
}

void fn_801ACA14(int index)
{
    extern unsigned char *lbl_803381B0;
    extern float func_801B5900(float);
    extern void fn_801E9158(int, int, int, int, unsigned char);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801EA754(int, int, unsigned short);
    struct Context {
        unsigned char pad[0xa98];
        unsigned int enabled[1], active[1], prior[1];
    };
    struct Port { float scalar; };
    struct ColorPort { unsigned int word; };
    float inner[6], outer[6], uv0[6], uv1[6];
    float position[4][3], texcoord[4][3];
    float matrix[12];
    float center[3];
    struct Context *context = (struct Context *)lbl_803381B0;
    short radius;
    int i, j;
    int mask;
    if ((context->active[index >> 5] & ~context->prior[index >> 5]) &
        (0x80000000U >> (index & 31)))
        *(short *)(lbl_80338248 + 0xec) = 0;
    *(short *)(lbl_80338248 + 0xec) += 20;
    radius = func_801B5900(115712.0f);
    if (*(short *)(lbl_80338248 + 0xec) > radius) {
        ((struct Context *)lbl_803381B0)->enabled[index >> 5] &= ~(0x80000000U >> (index & 31));
    } else {
        fn_801A94E0();
        fn_801A9614(0, 0, 4, 5, 0, 1);
        fn_801E9158(0, 9, 1, 4, 0);
        fn_801E9158(0, 11, 1, 5, 0);
        fn_801E9158(0, 13, 1, 4, 0);
        inner[0] = *(short *)(lbl_80338248 + 0xec);
        inner[1] = 0.0f;
        inner[2] = 0.0f;
        outer[0] = *(short *)(lbl_80338248 + 0xec) + radius;
        outer[1] = 0.0f;
        outer[2] = 0.0f;
        uv0[0] = 0.0f;
        uv0[1] = 0.0f;
        uv0[2] = 0.0f;
        uv1[0] = -(outer[0] - inner[0]) / 6.0f;
        uv1[1] = 0.0f;
        uv1[2] = 0.0f;
        if (*(unsigned int *)lbl_80338248 & 1) {
            center[0] = *(float *)(lbl_80338248 + 4);
            center[1] = *(float *)(lbl_80338248 + 8);
        } else {
            center[0] = 256.0f;
            center[1] = 224.0f;
        }
        { float *t2; float *p1; float *p2; float *p3; float *t1; p2 = position[2]; t2 = texcoord[2]; p1 = position[1]; p3 = position[3]; t1 = texcoord[1]; for (i = 0; i <= 35; ++i) {
            fn_801C85D8(matrix, 'z', (float)(i * 10) * 3.1415927f / 180.0f);
            fn_801C8A50(matrix, inner, position[0]);
            fn_801C8A50(matrix, outer, p2);
            fn_801C8A50(matrix, uv0, texcoord[0]);
            fn_801C8A50(matrix, uv1, t2);
            fn_801C85D8(matrix, 'z', (float)((i + 1) * 10) * 3.1415927f / 180.0f);
            fn_801C8A50(matrix, inner, p1);
            fn_801C8A50(matrix, outer, p3);
            fn_801C8A50(matrix, uv0, t1);
            fn_801C8A50(matrix, uv1, texcoord[3]);
            for (j = 0; j != 4; j++) {
                position[j][0] += center[0];
                position[j][1] += center[1];
                texcoord[j][0] = (texcoord[j][0] + position[j][0]) * 0.001953125f;
                texcoord[j][1] = (texcoord[j][1] + position[j][1]) / 448.0f;
            }
            {
                volatile struct Port *fifo = (void *)0xcc010000;
                fn_801EA754(0x98, 0, 6);
                {
                register float y3 asm("fr5");
                float y0;
                register float u0 asm("fr11");
                register float v0 asm("fr10");
                register float x1 asm("fr9");
                register float y1 asm("fr8");
                register float u1 asm("fr7");
                register float v1 asm("fr6");
                float x2;
                float y2;
                float u2;
                float v2;
                float x3;
                float x0;
                float u3;
                float v3;
                mask = -256;
                x0 = position[0][0];
                y0 = position[0][1];
                fifo[-0x2000].scalar = x0;
                fifo[-0x2000].scalar = y0;
                fifo[-0x2000].scalar = 0.0f;
                u0 = texcoord[0][0];
                ((volatile struct ColorPort *)fifo)[-0x2000].word = -193;
                v0 = texcoord[0][1];
                fifo[-0x2000].scalar = u0;
                x1 = position[1][0];
                fifo[-0x2000].scalar = v0;
                y1 = position[1][1];
                fifo[-0x2000].scalar = x1;
                fifo[-0x2000].scalar = y1;
                fifo[-0x2000].scalar = 0.0f;
                u1 = texcoord[1][0];
                x2 = position[2][0];
                ((volatile struct ColorPort *)fifo)[-0x2000].word = -193;
                v1 = texcoord[1][1];
                y2 = position[2][1];
                fifo[-0x2000].scalar = u1;
                fifo[-0x2000].scalar = v1;
                fifo[-0x2000].scalar = (x2 - x0) * 0.25f + x0;
                u2 = texcoord[2][0];
                fifo[-0x2000].scalar = (y2 - y0) * 0.25f + y0;
                v2 = texcoord[2][1];
                fifo[-0x2000].scalar = 0.0f;
                x3 = position[3][0];
                ((volatile struct ColorPort *)fifo)[-0x2000].word = -1;
                y3 = position[3][1];
                /* The original position x0 is dead; reuse its FPR for U. */
                x0 = u2 - u0;
                x0 = x0 * 0.25f + u0;
                fifo[-0x2000].scalar = x0;
                fifo[-0x2000].scalar = (v2 - v0) * 0.25f + v0;
                fifo[-0x2000].scalar = (x3 - x1) * 0.25f + x1;
                fifo[-0x2000].scalar = (y3 - y1) * 0.25f + y1;
                u3 = texcoord[3][0];
                v3 = texcoord[3][1];
                fifo[-0x2000].scalar = 0.0f;
                ((volatile struct ColorPort *)fifo)[-0x2000].word = -1;
                fifo[-0x2000].scalar = (u3 - u1) * 0.25f + u1;
                fifo[-0x2000].scalar = (v3 - v1) * 0.25f + v1;
                fifo[-0x2000].scalar = x2;
                fifo[-0x2000].scalar = y2;
                fifo[-0x2000].scalar = 0.0f;
                ((volatile struct ColorPort *)fifo)[-0x2000].word = -1;
                fifo[-0x2000].scalar = u2;
                fifo[-0x2000].scalar = v2;
                fifo[-0x2000].scalar = x3;
                fifo[-0x2000].scalar = y3;
                fifo[-0x2000].scalar = 0.0f;
                ((volatile struct ColorPort *)fifo)[-0x2000].word = -1;
                fifo[-0x2000].scalar = u3;
                fifo[-0x2000].scalar = v3;
                }
            }
        } }
        fn_801A9BEC(4, lbl_80338248 + 0x4c, (void *)0x805c8000, 0);
        fn_801A94E0();
        fn_801A9614(0, (64 - ((*(short *)(lbl_80338248 + 0xec) << 6) / radius)) | mask, 4, 5, 1, 0);
        fn_801A9AE4(2, 2, 514, 450, 0, 0, 256, 256);
        fn_801A9AE4(-2, 2, 510, 450, 0, 0, 256, 256);
        fn_801A9AE4(2, -2, 514, 446, 0, 0, 256, 256);
        fn_801A9AE4(-2, -2, 510, 446, 0, 0, 256, 256);
        fn_800E2288();
    }
}

extern void fn_801AD060(int count);

void fn_801AD03C(void)
{
    fn_801AD060(4);
}

void fn_801AD060(int count)
{
    fn_801A9BEC(4, lbl_80338248 + 0x4c, (void *)0x805c8000, 0);
    fn_801A94E0();
    fn_801A9614(0, -192, 4, 5, 1, 0);
    fn_801A9AE4(2, 2, 514, 450, 0, 0, 256, 256);
    if (count > 1) {
        fn_801A9AE4(2, 2, 510, 450, 0, 0, 256, 256);
        if (count > 2) {
            fn_801A9AE4(2, -2, 514, 446, 0, 0, 256, 256);
            if (count > 3) {
                fn_801A9AE4(-2, -2, 510, 446, 0, 0, 256, 256);
                fn_800E2288();
            }
        }
    }
}

void fn_801AD170(int index)
{
    extern unsigned char *lbl_803381B0;
    extern double func_801B5398(double);
    struct Context {
        unsigned char pad[0xa9c];
        unsigned int active[1];
        unsigned int prior[1];
    };
    struct State {
        unsigned char pad0[0xc4];
        unsigned char *texture;
        unsigned char padc8[4];
        unsigned char size;
        unsigned char padcd[0x41a0 - 0xcd];
        unsigned char buffer[16 * 16 * 2];
        unsigned char pad43a0[0x3e1b2 - 0x43a0];
        short phase[16][16];
    };
    struct State *base = (struct State *)lbl_80338248;
    struct Context *context;
    int x, y;
    int offset;
    unsigned int active;

    base->size = 16;
    base->texture = base->buffer;
    context = (struct Context *)lbl_803381B0;
    active = context->active[index >> 5];
    if ((active & ~context->prior[index >> 5]) &
        (0x80000000U >> (index & 31))) {
        for (x = 0; x < ((struct State *)lbl_80338248)->size; ++x)
            for (y = 0; y < ((struct State *)lbl_80338248)->size; ++y)
                ((struct State *)lbl_80338248)->phase[x][y] = x * 360 / ((struct State *)lbl_80338248)->size;
    }
    for (x = 0; x < ((struct State *)lbl_80338248)->size; ++x) {
        for (y = 0; y < ((struct State *)lbl_80338248)->size; ++y) {
            offset = ((y % 4) + (y / 4) * 16 + (x % 4) * 4 +
                      ((x / 4) << 2) * ((struct State *)lbl_80338248)->size) * 2;
            {
                unsigned char *texture = ((struct State *)lbl_80338248)->texture;
                *(unsigned char *)(offset + (unsigned int)texture) =
                    (int)(func_801B5398((float)((struct State *)lbl_80338248)->phase[x][y] *
                                       3.1415927f / 180.0f) * 40.0 + 128.0);
            }
        }
    }
    for (x = 0; x < ((struct State *)lbl_80338248)->size; ++x) {
        for (y = 0; y < ((struct State *)lbl_80338248)->size; ++y) {
            ((struct State *)lbl_80338248)->phase[x][y] += 4;
            if (((struct State *)lbl_80338248)->phase[x][y] > 360)
                ((struct State *)lbl_80338248)->phase[x][y] -= 360;
        }
    }
    fn_801A9BEC(4, lbl_80338248 + 0x4c, (void *)0x805c8000, 0);
    fn_801A94E0();
    fn_801A9614(0, -1, 4, 5, 1, 16);
    fn_801A9AE4(0, 0, 512, 448, 0, 0, 256, 256);
}

void fn_801AD494(int index)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_8019D630(void);
    extern void fn_801E9158(int, int, int, int, unsigned char);
    extern void fn_801EA754(int, int, unsigned short);
    struct Fifo {
        unsigned char pad[0x8000];
        float data;
    };
    struct Context {
        unsigned char pad[0xa98];
        unsigned int enabled[1];
        unsigned int active[1];
        unsigned int prior[1];
    };
    struct Context *context = (struct Context *)lbl_803381B0;
    unsigned char *base;
    short y;
    float offset, left, right, fy, v, one, height;
    if ((context->active[index >> 5] & ~context->prior[index >> 5]) &
        (0x80000000U >> (index & 31))) {
        *(short *)(lbl_80338248 + 0xfa) = 60;
        fn_800E28FC(0x14000000, -192, 0, 30, 0);
    }
    base = lbl_80338248;
    if (*(short *)(base + 0xfa) <= 0) {
        ((struct Context *)lbl_803381B0)->enabled[index >> 5] &=
            ~(0x80000000U >> (index & 31));
    } else {
        --*(short *)(base + 0xfa);
        fn_801A9BEC(4, base + 0x4c, (void *)0x805c8000, 0);
        fn_801A94E0();
        fn_801A9614(3, -1, 4, 5, 1, 0);
        fn_801E9158(0, 9, 1, 4, 0);
        fn_801E9158(0, 13, 1, 4, 0);
        for (y = 0; y < 448; ++y) {
            if ((unsigned char)((unsigned int)fn_8019D630() % 60) >
                *(short *)(lbl_80338248 + 0xfa))
                offset = 0.0f;
            else
                offset = (signed char)fn_8019D630() %
                    (*(short *)(lbl_80338248 + 0xfa) * 4);
            one = 1.0f;
            height = 448.0f;
            left = offset + 0.0f;
            right = offset + 512.0f;
            fy = y;
            v = fy / height;
            fn_801EA754(0xa8, 0, 2);
            ((volatile struct Fifo *)0xcc000000)->data = left;
            ((volatile struct Fifo *)0xcc000000)->data = fy;
            ((volatile struct Fifo *)0xcc000000)->data = 0.0f;
            ((volatile struct Fifo *)0xcc000000)->data = 0.0f;
            ((volatile struct Fifo *)0xcc000000)->data = v;
            ((volatile struct Fifo *)0xcc000000)->data = right;
            ((volatile struct Fifo *)0xcc000000)->data = fy;
            ((volatile struct Fifo *)0xcc000000)->data = 0.0f;
            ((volatile struct Fifo *)0xcc000000)->data = one;
            ((volatile struct Fifo *)0xcc000000)->data = v;
        }
        fn_800E2288();
    }
}

void fn_801AD708(int index)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8019D630(void);
    extern void fn_801EA754(int, int, unsigned short);
    extern float lbl_8024A5DC[];

    struct Context {
        unsigned char pad[0xa98];
        unsigned int enabled[1], active[1], prior[1];
    };
    struct State { unsigned char pad[0x3e1a4]; short phases[8]; };
    struct Fifo { unsigned char pad[0x8000]; unsigned short data; };
    unsigned char *base;
    short i;
    int left0, left1, right0, right1;
    int y0, y1, v0, v1;
    int next;
    float time;
    int zero;
    int one;
    unsigned int active;

    fn_801A9BEC(4, lbl_80338248 + 0x4c, (void *)0x805c8000, 0);
    active = ((struct Context *)lbl_803381B0)->active[index >> 5];
    if (active & ~((struct Context *)lbl_803381B0)->prior[index >> 5] & (0x80000000U >> (index & 31))) {
        for (i = 0; i <= 6; ++i) {
            int random = fn_8019D630();
            struct State *state = (struct State *)lbl_80338248;
            state->phases[i] = random;
        }
        *(short *)(lbl_80338248 + 0xfc) = 20;
    }
    base = lbl_80338248;
    if (*(short *)(base + 0xfc) <= 0) {
        ((struct Context *)lbl_803381B0)->enabled[index >> 5] &=
            ~(0x80000000U >> (index & 31));
    } else {
        --*(short *)(base + 0xfc);
        fn_801A94E0();
        fn_801A9614(3, -1, 4, 5, 1, 0);
        for (i = 0; i <= 6; ++i) {
            struct State *state = (struct State *)lbl_80338248;
            state->phases[i] += 10;
            if (state->phases[i] > 255)
                state->phases[i] -= 256;
        }
        for (i = 0; i <= 6; ++i) {
            struct State *state = (struct State *)lbl_80338248;
            next = i + 1;
            y0 = i * 64;
            y1 = next * 64;
            time = *(short *)(lbl_80338248 + 0xfc);
            zero = 0;
            one = 256;
            left0 = lbl_8024A5DC[state->phases[i]] * time * 3.0f;
            left1 = lbl_8024A5DC[state->phases[next]] * time * 3.0f;
            right0 = left0 + 512;
            right1 = left1 + 512;
            if (left0 > 0) left0 = 0;
            if (left1 > 0) left1 = 0;
            if (right0 < 512) right0 = 512;
            if (right1 < 512) right1 = 512;
            v0 = (i << 14) / 448;
            v1 = (next << 14) / 448;
            fn_801EA754(0x98, 0, 4);
            {
                short x0 = left0, x1 = right0, x2 = left1, x3 = right1;
                short row0 = y0, row1 = y1, tex0 = v0, tex1 = v1;
                ((volatile struct Fifo *)0xcc000000)->data = x0;
                ((volatile struct Fifo *)0xcc000000)->data = row0;
                ((volatile struct Fifo *)0xcc000000)->data = zero;
                ((volatile struct Fifo *)0xcc000000)->data = zero;
                ((volatile struct Fifo *)0xcc000000)->data = tex0;
                ((volatile struct Fifo *)0xcc000000)->data = x1;
                ((volatile struct Fifo *)0xcc000000)->data = row0;
                ((volatile struct Fifo *)0xcc000000)->data = zero;
                ((volatile struct Fifo *)0xcc000000)->data = one;
                ((volatile struct Fifo *)0xcc000000)->data = tex0;
                ((volatile struct Fifo *)0xcc000000)->data = x2;
                ((volatile struct Fifo *)0xcc000000)->data = row1;
                ((volatile struct Fifo *)0xcc000000)->data = zero;
                ((volatile struct Fifo *)0xcc000000)->data = zero;
                ((volatile struct Fifo *)0xcc000000)->data = tex1;
                ((volatile struct Fifo *)0xcc000000)->data = x3;
                ((volatile struct Fifo *)0xcc000000)->data = row1;
                ((volatile struct Fifo *)0xcc000000)->data = zero;
                ((volatile struct Fifo *)0xcc000000)->data = one;
                ((volatile struct Fifo *)0xcc000000)->data = tex1;
            }
        }
        fn_800E2288();
    }
}

void fn_801ADA18(void)
{
    unsigned char *base = lbl_80338248;
    if (++*(short *)(base + 0xea) > 60)
        *(short *)(base + 0xea) = 0;
    if (*(short *)(lbl_80338248 + 0xea) != 59)
        lbl_80338248[0xce] = 1;
    fn_801A94E0();
    fn_801A9614(0, -48, 4, 5, 0, 0);
    fn_801A9AE4(0, 0, 512, 448, 0, 0, 256, 256);
}

void fn_801ADAB4(int index, int mode)
{
    extern int fn_8019D630(void);
    extern void *fn_800C5228(int, int, float *, int);
    struct EffectTable { int ids[10]; };
    extern const struct EffectTable lbl_8020DF0C[];
    extern unsigned char *lbl_803381B0;
    struct Strip { short x, y, width, alpha; unsigned char pad[0x4c - 8]; };
    struct Flash {
        unsigned char pad[0xee];
        short timer, phase, kind, amplitude, duration;
        unsigned char padf8[0x10c - 0xf8];
        short pending, x, y, u, v;
        unsigned char pad116[0x122 - 0x116];
        short c0, c1, c2, c3;
    };
    struct State { unsigned char pad[0x2b1a4]; struct Strip strips[4]; };
    struct Context { unsigned char pad[0xa9c]; unsigned int active[1], prior[1]; };
    float position[4];
    struct EffectTable effects = lbl_8020DF0C[0];
    short i;
    unsigned int a, b, c;
    int t, amplitude, reset;
    unsigned int v0, v1, v2, v3;
    /* Preserve ProDG allocation across the envelope calculation. */
    register struct Flash *base asm("r6");
    struct Flash *destination;
    {
        unsigned char *initial = lbl_80338248;
        ((struct Flash *)initial)->y = ((struct Flash *)initial)->x = 0;
    }
    if ((unsigned char)((unsigned int)fn_8019D630() % 10) == 0) {
        ((struct Flash *)lbl_80338248)->x = (signed char)((signed char)fn_8019D630() % 2);
        ((struct Flash *)lbl_80338248)->y = (signed char)((signed char)fn_8019D630() % 2);
    }
    ++((struct Flash *)lbl_80338248)->timer;
    for (i = 0; i <= 0; ++i) {
        position[0] = (signed char)fn_8019D630() * 2 + 256;
        position[1] = (signed char)fn_8019D630() * 2 + 224;
        fn_800C5228(effects.ids[(unsigned char)((unsigned int)fn_8019D630() % 10)], 10, position, 6);
    }
    ((struct Flash *)lbl_80338248)->u = fn_8019D630() & 63;
    ((struct Flash *)lbl_80338248)->v = fn_8019D630() & 63;
    for (i = 0; i <= 3; ++i) {
        struct Strip *p = &((struct State *)lbl_80338248)->strips[i];
        p->y += 100;
        reset = p->y >= 0;
        if (reset ||
            (((((struct Context *)lbl_803381B0)->active[index >> 5] ^
              ((struct Context *)lbl_803381B0)->prior[index >> 5]) &
              ((struct Context *)lbl_803381B0)->active[index >> 5]) &
             (0x80000000U >> (index & 31)))) {
            p->x = (signed char)fn_8019D630() * 2 + 256;
            p->y = -1344;
            if (fn_8019D630() & 1)
                p->width = (unsigned char)((unsigned int)fn_8019D630() % 20) + 20;
            else
                p->width = -((unsigned char)((unsigned int)fn_8019D630() % 20) + 20);
            p->y += 1344 / (unsigned char)((unsigned int)fn_8019D630() % 5);
            p->alpha = (fn_8019D630() & 31) + 16;
        }
    }
    ((struct Flash *)lbl_80338248)->pending = 0;
    if (((struct Flash *)lbl_80338248)->phase == 0) {
        if ((unsigned char)((unsigned int)fn_8019D630() % 60) == 0) {
            ((struct Flash *)lbl_80338248)->pending = 1;
            ((struct Flash *)lbl_80338248)->kind = (unsigned char)((unsigned int)fn_8019D630() % 6);
            ((struct Flash *)lbl_80338248)->amplitude = (fn_8019D630() & 31) | 32;
            ((struct Flash *)lbl_80338248)->duration = (unsigned char)((unsigned int)fn_8019D630() % 3) + 3;
        }
    }
    if (((struct Flash *)lbl_80338248)->phase || ((struct Flash *)lbl_80338248)->pending) {
        base = (struct Flash *)lbl_80338248;
        t = base->phase;
        amplitude = base->amplitude;
        if (t > base->duration)
            t = base->duration * 2 - t;
        if (t < 0) t = 0;
        a = (unsigned int)(t * amplitude) / base->duration;
        t = base->phase - base->duration;
        if (t > base->duration)
            t = base->duration * 2 - t;
        if (t < 0) t = 0;
        b = (unsigned int)(t * amplitude) / base->duration;
        c = (a + b) / 2;
        if (++base->phase > base->duration * 3)
            base->phase = 0;
        switch (((struct Flash *)lbl_80338248)->kind) {
        case 0: v0 = a; v1 = c; v2 = c; v3 = b; break;
        case 1: v0 = c; v1 = a; v2 = b; v3 = c; break;
        case 2: v0 = a; v1 = b; v2 = a; v3 = b; break;
        case 3: v0 = b; v1 = a; v2 = b; v3 = a; break;
        case 4: v0 = a; v1 = 0; v2 = a; v3 = 0; break;
        default: v0 = 0; v1 = a; v2 = 0; v3 = a; break;
        }
        destination = (struct Flash *)lbl_80338248;
        destination->c0 = v0;
        destination->c1 = v1;
        destination->c2 = v2;
        destination->c3 = v3;
    }
}

void fn_801ADFEC(int effect, int mode)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801EA754(int, int, unsigned short);
    struct Strip { short x, y, width, alpha; unsigned char pad[0x4c - 8]; };
    struct State { unsigned char pad[0x2b1a4]; struct Strip strips[4]; };
    struct Fifo {
        unsigned char pad[0x8000];
        union { unsigned short half; unsigned int word; } data;
    };
    unsigned char *initial = lbl_80338248;
    unsigned char *base;
    short x = *(short *)(initial + 0x10e);
    short y = *(short *)(initial + 0x110);
    short i;
    short left, top, right, bottom;
    short alpha;
    int color;
    int zero;

    if (mode == 0)
        fn_801A9BEC(1, initial + 0x4c, (void *)0x805c8000, 0);
    if (mode == 1 && (x != 0 || y != 0))
        fn_801A9BEC(4, lbl_80338248 + 0x4c, (void *)0x805c8000, 0);
    fn_801A94E0();
    base = lbl_80338248;
    color = (short)(*(short *)(base + 0xee) % 4) <= 1 ? 0x200000ff : 0x260606ff;
    if (mode == 0) {
        *(unsigned int *)(base + 0xc8) = 0x41dff;
        fn_801A9614(3, color, 1, 0, 1, 4);
        fn_801A9AE4(x, y, (short)(x + 512), (short)(y + 448), 0, 0, 256, 256);
    }
    if (mode == 1 && (x != 0 || y != 0)) {
        fn_801A9614(3, -1, 1, 0, 1, 0);
        fn_801A9AE4(x, y, (short)(x + 512), (short)(y + 448), 0, 0, 256, 256);
    }
    fn_800E2288();
    base = lbl_80338248;
    *(unsigned char **)(base + 0x8c) = lbl_803381B0 + 0x710;
    y = *(short *)(base + 0x114);
    x = *(short *)(base + 0x112);
    fn_801A9614(0, -192, 4, 5, 0, 32);
    fn_801A9AE4((short)(x - 64), (short)(y - 64),
               (short)(x + 576), (short)(y + 512), 0, 0, 1792, 1792);
    fn_801A9614(4, 0, 4, 5, 0, 3);
    for (i = 0; i <= 3; ++i) {
        struct Strip *strip = &((struct State *)lbl_80338248)->strips[i];
        left = strip->x;
        top = strip->y;
        right = strip->x + strip->width;
        bottom = strip->y + 1344;
        alpha = strip->alpha;
        zero = 0;
        fn_801EA754(0xa8, 0, 2);
        ((volatile struct Fifo *)0xcc000000)->data.half = left;
        ((volatile struct Fifo *)0xcc000000)->data.half = top;
        ((volatile struct Fifo *)0xcc000000)->data.half = zero;
        ((volatile struct Fifo *)0xcc000000)->data.word = alpha | 0xffffff00;
        ((volatile struct Fifo *)0xcc000000)->data.half = right;
        ((volatile struct Fifo *)0xcc000000)->data.half = bottom;
        ((volatile struct Fifo *)0xcc000000)->data.half = zero;
        ((volatile struct Fifo *)0xcc000000)->data.word = alpha | 0xffffff00;
    }
    if (*(short *)(lbl_80338248 + 0xf0) || *(short *)(lbl_80338248 + 0x10c)) {
        fn_801A9614(4, 0, 4, 5, 0, 3);
        fn_801EA754(0x98, 0, 4);
        ((volatile struct Fifo *)0xcc000000)->data.half = 0;
        ((volatile struct Fifo *)0xcc000000)->data.half = 0;
        ((volatile struct Fifo *)0xcc000000)->data.half = 0;
        ((volatile struct Fifo *)0xcc000000)->data.word = *(short *)(lbl_80338248 + 0x122) | 0xff000000;
        ((volatile struct Fifo *)0xcc000000)->data.half = 512;
        ((volatile struct Fifo *)0xcc000000)->data.half = 0;
        ((volatile struct Fifo *)0xcc000000)->data.half = 0;
        ((volatile struct Fifo *)0xcc000000)->data.word = *(short *)(lbl_80338248 + 0x124) | 0xff000000;
        ((volatile struct Fifo *)0xcc000000)->data.half = 0;
        ((volatile struct Fifo *)0xcc000000)->data.half = 448;
        ((volatile struct Fifo *)0xcc000000)->data.half = 0;
        ((volatile struct Fifo *)0xcc000000)->data.word = *(short *)(lbl_80338248 + 0x126) | 0xff000000;
        ((volatile struct Fifo *)0xcc000000)->data.half = 512;
        ((volatile struct Fifo *)0xcc000000)->data.half = 448;
        ((volatile struct Fifo *)0xcc000000)->data.half = 0;
        ((volatile struct Fifo *)0xcc000000)->data.word = *(short *)(lbl_80338248 + 0x128) | 0xff000000;
    }
    fn_801AD060(2);
}

extern void fn_801ADAB4(int index, int mode);

void fn_801AE348(int index) {
    fn_801ADAB4(index, 0);
}

extern void fn_801ADFEC(int effect, int mode);

void fn_801AE36C(int effect) {
    fn_801ADFEC(effect, 0);
}

extern void fn_801ADAB4(int index, int mode);

void fn_801AE390(int index)
{
    fn_801ADAB4(index, 1);
}

extern void fn_801ADFEC(int index, int mode);

void fn_801AE3B4(int index) {
    fn_801ADFEC(index, 1);
}

void fn_801AE3D8(int index) {
    extern unsigned char *lbl_803381B0;
    typedef struct ScreenState {
        char pad[0x108];
        short timer;
        char pad10a[0x148-0x10A];
        float phase0, phase1, phase2, phase3, offset0, offset1;
    } ScreenState;
    typedef struct GameContext {
        char pad[0x1ABC];
        float camera0;
        char pad1ac0[0x1AD4-0x1AC0];
        float camera1;
    } GameContext;

    ((ScreenState *)lbl_80338248)->phase0 += 0.002f;
    ((ScreenState *)lbl_80338248)->phase1 += 0.0001f;
    ((ScreenState *)lbl_80338248)->phase2 += 0.001f;
    ((ScreenState *)lbl_80338248)->phase3 += 0.0002f;
    if (((ScreenState *)lbl_80338248)->phase0 > 1.0f) ((ScreenState *)lbl_80338248)->phase0 = 0.0f;
    if (((ScreenState *)lbl_80338248)->phase1 > 1.0f) ((ScreenState *)lbl_80338248)->phase1 = 0.0f;
    if (((ScreenState *)lbl_80338248)->phase2 > 1.0f) ((ScreenState *)lbl_80338248)->phase2 = 0.0f;
    if (((ScreenState *)lbl_80338248)->phase3 > 1.0f) ((ScreenState *)lbl_80338248)->phase3 = 0.0f;
    ((ScreenState *)lbl_80338248)->offset0 += (((GameContext *)lbl_803381B0)->camera1 - ((GameContext *)lbl_803381B0)->camera0) / 1000.0f;
    ((ScreenState *)lbl_80338248)->offset1 += (((GameContext *)lbl_803381B0)->camera1 - ((GameContext *)lbl_803381B0)->camera0) / 1500.0f;
    if (++((ScreenState *)lbl_80338248)->timer > 180) ((ScreenState *)lbl_80338248)->timer = 180;
}

void fn_801AE510(int index)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801C86F8(void *, float, float, float);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C83C4(float *, float *, float *);
    extern float lbl_8020DF60[], lbl_8020DF64[];
    struct Object {
        unsigned char pad0[0x8c];
        unsigned int flags;
        unsigned char pad90[4];
        unsigned char type;
        unsigned char pad95[0x10c-0x95];
        unsigned int color;
        unsigned char pad110[0xa88-0x110];
    };
    struct Context {
        unsigned char pad0[8];
        struct Object *objects;
        unsigned char padc[0x3c-0xc];
        int count;
        unsigned char pad40[0xa9c-0x40];
        unsigned int active[1];
        unsigned int prior[1];
    };
    struct Context *context = (struct Context *)lbl_803381B0;
    struct Object *object;
    float temporary[12];
    float rotation[12];
    int alpha;
    int mask;
    if ((context->active[index >> 5] & ~context->prior[index >> 5]) &
        (0x80000000U >> (index & 31)))
        *(short *)(lbl_80338248 + 0x108) = 0;
    for (object = ((struct Context *)lbl_803381B0)->objects;
         object < ((struct Context *)lbl_803381B0)->objects + ((struct Context *)lbl_803381B0)->count;
         ++object) {
        if ((object->flags & 1) && object->type == 0x48)
            break;
    }
    if (object < ((struct Context *)lbl_803381B0)->objects + ((struct Context *)lbl_803381B0)->count) {
        fn_801A94E0();
        mask = -256;
        alpha = (*(short *)(lbl_80338248 + 0x108) << 6) / 180;
        fn_801C86F8(lbl_80338248 + 0x94,
                   *(float *)(lbl_80338248 + 0x148),
                   -*(float *)(lbl_80338248 + 0x14c) + *(float *)(lbl_80338248 + 0x158),
                   lbl_8020DF60[0]);
        *(unsigned int *)(lbl_80338248 + 0x8c) = object->color;
        fn_801A9614(0, alpha | mask, 4, 5, 0, 160);
        fn_801A9AE4(0, 0, 512, 448, 0, 0, 256, 256);
        alpha = (*(short *)(lbl_80338248 + 0x108) << 5) / 180;
        fn_801C86F8(temporary,
                   -*(float *)(lbl_80338248 + 0x150),
                   -*(float *)(lbl_80338248 + 0x154) + *(float *)(lbl_80338248 + 0x15c),
                   lbl_8020DF60[0]);
        fn_801C85D8(rotation, 'y', lbl_8020DF64[0]);
        fn_801C83C4(temporary, rotation, (float *)(lbl_80338248 + 0x94));
        fn_801A9614(0, alpha | mask, 4, 5, 0, 160);
        fn_801A9AE4(0, 0, 512, 448, 0, 0, 256, 256);
    }
}

void fn_801AE72C(int index)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_8019D630(void);
    extern void fn_8019D768(float *, float *);
    extern void fn_8019D8A4(float *);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801EA754(int, int, unsigned short);
    struct Vector {
        float x, y, z;
    };
    struct Player {
        unsigned char pad0[0x60];
        struct Vector position __attribute__((aligned(16)));
        unsigned char pad6c[0x84 - 0x6c];
        unsigned char *model;
    };
    struct Particle {
        short x, y, width, height, phase, speed;
        unsigned char padc[0x18 - 0xc];
        float matrix[12];
        unsigned int color;
    };
    struct State {
        unsigned int flags;
        struct Vector origin;
        unsigned char pad10[0xfe - 0x10];
        short timer;
        unsigned char pad100[0x2fda4 - 0x100];
        struct Particle particles[256];
    };
    struct Context {
        unsigned char pad0[0xa98];
        unsigned int enabled[1], active[1], prior[1];
    };
    struct Port {
        unsigned char reserved[0x8000];
        union {
            unsigned short half;
            unsigned int word;
        } data;
    };
    float offsets[4][3];
    float vertices[6][3];
    struct Vector position __attribute__((aligned(16)));
    struct Vector origin;
    float cx, cy, scale;
    int alpha;
    short left, top, right, bottom;
    short s0, t0, s1, t1;
    unsigned short count;
    short i, j;
    struct Particle *p;

    if ((((struct Context *)lbl_803381B0)->active[index >> 5] &
         ~((struct Context *)lbl_803381B0)->prior[index >> 5]) &
        (0x80000000U >> (index & 31)))
        ((struct State *)lbl_80338248)->timer = 0;
    if (((struct State *)lbl_80338248)->timer == 30)
        fn_800E28FC(0x14000000, 0, -1, 30, 0);
    if (((struct State *)lbl_80338248)->timer >= 60) {
        ((struct Context *)lbl_803381B0)->enabled[index >> 5] &= ~(0x80000000U >> (index & 31));
        ((struct Context *)lbl_803381B0)->enabled[0] &= ~0x10000U;
        fn_800E28FC(0x14000000, -1, 0, 30, 0);
        return;
    }
    ++((struct State *)lbl_80338248)->timer;
    if (((struct State *)lbl_80338248)->flags & 1) {
        origin = ((struct State *)lbl_80338248)->origin;
    } else {
        struct Vector projected;
        position = ((struct Player *)lbl_802C6280)->position;
        position.y += *(float *)(((struct Player *)lbl_802C6280)->model + 0x64);
        projected = position;
        fn_8019D768(&projected.x, &origin.x);
    }
    fn_8019D8A4(&origin.x);

    cx = origin.x / 512.0f * 10.0f;
    cy = origin.y / 448.0f * 10.0f;
    fn_801A94E0();
    alpha = ((struct State *)lbl_80338248)->timer << 4;
    if (alpha > 255)
        alpha = 255;
    {
        /* Keep r7 reserved for the fifth setup argument. */
        register int setup_zero asm("r7") = 0;
        int mask = -256;
        fn_801A9614(0, alpha | mask, 4, 5, 0, 0);
    }
    left = 0;
    top = 0;
    right = 512;
    bottom = 448;
    s0 = ((float)left + cx) * 256.0f / 512.0f;
    t0 = ((float)top + cy) * 256.0f / 448.0f;
    s1 = ((float)right - (10.0f - cx)) * 256.0f / 512.0f;
    t1 = ((float)bottom - (10.0f - cy)) * 256.0f / 448.0f;
    fn_801A9AE4(left, top, right, bottom, s0, t0, s1, t1);
    fn_801A9614(4, 0, 4, 5, 0, 3);

    count = ((struct State *)lbl_80338248)->timer * 16;
    if (count > 60)
        count = 60;
    scale = (float)((struct State *)lbl_80338248)->timer / 60.0f * 1.5f;
    if (scale > 1.0f)
        scale = 1.0f;

    for (i = 0; i < count; ++i) {
        if (i >= 256)
            break;
        p = &((struct State *)lbl_80338248)->particles[i];
        if (p->phase >= 512 || i == ((struct State *)lbl_80338248)->timer - 1 || ({
                struct Context *context = (struct Context *)lbl_803381B0;
                register int word asm("r9") = index >> 5;
                (context->active[word] ^ context->prior[word]) & context->active[word] &
                    (0x80000000U >> (index & 31));
            })) {
            unsigned int color;
            p->color = 0;
            if ((fn_8019D630() & 1) == 0) {
                color = (unsigned int)fn_8019D630() << 24;
                color |= 0x80000000U;
                p->color |= color;
            }
            if ((fn_8019D630() & 1) == 0) {
                color = (unsigned char)fn_8019D630() << 16;
                color |= 0x800000U;
                p->color |= color;
            }
            if ((fn_8019D630() & 1) == 0) {
                color = (unsigned char)fn_8019D630() << 8;
                color |= 0x8000U;
                p->color |= color;
            }
            if (p->color == 0)
                p->color = -256;
            p->width = (fn_8019D630() * 2) % 500 + 250;
            p->height = (fn_8019D630() * 2) % 60 + 30;
            p->phase = 0;
            p->speed = (fn_8019D630() & 15) | 16;
            fn_801C85D8(p->matrix, 'z',
                        (float)(((unsigned short)(signed char)fn_8019D630() * 2) % 360) * 3.1415927f /
                            180.0f);
        }

        offsets[0][0] = 20.0f;
        offsets[0][1] = 0.0f;
        offsets[0][2] = 0.0f;
        offsets[1][0] = (short)(p->width / 10) + 20;
        offsets[1][1] = -p->height;
        offsets[1][2] = 0.0f;
        offsets[2][0] = (short)(p->width / 10) + 20;
        offsets[2][1] = p->height;
        offsets[2][2] = 0.0f;
        offsets[3][0] = p->width + 20;
        offsets[3][1] = 0.0f;
        offsets[3][2] = 0.0f;
        for (j = 0; j < 4; ++j) {
            fn_801C8CA8(offsets[j], offsets[j], scale);
            fn_801C8A50(p->matrix, offsets[j], vertices[j]);
            vertices[j][0] += origin.x;
            vertices[j][1] += origin.y;
        }

        if (p->phase <= 255)
            alpha = p->phase;
        else
            alpha = 512 - p->phase;
        if (alpha < 0)
            alpha = 0;
        if (alpha > 192)
            alpha = 192;
        p->phase += p->speed;

        {
            register float x asm("fr13"), y asm("fr0");
            x = (vertices[0][0] + vertices[1][0] + vertices[2][0] + vertices[3][0]) * 0.25f;
            y = (vertices[0][1] + vertices[1][1] + vertices[2][1] + vertices[3][1]) * 0.25f;
            asm("" : "+f"(y) : "f"(x));
            vertices[4][0] = x;
            vertices[4][1] = y;
        }
        vertices[4][2] = 0.0f;

/* Each strip writes s16 X, Y, Z followed by a packed color. Only the
 * center vertex has the phase-dependent alpha. The two strips share
 * the center and both ends of the particle.
 *
 * ProDG interleaves the conversions with writes to the GX FIFO. Keep
 * the stfd/lwz pairs in its aligned conversion slot at sp+176 (low
 * word at sp+180). This offset depends on the 304-byte stack frame.
 * Each block returns the last Y to the next volatile FIFO write.
 * Byte offsets for the other points are relative to vertices[0][0].
 */
#define EMIT_STRIP(secondY, endX, endY, port, convertEnd)\
    "lfs 0," secondY "+%1\n\t"                \
    "sth %8,%2\n\t"                           \
    "clrlwi 9,9,16\n\t"                       \
    "stfd %9,176(1)\n\t"                      \
    "sth 9,%2\n\t"                            \
    "fctiwz 12,0\n\t"                         \
    "sth %3,%2\n\t"                           \
    "lwz 10,180(1)\n\t"                       \
    "mr 8,9\n\t"                              \
    "stfd 12,176(1)\n\t"                      \
    "lfs 0,48+%1\n\t"                         \
    "clrlwi 10,10,16\n\t"                     \
    "lwz 0,%4\n\t"                            \
    "lwz 9,180(1)\n\t"                        \
    "stw 0," port "\n\t"                      \
    "fctiwz 11,0\n\t"                         \
    "lfs 13,52+%1\n\t"                        \
    "clrlwi 9,9,16\n\t"                       \
    "sth 10,%2\n\t"                           \
    "stfd 11,176(1)\n\t"                      \
    "sth 9,%2\n\t"                            \
    "fctiwz 12,13\n\t"                        \
    "sth %3,%2\n\t"                           \
    "mr 10,11\n\t"                            \
    "lwz 8,180(1)\n\t"                        \
    "mr 9,11\n\t"                             \
    "stfd 12,176(1)\n\t"                      \
    "lwz 0,%4\n\t"                            \
    "clrlwi 8,8,16\n\t"                       \
    "lfs 13," endX "+%1\n\t"                  \
    "lwz 11,180(1)\n\t"                       \
    "stw 0," port "\n\t"                      \
    "sth 8,%2\n\t" convertEnd "lfs 0," endY "+%1\n\t"\
    "sth 11,%2\n\t"                           \
    "stfd 11,176(1)\n\t"                      \
    "sth %3,%2\n\t"                           \
    "fctiwz 12,0\n\t"                         \
    "lwz 10,180(1)\n\t"                       \
    "lwz 0,%4\n\t"                            \
    "stfd 12,176(1)\n\t"                      \
    "clrlwi 10,10,16\n\t"                     \
    "or 0,0,%6\n\t"                           \
    "lwz 9,180(1)\n\t"                        \
    "stw 0," port "\n\t"                      \
    "sth 10,%2\n\t"                           \
    "clrlwi 9,9,16"

        /* Strip 0, 1, center, 3. Prepare the second draw during conversion. */
        {
            short zero = 0;
            volatile struct Port *fifo = (void *)0xcc000000;
            register double tx asm("fr12"), vy asm("fr13");
            register unsigned int y asm("r9"), x asm("r11");
            register int qty asm("r5"), fmt asm("r4"), prim asm("r3");
            prim = 0x98;
            asm("li %0,0" : "=r"(fmt) : "r"(prim));
            fn_801EA754(prim, fmt, 4);
            {
                register double vx asm("fr0"), ty asm("fr11");
                asm("lfs 0,%2\n\t"
                    "lfs %1,%3\n\t"
                    "mr 9,11\n\t"
                    "fctiwz %0,0"
                    : "=f"(tx), "=f"(vy)
                    : "m"(vertices[0][0]), "m"(vertices[0][1]), "m"(fifo->data.half)
                    : "fr0", "r9");
                prim = 0x98;
                asm("stfd %1,176(1)\n\t"
                    "fctiwz %0,%2"
                    : "=f"(ty)
                    : "f"(tx), "f"(vy), "m"(fifo->data.half)
                    : "memory");
                asm("lfs %0,%1"
                    : "=f"(vx)
                    : "m"(vertices[1][0]), "f"(ty), "r"(zero), "m"(fifo->data.half));
                asm("" : "+f"(vx) : "m"(fifo->data.half));
                asm("lwz %0,180(1)\n\t"
                    "li %1,0"
                    : "=r"(x), "=r"(fmt)
                    : "f"(vx), "m"(fifo->data.word)
                    : "memory");
                asm("stfd %1,176(1)\n\t"
                    "fctiwz %0,%2"
                    : "=f"(vy)
                    : "f"(ty), "f"(vx), "r"(x), "m"(fifo->data.half)
                    : "memory");
                asm("clrlwi %0,%0,16\n\t"
                    "lwz %1,180(1)"
                    : "+r"(x), "=r"(y)
                    : "f"(vy), "m"(fifo->data.word)
                    : "memory", "r5");
            }
            qty = 4;

            asm(EMIT_STRIP("16", "36", "40", "%2", "fctiwz 11,13\n\tclrlwi 11,11,16\n\t")
                : "=r"(y)
                : "m"(vertices[0][0]), "m"(fifo->data.half), "r"(zero), "m"(p->color), "r"(qty),
                  "r"(alpha), "0"(y), "r"(x), "f"(vy)
                : "fr0", "fr11", "fr12", "r0", "r8", "r10", "fr13", "r11", "memory");
            fifo->data.half = y;
            fifo->data.half = zero;
            fifo->data.word = p->color;

            /* Strip 3, 2, center, 0. */
            {
                short zero = 0;
                volatile struct Port *fifo = (void *)0xcc000000;
                register double tx asm("fr12"), vy asm("fr13");
                register unsigned int y asm("r9"), x asm("r11");
                fn_801EA754(prim, fmt, qty);
                {
                    register double vx asm("fr0"), ty asm("fr11");
                    asm("lfs 0,%2\n\t"
                        "lfs %1,%3\n\t"
                        "mr 9,11\n\t"
                        "fctiwz %0,0"
                        : "=f"(tx), "=f"(vy)
                        : "m"(vertices[3][0]), "m"(vertices[3][1]), "m"(fifo->data.half)
                        : "fr0", "r9");
                    asm("stfd %1,176(1)\n\t"
                        "fctiwz %0,%2"
                        : "=f"(ty)
                        : "f"(tx), "f"(vy), "m"(fifo->data.half)
                        : "memory");
                    asm("lfs %0,%1" : "=f"(vx) : "m"(vertices[2][0]), "f"(ty), "m"(fifo->data.half));
                    asm("" : "+f"(vx) : "m"(fifo->data.half));
                    asm("lwz %0,180(1)" : "=r"(x) : "f"(vx), "m"(fifo->data.word) : "memory");
                    asm("stfd %1,176(1)\n\t"
                        "fctiwz %0,%2"
                        : "=f"(vy)
                        : "f"(ty), "f"(vx), "r"(x), "m"(fifo->data.half)
                        : "memory");
                    asm("clrlwi %0,%0,16\n\t"
                        "lwz %1,180(1)"
                        : "+r"(x), "=r"(y)
                        : "f"(vy), "m"(fifo->data.word), "r"(zero)
                        : "memory");
                }
                asm(EMIT_STRIP("28", "0", "4", "%5", "clrlwi 11,11,16\n\tfctiwz 11,13\n\t")
                    : "=r"(y)
                    : "m"(vertices[0][0]), "m"(fifo->data.half), "r"(zero), "m"(p->color),
                      "m"(fifo->data.word), "r"(alpha), "0"(y), "r"(x), "f"(vy)
                    : "fr0", "fr11", "fr12", "r0", "r8", "r10", "fr13", "r11", "memory");
                fifo->data.half = y;
                fifo->data.half = zero;
                fifo->data.word = p->color;
            }
        }
#undef EMIT_STRIP
    }
}

void fn_801AF0F8(void)
{
    extern void fn_8000A76C(int);
    extern float fn_800EA2D4(float);
    extern void fn_801C86F8(void *, float, float, float);
    extern void fn_801C872C(float *, float, float, float);
    extern void fn_801C8398(void *);
    extern void fn_801C83C4(float *, float *, float *);
    extern float lbl_80337878;
    extern float lbl_8020DFA0[], lbl_8020DFA4[], lbl_8020DFA8[];
    extern float lbl_8020DFAC[], lbl_8020DFB0[], lbl_8020DFB4[];
    float matrix0[12];
    float matrix1[12];
    float matrix2[12];
    float matrix3[12];

    fn_801A9BEC(4, lbl_80338248 + 0x4c, (void *)0x805c8000, 0);
    fn_8000A76C(255);
    fn_801A94E0();
    lbl_80337878 += lbl_8020DFA0[0];
    lbl_80337878 = fn_800EA2D4(lbl_80337878);
    fn_801C86F8(matrix2, lbl_80337878, lbl_8020DFA4[0], lbl_8020DFA8[0]);
    fn_801C86F8(matrix0, lbl_8020DFAC[0], lbl_8020DFAC[0], lbl_8020DFA8[0]);
    fn_801C872C(matrix3, lbl_8020DFB0[0], lbl_8020DFA8[0], lbl_8020DFA8[0]);
    fn_801C86F8(matrix1, lbl_8020DFB4[0], lbl_8020DFB4[0], lbl_8020DFA8[0]);
    fn_801C8398(lbl_80338248 + 0x94);
    fn_801C83C4(matrix0, (float *)(lbl_80338248 + 0x94), (float *)(lbl_80338248 + 0x94));
    fn_801C83C4(matrix3, (float *)(lbl_80338248 + 0x94), (float *)(lbl_80338248 + 0x94));
    fn_801C83C4(matrix1, (float *)(lbl_80338248 + 0x94), (float *)(lbl_80338248 + 0x94));
    fn_801C83C4(matrix2, (float *)(lbl_80338248 + 0x94), (float *)(lbl_80338248 + 0x94));
    fn_801A9614(3, -1, 1, 0, 1, 128);
    fn_801A9AE4(0, 0, 512, 448, 0, 0, 256, 256);
    fn_800E2288();
}

void fn_801AF274(void)
{
    extern double func_801B5398(double);
    int x, y;
    short angle, angle1;
    unsigned char a, b;
    int offset;
    unsigned char *base = lbl_80338248;

    ++*(short *)(base + 0x104);
    *(short *)(base + 0x106) += 2;
    if (*(short *)(base + 0x104) > 359)
        *(short *)(base + 0x104) -= 360;
    if (*(short *)(lbl_80338248 + 0x106) > 359)
        *(short *)(lbl_80338248 + 0x106) -= 360;
    {
        unsigned char *texture_base = lbl_80338248;
        texture_base[0xcc] = 16;
        *(unsigned char **)(texture_base + 0xc4) = texture_base + 0xa1a0;
    }
    for (x = 0; x < lbl_80338248[0xcc]; ++x) {
        angle = *(short *)(lbl_80338248 + 0x104) + x * (360 / lbl_80338248[0xcc]);
        if (angle > 359)
            angle -= 360;
        a = (int)(func_801B5398((float)angle * 3.1415927f / 180.0f) * 4.0 + 128.0);
        angle1 = *(short *)(lbl_80338248 + 0x106) + x * (360 / lbl_80338248[0xcc]);
        if (angle1 > 359)
            angle1 -= 360;
        b = (int)(func_801B5398((float)angle1 * 3.1415927f / 180.0f) * 4.0 + 128.0);
        for (y = 0; y < lbl_80338248[0xcc]; ++y) {
            offset = ((y % 4) + (y / 4) * 16 + (x % 4) * 4 + ((x / 4) << 2) * lbl_80338248[0xcc]) * 2;
            *(unsigned char *)(offset + *(unsigned int *)(lbl_80338248 + 0xc4)) = a;
            (*(unsigned char **)(lbl_80338248 + 0xc4))[offset + 1] = b;
        }
    }
}

void fn_801AF4E4(void)
{
    struct State {
        unsigned int flags;
        unsigned char pad04[0xc];
        int low, high;
        unsigned char pad18[0xc4 - 0x18];
        void *texture;
        unsigned char padc8[4];
        unsigned char width;
        unsigned char padcd[0xa1a0 - 0xcd];
        unsigned char buffer[16 * 16 * 2];
    };
    struct State *base = (struct State *)lbl_80338248;
    int low, high;
    base->width = 16;
    base->texture = base->buffer;
    fn_801A94E0();
    low = (((struct State *)lbl_80338248)->flags & 2) ? ((struct State *)lbl_80338248)->low : 64;
    high = (((struct State *)lbl_80338248)->flags & 4) ? ((struct State *)lbl_80338248)->high : -256;
    fn_801A9614(0, high | low, 4, 5, 0, 16);
    fn_801A9AE4(0, 0, 512, 448, 0, 0, 256, 256);
    fn_801AD060(3);
    fn_800E2288();
}
