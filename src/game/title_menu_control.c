#include "include_asm.h"

extern unsigned char lbl_8030BAE0[];
extern unsigned char *lbl_80338244;
extern unsigned char *lbl_803381B0;
extern void memset_like(void *, int, int, ...);
extern void fn_8019DA00(void);
extern void fn_800E3330(int);

void fn_8019D9AC(void)
{
    unsigned char *work = lbl_8030BAE0;
    memset_like(work, 0, 0x294);
    lbl_80338244 = work;
    *(float *)(lbl_803381B0 + 0x52478) = 1.0f;
    for (;;) {
        fn_8019DA00();
        fn_800E3330(1);
    }
}

extern void (*lbl_8024A9DC[])(void);
extern void fn_8019DA58(void);
extern void fn_800C46C4(void);

void fn_8019DA00(void)
{
    lbl_8024A9DC[*(signed char *)lbl_80338244]();
    if ((*(unsigned int *)(lbl_80338244 + 0x34) & 1) == 0) {
        fn_8019DA58();
    }
    fn_800C46C4();
}

extern unsigned char lbl_8024AA14[][3];

static inline void scroll_item(unsigned char *item, unsigned char *work, float width, float height, float duration)
{
        float x = *(float *)(item + 0x80);
        float y = *(float *)(item + 0x84);
        *(float *)(item + 0x40) = x - (float)*(int *)(work + 0x2c) * width / duration;
        *(float *)(item + 0x44) = y + (float)*(int *)(work + 0x2c) * height / duration;
}

void fn_8019DA58(void)
{
    unsigned char *color;
    int i;
    float blend;
    {
    unsigned char *work = lbl_80338244;
    unsigned char *item;
    for (i = 0; i < 4 && (item = ((unsigned char **)(work + 0x44))[i]) != 0; ++i) {
        register float height asm("fr9") = 448.0f;
        scroll_item(item, work, 512.0f, height, 600.0f);
    }
    }
    {
    unsigned char *work = lbl_80338244;
    unsigned char *item;
    if (++*(int *)(work + 0x2c) > 600) {
        for (i = 0; i < 4 && (item = ((unsigned char **)(work + 0x44))[i]) != 0; ++i) {
            *(float *)(item + 0x40) = *(float *)(item + 0x80);
            *(float *)(item + 0x44) = *(float *)(item + 0x84);
        }
        *(int *)(lbl_80338244 + 0x2c) = 0;
    }
    }
    {
    unsigned char *work = lbl_80338244;
    color = *(unsigned char **)(work + 0x40);
    *(int *)(work + 0x30) += 3;
    i = (*(int *)(work + 0x30) >> 8) & 15;
    if (i > 5) {
        *(int *)(work + 0x30) &= 255;
        i = 0;
    }
    }
    blend = (float)(int)lbl_80338244[0x33] * 0.00390625f;
    if (color != 0) {
        *(float *)(color + 0xa8) = (float)(unsigned int)lbl_8024AA14[i][0] * (1.0f - blend) + (float)(unsigned int)lbl_8024AA14[i + 1][0] * blend;
        *(float *)(color + 0xac) = (float)(unsigned int)lbl_8024AA14[i][1] * (1.0f - blend) + (float)(unsigned int)lbl_8024AA14[i + 1][1] * blend;
        *(float *)(color + 0xb0) = (float)(unsigned int)lbl_8024AA14[i][2] * (1.0f - blend) + (float)(unsigned int)lbl_8024AA14[i + 1][2] * blend;
    }
}

extern int fn_801A3D84(void);

extern void title_data_load(void);

extern unsigned int lbl_803381B4;

extern unsigned int fn_8000ACA4(void *, void *, int, int);

extern int fn_8000B844(int, unsigned int *, unsigned int *, unsigned int *);

extern unsigned char lbl_8020D814[];

extern void fn_800C468C(int);

extern void *fn_800E1464(void *, int, void *);

extern void fn_800C4898(void *, int);

extern signed char *lbl_80338100;

void fn_8019DCEC(void)
{
    unsigned char *work = lbl_80338244;
    int result;
    switch (*(signed char *)(work + 1)) {
    case 0:
        ++work[1];
        break;
    case 1:
        if (fn_801A3D84() != 0) {
            ++lbl_80338244[1];
            if (lbl_803381B4 & 0x2000) {
                title_data_load();
                lbl_80338244[0] = 2;
                lbl_80338244[1] = 0;
                lbl_80338244[2] = 0;
            }
        }
        break;
    case 2:
        result = fn_8000ACA4(lbl_8020D814, (void *)0x811f8000, 0x600000, 1);
        work = lbl_80338244;
        *(int *)(work + 0x38) = result;
        ++work[1];
    case 3:
        result = fn_8000B844(*(int *)(lbl_80338244 + 0x38), 0, 0, 0);
        if (result == 1) {
            fn_800C468C(0);
            fn_800C4898(fn_800E1464((void *)0x811f8000, 2, 0), 1);
            memset_like(lbl_80338100, 0, 0x6c);
            {
                struct TitleLoadReset {
                    unsigned char state;
                    unsigned char padding[0x13];
                    float timer;
                } *loaded = (struct TitleLoadReset *)lbl_80338244;
                loaded->state = 1;
                loaded->timer = 0.0f;
                lbl_80338244[1] = 0;
                lbl_80338244[2] = 0;
            }
        }
        break;
    }
}

extern void fn_8011B8BC(int);

extern int fn_800081F4(void);

extern void fn_80009A7C(void);

extern void title_data_load(void);

extern unsigned int lbl_803381B4;

void fn_8019DE58(void)
{
    unsigned char *work;
    fn_8011B8BC(0);
    work = lbl_80338244;
    switch (*(signed char *)(work + 1)) {
    case 0:
        if (fn_800081F4() != 0) {
            unsigned int *flags = &lbl_803381B4;
            *flags |= 0x2000;
            ++lbl_80338244[1];
        }
        break;
    case 1:
        ++work[1];
        *(float *)(work + 0x14) = 90.0f;
    case 2: {
        unsigned char *timer_work = lbl_80338244;
        if ((*(float *)(timer_work + 0x14) -= 1.0f) > 0.0f)
            fn_80009A7C();
        else
            ++timer_work[1];
        break;
    }
    case 3: {
        unsigned char *load_work;
        title_data_load();
        load_work = lbl_80338244;
        *(float *)(load_work + 0x14) = 0.0f;
        ++load_work[0];
        lbl_80338244[1] = 0;
        lbl_80338244[2] = 0;
        break;
    }
    }
}

extern int fn_800E0C94(void);
extern void fn_800E4CEC(int movie);

void fn_8019DF60(void)
{
    if (*(signed char *)(lbl_80338244 + 1) == 0) {
        ++lbl_80338244[1];
    } else if (*(signed char *)(lbl_80338244 + 1) == 1) {
        if (fn_800E0C94() != 0)
            ++lbl_80338244[1];
    } else {
        unsigned char *work;
        fn_800E4CEC(1);
        work = lbl_80338244;
        *(int *)(work + 0xc) = 0;
        ++work[0];
        lbl_80338244[1] = 0;
        lbl_80338244[2] = 0;
        lbl_80338244[4] = 0;
    }
}

void fn_8019DFFC(void)
{
    extern void *fn_800C5228(int, int, float *, int);
    struct TitleInitPosition {
        float x, y, z;
    } position;
    switch (*(signed char *)(lbl_80338244 + 1)) {
    case 0: {
        unsigned char *work = lbl_80338244;
        *(int *)(work + 0x30) = 0;
        ++work[1];
    }
    /* Fall through to create the menu effects. */
    case 1:
        position.x = 244.0f;
        position.y = 224.0f;
        position.z = 0.0f;
        {
            unsigned char *effect = fn_800C5228(0x75, 0, (float *)&position, 0x12);
            unsigned char *work = lbl_80338244;
            *(void **)(work + 0x3c) = effect;
            *(int *)(*(unsigned char **)(work + 0x3c) + 0x10c) = 0x1040500;
            *(unsigned int *)(*(unsigned char **)(work + 0x3c) + 0xd0) |= 0x2000;
        }
        position.x = 256.0f;
        position.y = 224.0f;
        position.z = 0.0f;
        {
            unsigned char *effect = fn_800C5228(0x340, 0, (float *)&position, 0x14);
            unsigned char *work = lbl_80338244;
            *(void **)(work + 0x40) = effect;
            *(float *)(*(unsigned char **)(work + 0x40) + 0x90) = 64.0f;
            *(float *)(*(unsigned char **)(work + 0x40) + 0xb4) = 1.0f;
            *(int *)(*(unsigned char **)(work + 0x40) + 0x10c) = 0x1040100;
        }
        position.x = 256.0f;
        position.y = 224.0f;
        position.z = 0.0f;
        {
            unsigned char *effect = fn_800C5228(0x341, 0, (float *)&position, 0x13);
            unsigned char *work = lbl_80338244;
            *(void **)(work + 0x44) = effect;
            *(int *)(*(unsigned char **)(work + 0x44) + 0x10c) = 0x1040100;
            *(float *)(*(unsigned char **)(work + 0x44) + 0xb4) = 1.0f;
            *(struct TitleInitPosition *)(*(unsigned char **)(work + 0x44) + 0x80) = position;
        }
        position.y -= 448.0f;
        {
            unsigned char *effect = fn_800C5228(0x341, 0, (float *)&position, 0x13);
            unsigned char *work = lbl_80338244;
            *(void **)(work + 0x48) = effect;
            *(int *)(*(unsigned char **)(work + 0x48) + 0x10c) = 0x1040100;
            *(float *)(*(unsigned char **)(work + 0x48) + 0xb4) = 1.0f;
            *(struct TitleInitPosition *)(*(unsigned char **)(work + 0x48) + 0x80) = position;
        }
        position.x += 512.0f;
        {
            unsigned char *effect = fn_800C5228(0x341, 0, (float *)&position, 0x13);
            unsigned char *work = lbl_80338244;
            *(void **)(work + 0x4c) = effect;
            *(int *)(*(unsigned char **)(work + 0x4c) + 0x10c) = 0x1040100;
            *(float *)(*(unsigned char **)(work + 0x4c) + 0xb4) = 1.0f;
            *(struct TitleInitPosition *)(*(unsigned char **)(work + 0x4c) + 0x80) = position;
        }
        position.y += 448.0f;
        {
            unsigned char *effect = fn_800C5228(0x341, 0, (float *)&position, 0x13);
            unsigned char *work = lbl_80338244;
            *(void **)(work + 0x50) = effect;
            *(int *)(*(unsigned char **)(work + 0x50) + 0x10c) = 0x1040100;
            *(float *)(*(unsigned char **)(work + 0x50) + 0xb4) = 1.0f;
            *(struct TitleInitPosition *)(*(unsigned char **)(work + 0x50) + 0x80) = position;
            ++work[0];
            lbl_80338244[1] = 0;
            lbl_80338244[2] = 0;
        }
        break;
    }
}

extern int lbl_8026E958[];
extern signed char lbl_8020D854[], lbl_8020D860[], lbl_8020D86C[];
extern void *fn_800C5228(int, int, float *, int);
extern void fn_8011B688(signed char *, int, int, int, float, void **);
struct MenuWidgetColorNode;
extern void fn_8011B53C(struct MenuWidgetColorNode **, float, float, float, float);

