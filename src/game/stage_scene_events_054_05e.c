#include "include_asm.h"

void fn_8014EDB4(void *object)
{
    typedef struct { float x, y, z; } Vector;

    typedef struct {
        unsigned char pad0[0x60]; float tx, ty, tz;
        unsigned char pad6C[0x184-0x6C]; float x, y, z;
        unsigned char pad190[4]; float yaw;
        unsigned char pad198[0x7EC-0x198]; float velocity;
    } ActorMotion;
    struct StageCueActor;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[], lbl_80240B68[];
    extern const Vector lbl_80208B4C[], lbl_80208B6C[];
    extern void *memset_like();
    extern int fn_8018AC50(void *, void *, void *);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void fn_801920D0(int, void *, unsigned int);
    extern void *fn_8011825C(unsigned int);
    extern void fn_800D8464(struct StageCueActor *, int *);
    extern void fn_8012A1C0(int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_80005378(int, int, float);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8014FF04(void *);
    extern void fn_8018B3E4(int, int, int, int);
    extern void fn_8019CAC0(void *);
    extern void fn_800FE8C0(void *, int, int);
#define F(p, o) (*(float *)((p)+(o)))
#define U(p, o) (*(unsigned int *)((p)+(o)))
#define S(p, o) (*(short *)((p)+(o)))
#define B(p, o) ((p)[o])
#define C(n) (lbl_##n[0])
#define CAMERA(a, b, c, d, e, f) fn_80004FF8(C(a), C(b), C(c), C(d), C(e), C(f))
#define CAMRATE(n) { unsigned char *scene = lbl_803381B0; U(scene, 0xA78) |= 0x08000000; F(scene, 0x1C00) = F(scene, 0x1BFC) = C(n); }
    extern const float lbl_80208B78[];
    extern const float lbl_80208B7C[];
    extern const float lbl_80208B80[];
    extern const float lbl_80208B84[];
    extern const float lbl_80208B88[];
    extern const float lbl_80208B8C[];
    extern const float lbl_80208B90[];
    extern const float lbl_80208B94[];
    extern const float lbl_80208B98[];
    extern const float lbl_80208B9C[];
    extern const float lbl_80208BA0[];
    extern const float lbl_80208BA4[];
    extern const float lbl_80208BA8[];
    extern const float lbl_80208BAC[];
    extern const float lbl_80208BB0[];
    extern const float lbl_80208BB4[];
    extern const float lbl_80208BB8[];
    extern const float lbl_80208BBC[];
    extern const float lbl_80208BC0[];
    extern const float lbl_80208BC4[];
    extern const float lbl_80208BC8[];
    extern const float lbl_80208BCC[];
    extern const float lbl_80208BD0[];
    extern const float lbl_80208BD4[];
    extern const float lbl_80208BD8[];
    extern const float lbl_80208BDC[];
    extern const float lbl_80208BE0[];
    extern const float lbl_80208BE4[];
    extern const float lbl_80208BE8[];
    extern const float lbl_80208BEC[];
    extern const float lbl_80208BF0[];
    extern const float lbl_80208BF4[];
    extern const float lbl_80208BF8[];
    extern const float lbl_80208BFC[];
    extern const float lbl_80208C00[];
    extern const float lbl_80208C04[];
    extern const float lbl_80208C08[];
    extern const float lbl_80208C0C[];
    extern const float lbl_80208C10[];
    extern const float lbl_80208C14[];
    extern const float lbl_80208C18[];
    extern const float lbl_80208C1C[];
    extern const float lbl_80208C20[];
    extern const float lbl_80208C24[];
    extern const float lbl_80208C28[];
    extern const float lbl_80208C2C[];
    extern const float lbl_80208C30[];
    extern const float lbl_80208C34[];
    extern const float lbl_80208C38[];
    extern const float lbl_80208C3C[];
    extern const float lbl_80208C40[];
    extern const float lbl_80208C44[];
    extern const float lbl_80208C48[];
    extern const float lbl_80208C4C[];
    extern const float lbl_80208C50[];
    extern const float lbl_80208C54[];
    extern const float lbl_80208C58[];
    extern const float lbl_80208C5C[];
    extern const float lbl_80208C60[];
    extern const float lbl_80208C64[];
    extern const float lbl_80208C68[];
    extern const float lbl_80208C6C[];
    extern const float lbl_80208C70[];
    extern const float lbl_80208C74[];
    extern const float lbl_80208C78[];
    extern const float lbl_80208C7C[];
    extern const float lbl_80208C80[];
    extern const float lbl_80208C84[];
    extern const float lbl_80208C88[];
    extern const float lbl_80208C8C[];
    extern const float lbl_80208C90[];
    extern const float lbl_80208C94[];
    extern const float lbl_80208C98[];
    extern const float lbl_80208C9C[];
    extern const float lbl_80208CA0[];
    extern const float lbl_80208CA4[];
    extern const float lbl_80208CA8[];
    extern const float lbl_80208CAC[];
    extern const float lbl_80208CB0[];
    extern const float lbl_80208CB4[];
    extern const float lbl_80208CB8[];
    extern const float lbl_80208CBC[];
    extern const float lbl_80208CC0[];
    extern const float lbl_80208CD0[];
    extern const float lbl_80208CD4[];
    extern const float lbl_80208CD8[];
    extern const float lbl_80208CDC[];
    extern const float lbl_80208CE0[];
    extern const float lbl_80208CE4[];
    extern const float lbl_80208CE8[];
    extern const float lbl_80208CEC[];
    extern const float lbl_80208CF0[];
    extern const float lbl_80208CF4[];
    extern const float lbl_80208CF8[];
    extern const float lbl_80208CFC[];
    extern const float lbl_80208D00[];
    extern const float lbl_80208D04[];
    extern const float lbl_80208D08[];
    extern const float lbl_80208D0C[];
    extern const float lbl_80208D10[];
    extern const float lbl_80208D14[];
    extern const float lbl_80208D18[];
    extern const float lbl_80208D1C[];
    unsigned char *event = object;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(event + 0xD8);
    unsigned char *other;
    unsigned char *camera = *(unsigned char **)(lbl_803381B0 + 0x18);
    Vector position = lbl_80208B4C[0];
    Vector rotation;
    Vector shake;
    unsigned char *control;
    memset_like(&rotation, 0, 12);
    shake = lbl_80208B6C[0];
    control = lbl_803381B0 + 0xDF20;
    other = *(unsigned char **)(event + 0xDC);
    if (fn_8018AC50(event, &position, &rotation))
        event[0x91] = 28;
    switch (event[0x91]) {
    case 0:
        if (F(player, 0x2D4) <= F(player, 0x188))
            fn_800F93A4(player, 5, 0, 0, 10);
        else
            fn_800F93A4(player, 0x82, 0, 1, 15);
        event[0x91]++;
        fn_8012A478();
        break;
    case 1:
        F(player, 0x7EC) += C(80208B78);
        F(player, 0x2D4) = C(80208B7C);
        if (C(80208B7C) >= F(player, 0x188) && fn_8012A4B0()) {
            fn_8012A368(0x15);
            fn_801920D0(0x13, lbl_80240B68, 0);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(8));
            fn_800F93A4(player, 0x82, 0, 1, 5);
            U(player, 0x7A8) &= ~0x40U;
            U(player, 0x17C) &= ~0x01000000U;
            U(player, 0x17C) |= 0x00800000;
            U(player, 0x17C) &= ~0x00600000U;
            U(player, 0x17C) |= 0x00100000;
            U(player, 0x17C) &= ~0x00080000U;
            event[0x91]++;
        }
        break;
    case 2:
        fn_8012A1C0(0);
        fn_800050EC(0, 0, 1);
        CAMERA(80208B80, 80208B84, 80208B88, 80208B8C, 80208B90, 80208B94);
        fn_800E348C(actor, 0x15, 0, 0, 0);
        fn_800F93A4(player, 0x82, 0, 1, 0);
        event[0x91]++;
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        F(player, 0x194) += fn_800E9358(player+0x184, actor+0x184, F(player, 0x194), C(80208B98));
        CAMERA(80208B9C, 80208BA0, 80208BA4, 80208BA8, 80208BAC, 80208B94);
        CAMRATE(80208BB0);
        if (U(actor, 0x174) & 0x10000) {
            S(event, 0xA2) = 0x90;
            event[0x91]++;
        }
        break;
    case 4:
        if (S(event, 0xA2) == 0x90) fn_800E348C(actor, 0x13, 0, 0, 0);
        if (--S(event, 0xA2) < 0) {
            S(event, 0xA2) = 0x1E9;
            event[0x91]++;
        }
        break;
    case 5:
        if (S(event, 0xA2) == 0x15E) {
            fn_800050EC(0, 0, 0);
            CAMERA(80208BB4, 80208BB8, 80208BBC, 80208BC0, 80208BC4, 80208B94);
            F(camera, 0x18) = C(80208BC8);
        }
        if (S(event, 0xA2) == 0x8C) {
            fn_800050EC(0, 0, 1);
            CAMERA(80208BB4, 80208BB8, 80208BBC, 80208BC0, 80208BC4, 80208BCC);
            { unsigned char *scene = lbl_803381B0;
            F(scene, 0x1C00) = F(scene, 0x1BFC) = C(80208BD0);
            U(scene, 0xA78) |= 0x08000000;
            U(scene, 0xA98) |= 0x100; }
            U(control, 0) |= 1;
            *(Vector *)(control+4) = shake;
            fn_80005378(2, 10, C(80208BD4));
        }
        if (S(event, 0xA2) == 0x55) {
            fn_800050EC(0, 0, 1);
            CAMERA(80208BB4, 80208BB8, 80208BBC, 80208BC0, 80208BC4, 80208BD8);
            CAMRATE(80208BD0);
            fn_80005378(2, 10, C(80208BD4));
        }
        if (--S(event, 0xA2) < 0) {
            U(lbl_803381B0, 0xA98) &= ~0x100U;
            event[0x91]++;
        }
        break;
    case 6:
        F(player, 0x194) = F(player, 0x2EC) = C(80208BDC);
        F(player, 0x18C) = C(80208BE0);
        fn_800050EC(0, 0, 0);
        CAMERA(80208BE4, 80208BE8, 80208BEC, 80208BF0, 80208BF4, 80208BF8);
        {
            register unsigned char *entity asm("r3") = player;
            /* Keep the player argument live in its incoming call register. */
            asm("" : "+r"(entity));
            F(camera, 0x18) = C(80208BFC);
            fn_800F93A4(entity, 0x83, 0, 0, 5);
        }
        other = fn_800F47C8(-1, 0x307, 0x8D, 1, C(80208C00), 255, C(80208C04), C(80208C08), C(80208C08), 0x202, 0);
        if (other) {
            F(other, 0x78) = F(other, 0x7C) = F(other, 0x80) = C(80208C0C);
            F(other, 0x6C) = C(80208C10);
            F(other, 0x70) = C(80208C14);
            F(other, 0x74) = C(80208C18);
            U(other, 0x8C) |= 0x10;
            B(other, 0x277) = 1;
            F(other, 0xB0) = C(80208C1C);
            *(void **)(event+0xDC) = other;
        }
        S(event, 0xA2) = 0x181;
        event[0x91]++;
        break;
    case 7:
        if (--S(event, 0xA2) < 0) event[0x91]++;
        break;
    case 8:
        do {
            fn_800F93A4(player, 0x82, 0, 1, 10);
            fn_800050EC(0, 0, 0);
        } while (0);
        CAMERA(80208BB4, 80208BB8, 80208BBC, 80208BC0, 80208BC4, 80208B94);
        F(camera, 0x18) = C(80208C00);
        S(event, 0xA2) = 0xAC;
        event[0x91]++;
        break;
    case 9:
        if (S(event, 0xA2) == 0xA4) fn_800E348C(actor, 0x18, 0, 0, 10);
        if (--S(event, 0xA2) <= 0xA1 && (U(actor, 0x174) & 0x10000)) {
            fn_800E348C(actor, 3, 0, 0, 6);
            F(actor, 0x7EC) = C(80208C20);
            fn_80005378(2, 10, C(80208BD4));
            event[0x91]++;
        }
        break;
    case 10:
        if (F(actor, 0x7EC) < C(80208C00)) {
            fn_800E348C(actor, 4, 0, 0, 6);
            event[0x91]++;
        }
        /* fall through */
    case 11: {
        ActorMotion *motion = (ActorMotion *)actor;

        motion->x -= C(80208BB0);
        motion->z += C(80208C24);
        motion->yaw = C(80208C28);
        motion->velocity += C(80208C2C);
        { unsigned char *scene = lbl_803381B0;
        F(scene, 0x1B00) -= C(80208C30);
        F(scene, 0x1B04) -= C(80208C08);
        F(scene, 0x1B08) += 1.8f;
        F(scene, 0x1AF4) = motion->tx;
        F(scene, 0x1AFC) = motion->tz;
        if (motion->ty+C(80208C38) > F(scene, 0x1AF8)) event[0x93] = 1;
        }
        if (event[0x93]) F(lbl_803381B0, 0x1AF8) = motion->ty+C(80208C38);
        if (motion->x < C(80208C00)) U(actor, 0x7A8) |= 1;
        if (F(actor, 0x188) <= F(actor, 0x2D4)) {
            fn_8014FF04(event);
            F(actor, 0x188) = F(actor, 0x2D4);
            fn_80005378(2, 20, C(80208BD4));
            fn_800E348C(actor, 5, 0, 1, 6);
            motion->x = C(80208C00);
            U(actor, 0x7A8) |= 1;
            S(event, 0xA2) = 10;
            event[0x91]++;
        }
        break;
    }
    case 12:
        fn_800050EC(0, 0, 1);
        CAMERA(80208C3C, 80208BA0, 80208C40, 80208BF4, 80208C44, 80208C48);
        event[0x91]++;
        fn_8018B3E4(0x481, 200, 0, 0);
        break;
    case 13:
        if (--S(event, 0xA2) < 0) {
            fn_800E348C(actor, 0x16, 0, 0, 6);
            S(event, 0xA2) = 0x7D;
            event[0x91]++;
        }
        break;
    case 14:
        if (S(event, 0xA2) == 60) fn_80005378(2, 4, C(80208BD4));
        if (--S(event, 0xA2) < 0) {
            fn_8019CAC0(*(void **)(lbl_803381B0+0x52488));
            event[0x91]++;
        }
        break;
    case 15:
        U(actor, 0x8C) |= 0x00800000;
        F(actor, 0x194) = C(80208C4C);
        F(player, 0x194) = C(80208C00);
        fn_800050EC(0, 0, 0);
        CAMERA(80208C50, 80208C54, 80208C58, 80208C5C, 80208C60, 80208C64);
        F(camera, 0x18) = C(80208C68);
        event[0x91]++;
        break;
    case 16:
        S(event, 0xA2) = 0x1DD;
        fn_800E348C(actor, 0x19, 0, 0, 6);
        U(actor, 0x8C) &= ~0x00800000U;
        event[0x91]++;
        break;
    case 17:
        fn_800050EC(0, 0, 1);
        CAMERA(80208C6C, 80208C70, 80208C74, 80208C78, 80208C7C, 80208C80);
        CAMRATE(80208C84);
        if (--S(event, 0xA2) < 0) {
            fn_800E348C(actor, 0x17, 0, 1, 50);
            event[0x91]++;
        }
        break;
    case 18:
        fn_800F93A4(player, 0x84, 0, 0, 12);
        S(event, 0xA2) = 30;
        event[0x91]++;
        break;
    case 19:
        if (--S(event, 0xA2) < 0) event[0x91]++;
        break;
    case 20:
        S(event, 0xA2) = 900;
        fn_800E348C(actor, 0x1A, 0, 0, 15);
        fn_800050EC(0, 0, 1);
        CAMERA(80208C88, 80208C70, 80208C8C, 80208C90, 80208C94, 80208C98);
        CAMRATE(80208C9C);
        event[0x91]++;
        break;
    case 21:
        if (U(player, 0x174)&0x10000) fn_800F93A4(player, 0x82, 0, 1, 12);
        if (S(event, 0xA2) == 0x157) {
            CAMERA(80208CA0, 80208CA4, 80208CA8, 80208BA8, 80208CAC, 80208CB0);
            CAMRATE(80208BB0);
        }
        --S(event, 0xA2);
        if (U(actor, 0x174)&0x10000) {
            fn_800E348C(actor, 0x17, 0, 1, 12);
            event[0x91]++;
        }
        break;
    case 22:
        fn_800050EC(0, 0, 0);
        CAMERA(80208CB4, 80208CB8, 80208CBC, 80208BF4, 80208CC0, 80208C38);
        fn_800F93A4(player, 0x85, 0, 0, 0);
        F(camera, 0x18) = C(80208B78);
        S(event, 0xA2) = 0x272;
        event[0x91]++;
        break;
    case 23:
        if (other && !other[0x92]) {
            float alpha = (int)other[0x277];
            if (alpha < C(80208CD0)-F(other, 0xB0))
                other[0x277] = alpha + F(other, 0xB0);
            F(other, 0xAC) += C(80208C08);
            if (F(other, 0xAC) >= C(80208CD4)) other[0x92]++;
        }
        fn_800050EC(0, 0, 1);
        CAMERA(80208CD8, 80208CB8, 80208CDC, 80208CE0, 80208CE4, 80208CE8);
        CAMRATE(80208CEC);
        if (--S(event, 0xA2) < 0) {
            fn_800050EC(0, 0, 1);
            CAMERA(80208CF0, 80208CA4, 80208CF4, 80208CF8, 80208CFC, 80208D00);
            { unsigned char *scene = lbl_803381B0;
            S(event, 0xA2) = 10;
            U(scene, 0xA98) |= 0x80;
            U(scene, 0xA98) |= 0x80000000U; }
            event[0x91]++;
        }
        break;
    case 24:
        if (--S(event, 0xA2) < 0) {
            { unsigned char *scene = lbl_803381B0;
            U(scene, 0xA98) &= ~0x80U;
            U(scene, 0xA98) &= ~0x80000000U; }
            event[0x91]++;
        }
        break;
    case 25:
        {
            register unsigned char *entity asm("r3") = player;
            /* Keep the player argument live in its incoming call register. */
            asm("" : "+r"(entity));
            fn_800F93A4(entity, 0x82, 0, 1, 0);
        }
        F(camera, 0x18) = C(80208D04);
        fn_800E348C(actor, 0x1B, 0, 0, 5);
        S(event, 0xA2) = 0x244;
        event[0x91]++;
        break;
    case 26:
        if (S(event, 0xA2) == 0x1FB) {
            U(lbl_803381B0, 0xA98) |= 0x100;
            U(control, 0) |= 1;
            *(Vector *)(control+4) = shake;
            fn_80005378(2, 10, C(80208BD4));
            F(lbl_803381B0, 0x1B24) -= C(80208D08);
            fn_800050EC(0, 0, 1);
        }
        if (S(event, 0xA2) == 0x1B2) {
            fn_80005378(2, 10, C(80208BD4));
            CAMERA(80208D0C, 80208D10, 80208D14, 80208C78, 80208D18, 80208D1C);
        }
        --S(event, 0xA2);
        if (U(actor, 0x174)&0x10000) {
            U(lbl_803381B0, 0xA98) &= ~0x100U;
            U(control, 0) &= ~1U;
            S(event, 0xA2) = 0;
            event[0x91]++;
        }
        break;
    case 27:
        if (++S(event, 0xA2) > 20) event[0x91] = 28;
        break;
    case 28:
        fn_800FE8C0(event, 2, 0);
        break;
    }
#undef F
#undef U
#undef S
#undef B
#undef C
#undef CAMERA
#undef CAMRATE
}

