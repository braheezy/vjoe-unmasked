#include "include_asm.h"

void fn_8009A538(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    extern float fn_8019D6A4(void);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801C8C84(float *, float *, float *);
    extern float func_801B5A0C(float);
    extern int lbl_802C738C[];
    extern unsigned char lbl_8021CB84[];
    extern const float lbl_801FE780[], lbl_801FE784[], lbl_801FE788[], lbl_801FE78C[];
    extern const float lbl_801FE790[], lbl_801FE798[], lbl_801FE79C[];
    extern const float lbl_801FE7A0[], lbl_801FE7A4[];
    extern const float lbl_801FE7B0[], lbl_801FE7B4[];
    unsigned char *p = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float delta[3];
    float scale;

    fn_801A7E7C(actor, 0x10, 0x10, 0, 0x30, 0);
    *(float *)(p + 0x6C) += fn_8019D6A4() + lbl_801FE780[0];
    while (*(float *)(p + 0x6C) >= lbl_801FE784[0])
        *(float *)(p + 0x6C) -= lbl_801FE788[0];
    while (*(float *)(p + 0x6C) <= lbl_801FE78C[0])
        *(float *)(p + 0x6C) += lbl_801FE788[0];
    if (!(*(unsigned int *)(p + 0x7A8) & 0x20)) {
        *(float *)(p + 0x7EC) -= *(float *)(p + 0x9D8) * step;
        if (*(float *)(p + 0x7EC) < lbl_801FE790[0])
            *(float *)(p + 0x7EC) = lbl_801FE790[0];
        *(float *)(p + 0x64) += *(float *)(p + 0x7EC) * step;
        if ((*(unsigned int *)(p + 0x8C) & 0x2000) && *(float *)(p + 0x64) <= *(float *)(p + 0x2D4)) {
            *(float *)(p + 0x260) = *(float *)(p + 0x2D4);
            *(int *)(p + 0x7E8) = 0;
            *(float *)(p + 0x64) = *(float *)(p + 0x2D4);
            p[0x7E7] = 0;
            *(float *)(p + 0x7EC) = 0.0f;
            *(float *)(p + 0x7F0) = 0.0f;
        }
    }
    switch (p[0x92]) {
    case 0:
        *(unsigned int *)(p + 0x8C) |= 0x40000;
        if (p[0x94] == 0x96)
            fn_80129E1C(actor, 2, 0);
        *(float *)(p + 0x9D8) = lbl_801FE798[0] - fn_8019D6A4();
        *(float *)(p + 0x80) = *(float *)(p + 0x7C) = *(float *)(p + 0x78) = lbl_801FE79C[0];
        *(float *)(p + 0xA4) = fn_8019D6A4() * lbl_801FE7A0[0];
        *(float *)(p + 0x7EC) = fn_8019D6A4() * lbl_801FE7A4[0];
        *(unsigned int *)(p + 0x7A8) |= 0x20;
        ++p[0x92];
        /* Fall through to movement. */
    case 1:
        if (*(float *)(p + 0x78) < 1.0f)
            scale = *(float *)(p + 0x78) + step * 0.1f;
        else
            scale = 1.0f;
        *(float *)(p + 0x78) = scale;
        if (*(float *)(p + 0x7C) < 1.0f)
            scale = *(float *)(p + 0x7C) + step * 0.1f;
        else
            scale = 1.0f;
        *(float *)(p + 0x7C) = scale;
        if (*(float *)(p + 0x80) < 1.0f)
            scale = *(float *)(p + 0x80) + step * 0.1f;
        else
            scale = 1.0f;
        *(float *)(p + 0x80) = scale;
        *(float *)(p + 0x68) += (fn_8019D6A4() * lbl_801FE7B0[0] + *(float *)(p + 0x9D4)) * step;
        *(float *)(p + 0x70) = *(float *)(p + 0x2EC);
        p[0x796] = 0;
        if (lbl_802C738C[0] <= 0)
            fn_800DD9A0(actor, lbl_8021CB84);
        *(float *)(p + 0xA4) -= step;
        if (*(float *)(p + 0xA4) < 0.0f)
            *(unsigned int *)(p + 0x7A8) &= ~0x20U;
        if (*(float *)(p + 0x64) >= lbl_801FE7B4[0]) {
            *(unsigned int *)(p + 0x8C) &= ~0x2000U;
            *(unsigned int *)(p + 0x7A8) |= 0x20;
            *(unsigned int *)(p + 0x8C) |= 0x10;
            ++p[0x92];
        }
        break;
    case 2:
        p[0x796] = 0;
        if (p[0x277] <= 15) {
            p[0x277] = 0;
            *(unsigned int *)(p + 0x7A8) |= 0x80000000U;
        } else {
            p[0x277] -= 15;
        }
        break;
    }
    fn_801C8C84((float *)(p + 0x60), (float *)(p + 0x25C), delta);
    if (delta[1] != 0.0f || delta[2] != 0.0f) {
        if (*(float *)(p + 0x70) < 0.0f)
            *(float *)(p + 0x74) = func_801B5A0C(delta[1] / delta[2]);
        else
            *(float *)(p + 0x74) = -func_801B5A0C(delta[1] / delta[2]);
        while (*(float *)(p + 0x74) >= lbl_801FE784[0])
            *(float *)(p + 0x74) -= lbl_801FE788[0];
        while (*(float *)(p + 0x74) <= lbl_801FE78C[0])
            *(float *)(p + 0x74) += lbl_801FE788[0];
    }
    p[0x830] = 0;
}

void fn_8009A99C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80129E1C(void *, int, int);
    extern float fn_8019D6A4(void);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_8009AE8C(void *);
    extern unsigned char lbl_8021CAA4[], lbl_8021CA6C[];
    extern const float lbl_801FE7B8[], lbl_801FE7BC[], lbl_801FE7C0[], lbl_801FE7C4[];
    extern const float lbl_801FE7C8[], lbl_801FE7CC[], lbl_801FE7D0[], lbl_801FE7D4[];
    extern const float lbl_801FE7D8[], lbl_801FE7DC[], lbl_801FE7E0[], lbl_801FE7E4[];
    extern const float lbl_801FE7E8[], lbl_801FE7EC[], lbl_801FE7F0[], lbl_801FE7F4[];
    extern const float lbl_801FE7F8[], lbl_801FE7FC[], lbl_801FE800[];
    unsigned char *p = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(p + 0x60) = lbl_801FE7B8[0];
    if (!(*(unsigned int *)(p + 0x7A8) & 0x20)) {
        *(float *)(p + 0x7EC) -= step * lbl_801FE7BC[0];
        if (*(float *)(p + 0x7EC) < lbl_801FE7C0[0])
            *(float *)(p + 0x7EC) = lbl_801FE7C0[0];
        *(float *)(p + 0x64) += *(float *)(p + 0x7EC) * step;
        if ((*(unsigned int *)(p + 0x8C) & 0x2000) &&
            *(float *)(p + 0x64) <= *(float *)(p + 0x2D4) + lbl_801FE7C4[0]) {
            *(float *)(p + 0x64) = *(float *)(p + 0x260) = *(float *)(p + 0x2D4) + lbl_801FE7C4[0];
            *(int *)(p + 0x7E8) = 0;
            *(float *)(p + 0x7F0) = *(float *)(p + 0x7EC) = lbl_801FE7B8[0];
            *(short *)(p + 0x9B6) &= ~1;
            p[0x7E7] = 0;
        }
    }
    *(float *)(p + 0xA4) += step;
    switch (p[0x92]) {
    case 0: {
        unsigned char *context = lbl_803381B0;
        *(float *)(context + 0x1BC8) = lbl_801FE7C8[0];
        *(unsigned int *)(context + 0xA78) |= 0x800000;
        if (p[0x94] == 0x96)
            fn_80129E1C(actor, 2, 0);
        *(short *)(p + 0x9B6) |= 1;
        *(unsigned int *)(p + 0x8C) |= 0x50000;
        *(unsigned int *)(p + 0x7A8) |= 0x10;
        *(float *)(p + 0x80) = *(float *)(p + 0x7C) = *(float *)(p + 0x78) = lbl_801FE7CC[0];
        *(float *)(p + 0xA4) = lbl_801FE7B8[0];
        *(float *)(p + 0xA8) = fn_8019D6A4() * lbl_801FE7D0[0] + lbl_801FE7D4[0];
        *(float *)(p + 0x7EC) = lbl_801FE7D8[0];
        ++p[0x92];
        }
        /* Fall through to the timed movement setup. */
    case 1:
        if (*(float *)(p + 0xA4) > lbl_801FE7DC[0]) {
            *(unsigned int *)(p + 0x7A8) &= ~0x10U;
            ++p[0x92];
        }
        /* Fall through to movement. */
    case 2:
        p[0x796] = 0;
        fn_800DD9A0(actor, lbl_8021CAA4);
        fn_800FE808(actor, step * lbl_801FE7D0[0], *(float *)(p + 0x70));
        if (!(*(short *)(p + 0x9B6) & 1)) {
            if (*(float *)(p + 0x64) < lbl_801FE7E0[0]) {
                *(unsigned int *)(p + 0x7A8) |= 0x80000000U;
                fn_8009AE8C(actor);
            } else {
                *(int *)(p + 0x7E8) = 0x80000000U;
                *(float *)(p + 0x7EC) = lbl_801FE7E4[0];
                *(float *)(p + 0x7F0) = lbl_801FE7B8[0];
                p[0x7E7] = 1;
            }
            fn_800DD9A0(actor, lbl_8021CA6C);
            *(float *)(p + 0xA4) = lbl_801FE7B8[0];
            ++p[0x92];
        }
        break;
    case 3:
        if (*(float *)(p + 0xA8) > lbl_801FE7E4[0])
            *(float *)(p + 0xA8) -= step;
        else {
            *(float *)(p + 0xA8) = lbl_801FE7B8[0];
            ++p[0x92];
        }
        if (*(float *)(p + 0x64) < lbl_801FE7E0[0]) {
            *(unsigned int *)(p + 0x7A8) |= 0x80000000U;
            fn_8009AE8C(actor);
        }
        break;
    case 4:
        if (*(float *)(p + 0xA4) > lbl_801FE7E8[0]) {
            *(unsigned short *)(p + 0x9C) = 0;
            *(float *)(p + 0xA4) = lbl_801FE7B8[0];
            ++p[0x92];
        }
        if (*(float *)(p + 0x64) < lbl_801FE7E0[0]) {
            *(unsigned int *)(p + 0x7A8) |= 0x80000000U;
            fn_8009AE8C(actor);
        }
        break;
    case 5:
        if (*(float *)(p + 0xA4) > lbl_801FE7EC[0]) {
            *(unsigned int *)(p + 0x7A8) |= 0x10;
            *(unsigned int *)(p + 0x8C) &= 0xFFFF6FFB;
            *(unsigned int *)(p + 0x7A8) |= 0x80000000U;
            fn_8009AE8C(actor);
        } else {
            *(unsigned int *)(p + 0x8C) |= 0x10;
            ++*(unsigned short *)(p + 0x9C);
            if (*(unsigned short *)(p + 0x9C) & 4)
                p[0x275] = p[0x276] = 20;
            else
                p[0x275] = p[0x276] = 255;
        }
        break;
    }
    *(float *)(p + 0x70) += *(float *)(p + 0xA8) * lbl_801FE7F0[0];
    while (*(float *)(p + 0x70) >= lbl_801FE7F4[0])
        *(float *)(p + 0x70) -= lbl_801FE7F8[0];
    while (*(float *)(p + 0x70) <= lbl_801FE7FC[0])
        *(float *)(p + 0x70) += lbl_801FE7F8[0];
    *(float *)(p + 0x6C) += (*(float *)(p + 0xA8) * lbl_801FE800[0]) * lbl_801FE7F0[0];
    while (*(float *)(p + 0x6C) >= lbl_801FE7F4[0])
        *(float *)(p + 0x6C) -= lbl_801FE7F8[0];
    while (*(float *)(p + 0x6C) <= lbl_801FE7FC[0])
        *(float *)(p + 0x6C) += lbl_801FE7F8[0];
}