void fn_8019E2AC(void)
{
    float *title;
    int skip = 0;
    float position[3];
    {
        unsigned char *work = lbl_80338244;
        title = *(float **)(work + 0x3c);
        if (lbl_8026E958[0] & 0x1000)
            skip = 1;
        title[17] -= 2.0f;
        *(float *)(*(unsigned char **)(work + 0x40) + 0xb4) += 10.0f;
        if (*(float *)(*(unsigned char **)(work + 0x40) + 0xb4) > 255.0f) {
            *(float *)(*(unsigned char **)(work + 0x40) + 0xb4) = 255.0f;
            *(int *)(*(unsigned char **)(work + 0x40) + 0x10c) = 0;
        }
    }
    {
        unsigned char *work = lbl_80338244;
        *(float *)(*(unsigned char **)(work + 0x44) + 0xb4) += 4.0f;
        *(float *)(*(unsigned char **)(work + 0x48) + 0xb4) += 4.0f;
        *(float *)(*(unsigned char **)(work + 0x4c) + 0xb4) += 4.0f;
        *(float *)(*(unsigned char **)(work + 0x50) + 0xb4) += 4.0f;
        if (*(float *)(*(unsigned char **)(work + 0x44) + 0xb4) > 64.0f) {
            *(float *)(*(unsigned char **)(work + 0x44) + 0xb4) = 64.0f;
            *(float *)(*(unsigned char **)(work + 0x48) + 0xb4) = 64.0f;
            *(float *)(*(unsigned char **)(work + 0x4c) + 0xb4) = 64.0f;
            *(float *)(*(unsigned char **)(work + 0x50) + 0xb4) = 64.0f;
        }
    }
    if (title[17] <= 168.0f || skip) {
        unsigned char *work;
        void *effect;
        title[17] = 168.0f;
        work = lbl_80338244;
        *(float *)(*(unsigned char **)(work + 0x40) + 0xb4) = 255.0f;
        *(int *)(*(unsigned char **)(work + 0x40) + 0x10c) = 0;
        *(float *)(*(unsigned char **)(work + 0x44) + 0xb4) = 64.0f;
        *(float *)(*(unsigned char **)(work + 0x48) + 0xb4) = 64.0f;
        *(float *)(*(unsigned char **)(work + 0x4c) + 0xb4) = 64.0f;
        *(float *)(*(unsigned char **)(work + 0x50) + 0xb4) = 64.0f;
        position[0] = 256.0f;
        position[1] = 425.0f;
        position[2] = 0.0f;
        effect = fn_800C5228(0x79, 0, position, 0x10);
        {
            unsigned char *created_work = lbl_80338244;
            *(void **)(created_work + 0x58) = effect;
            fn_8011B688(lbl_8020D854, 178, 310, 16, 0.35f, (void **)(created_work + 0x78));
        }
        fn_8011B688(lbl_8020D860, 178, 350, 16, 0.35f, (void **)(lbl_80338244 + 0xb4));
        fn_8011B688(lbl_8020D86C, 178, 390, 16, 0.35f, (void **)(lbl_80338244 + 0xf0));
        if (*(short *)(lbl_80338100 + 0xc) != 0) {
            lbl_80338244[4] = 1;
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x78), 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0xb4), 30.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0xf0), 128.0f, 128.0f, 128.0f, 255.0f);
        } else {
            lbl_80338244[4] = 0;
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x78), 30.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0xb4), 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0xf0), 128.0f, 128.0f, 128.0f, 255.0f);
        }
        ++lbl_80338244[0];
        lbl_80338244[1] = 0;
        lbl_80338244[2] = 0;
    }
}

struct MenuWidgetPositionNode;

extern void fn_8011B5E0(struct MenuWidgetColorNode **, float, float, float, float, unsigned short);

extern void fn_8011B394(struct MenuWidgetPositionNode **, float, int);

extern int fn_80129D10(int, int);

extern void fn_8019E94C(void);

extern unsigned int lbl_8026E960[];

void fn_8019E5D8(void)
{
    switch (*(signed char *)(lbl_80338244 + 4)) {
    case 0:
        fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x78), 30.0f, 255.0f, 255.0f, 255.0f, 15);
        fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0xb4), 128.0f, 128.0f, 128.0f, 255.0f, 16);
        fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0xf0), 128.0f, 128.0f, 128.0f, 255.0f, 16);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x78), 310.0f, 0);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0xb4), 350.0f, 1);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0xf0), 390.0f, 1);
        break;
    case 1:
        fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x78), 128.0f, 128.0f, 128.0f, 255.0f, 16);
        fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0xb4), 30.0f, 255.0f, 30.0f, 255.0f, 15);
        fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0xf0), 128.0f, 128.0f, 128.0f, 255.0f, 16);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x78), 310.0f, 1);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0xb4), 350.0f, 0);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0xf0), 390.0f, 1);
        break;
    case 2:
        fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x78), 128.0f, 128.0f, 128.0f, 255.0f, 16);
        fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0xb4), 128.0f, 128.0f, 128.0f, 255.0f, 16);
        fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0xf0), 255.0f, 128.0f, 255.0f, 255.0f, 15);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x78), 310.0f, 1);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0xb4), 350.0f, 1);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0xf0), 390.0f, 0);
        break;
    }
    if (lbl_8026E960[0] & 0x80008) {
        --lbl_80338244[4];
        if (*(signed char *)(lbl_80338244 + 4) < 0)
            lbl_80338244[4] = 0;
        else
            fn_80129D10(1, 0);
    } else if (lbl_8026E960[0] & 0x40004) {
        ++lbl_80338244[4];
        if (*(signed char *)(lbl_80338244 + 4) > 2)
            lbl_80338244[4] = 2;
        else
            fn_80129D10(1, 0);
    }
    if (lbl_8026E958[0] & 0x1100) {
        lbl_803381B0[0x15d] = 0;
        lbl_803381B0[0x160] = 0;
        fn_80129D10(1, 11);
        if (*(signed char *)(lbl_80338244 + 4) == 0) {
            if ((*(unsigned int *)(lbl_803381B0 + 0xd4) & 0xf00) == 0) {
                lbl_80338244[0] = 6;
            } else {
                lbl_80338244[0] = 10;
                lbl_80338244[5] = 0;
            }
        } else {
            lbl_80338244[0] = lbl_80338244[4] + 6;
        }
        lbl_80338244[1] = 0;
        lbl_80338244[2] = 0;
    }
    fn_8019E94C();
}

void fn_8019E94C(void)
{
    extern int lbl_8026E958[];
    struct TitleIdleWork {
        unsigned char state;
        unsigned char padding[0x27];
        int counter;
    } *work;

    if (lbl_8026E958[0] != 0)
        *(int *)(lbl_80338244 + 0x28) = 0;
    work = (struct TitleIdleWork *)lbl_80338244;
    if (++work->counter > 480) {
        work->state = 11;
        work->counter = 0;
        lbl_80338244[1] = 0;
        lbl_80338244[2] = 0;
    }
}