void fn_8014FF04(void *object)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    typedef struct {
        unsigned char pad0[0x84];
        void *node;
        unsigned char pad88[0x184 - 0x88];
        float x, y, z;
        unsigned char pad190[0x794 - 0x190];
        unsigned char kind794;
        unsigned char pad795[0x831 - 0x795];
        unsigned char kind831;
    } Actor;
    typedef struct {
        unsigned char pad0[0xD8];
        Actor *actor;
    } Event;
    typedef struct {
        unsigned char pad0[0x5C];
        float value5c;
        unsigned char pad60[0x98 - 0x60];
        float value98, value9c;
        unsigned char padA0[0xD0 - 0xA0];
        unsigned int flags;
        short counter;
        unsigned char padD6[0x10C - 0xD6];
        unsigned int flags10c;
    } Effect;
    Event *event = object;
    Actor *actor = event->actor;
    Effect *effect;
    fn_8009F3C4(-1, 0x162007, 0xBD, 0, 0.0f, 0xFF,
        actor->x, actor->y, actor->z, 0x202, actor->kind831, actor->kind794);
    effect = fn_800C503C(0x128, 1, actor->node, 0xD);
    if (effect) {
        effect->flags10c = 0x1040100;
        effect->value98 = 1.5f;
        effect->value5c = 0.5f;
        effect->value9c = 0.04f;
        effect->counter = 50;
    }
    effect = fn_800C503C(0x128, 1, actor->node, 0xD);
    if (effect) {
        effect->flags10c = 0x1040100;
        effect->value98 = 1.5f;
        effect->flags |= 4;
        effect->value5c = -0.5f;
        effect->value9c = 0.04f;
        effect->counter = 50;
    }
    effect = fn_800C503C(0x128, 1, actor->node, 0x10);
    if (effect) {
        effect->flags10c = 0x1040100;
        effect->value98 = 1.5f;
        effect->value5c = 0.5f;
        effect->value9c = 0.04f;
        effect->counter = 50;
    }
    effect = fn_800C503C(0x128, 1, actor->node, 0x10);
    if (effect) {
        effect->flags10c = 0x1040100;
        effect->value98 = 1.5f;
        effect->flags |= 4;
        effect->value5c = -0.5f;
        effect->value9c = 0.04f;
        effect->counter = 50;
    }
}

