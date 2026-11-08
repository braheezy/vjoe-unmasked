#include "include_asm.h"

void fn_800CFE14(void *effect)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800D05D4(void *);
    extern float fn_800DFDBC(int);
    extern void fn_8018E070(void *, int);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_8019CAC0(void *);
    extern void fn_800C5758(void *);
    extern unsigned char *lbl_803381B0;
    typedef struct { float x, y, z; } Vector;
    Vector position;
    Vector size;
    unsigned char *p = effect;
    unsigned char *bounds = p + 0x300;
    register unsigned char *state asm("r29") = p + 0x114;
    unsigned char *actor = *(unsigned char **)(state + 0x1C);
    unsigned char *created;
    unsigned char *child;
    struct Fields { char pad[0x90]; float width,height,scale; };
    struct Fields *dims = (void *)p;
    float height;
    float limit;
    float surface;

    switch (p[0xA5]) {
    case 0:
        *(unsigned int *)(p + 0x10C) = 0x01040500;
        dims->scale = 0.01f;
        *(float *)(p + 0xB4) = 208.0f;
        *(float *)(p + 0xC4) = 1.0f;
        actor = fn_8009F3C4(-1, 3, 0x8E, 0, 0.0f, 255,
                            *(float *)(p + 0x40), *(float *)(p + 0x44), *(float *)(p + 0x48), 0x202, 255, 0);
        *(unsigned char **)(state + 0x1C) = actor;
        switch (p[0xCA]) {
        case 0: *(unsigned int *)(actor + 0xA14) |= 0x40000000; break;
        case 1: *(unsigned int *)(state + 0x18) |= 7; break;
        case 2: *(unsigned int *)(state + 0x18) |= 11; break;
        case 3:
            *(unsigned int *)(state + 0x18) |= 0x10;
            *(unsigned int *)(actor + 0xA14) |= 0x20000000;
            break;
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
            fn_80129E1C(actor, 1, 0);
        }
        p[0xA5]++;
        break;
    case 1:
        dims->scale += 0.01f;
        size.x = dims->width * dims->scale;
        size.y = dims->height * dims->scale;
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x20000000) {
            fn_80129E1C(actor, 1, 0);
        }
        *(float *)(bounds + 4) = *(float *)(p + 0xEC) * size.x * 0.5f - *(float *)(p + 0xF8) * size.x;
        *(float *)(bounds + 8) = -(*(float *)(p + 0xF0) * size.y) * 0.5f + *(float *)(p + 0xFC) * size.y;
        *(float *)(bounds + 0xC) = 0.0f;
        *(float *)(bounds + 0x1C) = *(float *)(p + 0xEC) * size.x * 0.5f;
        *(float *)(bounds + 0x20) = *(float *)(p + 0xF0) * size.y * 0.5f;
        *(float *)(bounds + 0x24) = *(float *)(bounds + 0x1C);
        *(float *)(actor + 0x7AC) = *(float *)(p + 0xEC) * size.x * 0.5f - *(float *)(p + 0xF8) * size.x;
        *(float *)(actor + 0x7B0) = -(*(float *)(p + 0xF0) * size.y) * 2.0f / 3.0f + *(float *)(p + 0xFC) * size.y;
        *(float *)(actor + 0x7B4) = 0.0f;
        *(float *)(actor + 0x7C0) = *(float *)(actor + 0x7BC) = *(float *)(actor + 0x7B8) = *(float *)(p + 0xEC) * size.x * 0.5f;
        if (fn_800D05D4(effect)) break;
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) limit = 2.0f;
        else limit = 0.5f;
        if (dims->scale > limit) {
            *(unsigned int *)(p + 0xD0) |= 0x20000;
            *(float *)(p + 0x5C) = -1.0f;
            *(float *)(p + 0x68) = -1.0f;
            p[0xA5]++;
        }
        break;
    case 2:
        if (dims->scale >= 1.0f) {
            *(unsigned int *)(actor + 0xA14) |= 0x08000000;
        }
        *(Vector *)(actor + 0x60) = *(Vector *)(p + 0x40);
        if (fn_800D05D4(effect)) break;
        height = *(float *)(p + 0x364);
        *(unsigned int *)(state + 0x18) &= ~0x10000000;
        if (*(unsigned int *)(state + 0x18) & 4) {
            if (height < *(float *)(lbl_803381B0 + 0x52424)) {
                height = *(float *)(lbl_803381B0 + 0x52424);
                *(unsigned int *)(state + 0x18) |= 0x10000000;
            }
        }
        if (*(unsigned int *)(state + 0x18) & 8) {
            if (*(short *)(state + 0x14) != -1) {
                float other = fn_800DFDBC(*(short *)(state + 0x14));
                if (height < other) {
                    height = other;
                    *(unsigned int *)(state + 0x18) |= 0x10000000;
                }
            }
        }
        surface = height - (*(float *)(bounds + 8) - *(float *)(bounds + 0x20));
        if (*(float *)(p + 0x44) < surface) {
            *(float *)(p + 0x44) = surface;
            *(float *)(p + 0x5C) = 0.0f;
            *(float *)(p + 0x68) = 0.0f;
            *(unsigned int *)(p + 0xD0) &= ~0x20000;
            p[0xA5]++;
        }
        break;
    case 3:
        position.x = *(float *)(p + 0x40);
        position.y = *(float *)(p + 0x44) + (*(float *)(bounds + 8) - *(float *)(bounds + 0x20));
        position.z = *(float *)(p + 0x48);
        if (dims->scale >= 1.0f && (*(unsigned int *)(state + 0x18) & 0x10000002) == 0x10000002) {
            fn_80129E1C(actor, 2, 0);
            created = fn_800F47C8(-1, 7, 0xD6, 0, 0.0f, 255, position.x, position.y, position.z, 0x1000202, 0);
            if (created) {
                *(float *)(created + 0x78) = dims->scale * 0.8f;
                *(float *)(created + 0x7C) = dims->scale * 0.8f;
                *(float *)(created + 0x80) = dims->scale * 0.8f;
                *(int *)(created + 0x2C4) = 1;
                if (*(unsigned int *)(state + 0x18) & 4) {
                    *(unsigned int *)(created + 0x804) |= 0x40000000;
                }
                fn_8018E070(&position, 0);
            }
            child = fn_800C513C(0x2A1, 5, &position);
            if (child) {
                fn_800C52FC(child, 0x8000, (unsigned char)(int)*(float *)(p + 0xB4), 0x10, *(float *)(p + 0xC4), 0, dims->scale, 0.0f, 0.0f);
                child[0xCA] = 1;
                if (created) fn_800EA618(child + 0x258, created, 0);
                *(unsigned int *)(child + 0xD0) |= 0x02000000;
            }
        } else if (*(unsigned int *)(state + 0x18) & 0x10) {
            if (dims->scale >= 1.0f && !(*(unsigned int *)(state + 0x18) & 0x20000000)) {
                unsigned char *spark;
                fn_80129E1C(actor, 3, 0);
                spark = fn_8009F3C4(-1, 3, 0xC4, 0, 0.0f, 255, position.x, position.y, position.z, 0x202, 255, 0);
                if (spark) *(float *)(spark + 0xB0) = dims->scale * 0.5f;
            } else {
                fn_80129E1C(actor, 3, 0);
                child = fn_800C513C(0x245, 0, &position);
                if (child) {
                    fn_800C52FC(child, 0x8000, (unsigned char)(int)*(float *)(p + 0xB4), 0x10, *(float *)(p + 0xC4), 0, dims->scale * 2.0f, 0.0f, 0.0f);
                }
            }
        } else if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
            fn_80129E1C(actor, 2, 0);
            child = fn_800C513C(0x2A1, 5, &position);
            if (child) {
                fn_800C52FC(child, 0x8000, (unsigned char)(int)*(float *)(p + 0xB4), 0x10, *(float *)(p + 0xC4), 0, dims->scale, 0.0f, 0.0f);
                child[0xCA] = 1;
            }
        } else {
            fn_80129E1C(actor, 0, 0);
            child = fn_800C513C(0x28B, 0, &position);
            if (child) {
                fn_800C52FC(child, 0x8000, (unsigned char)(int)*(float *)(p + 0xB4), 0x10, *(float *)(p + 0xC4), 0, dims->scale + 2.0f, 0.0f, 0.0f);
            }
        }
        if (actor) *(unsigned int *)(actor + 0x7A8) |= 0x80000000;
        fn_8019CAC0(effect);
        return;
    }
    fn_800C5758(effect);
}