void fn_8019E9A4(void)
{
    struct TitleChoicePosition { float x, y; };
    extern float lbl_8024AA2C[];
    struct TitleSoundPair { unsigned short first, second; };
    extern struct TitleSoundPair lbl_8024AA74[];
    extern signed char lbl_8020D8BC[], lbl_8020D8C4[], lbl_8020D8D0[];
    extern void *fn_8019FC6C(int, float, float, float);
    struct MenuWidgetScaleNode;
    extern void fn_8011B354(struct MenuWidgetScaleNode **, float, int);
    extern void fn_8011B2FC(void **);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E0E7C(int);
    extern void fn_800D868C(void);
    extern void fn_800E3380(void (*)(void));
    extern unsigned char lbl_8026E940[];
    struct TitleInput { unsigned char pad[0x18]; unsigned int pressed, held, repeat; };
    struct TitleChoiceTransition {
        unsigned char state, step, substep;
        unsigned char pad[0x11];
        float alpha, scale;
    };
    int previous, base;
    unsigned char *controller_base;
    unsigned char *work;
    void *effect;
    struct TitleEffectList { unsigned char pad[0x168]; void *effect; };
    union TitleSoundWord { unsigned int word; unsigned short half[2]; };
    if (*(unsigned int *)(lbl_803381B0 + 0xd4) & 2)
        base = 5;
    else if (*(unsigned int *)(lbl_803381B0 + 0xd4) & 1)
        base = 2;
    else
        base = 0;
    work = lbl_80338244;
    switch (*(signed char *)(work + 1)) {
    case 0:
        work[6] = 1;
        effect = fn_8019FC6C(1, lbl_8024AA2C[(base + 1) * 2], lbl_8024AA2C[(base + 1) * 2 + 1], base ? 0.25f : 0.4f);
        {
            unsigned char *created = lbl_80338244;
            ((struct TitleEffectList *)created)->effect = effect;
            if (*(unsigned int *)(lbl_803381B0 + 0xd4) & 2) {
                fn_8011B688(lbl_8020D8BC, (int)lbl_8024AA2C[(base + 2) * 2], (int)lbl_8024AA2C[(base + 2) * 2 + 1], 14, 0.25f, (void **)(created + 0x1a4));
                fn_8011B688(lbl_8020D8C4, (int)lbl_8024AA2C[(base + 3) * 2], (int)lbl_8024AA2C[(base + 3) * 2 + 1], 14, 0.25f, (void **)(lbl_80338244 + 0x1e0));
                fn_8011B688(lbl_8020D8D0, (int)lbl_8024AA2C[(base) * 2], (int)lbl_8024AA2C[(base) * 2 + 1], 14, 0.25f, (void **)(lbl_80338244 + 0x12c));
            } else if (*(unsigned int *)(lbl_803381B0 + 0xd4) & 1) {
                fn_8011B688(lbl_8020D8BC, (int)lbl_8024AA2C[(base + 2) * 2], (int)lbl_8024AA2C[(base + 2) * 2 + 1], 14, 0.25f, (void **)(created + 0x1a4));
                fn_8011B688(lbl_8020D8D0, (int)lbl_8024AA2C[(base) * 2], (int)lbl_8024AA2C[(base) * 2 + 1], 14, 0.25f, (void **)(lbl_80338244 + 0x12c));
            } else {
                fn_8011B688(lbl_8020D8D0, (int)lbl_8024AA2C[(base) * 2], (int)lbl_8024AA2C[(base) * 2 + 1], 14, 0.4f, (void **)(created + 0x12c));
            }
        }
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 255.0f, 255.0f, 30.0f, 1.0f);
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 255.0f, 255.0f, 255.0f, 1.0f);
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 255.0f, 255.0f, 30.0f, 1.0f);
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 255.0f, 255.0f, 30.0f, 1.0f);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x78), 300.0f, 1);
        {
            unsigned char *next = lbl_80338244;
            *(float *)(next + 0x18) = 178.0f;
            ++next[1];
        }
        break;
    case 1:
        *(float *)(work + 0x18) += 25.0f;
        fn_8011B394((struct MenuWidgetPositionNode **)(work + 0xb4), *(float *)(work + 0x18), 2);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0xf0), *(float *)(lbl_80338244 + 0x18), 2);
        if (*(float *)(lbl_80338244 + 0x18) > 512.0f) {
            fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
            fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
            {
                struct TitleChoiceTransition *next = (struct TitleChoiceTransition *)lbl_80338244;
                next->alpha = 1.0f;
                next->scale = 5.0f;
                ++next->step;
            }
        }
        break;
    case 2:
        if (*(unsigned int *)(*(unsigned char **)(work + 0x168) + 0xd0) & 1)
            *(void **)(lbl_80338244 + 0x168) = fn_8019FC6C(2, lbl_8024AA2C[(base + 1) * 2], lbl_8024AA2C[(base + 1) * 2 + 1], base ? 0.25f : 0.4f);
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 255.0f, 255.0f, 255.0f, *(float *)(lbl_80338244 + 0x14));
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
        fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x12c), *(float *)(lbl_80338244 + 0x18), 0);
        fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x168), *(float *)(lbl_80338244 + 0x18), 0);
        fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x1a4), *(float *)(lbl_80338244 + 0x18), 0);
        fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x1e0), *(float *)(lbl_80338244 + 0x18), 0);
        if (*(unsigned int *)(lbl_803381B0 + 0xd4) & 3) {
            unsigned char *next = lbl_80338244;
            *(float *)(next + 0x18) -= 0.15f;
            if (*(float *)(next + 0x18) < 0.25f)
                *(float *)(next + 0x18) = 0.25f;
        } else {
            unsigned char *next = lbl_80338244;
            *(float *)(next + 0x18) -= 0.15f;
            if (*(float *)(next + 0x18) < 0.4f)
                *(float *)(next + 0x18) = 0.4f;
        }
        {
            unsigned char *next = lbl_80338244;
            /* Preserve the original separate controller-base address setup. */
            controller_base = lbl_8026E940;
            *(float *)(next + 0x14) += 4.0f;
            if (*(float *)(next + 0x14) > 200.0f || (((struct TitleInput *)lbl_8026E940)[0].pressed & 0x100)) {
                if (*(unsigned int *)(lbl_803381B0 + 0xd4) & 3)
                    *(float *)(next + 0x18) = 0.25f;
                else
                    *(float *)(next + 0x18) = 0.4f;
                fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x12c), *(float *)(lbl_80338244 + 0x18), 0);
                fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x168), *(float *)(lbl_80338244 + 0x18), 0);
                fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x1a4), *(float *)(lbl_80338244 + 0x18), 0);
                fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x1e0), *(float *)(lbl_80338244 + 0x18), 0);
                fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 128.0f, 128.0f, 128.0f, 255.0f);
                fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 255.0f, 255.0f, 255.0f, 255.0f);
                fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, 255.0f);
                fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, 255.0f);
                ++lbl_80338244[1];
            }
        }
        break;
    case 3:
        previous = *(signed char *)(work + 6);
        if (((struct TitleInput *)lbl_8026E940)[0].pressed & 0x1100) {
            fn_80129D10(1, 23);
            fn_8011B2FC((void **)(lbl_80338244 + 0x168));
            if (lbl_80338244[6] == 1)
                *(void **)(lbl_80338244 + 0x168) = fn_8019FC6C(1, lbl_8024AA2C[(base + 1) * 2], lbl_8024AA2C[(base + 1) * 2 + 1], base ? 0.25f : 0.4f);
            else
                *(void **)(lbl_80338244 + 0x168) = fn_8019FC6C(0, lbl_8024AA2C[(base + 1) * 2], lbl_8024AA2C[(base + 1) * 2 + 1], base ? 0.25f : 0.4f);
            {
                struct TitleChoiceTransition *next = (struct TitleChoiceTransition *)lbl_80338244;
                next->alpha = 255.0f;
                next->scale = 1.0f;
                ++next->step;
            }
            break;
        }
        if (base == 5) {
            if (((struct TitleInput *)lbl_8026E940)[0].repeat & 0x20002) {
                ++work[6];
                if ((lbl_80338244[6] & 1) == 0)
                    --lbl_80338244[6];
                else
                    fn_80129D10(1, 3);
            } else if (((struct TitleInput *)lbl_8026E940)[0].repeat & 0x10001) {
                --work[6];
                if (lbl_80338244[6] & 1)
                    ++lbl_80338244[6];
                else
                    fn_80129D10(1, 3);
            } else if (((struct TitleInput *)lbl_8026E940)[0].repeat & 0x80008) {
                work[6] -= 2;
                if (*(signed char *)(lbl_80338244 + 6) < 0)
                    lbl_80338244[6] += 2;
                else
                    fn_80129D10(1, 3);
            } else if (((struct TitleInput *)lbl_8026E940)[0].repeat & 0x40004) {
                work[6] += 2;
                if (*(signed char *)(lbl_80338244 + 6) > 3)
                    lbl_80338244[6] -= 2;
                else
                    fn_80129D10(1, 3);
            }
        } else if (base == 2) {
            if (((struct TitleInput *)lbl_8026E940)[0].repeat & 0x20002) {
                if (previous != 2) {
                    ++work[6];
                    if (*(signed char *)(lbl_80338244 + 6) > 1)
                        lbl_80338244[6] = 1;
                    else
                        fn_80129D10(1, 3);
                }
            } else if (((struct TitleInput *)lbl_8026E940)[0].repeat & 0x10001) {
                if (previous != 2) {
                    --work[6];
                    if (*(signed char *)(lbl_80338244 + 6) < 0)
                        lbl_80338244[6] = 0;
                    else
                        fn_80129D10(1, 3);
                }
            } else if (((struct TitleInput *)lbl_8026E940)[0].repeat & 0x80008) {
                if (previous == 2) {
                    work[6] = 1;
                    fn_80129D10(1, 3);
                }
            } else if (((struct TitleInput *)lbl_8026E940)[0].repeat & 0x40004) {
                if (previous != 2) {
                    work[6] = 2;
                    fn_80129D10(1, 3);
                }
            }
        } else {
            if (((struct TitleInput *)lbl_8026E940)[0].repeat & 0x20002) {
                ++work[6];
                if (*(signed char *)(lbl_80338244 + 6) > 1)
                    lbl_80338244[6] = 1;
                else
                    fn_80129D10(1, 3);
            } else if (((struct TitleInput *)lbl_8026E940)[0].repeat & 0x10001) {
                --work[6];
                if (*(signed char *)(lbl_80338244 + 6) < 0)
                    lbl_80338244[6] = 0;
                else
                    fn_80129D10(1, 3);
            }
        }
        if (*(signed char *)(lbl_80338244 + 6) == 0) {
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 255.0f, 255.0f, 30.0f, 255.0f, 14);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 255.0f, 255.0f, 255.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x12c), lbl_8024AA2C[(base) * 2 + 1], 0);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1a4), lbl_8024AA2C[(base + 2) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1e0), lbl_8024AA2C[(base + 3) * 2 + 1], 1);
        } else if (*(signed char *)(lbl_80338244 + 6) == 1) {
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 255.0f, 255.0f, 255.0f, 255.0f, 14);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x12c), lbl_8024AA2C[(base) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1a4), lbl_8024AA2C[(base + 2) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1e0), lbl_8024AA2C[(base + 3) * 2 + 1], 1);
        } else if (*(signed char *)(lbl_80338244 + 6) == 2) {
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 255.0f, 255.0f, 255.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 255.0f, 255.0f, 30.0f, 255.0f, 14);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x12c), lbl_8024AA2C[(base) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1a4), lbl_8024AA2C[(base + 2) * 2 + 1], 0);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1e0), lbl_8024AA2C[(base + 3) * 2 + 1], 1);
        } else if (*(signed char *)(lbl_80338244 + 6) == 3) {
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 255.0f, 255.0f, 255.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 255.0f, 255.0f, 30.0f, 255.0f, 14);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x12c), lbl_8024AA2C[(base) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1a4), lbl_8024AA2C[(base + 2) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1e0), lbl_8024AA2C[(base + 3) * 2 + 1], 0);
        }
        if (previous != *(signed char *)(lbl_80338244 + 6) && (*(signed char *)(lbl_80338244 + 6) == 1 || previous == 1)) {
            fn_8011B2FC((void **)(lbl_80338244 + 0x168));
            if (lbl_80338244[6] == 1)
                *(void **)(lbl_80338244 + 0x168) = fn_8019FC6C(1, lbl_8024AA2C[(base + 1) * 2], lbl_8024AA2C[(base + 1) * 2 + 1], base ? 0.25f : 0.4f);
            else
                *(void **)(lbl_80338244 + 0x168) = fn_8019FC6C(0, lbl_8024AA2C[(base + 1) * 2], lbl_8024AA2C[(base + 1) * 2 + 1], base ? 0.25f : 0.4f);
        } else if (*(unsigned int *)(*(unsigned char **)(lbl_80338244 + 0x168) + 0xd0) & 1) {
            *(void **)(lbl_80338244 + 0x168) = fn_8019FC6C(2, lbl_8024AA2C[(base + 1) * 2], lbl_8024AA2C[(base + 1) * 2 + 1], base ? 0.25f : 0.4f);
        }
        break;
    case 4:
        *(float *)(work + 0x14) -= 8.0f;
        *(float *)(work + 0x18) += 1.0f;
        if (*(signed char *)(work + 6) == 0) {
            fn_8011B53C((struct MenuWidgetColorNode **)(work + 0x12c), 255.0f, 255.0f, 30.0f, *(float *)(work + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x12c), *(float *)(lbl_80338244 + 0x18), 0);
        } else if (*(signed char *)(work + 6) == 1) {
            fn_8011B53C((struct MenuWidgetColorNode **)(work + 0x12c), 128.0f, 128.0f, 128.0f, *(float *)(work + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x168), *(float *)(lbl_80338244 + 0x18), 0);
        } else if (*(signed char *)(work + 6) == 2) {
            fn_8011B53C((struct MenuWidgetColorNode **)(work + 0x12c), 128.0f, 128.0f, 128.0f, *(float *)(work + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 255.0f, 255.0f, 30.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x1a4), *(float *)(lbl_80338244 + 0x18), 0);
        } else if (*(signed char *)(work + 6) == 3) {
            fn_8011B53C((struct MenuWidgetColorNode **)(work + 0x12c), 128.0f, 128.0f, 128.0f, *(float *)(work + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 255.0f, 255.0f, 30.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x1e0), *(float *)(lbl_80338244 + 0x18), 0);
        }
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 255.0f, 255.0f, 255.0f, *(float *)(lbl_80338244 + 0x14));
        lbl_803381B0[0xf1] = lbl_80338244[6];
        if (*(float *)(lbl_80338244 + 0x14) <= 0.0f) {
            fn_8011B2FC((void **)(lbl_80338244 + 0x12c));
            fn_8011B2FC((void **)(lbl_80338244 + 0x168));
            fn_8011B2FC((void **)(lbl_80338244 + 0x1a4));
            fn_8011B2FC((void **)(lbl_80338244 + 0x1e0));
            ++lbl_80338244[1];
        }
        break;
    case 5:
        fn_80129D10(1, ((union TitleSoundWord *)lbl_8024AA74)[*(signed char *)(lbl_803381B0 + 0xf1)].half[1]);
        *(float *)(lbl_80338244 + 0x1c) = 282.0f;
        fn_800E28FC(0, 0, 255, 282, 0);
        lbl_803381B0[0xc8c] = 0;
        lbl_803381B0[0xc8d] = 4;
        fn_800E0E7C(1);
        ++lbl_80338244[1];
        break;
    case 6:
        *(float *)(work + 0x1c) -= 1.0f;
        if (*(float *)(work + 0x1c) < 0.0f && fn_800E2A20(0))
            fn_800E3380(fn_800D868C);
        break;
    }
    if ((lbl_8026E958[0] & 0x200) && *(signed char *)(lbl_80338244 + 1) <= 3) {
        fn_80129D10(1, 1);
        fn_8011B2FC((void **)(lbl_80338244 + 0x12c));
        fn_8011B2FC((void **)(lbl_80338244 + 0x168));
        fn_8011B2FC((void **)(lbl_80338244 + 0x1a4));
        fn_8011B2FC((void **)(lbl_80338244 + 0x1e0));
        fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
        fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
        if ((*(unsigned int *)(lbl_803381B0 + 0xd4) & 0xf00) == 0) {
            lbl_80338244[0] = 5;
            lbl_80338244[1] = 0;
            lbl_80338244[2] = 0;
            fn_8011B688(lbl_8020D860, 178, 350, 16, 0.35f, (void **)(lbl_80338244 + 0xb4));
            fn_8011B688(lbl_8020D86C, 178, 390, 16, 0.35f, (void **)(lbl_80338244 + 0xf0));
        } else {
            lbl_80338244[0] = 10;
            lbl_80338244[1] = 0;
            lbl_80338244[2] = 0;
        }
        {
            struct TitleChoiceTransition *next = (struct TitleChoiceTransition *)lbl_80338244;
            next->alpha = 0.0f;
            next->scale = 0.0f;
        }
        fn_8019E94C();
    }
}

extern const float lbl_8020D920[];
extern int lbl_80338240;
extern void *fn_800C5228(int, int, float *, int);
extern int fn_800C4AE4(void *, int, int);

void *fn_8019FC6C(int mode, float x, float y, float scale)
{
    float position[3];
    unsigned char *effect;
    signed char variant;
    position[0] = x;
    position[1] = y;
    position[2] = lbl_8020D920[0];
    if (mode == 0) {
        lbl_80338240 = 0x330;
        variant = 0;
        effect = fn_800C5228(0x330, 0, position, 15);
    } else if (mode == 1) {
        lbl_80338240 = 0x32f;
        variant = 4;
        effect = fn_800C5228(0x32f, 0, position, 14);
    } else {
        variant = 4;
        if (lbl_80338240 == 0x331)
            lbl_80338240 = 0x32f;
        else
            ++lbl_80338240;
        effect = fn_800C5228(lbl_80338240, 0, position, 14);
    }
    *(unsigned int *)(effect + 0xd0) |= 0x8000;
    *(float *)(effect + 0x98) = scale;
    effect[0x10b] = variant;
    if (mode == 0)
        effect[0x24d] = 3;
    fn_800C4AE4(effect, *(unsigned short *)(effect + 0x222), 0);
    return effect;
}