void fn_801500D0(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8018ADAC(void *event, int state);
    extern int fn_80188E78(void *event, int sequence);
    extern int fn_8018AF60(void *event, int flags);
    extern void fn_8019C7CC(void *actor);
    extern void fn_801894D8(int enabled);
    extern void fn_8018A744(void *event, int flags);
    extern void fn_8019CF9C(void *event);
    struct SceneReleaseEvent {
        unsigned char pad0[0x90];
        unsigned char state;
        unsigned char pad91[0xD8 - 0x91];
        void *actor0;
        void *actor1;
    };
    struct SceneReleaseEvent *event = object;

    fn_8018ADAC(event, 0);
    switch (event->state) {
    case 0:
        event->state++;
        /* Fall through to start the sequence immediately. */
    case 1:
        if (fn_80188E78(event, 1))
            event->state = 100;
        break;
    case 100:
        *(unsigned int *)(lbl_803381B0 + 0xC5C) |= 0x80000000U;
        event->state++;
        break;
    case 101:
        if (fn_8018AF60(event, 4))
            break;
        fn_8019C7CC(event->actor0);
        fn_8019C7CC(event->actor1);
        fn_801894D8(1);
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        break;
    }
}

void fn_801501BC(void *event)
{
    extern void (*lbl_80240C4C[])(void *event);
    lbl_80240C4C[((unsigned char *)event)[0x90]](event);
}

void fn_801501F4(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018B180(unsigned int mask, int enabled);
    extern void fn_8019CF9C(void *event);
    unsigned char *event = object;
    unsigned char *actor;

    actor = fn_8009F3C4(-1, 0x10160007, 0x56, 0, 0.0f, 255,
        0.0f, 10060.0f, 2475.0f, 0x202, 255, 0);
    *(void **)(event + 0xD8) = actor;
    if (actor) {
        event[0x90] = 1;
        if (*(unsigned int *)(lbl_803381B0 + 0x11C) & 0x8000) {
            fn_8018B180(1, 1);
            actor[0x95] = 4;
            fn_8019CF9C(event);
        } else if (*(signed char *)(lbl_803381B0 + 0xF1) > 1) {
            actor = fn_8009F3C4(-1, 0x10160007, 0x86, 0, 0.0f, 0,
                0.0f, 9970.0f, 2000.0f, 0x202, 255, 0);
            if (actor)
                *(float *)(actor + 0x190) = -1.5707963705062866f;
            actor = fn_8009F3C4(-1, 0x10160007, 0x86, 0, 0.0f, 0,
                0.0f, 9650.0f, 2450.0f, 0x202, 255, 0);
            if (actor)
                *(float *)(actor + 0x190) = 1.5707963705062866f;
        }
    }
}

extern void fn_8019CF9C(void *event);

void fn_80150360(void *event)
{
    fn_8019CF9C(event);
}

void fn_80150380(void *object)
{
    typedef struct { unsigned int words[11]; } SpawnRecord;
    typedef struct { float x, y, z; } Position;
    typedef struct { Position positions[7]; } PositionTable;
    extern unsigned char *lbl_803381B0;
    extern const SpawnRecord lbl_80208D5C;
    extern const PositionTable lbl_80208D88;
    extern void *fn_800C513C(int, int, float *);
    extern void *fn_800F4758(void *);
    extern void *fn_8009F844(int);
    extern void fn_8014CF18(float *, int, float, float, float);
    extern int fn_80189E50(int, float *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_8018B180(unsigned int, int);
    unsigned char *event = object;
    unsigned char *actor = *(unsigned char **)(event + 0xD8);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float position[3];
    SpawnRecord record = lbl_80208D5C;
    PositionTable table = lbl_80208D88;
    unsigned char *effect;
    short i;

    switch (event[0x91]) {
    case 0:
        position[0] = 1246.0f;
        position[1] = 10300.0f;
        position[2] = 148.0f;
        for (i = 0; i < 7; i++) {
            effect = fn_800C513C(0x332, 1, &table.positions[i].x);
            if (effect) {
                *(float *)(effect + 0x98) = 0.5f;
                *(unsigned int *)(effect + 0x10C) = 0x1040100;
                *(float *)(effect + 0xB4) = 176.0f;
            }
        }
        event[0x91]++;
        break;
    case 1:
        if (actor && (!(*(unsigned int *)(actor + 0x8C) & 1) || actor[0x94] != 0x56)) {
            effect = fn_800F4758(&record);
            if (effect) {
                *(float *)(effect + 0x60) = *(float *)(actor + 0x19C);
                *(float *)(effect + 0x64) = *(float *)(actor + 0x1A0);
                *(float *)(effect + 0x68) = *(float *)(actor + 0x1A4);
                event[0x91]++;
            }
        }
        /* fall through */
    case 2:
        *(float *)(event + 0xA4) += step;
        if (*(float *)(event + 0xA4) > 240.0f) {
            position[0] = 400.0f;
            position[1] = 9350.0f;
            position[2] = 2250.0f;
            if (!fn_8009F844(0x7E)) {
                fn_8014CF18(position, 2, 0.0f, 20.0f, -15.0f);
                *(float *)(event + 0xA4) = 0.0f;
            }
        }
        for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x38); i++) {
            actor = *(unsigned char **)(lbl_803381B0 + 4) + i * 0x1270;
            if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) &&
                (*(unsigned int *)(actor + 0x8C) & 1) && actor[0x94] == 0x7E &&
                fn_80189E50(3, (float *)(actor + 0x19C)) && actor[0x7D0] == 1)
                *(float *)(actor + 0xB0) = 0.0f;
        }
        actor = fn_8009F844(0x7E);
        if (actor && actor[0x7D0] != 1 && fn_80189E50(4, (float *)(actor + 0x19C))) {
            actor[0x7D0] = 1;
            *(unsigned int *)(actor + 0x7A8) |= 0x200;
            effect = fn_800C503C(0x104, 0, *(void **)(actor + 0x84), 0);
            if (effect) {
                *(unsigned int *)(effect + 0xD0) |= 0x2000;
                *(float *)(effect + 0x44) = 40.0f;
                *(float *)(effect + 0x48) = -30.0f;
                if (actor[0x95] == 2)
                    *(float *)(effect + 0x238) = 20.0f;
                else
                    *(float *)(effect + 0x238) = 5.0f;
                effect[0x10B] = 8;
                *(short *)(effect + 0xD4) = -1;
            }
            *(void **)(actor + 0xFE0) = effect;
        }
        if (*(unsigned int *)(lbl_803381B0 + 0x11C) & 0x8000)
            fn_8018B180(1, 1);
        break;
    }
}

