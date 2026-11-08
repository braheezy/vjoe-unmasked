#include "include_asm.h"


typedef struct SupportPosition { float x, y, z; } SupportPosition;

void fn_80080BF4(void *actor, float *matrix, float *first, float *second)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    extern float fn_800E9124(float *, float *);
    unsigned char *a = actor;
    unsigned char *child;
    float v[3];
    float angle;

    fn_801C8A50(matrix, first, v);
    fn_801C8CA8(v, v, *(float *)(a + 0x80));
    if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) &&
        lbl_803381B0[0x52453]) {
        child = fn_8009F4E8(-1, 0x162017, 0x2d, 0, 0.0f, 255,
                        *(float *)(a + 0x60) + v[0],
                        *(float *)(a + 0x64) + v[1],
                        *(float *)(a + 0x68) + v[2],
                        0x202, a[0x831], a[0x794]);
    } else {
        child = fn_8009F4E8(-1, 0x162013, 0x2d, 0, 0.0f, 255,
                        *(float *)(a + 0x60) + v[0],
                        *(float *)(a + 0x64) + v[1],
                        *(float *)(a + 0x68) + v[2],
                        0x202, a[0x831], a[0x794]);
    }
    if (child) {
        *(unsigned int *)(child + 0x7a8) &= ~1U;
        fn_801C8A50(matrix, second, v);
        fn_801C8CA8(v, v, *(float *)(a + 0x80));
        v[0] += *(float *)(a + 0x60);
        v[1] += *(float *)(a + 0x64);
        v[2] += *(float *)(a + 0x68);
        *(void **)(child + 0x7a4) = actor;
        angle = -fn_800E9124((float *)(child + 0x60), v);
        *(float *)(child + 0x6c) = angle;
        *(float *)(child + 0x70) = 0.0f;
        *(float *)(child + 0x74) = 0.0f;
        *(SupportPosition *)(child + 0x25c) = *(SupportPosition *)(a + 0x60);
        *(float *)(child + 0x260) += 60.0f;
        *(float *)(child + 0x2d4) = -32000.0f;
    }
}

typedef unsigned char u8;

typedef unsigned int u32;

typedef struct Vec { float x, y, z; } Vec;

typedef struct Actor { u8 pad[0x84]; void* model; } Actor;

typedef struct Effect {
    u8 pad0[0x40];
    Vec position;
    u8 pad1[0x5c-0x4c];
    float field5c;
    u8 pad2[0x98-0x60];
    float field98, field9c;
    u8 pad3[0x10c-0xa0];
    u32 flags;
} Effect;

extern void* fn_800C503C(int, int, void*, int);

