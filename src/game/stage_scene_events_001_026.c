#include "include_asm.h"

typedef struct EntityLookupRecord {
    unsigned char before_flags[0x8c];
    unsigned int flags;
    unsigned char before_id[0x7b8 - 0x90];
    unsigned short id;
    unsigned char tail[0x7c8 - 0x7ba];
} EntityLookupRecord;

extern void (*lbl_8023C060[])(void *event);

void fn_8012A98C(void *event)
{
    lbl_8023C060[((unsigned char *)event)[0x90]](event);
}

void fn_8012A9C4(void *event)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    unsigned char *p = event;

    *(void **)(p + 0xD8) = fn_8009F3C4(-1, 0x16B707, 0x88, 0,
        0.0f, 3, 0.0f, 1050.0f, 16870.0f,
        0x01000202U, 0, 0);
    *(void **)(p + 0xDC) = fn_8009F3C4(-1, 0x16B707, 0x88, 0,
        0.0f, 3, 0.0f, 1050.0f, 17170.0f,
        0x01000202U, 0, 0);
    p[0x90] = 1;
}

void fn_8012AA84(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern EntityLookupRecord *findActiveEntityById(int);
    extern float fn_8019D704(void);
    extern int fn_8018A114(float *, int);
    extern void fn_80006D98(float, float, float);
    extern const float lbl_80206578[];
    extern const float lbl_8020657C[];
    extern const float lbl_80206580[];
    extern const float lbl_80206584[];
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned char *p = event;
    unsigned char *entity;

    if (*(int *)(context + 0xC58) < 0 && *(signed char *)(context + 0xF1) <= 1) {
        for (entity = *(unsigned char **)(context + 4);
             entity < *(unsigned char **)(context + 4) + *(int *)(context + 0x38) * 0x1270;
             entity += 0x1270) {
            if (entity[0x94] == 0 && entity[0x90] == 6) {
                *(short *)(entity + 0xFAC) = 800;
                *(short *)(entity + 0xFAE) = 800;
            }
        }
    }
    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x10000000U) {
        unsigned char *object = (unsigned char *)findActiveEntityById(0x9E);
        if (object) {
            *(unsigned int *)(object + 0x7A8) &= ~0x20U;
            *(unsigned int *)(object + 0x8C) &= ~4U;
        }
    }
    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x08000000U) {
        entity = *(unsigned char **)(p + 0xD8);
        if (entity)
            *(unsigned int *)(entity + 0x8C) |= 0x40;
        entity = *(unsigned char **)(p + 0xDC);
        if (entity)
            *(unsigned int *)(entity + 0x8C) |= 0x40;
    }
    *(float *)(lbl_803381B0 + 0x524B4) = fn_8019D704() * lbl_80206578[0];
    {
        float value = fn_8019D704() * lbl_80206578[0];
        context = lbl_803381B0;
        *(float *)(context + 0x524B8) = value;
    }
    if (*(unsigned int *)(context + 0xAB0) & 0x10000U)
        player[0x794] = 1;
    else
        player[0x794] = 0;
    for (entity = *(unsigned char **)(lbl_803381B0 + 4);
         entity < *(unsigned char **)(lbl_803381B0 + 4) + *(int *)(lbl_803381B0 + 0x38) * 0x1270;
         entity += 0x1270) {
        if (entity[0x94] == 9 || entity[0x94] == 0x55) {
            if (fn_8018A114((float *)(entity + 0x19C), 15))
                entity[0x794] = 1;
            else
                entity[0x794] = 0;
        }
    }
    fn_80006D98(lbl_8020657C[0], lbl_80206580[0], lbl_80206584[0]);
    if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x20U) {
        unsigned char *object = (unsigned char *)findActiveEntityById(0x1C0);
        if (object) {
            *(unsigned int *)(object + 0x7A8) &= ~2U;
            *(unsigned int *)(object + 0x8C) &= ~4U;
        }
    }
}

extern void (*lbl_8023C068[])(void *event);

void fn_8012ACB8(void *event)
{
    lbl_8023C068[((unsigned char *)event)[0x90]](event);
}

void fn_8012ACF0(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8018A344(int, int);
    extern int fn_800FE1AC(void *object, int flag);
    extern void fn_8009F65C(int);
    unsigned char *context = lbl_803381B0;
    unsigned char *entity = lbl_802C6280;

    if ((*(unsigned int *)(context + 0xC8C) & 0xFFFF0000U) == 0) {
        if ((*(unsigned int *)(context + 0x114) & 0x40000U) == 0) {
            fn_8018A344(1, 0);
        }
        ((unsigned char *)event)[0x90] = 2;
    } else {
        *(short *)(context + 0xE0) = 0;
        fn_800FE1AC(entity, 0);
        fn_8009F65C(0);
        ((unsigned char *)event)[0x90] = 1;
    }
}

void fn_8012AD74(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *);
    extern void fn_8018A344(int, int);
    extern int fn_800FE1AC(void *, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8018A744(void *, int);
    extern void fn_8011A15C(void);
    extern const float lbl_80206588[], lbl_8020658C[], lbl_80206590[], lbl_80206594[], lbl_80206598[], lbl_8020659C[];
    extern const float lbl_802065A0[], lbl_802065A4[], lbl_802065A8[], lbl_802065AC[];
    unsigned char *p = event;
    unsigned char *actor = lbl_802C6280;
    switch (p[0x91]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x114) & 0x40000U) {
            fn_8019CF9C(p);
            break;
        }
        fn_8018A344(1, 0);
        *(short *)(lbl_803381B0 + 0xE0) = 0;
        fn_800FE1AC(actor, 0);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_80206588[0], lbl_8020658C[0], lbl_80206590[0], lbl_80206594[0], lbl_80206598[0], lbl_8020659C[0]);
        *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x8000U;
        *(float *)(actor + 0x18C) = lbl_802065A0[0];
        *(float *)(actor + 0x1F8) = lbl_802065A0[0];
        ++p[0x91];
        break;
    case 1:
        fn_800F93A4(actor, 6, 0, 0, 0);
        *(float *)(actor + 0x7EC) = lbl_802065A4[0];
        *(unsigned int *)(actor + 0x8C) &= ~0x1000U;
        ++p[0x91];
        break;
    case 2:
        *(float *)(actor + 0x18C) += lbl_802065A8[0];
        *(float *)(actor + 0x7EC) += lbl_802065AC[0];
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4)) {
            *(unsigned int *)(actor + 0x8C) |= 0x1000U;
            fn_8018A744(p, 1);
            fn_8019CF9C(p);
            fn_8011A15C();
            *(unsigned int *)(lbl_803381B0 + 0x114) |= 0x40000U;
        }
        break;
    }
}

struct StageCueActor;

