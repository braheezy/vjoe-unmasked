#include "include_asm.h"

typedef unsigned char u8;
typedef unsigned int u32;

extern void fn_800E36CC(void*);
extern float fn_800E9408(float, float, float);
extern void fn_8019C7CC(void*);
extern u32* lbl_803381B0;
extern u8 lbl_802C6280[];

extern char lbl_80202104[];

extern char lbl_80202124[];

extern char lbl_80202148[];

extern void debug_panic(char*, int, char*, ...);

typedef struct Arena { unsigned int count; unsigned int used; void* next; void* end; } Arena;

void fn_800E8D88(Arena* arena, void* end) {
    if ((unsigned int)arena & 31) {
        debug_panic(lbl_80202104, 99, lbl_80202124);
    }
    if ((unsigned int)end & 31) {
        debug_panic(lbl_80202104, 100, lbl_80202148);
    }
    arena->count = 0;
    arena->next = (char*)arena + 32;
    arena->end = end;
    arena->used = 32;
}

INCLUDE_ASM(fn_800E8E18)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E8E18.s"
}

INCLUDE_ASM(fn_800E8F20)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E8F20.s"
}

INCLUDE_ASM(fn_800E900C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E900C.s"
}

float fn_800E906C(float* vector) {
    extern float func_801B5900(float);
    return func_801B5900(vector[0] * vector[0] + vector[1] * vector[1] +
                         vector[2] * vector[2]);
}

float fn_800E90A4(float* lhs, float* rhs) {
    float delta[3];
    delta[0] = rhs[0] - lhs[0];
    delta[1] = rhs[1] - lhs[1];
    delta[2] = rhs[2] - lhs[2];
    return delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
}

float fn_800E90EC(void* lhs, void* rhs) {
    float dz = *(float*)((char*)rhs + 0x8) - *(float*)((char*)lhs + 0x8);
    float dx = *(float*)((char*)rhs + 0x0) - *(float*)((char*)lhs + 0x0);
    return dx * dx + dz * dz;
}

float fn_800E9110(void* lhs, void* rhs) {
    float delta = *(float*)((char*)rhs + 4) - *(float*)((char*)lhs + 4);
    return delta * delta;
}

extern float func_801B56C8(float, float);

extern const float lbl_80202198[], lbl_8020219C[], lbl_802021A0[];

float fn_800E9124(float* lhs, float* rhs) {
    float angle = func_801B56C8(rhs[1] - lhs[1], rhs[2] - lhs[2]);
    while (angle >= lbl_80202198[0]) angle -= lbl_8020219C[0];
    while (angle <= lbl_802021A0[0]) angle += lbl_8020219C[0];
    return angle;
}

float fn_800E91BC(void* lhs, void* rhs) {
    extern float func_801B56C8(float, float);
    extern const float lbl_802021A4[];
    extern const float lbl_802021A8[];
    extern const float lbl_802021AC[];
    float angle = func_801B56C8(*(float*)((char*)rhs + 0) - *(float*)((char*)lhs + 0),
                                *(float*)((char*)rhs + 8) - *(float*)((char*)lhs + 8));
    while (angle >= lbl_802021A4[0]) {
        angle -= lbl_802021A8[0];
    }
    while (angle <= lbl_802021AC[0]) {
        angle += lbl_802021A8[0];
    }
    return angle;
}

float fn_800E9254(void* lhs, void* rhs) {
    extern const float lbl_802021B0[];
    extern const float lbl_802021B4[];
    extern const float lbl_802021B8[];
    float dx = *(float*)((char*)rhs + 0) - *(float*)((char*)lhs + 0);
    float dy = *(float*)((char*)rhs + 4) - *(float*)((char*)lhs + 4);
    float angle = func_801B56C8(dy, dx);
    while (angle >= lbl_802021B0[0]) {
        angle -= lbl_802021B4[0];
    }
    while (angle <= lbl_802021B8[0]) {
        angle += lbl_802021B4[0];
    }
    return angle;
}

