#include "include_asm.h"

typedef unsigned char u8;

typedef unsigned int u32;

typedef struct SequenceVector {float x, y, z;} SequenceVector;

struct EntityLookupRecord;

extern u8 *lbl_803381B0, *lbl_80338248;

extern u8 lbl_802C6280[], lbl_8023E558[];

extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);

extern int fn_8018ADAC(void *, int);

extern void fn_8018A344(int, int);

extern void fn_8018A6A0(void *, int, float, float, float, float, float);

extern int fn_800FE1AC(void *, int);

extern int fn_80192AA0(int), fn_80192C20(int);

extern void fn_800EA618(void *, void *, int);

extern struct EntityLookupRecord *findActiveEntityById(int);

extern void fn_8012A0E4(int, int);

extern void fn_800050EC(int, int, int);

extern void fn_80004FF8(float, float, float, float, float, float);

extern void fn_80005078(float, float, float, float, float, float);

extern void *fn_800C513C(int, int, float *);

extern int fn_80005378(int, int, float);

extern int fn_80129D10(int, int);

extern void fn_8012A368(int);

extern void fn_801920D0(int, void *, unsigned int);

extern int fn_800F93A4(u8 *, unsigned int, unsigned int, int, unsigned int);

extern int fn_800E348C(u8 *, unsigned int, unsigned int, int, unsigned int);

extern void *fn_8011825C(unsigned int);

extern void fn_8000365C(void *);

extern void fn_801C86F8(void *, float, float, float);

extern void *fn_8019D610(void *, int);

extern void fn_8013ED90(int);

extern void fn_8013F12C(void), fn_8013EAD8(void), fn_8013E638(void);

extern int fn_8012A4B0(void), fn_8018AF60(void *, int);

extern void fn_8018B500(int, int, int), fn_8018A744(void *, int), fn_8019CF9C(void *);

extern void fn_8013E13C(u8 *);

struct Event027ToggleState;

extern void fn_8013F024(struct Event027ToggleState *);