void fn_8012AF20(void *event)
{
    typedef struct { unsigned int action[4]; } ActionTable;
    typedef struct { float x, y, z; } Position;
    typedef struct { unsigned char pad[0x34]; short a, b, c, unused; void *actor; unsigned int extra; } EffectAttachment;
    extern const ActionTable lbl_802065B0[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8023C074[];
    extern int fn_800FE1AC(void *, int);
    extern void fn_8012BFA0(void *);
    extern int fn_8018AC50(void *, void *, void *);
    extern void fn_800E2A84(void);
    extern void fn_801C8398(void *);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8018A344(int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8018A6A0(void *, int, float, float, float, float, float);
    extern void fn_800EA618(void *, void *, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800D7A54(void *);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void fn_801920D0(int, void *, unsigned int);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_800C5228(int, int, float *, int);
    extern void *fn_8011825C(unsigned int);
    extern void fn_800D8464(struct StageCueActor *, int *);
    extern void fn_800E0744(int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern float fn_8019D704(void), fn_8019D6A4(void);
    extern void *fn_800C513C(int, int, float *);
    extern int fn_80005378(int, int, float);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_8018A220(int, int, int, float, float, float);
    extern const float lbl_802065C0[];
    extern const float lbl_802065C4[];
    extern const float lbl_802065C8[];
    extern const float lbl_802065CC[];
    extern const float lbl_802065D0[];
    extern const float lbl_802065D4[];
    extern const float lbl_802065D8[];
    extern const float lbl_802065DC[];
    extern const float lbl_802065E0[];
    extern const float lbl_802065E4[];
    extern const float lbl_802065E8[];
    extern const float lbl_802065EC[];
    extern const float lbl_802065F0[];
    extern const float lbl_802065F4[];
    extern const float lbl_802065F8[];
    extern const float lbl_802065FC[];
    extern const float lbl_80206600[];
    extern const float lbl_80206604[];
    extern const float lbl_80206608[];
    extern const float lbl_8020660C[];
    extern const float lbl_80206610[];
    extern const float lbl_80206614[];
    extern const float lbl_80206618[];
    extern const float lbl_8020661C[];
    extern const float lbl_80206620[];
    extern const float lbl_80206624[];
    extern const float lbl_80206628[];
    extern const float lbl_8020662C[];
    extern const float lbl_80206630[];
    extern const float lbl_80206634[];
    extern const float lbl_80206638[];
    extern const float lbl_8020663C[];
    extern const float lbl_80206640[];
    extern const float lbl_80206644[];
    extern const float lbl_80206648[];
    extern const float lbl_8020664C[];
    extern const float lbl_80206650[];
    extern const float lbl_80206654[];
    extern const float lbl_80206658[];
    extern const float lbl_8020665C[];
    extern const float lbl_80206660[];
    extern const float lbl_80206664[];
    extern const float lbl_80206668[];
    extern const float lbl_8020666C[];
    extern const float lbl_80206670[];
    extern const float lbl_80206674[];
    extern const float lbl_80206678[];
    extern const float lbl_8020667C[];
    extern const float lbl_80206680[];
    extern const float lbl_80206684[];
    extern const float lbl_80206688[];
    Position output;
    unsigned char *context0 = lbl_803381B0;
    unsigned char *camera = *(unsigned char **)(context0 + 0x18);
    ActionTable actions = lbl_802065B0[0];
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(p + 0xE4);
    unsigned char *other = *(unsigned char **)(p + 0xE8);
    unsigned char *child;
    unsigned char *effect;
    EffectAttachment *attachment;
    short i;
#define F(b,o) (*(float *)((b)+(o)))
#define U(b,o) (*(unsigned int *)((b)+(o)))
#define S(b,o) (*(short *)((b)+(o)))
#define H(b,o) (*(unsigned short *)((b)+(o)))
#define P(b,o) (*(void **)((b)+(o)))
#define C(n) (lbl_##n[0])
    S(context0,0xE0) = 0;
    fn_800FE1AC(player, 0);
    fn_8012BFA0(p);
    if (fn_8018AC50(p, 0, 0)) {
        p[0x92] = 27;
        U(lbl_803381B0,0xA80) |= 0xF8000;
    }
    switch (p[0x92]) {
    case 0: {
        unsigned char *context1;
        U(player,0x8C) |= 0x40006;
        U(player,0x7A8) |= 0x20;
        F(player,0x184) = C(802065C0);
        F(player,0x188) = C(802065C4);
        F(player,0x18C) = C(802065C8);
        F(player,0x78) = F(player,0x7C) = F(player,0x80) = C(802065CC);
        fn_800E2A84();
        fn_801C8398(lbl_803381B0 + 0x1DFC);
        U(p,0x198) = fn_800E28FC(0x14000000, -1, 0, 20, 0);
        fn_8018A344(1, 0);
        S(lbl_803381B0,0xE0) = 0;
        fn_800FE1AC(player, 0);
        U(lbl_803381B0,0xA80) |= 0xF8000;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(C(802065C0), C(802065D0), C(802065D4), C(802065D8), C(802065DC), C(802065E0));
        context1 = lbl_803381B0;
        U(context1,0xA98) &= ~0x8000U;
        F(context1,0x1AF8) = C(802065C4);
        F(player,0x194) = C(802065E4);
        other = fn_8009F3C4(-1, 0x40707, 0x85, 0, C(802065C0), 255, C(802065E8), C(802065EC), C(802065F0), 0x202, 255, 0);
        P(p,0xE8) = other;
        child = fn_8009F3C4(-1, 0x707, 0x7C, 0, C(802065C0), 255, C(802065C0), C(802065C0), C(802065C0), 0x202, 255, 0);
        P(p,0xEC) = child;
        if (other) {
            register float angle asm("fr12") = C(802065F4);
            register float speed asm("fr0") = C(802065F8);
            float height = C(802065FC);
            U(other,0x17C) &= ~0xC00000U;
            U(other,0x17C) |= 0x1200000U;
            U(other,0x17C) &= 0xEF207FFF;
            F(other,0x7AC) = C(802065C0);
            asm("" : "+f"(angle));
            F(other,0x190) = angle;
            asm("" : "+f"(speed));
            F(other,0x7B0) = speed;
            F(other,0x7B4) = height;
            fn_8018A6A0(child, 1, C(802065C0), C(802065C0), C(802065C0), C(802065C0), C(802065CC));
            fn_800EA618(child + 0x250, other, 4);
            U(child,0x178) |= 0xA0000;
        }
        fn_800F93A4(player, 0x3B, 0, 1, 0);
        ++p[0x92];
        break;
    }
    case 1: {
        if (fn_800D7A54(p)) {
            p[0x93] = 0;
            ++p[0x92];
        }
        break;
    }
    case 2: {
        switch (p[0x93]) {
        case 0:
            fn_8012A478();
            ++p[0x93];
        case 1:
            if (fn_8012A4B0()) {
                fn_8012A368(4);
                fn_801920D0(14, lbl_8023C074, 0);
                U(lbl_803381B0,0xA98) |= 0x8000;
                S(p,0x9C) = 0;
                ++p[0x93];
            }
            break;
        case 2:
            F(camera,8) = C(802065C0);
            fn_801C8C60((float *)(other + 0x184), (float *)(other + 0x7AC), (float *)(other + 0x184));
            if (++S(p,0x9C) > 80)
                p[0x93] = 5;
            break;
        case 5:
            fn_801C8C60((float *)(other + 0x184), (float *)(other + 0x7AC), (float *)(other + 0x184));
            output.x = C(80206600);
            output.y = C(80206604);
            effect = fn_800C5228(0x22C, 1, &output.x, 0x11);
            if (effect)
                F(effect,0x9C) = C(80206608), F(effect,0x98) = C(80206608);
            fn_800050EC(0, 0, 1);
            S(p,0x9C) = 0;
            ++p[0x92];
            break;
        }
        break;
    }
    case 3: {
        fn_801C8C60((float *)(other + 0x184), (float *)(other + 0x7AC), (float *)(other + 0x184));
        if (++S(p,0x9C) > 120) {
            U(player,0x7A8) &= ~0x20U;
            fn_800D8464((struct StageCueActor *)lbl_802C6280, fn_8011825C(0x3C));
            ++p[0x92];
        }
        break;
    }
    case 4: {
        unsigned char *context2;
        context2 = lbl_803381B0;
        F(context2,0x1BFC) = C(8020660C);
        F(context2,0x1C00) = C(8020660C);
        U(context2,0xA78) |= 0x08000000;
        F(context2,0x1AF8) = F(player,0x1A0) + C(80206610) - C(80206610);
        F(player,0x188) -= C(80206614);
        if (F(player,0x64) < C(80206618)) {
            fn_800E0744(0);
            F(lbl_803381B0,0x1AF8) = F(player,0x1A0) + C(80206610) - C(80206610);
            ++p[0x92];
        }
        break;
    }
    case 5: {
        F(player,0x188) -= C(8020660C);
        if (U(player,0x7E8) == 0) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(C(802065C0), C(8020661C), C(802065D4), C(80206620), C(802065DC), C(802065E0));
        }
        if (F(player,0x188) <= F(player,0x2D4)) {
            for (i = 0; i < 4; ++i) {
                fn_800067D0(*(signed char *)(player + 0x794), U(player,0x8C) & 0x80000U,
                    player + 0x60, player + 0x6C, 0, &output, 0, 0);
                output.x += fn_8019D704() * C(80206624);
                output.z += fn_8019D704() * C(80206624);
                output.y += fn_8019D6A4() * C(80206628);
                effect = fn_800C513C(0x128, 1, &output.x);
                if (effect) {
                    F(effect,0x98) = C(8020662C);
                    F(effect,0x5C) = C(802065CC);
                }
            }
            fn_80005378(2, 15, C(80206624));
            F(player,0x194) = C(802065C0);
            fn_800F93A4(player, 0x38, 0, 0, 0);
            S(p,0x9C) = 0;
            ++p[0x92];
        }
        break;
    }
    case 6: {
        if (++S(p,0x9C) > 120) {
            ++p[0x92];
            S(p,0x9C) = 0;
            S(p,0x9E) = 0;
            p[0x93] = 0;
        }
        break;
    }
    case 7: {
        if (U(player,0x174) & 0x10000) {
            fn_800F93A4(player, actions.action[S(p,0x9C)], 0, 1, 4);
            if (++H(p,0x9C) > 3)
                ++p[0x92];
        }
    }
    case 8: {
        if (S(p,0x9C) > 2) {
            switch (p[0x93]) {
            case 0:
                ++p[0x93];
            case 1:
                fn_800D8464((struct StageCueActor *)lbl_802C6280, fn_8011825C(0x3E));
                ++p[0x93];
            case 2:
                if (++S(p,0x9E) > 520) {
                    S(p,0x9C) = 0;
                    S(p,0x1A0) = 1;
                    ++p[0x92];
                    S(p,0x9E) = 0;
                }
                break;
            }
        }
        break;
    }
    case 9: {
        int handle;
        do {
            U(player,0x2C4) |= 0x40000;
            handle = fn_800E28FC(0x4000000, 0, 255, 60, 0);
        } while (0);
        U(p,0x198) = handle;
        {
            register unsigned char *context3 asm("r11");
            register unsigned char *argument asm("r3");
            register unsigned int a4 asm("r4"), a5 asm("r5");
            register unsigned int a6 asm("r6"), a7 asm("r7");
            register unsigned int flags70 asm("r9"), flags8c asm("r0");

            /* Keep the handle store and argument setup in their original order. */
            a4 = 0x76;
            asm("" : "+r"(a4) : "m"(U(p,0x198)) : "r11", "r3");
            context3 = lbl_803381B0;
            asm("" : "+r"(context3) : "r"(a4) : "r3", "r5", "r6", "r7");
            argument = player;
            asm("" : "+r"(argument) : "r"(context3) : "r5", "r6", "r7", "r9", "r0");
            a5 = 0;
            a6 = 1;
            asm("" : "+r"(a5), "+r"(a6) : "r"(argument) : "r9", "r0", "r7");
            flags70 = U(context3,0xA70);
            a7 = 4;
            flags8c = U(context3,0xA8C);
            U(context3,0xA70) = flags70 | 0x20;
            U(context3,0xA8C) = flags8c | 0xA000000;
            fn_800F93A4(argument, a4, a5, a6, a7);
        }
        ++p[0x92];
    }
    case 10: {
        if (U(player,0x174) & 0x10000) {
            fn_800F93A4(player, 0x77, 0, 1, 4);
            ++p[0x92];
        }
    }
    case 11: {
        unsigned char *context4;
        if (fn_800E2A20(U(p,0x198))) {
            U(player,0x2C4) &= ~0x40000U;
            fn_800E2A5C(U(p,0x198));
            context4 = lbl_803381B0;
            U(context4,0xA80) |= 0x8000;
            U(context4,0xA70) &= ~0x20U;
            ++p[0x92];
        }
    }
    case 12: {
        if (++S(p,0x9C) > 880)
            ++p[0x92];
        break;
    }
    case 13: {
        fn_800D8464((struct StageCueActor *)player, fn_8011825C(0x40));
        S(p,0x9C) = 0;
        S(p,0x9E) = 0;
        ++p[0x92];
    }
    case 14: {
        ++p[0x92];
    }
    case 15: {
        if (++S(p,0x9C) > 450)
            ++p[0x92];
        break;
    }
    case 16: {
        S(p,0x9C) = 0;
        ++p[0x92];
        S(p,0x9E) = 0;
    }
    case 17: {
        if (++S(p,0x9C) > 540)
            ++p[0x92];
        break;
    }
    case 18: {
        S(p,0x9C) = 0;
        ++p[0x92];
        S(p,0x9E) = 0;
    }
    case 19: {
        if (++S(p,0x9C) > 400) {
            actor = fn_800F47C8(-1, 0x40307, 0x8D, 1, C(802065C0), 0, C(802065C0), C(802065E0), F(player,0x18C), 0x202, 0);
            if (actor) {
                fn_800EA618(actor + 0x250, 0, 0);
                U(actor,0x8C) |= 0x40000;
                F(actor,0x78) = F(actor,0x7C) = F(actor,0x80) = C(80206630);
                F(actor,0x198) = C(802065F4);
                F(p,0xA4) = C(80206634);
                P(p,0xE4) = actor;
                effect = fn_800C503C(0x12F, 0x2B, P(actor,0x84), 0);
                if (effect) {
                    effect[0xCA] = 1;
                    F(effect,0x88) = C(80206638);
                    F(effect,0x98) = C(8020663C);
                    attachment = (EffectAttachment *)(effect + 0x114);
                    attachment->a = 200;
                    attachment->b = 3;
                    attachment->c = 6;
                    attachment->actor = actor;
                    attachment->extra = 0;
                    U(effect,0x10C) = 0x1040100;
                }
                S(p,0x9C) = 0;
                ++p[0x92];
                S(p,0x9E) = 0;
            }
        }
        break;
    }
    case 20: {
        F(actor,0x188) -= F(p,0xA4);
        if (++S(p,0x9C) > 200) {
            { int handle = fn_800E28FC(0x4000000, 0, -1, 5, 0);
              unsigned char *system = lbl_803381B0;
U(p,0x198) = handle; U(system,0xA8C) |= 0x8000; }
            ++S(p,0x9C);
            ++p[0x92];
        }
        break;
    }
    case 21: {
        if (fn_800E2A20(U(p,0x198))) {
do {
            fn_800E2A5C(U(p,0x198));
            U(lbl_803381B0,0xA80) &= ~0x8000U;
            fn_800F93A4(player, 0x37, 0, 1, 5);
} while (0);
{
register unsigned char *system asm("r9");
register unsigned int a3 asm("r3"), a4 asm("r4"), a5 asm("r5"), a6 asm("r6"), a7 asm("r7");
register unsigned int flags asm("r0");
system=lbl_803381B0; a6=5;
asm("" : "+r"(system) : "r"(a6) : "r7", "r4", "r5", "r3");
a7=0;
asm("" : "+r"(a7) : "r"(system) : "r4", "r5", "r3");
a4=-1U;
asm("" : "+r"(a4) : "r"(a7) : "r0", "r5", "r3");
flags=U(system,0xA8C);
asm("" : "+r"(flags) : "r"(a4) : "r5", "r3");
a5=0; a3=0x14000000;
asm("" : "+r"(flags) : "r"(a5), "r"(a3));
U(system,0xA8C)=flags&~0x8000U;
U(p,0x198)=fn_800E28FC(a3,a4,a5,a6,a7);
}
            U(actor,0x8C) = 0x307;
            F(actor,0x78) = F(actor,0x7C) = F(actor,0x80) = C(80206640);
            F(actor,0x60) = C(80206644);
            F(actor,0x64) = C(802065C0);
            F(actor,0x68) = C(802065C0);
            F(actor,0x6C) = C(80206648);
            F(actor,0x70) = C(8020664C);
            F(actor,0x74) = C(80206650);
            fn_800EA618(actor + 0x250, player, 6);
            U(player,0x17C) &= ~0x10000U;
            U(player,0x17C) |= 0x8000;
            U(player,0x17C) &= ~0x4000U;
            U(player,0x17C) |= 0x2000;
            U(player,0x17C) &= ~0x1800U;
            S(p,0x9C) = 0;
            ++p[0x92];
        }
        break;
    }
    case 22: {
        unsigned char *context5;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(C(80206654), C(80206658), C(8020665C), C(80206660), 4.71f, C(80206664));
        context5 = lbl_803381B0;
        F(context5,0x1BFC) = C(80206668);
        F(context5,0x1C00) = C(80206668);
        U(context5,0xA78) |= 0x08000000;
        if (S(p,0x9C) > 60)
            U(context5,0xA8C) |= 0x8000;
        if (++S(p,0x9C) > 120) {
            lbl_803381B0[0xDFF0] = 1;
            U(lbl_803381B0,0xA98) |= 0x100;
            { unsigned char *argument = player; asm("" : "+r"(argument)); fn_800F93A4(argument, 0x2C, 0, 0, 0); }
            F(player,0x194) = C(8020666C);
            U(lbl_803381B0,0xA8C) &= ~0x8000U;
            U(p,0x198) = fn_800E28FC(0x14000000, -1, 0, 5, 0);
            F(actor,0x64) = C(802065C0);
            F(actor,0x68) = C(802065C0);
            F(actor,0x78) = F(actor,0x7C) = F(actor,0x80) = C(80206640);
            F(actor,0x60) = C(80206644);
            F(actor,0x6C) = C(80206648);
            F(actor,0x70) = C(8020664C);
            F(actor,0x74) = C(80206650);
            U(actor,0x8C) = 0x307;
            fn_800EA618(actor + 0x250, player, 6);
            U(player,0x17C) &= ~0x10000U;
            U(player,0x17C) |= 0x8000;
            U(player,0x17C) &= ~0x4000U;
            U(player,0x17C) |= 0x2000;
            U(player,0x17C) &= ~0x1800U;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(C(802065C0), C(80206670), C(802065D4), C(802065D8), 4.71f, C(80206674));
            ++p[0x92];
        }
        break;
    }
    case 23: {
        fn_800D8464((struct StageCueActor *)player, fn_8011825C(0x42));
        S(p,0x9C) = 0;
        ++p[0x92];
        S(p,0x9E) = 0;
    }
    case 24: {
        unsigned char *context6;
        context6 = lbl_803381B0;
        if (F(context6,0x1B24) > C(80206678))
            F(context6,0x1B24) -= C(8020667C);
        if (S(p,0x9C) == 270) {
            fn_800F93A4(player, 0x2D, 0, 0, 0);
            U(player,0x17C) &= ~0x10000U;
            U(player,0x17C) |= 0x8000;
            U(player,0x17C) &= ~0x6000U;
            U(player,0x17C) |= 0x1000;
            U(player,0x17C) &= ~0x800U;
        }
        if (S(p,0x9C) == 310)
            U(lbl_803381B0,0xA98) |= 0x100000;
        if (++S(p,0x9C) > 420)
            ++p[0x92];
        break;
    }
    case 25: {
        { unsigned char *argument = player; asm("" : "+r"(argument)); fn_800F93A4(argument, 6, 0, 0, 0); }
        F(player,0x7EC) = C(80206680);
        U(p,0x198) = fn_800E28FC(0x4000000, 0, -1, 30, 0);
        ++p[0x92];
        break;
    }
    case 26: {
        unsigned char *context7;
        context7 = lbl_803381B0;
        *(Position *)(context7 + 0x1AF4) = *(Position *)(player + 0x19C);
        F(context7,0x1AF8) += C(80206664);
        F(player,0x18C) += C(80206684);
        F(player,0x7EC) += C(80206688);
        if (F(player,0x64) <= F(player,0x2D4))
            ++p[0x92];
        break;
    }
    case 27: {
        fn_8018A220(0, 0, 0, 0.0f, 0.0f, 0.0f);
        break;
    }
    }
#undef F
#undef U
#undef S
#undef H
#undef P
#undef C
}

void fn_8012BFA0(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern void fn_8012C1F8(void *);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *first = *(unsigned char **)(p + 0xD8);
    unsigned char *second = *(unsigned char **)(p + 0xDC);
    unsigned char *third = *(unsigned char **)(p + 0xE0);
    unsigned char *object;
    Position position;
    unsigned char *context;

    switch (*(short *)(p + 0x1A0)) {
    case 0:
        break;
    case 1:
        position = *(Position *)(player + 0x19C);
        object = fn_800F47C8(-1, 0x17, 0x87, 0, 0.0f, 255,
            position.x, position.y, position.z, 0x202, 0);
        *(void **)(p + 0xD8) = object;
        if (object) {
            object[0x277] = 0;
            *(unsigned int *)(object + 0x2C4) |= 0x40000U;
        }
        object = fn_800F47C8(-1, 0x17, 0x88, 1, 0.0f, 255,
            position.x, position.y, position.z, 0x202, 0);
        *(void **)(p + 0xDC) = object;
        if (object) {
            object[0x277] = 0;
            *(unsigned int *)(object + 0x2C4) |= 0x40000U;
            *(float *)(object + 0x80) = *(float *)(object + 0x78) = 0.98f;
        }
        object = fn_800F47C8(-1, 0x17, 0x88, 2, 0.0f, 255,
            position.x, position.y, position.z, 0x202, 0);
        *(void **)(p + 0xE0) = object;
        if (object) {
            object[0x277] = 0;
            *(unsigned int *)(object + 0x2C4) |= 0x40000U;
            *(float *)(object + 0x80) = *(float *)(object + 0x78) = 0.96f;
        }
        ++*(short *)(p + 0x1A0);
    case 2:
        fn_80003480();
        fn_800050EC(0, 2, 1);
        ++*(short *)(p + 0x1A0);
    case 3:
        *(float *)(p + 0xB0) += 0.01f;
        if (*(float *)(p + 0xB0) > 0.6f)
            *(float *)(p + 0xB0) = 0.6f;
        context = lbl_803381B0;
        *(float *)(context + 0x1B10) -= *(float *)(p + 0xB0) * 3.1415927f / 180.0f;
        if (*(unsigned int *)(context + 0xA8C) & 0x8000)
            ++*(short *)(p + 0x1A0);
    case 4:
        fn_8012C1F8(first);
        fn_8012C1F8(second);
        fn_8012C1F8(third);
        break;
    }
}

void fn_8012C1F8(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern float fn_800E91BC(void *, void *);
    extern void fn_801C86F8(void *, float, float, float);
    unsigned char *p = object;

    if (p == 0)
        return;
    *(float *)(p + 0x70) = fn_800E91BC(p + 0x19C, lbl_803381B0 + 0x19E8);
    switch (p[0x91]) {
    case 0:
        if (p[0x277] & 0x80)
            p[0x91]++;
        else
            p[0x277]++;
        break;
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x8000)
            p[0x91]++;
        break;
    case 2:
        if (p[0x277] > 8)
            p[0x277] -= 8;
        else {
            p[0x91]++;
            *(unsigned int *)(p + 0x8C) &= ~4U;
        }
        break;
    }
    switch (p[0x95]) {
    case 0:
        *(unsigned int *)(p + 0x178) |= 0x10;
        *(float *)(p + 0xA4) += 0.01f;
        if (*(float *)(p + 0xA4) > 1.0f)
            *(float *)(p + 0xA4) = 0.0f;
        fn_801C86F8(p + 0x27C, -*(float *)(p + 0xA4), -*(float *)(p + 0xA4), 1.0f);
        break;
    case 1:
        *(unsigned int *)(p + 0x178) |= 0x10;
        *(float *)(p + 0xA4) += 0.005f;
        if (*(float *)(p + 0xA4) > 1.0f)
            *(float *)(p + 0xA4) = 0.0f;
        fn_801C86F8(p + 0x27C, 0.0f, -*(float *)(p + 0xA4), 1.0f);
        break;
    case 2:
        *(unsigned int *)(p + 0x178) |= 0x10;
        *(float *)(p + 0xA4) += 0.002f;
        if (*(float *)(p + 0xA4) > 1.0f)
            *(float *)(p + 0xA4) = 0.0f;
        *(float *)(p + 0xA8) += 0.001f;
        if (*(float *)(p + 0xA8) > 1.0f)
            *(float *)(p + 0xA8) = 0.0f;
        fn_801C86F8(p + 0x27C, *(float *)(p + 0xA8), -*(float *)(p + 0xA4), 1.0f);
        break;
    }
}

void fn_8012C410(void *event)
{
    extern void (*lbl_8023C11C[])(void *);
    lbl_8023C11C[((unsigned char *)event)[0x90]](event);
}

void fn_8012C448(void* event)
{
    ((unsigned char*)event)[0x90] = 1;
}

void fn_8012C454(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8009F65C(int);
    extern void fn_8018A344(int, int);
    extern void fn_8012C604(void *event);
    extern void fn_8012C584(void *event);
    extern void fn_8018A744(void *event, int flags);
    unsigned char *p = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *stage = context + 0xB00;
    unsigned char *actor = lbl_802C6280;

    switch (p[0x91]) {
    case 0:
        if (*(int *)(stage + 0x8C) != 0 &&
            (*(unsigned int *)(context + 0x144) & 0x01000000U)) {
            p[0x91]++;
            fn_8009F65C(1);
        }
        break;
    case 1:
        if (*(int *)(stage + 0x8C) == 0) {
            fn_8018A344(1, 0);
            *(unsigned int *)(actor + 0x7A8) &= ~1U;
            p[0x91]++;
        }
        break;
    case 2:
        fn_8012C604(event);
        fn_8012C584(event);
        if (*(unsigned int *)(lbl_803381B0 + 0x114) & 0x4000U)
            p[0x91]++;
        break;
    case 3:
        *(unsigned int *)(actor + 0x7A8) |= 1U;
        fn_8018A744(event, 0);
        lbl_803381B0[0xC97] = 1;
        lbl_803381B0[0x159] = lbl_803381B0[0xC8D] + 1;
        lbl_803381B0[0x158] = 0;
        p[0x91]++;
        break;
    }
}

void fn_8012C584(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    unsigned char *context;

    fn_800050EC(0, 0, 1);
    fn_80004FF8(5985.0f, 250.0f, 11985.0f, -0.27f, 0.0f, 400.0f);
    context = lbl_803381B0;
    *(float *)(context + 0x1BFC) = 2.0f;
    *(float *)(context + 0x1C00) = 2.0f;
    *(unsigned int *)(context + 0xA78) |= 0x08000000U;
}

void fn_8012C604(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern const Position lbl_802066DC;
    extern const float lbl_802066E8[], lbl_802066EC[], lbl_802066F0[];
    extern const float lbl_802066F4[], lbl_802066F8[], lbl_802066FC[];
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void fn_800FC5E0(int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    Position position = lbl_802066DC;
    unsigned char *p = event;
    unsigned char *actor = lbl_802C6280;

    switch (p[0xCD]) {
    case 0:
        actor[0x90] = 6;
        fn_800FC5E0(1);
        if (*(float *)(actor + 0x2D4) != *(float *)(actor + 0x188))
            fn_800F93A4(actor, 5, 0, 1, 5);
        else
            fn_800F93A4(actor, 0, 0, 1, 5);
        *(unsigned int *)(lbl_803381B0 + 0xA70) |= 0x08000000U;
        *(float *)(actor + 0x194) = lbl_802066E8[0];
        *(Position *)(p + 0xB4) = position;
        *(short *)(p + 0x9E) = 180;
        ++p[0xCD];
        break;
    case 1:
        *(float *)(actor + 0x7EC) += lbl_802066EC[0];
        if (*(float *)(actor + 0x2D4) == *(float *)(actor + 0x188)) {
            fn_800F93A4(actor, 0, 0, 1, 5);
            ++p[0xCD];
        }
        break;
    case 2:
        if (--*(short *)(p + 0x9E) < 0) {
            *(float *)(actor + 0x18C) = lbl_802066F0[0];
            *(float *)(actor + 0x2D4) = *(float *)(actor + 0x188) = lbl_802066F4[0];
            *(float *)(p + 0xB4) = lbl_802066F8[0];
            *(float *)(p + 0xB4) = *(float *)(p + 0xB4) / lbl_802066FC[0];
            *(float *)(p + 0xBC) = (*(float *)(p + 0xBC) - *(float *)(actor + 0x68)) / lbl_802066FC[0];
            fn_800F93A4(actor, 2, 0, 1, 10);
            ++p[0xCD];
        }
        break;
    case 3:
        *(float *)(actor + 0x18C) = lbl_802066F0[0];
        fn_800E36CC(actor);
        fn_800E36CC(actor);
        ++*(short *)(p + 0x9C);
        *(float *)(actor + 0x184) += *(float *)(p + 0xB4);
        if (*(short *)(p + 0x9C) == 30) {
            *(short *)(p + 0xA0) = 50;
            fn_800E28FC(0x04000000, 0, 255, 50, 0);
            ++p[0xCD];
        }
        break;
    case 4:
        *(float *)(actor + 0x184) += *(float *)(p + 0xB4);
        if (--*(short *)(p + 0xA0) < 0) {
            ++p[0x91];
            ++*(short *)(p + 0x9C);
            ++p[0xCD];
        }
        break;
    }
}

extern void (*lbl_8023C124[])(void *event);

void fn_8012C8A0(void *event)
{
    lbl_8023C124[((unsigned char *)event)[0x90]](event);
}

void fn_8012C8D8(void *event) {
    ((unsigned char *)event)[0x90] = 1;
}

void fn_8012C8E4(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    extern void fn_8012CAB8(void *event);
    extern void fn_8009FC80(void);
    extern void fn_8018A744(void *event, int flags);
    extern void fn_8012CCBC(void *event);
    extern void fn_8019CF9C(void *event);
    unsigned char *p = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor = lbl_802C6280;
    unsigned char *other = *(unsigned char **)(context + 4) + 0x24E0;

    switch (p[0x91]) {
    case 0:
        if (other && other[0x94] == 0x43 && other[0x92] > 2)
            other[0x92] = 8;
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x00200000U) {
            fn_8018A344(1, 0);
            fn_8009FEC0(0x4C, 3, 4);
            fn_8009FEC0(0x43, 3, 6);
            fn_8009FEC0(0x8F, 3, 6);
            fn_8009FEC0(0x73, 3, 6);
            fn_8009FEC0(0x3B, 3, 6);
            if (*(float *)(actor + 0x2D4) != *(float *)(actor + 0x188))
                fn_800F93A4(actor, 5, 0, 0, 10);
            p[0x91]++;
        }
        break;
    case 1:
        *(float *)(actor + 0x7EC) += 0.8f;
        if (*(float *)(actor + 0x2D4) == *(float *)(actor + 0x188)) {
            fn_800F93A4(actor, 0, 0, 0, 10);
            p[0x91]++;
        }
        break;
    case 2:
        fn_8012CAB8(event);
        break;
    case 3:
        fn_8009FC80();
        fn_8018A744(event, 0);
        *(unsigned int *)(lbl_803381B0 + 0xC5C) |= 0x08000000U;
        p[0x91]++;
        break;
    case 4:
        fn_8012CCBC(event);
        break;
    case 5:
        fn_8019CF9C(event);
        break;
    }
}

void fn_8012CAB8(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800050EC(int, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8009F65C(int);
    extern void fn_80003480(void);
    unsigned char *p = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor = lbl_802C6280;
    unsigned char *other;

    *(float *)(context + 0x1BFC) = 0.5f;
    *(unsigned int *)(context + 0xA78) |= 0x08000000U;
    other = *(unsigned char **)(context + 4) + 0x24E0;
    switch (p[0xCE]) {
    case 0:
        *(short *)(p + 0x9C) = 40;
        p[0xCE]++;
        break;
    case 1:
        fn_800050EC(0, 0, 1);
        {
            unsigned char *camera = lbl_803381B0;
            *(float *)(camera + 0x1AF4) = *(float *)(other + 0x19C) + 0.0f;
            *(float *)(camera + 0x1AF8) = *(float *)(other + 0x1A0) + 200.0f;
            *(float *)(camera + 0x1AFC) = *(float *)(other + 0x1A4) + 0.0f;
            *(float *)(camera + 0x1B00) = *(float *)(actor + 0x19C) + 0.0f;
            *(float *)(camera + 0x1B04) = *(float *)(actor + 0x1A0) + 200.0f;
            *(float *)(camera + 0x1B08) = *(float *)(actor + 0x1A4) + 0.0f;
            *(float *)(camera + 0x1B24) = 300.0f;
        }
        if (--*(short *)(p + 0x9C) < 0) {
            other[0x92] = 3;
            p[0xCE]++;
        }
        break;
    case 2:
        if (*(short *)(p + 0xA2) == 0 && other[0x92] == 7) {
            fn_80005378(2, 10, 20.0f);
            *(short *)(p + 0xA2) = 1;
            *(short *)(p + 0x9C) = 60;
            p[0xCE]++;
        }
        break;
    case 3:
        if (--*(short *)(p + 0x9C) < 0) {
            *(short *)(p + 0x9C) = 0;
            p[0xCE]++;
        }
        break;
    case 4:
        fn_800050EC(0, 3, 0);
        fn_8009F65C(1);
        fn_80003480();
        if (--*(short *)(p + 0x9C) < 0) {
            *(short *)(p + 0x9C) = 80;
            p[0xCE]++;
            p[0x91]++;
        }
        break;
    }
}

void fn_8012CCBC(void *event)
{
    typedef struct { float x, y, z; } Position;
    typedef struct { Position v[4]; } PositionTable;
    extern const PositionTable lbl_80206718;
    extern const Position lbl_80206748, lbl_80206754;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    extern void *fn_8009F844(int);
    extern void fn_8012D010(void *, int);
    extern void fn_800D7704(void *, void *, int, int);
    extern void fn_8018A990(int);
    extern void fn_800D79D8(void);
    extern int fn_80129D10(int, int);
    typedef struct {
        unsigned char pad0[0x91];
        unsigned char phase, state;
        unsigned char pad1[0xD8 - 0x93];
        unsigned char *objects[4];
        unsigned char pad2[0x1A0 - 0xE8];
        short completed[4];
    } Event;
    short index = 0;
    short count = 0;
    short i;
    PositionTable positions = lbl_80206718;
    Position first = lbl_80206748;
    Position second = lbl_80206754;
    Event *p = event;

    switch (p->state) {
    case 0: {
        unsigned char *object;
        index = 0;
        object = fn_8009F3C4(-1, 0x6B747, 0x4C, 0, 3.1415927f, 255,
            positions.v[index].x, positions.v[index].y, positions.v[index].z,
            0x100211U, 255, 1);
        if (object) {
            Position cameraFirst;
            Position cameraSecond;
            fn_8012D010(object, 0);
            cameraFirst = first;
            cameraSecond = second;
            fn_800D7704(&cameraFirst, &cameraSecond, 1, 1);
            p->state++;
        }
        break;
    }
    case 1: {
        unsigned char *object;
        if (!fn_8009F844(0x4C)) {
            for (i = 0; i < 4; i++, index++) {
                object = fn_8009F3C4(-1, 0x6B747, 0, 0, 3.1415927f, 255,
                    positions.v[index].x, positions.v[index].y, positions.v[index].z,
                    0x100211U, 255, 1);
                p->objects[i] = object;
                if (object)
                    fn_8012D010(object, index);
            }
            fn_8018A990(1);
            p->state++;
            fn_800D79D8();
        }
        break;
    }
    case 2: {
        unsigned char *object;
        for (i = 0; i < 4; i++) {
            object = p->objects[i];
            if (object && p->completed[i] == 0 &&
                !(*(unsigned int *)(object + 0x8C) & 1U))
                p->completed[i] = 1;
            count += p->completed[i];
        }
        if (count > 3) {
            object = fn_8009F4E8(-1, 0x40047, 0x80, 0, 0.0f, 1,
                0.0f, 0.0f, 12700.0f, 0x1000202, 255, 0);
            if (object) {
                *(float *)(object + 0xA8) = 70.0f;
                *(float *)(object + 0x184) = 600.0f;
                object[0x91] = 1;
                fn_80129D10(0, 0x5E);
                p->state++;
            }
        }
        break;
    }
    case 3:
        p->phase++;
        break;
    }
}

void fn_8012D010(void *object, int variant)
{
    unsigned char *entity = object;

    entity[0x105E] = 7;
    *(float *)(entity + 0x2D4) = *(float *)(entity + 0x188);
    switch (variant) {
    case 0:
        *(short *)(entity + 0xA2) = 0;
        *(short *)(entity + 0xA0) = 9;
        break;
    case 1:
        *(short *)(entity + 0xA2) = 0;
        *(short *)(entity + 0xA0) = 10;
        break;
    case 2:
        *(short *)(entity + 0xA0) = 10;
        *(short *)(entity + 0xA2) = 1;
        break;
    case 3:
        *(short *)(entity + 0xA2) = 1;
        *(short *)(entity + 0xA0) = 9;
        break;
    }
}

extern void (*lbl_8023C12C[])(void *event);

void fn_8012D090(void *event)
{
    lbl_8023C12C[((unsigned char *)event)[0x90]](event);
}

void fn_8012D0C8(void *event) {
    ((unsigned char *)event)[0x90] = 1;
}

void fn_8012D0D4(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_8012D254(void *event);
    extern void fn_8018A744(void *event, int flags);
    extern void fn_8019CF9C(void *event);
    unsigned char *p = event;

    switch (p[0x91]) {
    case 0:
        if ((*(unsigned int *)(lbl_803381B0 + 0x114) & 0x00100000U) == 0 &&
            (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x04000000U)) {
            fn_8018A344(3, 0);
            fn_8009FEC0(9, 3, 4);
            fn_8009FEC0(0x43, 3, 4);
            fn_8009FEC0(0xE, 3, 4);
            fn_8009FEC0(0x52, 3, 4);
            fn_8009FEC0(0x55, 3, 4);
            fn_8009FEC0(0x8A, 3, 4);
            fn_8009FEC0(0xBC, 4, 6);
            fn_8009FEC0(0x1A, 3, 6);
            fn_8009FEC0(0x10, 4, 6);
            p[0x91]++;
        }
        break;
    case 1:
        if ((*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x04000000U) == 0)
            p[0x91]++;
        break;
    case 2:
        fn_8012D254(event);
        break;
    case 3:
        *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x01000000U;
        fn_8018A744(event, 0);
        *(unsigned int *)(lbl_803381B0 + 0x114) |= 0x00100000U;
        fn_8019CF9C(event);
        break;
    }
}

void fn_8012D254(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F49B4(int id);
    extern void fn_800050EC(int, int, int);
    extern void fn_80003480(void);
    unsigned char *p = event;
    unsigned char *actor = fn_800F49B4(0x10);
    unsigned char *context = lbl_803381B0;

    *(float *)(context + 0x1BFC) = 0.5f;
    *(float *)(context + 0x1C00) = 0.5f;
    *(unsigned int *)(context + 0xA78) |= 0x08000000U;
    switch (p[0xCE]) {
    case 0:
        *(short *)(p + 0x9C) = 180;
        p[0xCE]++;
        break;
    case 1:
        if (*(short *)(p + 0x9C) == 140)
            *(unsigned int *)(context + 0xA90) |= 0x02000000U;
        fn_800050EC(0, 0, 1);
        {
            unsigned char *camera = lbl_803381B0;

            *(float *)(camera + 0x1AF4) = *(float *)(actor + 0x19C) + 0.0f;
            *(float *)(camera + 0x1AF8) = *(float *)(actor + 0x1A0) + 200.0f - 300.0f;
            *(float *)(camera + 0x1AFC) = *(float *)(actor + 0x1A4) + 0.0f;
            *(float *)(camera + 0x1B00) = *(float *)(actor + 0x19C) + 0.0f - 400.0f;
            *(float *)(camera + 0x1B04) = *(float *)(actor + 0x1A0) + 200.0f;
            *(float *)(camera + 0x1B08) = *(float *)(actor + 0x1A4) + 0.0f;
        }
        if (--*(short *)(p + 0x9C) < 0)
            p[0xCE]++;
        break;
    case 2:
        fn_800050EC(0, 3, 0);
        fn_80003480();
        p[0xCE] = 0;
        p[0x91]++;
        break;
    }
}

void fn_8012D3D0(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *entry);
    extern void (*lbl_8023C134[])(void *event);

    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x20000000U) {
        fn_8019CF9C(event);
    } else {
        lbl_8023C134[((unsigned char *)event)[0x90]](event);
    }
}

void fn_8012D420(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8018B66C(int character);
    extern void fn_80189580(void *event, int flag, int variant);
    extern void fn_8018A344(int, int);

    if (*(int *)(lbl_803381B0 + 0x100) < 0 ||
        fn_8018B66C(*(signed char *)(lbl_803381B0 + 0x160))) {
        fn_80189580(event, 2, 0);
    } else {
        *(unsigned int *)(lbl_803381B0 + 0xA70) |= 0x100U;
        fn_8018A344(1, 0);
        *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x8000U;
        ((unsigned char *)event)[0x90] = 1;
    }
}

void fn_8012D4B4(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_80188D90(void *);
    extern void fn_8009F65C(int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8012A368(int);
    extern int fn_8012A2E8(int, int, int);
    extern int fn_8018AC50(void *, void *, void *);
    extern int fn_8012A32C(int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8012D8AC(void *);
    extern void fn_8012DE08(void *);
    extern void fn_8012DB98(void *);
    extern void fn_8012DC84(void *);
    extern void fn_8019CAC0(void *);
    extern void *fn_8009F844(int);
    extern void fn_8018A744(void *, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8019C7CC(void *);
    extern void fn_8009FC80(void);
    extern void fn_8012A478(void);
    extern void fn_800E0744(int);
    extern int fn_8012A4B0(void);
    extern void fn_8019CF9C(void *);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    unsigned char *object;
    unsigned char *context;

    switch (p[0x91]) {
    case 0:
        fn_80188D90(event);
        if (p[0x91] == 1)
            fn_8009F65C(1);
        break;
    case 1:
        p[0x91]++;
        fn_8009F65C(1);
        *(float *)(player + 0x2EC) = *(float *)(player + 0x194) = 0.0f;
        *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x02000000U;
        fn_800FE8C0(player, 6, 0);
        *(unsigned int *)(player + 0x17C) |= 0x10000U;
        *(unsigned int *)(player + 0x17C) &= ~0x4000U;
        fn_8009FEC0(6, 3, 6);
        fn_8009FEC0(0x88, 4, 6);
        fn_8009FEC0(0x87, 4, 6);
        fn_8009FEC0(0xEA, 4, 6);
        fn_8009FEC0(0xEB, 4, 6);
        fn_8012A368(0x13);
        fn_8012A2E8(0, 1200, 0);
        break;
    case 2:
        if (fn_8018AC50(event, 0, 0)) {
            p[0x91] = 3;
        } else {
            switch (p[0x93]) {
            case 0:
                if (fn_8012A32C(0)) {
                    fn_8012A1C0(0);
                    p[0x93]++;
                }
                break;
            case 1:
                if (fn_8012A200(0)) {
                    fn_8012A0E4(0, 9);
                    p[0x93]++;
                }
                break;
            }
            fn_8012D8AC(event);
            fn_8012DE08(event);
            fn_8012DB98(event);
            fn_8012DC84(event);
        }
        break;
    case 3:
        fn_8019CAC0(*(void **)(lbl_803381B0 + 0x52488));
        actor = fn_8009F844(6);
        if (actor)
            *(float *)(actor + 0x188) = *(float *)(actor + 0x2D4);
        *(unsigned int *)(lbl_803381B0 + 0xC5C) |= 0x20000000U;
        fn_8018A744(event, 0);
        actor = fn_8009F844(6);
        if (actor) {
            *(unsigned int *)(actor + 0x7A8) &= ~0x20U;
            *(unsigned int *)(actor + 0x2C4) &= ~0x40000U;
            fn_800FE8C0(actor, 1, 0);
        } else {
            fn_8009F3C4(-1, 0x6B707, 6, 0, 3.1415927f, 255,
                0.0f, 53.0f, *(float *)(player + 0x18C) + 400.0f,
                0x100201U, 255, 0);
        }
        actor = fn_8009F844(8);
        if (actor)
            fn_800FE8C0(actor, 1, 0);
        context = lbl_803381B0;
        *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
        *(unsigned int *)(*(unsigned char **)(context + 0) + 0x2C4) &= ~0x40000U;
        object = *(unsigned char **)(context + 8);
        if (object < *(unsigned char **)(context + 8) + *(int *)(context + 0x3C) * 0xA88) {
            do {
                if (object[0x94] == 0x87 || object[0x94] == 0x88)
                    fn_8019C7CC(object);
                object += 0xA88;
            } while (object < *(unsigned char **)(lbl_803381B0 + 8) +
                     *(int *)(lbl_803381B0 + 0x3C) * 0xA88);
        }
        fn_8009FC80();
        *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x02000000U;
        if (p[0x93] <= 1)
            fn_8012A1C0(0);
        fn_8012A478();
        fn_800E0744(0);
        *(unsigned int *)(lbl_803381B0 + 0x114) |= 0x08000000U;
        p[0x91]++;
        break;
    case 4:
        if (fn_8012A4B0()) {
            if (p[0x93] <= 1) {
                if (!fn_8012A200(0))
                    break;
                fn_8012A0E4(0, 9);
            }
            p[0x91]++;
        }
        break;
    case 5:
        fn_8019CF9C(event);
        break;
    }
}

void fn_8012D8AC(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800050EC(int, int, int);
    extern void fn_80005108(int, int);
    extern void *fn_8009F844(int);
    extern double func_801B527C(double);
    extern float fn_800E91BC(void *, void *);
    extern const float lbl_80206798[], lbl_8020679C[], lbl_802067A0[], lbl_802067A4[];
    extern const float lbl_802067A8[], lbl_802067AC[], lbl_802067B0[], lbl_802067B4[];
    extern const float lbl_802067B8[], lbl_802067C8[], lbl_802067CC[], lbl_802067D0[];
    extern const double lbl_802067D8[];
    extern const float lbl_802067E0[], lbl_802067E4[], lbl_802067E8[], lbl_802067EC[];
    extern const float lbl_802067F0[], lbl_802067F4[];
    unsigned char *p = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned char *pool;
    unsigned char *actor;

    *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = lbl_80206798[0];
    *(unsigned int *)(context + 0xA78) |= 0x08000000U;
    pool = *(unsigned char **)(context + 0x18);
    switch (p[0xCE]) {
    case 0: {
        unsigned char *context;
        *(short *)(p + 0x9C) = 60;
        fn_800050EC(0, 0, 1);
        context = lbl_803381B0;
        *(float *)(context + 0x1AF4) = *(float *)(player + 0x19C);
        *(float *)(context + 0x1AF8) = *(float *)(player + 0x1A0) + lbl_8020679C[0];
        *(float *)(context + 0x1AFC) = *(float *)(player + 0x1A4) + lbl_802067A0[0];
        *(float *)(context + 0x1B00) = *(float *)(player + 0x19C);
        *(float *)(context + 0x1B04) = *(float *)(player + 0x1A0) + lbl_802067A4[0];
        *(float *)(context + 0x1B08) = *(float *)(player + 0x1A4);
        *(float *)(context + 0x1B24) = lbl_802067A8[0];
        *(short *)(p + 0x9C) = 45;
        ++p[0xCE];
        break;
    }
    case 1: {
        unsigned char *camera;
        *(float *)(context + 0x1BFC) = lbl_802067AC[0];
        if (*(float *)(player + 0x194) < lbl_802067B0[0])
            *(float *)(player + 0x194) += lbl_802067B4[0];
        camera = lbl_803381B0;
        *(float *)(camera + 0x1B10) -= lbl_802067B8[0];
        ++*(short *)(p + 0x9C);
        {
            float z = *(float *)(camera + 0x1AFC);
            *(float *)(camera + 0x1AFC) = z + func_801B527C(
                *(short *)(p + 0x9C) * lbl_802067C8[0] * lbl_802067CC[0] /
                lbl_802067D0[0]) * lbl_802067D8[0];
        }
        if (p[0xCC] > 3)
            ++p[0xCE];
        break;
    }
    case 2:
        actor = fn_8009F844(6);
        if (actor) {
            unsigned char *context;
            fn_800050EC(0, 0, 0);
            context = lbl_803381B0;
            *(float *)(context + 0x1B0C) = lbl_802067E0[0];
            *(float *)(context + 0x1B10) = lbl_802067E4[0];
            *(float *)(context + 0x1B14) = lbl_802067E8[0];
            *(float *)(context + 0x1AF4) = *(float *)(actor + 0x19C);
            *(float *)(context + 0x1AF8) = *(float *)(actor + 0x1A0) + lbl_802067EC[0];
            *(float *)(context + 0x1AFC) = *(float *)(actor + 0x1A4);
            *(float *)(context + 0x1B00) = *(float *)(actor + 0x19C);
            *(float *)(context + 0x1B04) = *(float *)(actor + 0x1A0) + lbl_802067F0[0];
            *(float *)(context + 0x1B08) = *(float *)(actor + 0x1A4);
            *(float *)(context + 0x1B24) = lbl_802067F4[0];
            *(float *)(actor + 0x194) = lbl_802067CC[0];
            *(unsigned short *)(actor + 0xD8) |= 0x100;
            *(float *)(player + 0x194) = lbl_802067E8[0];
            *(short *)(p + 0x9C) = 120;
            ++p[0xCE];
        }
        break;
    case 3:
        if (p[0xCC] > 4) {
            fn_80005108(0, 1);
            ++p[0x91];
        }
        break;
    case 4:
        break;
    }
    *(float *)(pool + 0x18) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
}

void fn_8012DB98(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    unsigned char *p = event;
    unsigned char *actor = lbl_802C6280;

    switch (p[0xCD]) {
    case 0:
        fn_800F93A4(actor, 0x74, 0, 1, 10);
        *(short *)(p + 0x9E) = 60;
        p[0xCD]++;
        break;
    case 1:
        if (--*(short *)(p + 0x9E) < 0) {
            fn_800F93A4(actor, 0x77, 0, 1, 10);
            p[0xCD]++;
        }
        break;
    case 2:
        if (p[0xCC] > 1) {
            fn_800F93A4(actor, 0, 0, 1, 240);
            *(float *)(actor + 0x104) = 1.0f;
            p[0xCD]++;
        }
        break;
    }
}

void fn_8012DC84(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F844(int kind);
    extern void fn_8018B2E8(int code, int duration);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    unsigned char *p = event;
    unsigned char *actor;

    switch (p[0xCC]) {
    case 0:
        if (fn_8009F844(6)) {
            fn_8018B2E8(0x400, 420);
            *(short *)(p + 0xA0) = 420;
            p[0xCC]++;
        }
        break;
    case 1:
        if (--*(short *)(p + 0xA0) < 0 && p[0x92] == 6) {
            fn_8018B2E8(0x401, 240);
            *(short *)(p + 0xA0) = 240;
            p[0xCC]++;
        }
        break;
    case 2:
        p[0xCC]++;
        break;
    case 3:
        if (--*(short *)(p + 0xA0) < 0) {
            fn_8018B2E8(0x42C, 240);
            actor = fn_8009F844(6);
            if (actor)
                fn_800A42C4(actor, 45, 0, 0x100, 15);
            *(short *)(p + 0xA0) = 90;
            p[0xCC]++;
        }
        break;
    case 4:
        if (--*(short *)(p + 0xA0) < 0) {
            actor = fn_8009F844(6);
            if (actor)
                fn_800A42C4(actor, 0x80000002U, 0, 0x101, 15);
            *(unsigned int *)(lbl_803381B0 + 0xC5C) |= 0x20000000U;
            p[0xCC]++;
        }
        break;
    }
}

void fn_8012DE08(void *event)
{
    typedef struct { float x, y, z; } Vec;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F844(int);
    extern float fn_800E91BC(void *, void *);
    extern void fn_801C86F8(void *, float, float, float);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *effect = 0;
    unsigned char *actor = 0;
    Vec output, position;

    switch (p[0x92]) {
    case 0: {
        typedef struct { unsigned char pad[0x198]; int fade; } EventFade;
        unsigned char *context;
        int fade = fn_800E28FC(0x04000000, 0, 255, 60, 0);
        ((EventFade *)p)->fade = fade;
        context = lbl_803381B0;
        *(unsigned int *)(player + 0x2C4) |= 0x40000;
        *(unsigned int *)(*(unsigned char **)context + 0x2C4) |= 0x40000;
        *(unsigned int *)(context + 0xA70) |= 0x20;
        p[0x92]++;
        break;
    }
    case 1:
        if (fn_800E2A20(*(unsigned int *)(p + 0x198))) {
            unsigned char *context;
            fn_800E2A5C(*(int *)(p + 0x198));
            context = lbl_803381B0;
            *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
            *(unsigned int *)(*(unsigned char **)context + 0x2C4) &= ~0x40000U;
            *(unsigned int *)(context + 0xA70) &= ~0x20U;
            *(unsigned int *)(context + 0xA80) |= 0x8000;
            p[0x92]++;
        }
        break;
    case 2:
        position = *(Vec *)(player + 0x184);
        position.y += 400.0f;
        position.z += 340.0f;
        fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
        effect = fn_800F47C8(-1, 7, 0x87, 0, 0.0f, 255, output.x, output.y, output.z, 0x202, 0);
        *(void **)(p + 0xD8) = effect;
        if (effect) {
            effect[0x277] = 0;
            *(unsigned int *)(effect + 0x8C) |= 0x10;
            *(float *)(effect + 0x80) = *(float *)(effect + 0x78) = 1.0f;
        }
        fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
        effect = fn_800F47C8(-1, 7, 0x88, 0, 0.0f, 255, output.x, output.y, output.z, 0x202, 0);
        *(void **)(p + 0xDC) = effect;
        if (effect) {
            effect[0x277] = 0;
            *(unsigned int *)(effect + 0x8C) |= 0x10;
            *(float *)(effect + 0x80) = *(float *)(effect + 0x78) = 0.98f;
        }
        fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
        effect = fn_800F47C8(-1, 7, 0x88, 1, 0.0f, 255, output.x, output.y, output.z, 0x202, 0);
        *(void **)(p + 0xE0) = effect;
        if (effect) {
            effect[0x277] = 0;
            *(unsigned int *)(effect + 0x8C) |= 0x10;
            *(float *)(effect + 0x80) = *(float *)(effect + 0x78) = 0.96f;
        }
        p[0x92]++;
        break;
    case 3:
        actor = fn_8009F3C4(-1, 0x6B707, 6, 0, -2.0943952f, 255, 0.0f, 900.0f,
            *(float *)(player + 0x18C) + 400.0f, 0x100201, 255, 0);
        if (actor) {
            fn_800A42C4(actor, 0x80000004U, 0, 1, 0);
            fn_800FE8C0(actor, 6, 0);
            *(unsigned int *)(actor + 0x7A8) |= 0x20;
            p[0x92]++;
        }
        break;
    case 4:
        if (*(short *)(p + 0xA2) == 0)
            *(short *)(p + 0xA2) = 1;
        else
            *(short *)(p + 0xA2) = 0;
        if (*(short *)(p + 0xA2) == 0) {
            for (effect = *(unsigned char **)(lbl_803381B0 + 0xC84); effect; effect = *(unsigned char **)(effect + 0x784)) {
                if (effect[0x94] != 0x87 && effect[0x94] != 0x88)
                    continue;
                if (!(effect[0x277] & 0x80)) {
                    effect[0x277]++;
                    continue;
                }
                p[0x92]++;
                break;
            }
        }
    case 5:
        actor = fn_8009F844(6);
        if (actor) {
            if (*(float *)(actor + 0x188) > *(float *)(actor + 0x2D4))
                *(float *)(actor + 0x188) -= 2.5f;
            else {
                fn_800A42C4(actor, 0x80000002U, 0, 1, 15);
                p[0x92]++;
            }
        }
        break;
    case 6:
        if (p[0xCC] > 3) {
            for (effect = *(unsigned char **)(lbl_803381B0 + 0xC84); effect; effect = *(unsigned char **)(effect + 0x784)) {
                if (effect[0x94] == 0x87 || effect[0x94] == 0x88)
                    *(unsigned int *)(effect + 0x2C4) |= 0x40000;
            }
            {
                int fade = fn_800E28FC(0x14000000, 255, 0, 60, 0);
                unsigned char *context = lbl_803381B0;
                *(int *)(p + 0x198) = fade;
                *(unsigned int *)(context + 0xA80) &= ~0x8000U;
            }
            p[0x92]++;
        }
        break;
    case 7:
        for (effect = *(unsigned char **)(lbl_803381B0 + 0xC84); effect; effect = *(unsigned char **)(effect + 0x784)) {
            if (effect[0x94] == 0x87 || effect[0x94] == 0x88) {
                if (effect[0x277] > 2)
                    effect[0x277] -= 2;
                else
                    p[0x92]++;
            }
        }
        break;
    }
    effect = *(unsigned char **)(p + 0xD8);
    if (effect && effect[0x94] == 0x87) {
        *(float *)(effect + 0x70) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
        *(unsigned int *)(effect + 0x178) |= 0x10;
        *(float *)(effect + 0xA4) += 0.01f;
        if (*(float *)(effect + 0xA4) > 1.0f)
            *(float *)(effect + 0xA4) = 0.0f;
        fn_801C86F8(effect + 0x27C, -*(float *)(effect + 0xA4), -*(float *)(effect + 0xA4), 1.0f);
    }
    effect = *(unsigned char **)(p + 0xDC);
    if (effect && effect[0x94] == 0x88) {
        *(float *)(effect + 0x70) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
        *(unsigned int *)(effect + 0x178) |= 0x10;
        *(float *)(effect + 0xA4) += 0.005f;
        if (*(float *)(effect + 0xA4) > 1.0f)
            *(float *)(effect + 0xA4) = 0.0f;
        fn_801C86F8(effect + 0x27C, 0.0f, -*(float *)(effect + 0xA4), 1.0f);
    }
    effect = *(unsigned char **)(p + 0xE0);
    if (effect && effect[0x94] == 0x88) {
        *(float *)(effect + 0x70) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
        *(unsigned int *)(effect + 0x178) |= 0x10;
        *(float *)(effect + 0xA4) += 0.002f;
        if (*(float *)(effect + 0xA4) > 1.0f)
            *(float *)(effect + 0xA4) = 0.0f;
        *(float *)(effect + 0xA8) += 0.001f;
        if (*(float *)(effect + 0xA8) > 1.0f)
            *(float *)(effect + 0xA8) = 0.0f;
        fn_801C86F8(effect + 0x27C, *(float *)(effect + 0xA8), -*(float *)(effect + 0xA4), 1.0f);
    }
}

void fn_8012E500(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8018B66C(int character);
    extern void fn_8019CF9C(void *event);
    extern void (*lbl_8023C13C[])(void *event);

    if (*(int *)(lbl_803381B0 + 0x100) < 0 ||
        fn_8018B66C(*(signed char *)(lbl_803381B0 + 0x160))) {
        fn_8019CF9C(event);
    } else {
        lbl_8023C13C[((unsigned char *)event)[0x90]](event);
    }
}

void fn_8012E578(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800FE1AC(void *object, int flag);

    *(short *)(lbl_803381B0 + 0xE0) = 0;
    fn_800FE1AC(lbl_802C6280, 0);
    ((unsigned char *)event)[0x90] = 1;
}

void fn_8012E5C4(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_8023C144[];
    extern const float lbl_80206830[], lbl_80206834[], lbl_80206838[], lbl_8020683C[];
    extern const float lbl_80206840[], lbl_80206844[], lbl_80206848[], lbl_8020684C[];
    extern const float lbl_80206850[], lbl_80206854[];
    extern int fn_800FE1AC(void *, int);
    extern void *fn_8009F844(int);
    extern void fn_8018A344(int, int);
    extern void fn_8012A368(int);
    extern void fn_801920D0(int, void *, unsigned int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_80130C64(void *, int, int, int, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800050EC(int, int, int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern int fn_8012A2E8(int, int, int);
    extern int fn_8018AC50(void *, void *, void *);
    extern int fn_8018B57C(void *, int);
    extern void fn_8012F444(void *);
    extern void fn_8012ED4C(void *);
    extern void fn_80130604(void *);
    extern void fn_80130368(void *);
    extern void fn_800E1B18(void);
    extern void fn_8009FC80(void);
    extern void fn_8018A744(void *, int);
    extern void fn_8018996C(void *, int);
    extern void fn_8019C7CC(void *);
    extern void fn_800A26D0(void *);
    extern void fn_8019CAC0(void *);
    extern void fn_8018B500(int, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8012A1C0(int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_800E0744(int);
    extern void fn_8019CF9C(void *);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = 0;
    unsigned char *object;
    unsigned char *context;
    Position position, copy;

    switch (p[0x91]) {
    case 0:
        *(unsigned int *)(player + 0x17C) |= 0x400;
        *(short *)(lbl_803381B0 + 0xE0) = 0;
        fn_800FE1AC(player, 0);
        if (fn_8009F844(6))
            ++p[0x91];
        break;
    case 1:
        *(short *)(lbl_803381B0 + 0xE0) = 0;
        actor = fn_8009F844(6);
        if (!actor) {
            unsigned char *start_context;
            fn_8018A344(1, 0);
            fn_8012A368(14);
            fn_801920D0(5, lbl_8023C144, 0);
            start_context = lbl_803381B0;
            *(short *)(start_context + 0xE0) = 0;
            *(unsigned int *)(start_context + 0xA8C) |= 0x02000000U;
            fn_8009FEC0(6, 3, 6);
            fn_8009FEC0(0x88, 4, 6);
            fn_8009FEC0(0x87, 4, 6);
            fn_8009FEC0(0xEA, 4, 6);
            fn_8009FEC0(0xEB, 4, 6);
            if (*(float *)(player + 0x2D4) != *(float *)(player + 0x188))
                fn_800F93A4(player, 5, 0, 0, 10);
            else
                fn_800F93A4(player, 0x37, 0, 0, 5);
            *(short *)(p + 0x9C) = fn_800E28FC(0x04000000, 0, 255, 10, 0);
            *(short *)(p + 0x9E) = 20;
            ++p[0x91];
        }
        break;
    case 2:
        *(short *)(lbl_803381B0 + 0xE0) = 0;
        if (--*(short *)(p + 0x9E) < 0) {
            *(float *)(player + 0x188) = lbl_80206834[0];
            *(float *)(player + 0x18C) = lbl_80206838[0];
            position = *(Position *)(player + 0x184);
            position.x -= lbl_80206840[0];
            position.y += lbl_8020683C[0];
            copy = position;
            *(float *)(player + 0x7EC) = lbl_80206830[0];
            *(float *)(player + 0x2D4) = lbl_80206834[0];
            fn_80130C64(&copy, 1000, player[0x794], 3, lbl_80206844[0]);
            fn_800FE8C0(player, 6, 0);
            {
                register int mode asm("r6") = 0;
                register int duration asm("r7") = 0;
                unsigned char *argument = player;
                asm("" : "+r"(argument) : "r"(mode), "r"(duration));
                fn_800F93A4(argument, 0x37, 0, 0, 0);
            }
            fn_8009FEC0(0x88, 4, 6);
            fn_8009FEC0(0x87, 4, 6);
            fn_8009FEC0(0x8D, 4, 6);
            fn_8009FEC0(0x8E, 4, 6);
            fn_8009FEC0(0x8F, 4, 6);
            fn_8009FEC0(1, 4, 6);
            fn_8009FEC0(2, 4, 6);
            *(float *)(player + 0x2EC) = *(float *)(player + 0x194) = lbl_80206830[0];
            fn_800050EC(0, 1, 0);
            if (fn_800E2A20(*(short *)(p + 0x9C))) {
                *(float *)(player + 0x188) = lbl_80206834[0];
                *(float *)(player + 0x18C) = lbl_80206838[0];
                *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x8000;
                fn_800E2A5C(*(short *)(p + 0x9C));
                *(short *)(p + 0x9E) = *(short *)(p + 0x9C) = 0;
                ++p[0x91];
            }
        }
        break;
    case 3:
        *(short *)(lbl_803381B0 + 0xE0) = 0;
        fn_8012A2E8(0, 200, 0);
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xA8C) |= 0x02000000U;
        *(unsigned int *)(context + 0xA80) |= 0x00800000U;
        fn_800FE8C0(player, 6, 0);
        *(unsigned int *)(player + 0x17C) |= 0x10000;
        *(unsigned int *)(player + 0x17C) &= ~0x4000U;
        ++p[0x91];
        break;
    case 4:
        ++p[0x91];
        fn_800FE8C0(player, 6, 0);
        *(short *)(lbl_803381B0 + 0xE0) = 0;
        break;
    case 5:
        if (fn_8018AC50(p, 0, 0)) {
            if (!(*(unsigned int *)(lbl_803381B0 + 0x104) & 0x10000000U))
                *(unsigned int *)(lbl_803381B0 + 0xA70) |= 0x08000000U;
            p[0x91] = 6;
            *(short *)(lbl_803381B0 + 0xE0) = 500;
            fn_8018B57C(player, 1);
            fn_800FE8C0(player, 6, 0);
        } else {
            fn_8012F444(p);
            fn_8012ED4C(p);
            fn_80130604(p);
            fn_80130368(p);
            fn_800E1B18();
        }
        break;
    case 6:
        ++p[0x91];
        /* fall through */
    case 7:
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xA8C) |= 0x8000;
        *(unsigned int *)(context + 0xA98) &= ~0x400U;
        *(unsigned int *)(context + 0xA98) &= ~0x100U;
        fn_8009FC80();
        *(float *)(player + 0x104) = lbl_80206848[0];
        *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
        {
            unsigned char *finish_context = lbl_803381B0;
            *(unsigned int *)(*(unsigned char **)finish_context + 0x2C4) &= ~0x40000U;
            *(unsigned int *)(*(unsigned char **)finish_context + 0x178) |= 0x20000;
            *(unsigned int *)(finish_context + 0xA70) &= ~0x20U;
        }
        fn_8018A744(p, 0);
        *(float *)(player + 0x2EC) = lbl_80206830[0];
        fn_8018996C(player, 11);
        for (object = *(unsigned char **)(lbl_803381B0 + 8);
             object < *(unsigned char **)(lbl_803381B0 + 8) + *(int *)(lbl_803381B0 + 0x3C) * 0xA88;
             object += 0xA88) {
            if (object[0x94] == 0x87 || object[0x94] == 0x88 || object[0x94] == 0x8D ||
                object[0x94] == 0x8E || object[0x94] == 0x8F || object[0x94] == 0x8A ||
                object[0x94] == 0x7F || object[0x94] == 2)
                fn_8019C7CC(object);
        }
        actor = fn_8009F844(6);
        if (actor) {
            fn_800A26D0(actor);
            *(unsigned int *)(actor + 0x7A8) |= 0x80000000U;
        }
        fn_8019CAC0(*(void **)(lbl_803381B0 + 0x52488));
        if (!(*(unsigned int *)(lbl_803381B0 + 0x104) & 0x10000000U)) {
            fn_8018B500(0x119, 3, 1);
            fn_800FE8C0(player, 6, 0);
            actor = fn_8009F3C4(-1, 0x6B707, 0, 2, lbl_80206850[0], 255, lbl_80206854[0],
                *(float *)(player + 0x188) - lbl_8020684C[0],
                *(float *)(player + 0x18C) + lbl_8020684C[0], 0x100511U, player[0x831], 0);
            if (actor) {
                *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xD0) |= 0x1000;
                actor[0x105E] = 0;
                *(unsigned int *)(actor + 0x178) |= 0x10000;
            }
        } else {
            *(unsigned int *)(lbl_803381B0 + 0xA70) &= ~0x08000000U;
            fn_800FE8C0(player, 1, 0);
        }
        fn_8019CAC0(*(void **)(p + 0x158));
        fn_8012A1C0(0);
        fn_8012A478();
        *(unsigned int *)(lbl_803381B0 + 0xA70) &= ~0x100U;
        ++p[0x91];
        break;
    case 8:
        if (fn_8012A4B0() && fn_8012A200(0)) {
            fn_8012A0E4(0, 0);
            ++p[0x91];
        }
        break;
    case 9:
        *(unsigned int *)(lbl_803381B0 + 0x100) |= 0x80000000U;
        fn_800E0744(0);
        fn_8019CF9C(p);
        break;
    }
}

void fn_8012ED4C(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void *fn_800F49B4(int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_800050EC(int, int, int);
    extern void fn_80005108(int, int);
    extern void *fn_8019D610(void *, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern float fn_800E91BC(void *, void *);
    extern const float lbl_80206858[];
    extern const float lbl_80206878[], lbl_8020687C[], lbl_80206880[], lbl_80206884[];
    extern const float lbl_80206888[], lbl_8020688C[], lbl_80206890[], lbl_80206894[], lbl_80206898[];
    unsigned char *p = event;
    unsigned char *camera = *(unsigned char **)(lbl_803381B0 + 0x18);
    unsigned char *actor = lbl_802C6280;
    unsigned char *object;
    unsigned char *child;
    unsigned char *node;
    Position position;

    switch (p[0xCE]) {
    case 0: {
        unsigned char *context;
        if (*(short *)(p + 0x9C) == 0) {
            *(short *)(p + 0x9C) = fn_800E28FC(0x04000000, 0, 255, 50, 0);
            *(unsigned int *)(actor + 0x17C) &= ~0x400U;
            if (!fn_800F49B4(0x8D)) {
                object = fn_800F47C8(-1, 0x307, 0x8D, 0, 0.0f, 255,
                    -16.0f, 0.0f, 0.0f, 0x202, 0);
                if (object) {
                    *(float *)(object + 0x6C) = -0.79f;
                    *(float *)(object + 0x70) = 0.31f;
                    *(float *)(object + 0x74) = 0.21f;
                    fn_800EA618(object + 0x250, actor, 6);
                    child = fn_800F47C8(-1, 7, 0x8E, 0, 0.0f, 255,
                        0.0f, 4.0f, 0.0f, 0x202, 0);
                    if (child)
                        fn_800EA618(child + 0x250, object, 0);
                    child = fn_800F47C8(-1, 0x307, 0x8F, 0, 0.17453294f, 255,
                        0.0f, 4.0f, 0.0f, 0x202, 0);
                    if (child)
                        fn_800EA618(child + 0x250, object, 0);
                    child = fn_800F47C8(-1, 0x307, 0x8F, 1, -0.7f, 255,
                        0.0f, 4.0f, 0.0f, 0x202, 0);
                    if (child)
                        fn_800EA618(child + 0x250, object, 0);
                }
            }
            *(unsigned int *)(actor + 0x2C4) |= 0x40000U;
            context = lbl_803381B0;
            *(unsigned int *)(*(unsigned char **)context + 0x2C4) |= 0x40000U;
            *(unsigned int *)(context + 0xA70) |= 0x20U;
            object = fn_800F49B4(0x8D);
            if (object)
                *(unsigned int *)(object + 0x2C4) |= 0x40000U;
            object = fn_800F49B4(0x8E);
            if (object)
                *(unsigned int *)(object + 0x2C4) |= 0x40000U;
            object = fn_800F49B4(0x8F);
            if (object)
                *(unsigned int *)(object + 0x2C4) |= 0x40000U;
        } else if (fn_800E2A20(*(short *)(p + 0x9C))) {
            unsigned char *finished_context;
            fn_800E2A5C(*(short *)(p + 0x9C));
            finished_context = lbl_803381B0;
            *(unsigned int *)(finished_context + 0xA80) |= 0x8000U;
            *(unsigned int *)(finished_context + 0xA80) |= 0x60000U;
            *(float *)(actor + 0x194) = 0.0f;
            *(float *)(actor + 0x1DC) = 0.0f;
            ++p[0xCE];
        }
        break;
    }
    case 1: {
        unsigned char *context;
        fn_800067D0(0, 0x80000, actor + 0x184, actor + 0x190, 0, actor + 0x19C, 0, 0);
        fn_800050EC(0, 0, 1);
        node = fn_8019D610(*(void **)(actor + 0x84), 7);
        position = *(Position *)(node + 0xA0);
        context = lbl_803381B0;
        *(Position *)(context + 0x1AF4) = position;
        *(Position *)(context + 0x1B00) = position;
        *(float *)(context + 0x1B24) = lbl_80206878[0];
        *(unsigned int *)(context + 0xA78) |= 0x08000000U;
        *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = lbl_8020687C[0];
        ++p[0xCE];
        break;
    }
    case 2: {
        unsigned char *context;
        fn_800067D0(0, 0x80000, actor + 0x184, actor + 0x190, 0, actor + 0x19C, 0, 0);
        fn_800050EC(0, 0, 1);
        node = fn_8019D610(*(void **)(actor + 0x84), 7);
        position = *(Position *)(node + 0xA0);
        context = lbl_803381B0;
        *(Position *)(context + 0x1AF4) = position;
        *(Position *)(context + 0x1B00) = position;
        *(float *)(context + 0x1B24) = lbl_80206878[0];
        *(unsigned int *)(context + 0xA78) |= 0x08000000U;
        *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = lbl_8020687C[0];
        if (p[0x92] > 2) {
            unsigned char *next_context;
            fn_800050EC(0, 0, 1);
            next_context = lbl_803381B0;
            *(unsigned int *)(next_context + 0xA80) &= ~0x40000U;
            *(float *)(next_context + 0x1AF4) = *(float *)(actor + 0x19C);
            *(float *)(next_context + 0x1AF8) = *(float *)(actor + 0x1A0) + lbl_80206880[0];
            *(float *)(next_context + 0x1AFC) = *(float *)(actor + 0x1A4) + lbl_80206884[0];
            *(float *)(next_context + 0x1B00) = *(float *)(actor + 0x19C) - lbl_80206884[0];
            *(float *)(next_context + 0x1B04) = *(float *)(actor + 0x1A0) - lbl_80206888[0];
            *(float *)(next_context + 0x1B08) = *(float *)(actor + 0x1A4) - lbl_8020688C[0];
            *(float *)(next_context + 0x1B24) = lbl_80206858[0];
            *(unsigned int *)(next_context + 0xA78) |= 0x08000000U;
            *(float *)(next_context + 0x1C00) = *(float *)(next_context + 0x1BFC) = lbl_80206890[0];
            ++p[0xCE];
        }
        break;
    }
    case 3: {
        unsigned char *context;
        if (p[0xCC] > 3) {
            fn_800050EC(0, 0, 1);
            node = fn_8019D610(*(void **)(actor + 0x84), 2);
            position = *(Position *)(node + 0xA0);
            context = lbl_803381B0;
            *(Position *)(context + 0x1AF4) = position;
            position.x -= lbl_80206858[0];
            position.z += lbl_80206880[0];
            position.y -= lbl_80206894[0];
            *(Position *)(context + 0x1B00) = position;
            *(float *)(context + 0x1B24) = lbl_80206858[0];
            *(unsigned int *)(context + 0xA78) |= 0x08000000U;
            *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = lbl_80206898[0];
            fn_800F93A4(actor, 0x37, 0, 1, 20);
            ++p[0xCE];
        }
        break;
    }
    case 4:
        if (--*(short *)(p + 0x9C) < 0)
            ++p[0xCE];
        break;
    case 5: {
        unsigned char *context;
        unsigned char *finished_context;
        if (p[0xCD] > 12) {
            fn_80005108(0, 1);
            do {
                *(short *)(p + 0x9C) = fn_800E28FC(0x04000000, 255, 0, 60, 0);
            } while (0);
            context = lbl_803381B0;
            *(unsigned int *)(actor + 0x2C4) |= 0x40000U;
            *(unsigned int *)(*(unsigned char **)context + 0x2C4) |= 0x40000U;
            *(unsigned int *)(context + 0xA80) &= ~0x8000U;
            ++p[0xCE];
            finished_context = lbl_803381B0;
            *(unsigned int *)(finished_context + 0xA98) &= ~0x400U;
            *(unsigned int *)(finished_context + 0xA98) &= ~0x100U;
        }
        break;
    }
    case 6:
        if (fn_800E2A20(*(short *)(p + 0x9C))) {
            fn_800E2A5C(*(short *)(p + 0x9C));
            ++p[0x91];
        }
        break;
    }
    if (p[0xCD] <= 2)
        *(float *)(camera + 0x18) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
}

void fn_8012F444(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_802230B8[][56];
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80192A6C(void);
    extern void fn_80189A10(void *);
    extern void fn_8018996C(void *, int);
    extern void fn_800050EC(int, int, int);
    extern void *fn_8019D610(void *, int);
    extern void fn_8019C7CC(void *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_800F49B4(int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_8018B57C(void *, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern const float lbl_8020689C[];
    extern const float lbl_802068A0[];
    extern const float lbl_802068A4[];
    extern const float lbl_802068A8[];
    extern const float lbl_802068AC[];
    extern const float lbl_802068B0[];
    extern const float lbl_802068B4[];
    extern const float lbl_802068B8[];
    extern const float lbl_802068BC[];
    extern const float lbl_802068C0[];
    extern const float lbl_802068C4[];
    extern const float lbl_802068C8[];
    extern const float lbl_802068CC[];
    extern const float lbl_802068D0[];
    extern const float lbl_802068D4[];
    extern const float lbl_802068D8[];
    extern const float lbl_802068DC[];
    extern const float lbl_802068E0[];
    extern const float lbl_802068E4[];
    extern const float lbl_802068E8[];
    extern const float lbl_802068EC[];
    extern const float lbl_802068F0[];
    extern const float lbl_802068F4[];
    extern const float lbl_802068F8[];
    extern const float lbl_802068FC[];
    extern const float lbl_80206900[];
    extern const float lbl_80206904[];
    extern const float lbl_80206908[];
    extern const float lbl_8020690C[];
    extern const float lbl_80206910[];
    extern const float lbl_80206914[];
    extern const float lbl_80206918[];
    extern const float lbl_8020691C[];
    extern const float lbl_80206928[];
    extern const float lbl_8020692C[];
    extern const float lbl_80206930[];
    extern const float lbl_80206934[];
    extern const float lbl_80206938[];
    extern const float lbl_8020693C[];
    extern const float lbl_80206940[];
    extern const float lbl_80206944[];
    extern const float lbl_80206948[];
    extern const float lbl_8020694C[];
    extern const float lbl_80206950[];
    unsigned char *p = event;
    unsigned char *camera = (*(unsigned char * *)(lbl_803381B0 + 0x18));
    unsigned char *actor = lbl_802C6280;
    unsigned char *screen = lbl_803381B0 + 0x52490;
    unsigned char *object = 0;
    struct LoopObject { unsigned char pad[0x70]; float f70; float f74; float f78; float f7C; float f80; unsigned char gap[0x10]; unsigned char id, variant; };
    Position position;
    unsigned char *node;
    if (p[0xCD] <= 5)
        (*(short *)(lbl_803381B0 + 0xE0)) = 0;
    switch (p[0xCD]) {
    case 0:
        fn_800F93A4(actor, 0x37, 0, 0, 5);
        ++p[0xCD];
        break;
    case 1:
        if (p[0x92] > 2) {
            fn_800F93A4(actor, 0x77, 0, 1, 20);
            (*(short *)(p + 0x9E)) = 150;
            ++p[0xCD];
        }
        break;
    case 2:
        if (p[0xCC] > 3) {
            if (--(*(short *)(p + 0x9E)) == 10) {
                actor[0x2AC] = lbl_802230B8[fn_80192A6C()][0x16];
                actor[0x2B4] = lbl_802230B8[fn_80192A6C()][0];
                actor[0x2BF] = 1;
            }
            if ((*(short *)(p + 0x9E)) < 0 && p[0xCE] > 3) {
                (*(unsigned int *)(lbl_803381B0 + 0xA98)) |= 0x500U;
                fn_800F93A4(actor, 0x2C, 0, 0, 10);
                (*(unsigned int *)(actor + 0x17C)) |= 0x4000U;
                (*(unsigned int *)(actor + 0x17C)) &= ~0x10000U;
                (*(float *)(actor + 0x104)) = 0.20000000298023224f;
                (*(short *)(p + 0x9E)) = 151;
                ++p[0xCD];
            }
        }
        break;
    case 3: {
        unsigned char *context;
        if ((*(short *)(p + 0x9E)) == 131) {
            actor[0x2AC] = lbl_802230B8[fn_80192A6C()][0x16];
            actor[0x2B4] = lbl_802230B8[fn_80192A6C()][0x16];
            actor[0x2BF] = 1;
        }
        if ((*(short *)(p + 0x9E)) <= 129) {
            (*(float *)(screen + 8)) = 7.0f;
            fn_80189A10(screen);
        }
        if ((*(short *)(p + 0x9E)) <= 99) {
            for (object = (*(unsigned char * *)(lbl_803381B0 + 8));
                 object < (*(unsigned char * *)(lbl_803381B0 + 8)) + (*(int *)(lbl_803381B0 + 0x3C)) * 0xA88;
                 object += 0xA88) {
                if (((struct LoopObject *)object)->id == 0x8E && ((struct LoopObject *)object)->f78 < 15.0f) {
                    ((struct LoopObject *)object)->f78 += 0.25f;
                    ((struct LoopObject *)object)->f7C += 0.25f;
                    ((struct LoopObject *)object)->f80 += 0.25f;
                }
                if (((struct LoopObject *)object)->id == 0x8F && ((struct LoopObject *)object)->f78 <= 24.0f) {
                    if (((struct LoopObject *)object)->variant == 0)
                        ((struct LoopObject *)object)->f70 -= 0.478068470954895f;
                    else
                        ((struct LoopObject *)object)->f70 -= 0.13659098744392395f;
                    ((struct LoopObject *)object)->f78 += 0.25f;
                    ((struct LoopObject *)object)->f7C += 0.25f;
                    ((struct LoopObject *)object)->f80 += 0.25f;
                }
            }
        }
        if (--(*(short *)(p + 0x9E)) < 0) {
            (*(short *)(p + 0x9E)) = 81;
            ++p[0xCD];
            fn_8018996C(actor, 12);
        }
        break;
    }
    case 4:
        if (--(*(short *)(p + 0x9E)) < 0) {
            (*(unsigned int *)(lbl_803381B0 + 0xA98)) |= 0x100400U;
            (*(unsigned int *)(actor + 0x17C)) &= ~0x1F800U;
            (*(unsigned int *)(actor + 0x17C)) |= 0x600000U;
            (*(short *)(p + 0x9E)) = 81;
            ++p[0xCD];
        }
        break;
    case 5:
        if ((*(short *)(p + 0x9E)) == 40) {
            unsigned char *context;
            fn_800050EC(0, 0, 0);
            node = fn_8019D610((*(unsigned char * *)(actor + 0x84)), 2);
            position = *(Position *)(node + 0xA0);
            context = lbl_803381B0;
            *(Position *)(context + 0x1AF4) = position;
            position.z += 130.0f;
            *(Position *)(context + 0x1B00) = position;
        }
        if (--(*(short *)(p + 0x9E)) < 0) {
            (*(unsigned int *)(lbl_803381B0 + 0xA98)) |= 0x100400U;
            (*(unsigned int *)(actor + 0x17C)) &= ~0x40000U;
            (*(unsigned int *)(actor + 0x17C)) |= 0x8E000000U;
            (*(short *)(p + 0x9E)) = 160;
            ++p[0xCD];
        }
        break;
    case 6:
        if ((*(short *)(p + 0x9E)) == 106) {
            unsigned char *context;
            fn_800050EC(0, 0, 0);
            node = fn_8019D610((*(unsigned char * *)(actor + 0x84)), 4);
            position = *(Position *)(node + 0xA0);
            context = lbl_803381B0;
            *(Position *)(context + 0x1AF4) = position;
            position.z += 130.0f;
            *(Position *)(context + 0x1B00) = position;
            for (object = (*(unsigned char * *)(lbl_803381B0 + 8));
                 object < (*(unsigned char * *)(lbl_803381B0 + 8)) + (*(int *)(lbl_803381B0 + 0x3C)) * 0xA88;
                 object += 0xA88) {
                if (object[0x94] == 0x8E || object[0x94] == 0x8F)
                    fn_8019C7CC(object);
            }
            object = fn_800F47C8(-1, 7, 2, 0, 0.0f, 255,
                12.0f, 12.0f, 48.0f, 0x202, actor[0x794]);
            if (object) {
                (*(unsigned int *)(object + 0x8C)) |= 0x700U;
                fn_800EA618(object + 0x250, actor, 4);
                object[0x90] = 3;
                (*(float *)(object + 0x78)) = 0.30000001192092896f;
                (*(float *)(object + 0x7C)) = 0.30000001192092896f;
                (*(float *)(object + 0x80)) = 0.30000001192092896f;
                (*(float *)(object + 0x74)) = 0.0f;
            }
        }
        if (--(*(short *)(p + 0x9E)) == 80) {
            object = fn_800F49B4(2);
            if (object) {
                (*(unsigned int *)(object + 0x8C)) |= 0x700U;
                fn_800EA618(object + 0x250, actor, 4);
                object[0x90] = 3;
                (*(float *)(object + 0x80)) = (*(float *)(object + 0x7C)) = (*(float *)(object + 0x78)) = 0.30000001192092896f;
                (*(float *)(object + 0x74)) = 0.0f;
                (*(float *)(object + 0x7AC)) = (0.0f - (*(float *)(object + 0x60))) / 80.0f;
                (*(float *)(object + 0x7B0)) = 1.0f;
                (*(float *)(object + 0x7B4)) = (28.0f - (*(float *)(object + 0x68))) / 80.0f;
            }
        }
        if ((unsigned int)((unsigned short)(*(short *)(p + 0x9E)) - 1) <= 78) {
            object = fn_800F49B4(2);
            if (object) {
                (*(float *)(object + 0x74)) -= 0.3141592741012573f;
                if ((*(float *)(object + 0x74)) <= -6.2831854820251465f)
                    (*(float *)(object + 0x74)) = 0.0f;
                (*(float *)(object + 0x78)) += 0.003750000149011612f;
                (*(float *)(object + 0x7C)) += 0.003750000149011612f;
                (*(float *)(object + 0x80)) += 0.003750000149011612f;
                (*(float *)(object + 0x60)) += (*(float *)(object + 0x7AC));
                (*(float *)(object + 0x7B0)) -= 0.02500000037252903f;
                (*(float *)(object + 0x64)) += (*(float *)(object + 0x7B0));
                if ((*(float *)(object + 0x64)) < 18.5f)
                    (*(float *)(object + 0x64)) = 18.5f;
                (*(float *)(object + 0x68)) += (*(float *)(object + 0x7B4));
            }
        }
        if ((*(short *)(p + 0x9E)) < 0) {
            (*(unsigned int *)(lbl_803381B0 + 0xA8C)) |= 0x8000U;
            if (fn_800F49B4(2)) {
                unsigned char *context;
                unsigned char *timer_context;
                (*(unsigned int *)(lbl_803381B0 + 0xA98)) |= 0x100400U;
                (*(unsigned int *)(actor + 0x17C)) |= 0x50000000U;
                (*(unsigned int *)(actor + 0x17C)) &= ~0x20000U;
                object = fn_800F49B4(2);
                if (object)
                    fn_8019C7CC(object);
                timer_context = lbl_803381B0;
                (*(short *)(p + 0x9E)) = 0;
                (*(short *)(timer_context + 0xE0)) = 500;
                fn_8018B57C(actor, 1);
                context = lbl_803381B0;
                (*(unsigned int *)(context + 0xA98)) &= ~0x8000U;
                (*(unsigned int *)(context + 0xA70)) &= ~0x20U;
                (*(unsigned int *)(context + 0xA8C)) &= ~0x2000000U;
                (*(unsigned int *)((*(unsigned char * *)(context + 0)) + 0x8C)) |= 0x10U;
                (*(unsigned int *)((*(unsigned char * *)(context + 0)) + 0x178)) &= ~0x20000U;
                (*(unsigned char * *)(context + 0))[0x277] = 1;
                (*(unsigned int *)(actor + 0x17C)) &= ~0x1800000U;
                (*(unsigned int *)(actor + 0x17C)) |= 0x600000U;
                (*(unsigned int *)(actor + 0x17C)) &= ~0x180000U;
                ++p[0xCD];
                for (object = (*(unsigned char * *)(lbl_803381B0 + 8));
                     object < (*(unsigned char * *)(lbl_803381B0 + 8)) + (*(int *)(lbl_803381B0 + 0x3C)) * 0xA88;
                     object += 0xA88) {
                    if (object[0x94] == 0x8D || object[0x94] == 0x8E || object[0x94] == 0x8F)
                        fn_8019C7CC(object);
                }
            }
        }
        break;
    case 7:
        if (++(*(short *)(p + 0x9E)) == 30) {
            unsigned char *context;
            unsigned char *flags_context;
            flags_context = lbl_803381B0;
            (*(unsigned int *)(flags_context + 0xA98)) |= 0x100400U;
            (*(unsigned int *)(actor + 0x2C4)) |= 0x40000U;
            (*(unsigned int *)((*(unsigned char * *)(flags_context + 0)) + 0x2C4)) |= 0x40000U;
            fn_800050EC(0, 0, 0);
            node = fn_8019D610((*(unsigned char * *)(actor + 0x84)), 2);
            position = *(Position *)(node + 0xA0);
            context = lbl_803381B0;
            *(Position *)(context + 0x1AF4) = position;
            position.x -= 160.0f;
            position.y -= 50.0f;
            position.z += 0.0f;
            *(Position *)(context + 0x1B00) = position;
        }
        if ((*(short *)(p + 0x9E)) == 60) {
            unsigned char *context;
            (*(unsigned int *)(lbl_803381B0 + 0xA98)) |= 0x100400U;
            fn_800050EC(0, 0, 0);
            node = fn_8019D610((*(unsigned char * *)(actor + 0x84)), 2);
            position = *(Position *)(node + 0xA0);
            context = lbl_803381B0;
            *(Position *)(context + 0x1AF4) = position;
            position.x += 80.0f;
            position.y += 100.0f;
            position.z += 150.0f;
            *(Position *)(context + 0x1B00) = position;
        }
        if ((*(short *)(p + 0x9E)) == 90)
            ++p[0xCD];
        break;
    case 8: {
        unsigned char *context;
        (*(unsigned int *)(lbl_803381B0 + 0xA98)) |= 0x100400U;
        fn_800050EC(0, 0, 0);
        node = fn_8019D610((*(unsigned char * *)(actor + 0x84)), 2);
            position = *(Position *)(node + 0xA0);
        context = lbl_803381B0;
        *(Position *)(context + 0x1AF4) = position;
        position.z += 160.0f;
        *(Position *)(context + 0x1B00) = position;
        context[0x52432] = 1;
        ++p[0xCD];
        break;
    }
    case 9: {
        unsigned char *context = lbl_803381B0;
        (*(unsigned int *)(context + 0xA80)) &= ~0x40000U;
        (*(unsigned char * *)(context + 0))[0x277] += 2;
        if ((*(unsigned char * *)(lbl_803381B0 + 0))[0x277] == 253)
            ++p[0xCD];
        break;
    }
    case 10: {
        unsigned char *context = lbl_803381B0;
        unsigned char *effect;
        (*(unsigned int *)((*(unsigned char * *)(context + 0)) + 0x8C)) &= ~0x10U;
        (*(unsigned int *)((*(unsigned char * *)(context + 0)) + 0x178)) |= 0x20000U;
        effect = fn_800C503C(0x125, 0, (*(unsigned char * *)(actor + 0x84)), 3);
        if (effect) {
            (*(unsigned int *)(effect + 0x10C)) = 0x1040100U;
            (*(float *)(effect + 0x98)) = 2.0f;
            (*(float *)(effect + 0x228)) = 480.0f;
            (*(unsigned char * *)(p + 0x158)) = effect;
        }
        {
            register int mode asm("r6") = 0;
            register int duration asm("r7") = 20;
            register int variant asm("r5") = 0;
            unsigned char *argument = actor;
            asm("" : "+r"(argument) : "r"(mode), "r"(duration), "r"(variant));
            fn_800F93A4(argument, 0x2D, 0, 0, 20);
        }
        fn_8018996C(actor, 11);
        (*(unsigned int *)(actor + 0x17C)) |= 0x900000U;
        (*(float *)(actor + 0x104)) = 0.5f;
        (*(unsigned int *)(actor + 0x17C)) &= 0xFE97FFFFU;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(830.0f, 120.0f, 4205.0f, 0.8500000238418579f, 6.210000038146973f, 181.0f);
        actor[0x10E4] = 1;
        (*(short *)(lbl_803381B0 + 0xE0)) = (*(short *)(lbl_803381B0 + 0xE2)) * 0.800000011920929f;
        (*(short *)(p + 0x9E)) = 130;
        ++p[0xCD];
        break;
    }
    case 11:
        (*(unsigned int *)(lbl_803381B0 + 0xA98)) |= 0x400U;
        if (--(*(short *)(p + 0x9E)) == 70) {
            object = fn_800F47C8(-1, 7, 1, 1, 0.0f, 255,
                0.0f, 0.0f, 0.0f, 0x202, actor[0x794]);
            if (object) {
                fn_800EA618(object + 0x250, actor, 4);
                (*(unsigned int *)(object + 0x2C4)) |= 0x40000U;
            }
        }
        if ((*(short *)(p + 0x9E)) == 46 || (*(short *)(p + 0x9E)) == 50 || (*(short *)(p + 0x9E)) == 54)
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        if ((*(short *)(p + 0x9E)) < 0) {
            {
                register int mode asm("r6") = 0;
                register int duration asm("r7") = 20;
                unsigned char *argument = actor;
                asm("" : "+r"(argument) : "r"(mode), "r"(duration));
                fn_800F93A4(argument, 0x2E, 0, 0, 20);
            }
            (*(short *)(p + 0x9E)) = 160;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(820.0f, 120.0f, 4215.0f, 0.46000000834465027f, 6.320000171661377f, 160.0f);
            ++p[0xCD];
        }
        break;
    case 12:
        if (--(*(short *)(p + 0x9E)) == 110)
            fn_8018996C(actor, 13);
        if ((*(short *)(p + 0x9E)) == 40 || (*(short *)(p + 0x9E)) == 36 || (*(short *)(p + 0x9E)) == 32) {
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
            (*(float *)(camera + 0x18)) = -0.10000000149011612f;
            (*(float *)(camera + 4)) = -45.0f;
            (*(float *)(camera + 8)) = 40.0f;
            (*(float *)(camera + 12)) = 118.0f;
        }
        if ((*(short *)(p + 0x9E)) < 0) {
            fn_800F93A4(actor, 0, 0, 0, 20);
            ++p[0xCD];
        }
        break;
    }
    if (p[0xCD] <= 10 && !((*(unsigned int *)(lbl_803381B0 + 0xA9C)) & 0x100000U))
        (*(unsigned int *)(lbl_803381B0 + 0xA98)) &= ~0x400U;
    if (p[0xCD] > 3) {
        if ((*(float *)(camera + 0x18)) > 0.0017453293548896909f)
            (*(float *)(camera + 0x18)) -= 0.0017453293548896909f;
        else if ((*(float *)(camera + 0x18)) < -0.0017453293548896909f)
            (*(float *)(camera + 0x18)) += 0.0017453293548896909f;
    }
}

void fn_80130368(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F844(int kind);
    extern void fn_800050EC(int, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;

    switch (p[0xCC]) {
    case 0:
        if (p[0xCD] > 1) {
            *(short *)(p + 0xA0) = 420;
            p[0xCC]++;
        }
        break;
    case 1:
        if (--*(short *)(p + 0xA0) < 0) {
            *(short *)(p + 0xA0) = 420;
            p[0xCC]++;
        }
        break;
    case 2:
        if (--*(short *)(p + 0xA0) == 40) {
            actor = fn_8009F844(6);
            if (actor) {
                unsigned char *context;
                fn_800050EC(0, 0, 0);
                context = lbl_803381B0;
                *(Position *)(context + 0x1AF4) = *(Position *)(actor + 0x60);
                *(float *)(context + 0x1AF8) += 100.0f;
                *(Position *)(context + 0x1B00) = *(Position *)(actor + 0x60);
                *(float *)(context + 0x1B00) += 50.0f;
                *(float *)(context + 0x1B08) -= 100.0f;
                *(float *)(context + 0x1B24) = 210.0f;
                *(unsigned int *)(context + 0xA78) |= 0x08000000U;
                *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = 0.8f;
            }
        }
        if (*(short *)(p + 0xA0) < 0) {
            *(short *)(p + 0xA0) = 230;
            actor = fn_8009F844(6);
            if (actor)
                fn_800A42C4(actor, 44, 0, 0, 5);
            *(unsigned int *)(actor + 0x17C) |= 0x00800000U;
            *(unsigned int *)(actor + 0x17C) &= ~0x01000000U;
            *(float *)(actor + 0x104) = 0.2f;
            p[0xCC]++;
        }
        break;
    case 3:
        if (--*(short *)(p + 0xA0) == 140) {
            unsigned char *context;
            fn_800050EC(0, 0, 1);
            context = lbl_803381B0;
            *(float *)(context + 0x1AF4) = *(float *)(player + 0x19C);
            *(float *)(context + 0x1AF8) = *(float *)(player + 0x1A0) + 170.0f;
            *(float *)(context + 0x1AFC) = *(float *)(player + 0x1A4) + 150.0f;
            *(float *)(context + 0x1B00) = *(float *)(player + 0x19C) - 150.0f;
            *(float *)(context + 0x1B04) = *(float *)(player + 0x1A0) - 20.0f;
            *(float *)(context + 0x1B08) = *(float *)(player + 0x1A4) - 100.0f;
            *(float *)(context + 0x1B24) = 0.0f;
            *(unsigned int *)(context + 0xA78) |= 0x08000000U;
            *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = 0.8f;
        }
        if (*(short *)(p + 0xA0) < 0)
            p[0xCC]++;
        break;
    case 4:
        break;
    }
}

void fn_80130604(void *event)
{
    typedef struct { float x, y, z; } Vec;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_800F49B4(int);
    extern void *fn_8009F844(int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_8019C7CC(void *);
    extern float fn_800E91BC(void *, void *);
    extern void fn_801C86F8(void *, float, float, float);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    Vec output, position;

    switch (p[0x92]) {
    case 0:
        if (p[0xCE] > 1) {
            *(short *)(p + 0xA2) = 90;
            p[0x92]++;
        }
        break;
    case 1:
        if (--*(short *)(p + 0xA2) < 0) {
            actor = fn_800F49B4(0x8D);
            if (actor)
                *(unsigned int *)(actor + 0x2C4) &= ~0x40000U;
            actor = fn_800F49B4(0x8E);
            if (actor)
                *(unsigned int *)(actor + 0x2C4) &= ~0x40000U;
            actor = fn_800F49B4(0x8F);
            if (actor)
                *(unsigned int *)(actor + 0x2C4) &= ~0x40000U;
            *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
            *(unsigned int *)(*(unsigned char **)lbl_803381B0 + 0x2C4) &= ~0x40000U;
            if (!fn_8009F844(6))
                fn_8009F3C4(-1, 0x6B707, 6, 5, 3.1415927f, 255,
                    *(float *)(player + 0x184), *(float *)(player + 0x188),
                    *(float *)(player + 0x18C) + 400.0f, 0x100201, 255, 0);
            actor = fn_8009F844(6);
            if (actor) {
                *(unsigned int *)(actor + 0x2C4) &= ~0x40000U;
                *(unsigned int *)(actor + 0x7A8) |= 0x20U;
            }
            {
                unsigned char *context = lbl_803381B0;
                *(unsigned int *)(context + 0xA80) &= ~0x20000U;
                if (actor) {
                    *(unsigned int *)(context + 0xA80) &= ~0x800000U;
                    fn_800FE8C0(actor, 6, 0);
                    fn_800A42C4(actor, 0x80000004U, 0, 1, 0);
                    *(float *)(actor + 0x194) = -2.0943952f;
                    *(Vec *)(actor + 0x60) = *(Vec *)(player + 0x184);
                    *(Vec *)(actor + 0x184) = *(Vec *)(actor + 0x60);
                    *(float *)(actor + 0x18C) = *(float *)(player + 0x18C) + 400.0f;
                    *(float *)(actor + 0x188) = 280.0f;
                }
            }
            position = *(Vec *)(player + 0x184);
            position.y += 400.0f;
            position.z += 340.0f;
            fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
            actor = fn_800F47C8(-1, 7, 0x87, 0, 0.0f, 255, output.x, output.y, output.z, 0x202, 0);
            if (actor) {
                actor[0x277] = 128;
                *(unsigned int *)(actor + 0x8C) |= 0x10;
            }
            position.z += 10.0f;
            fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
            actor = fn_800F47C8(-1, 7, 0x88, 0, 0.0f, 255, output.x, output.y, output.z, 0x202, 0);
            if (actor) {
                actor[0x277] = 128;
                *(unsigned int *)(actor + 0x8C) |= 0x10;
            }
            position.z += 10.0f;
            fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
            actor = fn_800F47C8(-1, 7, 0x88, 1, 0.0f, 255, output.x, output.y, output.z, 0x202, 0);
            if (actor) {
                actor[0x277] = 128;
                *(unsigned int *)(actor + 0x8C) |= 0x10;
            }
            *(short *)(p + 0xA2) = 60;
            p[0x92]++;
        }
        break;
    case 2:
        if (--*(short *)(p + 0xA2) < 0)
            p[0x92]++;
    case 3:
        if (p[0xCD] > 2) {
            actor = fn_8009F844(6);
            if (actor)
                *(unsigned int *)(actor + 0x7A8) |= 0x80000000U;
            for (actor = *(unsigned char **)(lbl_803381B0 + 8);
                 actor < *(unsigned char **)(lbl_803381B0 + 8) + *(int *)(lbl_803381B0 + 0x3C) * 0xA88;
                 actor += 0xA88) {
                if (actor[0x94] == 0x87 || actor[0x94] == 0x88)
                    fn_8019C7CC(actor);
            }
        }
        break;
    }
    for (actor = *(unsigned char **)(lbl_803381B0 + 0xC84); actor; actor = *(unsigned char **)(actor + 0x784)) {
        if (actor[0x94] == 0x87) {
            *(float *)(actor + 0x70) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
            *(unsigned int *)(actor + 0x178) |= 0x10;
            *(float *)(actor + 0xA4) += 0.01f;
            if (*(float *)(actor + 0xA4) > 1.0f)
                *(float *)(actor + 0xA4) = 0.0f;
            fn_801C86F8(actor + 0x27C, -*(float *)(actor + 0xA4), -*(float *)(actor + 0xA4), 1.0f);
        }
        if ((*(unsigned int *)(actor + 0x94) & 0xFFFF0000U) == 0x88000000U) {
            *(float *)(actor + 0x70) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
            *(unsigned int *)(actor + 0x178) |= 0x10;
            *(float *)(actor + 0xA4) += 0.005f;
            if (*(float *)(actor + 0xA4) > 1.0f)
                *(float *)(actor + 0xA4) = 0.0f;
            fn_801C86F8(actor + 0x27C, 0.0f, -*(float *)(actor + 0xA4), 1.0f);
        }
        if ((*(unsigned int *)(actor + 0x94) & 0xFFFF0000U) == 0x88010000U) {
            *(float *)(actor + 0x70) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
            *(unsigned int *)(actor + 0x178) |= 0x10;
            *(float *)(actor + 0xA4) += 0.002f;
            if (*(float *)(actor + 0xA4) > 1.0f)
                *(float *)(actor + 0xA4) = 0.0f;
            *(float *)(actor + 0xA8) += 0.001f;
            if (*(float *)(actor + 0xA8) > 1.0f)
                *(float *)(actor + 0xA8) = 0.0f;
            fn_801C86F8(actor + 0x27C, *(float *)(actor + 0xA8), -*(float *)(actor + 0xA4), 1.0f);
        }
    }
}

void fn_80130C64(void *position, int value, int variant, int mode, float scale)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern void *lbl_802C6304[];
    unsigned char *effect = fn_800C503C(0x12F, 0x2B, lbl_802C6304[0], 6);
    if (effect != 0) {
        unsigned char *parameters = effect + 0x114;
        *(float *)(effect + 0x40) = -19.0f;
        *(float *)(effect + 0x48) = -4.0f;
        *(float *)(effect + 0x44) = 3.0f;
        *(float *)(effect + 0x88) = 0.01f;
        effect[0xCA] = 1;
        *(float *)(effect + 0x98) = scale;
        *(short *)(parameters + 0x34) = value;
        *(short *)(parameters + 0x36) = mode;
        *(short *)(parameters + 0x38) = 6;
        *(unsigned int *)(effect + 0x10C) = 0x01040100;
    }
}

void fn_80130D18(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern const Position lbl_802069B8;
    extern const float lbl_802069C4[], lbl_802069C8[], lbl_802069CC[];
    extern const float lbl_802069D0[], lbl_802069D4[];
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_8012A1C0(int);
    extern void fn_8009F65C(int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8018AC50(void *, void *, void *);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_80131090(void *);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80005490(short);
    extern int fn_801208B0(int);
    extern void fn_8009FC80(void);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    Position position = lbl_802069B8;
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;

    switch (p[0x90]) {
    case 0:
        fn_8018A344(1, 0);
        p[0x90]++;
        fn_8012A1C0(0);
        fn_8009F65C(1);
        *(unsigned int *)(lbl_803381B0 + 0xA70) |= 8;
        if (*(float *)(player + 0x2D4) != *(float *)(player + 0x188))
            fn_800F93A4(player, 5, 0, 0, 10);
        break;
    case 1:
        if (*(float *)(player + 0x2D4) == *(float *)(player + 0x188))
            p[0x90]++;
        break;
    case 2:
        if (fn_8018AC50(event, 0, 0)) {
            p[0x90] = 4;
        } else {
            switch (p[0x93]) {
            case 0:
                if (fn_8012A200(0))
                    p[0x93]++;
                break;
            case 1:
                fn_8012A0E4(0, 9);
                p[0x93]++;
                break;
            }
            fn_80131090(event);
        }
        break;
    case 4:
        if (*(unsigned char **)(p + 0xD8)) {
            *(Position *)(*(unsigned char **)(p + 0xD8) + 0x184) = position;
        } else {
            *(void **)(p + 0xD8) = fn_8009F3C4(-1, 0x86B747, 0x18, 0,
                lbl_802069C4[0], 255, position.x, position.y, position.z,
                0x300201, 255, 0);
        }
        fn_800FE8C0(*(void **)(p + 0xD8), 1, 8);
        *(float *)(*(unsigned char **)(p + 0xD8) + 0x9EC) = lbl_802069C8[0];
        fn_80005490(*(short *)(p + 0xA0));
        {
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)(context + 0xA88) |= 0x80000U;
            *(unsigned int *)(context + 0xA98) &= ~0x80000000U;
        }
        p[0x90] = 6;
        break;
    case 6:
        if (*(short *)(p + 0x1A0))
            fn_801208B0(*(short *)(p + 0x1A0));
        *(unsigned int *)(lbl_803381B0 + 0xA88) |= 0x80000U;
        *(unsigned int *)(*(unsigned char **)(p + 0xD8) + 0x8C) |= 0x2000;
        *(float *)(player + 0x2EC) = *(float *)(player + 0x194) = lbl_802069CC[0];
        *(float *)(*(unsigned char **)(p + 0xD8) + 0x2EC) =
            *(float *)(*(unsigned char **)(p + 0xD8) + 0x194) = lbl_802069D0[0];
        *(float *)(*(unsigned char **)(p + 0xD8) + 0x190) = lbl_802069D4[0];
        *(unsigned int *)(*(unsigned char **)(p + 0xD8) + 0x7A8) &= ~0x20U;
        *(unsigned int *)(*(unsigned char **)(p + 0xD8) + 0xA14) &= ~0x10000000U;
        fn_800FE8C0(*(void **)(p + 0xD8), 1, 9);
        {
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)(context + 0xC5C) |= 0x01000000U;
            *(unsigned int *)(context + 0xAC0) &= ~0x4000U;
        }
        fn_8009FC80();
        fn_8018A744(event, 0);
        p[0x90] = 5;
        break;
    case 5:
        switch (p[0x93]) {
        case 0:
            if (fn_8012A200(0))
                p[0x93]++;
            break;
        case 1:
            fn_8012A0E4(0, 9);
            p[0x93]++;
            break;
        case 2:
            fn_8019CF9C(event);
            break;
        }
        break;
    }
}

void fn_80131090(void *event)
{
  typedef struct 
  {
    float x;
    float y;
    float z;
  } Vec;
  extern unsigned char *lbl_803381B0;
  extern unsigned char lbl_802C6280[];
  extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
  extern int fn_80005378(int, int, float);
  extern void fn_8009FEC0(int, int, unsigned int);
  extern EntityLookupRecord *findActiveEntityById(int);
  extern void fn_80131AAC(void *, int);
  extern int fn_80129D10(int, int);
  extern int fn_8012A2E8(int, int, int);
  extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
  extern void fn_800FE8C0(void *, int, int);
  extern void fn_800050EC(int, int, int);
  extern void fn_80004FF8(float, float, float, float, float, float);
  extern float fn_800E91BC(void *, void *);
  extern void fn_8019D768(float *, float *);
  extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
  extern float fn_800E9408(float, float, float);
  unsigned char *p = event;
  unsigned char *context = lbl_803381B0;
  unsigned char *camera = *((unsigned char **) (context + 0x18));
  unsigned char *projection = context + 0xDF20;
  unsigned char *player = lbl_802C6280;
  unsigned char *context_4_1;
  unsigned char *context_5_1;
  unsigned char *context_6_1;
  unsigned char *context_6_2;
  unsigned char *context_6_3;
  unsigned char *context_6_4;
  unsigned char *context_7_1;
  unsigned char *context_7_2;
  unsigned char *context_7_3;
  Vec output;
  Vec position;
  Vec projected;
  switch (p[0x91])
  {
    case 0:
    {
      unsigned char *actor0;
      /* Empty constraints retain the original reset and call setup order. */
      {
        register unsigned int a4 asm("r4"), a5 asm("r5"), a7 asm("r7");
        register int a6 asm("r6");
        register unsigned char *argument asm("r3");
        register float zero asm("fr0");
        a6=1;zero=0.0f;
        asm("" : "+f"(zero) : "r"(a6) : "r5");
        a7=5;
        a5=0;
        asm("" : "+r"(a5) : "r"(a7) : "r3");
        argument=player;
        asm("" : "+f"(zero), "+r"(argument) : "r"(a5));
        *(float *)(player+0x2EC)=zero;
        asm("" : "+r"(argument) : "m"(*(float *)(player+0x2EC)) : "r4");
        a4=0x74;
        asm("" : "+f"(zero) : "r"(a4));
        *(float *)(player+0x194)=zero;
        fn_800F93A4(argument,a4,a5,a6,a7);
      }
      *((short *) (p + 0xA0)) = fn_80005378(2, 90, 40.0f);
      *((short *) (p + 0x9C)) = 80;
      fn_8009FEC0(0x18, 3, 6);
      fn_8009FEC0(0x6A, 3, 6);
      fn_8009FEC0(0x6B, 3, 6);
      fn_8009FEC0(0x93, 3, 6);
      actor0 = (unsigned char *) findActiveEntityById(0x204);
      if (actor0)
      {
        *((unsigned int *) (actor0 + 0x8C)) |= 4;
      }
      fn_80131AAC(event, 0);
      {
        int handle = fn_80129D10(1, 31);
        unsigned char *system = lbl_803381B0;
        *((short *) (p + 0x1A0)) = handle;
        *((float *) (p + 0xAC)) = *((float *) (system + 0x1AF8));
      }
      fn_8012A2E8(0, 600, 0);
      ++p[0x91];
      break;
    }

    case 1:
    {
      *((float *) (lbl_803381B0 + 0x1AF8)) += 4.0f;
      if ((--(*((short *) (p + 0x9C)))) < 0)
      {
        ++p[0x91];
        *((float *) (lbl_803381B0 + 0x1AF8)) = *((float *) (p + 0xAC));
      }
      break;
    }

    case 2:
    {
      unsigned char *actor2;
      actor2 = fn_8009F3C4(-1, 0x86B747, 0x18, 0, -1.5707963705062866f, 255, 240.0f, 2230.0f, 24840.0f, 0x300201, 255, 0);
      if (actor2)
      {
        *((unsigned int *) ((*((unsigned char **) (actor2 + 0x1060))) + 0x8C)) |= 0x40;
        *((unsigned int *) ((*((unsigned char **) (actor2 + 0x1064))) + 0x8C)) |= 0x40;
        *((unsigned char **) (p + 0xD8)) = actor2;
        fn_800FE8C0(actor2, 6, 0);
        ++p[0x91];
      }
      break;
    }

    case 3:
    {
      if (*((unsigned char **) (p + 0xD8)))
      {
        *((unsigned int *) (lbl_803381B0 + 0xA88)) |= 0x80000;
        *((unsigned int *) ((*((unsigned char **) (p + 0xD8))) + 0x8C)) &= ~0x800000U;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x19C)), (*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x1A0))) - 300.0f, *((float *) ((*((unsigned char **) (p + 0xD8))) + 0x1A4)), 0.7799999713897705f, 0.0f, 400.0f);
        *((float *) (camera + 0x18)) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
        *((short *) (p + 0x9C)) = 120;
        *((unsigned int *) ((*((unsigned char **) (p + 0xD8))) + 0xA14)) |= 0x10000000U;
        ++p[0x91];
      }
      break;
    }

    case 4:
    {
      fn_80131AAC(event, 1);
      context_4_1 = lbl_803381B0;
      *((unsigned int *) (context_4_1 + 0xA98)) |= 0x80000000U;
      *((float *) (context_4_1 + 0x52478)) = 0.5f;
      ++p[0x91];
      break;
    }

    case 5:
    {
      *((unsigned int *) (lbl_803381B0 + 0xA98)) |= 0x100;
      *((unsigned int *) projection) |= 1;
      projected = *((Vec *) ((*((unsigned char **) (p + 0xD8))) + 0x19C));
      fn_8019D768(&projected.x, (float *) (projection + 4));
      fn_800050EC(0, 0, 1);
      fn_80004FF8(*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x19C)), *((float *) ((*((unsigned char **) (p + 0xD8))) + 0x1A0)), *((float *) ((*((unsigned char **) (p + 0xD8))) + 0x1A4)), 0.7799999713897705f, 0.0f, 560.0f);
      *((float *) (camera + 0x18)) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
      if ((--(*((short *) (p + 0x9C)))) < 0)
      {
        register float z_delta asm("fr12");
        context_5_1 = lbl_803381B0;
        *((float *) (context_5_1 + 0x52478)) = 1.0f;
        *((unsigned int *) (context_5_1 + 0xA98)) &= ~0x80000000U;
        *((unsigned int *) (context_5_1 + 0xA98)) &= ~0x100U;
        *((unsigned int *) projection) &= ~1U;
        *((unsigned int *) ((*((unsigned char **) (p + 0xD8))) + 0x7A8)) |= 0x20;
        *((unsigned int *) ((*((unsigned char **) (p + 0xD8))) + 0xA14)) |= 0x10000000;
        z_delta = ((*((float *) (player + 0x18C))) + 700.0f) - (*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x18C)));
        *((float *) (p + 0xBC)) = z_delta;
        {
          register float x_delta asm("fr0");
          register float y_delta asm("fr13");
          x_delta = (*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x184))) - 0.0f;
          x_delta /= 120.0f;
          *((float *) (p + 0xB4)) = x_delta;
          y_delta = (*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x188))) - 450.0f;
          *((float *) (p + 0xBC)) = z_delta / 120.0f;
          y_delta /= 120.0f;
          *((float *) (p + 0xB8)) = y_delta;
        }
        *((unsigned int *) ((*((unsigned char **) (p + 0xD8))) + 0x8C)) &= ~0x800000U;
        *((short *) (p + 0x9C)) = 120;
        *((float *) (p + 0xA4)) = 0.7799999713897705f;
        *((float *) (p + 0xA8)) = 0.5600000023841858f;
        *((unsigned int *) ((*((unsigned char **) (p + 0xD8))) + 0x8C)) &= ~0x2000U;
        ++p[0x91];
      }
      break;
    }

    case 6:
    {
      unsigned char *actor6;
      context_6_1 = lbl_803381B0;
      {
        register float one asm("fr13") = 1.0f;
        *((float *) (context_6_1 + 0x1C00)) = 0.4000000059604645f;
        *((float *) (context_6_1 + 0x1BFC)) = one;
      }
      *((unsigned int *) (context_6_1 + 0xA78)) |= 0x08000000;
      actor6 = *((unsigned char **) (p + 0xD8));
      position = *((Vec *) (actor6 + 0x184));
      fn_800067D0(*((signed char *) (actor6 + 0x794)), 0x80000, &position, actor6 + 0x190, 0, &output, 0, 0);
      context_6_2 = lbl_803381B0;
      *((Vec *) (context_6_2 + 0x1AF4)) = output;
      *((float *) (context_6_2 + 0x1AF8)) += 50.0f;
      *((Vec *) (p + 0xC0)) = *((Vec *) (player + 0x184));
      *((float *) (p + 0xB0)) += 5.0f;
      *((float *) (p + 0xC8)) += *((float *) (p + 0xB0));
      fn_800067D0(*((signed char *) (player + 0x794)), 0x80000, p + 0xC0, player + 0x190, 0, &output, 0, 0);
      context_6_3 = lbl_803381B0;
      *((Vec *) (context_6_3 + 0x1B00)) = output;
      *((float *) (context_6_3 + 0x1B04)) = (*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x64))) + 50.0f;
      *((float *) (context_6_3 + 0x1B0C)) += -0.0034906587097793818f;
      *((float *) (context_6_3 + 0x1B10)) += -0.005817764438688755f;
      *((float *) (context_6_3 + 0x1B24)) -= 0.6666666865348816f;
      *((float *) ((*((unsigned char **) (p + 0xD8))) + 0x190)) += fn_800E9408(*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x190)), 0.8726646304130554f, 0.0072722053155303f);
      while ((*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x6C))) >= 3.1415927410125732f)
      {
        *((float *) ((*((unsigned char **) (p + 0xD8))) + 0x6C)) -= 6.2831854820251465f;
      }

      while ((*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x6C))) <= (-3.1415927410125732f))
      {
        *((float *) ((*((unsigned char **) (p + 0xD8))) + 0x6C)) += 6.2831854820251465f;
      }

      *((float *) ((*((unsigned char **) (p + 0xD8))) + 0x194)) -= 0.013089969754219055f;
      *((float *) ((*((unsigned char **) (p + 0xD8))) + 0x184)) -= *((float *) (p + 0xB4));
      if ((*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x184))) < 0.0f)
      {
        *((float *) ((*((unsigned char **) (p + 0xD8))) + 0x184)) = 0.0f;
      }
      if ((*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x188))) > 350.0f)
      {
        *((float *) ((*((unsigned char **) (p + 0xD8))) + 0x188)) -= *((float *) (p + 0xB8));
      }
      context_6_4 = lbl_803381B0;
      *((float *) ((*((unsigned char **) (p + 0xD8))) + 0x18C)) += *((float *) (p + 0xBC));
      --(*((short *) (p + 0x9C)));
      *((float *) (camera + 0x18)) = fn_800E91BC(context_6_4 + 0x1AB8, context_6_4 + 0x19E8);
      if ((*((short *) (p + 0x9C))) < 0)
      {
        *((short *) (p + 0x9C)) = 0;
        ++p[0x91];
      }
      break;
    }

    case 7:
    {
      unsigned char *actor7;
      context_7_1 = lbl_803381B0;
      actor7 = *((unsigned char **) (p + 0xD8));
      position = *((Vec *) (actor7 + 0x184));
      fn_800067D0(*((signed char *) (actor7 + 0x794)), 0x80000, &position, actor7 + 0x190, 0, &output, 0, 0);
      context_7_2 = lbl_803381B0;
      *((Vec *) (context_7_2 + 0x1AF4)) = output;
      *((float *) (context_7_2 + 0x1AF8)) += 50.0f;
      *((Vec *) (p + 0xC0)) = *((Vec *) (player + 0x184));
      *((float *) (p + 0xC8)) += *((float *) (p + 0xB0));
      fn_800067D0(*((signed char *) (player + 0x794)), 0x80000, p + 0xC0, player + 0x190, 0, &output, 0, 0);
      context_7_3 = lbl_803381B0;
      *((Vec *) (context_7_3 + 0x1B00)) = output;
      *((float *) (context_7_3 + 0x1B04)) = (*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x64))) + 50.0f;
      *((float *) (camera + 0x18)) = fn_800E91BC(context_7_3 + 0x1AB8, context_7_3 + 0x19E8);
      if ((--(*((short *) (p + 0x9C)))) < 0)
      {
        *((float *) ((*((unsigned char **) (p + 0xD8))) + 0xA4)) = 0.0f;
        fn_800FE8C0(*((unsigned char **) (p + 0xD8)), 1, 8);
        *((short *) (p + 0x9C)) = 80;
        ++p[0x91];
      }
      break;
    }

    case 8:
    {
      --(*((short *) (p + 0x9C)));
      *((float *) ((*((unsigned char **) (p + 0xD8))) + 0x190)) += fn_800E9408(*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x190)), 0.1745329350233078f, 0.0034906587097793818f);
      while ((*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x6C))) >= 3.1415927410125732f)
      {
        *((float *) ((*((unsigned char **) (p + 0xD8))) + 0x6C)) -= 6.2831854820251465f;
      }

      while ((*((float *) ((*((unsigned char **) (p + 0xD8))) + 0x6C))) <= (-3.1415927410125732f))
      {
        *((float *) ((*((unsigned char **) (p + 0xD8))) + 0x6C)) += 6.2831854820251465f;
      }

      if ((*((short *) (p + 0x9C))) < 0)
      {
        p[0x91] = 9;
      }
      break;
    }

    case 9:
    {
      p[0x90] = 6;
      break;
    }

  }

}