void fn_8019FD74(void)
{
    struct MenuWidgetScaleNode;
    extern void fn_8011B354(struct MenuWidgetScaleNode **, float, int);
    extern void fn_8011B2FC(void **);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_80119B30(void);
    extern signed char lbl_8020D924[], lbl_8020D92C[];
    extern unsigned char lbl_8026E940[];
    unsigned char *created, *sliding, *entering, *positioning, *scaling, *appearing, *cancelled, *reset;
    struct TitleSlotAdvance {
        unsigned char pad0;
        unsigned char state;
        unsigned char pad2[0x12];
        float alpha, scale;
    };
    struct TitleSlotController {
        unsigned char pad[0x18];
        unsigned int pressed;
    };
    unsigned char *controller_base;
    unsigned char *work = lbl_80338244;

    switch (*(signed char *)(work + 1)) {
    case 0:
        fn_8011B688(lbl_8020D924, -200, 360, 16, 0.4f, (void **)(work + 0x12c));
        fn_8011B688(lbl_8020D92C, -200, 360, 16, 0.4f, (void **)(lbl_80338244 + 0x168));
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0xb4), 350.0f, 1);
        created = lbl_80338244;
        *(float *)(created + 0x18) = 178.0f;
        ++created[1];
        break;
    case 1:
        *(float *)(work + 0x18) += 25.0f;
        fn_8011B394((struct MenuWidgetPositionNode **)(work + 0x78), *(float *)(work + 0x18), 2);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0xf0), *(float *)(lbl_80338244 + 0x18), 2);
        sliding = lbl_80338244;
        if (*(float *)(sliding + 0x18) > 512.0f) {
            ++sliding[1];
            fn_8011B2FC((void **)(lbl_80338244 + 0x78));
            fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
            entering = lbl_80338244;
            *(float *)(entering + 0x14) = 1.0f;
            *(float *)(entering + 0x18) = 5.0f;
            *(float *)(entering + 0x1c) = 350.0f;
        }
        break;
    case 2:
        fn_8011B394((struct MenuWidgetPositionNode **)(work + 0x12c), 100.0f, 2);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x168), 290.0f, 2);
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 255.0f, 255.0f, 30.0f, *(float *)(lbl_80338244 + 0x14));
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
        fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x12c), *(float *)(lbl_80338244 + 0x18), 0);
        fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x168), *(float *)(lbl_80338244 + 0x18), 0);
        positioning = lbl_80338244;
        *(float *)(positioning + 0x1c) -= 2.0f;
        if (*(float *)(positioning + 0x1c) < 300.0f)
            *(float *)(positioning + 0x1c) = 300.0f;
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0xb4), *(float *)(lbl_80338244 + 0x1c), 1);
        scaling = lbl_80338244;
        *(float *)(scaling + 0x18) -= 0.15f;
        if (*(float *)(scaling + 0x18) < 0.4f)
            *(float *)(scaling + 0x18) = 0.4f;
        appearing = lbl_80338244;
        /* This otherwise-unused base initializer preserves ProDG address setup. */
        controller_base = lbl_8026E940;
        *(float *)(appearing + 0x14) += 4.0f;
        if (*(float *)(appearing + 0x14) > 220.0f || (((struct TitleSlotController *)lbl_8026E940)->pressed & 0x100)) {
            fn_8011B394((struct MenuWidgetPositionNode **)(appearing + 0xb4), 300.0f, 1);
            {
                /* Keep the zero argument setup before the saved-scale move. */
                register int scale_mode_hint asm("r4") = 0;
                fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x12c), 0.4f, 0);
            }
            fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x168), 0.4f, 0);
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, 255.0f);
            lbl_80338244[5] = 0;
            ++lbl_80338244[1];
        }
        break;
    case 3:
        if (lbl_8026E960[0] & 0x20002) {
            ++work[5];
            if (*(signed char *)(lbl_80338244 + 5) > 1)
                lbl_80338244[5] = 1;
            else
                fn_80129D10(1, 3);
        } else if (lbl_8026E960[0] & 0x10001) {
            --work[5];
            if (*(signed char *)(lbl_80338244 + 5) < 0)
                lbl_80338244[5] = 0;
            else
                fn_80129D10(1, 3);
        }
        if (lbl_80338244[5] == 0) {
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x12c), 360.0f, 0);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x168), 360.0f, 1);
        } else {
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x12c), 360.0f, 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x168), 360.0f, 0);
        }
        if (lbl_8026E958[0] & 0x1100) {
            fn_80129D10(1, 23);
            {
                struct TitleSlotAdvance *advance = (struct TitleSlotAdvance *)lbl_80338244;
                advance->alpha = 255.0f;
                advance->scale = 0.0f;
                ++advance->state;
            }
        }
        break;
    case 4:
        *(float *)(work + 0x14) -= 8.0f;
        *(float *)(work + 0x18) += 1.0f;
        if (work[5] == 0) {
            fn_8011B53C((struct MenuWidgetColorNode **)(work + 0x12c), 255.0f, 255.0f, 30.0f, *(float *)(work + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x12c), *(float *)(lbl_80338244 + 0x18), 0);
        } else {
            fn_8011B53C((struct MenuWidgetColorNode **)(work + 0x12c), 128.0f, 128.0f, 128.0f, *(float *)(work + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 255.0f, 255.0f, 30.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x168), *(float *)(lbl_80338244 + 0x18), 0);
        }
        if (*(float *)(lbl_80338244 + 0x14) <= 0.0f) {
            fn_800E28FC(0, 0, 255, 30, 0);
            ++lbl_80338244[1];
        }
        break;
    case 5:
        if (fn_800E2A20(0) != 0) {
            fn_80119B30();
            lbl_80338244[0] = 9;
            lbl_80338244[1] = 0;
            lbl_80338244[2] = 0;
            fn_800E28FC(0, 255, 0, 10, 0);
        }
        break;
    }
    if ((lbl_8026E958[0] & 0x200) && lbl_80338244[0] == 7 && *(signed char *)(lbl_80338244 + 1) <= 3) {
        fn_80129D10(1, 1);
        cancelled = lbl_80338244;
        cancelled[0] -= 2;
        lbl_80338244[1] = 0;
        lbl_80338244[2] = 0;
        reset = lbl_80338244;
        *(float *)(reset + 0x14) = 0.0f;
        *(float *)(reset + 0x18) = 0.0f;
        fn_8011B2FC((void **)(reset + 0x12c));
        fn_8011B2FC((void **)(lbl_80338244 + 0x168));
        fn_8011B2FC((void **)(lbl_80338244 + 0x78));
        fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
        fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
        fn_8011B688(lbl_8020D854, 178, 310, 16, 0.35f, (void **)(lbl_80338244 + 0x78));
        fn_8011B688(lbl_8020D860, 178, 350, 16, 0.35f, (void **)(lbl_80338244 + 0xb4));
        fn_8011B688(lbl_8020D86C, 178, 390, 16, 0.35f, (void **)(lbl_80338244 + 0xf0));
        fn_8019E94C();
    }
}

void fn_801A0520(void)
{
    extern signed char lbl_8020D988[], lbl_8020D990[];
    struct MenuWidgetScaleNode;
    extern void fn_8011B354(struct MenuWidgetScaleNode **, float, int);
    extern void fn_8011B2FC(void **);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern unsigned char lbl_8026E940[];
    struct TitleControls { unsigned char pad[0x18]; unsigned int input; };
    struct TitleTransition {
        unsigned char state, step, substep;
        unsigned char pad[0x11];
        float alpha, scale;
    };
    unsigned char *work = lbl_80338244;
    switch (*(signed char *)(work + 1)) {
    case 0:
        fn_8011B688(lbl_8020D988, -400, 360, 16, 0.4f, (void **)(work + 0x12c));
        fn_8011B688(lbl_8020D990, -400, 360, 16, 0.4f, (void **)(lbl_80338244 + 0x168));
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0xf0), 390.0f, 1);
        {
            {
                unsigned char *next = lbl_80338244;
                *(float *)(next + 0x18) = 178.0f;
                ++next[1];
            }
        }
        break;
    case 1:
        *(float *)(work + 0x18) += 25.0f;
        fn_8011B394((struct MenuWidgetPositionNode **)(work + 0x78), *(float *)(work + 0x18), 2);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0xb4), *(float *)(lbl_80338244 + 0x18), 2);
        if (*(float *)(lbl_80338244 + 0x18) > 512.0f) {
            ++lbl_80338244[1];
            fn_8011B2FC((void **)(lbl_80338244 + 0x78));
            fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
            {
                unsigned char *next = lbl_80338244;
                *(float *)(next + 0x14) = 1.0f;
                *(float *)(next + 0x18) = 5.0f;
                *(float *)(next + 0x1c) = 350.0f;
            }
        }
        break;
    case 2:
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x12c), 60.0f, 2);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x168), 240.0f, 2);
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 255.0f, 255.0f, 255.0f, *(float *)(lbl_80338244 + 0x14));
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
        fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x12c), *(float *)(lbl_80338244 + 0x18), 0);
        fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x168), *(float *)(lbl_80338244 + 0x18), 0);
        {
            unsigned char *next = lbl_80338244;
            *(float *)(next + 0x1c) -= 3.0f;
            if (*(float *)(next + 0x1c) < 300.0f)
                *(float *)(next + 0x1c) = 300.0f;
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0xf0), *(float *)(lbl_80338244 + 0x1c), 1);
        }
        {
            unsigned char *next = lbl_80338244;
            *(float *)(next + 0x18) -= 0.15f;
            if (*(float *)(next + 0x18) < 0.4f)
                *(float *)(next + 0x18) = 0.4f;
        }
        {
            unsigned char *next = lbl_80338244;
            *(float *)(next + 0x14) += 4.0f;
            if (*(float *)(next + 0x14) > 220.0f || (((struct TitleControls *)lbl_8026E940)[0].input & 0x100)) {
                fn_8011B394((struct MenuWidgetPositionNode **)(next + 0xf0), 300.0f, 1);
                {
                    /* Unused initializer preserves ProDG argument-setup scheduling. */
                    register int scale_mode_hint asm("r4") = 0;
                    fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x12c), 0.4f, 0);
                    fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x168), 0.4f, 0);
                    fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 255.0f, 255.0f, 255.0f, 255.0f);
                    fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, 255.0f);
                }
                lbl_80338244[5] = 0;
                ++lbl_80338244[1];
            }
        }
        break;
    case 3:
        if (lbl_8026E960[0] & 0x20002) {
            ++work[5];
            if (*(signed char *)(lbl_80338244 + 5) > 1)
                lbl_80338244[5] = 1;
            else
                fn_80129D10(1, 3);
        } else if (lbl_8026E960[0] & 0x10001) {
            --work[5];
            if (*(signed char *)(lbl_80338244 + 5) < 0)
                lbl_80338244[5] = 0;
            else
                fn_80129D10(1, 3);
        }
        if (lbl_80338244[5] == 0) {
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 255.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x12c), 360.0f, 0);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x168), 360.0f, 1);
        } else {
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 58.0f, 253.0f, 150.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x12c), 360.0f, 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x168), 360.0f, 0);
        }
        if (((struct TitleControls *)lbl_8026E940)[0].input & 0x1100) {
            fn_80129D10(1, 23);
            {
                struct TitleTransition *next = (struct TitleTransition *)lbl_80338244;
                next->alpha = 255.0f;
                next->scale = 0.0f;
                ++next->step;
            }
        }
        break;
    case 4:
        *(float *)(work + 0x14) -= 8.0f;
        *(float *)(work + 0x18) += 1.0f;
        if (work[5] == 0) {
            fn_8011B53C((struct MenuWidgetColorNode **)(work + 0x12c), 255.0f, 255.0f, 255.0f, *(float *)(work + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x12c), *(float *)(lbl_80338244 + 0x18), 0);
        } else {
            fn_8011B53C((struct MenuWidgetColorNode **)(work + 0x12c), 128.0f, 128.0f, 128.0f, *(float *)(work + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 58.0f, 253.0f, 150.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x168), *(float *)(lbl_80338244 + 0x18), 0);
        }
        if (*(float *)(lbl_80338244 + 0x14) <= 0.0f) {
            fn_800E28FC(0, 0, 255, 30, 0);
            ++lbl_80338244[1];
        }
        break;
    case 5:
        if (fn_800E2A20(0)) {
            if (lbl_80338244[5] == 0)
                lbl_80338244[0] = 12;
            else
                lbl_80338244[0] = 13;
            lbl_80338244[1] = 0;
            lbl_80338244[2] = 0;
        }
        break;
    }
    if ((((struct TitleControls *)lbl_8026E940)[0].input & 0x200) && lbl_80338244[0] == 8 && *(signed char *)(lbl_80338244 + 1) <= 3) {
        fn_80129D10(1, 1);
        lbl_80338244[0] = 5;
        lbl_80338244[1] = 0;
        lbl_80338244[2] = 0;
        {
            struct TitleTransition *next = (struct TitleTransition *)lbl_80338244;
            next->alpha = 0.0f;
            next->scale = 0.0f;
            fn_8011B2FC((void **)((unsigned char *)next + 0x12c));
        }
        fn_8011B2FC((void **)(lbl_80338244 + 0x168));
        fn_8011B2FC((void **)(lbl_80338244 + 0x78));
        fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
        fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
        fn_8011B688(lbl_8020D854, 178, 310, 16, 0.35f, (void **)(lbl_80338244 + 0x78));
        fn_8011B688(lbl_8020D860, 178, 350, 16, 0.35f, (void **)(lbl_80338244 + 0xb4));
        fn_8011B688(lbl_8020D86C, 178, 390, 16, 0.35f, (void **)(lbl_80338244 + 0xf0));
    }
}

extern int fn_80118BC0(int);

extern void fn_8011B2FC(void **list);

extern unsigned char lbl_8026E940[];

extern void fn_8019DFFC(void);

extern void fn_8019E2AC(void);

extern void fn_8019E5D8(void);

extern void fn_8019FD74(void);