void fn_8013C228(u8 *event)
{
#define W(p,o) (*(u32 *)((u8 *)(p)+(o)))
#define H(p,o) (*(short *)((u8 *)(p)+(o)))
#define B(p,o) (*(u8 *)((u8 *)(p)+(o)))
#define F(p,o) (*(float *)((u8 *)(p)+(o)))
#define P(p,o) (*(u8 **)((u8 *)(p)+(o)))
#define LOOK(id) ((u8 *)findActiveEntityById(id))
#define PLAY(id) fn_8000365C(fn_8011825C(id))
#define ACTION(p,n,f,b,s) fn_800F93A4(p,n,f,b,s)
#define MOTION(p,n,f,b,s) fn_800E348C(p,n,f,b,s)
#define NEXT() (++B(event,0x90))
#define ADVANCE() (F(event,0xa4) += 1.0f)
#define SCREEN_ON(mask) { \
    u8 *screen_context = lbl_803381B0, *screen = lbl_80338248; \
    W(screen_context, 0xa98) |= (mask); \
    W(screen, 0) |= 1; \
    F(screen, 4) = (float)(W(screen_context, 0xac) / 2); \
    F(screen, 8) = (float)(W(screen_context, 0xb0) / 2); \
}
#define SCREEN_OFF(mask) { \
    u8 *screen_context = lbl_803381B0, *screen = lbl_80338248; \
    W(screen_context, 0xa98) &= ~(mask); \
    W(screen, 0) &= ~1u; \
}
#define SCREEN_OFF2(m1,m2) { \
    u8 *screen_context = lbl_803381B0, *screen = lbl_80338248; \
    W(screen_context, 0xa98) &= ~(m1); \
    W(screen_context, 0xa98) &= ~(m2); \
    W(screen, 0) &= ~1u; \
}

    register u8 *actor1 asm("r19") = P(event, 0xd8);
    u8 *actor2 = P(event, 0xdc);
    u8 *actor3 = P(event, 0xe0);
    u8 *actor4 = P(event, 0xe4);
    u8 *camera = P(lbl_803381B0, 0x18);
    u8 *player = lbl_802C6280, *actor5, *obj, *node;
    int kind, state;
    u8 *context = lbl_803381B0;
    float position[3];
    SequenceVector saved_position;
    asm("" : "+r"(actor1), "+r"(actor2), "+r"(actor3), "+r"(actor4));
    W(context, 0xa98) &= ~0x8000u;
    H(context, 0xe0) = 0;
    fn_8018ADAC(event, 0);
    state = B(event, 0x90);
    switch (state) {
    case 0:
        W(lbl_803381B0, 0xdc) = state;
        actor1 = fn_8009F3C4(-1, 0x707, 6, 0, -0.79f, 0xff, 0.0f, 0.0f, 0.0f, 0x202, 0xff, 0);
        P(event, 0xd8) = actor1;
        actor2 = fn_8009F3C4(-1, 0x707, 0xe9, 1, 0.0f, 0xff, 0.0f, 0.0f, 0.0f, 0x202, 0xff, 0);
        P(event, 0xdc) = actor2;
        kind = fn_80192AA0(0);
        actor3 = fn_8009F3C4(-1, 0x707, kind, fn_80192C20(0), 0.0f, 0xff, 0.0f, 0.0f, 0.0f, 0x202, 0xff, 0);
        P(event, 0xe0) = actor3;
        actor4 = fn_8009F3C4(-1, 0x707, 0x85, 0, 0.0f, 0xff, 0.0f, 0.0f, 0.0f, 0x202, 0xff, 0);
        P(event, 0xe4) = actor4;
        actor5 = fn_8009F3C4(-1, 0x707, 0x7c, 0, 0.0f, 0xff, 0.0f, 0.0f, 0.0f, 0x202, 0xff, 0);
        P(event, 0xe8) = actor5;
        fn_8018A344(1, 0);
        W(lbl_803381B0, 0xa70) |= 0x2000;
        fn_8018A6A0(player, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        context = lbl_803381B0;
        H(context, 0xe0) = state;
        W(context, 0xa98) &= ~0x8000u;
        fn_800FE1AC(player, 0);
        W(player, 0x17c) &= ~0x1f80000u;
        W(player, 0x17c) &= ~0x10000u;
        W(player, 0x17c) |= 0x8000;
        W(player, 0x17c) &= ~0x6000u;
        W(player, 0x17c) |= 0x1000;
        W(player, 0x17c) &= ~0x800u;
        fn_8018A6A0(actor1, 1, -266.0f, -303.7f, -738.8f, 0.0f, 10.0f);
        H(actor1, 0x9d2) = 1;
        W(actor1, 0x8c) &= ~4u;
        W(actor1, 0x17c) &= ~0x1000000u;
        W(actor1, 0x17c) |= 0x800000;
        W(actor1, 0x17c) &= ~0x400000u;
        W(actor1, 0x17c) |= 0x200000;
        node = P(actor1, 0xb28);
        F(node, 0x80) = 10.0f;
        F(node, 0x7c) = 10.0f;
        F(node, 0x78) = 10.0f;
        H(node, 0x2ca) = 10;
        fn_8018A6A0(actor2, 1, 0.0f, -450.0f, -600.0f, 0.0f, 1.0f);
        W(actor2, 0x8c) &= ~4u;
        W(actor2, 0x17c) &= ~0x2000000u;
        W(actor2, 0x17c) |= 0x1000000;
        W(actor2, 0x17c) &= ~0x800000u;
        W(actor2, 0x17c) &= ~0x100000u;
        W(actor2, 0x17c) |= 0x80000;
        W(actor2, 0x17c) &= ~0x40000u;
        fn_8018A6A0(actor3, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        W(actor3, 0x17c) &= ~0x4000000u;
        W(actor3, 0x17c) |= 0x9000000;
        W(actor3, 0x17c) &= ~0x800000u;
        fn_8018A6A0(actor4, 1, -266.0f, -303.7f, -738.8f, 0.0f, 10.0f);
        W(actor4, 0x8c) &= ~4u;
        W(actor4, 0x17c) &= ~0x1000000u;
        W(actor4, 0x17c) |= 0x800000;
        W(actor4, 0x17c) &= ~0x600000u;
        W(actor4, 0x17c) |= 0x100000;
        W(actor4, 0x17c) &= 0xee907fffu;
        fn_8018A6A0(actor5, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        fn_800EA618(actor5 + 0x250, actor4, 4);
        W(actor5, 0x178) |= 0xa0000;
        H(event, 0x9c) = H(event, 0x9e) = H(event, 0xa0) = state;
        F(event, 0xa4) = F(event, 0xa8) = (float)state;
        obj = LOOK(15);
        {
            float x = F(obj, 0x60), y = F(obj, 0x64), z = F(obj, 0x68);
            F(obj, 0xa4) = x;
            F(obj, 0xa8) = y;
            F(obj, 0xac) = z;
        }
        obj = LOOK(78);
        {
            float x = F(obj, 0x60), y = F(obj, 0x64), z = F(obj, 0x68);
            F(obj, 0xa4) = x;
            F(obj, 0xa8) = y;
            F(obj, 0xac) = z;
        }
        obj = LOOK(321);
        {
            float x = F(obj, 0x60), y = F(obj, 0x64), z = F(obj, 0x68);
            F(obj, 0xa4) = x;
            F(obj, 0xa8) = y;
            F(obj, 0xac) = z;
        }
        obj = LOOK(322);
        {
            float x = F(obj, 0x60), y = F(obj, 0x64), z = F(obj, 0x68);
            F(obj, 0xa4) = x;
            F(obj, 0xa8) = y;
            F(obj, 0xac) = z;
        }
        obj = LOOK(579);
        {
            float x = F(obj, 0x60), y = F(obj, 0x64), z = F(obj, 0x68);
            F(obj, 0xa4) = x;
            F(obj, 0xa8) = y;
            F(obj, 0xac) = z;
        }
        obj = LOOK(580);
        {
            float x = F(obj, 0x60), y = F(obj, 0x64), z = F(obj, 0x68);
            F(obj, 0xa4) = x;
            F(obj, 0xa8) = y;
            F(obj, 0xac) = z;
        }
        B(event, 0x90) = 10;
        obj = LOOK(0x20);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x21);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x22);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x23);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x24);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x25);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x26);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x27);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x28);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x29);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x2a);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x2b);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x2c);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x2d);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x2e);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x2f);
        W(obj, 0x8c) &= ~4u;
        obj = LOOK(0x30);
        W(obj, 0x8c) &= ~4u;
        break;
    case 10:
        fn_8012A0E4(0, 10);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(-7.62f, 550.0f, -187.43f, 0.03f, 0.0f, 1081.0f);
        obj = LOOK(0x13);
        W(obj, 0x8c) |= 4;
        obj = LOOK(0x14);
        W(obj, 0x8c) &= ~4u;
        H(event, 0x9c) = 0;
        NEXT();
        break;
    case 11:
        if (++H(event, 0x9c) > 209) {
            obj = LOOK(0x13);
            if (B(obj, 0x277) <= 16) {
                obj = LOOK(0x13);
                W(obj, 0x8c) &= ~4u;
                obj = LOOK(0x14);
                B(obj, 0x277) = 0;
                W(obj, 0x8c) |= 0x14;
                H(event, 0x9c) = 0;
                NEXT();
            } else {
                B(obj, 0x277) -= 4;
                W(obj, 0x8c) |= 0x10;
            }
        }
        break;
    case 12:
        if (++H(event, 0x9c) > 899) {
            obj = LOOK(0x14);
            if (B(obj, 0x277) <= 16) {
                W(obj, 0x8c) &= ~4u;
                fn_800050EC(0, 0, 1);
                fn_80005078(0.0f, 663.015f, -811.602f, 0.0f, 335.584f, 532.622f);
                H(event, 0x9c) = 0;
                NEXT();
            } else {
                B(obj, 0x277) -= 4;
                W(obj, 0x8c) |= 0x10;
            }
        } else {
            obj = LOOK(0x14);
            if (B(obj, 0x277) <= 240) {
                B(obj, 0x277) += 4;
                W(obj, 0x8c) |= 0x10;
            } else if (W(obj, 0x8c)&0x10) {
                B(obj, 0x277) = 255;
                W(obj, 0x8c) &= ~0x10u;
            }
        }
        break;
    case 13:
        if (++H(event, 0x9c) > 59) {
            H(event, 0x9c) = 0;
            NEXT();
        }
        break;
    case 14: {
        u8 *effect;
        position[0] = 494.26f;
        position[1] = 320.0f;
        position[2] = -580.7f;
        effect = fn_800C513C(0x141, 0x33, position);
        F(effect, 0x98) = F(effect, 0x94) = F(effect, 0x90) = 6.0f;
        F(effect, 0xb4) = 254.0f;
        F(effect, 0x9c) = 0.2f;
        fn_80005378(3, 70, 40.0f);
        H(event, 0x9c) = 0;
        fn_80129D10(1, 5);
        NEXT();
        break;
    }
    case 15:
        if (++H(event, 0x9c) >= 66.0) {
            H(event, 0x9c) = 0;
            NEXT();
        }
        break;
    case 16:
        fn_8012A368(0);
        fn_801920D0(32, lbl_8023E558, 0);
        ACTION(actor4, 0xb5, 0, 0, 0);
        F(actor4, 0x78) = F(actor4, 0x7c) = F(actor4, 0x80) = 10.0f;
        W(actor4, 0x8c) |= 4;
        PLAY(0x46);
        fn_80005378(3, 20, 40.0f);
        F(camera, 0x18) = 0.0f;
        F(event, 0xa4) = 0.0f;
        {
            int next_state = B(event, 0x90)+1;
            H(event, 0x9c) = 0;
            B(event, 0x90) = next_state;
            H(event, 0x9e) = 0;
        }
        break;
    case 17:
        if (F(event, 0xa4) == 312.0) ACTION(actor4, 0xb7, 0, 1, 20);
        if (ADVANCE() >= 394.20000000000005) {
            if (++H(event, 0x9c) > 59) {
                B(event, 0x90) = 21;
                break;
            }
            if (++H(event, 0x9e) == 10) {
                ACTION(actor1, 0xf7, 0, 1, 0);
                {
                    u8 *cue_context = lbl_803381B0;
                    W(actor1, 0x8c) |= 4;
                    W(actor4, 0x8c) |= 0x10;
                    W(cue_context, 0xa98) |= 0x400;
                }
            }
            obj = LOOK(0x48);
            W(obj, 0x8c) |= 0x10;
            if (B(obj, 0x274) > 15) B(obj, 0x274) -= 16;
            else B(obj, 0x274) = 0;
            if (B(obj, 0x275) > 15) B(obj, 0x275) -= 16;
            else B(obj, 0x275) = 0;
            if (B(obj, 0x276) > 15) B(obj, 0x276) -= 16;
            else B(obj, 0x276) = 0;
            obj = LOOK(0x4b);
            W(obj, 0x8c) |= 0x10;
            if (B(obj, 0x274) > 15) B(obj, 0x274) -= 16;
            else B(obj, 0x274) = 0;
            if (B(obj, 0x275) > 15) B(obj, 0x275) -= 16;
            else B(obj, 0x275) = 0;
            if (B(obj, 0x276) > 15) B(obj, 0x276) -= 16;
            else B(obj, 0x276) = 0;
            {
                float z = F(actor4, 0x68)+8.0f, y = F(actor4, 0x64)-2.0f;
                F(actor4, 0x68) = z;
                F(actor4, 0x64) = y;
            }
            /* The sequence takes a three-word stack copy of the position here. */
            saved_position = *(SequenceVector *)(actor4 + 0x60);
            if (B(actor4, 0x277) > 7) B(actor4, 0x277) -= 8;
            else {
                B(actor4, 0x277) = 0;
                W(actor4, 0x8c) &= ~4u;
            }
        }
        break;
    case 21:
        if (ADVANCE() >= 1118.4) {
            obj = LOOK(0x20);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x21);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x22);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x23);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x24);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x25);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x26);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x27);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x28);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x29);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x2a);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x2b);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x2c);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x2d);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x2e);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x2f);
            W(obj, 0x8c) |= 4;
            obj = LOOK(0x30);
            W(obj, 0x8c) = W(obj, 0x8c) | 4;
            {
                register u8 *argument asm("r3") = player;
                asm("" : "+r"(argument));
                ACTION(argument, 0xb4, 0, 0, 0);
            }
            W(player, 0x17c) |= 0x10000;
            W(player, 0x17c) &= ~0x8000u;
            MOTION(actor3, 8, 0, 0, 0);
            W(actor4, 0x8c) &= ~4u;
            NEXT();
        }
        break;
    case 22:
        if (F(event, 0xa4) >= 1177.2) {
            if (F(camera, 0x18) <= -3.7f) {
                F(camera, 0x18) = -3.7f;
                if (W(lbl_803381B0, 0xa9c)&0x40) {
                    context = lbl_803381B0;
                    W(context, 0xa98) &= ~0x40u;
                    W(context, 0xa98) &= ~0x400u;
                }
            } else F(camera, 0x18) -= 0.06f;
        }
        if (ADVANCE() >= 1537.2) {
            PLAY(0x4a);
            {
                register u8 *argument asm("r3") = player;
                asm("" : "+r"(argument));
                ACTION(argument, 0xb6, 90, 0, 0);
            }
            W(player, 0x17c) &= ~0x10000u;
            W(player, 0x17c) |= 0x8000;
            MOTION(actor3, 9, 90, 0, 0);
            F(camera, 0x18) = -4.49f;
            W(actor1, 0x8c) &= ~4u;
            obj = LOOK(0x48);
            W(obj, 0x274) = W(obj, 0x278);
            obj = LOOK(0x4b);
            {
                u8 *matrix = lbl_803381B0 + 0x1dfc;
                const float zero = 0.0f, z = -4000.0f;
                W(obj, 0x274) = W(obj, 0x278);
                fn_801C86F8(matrix, zero, zero, z);
            }
            NEXT();
        }
        break;
    case 23:
        if (F(event, 0xa4) == 1807.0f) W(lbl_803381B0, 0xa98) |= 0x80000;
        if (ADVANCE() >= 3334.7999999999997) {
            ACTION(actor2, 0xb8, 0, 0, 0);
            F(actor2, 0x78) = F(actor2, 0x7c) = F(actor2, 0x80) = 12.0f;
            W(actor2, 0x8c) |= 4;
            F(camera, 0x18) = -0.26f;
            NEXT();
        }
        break;
    case 24:
        if (F(event, 0xa4) == 3384.0f) SCREEN_ON(0x100);
        if (F(event, 0xa4) == 3539.0f) SCREEN_OFF(0x100u);
        if (ADVANCE() >= 4689.599999999999) {
            PLAY(0x4e);
            {
                register u8 *argument asm("r3") = player;
                asm("" : "+r"(argument));
                ACTION(argument, 0xbd, 0, 0, 0);
            }
            MOTION(actor3, 10, 0, 0, 0);
            {
                u8 *matrix = lbl_803381B0 + 0x1dfc;
                register float x asm("fr1") = 0.0f;
                register float y asm("fr2") = x;
                register float z asm("fr3") = y;
                F(camera, 0x18) = -3.58f;
                fn_801C86F8(matrix, x, y, z);
            }
            NEXT();
        }
        break;
    case 25:
        if (ADVANCE() >= 5656.2) {
            PLAY(0x50);
            {
                register u8 *argument asm("r3") = actor1;
                register unsigned int frame asm("r5") = 0;
                register int flags_arg asm("r6") = 0;
                register unsigned int speed asm("r7") = 0;
                asm("" : "+r"(argument) : "r"(frame), "r"(flags_arg), "r"(speed));
                ACTION(argument, 0xb9, frame, flags_arg, speed);
            }
            W(actor1, 0x8c) |= 4;
            F(actor1, 0x64) = F(actor1, 0x60) = 0.0f;
            F(actor1, 0x68) = 16000.0f;
            F(actor1, 0x78) = F(actor1, 0x7c) = F(actor1, 0x80) = 1.0f;
            F(camera, 0x18) = -2.15f;
            fn_8019D610(P(actor1, 0x84), 4);
            SCREEN_ON(0x200100);
            NEXT();
        }
        break;
    case 26:
        if (ADVANCE() >= 5887.14) {
            SCREEN_OFF2(0x200000u, 0x100u);
            PLAY(0x52);
            {
                register u8 *argument asm("r3") = player;
                asm("" : "+r"(argument));
                ACTION(argument, 0xc9, 0, 0, 0);
            }
            MOTION(actor3, 11, 0, 0, 0);
            W(actor1, 0x8c) &= ~4u;
            F(camera, 0x18) = -3.2f;
            NEXT();
        }
        break;
    case 27:
        if (ADVANCE() >= 6551.14) {
            fn_80005378(6, 140, 8.0f);
            W(lbl_803381B0, 0xa98) |= 0x400;
            NEXT();
        }
        break;
    case 28:
        if (ADVANCE() >= 6642.0) {
            PLAY(0x56);
            fn_80005378(6, 440, 8.0f);
            fn_8013ED90(0);
            {
                register u8 *argument asm("r3") = actor2;
                asm("" : "+r"(argument));
                ACTION(argument, 0xba, 0, 0, 0);
            }
            F(actor2, 0x60) = 0.0f;
            F(actor2, 0x68) = F(actor2, 0x64) = -450.0f;
            F(actor2, 0x78) = F(actor2, 0x7c) = F(actor2, 0x80) = 12.0f;
            {
                register u8 *argument asm("r3") = player;
                asm("" : "+r"(argument));
                ACTION(argument, 0xdf, 0, 1, 0);
            }
            MOTION(actor3, 12, 0, 0, 0);
            fn_801C86F8(lbl_803381B0 + 0x1dfc, 0.0f, 0.0f, -4000.0f);
            F(camera, 0x18) = -5.64f;
            NEXT();
        }
        break;
    case 29:
        if (ADVANCE() >= 7140.0) {
            PLAY(0x58);
            W(lbl_803381B0, 0xa98) &= ~0x400u;
            fn_8013ED90(1);
            fn_801C86F8(lbl_803381B0 + 0x1dfc, 0.0f, 0.0f, 0.0f);
            W(actor2, 0x8c) &= ~4u;
            F(camera, 0x18) = -2.97f;
            NEXT();
        }
        break;
    case 30:
        if (ADVANCE() >= 7296.0) {
            ACTION(actor2, 0xbb, 0, 0, 0);
            W(actor2, 0x8c) |= 4;
            F(actor2, 0x60) = 0.0f;
            F(actor2, 0x68) = F(actor2, 0x64) = -450.0f;
            F(actor2, 0x78) = F(actor2, 0x7c) = F(actor2, 0x80) = 10.0f;
            NEXT();
        }
        break;
    case 31:
        if (ADVANCE() >= 7446.6) {
            PLAY(0x5a);
            fn_80005378(3, 20, 10.0f);
            fn_801C86F8(lbl_803381B0 + 0x1dfc, 0.0f, 0.0f, -4000.0f);
            fn_8013ED90(0);
            {
                register u8 *argument asm("r3") = actor2;
                asm("" : "+r"(argument));
                ACTION(argument, 0xbc, 0, 0, 0);
            }
            W(actor2, 0x17c) &= ~0x80000u;
            W(actor2, 0x17c) |= 0x2100000;
            W(actor2, 0x17c) &= ~0x1000000u;
            F(actor2, 0x60) = 200.0f;
            F(actor2, 0x64) = 96.0f;
            F(actor2, 0x68) = -476.0f;
            F(actor2, 0x78) = F(actor2, 0x7c) = F(actor2, 0x80) = 8.0f;
            MOTION(actor3, 13, 0, 1, 0);
            fn_800EA618(actor3 + 0x250, actor2, 11);
            F(actor3, 0x60) = 9.0f;
            F(actor3, 0x64) = 0.0f;
            F(actor3, 0x68) = -4.0f;
            F(actor3, 0x6c) = 1.4f;
            F(actor3, 0x78) = F(actor3, 0x7c) = F(actor3, 0x80) = 0.15f;
            H(event, 0x9c) = 0;
            F(camera, 0x18) = -5.64f;
            NEXT();
        }
        break;
    case 32:
        if (ADVANCE() >= 8004.599999999999) {
            {
                register u8 *argument asm("r3") = actor4;
                register int flags_arg asm("r6") = 0;
                register unsigned int speed asm("r7") = 0;
                asm("" : "+r"(argument) : "r"(flags_arg), "r"(speed));
                ACTION(argument, 0xc3, 0, flags_arg, speed);
            }
            W(actor4, 0x17c) &= ~0x800000u;
            W(actor4, 0x17c) |= 0x1200000;
            W(actor4, 0x17c) &= ~0x100000u;
            F(actor4, 0x78) = F(actor4, 0x7c) = F(actor4, 0x80) = 8.0f;
            W(actor4, 0x8c) |= 4;
            W(actor4, 0x8c) &= ~0x10u;
            F(actor4, 0x60) = -1480.0f;
            F(actor4, 0x64) = 280.0f;
            F(actor4, 0x68) = -320.0f;
            F(actor4, 0x70) = 1.5707964f;
            ACTION(player, 0xbf, 0, 0, 15);
            H(event, 0x9c) = 0;
            NEXT();
        }
        break;
    case 33:
        ADVANCE();
        if (H(event, 0x9c) == 90) fn_8013F12C();
        if (H(event, 0x9c) == 205) fn_8013EAD8();
        if (H(event, 0x9c) == 250) fn_8013E638();
        if (F(event, 0xa4) == 8207.0f) SCREEN_OFF(0x100u);
        if (++H(event, 0x9c) > 449) {
            W(lbl_803381B0, 0xa98) &= ~0x400u;
            PLAY(0x5c);
            {
                register u8 *argument asm("r3") = actor4;
                asm("" : "+r"(argument));
                ACTION(argument, 0xc4, 0, 0, 0);
            }
            W(actor4, 0x17c) &= ~0x1000000u;
            W(actor4, 0x17c) |= 0x800000;
            W(actor4, 0x17c) &= ~0x200000u;
            W(actor4, 0x17c) |= 0x100000;
            F(actor4, 0x70) = F(actor4, 0x60) = 0.0f;
            F(actor4, 0x64) = 280.0f;
            F(actor4, 0x68) = 700.0f;
            {
                register u8 *argument asm("r3") = player;
                asm("" : "+r"(argument));
                ACTION(argument, 0xc0, 0, 0, 0);
            }
            F(player, 0x60) = 0.0f;
            F(player, 0x64) = 200.0f;
            F(player, 0x68) = 300.0f;
            fn_801C86F8(lbl_803381B0 + 0x1dfc, 0.0f, 0.0f, -8000.0f);
            W(actor3, 0x8c) &= ~4u;
            W(actor2, 0x8c) &= ~4u;
            W(actor4, 0x8c) |= 4;
            F(camera, 0x18) = -5.36f;
            H(event, 0x9c) = 0;
            NEXT();
        }
        break;
    case 34:
        ++H(event, 0x9c);
        ADVANCE();
        if (H(event, 0x9c) > 199) {
            PLAY(0x5e);
            {
                register u8 *argument asm("r3") = player;
                asm("" : "+r"(argument));
                ACTION(argument, 0xc1, 0, 0, 0);
            }
            F(player, 0x60) = 0.0f;
            F(player, 0x64) = 280.0f;
            F(player, 0x68) = 520.0f;
            F(player, 0x70) = -3.1415927f;
            ACTION(actor4, 0xc5, 0, 0x80, 0);
            F(actor4, 0x60) = 0.0f;
            F(actor4, 0x64) = 300.0f;
            F(actor4, 0x68) = 800.0f;
            F(actor4, 0x78) = F(actor4, 0x7c) = F(actor4, 0x80) = 10.0f;
            F(actor4, 0x70) = -3.1415927f;
            F(camera, 0x18) = -3.55f;
            H(event, 0x9c) = 0;
            NEXT();
        }
        break;
    case 35:
        ++H(event, 0x9c);
        ADVANCE();
        if (H(event, 0x9c) > 99) {
            (*(unsigned short *)(actor4 + 0xd8)) &= 0xff7f;
            H(event, 0x9c) = 0;
            NEXT();
        }
        break;
    case 36:
        ++H(event, 0x9c);
        ADVANCE();
        if (H(event, 0x9c) > 119) {
            PLAY(0x60);
            {
                register u8 *argument asm("r3") = actor4;
                asm("" : "+r"(argument));
                ACTION(argument, 0xc8, 0, 0, 0);
            }
            W(actor4, 0x17c) &= ~0x800000u;
            W(actor4, 0x17c) |= 0x1200000;
            W(actor4, 0x17c) &= ~0x100000u;
            F(actor4, 0x64) = 200.0f;
            F(actor4, 0x70) = 0.0f;
            F(actor4, 0x60) = -300.0f;
            F(actor4, 0x68) = 1059.96f;
            W(actor4, 0x8c) &= ~4u;
            ACTION(player, 0xc2, 0, 0, 0);
            F(player, 0x60) = 0.0f;
            F(player, 0x64) = 200.0f;
            F(player, 0x68) = 500.0f;
            F(player, 0x70) = 0.0f;
            W(lbl_803381B0, 0xa98) |= 0x500;
            F(camera, 0x18) = -1.45f;
            H(event, 0x9c) = 0;
            NEXT();
        }
        break;
    case 37:
        ++H(event, 0x9c);
        ADVANCE();
        if (H(event, 0x9c) > 129) {
            PLAY(0x62);
            {
                register u8 *argument asm("r3") = actor4;
                asm("" : "+r"(argument));
                ACTION(argument, 0xc6, 0, 0, 0);
            }
            {
                /* Keep the flags and position values live through action setup. */
                register u32 flags asm("r0");
                register float height asm("fr13");
                float rotation;
                float scale;
                register float zero asm("fr31");
                height = 700.0f;
                zero = 0.0f;
                rotation = -3.1415927f;
                scale = 8.0f;
                F(actor4, 0x64) = F(actor4, 0x60) = zero;
                flags = W(actor4, 0x8c) | 4;
                W(actor4, 0x8c) = flags;
                F(actor4, 0x68) = height;
                F(actor4, 0x70) = rotation;
                F(actor4, 0x78) = F(actor4, 0x7c) = F(actor4, 0x80) = scale;
                {
                    register u8 *argument asm("r3") = player;
                    register unsigned int index asm("r4") = 0xc7;
                    register unsigned int frame asm("r5") = 0;
                    register unsigned int speed asm("r7") = 0;
                    asm("" : "+r"(frame), "+r"(index) : "r"(flags), "r"(actor4));
                    asm("" : "+r"(argument) : "r"(speed));
                    ACTION(argument, index, frame, 0, speed);
                }
            }
            fn_800EA618(player + 0x250, actor4, 7);
            F(player, 0x60) = -8.0f;
            F(player, 0x68) = -3.0f;
            F(player, 0x6c) = 1.5707964f;
            F(player, 0x70) = F(player, 0x64) = 0.0f;
            F(player, 0x74) = -1.5707964f;
            F(player, 0x78) = F(player, 0x7c) = F(player, 0x80) = 0.125f;
            F(camera, 0x18) = -1.19f;
            SCREEN_OFF2(0x400u, 0x100u);
            H(event, 0x9c) = 0;
            NEXT();
        }
        break;
    case 38:
        ++H(event, 0x9c);
        ADVANCE();
        if (H(event, 0x9c) > 259) {
            PLAY(0x64);
            SCREEN_ON(0x500);
            W(player, 0x8c) &= ~4u;
            W(actor4, 0x8c) &= ~4u;
            H(event, 0x9c) = 0;
            NEXT();
        }
        break;
    case 39:
        ADVANCE();
        if (fn_8012A4B0()) {
            H(event, 0x9c) = 0;
            B(event, 0x90) = 100;
        }
        break;
    case 100:
        NEXT();
        break;
    case 101:
        if (fn_8018AF60(event, 4)) return;
        B(event, 0x90) = 110;
        /* fall through */
    case 110:
        SCREEN_OFF2(0x400u, 0x100u);
        fn_800EA618(player + 0x250, 0, 0);
        W(player, 0x8c) |= 4;
        fn_8018B500(2, 3, 1);
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        break;
    }
    fn_8013E13C(event);
    fn_8013F024((struct Event027ToggleState *)event);