void fn_80131AAC(void *event, int which)
{
    typedef struct { float x, y, z; } Position;
    typedef struct { Position p[2]; } Positions;
    extern const Positions lbl_80206A58[];
    extern float fn_8019D704(void);
    extern float fn_8019D6A4(void);
    extern int fn_8019D630(void);
    extern void *fn_800C513C(int, int, float *);
    Positions origins = lbl_80206A58[0];
    Position position;
    unsigned char *effect;
    short i;
    signed char axis;
    float delta;

    for (i = 0; i < 60; i++) {
        position = origins.p[which];
        position.x += fn_8019D704() * 350.0f;
        if (which != 0)
            position.y -= fn_8019D6A4() * 150.0f;
        position.z -= fn_8019D6A4() * 350.0f;
        delta = origins.p[which].x - position.x;
        if ((delta < 0.0f ? -delta : delta) < 200.0f) {
            delta = origins.p[which].z - position.z;
            if ((delta < 0.0f ? -delta : delta) < 200.0f)
                position.y -= fn_8019D6A4() * 100.0f + 200.0f;
        }
        effect = fn_800C513C((fn_8019D630() & 0x829b) | 0x8298, 40, &position.x);
        if (effect) {
            *(unsigned int *)(effect + 0xd0) |= 0x80;
            if (which == 0) {
                *(float *)(effect + 0x74) = 1.5707964f;
                *(float *)(effect + 0x78) = fn_8019D6A4() * 360.0f * 3.1415927f / 180.0f;
            } else {
                *(float *)(effect + 0x74) = fn_8019D6A4() * 360.0f * 3.1415927f / 180.0f;
                *(float *)(effect + 0x78) = fn_8019D6A4() * 360.0f * 3.1415927f / 180.0f;
                *(float *)(effect + 0x7c) = fn_8019D6A4() * 360.0f * 3.1415927f / 180.0f;
            }
            *(float *)(effect + 0x98) = fn_8019D6A4() * 2.0f;
            *(float *)(effect + 0xc4) = 0.99f;
            *(float *)(effect + 0x70) = -fn_8019D6A4() * 0.25f;
            axis = (unsigned int)fn_8019D630() % 3U;
            if (axis == 0)
                *(float *)(effect + 0x80) = ((int)(unsigned char)((unsigned int)fn_8019D630() % 40U) - 20) * 3.1415927f / 180.0f;
            if (axis == 1)
                *(float *)(effect + 0x84) = ((int)(unsigned char)((unsigned int)fn_8019D630() % 40U) - 20) * 3.1415927f / 180.0f;
            if (axis == 2)
                *(float *)(effect + 0x88) = ((int)(unsigned char)((unsigned int)fn_8019D630() % 40U) - 20) * 3.1415927f / 180.0f;
            axis = fn_8019D630() & 1;
            if (axis == 0)
                *(float *)(effect + 0x84) = ((int)(unsigned char)((unsigned int)fn_8019D630() % 40U) - 20) * 3.1415927f / 180.0f;
            if (axis == 1)
                *(float *)(effect + 0x88) = ((int)(unsigned char)((unsigned int)fn_8019D630() % 40U) - 20) * 3.1415927f / 180.0f;
            *(float *)(effect + 0x58) = (int)(unsigned char)((unsigned int)fn_8019D630() % 12U) - 4;
            *(float *)(effect + 0x5c) = -((fn_8019D630() & 1) + 2);
            *(float *)(effect + 0x60) = (int)(unsigned char)((unsigned int)fn_8019D630() % 12U) - 2;
            effect[0xa5] = 1;
        }
    }
}