void fn_801A0CB8(void)
{
    unsigned char *controls;
    int result;
    int selection;
    unsigned int input;
    {
        unsigned char *work = lbl_80338244;
        *(unsigned int *)(work + 0x34) |= 1;
        result = fn_80118BC0(*(signed char *)(work + 5));
    }
    if (result == 1) {
        fn_8011B2FC((void **)(lbl_80338244 + 0x3c));
        fn_8011B2FC((void **)(lbl_80338244 + 0x78));
        fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
        fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
        fn_8011B2FC((void **)(lbl_80338244 + 0x12c));
        fn_8011B2FC((void **)(lbl_80338244 + 0x168));
        selection = *(signed char *)(lbl_80338244 + 5);
        fn_8011B8BC(0);
        controls = lbl_8026E940;
        input = *(unsigned int *)(controls + 0x18);
        *(unsigned int *)(controls + 0x18) = 0;
        lbl_80338244[0] = 3;
        lbl_80338244[1] = 1;
        lbl_80338244[2] = 0;
        fn_8019DFFC();
        {
            unsigned char *work = lbl_80338244;
            *(float *)(*(unsigned char **)(work + 0x3c) + 0x44) = 168.0f;
            *(float *)(*(unsigned char **)(work + 0x44) + 0xb4) = 64.0f;
            *(float *)(*(unsigned char **)(work + 0x48) + 0xb4) = 64.0f;
            *(float *)(*(unsigned char **)(work + 0x4c) + 0xb4) = 64.0f;
            *(float *)(*(unsigned char **)(work + 0x50) + 0xb4) = 64.0f;
            *(float *)(*(unsigned char **)(work + 0x40) + 0xb4) += 10.0f;
            work[1] = 0;
        }
        lbl_80338244[2] = 0;
        fn_8019E2AC();
        lbl_80338244[1] = 0;
        lbl_80338244[2] = 0;
        lbl_80338244[4] = 1;
        fn_8019E5D8();
        lbl_80338244[4] = 1;
        lbl_80338244[0] = 7;
        lbl_80338244[1] = 0;
        lbl_80338244[2] = 0;
        fn_8019FD74();
        *(float *)(lbl_80338244 + 0x18) = 512.0f;
        fn_8019FD74();
        {
            unsigned char *work = lbl_80338244;
            *(float *)(work + 0x1c) = 300.0f;
            *(float *)(work + 0x18) = 0.4f;
            *(float *)(work + 0x14) = 220.0f;
        }
        fn_8019FD74();
        lbl_80338244[5] = selection;
        *(unsigned int *)(controls + 0x18) = input;
        *(unsigned int *)(lbl_80338244 + 0x34) &= ~1u;
    }
}

void fn_801A0E98(void)
{
    struct MenuWidgetScaleNode;
    extern void fn_8011B354(struct MenuWidgetScaleNode **, float, int);
    extern signed char lbl_8020DA18[], lbl_8020DA1C[], lbl_8020DA24[], lbl_8020DA2C[], lbl_8020DA34[];
    extern float lbl_8024AA84[];
    extern unsigned int lbl_8026E954[];
    struct CharacterControls { unsigned char pad[0x14]; unsigned int held, pressed, pad1, repeat; };
    struct CharacterContext { unsigned char pad[0xd4]; unsigned int flags; };
    struct CharacterConfirm { unsigned char pad[0x18]; unsigned int pressed; };
    int layout;
    unsigned char *work, *created, *advanced, *entering, *scaling, *appearing, *confirmed, *exiting, *cancelled;
    if (((struct CharacterContext *)lbl_803381B0)->flags & 0x400)
        layout = 5;
    else if (((struct CharacterContext *)lbl_803381B0)->flags & 0x200)
        layout = 2;
    else
        layout = 0;
    work = lbl_80338244;
    switch (*(signed char *)(work + 1)) {
    case 0:
        if (((struct CharacterContext *)lbl_803381B0)->flags & 0x400) {
            fn_8011B688(lbl_8020DA18, (int)lbl_8024AA84[(layout) * 2], (int)lbl_8024AA84[(layout) * 2 + 1], 14, 0.3f, (void **)(work + 0x12c));
            fn_8011B688(lbl_8020DA1C, (int)lbl_8024AA84[(layout + 1) * 2], (int)lbl_8024AA84[(layout + 1) * 2 + 1], 14, 0.3f, (void **)(lbl_80338244 + 0x168));
            fn_8011B688(lbl_8020DA24, (int)lbl_8024AA84[(layout + 2) * 2], (int)lbl_8024AA84[(layout + 2) * 2 + 1], 14, 0.3f, (void **)(lbl_80338244 + 0x1a4));
            fn_8011B688(lbl_8020DA2C, (int)lbl_8024AA84[(layout + 3) * 2], (int)lbl_8024AA84[(layout + 3) * 2 + 1], 14, 0.3f, (void **)(lbl_80338244 + 0x1e0));
        } else if (((struct CharacterContext *)lbl_803381B0)->flags & 0x200) {
            fn_8011B688(lbl_8020DA18, (int)lbl_8024AA84[(layout) * 2], (int)lbl_8024AA84[(layout) * 2 + 1], 14, 0.3f, (void **)(work + 0x12c));
            fn_8011B688(lbl_8020DA1C, (int)lbl_8024AA84[(layout + 1) * 2], (int)lbl_8024AA84[(layout + 1) * 2 + 1], 14, 0.3f, (void **)(lbl_80338244 + 0x168));
            fn_8011B688(lbl_8020DA24, (int)lbl_8024AA84[(layout + 2) * 2], (int)lbl_8024AA84[(layout + 2) * 2 + 1], 14, 0.3f, (void **)(lbl_80338244 + 0x1a4));
        } else {
            fn_8011B688(lbl_8020DA18, (int)lbl_8024AA84[(layout) * 2], (int)lbl_8024AA84[(layout) * 2 + 1], 14, 0.4f, (void **)(work + 0x12c));
            fn_8011B688(lbl_8020DA1C, (int)lbl_8024AA84[(layout + 1) * 2], (int)lbl_8024AA84[(layout + 1) * 2 + 1], 14, 0.4f, (void **)(lbl_80338244 + 0x168));
        }
        fn_8011B688(lbl_8020DA34, (int)lbl_8024AA84[(layout + 1) * 2], (int)lbl_8024AA84[(layout + 1) * 2 + 1], 14, 0.2f, (void **)(lbl_80338244 + 0x21c));
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 255.0f, 128.0f, 255.0f, 1.0f);
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, 1.0f);
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, 1.0f);
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, 1.0f);
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x21c), 255.0f, 255.0f, 30.0f, 1.0f);
        created = lbl_80338244;
        *(float *)(created + 0x14) = 1.0f;
        *(float *)(created + 0x18) = 5.0f;
        fn_8011B394((struct MenuWidgetPositionNode **)(created + 0x78), 300.0f, 1);
        advanced = lbl_80338244;
        *(float *)(advanced + 0x18) = 178.0f;
        ++advanced[1];
        break;
    case 1:
        *(float *)(work + 0x18) += 25.0f;
        fn_8011B394((struct MenuWidgetPositionNode **)(work + 0xb4), *(float *)(work + 0x18), 2);
        fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0xf0), *(float *)(lbl_80338244 + 0x18), 2);
        if (*(float *)(lbl_80338244 + 0x18) > 512.0f) {
            fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
            fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
            entering = lbl_80338244;
            *(float *)(entering + 0x14) = 1.0f;
            *(float *)(entering + 0x18) = 5.0f;
            ++entering[1];
        }
        break;
    case 2:
        fn_8011B354((struct MenuWidgetScaleNode **)(work + 0x12c), *(float *)(work + 0x18), 0);
        fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x168), *(float *)(lbl_80338244 + 0x18), 0);
        fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x1a4), *(float *)(lbl_80338244 + 0x18), 0);
        fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x1e0), *(float *)(lbl_80338244 + 0x18), 0);
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 255.0f, 128.0f, 255.0f, *(float *)(lbl_80338244 + 0x14));
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
        fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
        if (layout != 0) {
            scaling = lbl_80338244;
            *(float *)(scaling + 0x18) -= 0.15f;
            if (*(float *)(scaling + 0x18) < 0.3f)
                *(float *)(scaling + 0x18) = 0.3f;
        } else {
            scaling = lbl_80338244;
            *(float *)(scaling + 0x18) -= 0.15f;
            if (*(float *)(scaling + 0x18) < 0.4f)
                *(float *)(scaling + 0x18) = 0.4f;
        }
        {
            /* Unused initializer retains the original control-base address setup. */
            struct CharacterConfirm *control_hint = (struct CharacterConfirm *)lbl_8026E940;
            appearing = lbl_80338244;
            *(float *)(appearing + 0x14) += 4.0f;
            if (*(float *)(appearing + 0x14) > 200.0f || (((struct CharacterConfirm *)lbl_8026E940)[0].pressed & 0x100)) {
                if (layout != 0)
                    *(float *)(appearing + 0x18) = 0.3f;
                else
                    *(float *)(appearing + 0x18) = 0.4f;
                fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x12c), *(float *)(lbl_80338244 + 0x18), 0);
                fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x168), *(float *)(lbl_80338244 + 0x18), 0);
                fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x1a4), *(float *)(lbl_80338244 + 0x18), 0);
                fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x1e0), *(float *)(lbl_80338244 + 0x18), 0);
                fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 255.0f, 128.0f, 255.0f, 255.0f);
                fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, 255.0f);
                fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, 255.0f);
                fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, 255.0f);
                ++lbl_80338244[1];
            }
        }
        break;
    case 3:
        if (((struct CharacterControls *)lbl_8026E940)[0].pressed & 0x1100) {
            fn_80129D10(1, 23);
            ((struct CharacterContext *)lbl_803381B0)->flags &= ~0x10000000;
            if (((struct CharacterControls *)lbl_8026E940)[0].held & 0x10) {
                if (lbl_80338244[5] == 0 && (((struct CharacterContext *)lbl_803381B0)->flags & 0x1000))
                    ((struct CharacterContext *)lbl_803381B0)->flags |= 0x10000000;
                else if (lbl_80338244[5] == 1 && (((struct CharacterContext *)lbl_803381B0)->flags & 0x2000))
                    ((struct CharacterContext *)lbl_803381B0)->flags |= 0x10000000;
                else if (lbl_80338244[5] == 2 && (((struct CharacterContext *)lbl_803381B0)->flags & 0x4000))
                    ((struct CharacterContext *)lbl_803381B0)->flags |= 0x10000000;
                else if (lbl_80338244[5] == 3 && (((struct CharacterContext *)lbl_803381B0)->flags & 0x8000))
                    ((struct CharacterContext *)lbl_803381B0)->flags |= 0x10000000;
            }
            confirmed = lbl_80338244;
            *(float *)(confirmed + 0x14) = 255.0f;
            *(float *)(confirmed + 0x18) = 1.0f;
            ++confirmed[1];
            break;
        }
        if (layout == 5) {
            if (((struct CharacterControls *)lbl_8026E940)[0].repeat & 0x20002) {
                ++work[5];
                if ((lbl_80338244[5] & 1) == 0)
                    --lbl_80338244[5];
                else
                    fn_80129D10(1, 3);
            } else if (((struct CharacterControls *)lbl_8026E940)[0].repeat & 0x10001) {
                --work[5];
                if (lbl_80338244[5] & 1)
                    ++lbl_80338244[5];
                else
                    fn_80129D10(1, 3);
            } else if (((struct CharacterControls *)lbl_8026E940)[0].repeat & 0x80008) {
                work[5] -= 2;
                if (*(signed char *)(lbl_80338244 + 5) < 0)
                    lbl_80338244[5] += 2;
                else
                    fn_80129D10(1, 3);
            } else if (((struct CharacterControls *)lbl_8026E940)[0].repeat & 0x40004) {
                work[5] += 2;
                if (*(signed char *)(lbl_80338244 + 5) > 3)
                    lbl_80338244[5] -= 2;
                else
                    fn_80129D10(1, 3);
            }
        } else if (layout == 2) {
            if (((struct CharacterControls *)lbl_8026E940)[0].repeat & 0x20002) {
                if (work[5] != 2) {
                    ++work[5];
                    if (*(signed char *)(lbl_80338244 + 5) > 1)
                        lbl_80338244[5] = 1;
                    else
                        fn_80129D10(1, 3);
                }
            } else if (((struct CharacterControls *)lbl_8026E940)[0].repeat & 0x10001) {
                if (work[5] != 2) {
                    --work[5];
                    if (*(signed char *)(lbl_80338244 + 5) < 0)
                        lbl_80338244[5] = 0;
                    else
                        fn_80129D10(1, 3);
                }
            } else if (((struct CharacterControls *)lbl_8026E940)[0].repeat & 0x80008) {
                if (work[5] == 2) {
                    work[5] = 1;
                    fn_80129D10(1, 3);
                }
            } else if (((struct CharacterControls *)lbl_8026E940)[0].repeat & 0x40004) {
                if (lbl_80338244[5] != 2) {
                    lbl_80338244[5] = 2;
                    fn_80129D10(1, 3);
                }
            }
        } else {
            if (((struct CharacterControls *)lbl_8026E940)[0].repeat & 0x20002) {
                ++work[5];
                if (*(signed char *)(lbl_80338244 + 5) > 1)
                    lbl_80338244[5] = 1;
                else
                    fn_80129D10(1, 3);
            } else if (((struct CharacterControls *)lbl_8026E940)[0].repeat & 0x10001) {
                --work[5];
                if (*(signed char *)(lbl_80338244 + 5) < 0)
                    lbl_80338244[5] = 0;
                else
                    fn_80129D10(1, 3);
            }
        }
        fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x21c), 255.0f, 255.0f, 30.0f, 1.0f, 13);
        if (*(signed char *)(lbl_80338244 + 5) == 0) {
            if ((((struct CharacterContext *)lbl_803381B0)->flags & 0x1000) && (lbl_8026E954[0] & 0x10)) {
                fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x21c), 255.0f, 255.0f, 30.0f, 255.0f, 13);
                fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x21c), lbl_8024AA84[(layout) * 2] - 45.0f, 2);
                fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x21c), lbl_8024AA84[(layout) * 2 + 1] - 16.0f, 0);
            }
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 255.0f, 128.0f, 255.0f, 255.0f, 14);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x12c), lbl_8024AA84[(layout) * 2 + 1], 0);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x168), lbl_8024AA84[(layout + 1) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1a4), lbl_8024AA84[(layout + 2) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1e0), lbl_8024AA84[(layout + 3) * 2 + 1], 1);
        } else if (*(signed char *)(lbl_80338244 + 5) == 1) {
            if ((((struct CharacterContext *)lbl_803381B0)->flags & 0x2000) && (lbl_8026E954[0] & 0x10)) {
                fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x21c), 255.0f, 255.0f, 30.0f, 255.0f, 13);
                fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x21c), lbl_8024AA84[(layout + 1) * 2] - 45.0f, 2);
                fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x21c), lbl_8024AA84[(layout + 1) * 2 + 1] - 16.0f, 0);
            }
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 70.0f, 255.0f, 70.0f, 255.0f, 14);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x12c), lbl_8024AA84[(layout) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x168), lbl_8024AA84[(layout + 1) * 2 + 1], 0);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1a4), lbl_8024AA84[(layout + 2) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1e0), lbl_8024AA84[(layout + 3) * 2 + 1], 1);
        } else if (*(signed char *)(lbl_80338244 + 5) == 2) {
            if ((((struct CharacterContext *)lbl_803381B0)->flags & 0x4000) && (lbl_8026E954[0] & 0x10)) {
                fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x21c), 255.0f, 255.0f, 30.0f, 255.0f, 13);
                fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x21c), lbl_8024AA84[(layout + 2) * 2] - 45.0f, 2);
                fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x21c), lbl_8024AA84[(layout + 2) * 2 + 1] - 16.0f, 0);
            }
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 30.0f, 255.0f, 255.0f, 14);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x12c), lbl_8024AA84[(layout) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x168), lbl_8024AA84[(layout + 1) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1a4), lbl_8024AA84[(layout + 2) * 2 + 1], 0);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1e0), lbl_8024AA84[(layout + 3) * 2 + 1], 1);
        } else if (*(signed char *)(lbl_80338244 + 5) == 3) {
            if ((((struct CharacterContext *)lbl_803381B0)->flags & 0x8000) && (lbl_8026E954[0] & 0x10)) {
                fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x21c), 255.0f, 255.0f, 30.0f, 255.0f, 13);
                fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x21c), lbl_8024AA84[(layout + 3) * 2] - 45.0f, 2);
                fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x21c), lbl_8024AA84[(layout + 3) * 2 + 1] - 16.0f, 0);
            }
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x12c), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, 255.0f, 15);
            fn_8011B5E0((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 70.0f, 70.0f, 255.0f, 255.0f, 14);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x12c), lbl_8024AA84[(layout) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x168), lbl_8024AA84[(layout + 1) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1a4), lbl_8024AA84[(layout + 2) * 2 + 1], 1);
            fn_8011B394((struct MenuWidgetPositionNode **)(lbl_80338244 + 0x1e0), lbl_8024AA84[(layout + 3) * 2 + 1], 0);
        }
        break;
    case 4:
        fn_8011B5E0((struct MenuWidgetColorNode **)(work + 0x21c), 255.0f, 255.0f, 30.0f, 1.0f, 13);
        exiting = lbl_80338244;
        *(float *)(exiting + 0x14) -= 8.0f;
        *(float *)(exiting + 0x18) += 1.0f;
        if (*(signed char *)(exiting + 5) == 0) {
            fn_8011B53C((struct MenuWidgetColorNode **)(exiting + 0x12c), 255.0f, 128.0f, 255.0f, *(float *)(exiting + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x12c), *(float *)(lbl_80338244 + 0x18), 0);
            lbl_803381B0[0x15d] = 0;
            lbl_803381B0[0x160] = 0;
        } else if (*(signed char *)(exiting + 5) == 1) {
            fn_8011B53C((struct MenuWidgetColorNode **)(exiting + 0x12c), 128.0f, 128.0f, 128.0f, *(float *)(exiting + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 70.0f, 255.0f, 70.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x168), *(float *)(lbl_80338244 + 0x18), 0);
            lbl_803381B0[0x15d] = 6;
            lbl_803381B0[0x160] = 6;
        } else if (*(signed char *)(exiting + 5) == 2) {
            fn_8011B53C((struct MenuWidgetColorNode **)(exiting + 0x12c), 128.0f, 128.0f, 128.0f, *(float *)(exiting + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 30.0f, 255.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x1a4), *(float *)(lbl_80338244 + 0x18), 0);
            lbl_803381B0[0x15d] = 8;
            lbl_803381B0[0x160] = 8;
        } else if (*(signed char *)(exiting + 5) == 3) {
            fn_8011B53C((struct MenuWidgetColorNode **)(exiting + 0x12c), 128.0f, 128.0f, 128.0f, *(float *)(exiting + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x168), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1a4), 128.0f, 128.0f, 128.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B53C((struct MenuWidgetColorNode **)(lbl_80338244 + 0x1e0), 70.0f, 70.0f, 255.0f, *(float *)(lbl_80338244 + 0x14));
            fn_8011B354((struct MenuWidgetScaleNode **)(lbl_80338244 + 0x1e0), *(float *)(lbl_80338244 + 0x18), 0);
            lbl_803381B0[0x15d] = 7;
            lbl_803381B0[0x160] = 7;
        }
        if (*(float *)(lbl_80338244 + 0x14) <= 0.0f) {
            fn_8011B2FC((void **)(lbl_80338244 + 0x12c));
            fn_8011B2FC((void **)(lbl_80338244 + 0x168));
            fn_8011B2FC((void **)(lbl_80338244 + 0x1a4));
            fn_8011B2FC((void **)(lbl_80338244 + 0x1e0));
            fn_8011B2FC((void **)(lbl_80338244 + 0x21c));
            ++lbl_80338244[1];
        }
        break;
    case 5:
        work[0] = 6;
        lbl_80338244[1] = 0;
        lbl_80338244[2] = 0;
        break;
    }
    if ((lbl_8026E958[0] & 0x200) && lbl_80338244[0] == 10 && *(signed char *)(lbl_80338244 + 1) <= 3) {
        fn_80129D10(1, 1);
        lbl_80338244[0] = 5;
        lbl_80338244[1] = 0;
        lbl_80338244[2] = 0;
        cancelled = lbl_80338244;
        *(float *)(cancelled + 0x14) = 0.0f;
        *(float *)(cancelled + 0x18) = 0.0f;
        fn_8011B2FC((void **)(cancelled + 0x12c));
        fn_8011B2FC((void **)(lbl_80338244 + 0x168));
        fn_8011B2FC((void **)(lbl_80338244 + 0x1a4));
        fn_8011B2FC((void **)(lbl_80338244 + 0x1e0));
        fn_8011B2FC((void **)(lbl_80338244 + 0x21c));
        fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
        fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
        fn_8011B688(lbl_8020D860, 178, 350, 16, 0.35f, (void **)(lbl_80338244 + 0xb4));
        fn_8011B688(lbl_8020D86C, 178, 390, 16, 0.35f, (void **)(lbl_80338244 + 0xf0));
        fn_8019E94C();
    }
}

