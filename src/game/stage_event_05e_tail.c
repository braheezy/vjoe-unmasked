#include "include_asm.h"

extern const float lbl_802090B0[];

extern const float lbl_802090B4[];

extern const float lbl_802090B8[];

extern const float lbl_802090BC[];

extern const float lbl_802090C0[];

extern const float lbl_802090C4[];

extern const float lbl_802090C8[];

extern const float lbl_802090CC[];

extern const float lbl_802090D0[];

extern const float lbl_802090D4[];

extern const float lbl_802090D8[];

extern const float lbl_802090DC[];

extern const float lbl_802090E0[];

extern const float lbl_802090E4[];

extern const float lbl_802090E8[];

extern const float lbl_802090EC[];

extern const float lbl_802090F0[];

extern const float lbl_802090F4[];

extern const float lbl_802090F8[];

extern const float lbl_802090FC[];

extern const float lbl_80209100[];

extern const float lbl_80209104[];

extern const float lbl_80209108[];

extern const float lbl_8020910C[];

extern const float lbl_80209110[];

extern const float lbl_80209114[];

extern const float lbl_80209118[];

extern const float lbl_8020911C[];

extern const float lbl_80209120[];

extern const float lbl_80209124[];

extern const float lbl_80209128[];

extern const float lbl_8020912C[];

extern const float lbl_80209130[];

extern const float lbl_80209134[];

extern const float lbl_80209138[];

extern const float lbl_8020913C[];

extern const float lbl_80209140[];

extern const float lbl_80209144[];

extern const float lbl_80209148[];

extern const float lbl_8020914C[];

extern const float lbl_80209150[];

extern const float lbl_80209154[];

extern const float lbl_80209158[];

extern const float lbl_8020915C[];

extern const float lbl_80209160[];

extern const float lbl_80209164[];

extern const float lbl_80209168[];

extern const float lbl_8020916C[];

extern const float lbl_80209170[];

extern const float lbl_80209174[];

extern const float lbl_80209178[];

extern const float lbl_8020917C[];

extern const float lbl_80209180[];

extern const float lbl_80209184[];

extern const float lbl_80209188[];

extern const float lbl_8020918C[];

extern const float lbl_80209190[];

extern const float lbl_80209194[];

extern const float lbl_80209198[];

extern const float lbl_8020919C[];

extern const float lbl_802091A0[];

extern const float lbl_802091A4[];

extern const float lbl_802091A8[];

extern const float lbl_802091AC[];

extern const float lbl_802091B0[];

extern const float lbl_802091B4[];

extern const float lbl_802091B8[];

extern const float lbl_802091BC[];

extern const float lbl_802091C0[];

extern const float lbl_802091C4[];

extern const float lbl_802091C8[];

extern const float lbl_802091CC[];