extern void (*lbl_80240C58[])(void *event);

void fn_8015078C(void *event)
{
    lbl_80240C58[*((unsigned char *)event + 0x90)](event);
}

void fn_801507C4(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_800A0094(int id, unsigned int mask);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_8009F844(int kind);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8018B2E8(int code, int duration);
    extern const float lbl_80208E18[], lbl_80208E1C[], lbl_80208E20[];
    extern const float lbl_80208E24[], lbl_80208E28[], lbl_80208E2C[];
    extern const float lbl_80208E30[], lbl_80208E34[], lbl_80208E38[];
    extern const float lbl_80208E3C[], lbl_80208E40[], lbl_80208E44[], lbl_80208E48[];
    unsigned char *event = object;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;

    switch (event[0x91]) {
    case 0:
        lbl_803381B0[0xC97] = 0;
        fn_8012A478();
        event[0x91]++;
        break;
    case 1:
        if (fn_8012A4B0()) {
            fn_8012A368(0x1D);
            fn_8018A344(1, 3);
            fn_8009FEC0(8, 4, 6);
            fn_8009FEC0(0x56, 3, 6);
            fn_8009FEC0(0xAA, 4, 6);
            fn_8009FEC0(0xAB, 4, 6);
            fn_8009FEC0(0xAC, 4, 6);
            fn_8009FEC0(0xAD, 4, 6);
            fn_8009FEC0(0xAE, 4, 6);
            do {
                fn_8009FEC0(0x2D, 4, 6);
                fn_8009FEC0(0x2E, 4, 6);
                fn_8009FEC0(1, 3, 2);
                fn_800A0094(0x295, 6);
                *(float *)(player + 0x2D4) = *(float *)(player + 0x188) = lbl_80208E18[0];
                *(float *)(player + 0x18C) = lbl_80208E1C[0];
                *(float *)(player + 0x194) = lbl_80208E20[0];
                fn_800F93A4(player, 0x2C, 0, 0, 0);
            } while (0);
            *(unsigned int *)(player + 0x17C) &= ~0x01800000U;
            *(unsigned int *)(player + 0x17C) |= 0x00600000U;
            *(unsigned int *)(player + 0x17C) &= ~0x00180000U;
            actor = fn_8009F844(1);
            if (actor)
                *(unsigned int *)(actor + 0x7A8) |= 0x80000000U;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_80208E24[0], lbl_80208E28[0], lbl_80208E2C[0],
                lbl_80208E30[0], lbl_80208E34[0], lbl_80208E38[0]);
            actor = fn_800F47C8(-1, 0x40047, 8, 0, lbl_80208E3C[0], 255,
                lbl_80208E40[0], lbl_80208E44[0], lbl_80208E48[0], 0x202, 0);
            *(void **)(event + 0xD8) = actor;
            if (actor) {
                if (*(signed char *)(lbl_803381B0 + 0x160) == 0)
                    *(unsigned int *)(actor + 0x17C) &= ~0x40000000U;
                else if (*(signed char *)(lbl_803381B0 + 0x160) == 6)
                    *(unsigned int *)(actor + 0x17C) &= ~0x20000000U;
                else if (*(signed char *)(lbl_803381B0 + 0x160) == 7)
                    *(unsigned int *)(actor + 0x17C) &= ~0x08000000U;
                else if (*(signed char *)(lbl_803381B0 + 0x160) == 8)
                    *(unsigned int *)(actor + 0x17C) &= ~0x10000000U;
            }
            fn_8018B2E8(0x42D, 120);
            event[0x91] = 0;
            event[0x90] = 1;
        }
        break;
    }
}

void fn_80150A6C(void) {
}

struct SceneRandomizedActor;

void fn_80150A70(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern double func_801B5398(double);
    extern void fn_8018B2E8(int, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_80192DA8(unsigned char *, int);
    extern int fn_80005378(int, int, float);
    extern void *fn_800F49B4(int);
    extern void fn_8019C7CC(void *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_801513AC(struct SceneRandomizedActor *);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_801511D0(float);
    unsigned char *event = object;
    unsigned char *player = lbl_802C6280;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(event + 0xD8);
    void *spawn;
    float step = *(float *)(context + 0x52484);
    float speed = 1.0f;
    float y;
    short i;

    switch (event[0x91]) {
    case 0:
        if (*(float *)(event + 0xA4) < 180.0f)
            *(float *)(event + 0xA4) += 2.0f;
        else
            event[0x91]++;
        y = *(float *)(actor + 0x188);
        *(float *)(actor + 0x188) = y - func_801B5398(
            *(float *)(event + 0xA4) * 3.1415927410125732f / 180.0f);
        *(float *)(actor + 0x184) += 6.666666507720947f;
        break;
    case 1:
        fn_8018B2E8(0x42E, 80);
        fn_800F93A4(player, 6, 0, 0, 10);
        *(unsigned int *)(player + 0x17C) &= ~0x00C00000U;
        *(unsigned int *)(player + 0x17C) |= 0x01200000U;
        *(unsigned int *)(player + 0x17C) &= ~0x00180000U;
        *(float *)(player + 0x7EC) = 18.0f;
        *(float *)(event + 0xA4) = (*(float *)(player + 0x18C) - *(float *)(actor + 0x18C)) / 90.0f;
        event[0x91]++;
        break;
    case 2:
        (*(short *)(event + 0x9C))++;
        *(float *)(context + 0x1AF8) = *(float *)(player + 0x64);
        *(unsigned int *)(context + 0xA78) |= 0x08000000;
        *(float *)(context + 0x1BFC) = 0.20000000298023224f;
        *(float *)(context + 0x1C00) = 0.20000000298023224f;
        *(float *)(player + 0x18C) -= *(float *)(event + 0xA4);
        *(float *)(player + 0x7EC) += step * 1.4;
        if (*(float *)(player + 0x7EC) < 0.0f &&
            *(float *)(player + 0x188) < *(float *)(actor + 0x188)) {
            unsigned char *scene;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1255.0f, 9420.0f, 1473.0f,
                -0.3100000023841858f, 12.880000114440918f, 220.0f);
            scene = lbl_803381B0;
            *(unsigned int *)(scene + 0xA74) |= 0x20000000;
            if (*(signed char *)(scene + 0x160) == 0)
                *(unsigned int *)(actor + 0x17C) |= 0x40000000;
            else if (*(signed char *)(scene + 0x160) == 6)
                *(unsigned int *)(actor + 0x17C) |= 0x20000000;
            else if (*(signed char *)(scene + 0x160) == 7)
                *(unsigned int *)(actor + 0x17C) |= 0x08000000;
            else if (*(signed char *)(scene + 0x160) == 8)
                *(unsigned int *)(actor + 0x17C) |= 0x10000000;
            *(float *)(actor + 0x184) = *(float *)(actor + 0x60) = 0.0f;
            *(float *)(actor + 0x188) = *(float *)(actor + 0x64) = 0.0f;
            *(float *)(actor + 0x18C) = *(float *)(actor + 0x68) = 0.0f;
            *(float *)(actor + 0x194) = *(float *)(actor + 0x70) = 0.0f;
            *(unsigned int *)(actor + 0x8C) &= ~0x40000U;
            fn_80192DA8(actor, 1);
            *(float *)(player + 0x184) = 0.0f;
            *(float *)(player + 0x188) = 9382.0f;
            *(float *)(player + 0x18C) = 3473.0f;
            *(float *)(player + 0x190) = -0.25f;
            *(float *)(player + 0x194) = 1.5707963705062866f;
            *(unsigned int *)(player + 0x7A8) &= ~1U;
            event[0x91]++;
        }
        break;
    case 3: {
        unsigned char *scene;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(1255.0f, 9480.0f, 1473.0f,
            0.18000000715255737f, 11.029999732971191f, 390.0f);
        scene = lbl_803381B0;
        *(unsigned int *)(scene + 0xA78) |= 0x08000000;
        *(float *)(scene + 0x1BFC) = 1.5f;
        *(float *)(scene + 0x1C00) = 1.5f;
        *(short *)(event + 0x9C) = 0;
        *(unsigned int *)(scene + 0xA98) |= 0x100;
        event[0x91]++;
        break;
    }
    case 4:
        if (++*(short *)(event + 0x9C) > 60) {
            *(float *)(event + 0xA4) = 20.0f;
            fn_80005378(2, 15, 20.0f);
            event[0x91]++;
        }
        break;
    case 5:
        *(float *)(player + 0x184) += *(float *)(event + 0xA4);
        *(float *)(player + 0x188) += 5.0f;
        if (*(float *)(player + 0x184) > 830.0f)
            event[0x91]++;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(1997.0f, 9700.0f, 1478.0f,
            0.25f, 4.75f, 620.0f);
        break;
    case 6:
        fn_80005378(2, 30, 20.0f);
        spawn = fn_800F49B4(0x2D);
        if (spawn) {
            fn_8019C7CC(spawn);
            fn_800F47C8(-1, 0x40047, 0x2E, 0, 0.0f, 255,
                922.0f, 9195.0f, 3479.0f, 0x202, 0);
            event[0x91]++;
        }
        break;
    case 7:
        for (i = 0; i < 7; i++) {
            spawn = fn_800F47C8(-1, 0x40047, 0xAA, 0, 1.5707963705062866f, 255,
                920.0f, 9500.0f, 3480.0f, 0x202, 0);
            if (spawn) fn_801513AC(spawn);
            spawn = fn_800F47C8(-1, 0x40047, 0xAB, 0, 1.5707963705062866f, 255,
                920.0f, 9500.0f, 3480.0f, 0x202, 0);
            if (spawn) fn_801513AC(spawn);
            spawn = fn_800F47C8(-1, 0x40047, 0xAC, 0, 1.5707963705062866f, 255,
                920.0f, 9500.0f, 3480.0f, 0x202, 0);
            if (spawn) fn_801513AC(spawn);
            spawn = fn_800F47C8(-1, 0x40047, 0xAD, 0, 1.5707963705062866f, 255,
                920.0f, 9500.0f, 3480.0f, 0x202, 0);
            if (spawn) fn_801513AC(spawn);
            spawn = fn_800F47C8(-1, 0x40047, 0xAE, 0, 1.5707963705062866f, 255,
                920.0f, 9500.0f, 3480.0f, 0x202, 0);
            if (spawn) fn_801513AC(spawn);
        }
        *(float *)(event + 0xA4) = 60.0f;
        event[0x91]++;
        *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x80000100;
        break;
    case 8:
        *(float *)(event + 0xA4) -= speed;
        if (*(float *)(event + 0xA4) < 0.0f) {
            *(unsigned int *)(context + 0xA98) &= ~0x80000000U;
            *(unsigned int *)(context + 0xA98) &= ~0x100U;
            if (*(short *)(event + 0x1A0) == 0) {
                *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, -1, 30, 0);
                *(short *)(event + 0x1A0) = 1;
            }
        } else {
            speed = 0.33000001311302185f;
        }
        *(float *)(player + 0x184) += speed * 10.0f;
        *(float *)(actor + 0x188) += speed * 5.0f;
        fn_801511D0(speed);
        if (*(short *)(event + 0x1A0) == 1 && fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            lbl_803381B0[0xC97] = 1;
            lbl_803381B0[0x158] = 2;
            lbl_803381B0[0x159] = 0;
        }
        break;
    }
}