void fn_80131FA8(void *event)
{
    typedef struct { float x, y, z; } Vec;
    extern const Vec lbl_80206AA8;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void *memset_like();
    extern void fn_800FC5E0(int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    unsigned char *p = event;
    unsigned char *player;
    Vec output;
    Vec position = lbl_80206AA8;
    Vec rotation;
    unsigned char *object = 0;

    memset_like(&rotation, 0, 12);
    player = lbl_802C6280;
    switch (p[0x90]) {
    case 0: {
        unsigned char *context;

        fn_800FC5E0(1);
        *(unsigned int *)(lbl_803381B0 + 0xA70) |= 0x08000000U;
        fn_800FE8D8(player, 6, 0, 0, 0);
        if (player[0x10E4] == 0)
            fn_800F93A4(player, 0x37, 0, 1, 0);
        else
            fn_800F93A4(player, 0, 0, 1, 0);
        fn_80003480();
        fn_800050EC(0, 0, 1);
        position.z = 24500.0f;
        fn_800067D0(0, 0x80000, &position, player + 0x190, 0, &output, 0, 0);
        context = lbl_803381B0;
        *(Vec *)(context + 0x1AF4) = output;
        *(Vec *)(context + 0x1B00) = *(Vec *)(player + 0x19C);
        *(float *)(context + 0x1B04) += 200.0f;
        object = fn_8009F3C4(-1, 0x6B707, 8, 0, 0.0f, 255,
            -300.0f, 0.0f, 24400.0f, 0x100211, 255, 0);
        *(void **)(p + 0xD8) = object;
        if (object)
            object[0x105E] = 0;
        *(short *)(p + 0x9C) = 60;
        p[0x90]++;
        break;
    }
    case 1:
        if (--*(short *)(p + 0x9C) < 0) {
            unsigned char *context;

            fn_800050EC(0, 0, 1);
            position.z = 25250.0f;
            fn_800067D0(0, 0x80000, &position, &rotation, 0, &output, 0, 0);
            context = lbl_803381B0;
            *(Vec *)(context + 0x1AF4) = output;
            *(Vec *)(context + 0x1B00) = *(Vec *)(player + 0x19C);
            *(float *)(context + 0x1B04) += 200.0f;
            object = fn_8009F3C4(-1, 0x6B707, 8, 0, 0.0f, 255,
                -300.0f, 0.0f, 25250.0f, 0x100211, 255, 0);
            *(void **)(p + 0xD8) = object;
            if (object)
                object[0x105E] = 0;
            *(short *)(p + 0x9C) = 60;
            p[0x90]++;
        }
        break;
    case 2:
        if (--*(short *)(p + 0x9C) < 0) {
            *(unsigned int *)(lbl_803381B0 + 0xC5C) |= 0x01000000U;
            fn_8018A744(p, 0);
            p[0x90] = 0;
            fn_8019CF9C(p);
        }
        break;
    }
}

void fn_801322F8(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern const Position lbl_80206ACC[];
    extern const float lbl_80206AD8[], lbl_80206ADC[], lbl_80206AE0[], lbl_80206AE4[], lbl_80206AE8[], lbl_80206AEC[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *memset_like();
    extern void *fn_8009F844(int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8018A634(void *, int);
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8018AC50(void *, void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8009FC80(void);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    Position position = lbl_80206ACC[0];
    Position zero;
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    unsigned char *other;

    memset_like(&zero, 0, 12);
    if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x00100000U) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x00200000U) == 0) {
            switch (p[0x90]) {
            case 0:
                if (*(int *)(lbl_803381B0 + 0xA90) >= 0)
                    break;
                actor = fn_8009F844(0x8F);
                if (!actor)
                    break;
                *(unsigned int *)(player + 0x8C) |= 0x10000U;
                if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x00200000U)
                    *(unsigned int *)(player + 0x8C) &= ~0x1000U;
                fn_8018A344(1, 3);
                fn_8009FEC0(0, 3, 4);
                fn_8009FEC0(0x4C, 3, 4);
                fn_8009FEC0(0x80, 3, 6);
                fn_8009FEC0(0x43, 3, 6);
                fn_8009FEC0(0x8F, 3, 6);
                fn_8009FEC0(0x73, 4, 6);
                fn_8018A634(player, 1);
                {
                    unsigned char *context0 = lbl_803381B0;
                    *(float *)(context0 + 0x1C00) = *(float *)(context0 + 0x1BFC) = lbl_80206AD8[0];
                    *(unsigned int *)(context0 + 0xA78) |= 0x08000000U;
                }
                fn_80003480();
                fn_800050EC(0, 0, 1);
                {
                    unsigned char *context1 = lbl_803381B0;
                    *(Position *)(context1 + 0x1AF4) = *(Position *)(actor + 0x19C);
                    *(Position *)(context1 + 0x1B00) = *(Position *)(actor + 0x19C);
                    *(float *)(context1 + 0x1AF8) = lbl_80206ADC[0];
                    *(float *)(context1 + 0x1B04) = lbl_80206AE0[0];
                    *(float *)(context1 + 0x1B10) = lbl_80206AE4[0];
                    *(unsigned int *)(context1 + 0xA80) |= 0x00C00000U;
                }
                *(short *)(p + 0x9C) = 280;
                ++p[0x90];
                break;
            case 1:
                *(float *)(player + 0x7EC) += lbl_80206AE8[0];
                if (*(float *)(player + 0x188) == *(float *)(player + 0x2D4)) {
                    fn_800F93A4(player, 0, 0, 1, 5);
                    ++p[0x90];
                } else
                    fn_800F93A4(player, 5, 0, 1, 5);
                /* Fall through. */
            case 2:
                if (fn_8018AC50(p, &position, &zero)) {
                    fn_800FE8C0(p, 3, 0);
                    break;
                }
                if (*(short *)(p + 0x9C) <= 219) {
                    unsigned char *context2 = lbl_803381B0;
                    *(unsigned int *)(context2 + 0xA80) &= ~0x00C00000U;
                    if (*(unsigned int *)(context2 + 0xA90) & 0x00200000U) {
                        fn_8009FC80();
                        fn_8009FEC0(0, 3, 4);
                        fn_8009FEC0(0x4C, 3, 4);
                        actor = fn_8009F844(0x80);
                        if (actor) {
                            if (*(float *)(actor + 0x7EC) == lbl_80206AEC[0])
                                fn_8009FEC0(0x80, 3, 6);
                            else
                                fn_8009FEC0(0x80, 3, 4);
                        }
                        fn_8009FEC0(0x43, 3, 6);
                        fn_8009FEC0(0x8F, 3, 6);
                        fn_8009FEC0(0x73, 4, 6);
                    }
                }
                if (--*(short *)(p + 0x9C) < 0)
                    ++p[0x90];
                break;
            case 3:
                fn_8018A744(p, 0);
                *(unsigned int *)(player + 0x8C) &= ~0x10000U;
                *(unsigned int *)(player + 0x8C) |= 0x1000U;
                fn_8009FC80();
                *(Position *)(player + 0x184) = *(Position *)(player + 0x1B4) = position;
                *(float *)(player + 0x2D4) = *(float *)(player + 0x188);
                *(Position *)(player + 0x190) = *(Position *)(player + 0x1D8) = zero;
                actor = fn_8009F844(0x80);
                other = fn_8009F844(0x8F);
                if (actor && other)
                    *(float *)(actor + 0x18C) = *(float *)(actor + 0x68) = *(float *)(other + 0x18C);
                {
                    unsigned char *context3 = lbl_803381B0;
                    *(unsigned int *)(context3 + 0xA90) &= ~0x00200000U;
                    *(unsigned int *)(context3 + 0x114) |= 0x00200000U;
                }
                fn_8019CF9C(p);
                break;
            }
        }
    }
}

void fn_80132760(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_80206AF0[], lbl_80206AF4[], lbl_80206AF8[], lbl_80206AFC[];
    extern const float lbl_80206B00[], lbl_80206B04[], lbl_80206B08[];
    extern void fn_8019CF9C(void *);
    extern void *fn_8009F844(int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8018A634(void *, int);
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8018AC50(void *, void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8009FC80(void);
    extern void fn_8018A744(void *, int);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;

    if (*(unsigned int *)(lbl_803381B0 + 0x114) & 0x80000U) {
        fn_8019CF9C(p);
        return;
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x200000U))
        return;
    switch (p[0x90]) {
    case 0:
        if (*(int *)(lbl_803381B0 + 0xA90) >= 0)
            break;
        actor = fn_8009F844(0x8F);
        if (!actor)
            break;
        *(unsigned int *)(player + 0x8C) |= 0x10000U;
        if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x200000U) {
            *(Position *)(p + 0xB4) = *(Position *)(player + 0x184);
            *(unsigned int *)(player + 0x8C) &= ~0x1000U;
        }
        fn_8018A344(1, 3);
        fn_8009FEC0(0, 3, 4);
        fn_8009FEC0(0x4C, 3, 4);
        fn_8009FEC0(0x80, 3, 6);
        fn_8009FEC0(0x43, 3, 6);
        fn_8009FEC0(0x8F, 3, 6);
        fn_8009FEC0(0x73, 4, 6);
        fn_8018A634(player, 1);
        {
            unsigned char *context = lbl_803381B0;

            *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = lbl_80206AF0[0];
            *(unsigned int *)(context + 0xA78) |= 0x08000000U;
        }
        fn_80003480();
        fn_800050EC(0, 0, 0);
        {
            unsigned char *context = lbl_803381B0;

            *(Position *)(context + 0x1AF4) = *(Position *)(actor + 0x19C);
            *(Position *)(context + 0x1B00) = *(Position *)(actor + 0x19C);
            *(float *)(context + 0x1AF8) = lbl_80206AF4[0];
            *(float *)(context + 0x1B04) = lbl_80206AF8[0];
            *(float *)(context + 0x1B10) = lbl_80206AFC[0];
            *(unsigned int *)(context + 0xA80) |= 0xC00000U;
        }
        *(short *)(p + 0x9C) = 280;
        p[0x90]++;
        *(Position *)(player + 0x60) = *(Position *)(actor + 0x60);
        *(float *)(player + 0x64) += lbl_80206B00[0];
        *(float *)(player + 0x7F0) = lbl_80206B04[0];
        *(Position *)(player + 0x184) = *(Position *)(player + 0x60) =
            *(Position *)(player + 0x25C) = *(Position *)(player + 0x1B4);
        break;
    case 1:
        *(float *)(player + 0x7EC) += lbl_80206B08[0];
        if (*(float *)(player + 0x188) == *(float *)(player + 0x2D4)) {
            *(float *)(player + 0x7F0) = lbl_80206B04[0];
            fn_800F93A4(player, 0, 0, 1, 5);
            p[0x90]++;
        } else {
            fn_800F93A4(player, 5, 0, 1, 5);
        }
        /* Fall through. */
    case 2:
        if (fn_8018AC50(p, 0, 0)) {
            fn_800FE8C0(p, 3, 0);
            break;
        }
        if (*(short *)(p + 0x9C) <= 219) {
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)(context + 0xA80) &= ~0xC00000U;
            if (*(unsigned int *)(context + 0xA90) & 0x200000U) {
                float z = *(float *)(p + 0xBC);
                *(float *)(player + 0x18C) = z;
                *(float *)(player + 0x68) = z;
                *(float *)(player + 0x1BC) = z;
                *(float *)(player + 0x264) = z;
                *(unsigned int *)(player + 0x8C) &= ~0x1000U;
                if (*(unsigned int *)(context + 0xA90) & 0x200000U) {
                    fn_8009FC80();
                    fn_8009FEC0(0, 3, 4);
                    fn_8009FEC0(0x4C, 3, 4);
                    actor = fn_8009F844(0x80);
                    if (actor) {
                        if (*(float *)(actor + 0x7EC) == lbl_80206B04[0])
                            fn_8009FEC0(0x80, 3, 6);
                        else
                            fn_8009FEC0(0x80, 3, 4);
                    }
                    fn_8009FEC0(0x43, 3, 6);
                    fn_8009FEC0(0x8F, 3, 6);
                    fn_8009FEC0(0x73, 4, 6);
                }
            }
        }
        if (--*(short *)(p + 0x9C) < 0)
            p[0x90]++;
        break;
    case 3:
        fn_8018A744(p, 0);
        *(unsigned int *)(player + 0x8C) &= ~0x10000U;
        *(unsigned int *)(player + 0x8C) |= 0x1000U;
        fn_8009FC80();
        {
            unsigned char *context = lbl_803381B0;

            *(unsigned int *)(context + 0xA90) &= ~0x200000U;
            *(unsigned int *)(context + 0x114) |= 0x80000U;
        }
        fn_8019CF9C(p);
        break;
    }
}

extern void (*lbl_8023C180[])(void *event);

void fn_80132BD0(void *event)
{
    lbl_8023C180[((unsigned char *)event)[0x90]](event);
}

void fn_80132C08(void *event)
{
    ((unsigned char *)event)[0x90] = 1;
}

void fn_80132C14(void *event) {
}

extern int fn_8018F640(void *event, int flag, int mode, int variant, int final_flag, float x, float y, float z);

void fn_80132C18(void *event)
{
    fn_8018F640(event, 3, 0, -1, 1, 0.0f, 9750.0f, 3.1415927f);
}

void fn_80132C60(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F844(int kind);
    extern void fn_8019CF9C(void *event);
    extern void fn_8019284C(unsigned char *actor, float *position);
    unsigned char *actor;
    float position[3];

    if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x800000U) {
        actor = fn_8009F844(0x89);
        if (actor) {
            if (*(unsigned int *)(actor + 0xA14) & 0x02000000U) {
                *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x8000U;
                fn_8019CF9C(event);
            } else if (*(unsigned int *)(actor + 0xA14) & 0x01000000U) {
                position[0] = *(float *)(actor + 0x184) + 0.0f;
                position[1] = *(float *)(actor + 0x188) + 100.0f;
                position[2] = *(float *)(actor + 0x18C) + 0.0f;
                fn_8019284C(event, position);
            }
        }
    } else {
        *(float *)((unsigned char *)event + 0xA4) = 0.0f;
    }
}

void fn_80132D28(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F8A4(int kind, int variant);
    extern void fn_8019284C(unsigned char *actor, float *position);
    unsigned char *actor;
    float position[3];

    if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x10000U) {
        actor = fn_8009F8A4(0x8A, 3);
        if (actor) {
            position[0] = *(float *)(actor + 0x184) + 0.0f;
            position[1] = *(float *)(actor + 0x188) + 50.0f;
            position[2] = *(float *)(actor + 0x18C) + 0.0f;
            fn_8019284C(event, position);
        }
    } else {
        *(float *)((unsigned char *)event + 0xA4) = 0.0f;
    }
}

extern void (*lbl_8023D5B8[])(void *event);

void fn_80132DC4(void *event)
{
    lbl_8023D5B8[((unsigned char *)event)[0x90]](event);
}

void fn_80132DFC(void *event)
{
    extern unsigned char lbl_8023D450[];
    extern unsigned char lbl_8023D368[];
    extern void (*lbl_8023D5AC[])(void *, int, void *, void *, int);

    lbl_8023D5AC[lbl_8023D450[0xA]](event, 0, lbl_8023D450, lbl_8023D368, 0);
    ((unsigned char *)event)[0x90] = 1;
}

void fn_80132E60(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8023D450[];
    extern unsigned char lbl_8023D368[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    unsigned char *context;

    fn_8018D1FC(event, 29, lbl_8023D450, lbl_8023D368, 0);
    context = lbl_803381B0;
    if (*(signed char *)(context + 0xF1) <= 1) {
        if (*(unsigned int *)(context + 0x144) & 0x40000000U) {
            *(unsigned int *)((unsigned char *)event + 0xD4) |= 0x01000000U;
        }
    } else {
        if (*(unsigned int *)(context + 0x144) & 0x40000000U) {
            *(unsigned int *)((unsigned char *)event + 0xD4) |= 0x200U;
        }
    }
}

extern void (*lbl_8023D62C[])(void *event);

void fn_80132EE8(void *event) {
    lbl_8023D62C[((unsigned char *)event)[0x90]](event);
}

void fn_80132F20(void* event)
{
    ((unsigned char*)event)[0x90] = 1;
}

void fn_80132F2C(void *event)
{
    extern unsigned char lbl_8023D620[];
    extern unsigned char lbl_8023D618[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_8023D620, lbl_8023D618, 1);
}

void fn_80132F64(void *event)
{
    extern void (*lbl_8023D634[])(void *event);
    lbl_8023D634[((unsigned char *)event)[0x90]](event);
}

void fn_80132F9C(void *event)
{
    ((unsigned char *)event)[0x90] = 1;
}

void fn_80132FA8(void *event)
{
    typedef struct { unsigned int words[11]; } SpawnDescriptor;
    extern const SpawnDescriptor lbl_80206B28;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_80206B54[], lbl_80206B58[], lbl_80206B5C[];
    extern const float lbl_80206B60[], lbl_80206B64[], lbl_80206B68[], lbl_80206B6C[];
    extern void *fn_8009F350(void *descriptor);
    extern void fn_800D75D4(int group);
    extern void fn_8018B180(unsigned int mask, int enabled);
    extern void fn_80003480(void);
    extern void fn_80005108(int, int);
    SpawnDescriptor descriptor = lbl_80206B28;
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *context = lbl_803381B0;
    float delta = *(float *)(context + 0x52484);
    unsigned char *actor = *(unsigned char **)(context + 0xC78);
    short count = 0;

    if (*(float *)(player + 0x18C) <= lbl_80206B54[0] &&
        !(*(unsigned int *)(context + 0xA70) & 0x08000000U)) {
        *(float *)(p + 0xA4) -= delta;
        if (*(float *)(p + 0xA4) < lbl_80206B58[0]) {
            if (*(unsigned int *)(context + 0xAB0) & 0x40000000U) {
                while (actor) {
                    if (actor[0x94] == 0x1B)
                        count++;
                    actor = *(unsigned char **)(actor + 0x784);
                }
                if (count <= 4)
                    fn_8009F350(&descriptor);
            }
            *(float *)(p + 0xA4) = lbl_80206B5C[0];
        }
    }
    if (*(float *)(player + 0x18C) >= lbl_80206B60[0] &&
        *(float *)(player + 0x18C) <= lbl_80206B64[0])
        *(unsigned int *)(lbl_803381B0 + 0xA78) |= 0x00400000U;
    else
        *(unsigned int *)(lbl_803381B0 + 0xA78) &= ~0x00400000U;
    if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x20000000U)
        *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x02000000U;
    if (*(int *)(lbl_803381B0 + 0xC58) < 0 &&
        (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x00200000U))
        fn_800D75D4(13);
    if ((*(unsigned int *)(lbl_803381B0 + 0xC58) & 0x20000000U) &&
        (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x04000000U))
        fn_800D75D4(13);
    if ((*(unsigned int *)(lbl_803381B0 + 0xC58) & 0x10000000U) &&
        (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x10000000U))
        fn_800D75D4(13);
    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x10000000U)
        fn_8018B180(1, 1);
    if (*(int *)(lbl_803381B0 + 0x144) < 0)
        fn_8018B180(0x100, 1);
    if ((*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x00040000U) &&
        !(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000U)) {
        unsigned char *camera = lbl_803381B0;
        *(float *)(camera + 0x1AF8) = lbl_80206B68[0];
        *(float *)(camera + 0x1B30) = lbl_80206B6C[0];
        *(float *)(camera + 0x1B04) = lbl_80206B68[0];
        *(float *)(camera + 0x1B2C) = lbl_80206B6C[0];
        p[0x93] = 1;
        *(unsigned int *)(lbl_803381B0 + 0xA78) |= 0x00800000U;
    } else if (p[0x93]) {
        *(unsigned int *)(lbl_803381B0 + 0xA78) &= ~0x00800000U;
        fn_80003480();
        fn_80005108(0, 1);
        p[0x93] = 0;
    }
}