int fn_800D05D4(void *effect)
{
    extern int fn_800EA708(void **, int, int);
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern void fn_8018DD1C(void *);
    extern void fn_8018D940(void *, int, int);
    extern const float lbl_80201038[];
    extern const float lbl_8020103C[];
    void *objects[256];
    unsigned char *p = effect;
    unsigned char *state = p + 0x114;
    int found;
    int count;
    short i;

    if (*(float *)(p + 0x98) >= lbl_80201038[0]) {
        found = 0;
        count = fn_800EA708(objects, 0x22003, 0x100080);
        for (i = 0; i < count; ++i) {
            unsigned char *actor = objects[i];
            if (actor[0x97] == 1 || actor[0x97] == 3) {
                unsigned char *position = *(unsigned char **)(actor + 0x84);
                if (func_801B5900(fn_800E90A4((float *)(position + 0xA0),
                                              (float *)(p + 0x40))) < lbl_8020103C[0]) {
                    if (*(unsigned int *)(state + 0x18) & 1) {
                        fn_8018DD1C(actor);
                    }
                    if (*(unsigned int *)(state + 0x18) & 0x10) {
                        fn_8018D940(actor, 1, 0);
                    }
                    found = 1;
                }
            }
        }
        if (found) {
            *(unsigned int *)(state + 0x18) |= 0x20000000;
            p[0xA5] = 3;
            return 1;
        }
    }
    return 0;
}

extern void fn_800C5758(void *effect);
extern void (*lbl_802211E4[])(void *effect);

void fn_800D06FC(void *effect)
{
    unsigned char *p = effect;
    unsigned char *state = p + 0x114;

    if (p[0xA4] == 0) {
        if (p[0xA5] != 4) {
            *(unsigned int *)(p + 0x22C) |= 0x40000;
        }
        *(unsigned int *)(p + 0xD0) |= 8;
    }
    fn_800C5758(effect);
    if (--*(short *)(state + 0x3A) < 0) {
        *(short *)(state + 0x3A) = 0;
        lbl_802211E4[p[0xA5]](effect);
    }
}

void fn_800D079C(void *effect)
{
    extern double func_801B527C(double);
    extern double func_801B5398(double);
    unsigned char *p = effect;
    unsigned char *state = p + 0x114;

    switch (p[0xA6]) {
    case 0:
        *(unsigned int *)(p + 0x10C) = 0x01040100;
        *(float *)(state + 0x14) = 8.0f;
        p[0xA6]++;
        break;
    case 1:
        if (*(float *)(state + 0x18) < 20.0f) {
            *(float *)(state + 0x18) += 0.5f;
        }
        *(float *)(p + 0x40) -= *(float *)(state + 0x18);
        if (*(float *)(p + 0x40) < *(float *)(state + 0x30) + 0.0f) {
            *(float *)(p + 0x40) = *(float *)(state + 0x30) + 0.0f;
            p[0xA6]++;
        }
        goto fade;
    case 2:
        *(float *)(p + 0x40) -= *(float *)(state + 0x18);
        *(float *)(state + 0x18) -= 2.0f;
        if (*(float *)(state + 0x18) < 0.0f) {
            *(float *)(state + 0x14) = (1.0f - *(float *)(p + 0x98)) / (float)*(short *)(state + 0x34);
            p[0xA6]++;
        }
    fade:
        *(float *)(p + 0xB4) += *(float *)(state + 0x14);
        *(float *)(state + 0x10) += 1.0f;
        if (*(float *)(state + 0x10) > 30.0f) {
            if (*(float *)(p + 0xB4) != 255.0f) {
                *(float *)(p + 0xB4) = 255.0f;
            }
            *(unsigned int *)(p + 0x10C) = 0;
        }
        break;
    case 3:
        {
            double x = *(float *)(p + 0x40);
            double cosine;
            double y;
            *(unsigned int *)(p + 0x10C) = 0;
            *(float *)(p + 0xB4) = 255.0f;
            cosine = func_801B527C(-1.3962634801864624);
            y = *(float *)(p + 0x44);
            *(float *)(p + 0x40) = x + cosine * 3.0;
            *(float *)(p + 0x44) = y + func_801B5398(-1.3962634801864624) * 3.0;
        }
        *(float *)(p + 0x98) += *(float *)(state + 0x14);
        if (--*(short *)(state + 0x34) < 0) {
            p[0xA6]++;
        }
        break;
    case 4:
        if (--*(short *)(state + 0x36) < 0) {
            p[0xA6]++;
        }
        break;
    case 5:
        *(unsigned int *)(p + 0x10C) = 0x01040100;
        p[0xA6]++;
        break;
    case 6:
        *(float *)(p + 0x98) += 0.08f;
        *(float *)(p + 0xB4) *= 0.94f;
        break;
    }
}