void fn_801511D0(float step)
{
    extern unsigned char *lbl_803381B0;
    extern float fn_8019D6A4(void);
    extern float fn_8019D704(void);
    extern void fn_801C8CA8(float *, float *, float);
    extern void fn_801C8C60(float *, float *, float *);
    unsigned char *actor;
    float movement[3];
    float rotation[3];
    for (actor = *(unsigned char **)(lbl_803381B0 + 8);
         actor < *(unsigned char **)(lbl_803381B0 + 8) + *(int *)(lbl_803381B0 + 0x3C) * 0xA88;
         actor += 0xA88) {
        if ((*(unsigned int *)(actor + 0x8C) & 1) && (unsigned char)(actor[0x94] - 0xAA) <= 4) {
            switch (actor[0x91]) {
            case 0:
                *(float *)(actor + 0x7B8) = -(fn_8019D6A4() * 10.0f);
                *(float *)(actor + 0x7BC) = fn_8019D704() * 10.0f;
                *(float *)(actor + 0x7C0) = fn_8019D704() * 10.0f;
                *(float *)(actor + 0x7B0) = fn_8019D704() * 10.0f * 3.1415927410125732f / 180.0f;
                *(float *)(actor + 0x7B4) = fn_8019D704() * 10.0f * 3.1415927410125732f / 180.0f;
                actor[0x91]++;
                break;
            case 1:
                *(float *)(actor + 0x7BC) -= step * 0.2f;
                if (*(float *)(actor + 0x7BC) < -10.0f)
                    *(float *)(actor + 0x7BC) = -10.0f;
                *(float *)(actor + 0x7B8) -= step * 0.1f;
                if (*(float *)(actor + 0x7B8) < 10.0f)
                    *(float *)(actor + 0x7B8) = 10.0f;
                fn_801C8CA8((float *)(actor + 0x7AC), rotation, step);
                fn_801C8CA8((float *)(actor + 0x7B8), movement, step);
                fn_801C8C60((float *)(actor + 0x190), rotation, (float *)(actor + 0x190));
                fn_801C8C60((float *)(actor + 0x184), movement, (float *)(actor + 0x184));
                break;
            }
        }
    }
}

typedef struct SceneRandomizedActor {
    unsigned char pad0[0x78];
    float scaleX, scaleY, scaleZ;
    unsigned char pad84[0x188 - 0x84];
    float positionY, positionZ;
    unsigned char pad190[8];
    float rotationZ;
} SceneRandomizedActor;

extern float fn_8019D704(void);

void fn_801513AC(SceneRandomizedActor *actor)
{
    actor->positionY += fn_8019D704() * 300.0f;
    actor->positionZ += fn_8019D704() * 300.0f;
    actor->rotationZ -= fn_8019D704() * 360.0f * 3.1415927410125732f / 180.0f;
    actor->scaleZ = 1.5f;
    actor->scaleY = 1.5f;
    actor->scaleX = 1.5f;
}

void fn_8015144C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8009F7C4(int kind);
    extern int fn_80190A04(void *event, int, int, int, int);
    extern void fn_8018A744(void *event, int flag);
    extern void fn_800E2A84(void);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8018B500(int id, int mode, int enabled);
    unsigned char *p = event;

    switch (p[0x90]) {
    case 0:
        if (fn_8009F7C4(1)) {
            p[0x91] = 0;
            p[0x92] = 0;
            p[0x90]++;
        }
        break;
    case 1:
        fn_80190A04(event, 2, 0, 1, 0);
        if (lbl_803381B0[0xC97] == 1) {
            *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x04000000;
            fn_8018A744(event, 0);
            lbl_803381B0[0xC97] = 0;
            p[0x90]++;
            fn_800E2A84();
            fn_800E28FC(0x14000000, 255, 0, 20, 0);
            fn_8018B500(0x58, 3, 1);
        }
        break;
    }
}

void fn_80151538(void) {
}

extern void (*lbl_80240C64[])(void *event);

void fn_8015153C(void *event)
{
    lbl_80240C64[*((unsigned char *)event + 0x90)](event);
}

void fn_80151574(void* event)
{
    *((unsigned char*)event + 0x90) = 1;
    *(float*)((unsigned char*)event + 0xA4) = 0.025f;
}

void fn_8015158C(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801517DC(void *actor, float speed);
    unsigned char *event = object;
    unsigned char *actor;
    unsigned char *context;
    float t;

    for (actor = *(unsigned char **)(lbl_803381B0 + 0xC);
         actor < *(unsigned char **)(lbl_803381B0 + 0xC) + *(int *)(lbl_803381B0 + 0x40) * 0x7C8;
         actor += 0x7C8) {
        if (*(unsigned short *)(actor + 0x7B8) == 13)
            fn_801517DC(actor, *(float *)(event + 0xA4));
        if (*(unsigned short *)(actor + 0x7B8) == 14)
            fn_801517DC(actor, *(float *)(event + 0xA4) * 0.8f);
        if (*(unsigned short *)(actor + 0x7B8) == 15)
            fn_801517DC(actor, *(float *)(event + 0xA4) * 0.5f);
        if (*(unsigned short *)(actor + 0x7B8) == 16)
            fn_801517DC(actor, *(float *)(event + 0xA4) * 0.3f);
        if (*(unsigned short *)(actor + 0x7B8) == 17)
            fn_801517DC(actor, *(float *)(event + 0xA4) * 0.2f);
        if ((unsigned int)(*(unsigned short *)(actor + 0x7B8) - 18) <= 5)
            fn_801517DC(actor, *(float *)(event + 0xA4) * 0.1f);
        if ((unsigned int)(*(unsigned short *)(actor + 0x7B8) - 59) <= 2)
            fn_801517DC(actor, *(float *)(event + 0xA4) * 2.0f);
    }
    context = lbl_803381B0;
    if (!(*(unsigned int *)(context + 0xA70) & 0x08000000) &&
        !(*(unsigned int *)(context + 0x120) & 0x40000000) &&
        (*(unsigned int *)(context + 0xC8C) & 0xFFFF0000) == 0x02000000) {
        t = *(float *)(context + 0x1CB8);
        *(float *)(context + 0x1C58) = 1500.0f;
        *(float *)(context + 0x1C5C) = 950.0f;
        *(float *)(context + 0x1C60) = 1580.0f;
        *(float *)(context + 0x1C64) = 700.0f;
        *(float *)(context + 0x1AF8) = t * 0.0f + ((1.0f - t) * -100.0f + 200.0f);
        *(float *)(context + 0x1B04) = t * 200.0f + ((1.0f - t) * 125.0f + 200.0f);
        *(float *)(context + 0x1B24) = t * 260.0f + ((1.0f - t) * 260.0f + 560.0f);
        *(unsigned int *)(context + 0xA78) |= 0x01100000;
    }
}