void fn_8009AE8C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern float fn_8019D6A4(void);
    extern void *fn_8019D610(void *, int);
    extern void *fn_800C513C(int, int, float *);
    extern void *fn_800A1FE0(void *, void *);
    extern void *fn_800A2080(void *, float *);
    extern int fn_80129E1C(void *, int, int);
    unsigned char *p = actor;
    unsigned char *effect;
    float offset[3];
    int i;
    for (i = 0; i < 5; i++) {
        offset[0] = 0.0f;
        effect = 0;
        switch (i) {
        case 0:
            fn_8019D630();
            offset[1] = 10.0f;
            offset[2] = fn_8019D704() * 10.0f;
            effect = fn_800C513C(0x822F, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(p + 0x84), 0) + 0xA0));
            if (effect) {
                *(float *)(effect + 0x98) = 2.0f;
            }
            break;
        case 1:
            offset[1] = (float)(fn_8019D630() & 3) + 17.0f;
            offset[2] = fn_8019D704() * 7.0f;
            effect = fn_800C513C(0x8230, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(p + 0x84), 0) + 0xA0));
            if (effect) {
                *(float *)(effect + 0x98) = 2.0f;
                *(float *)(effect + 0x44) -= 20.0f;
                *(float *)(effect + 0x48) -= 40.0f;
            }
            break;
        case 2:
            offset[1] = (float)((fn_8019D630() & 7) * 2) + 8.0f;
            offset[2] = -4.0f - (float)((fn_8019D630() & 3) * 2);
            effect = fn_800C513C(0x8231, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(p + 0x84), 0) + 0xA0));
            if (effect) {
                *(float *)(effect + 0x98) = 2.0f;
                *(float *)(effect + 0x44) -= 40.0f;
                *(float *)(effect + 0x48) += 40.0f;
            }
            break;
        case 3:
            offset[1] = (float)((fn_8019D630() & 7) * i) + -8.0f;
            offset[2] = (float)((fn_8019D630() & 3) * i) + 4.0f;
            effect = fn_800C513C(0x8232, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(p + 0x84), 0) + 0xA0));
            if (effect) {
                *(float *)(effect + 0x98) = 2.0f;
                *(float *)(effect + 0x44) -= 40.0f;
                *(float *)(effect + 0x48) -= 40.0f;
            }
            break;
        case 4:
            offset[1] = (float)((fn_8019D630() & 3) * 4) + 15.0f;
            offset[2] = fn_8019D704() * (float)i;
            effect = fn_800C513C(0x8233, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(p + 0x84), 0) + 0xA0));
            if (effect) {
                *(float *)(effect + 0x98) = 2.0f;
                *(float *)(effect + 0x44) -= 60.0f;
                *(float *)(effect + 0x48) += 40.0f;
            }
            break;
        }
        if (effect) {
            *(float *)(effect + 0xC4) = 0.97f;
            *(float *)(effect + 0x70) = -1.3f;
            *(float *)(effect + 0x98) = 0.7f;
            *(float *)(effect + 0x5C) = fn_8019D6A4() * 2.0f;
            *(float *)(effect + 0x5C) = offset[1];
            *(float *)(effect + 0x60) = offset[2] * 1.2f;
            *(float *)(effect + 0x88) = (float)(i + 2) * 360.0f * 0.000244140625f;
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U) {
            *(void **)(p + 0xFE0) = fn_800A1FE0(actor, 0);
            if (p[0x94] == 0x96)
                fn_80129E1C(actor, 1, 0);
        } else {
            *(void **)(p + 0xFE0) = fn_800A2080(actor, 0);
            if (p[0x94] == 0x96)
                fn_80129E1C(actor, 0, 0);
        }
    }
}

void fn_8009B300(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    extern float fn_8019D6A4(void);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern float fn_801C8D08(float *);
    extern void *fn_800DD9A0(void *, void *);
    extern int lbl_802C738C[];
    extern unsigned char lbl_8021CB84[], lbl_8021CAA4[];
    extern const float lbl_801FE860[], lbl_801FE864[], lbl_801FE868[], lbl_801FE86C[];
    extern const float lbl_801FE870[], lbl_801FE874[];
    extern const float lbl_801FE880[], lbl_801FE884[], lbl_801FE888[], lbl_801FE88C[];
    extern const float lbl_801FE890[], lbl_801FE8A0[];
    unsigned char *p = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float scale;
    float scale_z;

    fn_801A7E7C(actor, 0x10, 0x10, 0, 0x30, 0);
    *(float *)(p + 0x6C) += fn_8019D6A4() + lbl_801FE860[0];
    while (*(float *)(p + 0x6C) >= lbl_801FE864[0])
        *(float *)(p + 0x6C) -= lbl_801FE868[0];
    while (*(float *)(p + 0x6C) <= lbl_801FE86C[0])
        *(float *)(p + 0x6C) += lbl_801FE868[0];
    switch (p[0x92]) {
    case 0:
        *(unsigned int *)(p + 0x8C) &= ~0x40000U;
        *(unsigned int *)(p + 0x7A8) |= 0x10;
        fn_800067D0(*(signed char *)(p + 0x794), 0x80000, p + 0x60, 0, 0, p + 0x60, 0, 0);
        *(float *)(p + 0x80) = *(float *)(p + 0x7C) = *(float *)(p + 0x78) = lbl_801FE870[0];
        *(float *)(p + 0x9D8) = *(float *)(p + 0x9D4) = lbl_801FE874[0];
        *(float *)(p + 0x7B8) = *(float *)(p + 0x60);
        *(float *)(p + 0x7BC) = *(float *)(p + 0x64);
        *(float *)(p + 0x7C0) = *(float *)(p + 0x68);
        ++p[0x92];
        /* Fall through. */
    case 1: {
        float delta[3], drift[3], matrix[12];
        if (*(float *)(p + 0x78) < 1.0f)
            scale = *(float *)(p + 0x78) + step * 0.02f;
        else
            scale = 1.0f;
        *(float *)(p + 0x78) = scale;
        if (*(float *)(p + 0x7C) < 1.0f)
            scale = *(float *)(p + 0x7C) + step * 0.02f;
        else
            scale = 1.0f;
        *(float *)(p + 0x7C) = scale;
        if (*(float *)(p + 0x80) < 1.0f)
            scale_z = *(float *)(p + 0x80) + step * 0.02f;
        else
            scale_z = 1.0f;
        *(float *)(p + 0x80) = scale_z;
        *(float *)(p + 0x70) = *(float *)(p + 0x2EC);
        while (*(float *)(p + 0x70) >= lbl_801FE864[0])
            *(float *)(p + 0x70) -= lbl_801FE868[0];
        while (*(float *)(p + 0x70) <= lbl_801FE86C[0])
            *(float *)(p + 0x70) += lbl_801FE868[0];
        *(float *)(p + 0x9D4) -= step * lbl_801FE880[0];
        *(float *)(p + 0x9D8) += step * lbl_801FE884[0];
        while (*(float *)(p + 0x9D4) >= lbl_801FE868[0])
            *(float *)(p + 0x9D4) -= lbl_801FE868[0];
        while (*(float *)(p + 0x9D4) <= lbl_801FE888[0])
            *(float *)(p + 0x9D4) += lbl_801FE868[0];
        fn_801C85D8(matrix, 'x', *(float *)(p + 0x9D4));
        fn_801C8A50(matrix, (float *)(p + 0x7C4), delta);
        fn_801C8CA8(delta, delta, *(float *)(p + 0x9D8));
        fn_801C8CA8((float *)(p + 0x7AC), drift, *(float *)(p + 0x9D8));
        fn_801C8C60(drift, delta, delta);
        fn_801C85D8(matrix, 'y', *(float *)(p + 0x2EC));
        fn_801C8A50(matrix, delta, delta);
        fn_801C8C60((float *)(p + 0x7B8), delta, (float *)(p + 0x60));
        p[0x796] = 0;
        if (lbl_802C738C[0] <= 0)
            fn_800DD9A0(actor, lbl_8021CB84);
        *(float *)(p + 0xA4) += step;
        if (fn_801C8D08((float *)(p + 0x60)) > lbl_801FE88C[0])
            ++p[0x92];
        break;
    }
    case 2: {
        float delta[3], drift[3], matrix[12];
        float fade;
        *(float *)(p + 0x70) = *(float *)(p + 0x2EC);
        while (*(float *)(p + 0x70) >= lbl_801FE864[0])
            *(float *)(p + 0x70) -= lbl_801FE868[0];
        while (*(float *)(p + 0x70) <= lbl_801FE86C[0])
            *(float *)(p + 0x70) += lbl_801FE868[0];
        *(float *)(p + 0x9D4) -= step * lbl_801FE890[0];
        *(float *)(p + 0x9D8) += step * lbl_801FE884[0];
        while (*(float *)(p + 0x9D4) >= lbl_801FE868[0])
            *(float *)(p + 0x9D4) -= lbl_801FE868[0];
        while (*(float *)(p + 0x9D4) <= lbl_801FE888[0])
            *(float *)(p + 0x9D4) += lbl_801FE868[0];
        fn_801C85D8(matrix, 'x', *(float *)(p + 0x9D4));
        fn_801C8A50(matrix, (float *)(p + 0x7C4), delta);
        fn_801C8CA8(delta, delta, *(float *)(p + 0x9D8));
        fn_801C8CA8((float *)(p + 0x7AC), drift, *(float *)(p + 0x9D8));
        fn_801C8C60(drift, delta, delta);
        fn_801C85D8(matrix, 'y', *(float *)(p + 0x2EC));
        fn_801C8A50(matrix, delta, delta);
        fn_801C8C60((float *)(p + 0x7B8), delta, (float *)(p + 0x60));
        p[0x796] = 0;
        fn_800DD9A0(actor, lbl_8021CAA4);
        fade = (float)p[0x277] - step * lbl_801FE8A0[0];
        if (fade <= lbl_801FE874[0]) {
            p[0x277] = 0;
            *(unsigned int *)(p + 0x7A8) |= 0x80000000U;
        } else {
            p[0x277] = (int)fade;
        }
        break;
    }
    }
    p[0x830] = 0;
}