#undef W
#undef H
#undef B
#undef F
#undef P
#undef LOOK
#undef PLAY
#undef ACTION
#undef MOTION
#undef NEXT
#undef ADVANCE
#undef SCREEN_ON
#undef SCREEN_OFF
#undef SCREEN_OFF2
}

void fn_8013E13C(unsigned char *event)
{
    struct StageCueActor;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float lbl_802074B0[], lbl_802074B4[];
    extern float lbl_802074BC[], lbl_802074C0[];
    extern void *fn_8011825C(unsigned int);
    extern void fn_800D8464(struct StageCueActor *, int *);
    extern void fn_8000365C(void *);
    extern int fn_80005378(int, int, float);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    struct StageCueActor *actor1 = *(struct StageCueActor **)(event + 0xd8);
    struct StageCueActor *actor2 = *(struct StageCueActor **)(event + 0xdc);
    struct StageCueActor *actor3 = *(struct StageCueActor **)(event + 0xe0);
    struct StageCueActor *player = (struct StageCueActor *)lbl_802C6280;
    unsigned char *camera = *(unsigned char **)(lbl_803381B0 + 0x18);

    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x45e)
        fn_800D8464(player, fn_8011825C(0xa));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x49a) {
        fn_8000365C(fn_8011825C(0x48));
        *(unsigned int *)(lbl_803381B0 + 0xa98) |= 0x40;
    }
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x863)
        fn_800D8464(player, fn_8011825C(0x12));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x571)
        fn_800D8464(actor3, fn_8011825C(0xe));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x92d)
        fn_800D8464(player, fn_8011825C(0x1a));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0xa72)
        fn_800D8464(actor3, fn_8011825C(0x16));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0xc00)
        fn_800D8464(player, fn_8011825C(0x20));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0xd42)
        fn_800D8464(actor2, fn_8011825C(0xc));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x1251)
        fn_800D8464(player, fn_8011825C(0x26));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x12a4)
        fn_800D8464(actor3, fn_8011825C(0x1c));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x94c)
        fn_800D8464(actor3, fn_8011825C(0x30));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x1544)
        fn_800D8464(player, fn_8011825C(0x2a));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x1618)
        fn_800D8464(actor1, fn_8011825C(0x10));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x16c3)
        fn_800D8464(actor3, fn_8011825C(0x22));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x179a)
        fn_800D8464(player, fn_8011825C(0x2e));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x189e) {
        fn_800D8464(actor3, fn_8011825C(0x28));
        fn_800D8464(player, fn_8011825C(0x44));
    }
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x1a2e)
        fn_800D8464(actor2, fn_8011825C(0x14));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x1bf4)
        fn_800D8464(player, fn_8011825C(0x32));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x1d28)
        fn_800D8464(actor3, fn_8011825C(0x2c));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x1f0a)
        fn_800D8464(player, fn_8011825C(0x34));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x21cd)
        fn_800D8464(player, fn_8011825C(0x38));
    if (*(float *)(event + 0xa4) == lbl_802074B0[0])
        fn_800D8464(player, fn_8011825C(0x3a));
    if (*(float *)(event + 0xa4) == lbl_802074B4[0])
        fn_800D8464(player, fn_8011825C(0x3c));
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0xc14) {
        fn_8000365C(fn_8011825C(0x4c));
        *(unsigned int *)(lbl_803381B0 + 0xa98) &= ~0x80000u;
        *(float *)(camera + 0x18) = -2.86f;
    }
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x1db3)
        fn_80005378(3, 20, lbl_802074BC[0]);
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x1e42)
        fn_80005378(3, 20, lbl_802074BC[0]);
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x1ed6)
        fn_80005378(3, 20, lbl_802074BC[0]);
    if (*(int *)(lbl_803381B0 + 0x524f8) == 0x1f55)
        fn_80005378(3, 20, lbl_802074BC[0]);
    if (*(float *)(event + 0xa4) == lbl_802074C0[0])
        fn_800E28FC(0x04000000, 0, -1, 60, 0);
}