float fn_800E92EC(void* lhs, void* rhs) {
    extern const float lbl_802021BC[];
    extern float fn_800E91BC(void*, void*);
    extern float fn_800E9CF8(float, float);
    float origin[3];
    float first;
    origin[0] = lbl_802021BC[0];
    origin[1] = lbl_802021BC[0];
    origin[2] = lbl_802021BC[0];
    first = fn_800E91BC(origin, lhs);
    return fn_800E9CF8(first, fn_800E91BC(origin, rhs));
}

float fn_800E9358(void* lhs, void* rhs, float a, float b) {
    extern float fn_800E91BC(void*, void*);
    return fn_800E9408(a, fn_800E91BC(lhs, rhs), b);
}

float fn_800E93A0(void* lhs, void* rhs, float a, float b) {
    extern float fn_800E9254(void*, void*);
    return fn_800E9408(a, fn_800E9254(lhs, rhs), b);
}

void fn_800E93E8(void* mvpl) {
    typedef void (*Handler)(void*);
    ((Handler)fn_800E9408)(mvpl);
}

INCLUDE_ASM(fn_800E9408)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9408.s"
}

INCLUDE_ASM(fn_800E94BC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E94BC.s"
}

float fn_800E9510(void* lhs, void* rhs) {
    extern float fn_800E91BC(void*, void*);
    extern const float lbl_80202204[];
    extern const float lbl_80202208[];
    extern const float lbl_8020220C[];
    float angle = fn_800E91BC((char*)lhs + 0x60, (char*)rhs + 0x60) -
                  *(float*)((char*)lhs + 0x70);
    while (angle >= lbl_80202204[0]) {
        angle -= lbl_80202208[0];
    }
    while (angle <= lbl_8020220C[0]) {
        angle += lbl_80202208[0];
    }
    return angle;
}

INCLUDE_ASM(fn_800E95A8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E95A8.s"
}

void fn_800E9668(void* object, float* input) {
    typedef struct Vector { float x, y, z; } Vector;
    extern void fn_800F89C4(float*, void*);
    extern void fn_801C8A50(float*, float*, float*);
    float result[3];
    float matrix[12];
    Vector rotation;
    rotation = *(Vector*)((char*)object + 0x6c);
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, input, result);
    *(float*)((char*)object + 0x60) += result[0];
    *(float*)((char*)object + 0x64) += result[1];
    *(float*)((char*)object + 0x68) += result[2];
}

int fn_800E9704(void* value, void* mvpl) {
    int result = 0;
    if (*(void**)((char*)mvpl + 0x30C) == value) {
        result = *(float*)((char*)mvpl + 0x64) == *(float*)((char*)mvpl + 0x2D4);
    }
    return result;
}

INCLUDE_ASM(fn_800E9730)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9730.s"
}

void* fn_800E9938(void* value, int slot) {
    extern int fn_800EA708(void**, int, int);
    void* objects[256];
    int count = fn_800EA708(objects, 0x2003, 0x80);
    short i;
    for (i = 0; i < count; i++) {
        void* object = objects[i];
        if (slot == 0 && *(void**)((char*)object + 0x30c) == value)
            return object;
        if (slot == 1 && *(void**)((char*)object + 0x314) == value)
            return object;
    }
    return 0;
}

void* fn_800E99CC(void* value, void* mvpl, int slot) {
    if (slot == 0 && *(void**)((char*)mvpl + 0x30C) == value) {
        return mvpl;
    }
    if (slot == 1 && *(void**)((char*)mvpl + 0x314) == value) {
        return mvpl;
    }
    return 0;
}

INCLUDE_ASM(fn_800E9A04)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9A04.s"
}

INCLUDE_ASM(fn_800E9AD8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9AD8.s"
}

INCLUDE_ASM(fn_800E9C34)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9C34.s"
}