void fn_8009B938(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    extern float fn_8019D6A4(void);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801C8C84(float *, float *, float *);
    extern float func_801B5A0C(float);
    extern int lbl_802C738C[];
    extern unsigned char lbl_8021CB84[];
    extern const float lbl_801FE8A4[], lbl_801FE8A8[], lbl_801FE8AC[], lbl_801FE8B0[];
    extern const float lbl_801FE8B4[], lbl_801FE8B8[], lbl_801FE8BC[], lbl_801FE8C0[];
    extern const float lbl_801FE8C4[], lbl_801FE8CC[], lbl_801FE8D0[];
    unsigned char *p = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float delta[3];
    float scale;

    fn_801A7E7C(actor, 0x10, 0x10, 0, 0x30, 0);
    *(float *)(p + 0x6C) += fn_8019D6A4() + lbl_801FE8A4[0];
    while (*(float *)(p + 0x6C) >= lbl_801FE8A8[0])
        *(float *)(p + 0x6C) -= lbl_801FE8AC[0];
    while (*(float *)(p + 0x6C) <= lbl_801FE8B0[0])
        *(float *)(p + 0x6C) += lbl_801FE8AC[0];
    switch (p[0x92]) {
    case 0: {
        unsigned char *context = lbl_803381B0;
        *(unsigned int *)(p + 0x8C) |= 0x40000;
        *(unsigned int *)(p + 0x7A8) |= 0x10;
        *(float *)(context + 0x1BC8) = lbl_801FE8B4[0];
        *(unsigned int *)(context + 0xA78) |= 0x800000;
        *(float *)(p + 0x9D8) = lbl_801FE8B8[0];
        *(float *)(p + 0x80) = *(float *)(p + 0x7C) = *(float *)(p + 0x78) = lbl_801FE8BC[0];
        *(float *)(p + 0xA4) = lbl_801FE8C0[0];
        ++p[0x92];
        }
        /* Fall through to the movement update. */
    case 1:
        if (*(float *)(p + 0x64) < *(float *)(p + 0x7B0))
            scale = *(float *)(p + 0x64) + step * lbl_801FE8C4[0];
        else
            scale = *(float *)(p + 0x7B0);
        *(float *)(p + 0x64) = scale;
        if (*(float *)(p + 0x78) < 1.0f)
            scale = *(float *)(p + 0x78) + step * lbl_801FE8CC[0];
        else
            scale = 1.0f;
        *(float *)(p + 0x78) = scale;
        if (*(float *)(p + 0x7C) < 1.0f)
            scale = *(float *)(p + 0x7C) + step * lbl_801FE8CC[0];
        else
            scale = 1.0f;
        *(float *)(p + 0x7C) = scale;
        if (*(float *)(p + 0x80) < 1.0f)
            scale = *(float *)(p + 0x80) + step * lbl_801FE8CC[0];
        else
            scale = 1.0f;
        *(float *)(p + 0x80) = scale;
        *(float *)(p + 0x68) += (fn_8019D6A4() * lbl_801FE8D0[0] + *(float *)(p + 0x9D4)) * step;
        *(float *)(p + 0x70) = *(float *)(p + 0x2EC);
        while (*(float *)(p + 0x70) >= lbl_801FE8A8[0])
            *(float *)(p + 0x70) -= lbl_801FE8AC[0];
        while (*(float *)(p + 0x70) <= lbl_801FE8B0[0])
            *(float *)(p + 0x70) += lbl_801FE8AC[0];
        p[0x796] = 0;
        if (lbl_802C738C[0] <= 0)
            fn_800DD9A0(actor, lbl_8021CB84);
        *(float *)(p + 0xA4) -= step;
        if (*(float *)(p + 0xA4) <= 0.0f) {
            *(unsigned int *)(p + 0x8C) |= 0x10;
            ++p[0x92];
        }
        break;
    case 2:
        p[0x796] = 0;
        if (p[0x277] <= 15) {
            p[0x277] = 0;
            *(unsigned int *)(p + 0x7A8) |= 0x80000000U;
        } else {
            p[0x277] -= 15;
        }
        break;
    }
    fn_801C8C84((float *)(p + 0x60), (float *)(p + 0x25C), delta);
    if (delta[1] != 0.0f || delta[2] != 0.0f) {
        if (*(float *)(p + 0x70) < 0.0f)
            *(float *)(p + 0x74) = func_801B5A0C(delta[1] / delta[2]);
        else
            *(float *)(p + 0x74) = -func_801B5A0C(delta[1] / delta[2]);
        while (*(float *)(p + 0x74) >= lbl_801FE8A8[0])
            *(float *)(p + 0x74) -= lbl_801FE8AC[0];
        while (*(float *)(p + 0x74) <= lbl_801FE8B0[0])
            *(float *)(p + 0x74) += lbl_801FE8AC[0];
    }
    p[0x830] = 0;
}

void fn_8009BD64(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    extern float fn_8019D6A4(void);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801C8C84(float *, float *, float *);
    extern float func_801B5A0C(float);
    extern float func_801B5D1C(float);
    extern int lbl_802C738C[];
    extern unsigned char lbl_8021CB84[];
    extern const float lbl_801FE8D8[], lbl_801FE8DC[], lbl_801FE8E0[], lbl_801FE8E4[];
    extern const float lbl_801FE8E8[], lbl_801FE8EC[], lbl_801FE8F0[], lbl_801FE8F4[];
    extern const float lbl_801FE8F8[], lbl_801FE900[], lbl_801FE904[];
    extern const float lbl_801FE908[], lbl_801FE90C[], lbl_801FE910[];
    unsigned char *p = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float delta[3];
    float initial_scale;
    float motion_scale;
    float depth_scale;

    fn_801A7E7C(actor, 0x10, 0x10, 0, 0x30, 0);
    *(float *)(p + 0x6C) += fn_8019D6A4() + lbl_801FE8D8[0];
    while (*(float *)(p + 0x6C) >= lbl_801FE8DC[0])
        *(float *)(p + 0x6C) -= lbl_801FE8E0[0];
    while (*(float *)(p + 0x6C) <= lbl_801FE8E4[0])
        *(float *)(p + 0x6C) += lbl_801FE8E0[0];
    *(float *)(p + 0xA4) += step;
    *(float *)(p + 0xA8) += step;
    switch (p[0x92]) {
    case 0: {
        unsigned char *context = lbl_803381B0;
        *(unsigned int *)(p + 0x8C) |= 0x40000;
        *(unsigned int *)(p + 0x7A8) |= 0x10;
        *(float *)(context + 0x1BC8) = lbl_801FE8E8[0];
        *(unsigned int *)(context + 0xA78) |= 0x800000;
        *(float *)(p + 0x9D8) = lbl_801FE8EC[0];
        *(float *)(p + 0x80) = *(float *)(p + 0x7C) = *(float *)(p + 0x78) = lbl_801FE8F0[0];
        *(float *)(p + 0xA8) = *(float *)(p + 0xA4) = lbl_801FE8F4[0];
        ++p[0x92];
        }
        /* Fall through to the movement update. */
    case 1:
        if (*(float *)(p + 0x64) < *(float *)(p + 0x7B0))
            *(float *)(p + 0x64) += step * lbl_801FE8F8[0];
        else {
            *(float *)(p + 0x64) = *(float *)(p + 0x7B0);
            ++p[0x92];
        }
        if (*(float *)(p + 0x78) < 1.0f)
            initial_scale = *(float *)(p + 0x78) + step * lbl_801FE900[0];
        else
            initial_scale = 1.0f;
        *(float *)(p + 0x78) = initial_scale;
        if (*(float *)(p + 0x7C) < 1.0f)
            initial_scale = *(float *)(p + 0x7C) + step * lbl_801FE900[0];
        else
            initial_scale = 1.0f;
        *(float *)(p + 0x7C) = initial_scale;
        if (*(float *)(p + 0x80) < 1.0f)
            initial_scale = *(float *)(p + 0x80) + step * lbl_801FE900[0];
        else
            initial_scale = 1.0f;
        *(float *)(p + 0x80) = initial_scale;
        *(float *)(p + 0x68) += (fn_8019D6A4() * lbl_801FE904[0] + *(float *)(p + 0x9D4)) * step;
        *(float *)(p + 0x70) = *(float *)(p + 0x2EC);
        while (*(float *)(p + 0x70) >= lbl_801FE8DC[0])
            *(float *)(p + 0x70) -= lbl_801FE8E0[0];
        while (*(float *)(p + 0x70) <= lbl_801FE8E4[0])
            *(float *)(p + 0x70) += lbl_801FE8E0[0];
        p[0x796] = 0;
        if (lbl_802C738C[0] <= 0)
            fn_800DD9A0(actor, lbl_8021CB84);
        /* Fall through to the oscillating movement update. */
    case 2:
        if (*(float *)(p + 0x78) < 1.0f)
            motion_scale = *(float *)(p + 0x78) + step * lbl_801FE900[0];
        else
            motion_scale = 1.0f;
        *(float *)(p + 0x78) = motion_scale;
        if (*(float *)(p + 0x7C) < 1.0f)
            motion_scale = *(float *)(p + 0x7C) + step * lbl_801FE900[0];
        else
            motion_scale = 1.0f;
        *(float *)(p + 0x7C) = motion_scale;
        if (*(float *)(p + 0x80) < 1.0f)
            depth_scale = *(float *)(p + 0x80) + step * lbl_801FE900[0];
        else
            depth_scale = 1.0f;
        *(float *)(p + 0x80) = depth_scale;
        *(float *)(p + 0x68) += *(float *)(p + 0x9D4) * step;
        *(float *)(p + 0x64) = func_801B5D1C(*(float *)(p + 0xA4) * lbl_801FE908[0]) * lbl_801FE90C[0] + *(float *)(p + 0x7B0);
        *(float *)(p + 0x70) = *(float *)(p + 0x2EC);
        while (*(float *)(p + 0x70) >= lbl_801FE8DC[0])
            *(float *)(p + 0x70) -= lbl_801FE8E0[0];
        while (*(float *)(p + 0x70) <= lbl_801FE8E4[0])
            *(float *)(p + 0x70) += lbl_801FE8E0[0];
        p[0x796] = 0;
        if (lbl_802C738C[0] <= 0)
            fn_800DD9A0(actor, lbl_8021CB84);
        if (*(float *)(p + 0xA8) >= lbl_801FE910[0]) {
            *(unsigned int *)(p + 0x8C) |= 0x10;
            ++p[0x92];
        }
        break;
    case 3:
        p[0x796] = 0;
        if (p[0x277] <= 15) {
            p[0x277] = 0;
            *(unsigned int *)(p + 0x7A8) |= 0x80000000U;
        } else {
            p[0x277] -= 15;
        }
        break;
    }
    fn_801C8C84((float *)(p + 0x60), (float *)(p + 0x25C), delta);
    if (delta[1] != 0.0f || delta[2] != 0.0f) {
        if (*(float *)(p + 0x70) < 0.0f)
            *(float *)(p + 0x74) = func_801B5A0C(delta[1] / delta[2]);
        else
            *(float *)(p + 0x74) = -func_801B5A0C(delta[1] / delta[2]);
        while (*(float *)(p + 0x74) >= lbl_801FE8DC[0])
            *(float *)(p + 0x74) -= lbl_801FE8E0[0];
        while (*(float *)(p + 0x74) <= lbl_801FE8E4[0])
            *(float *)(p + 0x74) += lbl_801FE8E0[0];
    }
    p[0x830] = 0;
}