void fn_8013328C(void *event)
{
    extern void (*lbl_8023D63C[])(void *event);
    lbl_8023D63C[((unsigned char *)event)[0x90]](event);
}

void fn_801332C4(void *event)
{
    ((unsigned char *)event)[0x90] = 1;
}

void fn_801332D0(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8018A344(int, int);
    extern int fn_80005378(int, int, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_8009F844(int);
    extern void fn_80003568(void);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8009F65C(int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800A00E0(int, int, int, int, int);
    extern void fn_8018A744(void *, int);
    extern void *fn_800F49B4(int);
    extern int fn_8018A114(float *, int);
    extern void fn_80133ACC(void *);
    extern void fn_8019C7CC(void *);
    extern void fn_80005108(int, int);
    extern void fn_80133944(void *);
    extern const float lbl_80206B70[], lbl_80206B74[], lbl_80206B78[], lbl_80206B7C[];
    extern const float lbl_80206B80[], lbl_80206B84[], lbl_80206B88[], lbl_80206B8C[];
    extern const float lbl_80206B90[], lbl_80206B94[], lbl_80206B98[], lbl_80206B9C[];
    extern const float lbl_80206BA0[], lbl_80206BA4[], lbl_80206BA8[];
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    unsigned char *object;
    unsigned char *context = lbl_803381B0;
    unsigned char *node = *(unsigned char **)(context + 0xC78);

    switch (p[0x91]) {
    case 0:
        do {
            fn_8018A344(1, 0);
            *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x1000U;
            fn_80005378(2, 30, lbl_80206B70[0]);
            *(unsigned int *)(lbl_803381B0 + 0x114) |= 0x8000U;
            player[0x90] = 6;
            fn_800F93A4(player, 0, 0, 1, 5);
        } while (0);
        actor = fn_8009F844(0x97);
        if (actor) {
            *(unsigned int *)(actor + 0x7A8) |= 0x80000000U;
            fn_80003568();
        }
        if (!fn_8009F844(0x1D))
            fn_8009F3C4(-1, 0x1036B707, 0x1D, 0, lbl_80206B74[0], 0,
                        lbl_80206B74[0], lbl_80206B78[0], lbl_80206B7C[0], 0x202, 255, 0);
        fn_8009F65C(1);
        ++p[0x91];
        break;
    case 1:
        actor = fn_8009F844(0x1D);
        if (actor) {
            fn_800F47C8(-1, 0x40003, 0x74, 0, lbl_80206B80[0], 0,
                        lbl_80206B74[0], *(float *)(actor + 0x188), *(float *)(actor + 0x18C), 0x202, 0);
            *(float *)(actor + 0x18C) = lbl_80206B84[0];
            ++p[0x91];
        }
        break;
    case 2:
        if (fn_8009F844(0x1D))
            ++p[0x91];
        break;
    case 3:
        actor = fn_8009F844(0x1D);
        if (actor) {
            *(float *)(p + 0xA4) -= lbl_80206B88[0];
            *(float *)(actor + 0x270) = *(float *)(p + 0xA4);
            if (*(float *)(actor + 0x270) < lbl_80206B8C[0])
                *(float *)(actor + 0x270) = lbl_80206B8C[0];
            fn_80003480();
            {
                unsigned char *camera = lbl_803381B0;
                *(float *)(camera + 0x1AF4) += *(float *)(player + 0x19C);
                *(float *)(camera + 0x1AF8) += *(float *)(actor + 0x1A0) - lbl_80206B90[0];
                *(float *)(camera + 0x1AFC) += *(float *)(player + 0x1A4);
                *(float *)(camera + 0x1B00) += *(float *)(player + 0x19C);
                *(float *)(camera + 0x1B04) += *(float *)(actor + 0x1A0) - lbl_80206B90[0];
                *(float *)(camera + 0x1B08) += *(float *)(player + 0x1A4);
            }
            fn_800050EC(0, 0, 1);
            while (node) {
                if (node[0x94] == 0 && node[0x90] != 6) {
                    fn_800FE8C0(node, 6, 0);
                    fn_800E348C(node, 0, 0, 1, 10);
                }
                node = *(unsigned char **)(node + 0x784);
            }
            if (*(float *)(player + 0x18C) - *(float *)(actor + 0x18C) < lbl_80206B94[0]) {
                *(short *)(p + 0x9C) = 0;
                actor = fn_8009F844(0x1D);
                *(unsigned int *)(actor + 0x8C) |= 0x200000U;
                fn_800A00E0(0, 1, 0, 0, 0);
                fn_8018A744(p, 0);
                ++p[0x91];
            }
        }
        break;
    case 4:
        actor = fn_8009F844(0x1D);
        object = fn_800F49B4(0x74);
        if (actor && object) {
            *(unsigned int *)(actor + 0x8C) &= ~0x1000U;
            *(Position *)(object + 0x184) = *(Position *)(actor + 0x184);
            *(float *)(object + 0x194) = lbl_80206B80[0];
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x4000000U) {
            fn_8009F65C(1);
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x10000000U;
            ++p[0x91];
            fn_800A00E0(0, 1, 24, 0, 0);
        }
        break;
    case 5:
        actor = fn_8009F844(0x1D);
        if (*(float *)(actor + 0x18C) > lbl_80206B98[0]) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x10000000U;
            actor[0x90] = 3;
            *(short *)(p + 0x9C) = 80;
            ++p[0x91];
        } else {
            if (fn_8018A114((float *)(actor + 0x19C), 5))
                *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x10000000U;
            else
                *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x10000000U;
            fn_80003480();
            {
                unsigned char *camera = lbl_803381B0;
                *(float *)(camera + 0x1AF4) += *(float *)(actor + 0x19C);
                *(float *)(camera + 0x1AF8) += *(float *)(actor + 0x1A0) - lbl_80206B90[0];
                *(float *)(camera + 0x1AFC) += *(float *)(actor + 0x1A4);
                *(float *)(camera + 0x1B00) += *(float *)(actor + 0x19C);
                *(float *)(camera + 0x1B04) += *(float *)(actor + 0x1A0) - lbl_80206B90[0];
                *(float *)(camera + 0x1B08) += *(float *)(actor + 0x1A4);
                *(float *)(camera + 0x1B24) = lbl_80206B9C[0];
            }
            fn_800050EC(0, 0, 1);
        }
        while (node) {
            if (node[0x94] == 0) {
                float distance = *(float *)(actor + 0x18C) - *(float *)(player + 0x18C);
                if ((distance < lbl_80206B74[0] ? -distance : distance) < lbl_80206BA0[0])
                    *(unsigned int *)(node + 0x8C) &= ~2U;
            }
            node = *(unsigned char **)(node + 0x784);
        }
        break;
    case 6:
        fn_80133ACC(p);
        fn_8019C7CC(fn_800F49B4(0x3D));
        ++p[0x91];
        break;
    case 7:
        if (--*(short *)(p + 0x9C) < 0) {
            *(unsigned int *)(context + 0xA8C) &= ~0x2000000U;
            fn_80005108(0, 1);
            {
                unsigned char *flags = lbl_803381B0;
                *(unsigned int *)(flags + 0xA80) &= ~0x10000000U;
                *(unsigned int *)(flags + 0x114) &= ~0x8000U;
            }
            fn_8018A744(p, 0);
            fn_8019C7CC(fn_800F49B4(0x74));
            fn_800F47C8(-1, 0x40003, 0x5A, 0, lbl_80206BA4[0], 0,
                        lbl_80206B74[0], lbl_80206B74[0], lbl_80206BA8[0], 0, 0);
            *(unsigned int *)(p + 0x8C) = 0;
            ++p[0x91];
        }
        break;
    }
    if ((unsigned int)(p[0x91] - 5) <= 2)
        fn_80133944(p);
}

void fn_80133944(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern const float lbl_80206BAC[], lbl_80206BB0[], lbl_80206BB4[];
    extern const float lbl_80206BB8[], lbl_80206BBC[], lbl_80206BC0[];
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;

    player[0x90] = 6;
    switch (p[0x92]) {
    case 0: {
        unsigned char *context;
        fn_8018A344(1, 0);
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xA98) |= 0x1000U;
        *(unsigned int *)(context + 0xA8C) |= 0x02000000U;
        *(float *)(player + 0x7EC) = lbl_80206BAC[0];
        *(unsigned int *)(player + 0x7E8) = 0x80000000U;
        fn_800F93A4(player, 4, 0, 0x80000010U, 0);
        ++p[0x92];
        break;
    }
    case 1:
        *(float *)(player + 0x18C) += lbl_80206BB0[0];
        if (*(float *)(player + 0x7EC) < lbl_80206BB4[0]) {
            fn_800F93A4(player, 5, 0, 0x80000010U, 0);
            ++p[0x92];
        }
        break;
    case 2:
        *(float *)(player + 0x18C) += lbl_80206BB0[0];
        if (*(int *)(player + 0x7E8) == 0) {
            fn_800F93A4(player, 0, 0, 1, 5);
            *(float *)(player + 0x18C) = lbl_80206BB8[0];
            ++p[0x92];
        }
        break;
    }
    if (p[0x92] <= 2) {
        *(float *)(player + 0x7EC) += lbl_80206BBC[0];
        *(float *)(player + 0x68) += lbl_80206BC0[0];
    }
}

void fn_80133ACC(void *event)
{
    extern void *fn_800F49B4(int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    extern float fn_8019D704(void);
    extern int fn_8019D630(void);
    unsigned char *actor;
    unsigned char *effect;
    float position[3];
    short i;
    register int direction asm("r28");

    actor = fn_800F49B4(0x3D);
    if (!actor) {
        actor = fn_800F47C8(-1, 0x47, 0x3D, 0, 0.0f, 0,
            4149.39990234375f, -1133.93994140625f, 7076.35791015625f, 0x242, 0);
        if (!actor)
            return;
    }
    fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8C) & 0x80000,
        actor + 0x60, actor + 0x6C, 0, position, 0, 0);

    i = 0;
    while (i <= 4) {
        direction = 1;
        asm("" : : "r"(direction));
        do {
            effect = fn_800C513C(i + 0x227, 2, position);
            if (effect) {
                *(float *)(effect + 0xC4) = 0.97f;
                *(float *)(effect + 0x70) = -1.3f;
                *(float *)(effect + 0x88) = (float)(i + 3) * 360.0f * 0.000244140625f * fn_8019D704();
                *(float *)(effect + 0x5C) = 20.0f - (float)(i * direction * (fn_8019D630() & 5));
                *(float *)(effect + 0x58) = fn_8019D704() * (float)i * (float)direction;
                *(float *)(effect + 0x60) = fn_8019D704() * (float)i * 10.0f;
                *(float *)(effect + 0x98) = 3.0f;
            }
            i++;
        } while (i <= 4);
    }

    {
        int direction2;

        i = 0;
        position[0] += 350.0f;
        while (i <= 4) {
            effect = fn_800C513C(i + 0x227, 2, position);
            if (effect) {
                *(float *)(effect + 0xC4) = 0.97f;
                *(float *)(effect + 0x70) = -1.3f;
                *(float *)(effect + 0x88) = (float)(i + 3) * 360.0f * 0.000244140625f * fn_8019D704();
                /* ProDG hoists the constant direction out of this loop. */
                asm("li %0,1" : "=r"(direction2));
                *(float *)(effect + 0x5C) = 20.0f - (float)(i * direction2 * (fn_8019D630() & 5));
                *(float *)(effect + 0x58) = fn_8019D704() * (float)i * (float)direction2;
                *(float *)(effect + 0x60) = fn_8019D704() * (float)(5 - i) * 10.0f;
                *(float *)(effect + 0x98) = 3.0f;
            }
            i++;
        }
    }

    {
        register float offset_x asm("fr0") = position[0];
        offset_x -= 350.0f;
        offset_x -= 350.0f;
        asm("" : "+f"(offset_x));
        asm("" : "+m"(position[0]) : "f"(offset_x));

        i = 0;
        while (i <= 4) {
            direction = 1;
            asm("" : : "r"(direction));
            position[0] = offset_x;
            do {
                effect = fn_800C513C(i + 0x227, 2, position);
                if (effect) {
                    *(float *)(effect + 0xC4) = 0.97f;
                    *(float *)(effect + 0x70) = -1.3f;
                    *(float *)(effect + 0x88) = (float)(i + 3) * 360.0f * 0.000244140625f * fn_8019D704();
                    *(float *)(effect + 0x5C) = 20.0f - (float)(i * direction * (fn_8019D630() & 5));
                    *(float *)(effect + 0x58) = fn_8019D704() * (float)(5 - i) * (float)direction;
                    *(float *)(effect + 0x60) = fn_8019D704() * (float)i * 10.0f;
                    *(float *)(effect + 0x98) = 3.0f;
                }
                i++;
            } while (i <= 4);
        }
    }
}

extern void (*lbl_8023D644[])(void *event);

void fn_80133FBC(void *event)
{
    lbl_8023D644[((unsigned char *)event)[0x90]](event);
}

void fn_80133FF4(void *event)
{
    extern int fn_8019D630(void);
    extern short lbl_8030BAB0[];
    extern short lbl_8030BAC8[];
    short *a = lbl_8030BAB0;
    short *b = lbl_8030BAC8;
    short i, j;

    for (i = 0; i <= 3; i++) {
        for (j = 0; j <= 2; j++) {
            *(short *)((unsigned char *)a + (j * 6 + i * 2)) = (fn_8019D630() & 0x28) + 0x28;
            *(short *)((unsigned char *)b + (j * 6 + i * 2)) = (fn_8019D630() & 0x28) + 0x28;
        }
    }
    ((unsigned char *)event)[0x90] = 1;
}

void fn_80134088(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_8019CAC0(void *);
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned char *record;
    unsigned char *position;
    unsigned char *effect;

    if (*(unsigned int *)(context + 0xA70) & 0x08000000U)
        return;
    for (record = *(unsigned char **)(context + 0xC);
         record < *(unsigned char **)(lbl_803381B0 + 0xC) + *(int *)(lbl_803381B0 + 0x40) * 0x7C8;
         record += 0x7C8) {
        position = record + 0x60;
        if (*(unsigned short *)(position + 0x758) == 0x75 ||
            *(unsigned short *)(position + 0x758) == 0x80 ||
            *(unsigned short *)(position + 0x758) == 0x10E ||
            *(unsigned short *)(position + 0x758) == 0x10F ||
            *(unsigned short *)(position + 0x758) == 0x110) {
            if (func_801B5900(fn_800E90A4((float *)position, (float *)(player + 0x19C))) < 1500.0f) {
                if (*(void **)(position + 0x764) == 0) {
                    effect = fn_800C513C(0x200, 0, (float *)position);
                    if (effect) {
                        fn_800EA618(effect + 0x258, record, -1);
                        effect[0x24E] = 4;
                        *(float *)(effect + 0x234) = 155.0f;
                        *(unsigned int *)(effect + 0xD0) |= 0x00100000U;
                        *(float *)(effect + 0x98) = 1.4375f;
                        *(void **)(position + 0x764) = effect;
                    }
                }
            } else {
                if (*(void **)(position + 0x764)) {
                    fn_8019CAC0(*(void **)(position + 0x764));
                    *(void **)(position + 0x764) = 0;
                }
            }
        }
        if (*(unsigned short *)(position + 0x758) == 0x65) {
            if (func_801B5900(fn_800E90A4((float *)position, (float *)(player + 0x19C))) < 1500.0f) {
                if (*(void **)(position + 0x764) == 0) {
                    effect = fn_800C513C(0x202, 0, (float *)position);
                    if (effect) {
                        fn_800EA618(effect + 0x258, record, -1);
                        effect[0x24E] = 4;
                        *(float *)(effect + 0x234) = 400.0f;
                        *(unsigned int *)(effect + 0xD0) |= 0x00100000U;
                        *(float *)(effect + 0x98) = 2.338983f;
                        *(void **)(position + 0x764) = effect;
                    }
                }
            } else {
                if (*(void **)(position + 0x764)) {
                    fn_8019CAC0(*(void **)(position + 0x764));
                    *(void **)(position + 0x764) = 0;
                }
            }
        }
    }
}

void fn_80134294(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *event);
    extern void (*lbl_8023D64C[])(void *event);

    if (*(signed char *)(lbl_803381B0 + 0xAF4) > 0) {
        fn_8019CF9C(event);
    } else {
        lbl_8023D64C[((unsigned char *)event)[0x90]](event);
    }
}

void fn_801342E8(void *event) {
    ((unsigned char *)event)[0x90] = 1;
}

void fn_801342F4(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_801343AC(void *event);
    extern void fn_80134770(void *event);
    extern void fn_801347CC(void *event);
    extern void fn_8018A744(void *event, int flags);
    extern void fn_8019CF9C(void *event);
    unsigned char *p = event;
    unsigned char *context;

    switch (p[0x91]) {
    case 0:
        p[0x91]++;
        fn_8018A344(3, 0);
        break;
    case 1:
        fn_801343AC(event);
        fn_80134770(event);
        fn_801347CC(event);
        break;
    case 2:
        fn_8018A744(event, 0);
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xC5C) |= 0x80000000U;
        *(unsigned int *)(context + 0x114) |= 0x1000U;
        fn_8019CF9C(event);
        break;
    }
}

void fn_801343AC(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F844(int kind);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800050EC(int, int, int);
    unsigned char *p = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;

    *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = 0.5f;
    *(unsigned int *)(context + 0xA78) |= 0x08000000U;
    switch (p[0xCE]) {
    case 0:
        break;
    case 1: {
        unsigned char *context2;
        if (--*(short *)(p + 0x9C) < 0) {
            actor = fn_8009F844(0x1D);
            if (actor) {
                fn_800E28FC(0x14000000, 255, 0, 10, 0);
                fn_800050EC(0, 0, 0);
                context2 = lbl_803381B0;
                *(float *)(context2 + 0x1AF4) = *(float *)(actor + 0x19C) + 0.0f;
                *(float *)(context2 + 0x1AF8) = *(float *)(actor + 0x1A0) + 200.0f - 200.0f;
                *(float *)(context2 + 0x1AFC) = *(float *)(actor + 0x1A4) + 0.0f;
                *(float *)(context2 + 0x1B00) = *(float *)(player + 0x19C) + 0.0f + 400.0f;
                *(float *)(context2 + 0x1B04) = *(float *)(player + 0x1A0) + 200.0f;
                *(float *)(context2 + 0x1B08) = *(float *)(player + 0x1A4) + 0.0f;
                p[0xCE]++;
            }
        }
        break;
    }
    case 2: {
        unsigned char *context3;
        if (*(short *)(p + 0xA0) > 60) {
            actor = fn_8009F844(0x1D);
            if (actor) {
                *(float *)(lbl_803381B0 + 0x1C00) = 0.2f;
                fn_800050EC(0, 0, 1);
                context3 = lbl_803381B0;
                *(float *)(context3 + 0x1AF4) = *(float *)(actor + 0x19C) + 0.0f;
                *(float *)(context3 + 0x1AF8) = *(float *)(actor + 0x1A0) + 200.0f - 200.0f;
                *(float *)(context3 + 0x1AFC) = *(float *)(actor + 0x1A4) + 0.0f;
                *(float *)(context3 + 0x1B00) = *(float *)(player + 0x19C) + 0.0f + 400.0f;
                *(float *)(context3 + 0x1B04) = *(float *)(player + 0x1A0) + 200.0f - (short)(*(short *)(p + 0xA2) / 3);
                *(float *)(context3 + 0x1B08) = *(float *)(player + 0x1A4) + 0.0f - *(short *)(p + 0xA2);
                *(short *)(p + 0xA2) += 2;
            }
        }
        break;
    }
    case 3: {
        unsigned char *context4;
        actor = fn_8009F844(0x1D);
        if (actor) {
            context4 = lbl_803381B0;
            *(float *)(context4 + 0x1C00) = 1.0f;
            *(float *)(context4 + 0x1AF4) = *(float *)(actor + 0x19C) + 0.0f;
            *(float *)(context4 + 0x1AF8) = *(float *)(actor + 0x1A0) + 200.0f + 200.0f;
            *(float *)(context4 + 0x1AFC) = *(float *)(actor + 0x1A4) + 0.0f;
            p[0xCE]++;
        }
        break;
    }
    case 4: {
        unsigned char *context5;
        actor = fn_8009F844(9);
        if (actor) {
            fn_800050EC(0, 0, 1);
            context5 = lbl_803381B0;
            *(float *)(context5 + 0x1C00) = 1.0f;
            *(float *)(context5 + 0x1AF4) = *(float *)(actor + 0x19C) + 0.0f;
            *(float *)(context5 + 0x1AF8) = *(float *)(actor + 0x1A0) + 200.0f;
            *(float *)(context5 + 0x1AFC) = *(float *)(actor + 0x1A4) + 0.0f;
        }
        break;
    }
    case 5: {
        actor = *(unsigned char **)(context + 0xC78);
        while (actor) {
            unsigned char *camera;
            /* Preserve the camera pointer copy independently of context. */
            __builtin_memcpy(&camera, &context, sizeof(camera));
            if ((*(unsigned int *)(actor + 0x94) & 0xFFFF0000U) == 0x09010000U) {
                *(float *)(camera + 0x1AF4) = *(float *)(actor + 0x19C) + 0.0f;
                *(float *)(camera + 0x1AF8) = *(float *)(actor + 0x1A0) + 200.0f;
                *(float *)(camera + 0x1AFC) = *(float *)(actor + 0x1A4) + 0.0f;
                *(float *)(camera + 0x1B00) = *(float *)(player + 0x19C) + 0.0f + 200.0f;
                *(float *)(camera + 0x1B04) = *(float *)(player + 0x1A0) + 200.0f;
                *(float *)(camera + 0x1B08) = *(float *)(player + 0x1A4) + 0.0f;
            }
            actor = *(unsigned char **)(actor + 0x784);
        }
        break;
    }
    }
}

void fn_80134770(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);

    unsigned char *entity = lbl_802C6280;

    if (((unsigned char *)event)[0xCD] == 0) {
        fn_800F93A4(entity, 0, 0, 1, 5);
        ((unsigned char *)event)[0xCD]++;
    }
}

void fn_801347CC(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_8009F844(int kind);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned char *p = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(context + 0xC78);

    switch (p[0x92]) {
    case 0:
        if (fn_8009F3C4(-1, 0x36B707, 0x1D, 0, 0.0f, 0,
                0.0f, 1000.0f, 7620.0f, 0x202, 255, 0)) {
            while (actor) {
                if (actor[0x94] == 0x1B &&
                    *(float *)(actor + 0x188) != *(float *)(actor + 0x2D4))
                    *(unsigned int *)(actor + 0x7A8) |= 0x80000000U;
                actor = *(unsigned char **)(actor + 0x784);
            }
            fn_800E28FC(0x14000000, 0, 255, 11, 0);
            *(short *)(p + 0x9C) = 10;
            p[0xCE]++;
            *(short *)(p + 0xA0) = 180;
            p[0x92]++;
        }
        break;
    case 1: {
        unsigned char *spawned = fn_8009F844(0x1D);
        if (spawned && *(float *)(spawned + 0x64) ==
                *(float *)(spawned + 0x2D4) + 160.0f) {
            *(short *)(p + 0xA0) = 60;
            p[0x92]++;
            p[0xCE]++;
        }
        break;
    }
    case 2: {
        unsigned char *spawned;
        if (--*(short *)(p + 0xA0) < 0) {
            spawned = fn_8009F3C4(-1, 0x6A707, 9, 0, 3.1415927f, 0,
                0.0f, 700.0f, 7850.0f, 0x100201, 255, 0);
            if (spawned) {
                *(short *)(p + 0x9E) = *(short *)(spawned + 0x98);
                *(short *)(p + 0xA0) = 80;
                p[0x92]++;
            }
        }
        break;
    }
    case 3: {
        typedef struct {
            unsigned char before_flags[0x8C];
            unsigned int flags;
            unsigned char tail[0x1270 - 0x90];
        } ActorRecord;
        if (--*(short *)(p + 0xA0) < 0) {
            (*(ActorRecord **)(context + 4))[*(short *)(p + 0x9E)].flags |= 0x1000;
            fn_8009F3C4(-1, 0x6B707, 9, 1, 3.1415927f, 0,
                0.0f, 400.0f, 6650.0f, 0x100201, 255, 0);
            *(short *)(p + 0xA0) = 80;
            p[0x92]++;
            p[0xCE]++;
        }
        break;
    }
    case 4:
        if (--*(short *)(p + 0xA0) < 0)
            p[0x91]++;
        break;
    }
}

void fn_80134A98(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8023D654[])(void *event);

    if (*(unsigned int *)(lbl_803381B0 + 0x114) & 0x2000U) {
        ((unsigned char *)event)[0x90] = 2;
    }
    lbl_8023D654[((unsigned char *)event)[0x90]](event);
}

void fn_80134AE8(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E28FC(int flags, unsigned int start, unsigned int end, unsigned int duration, unsigned int depth);
    extern void fn_8018A344(int, int);
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    unsigned char *entity = lbl_802C6280;

    fn_800E28FC(0x14000000, 255, 0, 120, 0);
    fn_8018A344(1, 0);
    *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x1000U;
    fn_800F93A4(entity, 2, 0, 1, 5);
    *(short *)((unsigned char *)event + 0x9C) = 100;
    ((unsigned char *)event)[0x90] = 1;
}

void fn_80134B74(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void fn_80134C38(void *event);
    extern void fn_8018A744(void *event, int flags);
    extern void *memset_like();
    unsigned char *p = event;
    unsigned char *entity = lbl_802C6280;
    unsigned int saved;

    switch (p[0x91]) {
    case 0:
        p[0x91]++;
        break;
    case 1:
        fn_80134C38(event);
        break;
    case 2:
        *(unsigned int *)(entity + 0x8C) |= 0x1000U;
        *(unsigned int *)(lbl_803381B0 + 0x114) |= 0x2000U;
        fn_8018A744(event, 0);
        saved = *(unsigned int *)(p + 0x200);
        memset_like(event, 0, 0x208);
        p[0x90] = 2;
        *(unsigned int *)(p + 0x200) = saved;
        *(unsigned int *)(p + 0x8C) = 3;
        break;
    }
}

void fn_80134C38(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_80206C60[], lbl_80206C64[], lbl_80206C68[], lbl_80206C6C[];
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    unsigned char *p = event;
    unsigned char *entity = lbl_802C6280;
    unsigned char *context;

    switch (p[0xCE]) {
    case 0:
        context = lbl_803381B0;
        *(float *)(context + 0x1C00) = lbl_80206C60[0];
        *(unsigned int *)(context + 0xA78) |= 0x08000000U;
        *(float *)(entity + 0x18C) = lbl_80206C64[0];
        *(unsigned int *)(entity + 0x8C) &= ~0x1000U;
        fn_800F93A4(entity, 2, 0, 1, 5);
        p[0xCE]++;
        break;
    case 1:
        *(float *)(entity + 0x18C) += lbl_80206C68[0];
        --*(short *)(p + 0x9C);
        if (*(float *)(entity + 0x18C) > lbl_80206C6C[0] || *(short *)(p + 0x9C) < 0) {
            p[0xCE]++;
            p[0x91]++;
        }
        break;
    }
}

void fn_80134D34(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_80134E14(void *event);
    extern void fn_8018A744(void *event, int flags);
    unsigned char *p = event;

    switch (p[0x91]) {
    case 0:
        if (*(int *)(lbl_803381B0 + 0xAB0) < 0) {
            p[0x91]++;
            fn_8018A344(1, 0);
            *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x1000U;
        }
        break;
    case 1:
        fn_80134E14(event);
        break;
    case 2:
        fn_8018A744(event, 0);
        lbl_803381B0[0xC97] = 1;
        lbl_803381B0[0x159] = lbl_803381B0[0xC8D] + 1;
        lbl_803381B0[0x158] = 0;
        *(unsigned int *)(p + 0x8C) = 0;
        p[0x91]++;
        break;
    }
}

void fn_80134E14(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    extern int fn_800E28FC(int flags, unsigned int start, unsigned int end, unsigned int duration, unsigned int depth);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern const float lbl_80206C70[], lbl_80206C74[], lbl_80206C78[], lbl_80206C7C[];
    extern const float lbl_80206C80[], lbl_80206C84[], lbl_80206C88[], lbl_80206C8C[];
    unsigned char *p = event;
    unsigned char *entity = lbl_802C6280;

    switch (p[0xCE]) {
    case 0:
        fn_800F93A4(entity, 2, 0, 1, 5);
        fn_800E28FC(0x04000000, 0, 255, 45, 0);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_80206C70[0], lbl_80206C74[0], lbl_80206C78[0],
                    lbl_80206C7C[0], lbl_80206C80[0], lbl_80206C84[0]);
        p[0xCE]++;
        break;
    case 1:
        *(float *)(entity + 0x18C) += lbl_80206C88[0];
        if (*(float *)(entity + 0x18C) > lbl_80206C8C[0]) {
            p[0x91]++;
            p[0xCE]++;
        }
        break;
    }
}

extern void (*lbl_8023D660[])(void *event);

void fn_80134F18(void *event)
{
    lbl_8023D660[((unsigned char *)event)[0x90]](event);
}

void fn_80134F50(void *event)
{
    ((unsigned char *)event)[0x90] = 1;
}

void fn_80134F5C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_80135028(void *event);
    extern void fn_8013517C(void *event);
    extern void fn_80135194(void *event);
    extern void fn_8018A744(void *event, int flags);
    unsigned char *p = event;

    switch (p[0x91]) {
    case 0:
        if (*(signed char *)(lbl_803381B0 + 0xAF4) > 0) {
            p[0x91]++;
            fn_8018A344(1, 0);
            *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x1000U;
        }
        break;
    case 1:
        fn_80135028(event);
        fn_8013517C(event);
        fn_80135194(event);
        break;
    case 2:
        fn_8018A744(event, 0);
        *(unsigned int *)(p + 0x8C) = 0;
        p[0x91]++;
        break;
    }
}

void fn_80135028(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F844(int kind);
    extern void fn_800FE8C0(void *actor, int state, int action);
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    extern void fn_800050EC(int, int, int);
    unsigned char *p = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor = lbl_802C6280;
    unsigned char *target;

    *(float *)(context + 0x1BFC) = 0.5f;
    *(float *)(context + 0x1C00) = 0.5f;
    *(unsigned int *)(context + 0xA78) |= 0x08000000U;
    switch (p[0xCE]) {
    case 0:
        *(short *)(p + 0x9C) = 60;
        p[0xCE]++;
        break;
    case 1:
        if (--*(short *)(p + 0x9C) < 0) {
            target = fn_8009F844(0x1D);
            if (target) {
                do {
                    fn_800FE8C0(actor, 6, 0);
                    fn_800F93A4(actor, 0, 0, 1, 5);
                } while (0);
                fn_800050EC(0, 0, 1);
                {
                    unsigned char *camera = lbl_803381B0;
                    *(float *)(camera + 0x1AF4) = *(float *)(target + 0x19C) + 0.0f;
                    *(float *)(camera + 0x1AF8) = (*(float *)(target + 0x1A0) + 200.0f) - 200.0f;
                    *(float *)(camera + 0x1AFC) = *(float *)(target + 0x1A4) + 0.0f;
                    *(float *)(camera + 0x1B00) = 5400.0f;
                    *(float *)(camera + 0x1B04) = 0.0f;
                    *(float *)(camera + 0x1B08) = 5450.0f;
                }
                *(short *)(p + 0xA0) = 90;
                p[0xCE]++;
                p[0x92]++;
            }
        }
        break;
    }
}

void fn_8013517C(void *event)
{
    if (((unsigned char *)event)[0xCD] == 0) {
        ((unsigned char *)event)[0xCD]++;
    }
}

void fn_80135194(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern void *fn_8009F844(int kind);
    extern int fn_80005378(int, int, float);
    extern int fn_8019D630(void);
    unsigned char *p = event;
    unsigned char *actor;

    switch (p[0x92]) {
    case 0:
        break;
    case 1:
        actor = fn_8009F844(0x1D);
        if (actor) {
            if (*(short *)(p + 0xA0) == 90) {
                *(Position *)(p + 0xB4) = *(Position *)(actor + 0x184);
                fn_80005378(2, 90, 5.0f);
            }
            if (*(short *)(p + 0xA0) < 90 && actor[0x7E7] == 0) {
                *(unsigned int *)(actor + 0x8C) |= 0x10;
                actor[0x274] += 2;
                actor[0x275] += 2;
                actor[0x276] += 2;
                *(float *)(actor + 0x184) = *(float *)(p + 0xB4) + (unsigned char)(fn_8019D630() % 20U) - 10.0f;
                *(float *)(actor + 0x188) = *(float *)(p + 0xB8) + (unsigned char)(fn_8019D630() % 10U) - 5.0f;
                *(float *)(actor + 0x18C) = *(float *)(p + 0xBC) + (unsigned char)(fn_8019D630() % 20U) - 10.0f;
            }
        }
        if (--*(short *)(p + 0xA0) < 0) {
            p[0x92]++;
            p[0x91]++;
        }
        break;
    }
}

extern void (*lbl_8023D668[])(void *event);

void fn_80135388(void *event)
{
    lbl_8023D668[((unsigned char *)event)[0x90]](event);
}

void fn_801353C0(void *event)
{
    ((unsigned char *)event)[0x90] = 1;
}

void fn_801353CC(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80206CB8[], lbl_80206CBC[];
    extern void fn_8018A344(int, int);
    extern void fn_8009F65C(int);
    extern void fn_8012A368(int);
    extern void fn_801354F4(void *event);
    extern void fn_801358C0(void *event);
    extern void fn_8013597C(void *event);
    extern void *fn_8009F844(int kind);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8018A744(void *event, int flags);
    typedef struct {
        unsigned char pad0[0x91];
        unsigned char state;
        unsigned char pad92[0x9C - 0x92];
        short timer;
    } LocalEvent;
    LocalEvent *p = event;
    union {
        unsigned char *actor;
        int zero;
    } temp;
    temp.zero = 0;

    switch (p->state) {
    case 0:
        fn_8018A344(1, 0);
        *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x1000U;
        p->state++;
        fn_8009F65C(1);
        fn_8012A368(13);
        break;
    case 1:
        fn_801354F4(event);
        fn_801358C0(event);
        fn_8013597C(event);
        break;
    case 2:
        p->state++;
        p->timer = temp.zero;
        temp.actor = fn_8009F844(0x3F);
        if (temp.actor) {
            fn_800F47C8(-1, 0x40003, 0x74, 0, lbl_80206CB8[0], 1,
                lbl_80206CBC[0], *(float *)(temp.actor + 0x188),
                *(float *)(temp.actor + 0x18C), 0x202, 0);
        }
        fn_8018A744(event, 0);
        break;
    case 3:
        fn_801354F4(event);
        break;
    }
}

