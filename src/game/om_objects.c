#include "include_asm.h"

void fn_800F01F4(void *object)
{
    extern void (*lbl_802256A8[])(void *);
    lbl_802256A8[((unsigned char *)object)[0x90]](object);
}

void fn_800F022C(void *object)
{
    *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x700;
    *(unsigned int *)((unsigned char *)object + 0x178) |= 0xa0000;
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0250(void *object)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern unsigned char *lbl_803381B0;
    extern const float lbl_802026B8[], lbl_802026BC[];
    unsigned char *p = object;
    unsigned char *linked = *(unsigned char **)(p + 0x250);

    switch (p[0x91]) {
    case 0:
        fn_800E348C(p, 0, 0, 1, 0);
        ++p[0x91];
        break;
    case 1:
        fn_800E36CC(p);
        break;
    }
    if (linked != 0 && linked[0x97] == 1) {
        if (*(unsigned int *)(lbl_803381B0 + 0xa74) & 0x20000000)
            *(float *)(p + 0x64) = lbl_802026B8[0];
        else
            *(float *)(p + 0x64) = lbl_802026BC[0];
    }
    if (linked != 0 && linked[0x97] == 1) {
        if ((*(unsigned int *)(linked + 0x8c) & 4) &&
            !(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x80000) &&
            lbl_803381B0[0x52432] != 0)
            *(unsigned int *)(p + 0x8c) |= 4;
        else
            *(unsigned int *)(p + 0x8c) &= ~4u;
    }
}