void fn_8009C30C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    extern float fn_8019D6A4(void);
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned int lbl_802C6310[];
    extern unsigned char lbl_8021CBBC[], lbl_8021CB14[];
    extern const float lbl_801FE914[], lbl_801FE918[], lbl_801FE91C[], lbl_801FE920[];
    extern const float lbl_801FE924[], lbl_801FE928[], lbl_801FE92C[];
    extern const float lbl_801FE938[], lbl_801FE93C[], lbl_801FE948[];
    unsigned char *p = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float alpha;
    float scale;

    fn_801A7E7C(actor, 0x10, 0x10, 0, 0x30, 0);
    *(float *)(p + 0x6C) += fn_8019D6A4() + lbl_801FE914[0];
    while (*(float *)(p + 0x6C) >= lbl_801FE918[0])
        *(float *)(p + 0x6C) -= lbl_801FE91C[0];
    while (*(float *)(p + 0x6C) <= lbl_801FE920[0])
        *(float *)(p + 0x6C) += lbl_801FE91C[0];
    *(float *)(p + 0xA4) += step;
    switch (p[0x92]) {
    case 0:
        *(unsigned int *)(p + 0x8C) |= 0x40000;
        *(unsigned int *)(p + 0x7A8) |= 0x10;
        *(float *)(p + 0x9D8) = lbl_801FE924[0] - fn_8019D6A4();
        *(float *)(p + 0x80) = *(float *)(p + 0x7C) = *(float *)(p + 0x78) = lbl_801FE928[0];
        *(float *)(p + 0xA4) = lbl_801FE92C[0];
        ++p[0x92];
        /* Fall through to the movement update. */
    case 1:
        if (*(float *)(p + 0x78) < 1.0f)
            scale = *(float *)(p + 0x78) + step * 0.1f;
        else
            scale = 1.0f;
        *(float *)(p + 0x78) = scale;
        if (*(float *)(p + 0x7C) < 1.0f)
            scale = *(float *)(p + 0x7C) + step * 0.1f;
        else
            scale = 1.0f;
        *(float *)(p + 0x7C) = scale;
        if (*(float *)(p + 0x80) < 1.0f)
            scale = *(float *)(p + 0x80) + step * 0.1f;
        else
            scale = 1.0f;
        *(float *)(p + 0x80) = scale;
        *(float *)(p + 0x68) += (fn_8019D6A4() * lbl_801FE938[0] + *(float *)(p + 0x9D4)) * step;
        *(float *)(p + 0x70) = *(float *)(p + 0x2EC);
        p[0x796] = 0;
        if ((lbl_802C6310[0] & 0xFFFF0000) == 0x010A0000)
            fn_800DD9A0(actor, lbl_8021CBBC);
        else
            fn_800DD9A0(actor, lbl_8021CB14);
        if ((*(unsigned int *)(p + 0x174) & 0x20) || *(float *)(p + 0xA4) > lbl_801FE93C[0]) {
            *(unsigned int *)(p + 0x8C) |= 0x10;
            ++p[0x92];
            *(unsigned int *)(p + 0x7A8) |= 0x80000000U;
        }
        break;
    case 2:
        alpha = (float)p[0x277] - step * lbl_801FE948[0];
        if (alpha <= lbl_801FE92C[0]) {
            p[0x277] = 0;
            *(unsigned int *)(p + 0x7A8) |= 0x80000000U;
        } else {
            p[0x277] = (int)alpha;
        }
        break;
    }
    p[0x830] = 0;
}

void fn_8009C61C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    extern float fn_8019D6A4(void);
    extern float fn_800E9124(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_800DD9A0(void *, void *);
    extern float lbl_8021C988[], lbl_8021C9A8[];
    extern unsigned char lbl_8021CB4C[];
    extern const float lbl_801FE94C[], lbl_801FE950[], lbl_801FE954[], lbl_801FE958[];
    extern const float lbl_801FE95C[], lbl_801FE960[], lbl_801FE964[], lbl_801FE968[];
    extern const float lbl_801FE96C[], lbl_801FE970[], lbl_801FE974[], lbl_801FE978[];
    extern const float lbl_801FE97C[], lbl_801FE980[], lbl_801FE990[];
    struct Controller {
        unsigned char pad_0[0x60];
        float position[3];
        float rotation[3];
        float scale[3];
        unsigned char pad_84[0x8];
        unsigned int flags;
        unsigned char pad_90[0x2];
        unsigned char state;
        unsigned char pad_93[0x9];
        unsigned short direction_flags;
        unsigned char pad_9E[0x6];
        float timer;
        float delay;
        unsigned char pad_AC[0x1BC];
        float velocity[3];
        unsigned char pad_274[0x3];
        unsigned char alpha;
        unsigned char pad_278[0x5C];
        float floor_height;
        unsigned char pad_2D8[0x4D0];
        unsigned int actor_flags;
        float acceleration[3];
        unsigned char pad_7B8[0x78];
        unsigned char update_marker;
    } *p = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float delta[3];
    float alpha;
    float speed;

    fn_801A7E7C(actor, 0x10, 0x10, 0, 0x30, 0);
    p->rotation[0] += fn_8019D6A4() + lbl_801FE94C[0];
    while (p->rotation[0] >= lbl_801FE950[0])
        p->rotation[0] -= lbl_801FE954[0];
    while (p->rotation[0] <= lbl_801FE958[0])
        p->rotation[0] += lbl_801FE954[0];
    p->timer += step;
    switch (p->state) {
    case 0:
        p->actor_flags |= 0x10;
        p->delay -= step;
        if (p->delay < lbl_801FE95C[0])
            ++p->state;
        break;
    case 1: {
        unsigned char *context;
        p->flags |= 0x40000;
        p->flags |= 0x2000;
        p->flags &= ~0x5000U;
        p->rotation[1] = lbl_801FE95C[0];
        p->rotation[2] = lbl_801FE960[0];
        p->scale[2] = p->scale[1] = p->scale[0] = lbl_801FE964[0];
        p->velocity[0] = lbl_801FE95C[0];
        context = lbl_803381B0;
        p->velocity[1] = lbl_8021C988[*(unsigned int *)(context + 0xB4) & 8] * lbl_801FE968[0] + lbl_801FE96C[0];
        speed = lbl_8021C9A8[*(unsigned int *)(context + 0xB4) % 14];
        if (p->direction_flags & 1)
            speed = -speed;
        p->velocity[2] = speed;
        p->acceleration[1] = lbl_801FE970[0];
        p->acceleration[0] = lbl_801FE95C[0];
        if (p->velocity[2] > lbl_801FE95C[0])
            p->acceleration[2] = lbl_801FE974[0];
        else
            p->acceleration[2] = lbl_801FE978[0];
        p->timer = lbl_801FE95C[0];
        ++p->state;
    }
        /* Fall through to movement. */
    case 2:
        delta[0] = delta[1] = delta[2] = lbl_801FE95C[0];
        p->rotation[1] = fn_800E9124(delta, &p->velocity[0]) - lbl_801FE960[0];
        while (p->rotation[1] >= lbl_801FE950[0])
            p->rotation[1] -= lbl_801FE954[0];
        while (p->rotation[1] <= lbl_801FE958[0])
            p->rotation[1] += lbl_801FE954[0];
        fn_801C8CA8(&p->velocity[0], delta, step);
        fn_801C8C60(&p->position[0], delta, &p->position[0]);
        fn_801C8CA8(&p->acceleration[0], delta, step);
        fn_801C8C60(&p->velocity[0], delta, &p->velocity[0]);
        if (p->velocity[1] < lbl_801FE97C[0])
            p->velocity[1] = lbl_801FE97C[0];
        if ((p->velocity[2] < lbl_801FE95C[0] ? -p->velocity[2] : p->velocity[2]) < lbl_801FE978[0]) {
            p->velocity[2] = lbl_801FE95C[0];
            p->acceleration[2] = lbl_801FE95C[0];
        }
        fn_800DD9A0(actor, lbl_8021CB4C);
        if (p->timer > lbl_801FE980[0] || p->position[1] <= p->floor_height) {
            p->flags |= 0x10;
            ++p->state;
        }
        break;
    case 3:
        alpha = (float)p->alpha - step * lbl_801FE990[0];
        if (alpha <= lbl_801FE95C[0]) {
            p->alpha = 0;
            p->actor_flags |= 0x80000000U;
        } else {
            p->alpha = (int)alpha;
        }
        break;
    }
    p->update_marker = 0;
}

void fn_8009CA88(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float fn_8019D6A4(void);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_8009AE8C(void *);
    extern unsigned char lbl_8021CAA4[], lbl_8021CADC[];
    extern const float lbl_801FE994[], lbl_801FE998[], lbl_801FE99C[], lbl_801FE9A0[];
    extern const float lbl_801FE9A4[], lbl_801FE9A8[], lbl_801FE9AC[], lbl_801FE9B0[];
    extern const float lbl_801FE9B4[], lbl_801FE9B8[], lbl_801FE9BC[];
    unsigned char *p = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    *(float *)(p + 0x70) += fn_8019D6A4() + lbl_801FE994[0];
    while (*(float *)(p + 0x70) >= lbl_801FE998[0])
        *(float *)(p + 0x70) -= lbl_801FE99C[0];
    while (*(float *)(p + 0x70) <= lbl_801FE9A0[0])
        *(float *)(p + 0x70) += lbl_801FE99C[0];
    *(float *)(p + 0x6C) += fn_8019D6A4() + lbl_801FE9A4[0];
    while (*(float *)(p + 0x6C) >= lbl_801FE998[0])
        *(float *)(p + 0x6C) -= lbl_801FE99C[0];
    while (*(float *)(p + 0x6C) <= lbl_801FE9A0[0])
        *(float *)(p + 0x6C) += lbl_801FE99C[0];
    if (!(*(unsigned int *)(p + 0x7A8) & 0x20)) {
        *(float *)(p + 0x7EC) -= step * lbl_801FE9A8[0];
        if (*(float *)(p + 0x7EC) < lbl_801FE9AC[0])
            *(float *)(p + 0x7EC) = lbl_801FE9AC[0];
        *(float *)(p + 0x64) += *(float *)(p + 0x7EC) * step;
        if ((*(unsigned int *)(p + 0x8C) & 0x2000) && *(float *)(p + 0x64) <= *(float *)(p + 0x2D4)) {
            *(float *)(p + 0x260) = *(float *)(p + 0x2D4);
            *(int *)(p + 0x7E8) = 0;
            *(float *)(p + 0x64) = *(float *)(p + 0x2D4);
            p[0x7E7] = 0;
            *(float *)(p + 0x7EC) = lbl_801FE9B0[0];
            *(float *)(p + 0x7F0) = lbl_801FE9B0[0];
        }
    }
    switch (p[0x92]) {
    case 0:
        *(short *)(p + 0x9B6) |= 1;
        *(unsigned int *)(p + 0x8C) |= 0x50000;
        *(float *)(p + 0x80) = *(float *)(p + 0x7C) = *(float *)(p + 0x78) = lbl_801FE9B4[0];
        ++p[0x92];
        /* Fall through to movement. */
    case 1:
        p[0x796] = 0;
        fn_800DD9A0(actor, lbl_8021CAA4);
        fn_800FE808(actor, step * lbl_801FE9B8[0], *(float *)(p + 0x70));
        if (*(float *)(p + 0x64) <= *(float *)(p + 0x2D4)) {
            *(short *)(p + 0x9B6) &= ~1;
            *(float *)(p + 0x64) = *(float *)(p + 0x2D4);
            *(float *)(p + 0xA4) = lbl_801FE9BC[0];
            ++p[0x92];
        }
        *(unsigned int *)(p + 0x7A8) &= ~0x10U;
        fn_801C8C60((float *)(p + 0x60), (float *)(p + 0x7AC), (float *)(p + 0x60));
        break;
    case 2:
        *(float *)(p + 0xA4) -= step;
        if (*(float *)(p + 0xA4) <= lbl_801FE9B0[0]) {
            ++p[0x92];
            p[0x796] = 0;
            fn_800DD9A0(actor, lbl_8021CADC);
        }
        break;
    case 3:
        *(unsigned int *)(p + 0x8C) &= ~0x9004U;
        *(unsigned int *)(p + 0x7A8) |= 0x10;
        *(unsigned int *)(p + 0x7A8) |= 0x80000000U;
        fn_8009AE8C(actor);
        break;
    }
    p[0x830] = 0;
}