void fn_801354F4(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F844(int kind);
    extern void *fn_800F49B4(int id);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_800050EC(int, int, int);
    extern void fn_80005108(int, int);
    extern void fn_80003480(void);
    extern void fn_80003B90(void);
    extern const float lbl_80206CC0[], lbl_80206CC4[], lbl_80206CC8[], lbl_80206CCC[];
    extern const float lbl_80206CD0[], lbl_80206CD4[], lbl_80206CD8[], lbl_80206CDC[];
    extern const float lbl_80206CE0[], lbl_80206CE4[], lbl_80206CF0[], lbl_80206CF4[];
    extern const float lbl_80206CF8[], lbl_80206CFC[], lbl_80206D00[], lbl_80206D04[];
    extern const float lbl_80206D08[], lbl_80206D0C[], lbl_80206D10[], lbl_80206D14[], lbl_80206D18[];
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *context1 = lbl_803381B0;
    unsigned char *context2, *context3, *context4, *context5, *context7;
    typedef struct {
        unsigned char pad0[0xA78];
        unsigned int flags;
        unsigned char padA7C[0x1BFC - 0xA7C];
        float gain;
        float rate;
    } FadeContext;
    register FadeContext *fadeContext asm("r11");
    unsigned char *actor;
    unsigned char *object;

    *(unsigned int *)(context1 + 0xA78) |= 0x08000000U;
    *(float *)(context1 + 0x1BFC) = lbl_80206CC0[0];
    *(float *)(context1 + 0x1C00) = lbl_80206CC4[0];
    switch (p[0xCE]) {
    case 0:
        break;
    case 1:
        if (--*(short *)(p + 0x9C) < 0)
            p[0xCE]++;
        actor = fn_8009F844(0x3F);
        if (actor) {
            fn_80004FF8(lbl_80206CC8[0], lbl_80206CCC[0], lbl_80206CD0[0],
                lbl_80206CD4[0], lbl_80206CD8[0], lbl_80206CDC[0]);
            context2 = lbl_803381B0;
            *(Position *)(context2 + 0x1AF4) = *(Position *)(actor + 0x19C);
            *(float *)(context2 + 0x1AF8) = *(float *)(actor + 0x1A0) - lbl_80206CE0[0];
            fn_800050EC(0, 0, 1);
        }
        break;
    case 2:
        ++*(short *)(p + 0x9C);
        actor = fn_8009F844(0x3F);
        if (actor) {
            fn_80003480();
            context3 = lbl_803381B0;
            *(float *)(context3 + 0x1AF4) += *(float *)(actor + 0x19C);
            *(float *)(context3 + 0x1AF8) += *(float *)(actor + 0x1A0) - lbl_80206CE4[0];
            *(float *)(context3 + 0x1AFC) += *(float *)(actor + 0x1A4);
            *(float *)(context3 + 0x1B00) += *(float *)(actor + 0x19C);
            *(float *)(context3 + 0x1B04) = -1000 - *(short *)(p + 0x9C);
            *(float *)(context3 + 0x1B08) += *(float *)(actor + 0x1A4);
            fn_800050EC(0, 0, 1);
        }
        break;
    case 3:
        actor = fn_8009F844(0x3F);
        if (actor) {
            *(float *)(actor + 0x194) = lbl_80206CF0[0];
            object = fn_800F49B4(0x2F);
            if (object) {
                context4 = lbl_803381B0;
                ++*(short *)(p + 0x9C);
                *(float *)(context4 + 0x1AF8) = lbl_80206CF4[0];
                *(float *)(context4 + 0x1B04) = lbl_80206CF4[0];
                *(float *)(context4 + 0x1B24) = lbl_80206CF8[0];
                *(float *)(context4 + 0x1B30) = lbl_80206CFC[0];
                if (*(float *)(player + 0x194) < lbl_80206D00[0])
                    *(float *)(context4 + 0x1B2C) = lbl_80206D04[0];
                else
                    *(float *)(context4 + 0x1B2C) = lbl_80206D08[0];
                if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x01000000U) {
                    *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x08000000U;
                    *(float *)(actor + 0x194) = lbl_80206D0C[0];
                    fn_80005108(0, 1);
                    {
                        register unsigned int fadeMask asm("r10") = ~0x1A000000U;
                        fadeContext = (FadeContext *)lbl_803381B0;
                        fadeContext->rate = fadeContext->gain = lbl_80206D10[0];
                        p[0xCE]++;
                        fadeContext = (FadeContext *)lbl_803381B0;
                        fadeContext->rate = fadeContext->gain = lbl_80206D14[0];
                        fadeContext->flags &= fadeMask;
                    }
                    fn_80003B90();
                    fn_800050EC(0, 2, 1);
                    fn_80005108(0, 1);
                }
            }
        }
    case 4:
        context7 = lbl_803381B0;
        if (*(unsigned int *)(context7 + 0xA90) & 0x08000000U) {
            *(unsigned int *)(context7 + 0xA78) &= ~0x08000000U;
            *(float *)(context7 + 0x1C00) = *(float *)(context7 + 0x1BFC) = lbl_80206D14[0];
        }
        actor = fn_8009F844(0x3F);
        object = fn_800F49B4(0x74);
        if (actor && object) {
            *(unsigned int *)(actor + 0x8C) &= ~0x1000U;
            *(Position *)(object + 0x184) = *(Position *)(actor + 0x184);
            *(float *)(object + 0x188) += lbl_80206CF4[0];
            *(float *)(object + 0x194) = lbl_80206D18[0];
        }
        break;
    }
}

void fn_801358C0(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_800F49B4(int id);
    unsigned char *p = event;
    unsigned char *entity = lbl_802C6280;
    unsigned char *object;

    switch (p[0xCD]) {
    case 0:
        fn_800F93A4(entity, 0, 0, 1, 5);
        p[0xCD]++;
        break;
    case 1:
        *(float *)(entity + 0x18C) = *(float *)(entity + 0x1BC);
        object = fn_800F49B4(0x2F);
        if (object && *(float *)(entity + 0x18C) < *(float *)(object + 0x18C)) {
            p[0x91]++;
            p[0xCE]++;
            p[0xCD]++;
        }
        break;
    }
}

void fn_8013597C(void *event)
{
    typedef struct { unsigned int words[11]; } SpawnDescriptor;
    typedef struct { float x, y, z; } Position;
    extern const SpawnDescriptor lbl_80206D1C;
    extern const float lbl_80206D48[], lbl_80206D50[], lbl_80206D54[];
    extern void *fn_8009F350(void *descriptor);
    extern void *fn_8009F844(int kind);
    extern void *fn_800F49B4(int id);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    SpawnDescriptor descriptor = lbl_80206D1C;
    unsigned char *p = event;
    unsigned char *actor;
    unsigned char *object;

    switch (p[0x92]) {
    case 0:
        actor = fn_8009F350(&descriptor);
        if (actor) {
            *(short *)(p + 0x9C) = 120;
            p[0xCE]++;
            actor[0x91] = 6;
            *(unsigned int *)(actor + 0x7E8) = 0x80000000U;
            *(float *)(actor + 0x2D4) = lbl_80206D48[0];
            p[0x92]++;
        }
        break;
    case 1:
        actor = fn_8009F844(0x3F);
        if (actor) {
            object = fn_800F47C8(-1, 0x40003, 0x2F, 0, 0.0f, 0,
                0.0f, 0.0f, 0.0f, 0x202, 0);
            if (object) {
                *(Position *)(object + 0x184) = *(Position *)(actor + 0x184);
                p[0x92]++;
            }
        }
        break;
    case 2:
        actor = fn_8009F844(0x3F);
        if (actor && actor[0x7E7] == 0) {
            actor[0x91] = 1;
            p[0x92]++;
        }
        break;
    }
    actor = fn_8009F844(0x3F);
    if (actor) {
        object = fn_800F49B4(0x2F);
        if (object) {
            *(Position *)(object + 0x184) = *(Position *)(actor + 0x184);
            *(float *)(object + 0x18C) += lbl_80206D50[0];
            *(float *)(object + 0x184) += lbl_80206D54[0];
        }
    }
}

void fn_80135B94(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_8019D768(float *, float *);
    extern void fn_8018A744(void *, int);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *context = lbl_803381B0;
    unsigned char *a = *(unsigned char **)(p + 0xD8);
    unsigned char *b = *(unsigned char **)(p + 0xDC);
    unsigned char *camera = context + 0xDF20;

    switch (p[0x90]) {
    case 0:
        *(void **)(p + 0xD8) = fn_8009F3C4(-1, 0x6B707, 0x8F, 0,
            0.0f, 255, 0.0f, 0.0f, 800.0f, 0x202, 255, 0);
        *(void **)(p + 0xDC) = fn_800F47C8(-1, 0x40007, 0xBA, 0,
            -1.5707964f, 255, 0.0f, -200.0f, 4070.0f, 0x202, 0);
        *(void **)(p + 0xE0) = fn_800F47C8(-1, 0x40007, 0x75, 0,
            0.0f, 255, 0.0f, 230.0f, 800.0f, 0x202, 0);
        *(float *)(p + 0xA4) = 0.0f;
        ++p[0x90];
        break;
    case 1:
        if ((*(unsigned int *)(a + 0xA14) & 0x40000000U) && *(short *)(b + 0xA2) == 0) {
            if (*(unsigned int *)(context + 0xA90) & 0x40000000U)
                fn_800FE8C0(b, 1, 1);
            else
                *(unsigned int *)(context + 0xA90) |= 0x80000000U;
            *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x04000000U;
        }
        if ((*(unsigned int *)(a + 0xA14) & 0x40000000U) == 0 && *(short *)(b + 0xA2) == 1) {
            if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x10000000U)
                fn_800FE8C0(b, 1, 2);
            else
                *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x20000000U;
        }
        if ((*(float *)(player + 0x18C) > 4200.0f ||
             (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x200000U)) &&
            (*(unsigned int *)(a + 0xA14) & 0x40000000U) && *(short *)(b + 0xA2) == 1) {
            fn_800FE8C0(a, 1, 3);
            if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x10000000U)
                fn_800FE8C0(b, 1, 2);
            else
                *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x20000000U;
        }
        break;
    }
    switch (p[0x91]) {
    case 0:
        if ((*(unsigned int *)(lbl_803381B0 + 0xA90) & 0xC0000000U) == 0x80000000U ||
            (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x30000000U) == 0x20000000U) {
            fn_8018A344(3, 3);
            *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x1000U;
            fn_8009FEC0(0x8E, 3, 6);
            fn_8009FEC0(0x8F, 3, 6);
            fn_8009FEC0(0xBA, 4, 6);
            fn_8009FEC0(0xC0, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC0000U;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(6970.0f, 100.0f, 693.5f, 0.1f, 4.89f, 310.0f);
            *(short *)(p + 0x9E) = 0;
            ++p[0x91];
        }
        break;
    case 1:
        if ((*(unsigned int *)(lbl_803381B0 + 0xA90) & 0xC0000000U) == 0x80000000U) {
            Position position = *(Position *)(a + 0x19C);
            Position copy;
            position.y += 100.0f;
            *(unsigned int *)camera |= 1;
            copy = position;
            fn_8019D768((float *)&copy, (float *)(camera + 4));
            *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x100U;
        }
        if (++*(short *)(p + 0x9E) > 60) {
            if ((*(unsigned int *)(lbl_803381B0 + 0xA90) & 0xC0000000U) == 0x80000000U)
                fn_800FE8C0(b, 1, 1);
            if ((*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x30000000U) == 0x20000000U)
                fn_800FE8C0(b, 1, 2);
            {
                unsigned char *local_context = lbl_803381B0;

                if ((*(unsigned int *)(local_context + 0xA90) & 0xC0000000U) == 0x80000000U) {
                    *(unsigned int *)camera &= ~1U;
                    *(unsigned int *)(local_context + 0xA98) &= ~0x100U;
                }
            }
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x820000U;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(5949.92f, 0.5f, 3000.71f, 0.3f, 2.3f, 590.0f);
            *(short *)(p + 0x9E) = 0;
            ++p[0x91];
        }
        break;
    case 2:
        if (++*(short *)(p + 0x9E) > 120) {
            if ((*(unsigned int *)(lbl_803381B0 + 0xA90) & 0xC0000000U) == 0x80000000U)
                *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x40000000U;
            if ((*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x30000000U) == 0x20000000U)
                *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x10000000U;
            fn_8018A744(p, 0);
            p[0x91] = 0;
        }
        break;
    }
}

void fn_801360DC(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8013638C(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8018A744(void *, int);
    unsigned char *p = event;
    unsigned char *a = *(unsigned char **)(p + 0xD8);
    unsigned char *b = *(unsigned char **)(p + 0xDC);
    unsigned char *c = *(unsigned char **)(p + 0xE0);
    unsigned char *d = *(unsigned char **)(p + 0xE4);
    unsigned char *e = *(unsigned char **)(p + 0xE8);
    switch (p[0x90]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x10000000U) {
            *(void **)(p + 0xD8) = fn_8009F3C4(-1, 0x6B707, 0x82, 0, 0.0f, 255, 0.0f, -2200.0f, 21000.0f, 0x202, 255, 0);
            *(void **)(p + 0xDC) = fn_8009F3C4(-1, 0x6B707, 0x82, 0, 0.0f, 255, 0.0f, -2200.0f, 21450.0f, 0x202, 255, 0);
            *(void **)(p + 0xE0) = fn_8009F3C4(-1, 0x6B707, 0x82, 0, 0.0f, 255, 0.0f, -2200.0f, 21900.0f, 0x202, 255, 0);
            *(void **)(p + 0xE4) = fn_8009F3C4(-1, 0x6B707, 0x82, 0, 0.0f, 255, 0.0f, -2200.0f, 22350.0f, 0x202, 255, 0);
            *(void **)(p + 0xE8) = fn_800F47C8(-1, 0x40007, 0xBA, 0, -1.5707963705062866f, 255, 0.0f, -2200.0f, 22700.0f, 0x202, 0);
            ++p[0x90];
        }
        break;
    case 1:
        if ((*(unsigned int *)(a + 0xA14) & 0x10000000U) &&
            (*(unsigned int *)(b + 0xA14) & 0x10000000U) &&
            (*(unsigned int *)(c + 0xA14) & 0x10000000U) &&
            (*(unsigned int *)(d + 0xA14) & 0x10000000U) &&
            *(short *)(e + 0xA2) == 0) {
            fn_8013638C(p);
            fn_800FE8C0(e, 1, 1);
            p[0x90] = 10;
        }
        if (((*(unsigned int *)(a + 0xA14) & 0x10000000U) == 0 ||
             (*(unsigned int *)(b + 0xA14) & 0x10000000U) == 0 ||
             (*(unsigned int *)(c + 0xA14) & 0x10000000U) == 0 ||
             (*(unsigned int *)(d + 0xA14) & 0x10000000U) == 0) &&
             *(short *)(e + 0xA2) == 1) {
            fn_8013638C(p);
            fn_800FE8C0(e, 1, 2);
            p[0x90] = 10;
        }
        break;
    case 10:
        if (++*(short *)(p + 0x9E) > 120) {
            fn_8018A744(p, 0);
            p[0x90] = 1;
        }
        break;
    }
}

void fn_8013638C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_800A0094(int id, unsigned int mask);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);

    fn_8018A344(3, 3);
    *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x1000U;
    fn_8009FEC0(0x82, 3, 6);
    fn_8009FEC0(0xBA, 4, 6);
    fn_800A0094(0x125, 6);
    *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC0000U;
    fn_800050EC(0, 0, 0);
    fn_80004FF8(3005.0f, -1989.0f, 9834.0f, 0.04f, 3.94f, 600.0f);
    *(short *)((unsigned char *)event + 0x9E) = 0;
}

void fn_80136458(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *event);
    extern void (*lbl_8023D670[])(void *event);

    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x40000000U) {
        fn_8019CF9C(event);
    } else {
        lbl_8023D670[((unsigned char *)event)[0x90]](event);
    }
}

void fn_801364A8(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8018B66C(int character);
    extern void fn_80189580(void *event, int flag, int variant);

    if ((*(unsigned int *)(lbl_803381B0 + 0x100) & 0x40000000U) ||
        fn_8018B66C(*(signed char *)(lbl_803381B0 + 0x160))) {
        fn_80189580(event, 1, 1);
    } else {
        ((unsigned char *)event)[0x90] = 1;
    }
}

void fn_80136510(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_80206DE0[], lbl_80206DE4[], lbl_80206DE8[], lbl_80206DEC[], lbl_80206DF0[], lbl_80206DF4[];
    extern void fn_8009FC30(int, unsigned int, int);
    extern void fn_8009F65C(int);
    extern int fn_8012A2E8(int, int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8012A368(int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_801377D4(void *);
    extern void fn_80137668(void *);
    extern int fn_8018AC50(void *, void *, void *);
    extern int fn_8012A32C(int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_80136998(void *);
    extern void fn_80136F28(void *);
    extern void fn_80136CD0(void *);
    extern void fn_80136DBC(void *);
    extern void fn_8009FC80(void);
    extern void fn_8019CAC0(void *);
    extern void *fn_8009F844(int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8019C7CC(void *);
    extern void fn_8018B500(int, int, int);
    extern void fn_800E0744(int);
    extern void fn_8012A478(void);
    extern void fn_8018A744(void *, int);
    extern int fn_8012A4B0(void);
    extern void fn_8019CF9C(void *);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    unsigned char *object;
    unsigned char *context;

    switch (p[0x91]) {
    case 0:
        p[0x91]++;
        *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x0A000000U;
        fn_8009FC30(0, 6, 0);
        *(float *)(player + 0x194) = *(float *)(player + 0x2EC) = lbl_80206DE0[0];
        fn_8009F65C(1);
        fn_8012A2E8(0, 600, 0);
        fn_8018A344(1, 0);
        *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x1000U;
        fn_8012A368(0x35);
        if (*(float *)(player + 0x2D4) != *(float *)(player + 0x188))
            fn_800F93A4(player, 5, 0, 0, 10);
        else
            fn_800F93A4(player, 0, 0, 0, 10);
        break;
    case 1:
        fn_801377D4(event);
        fn_80137668(event);
        break;
    case 2:
        if (fn_8018AC50(event, 0, 0)) {
            p[0x91] = 3;
        } else {
            switch (p[0x93]) {
            case 0:
                if (fn_8012A32C(0)) {
                    fn_8012A1C0(0);
                    p[0x93]++;
                }
                break;
            case 1:
                if (fn_8012A200(0)) {
                    fn_8012A0E4(0, 9);
                    p[0x93]++;
                }
                break;
            }
            fn_80136998(event);
            fn_80136F28(event);
            fn_80136CD0(event);
            fn_80136DBC(event);
        }
        break;
    case 3:
        fn_8009FC80();
        fn_8019CAC0(*(void **)(lbl_803381B0 + 0x52488));
        actor = fn_8009F844(6);
        if (actor)
            *(float *)(actor + 0x188) = *(float *)(actor + 0x2D4);
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xC5C) |= 0x40000000U;
        *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
        *(unsigned int *)(*(unsigned char **)(context + 0) + 0x2C4) &= ~0x40000U;
        *(unsigned int *)(context + 0xA98) &= ~0x1000U;
        actor = fn_8009F844(6);
        if (actor) {
            *(unsigned int *)(actor + 0x7A8) &= ~0x20U;
            *(unsigned int *)(actor + 0x2C4) &= ~0x40000U;
            fn_800FE8C0(actor, 1, 0);
            *(float *)(actor + 0x64) = lbl_80206DE4[0];
            *(float *)(actor + 0x68) = lbl_80206DE8[0];
        } else {
            if (!fn_8009F844(0x1D))
                fn_8009F3C4(-1, 0x1036B707, 0x1D, 0, lbl_80206DE0[0], 0,
                    lbl_80206DE0[0], lbl_80206DEC[0], lbl_80206DE8[0], 0x202, 255, 0);
            object = fn_8009F844(0x1D);
            if (object) {
                *(unsigned int *)(object + 0x7E8) &= ~0x80000000U;
                *(float *)(object + 0x188) = lbl_80206DEC[0];
                actor = fn_8009F3C4(-1, 0x6B707, 6, 1, lbl_80206DF0[0], 0,
                    lbl_80206DE0[0], lbl_80206DF4[0], *(float *)(object + 0x18C), 0x100201, 255, 0);
            }
        }
        if (actor && actor[0x94] == 6)
            fn_800FE8C0(actor, 1, 8);
        actor = *(unsigned char **)(lbl_803381B0 + 8);
        if (actor < *(unsigned char **)(lbl_803381B0 + 8) + *(int *)(lbl_803381B0 + 0x3C) * 0xA88) {
            do {
                if (actor[0x94] == 0x87 || actor[0x94] == 0x88)
                    fn_8019C7CC(actor);
                actor += 0xA88;
            } while (actor < *(unsigned char **)(lbl_803381B0 + 8) +
                     *(int *)(lbl_803381B0 + 0x3C) * 0xA88);
        }
        fn_8009FC30(0, 6, 1);
        p[0x91]++;
        *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x02000000U;
        fn_8018B500(0x1C, 3, 1);
        fn_800E0744(0);
        if (p[0x93] <= 1)
            fn_8012A1C0(0);
        fn_8012A478();
        fn_8018A744(event, 0);
        break;
    case 4:
        if (fn_8012A4B0()) {
            if (p[0x93] <= 1) {
                if (!fn_8012A200(0))
                    break;
                fn_8012A0E4(0, 9);
            }
            p[0x91]++;
        }
        break;
    case 5:
        fn_8019CF9C(event);
        break;
    }
}

void fn_80136998(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800050EC(int, int, int);
    extern void fn_80005108(int, int);
    extern void *fn_8009F844(int);
    extern double func_801B527C(double);
    extern float fn_800E91BC(void *, void *);
    extern const float lbl_80206DF8[], lbl_80206DFC[], lbl_80206E00[], lbl_80206E04[];
    extern const float lbl_80206E08[], lbl_80206E0C[], lbl_80206E10[], lbl_80206E14[];
    extern const float lbl_80206E18[], lbl_80206E28[], lbl_80206E2C[], lbl_80206E30[];
    extern const double lbl_80206E38[];
    extern const float lbl_80206E40[], lbl_80206E44[], lbl_80206E48[], lbl_80206E4C[];
    extern const float lbl_80206E50[], lbl_80206E54[];
    unsigned char *p = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    unsigned char *pool;
    unsigned char *actor;

    *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = lbl_80206DF8[0];
    *(unsigned int *)(context + 0xA78) |= 0x08000000U;
    pool = *(unsigned char **)(context + 0x18);
    switch (p[0xCE]) {
    case 0: {
        *(short *)(p + 0x9C) = 60;
        *(float *)(context + 0x1AF4) = *(float *)(player + 0x19C);
        *(float *)(context + 0x1AF8) = *(float *)(player + 0x1A0) + lbl_80206DFC[0];
        *(float *)(context + 0x1AFC) = *(float *)(player + 0x1A4) + lbl_80206E00[0];
        *(float *)(context + 0x1B00) = *(float *)(player + 0x19C);
        *(float *)(context + 0x1B04) = *(float *)(player + 0x1A0) + lbl_80206E04[0];
        *(float *)(context + 0x1B08) = *(float *)(player + 0x1A4);
        *(float *)(context + 0x1B24) = lbl_80206E08[0];
        fn_800050EC(0, 0, 1);
        *(short *)(p + 0x9C) = 45;
        ++p[0xCE];
        break;
    }
    case 1: {
        unsigned char *camera;
        *(float *)(context + 0x1BFC) = lbl_80206E0C[0];
        if (*(float *)(context + 0x1B24) > lbl_80206E08[0])
            *(float *)(context + 0x1B24) -= lbl_80206DF8[0];
        {
            unsigned char *adjustment = lbl_803381B0;
            if (*(float *)(adjustment + 0x1B04) > *(float *)(player + 0x1A0) + lbl_80206DFC[0])
                *(float *)(adjustment + 0x1B04) -= lbl_80206DF8[0];
        }
        if (*(float *)(player + 0x194) < lbl_80206E10[0])
            *(float *)(player + 0x194) += lbl_80206E14[0];
        camera = lbl_803381B0;
        *(float *)(camera + 0x1B10) -= lbl_80206E18[0];
        ++*(short *)(p + 0x9C);
        {
            float z = *(float *)(camera + 0x1AFC);
            *(float *)(camera + 0x1AFC) = z + func_801B527C(
                *(short *)(p + 0x9C) * lbl_80206E28[0] * lbl_80206E2C[0] /
                lbl_80206E30[0]) * lbl_80206E38[0];
        }
        if (p[0xCC] > 2)
            ++p[0xCE];
        break;
    }
    case 2:
        fn_8009F844(6);
        actor = fn_8009F844(6);
        if (actor) {
            unsigned char *context;
            fn_800050EC(0, 0, 0);
            context = lbl_803381B0;
            *(float *)(context + 0x1B0C) = lbl_80206E40[0];
            *(float *)(context + 0x1B10) = lbl_80206E44[0];
            *(float *)(context + 0x1B14) = lbl_80206E48[0];
            *(float *)(context + 0x1AF4) = *(float *)(actor + 0x19C);
            *(float *)(context + 0x1AF8) = *(float *)(actor + 0x1A0) + lbl_80206E4C[0];
            *(float *)(context + 0x1AFC) = *(float *)(actor + 0x1A4);
            *(float *)(context + 0x1B00) = *(float *)(actor + 0x19C);
            *(float *)(context + 0x1B04) = *(float *)(actor + 0x1A0) + lbl_80206E50[0];
            *(float *)(context + 0x1B08) = *(float *)(actor + 0x1A4);
            *(float *)(context + 0x1B24) = lbl_80206E54[0];
            *(float *)(actor + 0x194) = lbl_80206E2C[0];
            *(unsigned short *)(actor + 0xD8) |= 0x100;
            *(float *)(player + 0x194) = lbl_80206E48[0];
            *(short *)(p + 0x9C) = 120;
            ++p[0xCE];
        }
        break;
    case 3:
        if (p[0xCC] > 3) {
            fn_80005108(0, 1);
            ++p[0x91];
        }
        break;
    case 4:
        break;
    }
    *(float *)(pool + 0x18) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
}

void fn_80136CD0(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_80206E58[];
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    unsigned char *p = event;
    unsigned char *entity = lbl_802C6280;

    switch (p[0xCD]) {
    case 0:
        fn_800F93A4(entity, 0x74, 0, 1, 10);
        *(short *)(p + 0x9E) = 60;
        p[0xCD]++;
        break;
    case 1:
        if (--*(short *)(p + 0x9E) < 0) {
            fn_800F93A4(entity, 0x77, 0, 1, 10);
            p[0xCD]++;
        }
        break;
    case 2:
        if (p[0xCC] > 1) {
            fn_800F93A4(entity, 0, 0, 1, 240);
            *(float *)(entity + 0x104) = lbl_80206E58[0];
            p[0xCD]++;
        }
        break;
    }
}

void fn_80136DBC(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F844(int kind);
    extern void fn_8018B2E8(int code, int duration);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    unsigned char *p = event;
    unsigned char *actor;

    switch (p[0xCC]) {
    case 0:
        if (fn_8009F844(6)) {
            fn_8018B2E8(0x407, 160);
            *(short *)(p + 0xA0) = 180;
            p[0xCC]++;
        }
        break;
    case 1:
        if (*(short *)(p + 0xA0) == 0)
            fn_8018B2E8(0x408, 300);
        if (--*(short *)(p + 0xA0) < 0 && p[0x92] == 6) {
            *(short *)(p + 0xA0) = 120;
            p[0xCC]++;
        }
        break;
    case 2:
        if (--*(short *)(p + 0xA0) < 0) {
            actor = fn_8009F844(6);
            if (actor)
                fn_800A42C4(actor, 45, 0, 0x100, 15);
            *(short *)(p + 0xA0) = 90;
            p[0xCC]++;
        }
        break;
    case 3:
        if (--*(short *)(p + 0xA0) < 0) {
            actor = fn_8009F844(6);
            if (actor)
                fn_800A42C4(actor, 0x80000002U, 0, 0x101, 15);
            *(unsigned int *)(lbl_803381B0 + 0xC5C) |= 0x40000000U;
            p[0xCC]++;
        }
        break;
    }
}

void fn_80136F28(void *event)
{
    typedef struct { float x, y, z; } Vec;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F844(int);
    extern float fn_800E91BC(void *, void *);
    extern void fn_801C86F8(void *, float, float, float);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8009F65C(int);
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *effect = 0;
    unsigned char *actor = 0;
    Vec output, position;

    switch (p[0x92]) {
    case 0: {
        typedef struct { unsigned char pad[0x1A2]; short fade; } EventFade;
        unsigned char *context;
        int fade = fn_800E28FC(0x04000000, 0, 255, 60, 0);
        ((EventFade *)p)->fade = fade;
        context = lbl_803381B0;
        *(unsigned int *)(player + 0x2C4) |= 0x40000;
        *(unsigned int *)(*(unsigned char **)context + 0x2C4) |= 0x40000;
        p[0x92]++;
        break;
    }
    case 1:
        if (fn_800E2A20(*(short *)(p + 0x1A2))) {
            unsigned char *context;
            fn_800E2A5C(*(short *)(p + 0x1A2));
            context = lbl_803381B0;
            *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
            *(unsigned int *)(*(unsigned char **)context + 0x2C4) &= ~0x40000U;
            *(unsigned int *)(context + 0xA70) |= 0x20U;
            *(unsigned int *)(context + 0xA98) &= ~0x1000U;
            *(unsigned int *)(context + 0xA80) |= 0x8000;
            fn_8009FEC0(6, 3, 6);
            fn_8009FEC0(0x87, 4, 6);
            fn_8009FEC0(0x88, 4, 6);
            fn_8009F65C(1);
            p[0x92]++;
        }
        break;
    case 2:
        position = *(Vec *)(player + 0x184);
        position.y += 400.0f;
        position.z += 340.0f;
        fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
        effect = fn_800F47C8(-1, 7, 0x87, 0, 0.0f, 0, output.x, output.y, output.z, 0x202, 0);
        *(void **)(p + 0xD8) = effect;
        if (effect) {
            effect[0x277] = 0;
            *(unsigned int *)(effect + 0x8C) |= 0x10;
            *(float *)(effect + 0x80) = *(float *)(effect + 0x78) = 1.0f;
        }
        fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
        effect = fn_800F47C8(-1, 7, 0x88, 0, 0.0f, 0, output.x, output.y, output.z, 0x202, 0);
        *(void **)(p + 0xDC) = effect;
        if (effect) {
            effect[0x277] = 0;
            *(unsigned int *)(effect + 0x8C) |= 0x10;
            *(float *)(effect + 0x80) = *(float *)(effect + 0x78) = 0.98f;
        }
        fn_800067D0(*(signed char *)(player + 0x794), 0x80000, &position, player + 0x190, 0, &output, 0, 0);
        effect = fn_800F47C8(-1, 7, 0x88, 1, 0.0f, 0, output.x, output.y, output.z, 0x202, 0);
        *(void **)(p + 0xE0) = effect;
        if (effect) {
            effect[0x277] = 0;
            *(unsigned int *)(effect + 0x8C) |= 0x10;
            *(float *)(effect + 0x80) = *(float *)(effect + 0x78) = 0.96f;
        }
        p[0x92]++;
        break;
    case 3: {
        unsigned char *other = fn_8009F844(0x1D);
        if (!other)
            break;
        actor = fn_8009F3C4(-1, 0x36B707, 6, 1, -2.0943952f, 0, 0.0f, 700.0f,
            *(float *)(other + 0x18C), 0x100201, 255, 0);
        if (actor) {
            fn_800A42C4(actor, 0x80000004U, 0, 1, 0);
            fn_800FE8C0(actor, 6, 0);
            *(unsigned int *)(actor + 0x7A8) |= 0x20;
            p[0x92]++;
        }
        break;
    }
    case 4:
        if (*(short *)(p + 0xA2) == 0)
            *(short *)(p + 0xA2) = 1;
        else
            *(short *)(p + 0xA2) = 0;
        if (*(short *)(p + 0xA2) == 0) {
            for (effect = *(unsigned char **)(lbl_803381B0 + 0xC84); effect; effect = *(unsigned char **)(effect + 0x784)) {
                if (effect[0x94] != 0x87 && effect[0x94] != 0x88)
                    continue;
                if (effect[0x277] < 0x70) {
                    effect[0x277]++;
                    continue;
                }
                p[0x92]++;
                break;
            }
        }
    case 5:
        actor = fn_8009F844(6);
        if (actor) {
            if (*(float *)(actor + 0x188) > *(float *)(actor + 0x2D4))
                *(float *)(actor + 0x188) -= 2.5f;
            else {
                fn_800A42C4(actor, 0x80000002U, 0, 1, 15);
                p[0x92]++;
            }
        }
        break;
    case 6:
        if (p[0xCC] > 2) {
            for (effect = *(unsigned char **)(lbl_803381B0 + 0xC84); effect; effect = *(unsigned char **)(effect + 0x784)) {
                if (effect[0x94] == 0x87 || effect[0x94] == 0x88)
                    *(unsigned int *)(effect + 0x2C4) |= 0x40000;
            }
            {
                int fade = fn_800E28FC(0x14000000, 255, 0, 60, 0);
                unsigned char *context = lbl_803381B0;
                *(short *)(p + 0x1A2) = fade;
                *(unsigned int *)(context + 0xA80) &= ~0x8000U;
            }
            p[0x92]++;
        }
        break;
    case 7:
        for (effect = *(unsigned char **)(lbl_803381B0 + 0xC84); effect; effect = *(unsigned char **)(effect + 0x784)) {
            if (effect[0x94] == 0x87 || effect[0x94] == 0x88) {
                if (effect[0x277] > 2)
                    effect[0x277] -= 2;
                else
                    p[0x92]++;
            }
        }
        break;
    case 8:
        break;
    }
    effect = *(unsigned char **)(p + 0xD8);
    if (effect && effect[0x94] == 0x87) {
        *(float *)(effect + 0x70) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
        *(unsigned int *)(effect + 0x178) |= 0x10;
        *(float *)(effect + 0xA4) += 0.01f;
        if (*(float *)(effect + 0xA4) > 1.0f)
            *(float *)(effect + 0xA4) = 0.0f;
        fn_801C86F8(effect + 0x27C, -*(float *)(effect + 0xA4), -*(float *)(effect + 0xA4), 1.0f);
    }
    effect = *(unsigned char **)(p + 0xDC);
    if (effect && effect[0x94] == 0x88) {
        *(float *)(effect + 0x70) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
        *(unsigned int *)(effect + 0x178) |= 0x10;
        *(float *)(effect + 0xA4) += 0.005f;
        if (*(float *)(effect + 0xA4) > 1.0f)
            *(float *)(effect + 0xA4) = 0.0f;
        fn_801C86F8(effect + 0x27C, 0.0f, -*(float *)(effect + 0xA4), 1.0f);
    }
    effect = *(unsigned char **)(p + 0xE0);
    if (effect && effect[0x94] == 0x88) {
        *(float *)(effect + 0x70) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
        *(unsigned int *)(effect + 0x178) |= 0x10;
        *(float *)(effect + 0xA4) += 0.002f;
        if (*(float *)(effect + 0xA4) > 1.0f)
            *(float *)(effect + 0xA4) = 0.0f;
        *(float *)(effect + 0xA8) += 0.001f;
        if (*(float *)(effect + 0xA8) > 1.0f)
            *(float *)(effect + 0xA8) = 0.0f;
        fn_801C86F8(effect + 0x27C, *(float *)(effect + 0xA8), -*(float *)(effect + 0xA4), 1.0f);
    }
}

void fn_80137668(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80206E90[], lbl_80206E94[], lbl_80206E98[], lbl_80206E9C[];
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_8009F844(int kind);
    extern void fn_80005108(int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80003FEC(void);
    unsigned char *p = event;
    unsigned char *object;
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0xC78);

    switch (p[0x92]) {
    case 0:
        if (fn_8009F3C4(-1, 0x1036B707, 0x1D, 0, lbl_80206E90[0], 0,
                lbl_80206E90[0], lbl_80206E94[0], lbl_80206E98[0], 0x202, 255, 0)) {
            while (actor) {
                if (actor[0x94] == 0x1B && *(float *)(actor + 0x188) != *(float *)(actor + 0x2D4)) {
                    *(unsigned int *)(actor + 0x7A8) |= 0x80000000U;
                }
                actor = *(unsigned char **)(actor + 0x784);
            }
            p[0xCE]++;
            *(short *)(p + 0x9C) = 10;
            p[0x92]++;
        }
        break;
    case 1:
        object = fn_8009F844(0x1D);
        if (object && *(float *)(object + 0x64) == *(float *)(object + 0x2D4) + lbl_80206E9C[0]) {
            p[0x91]++;
            p[0x93] = p[0x92] = 0;
            *(short *)(p + 0xA2) = *(short *)(p + 0xA0) = *(short *)(p + 0x9E) = *(short *)(p + 0x9C) = 0;
            fn_80005108(0, 1);
            fn_800050EC(0, 3, 0);
            fn_80003FEC();
        }
        break;
    }
}

void fn_801377D4(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_80206EA0[], lbl_80206EA4[], lbl_80206EA8[], lbl_80206EAC[];
    extern void *fn_8009F844(int kind);
    extern void fn_800050EC(int, int, int);
    unsigned char *entity = lbl_802C6280;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor;
    unsigned char *p = event;

    *(float *)(context + 0x1BFC) = lbl_80206EA0[0];
    *(float *)(context + 0x1C00) = lbl_80206EA0[0];
    *(unsigned int *)(context + 0xA78) |= 0x08000000U;
    switch (p[0xCE]) {
    case 0:
        break;
    case 1:
        if (--*(short *)(p + 0x9C) < 0) {
            actor = fn_8009F844(0x1D);
            if (actor) {
                unsigned char *camera;
                fn_800050EC(0, 0, 1);
                camera = lbl_803381B0;
                *(float *)(camera + 0x1AF4) = *(float *)(actor + 0x19C) + lbl_80206EA4[0];
                *(float *)(camera + 0x1AF8) = (*(float *)(actor + 0x1A0) + lbl_80206EA8[0]) - lbl_80206EA8[0];
                *(float *)(camera + 0x1AFC) = *(float *)(actor + 0x1A4) + lbl_80206EA4[0];
                *(float *)(camera + 0x1B00) = (*(float *)(entity + 0x19C) + lbl_80206EA4[0]) + lbl_80206EAC[0];
                *(float *)(camera + 0x1B04) = *(float *)(entity + 0x1A0) + lbl_80206EA8[0];
                *(float *)(camera + 0x1B08) = *(float *)(entity + 0x1A4) + lbl_80206EA4[0];
            }
        }
        break;
    }
}

void fn_801378D4(void *event)
{
    extern void (*lbl_8023D678[])(void *event);
    lbl_8023D678[((unsigned char *)event)[0x90]](event);
}

void fn_8013790C(void *event)
{
    ((unsigned char *)event)[0x90] = 1;
}

void fn_80137918(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const Position lbl_80206EB0[];
    extern const float lbl_80206EBC[], lbl_80206EC0[], lbl_80206EC4[], lbl_80206EC8[];
    extern const float lbl_80206ECC[], lbl_80206ED0[], lbl_80206ED4[], lbl_80206ED8[], lbl_80206EDC[];
    extern const float lbl_80206EE8[], lbl_80206EEC[], lbl_80206EF0[], lbl_80206EF4[], lbl_80206EF8[];
    extern const float lbl_80206EFC[], lbl_80206F00[], lbl_80206F04[], lbl_80206F08[], lbl_80206F0C[], lbl_80206F10[];
    extern void *fn_8009F844(int);
    extern void fn_8018A344(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8009F65C(int);
    extern void *fn_8019D610(void *, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern float fn_800E91BC(void *, void *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_8019D768(float *, float *);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8009FC80(void);
    extern void fn_8018A744(void *, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018B500(int, int, int);
    extern void fn_8019C7CC(void *);
    extern void fn_8019CF9C(void *);
    unsigned char *p = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *camera = *(unsigned char **)(context + 0x18);
    unsigned char *player = lbl_802C6280;
    unsigned char *object = 0;
    /* Retain the actor register across the scene-state dispatch. */
    register unsigned char *actor asm("r30") = *(unsigned char **)(p + 0xD8);
    Position position;
    Position initial = lbl_80206EB0[0];
    Position copy;
    int state = p[0x91];
    unsigned char *node;

    switch (state) {
    case 0:
        if (!fn_8009F844(6)) {
            unsigned char *start_context;
            fn_8018A344(1, 0);
            start_context = lbl_803381B0;
            *(short *)(start_context + 0xE0) = 500;
            *(unsigned int *)(start_context + 0xA8C) |= 0x02000000U;
            *(int *)(p + 0x198) = fn_800E28FC(0x04000000, 0, 255, 10, 0);
            *(short *)(p + 0x9E) = 20;
            ++p[0x91];
        }
        break;
    case 1:
        if (--*(short *)(p + 0x9E) < 10) {
            do {
                fn_800FE8C0(player, 6, 0);
                *(Position *)(player + 0x184) = initial;
                *(float *)(player + 0x2D4) = initial.y;
                *(float *)(player + 0x2EC) = *(float *)(player + 0x194) = lbl_80206EBC[0];
                fn_800F93A4(player, 0x37, 0, 1, 0);
            } while (0);
            fn_800050EC(0, 1, 0);
        }
        if (*(short *)(p + 0x9E) < 0 && fn_800E2A20(*(unsigned int *)(p + 0x198))) {
            actor = fn_800F47C8(-1, 0x307, 0x8D, 1, lbl_80206EBC[0], 0,
                lbl_80206EC0[0], lbl_80206EC4[0], lbl_80206EC4[0], 0x202, 0);
            if (actor) {
                *(float *)(actor + 0x78) = *(float *)(actor + 0x7C) = *(float *)(actor + 0x80) = lbl_80206EC8[0];
                *(float *)(actor + 0x6C) = lbl_80206ECC[0];
                *(float *)(actor + 0x70) = lbl_80206ED0[0];
                *(float *)(actor + 0x74) = lbl_80206ED4[0];
                *(unsigned int *)(actor + 0x8C) |= 0x10;
                actor[0x277] = 1;
                *(void **)(p + 0xD8) = actor;
            }
            fn_8009F65C(1);
            {
                unsigned char *fade_context = lbl_803381B0;
                *(unsigned int *)(fade_context + 0xA80) |= 0x8000;
                *(unsigned int *)(fade_context + 0xA80) |= 0x30000;
            }
            fn_800E2A5C(*(int *)(p + 0x198));
            *(short *)(p + 0x9E) = *(short *)(p + 0x9C) = 0;
            ++p[0x91];
        }
        break;
    case 2:
        *(unsigned int *)(context + 0xA80) &= ~0x10000U;
        node = fn_8019D610(*(void **)(player + 0x84), 7);
        *(Position *)(p + 0xB4) = *(Position *)(node + 0xA0);
        *(float *)(p + 0xBC) -= lbl_80206ED8[0];
        fn_800050EC(0, 0, 1);
        *(short *)(p + 0x9C) = 100;
        *(float *)(p + 0xB0) = lbl_80206EDC[0];
        ++p[0x91];
        break;
    case 3:
        if (*(short *)(p + 0x9C) < 60) {
            if ((float)(int)actor[0x277] < lbl_80206EE8[0] - *(float *)(p + 0xB0))
                actor[0x277] = (int)((float)(int)actor[0x277] + *(float *)(p + 0xB0));
        }
        fn_80004FF8(*(float *)(p + 0xB4), *(float *)(p + 0xB8), *(float *)(p + 0xBC),
            lbl_80206EEC[0], lbl_80206EF0[0], lbl_80206EF4[0]);
        *(float *)(camera + 0x18) = fn_800E91BC(lbl_803381B0 + 0x1AB8, lbl_803381B0 + 0x19E8);
        if (--*(short *)(p + 0x9C) < 0) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x8000;
            fn_800E2A5C(*(short *)(p + 0x9E));
            *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
            *(unsigned int *)(*(unsigned char **)lbl_803381B0 + 0x2C4) &= ~0x40000U;
            ++p[0x91];
        }
        break;
    case 4: {
        unsigned char *effect;
        effect = fn_800C503C(0x103, 0, *(void **)(player + 0x84), 0);
        if (effect) {
            *(int *)(effect + 0x10C) = 0x1040100;
            *(float *)(effect + 0x98) = lbl_80206EF8[0];
        }
        node = fn_8019D610(*(void **)(player + 0x84), 7);
        position = *(Position *)(node + 0xA0);
        position.x -= lbl_80206EFC[0];
        position.y -= lbl_80206F00[0];
        copy = position;
        fn_8019D768((float *)&copy, (float *)&position);
        effect = fn_800C5228(0x22C, 1, (float *)&position, 0x11);
        if (effect) {
            *(float *)(effect + 0x9C) = lbl_80206F04[0];
            *(float *)(effect + 0x98) = lbl_80206EC4[0];
            *(short *)(p + 0x9C) = 40;
            *(void **)(p + 0x158) = effect;
            ++p[0x91];
        }
        break;
    }
    case 5:
        node = fn_8019D610(*(void **)(player + 0x84), 7);
        position = *(Position *)(node + 0xA0);
        copy = position;
        fn_8019D768((float *)&copy, (float *)&position);
        position.x -= lbl_80206EFC[0];
        position.y -= lbl_80206F00[0];
        *(Position *)(*(unsigned char **)(p + 0x158) + 0x40) = position;
        if (--*(short *)(p + 0x9C) < 0)
            ++p[0x91];
        break;
    case 6:
        if (!(*(unsigned int *)(context + 0x104) & 0x08000000U) &&
            !(*(unsigned int *)(context + 0xA8C) & 0x4000))
            p[0x91] = 8;
        else {
            fn_8012A1C0(0);
            ++p[0x91];
        }
        /* Fall through to poll completion in the same update. */
    case 7:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 1);
            p[0x91] = 8;
        }
        break;
    case 8: {
        unsigned char *finish_context;
        fn_8009FC80();
        fn_8018A744(p, 0);
        finish_context = lbl_803381B0;
        *(unsigned int *)(finish_context + 0x100) |= 0x40000000U;
        *(unsigned int *)(finish_context + 0xF4) |= 1;
        if (!(*(unsigned int *)(finish_context + 0x104) & 0x08000000U) &&
            !(*(unsigned int *)(finish_context + 0xA8C) & 0x4000)) {
            object = fn_8009F3C4(-1, 0x6B707, 0, 0, lbl_80206F0C[0], 0, lbl_80206F10[0],
                *(float *)(player + 0x188) - lbl_80206F08[0],
                *(float *)(player + 0x18C) + lbl_80206F08[0], 0x100211, player[0x831], 0);
            if (object) {
                *(unsigned int *)(object + 0x178) |= 0x10000;
                object[0x105E] = 0;
            }
            fn_8018B500(0x11A, 3, 1);
            fn_800FE8C0(player, 6, 0);
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x8000;
        } else {
            fn_800FE8C0(player, 1, 0);
            fn_8018A744(p, 0);
            *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x08000000U;
        }
        fn_8019C7CC(actor);
        fn_8019CF9C(p);
        break;
    }
    }
}

void fn_8013804C(void *event)
{
    extern void (*lbl_8023D680[])(void *event);
    lbl_8023D680[((unsigned char *)event)[0x90]](event);
}

void fn_80138084(void *event)
{
    ((unsigned char *)event)[0x90] = 1;
}

void fn_80138090(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801380D4(void *event);
    extern void fn_80138264(void *event);

    if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000U) == 0) {
        fn_801380D4(event);
        fn_80138264(event);
    }
}

void fn_801380D4(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float lbl_80206F18[], lbl_80206F1C[], lbl_80206F20[];
    extern int fn_8019D630(void);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    unsigned char *context = lbl_803381B0;
    unsigned char *actor = lbl_802C6280;
    unsigned char *p = event;
    signed char count = 0;
    unsigned char *entry = *(unsigned char **)(context + 0xC78);
    unsigned char *spawned;

    if (*(unsigned int *)(context + 0xAB0) & 0x80000U) {
        if (--*(short *)(p + 0xA2) < 0) {
            while (entry) {
                if (entry[0x94] == 0)
                    count++;
                entry = *(unsigned char **)(entry + 0x784);
            }
            if (*(short *)(p + 0x1A0) <= 5 && count <= 1) {
                if ((unsigned char)((unsigned int)fn_8019D630() % 3U)) {
                    spawned = fn_8009F3C4(-1, 0x6B707, 0, 0,
                        lbl_80206F1C[0], 0, lbl_80206F20[0],
                        *(float *)(actor + 0x188) - lbl_80206F18[0],
                        *(float *)(actor + 0x18C), 0x100511U, 255, 0);
                } else {
                    spawned = fn_8009F3C4(-1, 0x6B707, 0, 1,
                        lbl_80206F1C[0], 0, lbl_80206F20[0],
                        *(float *)(actor + 0x188) - lbl_80206F18[0],
                        *(float *)(actor + 0x18C), 0x100511U, 255, 0);
                }
                if (spawned) {
                    spawned[0x105E] = 2;
                    ++*(short *)(p + 0x1A0);
                }
            }
            *(short *)(p + 0xA2) = 120;
        }
    }
}

void fn_80138264(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_80206F24[], lbl_80206F28[], lbl_80206F2C[];
    extern int fn_8019D630(void);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    unsigned char *context = lbl_803381B0;
    unsigned char *entity = lbl_802C6280;
    unsigned char *p = event;
    unsigned char *actor = *(unsigned char **)(context + 0xC78);
    signed char count = 0;
    unsigned char *object;

    if (*(unsigned int *)(context + 0xAB0) & 0x100000U) {
        if (--*(short *)(p + 0xA2) < 0) {
            while (actor) {
                if (actor[0x94] == 0)
                    count++;
                actor = *(unsigned char **)(actor + 0x784);
            }
            if (*(short *)(p + 0x1A2) <= 7 && count <= 1) {
                if ((unsigned char)(fn_8019D630() % 3U)) {
                    object = fn_8009F3C4(-1, 0x6B707, 0, 0,
                        lbl_80206F28[0], 0, lbl_80206F2C[0],
                        *(float *)(entity + 0x188) - lbl_80206F24[0],
                        *(float *)(entity + 0x18C), 0x100511U, 255, 0);
                } else {
                    object = fn_8009F3C4(-1, 0x6B707, 0, 1,
                        lbl_80206F28[0], 0, lbl_80206F2C[0],
                        *(float *)(entity + 0x188) - lbl_80206F24[0],
                        *(float *)(entity + 0x18C), 0x100511U, 255, 0);
                }
                if (object) {
                    object[0x105E] = 2;
                    ++*(short *)(p + 0x1A2);
                }
            }
            *(short *)(p + 0xA2) = 80;
        }
    }
}

void fn_801383F4(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F844(int kind);
    extern void fn_8019CF9C(void *event);
    extern void fn_8019284C(unsigned char *actor, float *position);
    unsigned char *actor;
    float position[3];

    if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x4000U) {
        actor = fn_8009F844(0x8F);
        if (actor) {
            if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x04000000U) {
                *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x8000U;
                fn_8019CF9C(event);
            } else {
                position[0] = *(float *)(actor + 0x184) + 0.0f;
                position[1] = *(float *)(actor + 0x188) + 0.0f;
                position[2] = *(float *)(actor + 0x18C) + 0.0f;
                fn_8019284C(event, position);
            }
        }
    }
}