INCLUDE_ASM(fn_800E9CF8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9CF8.s"
}

void fn_800E9D5C(float* start, float* end, float* out, float distance) {
    extern void fn_801C8C84(float*, float*, float*);
    extern void fn_800EA3D0(float*, float*);
    extern void fn_801C8CA8(float*, float*, float);
    extern void fn_801C8C60(float*, float*, float*);
    float delta[3];
    fn_801C8C84(end, start, delta);
    fn_800EA3D0(delta, delta);
    fn_801C8CA8(delta, delta, distance);
    fn_801C8C60(delta, start, out);
}

INCLUDE_ASM(fn_800E9DD0)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9DD0.s"
}

float fn_800E9E94(float a, float b, float c, float d, float t) {
    extern float lbl_80202254[];
    extern float lbl_80202258[];
    extern float lbl_8020225C[];
    float t2 = t*t;
    float t3 = t2*t;
    float h1 = t3 - 2.0f*t*t + t;
    float h2 = 2.0f*t*t*t - t*lbl_80202254[0]*t + lbl_80202258[0];
    float h3 = t3 - t2;
    return h2*b + h1*a + h3*d + (t*lbl_8020225C[0]*t*t + t*lbl_80202254[0]*t)*c;
}

extern const float lbl_80202260[];

extern const float lbl_80202264[];

void fn_800E9EF8(float* a, float* b, float* c, float* out, float t) {
    float scale = (lbl_80202260[0] - t) * lbl_80202264[0];
    out[0] = scale * ((b[0] - a[0]) + (c[0] - b[0]));
    out[1] = scale * ((b[1] - a[1]) + (c[1] - b[1]));
    out[2] = scale * ((b[2] - a[2]) + (c[2] - b[2]));
}

INCLUDE_ASM(fn_800E9F74)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9F74.s"
}

INCLUDE_ASM(fn_800EA148)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA148.s"
}

float fn_800EA2D4(float value) {
    extern float fn_800E9F74(float, int);
    extern float lbl_80202294[];
    extern float lbl_80202298[];
    extern float lbl_8020229C[];
    value = fn_800E9F74(value, 8);
    while (value >= lbl_80202294[0]) {
        value -= lbl_80202298[0];
    }
    while (value <= lbl_8020229C[0]) {
        value += lbl_80202298[0];
    }
    return value;
}

float fn_800EA358(float value) {
    extern float fn_800E9F74(float, int);
    extern float lbl_802022A0[];
    extern float lbl_802022A4[];
    value = fn_800E9F74(value, 8);
    while (value >= lbl_802022A0[0]) {
        value -= lbl_802022A0[0];
    }
    while (value <= lbl_802022A4[0]) {
        value += lbl_802022A0[0];
    }
    return value;
}

INCLUDE_ASM(fn_800EA3D0)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA3D0.s"
}

INCLUDE_ASM(fn_800EA4BC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA4BC.s"
}

INCLUDE_ASM(fn_800EA56C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA56C.s"
}

extern const float lbl_802022C8[];
void fn_800EA58C(void* obj, int direction, float* timer, int count, float limit) {
    *timer += *(float*)((char*)lbl_803381B0 + 0x52484);
    if (*timer > limit) {
        *timer = lbl_802022C8[0];
        *(u8*)((char*)obj + 0x2bf) = 1;
        *(u8*)((char*)obj + 0x2ac) = 0;
        if (direction == 0)
            ++*(signed char*)((char*)obj + 0x2b4);
        else
            --*(signed char*)((char*)obj + 0x2b4);
        if (*(signed char*)((char*)obj + 0x2b4) >= count)
            *(signed char*)((char*)obj + 0x2b4) = 0;
        if (*(signed char*)((char*)obj + 0x2b4) < 0)
            *(signed char*)((char*)obj + 0x2b4) = count - 1;
    }
}

INCLUDE_ASM(fn_800EA618)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA618.s"
}

INCLUDE_ASM(fn_800EA708)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA708.s"
}