void fn_800800A8(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8019D630(void);
    extern void fn_800FE808(void *, float, float);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_80018CF0(void *, int, int);
    extern void fn_80080E3C(void *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019CAC0(void *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_80080BF4(void *, float *, float *, float *);
    extern void fn_80080DB4(struct Actor *, int, struct Vec *);
    extern void fn_800A26D0(void *);
    extern void fn_8007CA90(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FD1F4[], lbl_801FD1F8[], lbl_801FD1FC[], lbl_801FD200[];
    extern const float lbl_801FD204[], lbl_801FD208[], lbl_801FD20C[], lbl_801FD210[];
    extern const float lbl_801FD214[], lbl_801FD218[], lbl_801FD21C[], lbl_801FD220[];
    extern const float lbl_801FD224[], lbl_801FD228[], lbl_801FD22C[], lbl_801FD230[];
    extern const float lbl_801FD234[], lbl_801FD238[], lbl_801FD23C[], lbl_801FD240[];
    extern const float lbl_801FD244[], lbl_801FD248[], lbl_801FD24C[], lbl_801FD250[];
    extern const float lbl_801FD254[], lbl_801FD258[], lbl_801FD25C[], lbl_801FD260[];
    extern const float lbl_801FD264[], lbl_801FD268[], lbl_801FD26C[], lbl_801FD270[];
    unsigned char *a = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *target = lbl_802C6280;
    void *effect;
    float matrix[12];
    Vec first, second, rotation;

    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 9, 0, 0, 3);
        *(short *)(a + 0xfb6) = 0;
        *(unsigned int *)(a + 0x8c) &= ~0x8000u;
        *(unsigned int *)(a + 0x7a8) &= ~0x100u;
        *(unsigned int *)(a + 0x7a8) |= 0x10;
        a[0x830] = 240;
        *(float *)(a + 0x7dc) = lbl_801FD1F4[0];
        if (a[0x93]) {
            if (*(float *)(a + 0x70) < lbl_801FD1F8[0])
                *(float *)(a + 0x70) = lbl_801FD1FC[0];
            else
                *(float *)(a + 0x70) = lbl_801FD1F4[0];
        } else {
            if (*(float *)(a + 0x70) < lbl_801FD1F8[0])
                *(float *)(a + 0x70) = lbl_801FD1F4[0];
            else
                *(float *)(a + 0x70) = lbl_801FD1FC[0];
        }
        *(float *)(a + 0x7cc) = lbl_801FD1F4[0];
        a[0x93] = 0;
        ++a[0x92];
        /* Fall through. */
    case 1:
        if (fn_800E36CC(a))
            ++a[0x92];
        fn_800FE808(a, step * lbl_801FD200[0], *(float *)(a + 0x70));
        break;
    case 2:
        fn_800E348C(a, 10, 0, 4, 1);
        *(short *)(a + 0x9c) = (fn_8019D630() & 3) | 4;
        ++a[0x92];
        /* Fall through. */
    case 3:
        if (fn_800E36CC(a)) {
            ++a[0x93];
            if (a[0x93] >= *(short *)(a + 0x9c))
                a[0x92] = 4;
            else
                a[0x92] = 2;
        }
        fn_800FE808(a, step * lbl_801FD204[0], *(float *)(a + 0x70));
        break;
    case 4:
        fn_800E348C(a, 11, 0, 0, 6);
        *(unsigned int *)(a + 0x8c) |= 0x8000;
        ++a[0x92];
        /* Fall through. */
    case 5:
        fn_800FE808(a, step * lbl_801FD200[0], *(float *)(a + 0x70));
        if (fn_800E36CC(a))
            ++a[0x92];
        break;
    case 6:
        fn_800E348C(a, 3, 0, 16, 4);
        a[0x7e7] = 1;
        if (*(float *)(a + 0x70) < lbl_801FD1F8[0])
            *(float *)(a + 0x70) = lbl_801FD1F4[0];
        else
            *(float *)(a + 0x70) = lbl_801FD1FC[0];
        *(float *)(a + 0x7ec) = lbl_801FD208[0];
        *(unsigned int *)(a + 0x7e8) = 0x80000100;
        if (*(float *)(a + 0x70) <= lbl_801FD1F8[0])
            *(unsigned int *)(a + 0x7e8) = 0x82000100;
        else
            *(unsigned int *)(a + 0x7e8) = 0x81000100;
        ++a[0x92];
        /* Fall through. */
    case 7:
        fn_800E36CC(a);
        *(float *)(a + 0x70) += fn_800E9358(a + 0x60, target + 0x60,
            *(float *)(a + 0x70), (step * lbl_801FD20C[0]) * 2.0f);
        while (*(float *)(a + 0x70) >= lbl_801FD1FC[0])
            *(float *)(a + 0x70) -= lbl_801FD210[0];
        while (*(float *)(a + 0x70) <= lbl_801FD214[0])
            *(float *)(a + 0x70) += lbl_801FD210[0];
        if (*(float *)(a + 0x7ec) > lbl_801FD1F4[0])
            *(float *)(a + 0x7ec) += step * lbl_801FD218[0];
        else
            *(float *)(a + 0x7ec) += step * lbl_801FD21C[0];
        if (*(float *)(a + 0x7ec) < lbl_801FD220[0])
            ++a[0x92];
        break;
    case 8:
        fn_800E348C(a, 0x6d, 0, 1, 4);
        fn_80018CF0(a, 1, 1);
        *(unsigned int *)(a + 0x17c) &= ~0xc000u;
        fn_80080E3C(a);
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
            *(short *)(a + 0x9c) = 0;
        else
            *(short *)(a + 0x9c) = 1;
        *(short *)(a + 0x9e) = 0;
        ++a[0x92];
        /* Fall through. */
    case 9:
        *(float *)(a + 0x7ec) = step * lbl_801FD224[0];
        if (fn_800E36CC(a)) {
            if (++*(short *)(a + 0x9e) <= 1) {
                fn_80129E1C(a, 0x27, 0);
                break;
            }
        } else if (!(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) ||
                   !*(short *)(a + 0x9c)) {
            break;
        }
        a[0x92] = 10;
        break;
    case 10:
        fn_800E348C(a, 0x6a, 0, 0, 4);
        fn_80018CF0(a, 2, 2);
        *(unsigned int *)(a + 0x17c) |= 0xc000;
        *(unsigned int *)(a + 0x7a8) &= ~0x100u;
        *(unsigned int *)(a + 0x7a8) &= ~0x10u;
        a[0x830] = 0;
        *(short *)(a + 0xfb4) = 0;
        effect = *(void **)(a + 0xfe8);
        if (effect && fn_800C3358(effect, 0x297))
            fn_8019CAC0(effect);
        *(void **)(a + 0xfe8) = 0;
        effect = *(void **)(a + 0xfe4);
        if (effect && fn_800C3358(effect, 0x297))
            fn_8019CAC0(effect);
        *(void **)(a + 0xfe4) = 0;
        if (a[0x94] == 0x14)
            a[0x7d0] = 0;
        else
            a[0x7d0] += 6;
        a[0x7db] ^= 1;
        ++a[0x92];
        /* Fall through. */
    case 11:
        *(float *)(a + 0x7ec) = step * lbl_801FD224[0];
        if (fn_800E36CC(a))
            a[0x92] = 10;
        if (*(float *)(a + 0xf4) == lbl_801FD228[0] && a[0x7db]) {
            rotation = *(Vec *)(a + 0x6c);
            fn_800F89C4(matrix, &rotation);
            first.x = lbl_801FD22C[0];
            first.y = lbl_801FD230[0];
            first.z = lbl_801FD234[0];
            second.x = lbl_801FD22C[0];
            second.y = first.y + lbl_801FD238[0];
            second.z = first.z;
            fn_80080BF4(a, matrix, &first.x, &second.x);
            first.x = lbl_801FD22C[0];
            first.y = lbl_801FD23C[0];
            first.z = lbl_801FD234[0];
            second.x = lbl_801FD22C[0];
            second.y = first.y - lbl_801FD238[0];
            second.z = first.z;
            fn_80080BF4(a, matrix, &first.x, &second.x);
        } else if (*(float *)(a + 0xf4) == lbl_801FD240[0] && !a[0x7db]) {
            rotation = *(Vec *)(a + 0x6c);
            fn_800F89C4(matrix, &rotation);
            first.x = lbl_801FD22C[0];
            first.y = lbl_801FD244[0];
            first.z = lbl_801FD248[0];
            second.x = lbl_801FD22C[0];
            second.y = first.y + lbl_801FD238[0];
            second.z = first.z + lbl_801FD238[0];
            fn_80080BF4(a, matrix, &first.x, &second.x);
            first.x = lbl_801FD22C[0];
            first.y = lbl_801FD24C[0];
            first.z = lbl_801FD250[0];
            second.x = lbl_801FD22C[0];
            second.y = first.y - lbl_801FD238[0];
            second.z = first.z - lbl_801FD238[0];
            fn_80080BF4(a, matrix, &first.x, &second.x);
        } else if (*(float *)(a + 0xf4) == lbl_801FD208[0] && a[0x7db]) {
            rotation = *(Vec *)(a + 0x6c);
            fn_800F89C4(matrix, &rotation);
            first.x = lbl_801FD22C[0];
            first.y = lbl_801FD248[0];
            first.z = lbl_801FD254[0];
            second.x = lbl_801FD22C[0];
            second.y = first.y;
            second.z = first.z + lbl_801FD238[0];
            fn_80080BF4(a, matrix, &first.x, &second.x);
            first.x = lbl_801FD22C[0];
            first.y = lbl_801FD248[0];
            first.z = lbl_801FD258[0];
            second.x = lbl_801FD22C[0];
            second.y = first.y;
            second.z = first.z - lbl_801FD238[0];
            fn_80080BF4(a, matrix, &first.x, &second.x);
            if (a[0x1041] == 1)
                fn_800A26D0(a);
        } else if (*(float *)(a + 0xf4) == lbl_801FD25C[0] && !a[0x7db]) {
            rotation = *(Vec *)(a + 0x6c);
            fn_800F89C4(matrix, &rotation);
            first.x = lbl_801FD22C[0];
            first.y = lbl_801FD24C[0];
            first.z = lbl_801FD248[0];
            second.x = lbl_801FD22C[0];
            second.y = first.y - lbl_801FD238[0];
            second.z = first.z + lbl_801FD238[0];
            fn_80080BF4(a, matrix, &first.x, &second.x);
            first.x = lbl_801FD22C[0];
            first.y = lbl_801FD244[0];
            first.z = lbl_801FD250[0];
            second.x = lbl_801FD22C[0];
            second.y = first.y + lbl_801FD238[0];
            second.z = first.z - lbl_801FD238[0];
            fn_80080BF4(a, matrix, &first.x, &second.x);
            if (a[0x1041] == 1)
                fn_800A26D0(a);
        } else {
            goto finish_active;
        }
        first.x = lbl_801FD260[0];
        first.y = lbl_801FD1F4[0];
        first.z = lbl_801FD240[0];
        fn_80080DB4((struct Actor *)a, 12, &first);
        first.x = lbl_801FD264[0];
        first.y = lbl_801FD268[0];
        first.z = lbl_801FD1F4[0];
        fn_80080DB4((struct Actor *)a, 8, &first);
        fn_80129E1C(a, 0x18, 0);
        *(unsigned int *)(a + 0x7a8) &= ~0x100u;
finish_active:
        if (*(float *)(a + 0xf4) >= lbl_801FD26C[0]) {
            if (a[0x94] == 0x14)
                fn_8007CA90(a);
            if (a[0x7d0] > 4u)
                a[0x7d0] = 4;
            fn_800FE8D8(a, 1, 1, 7, 0);
        }
        break;
    case 12:
        fn_800E36CC(a);
        if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4) && !a[0x7e7] &&
            *(float *)(a + 0x7ec) <= lbl_801FD1F4[0]) {
            if (a[0x94] != 0x14 && a[0x7d0] > 5u)
                fn_800FE8C0(a, 1, 0x1e);
            else
                fn_800FE8C0(a, 1, 1);
        } else {
            *(float *)(a + 0x7ec) += step * lbl_801FD270[0];
        }
        break;
    }
}