extern void *fn_800D2FE4(int, int, int, int, float, float, float, int);

void fn_8013E638(void)
{
    fn_800D2FE4(0x3c2, -7, 1350, 17, 3.0f, -0.6f, 0.034906585f, 30);
    fn_800D2FE4(0x3c2, -100, 1350, 17, 3.0f, -0.5f, 0.17453294f, 50);
    fn_800D2FE4(0x3c3, -200, 1350, 17, 2.0f, -0.4f, -0.08726647f, 87);
    fn_800D2FE4(0x3c2, 100, 1350, 17, 1.0f, -0.4f, 0.122173056f, 40);
    fn_800D2FE4(0x3c3, 200, 1350, 17, 3.0f, -0.5f, 0.08726647f, 104);
    fn_800D2FE4(0x3c5, 70, 1350, 17, 1.0f, -0.7f, -0.17453294f, 94);
    fn_800D2FE4(0x3c2, -80, 1350, 17, 2.0f, -0.6f, 0.08726647f, 114);
    fn_800D2FE4(0x3c2, -372, 1350, 17, 1.0f, -0.6f, -0.13962634f, 127);
    fn_800D2FE4(0x3c4, 240, 1350, 17, 2.0f, -0.7f, 0.22689281f, 140);
    fn_800D2FE4(0x3c5, 9, 1350, 17, 3.0f, -0.8f, 0.10471976f, 143);
    fn_800D2FE4(0x3c2, -30, 1350, 17, 3.0f, -0.6f, 0.034906585f, 130);
    fn_800D2FE4(0x3c2, -140, 1350, 17, 3.0f, -0.5f, 0.17453294f, 100);
    fn_800D2FE4(0x3c3, -220, 1350, 17, 2.0f, -0.4f, -0.08726647f, 90);
    fn_800D2FE4(0x3c2, 130, 1350, 17, 1.0f, -0.4f, 0.122173056f, 70);
    fn_800D2FE4(0x3c3, 190, 1350, 17, 3.0f, -0.5f, 0.08726647f, 40);
    fn_800D2FE4(0x3c5, 200, 1350, 17, 1.0f, -0.7f, -0.17453294f, 20);
    fn_800D2FE4(0x3c2, -100, 1350, 17, 2.0f, -0.6f, 0.08726647f, 65);
    fn_800D2FE4(0x3c2, 272, 1350, 17, 1.0f, -0.6f, -0.13962634f, 93);
    fn_800D2FE4(0x3c4, -240, 1350, 17, 2.0f, -0.7f, 0.22689281f, 120);
    fn_800D2FE4(0x3c5, -9, 1350, 17, 3.0f, -0.8f, 0.10471976f, 138);
    fn_800D2FE4(0x3c5, 70, 1350, 17, 1.0f, -0.7f, -0.17453294f, 40);
    fn_800D2FE4(0x3c2, -50, 1350, 17, 1.0f, -0.6f, 0.08726647f, 85);
    fn_800D2FE4(0x3c2, 202, 1350, 17, 1.0f, -0.6f, -0.13962634f, 63);
    fn_800D2FE4(0x3c4, -140, 1350, 17, 1.0f, -0.7f, 0.22689281f, 110);
    fn_800D2FE4(0x3c5, -15, 1350, 17, 1.0f, -0.8f, 0.10471976f, 128);
    fn_800D2FE4(0x3c5, 40, 1350, 17, 1.0f, -0.7f, -0.17453294f, 55);
    fn_800D2FE4(0x3c2, -80, 1350, 17, 1.0f, -0.6f, 0.08726647f, 75);
    fn_800D2FE4(0x3c2, 102, 1350, 17, 1.0f, -0.6f, -0.13962634f, 93);
    fn_800D2FE4(0x3c4, -100, 1350, 17, 1.0f, -0.7f, 0.22689281f, 100);
    fn_800D2FE4(0x3c5, -1, 1350, 17, 1.0f, -0.8f, 0.10471976f, 118);
}