INCLUDE_ASM(fn_800EA898)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA898.s"
}

INCLUDE_ASM(fn_800EAA5C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EAA5C.s"
}

extern float fn_800E90A4(float*, float*);

extern float func_801B5900(float);

int fn_800EAC14(float* point, float radius) {
    u8* base = lbl_802C6280;
    int result;
    if (!(lbl_803381B0[0xa70 / 4] & 0x08001000)) {
        result = func_801B5900(fn_800E90A4((float*)(base + 0x19c), point)) > radius;
    } else {
        result = 0;
    }
    return result;
}

float fn_800EAC80(float from, float to, float step, float scale) {
    return (((to - from) * step) / scale) + from;
}

void fn_800EAC94(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_80225494[];
    lbl_80225494[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

void fn_800EACCC(void* mvpl) {
    extern void fn_800FE8C0(void*, int, int);
    *(u32*)((char*)mvpl + 0x8C) |= 0x10;
    fn_800FE8C0(mvpl, 1, 0);
}

void fn_800EAD04(void* mvpl) {
    u8* global = lbl_802C6280;
    switch (*(u8*)((char*)mvpl + 0x95)) {
    case 0:
        if (*(u8*)((char*)lbl_803381B0 + 0x5244E) == 0)
            fn_8019C7CC(mvpl);
        break;
    case 1:
        if (!(lbl_803381B0[0xA70 / 4] & 0x08000000))
            fn_8019C7CC(mvpl);
        break;
    case 2:
        break;
    case 3:
        if (global[0x10E4] != 0)
            fn_8019C7CC(mvpl);
        break;
    }
}

INCLUDE_ASM(fn_800EAD94)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EAD94.s"
}

INCLUDE_ASM(fn_800EADE0)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EADE0.s"
}

void fn_800EAF2C(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_802254AC[];
    lbl_802254AC[*(u8*)((char*)mvpl + 0x91)](mvpl);
}

INCLUDE_ASM(fn_800EAF64)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EAF64.s"
}

INCLUDE_ASM(fn_800EB188)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EB188.s"
}

INCLUDE_ASM(fn_800EB7D8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EB7D8.s"
}

INCLUDE_ASM(fn_800EB9AC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EB9AC.s"
}

INCLUDE_ASM(fn_800EBA14)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EBA14.s"
}

void fn_800EBAC0(void) {
}