void fn_800D0A44(void *effect)
{
    extern int fn_80129D10(int, int);
    extern const float lbl_80201088[];
    extern const float lbl_8020108C[];
    extern const float lbl_80201090[];
    unsigned char *p = effect;
    unsigned char *state = p + 0x114;

    switch (p[0xA6]) {
    case 0:
        *(unsigned int *)(p + 0xD0) |= 0x4000;
        *(float *)(state + 0x30) = *(float *)(p + 0x7C) / (float)*(short *)(state + 0x34);
        *(float *)(state + 0x0C) = *(float *)(p + 0x230) / (float)*(short *)(state + 0x34);
        *(float *)(state + 0x10) = *(float *)(p + 0x234) / (float)*(short *)(state + 0x34);
        p[0xA6]++;
        break;
    case 1:
        *(float *)(p + 0x230) -= *(float *)(state + 0x0C);
        *(float *)(p + 0x234) -= *(float *)(state + 0x10);
        *(float *)(p + 0x40) += *(float *)(state + 0x18);
        *(float *)(p + 0x44) += *(float *)(state + 0x1C);
        *(float *)(p + 0x7C) -= *(float *)(state + 0x30);
        if (*(float *)(p + 0x7C) < lbl_80201088[0]) {
            *(float *)(p + 0x7C) = lbl_80201088[0];
            if (p[0xA7]) {
                fn_80129D10(0, 0x75);
            }
            p[0xA6]++;
        }
        break;
    case 2:
        if (--*(short *)(state + 0x36) < 0) {
            p[0xA6]++;
        }
        break;
    case 3:
        *(unsigned int *)(p + 0x10C) = 0x01040100;
        p[0xA6]++;
        break;
    case 4:
        *(float *)(p + 0x98) += lbl_8020108C[0];
        *(float *)(p + 0xB4) *= lbl_80201090[0];
        break;
    }
}