void fn_80080DB4(Actor* actor, int joint, Vec* position) {
    Effect* effect=fn_800C503C(0x128,1,actor->model,joint);
    if(effect) {
        effect->flags=0x1040100;
        effect->position.x=position->x;
        effect->position.z=position->z;
        effect->field98=1.2f;
        effect->field5c=1.7f;
        effect->field9c=0.05f;
    }
}

void fn_80080E3C(void *actor)
{
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800C513C(int, int, float *);
    typedef struct AttachmentData {
        Vec position;
        int joint;
        unsigned char color[4];
        float scale;
    } AttachmentData;
    unsigned char *a = actor;
    unsigned char *child;
    unsigned char *effect;
    AttachmentData *data;
    Vec position;

    fn_80129E1C(actor, 0x27, 0);
    if (a[0x94] == 0x14)
        child = fn_800F47C8(-1, 7, 0x3a, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, a[0x794]);
    else
        child = fn_800F47C8(-1, 7, 0x65, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, a[0x794]);
    if (child) {
        *(float *)(child + 0x60) = -15.0f;
        *(float *)(child + 0x64) = -10.0f;
        *(float *)(child + 0x68) = 5.0f;
        *(float *)(child + 0xa4) = -1.0f;
        *(float *)(child + 0x74) = 1.5707964f;
        fn_800EA618(child + 0x250, actor, 8);
    }
    if (a[0x94] == 0x14)
        child = fn_800F47C8(-1, 7, 0x3a, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, a[0x794]);
    else
        child = fn_800F47C8(-1, 7, 0x65, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, a[0x794]);
    if (child) {
        *(float *)(child + 0x60) = 15.0f;
        *(float *)(child + 0x64) = -10.0f;
        *(float *)(child + 0x68) = 5.0f;
        *(float *)(child + 0xa4) = 1.0f;
        *(float *)(child + 0x74) = 1.5707964f;
        fn_800EA618(child + 0x250, actor, 12);
    }
    position.x = -15.0f;
    position.y = 10.0f;
    if (*(float *)(a + 0x70) <= 1.5707964f)
        position.z = 15.0f;
    else
        position.z = -15.0f;
    effect = fn_800C513C(0x297, 0x15, &position.x);
    if (effect) {
        *(float *)(effect + 0x238) = 40.0f;
        *(float *)(effect + 0x9c) = 0.1f;
        *(unsigned int *)(effect + 0x10c) = 0x1040100;
        fn_800EA618(effect + 0x258, actor, 8);
        data = (AttachmentData *)(effect + 0x114);
        data->position.x = position.x;
        data->position.y = position.y;
        data->position.z = position.z;
        data->joint = 8;
        data->color[0] = a[0x90];
        data->color[1] = a[0x91];
        data->color[2] = a[0x92];
        data->color[3] = a[0x93];
        data->scale = 2.7f;
    }
    *(void **)(a + 0xfe8) = effect;
    position.x = 15.0f;
    position.y = 10.0f;
    if (*(float *)(a + 0x70) <= 1.5707964f)
        position.z = 15.0f;
    else
        position.z = -15.0f;
    effect = fn_800C513C(0x297, 0x15, &position.x);
    if (effect) {
        *(float *)(effect + 0x238) = 40.0f;
        *(float *)(effect + 0x9c) = 0.1f;
        *(unsigned int *)(effect + 0x10c) = 0x1040100;
        fn_800EA618(effect + 0x258, actor, 12);
        data = (AttachmentData *)(effect + 0x114);
        data->position.x = position.x;
        data->position.y = position.y;
        data->position.z = position.z;
        data->joint = 12;
        data->color[0] = a[0x90];
        data->color[1] = a[0x91];
        data->color[2] = a[0x92];
        data->color[3] = a[0x93];
        data->scale = 2.7f;
    }
    *(void **)(a + 0xfe4) = effect;
}