void fn_80152B30(void *object)
{
    typedef struct Event05eVector { float x, y, z; } Vector;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const Vector lbl_80209098[], lbl_802090A4[];
    extern void *fn_800F49B4(int);
    extern void *fn_8009F844(int);
    extern void *fn_800F4A14(int, int);
    extern void *memset_like();
    extern int fn_8018AC50(void *, void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void fn_8009F65C(int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_80003FEC(void);
    extern int fn_80005378(int, int, float);
    extern void fn_8010F5F8(void *);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_8019D610(void *, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8010F614(void *, int, int, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8019CAC0(void *);
    extern void fn_8019C7CC(void *);
    extern void fn_800D75D4(int);
#define F(p,o) (*(float *)((unsigned char *)(p)+(o)))
#define U(p,o) (*(unsigned int *)((unsigned char *)(p)+(o)))
#define S(p,o) (*(short *)((unsigned char *)(p)+(o)))
#define P(p,o) (*(unsigned char **)((unsigned char *)(p)+(o)))
#define V(p,o) (*(Vector *)((unsigned char *)(p)+(o)))
#define K(n) lbl_8020##n[0]
    Vector input;
    register float *input_pointer asm("r23") = (float *)&input;
    Vector output;
    float matrix[12];
    Vector initial;
    Vector effect_position;
    Vector temporary;
    unsigned char *event = object;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = fn_800F49B4(8);
    unsigned char *effect = 0;
    unsigned char *other = fn_8009F844(0xbe);
    float delta = F(lbl_803381B0,0x52484);

    memset_like(input_pointer, 0, 12);
    memset_like(&output, 0, 12);
    initial = lbl_80209098[0];
    effect_position = lbl_802090A4[0];
    if (fn_8018AC50(event, &initial, 0)) {
        fn_800FE8C0(event, 2, 0);
        return;
    }
    switch (event[0x91]) {
    case 0:
        if (!other) break;
        fn_8012A478();
        if (!fn_8012A4B0()) break;
        fn_8012A368(0x14);
        {
            unsigned char *context = lbl_803381B0;
            U(context,0xa8c) |= 0x08000000;
            U(context,0xa98) |= 0x80000000;
            F(context,0x52478) = K(90B0);
        }
        fn_8009F65C(1);
        F(player,0x194) = K(90B4);
        F(player,0x188) = K(90B8);
        F(player,0x64) = K(90B8);
        F(player,0x18c) = K(90BC);
        U(player,0x8c) &= ~4U;
        U(actor,0x8c) &= ~4U;
        actor = fn_800F4A14(0x62,0);
        if (actor) U(actor,0x8c) &= ~0x8000U;
        actor = fn_800F4A14(0x62,1);
        if (actor) U(actor,0x8c) &= ~0x8000U;
        U(other,0x8c) |= 0x800000;
        F(other,0x194) = K(90C0);
        F(other,0x2ec) = K(90C0);
        F(other,0x188) = K(90C4);
        F(other,0x64) = K(90C4);
        F(other,0x1b8) = K(90C4);
        F(other,0x260) = K(90C4);
        fn_800050EC(0,0,0);
        fn_80004FF8(F(other,0x60)+K(90C8), F(other,0x64)+K(90CC), F(other,0x68)-K(90D0), K(90D4),K(90D8),K(90DC));
        fn_80003FEC();
        fn_80003FEC();
        event[0x91]++;
        break;
    case 1:
        if (other) {
            {
                unsigned char *context = lbl_803381B0;
                F(other,0xa8) = K(90CC);
                V(context,0x1af4) = V(other,0x60);
                F(context,0x1af8) += K(90CC);
                F(other,0x2d4) = K(90E0);
            }
        } else {
            fn_80005378(2,50,K(90E4));
            goto advance_reset;
        }
        break;
    case 2:
        F(event,0xa4) += delta;
        if (F(event,0xa4) > K(90E4)) {
            {
                unsigned char *context = lbl_803381B0;
                F(context,0x52478) = K(90E8);
                U(context,0xa8c) &= ~0x08000000U;
                U(context,0xa98) &= ~0x80000000U;
            }
            event[0x91]++;
        }
        break;
    case 3:
        U(player,0x8c) |= 4;
        U(actor,0x8c) |= 4;
        fn_8010F5F8(player);
        fn_800050EC(0,0,0);
        fn_80004FF8(K(90EC),K(90F0),K(90F4),K(90F8),K(90FC),K(9100));
        fn_80003FEC();
        fn_80003FEC();
        goto advance_reset;
    case 4:
        fn_800050EC(0,0,1);
        fn_80004FF8(K(90EC),K(90F0),K(90F4),K(9104),K(9108),K(910C));
        event[0x91]++;
        break;
    case 5:
        fn_80004FF8(K(90EC),K(90F0),K(90F4),K(9104),K(9108),K(910C));
        {
            unsigned char *context = lbl_803381B0;
            F(context,0x1bfc) = K(9110);
            F(context,0x1c00) = K(9110);
            U(context,0xa78) |= 0x08000000;
        }
        F(event,0xa4) += K(90E8);
        if (F(event,0xa4) > K(9114)) event[0x91]++;
        break;
    case 6:
        {
            register int hint asm("r5") = 0;
            U(lbl_803381B0,0xa74) &= ~0x20000000U;
        }
        fn_800EA618(actor+0x250,0,0);
        do {
            unsigned char *node = fn_8019D610(P(player,0x84),1);
            V(actor,0x60) = V(node,0xa0);
            fn_800F93A4(player,0x30,0,1,0);
        } while (0);
        fn_8010F614(player,0,0,0);
        if (*(signed char *)(lbl_803381B0+0x160) == 0)
            U(actor,0x17c) &= ~0x40000000U;
        else if (*(signed char *)(lbl_803381B0+0x160) == 6)
            U(actor,0x17c) &= ~0x20000000U;
        else if (*(signed char *)(lbl_803381B0+0x160) == 7)
            U(actor,0x17c) &= ~0x08000000U;
        else if (*(signed char *)(lbl_803381B0+0x160) == 8)
            U(actor,0x17c) &= ~0x10000000U;
        fn_80005378(2,20,K(9118));
        U(player,0x7a8) &= ~0x20U;
        event[0x91]++;
        break;
    case 7:
        F(player,0x188) += K(9118);
        if (F(player,0x188) > K(911C)) {
            event[0x91]++;
            F(player,0x7ec) = K(9120);
            F(event,0xa4) = K(90B4);
            fn_800050EC(0,0,1);
            fn_80004FF8(K(9124),K(9128),K(912C),K(9104),K(9108),K(90C4));
        }
        break;
    case 8:
        if (F(player,0x7ec) < K(90B4)) {
            fn_800F93A4(player,7,0,0,8);
            U(player,0x7a8) |= 0x20;
            event[0x91]++;
        }
        F(player,0x7ec) += K(9130);
        F(actor,0x6c) -= K(9134);
        if (F(actor,0x6c) < K(9138)) F(actor,0x6c) = K(9138);
        F(actor,0x70) -= K(9134);
        if (F(actor,0x70) < K(9138)) F(actor,0x70) = K(9138);
        F(actor,0x74) += K(9134);
        if (F(actor,0x74) > K(913C)) F(actor,0x74) = K(913C);
        F(event,0xa4) += K(9140);
        if (F(event,0xa4) > K(9144)) F(event,0xa4) = K(9144);
        input.z = F(event,0xa4);
        output = V(actor, 0x6c);
        temporary = output;
        fn_800F89C4(matrix, &temporary);
        fn_801C8A50(matrix, input_pointer, (float *)&output);
        F(actor,0x60) += output.x;
        F(actor,0x64) += output.y;
        F(actor,0x68) += output.z;
        S(event,0x1a0) = 0;
        break;
    case 9:
        F(actor,0x6c) -= K(9148);
        if (F(actor,0x6c) < K(914C)) F(actor,0x6c) = K(914C);
        F(actor,0x70) -= K(9150);
        if (F(actor,0x70) < K(9154)) F(actor,0x70) = K(9154);
        F(actor,0x74) += K(9158);
        if (F(actor,0x74) > K(915C)) F(actor,0x74) = K(915C);
        input.z = K(9160);
        output = V(actor, 0x6c);
        temporary = output;
        fn_800F89C4(matrix, &temporary);
        fn_801C8A50(matrix, (float *)&input, (float *)&output);
        F(actor,0x60) += output.x;
        F(actor,0x64) += output.y;
        F(actor,0x68) += output.z;
        if (++S(event,0x1a0) == 10) fn_80005378(2,20,K(9118));
        F(event,0xa8) += K(90E8);
        if (F(event,0xa8) > K(9118)) event[0x91]++;
        break;
    case 10:
        U(lbl_803381B0,0xa98) |= 0x100;
        fn_800050EC(0,0,1);
        fn_80004FF8(K(9168),F(player,0x64)+K(9164),K(916C),K(9134),K(9170),K(9174));
advance_reset:
        F(event,0xa4) = K(90B4);
        event[0x91]++;
        break;
    case 11:
        {
            unsigned char *context = lbl_803381B0;
            F(context,0x1bfc) = K(9178);
            F(context,0x1c00) = K(9178);
            U(context,0xa78) |= 0x08000000;
        }
        F(event,0xa4) += K(90E8);
        if (F(event,0xa4) > K(9160)) {
            V(actor,0x60) = V(player,0x60);
            F(actor,0x60) += K(917C);
            F(actor,0x64) += K(9180);
            F(actor,0x68) -= K(90C4);
            F(actor,0x6c) = K(90B4);
            F(actor,0x70) = K(90B4);
            F(actor,0x74) = K(90B4);
            event[0x91]++;
        }
        break;
    case 12:
        input.z = K(9118);
        output = V(actor, 0x6c);
        temporary = output;
        fn_800F89C4(matrix, &temporary);
        fn_801C8A50(matrix, input_pointer, (float *)&output);
        F(actor,0x60) += output.x;
        F(actor,0x64) += output.y;
        F(actor,0x68) += output.z;
        if (F(actor,0x68) > K(9184)) {
            F(actor,0x6c) = K(9188);
            F(actor,0x70) = K(918C);
            F(actor,0x74) = K(9190);
            event[0x91]++;
        }
        break;
    case 13:
        input.z = K(90E4);
        output = V(actor, 0x6c);
        temporary = output;
        fn_800F89C4(matrix, &temporary);
        fn_801C8A50(matrix, input_pointer, (float *)&output);
        F(actor,0x60) += output.x;
        F(actor,0x64) += output.y;
        F(actor,0x68) += output.z;
        if (F(actor,0x64) < K(9194)) {
            F(actor,0x6c) = K(9198);
            F(actor,0x70) = K(919C);
            F(actor,0x74) = K(919C);
            effect = fn_800C5228(0x350,0,(float *)&effect_position,3);
            P(event,0x158) = effect;
            if (effect) {
                {
                    unsigned char *context = lbl_803381B0;
                    U(player,0x2c4) |= 0x40000;
                    U(P(context,0),0x2c4) |= 0x40000;
                    U(context,0xa8c) |= 0x02000000;
                    U(effect,0x10c) = 0x01040500;
                    F(effect,0x230) += K(90E4);
                    F(effect,0x98) = K(9140);
                    F(effect,0xb4) = K(91A0);
                }
                event[0x91]++;
            }
        }
        break;
    case 14:
        F(P(event,0x158),0xb4) += K(91A4);
        F(P(event,0x158),0x98) += K(91A8);
        if (F(P(event,0x158),0x98) >= K(90E8)) {
            F(P(event,0x158),0x9c) = K(9178);
            F(P(event,0x158),0x98) = K(90E8);
            F(P(event,0x158),0xc4) = K(91AC);
            event[0x91]++;
        }
        /* fall through */
    case 15:
        input.z = K(90E4);
        output = V(actor, 0x6c);
        temporary = output;
        fn_800F89C4(matrix, &temporary);
        fn_801C8A50(matrix, (float *)&input, (float *)&output);
        F(actor,0x60) += output.x;
        F(actor,0x64) += output.y;
        F(actor,0x68) += output.z;
        if (F(actor,0x64) > K(91B0)) {
            event[0x91]++;
            F(event,0xa4) = K(90B4);
        }
        break;
    case 16:
        F(event,0xa4) += K(90E8);
        if (F(event,0xa4) > K(91B4)) {
            if (*(unsigned short *)(P(event,0x158)+0x222) == 0x350)
                fn_8019CAC0(P(event,0x158));
            fn_8019C7CC(actor);
            {
                register unsigned char *animation_player asm("r3") = player;
                /* Empty constraint preserves the original call setup; emits no instructions. */
                asm ("" : "+r"(animation_player));
                U(player,0x7a8) &= ~0x20U;
                fn_800F93A4(animation_player,6,0,0,5);
            }
            F(player,0x7ec) = K(9118);
            fn_800D75D4(11);
            {
                unsigned char *context = lbl_803381B0;
                U(context,0xa98) &= ~0x400U;
                U(context,0xa98) &= ~0x100U;
            }
            event[0x91]++;
        }
        break;
    case 17:
        F(player,0x7ec) += K(9130);
        F(player,0x18c) += K(90CC);
        F(player,0x2e0) = K(91B8);
        fn_80004FF8(F(player,0x60),F(player,0x64)+K(91BC),F(player,0x68),K(91C0),K(91C4),K(91C8));
        if (F(player,0x7ec) < K(90B4)) fn_800050EC(0,0,0);
        else fn_800050EC(0,0,1);
        if (F(player,0x18c) >= K(91CC)) {
            F(player,0x18c) = K(91CC);
            fn_800FE8C0(event,2,0);
        }
        break;
    }
#undef K
#undef V
#undef P
#undef S
#undef U
#undef F
}

void fn_80153A54(void *event)
{
    typedef struct Position { float x, y, z; } Position;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_800050EC(int, int, int);
    extern int fn_8012A0C4(unsigned short, int);
    extern int fn_80129D10(int, int);
    extern void *fn_800F49B4(int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void fn_8018A344(int, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern const float lbl_802091D0[], lbl_802091D4[], lbl_802091D8[], lbl_802091DC[];
    extern const float lbl_802091E0[], lbl_802091E4[], lbl_802091E8[], lbl_802091EC[], lbl_802091F0[], lbl_802091F4[];
    extern const float lbl_802091F8[], lbl_802091FC[], lbl_80209200[], lbl_80209204[], lbl_80209208[], lbl_8020920C[];
    unsigned char *p = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *object;
    unsigned char *context;

    switch (p[0x91]) {
    case 0:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 0);
            ++p[0x91];
        }
        /* fall through */
    case 1:
        fn_800050EC(0, 1, 0);
        if (!fn_8012A0C4(1, 2))
            fn_80129D10(1, 2);
        object = fn_800F49B4(0x61);
        if (object) {
            *(Position *)(object + 0x184) = *(Position *)(player + 0x184);
            *(int *)(object + 0x804) = 1;
        }
        context = lbl_803381B0;
        *(void **)(context + 0x1DCC) = lbl_802C6280;
        *(unsigned int *)(context + 0xA78) |= 0x40000000;
        if (*(unsigned int *)(context + 0xAA4) & 0x01000000) {
            *(float *)(context + 0x1BC4) =
            *(float *)(context + 0x1BC0) =
            *(float *)(context + 0x1BBC) =
            *(float *)(context + 0x1BB8) =
            *(float *)(context + 0x1BB4) =
            *(float *)(context + 0x1BB0) =
            *(float *)(context + 0x1BAC) =
            *(float *)(context + 0x1BA8) =
            *(float *)(context + 0x1BA4) =
            lbl_802091D0[0];
        } else {
            *(float *)(context + 0x1BA8) = lbl_802091D4[0];
            *(float *)(context + 0x1BB4) = lbl_802091D4[0];
            *(float *)(context + 0x1BBC) = lbl_802091D8[0];
            *(float *)(context + 0x1BC0) = lbl_802091D0[0];
            *(float *)(context + 0x1BC4) = lbl_802091D0[0];
        }
        if (*(float *)(player + 0x188) < lbl_802091DC[0])
            ++p[0x91];
        break;
    case 2:
        fn_8012A478();
        if (!fn_8012A4B0())
            return;
        fn_8012A368(0x15);
        *(float *)(player + 0x194) = lbl_802091D0[0];
        fn_8018A344(1, 0);
        fn_800F93A4(player, 5, 0, 0, 5);
        fn_800E2A5C(*(int *)(p + 0x198));
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_802091E0[0], lbl_802091E4[0], lbl_802091E8[0],
                    lbl_802091EC[0], lbl_802091F0[0], lbl_802091F4[0]);
        *(unsigned int *)(player + 0x7A8) |= 0x20;
        *(float *)(p + 0xA4) = lbl_802091D0[0];
        ++p[0x91];
        break;
    case 3:
        *(float *)(p + 0xA4) += lbl_802091F8[0];
        if (*(float *)(p + 0xA4) > lbl_802091FC[0]) {
            *(unsigned int *)(player + 0x7A8) &= ~0x20;
            *(float *)(player + 0x18C) = lbl_80209200[0];
        }
        if (*(float *)(player + 0x188) < lbl_80209204[0]) {
            *(float *)(p + 0xA4) = lbl_802091D0[0];
            ++p[0x91];
        }
        break;
    case 4:
        *(float *)(p + 0xA4) += lbl_802091F8[0];
        if (*(float *)(p + 0xA4) > lbl_80209208[0]) {
            *(int *)(p + 0x198) = fn_800E28FC(0x04000000, 0, 255, 60, 0);
            ++p[0x91];
        }
        break;
    case 5:
        if (fn_800E2A20(*(int *)(p + 0x198))) {
            lbl_803381B0[0xC97] = 1;
            lbl_803381B0[0x159] = lbl_803381B0[0xC8D] + 1;
            lbl_803381B0[0x158] = lbl_803381B0[0xC8C];
        }
        break;
    }
    *(float *)(player + 0x2D4) -= lbl_8020920C[0];
}

typedef struct Stage05ePosition {
    unsigned char pad[0x18c];
    float z;
} Stage05ePosition;

extern unsigned char lbl_802C6280[];
extern unsigned char *lbl_803381B0;
extern void *fn_800F4A14(int kind, int subtype);

void fn_80153DAC(void)
{
    Stage05ePosition *player = (Stage05ePosition *)lbl_802C6280;
    Stage05ePosition *lower = fn_800F4A14(0x62, 0);
    Stage05ePosition *upper = fn_800F4A14(0x62, 1);

    if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000)) {
        if (player->z > lower->z)
            player->z = lower->z - 150.0f;
        if (player->z < upper->z)
            player->z = upper->z + 150.0f;
    }
}