typedef struct SceneMotionActor {
    unsigned char pad0[0xA4];
    float phase;
    unsigned char padA8[0xD0];
    unsigned int flags;
    unsigned char pad17C[0x100];
    float matrix[3][4];
} SceneMotionActor;

extern unsigned char *lbl_803381B0;

extern void fn_801C86F8(void *matrix, float x, float y, float z);

void fn_801517DC(void *actor, float speed)
{
    SceneMotionActor *p = actor;
    float step = speed * *(float *)(lbl_803381B0 + 0x52484);
    p->flags |= 0x10;
    p->phase += step;
    if (p->phase >= 1.0f)
        p->phase -= 1.0f;
    fn_801C86F8(p->matrix, p->phase, 0.0f, 1.0f);
}

void fn_8015184C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_80240C6C[])(void *event);

    if (*(int *)(lbl_803381B0 + 0x120) < 0) {
        fn_8019CF9C(event);
    } else {
        lbl_80240C6C[((unsigned char *)event)[0x90]](event);
    }
}

extern unsigned char lbl_802C6280[];
extern void fn_8018A344(int, int);
extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
extern void fn_8010F5F8(void *actor);
extern void fn_800A0094(int id, unsigned int mask);

void fn_8015189C(void *event)
{
    unsigned char *player = lbl_802C6280;
    if (player[0x90] != 0) {
        fn_8018A344(1, 0);
        *(float *)(player + 0x184) = 710.0f;
        *(float *)(player + 0x188) = 1300.0f;
        *(float *)(player + 0x18C) = 2300.0f;
        *(float *)(player + 0x194) = 0.0f;
        lbl_803381B0[0x52432] = 1;
        fn_800E348C(player, 0x5B, 0, 1, 9);
        *(unsigned int *)(player + 0x7A8) |= 0x20;
        *(unsigned int *)(player + 0x7A8) &= ~1U;
        fn_8010F5F8(player);
        fn_800A0094(0x295, 6);
        *(unsigned int *)(lbl_803381B0 + 0xA74) |= 0x20000000;
        ((unsigned char *)event)[0x90] = 1;
    }
}

void fn_80151974(void *object)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A744(void *event, int flags);
    extern void fn_800FE8C0(void *actor, int state, int action);
    extern void fn_8012A1C0(int channel);
    extern int fn_8012A200(int channel);
    extern void fn_8012A0E4(int channel, int sound);
    extern void fn_8019CF9C(void *event);

    typedef struct {
        unsigned char pad0[0x91];
        unsigned char phase;
    } SceneTeardownEvent;
    typedef struct {
        unsigned char pad0[0x184];
        float x, y, z;
    } SceneTeardownActor;
    typedef struct {
        unsigned char pad0[0x120];
        unsigned int progress;
        unsigned char pad124[0xA78 - 0x124];
        unsigned int flagsA78;
        unsigned char padA7C[0xA98 - 0xA7C];
        unsigned int flagsA98;
        unsigned char padA9C[0xC5C - 0xA9C];
        unsigned int flagsC5C;
    } SceneTeardownContext;
    SceneTeardownEvent *event = object;
    SceneTeardownActor *actor = (SceneTeardownActor *)lbl_802C6280;

    switch (event->phase) {
    case 0:
        actor->x = 0.0f;
        actor->y = 900.0f;
        actor->z = 6000.0f;
        ((SceneTeardownContext *)lbl_803381B0)->flagsA98 &= ~0x80U;
        fn_8018A744(event, 0);
        fn_800FE8C0(actor, 1, 0x17);
        ((SceneTeardownContext *)lbl_803381B0)->flagsC5C |= 0x80000000U;
        ((SceneTeardownContext *)lbl_803381B0)->flagsA78 |= 0x800000U;
        fn_8012A1C0(0);
        event->phase++;
        /* Fall through to poll the audio channel immediately. */
    case 1:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 0);
            ((SceneTeardownContext *)lbl_803381B0)->progress |= 0x80000000U;
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_80151A70(void *object)
{
    extern int fn_8018AC50(void *, void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800D7A54(void *);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern int fn_80005378(int, int, float);
    extern void fn_80003480(void);
    extern void fn_80005108(int, int);
    extern void fn_80151F84(void *, float);
    extern const float lbl_80208F98[], lbl_80208F9C[], lbl_80208FA0[];
    extern const float lbl_80208FA4[], lbl_80208FA8[], lbl_80208FAC[];
    extern const float lbl_80208FB0[], lbl_80208FB4[], lbl_80208FB8[], lbl_80208FBC[], lbl_80208FC0[];
    extern const float lbl_80208FC4[], lbl_80208FC8[], lbl_80208FCC[];
    extern const float lbl_80208FD0[], lbl_80208FD4[], lbl_80208FD8[], lbl_80208FDC[];
    extern const float lbl_80208FE0[], lbl_80208FE4[], lbl_80208FE8[], lbl_80208FEC[];
    extern const float lbl_80208FF0[], lbl_80208FF4[], lbl_80208FF8[], lbl_80208FFC[];
    extern const float lbl_80209000[], lbl_80209004[], lbl_80209008[], lbl_8020900C[];
    typedef struct { float x, y, z; } Vector;
    typedef struct {
        unsigned char pad0[0xC];
        unsigned char *actors;
        unsigned char pad10[0x40 - 0x10];
        int actorCount;
        unsigned char pad44[0xA78 - 0x44];
        unsigned int flagsA78;
        unsigned char padA7c[0xA98 - 0xA7C];
        unsigned int flagsA98;
        unsigned char padA9c[0x1AF4 - 0xA9C];
        Vector target;
        unsigned char pad1B00[4];
        float cameraY;
        unsigned char pad1B08[0x1B24 - 0x1B08];
        float cameraZ;
        unsigned char pad1B28[0x1BA8 - 0x1B28];
        float field1BA8;
        unsigned char pad1Bac[0x1BFC - 0x1BAC];
        float field1BFC, field1C00;
    } Context;
    typedef struct {
        unsigned char pad0[0x91];
        unsigned char phase;
        unsigned char pad92[0x9C - 0x92];
        short counter;
        unsigned char pad9E[0xA4 - 0x9E];
        float speed;
        unsigned char padA8[0xB4 - 0xA8];
        float dx, dy, dz;
        unsigned char padC0[0x1A0 - 0xC0];
        short finished;
    } Event;
    Event *event = object;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;

    if (fn_8018AC50(event, 0, 0)) {
        fn_800FE8C0(event, 2, 0);
        event->finished = 1;
        return;
    }
    switch (event->phase) {
    case 0:
        if (fn_800D7A54(event))
            event->phase++;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_80208F98[0], lbl_80208F9C[0], lbl_80208FA0[0],
            lbl_80208FA4[0], lbl_80208FA8[0], lbl_80208FAC[0]);
        ((Context *)lbl_803381B0)->target = *(Vector *)(player + 0x60);
        break;
    case 1:
        fn_8012A478();
        if (fn_8012A4B0()) {
            fn_8012A368(0x12);
            fn_80005378(2, 30, lbl_80208FB0[0]);
            event->counter = 0;
            event->phase++;
        }
        break;
    case 2:
        ((Context *)lbl_803381B0)->target = *(Vector *)(player + 0x60);
        *(float *)(player + 0x18C) += lbl_80208FB4[0];
        if (++event->counter > 50) {
            ((Context *)lbl_803381B0)->flagsA98 |= 0x80;
            event->counter = 0;
            event->dx = (lbl_80208FB8[0] - *(float *)(player + 0x184)) / lbl_80208FB4[0];
            event->dy = (lbl_80208FBC[0] - *(float *)(player + 0x188)) / lbl_80208FB4[0];
            event->dz = (lbl_80208FC0[0] - *(float *)(player + 0x18C)) / lbl_80208FB4[0];
            event->phase++;
        }
        break;
    case 3:
        *(float *)(player + 0x184) += event->dx;
        *(float *)(player + 0x188) += event->dy;
        *(float *)(player + 0x18C) += event->dz;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_80208FC4[0], lbl_80208FC8[0], lbl_80208FCC[0],
            lbl_80208FD0[0], lbl_80208FD4[0], lbl_80208FD8[0]);
        ((Context *)lbl_803381B0)->field1C00 = ((Context *)lbl_803381B0)->field1BFC = lbl_80208FDC[0];
        ((Context *)lbl_803381B0)->flagsA78 |= 0x08000000;
        if (++event->counter > 29) {
            ((Context *)lbl_803381B0)->flagsA98 &= ~0x80U;
            event->counter = 0;
            event->phase++;
        }
        break;
    case 4:
        event->speed = lbl_80208FE0[0];
        fn_80003480();
        fn_800050EC(0, 2, 1);
        fn_80005108(0, 1);
        event->phase++;
        /* fall through */
    case 5:
        ((Context *)lbl_803381B0)->field1C00 = ((Context *)lbl_803381B0)->field1BFC = lbl_80208FE4[0];
        ((Context *)lbl_803381B0)->flagsA78 |= 0x08000000;
        ((Context *)lbl_803381B0)->cameraY = *(float *)(player + 0x64);
        ((Context *)lbl_803381B0)->field1BA8 = lbl_80208FE8[0];
        if (((Context *)lbl_803381B0)->cameraY > lbl_80208FEC[0])
            ((Context *)lbl_803381B0)->cameraY = lbl_80208FEC[0];
        if (((Context *)lbl_803381B0)->cameraY < lbl_80208FF0[0])
            ((Context *)lbl_803381B0)->cameraY = lbl_80208FF0[0];
        ((Context *)lbl_803381B0)->cameraZ = lbl_80208FF4[0];
        for (actor = ((Context *)lbl_803381B0)->actors;
             actor < ((Context *)lbl_803381B0)->actors + ((Context *)lbl_803381B0)->actorCount * 0x7C8;
             actor += 0x7C8) {
            if (*(unsigned short *)(actor + 0x7B8) == 13)
                fn_80151F84(actor, event->speed);
            if (*(unsigned short *)(actor + 0x7B8) == 14)
                fn_80151F84(actor, event->speed * lbl_80208FF8[0]);
            if (*(unsigned short *)(actor + 0x7B8) == 15)
                fn_80151F84(actor, event->speed * lbl_80208FFC[0]);
            if (*(unsigned short *)(actor + 0x7B8) == 16)
                fn_80151F84(actor, event->speed * lbl_80209000[0]);
            if (*(unsigned short *)(actor + 0x7B8) == 17)
                fn_80151F84(actor, event->speed * lbl_80209004[0]);
            if ((unsigned int)(*(unsigned short *)(actor + 0x7B8) - 18) <= 5)
                fn_80151F84(actor, event->speed * lbl_80208FE0[0]);
            if ((unsigned int)(*(unsigned short *)(actor + 0x7B8) - 59) <= 2)
                fn_80151F84(actor, event->speed * 2.0f);
        }
        event->speed -= lbl_80209008[0];
        if (event->speed <= lbl_8020900C[0])
            fn_800FE8C0(event, 2, 0);
        break;
    }
}