void fn_8009CDC4(void *actor)
{
    extern void (*lbl_8021C9E0[])(void *);
    *(unsigned int *)((unsigned char *)actor + 0x8C) |= 0x1000;
    lbl_8021C9E0[*((unsigned char *)actor + 0x91)](actor);
}

void fn_8009CE0C(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8009CE34(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_8009CE44(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8009CE6C(void *actor) {
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_8009CE7C(void *actor) {
}

void fn_8009CE80(void *actor)
{
    extern void (*lbl_8021CBF4[])(void *);
    extern void fn_800A402C(void *);
    lbl_8021CBF4[*((unsigned char *)actor + 0x90)](actor);
    if (*(int *)((unsigned char *)actor + 0x7A8) < 0)
        fn_800A402C(actor);
}

void fn_8009CED8(void *actor)
{
}

void fn_8009CEDC(void *actor)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FE9C0[], lbl_801FE9C4[], lbl_801FE9C8[];
    extern const float lbl_801FE9CC[], lbl_801FE9D0[], lbl_801FE9D4[];
    extern const float lbl_801FE9D8[], lbl_801FE9DC[];
    unsigned char *p = actor;
    unsigned char *effect;

    *(unsigned int *)(p + 0x8C) = (*(unsigned int *)(p + 0x8C) & 0xFFEFF8FFU) | 0x50;
    if (p[0x95] == 1) {
        fn_800E348C(p, 9, 0, 0x415, 0);
        effect = fn_800C503C(0x203, 1, *(void **)(p + 0x84), 1);
        if (effect) {
            fn_800EA618(effect + 0x258, actor, -1);
            *(unsigned int *)(effect + 0xD0) |= 0x4000;
            *(unsigned int *)(effect + 0x10C) = 0x1040100;
            *(float *)(effect + 0x98) = lbl_801FE9C0[0];
            *(float *)(effect + 0xB4) = lbl_801FE9C4[0];
            *(float *)(effect + 0xC4) = lbl_801FE9C8[0];
            *(short *)(effect + 0xD4) = -1;
        }
    } else {
        fn_800E348C(p, 20, 0, 0x411, 0);
        effect = fn_800C503C(0x203, 1, *(void **)(p + 0x84), 1);
        if (effect) {
            fn_800EA618(effect + 0x258, actor, -1);
            *(unsigned int *)(effect + 0xD0) |= 0x4000;
            *(unsigned int *)(effect + 0x10C) = 0x1040100;
            *(float *)(effect + 0x98) = lbl_801FE9C0[0];
            *(float *)(effect + 0x7C) = ((*(float *)(p + 0x70) * lbl_801FE9CC[0] / lbl_801FE9D0[0] - lbl_801FE9D4[0]) * lbl_801FE9D8[0]) * lbl_801FE9DC[0];
            *(float *)(effect + 0xB4) = lbl_801FE9C4[0];
            *(float *)(effect + 0xC4) = lbl_801FE9C8[0];
            *(short *)(effect + 0xD4) = -1;
        }
    }
    fn_800FE8C0(actor, 1, 0);
}

void fn_8009D08C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    unsigned char *p = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000U) && lbl_803381B0[0x52453])
        *(unsigned int *)(p + 0x8C) &= ~4U;
    else
        *(unsigned int *)(p + 0x8C) |= 4;
    fn_800E36CC(p);
    fn_800FE808(actor, step * 3.0f, *(float *)(p + 0x70));
    if (p[0x277] <= 20)
        *(unsigned int *)(p + 0x7A8) |= 0x80000000U;
    else
        p[0x277] = (int)((float)(int)p[0x277] - step * 8.0f);
}

void fn_8009D180(void* actor)
{
}