void fn_8013849C(void *event)
{
    extern void (*lbl_8023E508[])(void *event);
    lbl_8023E508[((unsigned char *)event)[0x90]](event);
}

void fn_801384D4(void *event)
{
    ((unsigned char *)event)[0x90] = 1;
}

void fn_801384E0(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8023E3DC[];
    extern unsigned char lbl_8023E314[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    unsigned char *context;

    fn_8018D1FC(event, 25, lbl_8023E3DC, lbl_8023E314, 0);
    context = lbl_803381B0;
    if (*(signed char *)(context + 0xF1) <= 1) {
        if (*(unsigned int *)(context + 0xC58) & 0x40000000U) {
            *(unsigned int *)((unsigned char *)event + 0xD4) |= 0x06000000U;
        }
    } else {
        if (*(unsigned int *)(context + 0xC58) & 0x40000000U) {
            *(unsigned int *)((unsigned char *)event + 0xD4) |= 0x02000A00U;
        }
    }
}

void fn_8013856C(void *event)
{
    extern void (*lbl_8023E524[])(void *event);
    lbl_8023E524[((unsigned char *)event)[0x90]](event);
}

void fn_801385A4(void *event) {
    ((unsigned char *)event)[0x90] = 1;
}

void fn_801385B0(void *event)
{
    extern unsigned char lbl_8023E518[];
    extern unsigned char lbl_8023E510[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_8023E518, lbl_8023E510, 1);
}

void fn_801385E8(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *event);
    extern void (*lbl_8023E52C[])(void *event);

    if (*(unsigned int *)(lbl_803381B0 + 0x118) & 0x08000000U) {
        fn_8019CF9C(event);
    } else {
        lbl_8023E52C[((unsigned char *)event)[0x90]](event);
    }
}

void fn_80138638(void *event)
{
    ((unsigned char *)event)[0x90] = 1;
}

struct StageCueActor;