void fn_800F0354(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0360(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F036C(void *object) {
}

void fn_800F0370(void *object)
{
    extern void (*lbl_802256C4[])(void *);
    lbl_802256C4[((unsigned char *)object)[0x90]](object);
}

void fn_800F03A8(void *object) {
    ((unsigned char *)object)[0x90]++;
}

void fn_800F03B8(void *object)
{
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    fn_801A7E7C(object, 0x10, 1, 2, 0x20, 8);
}

void fn_800F03EC(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F03F8(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

extern void (*lbl_802256D4[])(void *);

void fn_800F0404(void *object)
{
    lbl_802256D4[((unsigned char *)object)[0x90]](object);
}

void fn_800F043C(void *object)
{
    ((unsigned char *)object)[0x277] = 0x80;
    *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x10;
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F045C(void *object)
{
}

void fn_800F0460(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F046C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0478(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_803381EC;
    extern void (*lbl_802256E4[])(void *);

    lbl_803381EC = *(float *)(lbl_803381B0 + 0x52484);
    lbl_802256E4[((unsigned char *)object)[0x90]](object);
}

void fn_800F04C4(void *object)
{
    ((unsigned char *)object)[0x90]++;
}

void fn_800F04D4(void *object)
{
    extern unsigned char lbl_802C6280[];
    unsigned char *player = lbl_802C6280;
    unsigned char *linked = *(unsigned char **)((unsigned char *)object + 0x808);
    unsigned char *work = player + 0x584;

    if (((unsigned char *)object)[0x95] == 1 && linked != 0) {
        if ((*(unsigned int *)(linked + 0x8c) & 1) && linked[0x94] == 0x20) {
            float value = *(float *)((unsigned char *)object + 0x68) +
                *(float *)(linked + 0x18c) + *(float *)(work + 0x1c);
            if (*(float *)(player + 0x68) < value) {
                *(float *)(player + 0x68) = value;
                *(float *)(player + 0x264) = value;
            }
        } else {
            ((unsigned char *)object)[0x95] = 0;
        }
    }
}

void fn_800F0548(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0554(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0560(void *object)
{
    extern void (*lbl_802256F4[])(void *);
    lbl_802256F4[((unsigned char *)object)[0x90]](object);
}

void fn_800F0598(void *object)
{
    *(float *)((unsigned char *)object + 0xAC) = 0.0f;
    *(float *)((unsigned char *)object + 0xB0) = 0.0f;
    ((unsigned char *)object)[0x90]++;
}

void fn_800F05B8(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8019D630(void);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_8012A78C(int *);
    typedef struct { float x, y, z; } Vector;
    typedef struct { float values[3]; } Scales;
    typedef struct { int values[10]; } Codes;
    extern const Scales lbl_802026C4;
    extern const Codes lbl_802026D0;
    extern const float lbl_802026F8[], lbl_802026FC[],
        lbl_80202704[], lbl_80202708[], lbl_8020270C[], lbl_80202710[],
        lbl_80202714[], lbl_80202720[], lbl_80202724[];
    unsigned char *p = object;
    unsigned char *effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    Vector position;
    Scales scales = lbl_802026C4;
    Codes codes = lbl_802026D0;
    float matrix[12];
    Vector velocity;
    Vector rotation;
    float ratio;

    if (*(unsigned int *)(p + 0x804) & 0x40000000)
        *(float *)(p + 0xb0) -= step * lbl_802026F8[0];
    else
        *(float *)(p + 0xb0) += step * lbl_802026F8[0];
    if (*(float *)(p + 0xb0) > lbl_802026FC[0])
        *(float *)(p + 0xb0) = lbl_802026FC[0];
    if (*(float *)(p + 0xb0) < 0.0f)
        *(float *)(p + 0xb0) = 0.0f;
    ratio = *(float *)(p + 0xb0) / lbl_802026FC[0];
    *(float *)(p + 0x70) += *(float *)(p + 0xb0) * lbl_80202704[0] / lbl_80202708[0] * step;
    if (*(float *)(p + 0xb0) >= lbl_8020270C[0]) {
        *(float *)(p + 0xac) += step;
        if (*(float *)(p + 0xac) >= lbl_80202710[0] - ratio * lbl_80202710[0] + lbl_80202714[0]) {
            *(float *)(p + 0xac) = 0.0f;
            position.x = *(float *)(p + 0x19c) + (signed char)((signed char)fn_8019D630() % 100);
            position.y = *(float *)(p + 0x1a0) + 0.0f;
            position.z = *(float *)(p + 0x1a4) + (signed char)((signed char)fn_8019D630() % 100);
            effect = fn_800C513C(codes.values[(unsigned char)((unsigned int)fn_8019D630() % 5)], 0x20, &position);
            if (effect != 0) {
                float lifetime = (unsigned char)((unsigned int)fn_8019D630() % 5) + 5;
                fn_800C52FC(effect, 0, 0x80, 0x10, lbl_80202720[0], 0, lifetime, 0.0f, scales.values[p[0x95]]);
                rotation = *(Vector *)(p + 0x6c);
                fn_800F89C4(matrix, &rotation);
                velocity.x = 0.0f;
                velocity.y = step * lbl_80202724[0] * ratio;
                velocity.z = 0.0f;
                fn_801C8A50(matrix, (float *)&velocity, (float *)(effect + 0x58));
                if (fn_8019D630() & 1)
                    *(unsigned int *)(effect + 0xd0) |= 4;
            }
        }
    } else {
        fn_8012A78C((int *)(p + 0x848));
        fn_8012A78C((int *)(p + 0x84c));
    }
}

void fn_800F096C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0978(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0984(void *object)
{
    extern void (*lbl_80225704[])(void *);
    lbl_80225704[((unsigned char *)object)[0x90]](object);
}

void fn_800F09BC(void *object) {
    ++((unsigned char *)object)[0x90];
}

void fn_800F09CC(void *object)
{
    extern void fn_801C86F8(void *, float, float, float);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C83C4(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    typedef struct { float x, y, z; } Position;
    struct Player { unsigned char pad[0x19c]; Position position; };
    float vector[3];
    float first[12], rotation[12], second[12];
    unsigned char *p = object;
    float *direction;

    *(unsigned int *)(p + 0x178) |= 0x42;
    fn_801C86F8(first, -0.5f, -0.5f, 0.0f);
    fn_801C85D8(rotation, 'y', 3.1415927f);
    fn_801C86F8(second, 0.5f, 0.5f, 0.0f);
    fn_801C83C4(rotation, first, (float *)(p + 0x27c));
    fn_801C83C4(second, (float *)(p + 0x27c), (float *)(p + 0x27c));
    direction = (float *)(lbl_803381B0 + 0x1b74);
    *(float *)(p + 0x70) = 3.1415927f;
    *(Position *)(p + 0x60) = ((struct Player *)lbl_802C6280)->position;
    fn_801C8CA8(direction, vector, 10.0f);
    fn_801C8C60((float *)(p + 0x60), vector, (float *)(p + 0x60));
}

void fn_800F0AD0(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0ADC(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0AE8(void *object)
{
    extern void (*lbl_80225714[])(void *);
    lbl_80225714[((unsigned char *)object)[0x90]](object);
}

void fn_800F0B20(void *object) {
    *(unsigned int *)((unsigned char *)object + 0x8c) &= ~4u;
    ++((unsigned char *)object)[0x90];
}

void fn_800F0B3C(void *object)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020273C[];
    unsigned char *p = object;
    unsigned char *player = lbl_802C6280;
    unsigned char *context;
    unsigned char *actor;

    if (*(int *)(p + 0x804) == 0)
        *(void **)(lbl_803381B0 + 0x1dcc) = object;
    *(float *)(p + 0x64) = *(float *)(player + 0x64);
    p[0x794] = player[0x794];
    context = lbl_803381B0;
    if (*(unsigned short *)(context + 0x52430) != 0)
        return;
    if (*(int *)(context + 0xa7c) < 0)
        return;
    if (*(unsigned int *)(context + 0xa70) & 0x08000000)
        return;
    if (*(unsigned int *)(context + 0x120) & 0x40000000)
        return;
    *(float *)(p + 0x68) += lbl_8020273C[0];
    *(float *)(player + 0x68) += lbl_8020273C[0];
    for (actor = *(unsigned char **)(context + 4);
         actor < *(unsigned char **)(context + 4) + *(int *)(context + 0x38) * 0x1270;
         actor += 0x1270) {
        if ((*(unsigned int *)(actor + 0x8c) & 3) == 3 && actor[0x94] == 0xae)
            *(float *)(actor + 0x68) += lbl_8020273C[0];
    }
}

void fn_800F0C24(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0C30(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0C3C(void *object)
{
    extern void (*lbl_80225794[])(void *);
    lbl_80225794[((unsigned char *)object)[0x90]](object);
}

void fn_800F0C74(void *object)
{
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_80225724[];
    fn_800DD9A0(object, lbl_80225724);
    *(unsigned int *)((unsigned char *)object + 0x8c) &= ~4u;
    *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x10000;
    *(float *)((unsigned char *)object + 0x2e8) = 100.0f;
    ++((unsigned char *)object)[0x90];
    *(short *)((unsigned char *)object + 0x9c) = 0;
}

void fn_800F0CD8(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6A14[];
    void *player = *(void **)(lbl_803381B0 + 0x1dcc);

    ((unsigned char *)object)[0x794] = lbl_802C6A14[0];
    if (((unsigned char *)object)[0x95] == 0) {
        *(float *)((unsigned char *)object + 0x68) =
            *(float *)((unsigned char *)player + 0x68) + 650.0f;
    }
    if (((unsigned char *)object)[0x95] == 1) {
        *(float *)((unsigned char *)object + 0x68) =
            *(float *)((unsigned char *)player + 0x68) - 500.0f;
    }
}

void fn_800F0D30(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0D3C(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0D48(void *object)
{
    extern void (*lbl_802257A4[])(void *);
    lbl_802257A4[((unsigned char *)object)[0x90]](object);
}

void fn_800F0D80(void *object)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_8019D630(void);
    unsigned char *p = object;
    unsigned char *effect;

    effect = fn_800C503C(0x2c7, 4, *(void **)(p + 0x84), 0);
    *(void **)(p + 0x7e4) = effect;
    if (effect != 0) {
        *(float *)(effect + 0x44) -= 200.0f;
        *(short *)(effect + 0xd4) = -1;
        *(float *)(effect + 0x98) = 2.5f;
    }
    *(float *)(p + 0xa8) = (unsigned char)((unsigned int)fn_8019D630() % 3) + 3;
    ++p[0x90];
}

void fn_800F0E4C(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern double func_801B527C(double);
    extern int fn_8019D630(void);
    unsigned char *p = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float movement = (float)(func_801B527C(*(float *)(p + 0xa4) * 3.1415927f / 180.0f) * (double)3.1415927f / 180.0);
    *(float *)(p + 0x6c) += movement * step;
    *(float *)(p + 0xa4) += *(float *)(p + 0xa8) * step;
    if (*(float *)(p + 0xa4) >= 360.0f) {
        *(float *)(p + 0xa4) -= 360.0f;
        *(float *)(p + 0xa8) = (unsigned char)((unsigned int)fn_8019D630() % 3) + 3.0f;
    }
}

void fn_800F0F54(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0F60(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0F6C(void *object)
{
    extern void (*lbl_802257B4[])(void *);
    lbl_802257B4[((unsigned char *)object)[0x90]](object);
}

void fn_800F0FA4(void *object)
{
    extern void fn_800FE8C0(void *, int, int);
    *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x700;
    *(float *)((unsigned char *)object + 0x78) = 1.3f;
    *(float *)((unsigned char *)object + 0x7c) = 1.3f;
    *(float *)((unsigned char *)object + 0x80) = 1.3f;
    fn_800FE8C0(object, 1, 0);
}

void fn_800F0FF0(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_80202794[], lbl_80202798[], lbl_8020279C[];
    unsigned char *p = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *linked = *(unsigned char **)(p + 0x250);
    if (linked == 0) {
        fn_800FE8C0(p, 2, 0);
    } else {
        int kind = *(int *)(linked + 0x90) & (int)0xffff0000;
        if (kind == 0x01230000) {
            if (linked[0x92] > 9)
                fn_800FE8C0(p, 2, 0);
        } else {
            if (linked[0x92] > 3)
                fn_800FE8C0(p, 2, 0);
            else if (kind != 0x011c0000 && kind != 0x011d0000)
                fn_800FE8C0(p, 2, 0);
        }
    }
    *(float *)(p + 0x6c) += *(float *)(p + 0xa4) * step;
    while (*(float *)(p + 0x6c) >= lbl_80202794[0])
        *(float *)(p + 0x6c) -= lbl_80202798[0];
    while (*(float *)(p + 0x6c) <= lbl_8020279C[0])
        *(float *)(p + 0x6c) += lbl_80202798[0];
}

extern void fn_8019C7CC(void *object);

void fn_800F1120(void *object) {
    fn_8019C7CC(object);
}

void fn_800F1140(void *object)
{
    extern void (*lbl_802257C0[])(void *);
    lbl_802257C0[((unsigned char *)object)[0x90]](object);
}

void fn_800F1178(void *object)
{
    typedef struct {
        unsigned char pad0[0x64];
        float position_x;
        unsigned char pad68[0x24];
        unsigned int flags;
        unsigned char state;
        unsigned char pad91[4];
        unsigned char subtype;
        unsigned char pad96[0xe2];
        unsigned int flags178;
        unsigned char pad17c[0xfb];
        unsigned char field277;
        unsigned char pad278[0x50];
        unsigned short field2c8;
    } Object;
    Object *obj = object;
    extern unsigned char *lbl_803381B0;
    if (obj->subtype == 1) {
        obj->field277 = 0xc0;
        obj->flags |= 0x10;
        *(float *)(lbl_803381B0 + 0x52424) = obj->position_x;
        obj->field2c8 = 0x414;
        obj->flags |= 0x40;
        obj->flags178 |= 1;
    }
    obj->state++;
}

void fn_800F11D8(void *object)
{
    extern void fn_801A7E7C(void *object, int, int, int, int, int);
    fn_801A7E7C(object, 0x10, 2, 4, 0x18, 0x10);
}

void fn_800F120C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1218(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1224(void *object)
{
    extern void (*lbl_802257D0[])(void *);
    lbl_802257D0[((unsigned char *)object)[0x90]](object);
}

void fn_800F125C(void *object)
{
    *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x10;
    *(unsigned int *)((unsigned char *)object + 0x178) |= 1;
    if (((unsigned char *)object)[0x95] == 0) {
        ((unsigned char *)object)[0x277] = 0x40;
        *(unsigned short *)((unsigned char *)object + 0x2c8) = 0x412;
    } else {
        ((unsigned char *)object)[0x277] = 0x60;
        *(unsigned short *)((unsigned char *)object + 0x2c8) = 0x413;
    }
    ((unsigned char *)object)[0x90]++;
}

void fn_800F12AC(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801C86F8(void *matrix, float x, float y, float z);
    unsigned char *p = object;
    float speed = *(float *)(lbl_803381B0 + 0x52484);

    *(unsigned int *)(p + 0x178) |= 0x10;
    *(unsigned int *)(p + 0x8c) |= 0x40;
    if (p[0x95] == 0) {
        *(float *)(p + 0xa4) += speed * 0.001f;
    } else {
        *(float *)(p + 0xa4) -= speed * 0.0004f;
        *(float *)(p + 0x70) = 3.1415927f;
    }
    if (*(float *)(p + 0xa4) > 1.0f)
        *(float *)(p + 0xa4) = 0.0f;
    fn_801C86F8(p + 0x27c, *(float *)(p + 0xa4), 0.0f, 1.0f);
}

void fn_800F1368(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1374(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1380(void *object)
{
    extern void (*lbl_802257E0[])(void *);
    lbl_802257E0[((unsigned char *)object)[0x90]](object);
}

void fn_800F13B8(void *object)
{
    extern void fn_800FE8C0(void *, int, int);
    *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x700;
    if (((unsigned char *)object)[0x95] == 1) {
        *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x10;
        ((unsigned char *)object)[0x277] = 0x40;
    }
    fn_800FE8C0(object, 1, 0);
}

void fn_800F1408(void *object)
{
    typedef struct { unsigned char data[0x38]; } Effect;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802257EC[], lbl_802258CC[];
    extern const float lbl_802027D0[], lbl_802027D4[], lbl_802027D8[];
    extern const float lbl_802027DC[], lbl_802027E0[], lbl_802027E4[], lbl_802027E8[];
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *p = object;
    unsigned char *linked = *(unsigned char **)(p + 0x250);
    float frame = (unsigned int)*(float *)(linked + 0xf4);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    Effect *effect;

    if (p[0x95] == 1) {
        if (p[0x277] < lbl_802027D0[0])
            p[0x277] = (int)(p[0x277] + lbl_802027D4[0]);
        if (p[0x277] > lbl_802027D0[0])
            p[0x277] = 0x80;
        *(float *)(p + 0xa4) += step;
        if (*(float *)(p + 0xa4) >= lbl_802027D8[0])
            fn_800FE8C0(p, 2, 0);
    } else if (linked[0x7d0] == 0 || linked == 0) {
        if (linked[0x91] == 8)
            fn_8019C7CC(p);
        else
            fn_800FE8C0(p, 2, 0);
    } else if (linked[0x90] == 1 && linked[0x796] == 0) {
        if (linked[0x91] == 3) {
            linked[0x796] = p[0x796];
            p[0x796] = 0;
            if (frame >= lbl_802027DC[0] && frame <= lbl_802027E0[0]) {
                effect = (Effect *)lbl_802257EC;
                do {
                    unsigned char *spawned = fn_800DD9A0(p, effect);
                    if (lbl_803381B0[0xc8c] == 5 && spawned != 0)
                        spawned[0x3f] <<= 1;
                    ++effect;
                } while (effect <= (Effect *)(lbl_802257EC + 0xa8));
            }
        } else if (linked[0x91] == 5) {
            linked[0x796] = p[0x796];
            p[0x796] = 0;
            if (frame >= lbl_802027E4[0] && frame <= lbl_802027E8[0]) {
                effect = (Effect *)lbl_802258CC;
                do {
                    unsigned char *spawned = fn_800DD9A0(p, effect);
                    if (lbl_803381B0[0xc8c] == 5 && spawned != 0)
                        spawned[0x3f] <<= 1;
                    ++effect;
                } while (effect <= (Effect *)(lbl_802258CC + 0x118));
            }
        }
    }
}

void fn_800F16B8(void *object)
{
    typedef struct
    {
        float x;
        float y;
        float z;
    } Vector;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_800C503C(int, int, void *, int);
    extern void *fn_8019D610(void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8019D630(void);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *p = object;
    unsigned char *player = lbl_802C6280;
    unsigned char *linked = *((unsigned char **) (p + 0x250));
    unsigned char *effect;
    unsigned char *joint;
    unsigned int i;
    float matrix[12];
    Vector position;
    Vector rotation;
    /* Unsigned-word conversion through the original big-endian double layout.
          Volatile preserves the low-word/high-word store order. */
    volatile union
    {
        double value;
        unsigned int word[2];
    } conversion;
    if (p[0x95] == 1)
    {
        p[0x277] -= 8;
        if (p[0x277] < 8)
        {
            fn_8019C7CC(p);
        }
    }
    else
    {
        *((short *) (lbl_803381B0 + 0x5246e)) = 1000;
        fn_80129E1C(p, 0, 0);
        if (linked != 0)
        {
            register float constant28 = -50.0f;
            register float constant31 = 0.0f;
            register float constant25 = 180.0f;
            register double bias asm("fr29") = 4503599627370496.0;
            register float constant19 asm("fr19") = 2.0f;
            register float constant18 asm("fr18") = 0.17578125f;
            register float constant30 asm("fr30") = 7.91015625f;
            register float constant21 asm("fr21") = 3.0f;
            register float constant20 asm("fr20") = 0.263671875f;
            register float constant22 asm("fr22") = 0.3515625f;
            register float constant26 asm("fr26") = 377487360.0f;
            register float constant23 asm("fr23") = 12.0f;
            register float constant24 asm("fr24") = 8.7890625f;
            for (i = 0; i < 5; ++i)
            {
                float *rotation_ptr = (float *)&rotation;
                float *position_ptr = (float *)&position;
                register unsigned int high_word = 0x43300000;
                /* ProDG scheduling markers: 48 retain the original fourteen FPR
                      preloads; 47 additionally hoists a case-local constant. These empty
                      statements emit no instructions. */
                asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
                asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
                asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
                asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
                asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
                asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
                effect = fn_800C503C(i + 0x249, 2, *((void **) (linked + 0x84)), 6);
                if (effect != 0)
                {
                    switch (i)
                    {
                        case 0:
                            joint = fn_8019D610(*((void **) (linked + 0x84)), 6);
                            position.x = constant28;
                            position.y = constant31;
                            position.z = constant25;
                            rotation = *((Vector *) (joint + 0x6c));
                            fn_800F89C4(matrix, rotation_ptr);
                            fn_801C8A50(matrix, position_ptr, position_ptr);
                            fn_801C8C60((float *) (effect + 0x40), position_ptr, (float *) (effect + 0x40));
                            *((float *) (effect + 0x5c)) = constant23;
                            *((float *) (effect + 0x7c)) = constant24;
                            *((float *) (effect + 0x88)) = constant18;
                            break;

                        case 1:
                            joint = fn_8019D610(*((void **) (linked + 0x84)), 6);
                            position.x = constant28;
                            position.y = constant31;
                            position.z = 50.0f;
                            rotation = *((Vector *) (joint + 0x6c));
                            fn_800F89C4(matrix, rotation_ptr);
                            fn_801C8A50(matrix, position_ptr, position_ptr);
                            fn_801C8C60((float *) (effect + 0x40), position_ptr, (float *) (effect + 0x40));
                            *((float *) (effect + 0x7c)) = constant30;
                            *((float *) (effect + 0x88)) = constant20;
                            *((float *) (effect + 0x5c)) = 6.0f;
                            break;

                        case 2:
                            joint = fn_8019D610(*((void **) (linked + 0x84)), 6);
                            position.x = constant28;
                            position.y = constant31;
                            position.z = constant25;
                            rotation = *((Vector *) (joint + 0x6c));
                            fn_800F89C4(matrix, rotation_ptr);
                            fn_801C8A50(matrix, position_ptr, position_ptr);
                            fn_801C8C60((float *) (effect + 0x40), position_ptr, (float *) (effect + 0x40));
                            *((float *) (effect + 0x7c)) = constant30;
                            *((float *) (effect + 0x88)) = constant22;
                            *((float *) (effect + 0x5c)) = 10.0f;
                            break;

                        case 3: {
                            float saved_constant = constant26;
                            joint = fn_8019D610(*((void **) (linked + 0x84)), 6);
                            position.x = -10.0f;
                            position.y = constant31;
                            position.z = -100.0f;
                            rotation = *((Vector *) (joint + 0x6c));
                            fn_800F89C4(matrix, rotation_ptr);
                            fn_801C8A50(matrix, position_ptr, position_ptr);
                            fn_801C8C60((float *) (effect + 0x40), position_ptr, (float *) (effect + 0x40));
                            *((float *) (effect + 0x5c)) = constant19;
                            *((float *) (effect + 0x7c)) = constant30;
                            *((float *) (effect + 0x88)) = saved_constant;
                            break;
                        }

                        case 4: {
                            float saved_constant = constant26;
                            joint = fn_8019D610(*((void **) (linked + 0x84)), 6);
                            position.x = -10.0f;
                            position.y = constant31;
                            position.z = -80.0f;
                            *((float *) (effect + 0x5c)) = 8.0f;
                            rotation = *((Vector *) (joint + 0x6c));
                            fn_800F89C4(matrix, rotation_ptr);
                            fn_801C8A50(matrix, position_ptr, position_ptr);
                            fn_801C8C60((float *) (effect + 0x40), position_ptr, (float *) (effect + 0x40));
                            *((float *) (effect + 0x7c)) = constant30;
                            *((float *) (effect + 0x88)) = saved_constant;
                            break;
                        }

                    }

                    *((float *) (effect + 0xc4)) = 0.97f;
                    *((float *) (effect + 0x70)) = -1.3f;
                    *((float *) (effect + 0x98)) = 1.6f;
                    if ((*((float *) (player + 0x68))) >= (*((float *) (p + 0x68))))
                    {
                        register unsigned int random_product = (i * (((unsigned int) fn_8019D630()) % 4));
                        /* Keep the product before the branch-local -3.0f preload. */
                        asm("");
                        {
                            register float negative_three asm("fr13") = -3.0f;
                            register double converted;
                            conversion.word[1] = random_product;
                            conversion.word[0] = high_word;
                            converted = conversion.value;
                            *((float *) (effect + 0x60)) = negative_three - (float)(converted - bias);
                        }
                    }
                    else
                    {
                        register unsigned int random_product = (i * (((unsigned int) fn_8019D630()) % 4));
                        register double converted;
                        conversion.word[1] = random_product;
                        conversion.word[0] = high_word;
                        converted = conversion.value;
                        *((float *) (effect + 0x60)) = (float)(converted - bias) + constant21;
                    }
                    *((float *) (effect + 0x60)) *= 1.5f;
                }
            }

        }
        fn_8019C7CC(p);
    }
}

void fn_800F1BA8(void *object)
{
    extern void (*lbl_80225A1C[])(void *);
    lbl_80225A1C[((unsigned char *)object)[0x90]](object);
}

void fn_800F1BE0(void *object)
{
    *(float *)((unsigned char *)object + 0xA4) = 0.0f;
    ((unsigned char *)object)[0x90]++;
}

void fn_800F1BFC(void *object)
{
    extern unsigned char *lbl_803381B0;
    *(float *)((unsigned char *)object + 0x74) +=
        *(float *)(lbl_803381B0 + 0x52478) * 0.06981317f;
}

void fn_800F1C20(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1C2C(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1C38(void *object)
{
    extern void (*lbl_80225A2C[])(void *);
    lbl_80225A2C[((unsigned char *)object)[0x90]](object);
}

void fn_800F1C70(void *object)
{
    ((unsigned char *)object)[0x90]++;
}

void fn_800F1C80(void *object)
{
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    extern void fn_801C86F8(void *matrix, float x, float y, float z);
    extern const float lbl_80202860[], lbl_80202864[], lbl_80202868[];
    unsigned char *p = object;

    fn_801A7E7C(object, 0x10, 2, 4, 0x18, 0x10);
    *(unsigned int *)(p + 0x178) |= 0x10;
    *(unsigned int *)(p + 0x8c) |= 0x40;
    *(float *)(p + 0xa4) += lbl_80202860[0];
    if (*(float *)(p + 0xa4) > lbl_80202864[0])
        *(float *)(p + 0xa4) = lbl_80202868[0];
    fn_801C86F8(p + 0x27c, -*(float *)(p + 0xa4), lbl_80202868[0], lbl_80202864[0]);
}

void fn_800F1D20(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1D2C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1D38(void *object)
{
    extern void (*lbl_80225A3C[])(void *);
    lbl_80225A3C[((unsigned char *)object)[0x90]](object);
}

void fn_800F1D70(void *object)
{
    extern unsigned char *lbl_803381B0;
    *(float *)(lbl_803381B0 + 0x52424) = *(float *)((unsigned char *)object + 0x64);
    ((unsigned char *)object)[0x90]++;
}

void fn_800F1D90(void *object)
{
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    fn_801A7E7C(object, 4, 2, 2, 10, 10);
}

void fn_800F1DC4(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1DD0(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1DDC(void *object) {
    extern void (*lbl_80225A4C[])(void *);
    lbl_80225A4C[((unsigned char *)object)[0x90]](object);
}

void fn_800F1E14(void *object)
{
    typedef struct { float x, y, z; } Vector;
    unsigned char *bytes = object;

    if (bytes[0x94] == 0x73) {
        *(short *)(bytes + 0x9e) = 1;
    } else {
        *(short *)(bytes + 0xa0) = 1;
    }
    *(Vector *)(bytes + 0x7ac) = *(Vector *)(bytes + 0x60);
    bytes[0x90] = 1;
    (*(unsigned char **)(bytes + 0x304))[5] = 1;
}

void fn_800F1E68(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020286C[], lbl_80202870[], lbl_80202874[];
    extern const float lbl_80202878[], lbl_8020287C[], lbl_80202880[];
    extern int fn_80129D10(int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_800F206C(void *);
    extern void fn_800F2104(void *);
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern void fn_80005108(int, int);
    unsigned char *p = object;
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    int active = 0;

    if (*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x40000000) {
        *(short *)(p + 0x9e) = 0;
        if (*(float *)(p + 0x64) > *(float *)(p + 0x7b0) + lbl_8020286C[0]) {
            if (*(short *)(p + 0x9c) == 0) {
                fn_80129D10(1, 0x1e);
                *(short *)(p + 0x9c) = 1;
            }
        } else {
            fn_80005378(2, 2, lbl_80202870[0]);
            *(float *)(p + 0x64) += step + step;
        }
        active = 0;
    } else if (*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x10000000) {
        *(short *)(p + 0x9c) = 0;
        if (*(float *)(p + 0x64) <= *(float *)(p + 0x7b0)) {
            if (*(short *)(p + 0x9e) == 0) {
                fn_800F206C(p);
                fn_80005378(2, 0xf, lbl_80202874[0]);
                fn_80129D10(1, 0x1d);
                *(short *)(p + 0x9e) = 1;
            }
        } else {
            *(float *)(p + 0x64) -= step * lbl_80202878[0];
        }
        active = 0;
    }
    if (active != 0) {
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000)) {
            if (*(float *)(player + 0x2ec) == lbl_8020287C[0] &&
                !(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)) {
                fn_80003480();
                fn_800050EC(0, 2, 1);
                *(float *)(lbl_803381B0 + 0x1b10) = lbl_80202880[0];
                *(short *)(p + 0xa2) = 1;
            } else if (*(short *)(p + 0xa2) != 0) {
                fn_80003480();
                fn_80005108(0, 1);
                *(short *)(p + 0xa2) = 0;
            }
        }
    } else if (*(short *)(p + 0xa2) != 0) {
        fn_80003480();
        fn_80005108(0, 1);
        *(short *)(p + 0xa2) = 0;
    }
    fn_800F2104(p);
}

void fn_800F2054(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F2060(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F206C(void *object)
{
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800C513C(int, int, void *);
    extern const float lbl_80202884[], lbl_80202888[], lbl_8020288C[];
    void *matrix = fn_8019D610(*(void **)((unsigned char *)object + 0x84), 0);
    float position[3];
    void *effect;

    position[0] = *(float *)((unsigned char *)matrix + 0x60);
    position[1] = *(float *)((unsigned char *)matrix + 0x64) - lbl_80202884[0];
    position[2] = *(float *)((unsigned char *)matrix + 0x68) - lbl_80202888[0];
    fn_801C8A50((float *)matrix, position, position);
    effect = fn_800C513C(0x204, 1, position);
    if (effect) {
        *(unsigned int *)((unsigned char *)effect + 0xd0) |= 0x2000;
        *(float *)((unsigned char *)effect + 0x9c) = lbl_8020288C[0];
    }
}

void fn_800F2104(void *object)
{
    extern void *fn_8009F844(int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129D10(int, int);
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80202890[], lbl_80202894[], lbl_80202898[];
    struct Context {
        unsigned char pad[0xa90];
        unsigned int flags;
    };
    unsigned char *p = object;
    unsigned char *player = lbl_802C6280;
    unsigned char *first = fn_8009F844(0x8f);
    int mode = 0;
    unsigned char *second = fn_8009F844(0x80);

    if (second != 0 && *(int *)(second + 0xa14) < 0) {
        if (first != 0 && first[0x91] == 2)
            first[0x91] = 0;
        return;
    }
    if (first != 0) {
        if (*(int *)(player + 0x30c) == *(int *)(first + 0x304) &&
            *(float *)(player + 0x64) == *(float *)(player + 0x2d4))
            mode = 1;
        if (second != 0 && *(int *)(second + 0x30c) == *(int *)(first + 0x304) &&
            *(float *)(second + 0x64) == *(float *)(second + 0x2d4) + lbl_80202890[0])
            mode = 2;
        if (mode != 0) {
            ((struct Context *)lbl_803381B0)->flags =
                (((struct Context *)lbl_803381B0)->flags | 0xc0000000u) & ~0x30000000u;
            if (*(short *)(p + 0xa0) == 0) {
                if (mode == 2) {
                    float difference = *(float *)(player + 0x18c) - *(float *)(first + 0x18c);
                    if ((difference < lbl_80202894[0] ? -difference : difference) > lbl_80202898[0]) {
                        if (second != 0) {
                            ((struct Context *)lbl_803381B0)->flags |= 0x100000;
                            if (*(int *)(second + 0x30c) == *(int *)(first + 0x304)) {
                                *(unsigned int *)(second + 0xa14) |= 0x80000000u;
                                *(unsigned int *)(second + 0x8c) =
                                    (*(unsigned int *)(second + 0x8c) | 0x10000) & ~0x1000u;
                                second[0x7e7] = *(int *)(second + 0x7e8) = 0;
                                *(float *)(second + 0x7ec) = lbl_80202894[0];
                                *(short *)(p + 0xa0) = 1;
                            }
                        }
                    }
                } else if (mode == 1) {
                    if (!(*(unsigned int *)(lbl_803381B0 + 0x114) & 0x80000))
                        ((struct Context *)lbl_803381B0)->flags |= 0x200000;
                }
                fn_800FE8C0(first, 1, 1);
                fn_80129D10(1, 0x1b);
                fn_80129D10(1, 0x1c);
                *(short *)(p + 0xa0) = 1;
            }
            ((struct Context *)lbl_803381B0)->flags |= 0x400000;
        } else {
            ((struct Context *)lbl_803381B0)->flags &= ~0x400000u;
            if (*(short *)(p + 0xa0) != 0) {
                fn_800FE8C0(first, 1, 3);
                *(short *)(p + 0xa0) = 0;
            }
            ((struct Context *)lbl_803381B0)->flags =
                (((struct Context *)lbl_803381B0)->flags & ~0xc0000000u) | 0x30000000;
        }
        if (first[0x91] == 2)
            first[0x91] = 0;
    }
}

void fn_800F236C(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_803381F0;
    extern void (*lbl_80225A5C[])(void *);
    lbl_803381F0 = *(float *)(lbl_803381B0 + 0x52484);
    lbl_80225A5C[((unsigned char *)object)[0x90]](object);
}

void fn_800F23B8(void *object)
{
    *(float *)((unsigned char *)object + 0xB0) = 60.0f;
    ((unsigned char *)object)[0x90]++;
}

void fn_800F23D4(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern float lbl_802C641C[], lbl_802C6420[];
    extern const float lbl_802028A0[], lbl_802028A4[], lbl_802028A8[], lbl_802028AC[];
    typedef struct { float x, y, z; } Position;
    unsigned char *p = object;
    unsigned char *effect;
    unsigned char *work;
    Position position;
    int code;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if (p[0x95] == 1 && *(float *)(p + 0x64) < *(float *)(lbl_803381B0 + 0x52424))
        return;
    if (func_801B5900(fn_800E90EC(lbl_802C641C, p + 0x19c)) > lbl_802028A0[0])
        return;
    if (func_801B5900(lbl_802C6420[0] - *(float *)(p + 0x1a0)) > lbl_802028A4[0])
        return;
    *(float *)(p + 0xa4) += step;
    if (*(float *)(p + 0xa4) > *(float *)(p + 0xb0)) {
        position.x = *(float *)(p + 0x19c);
        position.y = *(float *)(p + 0x1a0);
        position.z = *(float *)(p + 0x1a4);
        *(float *)(p + 0xa4) = lbl_802028A8[0];
        code = 0x29d;
        if (p[0x95] == 3)
            code = 0x332;
        effect = fn_800C513C(code, 0x29, &position);
        if (effect) {
            work = effect + 0x114;
            fn_800C52FC(effect, 0, 0xfe, 0x10, lbl_802028AC[0], 0, lbl_802028AC[0], lbl_802028A8[0], lbl_802028A8[0]);
            if (p[0x95] == 0)
                effect[0xca] = 0;
            if (p[0x95] == 1)
                effect[0xca] = 1;
            if (p[0x95] == 2) {
                effect[0xca] = 2;
                *(unsigned short *)(work + 0x14) = *(unsigned short *)(p + 0xa2);
            }
            if (p[0x95] == 3)
                effect[0xca] = 3;
        }
    }
}

void fn_800F2550(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F255C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F2568(void *object)
{
    extern void (*lbl_80225A6C[])(void *);
    extern void fn_801C8398(void *);

    lbl_80225A6C[((unsigned char *)object)[0x90]](object);
    fn_801C8398((unsigned char *)object + 0x220);
    *(float *)((unsigned char *)object + 0x22c) = *(float *)((unsigned char *)object + 0xc);
    *(float *)((unsigned char *)object + 0x23c) = *(float *)((unsigned char *)object + 0x1c);
    *(float *)((unsigned char *)object + 0x24c) = *(float *)((unsigned char *)object + 0x2c);
}

void fn_800F25CC(void *object)
{
    *(void **)(*(unsigned char **)((unsigned char *)object + 0x304) + 0xc) =
        (unsigned char *)object + 0x220;
    ++((unsigned char *)object)[0x90];
}

void fn_800F25E8(void* object)
{
}

void fn_800F25EC(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F25F8(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F2604(void *object)
{
    extern void (*lbl_80225A7C[])(void *);
    lbl_80225A7C[((unsigned char *)object)[0x90]](object);
}

void fn_800F263C(void *object)
{
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800F2DC4(void *);
    unsigned char *bytes = object;

    *(unsigned int *)(bytes + 0x8c) |= 0x700;
    *(unsigned int *)(bytes + 0x8c) &= ~0x9000u;
    if (bytes[0x95] == 1) {
        fn_800FE8C0(object, 1, 2);
    } else {
        fn_800F2DC4(object);
        *(short *)(bytes + 0xa2) = 0xff;
        fn_800FE8C0(object, 1, 0);
    }
}

void fn_800F26B8(void *object)
{
    extern void (*lbl_80225A88[])(void *);
    lbl_80225A88[((unsigned char *)object)[0x91]](object);
}

void fn_800F26F0(void *object)
{
    typedef struct { float x, y, z; } Vector;
    typedef struct { unsigned char data[0x38]; } Effect;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_80225A94[];
    extern const float lbl_802028B0[], lbl_802028B4[], lbl_802028B8[];
    extern const float lbl_802028BC[], lbl_802028C0[], lbl_802028C4[];
    extern const float lbl_802028C8[], lbl_802028CC[], lbl_802028D0[];
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E9124(float *, float *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800F2DC4(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    Vector movement, angle;
    float matrix[12];
    Vector rotation;
    unsigned char *p = object;
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    Effect *effect;

    *(float *)(p + 0x6c) += *(float *)(p + 0x7b8) * step;
    while (*(float *)(p + 0x6c) >= lbl_802028B0[0])
        *(float *)(p + 0x6c) -= lbl_802028B4[0];
    while (*(float *)(p + 0x6c) <= lbl_802028B8[0])
        *(float *)(p + 0x6c) += lbl_802028B4[0];
    *(float *)(p + 0xac) += step;
    if (*(float *)(p + 0xac) >= lbl_802028BC[0]) {
        fn_80129E1C(p, 1, 0);
        *(float *)(p + 0xac) = lbl_802028C0[0];
    }
    movement.x = lbl_802028C0[0];
    movement.y = lbl_802028C0[0];
    if (lbl_803381B0[0xc8c] == 5)
        movement.z = lbl_802028C4[0];
    else
        movement.z = lbl_802028C8[0];
    angle.x = *(float *)(p + 0x7ac);
    angle.y = lbl_802028C0[0];
    angle.z = lbl_802028C0[0];
    rotation = angle;
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
    *(float *)(p + 0x60) += movement.x * step;
    *(float *)(p + 0x64) += movement.y * step;
    *(float *)(p + 0x68) += movement.z * step;
    movement.x = lbl_802028C0[0];
    movement.y = lbl_802028C0[0];
    movement.z = lbl_802028CC[0];
    angle.x = -fn_800E9124((float *)(p + 0x60), (float *)(player + 0x60));
    angle.y = lbl_802028C0[0];
    angle.z = lbl_802028C0[0];
    rotation = angle;
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
    *(float *)(p + 0x60) += movement.x * step;
    *(float *)(p + 0x64) += movement.y * step;
    *(float *)(p + 0x68) += movement.z * step;
    fn_800F2DC4(p);
    *(float *)(p + 0xa4) += step;
    if (*(float *)(p + 0xa4) >= lbl_802028D0[0])
        fn_800FE8C0(p, 1, 1);
    if (p[0x796] != 0) {
        fn_800FE8C0(p, 1, 1);
    } else {
        effect = (Effect *)lbl_80225A94;
        do {
            unsigned char *spawned = fn_800DD9A0(p, effect);
            if (lbl_803381B0[0xc8c] == 5 && spawned != 0)
                spawned[0x3f] <<= 1;
            ++effect;
        } while (effect <= (Effect *)(lbl_80225A94 + 0xa8));
    }
}

void fn_800F29F0(void *object)
{
    typedef struct { float x, y, z; } Vector;
    typedef struct { unsigned char data[0x38]; } Effect;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_802028D4[], lbl_802028D8[], lbl_802028DC[];
    extern const float lbl_802028E0[], lbl_802028E4[], lbl_802028E8[], lbl_802028EC[];
    extern unsigned char lbl_80225A94[];
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800A1CC4(void *, int);
    extern float fn_800E9124(float *, float *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800DD9A0(void *, void *);
    Vector movement, angle, target;
    float matrix[12];
    Vector rotation;
    unsigned char *p = object;
    unsigned char *actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    Effect *effect;

    *(float *)(p + 0x6c) += *(float *)(p + 0x7b8) * step;
    while (*(float *)(p + 0x6c) >= lbl_802028D4[0])
        *(float *)(p + 0x6c) -= lbl_802028D8[0];
    while (*(float *)(p + 0x6c) <= lbl_802028DC[0])
        *(float *)(p + 0x6c) += lbl_802028D8[0];
    *(float *)(p + 0xac) += step;
    if (*(float *)(p + 0xac) >= lbl_802028E0[0]) {
        fn_80129E1C(p, 1, 0);
        *(float *)(p + 0xac) = lbl_802028E4[0];
    }
    if (lbl_803381B0[0xc8c] == 5)
        actor = fn_800A1CC4(0, 0xb3);
    else
        actor = fn_800A1CC4(0, 1);
    if (actor != 0) {
        movement.x = lbl_802028E4[0];
        movement.y = lbl_802028E4[0];
        movement.z = lbl_802028E8[0];
        target.x = *(float *)(actor + 0x60);
        target.y = *(float *)(actor + 0x64) + lbl_802028EC[0];
        target.z = *(float *)(actor + 0x68);
        angle.x = -fn_800E9124((float *)(p + 0x60), (float *)&target);
        angle.y = lbl_802028E4[0];
        angle.z = lbl_802028E4[0];
        rotation = angle;
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
        *(float *)(p + 0x60) += movement.x * step;
        *(float *)(p + 0x64) += movement.y * step;
        *(float *)(p + 0x68) += movement.z * step;
        if (actor[0x7d0] != 0) {
            fn_8019C7CC(p);
        } else {
            effect = (Effect *)lbl_80225A94;
            do {
                unsigned char *spawned = fn_800DD9A0(p, effect);
                if (lbl_803381B0[0xc8c] == 5 && spawned != 0)
                    spawned[0x3f] <<= 1;
                ++effect;
            } while (effect <= (Effect *)(lbl_80225A94 + 0xa8));
        }
    } else {
        fn_8019C7CC(p);
    }
}

void fn_800F2C58(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_802028F0[], lbl_802028F4[], lbl_802028F8[];
    extern const float lbl_802028FC[], lbl_80202900[], lbl_80202904[];
    extern const float lbl_80202908[], lbl_8020290C[], lbl_80202910[];
    unsigned char *p = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    switch (p[0x92]) {
    case 0:
        *(float *)(p + 0xa4) = lbl_802028F0[0];
        *(float *)(p + 0xa8) = lbl_802028F4[0];
        *(float *)(p + 0x6c) = lbl_802028F8[0];
        p[0x92]++;
    case 1:
        *(float *)(p + 0xa8) -= step * lbl_802028FC[0];
        *(float *)(p + 0x64) += *(float *)(p + 0xa8) * step;
        *(float *)(p + 0xa4) -= step;
        if (*(float *)(p + 0xa4) <= lbl_802028F4[0]) {
            *(float *)(p + 0x7ac) = lbl_80202900[0];
            *(float *)(p + 0x7b8) = lbl_80202904[0];
            while (*(float *)(p + 0x6c) >= lbl_80202908[0])
                *(float *)(p + 0x6c) -= lbl_8020290C[0];
            while (*(float *)(p + 0x6c) <= lbl_80202910[0])
                *(float *)(p + 0x6c) += lbl_8020290C[0];
            fn_800FE8C0(p, 1, 1);
        }
        break;
    }
}

extern void fn_8019C7CC(void *object);

void fn_800F2DA4(void *object)
{
    fn_8019C7CC(object);
}

void fn_800F2DC4(void *object)
{
    extern const float lbl_80202924[], lbl_80202928[], lbl_8020292C[], lbl_80202930[], lbl_80202934[];
    extern int fn_80005378(int, int, float);
    extern int fn_80129E1C(void *, int, int);
    unsigned char *p = object;
    int changed = 0;

    if (*(float *)(p + 0x64) < 9320.0f) {
        *(float *)(p + 0x64) = 9320.0f;
        if (*(short *)(p + 0xa2) != 0) {
            *(short *)(p + 0xa2) = 0;
            changed = 1;
        }
    } else if (*(float *)(p + 0x64) > 10280.0f) {
        *(float *)(p + 0x64) = 10280.0f;
        if (*(short *)(p + 0xa2) != 1) {
            *(short *)(p + 0xa2) = 1;
            changed = 1;
        }
    }
    if (*(float *)(p + 0x68) > 4380.0f) {
        *(float *)(p + 0x68) = 4380.0f;
        if (*(short *)(p + 0xa2) != 2) {
            *(short *)(p + 0xa2) = 2;
            changed = 1;
        }
    } else if (*(float *)(p + 0x68) < 2620.0f) {
        *(float *)(p + 0x68) = 2620.0f;
        if (*(short *)(p + 0xa2) != 3) {
            *(short *)(p + 0xa2) = 3;
            changed = 1;
        }
    }
    if (changed) {
        fn_80005378(1, 10, lbl_80202924[0]);
        fn_80129E1C(p, 0, 0);
        *(float *)(p + 0x7ac) -= lbl_80202928[0];
        *(float *)(p + 0x7b8) = -*(float *)(p + 0x7b8);
    }
    while (*(float *)(p + 0x7ac) >= lbl_8020292C[0])
        *(float *)(p + 0x7ac) -= lbl_80202930[0];
    while (*(float *)(p + 0x7ac) <= lbl_80202934[0])
        *(float *)(p + 0x7ac) += lbl_80202930[0];
}

void fn_800F2F68(void *object)
{
    extern void (*lbl_80225B74[])(void *);
    lbl_80225B74[((unsigned char *)object)[0x90]](object);
}

void fn_800F2FA0(void *object)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(object, 1, 0);
}

void fn_800F2FC8(void *object)
{
    extern void (*lbl_80225B80[])(void *);
    lbl_80225B80[((unsigned char *)object)[0x91]](object);
}

void fn_800F3000(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    if (*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x20000000u) {
        fn_800FE8C0(object, 1, 1);
    }
}

void fn_800F3038(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80202938[];
    extern int fn_80129E1C(void *, int, int);
    extern float fn_8019D704(void);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_800A1C24(void *, int);
    extern void *fn_800A1DAC(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *p = object;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);
    unsigned int i, count;
    unsigned char *actor;
    float y, z;
    int limit;

    switch (p[0x92]) {
    case 0:
        *(unsigned int *)(context + 0xaac) &= ~0x20000000u;
        *(float *)(p + 0x74) = 0.0f;
        *(short *)(p + 0x9c) = 0;
        fn_80129E1C(p, 0, 0);
        ++p[0x92];
    case 1:
        *(float *)(p + 0x74) -= 0.02f;
        while (*(float *)(p + 0x6c) >= 3.1415927f)
            *(float *)(p + 0x6c) -= 6.2831855f;
        while (*(float *)(p + 0x6c) <= -3.1415927f)
            *(float *)(p + 0x6c) += 6.2831855f;
        if (*(float *)(p + 0x74) < -0.65f) {
            unsigned char *current = lbl_803381B0;
            *(float *)(current + 0x1bc8) = 500.0f;
            *(float *)(current + 0x1bbc) = -0.3f;
            ++p[0x92];
        }
        break;
    case 2:
        if (*(signed char *)(context + 0xf1) > 1 || context[0xc8c] == 5)
            count = 2;
        else
            count = 1;
        for (i = 0; i < count; ++i) {
            if (p[0x9d] < 5) {
                y = *(float *)(p + 0x64) + 52.0f;
                z = *(float *)(p + 0x68) + lbl_80202938[p[0x9d]];
            } else {
                y = *(float *)(p + 0x64) + 1.0f;
                z = *(float *)(p + 0x68) + lbl_80202938[p[0x9d] - 5];
            }
            actor = fn_8009F3C4(-1, 0x96b007, 0x54, 0,
                fn_8019D704() / 10.0f + -1.5707964f, 255,
                *(float *)(p + 0x60) - 125.0f, y, z, 0x202, 0, p[0x794]);
            if (actor != 0) {
                *(float *)(actor + 0x78) = 0.3f;
                *(float *)(actor + 0x7c) = 0.3f;
                *(float *)(actor + 0x80) = 0.3f;
                *(float *)(actor + 0x6c) = -0.2f;
                fn_800FE8D8(actor, 1, 1, 2, 0);
                *(unsigned int *)(actor + 0x7a8) &= ~1u;
                *(float *)(actor + 0x7b0) = 3.0f;
                *(float *)(actor + 0x7b4) = 0.03f;
                *(float *)(actor + 0x7c4) = 5.0f;
            }
            ++*(short *)(p + 0x9c);
        }
        *(float *)(p + 0xa4) = 0.0f;
        ++p[0x92];
        break;
    case 3:
        *(float *)(p + 0xa4) += step;
        if (*(float *)(p + 0xa4) >= 180.0f) {
            limit = 5;
            if (*(signed char *)(context + 0xf1) > 1)
                limit = 10;
            if (*(short *)(p + 0x9c) >= limit) {
                fn_80129E1C(p, 1, 0);
                ++p[0x92];
            } else {
                p[0x92] = 2;
            }
        }
        break;
    case 4:
        *(float *)(p + 0xa4) += step;
        if (*(float *)(p + 0xa4) >= 90.0f)
            ++p[0x92];
        break;
    case 5:
        *(float *)(p + 0x74) += 0.06f;
        while (*(float *)(p + 0x6c) >= 3.1415927f)
            *(float *)(p + 0x6c) -= 6.2831855f;
        while (*(float *)(p + 0x6c) <= -3.1415927f)
            *(float *)(p + 0x6c) += 6.2831855f;
        if (*(float *)(p + 0x74) >= 0.0f) {
            *(float *)(p + 0x74) = 0.0f;
            ++p[0x92];
        }
        break;
    case 6:
        if (fn_800A1C24(0, 0x54) == 0) {
            if (fn_800A1DAC(0, 0x7d) == 0) {
                unsigned char *current = lbl_803381B0;
                *(float *)(current + 0x1bc8) = 0.0f;
                *(float *)(current + 0x1bbc) = 0.0f;
            }
            fn_800FE8C0(p, 1, 0);
        } else if (*(unsigned int *)(lbl_803381B0 + 0xaac) & 0x20000000u) {
            fn_800FE8C0(p, 1, 1);
        }
        break;
    }
}

void fn_800F3550(void *object)
{
    fn_8019C7CC(object);
}

void fn_800F3570(void *object)
{
    extern void (*lbl_80225B88[])(void *);
    extern void fn_800DD4C4(void *);
    lbl_80225B88[((unsigned char *)object)[0x90]](object);
    fn_800DD4C4(object);
}

void fn_800F35BC(void *object)
{
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = object;

    *(unsigned int *)(bytes + 0x8c) &= ~0x9000u;
    *(unsigned int *)(bytes + 0x8c) |= 0x10;
    if (bytes[0x95] == 1) {
        *(float *)(bytes + 0xb0) = 20.0f;
    } else {
        *(float *)(bytes + 0xb0) = 14.0f;
    }
    fn_800FE8C0(object, 1, 0);
    *(unsigned int *)(bytes + 0x17c) |= 0x80000000u;
    *(unsigned int *)(bytes + 0x17c) &= ~0x70000000u;
}

void fn_800F3640(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_8019D768(float *, float *);
    extern void fn_800F3A7C(void *);
    extern const float lbl_802029D0[], lbl_802029D4[], lbl_802029D8[], lbl_802029DC[];
    extern const float lbl_802029E0[], lbl_802029E4[], lbl_802029E8[], lbl_802029EC[];
    extern const float lbl_802029F0[], lbl_802029F4[], lbl_802029F8[], lbl_802029FC[];
    extern const float lbl_80202A00[], lbl_80202A04[];
    typedef struct { float x, y, z; } Vector;
    unsigned char *p = object;
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    int flags[1];
    Vector position, copy;

    fn_800FE808(p, *(float *)(p + 0xb0) * step, *(float *)(p + 0x70));
    if (p[0x2c0] != 0) {
        if (p[0x95] == 1)
            p[0x2c0] = 0;
        else
            fn_800FE8C0(p, 2, 0);
    } else {
        register unsigned int subtype = p[0x95];
        /* Preserve the subtype input lifetime through flag selection. */
        asm("" : : "r"(subtype));
        if (subtype == 2)
            flags[0] = 1;
        else
            flags[0] = 0x4000;
        *(float *)(p + 0xa4) += step;
        if (subtype == 2) {
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) {
                *(float *)(p + 0x78) = *(float *)(p + 0x78) < 4.0f ? *(float *)(p + 0x78) + 0.05f : 4.0f;
                *(float *)(p + 0x7c) = *(float *)(p + 0x7c) < 4.0f ? *(float *)(p + 0x7c) + 0.05f : 4.0f;
                *(float *)(p + 0x80) = *(float *)(p + 0x80) < 4.0f ? *(float *)(p + 0x80) + 0.05f : 4.0f;
            }
        } else {
            if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) && *(float *)(p + 0xa4) >= 4.0f) {
                *(float *)(p + 0x78) += 0.06f;
                if (*(float *)(p + 0x78) > 5.0f)
                    *(float *)(p + 0x78) = 5.0f;
                *(float *)(p + 0x7c) += step * 0.06f;
                if (*(float *)(p + 0x7c) > 5.0f)
                    *(float *)(p + 0x7c) = 5.0f;
                *(float *)(p + 0x80) += step * 0.06f;
                if (*(float *)(p + 0x80) > 5.0f)
                    *(float *)(p + 0x80) = 5.0f;
            }
        }
        if (p[0x95] != 2) {
            fn_800067D0(*(signed char *)(p + 0x794), *(unsigned int *)(p + 0x8c) & 0x80000, p + 0x60, p + 0x6c, 0, &position, 0, 0);
            copy = position;
            fn_8019D768((float *)&copy, (float *)&position);
            {
            float upper = *(float *)(p + 0x80) * lbl_802029E0[0] + lbl_802029E4[0];
            float lower = *(float *)(p + 0x80) * lbl_802029E8[0];
            if (upper < position.x || lower > position.x) {
                fn_800FE8C0(p, 2, 0);
            } else {
                position.x = lbl_802029EC[0];
                position.y = lbl_802029EC[0];
                position.z = lbl_802029F0[0];
                fn_800FE970(player, p, 0, (float *)&position, *(float *)(p + 0x80) * lbl_802029F4[0], flags[0], (signed char)(int)(*(float *)(p + 0x80) * lbl_802029F8[0]));
                position.x = lbl_802029FC[0];
                fn_800FE970(player, p, 0, (float *)&position, *(float *)(p + 0x80) * lbl_802029F4[0], flags[0], (signed char)(int)(*(float *)(p + 0x80) * lbl_802029F8[0]));
                position.x = lbl_80202A00[0];
                fn_800FE970(player, p, 0, (float *)&position, *(float *)(p + 0x80) * lbl_802029F4[0], flags[0], (signed char)(int)(*(float *)(p + 0x80) * lbl_802029F8[0]));
            }
            }
        } else {
            if (*(float *)(p + 0xa4) >= lbl_80202A04[0])
                fn_800FE8C0(p, 2, 0);
            else
                fn_800F3A7C(p);
        }
    }
    switch ((*(unsigned short *)(p + 0x9c) = (*(unsigned short *)(p + 0x9c) + 1) & 3)) {
    case 0:
        *(unsigned int *)(p + 0x17c) |= 0x80000000;
        *(unsigned int *)(p + 0x17c) &= ~0x70000000u;
        break;
    case 1:
        *(unsigned int *)(p + 0x17c) &= ~0x80000000u;
        *(unsigned int *)(p + 0x17c) |= 0x40000000;
        *(unsigned int *)(p + 0x17c) &= ~0x30000000u;
        break;
    case 2:
        *(unsigned int *)(p + 0x17c) &= ~0xc0000000u;
        *(unsigned int *)(p + 0x17c) |= 0x20000000;
        *(unsigned int *)(p + 0x17c) &= ~0x10000000u;
        break;
    case 3:
        *(unsigned int *)(p + 0x17c) &= ~0xe0000000u;
        *(unsigned int *)(p + 0x17c) |= 0x10000000;
        break;
    }
}

void fn_800F3A2C(void *object)
{
    extern unsigned char *lbl_803381B0;
    unsigned short index = *(unsigned short *)((unsigned char *)object + 0xa0);
    unsigned int *bits = (unsigned int *)(lbl_803381B0 + 0xaa8);
    bits[(short)index >> 5] &= ~(0x80000000u >> (index & 31));
    fn_8019C7CC(object);
}

void fn_800F3A7C(void *object)
{
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_80225B94[];
    extern const float lbl_80202A08[], lbl_80202A0C[];
    unsigned char *p = object;
    void *matrix = fn_8019D610(*(void **)(p + 0x84), 0);
    float position[3];
    unsigned char *record = lbl_80225B94;

    *(float *)(record + 0x1c) = *(float *)(p + 0x78) * lbl_80202A08[0];
    *(int *)(record + 0x28) = 1;
    position[0] = *(float *)((unsigned char *)matrix + 0x60);
    position[1] = *(float *)((unsigned char *)matrix + 0x64);
    position[2] = *(float *)((unsigned char *)matrix + 0x68) -
        (*(float *)(p + 0x80) - lbl_80202A0C[0]) * lbl_80202A08[0];
    fn_801C8A50(matrix, position, (float *)(record + 4));
    fn_800DD9A0(object, record);
}

void fn_800F3B20(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_803381F4;
    extern void (*lbl_80225BCC[])(void *);
    lbl_803381F4 = *(float *)(lbl_803381B0 + 0x52484);
    lbl_80225BCC[((unsigned char *)object)[0x90]](object);
}

void fn_800F3B6C(void *object)
{
    unsigned char *linked = *(unsigned char **)((unsigned char *)object + 0x304);
    if (linked != 0) {
        linked[5] = 1;
    }
    ++((unsigned char *)object)[0x90];
}

void fn_800F3B90(void *object) {
}

void fn_800F3B94(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F3BA0(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F3BAC(void *object)
{
    extern void (*lbl_80225BDC[])(void *);
    lbl_80225BDC[((unsigned char *)object)[0x90]](object);
}

void fn_800F3BE4(void *object)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    unsigned char *p = object;
    unsigned char *player = lbl_802C6280;
    unsigned char *child;
    if (p[0x95] != 0) {
        *(unsigned int *)(p + 0x8c) = 0x307;
        *(float *)(p + 0x60) = -16.0f;
        *(float *)(p + 0x64) = 0.0f;
        *(float *)(p + 0x68) = 0.0f;
        *(float *)(p + 0x6c) = -0.79f;
        *(float *)(p + 0x70) = 0.31f;
        *(float *)(p + 0x74) = 0.21f;
        fn_800EA618(p + 0x250, player, 6);
        child = fn_800F47C8(-1, 7, 0x8e, 0, 0.0f, 255,
                          0.0f, 4.0f, 0.0f, 0x202, 0);
        if (child != 0) {
            fn_800EA618(child + 0x250, p, 0);
            *(void **)(p + 0x808) = child;
        }
        child = fn_800F47C8(-1, 0x307, 0x8f, 0, 0.174532935f, 255,
                          0.0f, 4.0f, 0.0f, 0x202, 0);
        if (child != 0) {
            fn_800EA618(child + 0x250, p, 0);
            *(void **)(p + 0x80c) = child;
        }
        child = fn_800F47C8(-1, 0x307, 0x8f, 1, -0.7f, 255,
                          0.0f, 4.0f, 0.0f, 0x202, 0);
        if (child != 0) {
            fn_800EA618(child + 0x250, p, 0);
            *(void **)(p + 0x810) = child;
        }
    }
    p[0x90] = 1;
}

void fn_800F3D74(void *object)
{
    typedef struct Object {
        unsigned char pad0[0x78];
        float scaleX, scaleY, scaleZ;
        unsigned char pad84[8];
        unsigned int flags;
        unsigned char state[4];
        unsigned char kind, variant;
        unsigned char pad96[0x274 - 0x96];
        unsigned int parameter;
        unsigned char pad278[0x808 - 0x278];
        struct Object *children[3];
    } Object;
    Object *obj = object;
    short i;

    if (obj->variant == 0)
        return;
    if (obj->flags & 0x10) {
        for (i = 0; i < 3; i++) {
            if (obj->children[i]) {
                obj->children[i]->flags |= 0x10;
                obj->children[i]->parameter = obj->parameter;
                {
                    Object *child = obj->children[i];
                    float scale = obj->scaleX;
                    child->scaleZ = scale;
                    child->scaleY = scale;
                    child->scaleX = scale;
                }
            }
        }
    } else {
        for (i = 0; i < 3; i++)
            obj->children[i]->flags &= ~0x10;
    }
}

void fn_800F3E18(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F3E24(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F3E30(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_80225BEC[])(void *);
    unsigned char *obj = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if (obj[0x95] == 0) {
        *(float *)(obj + 0xb0) -= step * 1.8f;
        if (*(float *)(obj + 0xb0) < -22.0f)
            *(float *)(obj + 0xb0) = -22.0f;
        *(float *)(obj + 0x64) += *(float *)(obj + 0xb0) * step;
        if (*(float *)(obj + 0x64) < *(float *)(obj + 0x2d4)) {
            *(float *)(obj + 0x260) = *(float *)(obj + 0x2d4);
            *(float *)(obj + 0x64) = *(float *)(obj + 0x2d4);
            *(float *)(obj + 0xb0) = 0.0f;
        }
    }
    lbl_80225BEC[obj[0x90]](object);
}

void fn_800F3EDC(void *object)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_80225C00[];

    *(unsigned int *)((unsigned char *)object + 0x8c) &= ~4u;
    if (((unsigned char *)object)[0x95] == 0) {
        fn_800DD9A0(object, lbl_80225C00);
        *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x2000;
    }
    fn_800FE8C0(object, 1, ((unsigned char *)object)[0x95]);
}

void fn_800F3F44(void *object)
{
    extern void (*lbl_80225BF8[])(void *);
    lbl_80225BF8[((unsigned char *)object)[0x91]](object);
}

void fn_800F3F7C(void *object)
{
    typedef struct { unsigned int head[2]; float value; unsigned int rest[11]; } Record;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80225C38[];
    extern const float lbl_80202A3C[], lbl_80202A40[], lbl_80202A54[];
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *p = object;
    unsigned char *effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int i;

    switch (p[0x92]) {
    case 0:
        effect = fn_800C503C(1000, 1, *(void **)(p + 0x84), 0);
        if (effect != 0) {
            *(unsigned int *)(effect + 0xd0) |= 0x04000080;
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x78) = lbl_80202A3C[0];
            if (fn_8019D630() & 1)
                *(unsigned int *)(effect + 0xd0) |= 4;
            ++p[0x93];
            *(short *)(effect + 0xd4) = -1;
        }
        fn_80129E1C(p, 2, 0);
        *(float *)(p + 0xa4) = lbl_80202A40[0];
        ++p[0x92];
        /* Fall through: submit records immediately after initialization. */
    case 1:
        for (i = 0; i < 7; ++i) {
            Record record = *(Record *)lbl_80225C38;
            record.value += (float)i * 70.0f;
            fn_800DD9A0(p, &record);
        }
        *(float *)(p + 0xa4) -= step;
        if (*(float *)(p + 0xa4) <= lbl_80202A54[0]) {
            if (p[0x93] <= 15)
                p[0x92] = 0;
            else
                fn_800FE8C0(p, 2, p[0x95]);
        }
        break;
    }
}

void fn_800F4174(void *object)
{
    typedef struct { unsigned int head[3]; float value; unsigned int rest[10]; } Record;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80225C70[];
    extern const float lbl_80202A58[], lbl_80202A5C[], lbl_80202A6C[];
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *p = object;
    unsigned char *effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int i;

    switch (p[0x92]) {
    case 0:
        effect = fn_800C503C(1001, 1, *(void **)(p + 0x84), 0);
        if (effect != 0) {
            *(unsigned int *)(effect + 0xd0) |= 0x04000080;
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            if (fn_8019D630() & 1)
                *(unsigned int *)(effect + 0xd0) |= 2;
            ++p[0x93];
            *(float *)(effect + 0x78) = lbl_80202A58[0];
            *(short *)(effect + 0xd4) = -1;
        }
        fn_80129E1C(p, 4, 0);
        fn_80129E1C(p, 5, 0);
        *(float *)(p + 0xa4) = lbl_80202A5C[0];
        ++p[0x92];
        /* Fall through: submit records immediately after initialization. */
    case 1:
        for (i = 0; i < 7; ++i) {
            Record record = *(Record *)lbl_80225C70;
            record.value -= (float)i * 70.0f;
            fn_800DD9A0(p, &record);
        }
        *(float *)(p + 0xa4) -= step;
        if (*(float *)(p + 0xa4) <= lbl_80202A6C[0]) {
            if (p[0x93] <= 5)
                p[0x92] = 0;
            else
                fn_800FE8C0(p, 2, p[0x95]);
        }
        break;
    }
}

void fn_800F4380(void *object)
{
    extern unsigned char *lbl_803381B0;
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    switch (((unsigned char *)object)[0x92]) {
    case 0:
        ((unsigned char *)object)[0x92]++;
        *(float *)((unsigned char *)object + 0xa4) = 32.0f;
    case 1:
        *(float *)((unsigned char *)object + 0xa4) -= delta;
        if (*(float *)((unsigned char *)object + 0xa4) <= 0.0f) {
            fn_8019C7CC(object);
        }
        break;
    }
}

void fn_800F43FC(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_80225CA8[])(void *);
    *(float *)((unsigned char *)object + 0x100) =
        *(float *)(lbl_803381B0 + 0x52478);
    lbl_80225CA8[((unsigned char *)object)[0x90]](object);
}

void fn_800F4448(void *object)
{
    extern void fn_800FE8C0(void *, int, int);
    *(float *)((unsigned char *)object + 0x78) = 0.2f;
    *(float *)((unsigned char *)object + 0x7c) = 0.2f;
    *(float *)((unsigned char *)object + 0x80) = 0.2f;
    fn_800FE8C0(object, 1, 0);
}

void fn_800F4488(void *object)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800E9668(void *, float *);
    extern const float lbl_80202A7C[];
    extern const float lbl_80202A80[];
    unsigned char *obj = object;
    unsigned char *linked = *(unsigned char **)(obj + 0x250);

    switch (obj[0x92]) {
    case 0:
        fn_800E348C(obj, 0, 0, 0x10, 0);
        obj[0x92]++;
    case 1:
        if (fn_800E36CC(obj))
            fn_8019C7CC(obj);
        fn_800E9668(obj, (float *)(obj + 0x268));
        if (*(float *)(obj + 0xf4) >= lbl_80202A7C[0] &&
            *(float *)(obj + 0xf4) <= lbl_80202A80[0])
            *(unsigned int *)(obj + 0x8c) |= 4;
        else
            *(unsigned int *)(obj + 0x8c) &= ~4u;
        if ((*(unsigned int *)(linked + 0x90) & 0xffffff00u) != 0x011f0300)
            fn_8019C7CC(obj);
        break;
    }
}

void *fn_800F4578(void *arg, void *context, void *table)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8019C6E8(int, int);
    extern void *fn_800E2DF8(int, int);
    extern int fn_801A4FD4(void *, void *, void *, void *, void *);
    struct Flags { unsigned char pad[0xaf0]; unsigned int bits[8]; };
    short i = 0;
    void *object;
    void *resource;
    unsigned int flag = *(unsigned int *)((char *)arg + 0x14);

    if (flag != 0xff &&
        (((struct Flags *)lbl_803381B0)->bits[flag / 32] &
         (0x80000000u >> (flag & 31))))
        return 0;
    if (table) {
        for (i = 0; i < *(int *)table; i++) {
            if (*(int *)((char *)arg + 8) ==
                *(unsigned short *)(*(char **)((char *)table + 8) + i * 24))
                break;
        }
        if (i >= *(int *)table)
            return 0;
    }
    object = fn_8019C6E8(*(unsigned char *)((char *)arg + 11), *(int *)arg);
    if (object) {
        resource = fn_800E2DF8(0x81, *(int *)(*(char **)((char *)table + 8) + i * 24 + 20));
        *(void **)((char *)object + 0x77c) = resource;
        if (resource) {
            if (fn_801A4FD4(object, arg, context,
                *(char **)((char *)table + 8) + i * 24,
                *(void **)((char *)resource + 12)) + 31 >= 0)
                goto done;
        }
        fn_8019C7CC(object);
        return 0;
    }
done:
    return object;
}

void fn_800F46B0(int id, int matching)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019C7CC(void *object);
    unsigned char *object;

    for (object = *(unsigned char **)(lbl_803381B0 + 8);
         object < *(unsigned char **)(lbl_803381B0 + 8) +
                  *(int *)(lbl_803381B0 + 0x3c) * 0xa88;
         object += 0xa88) {
        if (matching) {
            if (object[0x94] == id)
                fn_8019C7CC(object);
        } else {
            if (object[0x94] != id)
                fn_8019C7CC(object);
        }
    }
}

void *fn_800F4758(void *entry)
{
    extern void *fn_80117E48(int id);
    extern void *fn_800F4578(void *, void *, void *);
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_80225CB0[])(void *);
    void *resource = fn_80117E48(*(short *)((unsigned char *)entry + 0xa));
    void *object = fn_800F4578(entry, resource, lbl_803381B0 + 0xca4);
    if (object) {
        lbl_80225CB0[((unsigned char *)object)[0x9a]](object);
    }
    return object;
}

void *fn_800F47C8(int slot_input, int flags_input, int id, int subtype_input,
    float value_input, int group_input, float x_input, float y_input, float z_input,
    int options_input, int variant_input)
{
    /* Preserve the observed argument-save allocation without changing the ABI. */
    register int slot asm("r29") = slot_input;
    register int flags asm("r26") = flags_input;
    register int subtype asm("r28") = subtype_input;
    register float value asm("fr31") = value_input;
    register int group asm("r27") = group_input;
    register float x asm("fr29") = x_input;
    register float y asm("fr28") = y_input;
    register float z asm("fr30") = z_input;
    register int options asm("r24") = options_input;
    register int variant asm("r25") = variant_input;

    extern void *memset_like();
    extern void *fn_80117E48(int);
    extern void *fn_800F4578(void *, void *, void *);
    extern void fn_800F4974(void *);
    extern unsigned char *lbl_803381B0;
    struct SpawnEntry {
        int slot;
        int flags;
        int id;
        int subtype;
        float value;
        int group;
        float x, y, z;
        int options;
        unsigned char unused, variant, padding[2];
    } entry;
    struct SpawnEntry *record = &entry;
    void *resource;
    void *object;

    memset_like(record, 0, sizeof(entry));
    entry.id = id;
    entry.slot = slot;
    entry.flags = flags;
    entry.subtype = subtype;
    entry.value = value;
    entry.group = group;
    entry.x = x;
    entry.y = y;
    entry.z = z;
    entry.options = options;
    entry.variant = variant;
    resource = fn_80117E48((short)id);
    object = fn_800F4578(record, resource, lbl_803381B0 + 0xca4);
    fn_800F4974(object);
    return object;
}

void *fn_800F48A4(int id, unsigned int flags, int resource_id, int variant,
                   float parameter, int condition, float x, float y, float z,
                   int option, unsigned char character)
{
    volatile struct Entry {
        int id;
        unsigned int flags;
        int resource_id, variant;
        float parameter;
        int condition;
        float x, y, z;
        int option;
        unsigned char pad28, character, pad2a, pad2b;
    } entry;
    void *p = (void *)&entry;
    void *resource;
    extern void *memset_like();
    extern void *fn_80117E48(int id);
    extern void *fn_800F4578(void *, void *, void *);
    extern unsigned char *lbl_803381B0;

    /* Preserve the descriptor store order across the resource lookup. */
    memset_like(p, 0, sizeof(entry));
    entry.id = id;
    entry.flags = flags;
    entry.variant = variant;
    entry.parameter = parameter;
    entry.condition = condition;
    entry.resource_id = resource_id;
    entry.x = x;
    entry.y = y;
    entry.z = z;
    entry.option = option;
    entry.character = character;
    resource = fn_80117E48((short)resource_id);
    return fn_800F4578(p, resource, lbl_803381B0 + 0xca4);
}

void fn_800F4974(void *object)
{
    extern void (*lbl_80225CB0[])(void *);
    if (object) {
        lbl_80225CB0[((unsigned char *)object)[0x9a]](object);
    }
}

void *fn_800F49B4(int id)
{
    extern unsigned char *lbl_803381B0;
    short i;
    unsigned char *object;
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x3c); i++) {
        object = *(unsigned char **)(lbl_803381B0 + 8) + i * 0xa88;
        if ((*(unsigned int *)(object + 0x8c) & 1) && object[0x94] == id)
            return object;
    }
    return 0;
}

void *fn_800F4A14(int kind, int subtype)
{
    extern unsigned char *lbl_803381B0;
    short i;
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x3c); i++) {
        unsigned char *object = *(unsigned char **)(lbl_803381B0 + 8) + i * 0xa88;
        if ((*(unsigned int *)(object + 0x8c) & 1) &&
            object[0x94] == kind && object[0x95] == subtype) {
            return object;
        }
    }
    return 0;
}

void *fn_800F4A80(int kind, int subtype)
{
    extern unsigned char *lbl_803381B0;
    short i;
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x3c); i++) {
        unsigned char *object = *(unsigned char **)(lbl_803381B0 + 8) + i * 0xa88;
        if ((*(unsigned int *)(object + 0x8c) & 1) &&
            object[0x94] == kind && *(signed char *)(object + 0x798) == subtype) {
            return object;
        }
    }
    return 0;
}

void fn_800F4AF0(void)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_80225CB0[])(void *);
    extern int fn_8009FCA0(void *, int);
    extern int fn_8018AFE0(void *);
    unsigned char *object;

    for (object = *(unsigned char **)(lbl_803381B0 + 8);
         object < *(unsigned char **)(lbl_803381B0 + 8) +
                  *(unsigned int *)(lbl_803381B0 + 0x3c) * 0xa88;
         object += 0xa88) {
        if ((*(unsigned int *)(object + 0x8c) & 3) == 3 &&
            fn_8009FCA0(object, 2) == 0 && fn_8018AFE0(object) == 0) {
            lbl_80225CB0[object[0x9a]](object);
            if (*(unsigned int *)(object + 0x8c) & 0x40000000)
                *(unsigned int *)(object + 0x2c4) |= 0x20000;
            if (*(unsigned int *)(object + 0x8c) & 0x80000000)
                *(unsigned int *)(object + 0x2c4) |= 0x40000;
        }
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xa8c) & 0x100000)
        *(unsigned int *)(lbl_803381B0 + 0xa98) &= ~0x1000000u;
    if (*(unsigned int *)(lbl_803381B0 + 0xa8c) & 0x200000)
        *(unsigned int *)(lbl_803381B0 + 0xa98) &= ~0x400000u;
    if (*(unsigned int *)(lbl_803381B0 + 0xa8c) & 0x400000)
        *(unsigned int *)(lbl_803381B0 + 0xa98) &= ~0x800000u;
}

void fn_800F4C28(void)
{
    typedef struct ObjectPoolEntry {
        unsigned char pad0[0x8c];
        unsigned int flags;
        unsigned char pad90[8];
        short index;
        unsigned char pad9a[0x6ea];
        struct ObjectPoolEntry *next;
        struct ObjectPoolEntry *prev;
        unsigned char pad78c[0x2fc];
    } ObjectPoolEntry;
    extern unsigned char *lbl_803381B0;
    extern void *memset_like(void *, int, unsigned int);
    unsigned char *context;
    unsigned char *final_context;
    short i;

    memset_like(*(void **)(lbl_803381B0 + 8), 0,
                *(unsigned int *)(lbl_803381B0 + 0x3c) * sizeof(ObjectPoolEntry));
    context = lbl_803381B0;
    for (i = 0; i < *(unsigned int *)(context + 0x3c) - 1; i++) {
        (*(ObjectPoolEntry **)(context + 8))[i].index = i;
        (*(ObjectPoolEntry **)(context + 8))[i].flags = 0;
        (*(ObjectPoolEntry **)(context + 8))[i].next = &(*(ObjectPoolEntry **)(context + 8))[i + 1];
        (*(ObjectPoolEntry **)(context + 8))[i + 1].prev = &(*(ObjectPoolEntry **)(context + 8))[i];
    }
    final_context = lbl_803381B0;
    (*(ObjectPoolEntry **)(final_context + 8))[0].prev = 0;
    (*(ObjectPoolEntry **)(final_context + 8))[*(unsigned int *)(final_context + 0x3c) - 1].index =
        *(unsigned int *)(final_context + 0x3c) - 1;
    (*(ObjectPoolEntry **)(final_context + 8))[*(unsigned int *)(final_context + 0x3c) - 1].next = 0;
    *(int *)(final_context + 0xc84) = 0;
    *(void **)(final_context + 0xc88) = *(void **)(final_context + 8);
}

void fn_800F4D18(void *object)
{
    extern void (*lbl_802260B0[])(void *);
    lbl_802260B0[((unsigned char *)object)[0x90]](object);
}

void fn_800F4D50(void *object)
{
    ((unsigned char *)object)[0x277] = 0x80;
    *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x10;
    ((unsigned char *)object)[0x90]++;
}

void fn_800F4D74(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801C86F8(void *matrix, float x, float y, float z);
    unsigned char *p = object;
    float step = *(float *)(lbl_803381B0 + 0x52484) * 0.05f;
    *(unsigned int *)(p + 0x178) |= 0x10;
    *(float *)(p + 0xa4) += step;
    if (*(float *)(p + 0xa4) > 1.0f)
        *(float *)(p + 0xa4) = 0.0f;
    fn_801C86F8(p + 0x27c, *(float *)(p + 0xa4), 0.0f, 1.0f);
}

void fn_800F4DEC(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F4DF8(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F4E04(void *object)
{
    extern void (*lbl_802260C0[])(void *);
    lbl_802260C0[((unsigned char *)object)[0x90]](object);
}

void fn_800F4E3C(void *object)
{
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    unsigned char *p = object;
    unsigned char *first, *second;

    *(unsigned int *)(p + 0x8c) |= 0x40000000;
    if (p[0x95] == 0) {
        ++p[0x90];
        return;
    }
    first = fn_800F47C8(-1, 0x40003, 0xf1, 0, 0.0f, *(int *)(p + 0x2d0),
                       *(float *)(p + 0x60), *(float *)(p + 0x64) + 50.0f, *(float *)(p + 0x68), 0x202, 0);
    *(void **)(p + 0x814) = first;
    second = fn_800F47C8(-1, 0x40003, 0xf2, 0, 0.0f, *(int *)(p + 0x2d0),
                        *(float *)(p + 0x60), *(float *)(p + 0x64) - 50.0f, *(float *)(p + 0x68), 0x202, 0);
    *(void **)(p + 0x818) = second;
    if (p[0x95] == 1) {
        if (second != 0)
            **(unsigned int **)(second + 0x304) &= ~0x04000000u;
        if (first != 0)
            **(unsigned int **)(first + 0x304) &= ~0x04000000u;
        *(void **)(p + 0x808) = fn_800F47C8(-1, 0x40007, 0xb3, 0, 3.1415927f, *(int *)(p + 0x2d0),
            *(float *)(p + 0x60), *(float *)(p + 0x64), *(float *)(p + 0x68) + 1200.0f, 0x202, 0);
        *(void **)(p + 0x80c) = fn_800F47C8(-1, 0x40007, 0xb3, 0, 1.5707964f, *(int *)(p + 0x2d0),
            *(float *)(p + 0x60) - 600.0f, *(float *)(p + 0x64), *(float *)(p + 0x68) + 600.0f, 0x202, 0);
        *(void **)(p + 0x810) = fn_800F47C8(-1, 0x40007, 0xb3, 0, -1.5707964f, *(int *)(p + 0x2d0),
            *(float *)(p + 0x60) + 600.0f, *(float *)(p + 0x64), *(float *)(p + 0x68) + 600.0f, 0x202, 0);
    }
    if (p[0x95] == 2) {
        *(void **)(p + 0x808) = fn_800F47C8(-1, 0x40007, 0xb3, 0, 3.1415927f, *(int *)(p + 0x2d0),
            *(float *)(p + 0x60), *(float *)(p + 0x64), *(float *)(p + 0x68), 0x202, 0);
        *(void **)(p + 0x80c) = fn_800F47C8(-1, 0x40007, 0xb3, 0, 1.5707964f, *(int *)(p + 0x2d0),
            *(float *)(p + 0x60), *(float *)(p + 0x64), *(float *)(p + 0x68), 0x202, 0);
        *(void **)(p + 0x810) = fn_800F47C8(-1, 0x40007, 0xb3, 0, -1.5707964f, *(int *)(p + 0x2d0),
            *(float *)(p + 0x60), *(float *)(p + 0x64), *(float *)(p + 0x68), 0x202, 0);
    }
    *(short *)(p + 0x9c) = 5;
    ++p[0x90];
}

void fn_800F50FC(void *object)
{
    extern int fn_80129D10(int, int);
    extern const float lbl_80202AB8[];
    unsigned char *p = object;
    unsigned char *first = *(unsigned char **)(p + 0x808);
    unsigned char *second = *(unsigned char **)(p + 0x80c);
    unsigned char *third = *(unsigned char **)(p + 0x810);
    unsigned char *fourth = *(unsigned char **)(p + 0x814);
    unsigned char *fifth = *(unsigned char **)(p + 0x818);

    if (p[0x95] != 0) {
        switch (p[0x91]) {
        case 0:
            break;
        case 1:
            if (*(short *)(p + 0x7ca) == 0) {
                fn_80129D10(1, 4);
                *(short *)(p + 0x7ca) = 1;
            }
            *(float *)(p + 0x68) += *(short *)(p + 0x9c);
            if (*(float *)(p + 0x68) >= *(float *)(p + 0x7b4) + lbl_80202AB8[0]) {
                if (*(short *)(p + 0x7cc) == 0) {
                    fn_80129D10(1, 7);
                    *(short *)(p + 0x7cc) = 1;
                }
                *(float *)(p + 0x68) = *(float *)(p + 0x7b4) + lbl_80202AB8[0];
                *(short *)(p + 0x7c4) = 1;
                if (fifth != 0)
                    **(unsigned int **)(fifth + 0x304) |= 0x04000000u;
                if (fourth != 0)
                    **(unsigned int **)(fourth + 0x304) |= 0x04000000u;
            }
            if (first != 0) {
                *(float *)(first + 0x68) -= *(short *)(p + 0x9c);
                if (*(float *)(first + 0x68) <= *(float *)(first + 0x7b4) - lbl_80202AB8[0])
                    *(float *)(first + 0x68) = *(float *)(first + 0x7b4) - lbl_80202AB8[0];
            }
            if (second != 0) {
                *(float *)(second + 0x60) += *(short *)(p + 0x9c);
                if (*(float *)(second + 0x60) >= *(float *)(second + 0x7ac) + lbl_80202AB8[0])
                    *(float *)(second + 0x60) = *(float *)(second + 0x7ac) + lbl_80202AB8[0];
            }
            if (third != 0) {
                *(float *)(third + 0x60) -= *(short *)(p + 0x9c);
                if (*(float *)(third + 0x60) <= *(float *)(third + 0x7ac) - lbl_80202AB8[0])
                    *(float *)(third + 0x60) = *(float *)(third + 0x7ac) - lbl_80202AB8[0];
            }
            break;
        case 2:
            if (*(short *)(p + 0x7c6) == 0) {
                fn_80129D10(1, 4);
                *(short *)(p + 0x7c6) = 1;
            }
            *(float *)(p + 0x68) -= *(short *)(p + 0x9c);
            if (*(float *)(p + 0x68) <= *(float *)(p + 0x7b4) - lbl_80202AB8[0]) {
                if (*(short *)(p + 0x7c8) == 0) {
                    fn_80129D10(1, 7);
                    *(short *)(p + 0x7c8) = 1;
                }
                *(float *)(p + 0x68) = *(float *)(p + 0x7b4) - lbl_80202AB8[0];
                *(short *)(p + 0x7c4) = 2;
                if (fifth != 0)
                    **(unsigned int **)(fifth + 0x304) &= ~0x04000000u;
                if (fourth != 0)
                    **(unsigned int **)(fourth + 0x304) &= ~0x04000000u;
            }
            if (first != 0) {
                *(float *)(first + 0x68) += *(short *)(p + 0x9c);
                if (*(float *)(first + 0x68) >= *(float *)(first + 0x7b4) + lbl_80202AB8[0])
                    *(float *)(first + 0x68) = *(float *)(first + 0x7b4) + lbl_80202AB8[0];
            }
            if (second != 0) {
                *(float *)(second + 0x60) -= *(short *)(p + 0x9c);
                if (*(float *)(second + 0x60) <= *(float *)(second + 0x7ac) - lbl_80202AB8[0])
                    *(float *)(second + 0x60) = *(float *)(second + 0x7ac) - lbl_80202AB8[0];
            }
            if (third != 0) {
                *(float *)(third + 0x60) += *(short *)(p + 0x9c);
                if (*(float *)(third + 0x60) >= *(float *)(third + 0x7ac) + lbl_80202AB8[0])
                    *(float *)(third + 0x60) = *(float *)(third + 0x7ac) + lbl_80202AB8[0];
            }
            break;
        }
    }
}

void fn_800F5528(void *object, int state, float time)
{
    typedef struct { float x, y, z; } Vector;
    unsigned char *p = object;
    unsigned char *first = *(unsigned char **)(p + 0x808);
    unsigned char *second = *(unsigned char **)(p + 0x80c);
    unsigned char *third = *(unsigned char **)(p + 0x810);

    *(short *)(p + 0x9c) = (int)time;
    *(Vector *)(p + 0x7ac) = *(Vector *)(p + 0x184);
    if (first)
        *(Vector *)(first + 0x7ac) = *(Vector *)(first + 0x184);
    if (second)
        *(Vector *)(second + 0x7ac) = *(Vector *)(second + 0x184);
    if (third)
        *(Vector *)(third + 0x7ac) = *(Vector *)(third + 0x184);
    p[0x91] = state;
}

void fn_800F55EC(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F55F8(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F5604(void *object)
{
    extern void (*lbl_802260D0[])(void *);
    unsigned char *bytes = object;

    if (bytes[0x95] == 0) {
        lbl_802260D0[bytes[0x90]](object);
        if (*(int *)(bytes + 0x7a8) < 0) {
            fn_8019C7CC(*(void **)(bytes + 0x808));
            fn_8019C7CC(*(void **)(bytes + 0x80c));
            fn_8019C7CC(*(void **)(bytes + 0x810));
            fn_8019C7CC(*(void **)(bytes + 0x814));
            fn_8019C7CC(*(void **)(bytes + 0x818));
            fn_8019C7CC(*(void **)(bytes + 0x81c));
            fn_8019C7CC(*(void **)(bytes + 0x820));
            fn_8019C7CC(object);
        }
    }
}

void fn_800F56A0(void *object)
{
    struct ActorModelMotionVectors;
    extern void fn_801A8ABC(struct ActorModelMotionVectors *, float *, float *);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern const float lbl_80202AC0[], lbl_80202AC4[], lbl_80202AC8[];
    extern const float lbl_80202ACC[], lbl_80202AD0[], lbl_80202AD4[];
    unsigned char *p = object;
    unsigned char *first, *second, *child;
    float position[3];
    float direction[3];

    *(unsigned int *)(p + 0x8c) |= 0x10;
    p[0x277] = 0xe0;
    position[0] = lbl_80202AC0[0];
    position[1] = lbl_80202AC0[0];
    position[2] = lbl_80202AC0[0];
    direction[0] = lbl_80202AC4[0];
    direction[1] = lbl_80202AC8[0];
    direction[2] = lbl_80202AC4[0];
    fn_801A8ABC(object, position, direction);
    if (p[0x94] == 0xd8) {
        *(short *)(p + 0x9e) = 3;
        first = fn_800F47C8(-1, 7, 0xd7, 1, lbl_80202AC0[0], *(int *)(p + 0x2d0),
            lbl_80202AC0[0], lbl_80202AC0[0], lbl_80202AC0[0], *(int *)(p + 0x790), p[0x794]);
        *(unsigned char **)(p + 0x808) = first;
        if (first != 0) {
            fn_800EA618(first + 0x250, p, 0);
            *(unsigned int *)(first + 0x8c) |= 0x10;
            {
                unsigned char alpha = p[0x277];
                *(unsigned int *)(first + 0x178) |= 0x10;
                first[0x277] = alpha;
            }
            *(float *)(first + 0x78) = *(float *)(p + 0x78);
            *(float *)(first + 0x7c) = *(float *)(p + 0x7c);
            *(float *)(first + 0x80) = *(float *)(p + 0x80);
        }
        second = fn_800F47C8(-1, 7, 0xd8, 1, lbl_80202AC0[0], *(int *)(p + 0x2d0),
            lbl_80202AC0[0], lbl_80202ACC[0], lbl_80202AC0[0], *(int *)(p + 0x790), p[0x794]);
        *(unsigned char **)(p + 0x80c) = second;
        if (second != 0) {
            fn_800EA618(second + 0x250, p, 0);
            *(unsigned int *)(second + 0x8c) |= 0x10;
            {
                unsigned char alpha = p[0x277];
                *(unsigned int *)(second + 0x178) |= 0x10;
                second[0x277] = alpha;
            }
            *(float *)(second + 0x78) = *(float *)(p + 0x78);
            *(float *)(second + 0x7c) = *(float *)(p + 0x7c);
            *(float *)(second + 0x80) = *(float *)(p + 0x80);
        }
        child = fn_800F47C8(-1, 7, 0xd8, 1, lbl_80202AC0[0], *(int *)(p + 0x2d0),
            lbl_80202AC0[0], lbl_80202AD0[0], lbl_80202AC0[0], *(int *)(p + 0x790), p[0x794]);
        *(unsigned char **)(p + 0x810) = child;
        if (child != 0) {
            fn_800EA618(child + 0x250, p, 0);
            *(unsigned int *)(child + 0x8c) |= 0x10;
            {
                unsigned char alpha = p[0x277];
                *(unsigned int *)(child + 0x178) |= 0x10;
                child[0x277] = alpha;
            }
            *(float *)(child + 0x78) = *(float *)(p + 0x78);
            *(float *)(child + 0x7c) = *(float *)(p + 0x7c);
            *(float *)(child + 0x80) = *(float *)(p + 0x80);
        }
        child = fn_800F47C8(-1, 7, 0xd8, 1, lbl_80202AC0[0], *(int *)(p + 0x2d0),
            lbl_80202AC0[0], lbl_80202AD4[0], lbl_80202AC0[0], *(int *)(p + 0x790), p[0x794]);
        *(unsigned char **)(p + 0x814) = child;
        if (child != 0) {
            fn_800EA618(child + 0x250, p, 0);
            *(unsigned int *)(child + 0x8c) |= 0x10;
            {
                unsigned char alpha = p[0x277];
                *(unsigned int *)(child + 0x178) |= 0x10;
                child[0x277] = alpha;
            }
            *(float *)(child + 0x78) = *(float *)(p + 0x78);
            *(float *)(child + 0x7c) = *(float *)(p + 0x7c);
            *(float *)(child + 0x80) = *(float *)(p + 0x80);
        }
        if (*(void **)(p + 0x808) == 0 ||
            *(void **)(p + 0x80c) == 0 ||
            *(void **)(p + 0x810) == 0 ||
            *(void **)(p + 0x814) == 0) {
            fn_8019C7CC(*(void **)(p + 0x808));
            fn_8019C7CC(*(void **)(p + 0x80c));
            fn_8019C7CC(*(void **)(p + 0x810));
            fn_8019C7CC(*(void **)(p + 0x814));
            fn_8019C7CC(p);
        }
    } else {
        *(short *)(p + 0x9e) = 1;
        first = fn_800F47C8(-1, 7, 0x1e, 1, lbl_80202AC0[0], *(int *)(p + 0x2d0),
            lbl_80202AC0[0], lbl_80202AC0[0], lbl_80202AC0[0], *(int *)(p + 0x790), p[0x794]);
        *(unsigned char **)(p + 0x808) = first;
        if (first != 0) {
            fn_800EA618(first + 0x250, p, 0);
            *(unsigned int *)(first + 0x8c) |= 0x10;
            {
                unsigned char alpha = p[0x277];
                *(unsigned int *)(first + 0x178) |= 0x10;
                first[0x277] = alpha;
            }
        }
        second = fn_800F47C8(-1, 7, 0xb9, 1, lbl_80202AC0[0], *(int *)(p + 0x2d0),
            lbl_80202AC0[0], lbl_80202ACC[0], lbl_80202AC0[0], *(int *)(p + 0x790), p[0x794]);
        *(unsigned char **)(p + 0x80c) = second;
        if (second != 0) {
            fn_800EA618(second + 0x250, p, 0);
            *(unsigned int *)(second + 0x8c) |= 0x10;
            {
                unsigned char alpha = p[0x277];
                *(unsigned int *)(second + 0x178) |= 0x10;
                second[0x277] = alpha;
            }
        }
        child = fn_800F47C8(-1, 7, 0xd0, 1, lbl_80202AC0[0], *(int *)(p + 0x2d0),
            lbl_80202AC0[0], lbl_80202AC0[0], lbl_80202AC0[0], *(int *)(p + 0x790), p[0x794]);
        *(unsigned char **)(p + 0x818) = child;
        if (child != 0) {
            fn_800EA618(child + 0x250, first, 0);
            *(unsigned int *)(child + 0x178) |= 0x800;
            *(unsigned int *)(child + 0x8c) |= 0x10;
            {
                unsigned char alpha = p[0x277];
                *(unsigned int *)(child + 0x178) |= 0x10;
                child[0x277] = alpha;
            }
        }
        child = fn_800F47C8(-1, 7, 0xcf, 1, lbl_80202AC0[0], *(int *)(p + 0x2d0),
            lbl_80202AC0[0], lbl_80202AC0[0], lbl_80202AC0[0], *(int *)(p + 0x790), p[0x794]);
        *(unsigned char **)(p + 0x81c) = child;
        if (child != 0) {
            fn_800EA618(child + 0x250, second, 0);
            *(unsigned int *)(child + 0x178) |= 0x800;
            *(unsigned int *)(child + 0x8c) |= 0x10;
            {
                unsigned char alpha = p[0x277];
                *(unsigned int *)(child + 0x178) |= 0x10;
                child[0x277] = alpha;
            }
        }
        child = fn_800F47C8(-1, 7, 0xcf, 1, lbl_80202AC0[0], *(int *)(p + 0x2d0),
            lbl_80202AC0[0], lbl_80202AC0[0], lbl_80202AC0[0], *(int *)(p + 0x790), p[0x794]);
        *(unsigned char **)(p + 0x820) = child;
        if (child != 0) {
            fn_800EA618(child + 0x250, p, 0);
            *(unsigned int *)(child + 0x178) |= 0x800;
            *(unsigned int *)(child + 0x8c) |= 0x10;
            {
                unsigned char alpha = p[0x277];
                *(unsigned int *)(child + 0x178) |= 0x10;
                child[0x277] = alpha;
            }
        }
        if (*(void **)(p + 0x808) == 0 ||
            *(void **)(p + 0x80c) == 0 ||
            *(void **)(p + 0x818) == 0 ||
            *(void **)(p + 0x81c) == 0 ||
            *(void **)(p + 0x820) == 0) {
            fn_8019C7CC(*(void **)(p + 0x808));
            fn_8019C7CC(*(void **)(p + 0x80c));
            fn_8019C7CC(*(void **)(p + 0x818));
            fn_8019C7CC(*(void **)(p + 0x81c));
            fn_8019C7CC(*(void **)(p + 0x820));
            fn_8019C7CC(p);
        }
    }
    ++p[0x90];
}

void fn_800F5C88(void *object)
{
    typedef struct { float x, y, z; } Vector;
    typedef struct { short id[4][3]; } EffectTable;
    extern const EffectTable lbl_80202AD8[];
    extern unsigned char *lbl_803381B0;
    extern int fn_800EA708(void **, int, int);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern void fn_8018D940(void *, int, int);
    extern void fn_8018D9FC(void *, int, int);
    extern void fn_8012A688(int *, int, void *, int, int);
    extern int fn_80126AC0(unsigned int, unsigned int);
    extern void fn_8012A7CC(int *, void *, int, int);
    extern void fn_801C86F8(void *, float, float, float);
    extern void *fn_8019D610(void *, int);
    extern void fn_8018F10C(int, void *, float, unsigned int, unsigned int, int, float);
    void *objects[256];
    Vector position;
    unsigned char *p = object;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    EffectTable table = lbl_80202AD8[0];
    unsigned char *first = *(unsigned char **)(p + 0x808);
    unsigned char *second = *(unsigned char **)(p + 0x80c);
    unsigned char *third = *(unsigned char **)(p + 0x810);
    unsigned char *fourth = *(unsigned char **)(p + 0x814);
    unsigned char *fifth = *(unsigned char **)(p + 0x818);
    unsigned char *sixth = *(unsigned char **)(p + 0x81c);
    unsigned char *seventh = *(unsigned char **)(p + 0x820);
    unsigned char *actor, *model;
    short i;
    int count;

    if (*(unsigned int *)(p + 0x8c) & 4) {
        if (first) *(unsigned int *)(first + 0x8c) |= 4;
        if (second) *(unsigned int *)(second + 0x8c) |= 4;
        if (third) *(unsigned int *)(third + 0x8c) |= 4;
        if (fourth) *(unsigned int *)(fourth + 0x8c) |= 4;
        if (fifth) *(unsigned int *)(fifth + 0x8c) |= 4;
        if (sixth) *(unsigned int *)(sixth + 0x8c) |= 4;
        if (seventh) *(unsigned int *)(seventh + 0x8c) |= 4;
    } else {
        if (first) *(unsigned int *)(first + 0x8c) &= ~4u;
        if (second) *(unsigned int *)(second + 0x8c) &= ~4u;
        if (third) *(unsigned int *)(third + 0x8c) &= ~4u;
        if (fourth) *(unsigned int *)(fourth + 0x8c) &= ~4u;
        if (fifth) *(unsigned int *)(fifth + 0x8c) &= ~4u;
        if (sixth) *(unsigned int *)(sixth + 0x8c) &= ~4u;
        if (seventh) *(unsigned int *)(seventh + 0x8c) &= ~4u;
    }
    if (p[0x94] == 0xd8) {
        count = fn_800EA708(objects, 0x22003, 0x20100080);
        for (i = 0; i < count; ++i) {
            actor = objects[i];
            if (actor[0x97] == 1 || actor[0x97] == 3) {
                if (*(float *)(actor + 0x1a0) > *(float *)(*(unsigned char **)(first + 0x84) + 0xa4) + 30.0f)
                    continue;
                if (func_801B5900(fn_800E90EC(p + 0x19c, actor + 0x19c)) <= *(float *)(p + 0x78) * 80.0f + 40.0f) {
                    if (actor[0x97] == 3)
                        fn_8018D9FC(actor, 2, 0);
                    else
                        fn_8018D940(actor, 2, 0);
                }
            }
        }
    }
    fn_8012A688((int *)(p + 0x848), 0, object, 0, 0);
    fn_8012A7CC((int *)(p + 0x848), p + 0x19c, 0xa0,
        (short)fn_80126AC0((unsigned short)*(signed char *)(p + 0x795), 0));
    fn_8012A688((int *)(p + 0x84c), 1, object, 0, 0);
    fn_8012A7CC((int *)(p + 0x84c), p + 0x19c, 0xa0,
        (short)fn_80126AC0((unsigned short)*(signed char *)(p + 0x795), 1));
    *(unsigned int *)(p + 0x178) |= 0x10;
    *(float *)(p + 0xa4) += step * 0.2f;
    if (*(float *)(p + 0xa4) > 1.0f)
        *(float *)(p + 0xa4) = 0.0f;
    if (p) fn_801C86F8(p + 0x27c, 1.0f, *(float *)(p + 0xa4), 1.0f);
    if (first) fn_801C86F8(first + 0x27c, 1.0f, -*(float *)(p + 0xa4), 1.0f);
    if (second) fn_801C86F8(second + 0x27c, 1.0f, *(float *)(p + 0xa4), 1.0f);
    if (third) fn_801C86F8(third + 0x27c, 1.0f, *(float *)(p + 0xa4), 1.0f);
    if (fourth) fn_801C86F8(fourth + 0x27c, 1.0f, *(float *)(p + 0xa4), 1.0f);
    *(float *)(p + 0xac) += step * 0.1f;
    if (*(float *)(p + 0xac) > 1.0f)
        *(float *)(p + 0xac) = 0.0f;
    if (fifth) fn_801C86F8(fifth + 0x27c, 1.0f, -*(float *)(p + 0xac), 1.0f);
    if (sixth) fn_801C86F8(sixth + 0x27c, 1.0f, *(float *)(p + 0xac), 1.0f);
    if (seventh) fn_801C86F8(seventh + 0x27c, 1.0f, *(float *)(p + 0xac), 1.0f);
    if (!(*(unsigned int *)(p + 0x8c) & 0x80)) {
        *(float *)(p + 0xa8) += step;
        if (*(float *)(p + 0xa8) > 10.0f) {
            *(float *)(p + 0xa8) = 0.0f;
            model = fn_8019D610(*(void **)(p + 0x84), 0);
            position = *(Vector *)(model + 0xa0);
            position.y -= (*(float *)(p + 0x78) - 1.0f) * 30.0f + 50.0f;
            fn_8018F10C(table.id[*(short *)(p + 0x9e)][1], &position,
                *(float *)(p + 0x78), p[0x277], 3, 10, 1.0f);
            position = *(Vector *)(model + 0xa0);
            position.y = *(float *)(p + 0xb0) - ((*(float *)(p + 0x78) - 1.0f) * 25.0f + 30.0f);
            fn_8018F10C(table.id[*(short *)(p + 0x9e)][1], &position,
                *(float *)(p + 0x78), p[0x277], 3, 10, 1.0f);
        }
    }
}

void fn_800F629C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F62A8(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F62B4(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_803381F8;
    extern void (*lbl_802260E0[])(void *);

    lbl_803381F8 = *(float *)(lbl_803381B0 + 0x52484);
    lbl_802260E0[((unsigned char *)object)[0x90]](object);
}

void fn_800F6300(void *object)
{
    *(unsigned short *)((unsigned char *)object + 0xA2) = 0;
    *(float *)((unsigned char *)object + 0xB0) = *(float *)((unsigned char *)object + 0x64);
    ((unsigned char *)object)[0x90]++;
}

void fn_800F6320(void *object) {
}

void fn_800F6324(void *object)
{
    extern int fn_80005378(int, int, float);
    extern int fn_80129D10(int, int);
    extern int fn_8019D630(void);
    extern void fn_800FE8C0(void *, int, int);
    extern float lbl_803381F8;
    typedef struct {
        unsigned char pad0[0x64];
        float y;
        float z;
        float angle;
        unsigned char pad70[0x22];
        unsigned char state;
        unsigned char pad93[0xf];
        short counter;
        float timer;
        unsigned char pada8[8];
        float bound;
    } Object;
    Object *p = object;

    switch (p->state) {
    case 0:
        p->counter = 1;
        fn_80005378(2, 10, 10.0f);
        fn_80129D10(1, 6);
        ++p->state;
        break;
    case 1:
        p->y += lbl_803381F8 * 5.0f;
        if (p->y >= p->bound + 300.0f) {
            p->y = p->bound + 300.0f;
            fn_80129D10(1, 7);
            p->timer = 0.0f;
            ++p->state;
        }
        break;
    case 2:
        p->angle = (signed char)((signed char)fn_8019D630() % 2) * 3.1415927f / 180.0f;
        p->timer += lbl_803381F8;
        if (p->timer > 10.0f) {
            p->angle = 0.0f;
            fn_800FE8C0(object, 1, 0);
        }
        break;
    }
}

void fn_800F64A4(void *object)
{
    extern int fn_80005378(int, int, float);
    extern int fn_80129D10(int, int);
    extern int fn_8019D630(void);
    extern void fn_800FE8C0(void *, int, int);
    extern float lbl_803381F8;
    typedef struct {
        unsigned char pad0[0x64];
        float y;
        float z;
        float angle;
        unsigned char pad70[0x22];
        unsigned char state;
        unsigned char pad93[0xf];
        short counter;
        float timer;
        unsigned char pada8[8];
        float bound;
    } Object;
    Object *p = object;

    switch (p->state) {
    case 0:
        p->counter = 0;
        fn_80005378(2, 10, 10.0f);
        fn_80129D10(1, 6);
        ++p->state;
        break;
    case 1:
        p->y -= lbl_803381F8 * 5.0f;
        if (p->y <= p->bound) {
            p->y = p->bound;
            fn_80129D10(1, 8);
            p->timer = 0.0f;
            ++p->state;
        }
        break;
    case 2:
        p->angle = (signed char)((signed char)fn_8019D630() % 2) * 3.1415927f / 180.0f;
        p->timer += lbl_803381F8;
        if (p->timer > 10.0f) {
            p->angle = 0.0f;
            fn_800FE8C0(object, 1, 0);
        }
        break;
    }
}

void fn_800F6618(void *object)
{
    extern void (*lbl_802260F0[])(void *);
    lbl_802260F0[((unsigned char *)object)[0x91]](object);
}

void fn_800F6650(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F665C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F6668(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_803381FC;
    extern void (*lbl_802260FC[])(void *);

    lbl_803381FC = *(float *)(lbl_803381B0 + 0x52484);
    lbl_802260FC[((unsigned char *)object)[0x90]](object);
}

void fn_800F66B4(void *object)
{
    extern void fn_800F6B54(void *, int);
    extern const float lbl_80202B58[];

    *(short *)((unsigned char *)object + 0xa0) = -1;
    fn_800F6B54(object, 0);
    *(float *)((unsigned char *)object + 0xac) = lbl_80202B58[0];
    ++((unsigned char *)object)[0x90];
}

void fn_800F6704(void *object)
{
    extern float fn_800F6964(float);
    extern void fn_800F6A1C(void *);
    extern unsigned char fn_800F6B10(void *);
    extern float fn_800E94BC(float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_80202B5C[], lbl_80202B68[], lbl_80202B6C[];
    extern const float lbl_80202B70[], lbl_80202B80[];
    extern const double lbl_80202B78[];
    unsigned char *p = object;
    void *linked = *(void **)(p + 0x250);
    int state = p[0x91];
    float target;
    short i;
    struct Table {
        unsigned char pad[0x2b4];
        signed char entries[6];
    };

    if (state > 4)
        goto done;
    switch (state) {
    case 2:
    case 3:
    case 4:
        goto update;
    default:
        break;
    }
    if (state == 0)
        goto done;
    if (state != 1)
        goto done;
    fn_800F6A1C(object);
    goto done;

update:
    switch (p[0x92]) {
    case 0:
        if (state == 2) {
            target = fn_800F6964(*(float *)(p + 0x74)) + lbl_80202B5C[0];
        } else {
            for (i = 0; i < 6; i++) {
                if (((struct Table *)p)->entries[i] == *(short *)(p + 0xa0))
                    break;
            }
            target = i * lbl_80202B68[0] + lbl_80202B5C[0];
            if (p[0x91] == 4) {
                *(float *)(p + 0x74) = target;
            } else {
                if (target < *(float *)(p + 0x74))
                    target += lbl_80202B6C[0];
                if (fn_800F6B10(object) != i) {
                    fn_800F6A1C(object);
                    break;
                }
            }
        }
        if (p[0x91] != 4)
            *(float *)(p + 0x74) +=
                fn_800E94BC(*(float *)(p + 0x74), target, lbl_80202B70[0]);
        if (__builtin_fabs(*(float *)(p + 0x74) - target) <= lbl_80202B78[0] || p[0x91] == 4) {
            if (linked != 0)
                fn_80129E1C(linked, 0, 0);
            *(float *)(p + 0x74) = target;
            ++p[0x92];
        }
        break;
    case 1:
        *(float *)(p + 0xb0) = lbl_80202B80[0];
        target = fn_800F6964(*(float *)(p + 0x74));
        *(float *)(p + 0x74) +=
            fn_800E94BC(*(float *)(p + 0x74), target, lbl_80202B70[0]);
        if (__builtin_fabs(*(float *)(p + 0x74) - target) <= lbl_80202B78[0]) {
            *(float *)(p + 0x74) = target;
            fn_800FE8C0(object, 1, 5);
        }
        break;
    }

done:
    *(short *)(p + 0xa2) = fn_800F6B10(object);
}

void fn_800F694C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F6958(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

float fn_800F6964(float angle)
{
    float result;
    result = (unsigned int)((angle + 0.5235987901687622f) * 6.0f / 6.2831854820251465f) * 1.0471975803375244f;
    if (__builtin_fabs(result) <= 1.1920928955078125e-7)
        result = 0.0f;
    return result;
}

void fn_800F6A1C(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_803381FC;
    extern const float lbl_80202BB4[], lbl_80202BB8[], lbl_80202BBC[], lbl_80202BC0[];
    extern const float lbl_80202BC4[], lbl_80202BC8[], lbl_80202BCC[];
    extern float fn_800EA358(float);
    unsigned char *p = object;
    unsigned char *context = lbl_803381B0;
    unsigned char *linked = *(unsigned char **)(p + 0x250);
    float delta = lbl_803381FC;

    if (*(unsigned int *)(context + 0xaa4) & 0x40000000)
        delta /= lbl_80202BB4[0];
    *(float *)(p + 0xac) = lbl_80202BB8[0];
    if ((*(unsigned int *)(linked + 0xa14) & 0x200000) &&
        !(*(unsigned int *)(context + 0xa70) & 0x08000000)) {
        if (*(unsigned int *)(context + 0xaa4) & 0x08000000)
            *(float *)(p + 0xac) = lbl_80202BBC[0];
        else
            *(float *)(p + 0xac) = lbl_80202BC0[0];
    }
    *(float *)(p + 0xb0) += (*(float *)(p + 0xac) + *(float *)(p + 0xac)) * delta;
    if (*(float *)(p + 0xb0) > *(float *)(p + 0xac) * lbl_80202BC4[0])
        *(float *)(p + 0xb0) = *(float *)(p + 0xac) * lbl_80202BC4[0];
    *(float *)(p + 0x74) += (*(float *)(p + 0xb0) * lbl_80202BC8[0] / lbl_80202BCC[0]) * delta;
    *(float *)(p + 0x74) = fn_800EA358(*(float *)(p + 0x74));
}

unsigned char fn_800F6B10(void *object)
{
    extern float fn_800F6964(float);
    extern float fn_800EA358(float);
    extern const float lbl_80202BD0[];
    return (unsigned char)(int)(fn_800EA358(fn_800F6964(
        *(float *)((unsigned char *)object + 0x74))) / lbl_80202BD0[0]);
}

void fn_800F6B54(void *object, int row)
{
    extern int fn_8019D630(void);
    struct OmShuffleTable { unsigned char values[18]; };
    extern const struct OmShuffleTable lbl_80202BD4;
    struct OmShuffleTable table = lbl_80202BD4;
    struct OmShuffleObject {
        unsigned char pad[0x2ac];
        unsigned char order[6];
        unsigned char gap[2];
        unsigned char values[6];
        unsigned char gap2[5];
        unsigned char count;
    } *p = object;
    short i;
    short limit = 6;
    unsigned char slot;

    for (i = 0; i <= 5; i++) {
        p->order[i] = i;
        p->values[i] = 0;
    }
    {
        unsigned char *values = p->values;
        for (i = 0; i < limit; i++) {
            slot = (unsigned int)fn_8019D630() % 6;
            while (values[slot] != 0) {
                slot++;
                if (slot > 5)
                    slot = 0;
            }
            /* Keep these scopes for ProDG's store scheduling and register allocation. */
            do {
                do {
                    do {
                        values[slot] = table.values[i + row * 6];
                    } while (0);
                } while (0);
            } while (0);
        }
    }
    p->count = 6;
}

void fn_800F6C50(void *object)
{
    extern void (*lbl_8022610C[])(void *);
    lbl_8022610C[((unsigned char *)object)[0x90]](object);
}

void fn_800F6C88(void *object)
{
    extern void fn_800FE8C0(void *, int, int);
    *(unsigned int *)((unsigned char *)object + 0x8c) &= ~0x9000u;
    *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x10;
    *(unsigned int *)((unsigned char *)object + 0x17c) &= ~0x80000000u;
    *(unsigned int *)((unsigned char *)object + 0x17c) |= 0x40000000;
    ((unsigned char *)object)[0x277] = 0xc8;
    fn_800FE8C0(object, 1, 0);
}

void fn_800F6CE0(void *object)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80202BE8[], lbl_80202BEC[], lbl_80202BF0[], lbl_80202BF4[];
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    float matrix[12];
    float offset[3];
    Vector rotation;
    unsigned char *p = object;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *linked = *(unsigned char **)(p + 0x250);

    if (*(float *)(p + 0xa4) >= lbl_80202BE8[0]) {
        *(unsigned int *)(p + 0x17c) |= 0x80000000u;
        *(unsigned int *)(p + 0x17c) &= ~0x40000000u;
    }
    *(float *)(p + 0xa4) += delta;
    *(float *)(p + 0xa8) += delta;
    if (*(float *)(p + 0xa8) >= lbl_80202BE8[0] && linked != 0) {
        fn_800EA618(p + 0x250, 0, 0);
        *(unsigned int *)(p + 0x8c) |= 0x40000;
        p[0x794] = linked[0x794];
        *(float *)(p + 0x6c) = *(float *)(linked + 0x6c);
        *(float *)(p + 0x70) = *(float *)(linked + 0x70);
        *(float *)(p + 0x74) = *(float *)(linked + 0x74);
        offset[0] = lbl_80202BEC[0];
        offset[1] = lbl_80202BEC[0];
        offset[2] = lbl_80202BF0[0];
        rotation = *(Vector *)(p + 0x6c);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, offset, offset);
        *(float *)(p + 0x60) = *(float *)(linked + 0x60) + offset[0];
        *(float *)(p + 0x64) = *(float *)(linked + 0x64) + offset[1];
        *(float *)(p + 0x68) = *(float *)(linked + 0x68) + offset[2];
    }
    if (*(float *)(p + 0xa8) >= lbl_80202BF4[0])
        fn_800FE8C0(p, 2, 0);
}

void fn_800F6E58(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80202BF8[];
    float delta = *(float *)(lbl_803381B0 + 0x52484) * lbl_80202BF8[0];
    *(float *)((unsigned char *)object + 0x78) += delta;
    *(float *)((unsigned char *)object + 0x7c) += delta;
    *(float *)((unsigned char *)object + 0x80) += delta;
    ((unsigned char *)object)[0x277] -= 15;
    if (((unsigned char *)object)[0x277] < 15)
        fn_8019C7CC(object);
}

void fn_800F6ECC(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80202C00[], lbl_80202C04[], lbl_80202C08[];
    extern void (*lbl_80226150[])(void *);
    unsigned char *p = object;
    unsigned int flags = *(unsigned int *)(lbl_803381B0 + 0xa80);
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    if ((flags & 0x2000) == 0) {
        *(float *)(p + 0x7b0) -= delta * lbl_80202C00[0];
        if (*(float *)(p + 0x7b0) < lbl_80202C04[0])
            *(float *)(p + 0x7b0) = lbl_80202C04[0];
        *(float *)(p + 0x64) += *(float *)(p + 0x7b0) * delta;
        *(float *)(p + 0x64) -= *(float *)(p + 0x7b0) * delta;
        *(float *)(p + 0x7b0) += lbl_80202C08[0];
    }
    lbl_80226150[p[0x90]](object);
}

void fn_800F6F70(void *object)
{
    extern void fn_800FE8C0(void *, int, int);
    *(unsigned int *)((unsigned char *)object + 0x8c) &= ~0x9000u;
    *(float *)((unsigned char *)object + 0xa4) = 0.0f;
    fn_800FE8C0(object, 1, 0);
}

void fn_800F6FBC(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80226118[];
    extern const float lbl_80202C10[], lbl_80202C14[], lbl_80202C18[];
    extern const float lbl_80202C1C[], lbl_80202C20[], lbl_80202C24[];
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *p = object;

    *(float *)(p + 0xa4) += *(float *)(lbl_803381B0 + 0x52484);
    *(float *)(p + 0x6c) += lbl_80202C10[0];
    while (*(float *)(p + 0x6c) >= lbl_80202C14[0])
        *(float *)(p + 0x6c) -= lbl_80202C18[0];
    while (*(float *)(p + 0x6c) <= lbl_80202C1C[0])
        *(float *)(p + 0x6c) += lbl_80202C18[0];
    *(float *)(p + 0x70) += lbl_80202C10[0];
    while (*(float *)(p + 0x70) >= lbl_80202C14[0])
        *(float *)(p + 0x70) -= lbl_80202C18[0];
    while (*(float *)(p + 0x70) <= lbl_80202C1C[0])
        *(float *)(p + 0x70) += lbl_80202C18[0];
    fn_800DD9A0(p, lbl_80226118);
    switch (p[0x91]) {
    case 0:
        *(float *)(p + 0x26c) = *(float *)(p + 0x270);
        if (*(float *)(p + 0x270) < lbl_80202C20[0])
            p[0x91] = 1;
        else
            p[0x91] = 3;
        break;
    case 1:
        *(float *)(p + 0x68) += *(float *)(p + 0x270);
        *(float *)(p + 0x270) += lbl_80202C24[0];
        if (*(float *)(p + 0x26c) * *(float *)(p + 0x270) < lbl_80202C20[0])
            fn_800FE8C0(p, 2, 0);
        break;
    case 2:
        *(float *)(p + 0x68) -= *(float *)(p + 0x270);
        *(float *)(p + 0x270) -= lbl_80202C24[0];
        if (*(float *)(p + 0x270) < *(float *)(p + 0x26c))
            fn_800FE8C0(p, 2, 0);
        break;
    case 3:
        *(float *)(p + 0x68) += *(float *)(p + 0x270);
        *(float *)(p + 0x270) -= lbl_80202C24[0];
        if (*(float *)(p + 0x26c) * *(float *)(p + 0x270) < lbl_80202C20[0])
            fn_800FE8C0(p, 2, 0);
        break;
    case 4:
        *(float *)(p + 0x68) -= *(float *)(p + 0x270);
        *(float *)(p + 0x270) += lbl_80202C24[0];
        if (*(float *)(p + 0x270) > *(float *)(p + 0x26c))
            fn_800FE8C0(p, 2, 0);
        break;
    }
}

void fn_800F724C(void *object)
{
    float alpha = (float)((unsigned char *)object)[0x277] - 12.8f;
    if (alpha <= 0.0f) {
        ((unsigned char *)object)[0x277] = 0;
        fn_8019C7CC(object);
    } else {
        ((unsigned char *)object)[0x277] = (unsigned char)(int)alpha;
    }
}

void fn_800F72D0(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338200;
    extern void (*lbl_8022615C[])(void *);

    lbl_80338200 = *(float *)(lbl_803381B0 + 0x52484);
    lbl_8022615C[((unsigned char *)object)[0x90]](object);
}

void fn_800F731C(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char *lbl_80338248;

    struct Object {
        unsigned char pad0[0x64];
        float y;
        unsigned char pad68[0x24];
        unsigned int flags;
        unsigned char state;
        unsigned char pad91[0x1e6];
        unsigned char alpha;
    };
    struct Object *obj = object;
    struct Context {
        unsigned char pad0[0xdf20];
        unsigned int flags;
        unsigned char pade[0x52424 - 0xdf24];
        float position;
    };
    struct Effects {
        unsigned char pad0[0x10];
        unsigned int first;
        unsigned int second;
    };

    obj->alpha = 0xe0;
    obj->flags |= 0x10;
    ((struct Context *)lbl_803381B0)->position =
        obj->y;
    ((struct Context *)lbl_803381B0)->flags |= 2;
    ((struct Effects *)lbl_80338248)->first = 0xa0;
    ((struct Context *)lbl_803381B0)->flags |= 4;
    ((struct Effects *)lbl_80338248)->second = 0x7d4400;
    obj->state++;
}

void fn_800F7384(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8019D984(void);
    extern void fn_800E9730(void *, float *, int, int);
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    extern const float lbl_80202C38[], lbl_80202C3C[], lbl_80202C40[];
    extern const float lbl_80202C44[], lbl_80202C48[], lbl_80202C4C[];
    unsigned char *p = object;
    unsigned char *context = lbl_803381B0;
    unsigned int stage = *(unsigned int *)(context + 0xc8c) & 0xffff0000;
    float delta[3];
    unsigned char *context2;

    if (stage == 0x01000000 && !(*(unsigned int *)(context + 0xab0) & 0x00800000))
        return;
    if (stage == 0x04000000 && !(*(unsigned int *)(context + 0xab0) & 0x00800000))
        return;
    switch (fn_8019D984()) {
    case 0:
        *(float *)(p + 0x64) += lbl_80202C38[0];
        break;
    case 1:
        *(float *)(p + 0x64) += lbl_80202C3C[0];
        break;
    case 2:
        *(float *)(p + 0x64) += lbl_80202C40[0];
        break;
    }
    if (*(float *)(p + 0x64) > lbl_80202C44[0])
        *(float *)(p + 0x64) = lbl_80202C44[0];
    if (*(float *)(p + 0x64) < lbl_80202C48[0])
        *(float *)(p + 0x64) = lbl_80202C48[0];
    context2 = lbl_803381B0;
    *(float *)(context2 + 0x52424) = *(float *)(p + 0x64);
    if ((*(unsigned int *)(context2 + 0xc8c) & 0xffff0000) == 0x04000000) {
        delta[1] = *(float *)(p + 0x64) - *(float *)(p + 0x260);
        delta[2] = delta[0] = lbl_80202C4C[0];
        fn_800E9730(*(void **)(p + 0x304), delta, 1, 0);
    }
    fn_801A7E7C(object, 0x10, 2, 4, 0x18, 0x10);
}

void fn_800F74E8(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F74F4(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F7500(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338204;
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern void (*lbl_802261DC[])(void *);
    unsigned char *p = object;
    void *table;
    short count;
    float bound;

    lbl_80338204 = *(float *)(lbl_803381B0 + 0x52484);
    fn_800DDBAC(3, object, &table, &count);
    if (*(float *)(p + 0x64) > *(float *)(p + 0x2e0))
        *(float *)(p + 0x64) = *(float *)(p + 0x2e0);
    bound = *(float *)(p + 0x2d4);
    *(float *)(p + 0x64) = *(float *)(lbl_803381B0 + 0x52424);
    bound -= *(float *)((unsigned char *)table + 8) -
        *(float *)((unsigned char *)table + 0x20);
    if (*(float *)(p + 0x64) < bound)
        *(float *)(p + 0x64) = bound;
    lbl_802261DC[p[0x90]](object);
}

void fn_800F75B4(void *object)
{
    extern void fn_800DDA94(void *, void *, int);
    extern unsigned char lbl_8022616C[];
    extern unsigned char lbl_802261A4[];

    *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x1b000;
    fn_800DDA94(object, lbl_8022616C, 1);
    fn_800DDA94(object, lbl_802261A4, 1);
    ++((unsigned char *)object)[0x90];
}

void fn_800F761C(void *object)
{
    extern void fn_800E9730(void *, float *, int, int);
    float delta[3];

    delta[1] = *(float *)((unsigned char *)object + 0x64) -
        *(float *)((unsigned char *)object + 0x260);
    delta[2] = delta[0] = 0.0f;
    fn_800E9730(*(void **)((unsigned char *)object + 0x304), delta, 1, 0);
}

void fn_800F766C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F7678(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F7684(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338208;
    extern void (*lbl_802261EC[])(void *);
    lbl_80338208 = *(float *)(lbl_803381B0 + 0x52484);
    lbl_802261EC[((unsigned char *)object)[0x90]](object);
}

void fn_800F76D0(void *object)
{
    struct ActorModelMotionVectors;
    extern void fn_801A8ABC(struct ActorModelMotionVectors *, float *, float *);
    extern const float lbl_80202C54[], lbl_80202C58[], lbl_80202C5C[];
    float position[3];
    float direction[3];
    unsigned char *p = object;

    *(unsigned int *)(p + 0x8c) |= 0x10;
    p[0x277] = 0xe0;
    position[0] = lbl_80202C54[0];
    position[1] = lbl_80202C54[0];
    position[2] = lbl_80202C54[0];
    direction[0] = lbl_80202C58[0];
    direction[1] = lbl_80202C5C[0];
    direction[2] = lbl_80202C58[0];
    fn_801A8ABC(object, position, direction);
    ++p[0x90];
    *(short *)(p + 0x9e) = 1;
}

void fn_800F775C(void *object)
{
    struct ActorModelChainLink;
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338208;
    extern int fn_8019D984(void);
    extern int fn_8019D630(void);
    extern void fn_801C86F8(void *, float, float, float);
    extern void fn_8012A688(int *, int, void *, int, int);
    extern int fn_80126AC0(unsigned int, unsigned int);
    extern void fn_8012A7CC(int *, void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_801A5AB4(struct ActorModelChainLink *);
    extern void *fn_8019D610(void *, int);
    extern int fn_800DEB10(float *, float *, float *, float *, float *, int);
    extern void fn_8018F10C(int, void *, float, unsigned int, unsigned int, int, float);
    extern void fn_8018F408(int, void *, float, unsigned int, int);
    typedef struct { short id[4][3]; } EffectTable;
    extern const EffectTable lbl_80202C60[];
    unsigned char *p = object;
    float point[3];
    float normal[3];
    float position[3];
    EffectTable table = lbl_80202C60[0];
    unsigned char *context = lbl_803381B0;
    unsigned int stage = *(unsigned int *)(context + 0xc8c) & 0xffff0000;
    int state, count;
    short i;
    unsigned char *first, *second;
    float ratio;
    register float step asm("fr12");
    short distance;

    if (stage == 0x01000000 && !(*(unsigned int *)(context + 0xab0) & 0x00800000))
        return;
    if (stage == 0x04000000 && !(*(unsigned int *)(context + 0xab0) & 0x00800000))
        return;
    state = fn_8019D984();
    switch (state) {
    case 0: *(float *)(p + 0xa4) += 0.05f; break;
    case 1: *(float *)(p + 0xa4) += 0.1f; break;
    case 2: *(float *)(p + 0xa4) += 0.01f; break;
    }
    *(unsigned int *)(p + 0x178) |= 0x10;
    if (*(float *)(p + 0xa4) > 1.0f)
        *(float *)(p + 0xa4) = 0.0f;
    fn_801C86F8(p + 0x27c, 0.0f, -*(float *)(p + 0xa4), 1.0f);
    if (*(unsigned int *)(p + 0x804) & 0x40000000) {
        fn_8012A688((int *)(p + 0x848), 0, object, 0, 0);
        fn_8012A7CC((int *)(p + 0x848), p + 0x19c, 0xa0,
            (short)fn_80126AC0((unsigned short)*(signed char *)(p + 0x795), 0));
        fn_8012A688((int *)(p + 0x84c), 1, object, 0, 0);
        fn_8012A7CC((int *)(p + 0x84c), p + 0x19c, 0xa0,
            (short)fn_80126AC0((unsigned short)*(signed char *)(p + 0x795), 1));
        if (fn_8019D984() == 1) {
            *(float *)(p + 0xac) -= 1.0f;
            if (*(float *)(p + 0xac) <= 0.0f) {
                *(float *)(p + 0xac) = 30.0f;
                fn_80129E1C(object, (unsigned char)((unsigned int)fn_8019D630() % 3) + 2, 0);
            }
        } else {
            *(float *)(p + 0xac) = 0.0f;
        }
    }
    if (p[0x95] == 0) {
        switch (state) {
        case 0: *(float *)(p + 0x78) += -0.01f; break;
        case 1: *(float *)(p + 0x78) += 0.02f; break;
        case 2: *(float *)(p + 0x78) += -0.02f; break;
        }
        if (*(float *)(p + 0x78) >= 3.0f)
            *(float *)(p + 0x78) = 3.0f;
        if (*(float *)(p + 0x78) <= 1.0f)
            *(float *)(p + 0x78) = 1.0f;
        step = lbl_80338208;
        *(float *)(p + 0x7c) = *(float *)(p + 0x78);
        *(float *)(p + 0x80) = *(float *)(p + 0x78) * 0.8f;
        *(float *)(p + 0xa8) += step;
        if (*(float *)(p + 0xa8) >= 10.0f) {
            *(float *)(p + 0xa8) = 0.0f;
            count = fn_801A5AB4(object);
            for (i = 0; i < count - 1; ++i) {
                first = fn_8019D610(*(void **)(p + 0x84), i);
                second = fn_8019D610(*(void **)(p + 0x84), i + 1);
                point[0] = 0.0f;
                point[1] = *(float *)(lbl_803381B0 + 0x52424);
                point[2] = 0.0f;
                normal[0] = 0.0f;
                normal[1] = 1.0f;
                normal[2] = 0.0f;
                if (fn_800DEB10((float *)(first + 0xa0), (float *)(second + 0xa0), point, normal, position, 0)) {
                    ratio = (*(float *)(p + 0x78) - 1.0f) * 0.5f;
                    distance = (short)(ratio * 10.0f + 15.0f);
                    position[1] -= 20.0f;
                    fn_8018F10C(table.id[*(short *)(p + 0x9e)][1], position,
                        ratio * 0.5f + 1.0f, 0xf8, 6,
                        distance, 1.0f);
                    if (++*(short *)(p + 0x9c) > 5) {
                        *(short *)(p + 0x9c) = 0;
                        fn_8018F408(table.id[*(short *)(p + 0x9e)][2], position,
                            0.2f, 0xf8, 1);
                    }
                    break;
                }
            }
        }
    }
}

void fn_800F7C20(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F7C2C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F7C38(void *object)
{
    extern unsigned char lbl_802261FC[];
    extern void fn_800DDA94(void *, void *, int);

    *(unsigned int *)((unsigned char *)object + 0x8c) =
        (*(unsigned int *)((unsigned char *)object + 0x8c) & ~4u) | 0x18000;
    fn_800DDA94(object, lbl_802261FC, 1);
    ++((unsigned char *)object)[0x90];
}

void fn_800F7C90(void *object) {
}

void fn_800F7C94(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F7CA0(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F7CAC(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338210;
    extern void (*lbl_8022627C[])(void *);

    lbl_80338210 = *(float *)(lbl_803381B0 + 0x52484);
    lbl_8022627C[((unsigned char *)object)[0x90]](object);
}

void fn_800F7CF8(void *object)
{
    extern unsigned char lbl_80226244[];
    extern void fn_800DDA94(void *, void *, int);

    *(unsigned int *)((unsigned char *)object + 0x8c) =
        (*(unsigned int *)((unsigned char *)object + 0x8c) | 0x18040u) & ~4u;
    if (((unsigned char *)object)[0x95] == 1) {
        fn_800DDA94(object, lbl_80226244, 1);
    }
    ++((unsigned char *)object)[0x90];
}

void fn_800F7D5C(void *object)
{
    typedef struct {
        unsigned int words[7];
        float x, y;
        unsigned int tail[5];
    } Record;
    extern const Record lbl_80202CB8, lbl_80202CF0;
    extern void fn_800DDA94(void *, void *, int);
    Record first = lbl_80202CB8;
    Record second = lbl_80202CF0;
    unsigned char *p = object;

    if (p[0x91] == 0) {
        if (p[0x95] == 0) {
            first.x = *(float *)(p + 0xa4);
            first.y = *(float *)(p + 0xa8);
            fn_800DDA94(object, &first, 1);
        }
        if (p[0x95] == 2) {
            second.x = *(float *)(p + 0xa4);
            second.y = *(float *)(p + 0xa8);
            fn_800DDA94(object, &second, 1);
        }
        ++p[0x91];
    }
}

void fn_800F7EB8(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F7EC4(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F7ED0(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338214;
    extern int fn_800DDBAC(int, void *, void **, short *);
    extern const float lbl_80202D28[], lbl_80202D2C[], lbl_80202D30[];
    extern void (*lbl_802262C4[])(void *);
    unsigned char *p = object;
    void *table;
    short count;
    float bound;

    lbl_80338214 = *(float *)(lbl_803381B0 + 0x52484);
    fn_800DDBAC(3, object, &table, &count);
    *(float *)(p + 0xac) -= lbl_80338214 * lbl_80202D28[0];
    if (*(float *)(p + 0xac) < lbl_80202D2C[0])
        *(float *)(p + 0xac) = lbl_80202D2C[0];
    *(float *)(p + 0x64) += *(float *)(p + 0xac) * lbl_80338214;
    if (*(float *)(p + 0x64) > *(float *)(p + 0x2e0))
        *(float *)(p + 0x64) = *(float *)(p + 0x2e0);
    if (*(unsigned int *)(p + 0x804) & 0x40000000u) {
        if (*(float *)(p + 0x64) <= *(float *)(lbl_803381B0 + 0x52424)) {
            *(float *)(p + 0x64) = *(float *)(lbl_803381B0 + 0x52424);
            *(float *)(p + 0xac) = lbl_80202D30[0];
        }
    }
    bound = *(float *)(p + 0x2d4) -
        (*(float *)((unsigned char *)table + 8) - *(float *)((unsigned char *)table + 0x20));
    if (*(float *)(p + 0x64) <= bound) {
        *(float *)(p + 0x64) = bound;
        *(float *)(p + 0xac) = lbl_80202D30[0];
    }
    lbl_802262C4[p[0x90]](object);
}

void fn_800F8000(void *object)
{
    extern void fn_800DDA94(void *, void *, int);
    extern unsigned char lbl_8022628C[];
    extern const float lbl_80202D34[];
    unsigned char *p = object;

    p[0x277] = 0;
    *(unsigned int *)(p + 0x8c) |= 0x1b010;
    **(unsigned int **)(p + 0x304) &= ~2u;
    fn_800DDA94(object, lbl_8022628C, 1);
    *(unsigned int *)(p + 0x8c) &= ~0x8000u;
    *(float *)(p + 0xa8) = *(float *)(p + 0xa4) = lbl_80202D34[0];
    ++p[0x90];
}

void fn_800F8088(void *object)
{
    extern void fn_800E9730(void *, float *, int, int);
    extern float lbl_80338214;
    extern const float lbl_80202D38[], lbl_80202D3C[], lbl_80202D40[], lbl_80202D44[];
    unsigned char *p = object;
    float delta[3];
    int alpha;
    delta[0] = lbl_80202D38[0];
    delta[1] = *(float *)(p + 0x64) - *(float *)(p + 0x260);
    delta[2] = lbl_80202D38[0];
    fn_800E9730(*(void **)(p + 0x304), delta, 1, 0);
    switch (p[0x91]) {
    case 0:
        *(float *)(p + 0xa4) += lbl_80338214;
        **(unsigned int **)(p + 0x304) |= 2;
        *(float *)(p + 0xa8) = lbl_80202D38[0];
        *(unsigned int *)(p + 0x8c) |= 0x8000;
        ++p[0x91];
        break;
    case 1:
        *(float *)(p + 0xa8) += lbl_80338214 * lbl_80202D3C[0];
        if (*(float *)(p + 0xa8) >= lbl_80202D40[0]) {
            p[0x91]++;
            alpha = 255;
            goto store_alpha;
        } else {
            alpha = (int)*(float *)(p + 0xa8);
            goto store_alpha;
        }
        break;
    case 2:
        *(float *)(p + 0xa4) += lbl_80338214;
        if (*(float *)(p + 0xa4) > *(float *)(p + 0x78) * lbl_80202D44[0]) {
            ++p[0x91];
            *(float *)(p + 0xa8) = lbl_80202D40[0];
        }
        break;
    case 3:
        *(float *)(p + 0xa8) -= lbl_80338214 * 2.0f;
        if (*(float *)(p + 0xa8) <= lbl_80202D38[0])
            fn_8019C7CC(object);
        else {
            alpha = (int)*(float *)(p + 0xa8);
            goto store_alpha;
        }
        break;
    }
    return;
store_alpha:
    p[0x277] = alpha;
}

void fn_800F8218(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F8224(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F8230(void *object)
{
    extern void (*lbl_802262D4[])(void *);
    lbl_802262D4[((unsigned char *)object)[0x90]](object);
}

void fn_800F8268(void *object)
{
    typedef struct { float x, y, z; } Vector;
    *(Vector *)((unsigned char *)object + 0x7AC) =
        *(Vector *)((unsigned char *)object + 0x60);
    ((unsigned char *)object)[0x90]++;
}

void fn_800F8298(void *object)
{
    extern int fn_80129D10(int, int);
    extern const float lbl_80202D48[], lbl_80202D4C[];
    extern const float lbl_80202D50[], lbl_80202D54[];
    unsigned char *p = object;

    switch (p[0x91]) {
    case 0:
        if (*(unsigned int *)(p + 0x790) & 0x40000) {
            fn_80129D10(1, 7);
            ++p[0x91];
        }
        break;
    case 1:
        *(float *)(p + 0x64) -= lbl_80202D48[0];
        if (*(float *)(p + 0x64) < *(float *)(p + 0x7b0) - lbl_80202D4C[0])
            ++p[0x91];
        break;
    case 2:
        *(float *)(p + 0x68) += lbl_80202D50[0];
        if (*(float *)(p + 0x68) > *(float *)(p + 0x7b4) + lbl_80202D54[0])
            ++p[0x91];
        break;
    }
}

void fn_800F8378(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F8384(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F8390(void *object)
{
    extern void (*lbl_802262E4[])(void *);
    lbl_802262E4[((unsigned char *)object)[0x90]](object);
}

void fn_800F83C8(void *object)
{
    typedef struct { float x, y, z; } Vector;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_80202D5C[];
    unsigned char *actor;
    unsigned char *p = object;

    actor = fn_8009F3C4(-1, 0x6b707, 0xc7, 0, 0.0f, 255,
                          0.0f, 0.0f, 0.0f, 2, 255, 0);
    *(void **)(p + 0x808) = actor;
    if (actor != 0) {
        *(Vector *)(actor + 0x60) = *(Vector *)(p + 0x60);
        *(float *)(actor + 0x64) = *(float *)(p + 0x64) - lbl_80202D5C[0];
        *(unsigned int *)(actor + 0x7a8) &= ~1u;
        fn_800FE8C0(object, 1, 0);
    } else {
        fn_800FE8C0(object, 2, 0);
    }
}

void fn_800F84A0(void *object)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80202D60[], lbl_80202D64[];
    extern const float lbl_80202D68[], lbl_80202D6C[];
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *p = object;
    unsigned char *actor = *(unsigned char **)(p + 0x808);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (p[0x91]) {
    case 0:
        *(float *)(p + 0x60) -= step * lbl_80202D60[0];
        *(Vector *)(actor + 0x60) = *(Vector *)(p + 0x60);
        *(float *)(actor + 0x64) = *(float *)(p + 0x64) - lbl_80202D64[0];
        if (*(float *)(p + 0x60) < lbl_80202D68[0]) {
            *(float *)(p + 0x60) = lbl_80202D68[0];
            ++p[0x91];
        }
        break;
    case 1:
        *(Vector *)(actor + 0x60) = *(Vector *)(p + 0x60);
        *(float *)(actor + 0x64) = *(float *)(p + 0x64) - lbl_80202D64[0];
        ++*(short *)(p + 0x9c);
        if (*(short *)(actor + 0x6ea) > 0 || *(short *)(p + 0x9c) > 300) {
            *(unsigned int *)(actor + 0x7a8) |= 1;
            *(void **)(p + 0x808) = 0;
            ++p[0x91];
        }
        break;
    case 2:
        *(float *)(p + 0x60) -= step * lbl_80202D60[0];
        if (*(float *)(p + 0x60) < lbl_80202D6C[0])
            fn_800FE8C0(object, 2, 0);
        break;
    }
}

void fn_800F8614(void *object)
{
    fn_8019C7CC(object);
}

void fn_800F8634(void *object)
{
    extern void (*lbl_802262F0[])(void *);
    lbl_802262F0[((unsigned char *)object)[0x90]](object);
}

void fn_800F866C(void *object)
{
    typedef struct { float x, y, z; } Vector;
    extern void *memset_like();
    extern int fn_80192A6C(void);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_802C6280[];
    Vector zero;
    unsigned char *p = object;
    unsigned char *player = lbl_802C6280;
    Vector *v = &zero;
    unsigned char *child;

    memset_like(v, 0, sizeof(zero));
    if (fn_80192A6C() == 0)
        *(unsigned int *)(player + 0x17c) &= ~0x70000000u;
    fn_800EA618(p + 0x250, player, 4);
    *(unsigned int *)(p + 0x8c) |= 0x700;
    *(unsigned int *)(p + 0x8c) &= ~0x40000u;
    *(Vector *)(p + 0x19c) = *v;
    *(Vector *)(p + 0x184) = *(Vector *)(p + 0x19c);
    *(Vector *)(p + 0x60) = *(Vector *)(p + 0x184);
    child = fn_800F47C8(-1, 7, 0xdd, 0, 0.0f, 255,
                       0.0f, 0.0f, 0.0f, 0x202, 0);
    if (child != 0) {
        *(unsigned int *)(child + 0x8c) &= ~0x40700u;
        *(unsigned int *)(child + 0x8c) |= 0x10;
        fn_800EA618(child + 0x250, p, 3);
        if (fn_80192A6C() != 0)
            *(unsigned int *)(child + 0x8c) &= ~4u;
    }
    if (fn_80192A6C() != 0)
        *(unsigned int *)(p + 0x8c) &= ~4u;
    fn_800FE8C0(p, 1, 0);
}

void fn_800F87D4(void *object)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern int fn_80192A6C(void);
    unsigned char *player = lbl_802C6280;

    if (fn_80192A6C() == 0) {
        *(unsigned int *)(player + 0x17c) &= ~0x70000000u;
    }
    if ((*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000u) == 0) {
        fn_8019C7CC(object);
    }
}

void fn_800F8834(void *object)
{
    extern void (*lbl_802262F8[])(void *);
    lbl_802262F8[((unsigned char *)object)[0x90]](object);
}

void fn_800F886C(void *object)
{
    *(short *)((unsigned char *)object + 0x9c) = 0;
    *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x10;
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F888C(void *object)
{
    unsigned char *bytes = object;
    bytes[0x277] = (*(unsigned char **)(bytes + 0x250))[0x277];
    switch (*(short *)(bytes + 0x9c)) {
    case 0:
        *(unsigned int *)(bytes + 0x17c) |= 0x80000000u;
        *(unsigned int *)(bytes + 0x17c) &= ~0x60000000u;
        ++*(short *)(bytes + 0x9c);
        break;
    case 1:
        *(unsigned int *)(bytes + 0x17c) &= ~0x80000000u;
        *(unsigned int *)(bytes + 0x17c) |= 0x40000000u;
        *(unsigned int *)(bytes + 0x17c) &= ~0x20000000u;
        ++*(short *)(bytes + 0x9c);
        break;
    case 2:
        *(unsigned int *)(bytes + 0x17c) &= ~0xc0000000u;
        *(unsigned int *)(bytes + 0x17c) |= 0x20000000u;
        *(short *)(bytes + 0x9c) = 0;
        break;
    }
}

void fn_800F891C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F8928(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F8934(void *object)
{
}

void fn_800F8938(void *object)
{
    extern void (*lbl_80226314[])(void *);
    lbl_80226314[((unsigned char *)object)[0x90]](object);
}

void fn_800F8970(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F897C(void *object) {
}

void fn_800F8980(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F898C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F8998(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

extern int fn_800E36CC(unsigned char *entity);

void fn_800F89A4(unsigned char *entity)
{
    fn_800E36CC(entity);
}
