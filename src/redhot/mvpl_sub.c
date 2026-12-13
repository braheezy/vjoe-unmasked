#include "include_asm.h"

typedef unsigned char u8;
typedef unsigned int u32;

extern int fn_800E36CC(unsigned char*);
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

void* fn_800E8E18(void* value, unsigned int size) {
    typedef struct Entry { char* start; char* end; } Entry;
    extern int fn_800E900C(const void*, const void*);
    extern void func_801B803C(void*, unsigned int, unsigned int,
                             int (*)(const void*, const void*));
    Arena* arena = (Arena*)value;
    char* start = arena->next;
    char* end;
    Entry* entry = (Entry*)arena->end - arena->count;
    unsigned int i;

    size = (size + 31) & ~31;
    end = start + size;
    for (i = 0; i < arena->count; i++, entry++) {
        if (entry->start < end && start < entry->end) {
            start = entry->end;
            end = start + size;
        } else {
            break;
        }
    }
    entry = (Entry*)((char*)arena->end - (arena->count + 1) * 8);
    if (end > (char*)entry) return 0;
    {
        entry->end = end;
        entry->start = start;
        arena->used = arena->used + size + 8;
        arena->count++;
        func_801B803C(entry, arena->count, sizeof(Entry), fn_800E900C);
        return start;
    }
}

void fn_800E8F20(void* value, void* address) {
    typedef struct Entry { char* start; char* end; } Entry;
    extern char lbl_8020216C[];
    extern int fn_800E900C(const void*, const void*);
    extern void func_801B803C(void*, unsigned int, unsigned int,
                             int (*)(const void*, const void*));
    Arena* arena = (Arena*)value;
    Entry* entry = (Entry*)arena->end - arena->count;
    unsigned int i;

    for (i = 0; i < arena->count; i++, entry++) {
        if (entry->start == address) break;
    }
    if (i == arena->count)
        debug_panic(lbl_80202104, 180, lbl_8020216C);
    {
        unsigned int size = entry->end - entry->start;
        arena->used = arena->used - size - 8;
    }
    ((volatile Entry*)entry)->end = 0;
    ((volatile Entry*)entry)->start = 0;
    func_801B803C((Entry*)arena->end - arena->count, arena->count,
                  sizeof(Entry), fn_800E900C);
    arena->count--;
}