void fn_8009D184(void *actor)
{
    *(unsigned int *)((char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_8009D194(void *actor) {
}

void fn_8009D198(void *actor) {
}

void fn_8009D19C(void *actor)
{
}

void fn_8009D1A0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float lbl_80338164;
    extern void (*lbl_8021CE40[])(void *);
    extern unsigned char lbl_8021CC10[], lbl_8021CD98[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void fn_800A3E60(void *, void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *p = actor;
    unsigned char *player = lbl_802C6280;
    unsigned char *context = lbl_803381B0;
    unsigned short flag = *(unsigned short *)(context + 0x52430);
    lbl_80338164 = *(float *)(context + 0x52484);
    if (flag == 0)
        p[0x15B] = 0;
    if (p[0x15B] == 0)
        lbl_8021CE40[p[0x90]](actor);
    else if (p[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(p + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        switch (p[0x95]) {
        case 0:
        case 1:
        case 4:
            *(short *)(p + 0x1050) = 100;
            break;
        }
        if (!(*(unsigned int *)(p + 0x7A8) & 0x10)) {
            if (p[0x94] != 0x56) {
                if (p[0x95] == 0)
                    fn_800A3E60(actor, lbl_8021CC10, 7);
                if (p[0x95] == 1)
                    fn_800A3E60(actor, lbl_8021CD98, 3);
            } else {
                fn_800A3E60(actor, lbl_8021CC10, 2);
            }
            if (player[0x90] == 1 && (player[0x91] == 13 || player[0x91] == 14)) {
                if (p[0x95] == 2)
                    fn_800A3E60(actor, lbl_8021CD98, 3);
                if (p[0x95] == 3)
                    fn_800A3E60(actor, lbl_8021CD98, 3);
            }
        }
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_8009D34C(void *actor)
{
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *p = actor;
    unsigned char *part = p + 0x5E8;
    unsigned char *other = *(unsigned char **)(part + 0xC0);

    if (p[0x90] == 3 || p[0x95] == 4 || *(short *)(part + 0x102) == 0)
        return;
    if (p[0x830] != 0xFF) {
        if (p[0x95] <= 1) {
            if (*(unsigned int *)(other + 0x38) & 0x10000000)
                fn_800A270C(actor, 50);
        } else {
            if (*(unsigned int *)(other + 0x5C) & 3)
                fn_800A270C(actor, 50);
        }
    }
    if (*(short *)(p + 0xFAC) <= 0)
        fn_800FE8C0(actor, 3, 0);
}

void fn_8009D400(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);
    int value = 100;
    if (((unsigned char *)actor)[0x95] == 2)
        value = 20;
    fn_800A3E34(actor, value, 1, 0, 0, 0);
    ++((unsigned char *)actor)[0x90];
}

void fn_8009D460(void *actor) {
}

void fn_8009D464(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern int fn_80005378(int, int, float);
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x830] = 0;
    if (((unsigned char *)actor)[0x92] == 0) {
        fn_800A3F44(actor, 1);
        fn_80005378(2, 3, 20.0f);
        fn_800FE8C0(actor, 1, 0);
    }
}

void fn_8009D4CC(void *actor)
{
    typedef struct StageFlowEffectPosition { float x, y, z; } StageFlowEffectPosition;
    struct EffectTable { int ids[8]; };
    struct Context {
        unsigned char pad[0xA90];
        unsigned int flags[0];
    };
    extern const struct EffectTable lbl_801FE9FC, lbl_801FEA1C;
    extern const float lbl_801FEA3C[], lbl_801FEA40[], lbl_801FEA44[];
    extern const float lbl_801FEA48[], lbl_801FEA4C[];
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129D10(int, int);
    extern void fn_801921F0(unsigned char *, int, StageFlowEffectPosition *, int *, int);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern void fn_800A3FB8(void *, int);
    StageFlowEffectPosition position;
    struct EffectTable first = lbl_801FE9FC;
    struct EffectTable second = lbl_801FEA1C;
    unsigned char *p = actor;
    int *ids;
    void *effect;

    switch (p[0x95]) {
    case 2:
    case 3:
        if (*(short *)(p + 0xFAC) > 0) {
            fn_800FE8C0(actor, 1, 0);
            return;
        }
        break;
    }
    ((struct Context *)lbl_803381B0)->flags[*(short *)(p + 0xA2) >> 5] |=
        0x80000000U >> (*(unsigned short *)(p + 0xA2) & 31);
    fn_80129D10(1, 0x11);
    ids = first.ids;
    if (p[0x94] == 0xB6)
        ids = second.ids;
    *(float *)(p + 0x64) += lbl_801FEA3C[0];
    position.x = *(float *)(p + 0x60);
    position.y = *(float *)(p + 0x64);
    position.z = *(float *)(p + 0x68);
    if (p[0x95] == 2)
        fn_801921F0(p, 1, &position, ids, 8);
    else
        fn_801921F0(p, 0, &position, ids, 8);
    position = *(StageFlowEffectPosition *)(p + 0x19C);
    if (p[0x95] == 0) {
        position.x += lbl_801FEA40[0];
        position.y += lbl_801FEA44[0];
        position.z += lbl_801FEA40[0];
    }
    effect = fn_800C513C(0x126, 0, &position.x);
    if (effect)
        fn_800C52FC(effect, 0x8000, 0xFD, 8, lbl_801FEA48[0], 2, lbl_801FEA4C[0], lbl_801FEA40[0], lbl_801FEA40[0]);
    fn_800A3FB8(actor, 1);
}

void fn_8009D754(void *actor)
{
}

void fn_8009D758(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021CE94[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_8009E544(void *);
    extern void fn_800A402C(void *);
    unsigned char *p = actor;
    unsigned char *context = lbl_803381B0;
    unsigned short flag = *(unsigned short *)(context + 0x52430);
    float step = *(float *)(context + 0x52484);
    if (flag == 0)
        p[0x15B] = 0;
    if (p[0x15B] == 0) {
        if (*(float *)(p + 0x64) > *(float *)(p + 0x2E0))
            *(float *)(p + 0x64) = *(float *)(p + 0x2E0);
        if (!(*(unsigned int *)(p + 0x7A8) & 0x20)) {
            *(float *)(p + 0x7EC) -= step * 1.8f;
            if (*(float *)(p + 0x7EC) < -20.0f)
                *(float *)(p + 0x7EC) = -20.0f;
            *(float *)(p + 0x64) += *(float *)(p + 0x7EC) * step;
            if (*(float *)(p + 0x64) <= *(float *)(p + 0x2D4) + *(float *)(p + 0x9E0)) {
                *(float *)(p + 0x260) = *(float *)(p + 0x2D4) + *(float *)(p + 0x9E0);
                *(float *)(p + 0x64) = *(float *)(p + 0x260);
                *(float *)(p + 0x7EC) *= -0.5f;
                *(int *)(p + 0x7E8) = 0;
                if (*(float *)(p + 0x7EC) < 1.8f)
                    *(float *)(p + 0x7EC) = 0.0f;
                p[0x7E7] = 0;
            } else {
                *(unsigned int *)(p + 0x7E8) = 0x80000000U;
            }
        }
        lbl_8021CE94[p[0x90]](actor);
    } else if (p[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(p + 0x7A8) < 0) {
        if (*(void **)(p + 0x1060))
            fn_8009E544(actor);
        fn_800A402C(actor);
    }
}

void fn_8009D8BC(void *actor)
{
    extern void fn_800A270C(void *, int);
    if (*(short *)((unsigned char *)actor + 0x6EA) != 0)
        fn_800A270C(actor, 100);
}

void fn_8009D8EC(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_8021CE5C[];
    unsigned char *p = actor;

    *(unsigned int *)(p + 0x8C) |= 0x10102000;
    fn_800DD9A0(actor, lbl_8021CE5C);
    *(float *)(p + 0x9D4) = -60.0f;
    *(float *)(p + 0x9D8) = 0.0f;
    *(float *)(p + 0x9DC) = 300.0f;
    if (p[0x94] == 0x8C) {
        *(float *)(p + 0x9D8) = 20.0f;
        *(float *)(p + 0x9E0) = 30.0f;
        *(unsigned int *)(p + 0xA14) |= 0x40000000;
        *(float *)(p + 0x78) = *(float *)(p + 0x7C) = *(float *)(p + 0x80) = 2.0f;
    }
    if (p[0x94] == 0xAC) {
        *(float *)(p + 0x9D8) = 0.0f;
        *(float *)(p + 0x9E0) = 50.0f;
        *(float *)(p + 0x64) += 50.0f;
    }
    if (p[0x94] == 0xB1) {
        *(float *)(p + 0x9D8) = 0.0f;
        *(float *)(p + 0x9E0) = 50.0f;
        *(float *)(p + 0x64) += 50.0f;
        *(float *)(p + 0x78) = *(float *)(p + 0x7C) = *(float *)(p + 0x80) = 2.0f;
    }
    ++p[0x90];
}

void fn_8009DA08(void *actor)
{
    extern void (*lbl_8021CEB0[])(void *);
    lbl_8021CEB0[*((unsigned char *)actor + 0x91)](actor);
}

void fn_8009DA40(void *actor)
{
    extern unsigned char *lbl_803381B0;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    if (*(unsigned int *)((unsigned char *)actor + 0xA14) & 0x40000000U) {
        if (*((unsigned char *)actor + 0x92) <= 2) {
            *(float *)((unsigned char *)actor + 0x70) += step * 0.017453292f;
        }
    }
}

void fn_8009DA7C(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8009E168(void *);
    extern int fn_8009E8E4(void *);
    extern void fn_8009E680(void *);
    extern void fn_8009E47C(void *);
    extern void fn_8009E528(void *);
    extern void fn_8009E544(void *);
    extern void fn_8008BE94(float *, float, float);
    extern int fn_80129D10(int, int);
    extern void *fn_8019D610(void *, int);
    extern const float lbl_801FEA80[], lbl_801FEA84[], lbl_801FEA88[], lbl_801FEA8C[];
    extern const float lbl_801FEA90[], lbl_801FEA94[], lbl_801FEA98[], lbl_801FEA9C[];
    extern const float lbl_801FEAA0[], lbl_801FEAA4[], lbl_801FEAA8[];
    unsigned char *p = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    int ready = 0;
    float dx, dy;
    unsigned char *joint;
    int required;
    struct Context {
        unsigned char pad[0xA90];
        unsigned int completed[8];
        unsigned int active[8];
    };
    if ((*(unsigned int *)(p + 0xA14) & 0x40000000) && p[0x92] <= 2)
        *(float *)(p + 0x70) += step * lbl_801FEA84[0];
    fn_8009E168(actor);
    switch (p[0x92]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x2000) break;
        if ((int)*(unsigned int *)(p + 0xA14) < 0) {
            if (!(*(unsigned int *)(p + 0xA14) & 0x08000000)) break;
            if (!*(unsigned char **)(p + 0x1060)) break;
            if (fn_8009E8E4(actor) == 1) {
                fn_8009E680(actor);
                if (*(unsigned int *)(p + 0xA14) & 0x01000000)
                    *(float *)(p + 0x70) = *(float *)(*(unsigned char **)(p + 0x1060) + 0x70);
                if (*(unsigned int *)(p + 0xA14) & 0x00800000)
                    *(float *)(p + 0x70) = *(float *)(*(unsigned char **)(p + 0x1060) + 0x70) - lbl_801FEA88[0];
            } else {
                *(unsigned int *)(p + 0xA14) &= ~0x80000000U;
                *(unsigned int *)(p + 0xA14) &= ~0x08000000U;
                *(float *)(p + 0x7EC) = lbl_801FEA8C[0];
            }
            break;
        }
        dy = *(float *)(player + 0x68) - *(float *)(p + 0x68);
        if (dy < lbl_801FEA80[0]) dy = -dy;
        dx = *(float *)(player + 0x64) - *(float *)(p + 0x64);
        if (dx < lbl_801FEA80[0]) dx = -dx;
        if (dy < lbl_801FEA90[0] && dx < lbl_801FEA94[0]) {
            /* Keep ProDG's runtime-rate temporary in the original FPR. */
            register float duration asm("fr10");
            duration = lbl_801FEA98[0];
            *(float *)(p + 0x9FC) = *(float *)(p + 0x7B8);
            *(float *)(p + 0xA00) = *(float *)(p + 0x7BC);
            *(float *)(p + 0xA04) = *(float *)(p + 0x7C0);
            *(float *)(p + 0xA08) = *(float *)(p + 0x7AC);
            *(float *)(p + 0xA0C) = *(float *)(p + 0x7B0);
            *(float *)(p + 0xA10) = *(float *)(p + 0x7B4);
            p[0x92] = 1;
            *(float *)(p + 0xA8) = duration;
            *(float *)(p + 0xA8) = lbl_801FEA9C[0] / *(float *)(p + 0xA8);
            *(Vector *)(p + 0x7AC) = *(Vector *)(p + 0x60);
            *(Vector *)(p + 0x7C4) = *(Vector *)(player + 0x60);
            fn_8008BE94((float *)(p + 0x7C4), *(float *)(p + 0x9D4), *(float *)(player + 0x70));
            fn_80129D10(0, 0x60);
            *(unsigned char **)(p + 0x1060) = player;
            fn_8009E528(actor);
        }
        break;
    case 1:
        joint = fn_8019D610(*(void **)(*(unsigned char **)(p + 0x1060)+0x84),0);
        *(Vector *)(p + 0x7C4) = *(Vector *)(player + 0x60);
        *(float *)(p + 0x7C8) = *(float *)(joint + 0xA4) + *(float *)(p + 0x9D8);
        fn_8008BE94((float *)(p + 0x7C4),*(float *)(p + 0x9D4),*(float *)(player + 0x70));
        fn_8009E47C(actor);
        if (*(float *)(p + 0xB0) >= lbl_801FEA9C[0]) {
            *(float *)(p + 0x7C4) = *(float *)(p + 0xA08);
            *(float *)(p + 0x7C8) = *(float *)(p + 0xA0C);
            *(float *)(p + 0x7CC) = *(float *)(p + 0xA10);
            *(unsigned int *)(p + 0x8C) &= ~0xF000U;
            ++p[0x92];
        }
        break;
    case 2:
        fn_8009E680(actor);
        if (*(unsigned int *)(p + 0xA14) & 0x01000000) *(float *)(p + 0x70) = *(float *)(player + 0x70);
        if (*(unsigned int *)(p + 0xA14) & 0x00800000) *(float *)(p + 0x70) = *(float *)(player + 0x70) - lbl_801FEA88[0];
        if (*(unsigned int *)(p + 0xA14) & 0x10000000) break;
        dy = *(float *)(p + 0x7CC) - *(float *)(player + 0x68);
        if (dy < lbl_801FEA80[0]) dy = -dy;
        dx = *(float *)(p + 0x7C8) - *(float *)(player + 0x64);
        if (dx < lbl_801FEA80[0]) dx = -dx;
        if (dy < lbl_801FEA90[0] && dx < lbl_801FEA90[0]) ready |= 1;
        if (((struct Context *)lbl_803381B0)->active[*(short *)(p + 0x9E) >> 5] & (0x80000000U >> (*(short *)(p + 0x9E) & 31))) ready |= 2;
        required = 3;
        if (*(short *)(p + 0x9E) == -1) required = 1;
        if (ready == required) {
            *(unsigned int *)(p + 0x8C) |= 0xC0000;
            *(float *)(p + 0x70) = lbl_801FEA80[0];
            *(float *)(p + 0x6C) = lbl_801FEA80[0];
            *(float *)(p + 0x74) = lbl_801FEA80[0];
            joint = fn_8019D610(*(void **)(*(unsigned char **)(p + 0x1060)+0x84),0);
            *(float *)(p + 0xB0) = *(float *)(p + 0x64) - *(float *)(joint + 0xA4);
            *(Vector *)(p + 0x184) = *(Vector *)(*(unsigned char **)(p + 0x1060) + 0x184);
            *(Vector *)(p + 0x60) = *(Vector *)(p + 0x184);
            *(float *)(p + 0x60) -= lbl_801FEAA0[0];
            *(float *)(p + 0x64) = *(float *)(joint + 0xA4) + *(float *)(p + 0xB0);
            fn_8008BE94((float *)(p + 0x60),lbl_801FEAA4[0],*(float *)(*(unsigned char **)(p + 0x1060) + 0x194));
            *(float *)(p + 0xB0) = lbl_801FEA80[0];
            *(float *)(p + 0xAC) = lbl_801FEAA8[0];
            *(float *)(p + 0xA8) = lbl_801FEA9C[0] / lbl_801FEAA8[0];
            *(Vector *)(p + 0x7AC) = *(Vector *)(p + 0x60);
            *(float *)(p + 0xA08) = *(float *)(p + 0x80);
            fn_80129D10(0, 0x51);
            *(unsigned int *)(p + 0xA14) |= 0x400000;
            ++p[0x92];
            *(unsigned int *)(p + 0x8C) &= ~0x3000U;
        }
        break;
    case 3: {
        float scale;
        scale = *(float *)(p + 0x78) - ((*(float *)(p + 0xA08) - *(float *)(p + 0xA4)) / *(float *)(p + 0xAC)) * step;
        *(float *)(p + 0x6C) += (*(float *)(p + 0x9FC) / *(float *)(p + 0xAC)) * step;
        *(float *)(p + 0x70) += (*(float *)(p + 0xA00) / *(float *)(p + 0xAC)) * step;
        *(float *)(p + 0x74) += (*(float *)(p + 0xA04) / *(float *)(p + 0xAC)) * step;
        *(float *)(p + 0x60) += ((*(float *)(p + 0x7C4) - *(float *)(p + 0x7AC)) / *(float *)(p + 0xAC)) * step;
        *(float *)(p + 0x80) = *(float *)(p + 0x7C) = *(float *)(p + 0x78) = scale;
        fn_8009E47C(actor);
        if (*(float *)(p + 0xB0) >= lbl_801FEA9C[0]) {
            *(unsigned char **)(p + 0x1060) = 0;
            fn_8009E544(actor);
            ((struct Context *)lbl_803381B0)->completed[*(short *)(p + 0x9C) >> 5] |= 0x80000000U >> (*(short *)(p + 0x9C) & 31);
            if (*(unsigned int *)(p + 0xA14) & 0x20000000) *(unsigned int *)(p + 0x8C) &= ~0x700U;
            *(unsigned int *)(p + 0xA14) |= 0x02000000;
            if (*(unsigned char **)(p + 0x304)) *(unsigned int *)(*(unsigned char **)(p + 0x304)) |= 0x04000000;
            *(unsigned int *)(p + 0x8C) &= ~0x3000U;
            ++p[0x92];
        }
        break;
    }
    case 4:
        if (p[0x94] == 0x9C || p[0x94] == 0x9D) fn_80129D10(1, 0x23);
        else if (p[0x94] == 0x51) fn_80129D10(1, 6);
        else if (p[0x94] == 0x8C) fn_80129D10(1, 0xD);
        ++p[0x92];
    case 5:
        *(Vector *)(p + 0x60) = *(Vector *)(p + 0x7C4);
        break;
    }
}

void fn_8009E168(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F844(int);
    extern void *memset_like();
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_801C8C60(float *, float *, float *);
    extern float fn_800E9124(float *, float *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern const float lbl_801FEAAC[], lbl_801FEAB0[], lbl_801FEAB4[];
    extern const float lbl_801FEAB8[], lbl_801FEABC[], lbl_801FEAC0[], lbl_801FEAC4[];
    extern const float lbl_801FEAC8[], lbl_801FEACC[], lbl_801FEAD0[], lbl_801FEAD4[], lbl_801FEAD8[];
    struct Vec { float x, y, z; } offset, angles;
    float matrix[12];
    struct Vec rotation;
    unsigned char *p = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *other = fn_8009F844(0xB7);
    unsigned char *effect;

    memset_like(&angles, 0, 12);
    if (p[0x94] == 0xB1) {
        if (!*(void **)(p + 0xFB8)) {
            effect = fn_800C503C(0x2C7, 4, *(void **)(p + 0x84), 0);
            *(void **)(p + 0xFB8) = effect;
            if (effect) {
                *(short *)(effect + 0xD4) = -1;
                *(float *)(effect + 0x40) = lbl_801FEAAC[0];
                *(float *)(effect + 0x44) = lbl_801FEAB0[0];
                *(float *)(effect + 0x48) = lbl_801FEAB4[0];
                *(void **)(p + 0xFB8) = effect;
            }
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x2000) && other && !*(void **)(p + 0xFBC)) {
            effect = fn_800C503C(0x2C7, 4, *(void **)(other + 0x84), 0);
            *(void **)(p + 0xFBC) = effect;
            if (effect) {
                *(short *)(effect + 0xD4) = -1;
                *(float *)(effect + 0x40) = lbl_801FEAB8[0];
                *(float *)(effect + 0x44) = lbl_801FEABC[0];
                *(float *)(effect + 0x48) = lbl_801FEAC0[0];
                *(float *)(effect + 0x98) = lbl_801FEAC4[0];
                *(void **)(p + 0xFBC) = effect;
            }
        }
        *(float *)(p + 0x9E8) -= step;
        if (*(float *)(p + 0x9E8) < lbl_801FEAC8[0]) {
            *(float *)(p + 0x9E8) = lbl_801FEACC[0];
            offset.x = lbl_801FEAC8[0];
            offset.y = lbl_801FEAD0[0];
            offset.z = lbl_801FEAD4[0];
            effect = fn_800C503C(0x342, 1, *(void **)(p + 0x84), 0);
            if (effect && other) {
                *(short *)(effect + 0xD4) = -1;
                fn_801C8C60((float *)(effect + 0x40), (float *)&offset, (float *)(effect + 0x40));
                angles.x = fn_800E9124((float *)(p + 0x19C), (float *)(other + 0x19C));
                offset.x = lbl_801FEAC8[0];
                offset.y = lbl_801FEAC8[0];
                offset.z = lbl_801FEAD8[0];
                rotation = angles;
                fn_800F89C4(matrix, &rotation);
                fn_801C8A50(matrix, (float *)&offset, (float *)&offset);
                *(float *)(effect + 0x58) += offset.x;
                *(float *)(effect + 0x5C) -= offset.y;
                *(float *)(effect + 0x60) += offset.z;
            }
        }
    }
}

void fn_8009E3D4(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 0, 0);
}

void fn_8009E3FC(void *actor)
{
    extern void *fn_800A2080(void *, float *);
    extern int fn_80129D10(int, int);
    float position[3];

    if (((unsigned char *)actor)[0x94] == 0xB1) {
        position[0] = 0.0f;
        position[1] = 0.0f;
        position[2] = 0.0f;
        fn_800A2080(actor, position);
        *(unsigned int *)((unsigned char *)actor + 0x8C) &= ~0x9000U;
    }
    fn_80129D10(0, 0x5F);
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_8009E478(void *actor) {
}

void fn_8009E47C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    struct Motion {
        unsigned char pad_0[0x64];
        float x;
        float y;
        unsigned char pad_6C[0x3C];
        float speed;
        unsigned char pad_AC[0x4];
        float time;
        unsigned char pad_B4[0xD4];
        float out_x;
        float out_y;
        unsigned char pad_190[0x618];
        unsigned int flags;
        unsigned char pad_7AC[0x4];
        float start_x;
        float start_y;
        float control_z;
        float control_x;
        float control_y;
        unsigned char pad_7C4[0x4];
        float end_x;
        float end_y;
        unsigned char pad_7D0[0x20C];
        float height;
    } *p = actor;
    float value_end_x = p->end_x;
    float t = p->time;
    float u = 1.0f - t;
    float weight = (t + t) * u;
    float u2 = u * u;
    float t2 = t * t;
    p->time = t + p->speed * *(float *)(lbl_803381B0 + 0x52484);
    p->flags |= 0x20;
    p->control_z = 0.0f;
    p->control_x = p->start_x + p->height;
    p->control_y = (p->end_y - p->start_y) * 0.5f + p->start_y;
    p->x = u2 * p->start_x + weight * p->control_x + t2 * value_end_x;
    p->y = u2 * p->start_y + weight * p->control_y + t2 * p->end_y;
    p->out_y = p->y;
    p->out_x = p->x;
}

extern unsigned char *lbl_803381B0;

extern void *lbl_802C7234[];

void fn_8009E528(void *actor)
{
    *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x2000;
    lbl_802C7234[0] = actor;
}

void fn_8009E544(void *actor) {
    *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x2000U;
    lbl_802C7234[0] = 0;
}

void fn_8009E564(void *actor, void *parent)
{
    *(void **)((unsigned char *)actor + 0x1060) = parent;
    *(unsigned int *)((unsigned char *)actor + 0xA14) |= 0x88000000U;
    *(unsigned int *)((unsigned char *)actor + 0x790) |= 0x08000000U;
    if (*(unsigned int **)((unsigned char *)actor + 0x304))
        **(unsigned int **)((unsigned char *)actor + 0x304) &= ~0x04000000U;
}

void fn_8009E59C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *p = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (p[0x92]) {
    case 0:
        *(float *)(p + 0x9E4) = *(float *)(p + 0x60) / *(float *)(p + 0x9E8);
        ++p[0x92];
        *(unsigned int *)(p + 0x7A8) |= 1;
        break;
    case 1:
        *(float *)(p + 0x60) -= *(float *)(p + 0x9E4) * step;
        *(float *)(p + 0x7EC) += step;
        *(float *)(p + 0x9E8) -= step;
        if (*(float *)(p + 0x9E8) < 0.0f)
            ++p[0x92];
        break;
    case 2:
        *(unsigned int *)(p + 0x7A8) &= ~1U;
        fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_8009E680(void *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern void *fn_8019D610(void *, int);
    extern void fn_8008BE94(float *, float, float);
    extern double func_801B5398(double);
    extern const float lbl_801FEB00[];
    unsigned char *p = actor;
    unsigned char *linked = *(unsigned char **)(p + 0x1060);
    unsigned char *joint;
    double y;
    float heading;
    if (linked) {
        joint = fn_8019D610(*(void **)(linked + 0x84), 0);
        if (joint) {
            *(unsigned int *)(p + 0x8C) &= ~0x40000U;
            *(Vector *)(p + 0x60) = *(Vector *)(joint + 0xA0);
            *(float *)(p + 0x60) -= 5.0f;
            *(float *)(p + 0x64) += *(float *)(p + 0x9D8);
            if ((*(unsigned char **)(p + 0x1060))[0x94] == 0xB)
                fn_8008BE94((float *)(p + 0x60), *(float *)(p + 0x9D4), *(float *)(*(unsigned char **)(p + 0x1060) + 0x1AC));
            else
                fn_8008BE94((float *)(p + 0x60), *(float *)(p + 0x9D4), *(float *)(*(unsigned char **)(p + 0x1060) + 0x1AC));
            *(short *)(p + 0xA0) += 3;
            if (*(short *)(p + 0xA0) > 360)
                *(short *)(p + 0xA0) = 0;
            y = *(float *)(p + 0x64);
            *(float *)(p + 0x64) = y + func_801B5398((float)*(short *)(p + 0xA0) * lbl_801FEB00[0] / 180.0f) * 10.0;
            *(Vector *)(p + 0x25C) = *(Vector *)(p + 0x60);
            *(Vector *)(p + 0x184) = *(Vector *)(p + 0x25C);
            *(Vector *)(p + 0x1B4) = *(Vector *)(p + 0x184);
            linked = *(unsigned char **)(p + 0x1060);
            *(float *)(p + 0x194) = *(float *)(p + 0x70) = *(float *)(linked + 0x214);
            *(float *)(p + 0x9EC) = *(float *)(linked + 0x184);
            *(float *)(p + 0x9F0) = *(float *)(linked + 0x188);
            *(float *)(p + 0x9F4) = *(float *)(linked + 0x18C);
            *(float *)(p + 0x9F8) = *(float *)(linked + 0x2D4);
        } else {
            *(unsigned int *)(p + 0x8C) |= 0xC0000;
            *(Vector *)(p + 0x184) = *(Vector *)(*(unsigned char **)(p + 0x1060) + 0x184);
            *(Vector *)(p + 0x60) = *(Vector *)(p + 0x184);
            *(Vector *)(p + 0x25C) = *(Vector *)(p + 0x60);
            *(Vector *)(p + 0x184) = *(Vector *)(p + 0x25C);
            *(Vector *)(p + 0x1B4) = *(Vector *)(p + 0x184);
            linked = *(unsigned char **)(p + 0x1060);
            heading = *(float *)(linked + 0x214);
            *(float *)(p + 0x64) = *(float *)(p + 0x2D4);
            *(float *)(p + 0x194) = *(float *)(p + 0x70) = heading;
        }
    }
}

int fn_8009E8E4(void *actor)
{
    struct Vec { float x, y, z; };
    struct State {
        unsigned char pad0[0x60];
        struct Vec position;
        unsigned char pad6c[4];
        float angle;
        unsigned char pad74[0x18];
        unsigned int flags;
        unsigned char pad90;
        unsigned char state;
        unsigned char pad92[0x1e];
        float timer;
        unsigned char padb4[0xd0];
        struct Vec copy1;
        unsigned char pad190[4];
        float angle2;
        unsigned char pad198[0x1c];
        struct Vec copy2;
        unsigned char pad1c0[0x9c];
        struct Vec copy0;
        unsigned char pad268[0x6c];
        float height;
        unsigned char pad2d8[0x4b8];
        unsigned int flags790;
        unsigned char pad794[0x258];
        struct Vec saved;
        unsigned char pad9f8[0x668];
        struct State *parent;
    } *p = actor;
    if (!(p->parent->flags & 1) || !(p->flags790 & 0x08000000)) {
        p->flags |= 0xc0000;
        p->position.x = p->saved.x;
        p->position.y = p->saved.y;
        p->position.z = p->saved.z;
        p->copy0 = p->position;
        p->copy1 = p->copy0;
        p->copy2 = p->copy1;
        p->angle = 0.0f;
        p->angle2 = 0.0f;
        p->timer = 0.0f;
        p->position.y = p->height;
        p->state = 0;
        return 0;
    }
    return 1;
}

void fn_8009E9A4(void *actor)
{
    extern float lbl_80338168;
    extern void (*lbl_8021CF9C[])(void *);
    extern unsigned char lbl_8021CEBC[];
    extern void fn_800A28EC(void *, int);
    extern void fn_8019C7CC(void *);
    extern void fn_800A402C(void *);
    extern void fn_800A3E60(void *, void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *p = actor;
    unsigned char *state = lbl_803381B0;
    unsigned short flag = *(unsigned short *)(state + 0x52430);
    lbl_80338168 = *(float *)(state + 0x52484);
    if (flag == 0)
        p[0x15B] = 0;
    if (p[0x15B] == 0)
        lbl_8021CF9C[p[0x90]](actor);
    else if (p[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(p + 0x7A8) < 0) {
        fn_8019C7CC(*(void **)(p + 0x1060));
        fn_800A402C(actor);
    } else {
        unsigned char *linked = *(unsigned char **)(p + 0x1060);
        if (linked)
            *(float *)(linked + 0x64) = (float)*(short *)(p + 0xA2) * 18.0f + -90.0f;
        fn_800A3E60(actor, lbl_8021CEBC, 3);
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_8009EAC0(void *actor) {
}

void fn_8009EAC4(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800DDA94(void *, void *, int);
    extern unsigned char lbl_8021CF64[];
    unsigned char *p = actor;
    unsigned char *effect;

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    *(unsigned int *)(p + 0x8C) &= ~0x700U;
    *(unsigned int *)(p + 0x8C) &= ~0x3000U;
    *(unsigned int *)(p + 0x8C) |= 0x30000;
    *(void **)(p + 0x1060) = fn_800F47C8(-1, 7, 0xCE, 0, 0.0f, 255, 0.0f, -90.0f, 0.0f, 0x1000202, 0);
    if (*(unsigned char **)(p + 0x1060))
        fn_800EA618(*(unsigned char **)(p + 0x1060) + 0x250, actor, -1);
    effect = fn_800C503C(0x11C, 0, *(void **)(p + 0x84), 0);
    *(void **)(p + 0xFE0) = effect;
    if (effect) {
        *(float *)(effect + 0x44) = 135.0f;
        *(float *)(effect + 0x40) = 0.0f;
        *(float *)(effect + 0x48) = 0.0f;
        fn_800C52FC(effect, 0, 0x80, 0x10, 1.0f, 0, 3.5f, 0.0f, 0.0f);
        fn_800EA618(effect + 0x258, actor, -1);
    }
    effect = *(unsigned char **)(p + 0xFE0);
    if (effect)
        *(unsigned int *)(effect + 0xD0) |= 0x1000;
    *(unsigned int *)(p + 0x17C) |= 0x08000000U;
    *(unsigned int *)(p + 0x17C) &= ~0x20000000U;
    if (!*(void **)(p + 0x1060))
        *(unsigned int *)(p + 0x7A8) |= 0x80000000U;
    if (p[0x95] == 2) {
        *(short *)(p + 0xA2) = 5;
        *(unsigned int *)(p + 0x7A8) |= 0x10;
        *(unsigned int *)(p + 0x17C) &= ~0x08000000U;
        *(unsigned int *)(p + 0x17C) |= 0x20000000U;
        effect = *(unsigned char **)(p + 0xFE0);
        if (effect)
            *(unsigned int *)(effect + 0xD0) &= ~0x1000U;
    }
    if (p[0x95] == 3) {
        fn_800DDA94(actor, lbl_8021CF64, 1);
        *(unsigned int *)(p + 0x8C) |= 0x8000;
    }
    ++p[0x90];
}

void fn_8009ECA8(void *actor)
{
    extern void (*lbl_8021CFB8[])(void *);
    lbl_8021CFB8[*(unsigned char *)((unsigned char *)actor + 0x91)](actor);
}

void fn_8009ECE0(void *actor) {
}

void fn_8009ECE4(void *actor)
{
    extern float lbl_80338168;
    switch (((unsigned char *)actor)[0x92]) {
    case 0:
        *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x10;
        if (((unsigned char *)actor)[0x95] == 3)
            *(unsigned int *)((unsigned char *)actor + 0xA14) |= 0x40000000U;
        else
            *(unsigned int *)((unsigned char *)actor + 0xA14) |= 0x40000000U;
        *(unsigned int *)((unsigned char *)actor + 0x17C) &= ~0x08000000U;
        *(unsigned int *)((unsigned char *)actor + 0x17C) |= 0x20000000U;
        *(float *)((unsigned char *)actor + 0xA4) = 0.0f;
        ++((unsigned char *)actor)[0x92];
        break;
    case 1:
        *(float *)((unsigned char *)actor + 0xA4) += lbl_80338168;
        if (*(float *)((unsigned char *)actor + 0xA4) >= 2.0f) {
            *(unsigned int *)((unsigned char *)actor + 0xA14) |= 0x20000000U;
            ++((unsigned char *)actor)[0x92];
        }
        break;
    }
}

void fn_8009ED88(void *actor)
{
    extern float lbl_80338168;
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *p = actor;
    switch (p[0x92]) {
    case 0:
        *(unsigned int *)(p + 0x7A8) |= 0x10;
        *(unsigned int *)(p + 0xA14) &= ~0x60000000U;
        *(float *)(p + 0xA4) = 0.0f;
        ++p[0x92];
        break;
    case 1:
        if (*(unsigned char **)(p + 0xFE0))
            *(unsigned int *)(*(unsigned char **)(p + 0xFE0) + 0xD0) |= 0x1000;
        *(unsigned int *)(p + 0x17C) |= 0x08000000U;
        *(unsigned int *)(p + 0x17C) &= ~0x20000000U;
        *(float *)(p + 0xA4) = 0.0f;
        ++p[0x92];
        break;
    case 2:
        *(float *)(p + 0xA4) += lbl_80338168;
        if (*(float *)(p + 0xA4) >= 5.0f) {
            *(float *)(p + 0xA4) = 0.0f;
            if (--*(short *)(p + 0xA2) <= 0) {
                *(short *)(p + 0xA2) = 0;
                *(unsigned int *)(p + 0x7A8) &= ~0x10U;
                fn_800FE8C0(actor, 1, 0);
            }
        }
        break;
    }
}

void fn_8009EEB4(void *actor)
{
    extern float lbl_80338168;
    unsigned char *p = actor;
    switch (p[0x92]) {
    case 0:
        *(unsigned int *)(p + 0x7A8) |= 0x10;
        *(unsigned int *)(p + 0xA14) &= ~0x20000000U;
        *(float *)(p + 0xA4) = 0.0f;
        ++p[0x92];
        break;
    case 1:
        if (*(unsigned char **)(p + 0xFE0))
            *(unsigned int *)(*(unsigned char **)(p + 0xFE0) + 0xD0) &= ~0x1000U;
        *(float *)(p + 0xA4) += lbl_80338168;
        if ((int)*(float *)(p + 0xA4) % 6 <= 2) {
            *(unsigned int *)(p + 0x17C) |= 0x08000000U;
            *(unsigned int *)(p + 0x17C) &= ~0x20000000U;
        } else {
            *(unsigned int *)(p + 0x17C) &= ~0x08000000U;
            *(unsigned int *)(p + 0x17C) |= 0x20000000U;
        }
        if (*(float *)(p + 0xA4) >= 40.0f) {
            *(unsigned int *)(p + 0x17C) &= ~0x08000000U;
            *(unsigned int *)(p + 0x17C) |= 0x20000000U;
            *(float *)(p + 0xA4) = 0.0f;
            ++p[0x92];
        }
        break;
    case 2:
        if (p[0x95] == 1) {
            *(float *)(p + 0xA4) += lbl_80338168;
            if (*(float *)(p + 0xA4) >= 1800.0f) {
                *(unsigned int *)(p + 0xA14) |= 0x20000000U;
                ++p[0x92];
            }
        }
        break;
    }
}

void fn_8009F020(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    struct SoundTable { unsigned short values[5]; };
    extern const struct SoundTable lbl_801FEB58;
    struct SoundTable sounds = lbl_801FEB58;
    unsigned char *p = actor;

    if (!(*(unsigned int *)(p + 0x7A8) & 0x10)) {
        p[0x830] = 0;
        fn_800A3F44(actor, 1);
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000)) {
            fn_80129E1C(actor, sounds.values[*(short *)(p + 0xA2)], 0);
            if (++*(short *)(p + 0xA2) > 4) {
                *(short *)(p + 0xA2) = 5;
                fn_800FE8C0(actor, 1, 1);
                return;
            }
        }
        fn_800FE8C0(actor, 1, 0);
    }
}

void fn_8009F0F0(void *actor) {
}

void fn_8009F0F4(void *actor) {
}