void fn_800D0BEC(void *effect)
{
    extern double func_801B527C(double);
    extern double func_801B5398(double);
    extern void fn_8019CAC0(void *);
    unsigned char *p = effect;
    unsigned char *state = p + 0x114;

    switch (p[0xA6]) {
    case 0:
        *(unsigned int *)(p + 0x10C) = 0x01040100;
        *(float *)(state + 0xC) = 255.0f / (float)*(short *)(state + 0x34);
        *(float *)(state + 0x10) = (1.5f - *(float *)(p + 0x98)) / (float)*(short *)(state + 0x34);
        p[0xA6]++;
        break;
    case 1:
        if (*(float *)(p + 0xB4) < 255.0f - *(float *)(state + 0xC)) {
            *(float *)(p + 0xB4) += *(float *)(state + 0xC);
        }
        *(float *)(p + 0x98) += *(float *)(state + 0x10);
        if (--*(short *)(state + 0x34) < 0) {
            *(unsigned int *)(p + 0x10C) = 0;
            p[0xA6]++;
        }
        break;
    case 2:
        if (--*(short *)(state + 0x36) < 0) {
            p[0xA6]++;
        }
        break;
    case 3:
        if (--*(short *)(state + 0x38) < 0) {
            p[0xA6]++;
        }
        if (*(float *)(state + 0x18) > 0.0f) {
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
        *(float *)(p + 0x40) += *(float *)(state + 0x18);
        if (*(float *)(p + 0x40) > 800.0f || *(float *)(p + 0x40) < -300.0f) {
            fn_8019CAC0(effect);
        }
        break;
    }
}

void fn_800D0E18(void *effect)
{
    extern int fn_80129D10(int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8019CAC0(void *);
    extern const float lbl_802010D8[];
    extern const float lbl_802010DC[];
    extern const float lbl_802010E0[];
    extern const float lbl_802010E4[];
    extern const float lbl_802010E8[];
    unsigned char *p = effect;
    unsigned char *state = p + 0x114;

    switch (p[0xA6]) {
    case 0:
        *(unsigned int *)(p + 0x10C) = 0x01040100;
        *(float *)(state + 0x0C) = 255 / *(short *)(state + 0x34);
        *(float *)(state + 0x10) = (*(float *)(state + 0x14) - *(float *)(p + 0x98)) / *(short *)(state + 0x34);
        p[0xA6]++;
        break;
    case 1:
        *(float *)(p + 0xB4) *= *(float *)(state + 0x0C);
        *(float *)(p + 0x98) += *(float *)(state + 0x10);
        if (--*(short *)(state + 0x34) < 0) {
            if (p[0xCA] == 1) {
                fn_80129D10(0, 0x77);
                if (p[0xCA] == 1) {
                    fn_80005378(2, 10, lbl_802010D8[0]);
                }
            }
            *(unsigned int *)(p + 0x10C) = 0;
            p[0xA6]++;
        }
        break;
    case 2:
        if (--*(short *)(state + 0x36) < 0) {
            *(unsigned int *)(p + 0x10C) = 0x01040100;
            p[0xA6]++;
        }
        break;
    case 3:
        *(float *)(p + 0x230) += *(float *)(state + 0x18);
        *(float *)(p + 0x234) += *(float *)(state + 0x1C);
        *(float *)(p + 0x40) -= *(float *)(state + 0x18);
        *(float *)(p + 0x44) -= *(float *)(state + 0x1C);
        *(float *)(p + 0x7C) += *(float *)(state + 0x20);
        *(float *)(p + 0xB4) *= lbl_802010DC[0];
        if (*(float *)(p + 0x40) > lbl_802010E0[0] ||
            *(float *)(p + 0x40) < lbl_802010E4[0] ||
            *(float *)(p + 0x44) > lbl_802010E8[0] ||
            *(float *)(p + 0x44) < lbl_802010E4[0]) {
            fn_8019CAC0(effect);
        }
        break;
    }
}

void fn_800D1044(void *effect)
{
    extern float fn_8019D704(void);
    extern float fn_8019D6A4(void);
    extern void fn_8019CAC0(void *);
    extern const float lbl_802010F8[], lbl_802010FC[], lbl_80201100[], lbl_80201104[];
    extern const float lbl_80201108[], lbl_8020110C[], lbl_80201110[], lbl_80201114[], lbl_80201118[];
    unsigned char *p = effect;
    unsigned char *state = p + 0x114;

    switch (p[0xA6]) {
    case 0:
        *(unsigned int *)(p + 0x10C) = 0x01040100;
        *(float *)(state + 0x0C) = 255 / *(short *)(state + 0x34);
        *(float *)(state + 0x10) = (*(float *)(state + 0x14) - *(float *)(p + 0x98)) / *(short *)(state + 0x34);
        p[0xA6]++;
        break;
    case 1:
        *(float *)(p + 0xB4) += *(float *)(state + 0x0C);
        *(float *)(p + 0x98) += *(float *)(state + 0x10);
        if (--*(short *)(state + 0x34) < 0) {
            *(float *)(p + 0x98) = *(float *)(state + 0x14);
            *(unsigned int *)(p + 0x10C) = 0;
            p[0xA6]++;
        }
        break;
    case 2:
        if (*(short *)(state + 0x38) >= 0) {
            --*(short *)(state + 0x36);
        }
        if (*(short *)(state + 0x36) < 0) {
            p[0xA6]++;
            *(float *)(p + 0x88) = fn_8019D704() * lbl_802010F8[0];
            *(float *)(p + 0x58) = *(float *)(p + 0x88) / lbl_802010FC[0];
            *(float *)(p + 0x5C) = -fn_8019D6A4() + lbl_80201100[0];
            *(float *)(p + 0x70) = fn_8019D6A4() + lbl_80201104[0];
        }
        break;
    case 3:
        if (*(float *)(p + 0x230) > lbl_80201108[0]) {
            *(float *)(p + 0x230) -= lbl_80201108[0];
        } else if (*(float *)(p + 0x230) < lbl_8020110C[0]) {
            *(float *)(p + 0x230) += lbl_80201108[0];
        }
        if (*(float *)(p + 0x234) > lbl_80201108[0]) {
            *(float *)(p + 0x234) -= lbl_80201108[0];
        } else if (*(float *)(p + 0x234) < lbl_8020110C[0]) {
            *(float *)(p + 0x234) += lbl_80201108[0];
        }
        if (*(float *)(p + 0x40) > lbl_80201110[0] ||
            *(float *)(p + 0x40) < lbl_80201114[0] ||
            *(float *)(p + 0x44) > lbl_80201118[0] ||
            *(float *)(p + 0x44) < lbl_80201114[0]) {
            fn_8019CAC0(effect);
        }
        break;
    }
}

void fn_800D12A8(void *effect)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern float fn_8019D6A4(void);
    extern float fn_8019D704(void);
    extern int fn_8019D630(void);
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    typedef struct { float x, y, z; } Vector;
    unsigned char *p = effect;
    unsigned char *state = p + 0x114;
    unsigned char *actor = *(unsigned char **)(state + 0x3C);
    unsigned char *base = lbl_802C6280;
    unsigned char *child;
    short i;
    Vector position;

    if (p[0xA4] == 0) {
        if (p[0xCA] == 1) {
            *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x8000;
            if (actor == 0) {
                child = fn_800C503C(0x12F, 0x2B, *(void **)(base + 0x84), 6);
            } else {
                child = fn_800C503C(0x12F, 0x2B, *(void **)(actor + 0x84), *(int *)(state + 0x40));
            }
            if (child) {
                unsigned char *childState = child + 0x114;
                if (actor == 0) {
                    *(float *)(child + 0x40) = -19.0f;
                    *(float *)(child + 0x48) = -4.0f;
                    *(float *)(child + 0x44) = 3.0f;
                }
                child[0xCA] = 0;
                *(float *)(child + 0x88) = -0.03f;
                *(float *)(child + 0x98) = *(float *)(p + 0x98);
                *(short *)(childState + 0x34) = *(short *)(state + 0x34);
                *(unsigned int *)(child + 0x10C) = 0x01040100;
            }
        }
        *(unsigned int *)(p + 0xD0) |= 8;
        *(unsigned int *)(p + 0x22C) |= 0x40000;
        if (p[0xCA] != 2) {
            *(short *)(p + 0xD4) = -1;
        }
    }
    fn_800C5758(effect);
    if (p[0xCA] != 2) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x8000) == 0) {
            *(float *)(p + 0xB4) = 160.0f;
            if (p[0xCA] == 1) {
                for (i = 0; i < 1; ++i) {
                    position = *(Vector *)(p + 0x264);
                    if (actor == 0) {
                        child = fn_800C503C(0x12F, 0x2B, *(void **)(base + 0x84), 6);
                    } else {
                        child = fn_800C503C(0x12F, 0x2B, *(void **)(actor + 0x84), *(int *)(state + 0x40));
                    }
                    if (child) {
                        if (actor == 0) {
                            *(float *)(child + 0x40) = -19.0f;
                            *(float *)(child + 0x48) = -4.0f;
                            *(float *)(child + 0x44) = 3.0f;
                        }
                        *(float *)(child + 0x98) = fn_8019D6A4() * 0.6f * *(float *)(p + 0x98);
                        if (*(float *)(child + 0x98) == 0.0f) {
                            *(float *)(child + 0x98) = *(float *)(p + 0x98) * 0.05f;
                        }
                        *(float *)(child + 0x60) = fn_8019D704() * 4.5f * *(float *)(p + 0x98) + *(float *)(child + 0x98);
                        *(float *)(child + 0x58) = fn_8019D704() * 4.5f * *(float *)(p + 0x98) + *(float *)(child + 0x98);
                        *(float *)(child + 0x5C) = fn_8019D704() * 4.5f * *(float *)(p + 0x98) + *(float *)(child + 0x98);
                        if ((fn_8019D630() & 1) || *(float *)(child + 0x98) > *(float *)(p + 0x98) * 0.2f) {
                            *(unsigned int *)(child + 0x10C) = 0x01040100;
                        }
                        *(float *)(child + 0xC4) = 0.9f;
                        *(float *)(child + 0x88) = fn_8019D704() * 10.0f;
                        child[0xCA] = 2;
                        *(unsigned int *)(child + 0xD0) |= 0x4000;
                    }
                }
                if (p[0xCA] == 1 && *(short *)(state + 0x34) < 0) {
                    *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x8000;
                }
            }
        } else {
            switch (p[0xA6]) {
            case 0:
                *(unsigned int *)(p + 0x10C) = 0x01040100;
                *(float *)(state + 0x14) = *(float *)(p + 0x98);
                p[0xA6]++;
                break;
            case 1:
                *(float *)(p + 0x88) += *(float *)(p + 0x88) * 0.3f;
                *(float *)(p + 0x98) += 0.04f;
                *(float *)(p + 0xC4) = 0.9f;
                break;
            }
        }
    }
}

void fn_800D1690(void *effect)
{
    extern unsigned char *lbl_803381B0;
    extern double func_801B5398(double);
    unsigned char *p = effect;
    float *state = (float *)(p + 0x114);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if (p[0xA4] == 0) {
        state[5] = 0.0f;
        state[6] = *(float *)(p + 0x44);
    }
    fn_800C5758(effect);
    state[5] += step * 10.0f;
    if (state[5] >= 360.0f) {
        state[5] -= 360.0f;
    }
    {
        float base = state[6];
        *(float *)(p + 0x44) = base + func_801B5398(state[5] * 3.1415927f / 180.0f) * 10.0;
    }
}

extern void fn_8019CAC0(void *effect);
extern void fn_800C42C4(void *effect);
extern void (*lbl_802211F8[])(void *effect);