void fn_8013EAD8(void)
{
    extern int fn_80005378(int, int, float);
    extern void fn_8013EC9C(int, int, int, int, float, int, int);
    extern float lbl_80207508[], lbl_8020750C[], lbl_80207510[], lbl_80207514[];

    fn_80005378(3, 200, lbl_80207508[0]);
    fn_8013EC9C(0x128, -9, 205, 154, lbl_8020750C[0], 0, 8);
    fn_8013EC9C(0x128, 100, 215, 154, lbl_80207510[0], 40, 2);
    fn_8013EC9C(0x128, -100, 205, 154, lbl_8020750C[0], 60, 16);
    fn_8013EC9C(0x128, -9, 195, 154, lbl_80207510[0], 90, 8);
    fn_8013EC9C(0x128, 90, 205, 154, lbl_8020750C[0], 100, 2);
    fn_8013EC9C(0x128, -90, 195, 154, lbl_80207514[0], 118, 3);
    fn_8013EC9C(0x128, 0, 205, 154, lbl_80207514[0], 130, 3);
    fn_8013EC9C(0x128, 0, 205, 154, lbl_80207514[0], 150, 2);
    fn_8013EC9C(0x128, 379, 565, 521, lbl_8020750C[0], 200, 2);
    fn_8013EC9C(0x128, -392, 565, 384, lbl_80207510[0], 220, 2);
    fn_8013EC9C(0x128, -238, 565, 1155, lbl_8020750C[0], 230, 2);
    fn_8013EC9C(0x128, 370, 565, 1113, lbl_8020750C[0], 230, 2);
}