extern unsigned char lbl_802C6280[];

extern void fn_800FE8D8(void *, int, int, int, int);

int fn_800811B0(unsigned char *actor, int unused)
{
    unsigned char *other = lbl_802C6280;
    double height = *(float *)(actor + 0xad8);
    if (height <= *(float *)(actor + 0x2d4) + 110.0f &&
        height >= *(float *)(actor + 0x2d4) + 50.0f) {
        if (*(float *)(actor + 0x70) < 1.5707964f) {
            if (*(float *)(other + 0x68) > *(float *)(actor + 0x68)) {
                fn_800FE8D8(actor, 1, 1, 4, 0);
                return 1;
            }
        } else {
            if (*(float *)(other + 0x68) < *(float *)(actor + 0x68)) {
                fn_800FE8D8(actor, 1, 1, 4, 0);
                return 1;
            }
        }
    }
    if (*(float *)(actor + 0xa50) > *(float *)(actor + 0x64) &&
        *(float *)(actor + 0xa50) < *(float *)(actor + 0x2e0) &&
        *(float *)(actor + 0xa50) != *(float *)(actor + 0x2d4) &&
        *(float *)(actor + 0x2d4) + 150.0f < *(float *)(actor + 0xa50) &&
        *(float *)(actor + 0xa50) < *(float *)(actor + 0x2d4) + 250.0f &&
        *(float *)(actor + 0x2d4) - 60.0f <= *(float *)(other + 0x2d4) &&
        *(float *)(other + 0x2d4) <= *(float *)(actor + 0x2d4) + 60.0f &&
        (*(float *)(actor + 0xad4) != 0.0f || *(int *)(actor + 0xadc) != 0)) {
        fn_800FE8D8(actor, 1, 20, 0, 0);
        return 1;
    }
    return 0;
}