int fn_800E900C(const void* lhs, const void* rhs) {
    extern char lbl_80202180[];
    void* a = *(void* const*)lhs;
    void* b = *(void* const*)rhs;
    if ((unsigned long)a > (unsigned long)b) return 1;
    else {
        if ((unsigned long)a < (unsigned long)b) return -1;
        debug_panic(lbl_80202104, 0xD4, lbl_80202180);
        return 0;
    }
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

float fn_800E93E8(float current, float target, float limit) {
    return fn_800E9408(current, target, limit);
}

float fn_800E9408(float current, float target, float limit) {
    extern const float lbl_802021F0[];
    extern const float lbl_802021F4[];
    extern const float lbl_802021F8[];
    extern const float lbl_802021FC[];
    float delta = target - current;
    while (delta >= lbl_802021F0[0]) {
        delta -= lbl_802021F4[0];
    }
    while (delta <= lbl_802021F8[0]) {
        delta += lbl_802021F4[0];
    }
    if (delta > lbl_802021FC[0]) {
        if (delta < limit) {
            limit = delta;
        }
    } else {
        if (delta > -limit) {
            limit = -delta;
        }
    }
    if (delta >= lbl_802021FC[0]) {
        return limit;
    }
    return -limit;
}

float fn_800E94BC(float current, float target, float limit) {
    extern const float lbl_80202200[];
    float delta = target - current;
    if (delta > lbl_80202200[0]) {
        if (delta < limit) limit = delta;
    } else {
        if (delta > -limit) limit = -delta;
    }
    if (delta >= lbl_80202200[0]) return limit;
    return -limit;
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

int fn_800E95A8(void* lhs, void* rhs) {
    extern float fn_800E91BC(void*, void*);
    extern const float lbl_80202210[];
    extern const float lbl_80202214[];
    extern const float lbl_80202218[];
    extern const float lbl_8020221C[];
    extern const float lbl_80202220[];
    int result;
    float angle = fn_800E91BC((char*)lhs + 0x60, (char*)rhs + 0x60) -
                  *(float*)((char*)lhs + 0x70);
    while (angle >= lbl_80202210[0]) {
        angle -= lbl_80202214[0];
    }
    while (angle <= lbl_80202218[0]) {
        angle += lbl_80202214[0];
    }
    result = 0;
    if (!(angle < lbl_8020221C[0] || angle > lbl_80202220[0])) {
        result = 1;
    }
    return result;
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

void fn_800E9730(void* value, float* delta, int mode_arg, int flags) {
    extern int fn_800EA708(void**, int, int);
    extern void fn_800E9AD8(void*, float*, int);
    extern void fn_800E9C34(void*, float*, int);
    extern const float lbl_8020223C[];
    register int mode asm("r29") = mode_arg;
    void* objects[256];
    register float step asm("fr31") = *(float*)((char*)lbl_803381B0 + 0x52484);
    u32* active = (u32*)((char*)lbl_803381B0 + 0x4c2e0);
    register int count asm("r28");
    short i;

    count = fn_800EA708(objects, 0x2003, 0x80);
    for (i = 0; i < count; i++) {
        register int index asm("r0") = i * 4;
        register void** entries asm("r9") = objects;
        void* object = *(void**)((char*)entries + index);
        register void* owner asm("r11") = *(void**)((char*)object + 0x30c);
        if (owner != value) continue;
        if (*(u8*)((char*)object + 0x97) != 1 ||
            (*(u8*)((char*)object + 0x7e7) == 0 &&
             *(float*)((char*)object + 0x7ec) < step * lbl_8020223C[0])) {
            fn_800E9AD8(object, delta, mode);
            continue;
        }
        *(float*)((char*)object + 0x1b8) += delta[1];
        *(float*)((char*)object + 0x260) += delta[1];
        if (mode != 1) continue;
        {
            char* state = (char*)lbl_803381B0;
            *(float*)(state + 0x19ec) += delta[1];
            *(float*)(state + 0x1abc) += delta[1];
            if (!(*(u32*)((char*)object + 0x174) & 0x21)) {
                *(float*)(state + 0x19e8) += delta[0];
                *(float*)(state + 0x19f0) += delta[2];
                *(float*)(state + 0x1ab8) += delta[0];
                *(float*)(state + 0x1ac0) += delta[2];
            }
        }
    }
    if (flags & 1) {
        for (i = 0; i < lbl_803381B0[0x44 / 4]; i++) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                void* object = (char*)*(void**)((char*)lbl_803381B0 + 0x10) + i * 0x388;
                if (*(u32*)((char*)object + 0xd0) & 0x1000) continue;
                if (*(u32*)((char*)object + 0xd0) & 0x200000) continue;
                if (!(*(u32*)((char*)object + 0x300) & 1)) continue;
                if (*(void**)((char*)object + 0x374) != value) continue;
                fn_800E9C34(object, delta, mode);
            }
        }
    }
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

void fn_800E9A04(int index, float* delta, int mode) {
    extern int fn_800DDBAC(int, void*, void**, short*);
    extern int fn_800EA708(void**, int, int);
    extern int fn_800DE5C4(float*, void*, float*, float*, float*);
    extern void fn_800E9AD8(void*, float*, int);
    void* table;
    short available;
    void* objects[256];
    char* region;
    int count;
    short i;

    fn_800DDBAC(7, 0, &table, &available);
    region = (char*)table + index * 0x60;
    if (*(u32*)region & 1) {
        count = fn_800EA708(objects, 0x2003, 0x80);
        for (i = 0; i < count; i++) {
            void* object = objects[i];
            if (!(*(u32*)((char*)object + 0x178) & 0x200000)) {
                if (fn_800DE5C4((float*)((char*)object + 0x19c), *(void**)(region + 0x2c),
                               (float*)(region + 4), (float*)(region + 0x10),
                               (float*)(region + 0x1c))) {
                    fn_800E9AD8(object, delta, mode);
                }
            }
        }
    }
}

void fn_800E9AD8(void* object, float* delta, int mode) {
    extern const float lbl_80202240[];
    if (*(int*)((char*)object + 0x250) == 0) {
        if (object == (void*)lbl_802C6280 &&
            (*(u32*)((char*)object + 0x8c) & 0x02000000)) return;
        if (*(float*)((char*)object + 0x64) <=
            *(float*)((char*)object + 0x2d4) + lbl_80202240[0]) {
            *(float*)((char*)object + 0x184) += delta[0];
            *(float*)((char*)object + 0x188) += delta[1];
            *(float*)((char*)object + 0x18c) += delta[2];
            *(float*)((char*)object + 0x60) += delta[0];
            *(float*)((char*)object + 0x64) += delta[1];
            *(float*)((char*)object + 0x68) += delta[2];
            *(float*)((char*)object + 0x2d4) += delta[1];
        }
        *(float*)((char*)object + 0x1b8) += delta[1];
        *(float*)((char*)object + 0x260) += delta[1];
    }
    if (object == (void*)lbl_802C6280 && mode == 1) {
        char* state = (char*)lbl_803381B0;
        *(float*)(state + 0x19ec) += delta[1];
        *(float*)(state + 0x1abc) += delta[1];
        if (!(*(u32*)((char*)object + 0x174) & 0x21)) {
            *(float*)(state + 0x19e8) += delta[0];
            *(float*)(state + 0x19f0) += delta[2];
            *(float*)(state + 0x1ab8) += delta[0];
            *(float*)(state + 0x1ac0) += delta[2];
        }
    }
}

void fn_800E9C34(void* object, float* delta, int mode) {
    extern const float lbl_80202244[];
    if (*(int*)((char*)object + 0x258) != 0) return;
    if (*(float*)((char*)object + 0x44) <=
        *(float*)((char*)object + 0x364) + lbl_80202244[0]) {
        *(float*)((char*)object + 0x264) += delta[0];
        *(float*)((char*)object + 0x268) += delta[1];
        *(float*)((char*)object + 0x26c) += delta[2];
        *(float*)((char*)object + 0x40) += delta[0];
        *(float*)((char*)object + 0x44) += delta[1];
        *(float*)((char*)object + 0x48) += delta[2];
        *(float*)((char*)object + 0x364) += delta[1];
    }
    *(float*)((char*)object + 0x298) += delta[1];
    *(float*)((char*)object + 0x50) += delta[1];
    *(u32*)((char*)object + 0x2fc) &= ~1;
}

float fn_800E9CF8(float lhs, float rhs) {
    extern const float lbl_80202248[], lbl_8020224C[], lbl_80202250[];
    extern float fn_800EA2D4(float);
    float delta = lhs - rhs;
    if (delta <= lbl_80202248[0]) delta += lbl_8020224C[0];
    if (delta >= lbl_80202250[0]) delta -= lbl_8020224C[0];
    return fn_800EA2D4(delta);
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

void fn_800E9DD0(float* a, float* b, float* c, float* d, float* out, float t, float tension) {
    extern void fn_800E9EF8(float*, float*, float*, float*, float);
    extern float fn_800E9E94(float, float, float, float, float);
    float first[3];
    float second[3];
    fn_800E9EF8(a, b, c, first, tension);
    fn_800E9EF8(b, c, d, second, tension);
    out[0] = fn_800E9E94(first[0], b[0], c[0], second[0], t);
    out[1] = fn_800E9E94(first[1], b[1], c[1], second[1], t);
    out[2] = fn_800E9E94(first[2], b[2], c[2], second[2], t);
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

extern const float lbl_80202268[], lbl_80202278[];

float fn_800E9F74(float value, int places) {
    unsigned char digits[256];
    int sign;
    int whole;
    int digit;
    short i;
    float fraction;
    if (value < lbl_80202268[0]) {
        value = -value;
        sign = -1;
    } else {
        sign = 1;
    }
    whole = (int)value;
    fraction = value - whole;
    if (places != 0) {
        digits[0] = 0;
        for (i = 0; i < places; i++) {
            fraction *= 10.0f;
            digit = (int)fraction;
            digits[i + 1] = digit;
            fraction -= digit;
        }
        if (digits[places] > 4) {
            digits[places - 1]++;
        }
        digits[places] = 0;
        fraction = 0.0f;
        for (i = places - 1; i >= 0; i--) {
            fraction /= lbl_80202278[0];
            fraction += (unsigned int)digits[i];
        }
        fraction += whole;
        return fraction * sign;
    }
    return (float)whole * sign;
}

void fn_800EA148(float* matrix) {
    extern const float lbl_80202290[];
    if (__builtin_fabs(matrix[0]) <= 0.00000011920928955078125)
        matrix[0] = lbl_80202290[0];
    if (__builtin_fabs(matrix[1]) <= 0.00000011920928955078125)
        matrix[1] = lbl_80202290[0];
    if (__builtin_fabs(matrix[2]) <= 0.00000011920928955078125)
        matrix[2] = lbl_80202290[0];
    if (__builtin_fabs(matrix[3]) <= 0.00000011920928955078125)
        matrix[3] = lbl_80202290[0];
    if (__builtin_fabs(matrix[4]) <= 0.00000011920928955078125)
        matrix[4] = lbl_80202290[0];
    if (__builtin_fabs(matrix[5]) <= 0.00000011920928955078125)
        matrix[5] = lbl_80202290[0];
    if (__builtin_fabs(matrix[6]) <= 0.00000011920928955078125)
        matrix[6] = lbl_80202290[0];
    if (__builtin_fabs(matrix[7]) <= 0.00000011920928955078125)
        matrix[7] = lbl_80202290[0];
    if (__builtin_fabs(matrix[8]) <= 0.00000011920928955078125)
        matrix[8] = lbl_80202290[0];
    if (__builtin_fabs(matrix[9]) <= 0.00000011920928955078125)
        matrix[9] = lbl_80202290[0];
    if (__builtin_fabs(matrix[10]) <= 0.00000011920928955078125)
        matrix[10] = lbl_80202290[0];
    if (__builtin_fabs(matrix[11]) <= 0.00000011920928955078125)
        matrix[11] = lbl_80202290[0];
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

void fn_800EA3D0(float* input, float* output) {
    extern void fn_801C8CC4(const float*, float*);
    extern const double lbl_802022A8[];
    extern const float lbl_802022B0[], lbl_802022B4[];

    if (__builtin_fabs(input[0]) <= lbl_802022A8[0] &&
        __builtin_fabs(input[1]) <= lbl_802022A8[0] &&
        __builtin_fabs(input[2]) <= lbl_802022A8[0]) {
        output[0] = lbl_802022B0[0];
        output[1] = lbl_802022B4[0];
        output[2] = lbl_802022B0[0];
    } else {
        if (__builtin_fabs(input[0]) <= lbl_802022A8[0])
            input[0] = lbl_802022B0[0];
        if (__builtin_fabs(input[1]) <= lbl_802022A8[0])
            input[1] = lbl_802022B0[0];
        if (__builtin_fabs(input[2]) <= lbl_802022A8[0])
            input[2] = lbl_802022B0[0];
        fn_801C8CC4(input, output);
    }
}

void fn_800EA4BC(const float* a, const float* b, float* out) {
    extern void fn_801C8D6C(const float*, const float*, float*);
    extern const double lbl_802022B8[];
    extern const float lbl_802022C0[], lbl_802022C4[];
    if ((__builtin_fabs(a[0]) < lbl_802022B8[0] &&
         __builtin_fabs(a[1]) < lbl_802022B8[0] &&
         __builtin_fabs(a[2]) < lbl_802022B8[0]) ||
        (__builtin_fabs(b[0]) < lbl_802022B8[0] &&
         __builtin_fabs(b[1]) < lbl_802022B8[0] &&
         __builtin_fabs(b[2]) < lbl_802022B8[0])) {
        out[0] = lbl_802022C0[0];
        out[1] = lbl_802022C4[0];
        out[2] = lbl_802022C0[0];
    } else {
        fn_801C8D6C(a, b, out);
    }
}

void fn_800EA56C(void* value, u8 a, u8 b, u8 c, u8 d) {
    typedef struct MvplFields {
        u8 pad[0x8C]; u32 flags; u8 pad90[0x1E4];
        u8 a, b, c, d;
    } MvplFields;
    MvplFields* mvpl = value;
    mvpl->flags |= 0x10;
    mvpl->a = a;
    mvpl->b = b;
    mvpl->c = c;
    mvpl->d = d;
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

void fn_800EA618(void* destination, void* object, int index) {
    extern void* fn_8019D610(void*, int);
    if (object != 0) {
        *(void**)destination = object;
        *(int*)((char*)destination + 8) = index;
        switch (index) {
        case -1:
            *(void**)((char*)destination + 4) = object;
            break;
        case -2:
            *(void**)((char*)destination + 4) = (char*)lbl_803381B0 + 0x4e1bc;
            break;
        case -3:
            *(void**)((char*)destination + 4) = (char*)lbl_803381B0 + 0x1dfc;
            break;
        default:
            *(void**)((char*)destination + 4) = fn_8019D610(*(void**)((char*)object + 0x84), index);
            break;
        }
    } else {
        if (index == -3) {
            char* base = (char*)lbl_803381B0;
            if (*(int*)(base + 0xa70) < 0) {
                *(int*)((char*)destination + 8) = index;
                *(void* volatile*)((char*)destination + 4) = base + 0x1dfc;
                *(void* volatile*)destination = object;
            } else {
                *(int*)((char*)destination + 8) = -2;
                *(void* volatile*)((char*)destination + 4) = base + 0x4e1bc;
                *(void* volatile*)destination = object;
            }
        } else {
            char* base = (char*)lbl_803381B0;
            *(int*)((char*)destination + 8) = -2;
            *(void**)destination = object;
            *(void**)((char*)destination + 4) = base + 0x4e1bc;
        }
    }
}

int fn_800EA708(void** output, int required, int excluded) {
    short i;
    short count = 0;
    void* object;
    for (i = 0; i < *(u32*)((char*)lbl_803381B0 + 0x3c); i++) {
        object = *(char**)((char*)lbl_803381B0 + 8) + i * 0xa88;
        if ((*(u32*)((char*)object + 0x8c) & required) == required &&
            !(*(u32*)((char*)object + 0x8c) & excluded)) {
            output[count] = object;
            count++;
            if (count > 255) return count;
        }
    }
    for (i = 0; i < *(u32*)((char*)lbl_803381B0 + 0x38); i++) {
        object = *(char**)((char*)lbl_803381B0 + 4) + i * 0x1270;
        if ((*(u32*)((char*)object + 0x8c) & required) == required &&
            !(*(u32*)((char*)object + 0x8c) & excluded)) {
            output[count] = object;
            count++;
            if (count > 255) return count;
        }
    }
    for (i = 0; i < *(u32*)((char*)lbl_803381B0 + 0x34); i++) {
        object = *(char**)((char*)lbl_803381B0 + 0) + i * 0xfa8;
        if ((*(u32*)((char*)object + 0x8c) & required) == required &&
            !(*(u32*)((char*)object + 0x8c) & excluded)) {
            output[count] = object;
            count++;
            if (count > 255) return count;
        }
    }
    object = lbl_802C6280;
    if ((*(u32*)((char*)object + 0x8c) & required) == required &&
        !(*(u32*)((char*)object + 0x8c) & excluded)) {
        output[count] = object;
        count++;
        if (count > 255) return count;
    }
    return count;
}

int fn_800EA898(void** output, int required, int excluded) {
    short i;
    short count = 0;
    void* object;
    if (!(lbl_803381B0[0xa80 / 4] & 0x00400000)) {
        for (i = 0; i < *(u32*)((char*)lbl_803381B0 + 0x3c); i++) {
            object = *(char**)((char*)lbl_803381B0 + 8) + i * 0xa88;
            if ((*(u32*)((char*)object + 0x8c) & required) == required &&
                !(*(u32*)((char*)object + 0x8c) & excluded)) {
                output[count] = object;
                count++;
                if (count > 255) return count;
            }
        }
    }
    if (!(lbl_803381B0[0xa80 / 4] & 0x00800000)) {
        for (i = 0; i < *(u32*)((char*)lbl_803381B0 + 0x38); i++) {
            object = *(char**)((char*)lbl_803381B0 + 4) + i * 0x1270;
            if ((*(u32*)((char*)object + 0x8c) & required) == required &&
                !(*(u32*)((char*)object + 0x8c) & excluded)) {
                output[count] = object;
                count++;
                if (count > 255) return count;
            }
        }
    }
    if (!(lbl_803381B0[0xa80 / 4] & 0x01000000)) {
        for (i = 0; i < *(u32*)((char*)lbl_803381B0 + 0x34); i++) {
            object = *(char**)((char*)lbl_803381B0 + 0) + i * 0xfa8;
            if ((*(u32*)((char*)object + 0x8c) & required) == required &&
                !(*(u32*)((char*)object + 0x8c) & excluded)) {
                output[count] = object;
                count++;
                if (count > 255) return count;
            }
        }
    }
    if (!(lbl_803381B0[0xa80 / 4] & 0x02000000)) {
        object = lbl_802C6280;
        if ((*(u32*)((char*)object + 0x8c) & required) == required &&
            !(*(u32*)((char*)object + 0x8c) & excluded)) {
            output[count] = object;
            count++;
            if (count > 255) return count;
        }
    }
    return count;
}

int fn_800EAA5C(void** output, int required, int excluded) {
    short count = 0;
    short i;
    char* object;
    if (!(lbl_803381B0[0xa80 / 4] & 0x10000)) {
        for (i = 0; i < lbl_803381B0[0x3c / 4]; i++) {
            object = *(char**)((char*)lbl_803381B0 + 8) + i * 0xa88;
            if ((*(u32*)(object + 0x8c) & required) == required &&
                !(*(u32*)(object + 0x8c) & excluded)) {
                output[count] = object;
            count++;
                if (count >= 256) return count;
            }
        }
    }
    if (!(lbl_803381B0[0xa80 / 4] & 0x20000)) {
        for (i = 0; i < lbl_803381B0[0x38 / 4]; i++) {
            object = *(char**)((char*)lbl_803381B0 + 4) + i * 0x1270;
            if ((*(u32*)(object + 0x8c) & required) == required &&
                !(*(u32*)(object + 0x8c) & excluded)) {
                output[count] = object;
            count++;
                if (count >= 256) return count;
            }
        }
    }
    for (i = 0; i < lbl_803381B0[0x34 / 4]; i++) {
        object = *(char**)lbl_803381B0 + i * 0xfa8;
        if ((*(u32*)(object + 0x8c) & required) == required &&
            !(*(u32*)(object + 0x8c) & excluded)) {
            output[count] = object;
            count++;
            if (count >= 256) return count;
        }
    }
    if (!(lbl_803381B0[0xa80 / 4] & 0x80000)) {
        object = (char*)lbl_802C6280;
        if ((*(u32*)(object + 0x8c) & required) == required &&
            !(*(u32*)(object + 0x8c) & excluded)) {
            output[count] = object;
            count++;
            if (count >= 256) return count;
        }
    }
    return count;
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

void fn_800EAD94(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_8022549C[];
    *(float*)((char*)mvpl + 0x100) = *(float*)((char*)lbl_803381B0 + 0x52478);
    lbl_8022549C[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

void fn_800EADE0(void* mvpl) {
    extern void fn_800FE8C0(void*, int, int);
    extern void* fn_800DD9A0(void*, void*);
    extern int fn_800E348C(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern const float lbl_802022D0[], lbl_802022D4[], lbl_802022D8[];
    extern char lbl_802254B8[];
    u8* global = lbl_802C6280;

    *(u32*)((char*)mvpl + 0x8c) = (*(u32*)((char*)mvpl + 0x8c) | 0x700) & ~0x9000;
    if (*(u8*)((char*)mvpl + 0x95) != 0) {
        *(float*)((char*)mvpl + 0x70) = lbl_802022D0[0];
        fn_800FE8C0(mvpl, 1, 2);
    } else {
        *(float*)((char*)mvpl + 0x6c) = lbl_802022D4[0];
        fn_800DD9A0(mvpl, lbl_802254B8);
        *(float*)((char*)mvpl + 0x78) = lbl_802022D8[0];
        *(float*)((char*)mvpl + 0x7c) = lbl_802022D8[0];
        *(float*)((char*)mvpl + 0x80) = lbl_802022D8[0];
        if (*(u8*)((char*)mvpl + 0x94) == 0xf7) {
            u32* system = lbl_803381B0;
            int stage;
            *(u32*)((char*)mvpl + 0x17c) &= 0x87ffffff;
            stage = *(signed char*)((char*)system + 0x160);
            if (stage == 0)
                *(u32*)((char*)mvpl + 0x17c) |= 0x40000000;
            else if (stage == 6)
                *(u32*)((char*)mvpl + 0x17c) |= 0x20000000;
            else if (stage == 7)
                *(u32*)((char*)mvpl + 0x17c) |= 0x08000000;
            else if (stage == 8)
                *(u32*)((char*)mvpl + 0x17c) |= 0x10000000;
        }
        fn_800E348C(mvpl, 0, 0, 1, 0);
        if (global[0x90] == 2)
            fn_800FE8C0(mvpl, 2, 0);
        else
            fn_800FE8C0(mvpl, 1, 0);
    }
}

void fn_800EAF2C(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_802254AC[];
    lbl_802254AC[*(u8*)((char*)mvpl + 0x91)](mvpl);
}

void fn_800EAF64(void* mvpl) {
    extern int fn_800E348C(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void fn_800EA618(void*, void*, int);
    extern void fn_800FE8C0(void*, int, int);
    extern float lbl_802022DC[], lbl_802022E0[], lbl_802022E4[];
    u8* global = lbl_802C6280;
    switch (*(u8*)((char*)mvpl + 0x92)) {
    case 0:
        if (*(float*)((char*)mvpl + 0x78) < lbl_802022DC[0])
            *(float*)((char*)mvpl + 0x78) += lbl_802022E0[0];
        else
            *(float*)((char*)mvpl + 0x78) = lbl_802022DC[0];
        if (*(float*)((char*)mvpl + 0x7c) < lbl_802022DC[0])
            *(float*)((char*)mvpl + 0x7c) += lbl_802022E0[0];
        else
            *(float*)((char*)mvpl + 0x7c) = lbl_802022DC[0];
        if (*(float*)((char*)mvpl + 0x80) < lbl_802022DC[0])
            *(float*)((char*)mvpl + 0x80) += lbl_802022E0[0];
        else
            *(float*)((char*)mvpl + 0x80) = lbl_802022DC[0];
        if (global[0x10e7] & 2) {
            fn_80129D10(0, 60);
            goto transition;
        }
        if (global[0x10e7] & 1) ++*(u8*)((char*)mvpl + 0x92);
        break;
    case 1:
        fn_800E348C(mvpl, 1, 0, 0, 6);
        fn_80129D10(0, 60);
        ++*(u8*)((char*)mvpl + 0x92);
    case 2:
        if (global[0x10e7] & 2) {
transition:
            *(float*)((char*)mvpl + 0x68) = *(float*)((char*)mvpl + 0x64) =
                *(float*)((char*)mvpl + 0x60) = lbl_802022E4[0];
            fn_800E348C(mvpl, 1, 0, 0, 6);
            fn_800EA618((char*)mvpl + 0x250, global, 7);
            *(u8*)((char*)mvpl + 0x92) = 3;
        }
        break;
    }
    fn_800E36CC(mvpl);
    if (global[0x90] == 1 && global[0x91] != 17) {
        fn_800FE8C0(mvpl, 2, 0);
    } else if (global[0x90] == 2 || global[0x90] == 6) {
        fn_800FE8C0(mvpl, 2, 0);
    } else if ((u32)*(float*)(global + 0xf4) > 7 && (global[0x10e7] & 2)) {
        fn_800FE8C0(mvpl, 1, 1);
    }
}

void fn_800EB188(unsigned char* mvpl) {
    typedef struct Vector { float x, y, z; } Vector;
    extern int fn_800E348C(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void fn_800F89C4(float*, void*);
    extern void fn_801C8A50(float*, float*, float*);
    extern void fn_801C8C60(float*, float*, float*);
    extern void fn_800EA618(void*, void*, int);
    extern float fn_800E9124(float*, float*);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800EBA14(void*, void*);
    extern void fn_800FE8C0(void*, int, int);
    extern void* fn_800FE970(void*, void*, int, float*, float, int, int);
    Vector movement;
    Vector angle;
    Vector from;
    Vector to;
    float matrix[12];
    Vector rotation;
    u8* global = lbl_802C6280;
    float step = *(float*)((char*)lbl_803381B0 + 0x52484);
    typedef struct Table { u8 pad[0x2940]; u8* entries[5]; } Table;
    u8* parent;
    u8* target;

    switch (mvpl[0x92]) {
    case 0:
        fn_800E348C(mvpl, 3, 0, 1, 0);
        fn_80129D10(0, 59);
        *(u32*)(mvpl + 0x8c) |= 0x40000;
        parent = *(u8**)(mvpl + 0x250);
        mvpl[0x794] = parent[0x794];
        *(float*)(mvpl + 0x70) = *(float*)(parent + 0x70);
        rotation = *(Vector*)(parent + 0x6c);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float*)(mvpl + 0x60), (float*)(mvpl + 0x60));
        fn_801C8C60((float*)(mvpl + 0x60), (float*)(parent + 0x60), (float*)(mvpl + 0x60));
        fn_800EA618(mvpl + 0x250, 0, 0);
        *(float*)(mvpl + 0x2e0) = *(float*)(parent + 0x2e0);
        *(Vector*)(mvpl + 0x25c) = *(Vector*)(mvpl + 0x60);
        *(float*)(mvpl + 0x2d4) = *(float*)(parent + 0x2d4);
        *(float*)(mvpl + 0x7ac) = *(float*)(global + 0x60);
        *(float*)(mvpl + 0x7b0) = *(float*)(global + 0x64) + 100.0f;
        if (*(float*)(global + 0x70) > 1.5707964f)
            *(float*)(mvpl + 0x7b4) = *(float*)(global + 0x68) - 500.0f;
        else
            *(float*)(mvpl + 0x7b4) = *(float*)(global + 0x68) + 500.0f;
        *(float*)(mvpl + 0x7c0) = -fn_800E9124((float*)(mvpl + 0x60), (float*)(mvpl + 0x7ac));
        *(float*)(mvpl + 0x6c) = 0.0f;
        *(float*)(mvpl + 0x74) = 0.0f;
        *(float*)(mvpl + 0x78) = 1.0f;
        *(float*)(mvpl + 0x7c) = 1.0f;
        *(float*)(mvpl + 0x80) = 1.0f;
        mvpl[0x2c0] = 0;
        *(float*)(mvpl + 0xa4) = 0.0f;
        *(short*)(mvpl + 0xa2) = 0;
        fn_800EBA14(mvpl, global);
        ++mvpl[0x92];
    case 1:
        *(float*)(mvpl + 0xa4) += step;
        if (*(float*)(mvpl + 0xa4) > 15.0f) ++mvpl[0x92];
        break;
    case 2:
        fn_800E348C(mvpl, 2, (u32)(*(float*)(mvpl + 0xf4) + 2.0f), 1, 6);
        *(u32*)(mvpl + 0x8c) |= 0x800000;
        mvpl[0x93] = 0;
        ++mvpl[0x92];
    case 3:
        if (!((Table*)global)->entries[mvpl[0x93]]) goto chase;
        *(float*)(mvpl + 0xa4) = 0.0f;
        *(float*)(mvpl + 0xac) = 0.0f;
        ++mvpl[0x92];
    case 4:
        target = ((Table*)global)->entries[mvpl[0x93]];
        if (target) {
            if (*(u32*)(target + 0x8c) & 1) {
                *(float*)(mvpl + 0x7ac) = *(float*)(target + 0x60);
                *(float*)(mvpl + 0x7b0) = *(float*)(target + 0x64) + 80.0f;
                *(float*)(mvpl + 0x7b4) = *(float*)(target + 0x68);
            } else {
                ((Table*)global)->entries[mvpl[0x93]] = 0;
            }
        }
chase:
        *(float*)(mvpl + 0xac) += step;
        from = *(Vector*)(mvpl + 0x60);
        from.x = 0.0f;
        to = *(Vector*)(mvpl + 0x7ac);
        to.x = 0.0f;
        if (fn_800E90A4((float*)&from, (float*)&to) <= 10000.0f ||
            *(float*)(mvpl + 0xac) > 100.0f) {
            mvpl[0x92] = 3;
            ++mvpl[0x93];
            if (mvpl[0x93] > 4) {
                mvpl[0x92] = 200;
                *(float*)(mvpl + 0xa8) = 228.0f;
            }
        }
        break;
    }
    fn_800E36CC(mvpl);
    movement.x = 0.0f;
    movement.y = 0.0f;
    movement.z = 20.0f;
    if (mvpl[0x92] < 200) {
        from = *(Vector*)(mvpl + 0x60);
        from.x = 0.0f;
        to = *(Vector*)(mvpl + 0x7ac);
        to.x = 0.0f;
        {
            float desired = -fn_800E9124((float*)&from, (float*)&to);
            *(float*)(mvpl + 0x7c0) += fn_800E93E8(*(float*)(mvpl + 0x7c0),
                desired, step * 0.13962634f);
        }
    }
    angle.x = *(float*)(mvpl + 0x7c0);
    angle.y = 0.0f;
    angle.z = 0.0f;
    rotation = angle;
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, (float*)&movement, (float*)&movement);
    *(float*)(mvpl + 0x60) += movement.x * step;
    *(float*)(mvpl + 0x64) += movement.y * step;
    *(float*)(mvpl + 0x68) += movement.z * step;
    if (*(float*)(mvpl + 0x64) < *(float*)(mvpl + 0x2d4) &&
        (*(u32*)(mvpl + 0x2fc) & 0xff000000) != 0x7f000000) {
        *(float*)(mvpl + 0x260) = *(float*)(mvpl + 0x2d4);
        *(float*)(mvpl + 0x64) = *(float*)(mvpl + 0x2d4);
    }
    *(float*)(mvpl + 0xa8) += step;
    if (mvpl[0x2c0]) {
        ++*(short*)(mvpl + 0xa2);
        mvpl[0x2c0] = 0;
        if (mvpl[0x94] == 0xf8) {
            if (*(short*)(mvpl + 0xa2) > 9) {
                fn_800FE8C0(mvpl, 2, 0);
                return;
            }
        } else if (*(short*)(mvpl + 0xa2) > 4) {
            fn_800FE8C0(mvpl, 2, 0);
            return;
        }
    }
    if (*(float*)(mvpl + 0xa8) > 240.0f) {
        fn_800FE8C0(mvpl, 2, 0);
    } else if (mvpl[0x94] == 0xf8) {
        fn_800FE970(global, mvpl, 0, 0, 35.0f, 0x20a800, 10);
    } else {
        fn_800FE970(global, mvpl, 0, 0, 35.0f, 0x20a800, 20);
    }
}

void fn_800EB7D8(void* mvpl) {
    extern void* fn_800FE970(void*, void*, int, float*, float, int, int);
    extern const float lbl_80202334[], lbl_80202338[], lbl_8020233C[];
    extern const float lbl_80202340[], lbl_80202344[];
    float rate;
    float vector[3];
    float step = *(float*)((char*)lbl_803381B0 + 0x52484);
    u8* player = lbl_802C6280;
    switch (*(u8*)((char*)mvpl + 0x92)) {
    case 0:
        *(float*)((char*)mvpl + 0xa4) = lbl_80202334[0];
        ++*(u8*)((char*)mvpl + 0x92);
    case 1:
        *(float*)((char*)mvpl + 0xa4) += step;
        if ((*(u32*)(player + 0x90) & 0xffff0000) == 0x01030000) {
            rate = lbl_80202338[0];
            if (*(float*)((char*)mvpl + 0xa4) >= rate) {
                ++*(u8*)((char*)mvpl + 0x92);
            } else if (*(float*)((char*)mvpl + 0xa4) >= lbl_8020233C[0]) {
                vector[0] = lbl_80202334[0];
                vector[1] = lbl_80202334[0];
                vector[2] = lbl_80202340[0];
                fn_800FE970(player, mvpl, 0, vector, rate, 0x20a800, 30);
                vector[2] = lbl_80202344[0];
                fn_800FE970(player, mvpl, 0, vector, rate, 0x20a800, 30);
                vector[2] = lbl_80202334[0];
                fn_800FE970(player, mvpl, 0, vector, rate, 0x20a800, 30);
            }
        } else {
            fn_8019C7CC(mvpl);
        }
        break;
    case 2:
        *(u32*)((char*)mvpl + 0x8c) = (*(u32*)((char*)mvpl + 0x8c) & ~0x700) | 0x10;
        *(u8*)((char*)mvpl + 0x277) = 250;
        ++*(u8*)((char*)mvpl + 0x92);
    case 3:
        *(u8*)((char*)mvpl + 0x277) -= 20;
        if (*(u8*)((char*)mvpl + 0x277) < 20) {
            fn_8019C7CC(mvpl);
        }
        break;
    }
}

void fn_800EB9AC(void* mvpl) {
    u8* bytes = (u8*)mvpl;
    if (bytes[0x92] == 0) {
        u32 flags = *(u32*)(bytes + 0x8C);
        bytes[0x92]++;
        bytes[0x277] = 0xC8;
        *(u32*)(bytes + 0x8C) = (flags & ~0x700u) | 0x10;
    } else {
        bytes[0x277] -= 8;
        if (bytes[0x277] <= 7) {
            fn_8019C7CC(mvpl);
        }
    }
}

void fn_800EBA14(void* object, void* owner) {
    extern int fn_800A1520(void*);
    extern void* lbl_802C6184[];
    extern void* lbl_802C60A4[];
    void** slots;
    void* current;
    unsigned int i;
    for (i = 0; i < 56; i++) lbl_802C6184[i] = 0;
    slots = (void**)((char*)owner + 0x2940);
    for (i = 0; i < 5; i++) slots[i] = 0;
    current = object;
    for (i = 0; i < 5; i++) {
        lbl_802C6184[i] = current;
        fn_800A1520(current);
        if (lbl_802C60A4[0] != 0) {
            current = lbl_802C60A4[0];
            slots[i] = current;
        }
    }
}

void fn_800EBAC0(void) {
}

void fn_800EBAC4(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_802254F0[];
    lbl_802254F0[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

void fn_800EBAFC(void* mvpl) {
    extern void* fn_800C503C(int, int, void*, int);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_80202348[], lbl_8020234C[], lbl_80202350[];
    extern const float lbl_80202354[], lbl_80202358[], lbl_8020235C[];
    typedef struct Effect {
        char pad00[0x40];
        float x;
        char pad44[4];
        float z;
        char pad4c[0x2c];
        float angle_x, angle_y;
        char pad80[0x18];
        float scale;
        char pad9c[0x34];
        u32 flags;
        short timer;
    } Effect;
    Effect* effect;
    u32* global = lbl_803381B0;
    signed char mode;
    *(u32*)((char*)mvpl + 0x8c) |= 0x700;
    *(u32*)((char*)mvpl + 0x17c) &= ~0x78000000;
    mode = *(signed char*)((char*)global + 0x160);
    if (mode == 0)
        *(u32*)((char*)mvpl + 0x17c) |= 0x40000000;
    else if (mode == 6)
        *(u32*)((char*)mvpl + 0x17c) |= 0x20000000;
    else if (mode == 7)
        *(u32*)((char*)mvpl + 0x17c) |= 0x08000000;
    else if (mode == 8)
        *(u32*)((char*)mvpl + 0x17c) |= 0x10000000;
    effect = fn_800C503C(0x295, 0, *(void**)((char*)mvpl + 0x84), 0);
    if (effect != 0) {
        effect->flags |= 0x2080;
        effect->x = -30.0f;
        effect->z = -120.0f;
        effect->angle_x = -1.5707964f;
        effect->scale = 2.5f;
        effect->timer = -1;
    }
    effect = fn_800C503C(0x295, 0, *(void**)((char*)mvpl + 0x84), 0);
    if (effect != 0) {
        effect->flags |= 0x2080;
        effect->x = -30.0f;
        effect->z = -120.0f;
        effect->angle_x = -1.5707964f;
        effect->angle_y = 1.5707964f;
        effect->scale = 2.5f;
        effect->timer = -1;
    }
    effect = fn_800C503C(0x295, 0, *(void**)((char*)mvpl + 0x84), 0);
    if (effect != 0) {
        effect->flags |= 0x2080;
        effect->x = 30.0f;
        effect->z = -120.0f;
        effect->angle_x = -1.5707964f;
        effect->scale = 2.5f;
        effect->timer = -1;
    }
    effect = fn_800C503C(0x295, 0, *(void**)((char*)mvpl + 0x84), 0);
    if (effect != 0) {
        effect->flags |= 0x2080;
        effect->x = 30.0f;
        effect->z = -120.0f;
        effect->angle_x = -1.5707964f;
        effect->angle_y = 1.5707964f;
        effect->scale = 2.5f;
        effect->timer = -1;
    }
    fn_800FE8C0(mvpl, 1, 0);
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

void fn_800EBE28(unsigned char* mvpl) {
    extern int fn_800E348C(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void*, int, int);
    *(u32*)(mvpl + 0x8C) |= 0x10;
    mvpl[0x277] = 0x80;
    fn_800E348C(mvpl, 0, 0, 1, 0);
    fn_800FE8C0(mvpl, 1, 0);
}

void fn_800EBE88(void* mvpl) {
    extern void fn_800FE8C0(void*, int, int);
    u8* global = lbl_802C6280;
    *(float*)((char*)mvpl + 0x100) = *(float*)((char*)lbl_803381B0 + 0x52478);
    if (*(u8*)((char*)mvpl + 0x95) == 0) {
        if ((*(u32*)(global + 0x90) & 0xffff0000) == 0x010d0000 &&
            global[0x92] <= 3) {
            fn_800E36CC(mvpl);
        } else {
            fn_800FE8C0(mvpl, 2, 0);
        }
    } else {
        if ((*(u32*)(global + 0x90) & 0xffff0000) == 0x01190000 &&
            global[0x92] <= 1) {
            fn_800E36CC(mvpl);
        } else {
            fn_800FE8C0(mvpl, 2, 0);
        }
    }
}

void fn_800EBF2C(unsigned char* mvpl) {
    *(float*)(mvpl + 0x100) = *(float*)((char*)lbl_803381B0 + 0x52478);
    mvpl[0x277] -= 8;
    if (mvpl[0x277] < 8) {
        fn_8019C7CC(mvpl);
    } else {
        fn_800E36CC(mvpl);
    }
}

void fn_800EBF7C(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_80225518[];
    lbl_80225518[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

void fn_800EBFB4(void* mvpl) {
    extern const float lbl_80202360[];
    extern void fn_800FE8C0(void*, int, int);
    *(u32*)((char*)mvpl + 0x8C) |= 0x10;
    *(u8*)((char*)mvpl + 0x277) = 100;
    *(float*)((char*)mvpl + 0x78) = lbl_80202360[0];
    *(float*)((char*)mvpl + 0x7C) = lbl_80202360[0];
    *(float*)((char*)mvpl + 0x80) = lbl_80202360[0];
    fn_800FE8C0(mvpl, 1, 0);
}

void fn_800EC008(void* mvpl) {
    extern const float lbl_80202364[], lbl_80202368[], lbl_8020236C[], lbl_80202370[];
    extern const float lbl_80202374[];
    extern void fn_800FE8C0(void*, int, int);
    extern void* fn_800FE970(void*, void*, int, float*, float, int, int);
    u8* global = lbl_802C6280;
    float step = *(float*)((char*)lbl_803381B0 + 0x52484);
    float vector[3];

    *(float*)((char*)mvpl + 0x78) += step * lbl_80202364[0];
    *(float*)((char*)mvpl + 0x7c) += step * lbl_80202368[0];
    *(float*)((char*)mvpl + 0x80) += step * lbl_80202364[0];
    if (*(float*)((char*)mvpl + 0x7c) >= lbl_8020236C[0])
        *(float*)((char*)mvpl + 0x7c) = lbl_80202370[0];
    if (*(float*)((char*)mvpl + 0x80) >= lbl_80202374[0]) {
        fn_800FE8C0(mvpl, 2, 0);
    } else {
        vector[0] = 0.0f;
        vector[1] = 20.0f;
        vector[2] = 50.0f;
        fn_800FE970(global, mvpl, 0, vector, 30.0f, 0x800, 3);
        vector[0] = 0.0f;
        vector[1] = 20.0f;
        vector[2] = -50.0f;
        fn_800FE970(global, mvpl, 0, vector, 30.0f, 0x800, 3);
    }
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

void fn_800EC244(void* mvpl) {
    extern const float lbl_80202398[], lbl_8020239C[], lbl_802023A0[];
    extern const float lbl_802023A4[], lbl_802023A8[];
    extern void fn_800FE8C0(void*, int, int);
    u8* global = lbl_802C6280;
    float step = *(float*)((char*)lbl_803381B0 + 0x52484);
    *(float*)((char*)mvpl + 0x78) += step * lbl_80202398[0];
    *(float*)((char*)mvpl + 0x80) += step * lbl_8020239C[0];
    if (*(float*)((char*)mvpl + 0x78) >= lbl_802023A0[0])
        *(float*)((char*)mvpl + 0x78) = lbl_802023A4[0];
    if (*(float*)((char*)mvpl + 0x80) >= lbl_802023A8[0])
        *(float*)((char*)mvpl + 0x80) = lbl_802023A4[0];
    if ((*(u32*)(global + 0x90) & 0xffff0000) != 0x010e0000 || global[0x92] > 1)
        fn_800FE8C0(mvpl, 2, 0);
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

void fn_800EC37C(void* mvpl) {
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_800FE8C0(void*, int, int);
    extern char lbl_8022553C[];
    extern float lbl_802023AC[];
    *(u32*)((char*)mvpl + 0x8C) |= 0x3700;
    fn_800DD9A0(mvpl, lbl_8022553C);
    *(float*)((char*)mvpl + 0x7B4) = lbl_802023AC[0];
    fn_800FE8C0(mvpl, 1, 0);
}

void fn_800EC3D8(void* mvpl) {
    extern const float lbl_802023B0[], lbl_802023B4[], lbl_802023B8[], lbl_802023BC[];
    extern const float lbl_802023C0[], lbl_802023C4[], lbl_802023C8[], lbl_802023CC[], lbl_802023D0[];
    extern void fn_800FE8C0(void*, int, int);
    extern void* fn_800FE970(void*, void*, int, float*, float, int, int);
    u8* global = lbl_802C6280;
    float step = *(float*)((char*)lbl_803381B0 + 0x52484);
    float vector[3];

    if (!(*(u32*)((char*)lbl_803381B0 + 0xa80) & 0x2000)) {
        float old_z;
        *(float*)((char*)mvpl + 0x7b0) -= step * lbl_802023B0[0];
        if (*(float*)((char*)mvpl + 0x7b0) < lbl_802023B4[0])
            *(float*)((char*)mvpl + 0x7b0) = lbl_802023B4[0];
        old_z = *(float*)((char*)mvpl + 0x7b4);
        *(float*)((char*)mvpl + 0x64) += *(float*)((char*)mvpl + 0x7b0) * step;
        *(float*)((char*)mvpl + 0x68) += old_z * step;
        *(float*)((char*)mvpl + 0x7b4) -= step * lbl_802023B8[0];
        if (*(float*)((char*)mvpl + 0x7b4) < lbl_802023BC[0])
            *(float*)((char*)mvpl + 0x7b4) = lbl_802023BC[0];
    }
    if (*(float*)((char*)mvpl + 0x64) < lbl_802023C0[0]) {
        *(float*)((char*)mvpl + 0x7b0) = lbl_802023C4[0];
        fn_800FE8C0(mvpl, 2, 1);
    } else if (*(u8*)((char*)mvpl + 0x2c0) != 0) {
        fn_800FE8C0(mvpl, 2, 0);
    } else {
        vector[0] = lbl_802023C4[0];
        vector[1] = lbl_802023C8[0];
        vector[2] = lbl_802023CC[0];
        fn_800FE970(global, mvpl, 0, vector, lbl_802023D0[0], 0x10004000, 10);
    }
}

void fn_800EC52C(void* mvpl) {
    extern void* fn_800A1FE0(void*, void*);
    extern int fn_800A1DF8(void*, void*, int);
    extern void* fn_800C513C(int, int, void*);
    extern int fn_80129D10(int, int);
    extern void fn_8019BF80(int);
    extern const float lbl_802023D4[];
    typedef struct ActorView {
        u8 padding[0x8c];
        u32 flags;
        u8 state90, state91, state92;
        u8 gap0[0xd];
        short bit;
        u8 gap[0x742];
        void* operation;
    } ActorView;
    typedef struct FlagView { u8 padding[0xaa8]; u32 bits[64]; } FlagView;
    ActorView* actor = (ActorView*)mvpl;
    switch (actor->state92) {
    case 0:
        actor->flags &= ~0x9000;
        actor->flags &= ~4;
        if (actor->state91 == 0) {
            if (lbl_803381B0[0xaa4 / 4] & 0x40000000) {
                actor->operation = fn_800A1FE0(mvpl, 0);
                if (actor->operation == 0) {
                    ((FlagView*)lbl_803381B0)->bits[actor->bit >> 5] &=
                        ~(0x80000000u >> ((unsigned short)actor->bit & 31));
                    fn_8019C7CC(mvpl);
                } else {
                    ++actor->state92;
                }
                fn_80129D10(0, 0xb3);
                break;
            } else {
                register void* effect asm("r3") = fn_800C513C(0x126, 1, (char*)mvpl + 0x19c);
                if (effect != 0) {
                    *(float*)((char*)effect + 0x9c) = lbl_802023D4[0];
                    *(u32*)((char*)effect + 0xd0) |= 0x2000;
                }
                {
                    typedef struct { int channel, sound; } Args;
                    register Args args asm("r3");
                    args.sound = 0x70;
                    args.channel = 0;
                    actor->flags &= ~0x9000;
                    fn_80129D10(args.channel, args.sound);
                }
                fn_8019BF80(10);
            }
        }
        {
            ((FlagView*)lbl_803381B0)->bits[actor->bit >> 5] &=
                ~(0x80000000u >> ((unsigned short)actor->bit & 31));
            fn_8019C7CC(mvpl);
        }
        break;
    case 1:
        if (fn_800A1DF8(mvpl, actor->operation, 1) != 0) {
            actor->operation = 0;
            ((FlagView*)lbl_803381B0)->bits[actor->bit >> 5] &=
                ~(0x80000000u >> ((unsigned short)actor->bit & 31));
            fn_8019C7CC(mvpl);
        }
        break;
    }
}

void fn_800EC6F4(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_80225574[];
    lbl_80225574[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

void fn_800EC72C(void* mvpl) {
    extern const float lbl_802023D8[];
    extern const float lbl_802023DC[];
    extern void fn_800FE8C0(void*, int, int);
    *(u32*)((char*)mvpl + 0x8C) |= 0x10;
    *(u8*)((char*)mvpl + 0x277) = 0x40;
    *(float*)((char*)mvpl + 0x74) = lbl_802023D8[0];
    *(float*)((char*)mvpl + 0x78) = lbl_802023DC[0];
    *(float*)((char*)mvpl + 0x7C) = lbl_802023DC[0];
    *(float*)((char*)mvpl + 0x80) = lbl_802023DC[0];
    fn_800FE8C0(mvpl, 1, 0);
}

void fn_800EC78C(void* mvpl) {
    extern void fn_800FE8C0(void*, int, int);
    float step = *(float*)((char*)lbl_803381B0 + 0x52484);
    u8* value = (u8*)mvpl + 0x277;
    if ((float)(int)*value < 128.0f) {
        *value = (int)((float)(int)*value + 10.0f);
    }
    if ((float)(int)*value > 128.0f) {
        *value = 128;
    }
    *(float*)((char*)mvpl + 0xa4) += step;
    if (*(float*)((char*)mvpl + 0xa4) >= 12.0f) {
        fn_800FE8C0(mvpl, 2, 0);
    }
}

void fn_800EC864(void* mvpl) {
    u8* state_ptr = (u8*)((char*)mvpl + 0x277);
    *state_ptr -= 0x8;
    if (*state_ptr <= 0x7) {
        fn_8019C7CC(mvpl);
    }
}

void fn_800EC89C(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_80225580[];
    if (*(unsigned short*)((char*)lbl_803381B0 + 0x52430) == 0) {
        lbl_80225580[*(u8*)((char*)mvpl + 0x90)](mvpl);
    }
}

void fn_800EC8E8(void* mvpl) {
    u8 state = *(u8*)((char*)mvpl + 0x90);
    float value = *(float*)((char*)mvpl + 0x70);

    *(volatile u8*)((char*)mvpl + 0x90) = state + 1;
    *(volatile float*)((char*)mvpl + 0xAC) = value;
}

void fn_800EC900(void* mvpl) {
    extern double func_801B5398(double);
    extern void fn_800E9730(void*, float*, int, int);
    extern int fn_80129D10(int, int);
    extern const float lbl_802023F8[], lbl_802023FC[], lbl_80202400[];
    extern const double lbl_80202408[];
    extern const float lbl_80202410[], lbl_80202414[], lbl_80202418[];
    float step = *(float*)((char*)lbl_803381B0 + 0x52484);
    float delta[3];

    *(float*)((char*)mvpl + 0xb0) += step;
    if (*(float*)((char*)mvpl + 0xb0) >= lbl_802023F8[0])
        *(float*)((char*)mvpl + 0xb0) -= lbl_802023F8[0];
    *(float*)((char*)mvpl + 0x70) = *(float*)((char*)mvpl + 0xac) +
        func_801B5398(*(float*)((char*)mvpl + 0xb0) * lbl_802023FC[0] / lbl_80202400[0]) * lbl_80202408[0];
    switch (*(u8*)((char*)mvpl + 0x91)) {
    case 0:
        if (lbl_803381B0[0xa90 / 4] & 0x02000000) {
            ++*(u8*)((char*)mvpl + 0x91);
            *(float*)((char*)mvpl + 0x64) = lbl_80202410[0];
        }
        break;
    case 1:
        delta[0] = lbl_80202414[0];
        delta[1] = -(step * lbl_80202418[0]);
        delta[2] = lbl_80202414[0];
        fn_800E9730(*(void**)((char*)mvpl + 0x304), delta, 1, 0);
        *(float*)((char*)mvpl + 0x64) += delta[1];
        if (*(float*)((char*)mvpl + 0x64) <= lbl_80202414[0]) {
            *(float*)((char*)mvpl + 0x64) = lbl_80202414[0];
            fn_80129D10(1, 1);
            ++*(u8*)((char*)mvpl + 0x91);
        }
        break;
    case 2:
        if (!(lbl_803381B0[0xa90 / 4] & 0x02000000)) {
            ++*(u8*)((char*)mvpl + 0x91);
            *(float*)((char*)mvpl + 0x64) = lbl_80202414[0];
        }
        break;
    case 3:
        delta[0] = lbl_80202414[0];
        delta[1] = step * lbl_80202418[0];
        delta[2] = lbl_80202414[0];
        fn_800E9730(*(void**)((char*)mvpl + 0x304), delta, 1, 0);
        *(float*)((char*)mvpl + 0x64) += delta[1];
        if (*(float*)((char*)mvpl + 0x64) >= lbl_80202410[0]) {
            *(float*)((char*)mvpl + 0x64) = lbl_80202410[0];
            fn_80129D10(1, 1);
            *(u8*)((char*)mvpl + 0x91) = 0;
        }
        break;
    }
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

void fn_800ECB90(void* mvpl) {
    char* attached = *(char**)((char*)mvpl + 0x250);
    if ((*(u32*)(attached + 0x90) & 0xffff0000) == 0x01030000) {
        int state = *(u8*)(attached + 0x92);
        if (state == 4 || state == 8 || state == 9) {
            u8* value = (u8*)mvpl + 0x277;
            *value = (int)((float)(int)*value + 10.0f);
            if ((float)(int)*value > 88.0f) {
                *value = 88;
            }
            *(u32*)((char*)mvpl + 0x8c) |= 4;
        } else {
            *(u8*)((char*)mvpl + 0x277) = 0;
            *(u32*)((char*)mvpl + 0x8c) &= ~4;
        }
    } else {
        fn_8019C7CC(mvpl);
    }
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

void fn_800ECCDC(void* mvpl) {
    extern const float lbl_80202430[], lbl_80202434[];
    extern const float lbl_80202438[], lbl_8020243C[];
    char* global = (char*)lbl_803381B0;
    float step = *(float*)(global + 0x52484);
    switch (*(u8*)((char*)mvpl + 0x91)) {
    case 0:
        break;
    case 1:
        *(u32*)((char*)mvpl + 0x8c) |= 0x40;
        *(float*)((char*)mvpl + 0x68) -= *(float*)((char*)mvpl + 0x7b4) * step;
        if (*(float*)((char*)mvpl + 0x7b4) < *(float*)(global + 0x5248c) + lbl_80202430[0])
            *(float*)((char*)mvpl + 0x7b4) += lbl_80202434[0];
        {
            register float position asm("fr13") = *(float*)((char*)mvpl + 0x68);
            if (position <= lbl_80202438[0])
                *(float*)((char*)mvpl + 0x68) = lbl_8020243C[0] - (lbl_80202438[0] - position);
        }
        break;
    case 2:
        *(u32*)((char*)mvpl + 0x8c) |= 0x40;
        *(float*)((char*)mvpl + 0x68) -= *(float*)((char*)mvpl + 0x7b4) * step;
        if (*(float*)((char*)mvpl + 0x7b4) > lbl_80202434[0])
            *(float*)((char*)mvpl + 0x7b4) -= lbl_80202434[0];
        else
            *(u8*)((char*)mvpl + 0x91) = 0;
        {
            register float position asm("fr13") = *(float*)((char*)mvpl + 0x68);
            if (position < lbl_80202438[0])
                *(float*)((char*)mvpl + 0x68) = lbl_8020243C[0] - (lbl_80202438[0] - position);
        }
        break;
    }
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

void fn_800ECE84(void* mvpl) {
    extern const float lbl_80202440[], lbl_80202444[], lbl_80202448[];
    switch (*(u8*)((char*)mvpl + 0x91)) {
    case 0:
        if (*(u32*)((char*)lbl_803381B0 + 0xa90) & 0x10000)
            *(u8*)((char*)mvpl + 0x91) = 1;
        break;
    case 1:
        if (*(float*)((char*)mvpl + 0x7b0) < lbl_80202440[0])
            *(float*)((char*)mvpl + 0x7b0) += lbl_80202444[0];
        else
            ++*(u8*)((char*)mvpl + 0x91);
        *(float*)((char*)mvpl + 0x64) -= *(float*)((char*)mvpl + 0x7b0);
        break;
    case 2: {
        register float velocity asm("fr0") = *(float*)((char*)mvpl + 0x7b0);
        if (velocity > lbl_80202444[0])
            *(float*)((char*)mvpl + 0x7b0) = velocity - lbl_80202444[0];
        else {
            *(float*)((char*)mvpl + 0x7b0) = lbl_80202448[0];
            *(u8*)((char*)mvpl + 0x91) = 0;
        }
        *(float*)((char*)mvpl + 0x64) -= *(float*)((char*)mvpl + 0x7b0);
        break;
    }
    case 3:
        if (*(float*)((char*)mvpl + 0x7b0) < lbl_80202440[0])
            *(float*)((char*)mvpl + 0x7b0) += lbl_80202444[0];
        else
            ++*(u8*)((char*)mvpl + 0x91);
        *(float*)((char*)mvpl + 0x64) += *(float*)((char*)mvpl + 0x7b0);
        break;
    case 4: {
        register float velocity asm("fr0") = *(float*)((char*)mvpl + 0x7b0);
        if (velocity > lbl_80202444[0])
            *(float*)((char*)mvpl + 0x7b0) = velocity - lbl_80202444[0];
        else {
            *(float*)((char*)mvpl + 0x7b0) = lbl_80202448[0];
            *(u8*)((char*)mvpl + 0x91) = 0;
        }
        *(float*)((char*)mvpl + 0x64) += *(float*)((char*)mvpl + 0x7b0);
        break;
    }
    }
    switch (*(u8*)((char*)mvpl + 0x94)) {
    case 0x1b: {
        extern const float lbl_8020244C[], lbl_80202450[], lbl_80202454[];
        {
            register float position asm("fr0") = *(float*)((char*)mvpl + 0x64);
            if (position >= lbl_8020244C[0])
                *(float*)((char*)mvpl + 0x64) =
                    (position - lbl_8020244C[0]) + lbl_80202450[0];
        }
        {
            register float position asm("fr13") = *(float*)((char*)mvpl + 0x64);
            if (position <= lbl_80202450[0])
                *(float*)((char*)mvpl + 0x64) = lbl_80202454[0] - (lbl_80202450[0] - position);
        }
        break;
    }
    case 0x24: {
        extern const float lbl_8020244C[], lbl_80202450[], lbl_80202454[];
        {
            register float position asm("fr0") = *(float*)((char*)mvpl + 0x64);
            if (position >= lbl_8020244C[0])
                *(float*)((char*)mvpl + 0x64) =
                    (position - lbl_8020244C[0]) + lbl_80202450[0];
        }
        {
            register float position asm("fr13") = *(float*)((char*)mvpl + 0x64);
            if (position <= lbl_80202450[0])
                *(float*)((char*)mvpl + 0x64) = lbl_80202454[0] - (lbl_80202450[0] - position);
        }
        break;
    }
    }
}

void fn_800ED040(void* mvpl) {
    extern const float lbl_80202458[], lbl_8020245C[], lbl_80202460[];
    switch (*(u8*)((char*)mvpl + 0x91)) {
    case 0:
        if (*(u32*)((char*)lbl_803381B0 + 0xa90) & 0x10000)
            *(u8*)((char*)mvpl + 0x91) = 1;
        break;
    case 1:
        if (*(float*)((char*)mvpl + 0x7b0) < lbl_80202458[0])
            *(float*)((char*)mvpl + 0x7b0) += lbl_8020245C[0];
        else
            ++*(u8*)((char*)mvpl + 0x91);
        *(float*)((char*)mvpl + 0x64) -= *(float*)((char*)mvpl + 0x7b0);
        break;
    case 2: {
        register float velocity asm("fr0") = *(float*)((char*)mvpl + 0x7b0);
        if (velocity > lbl_8020245C[0])
            *(float*)((char*)mvpl + 0x7b0) = velocity - lbl_8020245C[0];
        else {
            *(float*)((char*)mvpl + 0x7b0) = lbl_80202460[0];
            *(u8*)((char*)mvpl + 0x91) = 0;
        }
        *(float*)((char*)mvpl + 0x64) -= *(float*)((char*)mvpl + 0x7b0);
        break;
    }
    case 3:
        if (*(float*)((char*)mvpl + 0x7b0) < lbl_80202458[0])
            *(float*)((char*)mvpl + 0x7b0) += lbl_8020245C[0];
        else
            ++*(u8*)((char*)mvpl + 0x91);
        *(float*)((char*)mvpl + 0x64) += *(float*)((char*)mvpl + 0x7b0);
        break;
    case 4: {
        register float velocity asm("fr0") = *(float*)((char*)mvpl + 0x7b0);
        if (velocity > lbl_8020245C[0])
            *(float*)((char*)mvpl + 0x7b0) = velocity - lbl_8020245C[0];
        else {
            *(float*)((char*)mvpl + 0x7b0) = lbl_80202460[0];
            *(u8*)((char*)mvpl + 0x91) = 0;
        }
        *(float*)((char*)mvpl + 0x64) += *(float*)((char*)mvpl + 0x7b0);
        break;
    }
    }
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

void fn_800ED1D0(void *mvpl)
{
    typedef struct Spawn {
        int index;
        u32 group, kind, id;
        float x;
        int alpha;
        float y, z, angle;
        u32 flags;
        u8 variant, padding[3];
    } Spawn;
    typedef struct Position {
        float x, y, z;
    } Position;
    typedef struct Two {
        float a, b;
    } Two;
    typedef struct Camera {
        u32 flags;
        Position position;
        u8 reserved[0x18];
        u8 anchor[0x38];
    } Camera;
    typedef struct Bits {
        u8 padding[0x144];
        u32 bits[8];
    } Bits;
    extern void *memset_like();
    extern void *fn_800F4758(void *);
    extern void *fn_8009F350(void *);
    extern void fn_800EA618(void *, void *, int);
    extern const Position lbl_80202464;
    extern const Two lbl_80202470[], lbl_80202478[];
    extern const float lbl_80202480[], lbl_80202484[], lbl_80202488[], lbl_8020248C[];
    extern const float lbl_80202490[], lbl_80202494[], lbl_80202498[], lbl_8020249C[], lbl_802024A0[];
    Spawn backup[2], boxes[2], objects[2];
    union {
        Spawn wings[2];
        Position camera_position;
    } workspace;
    Two positive, negative;
    char *child;
    char *actor = mvpl;
    register unsigned group asm("r28");

    /* Keep the second wing address live across the box and object setup. */
    register Spawn *last asm("r20");
    memset_like(boxes, 0, sizeof(Spawn));
    boxes[0].index = -1;
    boxes[0].group = 0x47;
    boxes[0].kind = 0x1b;
    boxes[0].id = *(u8 *)(actor + 0x95);
    boxes[0].alpha = 255;
    boxes[0].flags = 0x1000202;
    boxes[0].variant = 255;
    {
        register unsigned int id asm("r9");
        unsigned int kind;
        register Spawn *box asm("r3") = &boxes[1];
        register int zero asm("r4") = 0, size asm("r5") = sizeof(Spawn);
        asm("la %0,%1" : "=b"(last) : "m"(workspace.wings[1]), "b"(box));
        memset_like(box, zero, size);
        id = *(u8 *)(actor + 0x95);
        asm("li %0,0x24" : "=r"(kind));
        boxes[1].index = -1;
        boxes[1].group = 0x47;
        boxes[1].id = id;
        boxes[1].kind = kind;
        boxes[1].alpha = 255;
        boxes[1].flags = 0x1000202;
        boxes[1].variant = 255;
    }
    __builtin_memcpy(backup, boxes, sizeof(backup));

    {
        int kind = 0x2c;
        memset_like(objects, 0, sizeof(Spawn));
        objects[0].index = -1;
        objects[0].group = 0x47;
        objects[0].kind = kind;
        objects[0].id = *(u8 *)(actor + 0x95);
        objects[0].alpha = 255;
        objects[0].flags = 0x1000202;
        objects[0].variant = 255;
        memset_like(&objects[1], 0, sizeof(Spawn));
        objects[1].index = -1;
        objects[1].group = 0x47;
        objects[1].kind = 0x5b;
        objects[1].id = *(u8 *)(actor + 0x95);
        objects[1].alpha = 255;
        objects[1].flags = 0x1000202;
        objects[1].variant = 255;
    }
    __builtin_memcpy(boxes, objects, sizeof(boxes));

    group = 0x47;
    memset_like(workspace.wings, 0, sizeof(Spawn));
    {
        register int clear asm("r4"), length asm("r5");
        register u32 id asm("r11") = *(u8 *)(actor + 0x95);
        register int value asm("r0") = 0x30;
        workspace.wings[0].index = -1;
        workspace.wings[0].kind = value;
        value = 0x4202;
        workspace.wings[0].id = id;
        /* Interleave the group and flags stores with the fill byte and
         * length arguments for clearing the second spawn record. */
        asm("stw %4,%0\n\t"
            "li %1,0\n\t"
            "stw %5,%2\n\t"
            "li %3,%6"
            : "=m"(workspace.wings[0].group), "=&r"(clear), "=m"(workspace.wings[0].flags),
              "=&r"(length)
            : "r"(group), "r"(value), "i"(sizeof(Spawn)));
        workspace.wings[0].alpha = 255;
        workspace.wings[0].z = 145.0f;
        workspace.wings[0].variant = 255;
        memset_like(last, clear, length);
    }
    workspace.wings[1].group = group;
    workspace.wings[1].kind = 0x31;
    workspace.wings[1].id = *(u8 *)(actor + 0x95);
    workspace.wings[1].alpha = 255;
    workspace.wings[1].variant = 255;
    workspace.wings[1].index = -1;
    workspace.wings[1].z = 145.0f;
    workspace.wings[1].flags = 0x202;
    __builtin_memcpy(objects, workspace.wings, sizeof(objects));

    *(u32 *)(actor + 0x8c) |= 0x40;
    *(Position *)(actor + 0x7ac) = *(Position *)(actor + 0x60);
    workspace.camera_position = lbl_80202464;
    positive = lbl_80202470[0];
    negative = lbl_80202478[0];
    if (((Bits *)lbl_803381B0)->bits[*(u8 *)(actor + 0x95) >> 5] &
        (0x80000000u >> (*(u8 *)(actor + 0x95) & 31)))
        *(u32 *)(actor + 0x17c) &= 0x87b7ffff;
    else
        *(u32 *)(actor + 0x17c) &= 0xf85bffff;

    switch (*(u8 *)(actor + 0x94)) {
    case 0x1c:
        *(float *)(actor + 0x60) -= lbl_80202484[0];
        *(float *)(actor + 0x64) -= lbl_80202488[0];
        *(float *)(actor + 0x68) -= lbl_8020248C[0];
        child = fn_800F4758(&boxes[0]);
        if (child) {
            fn_800EA618(child + 0x250, actor, 0);
            *(char **)(actor + 0x80c) = child;
        }
        child = fn_800F4758(&backup[0]);
        if (child) {
            fn_800EA618(child + 0x250, actor, 0);
            *(char **)(actor + 0x810) = child;
        }
        backup[0].z = lbl_80202490[0];
        child = fn_800F4758(&backup[0]);
        if (child) {
            fn_800EA618(child + 0x250, actor, 0);
            *(char **)(actor + 0x814) = child;
        }
        {
            register unsigned int id asm("r0");
            register unsigned int offset asm("r7");
            register Camera *table asm("r0");
            register Camera *camera asm("r3");
            register int mode asm("r5");

            id = *(u8 *)(actor + 0x95);
            *(short *)(actor + 0xa2) = id;
            offset = id * sizeof(Camera);
            workspace.camera_position.z = lbl_80202494[0];
            asm("li %0,0" : "=r"(mode) : "r"(offset));
            table = *(Camera **)((char *)lbl_803381B0 + 0x1ddc);
            camera = (Camera *)((char *)table + offset);
            asm("" : "+b"(camera) : : "r0");
            camera->position = workspace.camera_position;
            fn_800EA618(camera->anchor, actor, mode);
        }
        if (((Bits *)lbl_803381B0)->bits[*(u8 *)(actor + 0x95) >> 5] &
            (0x80000000u >> (*(u8 *)(actor + 0x95) & 31)))
            objects[0].y = positive.b;
        else
            objects[0].y = positive.a;
        objects[0].angle = lbl_80202498[0];
        child = fn_8009F350(objects);
        if (child) {
            *(float *)(child + 0x7ac) = positive.a;
            fn_800EA618(child + 0x250, actor, 0);
            if (((Bits *)lbl_803381B0)->bits[*(u8 *)(actor + 0x95) >> 5] &
                (0x80000000u >> (*(u8 *)(actor + 0x95) & 31)))
                *(u32 *)(child + 0x790) &= ~0x4000;
            *(char **)(child + 0x1060) = actor;
            *(char **)(actor + 0x818) = child;
        }
        if (((Bits *)lbl_803381B0)->bits[*(u8 *)(actor + 0x95) >> 5] &
            (0x80000000u >> (*(u8 *)(actor + 0x95) & 31)))
            objects[1].y = negative.b;
        else
            objects[1].y = negative.a;
        objects[1].angle = lbl_80202498[0];
        child = fn_8009F350(&objects[1]);
        if (child) {
            *(float *)(child + 0x7ac) = negative.a;
            fn_800EA618(child + 0x250, actor, 0);
            *(char **)(actor + 0x81c) = child;
        }
        break;
    case 0x23:
        *(float *)(actor + 0x60) = lbl_80202488[0];
        *(float *)(actor + 0x64) = lbl_80202488[0];
        *(float *)(actor + 0x68) = lbl_80202488[0];
        child = fn_800F4758(&boxes[1]);
        if (child) {
            fn_800EA618(child + 0x250, actor, 0);
            *(char **)(actor + 0x80c) = child;
        }
        child = fn_800F4758(&backup[1]);
        if (child) {
            fn_800EA618(child + 0x250, actor, 0);
            *(char **)(actor + 0x810) = child;
        }
        backup[1].z = lbl_80202490[0];
        child = fn_800F4758(&backup[1]);
        if (child) {
            fn_800EA618(child + 0x250, actor, 0);
            *(char **)(actor + 0x814) = child;
        }
        {
            register unsigned int id asm("r0");
            register unsigned int offset asm("r7");
            register Camera *table asm("r0");
            register Camera *camera asm("r3");
            register int mode asm("r5");

            id = *(u8 *)(actor + 0x95);
            *(short *)(actor + 0xa2) = id;
            offset = id * sizeof(Camera);
            workspace.camera_position.z = lbl_8020249C[0];
            asm("li %0,0" : "=r"(mode) : "r"(offset));
            table = *(Camera **)((char *)lbl_803381B0 + 0x1ddc);
            camera = (Camera *)((char *)table + offset);
            asm("" : "+b"(camera) : : "r0");
            camera->position = workspace.camera_position;
            fn_800EA618(camera->anchor, actor, mode);
        }
        if (((Bits *)lbl_803381B0)->bits[*(u8 *)(actor + 0x95) >> 5] &
            (0x80000000u >> (*(u8 *)(actor + 0x95) & 31)))
            objects[0].y = positive.b;
        else
            objects[0].y = positive.a;
        objects[0].angle = lbl_802024A0[0];
        child = fn_8009F350(objects);
        if (child) {
            *(float *)(child + 0x7ac) = positive.a;
            fn_800EA618(child + 0x250, actor, 0);
            if (((Bits *)lbl_803381B0)->bits[*(u8 *)(actor + 0x95) >> 5] &
                (0x80000000u >> (*(u8 *)(actor + 0x95) & 31)))
                *(u32 *)(child + 0x790) &= ~0x4000;
            *(char **)(child + 0x1060) = actor;
            *(char **)(actor + 0x818) = child;
        }
        if (((Bits *)lbl_803381B0)->bits[*(u8 *)(actor + 0x95) >> 5] &
            (0x80000000u >> (*(u8 *)(actor + 0x95) & 31)))
            objects[1].y = negative.b;
        else
            objects[1].y = negative.a;
        objects[1].angle = lbl_802024A0[0];
        child = fn_8009F350(&objects[1]);
        if (child) {
            *(float *)(child + 0x7ac) = negative.a;
            fn_800EA618(child + 0x250, actor, 0);
            *(char **)(actor + 0x81c) = child;
        }
        break;
    }
    *(u8 *)(actor + 0x90) = 1;
    if (((Bits *)lbl_803381B0)->bits[*(u8 *)(actor + 0x95) >> 5] &
        (0x80000000u >> (*(u8 *)(actor + 0x95) & 31)))
        *(u8 *)(actor + 0x92) = 2;
}

void fn_800ED9EC(void* mvpl) {
    typedef struct Vector { float x, y, z; } Vector;
    typedef struct FlagView { u8 padding[0x17c]; u32 bits[53]; } FlagView;
    typedef struct StateBits { u8 padding[0xab0]; u32 bits[1]; } StateBits;
    extern const Vector lbl_802024A4;
    extern const float lbl_802024B0[], lbl_802024B4[], lbl_802024B8[];
    extern const float lbl_802024BC[], lbl_802024C0[], lbl_802024C4[], lbl_802024C8[];
    extern void fn_800EE210(void*);
    extern void fn_800EDE94(void*);
    extern void fn_800EE084(void*);
    extern void fn_800EDDDC(void*);
    extern void* fn_8009F8A4(int, int);
    extern int fn_80129D10(int, int);
    extern void fn_8018B180(unsigned int, int);
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void*, void*, int);
    extern void fn_800E9730(void*, float*, int, int);
    Vector displacement = lbl_802024A4;
    float step = *(float*)((char*)lbl_803381B0 + 0x52484);
    char* child;
    int state;
    fn_800EE210(mvpl);
    state = *(u8*)((char*)mvpl + 0x91);
    switch (state) {
    case 0:
        fn_800EDE94(mvpl);
        if (((StateBits*)lbl_803381B0)->bits[*(short*)((char*)mvpl + 0xa2) >> 5] &
            (0x80000000u >> (*(short*)((char*)mvpl + 0xa2) & 31))) {
            lbl_803381B0[0xa90 / 4] |= 0x10000;
            child = fn_8009F8A4(0x30, *(u8*)((char*)mvpl + 0x95));
            if (child) {
                *(u8*)(child + 0x90) = 1;
                *(u8*)(child + 0x92) = 3;
                *(u32*)(child + 0x790) &= ~0x4000;
                *(u8*)(child + 0x91) = 1;
            }
            child = fn_8009F8A4(0x31, *(u8*)((char*)mvpl + 0x95));
            if (child) {
                *(u8*)(child + 0x90) = 1;
                *(u8*)(child + 0x91) = 2;
                *(u8*)(child + 0x92) = 3;
            }
            fn_80129D10(1, 2);
            ++*(u8*)((char*)mvpl + 0x91);
            *(short*)((char*)mvpl + 0x9c) = state;
            *(u8*)((char*)mvpl + 0x92) = 0;
            fn_8018B180(*(unsigned int*)((char*)mvpl + 0x2d0), 1);
            {
            char* effect;
            effect = fn_800F47C8(-1, 3, 0x74, 0, 0.0f, 255,
                                0.0f, lbl_802024B4[0], 0.0f, 0x202, 0);
            if (effect) {
                register char* attached asm("r3") = *(char**)((char*)mvpl + 0x81c);
                if (*(u8*)((char*)mvpl + 0x94) == 0x1c) {
                    *(float*)(effect + 0x68) = *(float*)(attached + 0x68) - lbl_802024B8[0];
                    *(float*)(effect + 0x70) = lbl_802024BC[0];
                } else {
                    *(float*)(effect + 0x68) = *(float*)(attached + 0x68) + lbl_802024B8[0];
                    *(float*)(effect + 0x70) = lbl_802024C0[0];
                }
                fn_800EA618(effect + 0x250, mvpl, 0);
                *(char**)((char*)mvpl + 0x820) = effect;
            }
            }
        }
        break;
    case 1:
        fn_800EE084(mvpl);
        child = fn_8009F8A4(0x30, *(u8*)((char*)mvpl + 0x95));
        if (child) *(u32*)(child + 0x7a8) |= 0x10;
        child = fn_8009F8A4(0x31, *(u8*)((char*)mvpl + 0x95));
        if (child) *(u32*)(child + 0x7a8) |= 0x10;
        *(float*)((char*)mvpl + 0x64) += displacement.y;
        fn_800E9730(*(void**)((char*)mvpl + 0x304), &displacement.x, 1, 0);
        fn_800EDDDC(mvpl);
        {
        register float origin asm("fr13") = *(float*)((char*)mvpl + 0x7b0);
        register float limit asm("fr12") = lbl_802024C4[0];
        if (*(float*)((char*)mvpl + 0x64) - origin >= limit) {
            register u32* global asm("r11") = lbl_803381B0;
            register float height asm("fr0") = origin + limit;
            *(float*)((char*)mvpl + 0x64) = height;
            global[0xa90 / 4] &= ~0x10000;
            ++*(u8*)((char*)mvpl + 0x91);
            child = fn_8009F8A4(0x30, *(u8*)((char*)mvpl + 0x95));
            if (child) {
                *(u8*)(child + 0x91) = state;
                *(u8*)(child + 0x92) = 0;
                *(u8*)(child + 0x90) = state;
            }
            child = fn_8009F8A4(0x31, *(u8*)((char*)mvpl + 0x95));
            if (child) {
                *(u8*)(child + 0x90) = state;
                *(u8*)(child + 0x91) = 2;
                *(u8*)(child + 0x92) = 0;
            }
            fn_8019C7CC(*(void**)((char*)mvpl + 0x820));
            fn_80129D10(1, 3);
        }
        }
        break;
    case 2: {
        short i;
        FlagView* actor = mvpl;
        for (i = 0; i < 4; i++) {
            actor->bits[(i + 1) >> 5] |= 0x80000000u >> ((i + 1) & 31);
            actor->bits[(i + 5) >> 5] &= ~(0x80000000u >> ((i + 5) & 31));
        }
        *(float*)((char*)mvpl + 0xa4) -= step;
        if (*(float*)((char*)mvpl + 0xa4) < lbl_802024B0[0]) {
            child = fn_8009F8A4(0x30, *(u8*)((char*)mvpl + 0x95));
            if (child) *(u32*)(child + 0x790) &= ~0x4000;
            *(float*)((char*)mvpl + 0xa4) = lbl_802024C8[0];
            if (*(u32*)((char*)mvpl + 0x17c) & 0x80000) {
                *(u32*)((char*)mvpl + 0x17c) &= ~0x400000;
                *(u32*)((char*)mvpl + 0x17c) |= 0x200000;
                *(u32*)((char*)mvpl + 0x17c) &= ~0x80000;
                *(u32*)((char*)mvpl + 0x17c) |= 0x40000;
            } else {
                *(u32*)((char*)mvpl + 0x17c) &= ~0x200000;
                *(u32*)((char*)mvpl + 0x17c) |= 0x480000;
                *(u32*)((char*)mvpl + 0x17c) &= ~0x40000;
            }
        }
        break;
    }
    }
}

void fn_800EDDDC(void* mvpl) {
    typedef struct Vector { float x, y, z; } Vector;
    extern const Vector lbl_802024A4;
    char* actor = *(char**)((char*)lbl_803381B0 + 0xc78);
    Vector displacement = lbl_802024A4;
    char* player = (char*)lbl_802C6280;
    char* attached = *(char**)(player + 0xb28);

    while (actor != 0) {
        if ((*(u8*)(actor + 0x94) == 0 || *(u8*)(actor + 0x94) == 8) &&
            *(int*)(actor + 0x7e8) < 0) {
            *(float*)(actor + 0x64) += displacement.y;
        }
        actor = *(char**)(actor + 0x784);
    }
    if (attached != 0) {
        *(float*)(*(char**)(attached + 0x770) + 0x20) = displacement.y;
    }
    if (*(int*)(player + 0x7e8) < 0) {
        *(float*)(player + 0x64) += displacement.y;
    }
}

void fn_800EDE94(void* mvpl) {
    extern const float lbl_802024CC[], lbl_802024D0[], lbl_802024D4[], lbl_802024D8[];
    typedef struct FlagView { u8 padding[0x17c]; u32 bits[53]; } FlagView;
    FlagView* actor = (FlagView*)mvpl;
    u32* state = lbl_803381B0;
    float step = *(float*)((char*)state + 0x52484);
    switch (*(u8*)((char*)mvpl + 0x92)) {
    case 0:
        if (*(int*)((char*)mvpl + 0x804) < 0) {
            if (state[0xa70 / 4] & 0x08000000)
                *(float*)((char*)mvpl + 0xa4) = lbl_802024CC[0];
            else
                *(float*)((char*)mvpl + 0xa4) = lbl_802024D0[0];
            ++*(u8*)((char*)mvpl + 0x92);
        }
        break;
    case 1:
        *(float*)((char*)mvpl + 0xa4) -= step;
        if (*(float*)((char*)mvpl + 0xa4) < lbl_802024D4[0]) {
            actor->bits[(*(short*)((char*)mvpl + 0x9c) + 1) >> 5] &=
                ~(0x80000000u >> ((*(short*)((char*)mvpl + 0x9c) + 1) & 31));
            actor->bits[(*(short*)((char*)mvpl + 0x9c) + 5) >> 5] |=
                0x80000000u >> ((*(short*)((char*)mvpl + 0x9c) + 5) & 31);
            if (state[0xa70 / 4] & 0x08000000)
                *(float*)((char*)mvpl + 0xa4) = lbl_802024CC[0];
            else
                *(float*)((char*)mvpl + 0xa4) = lbl_802024D0[0];
            if (++*(short*)((char*)mvpl + 0x9c) > 3) {
                *(u32*)((char*)mvpl + 0x804) |= 0x40000000;
                *(float*)((char*)mvpl + 0xa4) = lbl_802024D4[0];
                ++*(u8*)((char*)mvpl + 0x92);
            }
        }
        break;
    case 2: {
        short i;
        for (i = 0; i < 4; i++) {
            actor->bits[(i + 1) >> 5] &= ~(0x80000000u >> ((i + 1) & 31));
            actor->bits[(i + 5) >> 5] |= 0x80000000u >> ((i + 5) & 31);
        }
        *(float*)((char*)mvpl + 0xa4) -= step;
        if (*(float*)((char*)mvpl + 0xa4) < lbl_802024D4[0]) {
            *(float*)((char*)mvpl + 0xa4) = lbl_802024D8[0];
            if (*(u32*)((char*)mvpl + 0x17c) & 0x400000) {
                *(u32*)((char*)mvpl + 0x17c) &= ~0x400000;
                *(u32*)((char*)mvpl + 0x17c) |= 0x200000;
            } else {
                *(u32*)((char*)mvpl + 0x17c) |= 0x400000;
                *(u32*)((char*)mvpl + 0x17c) &= ~0x200000;
            }
        }
        break;
    }
    }
}

void fn_800EE084(void* mvpl) {
    extern const float lbl_802024DC[], lbl_802024E0[], lbl_802024E4[], lbl_802024E8[];
    typedef struct FlagView { u8 padding[0x17c]; u32 bits[53]; } FlagView;
    FlagView* actor = (FlagView*)mvpl;
    float step = *(float*)((char*)lbl_803381B0 + 0x52484);
    switch (*(u8*)((char*)mvpl + 0x92)) {
    case 0:
        *(float*)((char*)mvpl + 0xa4) -= step;
        if (*(float*)((char*)mvpl + 0xa4) < lbl_802024DC[0]) {
            actor->bits[(*(short*)((char*)mvpl + 0x9c) + 1) >> 5] |=
                0x80000000u >> ((*(short*)((char*)mvpl + 0x9c) + 1) & 31);
            actor->bits[(*(short*)((char*)mvpl + 0x9c) + 5) >> 5] &=
                ~(0x80000000u >> ((*(short*)((char*)mvpl + 0x9c) + 5) & 31));
            *(float*)((char*)mvpl + 0xa4) = lbl_802024E0[0];
            if (++*(short*)((char*)mvpl + 0x9c) > 3) {
                *(u32*)((char*)mvpl + 0x804) |= 0x40000000;
                ++*(u8*)((char*)mvpl + 0x92);
                *(float*)((char*)mvpl + 0xa4) *= lbl_802024E4[0];
            }
        }
        break;
    case 1: {
        short i;
        for (i = 0; i < 4; i++) {
            actor->bits[(i + 1) >> 5] |= 0x80000000u >> ((i + 1) & 31);
            actor->bits[(i + 5) >> 5] &= ~(0x80000000u >> ((i + 5) & 31));
        }
        *(float*)((char*)mvpl + 0xa4) -= step;
        if (*(float*)((char*)mvpl + 0xa4) < lbl_802024DC[0]) {
            *(float*)((char*)mvpl + 0xa4) = lbl_802024E8[0];
            if (*(u32*)((char*)mvpl + 0x17c) & 0x80000) {
                *(u32*)((char*)mvpl + 0x17c) &= ~0x80000;
                *(u32*)((char*)mvpl + 0x17c) |= 0x40000;
            } else {
                *(u32*)((char*)mvpl + 0x17c) |= 0x80000;
                *(u32*)((char*)mvpl + 0x17c) &= ~0x40000;
            }
        }
        break;
    }
    }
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

void fn_800EE398(void* mvpl) {
    typedef struct Effect { int kind; u32 word[2]; float x; u32 rest[10]; } Effect;
    typedef struct Templates { Effect effect[2]; } Templates;
    typedef struct Position { u32 x, y, z; } Position;
    extern const Templates lbl_802024F0;
    extern const float lbl_80202560[], lbl_80202564[], lbl_80202568[], lbl_8020256C[];
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void* fn_800DD9A0(void*, void*);
    extern int fn_800E348C(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800EA618(void*, void*, int);
    char* camera = 0;
    Templates templates = lbl_802024F0;
    void* child;

    child = fn_800F47C8(-1, 7, 0x22, 0, 0.0f, 255,
                      0.0f, 0.0f, 0.0f, 0x202, 0);
    *(void**)((char*)mvpl + 0x808) = child;
    if (child != 0) {
        *(Position*)((char*)mvpl + 0x7ac) = *(Position*)((char*)mvpl + 0x60);
        *(u32*)((char*)child + 0x8c) |= 0x2000;
        fn_800DD9A0(child, &templates.effect[0]);
        fn_800E348C(mvpl, 0, 0, 0, 0);
        *(u8*)((char*)mvpl + 0x90) = 1;
        *(u32*)((char*)child + 0x8c) |= 0x10000;
        templates.effect[1].x = lbl_80202564[0];
        fn_800DD9A0(child, &templates.effect[1]);
        templates.effect[1].x = lbl_80202568[0];
        fn_800DD9A0(child, &templates.effect[1]);
    }
    lbl_803381B0[0xa70 / 4] |= 0x200;
    if (*(u8*)((char*)mvpl + 0x95) == 0) {
        camera = *(char**)((char*)lbl_803381B0 + 0x1ddc) + 0x1e0;
        *(short*)((char*)mvpl + 0x7c4) = 5;
    } else if (*(u8*)((char*)mvpl + 0x95) == 1) {
        camera = *(char**)((char*)lbl_803381B0 + 0x1ddc) + 0x240;
        *(short*)((char*)mvpl + 0x7c4) = 6;
    }
    if (*(u32*)camera & 1) {
        *(float*)(camera + 4) = lbl_80202560[0];
        *(float*)(camera + 8) = lbl_8020256C[0];
        *(float*)(camera + 0xc) = lbl_80202560[0];
        fn_800EA618(camera + 0x28, mvpl, 0);
    }
}

void fn_800EE58C(void* mvpl) {
    typedef struct Vector { float x, y, z; } Vector;
    extern void* memset_like();
    extern void* fn_8019D610(void*, int);
    extern int fn_80129D10(int, int);
    extern void fn_801C8C60(float*, float*, float*);
    extern void fn_800EE754(void*, float*);
    extern void fn_800EE918(void*);
    extern const float lbl_80202570[], lbl_80202580[], lbl_80202584[];
    extern const double lbl_80202578[];
    char* child = *(char**)((char*)mvpl + 0x808);
    Vector displacement;
    Vector* delta = &displacement;
    float step;
    memset_like(&displacement, 0, sizeof(displacement));
    step = *(float*)((char*)lbl_803381B0 + 0x52484);
    *(Vector*)(child + 0x60) = *(Vector*)((char*)fn_8019D610(*(void**)((char*)mvpl + 0x84), 1) + 0xa0);
    switch (*(u8*)((char*)mvpl + 0x91)) {
    case 0:
        *(u32*)(child + 0x8c) &= ~0x8000;
        break;
    case 1:
        if (*(short*)((char*)mvpl + 0x7c4) == 0) {
            fn_80129D10(1, 5);
            *(short*)((char*)mvpl + 0x7c4) = 1;
        }
        if (lbl_803381B0[0xaa4 / 4] & 0x08000000)
            step = lbl_80202570[0];
        *(float*)((char*)mvpl + 0xa4) += step * lbl_80202578[0];
        if (*(float*)((char*)mvpl + 0xa4) > step + step)
            *(float*)((char*)mvpl + 0xa4) = step + step;
        displacement.z = *(float*)((char*)mvpl + 0xa4);
        displacement.y = *(float*)(child + 0x64) - *(float*)(child + 0x260);
        *(u32*)(child + 0x8c) |= 0x8000;
        fn_801C8C60((float*)((char*)mvpl + 0x7ac), (float*)delta, (float*)((char*)mvpl + 0x7ac));
        *(Vector*)((char*)mvpl + 0x60) = *(Vector*)((char*)mvpl + 0x7ac);
        break;
    }
    {
        Vector outgoing = displacement;
        fn_800EE754(mvpl, (float*)&outgoing);
    }
    *(float*)((char*)mvpl + 0xa8) -= lbl_80202580[0];
    if (*(float*)((char*)mvpl + 0xa8) < lbl_80202584[0])
        *(float*)((char*)mvpl + 0xa8) = lbl_80202584[0];
    fn_800EE918(mvpl);
    *(float*)((char*)mvpl + 0x64) = *(float*)(child + 0x2d4);
    fn_800E36CC(mvpl);
}

void fn_800EE754(void* mvpl, float* delta) {
    extern void fn_801C8C60(float*, float*, float*);
    extern void fn_800E9C34(void*, float*, int);
    typedef struct Actor {
        u8 padding[0xb7c];
        u32 bits[(0x1270 - 0xb7c) / 4];
    } Actor;
    typedef struct StateBits {
        u8 padding[0xab0];
        u32 bits[1];
    } StateBits;
    u8* player = lbl_802C6280;
    u32* active = (u32*)((char*)lbl_803381B0 + 0x4c2e0);
    Actor* actor;
    short i;
    for (actor = *(Actor**)((char*)lbl_803381B0 + 4);
         actor < *(Actor**)((char*)lbl_803381B0 + 4) + lbl_803381B0[0x38 / 4];
         actor++) {
        if ((*(u32*)((char*)actor + 0x8c) & 7) &&
            (*(u8*)((char*)actor + 0x94) == 0 ||
             *(u8*)((char*)actor + 0x94) == 15 ||
             *(u8*)((char*)actor + 0x94) == 12 ||
             *(u8*)((char*)actor + 0x94) == 13 ||
             *(u8*)((char*)actor + 0x94) == 11 ||
             *(u8*)((char*)actor + 0x94) == 0xbb ||
             *(u8*)((char*)actor + 0x94) == 0xc2) &&
            (actor->bits[*(short*)((char*)mvpl + 0x7c4) >> 5] &
             (0x80000000u >> (*(short*)((char*)mvpl + 0x7c4) & 31)))) {
            fn_801C8C60((float*)((char*)actor + 0x60), delta, (float*)((char*)actor + 0x60));
        }
    }
    for (i = 0; i < lbl_803381B0[0x44 / 4]; i++) {
        if ((active[i >> 5] >> (i & 31)) & 1) {
            char* object = *(char**)((char*)lbl_803381B0 + 0x10) + i * 0x388;
            if (!(*(u32*)(object + 0xd0) & 0x1000) &&
                !((*(u32*)(object + 0xd0) >> 21) & 1) &&
                (*(u32*)(object + 0x300) & 1)) {
                fn_800E9C34(object, delta, 1);
            }
        }
    }
    if (((StateBits*)lbl_803381B0)->bits[*(short*)((char*)mvpl + 0x7c4) >> 5] &
        (0x80000000u >> (*(short*)((char*)mvpl + 0x7c4) & 31))) {
        fn_801C8C60((float*)(player + 0x60), delta, (float*)(player + 0x60));
    }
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

void fn_800EE9C0(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_80225600[];
    extern float lbl_803381E8;
    lbl_803381E8 = *(float*)((char*)lbl_803381B0 + 0x52484);
    lbl_80225600[*(u8*)((char*)mvpl + 0x90)](mvpl);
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

void fn_800EEAAC(void* mvpl) {
    extern int fn_80005378(int, int, float);
    extern int fn_80129D10(int, int);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_80202594[], lbl_80202598[];
    void* child = *(void**)((char*)mvpl + 0x808);
    switch (*(u8*)((char*)mvpl + 0x92)) {
    case 0:
        *(u32*)((char*)mvpl + 0x804) |= 0x80000000;
        fn_80005378(2, 15, 10.0f);
        fn_80129D10(1, 27);
        ++*(u8*)((char*)mvpl + 0x92);
        break;
    case 1:
        *(float*)((char*)mvpl + 0x74) += lbl_80202594[0];
        if (*(float*)((char*)mvpl + 0x74) > lbl_80202598[0]) {
            fn_80005378(2, 20, 10.0f);
            **(u32**)((char*)mvpl + 0x304) &= ~0x04000000;
            if (child != 0) {
                **(u32**)((char*)child + 0x304) |= 0x04000000;
            }
            fn_800FE8C0(mvpl, 1, 0);
            fn_80129D10(1, 28);
        }
        break;
    }
}

void fn_800EEBA8(void* mvpl) {
    extern int fn_80005378(int, float, int);
    extern int fn_80129D10(int, int);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_8020259C[], lbl_802025A0[], lbl_802025A4[];
    void* child = *(void**)((char*)mvpl + 0x808);

    switch (*(u8*)((char*)mvpl + 0x92)) {
    case 0:
        *(u32*)((char*)mvpl + 0x804) &= 0x7fffffff;
        fn_80005378(2, lbl_8020259C[0], 15);
        fn_80129D10(1, 27);
        **(u32**)((char*)mvpl + 0x304) |= 0x04000000;
        if (child != 0) {
            **(u32**)((char*)child + 0x304) &= ~0x04000000;
        }
        (*(u8*)((char*)mvpl + 0x92))++;
        break;
    case 1:
        *(float*)((char*)mvpl + 0x74) -= lbl_802025A0[0];
        if (*(float*)((char*)mvpl + 0x74) < lbl_802025A4[0]) {
            fn_80005378(2, lbl_8020259C[0], 20);
            fn_800FE8C0(mvpl, 1, 0);
            fn_80129D10(1, 28);
        }
        break;
    }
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

void fn_800EED98(void* mvpl) {
    extern const float lbl_802025A8[], lbl_802025AC[], lbl_802025B0[], lbl_802025B4[];
    extern const float lbl_802025B8[], lbl_802025BC[], lbl_802025C0[], lbl_802025C4[];
    float step = *(float*)((char*)lbl_803381B0 + 0x52484);
    switch (*(u8*)((char*)mvpl + 0x91)) {
    case 0:
        if (*(u32*)((char*)mvpl + 0x790) & 0x40000) {
            *(float*)((char*)mvpl + 0xa4) = lbl_802025A8[0];
            *(float*)((char*)mvpl + 0x70) = lbl_802025AC[0];
            *(u32*)((char*)mvpl + 0x8c) |= 0x10;
            ++*(u8*)((char*)mvpl + 0x91);
        }
        break;
    case 1: {
        *(u8*)((char*)mvpl + 0x277) -= 4;
        if (*(u8*)((char*)mvpl + 0x277) < 4)
            *(u8*)((char*)mvpl + 0x277) = 4;
        *(float*)((char*)mvpl + 0xa4) -= step * lbl_802025B8[0];
        *(float*)((char*)mvpl + 0x68) -= lbl_802025B0[0];
        *(float*)((char*)mvpl + 0x74) += lbl_802025B4[0];
        *(float*)((char*)mvpl + 0xa4) += step * lbl_802025BC[0];
        {
            register float minimum asm("fr7") = lbl_802025C0[0];
            if (*(float*)((char*)mvpl + 0xa4) < minimum)
                *(float*)((char*)mvpl + 0xa4) = minimum;
        }
        *(float*)((char*)mvpl + 0x64) += *(float*)((char*)mvpl + 0xa4) * step;
        if (*(float*)((char*)mvpl + 0x64) < lbl_802025C4[0])
            fn_8019C7CC(mvpl);
        break;
    }
    }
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

void fn_800EEF74(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_8022562C[];
    extern Handler lbl_8022563C[];
    switch (*(u8*)((char*)mvpl + 0x94)) {
    case 0x2d:
        lbl_8022563C[*(u8*)((char*)mvpl + 0x90)](mvpl);
        break;
    case 0x2e:
        lbl_8022563C[*(u8*)((char*)mvpl + 0x90)](mvpl);
        break;
    case 0x36:
        lbl_8022563C[*(u8*)((char*)mvpl + 0x90)](mvpl);
        break;
    case 0x37:
        lbl_8022563C[*(u8*)((char*)mvpl + 0x90)](mvpl);
        break;
    case 0x9c:
    case 0x9d:
        lbl_8022563C[*(u8*)((char*)mvpl + 0x90)](mvpl);
        break;
    case 0x9e:
    case 0x9f:
    case 0xa0:
    case 0xa1:
        lbl_8022563C[*(u8*)((char*)mvpl + 0x90)](mvpl);
        break;
    default:
        lbl_8022562C[*(u8*)((char*)mvpl + 0x90)](mvpl);
        break;
    }
}

void fn_800EF018(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF024(void* mvpl) {
    extern u32 fn_8019D630(void);
    extern const float lbl_802025D0[], lbl_802025E0[], lbl_802025E4[];
    int state = *(u8*)((char*)mvpl + 0x91);
    if (state == 1) goto initialize;
    if (state <= 1) goto done;
    if (state == 2) goto update;
    goto done;
initialize:
    *(float*)((char*)mvpl + 0x7b0) = lbl_802025D0[0];
    *(float*)((char*)mvpl + 0x26c) = (int)(u8)(fn_8019D630() % 10) + 3;
    *(float*)((char*)mvpl + 0x270) = (int)(u8)(fn_8019D630() % 10) - 5;
    *(float*)((char*)mvpl + 0x26c) /= lbl_802025E0[0];
    *(float*)((char*)mvpl + 0x270) /= lbl_802025E0[0];
    ++*(u8*)((char*)mvpl + 0x91);
    *(u32*)((char*)mvpl + 0x8c) |= 0x10;
    goto done;
update:
    *(float*)((char*)mvpl + 0x7bc) += *(float*)((char*)mvpl + 0x26c);
    *(float*)((char*)mvpl + 0x7c0) += *(float*)((char*)mvpl + 0x270);
    *(u8*)((char*)mvpl + 0x277) -= 4;
    if (*(float*)((char*)mvpl + 0x7bc) > *(float*)((char*)mvpl + 0x7b0)) {
        *(u8*)((char*)mvpl + 0x91) = 0;
        *(u32*)((char*)mvpl + 0x8c) = 0;
    }
    *(float*)((char*)mvpl + 0x6c) += lbl_802025E4[0];
    *(float*)((char*)mvpl + 0x64) -= *(float*)((char*)mvpl + 0x7bc);
    *(float*)((char*)mvpl + 0x68) += *(float*)((char*)mvpl + 0x7c0);
done:
    return;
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

void fn_800EF28C(void* mvpl) {
    extern void* fn_8000583C(u32, float, float, float, float, float);

    *(u32*)((char*)mvpl + 0x8c) |= 0x10;
    *(u8*)((char*)mvpl + 0x277) = 0x80;
    *(u8*)((char*)mvpl + 0x90) = 1;
    *(void**)((char*)mvpl + 0x780) = fn_8000583C(
        0x40000000, *(float*)((char*)mvpl + 0x18c),
        1000.0f, 1000.0f, 30000.0f, -30000.0f);
}

void fn_800EF2FC(void* mvpl) {
    extern void fn_801A80F8(void*, int, int, int, int, int);
    extern int fn_801A4C60(void*, float*);
    extern void fn_801C8A50(float*, float*, float*);
    extern float fn_800DF310(void*, float*, float*, float*);
    extern const float lbl_802025F4[];
    float vertices[4][3];

    *(u32*)((char*)mvpl + 0x178) |= 0x40;
    fn_801A80F8(mvpl, 0x20, 3, 3, 2, 2);
    if (*(u32*)((char*)mvpl + 0x8c) & 0x40000) {
        fn_801A4C60(*(void**)((char*)mvpl + 0xc8), vertices[0]);
        fn_801C8A50(*(float**)((char*)mvpl + 0x84), vertices[0], vertices[0]);
        fn_801C8A50(*(float**)((char*)mvpl + 0x84), vertices[1], vertices[1]);
        fn_801C8A50(*(float**)((char*)mvpl + 0x84), vertices[2], vertices[2]);
        if (fn_800DF310((char*)lbl_803381B0 + 0x19e8, vertices[0], vertices[1], vertices[2]) <= lbl_802025F4[0]) {
            lbl_803381B0[0xa98 / 4] |= 0x10000;
        } else {
            lbl_803381B0[0xa98 / 4] &= ~0x10000;
        }
        if ((lbl_803381B0[0xa9c / 4] ^ lbl_803381B0[0xaa0 / 4]) & 0x10000) {
            lbl_803381B0[0xa98 / 4] |= 0x2000;
        }
        if (*(int*)((char*)lbl_803381B0 + 0xa8c) < 0) {
            *(u8*)((char*)mvpl + 0x90) = 3;
        }
    }
}

void fn_800EF420(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF42C(void* mvpl) {
    extern void fn_8019CD98(void*);
    void* child;
    *(u32*)((char*)lbl_803381B0 + 0xA8C) &= 0x7FFFFFFF;
    fn_8019C7CC(mvpl);
    *(u32*)((char*)lbl_803381B0 + 0xA98) |= 0x800;
    child = *(void**)((char*)mvpl + 0x780);
    if (child != 0) fn_8019CD98(child);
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

void fn_800EF578(void* mvpl) {
    typedef struct Vector { float x, y, z; } Vector;
    extern void memset_like(void*, int, int, ...);
    extern void* fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void*, void*, int);
    extern const float lbl_802025F8[], lbl_802025FC[], lbl_80202600[], lbl_80202604[];
    extern const float lbl_80202608[], lbl_8020260C[], lbl_80202610[], lbl_80202614[];
    Vector position;
    Vector rotation;
    Vector* pos;
    Vector* rot;
    register int kind asm("r30") = 3;
    register Vector* argument asm("r3");
    int preset;
    void* child;
    argument = &position;
    pos = argument;
    memset_like(argument, 0, 12);
    argument = &rotation;
    rot = argument;
    memset_like(argument, 0, 12);
    *(float*)((char*)mvpl + 0xa4) = lbl_802025F8[0];
    *(float*)((char*)mvpl + 0xa8) = lbl_802025F8[0];
    *(Vector*)((char*)mvpl + 0x7ac) = *(Vector*)((char*)mvpl + 0x60);
    preset = *(u8*)((char*)mvpl + 0x95) >> 4;
    *(u8*)((char*)mvpl + 0x95) &= 15;
    if (preset) {
        switch (preset) {
        case 1:
            position.y = lbl_802025FC[0];
            position.z = lbl_80202600[0];
            break;
        case 2:
            position.y = lbl_802025FC[0];
            position.z = lbl_80202604[0];
            break;
        case 3:
            position.y = lbl_80202608[0];
            position.z = lbl_80202600[0];
            rotation.y = lbl_8020260C[0];
            rotation.z = lbl_80202610[0];
            break;
        case 4:
            position.y = lbl_80202608[0];
            position.z = lbl_80202604[0];
            rotation.y = lbl_8020260C[0];
            rotation.z = lbl_80202610[0];
            break;
        case 5:
            position.y = lbl_802025FC[0];
            position.z = lbl_80202614[0];
            break;
        case 6:
            position.y = lbl_80202608[0];
            position.z = lbl_80202614[0];
            rotation.y = lbl_8020260C[0];
            rotation.z = lbl_80202610[0];
            break;
        }
        if (*(u8*)((char*)mvpl + 0x95) == 5) kind = 2;
        child = fn_8009F3C4(-1, 7, 0x9f, kind, 0.0f, 0xff, 0.0f, 0.0f, 0.0f, 0x1000202, 0xff, 0);
        *(void**)((char*)mvpl + 0x808) = child;
        if (child) {
            {
                u32 x = *(u32*)&position.x;
                u32 y = ((u32*)pos)[1];
                u32 z = ((u32*)pos)[2];
                u32* destination = (u32*)((char*)child + 0x60);
                *(u32*)((char*)child + 0x60) = x;
                destination[1] = y;
                destination[2] = z;
            }
            {
                u32 x = *(u32*)&rotation.x;
                u32 y = ((u32*)rot)[1];
                u32 z = ((u32*)rot)[2];
                u32* destination = (u32*)((char*)child + 0x6c);
                *(u32*)((char*)child + 0x6c) = x;
                destination[1] = y;
                destination[2] = z;
            }
            fn_800EA618((char*)child + 0x250, mvpl, -1);
        }
    }
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF7A8(void* mvpl) {
    extern void memset_like(void*, int, int, ...);
    extern void fn_800E9730(void*, float*, int, int);
    extern void fn_801C8C60(float*, float*, float*);
    extern double func_801B527C(double);
    extern double func_801B5398(double);
    extern const float lbl_80202618[], lbl_8020261C[], lbl_80202620[], lbl_80202624[];
    extern const float lbl_80202628[], lbl_8020262C[], lbl_80202630[];
    float delta[3];
    register float* movement asm("r29");
    u8* player = lbl_802C6280;
    void* child = *(void**)((char*)mvpl + 0x808);
    float step;
    int direction;

    movement = delta;
    memset_like(movement, (int)0, sizeof(delta));
    step = *(float*)((char*)lbl_803381B0 + 0x52484);
    direction = 0;
    if (*(u8*)((char*)mvpl + 0x95) == 0) {
        if (child) {
            if (*(void**)((char*)child + 0x304) == *(void**)(player + 0x30c) &&
                *(float*)(player + 0x64) - *(float*)(player + 0x2d4) < lbl_80202618[0]) {
                direction = 1;
            }
            if (*(void**)((char*)child + 0x304) == *(void**)(player + 0x314) &&
                *(float*)(player + 0x64) >= *(float*)(player + 0x2e0) - lbl_8020261C[0]) {
                direction = 2;
            }
        }
        if ((*(void**)((char*)mvpl + 0x304) == *(void**)(player + 0x30c) &&
             (*(u32*)(player + 0x174) & 0x100000)) || direction == 1) {
            if ((*(u32*)(player + 0x90) & 0xffff0000) == 0x010e0000)
                delta[1] -= step * lbl_80202620[0];
            else
                delta[1] -= step;
            fn_800E9730(*(void**)((char*)mvpl + 0x304), delta, 1, 0);
            if (child) fn_800E9730(*(void**)((char*)child + 0x304), delta, 1, 0);
            fn_801C8C60((float*)((char*)mvpl + 0x60), delta, (float*)((char*)mvpl + 0x60));
            if (*(float*)((char*)mvpl + 0x64) < *(float*)((char*)mvpl + 0x7b0) - lbl_80202624[0])
                *(float*)((char*)mvpl + 0x64) = *(float*)((char*)mvpl + 0x7b0) - lbl_80202624[0];
        } else if ((*(void**)((char*)mvpl + 0x304) == *(void**)(player + 0x314) &&
                    *(float*)(player + 0x64) >= *(float*)(player + 0x2e0) - lbl_8020261C[0]) || direction == 2) {
            if ((*(u32*)(player + 0x90) & 0xffff0000) == 0x010d0000)
                delta[1] += step * lbl_80202620[0];
            else
                delta[1] += step;
            fn_800E9730(*(void**)((char*)mvpl + 0x304), delta, 1, 0);
            if (child) fn_800E9730(*(void**)((char*)child + 0x304), delta, 1, 0);
            fn_801C8C60((float*)((char*)mvpl + 0x60), delta, (float*)((char*)mvpl + 0x60));
            if (*(float*)((char*)mvpl + 0x64) > *(float*)((char*)mvpl + 0x7b0) + lbl_80202624[0])
                *(float*)((char*)mvpl + 0x64) = *(float*)((char*)mvpl + 0x7b0) + lbl_80202624[0];
        } else {
            if (*(float*)((char*)mvpl + 0x64) < *(float*)((char*)mvpl + 0x7b0)) delta[1] += step;
            if (*(float*)((char*)mvpl + 0x64) > *(float*)((char*)mvpl + 0x7b0)) delta[1] -= step;
            fn_800E9730(*(void**)((char*)mvpl + 0x304), delta, 1, 0);
            if (child) fn_800E9730(*(void**)((char*)child + 0x304), delta, 1, 0);
            fn_801C8C60((float*)((char*)mvpl + 0x60), delta, (float*)((char*)mvpl + 0x60));
        }
    } else {
        if (*(u8*)((char*)mvpl + 0x95) & 1)
            delta[2] = func_801B527C(*(float*)((char*)mvpl + 0xac) * lbl_80202628[0] / lbl_8020262C[0]) * *(float*)((char*)mvpl + 0xa8) * step;
        if (*(u8*)((char*)mvpl + 0x95) & 2)
            delta[1] = func_801B5398(*(float*)((char*)mvpl + 0xac) * lbl_80202628[0] / lbl_8020262C[0]) * *(float*)((char*)mvpl + 0xa8) * step;
        *(float*)((char*)mvpl + 0xac) += *(float*)((char*)mvpl + 0xa4) * step;
        if (*(float*)((char*)mvpl + 0xac) >= lbl_80202630[0])
            *(float*)((char*)mvpl + 0xac) -= lbl_80202630[0];
        fn_800E9730(*(void**)((char*)mvpl + 0x304), movement, 1, 0);
        if (child) fn_800E9730(*(void**)((char*)child + 0x304), movement, 1, 0);
        fn_801C8C60((float*)((char*)mvpl + 0x60), movement, (float*)((char*)mvpl + 0x60));
    }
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

void fn_800EFBD0(void* mvpl) {
    typedef struct Effect { int kind; float y; u32 rest[12]; } Effect;
    typedef struct Templates { Effect effect[2]; } Templates;
    typedef struct Position { u32 x, y, z; } Position;
    extern const Templates lbl_80202634;
    extern const float lbl_802026A4[], lbl_802026A8[];
    extern void* fn_800DD9A0(void*, void*);
    Templates templates = lbl_80202634;
    short i;

    *(Position*)((char*)mvpl + 0x7ac) = *(Position*)((char*)mvpl + 0x60);
    if (*(u8*)((char*)mvpl + 0x94) == 0x42) {
        for (i = 0; i < 6; i++) {
            fn_800DD9A0(mvpl, &templates.effect[0]);
            templates.effect[0].y += lbl_802026A4[0];
        }
        *(u32*)((char*)mvpl + 0x8c) |= 0x18000;
    } else if (*(u8*)((char*)mvpl + 0x94) == 0xa2) {
        for (i = 0; i < 3; i++) {
            fn_800DD9A0(mvpl, &templates.effect[1]);
            templates.effect[1].y += lbl_802026A8[0];
        }
        *(u32*)((char*)mvpl + 0x8c) |= 0x18000;
    }
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EFD2C(void* mvpl) {
    extern int fn_80129E1C(void*, int, int);
    extern void fn_800FE8C0(void*, int, int);
    typedef struct Bitfields { char pad[0xa90]; u32 bits[9]; } Bitfields;
    float step = *(float*)((char*)lbl_803381B0 + 0x52484);
    u8* player = lbl_802C6280;
    switch (*(u8*)((char*)mvpl + 0x91)) {
    case 0:
        if (*(u32*)((char*)mvpl + 0x790) & 0x40000) {
            *(u32*)((char*)mvpl + 0x790) &= ~0x40000;
            fn_800FE8C0(mvpl, *(u8*)((char*)mvpl + 0x90), 3);
        }
        break;
    case 1:
        switch (*(u8*)((char*)mvpl + 0x92)) {
        case 0:
            if (*(float*)((char*)mvpl + 0x64) >= *(float*)((char*)mvpl + 0x7b0) + 330.0f) {
                fn_800FE8C0(mvpl, *(u8*)((char*)mvpl + 0x90), 0);
                break;
            }
            fn_80129E1C(mvpl, 0, 4);
            ++*(u8*)((char*)mvpl + 0x92);
            /* Fall through to movement in the same update. */
        case 1:
            *(float*)((char*)mvpl + 0x64) += step * 4.0f;
            if (*(float*)((char*)mvpl + 0x64) > *(float*)((char*)mvpl + 0x7b0) + 330.0f) {
                fn_80129E1C(mvpl, 1, 4);
                *(float*)((char*)mvpl + 0x64) = *(float*)((char*)mvpl + 0x7b0) + 330.0f;
                fn_800FE8C0(mvpl, *(u8*)((char*)mvpl + 0x90), 0);
            }
            break;
        }
        break;
    case 2:
        switch (*(u8*)((char*)mvpl + 0x92)) {
        case 0:
            if (*(float*)((char*)mvpl + 0x64) <= *(float*)((char*)mvpl + 0x7b0)) {
                fn_800FE8C0(mvpl, *(u8*)((char*)mvpl + 0x90), 0);
                break;
            }
            fn_80129E1C(mvpl, 2, 4);
            ++*(u8*)((char*)mvpl + 0x92);
            /* Fall through to movement in the same update. */
        case 1:
            *(float*)((char*)mvpl + 0x64) -= step * 4.0f;
            if (*(float*)((char*)mvpl + 0x64) < *(float*)((char*)mvpl + 0x7b0)) {
                fn_80129E1C(mvpl, 3, 4);
                if ((lbl_803381B0[0xc8c / 4] & 0xffff0000) == 0x02010000) {
                    if (lbl_803381B0[0x144 / 4] & 0x08000000) {
                        if (*(float*)(player + 0x264) < *(float*)((char*)mvpl + 0x68)) {
                            u32 bit = *(u8*)((char*)mvpl + 0x95) + 5;
                            ((Bitfields*)lbl_803381B0)->bits[bit >> 5] |= 0x80000000U >> (bit & 31);
                        }
                    } else {
                        if (*(float*)(player + 0x264) > *(float*)((char*)mvpl + 0x68)) {
                            ((Bitfields*)lbl_803381B0)->bits[*(u8*)((char*)mvpl + 0x95) >> 5] |= 0x80000000U >> (*(u8*)((char*)mvpl + 0x95) & 31);
                        }
                    }
                } else {
                    if (!(*(u8*)((char*)mvpl + 0x95) & 0x80) && *(float*)(player + 0x264) > *(float*)((char*)mvpl + 0x68)) {
                        ((Bitfields*)lbl_803381B0)->bits[*(u8*)((char*)mvpl + 0x95) >> 5] |= 0x80000000U >> (*(u8*)((char*)mvpl + 0x95) & 31);
                    }
                }
                *(float*)((char*)mvpl + 0x64) = *(float*)((char*)mvpl + 0x7b0);
                fn_800FE8C0(mvpl, *(u8*)((char*)mvpl + 0x90), 0);
            }
            break;
        }
        break;
    case 3:
        switch (*(u8*)((char*)mvpl + 0x92)) {
        case 0:
            if (*(float*)((char*)mvpl + 0x64) >= *(float*)((char*)mvpl + 0x7b0) + 330.0f) {
                fn_800FE8C0(mvpl, *(u8*)((char*)mvpl + 0x90), 0);
                break;
            }
            fn_80129E1C(mvpl, 0, 4);
            ++*(u8*)((char*)mvpl + 0x92);
            /* Fall through to movement in the same update. */
        case 1:
            *(float*)((char*)mvpl + 0x64) += step * 12.0f;
            if (*(float*)((char*)mvpl + 0x64) > *(float*)((char*)mvpl + 0x7b0) + 330.0f) {
                fn_80129E1C(mvpl, 1, 4);
                *(float*)((char*)mvpl + 0x64) = *(float*)((char*)mvpl + 0x7b0) + 330.0f;
                fn_800FE8C0(mvpl, *(u8*)((char*)mvpl + 0x90), 0);
            }
            break;
        }
        break;
    case 4:
        switch (*(u8*)((char*)mvpl + 0x92)) {
        case 0:
            if (*(float*)((char*)mvpl + 0x64) <= *(float*)((char*)mvpl + 0x7b0)) {
                fn_800FE8C0(mvpl, *(u8*)((char*)mvpl + 0x90), 0);
                break;
            }
            fn_80129E1C(mvpl, 2, 4);
            ++*(u8*)((char*)mvpl + 0x92);
            /* Fall through to movement in the same update. */
        case 1:
            *(float*)((char*)mvpl + 0x64) -= step * 12.0f;
            if (*(float*)((char*)mvpl + 0x64) < *(float*)((char*)mvpl + 0x7b0)) {
                fn_80129E1C(mvpl, 3, 4);
                if ((lbl_803381B0[0xc8c / 4] & 0xffff0000) == 0x02010000) {
                    if (lbl_803381B0[0x144 / 4] & 0x08000000) {
                        if (*(float*)(player + 0x264) < *(float*)((char*)mvpl + 0x68)) {
                            u32 bit = *(u8*)((char*)mvpl + 0x95) + 5;
                            ((Bitfields*)lbl_803381B0)->bits[bit >> 5] |= 0x80000000U >> (bit & 31);
                        }
                    } else {
                        if (*(float*)(player + 0x264) > *(float*)((char*)mvpl + 0x68)) {
                            ((Bitfields*)lbl_803381B0)->bits[*(u8*)((char*)mvpl + 0x95) >> 5] |= 0x80000000U >> (*(u8*)((char*)mvpl + 0x95) & 31);
                        }
                    }
                } else {
                    if (!(*(u8*)((char*)mvpl + 0x95) & 0x80) && *(float*)(player + 0x264) > *(float*)((char*)mvpl + 0x68)) {
                        ((Bitfields*)lbl_803381B0)->bits[*(u8*)((char*)mvpl + 0x95) >> 5] |= 0x80000000U >> (*(u8*)((char*)mvpl + 0x95) & 31);
                    }
                }
                *(float*)((char*)mvpl + 0x64) = *(float*)((char*)mvpl + 0x7b0);
                fn_800FE8C0(mvpl, *(u8*)((char*)mvpl + 0x90), 0);
            }
            break;
        }
        break;
    }
}

void fn_800F01D8(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800F01E4(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800F01F0(void) {
}