void fn_8013EC9C(int code, int x, int y, int z, float scale, int delay, int frame)
{
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    float position[3];
    unsigned char *effect;
    position[0] = x;
    position[1] = y;
    position[2] = z;
    effect = fn_800C513C(code, 0x34, position);
    if (effect) {
        *(short *)(effect + 0x120) = delay;
        *(unsigned int *)(effect + 0xD0) |= 0x20;
        fn_800C52FC(effect, 0x8000, 0x60, (unsigned char)frame, 1.0f, 0, scale, 1.0f, 0.0f);
    }
}

typedef struct EntityLookupRecord {
    unsigned char before_flags[0x8c];
    unsigned int flags;
    unsigned char before_id[0x7b8 - 0x90];
    unsigned short id;
    unsigned char tail[0x7c8 - 0x7ba];
} EntityLookupRecord;

typedef struct Event027ToggleState {
    unsigned char pad[0xa0];
    short toggle;
    unsigned char pad2[6];
    float timer;
} Event;

extern EntityLookupRecord *findActiveEntityById(int id);

void fn_8013ED90(int mode) {
    EntityLookupRecord *object;
    if (mode == 1) {
        object = findActiveEntityById(0x120);
        object->flags |= 4u;
        object = findActiveEntityById(0x121);
        object->flags |= 4u;
        object = findActiveEntityById(0x122);
        object->flags |= 4u;
        object = findActiveEntityById(0x123);
        object->flags |= 4u;
        object = findActiveEntityById(0x124);
        object->flags |= 4u;
        object = findActiveEntityById(0x125);
        object->flags |= 4u;
        object = findActiveEntityById(0x126);
        object->flags |= 4u;
        object = findActiveEntityById(0x127);
        object->flags |= 4u;
        object = findActiveEntityById(0x128);
        object->flags |= 4u;
        object = findActiveEntityById(0x129);
        object->flags |= 4u;
        object = findActiveEntityById(0x12a);
        object->flags |= 4u;
        object = findActiveEntityById(0x12b);
        object->flags |= 4u;
        object = findActiveEntityById(0x12c);
        object->flags |= 4u;
    } else {
        object = findActiveEntityById(0x120);
        object->flags &= ~4u;
        object = findActiveEntityById(0x121);
        object->flags &= ~4u;
        object = findActiveEntityById(0x122);
        object->flags &= ~4u;
        object = findActiveEntityById(0x123);
        object->flags &= ~4u;
        object = findActiveEntityById(0x124);
        object->flags &= ~4u;
        object = findActiveEntityById(0x125);
        object->flags &= ~4u;
        object = findActiveEntityById(0x126);
        object->flags &= ~4u;
        object = findActiveEntityById(0x127);
        object->flags &= ~4u;
        object = findActiveEntityById(0x128);
        object->flags &= ~4u;
        object = findActiveEntityById(0x129);
        object->flags &= ~4u;
        object = findActiveEntityById(0x12a);
        object->flags &= ~4u;
        object = findActiveEntityById(0x12b);
        object->flags &= ~4u;
        object = findActiveEntityById(0x12c);
        object->flags &= ~4u;
    }
}