void fn_800EBAC4(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_802254F0[];
    lbl_802254F0[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

INCLUDE_ASM(fn_800EBAFC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EBAFC.s"
}

void fn_800EBD30(void* mvpl) {
    u8* global = lbl_802C6280;
    u32 flags;

    if (*(u32*)(global + 0x8C) & 0x10) {
        flags = *(u32*)((char*)mvpl + 0x8C);
        flags = (flags | 0x10) & ~0x700;
    } else {
        flags = *(u32*)((char*)mvpl + 0x8C);
        flags = (flags & ~0x10) | 0x700;
    }

    *(u32*)((char*)mvpl + 0x8C) = flags;
    *(u8*)((char*)mvpl + 0x277) = *(u8*)(global + 0x277);
}

void fn_800EBD70(void* mvpl) {
    fn_8019C7CC(mvpl);
}

void fn_800EBD90(void* mvpl) {
    fn_8019C7CC(mvpl);
}

void fn_800EBDB0(void* mvpl) {
    fn_8019C7CC(mvpl);
}

void fn_800EBDD0(void* mvpl) {
    fn_800E36CC(mvpl);
}

void fn_800EBDF0(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_8022550C[];
    lbl_8022550C[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

INCLUDE_ASM(fn_800EBE28)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EBE28.s"
}

INCLUDE_ASM(fn_800EBE88)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EBE88.s"
}

INCLUDE_ASM(fn_800EBF2C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EBF2C.s"
}

void fn_800EBF7C(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_80225518[];
    lbl_80225518[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

INCLUDE_ASM(fn_800EBFB4)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EBFB4.s"
}

INCLUDE_ASM(fn_800EC008)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC008.s"
}

void fn_800EC154(void* object) {
    extern const float lbl_8020238C[];
    extern const float lbl_80202390[];
    extern const float lbl_80202394[];
    float* value = (float*)((char*)object + 0x7c);
    u8* timer = (u8*)object + 0x277;
    *value += *(float*)((char*)lbl_803381B0 + 0x52484) * lbl_8020238C[0];
    if (*value >= lbl_80202390[0]) {
        *value = lbl_80202394[0];
    }
    *timer -= 8;
    if (*timer <= 7) {
        fn_8019C7CC(object);
    }
}

void fn_800EC1CC(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_80225524[];
    lbl_80225524[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

void fn_800EC204(void* mvpl) {
    extern void fn_800FE8C0(void*, int, int);
    *(u8*)((char*)mvpl + 0x277) = 0x80;
    *(u32*)((char*)mvpl + 0x8C) |= 0x10;
    fn_800FE8C0(mvpl, 1, 0);
}

INCLUDE_ASM(fn_800EC244)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC244.s"
}

void fn_800EC30C(void* mvpl) {
    u8* state_ptr = (u8*)((char*)mvpl + 0x277);
    *state_ptr -= 0xC;
    if (*state_ptr <= 0xB) {
        fn_8019C7CC(mvpl);
    }
}

void fn_800EC344(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_80225530[];
    lbl_80225530[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

INCLUDE_ASM(fn_800EC37C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC37C.s"
}

INCLUDE_ASM(fn_800EC3D8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC3D8.s"
}

INCLUDE_ASM(fn_800EC52C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC52C.s"
}

void fn_800EC6F4(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_80225574[];
    lbl_80225574[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

INCLUDE_ASM(fn_800EC72C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC72C.s"
}

INCLUDE_ASM(fn_800EC78C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC78C.s"
}

void fn_800EC864(void* mvpl) {
    u8* state_ptr = (u8*)((char*)mvpl + 0x277);
    *state_ptr -= 0x8;
    if (*state_ptr <= 0x7) {
        fn_8019C7CC(mvpl);
    }
}

INCLUDE_ASM(fn_800EC89C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC89C.s"
}

void fn_800EC8E8(void* mvpl) {
    u8 state = *(u8*)((char*)mvpl + 0x90);
    float value = *(float*)((char*)mvpl + 0x70);

    *(volatile u8*)((char*)mvpl + 0x90) = state + 1;
    *(volatile float*)((char*)mvpl + 0xAC) = value;
}

INCLUDE_ASM(fn_800EC900)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC900.s"
}

void fn_800ECB04(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800ECB10(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800ECB1C(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_80225590[];
    lbl_80225590[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

void fn_800ECB54(void* mvpl) {
    extern void fn_800FE8C0(void*, int, int);
    u32 flags = *(u32*)((char*)mvpl + 0x8C);
    flags = (flags | 0x10) & ~0x40000;
    *(u32*)((char*)mvpl + 0x8C) = flags;
    fn_800FE8C0(mvpl, 1, 0);
}

INCLUDE_ASM(fn_800ECB90)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ECB90.s"
}

void fn_800ECC90(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_80225598[];
    lbl_80225598[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

void fn_800ECCC8(void* mvpl) {
    *(u8*)((char*)mvpl + 0x93) = 10;
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800ECCDC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ECCDC.s"
}

void fn_800ECDD8(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800ECDE4(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800ECDF0(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_802255A8[];
    extern Handler lbl_802255B8[];
    switch (*(u8*)((char*)mvpl + 0x94)) {
    case 0x1b:
    case 0x24:
        lbl_802255A8[*(u8*)((char*)mvpl + 0x90)](mvpl);
        break;
    case 0x2c:
    case 0x5b:
        lbl_802255B8[*(u8*)((char*)mvpl + 0x90)](mvpl);
        break;
    }
}

void fn_800ECE78(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800ECE84)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ECE84.s"
}

INCLUDE_ASM(fn_800ED040)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ED040.s"
}

void fn_800ED180(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800ED18C(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800ED198(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_802255C8[];
    lbl_802255C8[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

INCLUDE_ASM(fn_800ED1D0)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ED1D0.s"
}

INCLUDE_ASM(fn_800ED9EC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ED9EC.s"
}

INCLUDE_ASM(fn_800EDDDC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EDDDC.s"
}

INCLUDE_ASM(fn_800EDE94)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EDE94.s"
}

INCLUDE_ASM(fn_800EE084)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE084.s"
}

void fn_800EE210(void* mvpl) {
    short i;
    void** actors = (void**)((u8*)mvpl + 0x808);

    for (i = 0; i < 6; i++) {
        if (actors[i] != 0) {
            if (*(u32*)((u8*)mvpl + 0x8C) & 4) {
                *(u32*)((u8*)actors[i] + 0x8C) |= 4;
            } else {
                *(u32*)((u8*)actors[i] + 0x8C) &= ~4;
            }
        }
    }
}

void fn_800EE260(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_802255D0[];
    lbl_802255D0[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

void fn_800EE298(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
    *(u32*)((char*)mvpl + 0x8C) &= ~4;
}

void fn_800EE2B0(void) {
}

void fn_800EE2B4(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EE2C0(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EE2CC(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_802255E0[];
    lbl_802255E0[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

void fn_800EE304(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EE310(void* mvpl) {
    if (lbl_803381B0[0xA70 / 4] & 0x08000000) {
        u32* flags = *(u32**)((char*)mvpl + 0x304);
        *flags &= ~0x04000000;
    } else {
        u32* flags = *(u32**)((char*)mvpl + 0x304);
        *flags |= 0x04000000;
    }
}

void fn_800EE348(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EE354(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EE360(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_802255F0[];
    lbl_802255F0[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

INCLUDE_ASM(fn_800EE398)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE398.s"
}

INCLUDE_ASM(fn_800EE58C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE58C.s"
}

INCLUDE_ASM(fn_800EE754)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE754.s"
}

void fn_800EE918(void* object) {
    extern u32 fn_8019D630(void);
    extern float fn_8019D704(void);
    if ((u8)(fn_8019D630() % 3) == 0) {
        *(float*)((char*)object + 0x60) += fn_8019D704() * *(float*)((char*)object + 0xa8);
        *(float*)((char*)object + 0x64) += fn_8019D704() * *(float*)((char*)object + 0xa8);
        *(float*)((char*)object + 0x68) += fn_8019D704() * *(float*)((char*)object + 0xa8);
    }
}

void fn_800EE9A8(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EE9B4(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EE9C0)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE9C0.s"
}

void fn_800EEA0C(void* mvpl) {
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern const float lbl_80202588[];
    extern const float lbl_8020258C[];
    void* child = fn_800F47C8(-1, 0x40003, 0xB6, 0, lbl_8020258C[0], 0xFF,
                            *(float*)((char*)mvpl + 0x60),
                            *(float*)((char*)mvpl + 0x64) - lbl_80202588[0],
                            *(float*)((char*)mvpl + 0x68), 0x1000202, 0);
    *(void**)((char*)mvpl + 0x808) = child;
    **(u32**)((char*)mvpl + 0x304) |= 0x04000000;
    **(u32**)((char*)child + 0x304) &= ~0x04000000;
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EEAA8(void) {
}

INCLUDE_ASM(fn_800EEAAC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EEAAC.s"
}

INCLUDE_ASM(fn_800EEBA8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EEBA8.s"
}

void fn_800EECA4(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_80225610[];
    lbl_80225610[*(u8*)((char*)mvpl + 0x91)](mvpl);
}

void fn_800EECDC(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EECE8(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EECF4(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_8022561C[];
    lbl_8022561C[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

void fn_800EED2C(void* mvpl) {
    if (*(u8*)((char*)mvpl + 0x95) == 0) {
        u32* flags = *(u32**)((char*)mvpl + 0x304);
        *flags &= 0xFBFFFFFF;
    }
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EED54(void* mvpl) {
    extern void fn_800EED98(void*);
    extern void fn_800EEEBC(void*);
    int state = *(u8*)((char*)mvpl + 0x95);

    if (state == 1) {
        goto call_one;
    }
    if (state <= 1) {
        goto done;
    }
    if (state == 2) {
        goto call_two;
    }
    goto done;

call_one:
        fn_800EED98(mvpl);
        goto done;
call_two:
        fn_800EEEBC(mvpl);
done:
    return;
}

INCLUDE_ASM(fn_800EED98)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EED98.s"
}

void fn_800EEEBC(void* mvpl) {
    extern const float lbl_802025C8[];
    switch (*(u8*)((char*)mvpl + 0x91)) {
    case 0:
        *(short*)((char*)mvpl + 0x9e) = 0;
        break;
    case 1:
        *(float*)((char*)mvpl + 0x74) -= lbl_802025C8[0];
        *(float*)((char*)mvpl + 0x60) += *(float*)((char*)mvpl + 0x7ac);
        *(float*)((char*)mvpl + 0x64) += *(float*)((char*)mvpl + 0x7b0);
        *(float*)((char*)mvpl + 0x68) += *(float*)((char*)mvpl + 0x7b4);
        if ((*(short*)((char*)mvpl + 0x9e))++ >= *(short*)((char*)mvpl + 0x9c))
            fn_8019C7CC(mvpl);
        break;
    }
}

void fn_800EEF5C(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EEF68(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EEF74)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EEF74.s"
}

void fn_800EF018(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EF024)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF024.s"
}

void fn_800EF1B0(void* mvpl) {
    register u8 value asm("r9") = *(u8*)((char*)mvpl + 0x91);
    if (value != 0) {
        return;
    }
    *(u8*)((char*)mvpl + 0x91) = value + 1;
    *(u8*)((char*)mvpl + 0x277) = 0x80;
    *(u32*)((char*)mvpl + 0x8C) |= 0x10;
}

void fn_800EF1DC(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF1E8(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF1F4(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_8022564C[];
    lbl_8022564C[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

void fn_800EF22C(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF238(void) {
}

void fn_800EF23C(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF248(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF254(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_8022565C[];
    lbl_8022565C[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

INCLUDE_ASM(fn_800EF28C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF28C.s"
}

INCLUDE_ASM(fn_800EF2FC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF2FC.s"
}

void fn_800EF420(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EF42C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF42C.s"
}

void fn_800EF488(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_8022566C[];
    lbl_8022566C[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

void fn_800EF4C0(void* mvpl) {
    *(u8*)((char*)mvpl + 0x277) = 0x80;
    *(u32*)((char*)mvpl + 0x8C) |= 0x10;
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF4E0(void* mvpl) {
    extern void fn_801A7E7C(void*, int, int, int, int, int);
    fn_801A7E7C(mvpl, 0x10, 2, 4, 0x18, 0x10);
}

void fn_800EF514(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF520(void* mvpl) {
    fn_8019C7CC(mvpl);
}

void fn_800EF540(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_8022567C[];
    lbl_8022567C[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

INCLUDE_ASM(fn_800EF578)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF578.s"
}

INCLUDE_ASM(fn_800EF7A8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF7A8.s"
}

void fn_800EFB80(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EFB8C(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EFB98(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_8022568C[];
    lbl_8022568C[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

INCLUDE_ASM(fn_800EFBD0)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EFBD0.s"
}

INCLUDE_ASM(fn_800EFD2C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EFD2C.s"
}

void fn_800F01D8(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800F01E4(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800F01F0(void) {
}