void fn_800D1760(void *effect)
{
    unsigned char *p = effect;

    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_802211F8[p[0xA4]](effect);
        fn_800C42C4(effect);
        if (*(float *)(p + 0xB4) < 1.0f ||
            (*(float *)(p + 0xA8) < 1.0f &&
             *(float *)(p + 0xAC) < 1.0f &&
             *(float *)(p + 0xB0) < 1.0f)) {
            fn_8019CAC0(effect);
        }
        if (*(float *)(p + 0x98) <= 0.0f) {
            fn_8019CAC0(effect);
        }
    }
}

extern void fn_800C49D4(void *effect);

void fn_800D1824(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

void fn_800D1858(void *effect)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern double func_801B45C0(double, double);
    extern int fn_800C4C4C(void *);
    extern int fn_800C3358(void *, unsigned short);
    extern const float lbl_80201180[], lbl_80201184[], lbl_80201188[], lbl_8020118C[];
    typedef struct { float x, y, z; } Vector;
    Vector displacement;
    Vector rotation;
    float matrix[12];
    Vector angles;
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *state = p + 0x114;
    float step = *(float *)(lbl_803381B0 + 0x52478);

    if (step != lbl_80201180[0] && !(*(unsigned int *)(p + 0xD0) & 8)) {
        angles = *(Vector *)(p + 0x74);
        fn_800F89C4(matrix, &angles);
        fn_801C8A50(matrix, (float *)(p + 0x58), (float *)&displacement);
        fn_801C8CA8((float *)&displacement, (float *)&displacement, step);
        fn_801C8C60((float *)(p + 0x40), (float *)&displacement, (float *)(p + 0x40));
        fn_801C8CA8((float *)(p + 0x80), (float *)&rotation, step);
        fn_801C8C60((float *)(p + 0x74), (float *)&rotation, (float *)(p + 0x74));
        *(float *)(p + 0x98) += *(float *)(p + 0x9C) * step;
        *(float *)(p + 0xB4) *= func_801B45C0(*(float *)(p + 0xC4), step);

        if (fn_800C4C4C(effect) == 2) {
            if (p[0xA4] == 1) {
                *(float *)(p + 0xC4) = lbl_80201184[0];
                *(unsigned int *)(p + 0x10C) = 0x01040100;
                *(unsigned int *)(p + 0xD0) &= ~0x2000;
                *(short *)(p + 0xD4) = 0;
                if (fn_800C3358(effect, 0x13F)) {
                    *(float *)(p + 0x9C) = lbl_80201188[0];
                } else {
                    *(float *)(p + 0x9C) = lbl_8020118C[0];
                }
                p[0xA4] = 2;
            }
        }
    } else {
        angles = *(Vector *)(p + 0x74);
        fn_800F89C4(matrix, &angles);
        fn_801C8A50(matrix, (float *)(p + 0x58), (float *)&displacement);
        fn_801C8C60((float *)(p + 0x40), (float *)&displacement, (float *)(p + 0x40));
        fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
        *(float *)(p + 0x98) += *(float *)(p + 0x9C);
        *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
        if (fn_800C4C4C(effect) == 2) {
            if (p[0xA4] == 1) {
                *(float *)(p + 0xC4) = lbl_80201184[0];
                *(unsigned int *)(p + 0x10C) = 0x01040100;
                *(unsigned int *)(p + 0xD0) &= ~0x2000;
                *(short *)(p + 0xD4) = 0;
                if (fn_800C3358(effect, 0x13F)) {
                    *(float *)(p + 0x9C) = lbl_80201188[0];
                } else {
                    *(float *)(p + 0x9C) = lbl_8020118C[0];
                }
                p[0xA4] = 2;
            }
        }
    }

    if (p[0xA4] == 1) {
        unsigned int stamp = *(unsigned int *)(base + 0x90) & 0xFFFF0000;
        if ((*(unsigned int *)(state + 4) & 0xFFFF0000) != stamp) {
            unsigned char *slots = lbl_802C6280;
            if (*(int *)state == 0) {
                *(int *)(slots + 0x1040) = 0;
            }
            if (*(int *)state == 1) {
                *(int *)(slots + 0x1044) = 0;
            }
            *(unsigned int *)(p + 0xD0) |= 1;
        }
    }
}

extern void fn_800C5758(void* effect);

void fn_800D1B28(void* effect)
{
    fn_800C5758(effect);
}

extern unsigned char *lbl_803381B0;

extern void fn_8019CAC0(void *effect);

extern void (*lbl_80221204[])(void *effect);

void fn_800D1B48(void *effect)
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
        lbl_80221204[p[0xA4]](effect);
        if (remove) {
            fn_8019CAC0(effect);
        }
    }
}

extern void fn_800C49D4(void *effect);

void fn_800D1BE4(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 3;
}