void fn_80151F84(void *event, float increment)
{
    unsigned char *p = event;
    float scale = *(float *)(lbl_803381B0 + 0x52484);
    *(unsigned int *)(p + 0x178) |= 0x10;
    *(float *)(p + 0xA4) += increment * scale;
    if (*(float *)(p + 0xA4) >= 1.0f) {
        *(float *)(p + 0xA4) -= 1.0f;
    }
    fn_801C86F8(p + 0x27C, *(float *)(p + 0xA4), 0.0f, 1.0f);
}

extern void (*lbl_80240C78[])(void *event);

void fn_80151FF4(void *event)
{
    lbl_80240C78[*((unsigned char *)event + 0x90)](event);
}

void fn_8015202C(void *object)
{
    extern short fn_80154844(void);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_8012A2E8(int, int, int);
    extern void fn_8012A478(void);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8009FEC0(int, int, unsigned int);
    typedef struct {
        unsigned char pad0[0x60];
        float f60;
        unsigned char pad64[0x184 - 0x64];
        float x, y, z, rotationX;
        unsigned char pad194[0x1B4 - 0x194];
        float f1B4;
        unsigned char pad1B8[0x25C - 0x1B8];
        float f25C;
        unsigned char pad260[0x7A8 - 0x260];
        unsigned int flags;
    } SceneSpawnActor;
    typedef struct {
        unsigned char pad0[0x90];
        unsigned char state, phase;
        unsigned char pad92[0xA4 - 0x92];
        float timer;
        unsigned char padA8[0xD8 - 0xA8];
        SceneSpawnActor *actor;
    } SceneSpawnEvent;
    SceneSpawnEvent *event = object;
    SceneSpawnActor *player = (SceneSpawnActor *)lbl_802C6280;
    SceneSpawnActor *actor;
    float zero;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (event->phase) {
    case 0:
        if (!fn_80154844())
            event->phase++;
        break;
    case 1:
        event->timer += step;
        if (!(event->timer > 120.0f))
            return;
        actor = fn_8009F3C4(-1, 0x6B707, 0xBE, 0, -2.2f, 255,
            0.0f, 250.0f, player->z + 700.0f, 0x100201, 255, 0);
        event->actor = actor;
        if (actor) {
            fn_800FE8D8(actor, 6, 0, 0, 0);
            actor->x = 640.0f;
            actor->rotationX = 0.29f;
            actor->f60 = 640.0f;
            actor->f1B4 = 640.0f;
            actor->f25C = 640.0f;
            actor->flags &= ~1U;
            fn_8012A2E8(0, 800, 0);
            fn_8012A478();
            {
                register unsigned char *entity asm("r3");
                register unsigned int action asm("r4");
                int actionFlags;
                register unsigned int speed asm("r7");
                unsigned int frame;
                unsigned int updatedFlags;

                /* Keep the animation arguments live across the player flag and position stores. */
                actionFlags = 0;
                speed = 0;
                zero = 0.0f;
                updatedFlags = player->flags;
                updatedFlags |= 1;
                asm("" : "+r"(actionFlags), "+r"(speed) : "f"(zero) : "r3");
                frame = 0;
                asm("" : "+r"(updatedFlags), "+r"(frame));
                player->flags = updatedFlags;
                entity = (unsigned char *)player;
                asm("" : "+r"(entity) : "m"(player->flags) : "r4");
                action = 0x5B;
                asm("" : "+f"(zero) : "r"(action));
                player->x = zero;
                fn_800F93A4(entity, action, frame, actionFlags, speed);
            }
            fn_8018A344(1, 3);
            do {
                fn_8009FEC0(0xBE, 3, 6);
                fn_8009FEC0(8, 4, 6);
                fn_800A0094(0x295, 6);
                *(unsigned int *)(lbl_803381B0 + 0xA78) &= ~0x100000U;
                player->y = 760.0f;
                player->flags |= 0x20;
                fn_8010F5F8(player);
                event->timer = zero;
                event->phase = 0;
                event->state = 1;
            } while (0);
        }
        break;
    }
}