void fn_80138644(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern const Position lbl_80206F38, lbl_80206F44, lbl_80206F50;
    extern const float lbl_80206F5C[], lbl_80206F60[], lbl_80206F64[];
    extern const float lbl_80206F68[], lbl_80206F6C[], lbl_80206F70[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_80005378(int, int, float);
    extern void fn_8012A1C0(int);
    extern void fn_8018A344(int, int);
    extern void *fn_8011825C(unsigned int);
    extern void fn_800D8464(struct StageCueActor *, int *);
    extern void fn_8012A368(int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8018AC50(void *, void *, void *);
    extern void fn_801389C4(void *), fn_80139298(void *), fn_80139440(void *);
    extern void fn_8013A5B8(void *), fn_801399C8(void *);
    extern void fn_800E2A5C(int);
    extern int fn_80120964(void);
    extern void fn_8019CAC0(void *);
    extern void fn_8009F65C(int), fn_8009F984(int);
    extern void *memset_like();
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F844(int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018B500(int, int, int);
    extern void fn_8018A744(void *, int), fn_8019CF9C(void *);
    unsigned char *context = lbl_803381B0;
    unsigned char *pool = *(unsigned char **)(context + 0x20);
    Position position = lbl_80206F38;
    Position angle = lbl_80206F44;
    Position spawn = lbl_80206F50;
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;

    switch (p[0x91]) {
    case 0:
        if (*(int *)(context + 0x118) < 0) {
            fn_80005378(2, 300, lbl_80206F5C[0]);
            ++p[0x91];
        }
        break;
    case 1:
        fn_8012A1C0(0);
        fn_8018A344(1, 0);
        fn_800D8464((struct StageCueActor *)player, fn_8011825C(8));
        fn_8012A368(0x33);
        fn_800F93A4(player, 0, 0, 1, 15);
        *(float *)(player + 0x2EC) = *(float *)(player + 0x194) = lbl_80206F60[0];
        ++p[0x91];
    case 2:
        if (*(int *)(lbl_803381B0 + 0x118) < 0 && fn_8018AC50(p, &position, &angle)) {
            p[0x91] = 3;
        } else {
            fn_801389C4(p);
            fn_80139298(p);
            fn_80139440(p);
            fn_8013A5B8(p);
            fn_801399C8(p);
            if (p[0xCC] > 3)
                ++*(short *)(p + 0x1A4);
        }
        break;
    case 3:
        if (*(short *)(p + 0x1AA))
            fn_800E2A5C(*(int *)(p + 0x198));
        fn_80120964();
        fn_8019CAC0(*(void **)(lbl_803381B0 + 0x52488));
        fn_8009F65C(1);
        fn_8009F984(0);
        memset_like(lbl_803381B0 + 0x1CBC, 0, 0x110);
        *(unsigned int *)(player + 0x8C) &= ~0x800000U;
        fn_800FE8C0(player, 1, 0);
        *(unsigned int *)(lbl_803381B0 + 0x118) &= 0x1FFFFFFF;
        actor = fn_8009F844(2);
        if (actor) {
            *(Position *)(actor + 0x184) = spawn;
            *(float *)(actor + 0x2D4) = *(float *)(actor + 0x188) = spawn.y;
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = lbl_80206F60[0];
            *(float *)(actor + 0x194) = lbl_80206F60[0];
            *(unsigned int *)(actor + 0x8C) &= ~0x800000U;
            fn_800FE8C0(actor, 1, 0);
            *(unsigned int *)(actor + 0x7A8) |= 1;
        } else {
            fn_8009F3C4(-1, 0x6B707, 2, 0, lbl_80206F64[0], 255,
                lbl_80206F68[0], lbl_80206F6C[0], lbl_80206F70[0], 0x300201, 255, 0);
        }
        *(int *)(pool + 0x8C) = 3;
        fn_8018B500(0x25, 3, 1);
        *(unsigned int *)(lbl_803381B0 + 0x118) |= 0x08000000U;
        fn_8018A744(p, 0);
        fn_800FE8C0(player, 1, 6);
        *(unsigned int *)(lbl_803381B0 + 0xA70) |= 0x08000000U;
        fn_8019CF9C(p);
        ++p[0x91];
        break;
    }
}

void fn_801389C4(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern const Position lbl_80206F74, lbl_80206F80;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800050EC(int, int, int);
    extern void *fn_8009F844(int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8019D768(float *, float *);
    extern int fn_80005378(int, int, float);
    extern const float lbl_80206F8C[], lbl_80206F90[], lbl_80206F94[], lbl_80206F98[];
    extern const float lbl_80206F9C[], lbl_80206FA0[], lbl_80206FA4[], lbl_80206FA8[];
    extern const float lbl_80206FAC[], lbl_80206FB0[], lbl_80206FB4[], lbl_80206FB8[];
    extern const float lbl_80206FBC[], lbl_80206FC0[], lbl_80206FC4[], lbl_80206FD0[];
    extern const float lbl_80206FD4[], lbl_80206FD8[], lbl_80206FDC[], lbl_80206FE0[];
    extern const float lbl_80206FE4[], lbl_80206FE8[], lbl_80206FEC[], lbl_80206FF0[];
    extern const float lbl_80206FF4[], lbl_80206FF8[], lbl_80206FFC[], lbl_80207000[];
    extern const float lbl_80207004[], lbl_80207008[], lbl_8020700C[], lbl_80207010[], lbl_80207014[];
    unsigned char *p = event;
    Position angle = lbl_80206F74;
    Position position = lbl_80206F80;
    unsigned char *player = lbl_802C6280;
    unsigned char *context = lbl_803381B0;
    unsigned char *camera = context + 0xDF20;
    unsigned char *audio = *(unsigned char **)(context + 0x18);
    unsigned char *actor;

    switch (p[0xCE]) {
    case 0:
        *(unsigned int *)(context + 0xA78) &= ~0x08000000U;
        fn_800050EC(0, 0, 1);
        *(Position *)(lbl_803381B0 + 0x1AF4) = position;
        *(Position *)(lbl_803381B0 + 0x1B00) = angle;
        *(float *)(lbl_803381B0 + 0x1B24) = lbl_80206F8C[0];
        ++p[0xCE];
        break;
    case 1:
        if (*(unsigned int *)(context + 0x118) & 0x20000000U) {
            *(unsigned int *)(context + 0xA78) &= ~0x08000000U;
            if (p[0x93] > 1) {
                *(short *)(p + 0x9C) = 260;
                ++p[0xCE];
            }
        }
        break;
    case 2:
        *(float *)(context + 0x1AF8) += lbl_80206F90[0];
        *(float *)(context + 0x1B04) += lbl_80206F90[0];
        *(float *)(context + 0x1B00) -= lbl_80206F94[0];
        *(float *)(context + 0x1B08) += lbl_80206F98[0];
        *(float *)(context + 0x1B28) += lbl_80206F98[0];
        if (--*(short *)(p + 0x9C) < 0) {
            ++p[0xCE];
            *(float *)(p + 0xA8) = *(float *)(lbl_803381B0 + 0x1B28);
            *(float *)(p + 0xAC) = lbl_80206F8C[0];
        }
        break;
    case 3:
        if (p[0x93] > 4) {
            *(float *)(audio + 0x18) = lbl_80206F9C[0];
            actor = fn_8009F844(2);
            if (actor) {
                if (*(short *)(p + 0xA0) == 175) {
                    fn_800E348C(actor, 10, 0, 0, 11);
                    *(float *)(actor + 0x104) = lbl_80206FA0[0];
                    *(float *)(actor + 0x194) += lbl_80206FA4[0];
                }
                if (*(short *)(p + 0xA0) == 115) {
                    fn_800E348C(actor, 1, 0, 1, 8);
                    *(float *)(actor + 0x104) = lbl_80206F94[0];
                }
                if (*(short *)(p + 0xA0) > 185) {
                    Position target, copy;
                    unsigned char *local_context;
                    *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x100U;
                    *(unsigned int *)camera |= 1;
                    target = *(Position *)(actor + 0x60);
                    target.y += lbl_80206FA8[0];
                    copy = target;
                    fn_8019D768((float *)&copy, (float *)(camera + 4));
                    if (lbl_803381B0[0xDFF0] == 0)
                        lbl_803381B0[0xDFF0] = 4;
                    else
                        lbl_803381B0[0xDFF0] = 0;
                    local_context = lbl_803381B0;
                    *(float *)(p + 0xAC) += lbl_80206FAC[0];
                    if (*(float *)(local_context + 0x1B28) > lbl_80206FB0[0])
                        *(float *)(local_context + 0x1B28) -= *(float *)(p + 0xAC);
                } else if (*(short *)(p + 0xA0) > 170) {
                    unsigned char *local_context = lbl_803381B0;
                    *(float *)(p + 0xAC) -= lbl_80206FAC[0];
                    if (*(float *)(local_context + 0x1B28) > lbl_80206FB0[0])
                        *(float *)(local_context + 0x1B28) -= *(float *)(p + 0xAC);
                } else if (*(short *)(p + 0xA0) == 31) {
                    *(unsigned int *)(lbl_803381B0 + 0xA98) &= ~0x100U;
                    *(unsigned int *)camera &= ~1U;
                    *(float *)(p + 0xAC) = lbl_80206F8C[0];
                } else if ((unsigned short)(*(unsigned short *)(p + 0xA0) - 16) <= 13) {
                    unsigned char *local_context = lbl_803381B0;
                    *(float *)(p + 0xAC) += lbl_80206FB4[0];
                    if (*(float *)(local_context + 0x1B28) < lbl_80206FB8[0])
                        *(float *)(local_context + 0x1B28) += *(float *)(p + 0xAC);
                } else if ((unsigned short)(*(unsigned short *)(p + 0xA0) - 1) <= 13) {
                    unsigned char *local_context = lbl_803381B0;
                    *(float *)(p + 0xAC) -= lbl_80206FB4[0];
                    if (*(float *)(local_context + 0x1B28) < lbl_80206FB8[0])
                        *(float *)(local_context + 0x1B28) += *(float *)(p + 0xAC);
                }
                if (p[0xCC] > 1)
                    ++p[0xCE];
            }
            if (*(short *)(p + 0xA0) == 150)
                fn_80005378(2, 40, lbl_80206FB0[0]);
        }
        break;
    case 4:
        if (p[0xCC] > 1) {
            unsigned char *local_context;
            actor = fn_8009F844(2);
            if (actor) {
                unsigned char *actor_context = lbl_803381B0;
                *(float *)(actor_context + 0x1C00) = lbl_80206FBC[0];
                *(unsigned int *)(actor_context + 0xA78) |= 0x08000000U;
                *(Position *)(actor_context + 0x1AF4) = *(Position *)(actor + 0x60);
                *(float *)(actor_context + 0x1AF8) += lbl_80206FC0[0];
                *(float *)(actor_context + 0x1B04) = *(float *)(actor + 0x64);
            }
            local_context = lbl_803381B0;
            *(float *)(local_context + 0x1B08) += lbl_80206FC4[0];
            *(float *)(audio + 0x18) = -((float)(90 - *(short *)(p + 0xA0)) * lbl_80206F9C[0] / lbl_80206FD0[0]);
            if (*(short *)(p + 0x9E) < 0) {
                *(float *)(local_context + 0x1AF4) += lbl_80206FA8[0];
                *(float *)(local_context + 0x1B00) += lbl_80206FD4[0];
                *(unsigned int *)(local_context + 0xA78) &= ~0x08000000U;
                ++p[0xCE];
            }
        }
        break;
    case 5:
        if (*(short *)(p + 0x1A8)) {
            unsigned char *local_context;
            fn_800050EC(0, 0, 0);
            local_context = lbl_803381B0;
            *(float *)(local_context + 0x1AF4) = *(float *)(player + 0x60) - lbl_80206FD8[0];
            *(float *)(local_context + 0x1AF8) = *(float *)(player + 0x64) + lbl_80206FC0[0];
            *(float *)(local_context + 0x1AFC) = *(float *)(player + 0x68);
            *(float *)(local_context + 0x1B00) = lbl_80206FDC[0];
            *(float *)(local_context + 0x1B04) = *(float *)(player + 0x64) + lbl_80206FB0[0];
            *(float *)(local_context + 0x1B08) = lbl_80206FE0[0];
            *(float *)(local_context + 0x1B28) = *(float *)(p + 0xA8);
            *(float *)(audio + 0x18) = lbl_80206FE4[0];
            ++p[0xCE];
        }
        break;
    case 6:
        if (p[0xCC] <= 8) {
            fn_800050EC(0, 0, 1);
            *(float *)(lbl_803381B0 + 0x1B08) += lbl_80206F98[0];
        } else if (p[0xCC] > 9) {
            fn_800050EC(0, 0, 0);
            *(float *)(lbl_803381B0 + 0x1B28) = lbl_80206FE8[0];
        }
        if (p[0xCC] > 10) {
            fn_800050EC(0, 0, 1);
            *(short *)(p + 0xA2) = 0;
            ++p[0xCE];
        }
        break;
    case 7: {
        unsigned char *local_context;
        fn_800050EC(0, 0, 1);
        local_context = lbl_803381B0;
        *(unsigned int *)(local_context + 0xA78) |= 0x08000000U;
        *(float *)(local_context + 0x1C00) = *(float *)(local_context + 0x1BFC) = lbl_80206FEC[0];
        *(float *)(local_context + 0x1B24) = lbl_80206F8C[0];
        *(float *)(local_context + 0x1AF4) = lbl_80206FF0[0];
        *(float *)(local_context + 0x1AF8) = lbl_80206FF4[0];
        *(float *)(local_context + 0x1AFC) = lbl_80206FF8[0];
        *(float *)(local_context + 0x1B00) = lbl_80206FFC[0];
        *(float *)(local_context + 0x1B04) = lbl_80207000[0];
        *(float *)(local_context + 0x1B08) = lbl_80207004[0];
        actor = fn_8009F844(2);
        if (actor)
            *(float *)(actor + 0x188) = lbl_80207008[0];
        ++p[0xCE];
        break;
    }
    case 8:
        if (*(float *)(context + 0x1B28) <= *(float *)(p + 0xA8))
            *(float *)(context + 0x1B28) += *(float *)(p + 0xA8) / lbl_8020700C[0];
        if (++*(short *)(p + 0xA2) <= 175) {
            *(float *)(audio + 0x18) += lbl_80207010[0];
        } else {
            *(short *)(p + 0xA2) = 540;
            ++p[0xCE];
        }
        break;
    case 9:
        if (--*(short *)(p + 0xA2) < 0) {
            fn_800050EC(0, 0, 1);
            actor = fn_8009F844(2);
            if (actor) {
                unsigned char *local_context = lbl_803381B0;
                *(Position *)(local_context + 0x1AF4) = *(Position *)(actor + 0x60);
                *(float *)(local_context + 0x1AF4) += lbl_80206FA8[0];
                *(float *)(local_context + 0x1AF8) += lbl_80206FA8[0];
                *(Position *)(local_context + 0x1B00) = *(Position *)(actor + 0x60);
                *(float *)(local_context + 0x1B00) += lbl_80206FD4[0];
                *(float *)(local_context + 0x1B04) += lbl_80206FC0[0];
                *(float *)(local_context + 0x1B24) = lbl_80207014[0];
                ++p[0xCE];
            }
        }
        break;
    }
}

void fn_80139298(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern const float lbl_80207018[], lbl_8020701C[], lbl_80207020[], lbl_80207024[], lbl_80207028[], lbl_8020702C[];
    unsigned char *p = event;
    unsigned char *actor = lbl_802C6280;
    unsigned char *motion = actor + 0xCC;
    switch (p[0xCD]) {
    case 0:
        fn_800F93A4(actor, 0x74, 0, 1, 5);
        *(float *)(motion + 0x38) = lbl_80207018[0];
        ++p[0xCD];
        break;
    case 1:
        if (*(float *)(actor + 0x18C) >= lbl_8020701C[0])
            *(float *)(actor + 0x18C) -= lbl_80207020[0];
        else
            ++p[0xCD];
        break;
    case 2:
        *(unsigned int *)(lbl_803381B0 + 0x118) |= 0x40000000U;
        ++p[0xCD];
        break;
    case 3:
        if (p[0x93]) {
            fn_800F93A4(actor, 0x76, 0, 0, 10);
            *(float *)(motion + 0x38) = lbl_80207024[0];
            ++p[0xCD];
        }
        break;
    case 4:
        ++p[0xCD];
    case 5:
        if (p[0xCE] == 4)
            *(float *)(actor + 0x18C) = lbl_80207028[0];
        if (*(short *)(p + 0x1A8) == 2) {
            ++p[0xCD];
            *(float *)(actor + 0x194) = lbl_8020702C[0];
        }
        break;
    case 6:
        if (*(short *)(p + 0xA0) < 90)
            ++p[0xCD];
        break;
    case 7:
        break;
    case 8:
        ++p[0x91];
        break;
    }
}

void fn_80139440(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8018B3E4(int, int, int, int);
    extern void fn_8018B2E8(int, int);
    extern void fn_801899D0(void);
    unsigned char *p = event;
    unsigned char *actor = lbl_802C6280;

    switch (p[0xCC]) {
    case 0:
        if (p[0x93] > 4) {
            fn_8018B3E4(0x480, 200, 0, 0);
            *(short *)(p + 0xA0) = 200;
            ++p[0xCC];
        }
        break;
    case 1:
        if (--*(short *)(p + 0xA0) < 0)
            ++p[0xCC];
        /* Fall through. */
    case 2:
        if (p[0x93] > 5)
            ++p[0xCC];
        break;
    case 3:
        if (--*(short *)(p + 0xA0) < 0) {
            *(short *)(p + 0x1A0) = 0;
            *(short *)(p + 0x1A4) = 0;
            *(short *)(p + 0xA0) = 900;
            ++p[0xCC];
        }
        break;
    case 4:
        if (*(short *)(p + 0x1A0) == 0) {
            fn_8018B2E8(0x412, 500);
            *(short *)(p + 0x1A0) = 1;
        }
        if (*(short *)(p + 0xA0) == 700) {
            fn_8018B2E8(0x413, 500);
            ++p[0xCC];
        }
        /* Fall through. */
    case 5:
        if (*(short *)(p + 0xA0) == 420) {
            fn_8018B2E8(0x414, 380);
            ++p[0xCC];
        }
        --*(short *)(p + 0xA0);
        break;
    case 6:
        if (--*(short *)(p + 0xA0) == 25) {
            unsigned char *context = lbl_803381B0;
            *(short *)(p + 0x1A0) = 0;
            *(unsigned int *)(context + 0x118) |= 0x10000000U;
            *(short *)(p + 0xA0) = 620;
            ++p[0xCC];
        }
        break;
    case 7:
        if (*(short *)(p + 0x1A0) == 0) {
            fn_800F93A4(actor, 0x7A, 0, 0, 5);
            *(unsigned int *)(actor + 0x17C) &= ~0x01F80000U;
            *(unsigned int *)(actor + 0x17C) |= 0x00900000U;
            *(short *)(p + 0x1A0) = 1;
        }
        if (*(short *)(p + 0xA0) == 600) {
            fn_8018B2E8(0x415, 300);
            *(short *)(p + 0x1A8) = 1;
        }
        if (*(short *)(p + 0xA0) == 440) {
            do {
                fn_800F93A4(actor, 0x7B, 0, 0, 5);
            } while (0);
            fn_8018B2E8(0x416, 300);
            ++p[0xCC];
        }
        /* Fall through. */
    case 8:
        if (*(short *)(p + 0xA0) == 280)
            fn_800F93A4(actor, 0x7C, 0, 0, 5);
        if (*(short *)(p + 0xA0) == 260) {
            fn_8018B2E8(0x417, 260);
            ++p[0xCC];
        }
        /* Fall through. */
    case 9:
        if (*(short *)(p + 0xA0) == 20) {
            *(unsigned int *)(actor + 0x17C) &= ~0x00800000U;
            *(unsigned int *)(actor + 0x17C) |= 0x01100000U;
            fn_800F93A4(actor, 0x7D, 0, 0, 5);
        }
        if (*(short *)(p + 0xA0) == 5) {
            *(unsigned int *)(actor + 0x17C) &= ~0x01000000U;
            *(unsigned int *)(actor + 0x17C) |= 0x00900000U;
            fn_800F93A4(actor, 0x7E, 0, 0, 5);
        }
        if (--*(short *)(p + 0xA0) < -35) {
            *(short *)(p + 0xA0) = 220;
            fn_800F93A4(actor, 0x7F, 0, 0, 0);
            ++p[0xCC];
        }
        break;
    case 10:
        if (*(short *)(p + 0xA0) == 80) {
            *(unsigned int *)(lbl_803381B0 + 0x118) &= ~0x10000000U;
            fn_801899D0();
        }
        if (*(short *)(p + 0xA0) == 200) {
            fn_8018B2E8(0x418, 340);
            *(short *)(p + 0x1A8) = 2;
        }
        if (*(short *)(p + 0xA0) == 135) {
            *(unsigned int *)(actor + 0x17C) &= ~0x00800000U;
            *(unsigned int *)(actor + 0x17C) &= ~0x00100000U;
            *(unsigned int *)(actor + 0x17C) |= 0x01200000U;
            fn_800F93A4(actor, 0x80, 0, 0, 5);
        }
        if (*(short *)(p + 0xA0) == 91)
            fn_800F93A4(actor, 0x81, 0, 1, 5);
        if (--*(short *)(p + 0xA0) < 0) {
            *(short *)(p + 0x1A0) = 0;
            *(short *)(p + 0xA0) = 1620;
            ++p[0xCC];
        }
        break;
    case 11:
        if (*(short *)(p + 0xA0) == 1540) {
            *(unsigned int *)(actor + 0x17C) |= 0x00900000U;
            *(unsigned int *)(actor + 0x17C) &= ~0x01000000U;
            *(unsigned int *)(actor + 0x17C) &= ~0x00200000U;
            fn_800F93A4(actor, 0x82, 0, 1, 60);
        }
        if (*(short *)(p + 0x1A0) == 0)
            *(short *)(p + 0x1A0) = 1;
        if (*(short *)(p + 0xA0) == 1590)
            fn_8018B2E8(0x419, 340);
        if (*(short *)(p + 0xA0) == 1380) {
            fn_8018B2E8(0x41A, 350);
            ++p[0xCC];
        }
        /* Fall through. */
    case 12:
        if (*(short *)(p + 0xA0) == 1080) {
            fn_8018B2E8(0x41B, 310);
            ++p[0xCC];
        }
        /* Fall through. */
    case 13:
        if (*(short *)(p + 0xA0) == 650) {
            fn_8018B2E8(0x41C, 340);
            ++p[0xCC];
        }
        /* Fall through. */
    case 14:
        if (*(short *)(p + 0xA0) == 380) {
            fn_8018B2E8(0x41D, 340);
            ++p[0xCC];
        }
        /* Fall through. */
    case 15:
        if (*(short *)(p + 0xA0) == 260)
            fn_8018B2E8(0x41E, 60);
        if (--*(short *)(p + 0xA0) <= 139)
            ++p[0x91];
        break;
    }
}

void fn_801399C8(void *event)
{
    typedef struct { float x, y, z; } Position;
    typedef struct {
        int id, model, kind, variant;
        float angle;
        int slot;
        Position position;
        unsigned int flags;
        int tail;
    } SpawnRecord;
    struct Effect {
        unsigned char before_scale[0x98];
        float scale;
        unsigned char before_flag[0x10B - 0x9C];
        unsigned char flag;
    };
    extern const SpawnRecord lbl_80207030;
    extern const Position lbl_8020705C[], lbl_80207068[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_80338234, *lbl_80338230;
    extern void *memset_like();
    extern int fn_80005378(int, int, float);
    extern void fn_80005490(short);
    extern void fn_8013A2D4(void *);
    extern void fn_8013AB2C(void);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_8019D768(float *, float *);
    extern void *fn_800C5228(int, int, float *, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void *fn_8009F350(void *);
    extern void fn_8013ACAC(void *, void (*)(), int, int, float);
    extern void fn_8013AC74(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_8009F844(int);
    extern void fn_800A2464(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_8013A550(void *);
    extern double func_801B527C(double), func_801B5398(double);
    extern int fn_8019D630(void);
    SpawnRecord spawn = lbl_80207030;
    Position position = lbl_8020705C[0];
    Position rotation;
    Position output;
    Position copy;
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = 0;
    struct Effect *effect;
    memset_like(&rotation, 0, 12);
    output = lbl_80207068[0];

    switch (p[0x93]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x118) & 0x20000000U) {
            *(short *)(p + 0x9C) = 150;
            ++p[0x93];
            p[0x95] = fn_80005378(2, -1, 10.0f);
        }
        break;
    case 1:
        *(float *)(p + 0xB0) -= 1.0f;
        if (*(float *)(p + 0xB0) < 0.0f)
            fn_8013A2D4(p);
        fn_8013AB2C();
        if (--*(short *)(p + 0x9C) < 0) {
            fn_80005490(p[0x95]);
            ++p[0x93];
        }
        break;
    case 2:
        fn_80005378(0, 0, 0.0f);
        if (p[0xCE] == 3) {
            for (actor = *(unsigned char **)(lbl_803381B0 + 0xC78); actor; actor = *(unsigned char **)(actor + 0x784)) {
                if (actor[0x94] == 0x10) {
                    actor[0x92] = 2;
                    actor[0x93] = 0;
                }
            }
            *(short *)(p + 0x9C) = 70;
            ++p[0x93];
        }
        break;
    case 3:
        if (--*(short *)(p + 0x9C) < 0) {
            fn_800067D0(0, 0x80000, &position, &rotation, 0, &output, 0, 0);
            copy = output;
            fn_8019D768((float *)&copy, (float *)&output);
            effect = fn_800C5228(0x252, 1, (float *)&output, 0x1B);
            lbl_80338234 = (void *)effect;
            if (effect) {
                effect->flag = 8;
                effect->scale = 1.0f;
                lbl_80338230 = lbl_80338234;
            }
            actor = *(unsigned char **)(lbl_803381B0 + 0xC78);
            *(short *)(p + 0x9C) = 70;
            ++p[0x93];
        }
        break;
    case 4:
        if (*(short *)(p + 0x9C) == 58) {
            fn_800067D0(0, 0x80000, &position, &rotation, 0, &output, 0, 0);
            copy = output;
            fn_8019D768((float *)&copy, (float *)&output);
            effect = fn_800C5228(0x252, 1, (float *)&output, 0x1B);
            lbl_80338234 = (void *)effect;
            if (effect) {
                effect->flag = 8;
                effect->scale = 1.0f;
                lbl_80338230 = lbl_80338234;
            }
        }
        fn_800067D0(0, 0x80000, &position, &rotation, 0, &output, 0, 0);
        copy = output;
        fn_8019D768((float *)&copy, (float *)&output);
        *(Position *)(lbl_80338230 + 0x40) = output;
        if (--*(short *)(p + 0x9C) == 30)
            fn_800E28FC(0x14000000, -1, 0, 15, 0);
        if (*(short *)(p + 0x9C) == 60) {
            fn_800E28FC(0x14000000, 0, -1, 30, 0);
            actor = fn_8009F350(&spawn);
            if (actor) {
                fn_8013ACAC(actor, fn_8013AC74, 60, 0, 3.0f);
                *(Position *)(actor + 0x60) = *(Position *)(actor + 0x184) = spawn.position;
                *(float *)(actor + 0x2D4) = spawn.position.y;
                actor[0x90] = 6;
                fn_800E348C(actor, 9, 0, 0x11, 0);
                *(unsigned int *)(actor + 0x7A8) &= ~1U;
            }
        }
        if (*(short *)(p + 0x9C) < 0) {
            actor = fn_8009F844(2);
            if (actor) {
                *(float *)(p + 0xBC) = 4000.0f;
                *(float *)(p + 0xB8) = -1200.0f;
                *(float *)(p + 0xBC) -= *(float *)(actor + 0x18C);
                *(float *)(p + 0xB8) -= *(float *)(actor + 0x188);
                *(float *)(p + 0xBC) /= 150.0f;
                *(float *)(p + 0xB8) /= 150.0f;
                ++p[0x93];
                *(short *)(p + 0x9E) = 150;
                *(short *)(p + 0x1A0) = 0;
            }
        }
        break;
    case 5:
        if (*(short *)(p + 0x1A0) == 0)
            *(short *)(p + 0x1A0) = 1;
        actor = fn_8009F844(2);
        if (actor && p[0xCC] > 1) {
            if (*(int *)(actor + 0x8B4))
                fn_800A2464(actor);
            *(float *)(actor + 0x18C) += *(float *)(p + 0xBC);
            *(float *)(actor + 0x188) += *(float *)(p + 0xB8);
            --*(short *)(p + 0x9E);
            *(float *)(actor + 0x194) += fn_800E9358(actor + 0x60, player + 0x60,
                *(float *)(actor + 0x70), 0.104719758f);
            if (*(float *)(player + 0x18C) > *(float *)(actor + 0x18C)) {
                *(float *)(player + 0x1DC) = *(float *)(player + 0x194) = 3.1415927f;
            }
            if (*(short *)(p + 0x9E) < 0)
                ++p[0x93];
        }
        break;
    case 6:
        actor = fn_8009F844(2);
        break;
    }
    fn_8013A550(p);
    if (actor && actor[0x94] == 2) {
        if (p[0xCE] <= 5 && p[0x93] > 5) {
            unsigned char *context;
            double y;
            double x;
            *(short *)(actor + 0xA2) += 2;
            y = *(float *)(actor + 0x188);
            *(float *)(actor + 0x188) = y + func_801B527C(
                (*(short *)(actor + 0xA2) * 2) * 3.1415927f / 180.0f) * 3.0;
            x = *(float *)(actor + 0x184);
            {
                double cosine = func_801B5398(
                    *(short *)(actor + 0xA2) * 3.1415927f / 180.0f);
                context = lbl_803381B0;
                *(float *)(actor + 0x184) = x + cosine * 6.0;
            }
            *(Position *)(context + 0x1AF4) = *(Position *)(actor + 0x60);
            *(float *)(context + 0x1AF8) += 80.0f;
            *(unsigned int *)(actor + 0x7A8) &= ~1U;
        } else if (p[0xCC] > 1 && p[0x93] == 5) {
            double y;
            double x;
            *(short *)(actor + 0xA2) += 3;
            y = *(float *)(actor + 0x188);
            *(float *)(actor + 0x188) = y + func_801B527C(
                (*(short *)(actor + 0xA2) * 2) * 3.1415927f / 180.0f) * 2.0;
            x = *(float *)(actor + 0x184);
            *(float *)(actor + 0x184) = x + func_801B5398(
                *(short *)(actor + 0xA2) * 3.1415927f / 180.0f) * 4.0;
            *(unsigned int *)(actor + 0x7A8) &= ~1U;
        } else {
            float y = *(float *)(actor + 0x188);
            *(float *)(actor + 0x188) = y + func_801B5398(
                *(short *)(actor + 0xA2) * 3.1415927f / 180.0f);
            *(short *)(actor + 0xA2) += (unsigned char)((unsigned int)fn_8019D630() % 3U) + 3;
            *(unsigned int *)(actor + 0x7A8) |= 1U;
        }
    }
}

void fn_8013A2D4(void *event)
{
    unsigned char **effect_ref;
    typedef struct { unsigned int words[11]; } SpawnRecord;
    typedef struct { float x, y, z; } Position;
    extern const SpawnRecord lbl_802070C8, lbl_802070F4;
    extern void *fn_8009F844(int kind);
    extern void *fn_8009F350(void *record);
    extern void *fn_800F4758(void *record);
    extern int fn_8019D630(void);
    extern void fn_800EA618(void *destination, void *object, int index);
    SpawnRecord first = lbl_802070C8;
    SpawnRecord second = lbl_802070F4;
    unsigned char *p = event;
    unsigned char *actor = fn_8009F844(0x49);
    unsigned char *effect;
    unsigned char *object;
    short count;

    if (actor) {
        for (count = 0; count < 2; count++) {
            if (*(float *)(p + 0xA8) < 25.0f) {
                effect = fn_8009F350(&first);
                if (effect) {
                    object = fn_800F4758(&second);
                    if (object) {
                        *(Position *)(object + 0x184) = *(Position *)(actor + 0x184);
                        *(float *)(object + 0x188) += (int)(unsigned char)((unsigned int)fn_8019D630() % 80) - 35;
                        effect_ref = &effect;
                        fn_800EA618(*effect_ref + 0x250, object, 0);
                        *(float *)(p + 0xB0) = (int)(unsigned char)((unsigned int)fn_8019D630() % 15) + 3;
                        *(float *)(p + 0xA8) += 1.0f;
                    } else {
                        *(unsigned int *)(effect + 0x7A8) |= 0x80000000U;
                    }
                }
            }
        }
    }
}

void fn_8013A550(void *unused)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8013B9D0(void *event);
    unsigned char *event = *(unsigned char **)(lbl_803381B0 + 0xC78);

    while (event) {
        if (event[0x94] == 0x10) {
            event[0x90] = 6;
            if (*(int *)(event + 0x7A8) >= 0) {
                fn_8013B9D0(event);
            }
        }
        event = *(unsigned char **)(event + 0x784);
    }
}

void fn_8013A5B8(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F844(int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern const float lbl_80207134[], lbl_80207138[], lbl_8020713C[], lbl_80207140[];
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = fn_8009F844(2);

    switch (*(short *)(p + 0x1A4)) {
    case 0x1BF:
    case 0x1C2:
    case 0x1C5:
    case 0x1C8:
        if (actor) {
            fn_800E348C(actor, 16, 0, 0, 3);
            *(float *)(actor + 0x104) = lbl_80207134[0];
        }
        break;
    case 0x1CB:
        if (actor) {
            fn_800E348C(actor, 7, 0, 1, 15);
            *(float *)(actor + 0x104) = lbl_80207138[0];
        }
        break;
    case 0x1DF:
        if (actor) {
            fn_800E348C(actor, 1, 0, 1, 15);
        }
        break;
    case 0x309:
    case 0x30C:
    case 0x30F:
    case 0x312:
        if (actor) {
            fn_800E348C(actor, 16, 0, 0, 3);
            *(float *)(actor + 0x104) = lbl_80207134[0];
        }
        break;
    case 0x316:
        if (actor) {
            fn_800E348C(actor, 7, 0, 1, 15);
            *(float *)(actor + 0x104) = lbl_80207138[0];
        }
        break;
    case 0x348:
    case 0x34B:
    case 0x34E:
        if (actor) {
            fn_800E348C(actor, 16, 0, 1, 3);
            *(float *)(actor + 0x104) = lbl_80207134[0];
        }
        break;
    case 0x352:
        if (actor) {
            fn_800E348C(actor, 1, 0, 1, 8);
            *(float *)(actor + 0x104) = lbl_80207138[0];
        }
        break;
    case 0x35A:
    case 0x35D:
    case 0x360:
    case 0x363:
        if (actor) {
            fn_800E348C(actor, 16, 0, 0, 3);
            *(float *)(actor + 0x104) = lbl_80207134[0];
        }
        break;
    case 0x366:
        if (actor) {
            do {
                fn_800F93A4(player, 0, 0, 1, 0);
                fn_800E348C(actor, 7, 0, 1, 15);
            } while (0);
            *(float *)(actor + 0x104) = lbl_80207138[0];
        }
        break;
    case 0x3D2:
        if (actor) {
            fn_800E348C(actor, 1, 0, 1, 15);
        }
        break;
    case 0x930:
    case 0x933:
    case 0x936:
    case 0x939:
        if (actor) {
            fn_800E348C(actor, 16, 0, 0, 2);
            *(float *)(actor + 0x104) = lbl_80207134[0];
        }
        break;
    case 0x93C:
        if (actor) {
            fn_800E348C(actor, 7, 0, 1, 15);
            *(float *)(actor + 0x104) = lbl_80207138[0];
        }
        break;
    case 0x950:
        if (actor) {
            fn_800E348C(actor, 1, 0, 1, 15);
        }
        break;
    case 0x17C:
    case 0x2D0:
    case 0x901:
    case 0x9D8:
        if (actor) {
            fn_800E348C(actor, 7, 0, 1, 15);
        }
        break;
    case 0x9F3:
    case 0x9F6:
    case 0x9F9:
    case 0x9FC:
        if (actor) {
            fn_800E348C(actor, 16, 0, 0, 3);
            *(float *)(actor + 0x104) = lbl_80207134[0];
        }
        break;
    case 0x9FF:
        if (actor) {
            fn_800E348C(actor, 7, 0, 1, 15);
            *(float *)(actor + 0x104) = lbl_80207138[0];
        }
        break;
    case 0xA1E:
    case 0xA21:
    case 0xA24:
        if (actor) {
            fn_800E348C(actor, 16, 0, 0, 3);
            *(float *)(actor + 0x104) = lbl_80207134[0];
        }
        break;
    case 0xA27:
        if (actor) {
            fn_800E348C(actor, 1, 0, 1, 15);
            *(float *)(actor + 0x104) = lbl_80207134[0];
        }
        break;
    case 0xA8C:
        if (actor) {
            fn_800E348C(actor, 7, 0, 1, 2);
            *(float *)(actor + 0x104) = lbl_80207138[0];
        }
        break;
    case 0xAF0:
        if (actor) {
            fn_800E348C(actor, 1, 0, 1, 10);
            *(float *)(actor + 0x104) = lbl_80207138[0];
        }
        break;
    }
    if (actor) {
        if (*(short *)(p + 0x1A4) > 2600 && *(short *)(p + 0x1A4) < 2700)
            *(float *)(actor + 0x188) -= lbl_8020713C[0];
        if (*(short *)(p + 0x1A4) > 2700 && *(short *)(p + 0x1A4) < 2800)
            *(float *)(actor + 0x188) += lbl_80207140[0];
    }
}

void fn_8013AB2C(void)
{
    typedef struct { float x, y, z; } Position;
    extern int fn_8019D630(void);
    extern void *fn_8009F844(int kind);
    extern float fn_8019D704(void);
    extern float fn_8019D6A4(void);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    unsigned char *actor;
    unsigned char *effect;
    Position position;
    Position output;
    int count;

    if (fn_8019D630() & 1) {
        actor = fn_8009F844(0x49);
        if (actor) {
            for (count = 0; count < 1; count++) {
                position = *(Position *)(actor + 0x184);
                position.z -= 20.0f;
                position.y += fn_8019D704() * 100.0f;
                position.x += fn_8019D704() * 40.0f;
                fn_800067D0(*(signed char *)(actor + 0x794), 0x80000,
                    &position, actor + 0x190, 0, &output, 0, 0);
                effect = fn_800C513C(0x128, 1, &output.x);
                if (effect) {
                    *(float *)(effect + 0x98) = 1.3f;
                    *(float *)(effect + 0x60) -= fn_8019D6A4() * 5.0f;
                }
            }
        }
    }
}

void fn_8013AC74(void *object)
{
    typedef struct { unsigned char bytes[11]; } LocalTable;
    extern const LocalTable lbl_80207158;
    LocalTable table = lbl_80207158;
}

void fn_8013ACAC(void *object, void (*callback)(), int arg2, int arg3, float arg4) {
}

void fn_8013ACB0(void *event)
{
    extern int fn_8009F7C4(int kind);
    extern int fn_80190A04(void *event, int, int, int, int);
    unsigned char *p = event;

    switch (p[0x90]) {
    case 0:
        if (fn_8009F7C4(2)) {
            p[0x91] = 0;
            p[0x92] = 0;
            p[0x90]++;
        }
        break;
    case 1:
        fn_80190A04(event, 1, 0, 2, 0);
        break;
    }
}

void fn_8013AD30(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018E5C4(int arg0, int arg1, int arg2);
    extern void fn_8018EC5C(int arg0, int arg1);

    switch (((unsigned char *)event)[0x90]) {
    case 0:
        *(float *)(lbl_803381B0 + 0x52424) = -2550.0f;
        ++((unsigned char *)event)[0x90];
        break;
    case 1:
        fn_8018E5C4(0, -1, 0);
        fn_8018EC5C(0, 0);
        break;
    }
}

void fn_8013ADA4(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern const Position lbl_8020716C;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F844(int kind);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void fn_8013AFE0(void *);
    extern void fn_8012A1C0(int);
    extern int fn_80192A6C(void);
    extern void fn_8018A744(void *, int);
    extern void fn_8019C7CC(void *);
    extern void fn_801894D8(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8019CF9C(void *);
    unsigned char *p = event;
    unsigned char *actor = lbl_802C6280;
    unsigned char *other = fn_8009F844(2);
    Position position = lbl_8020716C;

    switch (p[0x90]) {
    case 0:
        fn_8018A344(1, 3);
        fn_8009FEC0(2, 3, 6);
        fn_8009FEC0(0x48, 3, 6);
        fn_8009FEC0(0x49, 3, 6);
        fn_8009FEC0(0xDC, 4, 6);
        fn_8009FEC0(0xDC, 4, 6);
        if (other) {
            *(Position *)(other + 0x184) = position;
            *(float *)(other + 0x2EC) = 3.1415927f;
            *(float *)(other + 0x194) = 3.1415927f;
            fn_800FE8C0(other, 6, 0);
            fn_800E348C(other, 10, 0, 0, 11);
        }
        p[0x90]++;
        fn_8012A478();
        break;
    case 1:
        if (fn_8012A4B0()) {
            fn_8012A368(0x34);
            p[0x90]++;
        }
        break;
    case 2:
        fn_8013AFE0(event);
        break;
    case 3:
        fn_8012A1C0(0);
        p[0x90]++;
    case 4:
        if (other)
            fn_800FE8C0(other, 1, 0);
        fn_80192A6C();
        *(float *)(actor + 0x2EC) = 0.0f;
        *(float *)(actor + 0x194) = 0.0f;
        *(unsigned int *)(lbl_803381B0 + 0xC5C) |= 0x80000000U;
        fn_8018A744(event, 1);
        fn_8019C7CC(*(void **)(p + 0xD8));
        fn_8019C7CC(*(void **)(p + 0xDC));
        fn_801894D8(1);
        p[0x90]++;
    case 5:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 3);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_8013AFE0(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern const Position lbl_80207180[];
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void *memset_like();
    extern int fn_8018AC50(void *, void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_801894D8(int);
    extern int fn_80188E78(void *, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8019C7CC(void *);
    extern int fn_80192A6C(void);
    extern void fn_800E0744(int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern float fn_8019D704(void);
    extern float fn_8019D6A4(void);
    extern void *fn_800C513C(int, int, float *);
    extern float fn_800E9358(void *, void *, float, float);
    unsigned char *p = event;
    unsigned char *actor = lbl_802C6280;
    Position position = lbl_80207180[0];
    Position rotation;
    Position output;
    int result;
    signed char i;

    memset_like(&rotation, 0, 12);
    result = fn_8018AC50(p, &position, &rotation);
    if (result) {
        fn_800FE8C0(p, 3, 0);
        fn_801894D8(1);
        return;
    }
    switch (p[0x91]) {
    case 0:
        if (fn_80188E78(p, 0))
            ++p[0x91];
        break;
    case 1: {
        unsigned char *context;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(5600.0f, *(float *)(actor + 0x1A0),
            10943.0f, -0.08f, 5.2f, 510.0f);
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xA78) |= 0x08000000U;
        *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = 0.2f;
        *(Position *)(context + 0x1AF4) = *(Position *)(actor + 0x19C);
        *(short *)(p + 0x9C) = 0;
        ++p[0x91];
        fn_800F93A4(actor, 6, 0, 0, 5);
        *(float *)(actor + 0x7EC) = 25.0f;
        *(float *)(p + 0xA4) = (*(float *)(actor + 0x18C) - position.z) / 130.0f;
        *(short *)(p + 0x9C) = 0;
        ++p[0x91];
        break;
    }
    case 3:
        *(float *)(actor + 0x18C) -= 9.0f;
        if (*(float *)(actor + 0x7EC) > 0.0f) {
            *(float *)(actor + 0x7EC) += 1.6f;
            *(Position *)(lbl_803381B0 + 0x1AF4) = *(Position *)(actor + 0x19C);
        }
        if (*(short *)(p + 0x9C) <= 49)
            goto tick;
        *(float *)(actor + 0x18C) = 2730.0f;
        *(float *)(actor + 0x188) = -1400.0f;
        *(short *)(p + 0x9C) = 83;
        fn_8019C7CC(*(void **)(p + 0xD8));
        fn_8019C7CC(*(void **)(p + 0xDC));
        if (!fn_80192A6C()) {
            *(unsigned int *)(actor + 0x17C) &= ~0x20000000U;
            *(unsigned int *)(actor + 0x17C) |= 0x50000000U;
        }
        fn_800E0744(0);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(3688.0f, -1606.0f, 11498.0f, -0.03f, 6.84f, 250.0f);
        ++p[0x91];
    case 4:
        if (*(short *)(p + 0x9C) > 49)
            *(float *)(actor + 0x18C) -= 8.0f;
    tick:
        ++*(short *)(p + 0x9C);
        if (*(float *)(actor + 0x188) == *(float *)(actor + 0x2D4))
            ++p[0x91];
        break;
    case 5:
        for (i = 0; i < 4; ++i) {
            unsigned char *effect;
            fn_800067D0(*(signed char *)(actor + 0x794),
                *(unsigned int *)(actor + 0x8C) & 0x80000U,
                actor + 0x60, actor + 0x6C, 0, &output, 0, 0);
            output.x += fn_8019D704() * 20.0f;
            output.z += fn_8019D704() * 20.0f;
            output.y += fn_8019D6A4() * 10.0f;
            effect = fn_800C513C(0x128, 1, &output.x);
            if (effect) {
                *(float *)(effect + 0x98) = 0.8f;
                *(float *)(effect + 0x5C) = 1.0f;
            }
        }
        fn_800F93A4(actor, 1, 0, 1, 5);
        *(short *)(p + 0x9C) = 0;
        ++p[0x91];
        break;
    case 6:
        if (++*(short *)(p + 0x9C) > 20) {
            unsigned char *context;
            do {
                fn_800F93A4(actor, 0, 0, 1, 15);
                *(Position *)(p + 0xB4) = *(Position *)(actor + 0x184);
                *(float *)(p + 0xBC) += 200.0f;
                fn_800050EC(0, 0, 1);
                fn_80004FF8(*(float *)(actor + 0x60) + 0.0f,
                    *(float *)(actor + 0x64) + 200.0f,
                    *(float *)(actor + 0x68) + 0.0f,
                    0.148353f, 4.712389f - *(float *)(actor + 0x70), 560.0f);
                context = lbl_803381B0;
                *(float *)(context + 0x1AF4) += 110.0f;
                *(float *)(context + 0x1B00) += 209.99998f;
                *(unsigned int *)(context + 0xA78) |= 0x08000000U;
                *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = 0.2f;
            } while (0);
            *(short *)(p + 0x9C) = 0;
            ++p[0x91];
        }
        break;
    case 7:
        *(float *)(actor + 0x194) += fn_800E9358(actor + 0x184, p + 0xB4,
            *(float *)(actor + 0x194), 0.31415927f);
        if (++*(short *)(p + 0x9C) > 15)
            ++p[0x90];
        break;
    }
}

void fn_8013B574(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *event);
    extern void (*lbl_8023E534[])(void *event);

    if (*(unsigned int *)(lbl_803381B0 + 0x118) & 0x04000000U) {
        fn_8019CF9C(event);
    } else {
        lbl_8023E534[((unsigned char *)event)[0x90]](event);
    }
}

void fn_8013B5C4(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_8018A344(int, int);
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    typedef struct {
        unsigned char pad0[0x8C];
        unsigned int flags;
        unsigned char pad90[0x18C - 0x90];
        float value;
        unsigned char pad190[0x7A8 - 0x190];
        unsigned int state;
    } Entity;
    Entity *entity = (Entity *)lbl_802C6280;

    fn_8018A344(1, 0);
    fn_800F93A4((unsigned char *)entity, 2, 0, 1, 0);
    entity->state |= 0x20;
    entity->value = 100.0f;
    entity->flags &= ~0x1000U;
    ((unsigned char *)event)[0x90] = 1;
}

void fn_8013B644(void *event)
{
    extern void *fn_800F49B4(int id);
    extern void fn_8018A744(void *event, int flags);
    extern void fn_8019CF9C(void *event);
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;

    typedef struct {
        unsigned char pad0[0x8C];
        unsigned int flags;
        unsigned char pad1[0x188 - 0x90];
        float y;
        unsigned char pad2[0x7A8 - 0x18C];
        unsigned int flags7a8;
    } LocalActor;
    typedef struct {
        unsigned char pad[0x118];
        unsigned int flags118;
    } LocalContext;

    ((LocalActor *)fn_800F49B4(0xBA))->y = -2200.0f;
    ((LocalActor *)lbl_802C6280)->flags |= 0x1000U;
    ((LocalActor *)lbl_802C6280)->flags7a8 &= ~0x20U;
    ((LocalContext *)lbl_803381B0)->flags118 |= 0x04000000U;
    fn_8018A744(event, 1);
    fn_8019CF9C(event);
}

void fn_8013B6C4(void *event)
{
    typedef struct { float x, y, z; } Position;
    extern const Position lbl_80207210;
    extern const float lbl_8020721C[], lbl_80207220[], lbl_80207224[];
    extern const float lbl_80207228[], lbl_8020722C[], lbl_80207230[];
    extern const float lbl_80207234[], lbl_80207238[], lbl_8020723C[];
    extern const float lbl_80207240[], lbl_80207244[], lbl_80207248[];
    extern const float lbl_8020724C[], lbl_80207250[], lbl_80207254[];
    extern const float lbl_80207258[], lbl_8020725C[];
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern int fn_8018AC50(void *, void *, void *);
    extern int fn_8012A0C4(int, int);
    extern int fn_801208B0(int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_800F49B4(int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800C513C(int, int, float *);
    Position position = lbl_80207210;
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *context;
    Position effectPosition;

    if (fn_8018AC50(event, &position, 0)) {
        if (fn_8012A0C4(1, 6))
            fn_801208B0(*(int *)(p + 0x1C0));
        if (fn_8012A0C4(1, 8))
            fn_801208B0(*(int *)(p + 0x1C0));
        fn_800FE8C0(event, 2, 0);
    } else {
        switch (p[0x91]) {
        case 0: {
            unsigned char *object;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020721C[0], lbl_80207220[0], lbl_80207224[0],
                lbl_80207228[0], lbl_8020722C[0], lbl_80207230[0]);
            object = fn_800F49B4(0xBA);
            *(void **)(p + 0xD8) = object;
            if (object) {
                *(float *)(object + 0xB0) = lbl_80207234[0];
                p[0x91]++;
            } else {
                p[0x91] = 4;
            }
            break;
        }
        case 1:
            fn_800050EC(0, 0, 1);
            fn_80004FF8(lbl_80207238[0], lbl_8020723C[0], lbl_80207240[0],
                lbl_80207244[0], lbl_80207248[0], lbl_80207230[0]);
            context = lbl_803381B0;
            *(float *)(context + 0x1C00) = *(float *)(context + 0x1BFC) = lbl_8020724C[0];
            *(unsigned int *)(context + 0xA78) |= 0x08000000;
            *(float *)(player + 0x188) = lbl_80207234[0];
            *(float *)(player + 0x18C) += lbl_80207250[0];
            if (*(float *)(player + 0x18C) > lbl_80207254[0]) {
                do {
                    fn_800F93A4(player, 0, 0, 1, 10);
                } while (0);
                p[0x91]++;
                *(int *)(p + 0x1C0) = fn_80129D10(1, 6);
            }
            break;
        case 2: {
            unsigned char *actor = *(unsigned char **)(p + 0xD8);
            if (*(float *)(actor + 0x188) > lbl_80207234[0]) {
                *(float *)(actor + 0x188) -= lbl_80207258[0];
            } else {
                unsigned char *node;
                unsigned char *effect;
                *(int *)(p + 0x1C4) = fn_80129D10(1, 8);
                node = fn_8019D610(*(void **)(*(unsigned char **)(p + 0xD8) + 0x84), 0);
                effectPosition.x = *(float *)(node + 0x60);
                effectPosition.y = *(float *)(node + 0x64);
                effectPosition.z = *(float *)(node + 0x68);
                fn_801C8A50((float *)node, (float *)&effectPosition, (float *)&effectPosition);
                effect = fn_800C513C(0x204, 1, (float *)&effectPosition);
                if (effect) {
                    *(unsigned int *)(effect + 0xD0) |= 0x2000;
                    *(float *)(effect + 0x9C) = lbl_8020725C[0];
                }
                *(short *)(p + 0x9C) = 40;
                p[0x91]++;
            }
            break;
        }
        case 3:
            if (--*(short *)(p + 0x9C) < 0)
                p[0x91] = 4;
            break;
        case 4:
            p[0x90] = 2;
            break;
        }
    }
}

void fn_8013B9D0(void *event)
{
    extern void (*lbl_8023E540[])(void *event);
    lbl_8023E540[((unsigned char *)event)[0x91]](event);
}

void fn_8013BA08(void *event)
{
    extern void *fn_8009F844(int kind);
    extern float fn_8019D6A4(void);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    unsigned char *p = event;

    if (fn_8009F844(0x49)) {
        *(unsigned int *)(p + 0x8C) &= ~0x700U;
        *(float *)(p + 0x7BC) = fn_8019D6A4() * 14.0f - 5.0f;
        *(float *)(p + 0x7C0) = fn_8019D6A4() * 5.0f + 6.0f;
        *(float *)(p + 0x7B8) = fn_8019D6A4() * 10.0f - 5.0f;
        *(float *)(p + 0x7AC) = 0.0f;
        *(float *)(p + 0x7B0) = -700.0f;
        *(float *)(p + 0x7B4) = 4700.0f;
        fn_800E348C(p, 1, *(unsigned short *)(p + 0x98), 0x11, 6);
        p[0x91]++;
    }
}

void fn_8013BAE0(void *event)
{
    extern void (*lbl_8023E54C[])(void *event);
    extern const float lbl_8020727C[];
    extern int fn_800E36CC(unsigned char *entity);

    lbl_8023E54C[((unsigned char *)event)[0x92]](event);
    if (((unsigned char *)event)[0x92] != 0) {
        *(float *)((unsigned char *)event + 0xA8) *= lbl_8020727C[0];
    }
    fn_800E36CC(event);
}

void fn_8013BB4C(void *event)
{
    extern void *memset_like();
    extern void fn_801C8A50(float *, float *, float *);
    extern int fn_80189E50(int index, float *position);
    unsigned char *p = event;
    struct { float x, y, z; } position;
    register float *output = (float *)&position;

    memset_like(output, 0, 12);

    *(float *)(*(unsigned char **)(p + 0x250) + 0x184) += *(float *)(p + 0x7B8);
    *(float *)(*(unsigned char **)(p + 0x250) + 0x188) += *(float *)(p + 0x7BC);
    *(float *)(*(unsigned char **)(p + 0x250) + 0x18C) -= *(float *)(p + 0x7C0);
    fn_801C8A50(*(float **)(p + 0x250), (float *)(p + 0x60), output);
    if (fn_80189E50(0, output)) {
        p[0x91] = 2;
    }
    if (fn_80189E50(1, output)) {
        p[0x92] = 1;
    }
}

void fn_8013BC10(void *event)
{
    extern float fn_8019D6A4(void);
    extern int fn_8019D630(void);
    unsigned char *p = event;

    switch (p[0x93]) {
    case 0:
        *(float *)(p + 0x194) = -1.5707964f;
        *(float *)(p + 0x70) = -1.5707964f;
        *(float *)(p + 0xA4) = fn_8019D6A4() + 0.8f;
        *(float *)(p + 0xA8) = fn_8019D6A4() * 3.0f + 1.0f;
        *(float *)(p + 0xAC) = (unsigned char)(fn_8019D630() % 100U) + 150;
        if ((fn_8019D630() & 1) == 0) {
            *(float *)(p + 0xA8) = -*(float *)(p + 0xA8);
            *(float *)(p + 0x194) = 1.5707964f;
            *(float *)(p + 0x70) = 1.5707964f;
        }
        p[0x93]++;
        break;
    case 1:
        if (*(float *)(p + 0x68) > -*(float *)(p + 0xAC)) {
            *(float *)(p + 0x18C) = *(float *)(p + 0x18C) - *(float *)(p + 0x7C0);
            *(float *)(p + 0x68) = *(float *)(p + 0x18C);
        }
        *(float *)(*(unsigned char **)(p + 0x250) + 0x194) += *(float *)(p + 0xA8) * 3.1415927f / 180.0f;
        break;
    }
    *(float *)(*(unsigned char **)(p + 0x250) + 0x188) += *(float *)(p + 0xA4);
}

void fn_8013BD7C(void *event)
{
    typedef struct { float x, y, z; } Vector;
    extern void *memset_like();
    extern int fn_8019D630(void);
    extern const float lbl_802072B0[], lbl_802072B4[], lbl_802072B8[], lbl_802072BC[];
    unsigned char *p = event;
    Vector zero;
    register Vector *v = &zero;
    memset_like(v, 0, 12);
    switch (p[0x93]) {
    case 0:
        *(float *)(p + 0x7AC) -= *(float *)(*(unsigned char **)(p + 0x250) + 0x184);
        *(float *)(p + 0x7B0) -= *(float *)(*(unsigned char **)(p + 0x250) + 0x188);
        *(float *)(p + 0x7B4) -= *(float *)(*(unsigned char **)(p + 0x250) + 0x18C);
        *(float *)(p + 0x7AC) /= (unsigned char)(fn_8019D630() % 10U) + 120;
        *(float *)(p + 0x7B0) /= (unsigned char)(fn_8019D630() % 20U) + 120;
        *(float *)(p + 0x7B4) /= (unsigned char)(fn_8019D630() % 10U) + 120;
        *(Vector *)(p + 0x7B8) = *v;
        *(short *)(p + 0x9C) = 100;
        *(float *)(p + 0x7B8) -= *(float *)(p + 0x184);
        *(float *)(p + 0x7BC) -= *(float *)(p + 0x188);
        *(float *)(p + 0x7C0) -= *(float *)(p + 0x18C);
        *(float *)(p + 0x7B8) /= lbl_802072B0[0];
        *(float *)(p + 0x7BC) /= lbl_802072B0[0];
        *(float *)(p + 0x7C0) /= lbl_802072B0[0];
        p[0x93]++;
        break;
    case 1:
        *(float *)(*(unsigned char **)(p + 0x250) + 0x184) += *(float *)(p + 0x7AC);
        *(float *)(*(unsigned char **)(p + 0x250) + 0x188) += *(float *)(p + 0x7B0);
        *(float *)(*(unsigned char **)(p + 0x250) + 0x18C) += *(float *)(p + 0x7B4);
        *(float *)(p + 0x60) = *(float *)(p + 0x184) += *(float *)(p + 0x7B8);
        *(float *)(p + 0x64) = *(float *)(p + 0x188) += *(float *)(p + 0x7BC);
        *(float *)(p + 0x68) = *(float *)(p + 0x18C) += *(float *)(p + 0x7C0);
        *(float *)(*(unsigned char **)(p + 0x250) + 0x194) += *(float *)(p + 0xA8) * lbl_802072B4[0] / lbl_802072B8[0];
        *(float *)(p + 0xA8) += lbl_802072BC[0];
        if (--*(short *)(p + 0x9C) < 0)
            p[0x91] = 2;
        break;
    case 2:
        break;
    }
}

void fn_8013C030(void *event)
{
    extern void fn_8019C7CC(void *object);
    fn_8019C7CC(*(void **)((unsigned char *)event + 0x250));
    *(unsigned int *)((unsigned char *)event + 0x7A8) |= 0x80000000U;
}

void fn_8013C06C(void *event)
{
    struct EventPosition { float v[3]; };
    extern const struct EventPosition lbl_802072C0[];
    extern const float lbl_802072CC[], lbl_802072D0[], lbl_802072D4[], lbl_802072D8[];
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_803381B4;
    extern unsigned int lbl_8026E954[];
    extern void fn_8018A344(int, int);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_8019CAC0(void *);
    extern void fn_8019CF9C(void *);
    unsigned char *p = event;
    struct EventPosition position = lbl_802072C0[0];
    void *object;
    switch (p[0x90]) {
    case 0:
        fn_8018A344(1, 0);
        *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x03EF8000U;
        object = fn_800C5228(0x4BC, 0, position.v, 0x415);
        *(void **)(p + 0x158) = object;
        if (object)
            fn_800C52FC(object, 0, 255, 16, lbl_802072CC[0], 0, lbl_802072CC[0], lbl_802072D0[0], lbl_802072D0[0]);
        *(float *)(p + 0xA4) = lbl_802072D0[0];
        ++p[0x90];
        break;
    case 1:
        *(float *)(p + 0xA4) += lbl_802072CC[0];
        if (*(float *)(p + 0xA4) >= lbl_802072D4[0])
            *(float *)(p + 0xA4) = lbl_802072D4[0];
        if ((*(float *)(p + 0xA4) >= lbl_802072D8[0] && (lbl_8026E954[0] & 0x1F00U)) ||
            *(float *)(p + 0xA4) >= lbl_802072D4[0]) {
            *(int *)(p + 0x198) = fn_800E28FC(0x04000000, 0, 255, 20, 0);
            *(float *)(p + 0xA4) = lbl_802072D0[0];
            ++p[0x90];
        }
        break;
    case 2:
        if (fn_800E2A20(*(unsigned int *)(p + 0x198))) {
            unsigned int *flags;
            fn_8019CAC0(*(void **)(p + 0x158));
            flags = &lbl_803381B4;
            *flags |= 0x08000000U;
            fn_8019CF9C(p);
        }
        break;
    }
}