extern void fn_8011B2FC(void **list);

void fn_801A2458(void)
{
    unsigned char *work = lbl_80338244;
    if (*(signed char *)(work + 1) == 0) {
        fn_8011B2FC((void **)(lbl_80338244 + 0x3c));
        fn_8011B2FC((void **)(lbl_80338244 + 0x78));
        fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
        fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
        fn_8011B2FC((void **)(lbl_80338244 + 0x12c));
        fn_8011B2FC((void **)(lbl_80338244 + 0x168));
        fn_8011B2FC((void **)(lbl_80338244 + 0x1a4));
        fn_8011B2FC((void **)(lbl_80338244 + 0x1e0));
        fn_8011B8BC(0);
        {
            unsigned char *work = lbl_80338244;
            *(int *)(work + 0xc) = 300;
            ++work[1];
        }
    } else if (*(signed char *)(work + 1) == 1) {
        fn_800E4CEC(6);
        ++lbl_80338244[1];
    } else {
        if (*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x800000) {
            *(unsigned int *)(lbl_803381B0 + 0xa70) &= ~0x800000;
            work[0] = 3;
            lbl_80338244[1] = 0;
            lbl_80338244[2] = 0;
        } else {
            work[0] = 2;
            lbl_80338244[1] = 2;
            lbl_80338244[2] = 0;
        }
    }
}

extern void fn_800E0D70(void);

extern int fn_800E0DB8(void);

extern int fn_801C2A04(void);

extern void fn_80122738(int);

extern void fn_80125E6C(void);

extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);

extern void fn_801A0520(void);

extern void fn_801A3084(unsigned char *);