void fn_80152220(void *object)
{
    extern void *fn_800F49B4(int id);
    extern void fn_8018A744(void *event, int flags);
    extern void fn_800FE8C0(void *actor, int state, int action);
    extern void fn_8018B500(int id, int mode, int enabled);
    extern void fn_8012A1C0(int channel);
    extern int fn_8012A200(int channel);
    extern void fn_8012A0E4(int channel, int sound);
    typedef struct {
        unsigned char pad0[0x91];
        unsigned char phase, mode;
        unsigned char pad93[0xD8 - 0x93];
        void *actor;
    } SceneRelativeEvent;
    typedef struct {
        unsigned char pad0[0x184];
        float x, y, z;
        unsigned char pad190[4];
        float rotationY;
        unsigned char pad198[0x7A8 - 0x198];
        unsigned int flags;
    } SceneRelativeActor;
    typedef struct {
        unsigned char pad0[0xA78];
        unsigned int flagsA78;
        unsigned char padA7C[0xA98 - 0xA7C];
        unsigned int flagsA98;
    } SceneRelativeContext;
    SceneRelativeEvent *event = object;
    SceneRelativeActor *player = (SceneRelativeActor *)lbl_802C6280;
    SceneRelativeActor *actor = event->actor;
    SceneRelativeActor *reference = fn_800F49B4(0x61);

    switch (event->phase) {
    case 0:
        fn_8018A744(event, 1);
        fn_8010F5F8(player);
        fn_800FE8C0(player, 1, 0x17);
        player->flags &= ~0x20U;
        player->z = reference->z - 200.0f;
        ((SceneRelativeContext *)lbl_803381B0)->flagsA78 |= 0x800000U;
        actor->flags |= 1;
        fn_800FE8C0(actor, 1, 4);
        actor->x = 0.0f;
        actor->y = player->y;
        actor->z = reference->z + 500.0f;
        actor->rotationY = 3.1415927410125732f;
        ((SceneRelativeContext *)lbl_803381B0)->flagsA98 &= ~0x80000500U;
        fn_8018B500(0x5E, 3, 1);
        if (event->mode != 2)
            fn_8012A1C0(0);
        event->phase++;
        break;
    case 1:
        if (event->mode != 2) {
            if (fn_8012A200(0)) {
                fn_8012A0E4(0, 6);
                fn_8019CF9C(event);
            }
        } else {
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_801523A4(void *object)
{
    extern void *memset_like();
    extern int fn_8018AC50(void *, void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129D10(int, int);
    extern int fn_8012A0C4(int, int);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void fn_8019D768(float *, float *);
    extern void fn_80005378(int, int, float);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern const float lbl_80209048[], lbl_8020904C[], lbl_80209050[];
    extern const float lbl_80209054[], lbl_80209058[], lbl_8020905C[];
    extern const float lbl_80209060[], lbl_80209064[], lbl_80209068[];
    extern const float lbl_8020906C[], lbl_80209070[], lbl_80209074[];
    extern const float lbl_80209078[], lbl_8020907C[], lbl_80209080[];
    extern const float lbl_80209084[], lbl_80209088[];
    typedef struct { float x, y, z; } Vector;
    Vector input;
    Vector output;
    float matrix[12];
    Vector temporary;
    unsigned char *event = object;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(event + 0xD8);

    memset_like(&input, 0, 12);
    memset_like(&output, 0, 12);
    if (fn_8018AC50(event, 0, 0)) {
        fn_800FE8C0(event, 2, 0);
        return;
    }
    switch (event[0x91]) {
    case 0:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(*(float *)(player + 0x60) + lbl_80209048[0],
            *(float *)(player + 0x64) + lbl_8020904C[0],
            *(float *)(player + 0x68) + lbl_80209050[0],
            lbl_80209054[0], lbl_80209058[0], lbl_8020905C[0]);
        *(float *)(event + 0xA4) = lbl_80209060[0];
        fn_80129D10(1, 31);
        event[0x91]++;
        break;
    case 1:
        if (fn_8012A0C4(1, 31))
            break;
        if (!fn_8012A4B0())
            return;
        fn_8012A368(19);
        event[0x91]++;
        break;
    case 2:
        *(float *)(event + 0xA4) += lbl_80209064[0];
        if (*(float *)(event + 0xA4) > lbl_80209068[0])
            *(float *)(event + 0xA4) = lbl_80209068[0];
        *(float *)(actor + 0x188) += *(float *)(event + 0xA4);
        if (*(float *)(actor + 0x188) > lbl_8020906C[0]) {
            *(float *)(actor + 0x188) = lbl_8020906C[0];
            *(float *)(event + 0xA4) = lbl_80209070[0];
            *(float *)(event + 0xAC) = lbl_80209060[0];
            event[0x91]++;
        }
        break;
    case 3:
        *(float *)(event + 0xAC) += lbl_80209074[0];
        if (*(float *)(event + 0xAC) > lbl_80209078[0]) {
            *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x80000000U;
            event[0x91]++;
        }
        break;
    case 4:
        *(float *)(event + 0xA4) += lbl_80209064[0];
        if (*(float *)(event + 0xA4) > lbl_80209060[0]) {
            event[0x91]++;
            *(float *)(event + 0xA4) = lbl_8020907C[0];
        }
        /* fall through */
    case 5:
        if (event[0x91] == 4)
            *(float *)(event + 0xA4) -= lbl_80209080[0];
        /* fall through */
    case 6:
        if (event[0x91] > 3) {
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)(context + 0xA98) |= 0x500;
            if (*(float *)(event + 0xA8) < lbl_80209084[0]) {
                temporary = *(Vector *)(actor + 0x19C);
                fn_8019D768((float *)&temporary, (float *)(context + 0xDF24));
                *(unsigned int *)(lbl_803381B0 + 0xDF20) |= 1;
            } else {
                *(unsigned int *)(context + 0xA98) &= ~0x400U;
                *(unsigned int *)(context + 0xA98) &= ~0x100U;
                fn_80005378(2, 10, lbl_80209078[0]);
                event[0x91]++;
            }
        }
        /* fall through */
    case 7:
        input.z = *(float *)(event + 0xA4);
        output.y = *(float *)(actor + 0x194);
        temporary = output;
        fn_800F89C4(matrix, &temporary);
        fn_801C8A50(matrix, (float *)&input, (float *)&output);
        *(float *)(actor + 0x184) += output.x;
        *(float *)(actor + 0x188) += output.y;
        *(float *)(actor + 0x18C) += output.z;
        *(float *)(event + 0xA8) += lbl_80209074[0];
        if (*(float *)(event + 0xA8) > lbl_80209088[0]) {
            fn_800FE8D8(event, 2, 0, event[0x92], 0);
            return;
        }
        break;
    }
    switch (event[0x92]) {
    case 0:
        if (event[0x91] > 1) {
            fn_8012A1C0(0);
            event[0x92]++;
        }
        break;
    case 1:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 6);
            *(short *)(event + 0x1A2) = 1;
            event[0x92]++;
        }
        break;
    }
}

extern void fn_80153DAC(void);
extern void (*lbl_80240C84[])(void *event);

void fn_80152800(void *event)
{
    if (((unsigned char *)event)[0x90] <= 1) {
        fn_80153DAC();
    }
    lbl_80240C84[((unsigned char *)event)[0x90]](event);
}

void fn_80152858(void *event)
{
    extern void *fn_8009F844(int kind);
    extern int fn_8009F7C4(int kind);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed);
    extern void fn_8009F65C(int mode);
    struct SceneSetupActor {
        unsigned char pad0[0x64];
        float f64;
        unsigned char pad68[0x8C - 0x68];
        unsigned int flags8C;
        unsigned char pad90[0x184 - 0x90];
        float f184;
        float f188;
        float f18C;
        float f190;
        float f194;
        float f198;
        unsigned char pad19C[0x1B8 - 0x19C];
        float f1B8;
        unsigned char pad1BC[0x260 - 0x1BC];
        float f260;
        unsigned char pad264[0x2EC - 0x264];
        float f2EC;
        unsigned char pad2F0[0x7A8 - 0x2F0];
        unsigned int flags7A8;
    };
    struct SceneSetupActor *player = (struct SceneSetupActor *) lbl_802C6280;
    struct SceneSetupActor *actor = fn_8009F844(0xBE);
    if (fn_8009F7C4(0xBE)) {
        fn_8018A344(1, 3);
        fn_8009FEC0(0xBE, 3, 6);
        fn_8009FEC0(8, 4, 6);
        fn_800F93A4(lbl_802C6280, 0x5B, 0, 0, 0);
        fn_800A0094(0x295, 6);
        fn_8009F65C(1);
        player->flags7A8 |= 0x21;
        player->f184 = 0.0f;
        *((unsigned int *) (lbl_803381B0 + 0xA78)) &= ~0x100000U;
        player->f198 = 0.0f;
        player->f190 = 0.0f;
        player->f194 = 0.0f;
        fn_8010F5F8(player);
        /* The one-pass block preserves ProDG's call-argument scheduling. */
        do {
            if (actor) {
                actor->flags8C |= 0x800000;
                actor->f194 = 3.1415927410125732f;
                actor->f188 = 1000.0f;
                actor->f64 = 1000.0f;
                actor->f1B8 = 1000.0f;
                actor->f2EC = 3.1415927410125732f;
                actor->f260 = 1000.0f;
            }
        } while (0);
        ((unsigned char *) event)[0x90] = 1;
    }
}

void fn_8015297C(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_800F49B4(int);
    extern void *fn_8009F844(int);
    extern void fn_8019C7CC(void *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800D75D4(int);
    extern void fn_8018A744(void *, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_8010F614(void *, int, int, int);
    extern void fn_8012A1C0(int);
    extern void fn_800FE8C0(void *, int, int);
    typedef struct { float x, y, z; } Position;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = fn_800F49B4(8);
    unsigned char *other = fn_8009F844(0xBE);
    unsigned char *scene;
    unsigned char *final_scene;
    if (other)
        *(unsigned int *)(other + 0x7A8) |= 0x80000000U;
    if (actor)
        fn_8019C7CC(actor);
    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 4) {
        fn_800FE8D8(player, 1, 15, 0, 1);
        fn_800D75D4(11);
    } else {
        fn_800FE8D8(player, 1, 15, 0, 1);
    }
    fn_8018A744(event, 0);
    fn_800050EC(0, 1, 0);
    scene = lbl_803381B0;
    *(unsigned int *)(scene + 0xA98) &= ~0x80000000U;
    *(unsigned int *)(scene + 0xA74) &= ~0x20000000U;
    *(unsigned int *)(player + 0x2C4) &= ~0x40000U;
    *(unsigned int *)(*(unsigned char **)scene + 0x2C4) &= ~0x40000U;
    scene[0x52432] = 1;
    fn_8010F614(player, 0, 0, 0);
    *(unsigned int *)(player + 0x7A8) &= ~0x20U;
    *(unsigned int *)(lbl_803381B0 + 0x120) |= 0x40000000U;
    actor = fn_800F49B4(0x61);
    if (actor) {
        *(Position *)(actor + 0x184) = *(Position *)(player + 0x184);
        *(int *)(actor + 0x804) = 1;
    }
    final_scene = lbl_803381B0;
    *(unsigned int *)(final_scene + 0xA98) &= ~0x400U;
    *(unsigned int *)(final_scene + 0xA78) &= ~0x100000U;
    *(unsigned int *)(final_scene + 0xA98) &= ~0x100U;
    fn_8012A1C0(0);
    fn_800FE8C0(event, 3, 0);
}