void fn_800D1C18(void *effect)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800FE1A8(void *actor);
    extern int fn_800C4C4C(void *effect);
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *state = p + 0x114;

    fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
    *(float *)(p + 0x40) = *(float *)(state + 4) + (float)(signed char)base[0x2900];
    *(float *)(p + 0x44) = *(float *)(state + 8);
    *(float *)(p + 0x44) += (float)(signed char)base[0x2901];
    if (state[0x11] != 0) {
        fn_800FE1A8(effect);
    }
    if (fn_800C4C4C(effect) == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

void fn_800D1CF8(void *effect)
{
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    typedef struct { float x, y, z; } Vector;
    Vector displacement;
    float matrix[12];
    Vector angles;
    extern unsigned char lbl_802C6280[];
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *state = p + 0x114;

    *(float *)(p + 0x40) = *(float *)(state + 4) + (float)(signed char)base[0x2900];
    *(float *)(p + 0x44) = *(float *)(state + 8);
    *(float *)(p + 0x44) += (float)(signed char)base[0x2901];
    angles = *(Vector *)(p + 0x74);
    fn_800F89C4(matrix, &angles);
    fn_801C8A50(matrix, (float *)(p + 0x58), (float *)&displacement);
    fn_801C8C60((float *)(p + 0x40), (float *)&displacement, (float *)(p + 0x40));
    fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
    *(float *)(p + 0x98) += *(float *)(p + 0x9C);
    *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    if (*(float *)(p + 0xB4) < 1.0f ||
        (*(float *)(p + 0xA8) < 1.0f &&
         *(float *)(p + 0xAC) < 1.0f &&
         *(float *)(p + 0xB0) < 1.0f)) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

void fn_800D1E58(void *effect)
{
    unsigned char *p = effect;
    float *state = (float *)(p + 0x114);
    float target[3];

    target[0] = state[5];
    target[1] = state[6];
    target[2] = 0.0f;
    if (p[0xA7] < 24) {
        *(float *)(p + 0x40) = state[1] + (target[0] - state[1]) / 24.0f * (float)(int)p[0xA7];
        *(float *)(p + 0x44) = state[2] + (target[1] - state[2]) / 24.0f * (float)(int)p[0xA7];
    } else {
        state[1] = target[0];
        state[2] = target[1];
        state[3] = target[2];
        p[0xA4] = 1;
    }
    *(float *)(p + 0x48) = 0.0f;
    p[0xA7]++;
}

void fn_800D1F14(void *effect)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_801C8A50(float *, float *, float *);
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern double func_801B5398(double);
    extern void *fn_800C503C(int, int, void *, int);
    extern float fn_8019D6A4(void);
    extern float fn_8019D704(void);
    typedef struct { float x, y, z; } Vector;
    Vector direction;
    Vector position;
    unsigned char *p = effect;
    unsigned char *base = lbl_802C6280;
    unsigned char *state = p + 0x114;
    unsigned char *child;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float distance;
    short i;

    fn_800C5758(effect);
    position = *(Vector *)(p + 0x40);
    if (*(unsigned int *)(p + 0xD0) & 0x10) {
        fn_801C8A50(*(float **)(p + 0x8C), (float *)(p + 0x40), (float *)&position);
    }
    if (*(unsigned int *)(p + 0xD0) & 0x40) {
        fn_801C8A50(*(float **)(p + 0x25C), (float *)(p + 0x40), (float *)&position);
    }
    {
        struct History { char pad[0x4C]; Vector entry[16]; } *history = (void *)state;
        for (i = 15; i > 0; --i) {
            history->entry[i] = history->entry[i - 1];
        }
    }
    *(Vector *)(state + 0x4C) = position;
    distance = func_801B5900(fn_800E90A4((float *)&position, (float *)(state + 0x58)));
    fn_801C8C84((float *)(state + 0x58), (float *)&position, (float *)&direction);
    fn_800EA3D0((float *)&direction, (float *)&direction);
    fn_801C8CA8((float *)&direction, (float *)&direction, 2.0f);
    if (p[0xCA] == 0) {
        *(float *)(state + 0x44) += step * 10.0f;
        *(float *)(state + 0x48) += step * 15.0f;
        if (*(float *)(state + 0x40) >= 360.0f) {
            *(float *)(state + 0x40) = 0.0f;
        }
        if (*(float *)(state + 0x44) >= 360.0f) {
            *(float *)(state + 0x44) = 0.0f;
        }
        if (*(float *)(state + 0x48) >= 360.0f) {
            *(float *)(state + 0x48) = 0.0f;
        }
    } else {
        *(float *)(state + 0x40) += step * 8.0f;
        *(float *)(state + 0x48) += step * 4.0f;
        if (*(float *)(state + 0x40) >= 360.0f) {
            *(float *)(state + 0x40) = 0.0f;
        }
        if (*(float *)(state + 0x44) >= 360.0f) {
            *(float *)(state + 0x44) = 0.0f;
        }
        if (*(float *)(state + 0x48) >= 360.0f) {
            *(float *)(state + 0x48) = 0.0f;
        }
    }
    *(float *)(p + 0xA8) = func_801B5398(*(float *)(state + 0x40) * 3.1415927f / 180.0f) * 112.0 + 128.0;
    *(float *)(p + 0xAC) = func_801B5398(*(float *)(state + 0x44) * 3.1415927f / 180.0f) * 112.0 + 128.0;
    {
        float color = func_801B5398(*(float *)(state + 0x48) * 3.1415927f / 180.0f) * 112.0 + 128.0;
        unsigned char *context = lbl_803381B0;
        *(float *)(p + 0xB0) = color;
        if (!(*(unsigned int *)(context + 0xA8C) & 0x8000)) {
            *(float *)(p + 0xB4) += step * 5.0f;
            if (*(float *)(p + 0xB4) >= 254.0f) {
                *(float *)(p + 0xB4) = 254.0f;
            }
            *(float *)(state + 0x3C) += step;
            if (p[0xCA] == 0 && (int)*(float *)(state + 0x3C) > 3) {
                *(float *)(state + 0x3C) = 0.0f;
                child = fn_800C503C(0x812F, 0, *(void **)(base + 0x84), 6);
                if (child) {
                    *(float *)(child + 0x40) = -19.0f;
                    *(float *)(child + 0x48) = -4.0f;
                    *(float *)(child + 0x44) = 3.0f;
                    *(float *)(child + 0x98) = fn_8019D6A4() * 0.6f * *(float *)(p + 0x98);
                    if (*(float *)(child + 0x98) == 0.0f) {
                        *(float *)(child + 0x98) = *(float *)(p + 0x98) * 0.05f;
                    }
                    if (distance < 2.0f) {
                        *(float *)(child + 0x60) = fn_8019D704() * 4.5f * *(float *)(p + 0x98) + *(float *)(child + 0x98);
                        *(float *)(child + 0x58) = fn_8019D704() * 4.5f * *(float *)(p + 0x98) + *(float *)(child + 0x98);
                        *(float *)(child + 0x5C) = fn_8019D704() * 4.5f * *(float *)(p + 0x98) + *(float *)(child + 0x98);
                    } else {
                        *(float *)(child + 0x58) = direction.x;
                        *(float *)(child + 0x5C) = direction.y;
                        *(float *)(child + 0x60) = direction.z;
                    }
                    *(unsigned int *)(child + 0x10C) = 0x01040100;
                    *(float *)(child + 0xA8) = *(float *)(p + 0xA8);
                    *(float *)(child + 0xAC) = *(float *)(p + 0xAC);
                    *(float *)(child + 0xB0) = *(float *)(p + 0xB0);
                    *(float *)(child + 0xB4) = 254.0f;
                    *(float *)(child + 0x228) = 60.0f;
                    *(float *)(child + 0xC4) = 0.95f;
                    *(float *)(child + 0x88) = fn_8019D704() * 10.0f;
                    *(unsigned int *)(child + 0xD0) |= 0x4000;
                }
            }
        } else {
            *(float *)(p + 0x88) += *(float *)(p + 0x88) * 0.3f * step;
            *(float *)(p + 0x98) += step * 0.04f;
            *(float *)(p + 0xC4) = 0.9f;
        }
    }
}

extern void (*lbl_80221214[])(void *effect);
extern void fn_800D27F0(void *effect);

void fn_800D2410(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;

    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_80221214[p[0xA4]](effect);
        fn_800D27F0(effect);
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

void fn_800D24C4(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

void fn_800D24F8(void *effect)
{
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern double func_801B45C0(double, double);
    extern int fn_800C4C4C(void *);
    extern const float lbl_8020122C[], lbl_80201230[];
    float movement[3];
    unsigned char *p = effect;
    int status;
    unsigned char *context;
    double factor;

    if (*(float *)(lbl_803381B0 + 0x52478) != lbl_8020122C[0] && !(*(unsigned int *)(p + 0xD0) & 8)) {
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
        factor = func_801B45C0(*(float *)(p + 0xA0), *(float *)(context + 0x52478));
        context = lbl_803381B0;
        *(float *)(p + 0x9C) *= factor;
        factor = func_801B45C0(*(float *)(p + 0xB8), *(float *)(context + 0x52478));
        context = lbl_803381B0;
        *(float *)(p + 0xA8) *= factor;
        factor = func_801B45C0(*(float *)(p + 0xBC), *(float *)(context + 0x52478));
        context = lbl_803381B0;
        *(float *)(p + 0xAC) *= factor;
        factor = func_801B45C0(*(float *)(p + 0xC0), *(float *)(context + 0x52478));
        context = lbl_803381B0;
        *(float *)(p + 0xB0) *= factor;
        factor = func_801B45C0(*(float *)(p + 0xC4), *(float *)(context + 0x52478));
        *(float *)(p + 0xB4) *= factor;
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
        *(float *)(p + 0x44) = *(float *)(lbl_803381B0 + 0x52424) + lbl_80201230[0];
    }
    status = fn_800C4C4C(effect);
    if (status == 1) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
    if (status == 2) {
        if (*(unsigned int *)(p + 0xD0) & 0x8000) {
            *(unsigned int *)(p + 0xD0) |= 1;
        }
        if (*(float *)(p + 0x254) != 0.0f) {
            *(float *)(p + 0x250) += *(float *)(lbl_803381B0 + 0x52478);
            if (*(float *)(p + 0x250) >= *(float *)(p + 0x254)) {
                *(float *)(p + 0x250) = 0.0f;
                p[0xD7] = p[0x24D];
                *(float *)(p + 0x104) = 0.0f;
            }
        }
    }
}

void fn_800D27F0(void *effect)
{
    extern const float lbl_80201238[], lbl_8020123C[], lbl_80201240[], lbl_80201244[];
    extern const float lbl_80201248[], lbl_8020124C[], lbl_80201250[], lbl_80201254[];
    unsigned char *p = effect;
    unsigned char *state = p + 0x114;

    switch (state[0x14]) {
    case 0:
        break;
    case 1:
        *(float *)(p + 0x98) += lbl_80201238[0];
        if (*(float *)(p + 0x98) > lbl_8020123C[0]) {
            *(float *)(p + 0x98) = lbl_8020123C[0];
        }
        break;
    case 2:
        *(float *)(p + 0xA8) += lbl_80201240[0];
        if (*(float *)(p + 0xA8) > lbl_80201244[0]) {
            *(float *)(p + 0xA8) = lbl_80201244[0];
        }
        *(float *)(p + 0xAC) += lbl_80201240[0];
        if (*(float *)(p + 0xAC) > lbl_80201244[0]) {
            *(float *)(p + 0xAC) = lbl_80201244[0];
        }
        *(float *)(p + 0xB0) += lbl_80201240[0];
        if (*(float *)(p + 0xB0) > lbl_80201244[0]) {
            *(float *)(p + 0xB0) = lbl_80201244[0];
        }
        break;
    case 3:
        *(float *)(p + 0x98) -= lbl_80201238[0];
        if (*(float *)(p + 0x98) < lbl_80201248[0]) {
            *(float *)(p + 0x98) = lbl_80201248[0];
        }
        break;
    case 4:
        *(float *)(p + 0xA8) -= lbl_8020124C[0];
        if (*(float *)(p + 0xA8) < lbl_80201250[0]) {
            *(float *)(p + 0xA8) = lbl_80201250[0];
        }
        *(float *)(p + 0xAC) -= lbl_8020124C[0];
        if (*(float *)(p + 0xAC) < lbl_80201250[0]) {
            *(float *)(p + 0xAC) = lbl_80201250[0];
        }
        *(float *)(p + 0xB0) -= lbl_8020124C[0];
        if (*(float *)(p + 0xB0) < lbl_80201250[0]) {
            *(float *)(p + 0xB0) = lbl_80201250[0];
        }
        break;
    case 5:
        if (++*(signed char *)(state + 0x10) > 9) {
            *(float *)(p + 0x5C) = lbl_80201254[0];
            state[0x14] = 0;
        }
        break;
    case 6:
        *(float *)(p + 0xA8) -= lbl_8020124C[0];
        if (*(float *)(p + 0xA8) < lbl_80201250[0]) {
            *(float *)(p + 0xA8) = lbl_80201250[0];
        }
        *(float *)(p + 0xAC) -= lbl_8020124C[0];
        if (*(float *)(p + 0xAC) < lbl_80201250[0]) {
            *(float *)(p + 0xAC) = lbl_80201250[0];
        }
        *(float *)(p + 0xB0) -= lbl_8020124C[0];
        if (*(float *)(p + 0xB0) < lbl_80201250[0]) {
            *(float *)(p + 0xB0) = lbl_80201250[0];
        }
        if (*(float *)(p + 0xA8) <= lbl_80201250[0] &&
            *(float *)(p + 0xAC) <= lbl_80201250[0] &&
            *(float *)(p + 0xB0) <= lbl_80201250[0]) {
            state[0x14] = 5;
        }
        if (++*(signed char *)(state + 0x10) > 9) {
            *(float *)(p + 0x5C) = lbl_80201254[0];
        }
        break;
    case 7:
        *(float *)(p + 0x98) -= lbl_80201238[0];
        if (*(float *)(p + 0x98) < lbl_80201248[0]) {
            *(float *)(p + 0x98) = lbl_80201248[0];
            state[0x14] = 5;
        }
        if (++*(signed char *)(state + 0x10) > 9) {
            *(float *)(p + 0x5C) = lbl_80201254[0];
        }
        break;
    case 8:
        *(float *)(p + 0xA8) += lbl_80201240[0];
        if (*(float *)(p + 0xA8) > lbl_80201244[0]) {
            *(float *)(p + 0xA8) = lbl_80201244[0];
        }
        *(float *)(p + 0xAC) += lbl_80201240[0];
        if (*(float *)(p + 0xAC) > lbl_80201244[0]) {
            *(float *)(p + 0xAC) = lbl_80201244[0];
        }
        *(float *)(p + 0xB0) += lbl_80201240[0];
        if (*(float *)(p + 0xB0) > lbl_80201244[0]) {
            *(float *)(p + 0xB0) = lbl_80201244[0];
        }
        if (*(float *)(p + 0xA8) >= lbl_80201244[0] &&
            *(float *)(p + 0xAC) >= lbl_80201244[0] &&
            *(float *)(p + 0xB0) >= lbl_80201244[0]) {
            state[0x14] = 5;
        }
        if (++*(signed char *)(state + 0x10) > 9) {
            *(float *)(p + 0x5C) = lbl_80201254[0];
        }
        break;
    case 9:
        *(float *)(p + 0x98) += lbl_80201238[0];
        if (*(float *)(p + 0x98) > lbl_8020123C[0]) {
            *(float *)(p + 0x98) = lbl_8020123C[0];
            state[0x14] = 5;
        }
        if (++*(signed char *)(state + 0x10) > 9) {
            *(float *)(p + 0x5C) = lbl_80201254[0];
        }
        break;
    case 10:
        *(float *)(p + 0x98) += *(float *)(state + 4);
        if (*(float *)(p + 0x98) > *(float *)(state + 8)) {
            *(float *)(p + 0x98) = *(float *)(state + 8);
            state[0x14] = 0;
        }
        break;
    case 11:
        *(float *)(p + 0x98) -= *(float *)(state + 4);
        if (*(float *)(p + 0x98) < *(float *)(state + 8)) {
            *(float *)(p + 0x98) = *(float *)(state + 8);
            state[0x14] = 0;
        }
        break;
    }
}

void fn_800D2B98(void *effect)
{
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    typedef struct { float x, y, z; } Vector;
    Vector displacement;
    float matrix[12];
    Vector angles;
    unsigned char *p = effect;

    angles = *(Vector *)(p + 0x74);
    fn_800F89C4(matrix, &angles);
    fn_801C8A50(matrix, (float *)(p + 0x58), (float *)&displacement);
    fn_801C8C60((float *)(p + 0x40), (float *)&displacement, (float *)(p + 0x40));
    fn_801C8C60((float *)(p + 0x74), (float *)(p + 0x80), (float *)(p + 0x74));
    *(float *)(p + 0x98) += *(float *)(p + 0x9C);
    *(float *)(p + 0xB4) *= *(float *)(p + 0xC4);
    if (*(float *)(p + 0xB4) < 1.0f ||
        (*(float *)(p + 0xA8) < 1.0f &&
         *(float *)(p + 0xAC) < 1.0f &&
         *(float *)(p + 0xB0) < 1.0f)) {
        *(unsigned int *)(p + 0xD0) |= 1;
    }
}

extern void (*lbl_80221220[])(void *effect);

void fn_800D2C80(void *effect)
{
    unsigned char *p = effect;
    int remove = 0;

    if (*(unsigned int *)(p + 0xD0) & 1) {
        fn_8019CAC0(effect);
    } else {
        lbl_80221220[p[0xA4]](effect);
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

void fn_800D2D2C(void *effect)
{
    unsigned char *p = effect;

    fn_800C49D4(effect);
    if (p[0xCA] == 0) {
        *(unsigned int *)(p + 0x10C) = 0x01040100;
        *(float *)(p + 0x98) = 2.0f;
        *(float *)(p + 0x9C) = 0.03f;
    }
    p[0xA4]++;
}

void fn_800D2D94(void *effect)
{
    extern double func_801B45C0(double, double);
    extern int fn_800C4C4C(void *);
    extern int fn_800C4AE4(void *, int, int);
    extern const float lbl_80201268[], lbl_8020126C[], lbl_80201270[];
    unsigned char *p = effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    int state;

    if (p[0xCA] != 4) {
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
            p[0x10B] = 4;
            *(float *)(p + 0x98) += *(float *)(p + 0x9C) * step;
        } else {
            p[0x10B] = 16;
            if (p[0xCA] == 2) {
                p[0x10B] = 3;
            }
            *(float *)(p + 0x98) += *(float *)(p + 0x9C) * step * 2.0f;
        }
    }
    *(float *)(p + 0xB4) *= func_801B45C0(*(float *)(p + 0xC4), *(float *)(lbl_803381B0 + 0x52478));
    state = fn_800C4C4C(effect);
    if (state == 2) {
        int variant = p[0xCA];
        int end = 0x14D;
        if (variant == 0) {
            end = 0x14D;
        }
        if (variant == 1) {
            end = 0x2AA;
        }
        if (variant == 2) {
            end = 0x14D;
        }
        if (*(unsigned short *)(p + 0x222) < end) {
            p[0x24E] = p[0x24D] = 0;
            *(short *)(p + 0xD4) = 0;
            *(unsigned short *)(p + 0x222) += 1;
            *(float *)(p + 0x228) = lbl_80201268[0];
            *(unsigned short *)(p + 0x224) += 1;
            fn_800C4AE4(effect, *(unsigned short *)(p + 0x222), 0);
            p[0xA4] = 1;
        } else if (p[0xA4] == 1) {
            *(unsigned int *)(p + 0xD0) &= ~0x2000;
            *(float *)(p + 0x9C) = lbl_8020126C[0];
            *(short *)(p + 0xD4) = 0;
            p[0xA4] = state;
            if (variant == 0) {
                *(unsigned int *)(p + 0x10C) = 0x01040100;
                *(float *)(p + 0xC4) = lbl_80201270[0];
            } else {
                fn_8019CAC0(effect);
            }
        }
    }
}

extern void fn_800D3120(void *effect);

void fn_800D2F38(void *effect)
{
    unsigned char *p = effect;
    unsigned char *state = p + 0x114;

    if (p[0xA4] == 0) {
        if (*(short *)(state + 0xC) != 0) {
            *(unsigned int *)(p + 0xD0) |= 0x1000;
            --*(short *)(state + 0xC);
            return;
        }
        *(unsigned int *)(p + 0xD0) &= ~0x1000;
        p[0xA5]++;
    }
    if (*(float *)(p + 0x44) <= 0.0f) {
        *(unsigned int *)(p + 0xD0) |= 1;
        fn_800D3120(effect);
    }
    fn_800C5758(effect);
}

void *fn_800D2FE4(int code, int x, int y, int z, float scale, float speed, float angle, int delay)
{
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    typedef struct { float x, y, z; } Vector;
    Vector position;
    Vector rotation;
    unsigned char *effect;

    position.x = x;
    position.y = y;
    position.z = z;
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = angle;
    effect = fn_800C513C(code, 0x34, &position);
    if (effect) {
        *(short *)(effect + 0x120) = delay;
        *(float *)(effect + 0x70) = speed;
        *(unsigned int *)(effect + 0xD0) |= 0x20;
        *(Vector *)(effect + 0x80) = rotation;
        fn_800C52FC(effect, 0, 0xFE, 0x10, 1.0f, 0, scale, 0.0f, 0.0f);
    }
    return effect;
}

extern void *fn_800C513C(int, int, void *);

extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);

void fn_800D3120(void *effect)
{
    unsigned char *p = effect;
    unsigned char *created;

    *(float *)(p + 0x44) += 100.0f;
    created = fn_800C513C(0x128, 0x34, p + 0x40);
    if (created != 0) {
        *(short *)(created + 0x120) = 0;
        *(unsigned int *)(created + 0xD0) |= 0x20;
        fn_800C52FC(created, 0x8000, 0xA0, 0x10, 1.0f, 0, 2.0f, 1.0f, 0.0f);
    }
}