void fn_801A256C(void)
{
    struct OptionsControls {
        unsigned char pad[0x18];
        unsigned int pressed, held, repeat;
    };
    float position[3];
    unsigned char *work = lbl_80338244;
    switch (*(signed char *)(work + 1)) {
    case 0:
        fn_8011B2FC((void **)(lbl_80338244 + 0x3c));
        fn_8011B2FC((void **)(lbl_80338244 + 0x78));
        fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
        fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
        fn_8011B2FC((void **)(lbl_80338244 + 0x12c));
        fn_8011B2FC((void **)(lbl_80338244 + 0x168));
        fn_8011B2FC((void **)(lbl_80338244 + 0x1a4));
        fn_8011B2FC((void **)(lbl_80338244 + 0x1e0));
        fn_8011B8BC(0);
        {
            unsigned int *flags = (unsigned int *)(lbl_803381B0 + 0xa80);
            unsigned char *w = lbl_80338244;
            *flags &= 0x7fffffff;
            ++w[1];
        }
        break;
    case 1:
        if (work[2] == 0) {
            fn_800E0D70();
            ++lbl_80338244[2];
        } else if (fn_800E0DB8()) {
            lbl_80338244[1] = 3;
            lbl_80338244[2] = 0;
            lbl_80338244[6] = 0;
            lbl_80338244[7] = (lbl_803381B4 & 0x40000) ? 0 : (lbl_803381B4 & 0x20000) ? 1 : 2;
            lbl_80338244[8] = fn_801C2A04() == 1 ? 0 : 1;
            lbl_80338244[9] = ((lbl_803381B4 ^ 0x4000000) >> 26) & 1;
            fn_800E28FC(0, 255, 0, 10, 0);
        }
        break;
    case 2:
        if (work[2] == 0) {
            fn_8011B2FC((void **)(lbl_80338244 + 0x3c));
            fn_8011B2FC((void **)(lbl_80338244 + 0x78));
            fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
            fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
            fn_8011B2FC((void **)(lbl_80338244 + 0x12c));
            fn_8011B2FC((void **)(lbl_80338244 + 0x168));
            fn_8011B2FC((void **)(lbl_80338244 + 0x1a4));
            fn_8011B2FC((void **)(lbl_80338244 + 0x1e0));
            fn_8011B8BC(0);
            title_data_load();
            ++lbl_80338244[2];
        } else if (fn_800E0C94()) {
            unsigned int saved = ((struct OptionsControls *)lbl_8026E940)->pressed;
            ((struct OptionsControls *)lbl_8026E940)->pressed = 0;
            lbl_80338244[0] = 3;
            lbl_80338244[1] = 1;
            lbl_80338244[2] = 0;
            fn_8019DFFC();
            {
                unsigned char *w = lbl_80338244;
                *(float *)(*(unsigned char **)(w + 0x3c) + 0x44) = 168.0f;
                *(float *)(*(unsigned char **)(w + 0x44) + 0xb4) = 64.0f;
                *(float *)(*(unsigned char **)(w + 0x48) + 0xb4) = 64.0f;
                *(float *)(*(unsigned char **)(w + 0x4c) + 0xb4) = 64.0f;
                *(float *)(*(unsigned char **)(w + 0x50) + 0xb4) = 64.0f;
                *(float *)(*(unsigned char **)(w + 0x40) + 0xb4) += 10.0f;
                w[1] = 0;
            }
            lbl_80338244[2] = 0;
            fn_8019E2AC();
            lbl_80338244[1] = 0;
            lbl_80338244[2] = 0;
            lbl_80338244[4] = 2;
            fn_8019E5D8();
            lbl_80338244[0] = 8;
            lbl_80338244[1] = 0;
            lbl_80338244[2] = 0;
            fn_801A0520();
            *(float *)(lbl_80338244 + 0x18) = 512.0f;
            fn_801A0520();
            {
                unsigned char *w = lbl_80338244;
                *(float *)(w + 0x1c) = 300.0f;
                *(float *)(w + 0x18) = 0.4f;
                *(float *)(w + 0x14) = 220.0f;
            }
            fn_801A0520();
            {
                unsigned char *w = lbl_80338244;
                w[6] = w[7] = w[8] = w[9] = w[10] = w[11] = 0;
            }
            ((struct OptionsControls *)lbl_8026E940)->pressed = saved;
        }
        break;
    case 3:
        position[0] = 256.0f;
        position[1] = 224.0f;
        position[2] = 0.0f;
        {
            unsigned char *effect = fn_800C5228(0x37f, 0, position, 0x15);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x12c) = effect;
        }
        position[0] = 202.0f;
        position[1] = 65.0f;
        {
            unsigned char *effect = fn_800C5228(0x383, 0, position, 0x14);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x130) = effect;
        }
        position[0] = 203.0f;
        position[1] = 96.0f;
        {
            unsigned char *effect = fn_800C5228(0x384, 0, position, 0x14);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x134) = effect;
        }
        position[0] = 318.0f;
        position[1] = 65.0f;
        {
            unsigned char *effect = fn_800C5228(0x385, 0, position, 0x14);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x138) = effect;
        }
        position[0] = 318.0f;
        position[1] = 95.0f;
        {
            unsigned char *effect = fn_800C5228(0x386, 0, position, 0x14);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x13c) = effect;
        }
        position[0] = 76.0f;
        position[1] = 66.0f;
        {
            unsigned char *effect = fn_800C5228(0x380, 0, position, 0x14);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x168) = effect;
        }
        position[0] = 76.0f;
        position[1] = 97.0f;
        {
            unsigned char *effect = fn_800C5228(0x381, 0, position, 0x14);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x16c) = effect;
        }
        position[0] = 76.0f;
        position[1] = 128.0f;
        {
            unsigned char *effect = fn_800C5228(0x382, 0, position, 0x14);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x170) = effect;
        }
        position[0] = 457.0f;
        position[1] = 261.0f;
        {
            unsigned char *effect = fn_800C5228(0x387, 0, position, 0x14);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x174) = effect;
        }
        position[0] = 211.0f;
        position[1] = 409.0f;
        {
            unsigned char *effect = fn_800C5228(0x38a, 0, position, 0x10);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x150) = effect;
        }
        position[0] = 259.0f;
        position[1] = 224.0f;
        {
            unsigned char *effect = fn_800C5228(0x38f, 0, position, 0xe);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x178) = effect;
            *(int *)(effect + 0x10c) = 0x1050400;
            *(float *)(*(unsigned char **)(w + 0x178) + 0xb4) = 1.0f;
        }
        position[0] = 203.0f;
        position[1] = 62.0f;
        {
            unsigned char *effect = fn_800C5228(0x390, 0, position, 0xe);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x17c) = effect;
            *(int *)(effect + 0x10c) = 0x1050400;
            *(float *)(*(unsigned char **)(w + 0x17c) + 0xb4) = 1.0f;
        }
        position[0] = 319.0f;
        position[1] = 62.0f;
        {
            unsigned char *effect = fn_800C5228(0x391, 0, position, 0xe);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x180) = effect;
            *(int *)(effect + 0x10c) = 0x1050400;
            *(float *)(*(unsigned char **)(w + 0x180) + 0xb4) = 1.0f;
        }
        position[0] = 448.0f;
        position[1] = 31.0f;
        {
            unsigned char *effect = fn_800C5228(0x392, 0, position, 0xe);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x184) = effect;
            *(int *)(effect + 0x10c) = 0x1050400;
            *(float *)(*(unsigned char **)(w + 0x184) + 0xb4) = 1.0f;
        }
        position[0] = 448.0f;
        position[1] = 70.0f;
        {
            unsigned char *effect = fn_800C5228(0x393, 0, position, 0xe);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x188) = effect;
            *(int *)(effect + 0x10c) = 0x1050400;
            *(float *)(*(unsigned char **)(w + 0x188) + 0xb4) = 1.0f;
        }
        position[0] = 77.0f;
        position[1] = 66.0f;
        {
            unsigned char *effect = fn_800C5228(0x394, 0, position, 0xf);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x144) = effect;
        }
        position[0] = 204.0f;
        position[1] = 66.0f;
        {
            unsigned char *effect = fn_800C5228(0x395, 0, position, 0xf);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x148) = effect;
        }
        position[0] = 319.0f;
        position[1] = 65.0f;
        {
            unsigned char *effect = fn_800C5228(0x396, 0, position, 0xf);
            unsigned char *w = lbl_80338244;
            *(void **)(w + 0x14c) = effect;
            fn_801A3084(w);
        }
        ++lbl_80338244[1];
        break;
    case 4:
        if (((struct OptionsControls *)lbl_8026E940)->pressed & 0x100) {
            if (*(signed char *)(work + 6) == 3) {
                if (*(signed char *)(work + 7) == 0) {
                    unsigned int *flags = &lbl_803381B4;
                    *flags |= 0x40000;
                    *flags &= ~0x30000;
                } else if (*(signed char *)(work + 7) == 1) {
                    unsigned int *flags = &lbl_803381B4;
                    *flags &= ~0x40000;
                    *flags |= 0x20000;
                    *flags &= ~0x10000;
                } else if (*(signed char *)(work + 7) == 2) {
                    unsigned int *flags = &lbl_803381B4;
                    *flags &= ~0x60000;
                    *flags |= 0x10000;
                }
                if (lbl_80338244[8] == 0)
                    fn_80122738(1);
                else
                    fn_80122738(0);
                fn_80125E6C();
                if (lbl_80338244[9] == 0) {
                    unsigned int *flags = &lbl_803381B4;
                    *flags |= 0x4000000;
                } else {
                    unsigned int *flags = &lbl_803381B4;
                    *flags &= ~0x4000000;
                }
                fn_80129D10(1, 4);
                lbl_80338244[1] = 2;
                lbl_80338244[2] = 0;
            } else if (*(signed char *)(work + 6) == 4) {
                work[7] = 0;
                lbl_80338244[8] = fn_801C2A04() == 1 ? 0 : 1;
                lbl_80338244[9] = 0;
                fn_80129D10(1, 7);
            }
        } else if (((struct OptionsControls *)lbl_8026E940)->pressed & 0x200) {
            if (work[6] != 3)
                fn_80129D10(1, 1);
            lbl_80338244[6] = 3;
        } else if (((struct OptionsControls *)lbl_8026E940)->repeat & 0x20002) {
            if (work[6] <= 2) {
                fn_80129D10(1, 3);
                ++lbl_80338244[6];
            }
        } else if (((struct OptionsControls *)lbl_8026E940)->repeat & 0x10001) {
            if ((unsigned int)(work[6] - 1) <= 2) {
                fn_80129D10(1, 3);
                --lbl_80338244[6];
            } else if (*(signed char *)(work + 6) == 4) {
                fn_80129D10(1, 3);
                lbl_80338244[6] = 2;
            }
        } else if (((struct OptionsControls *)lbl_8026E940)->repeat & 0x80008) {
            if (work[6] == 0) {
                if ((unsigned int)(work[7] - 1) <= 1) {
                    fn_80129D10(1, 3);
                    --lbl_80338244[7];
                }
            } else if (*(signed char *)(lbl_80338244 + 6) == 1) {
                if (lbl_80338244[8] == 1) {
                    fn_80129D10(1, 3);
                    lbl_80338244[8] = 0;
                }
            } else if (*(signed char *)(lbl_80338244 + 6) == 2) {
                if (lbl_80338244[9] == 1) {
                    fn_80129D10(1, 3);
                    lbl_80338244[9] = 0;
                }
            } else if (*(signed char *)(lbl_80338244 + 6) == 4) {
                fn_80129D10(1, 3);
                lbl_80338244[6] = 3;
            }
        } else if (((struct OptionsControls *)lbl_8026E940)->repeat & 0x40004) {
            if (work[6] == 0) {
                if (work[7] <= 1) {
                    fn_80129D10(1, 3);
                    ++lbl_80338244[7];
                }
            } else if (*(signed char *)(lbl_80338244 + 6) == 1) {
                if (lbl_80338244[8] == 0) {
                    fn_80129D10(1, 3);
                    lbl_80338244[8] = 1;
                }
            } else if (*(signed char *)(lbl_80338244 + 6) == 2) {
                if (lbl_80338244[9] == 0) {
                    fn_80129D10(1, 3);
                    lbl_80338244[9] = 1;
                }
            } else if (*(signed char *)(lbl_80338244 + 6) == 3) {
                fn_80129D10(1, 3);
                lbl_80338244[6] = 4;
            }
        }
        fn_801A3084(lbl_80338244);
        break;
    }
}

void fn_801A3084(unsigned char *work)
{
    if (*(signed char *)(work + 6) == 0) {
        *(short *)(*(unsigned char **)(work + 0x150) + 0x224) = 0x38a;
        *(float *)(*(unsigned char **)(work + 0x144) + 0xb4) = 255.0f;
        *(float *)(*(unsigned char **)(work + 0x148) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x14c) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x178) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x17c) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x180) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x184) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x188) + 0xb4) = 120.0f;
    } else if (*(signed char *)(work + 6) == 1) {
        *(short *)(*(unsigned char **)(work + 0x150) + 0x224) = 0x38b;
        *(float *)(*(unsigned char **)(work + 0x144) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x148) + 0xb4) = 255.0f;
        *(float *)(*(unsigned char **)(work + 0x14c) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x178) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x17c) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x180) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x184) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x188) + 0xb4) = 120.0f;
    } else if (*(signed char *)(work + 6) == 2) {
        *(short *)(*(unsigned char **)(work + 0x150) + 0x224) = 0x38c;
        *(float *)(*(unsigned char **)(work + 0x144) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x148) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x14c) + 0xb4) = 255.0f;
        *(float *)(*(unsigned char **)(work + 0x178) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x17c) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x180) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x184) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x188) + 0xb4) = 120.0f;
    } else if (*(signed char *)(work + 6) == 3) {
        *(short *)(*(unsigned char **)(work + 0x150) + 0x224) = 0x38d;
        *(float *)(*(unsigned char **)(work + 0x144) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x148) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x14c) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x178) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x17c) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x180) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x184) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x188) + 0xb4) = 120.0f;
    } else if (*(signed char *)(work + 6) == 4) {
        *(short *)(*(unsigned char **)(work + 0x150) + 0x224) = 0x38e;
        *(float *)(*(unsigned char **)(work + 0x144) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x148) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x14c) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x178) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x17c) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x180) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x184) + 0xb4) = 120.0f;
        *(float *)(*(unsigned char **)(work + 0x188) + 0xb4) = 1.0f;
    }
    if (*(signed char *)(work + 7) == 0) {
        *(float *)(*(unsigned char **)(work + 0x168) + 0xb4) = 255.0f;
        *(float *)(*(unsigned char **)(work + 0x16c) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x170) + 0xb4) = 1.0f;
        *(short *)(*(unsigned char **)(work + 0x174) + 0x224) = 0x387;
        *(float *)(*(unsigned char **)(work + 0x144) + 0x44) = *(float *)(*(unsigned char **)(work + 0x168) + 0x44);
    } else if (*(signed char *)(work + 7) == 1) {
        *(float *)(*(unsigned char **)(work + 0x168) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x16c) + 0xb4) = 255.0f;
        *(float *)(*(unsigned char **)(work + 0x170) + 0xb4) = 1.0f;
        *(short *)(*(unsigned char **)(work + 0x174) + 0x224) = 0x388;
        *(float *)(*(unsigned char **)(work + 0x144) + 0x44) = *(float *)(*(unsigned char **)(work + 0x16c) + 0x44);
    } else {
        *(float *)(*(unsigned char **)(work + 0x168) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x16c) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x170) + 0xb4) = 255.0f;
        *(short *)(*(unsigned char **)(work + 0x174) + 0x224) = 0x389;
        *(float *)(*(unsigned char **)(work + 0x144) + 0x44) = *(float *)(*(unsigned char **)(work + 0x170) + 0x44);
    }
    if (work[8] == 0) {
        *(float *)(*(unsigned char **)(work + 0x130) + 0xb4) = 255.0f;
        *(float *)(*(unsigned char **)(work + 0x134) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x148) + 0x44) = *(float *)(*(unsigned char **)(work + 0x130) + 0x44);
    } else {
        *(float *)(*(unsigned char **)(work + 0x130) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x134) + 0xb4) = 255.0f;
        *(float *)(*(unsigned char **)(work + 0x148) + 0x44) = *(float *)(*(unsigned char **)(work + 0x134) + 0x44);
    }
    if (work[9] == 0) {
        *(float *)(*(unsigned char **)(work + 0x138) + 0xb4) = 255.0f;
        *(float *)(*(unsigned char **)(work + 0x13c) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x14c) + 0x44) = *(float *)(*(unsigned char **)(work + 0x138) + 0x44);
    } else {
        *(float *)(*(unsigned char **)(work + 0x138) + 0xb4) = 1.0f;
        *(float *)(*(unsigned char **)(work + 0x13c) + 0xb4) = 255.0f;
        *(float *)(*(unsigned char **)(work + 0x14c) + 0x44) = *(float *)(*(unsigned char **)(work + 0x13c) + 0x44);
    }
}