void fn_8013F024(Event *event) {
    EntityLookupRecord *object;
    if (event->toggle != 0) {
        object = findActiveEntityById(0x4e);
        object->flags &= ~4u;
        object = findActiveEntityById(0x142);
        object->flags &= ~4u;
        object = findActiveEntityById(0x244);
        object->flags &= ~4u;
    } else {
        object = findActiveEntityById(0x4e);
        object->flags |= 4;
        object = findActiveEntityById(0x142);
        object->flags |= 4;
        object = findActiveEntityById(0x244);
        object->flags |= 4;
    }
    event->timer += 1.0f;
    if ((int)event->timer > 1) {
        event->timer = 0.0f;
        event->toggle = 1 - event->toggle;
    }
}

void fn_8013F12C(void)
{

    extern unsigned char *lbl_803381B0;
    extern unsigned char *lbl_80338248;
    unsigned char *effect;
    unsigned char *context;
    unsigned char *screen;

    effect = fn_800D2FE4(0x109, -9, 0x325, -125, 7.0f, 0.0f, 0.0f, 0);
    *(unsigned int *)(effect + 0xd0) |= 0x8000;
    effect = fn_800D2FE4(0x128, -17, 0x325, -125, 4.0f, 0.0f, 0.0f, 0);
    *(unsigned int *)(effect + 0xd0) |= 0x8000;
    effect = fn_800D2FE4(0x128, -21, 0x31b, -125, 4.0f, 0.0f, 0.0f, 0);
    context = lbl_803381B0;
    screen = lbl_80338248;
    *(unsigned int *)(effect + 0xd0) |= 0x8000;
    *(unsigned int *)(context + 0xa98) |= 0x500;
    *(unsigned int *)(screen + 0) |= 1;
    *(float *)(screen + 4) = (float)(*(unsigned int *)(context + 0xac) / 2);
    *(float *)(screen + 8) = (float)(*(unsigned int *)(context + 0xb0) / 2);
}