extern void fn_800E0D70(void);

extern int fn_800E0DB8(void);

extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);

extern void fn_801A0520(void);

struct TitleMenuColorWork;

extern void fn_801A3C94(struct TitleMenuColorWork *);

void fn_801A3430(void)
{
    struct TitleMovieState {
        unsigned char state, step;
        unsigned char pad02[10];
        int timer;
        unsigned char pad10[0x128];
        void *option, *movie;
    };
    struct TitleMovieControls {
        unsigned char pad[0x18];
        unsigned int pressed, held, repeat;
    };
    unsigned char *work = lbl_80338244;
    float position[3];
    switch (*(signed char *)(work + 1)) {
    case 0:
        fn_8011B2FC((void **)(lbl_80338244 + 0x3c));
        fn_8011B2FC((void **)(lbl_80338244 + 0x78));
        fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
        fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
        fn_8011B2FC((void **)(lbl_80338244 + 0x12c));
        fn_8011B2FC((void **)(lbl_80338244 + 0x168));
        fn_8011B2FC((void **)(lbl_80338244 + 0x1a4));
        fn_8011B2FC((void **)(lbl_80338244 + 0x1e0));
        fn_8011B8BC(0);
        lbl_80338244[6] = 0;
        ++lbl_80338244[1];
        break;
    case 1:
        if (work[2] == 0) {
            fn_800E0D70();
            ++lbl_80338244[2];
        } else if (fn_800E0DB8()) {
            lbl_80338244[1] = 3;
            lbl_80338244[2] = 0;
            fn_800E28FC(0, 255, 0, 10, 0);
        }
        break;
    case 2:
        if (work[2] == 0) {
            fn_8011B2FC((void **)(lbl_80338244 + 0x3c));
            fn_8011B2FC((void **)(lbl_80338244 + 0x78));
            fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
            fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
            fn_8011B2FC((void **)(lbl_80338244 + 0x12c));
            fn_8011B2FC((void **)(lbl_80338244 + 0x168));
            fn_8011B2FC((void **)(lbl_80338244 + 0x1a4));
            fn_8011B2FC((void **)(lbl_80338244 + 0x1e0));
            fn_8011B8BC(0);
            title_data_load();
            ++lbl_80338244[2];
        } else if (fn_800E0C94()) {
            unsigned char *controls = lbl_8026E940;
            unsigned int input = *(unsigned int *)(controls + 0x18);
            *(unsigned int *)(controls + 0x18) = 0;
            lbl_80338244[0] = 3;
            lbl_80338244[1] = 1;
            lbl_80338244[2] = 0;
            fn_8019DFFC();
            {
                unsigned char *work = lbl_80338244;
                *(float *)(*(unsigned char **)(work + 0x3c) + 0x44) = 168.0f;
                *(float *)(*(unsigned char **)(work + 0x44) + 0xb4) = 64.0f;
                *(float *)(*(unsigned char **)(work + 0x48) + 0xb4) = 64.0f;
                *(float *)(*(unsigned char **)(work + 0x4c) + 0xb4) = 64.0f;
                *(float *)(*(unsigned char **)(work + 0x50) + 0xb4) = 64.0f;
                *(float *)(*(unsigned char **)(work + 0x40) + 0xb4) += 10.0f;
                work[1] = 0;
            }
            lbl_80338244[2] = 0;
            fn_8019E2AC();
            lbl_80338244[1] = 0;
            lbl_80338244[2] = 0;
            lbl_80338244[4] = 2;
            fn_8019E5D8();
            lbl_80338244[0] = 8;
            lbl_80338244[1] = 0;
            lbl_80338244[2] = 0;
            fn_801A0520();
            *(float *)(lbl_80338244 + 0x18) = 512.0f;
            fn_801A0520();
            {
                unsigned char *work = lbl_80338244;
                *(float *)(work + 0x1c) = 300.0f;
                *(float *)(work + 0x18) = 0.4f;
                *(float *)(work + 0x14) = 220.0f;
            }
            fn_801A0520();
            lbl_80338244[5] = 1;
            {
                unsigned char *work = lbl_80338244;
                work[6] = work[7] = work[8] = work[9] = work[10] = work[11] = 0;
            }
            *(unsigned int *)(controls + 0x18) = input;
        }
        break;
    case 3:
        position[0] = 256.0f;
        position[1] = 224.0f;
        position[2] = 0.0f;
        *(void **)(lbl_80338244 + 0x12c) = fn_800C5228(0x39c, 0, position, 0x15);
        position[0] = 258.0f;
        position[1] = 149.0f;
        *(void **)(lbl_80338244 + 0x130) = fn_800C5228(0x39d, 0, position, 0x14);
        position[0] = 258.0f;
        position[1] = 303.0f;
        *(void **)(lbl_80338244 + 0x134) = fn_800C5228(0x39e, 0, position, 0x14);
        position[0] = 449.0f;
        position[1] = 408.0f;
        {
            void *effect = fn_800C5228(0x3a0, 0, position, 0x14);
            unsigned char *work = lbl_80338244;
            *(void **)(work + 0x138) = effect;
            ++work[1];
        }
        fn_801A3C94((struct TitleMenuColorWork *)lbl_80338244);
        break;
    case 4:
        if (((struct TitleMovieControls *)lbl_8026E940)->pressed & 0x100) {
            int selection = *(signed char *)(work + 6);
            if (selection == 0) {
                fn_80129D10(1, 23);
                fn_800E28FC(0, 0, 255, 15, 0);
                {
                    struct TitleMovieState *next = (struct TitleMovieState *)lbl_80338244;
                    next->timer = 60;
                    next->step = 7;
                }
            } else if (selection == 1) {
                if (*(unsigned int *)(lbl_803381B0 + 0xd4) & 4) {
                    fn_80129D10(1, 23);
                    fn_800E28FC(0, 0, 255, 15, 0);
                    {
                        struct TitleMovieState *next = (struct TitleMovieState *)lbl_80338244;
                        next->timer = 60;
                        next->step = 6;
                    }
                } else {
                    fn_80129D10(1, 1);
                }
            } else if (selection == 2) {
                fn_80129D10(1, 4);
                lbl_80338244[1] = 2;
                lbl_80338244[2] = 0;
            }
        } else if (((struct TitleMovieControls *)lbl_8026E940)->pressed & 0x200) {
            if (work[6] != 2)
                fn_80129D10(1, 1);
            lbl_80338244[6] = 2;
        } else if (((struct TitleMovieControls *)lbl_8026E940)->repeat & 0x80008) {
            if (work[6] != 0) {
                fn_80129D10(1, 3);
                --lbl_80338244[6];
            }
        } else if (((struct TitleMovieControls *)lbl_8026E940)->repeat & 0x40004) {
            if (work[6] != 2) {
                fn_80129D10(1, 3);
                ++lbl_80338244[6];
            }
        }
        fn_801A3C94((struct TitleMenuColorWork *)lbl_80338244);
        break;
    case 5:
        if (--*(int *)(work + 0xc) < 0) {
            fn_801A3C94((struct TitleMenuColorWork *)work);
            fn_800E4CEC(0);
            fn_8011B2FC((void **)(lbl_80338244 + 0x3c));
            fn_8011B2FC((void **)(lbl_80338244 + 0x78));
            fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
            fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
            fn_8011B2FC((void **)(lbl_80338244 + 0x12c));
            fn_8011B2FC((void **)(lbl_80338244 + 0x168));
            fn_8011B2FC((void **)(lbl_80338244 + 0x1a4));
            fn_8011B2FC((void **)(lbl_80338244 + 0x1e0));
            lbl_80338244[6] = 0;
            lbl_80338244[1] = 3;
            lbl_80338244[2] = 0;
            fn_800E28FC(0, 255, 0, 10, 0);
        }
        break;
    case 6:
        if (--*(int *)(work + 0xc) < 0) {
            fn_801A3C94((struct TitleMenuColorWork *)work);
            fn_800E4CEC(2);
            fn_8011B2FC((void **)(lbl_80338244 + 0x3c));
            fn_8011B2FC((void **)(lbl_80338244 + 0x78));
            fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
            fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
            fn_8011B2FC((void **)(lbl_80338244 + 0x12c));
            fn_8011B2FC((void **)(lbl_80338244 + 0x168));
            fn_8011B2FC((void **)(lbl_80338244 + 0x1a4));
            fn_8011B2FC((void **)(lbl_80338244 + 0x1e0));
            lbl_80338244[6] = 1;
            lbl_80338244[1] = 3;
            lbl_80338244[2] = 0;
            fn_800E28FC(0, 255, 0, 10, 0);
        }
        break;
    case 7:
        if (--*(int *)(work + 0xc) < 0) {
            float position2[3];
            void *effect;
            fn_8011B2FC((void **)(work + 0x12c));
            fn_800E28FC(0, 255, 0, 10, 0);
            position2[0] = 256.0f;
            position2[1] = 224.0f;
            effect = fn_800C5228(0x3f5, 0, position2, 0x14);
            {
                struct TitleMovieState *next = (struct TitleMovieState *)lbl_80338244;
                next->movie = effect;
                next->timer = 240;
                next->step = 8;
            }
        }
        break;
    case 8:
        if (--*(int *)(work + 0xc) < 0) {
            fn_800E4CEC(0);
            fn_8011B2FC((void **)(lbl_80338244 + 0x3c));
            fn_8011B2FC((void **)(lbl_80338244 + 0x78));
            fn_8011B2FC((void **)(lbl_80338244 + 0xb4));
            fn_8011B2FC((void **)(lbl_80338244 + 0xf0));
            fn_8011B2FC((void **)(lbl_80338244 + 0x12c));
            fn_8011B2FC((void **)(lbl_80338244 + 0x168));
            fn_8011B2FC((void **)(lbl_80338244 + 0x1a4));
            fn_8011B2FC((void **)(lbl_80338244 + 0x1e0));
            lbl_80338244[6] = 0;
            lbl_80338244[1] = 3;
            lbl_80338244[2] = 0;
            fn_800E28FC(0, 255, 0, 10, 0);
        }
        break;
    }
}

typedef struct TitleMenuColorItem {
    unsigned char padding00[0xA8];
    float red, green, blue;
    unsigned char paddingB4[0x224 - 0xB4];
    unsigned short resource;
} TitleMenuColorItem;

typedef struct TitleMenuColorWork {
    unsigned char padding00[6];
    signed char selection;
    unsigned char padding07[0x130 - 7];
    TitleMenuColorItem *sprite0, *sprite1, *sprite2;
} TitleMenuColorWork;

void fn_801A3C94(TitleMenuColorWork *menu)
{
    if ((*(unsigned int *)(lbl_803381B0 + 0xD4)) & 4)
        menu->sprite1->resource = 0x39F;
    else
        menu->sprite1->resource = 0x39E;
    if (menu->selection == 0) {
        menu->sprite0->red = 255.0f;
        menu->sprite0->green = 255.0f;
        menu->sprite0->blue = 255.0f;
        menu->sprite1->red = 80.0f;
        menu->sprite1->green = 80.0f;
        menu->sprite1->blue = 80.0f;
        menu->sprite2->resource = 0x3A0;
    } else if (menu->selection == 1) {
        menu->sprite0->red = 80.0f;
        menu->sprite0->green = 80.0f;
        menu->sprite0->blue = 80.0f;
        menu->sprite1->red = 255.0f;
        menu->sprite1->green = 255.0f;
        menu->sprite1->blue = 255.0f;
        menu->sprite2->resource = 0x3A0;
    } else if (menu->selection == 2) {
        menu->sprite0->red = 80.0f;
        menu->sprite0->green = 80.0f;
        menu->sprite0->blue = 80.0f;
        menu->sprite1->red = 80.0f;
        menu->sprite1->green = 80.0f;
        menu->sprite1->blue = 80.0f;
        menu->sprite2->resource = 0x3A1;
    }
}
