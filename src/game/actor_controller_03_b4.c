#include "include_asm.h"

void fn_800237F8(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F80F8[], lbl_801F80FC[], lbl_801F8100[], lbl_801F8104[];
    extern void (*lbl_80214F7C[])(unsigned char *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    extern unsigned char lbl_80215020[], lbl_80214FE8[], lbl_80215058[], lbl_80215090[];
    extern unsigned char lbl_802150C8[], lbl_80215100[], lbl_80215138[], lbl_80215330[], lbl_80215368[];
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(context + 0x52484);

    *(float *)(actor + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        actor[0x15B] = 0;
    if (actor[0x15B] == 0) {
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2E0)) {
            *(float *)(actor + 0x260) = *(float *)(actor + 0x2E0);
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2E0);
        }
        if (!(*(unsigned int *)(actor + 0x7A8) & 0x20)) {
            *(float *)(actor + 0x7EC) -= step * lbl_801F80F8[0];
            if (*(float *)(actor + 0x7EC) < lbl_801F80FC[0])
                *(float *)(actor + 0x7EC) = lbl_801F80FC[0];
            *(float *)(actor + 0x64) += *(float *)(actor + 0x7EC) * step;
        }
        if ((*(unsigned int *)(actor + 0x90) & 0xFFFF0000U) == 0x01010000U) {
            if (actor[0x92] <= 2 || *(float *)(player + 0x64) + lbl_801F8100[0] < *(float *)(actor + 0x2D4))
                goto check_contact;
        } else if ((*(unsigned int *)(actor + 0x90) & 0xFFFF0000U) == 0x01090000U) {
            if (*(float *)(actor + 0x7B0) + lbl_801F8100[0] < *(float *)(actor + 0x2D4))
                goto check_contact;
        } else if ((*(unsigned int *)(actor + 0x90) & 0xFFFF0000U) == 0x01030000U) {
check_contact:
            if ((*(unsigned int *)(actor + 0x2FC) & 0xFF000000U) == 0x7F000000U)
                goto grounded;
        }
        if (*(float *)(actor + 0x64) < *(float *)(actor + 0x2D4) &&
            !(*(unsigned int *)(actor + 0x7A8) & 0x40)) {
            *(float *)(actor + 0x260) = *(float *)(actor + 0x2D4);
            *(float *)(actor + 0x64) = *(float *)(actor + 0x2D4);
            *(unsigned int *)(actor + 0x7E8) = 0;
            *(float *)(actor + 0x7EC) = lbl_801F8104[0];
            *(float *)(actor + 0x7F0) = lbl_801F8104[0];
            actor[0x7E7] = 0;
        }
grounded:
        *(float *)(actor + 0x7C4) -= step;
        if (*(float *)(actor + 0x7C4) < lbl_801F8104[0]) {
            unsigned char *context = lbl_803381B0;
            *(float *)(context + 0x1BC8) = lbl_801F8104[0];
            *(float *)(context + 0x1BBC) = lbl_801F8104[0];
            *(unsigned int *)(context + 0xA78) &= ~0x800000U;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000))
            lbl_80214F7C[actor[0x90]](actor);
        else
            actor[0x830] = 0;
        if (*(unsigned int *)(actor + 0x7A8) & 1)
            *(float *)(actor + 0x60) = lbl_801F8104[0];
    } else if (actor[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(actor + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(actor + 0x7A8) & 0x10)) {
            fn_800DD9A0(actor, lbl_80215020);
            fn_800DD9A0(actor, lbl_80214FE8);
            fn_800DD9A0(actor, lbl_80215058);
            fn_800DD9A0(actor, lbl_80215090);
            fn_800DD9A0(actor, lbl_802150C8);
            fn_800DD9A0(actor, lbl_80215100);
            fn_800DD9A0(actor, lbl_80215138);
            fn_800DD9A0(actor, lbl_80215330);
            fn_800DD9A0(actor, lbl_80215368);
        }
        fn_800DD4C4(actor);
    }
}

void fn_80023AC4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801F8108[];
    extern void *fn_8019D610(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A270C(void *, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *contact = actor + 0x5E8;
    unsigned int i;
    unsigned char *hit;
    struct Target23AC4 {
        unsigned char pad[0x28];
        unsigned char *owner;
    } *object;
    unsigned char *target;

    fn_8019D610(*(void **)(actor + 0x84), 1);
    if (*(short *)(contact + 0x102) == 0) {
        if (*(short *)(contact + 0x100) != 0) {
            for (i = 0; i < *(short *)(contact + 0x100); i++) {
                hit = ((unsigned char **)contact)[i];
                if (*(unsigned int *)(hit + 0x38) & 0x800000) {
                    fn_800FE8C0(actor, 1, 5);
                    return;
                }
            }
            for (i = 0; i < *(short *)(contact + 0x100); i++) {
                object = ((struct Target23AC4 **)(contact + 0x40))[i];
                target = object->owner;
                if (target && ((*(unsigned int *)(target + 0x94) & 0xFF0000FFU) == 0x76000003)) {
                    fn_800FE8C0(actor, 1, 2);
                    actor[0x7D0] |= 1;
                    return;
                }
            }
        }
        if (*(float *)(actor + 0x7CC) > lbl_801F8108[0]) {
            *(float *)(actor + 0x7CC) -= step;
            if (*(float *)(actor + 0x7CC) <= lbl_801F8108[0])
                fn_800FE8C0(actor, 1, 8);
        }
        if ((*(unsigned int *)(actor + 0x7A8) & 0x200) && actor[0x90] != 2) {
            if (actor[0x90] == 1)
                actor[0x91] = 9;
            else
                fn_800FE8C0(actor, 1, 9);
        }
    } else {
        if (actor[0x7D0] & 1)
            fn_800A270C(actor, 100);
        else if (*(unsigned int *)(actor + 0x174) & 0x80)
            fn_800A270C(actor, 10);
        else
            fn_800A270C(actor, 20);
        for (i = 0; i < *(short *)(contact + 0x100); i++) {
            hit = ((unsigned char **)contact)[i];
            if (*(unsigned int *)(hit + 0x38) & 0x800000) {
                fn_800FE8C0(actor, 1, 5);
                return;
            }
        }
        if (actor[0x7D0] & 1)
            fn_800FE8C0(actor, 2, 7);
        else if (*(float *)(actor + 0x7DC) > lbl_801F8108[0])
            fn_800FE8C0(actor, 1, 6);
        *(unsigned int *)(actor + 0x7A8) &= ~0x10U;
        actor[0x7D1]++;
        actor[0x7D7]++;
        if (*(short *)(actor + 0xFAC) <= 0)
            fn_800FE8C0(actor, 6, 0);
    }
}

extern unsigned char *lbl_803381B0;

extern const float lbl_801F810C[], lbl_801F8110[];

extern unsigned char lbl_80215170[], lbl_802151A8[], lbl_802151E0[];

extern void *fn_800DD9A0(void *, void *);

extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);

extern void fn_801A8D30(void *, float);

extern void fn_80027DAC(void *);

extern void fn_800A3118(void *);

void fn_80023D60(unsigned char *actor)
{
    *(float *)(actor + 0x2E8) = lbl_801F810C[0];
    if (actor[0x94] == 0xB4)
        *(short *)(actor + 0xFAE) = *(short *)(actor + 0xFAC) = 7000;
    else
        *(short *)(actor + 0xFAE) = *(short *)(actor + 0xFAC) = 5000;
    if (lbl_803381B0[0xF1] == 2)
        *(unsigned short *)(actor + 0xFAC) += *(short *)(actor + 0xFAC) / 2;
    if (lbl_803381B0[0xF1] == 3)
        *(unsigned short *)(actor + 0xFAC) *= 2;
    *(short *)(actor + 0xFAE) = *(short *)(actor + 0xFAC);
    *(short *)(actor + 0x2CA) = 2;
    actor[0x1266] = 100;
    actor[0x1267] = 0;
    fn_800DD9A0(actor, lbl_80215170);
    fn_800DD9A0(actor, lbl_802151A8);
    fn_800DD9A0(actor, lbl_802151E0);
    *(unsigned int *)(actor + 0x17C) &= ~0x60000U;
    fn_800E348C(actor, 0, 0, 1, 0);
    fn_801A8D30(actor, lbl_801F8110[0]);
    fn_80027DAC(actor);
    *(unsigned int *)(actor + 0x7A8) |= 1;
    fn_800A3118(actor);
}

extern unsigned char *lbl_803381B0;
extern int fn_800A214C(void *actor, int amount);
extern void fn_800280D0(unsigned char *actor);
extern const float lbl_801F8114[];
extern const float lbl_801F8118[];
extern void (*lbl_80214F98[])(unsigned char *actor);

void fn_80023E98(unsigned char *actor)
{
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if (fn_800A214C(actor, 5) <= 0)
        fn_800280D0(actor);
    if (*(unsigned int *)(actor + 0x174) & 0x80) {
        *(float *)(actor + 0xAC) += step;
        if (*(float *)(actor + 0xAC) >= lbl_801F8114[0]) {
            *(short *)(actor + 0xFAC) += 5;
            *(float *)(actor + 0xAC) = lbl_801F8118[0];
        }
        if (*(short *)(actor + 0xFAC) > *(short *)(actor + 0xFAE))
            *(short *)(actor + 0xFAC) = *(short *)(actor + 0xFAE);
    }
    if ((*(unsigned int *)(actor + 0x7A8) & 0x200) &&
        (*(unsigned int *)(actor + 0x174) & 0x80))
        fn_800280D0(actor);
    lbl_80214F98[actor[0x91]](actor);
}

void fn_80023F88(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F811C[], lbl_801F8128[], lbl_801F812C[];
    extern const float lbl_801F8130[], lbl_801F8134[], lbl_801F8138[];
    extern const float lbl_801F813C[], lbl_801F8140[], lbl_801F8144[];
    extern short lbl_802153D8[], lbl_802153DC[];
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80027DD4(unsigned char *);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    int player_area, actor_area;

    switch (actor[0x92]) {
    case 0:
        if (*(unsigned int *)(actor + 0x174) & 0x80)
            fn_800E348C(actor, 1, 0, 1, 4);
        else
            fn_800E348C(actor, 0, 0, 1, 4);
        if (fn_8019D630() & 1)
            fn_80129E1C(actor, 0, 0);
        else
            fn_80129E1C(actor, 1, 0);
        player_area = fn_80027DD4(player);
        actor_area = fn_80027DD4(actor);
        if (actor_area == player_area) {
            *(float *)(actor + 0x7AC) = *(float *)(player + 0x60);
            *(float *)(actor + 0x7B0) = *(float *)(player + 0x64);
            *(float *)(actor + 0x7B4) = *(float *)(player + 0x68);
        } else if (actor_area != 3) {
            *(float *)(actor + 0x7AC) = *(float *)(player + 0x60);
            *(float *)(actor + 0x7B0) = *(float *)(player + 0x64);
            *(float *)(actor + 0x7B4) = *(float *)(player + 0x68);
        } else if (player_area == 0) {
            *(float *)(actor + 0x7AC) = lbl_801F811C[0];
            *(float *)(actor + 0x7B0) = lbl_802153DC[0];
            *(float *)(actor + 0x7B4) = lbl_801F8128[0];
        } else if (player_area == 2) {
            *(float *)(actor + 0x7AC) = lbl_801F811C[0];
            *(float *)(actor + 0x7B0) = lbl_802153DC[0];
            *(float *)(actor + 0x7B4) = lbl_801F812C[0];
        } else {
            *(float *)(actor + 0x7AC) = lbl_801F811C[0];
            *(float *)(actor + 0x7B0) = lbl_802153D8[2];
            *(float *)(actor + 0x7B4) = lbl_802153D8[3];
        }
        *(float *)(actor + 0xA4) = lbl_801F8130[0];
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x7EC) = step * lbl_801F8134[0];
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, actor + 0x7AC,
                                             *(float *)(actor + 0x70), step * lbl_801F8138[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F813C[0])
            *(float *)(actor + 0x70) -= lbl_801F8140[0];
        while (*(float *)(actor + 0x70) <= lbl_801F8144[0])
            *(float *)(actor + 0x70) += lbl_801F8140[0];
        *(float *)(actor + 0xA4) -= step;
        if (*(float *)(actor + 0xA4) < lbl_801F811C[0]) {
            fn_800FE8C0(actor, 1, 1);
            if (actor[0x7D5] && *(int *)(lbl_803381B0 + 0xA90) >= 0)
                fn_800FE8C0(actor, 1, 10);
        }
        break;
    }
}

void fn_800242AC(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern short lbl_802153D8[], lbl_802153DC[];
    extern int fn_80027DD4(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8019D630(void);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E9124(float *, float *);
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801F8148[], lbl_801F8158[], lbl_801F815C[], lbl_801F8160[];
    extern const float lbl_801F8164[], lbl_801F8168[], lbl_801F816C[], lbl_801F8170[];
    extern const float lbl_801F8174[], lbl_801F8178[], lbl_801F817C[], lbl_801F8180[];
    extern const float lbl_801F8184[], lbl_801F8188[], lbl_801F818C[], lbl_801F8190[];
    extern const float lbl_801F8194[], lbl_801F8198[], lbl_801F819C[], lbl_801F81A0[];
    extern const float lbl_801F81A4[], lbl_801F81A8[], lbl_801F81AC[], lbl_801F81B0[];
    struct Vector { float x, y, z; };
    float matrix[12];
    struct Vector movement, rotation;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    int player_area = fn_80027DD4(player);
    /* Allocation hint preserves the area value and player pointer registers. */
    register int actor_area asm("r28") = fn_80027DD4(actor);
    float distance;
    int dz;

    switch (actor[0x92]) {
    case 0:
        if (!(*(unsigned int *)(actor + 0x174) & 0x80))
            goto state2;
        fn_800E348C(actor, 2, 0, 1, 4);
        fn_80129E1C(actor, 13, 0);
        if (actor_area == player_area) {
            *(float *)(actor + 0x7AC) = *(float *)(player + 0x60);
            *(float *)(actor + 0x7B0) = *(float *)(player + 0x64);
            *(float *)(actor + 0x7B4) = *(float *)(player + 0x68);
        } else if (actor_area != 3) {
            *(float *)(actor + 0x7AC) = *(float *)(player + 0x60);
            *(float *)(actor + 0x7B0) = *(float *)(player + 0x64);
            *(float *)(actor + 0x7B4) = *(float *)(player + 0x68);
        } else if (player_area == 0) {
            *(float *)(actor + 0x7AC) = lbl_801F8148[0];
            *(float *)(actor + 0x7B0) = lbl_802153DC[0];
            *(float *)(actor + 0x7B4) = lbl_801F8158[0];
        } else if (player_area == 2) {
            *(float *)(actor + 0x7AC) = lbl_801F8148[0];
            *(float *)(actor + 0x7B0) = lbl_802153DC[0];
            *(float *)(actor + 0x7B4) = lbl_801F815C[0];
        } else {
            *(float *)(actor + 0x7AC) = lbl_801F8148[0];
            *(float *)(actor + 0x7B0) = lbl_802153D8[2];
            *(float *)(actor + 0x7B4) = lbl_802153D8[3];
        }
        *(float *)(actor + 0x7B8) = -fn_800E9124((float *)(actor + 0x60), (float *)(actor + 0x7AC));
        *(float *)(actor + 0x7BC) = lbl_801F8148[0];
        *(float *)(actor + 0x7C0) = lbl_801F8148[0];
        *(float *)(actor + 0xA4) = lbl_801F8160[0];
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
            *(float *)(actor + 0x70), step * lbl_801F8164[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F8168[0])
            *(float *)(actor + 0x70) -= lbl_801F816C[0];
        while (*(float *)(actor + 0x70) <= lbl_801F8170[0])
            *(float *)(actor + 0x70) += lbl_801F816C[0];
        movement.x = lbl_801F8148[0];
        movement.y = lbl_801F8148[0];
        movement.z = step * lbl_801F8174[0];
        rotation = *(struct Vector *)(actor + 0x7B8);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
        *(float *)(actor + 0x60) += movement.x;
        *(float *)(actor + 0x64) += movement.y;
        *(float *)(actor + 0x68) += movement.z;
        *(float *)(actor + 0xA4) -= step;
        distance = func_801B5900(fn_800E90A4((float *)(actor + 0x60), (float *)(player + 0x60)));
        if (distance < lbl_801F8178[0]) {
            if (*(int *)(lbl_803381B0 + 0xA90) < 0) {
                if (actor[0x7D8] == 0)
                    fn_800FE8C0(actor, 1, 7);
                else if (actor[0x7D8] == 1)
                    fn_800FE8C0(actor, 1, 4);
                else
                    fn_800FE8C0(actor, 1, 3);
                actor[0x7D8]++;
                if (actor[0x7D8] > 2)
                    actor[0x7D8] = 0;
            } else {
                if (actor[0x7D4])
                    fn_800FE8C0(actor, 1, 3);
                else
                    fn_800FE8C0(actor, 1, 7);
                actor[0x7D4] ^= 1;
            }
        } else if (*(float *)(actor + 0xA4) < lbl_801F8148[0]) {
            if (*(int *)(lbl_803381B0 + 0xA90) < 0) {
                if (actor[0x7D8] == 0)
                    fn_800FE8C0(actor, 1, 7);
                else if (actor[0x7D8] == 1)
                    fn_800FE8C0(actor, 1, 4);
                else
                    fn_800FE8C0(actor, 1, 3);
                actor[0x7D8]++;
                if (actor[0x7D8] > 2)
                    actor[0x7D8] = 0;
            } else {
                fn_800FE8C0(actor, 1, 1);
            }
        } else if (!(*(unsigned int *)(actor + 0x174) & 0x80)) {
            actor[0x92] = 2;
        }
        *(float *)(actor + 0x7EC) = step * lbl_801F817C[0];
        break;
    case 2:
state2:
        fn_80129E1C(actor, 2, 0);
        if (fn_8019D630() & 1)
            fn_80129E1C(actor, 22, 0);
        else
            fn_80129E1C(actor, 27, 0);
        actor[0x92] = 2;
        actor[0x93] = 0;
        actor[0x7D9]++;
        if (actor_area == player_area || actor_area != 3) {
            *(float *)(actor + 0x7AC) = *(float *)(player + 0x60);
            *(float *)(actor + 0x7B0) = *(float *)(player + 0x64);
            *(float *)(actor + 0x7B4) = *(float *)(player + 0x68);
        } else {
            if (player_area == 0) {
                *(float *)(actor + 0x7AC) = lbl_801F8148[0];
                *(float *)(actor + 0x7B0) = lbl_802153DC[0];
                *(float *)(actor + 0x7B4) = lbl_801F8158[0];
            } else if (player_area == 2) {
                *(float *)(actor + 0x7AC) = lbl_801F8148[0];
                *(float *)(actor + 0x7B0) = lbl_802153DC[0];
                *(float *)(actor + 0x7B4) = lbl_801F8180[0];
            } else {
                *(float *)(actor + 0x7AC) = lbl_801F8148[0];
                *(float *)(actor + 0x7B0) = lbl_802153D8[2];
                *(float *)(actor + 0x7B4) = lbl_802153D8[3];
            }
            actor[0x93] = 1;
        }
        if (fn_8019D630() & 1)
            fn_80129E1C(actor, 22, 0);
        else
            fn_80129E1C(actor, 27, 0);
        fn_800E348C(actor, 4, 0, 0, 4);
        if (*(float *)(actor + 0x70) < lbl_801F8184[0])
            *(float *)(actor + 0x70) = lbl_801F8148[0];
        else
            *(float *)(actor + 0x70) = lbl_801F8168[0];
        actor[0x7E7] = 1;
        if (actor_area == player_area) {
            if (*(float *)(player + 0x2D4) >= lbl_801F8188[0])
                *(float *)(actor + 0x7EC) = lbl_801F818C[0];
            else if (*(float *)(player + 0x2D4) >= lbl_801F8190[0])
                *(float *)(actor + 0x7EC) = lbl_801F8194[0];
            else
                *(float *)(actor + 0x7EC) = lbl_801F8198[0];
        } else if (*(float *)(player + 0x64) > *(float *)(actor + 0x64) && actor_area == 3) {
            *(float *)(actor + 0x7EC) = lbl_801F819C[0];
        } else {
            *(float *)(actor + 0x7EC) = lbl_801F8198[0];
        }
        *(unsigned int *)(actor + 0x7E8) = 0x80000100U;
        if (*(float *)(actor + 0x70) <= lbl_801F8184[0])
            *(unsigned int *)(actor + 0x7E8) = 0x82000100U;
        else
            *(unsigned int *)(actor + 0x7E8) = 0x81000100U;
        actor[0x92]++;
    case 3:
        if (*(float *)(actor + 0x7EC) <= step * lbl_801F81A0[0]) {
            fn_800E348C(actor, 5, 0, 0, 4);
            actor[0x92]++;
        }
    case 4:
        fn_800E36CC(actor);
        dz = *(float *)(actor + 0x68) - *(float *)(actor + 0x7B4);
        dz = __builtin_abs(dz);
        if ((float)dz < lbl_801F81A4[0] && actor[0x93])
            fn_800FE808(actor, step * lbl_801F81A8[0], *(float *)(actor + 0x70));
        else
            fn_800FE808(actor, step * lbl_801F81AC[0], *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4) &&
            actor[0x7E7] == 0 && *(float *)(actor + 0x7EC) <= lbl_801F8148[0]) {
            fn_80129E1C(actor, 23, 0);
            distance = func_801B5900(fn_800E90A4((float *)(actor + 0x60), (float *)(player + 0x60)));
            if (*(int *)(lbl_803381B0 + 0xA90) < 0) {
                if (actor[0x7D8] == 0)
                    fn_800FE8C0(actor, 1, 7);
                else if (actor[0x7D8] == 1)
                    fn_800FE8C0(actor, 1, 4);
                else
                    fn_800FE8C0(actor, 1, 3);
                actor[0x7D8]++;
                if (actor[0x7D8] > 2)
                    actor[0x7D8] = 0;
            } else if (actor[0x7D9] > 4) {
                fn_800FE8C0(actor, 1, 3);
            } else if (distance < lbl_801F8178[0]) {
                fn_800FE8C0(actor, 1, 7);
            } else if (*(unsigned int *)(actor + 0x174) & 0x80) {
                if (actor[0x7D8])
                    fn_800FE8C0(actor, 1, 3);
                else
                    fn_800FE8C0(actor, 1, 7);
                actor[0x7D8]++;
                actor[0x7D8] &= 1;
            } else {
                fn_800FE8C0(actor, 1, 1);
            }
        /* Both signs use the same acceleration; retain the original comparison. */
        } else if (*(float *)(actor + 0x7EC) > lbl_801F8148[0]) {
            *(float *)(actor + 0x7EC) += step * lbl_801F81B0[0];
        } else {
            *(float *)(actor + 0x7EC) += step * lbl_801F81B0[0];
        }
        break;
    }
}

void fn_80024CA8(unsigned char *actor)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800E9668(void *, float *);
    extern const float lbl_801F81B8[], lbl_801F81BC[];
    extern const float lbl_801F81C0[], lbl_801F81C4[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x15, 0, 0x11, 4);
        actor[0x830] = 0;
        effect = fn_8009F3C4(-1, 0x6B707, 0x77, 0, 0.0f, 255,
                            0.0f, 0.0f, 0.0f,
                            2, 255, actor[0x794]);
        if (effect) {
            *(unsigned int *)(effect + 0x8C) &= ~0x40000U;
            fn_800EA618(effect + 0x250, actor, 5);
        }
        *(float *)(actor + 0x7CC) = 0.0f;
        actor[0x796] = 0;
        if (actor[0x94] == 0xB4)
            *(float *)(actor + 0xA4) = lbl_801F81B8[0];
        else
            *(float *)(actor + 0xA4) = lbl_801F81BC[0];
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0xA4) -= step;
        if (*(float *)(actor + 0xA4) <= 0.0f)
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 0x16, 0, 0x10, 4);
        fn_80129E1C(actor, 8, 0);
        actor[0x92]++;
    case 3:
        if (fn_800E36CC(actor)) {
            actor[0x7D0] = (actor[0x7D0] & ~1) | 2;
            fn_800FE8C0(actor, 1, 0);
        }
        if (*(float *)(actor + 0xF4) >= lbl_801F81C0[0])
            *(unsigned int *)(lbl_803381B0 + 0xAAC) |= 0x08000000U;
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    }
    *(float *)(actor + 0x7EC) = step * lbl_801F81C4[0];
}

void fn_80024EAC(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern short lbl_802153D8[];
    extern unsigned char lbl_80215218[], lbl_802152C0[];
    extern int fn_80027DD4(unsigned char *);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E9124(float *, float *);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E93E8(float, float, float);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern const float lbl_801F81C8[], lbl_801F81D8[], lbl_801F81DC[];
    extern const float lbl_801F81E0[], lbl_801F81E4[], lbl_801F81E8[], lbl_801F81EC[];
    extern const float lbl_801F81F0[], lbl_801F81F4[], lbl_801F81F8[], lbl_801F81FC[];
    extern const float lbl_801F8200[], lbl_801F8204[], lbl_801F8208[], lbl_801F820C[];
    extern const float lbl_801F8210[], lbl_801F8214[], lbl_801F8218[], lbl_801F821C[];
    extern const float lbl_801F8220[], lbl_801F8224[], lbl_801F8228[], lbl_801F822C[];
    extern const float lbl_801F8230[], lbl_801F8234[], lbl_801F8238[], lbl_801F823C[], lbl_801F8240[];
    struct Vector24EAC { float x, y, z; };
    float matrix[12];
    struct Vector24EAC movement;
    struct Vector24EAC rotation;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    unsigned char *effect;
    int player_area, actor_area;
    float angle;

    switch (actor[0x92]) {
    case 0:
        player_area = fn_80027DD4(player);
        actor_area = fn_80027DD4(actor);
        if (actor_area == player_area) {
            *(float *)(actor + 0x7AC) = *(float *)(player + 0x60);
            *(float *)(actor + 0x7B0) = *(float *)(player + 0x64);
            *(float *)(actor + 0x7B4) = *(float *)(player + 0x68);
        } else if (actor_area != 3) {
            *(float *)(actor + 0x7AC) = *(float *)(player + 0x60);
            *(float *)(actor + 0x7B0) = *(float *)(player + 0x64);
            *(float *)(actor + 0x7B4) = *(float *)(player + 0x68);
        } else {
            *(float *)(actor + 0x7AC) = lbl_801F81C8[0];
            *(float *)(actor + 0x7B0) = lbl_802153D8[2];
            *(float *)(actor + 0x7B4) = lbl_802153D8[3];
        }
        *(float *)(actor + 0x7B8) = -fn_800E9124((float *)(actor + 0x60), (float *)(actor + 0x7AC));
        *(float *)(actor + 0x7BC) = lbl_801F81C8[0];
        *(float *)(actor + 0x7C0) = lbl_801F81C8[0];
        fn_800E348C(actor, 6, 0, 0x10, 4);
        actor[0x7D1] = 0;
        *(float *)(actor + 0x7CC) = lbl_801F81C8[0];
        if (*(unsigned int *)(actor + 0x174) & 0x80)
            actor[0x7D2] = 7;
        else
            actor[0x7D2] = 5;
        actor[0x7D5] = 1;
        fn_80129E1C(actor, 0x10, 0);
        actor[0x830] = 0xF0;
        actor[0x92]++;
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        *(float *)(actor + 0x7C8) -= step;
        if (*(float *)(actor + 0x7C8) < lbl_801F81C8[0]) {
            effect = fn_800C503C(0x119, 1, *(void **)(actor + 0x84), 4);
            if (effect) {
                *(float *)(effect + 0x44) = lbl_801F81D8[0];
                *(unsigned int *)(effect + 0xD0) |= 0x2000;
                *(short *)(effect + 0xD4) = -1;
                *(float *)(effect + 0x9C) = lbl_801F81DC[0];
            }
            *(float *)(actor + 0x7C8) = lbl_801F81E0[0];
        }
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, actor + 0x7AC,
                                             *(float *)(actor + 0x70), step * lbl_801F81E4[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F81E8[0])
            *(float *)(actor + 0x70) -= lbl_801F81EC[0];
        while (*(float *)(actor + 0x70) <= lbl_801F81F0[0])
            *(float *)(actor + 0x70) += lbl_801F81EC[0];
        *(float *)(actor + 0x7EC) = step * lbl_801F81F4[0];
        break;
    case 2:
        fn_80129E1C(actor, 12, 0);
        angle = -fn_800E9124((float *)(actor + 0x60), (float *)(actor + 0x7AC));
        *(float *)(actor + 0x7B8) = angle;
        *(float *)(actor + 0x7BC) = lbl_801F81C8[0];
        *(float *)(actor + 0x7C0) = lbl_801F81C8[0];
        if (angle < lbl_801F81C8[0]) {
            if (angle < lbl_801F81F8[0])
                angle = lbl_801F81E8[0] - angle;
            while (angle >= lbl_801F81E8[0])
                angle -= lbl_801F81EC[0];
            while (angle <= lbl_801F81F0[0])
                angle += lbl_801F81EC[0];
            if (angle > lbl_801F81FC[0])
                fn_800E348C(actor, 7, 0, 1, 4);
            else if (angle > lbl_801F8200[0])
                fn_800E348C(actor, 8, 0, 1, 4);
            else if (angle > lbl_801F8204[0])
                fn_800E348C(actor, 10, 0, 1, 4);
        } else {
            if (angle > lbl_801F8208[0])
                angle = lbl_801F81E8[0] - angle;
            while (angle >= lbl_801F81E8[0])
                angle -= lbl_801F81EC[0];
            while (angle <= lbl_801F81F0[0])
                angle += lbl_801F81EC[0];
            if (angle < lbl_801F820C[0])
                fn_800E348C(actor, 7, 0, 1, 4);
            else if (angle < lbl_801F8210[0])
                fn_800E348C(actor, 9, 0, 1, 4);
            else if (angle < lbl_801F8214[0])
                fn_800E348C(actor, 11, 0, 1, 4);
        }
        if (*(float *)(actor + 0x70) > lbl_801F8208[0])
            *(float *)(actor + 0x70) = lbl_801F81E8[0];
        else
            *(float *)(actor + 0x70) = lbl_801F81C8[0];
        actor[0x7D2]--;
        *(float *)(actor + 0xA4) = lbl_801F8218[0];
        actor[0x796] = 0;
        actor[0x92]++;
    case 3:
        if (fn_800E36CC(actor)) {
            if (*(unsigned int *)(actor + 0x174) & 0x80) {
                effect = fn_800C503C(0x23C, 1, *(void **)(actor + 0x84), 4);
                if (effect) {
                    *(unsigned int *)(effect + 0xD0) |= 0x2000;
                    *(float *)(effect + 0x48) = lbl_801F821C[0];
                    *(float *)(effect + 0x98) = lbl_801F8220[0];
                    *(float *)(effect + 0x5C) = lbl_801F8224[0];
                    *(float *)(effect + 0x9C) = lbl_801F81DC[0];
                    if (*(float *)(actor + 0x6C) < lbl_801F81C8[0]) {
                        if (*(float *)(actor + 0x6C) < lbl_801F81F8[0]) {
                            *(unsigned int *)(effect + 0xD0) |= 4;
                            *(float *)(effect + 0x60) = lbl_801F81E0[0];
                        } else {
                            *(float *)(effect + 0x60) = lbl_801F8228[0];
                        }
                    } else {
                        if (*(float *)(actor + 0x6C) > lbl_801F8208[0]) {
                            *(unsigned int *)(effect + 0xD0) |= 4;
                            *(float *)(effect + 0x60) = lbl_801F81E0[0];
                        } else {
                            *(float *)(effect + 0x60) = lbl_801F8228[0];
                        }
                    }
                }
            }
        }
        if (*(float *)(actor + 0xF4) == lbl_801F81E0[0] ||
            *(float *)(actor + 0xF4) == lbl_801F822C[0])
            fn_80129E1C(actor, 17, 0);
        if ((*(float *)(actor + 0xF4) >= lbl_801F8230[0] &&
             *(float *)(actor + 0xF4) <= lbl_801F81E0[0]) ||
            (*(float *)(actor + 0xF4) >= lbl_801F8234[0] &&
             *(float *)(actor + 0xF4) <= lbl_801F822C[0])) {
            fn_800DD9A0(actor, lbl_80215218);
            fn_800DD9A0(actor, lbl_802152C0);
        }
        movement.x = lbl_801F81C8[0];
        movement.y = lbl_801F81C8[0];
        movement.z = step * lbl_801F8238[0];
        if (*(unsigned int *)(actor + 0x174) & 0x80)
            movement.z += movement.z;
        rotation = *(struct Vector24EAC *)(actor + 0x7B8);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
        *(float *)(actor + 0x60) += movement.x;
        *(float *)(actor + 0x64) += movement.y;
        *(float *)(actor + 0x68) += movement.z;
        *(float *)(actor + 0xA4) -= step;
        if (*(float *)(actor + 0xA4) < lbl_801F81C8[0]) {
            if (actor[0x7D2] == 0) {
                actor[0x830] = 0;
                actor[0x7D0] &= ~2;
                if (!(*(unsigned int *)(actor + 0x174) & 0x80))
                    fn_800FE8C0(actor, 1, 6);
                else
                    fn_800FE8C0(actor, 1, 0);
            } else {
                actor[0x92]++;
            }
        }
        break;
    case 4:
        fn_800E348C(actor, 6, 0, 0x14, 2);
        player_area = fn_80027DD4(player);
        actor_area = fn_80027DD4(actor);
        if (actor_area == player_area) {
            *(float *)(actor + 0x7AC) = *(float *)(player + 0x60);
            *(float *)(actor + 0x7B0) = *(float *)(player + 0x64);
            *(float *)(actor + 0x7B4) = *(float *)(player + 0x68);
        } else if (actor_area != 3) {
            *(float *)(actor + 0x7AC) = *(float *)(player + 0x60);
            *(float *)(actor + 0x7B0) = *(float *)(player + 0x64);
            *(float *)(actor + 0x7B4) = *(float *)(player + 0x68);
        } else {
            *(float *)(actor + 0x7AC) = lbl_801F81C8[0];
            *(float *)(actor + 0x7B0) = lbl_802153D8[2];
            *(float *)(actor + 0x7B4) = lbl_802153D8[3];
        }
        *(float *)(actor + 0x7B8) = -fn_800E9124((float *)(actor + 0x60), (float *)(actor + 0x7AC));
        *(float *)(actor + 0x7BC) = lbl_801F81C8[0];
        *(float *)(actor + 0x7C0) = lbl_801F81C8[0];
        if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2EC) = lbl_801F81C8[0];
        else
            *(float *)(actor + 0x2EC) = lbl_801F81E8[0];
        actor[0x830] = 0xF0;
        actor[0x92]++;
    case 5:
        fn_800E36CC(actor);
        angle = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * lbl_801F823C[0]);
        *(float *)(actor + 0x70) += angle;
        while (*(float *)(actor + 0x70) >= lbl_801F81E8[0])
            *(float *)(actor + 0x70) -= lbl_801F81EC[0];
        while (*(float *)(actor + 0x70) <= lbl_801F81F0[0])
            *(float *)(actor + 0x70) += lbl_801F81EC[0];
        if (angle == lbl_801F81C8[0])
            fn_800FE8D8(actor, 1, 3, 2, 0);
        break;
    }
    *(float *)(actor + 0x7EC) = step * lbl_801F8240[0];
}

void fn_80025894(unsigned char *actor)
{
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern unsigned char lbl_802152F8[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *context;
    float random;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 15, 0, 0, 4);
        fn_80129E1C(actor, 10, 0);
        fn_80129E1C(actor, 21, 0);
        if (*(float *)(actor + 0x70) < 1.5707964f)
            *(float *)(actor + 0x70) = 0.0f;
        else
            *(float *)(actor + 0x70) = 3.1415927f;
        *(float *)(actor + 0x7CC) = 0.0f;
        actor[0x830] = 0xF0;
        actor[0x796] = 0;
        actor[0x92]++;
        random = fn_8019D704() * 60.000004f + 2427.0f;
        fn_8009F3C4(-1, 0x6B707, 0x76, 0, 0.0f, 255,
                    0.0f, 1100.0f,
                    random, 2, 255, actor[0x794]);
        random = fn_8019D704() * 60.000004f + 2427.0f;
        fn_8009F3C4(-1, 0x6B707, 0x76, 0, 0.0f, 255,
                    0.0f, 1000.0f,
                    random, 2, 255, actor[0x794]);
        random = fn_8019D704() * 60.000004f + 2427.0f;
        fn_8009F3C4(-1, 0x6B707, 0x76, 0, 0.0f, 255,
                    0.0f, 1150.0f,
                    random, 2, 255, actor[0x794]);
        random = fn_8019D704() * 60.000004f + 2427.0f;
        fn_8009F3C4(-1, 0x6B707, 0x76, 1, 0.0f, 255,
                    0.0f, 1100.0f,
                    random, 2, 255, actor[0x794]);
        random = fn_8019D704() * 60.000004f + 2427.0f;
        fn_8009F3C4(-1, 0x6B707, 0x76, 1, 0.0f, 255,
                    0.0f, 1000.0f,
                    random, 2, 255, actor[0x794]);
        random = fn_8019D704() * 60.000004f + 2427.0f;
        fn_8009F3C4(-1, 0x6B707, 0x76, 1, 0.0f, 255,
                    0.0f, 1150.0f,
                    random, 2, 255, actor[0x794]);
        random = fn_8019D704() * 60.000004f + 2427.0f;
        fn_8009F3C4(-1, 0x6B707, 0x76, 2, 0.0f, 255,
                    0.0f, 1100.0f,
                    random, 2, 255, actor[0x794]);
        random = fn_8019D704() * 60.000004f + 2427.0f;
        fn_8009F3C4(-1, 0x6B707, 0x76, 2, 0.0f, 255,
                    0.0f, 1000.0f,
                    random, 2, 255, actor[0x794]);
        random = fn_8019D704() * 60.000004f + 2427.0f;
        fn_8009F3C4(-1, 0x6B707, 0x76, 2, 0.0f, 255,
                    0.0f, 1150.0f,
                    random, 2, 255, actor[0x794]);
        random = fn_8019D704() * 60.000004f + 2427.0f;
        fn_8009F3C4(-1, 0x6B707, 0x76, 3, 0.0f, 255,
                    0.0f, 1100.0f,
                    random, 2, 255, actor[0x794]);
        random = fn_8019D704() * 60.000004f + 2427.0f;
        fn_8009F3C4(-1, 0x6B707, 0x76, 3, 0.0f, 255,
                    0.0f, 1000.0f,
                    random, 2, 255, actor[0x794]);
        random = fn_8019D704() * 60.000004f + 2427.0f;
        fn_8009F3C4(-1, 0x6B707, 0x76, 3, 0.0f, 255,
                    0.0f, 1150.0f,
                    random, 2, 255, actor[0x794]);
        context = lbl_803381B0;
        *(float *)(context + 0x1BC8) = 500.0f;
        *(float *)(context + 0x1BBC) = -0.3f;
        *(unsigned int *)(context + 0xA78) |= 0x800000U;
        *(float *)(actor + 0x7C4) = 360.0f;
        /* Fall through. */
    case 1:
        *(float *)(actor + 0x7EC) = step * 1.8f;
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            fn_800FE8C0(actor, 1, 0);
        } else {
            fn_800DD9A0(actor, lbl_802152F8);
        }
        if (*(float *)(actor + 0xF4) == 110.0f) {
            switch (fn_8019D630() & 3) {
            case 0: fn_80129E1C(actor, 11, 0); break;
            case 1: fn_80129E1C(actor, 28, 0); break;
            case 2: fn_80129E1C(actor, 29, 0); break;
            case 3: fn_80129E1C(actor, 30, 0); break;
            }
        }
        break;
    }
}

void fn_80025D7C(unsigned char *actor)
{
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800E9668(void *, float *);
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F8278[], lbl_801F827C[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *state = lbl_802C6280;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 12, 0, 0x410, 4);
        fn_80129E1C(actor, 18, 0);
        *(unsigned int *)(actor + 0x8C) |= 0x02000000U;
        actor[0x796] = 0;
        *(float *)(actor + 0x7CC) = lbl_801F8278[0];
        actor[0x92]++;
    case 1:
        if (fn_800E36CC(actor)) {
advance:
            actor[0x92]++;
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    case 2:
        fn_800E348C(actor, 13, 0, 0x411, 0);
        fn_80129E1C(actor, 19, 0);
        actor[0x92]++;
    case 3:
        if (fn_800E36CC(actor)) {
            fn_80129E1C(actor, 19, 0);
            if (*(short *)(state + 0x10E0) > 0) {
                actor[0x92] = 2;
                if (*(short *)(lbl_803381B0 + 0xE4) <= 0)
                    actor[0x92] = 4;
            } else {
                goto advance;
            }
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    case 4:
        fn_800E348C(actor, 14, 0, 0x410, 4);
        fn_80129E1C(actor, 20, 0);
        actor[0x92]++;
    case 5:
        if (fn_800E36CC(actor)) {
            *(unsigned int *)(actor + 0x8C) &= ~0x02000000U;
            fn_800FE8C0(actor, 1, 0);
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    }
    *(float *)(actor + 0x7EC) = step * lbl_801F827C[0];
    if ((*(unsigned int *)(state + 0x90) & 0xFFFF0000U) != 0x02050000U)
        fn_800FE8C0(actor, 1, 0);
}

void fn_80025F9C(unsigned char *actor)
{
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800A26D0(void *);
    extern void fn_800A1B68(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801F8280[], lbl_801F8284[], lbl_801F8288[];
    extern const float lbl_801F828C[], lbl_801F8290[], lbl_801F8294[];
    extern const float lbl_801F8298[], lbl_801F829C[], lbl_801F82A0[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float zero;
    unsigned char *effect;

    *(float *)(actor + 0x7EC) = step * lbl_801F8280[0];
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x18, 0, 5, 9);
        fn_80129E1C(actor, 9, 0);
        if (*(float *)(actor + 0x7DC) <= lbl_801F8284[0])
            *(float *)(actor + 0x7DC) = lbl_801F8288[0];
        actor[0x92]++;
        actor[0x796] = 0;
        actor[0x7D2] = 0;
    case 1:
        if (fn_800E36CC(actor)) {
            if (*(unsigned int *)(actor + 0x174) & 0x80) {
                effect = fn_800C503C(0x23C, 1, *(void **)(actor + 0x84), 4);
                if (effect) {
                    *(unsigned int *)(effect + 0xD0) |= 0x2000;
                    *(float *)(effect + 0x98) = lbl_801F828C[0];
                    *(float *)(effect + 0x5C) = lbl_801F8290[0];
                    *(float *)(effect + 0x9C) = lbl_801F8294[0];
                    if (*(float *)(actor + 0x6C) > lbl_801F8298[0])
                        *(float *)(effect + 0x60) = lbl_801F829C[0];
                    else
                        *(float *)(effect + 0x60) = lbl_801F82A0[0];
                    if (actor[0x93] & 1)
                        *(unsigned int *)(effect + 0xD0) |= 4;
                }
            }
            fn_80129E1C(actor, 9, 0);
        }
        *(float *)(actor + 0x7DC) -= step;
        zero = lbl_801F8284[0];
        if (*(float *)(actor + 0x7DC) <= zero) {
            fn_800A26D0(actor);
            fn_800A1B68(actor);
            *(float *)(actor + 0x7DC) = zero;
            *(unsigned int *)(actor + 0x7A8) &= ~0x100U;
            fn_800FE8C0(actor, 1, 0);
        }
        *(float *)(actor + 0x7EC) = step * lbl_801F8280[0];
        break;
    }
}

void fn_80026184(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_802152F8[];
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern const float lbl_801F82AC[];
    extern unsigned char *lbl_803381B0;
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    float turn;
    unsigned int i;
    unsigned char *effect;
    int integer_distance;
    float distance;
    float random;
    float base;

    switch (actor[0x92]) {
    case 0:
        if (*(float *)(player + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2EC) = 0.0f;
        else
            *(float *)(actor + 0x2EC) = 3.1415927f;
        if ((*(float *)(actor + 0x70) >= 1.5707964f &&
             *(float *)(actor + 0x2EC) == 0.0f) ||
            (*(float *)(actor + 0x70) < 1.5707964f &&
             *(float *)(actor + 0x2EC) == 3.1415927f)) {
            if (fn_8019D630() & 1)
                fn_80129E1C(actor, 22, 0);
            else
                fn_80129E1C(actor, 27, 0);
            fn_800E348C(actor, 4, 0, 0, 4);
            actor[0x7E7] = 1;
            *(float *)(actor + 0x7EC) = 8.0f;
            *(float *)(actor + 0x7F0) = 0.0f;
            *(unsigned int *)(actor + 0x7E8) = 0x80000100U;
            if (*(float *)(actor + 0x70) <= 1.5707964f)
                *(unsigned int *)(actor + 0x7E8) = 0x82000100U;
            else
                *(unsigned int *)(actor + 0x7E8) = 0x81000100U;
            actor[0x830] = 0xF0;
            actor[0x796] = 0;
            *(float *)(actor + 0x7CC) = 0.0f;
            actor[0x92]++;
        } else {
            goto state3;
        }
        /* Fall through. */
    case 1:
        if (*(float *)(actor + 0x7EC) <= step * 5.0f) {
            fn_800E348C(actor, 5, 0, 0, 4);
            actor[0x92]++;
        }
        /* Fall through. */
    case 2:
        fn_800E36CC(actor);
        turn = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * 0.31415927f);
        *(float *)(actor + 0x70) += turn;
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= -3.1415927f)
            *(float *)(actor + 0x70) += 6.2831855f;
        if (turn == 0.0f &&
            *(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4) &&
            actor[0x7E7] == 0 && *(float *)(actor + 0x7EC) <= 0.0f) {
            fn_80129E1C(actor, 23, 0);
            actor[0x92] = 3;
        /* Retail tests the velocity even though both paths add the same step. */
        } else if (*(float *)(actor + 0x7EC) > 0.0f) {
            *(float *)(actor + 0x7EC) += step * 1.4f;
        } else {
            *(float *)(actor + 0x7EC) += step * 1.4f;
        }
        break;
    case 3:
state3:
        fn_800E348C(actor, 16, 0, 0, 3);
        fn_80129E1C(actor, 24, 0);
        *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC);
        actor[0x92] = 4;
        /* Fall through. */
    case 4:
        *(float *)(actor + 0x7EC) = step * 1.8f;
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            fn_800FE8C0(actor, 1, 0);
        } else {
            if (*(float *)(actor + 0xF4) >= 68.0f)
                fn_800DD9A0(actor, lbl_802152F8);
            if (*(float *)(actor + 0xF4) == 68.0f) {
                if (*(unsigned int *)(actor + 0x174) & 0x80)
                    actor[0x93] = fn_8019D630() & 1;
                else
                    actor[0x93] = 2;
                {
                    unsigned int clamp_hi;
                    unsigned int cutoff_hi;
                    unsigned int bias_hi;
                    register float upper asm("fr26");
                    register float cutoff asm("fr23");
                    register float nearby asm("fr25");

                    /* Set up the six spawns. The clamp address is also used in case 1. */
                    asm("lis %0,lbl_801F82EC@ha\n\t"
                        "lis %1,lbl_801F82F0@ha\n\t"
                        "lis %2,lbl_801F82F4@ha\n\t"
                        "lfs %3,lbl_801F82F0@l(%1)\n\t"
                        "lfs %4,lbl_801F82F4@l(%2)\n\t"
                        "li %5,0"
                        : "=&b"(clamp_hi), "=&b"(cutoff_hi), "=&b"(bias_hi),
                          "=&f"(cutoff), "=&f"(nearby), "=&r"(i));
                    asm("lfs %0,lbl_801F82EC@l(%1)"
                        : "=f"(upper) : "b"(clamp_hi), "r"(i));
                    do {
                        switch (actor[0x93]) {
                        case 0:
                            effect = fn_8009F3C4(-1, 0x6B707, 22, 0, 0.0f, 255,
                                *(float *)(actor + 0x60), *(float *)(actor + 0x64) + 115.0f,
                                *(float *)(actor + 0x68), 2, 255, actor[0x794]);
                            if (effect) {
                                *(float *)(effect + 0x7C4) = 0.0f;
                                *(float *)(effect + 0x7C8) = (float)((fn_8019D630() & 3) + i);
                                if (*(float *)(actor + 0x70) < lbl_801F82AC[0])
                                    *(float *)(effect + 0x7CC) = (fn_8019D630() & 7) + 10;
                                else
                                    *(float *)(effect + 0x7CC) = -((fn_8019D630() & 7) + 10);
                            }
                            break;
                        case 1:
                            effect = fn_8009F3C4(-1, 0x6B707, 21, 1, *(float *)(actor + 0x70), 255,
                                *(float *)(actor + 0x60), *(float *)(actor + 0x64) + 115.0f,
                                *(float *)(actor + 0x68), 2, 255, actor[0x794]);
                            if (effect) {
                                *(float *)(effect + 0x7B8) = 0.0f;
                                *(float *)(effect + 0x7BC) = fn_8019D704() * (i + 8);
                                if (*(float *)(effect + 0x7BC) < -6.0f)
                                    *(float *)(effect + 0x7BC) = -6.0f;
                                {
                                    float max_speed;
                                    asm("lfs %0,lbl_801F82EC@l(%1)" : "=f"(max_speed) : "b"(clamp_hi));
                                    if (*(float *)(effect + 0x7BC) > max_speed)
                                        *(float *)(effect + 0x7BC) = max_speed;
                                }
                                {
                                    int noise = fn_8019D630() & 15;
                                    unsigned int offset = i + 20;
                                    *(float *)(effect + 0x7C0) = noise + offset;
                                }
                            }
                            break;
                        case 2:
                        default:
                            effect = fn_8009F3C4(-1, 0x6B707, i + 200, 1, *(float *)(actor + 0x70), 255,
                                *(float *)(actor + 0x60), *(float *)(actor + 0x64) + 115.0f,
                                *(float *)(actor + 0x68), 2, 255, actor[0x794]);
                            if (effect) {
                                integer_distance = *(float *)(actor + 0x68) - *(float *)(player + 0x68);
                                integer_distance = __builtin_abs(integer_distance);
                                distance = integer_distance;
                                if ((float)distance <= cutoff) {
                                    *(float *)(effect + 0x7EC) = (float)(fn_8019D630() & 15) + nearby;
                                    random = (float)(fn_8019D630() & 7);
                                    base = 4.0f;
                                } else if ((float)distance <= ({ register float far_limit asm("fr0") = 1000.0f; far_limit; })) {
                                    *(float *)(effect + 0x7EC) = (float)(fn_8019D630() & 15) + upper;
                                    random = (float)(fn_8019D630() & 7);
                                    base = 7.0f;
                                } else {
                                    *(float *)(effect + 0x7EC) = (float)(fn_8019D630() & 15) + ({ register float bias asm("fr13") = 9.0f; bias; });
                                    random = (float)(fn_8019D630() & 7);
                                    base = 10.0f;
                                }
                                *(float *)(effect + 0x7F0) = random + base;
                                {
                                    register float ground asm("fr0") = *(float *)(actor + 0x2D4);
                                    *(float *)(effect + 0x2D4) = ground;
                                }
                            }
                            break;
                        }
                    } while (++i < 6);
                }
            }
        }
        break;
    }
}

void fn_80026920(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801F830C[], lbl_801F8310[], lbl_801F8314[], lbl_801F8318[];
    extern const float lbl_801F831C[], lbl_801F8320[], lbl_801F8324[], lbl_801F8328[];
    extern const float lbl_801F832C[], lbl_801F8330[], lbl_801F8334[];
    extern unsigned char lbl_802153A0[];
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E95A8(void *, void *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    int random = fn_8019D630() & 3;
    unsigned int i;
    unsigned char *effect;
    float distance;

    *(float *)(actor + 0x7EC) = step * lbl_801F830C[0];
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 17, 0, 0, 3);
        *(unsigned int *)(actor + 0x7A8) &= ~0x10U;
        actor[0x830] = 0xF0;
        if (*(float *)(actor + 0x70) < lbl_801F8310[0])
            *(float *)(actor + 0x70) = lbl_801F8314[0];
        else
            *(float *)(actor + 0x70) = lbl_801F8318[0];
        *(unsigned int *)(actor + 0x178) |= 0x200;
        actor[0x796] = 0;
        *(float *)(actor + 0x7CC) = lbl_801F8314[0];
        actor[0x92]++;
    case 1:
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
                         *(float *)(actor + 0x70), step * lbl_801F831C[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F8318[0])
            *(float *)(actor + 0x70) -= lbl_801F8320[0];
        while (*(float *)(actor + 0x70) <= lbl_801F8324[0])
            *(float *)(actor + 0x70) += lbl_801F8320[0];
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 18, 0, 1, 1);
        switch (random) {
        case 0: fn_80129E1C(actor, 31, 0); break;
        case 1: fn_80129E1C(actor, 32, 0); break;
        case 2: fn_80129E1C(actor, 33, 0); break;
        case 3: fn_80129E1C(actor, 34, 0); break;
        }
        if (*(unsigned int *)(actor + 0x174) & 0x80) {
            fn_80129E1C(actor, 25, 0);
            for (i = 0; i < 2; i++) {
                effect = fn_8009F3C4(-1, 0x6B707, 0xCE, i, 0.0f, 255,
                            0.0f, 0.0f, 0.0f,
                            2, 255, actor[0x794]);
                if (effect) {
                    *(unsigned int *)(effect + 0x8C) &= ~0x40000U;
                    effect[0x7D0] = actor[0x90];
                    effect[0x7D1] = actor[0x91];
                    effect[0x7D2] = actor[0x92];
                    effect[0x7D3] = actor[0x93];
                    fn_800EA618(effect + 0x250, actor, 6);
                }
            }
        } else {
            for (i = 0; i < 2; i++) {
                effect = fn_8009F3C4(-1, 0x6B707, 0xEA, i, 0.0f, 255,
                            0.0f, 0.0f, 0.0f,
                            2, 255, actor[0x794]);
                if (effect) {
                    *(unsigned int *)(effect + 0x8C) &= ~0x40000U;
                    effect[0x7D0] = actor[0x90];
                    effect[0x7D1] = actor[0x91];
                    effect[0x7D2] = actor[0x92];
                    effect[0x7D3] = actor[0x93];
                    fn_800EA618(effect + 0x250, actor, 6);
                }
            }
        }
        *(unsigned int *)(actor + 0x7A8) &= ~0x10U;
        actor[0x93] = 0;
        actor[0x92]++;
    case 3:
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, player + 0x60,
                         *(float *)(actor + 0x70), step * lbl_801F831C[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F8318[0])
            *(float *)(actor + 0x70) -= lbl_801F8320[0];
        while (*(float *)(actor + 0x70) <= lbl_801F8324[0])
            *(float *)(actor + 0x70) += lbl_801F8320[0];
        if (fn_800E36CC(actor)) {
            if (actor[0x93] > 3)
                actor[0x92]++;
            else
                actor[0x93]++;
        } else {
            fn_800DD9A0(actor, lbl_802153A0);
        }
        if ((*(unsigned int *)(actor + 0x174) & 0x80) && fn_800E95A8(actor, player)) {
            distance = *(float *)(actor + 0x68) - *(float *)(player + 0x68);
            if (distance < lbl_801F8314[0]) distance = -distance;
            if (distance <= lbl_801F8328[0] &&
                *(float *)(actor + 0x64) - lbl_801F832C[0] <= *(float *)(player + 0x64) &&
                *(float *)(player + 0x64) <= *(float *)(actor + 0x64) + lbl_801F8330[0])
                fn_800FE808(player, step * lbl_801F8334[0], *(float *)(actor + 0x70));
        }
        break;
    case 4:
        fn_800E348C(actor, 19, 0, 0, 1);
        *(unsigned int *)(actor + 0x178) &= ~0x200U;
        actor[0x830] = 0;
        actor[0x92]++;
    case 5:
        if (fn_800E36CC(actor)) {
            if (actor[0x7D7] > 24) {
                fn_800FE8C0(actor, 1, 9);
            } else if (actor[0x7D5]) {
                if (*(int *)(lbl_803381B0 + 0xA90) < 0) {
                    if (actor[0x7D1] < ((fn_8019D630() & 3) + 2))
                        fn_800FE8C0(actor, 1, 9);
                    else
                        fn_800FE8C0(actor, 1, 3);
                } else {
                    fn_800FE8C0(actor, 1, 10);
                }
            } else {
                if (actor[0x7D1] >= ((fn_8019D630() & 3) + 2)) {
                    fn_800FE8C0(actor, 1, 3);
                } else if (*(int *)(lbl_803381B0 + 0xA90) < 0) {
                    fn_800FE8C0(actor, 1, 4);
                } else {
                    fn_800FE8C0(actor, 1, 7);
                }
            }
        }
        break;
    }
}

void fn_80026F6C(unsigned char *actor)
{
    extern unsigned char lbl_802C6280[];
    extern short lbl_802153D8[];
    extern int fn_80027DD4(unsigned char *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8019D630(void);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern const float lbl_801F8338[], lbl_801F8348[], lbl_801F834C[];
    extern const float lbl_801F8350[], lbl_801F8354[], lbl_801F8358[];
    extern const float lbl_801F835C[], lbl_801F8360[], lbl_801F8364[];
    extern const float lbl_801F8368[], lbl_801F836C[], lbl_801F8370[];
    extern const float lbl_801F8374[], lbl_801F8378[], lbl_801F837C[];
    extern const float lbl_801F8380[], lbl_801F8384[], lbl_801F8388[];
    extern const float lbl_801F838C[], lbl_801F8390[], lbl_801F8394[], lbl_801F8398[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    int distance;
    unsigned char *effect;

    fn_80027DD4(actor);
    switch (actor[0x92]) {
    case 0:
        fn_80129E1C(actor, 2, 0);
        fn_80129E1C(actor, 22, 0);
        {
            /* Keep the original indexed signed-short loads. */
            register short *table asm("r11") = lbl_802153D8;
            register int table_offset asm("r7") = 12;
            actor[0x93] = 0;
            *(float *)(actor + 0x7AC) = lbl_801F8338[0];
            *(float *)(actor + 0x7B0) = *(short *)((unsigned char *)table + table_offset);
            table++;
            *(float *)(actor + 0x7B4) = *(short *)((unsigned char *)table + table_offset);
        }
        if (*(float *)(actor + 0x7B4) >= *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801F8338[0];
        else
            *(float *)(actor + 0x70) = lbl_801F8348[0];
        if (*(int *)(lbl_803381B0 + 0xA90) < 0) {
            if (*(float *)(player + 0x64) < lbl_801F834C[0])
                *(float *)(actor + 0x7B0) = lbl_801F8350[0];
            if (*(float *)(player + 0x68) < lbl_801F8354[0])
                *(float *)(actor + 0x7B4) = lbl_801F8358[0];
            if (*(float *)(player + 0x68) > lbl_801F835C[0])
                *(float *)(actor + 0x7B4) = lbl_801F8360[0];
        }
        if (fn_8019D630() & 1)
            fn_80129E1C(actor, 22, 0);
        else
            fn_80129E1C(actor, 27, 0);
        fn_800E348C(actor, 4, 0, 0, 4);
        if (*(float *)(actor + 0x70) < lbl_801F8364[0])
            *(float *)(actor + 0x70) = lbl_801F8338[0];
        else
            *(float *)(actor + 0x70) = lbl_801F8348[0];
        actor[0x7E7] = 1;
        distance = *(float *)(actor + 0x68) - *(float *)(actor + 0x7B4);
        distance = __builtin_abs(distance);
        if ((float)distance < lbl_801F8368[0])
            *(float *)(actor + 0x7EC) = lbl_801F836C[0];
        else
            *(float *)(actor + 0x7EC) = lbl_801F8370[0];
        *(unsigned int *)(actor + 0x7E8) = 0x80000100U;
        if (*(float *)(actor + 0x70) <= lbl_801F8364[0])
            *(unsigned int *)(actor + 0x7E8) = 0x82000100U;
        else
            *(unsigned int *)(actor + 0x7E8) = 0x81000100U;
        *(unsigned int *)(actor + 0x7A8) |= 0x10;
        actor[0x92]++;
    case 1:
        if (*(float *)(actor + 0x7EC) <= step * lbl_801F8374[0]) {
            fn_800E348C(actor, 5, 0, 0, 4);
            actor[0x92]++;
        }
    case 2:
        fn_800E36CC(actor);
        distance = *(float *)(actor + 0x68) - *(float *)(actor + 0x7B4);
        distance = __builtin_abs(distance);
        if ((float)distance < lbl_801F8368[0])
            fn_800FE808(actor, step * lbl_801F8378[0], *(float *)(actor + 0x70));
        else
            fn_800FE808(actor, step * lbl_801F837C[0], *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4) &&
            actor[0x7E7] == 0 && *(float *)(actor + 0x7EC) <= lbl_801F8338[0]) {
            fn_80129E1C(actor, 23, 0);
            if ((float)distance < lbl_801F8368[0])
                actor[0x92] = 3;
            else
                actor[0x92] = 0;
        } else if (*(float *)(actor + 0x7EC) > lbl_801F8338[0]) {
            *(float *)(actor + 0x7EC) += step * lbl_801F8380[0];
        }
        break;
    case 3:
        fn_800E348C(actor, 24, 0, 1, 9);
        fn_80129E1C(actor, 9, 0);
        actor[0x796] = 0;
        actor[0x7D2] = 0;
        actor[0x7D7] = 0;
        *(unsigned int *)(actor + 0x7A8) &= ~0x10U;
        *(float *)(actor + 0xA4) = lbl_801F8338[0];
        *(float *)(actor + 0xB0) = lbl_801F8338[0];
        actor[0x92]++;
    case 4:
        if (fn_800E36CC(actor)) {
            fn_80129E1C(actor, 9, 0);
            if (*(unsigned int *)(actor + 0x174) & 0x80) {
                effect = fn_800C503C(0x23C, 1, *(void **)(actor + 0x84), 4);
                if (effect) {
                    *(unsigned int *)(effect + 0xD0) |= 0x2000;
                    *(float *)(effect + 0x98) = lbl_801F8384[0];
                    *(float *)(effect + 0x5C) = lbl_801F8388[0];
                    *(float *)(effect + 0x9C) = lbl_801F838C[0];
                    if (*(float *)(actor + 0x6C) > lbl_801F8364[0])
                        *(float *)(effect + 0x60) = lbl_801F8390[0];
                    else
                        *(float *)(effect + 0x60) = lbl_801F8374[0];
                    if (actor[0x93] & 1)
                        *(unsigned int *)(effect + 0xD0) |= 4;
                }
            }
            if (actor[0x94] == 0xB4) {
                *(short *)(actor + 0xFAC) += 150;
                *(float *)(actor + 0xB0) += lbl_801F8394[0];
            } else {
                *(short *)(actor + 0xFAC) += 100;
                *(float *)(actor + 0xB0) += lbl_801F834C[0];
            }
            if (*(short *)(actor + 0xFAC) > *(short *)(actor + 0xFAE))
                *(short *)(actor + 0xFAC) = *(short *)(actor + 0xFAE);
            if (*(float *)(actor + 0xB0) >= lbl_801F8398[0])
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80027578(unsigned char *actor)
{
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_802152F8[];
    extern const float lbl_801F839C[], lbl_801F83A0[], lbl_801F83A4[];
    extern const float lbl_801F83A8[], lbl_801F83AC[], lbl_801F83B0[], lbl_801F83B4[];
    struct Actor27578 {
        unsigned char padding[0x7A8];
        unsigned int flags;
    } *fields = (struct Actor27578 *)actor;
    unsigned char *context;
    unsigned char *initialContext;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 15, 0, 0, 4);
        fn_80129E1C(actor, 10, 0);
        fn_80129E1C(actor, 21, 0);
        if (*(float *)(actor + 0x70) < lbl_801F839C[0])
            *(float *)(actor + 0x70) = lbl_801F83A0[0];
        else
            *(float *)(actor + 0x70) = lbl_801F83A4[0];
        initialContext = lbl_803381B0;
        *(float *)(actor + 0x7CC) = lbl_801F83A0[0];
        *(unsigned int *)(initialContext + 0xA90) |= 0x80000000U;
        actor[0x92]++;
        actor[0x7D5] = 0;
        actor[0x796] = 0;
        actor[0x830] = 0xF0;
        fields->flags &= ~0x10U;
        context = lbl_803381B0;
        *(float *)(context + 0x1BC8) = lbl_801F83A8[0];
        *(float *)(context + 0x1BBC) = lbl_801F83AC[0];
        *(unsigned int *)(context + 0xA78) |= 0x800000U;
        *(float *)(actor + 0x7C4) = lbl_801F83B0[0];
    case 1:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            fn_800FE8C0(actor, 1, 0);
        } else {
            fn_800DD9A0(actor, lbl_802152F8);
        }
        if (*(float *)(actor + 0xF4) == lbl_801F83B4[0])
            fn_80129E1C(actor, 11, 0);
        break;
    }
}

extern void (*lbl_80214FC4[])(unsigned char *entity);

extern void fn_800A1B68(unsigned char *entity);

extern const float lbl_801F83B8[];

extern const float lbl_801F83BC[];

void fn_800276F8(unsigned char *entity)
{
    float zero;

    lbl_80214FC4[entity[0x91]](entity);
    *(float *)(entity + 0x7DC) -= lbl_801F83B8[0];
    zero = lbl_801F83BC[0];
    if (*(float *)(entity + 0x7DC) <= zero) {
        fn_800A1B68(entity);
        *(float *)(entity + 0x7DC) = zero;
        *(unsigned int *)(entity + 0x7A8) &= ~0x100U;
    }
}

void fn_80027784(unsigned char *actor)
{
    extern void fn_80027E28(unsigned char *);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800E9668(void *, float *);
    extern const float lbl_801F83C0[], lbl_801F83C4[];

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x14, 0, 0x11, 4);
        if (*(unsigned int *)(actor + 0x7A8) & 0x200)
            fn_80027E28(actor);
        switch (fn_8019D630() & 7) {
        case 0: fn_80129E1C(actor, 3, 0); break;
        case 1: fn_80129E1C(actor, 4, 0); break;
        case 3: fn_80129E1C(actor, 6, 0); break;
        case 4: fn_80129E1C(actor, 26, 0); break;
        case 5: fn_80129E1C(actor, 3, 0); break;
        case 2:
        case 6: fn_80129E1C(actor, 5, 0); break;
        case 7: fn_80129E1C(actor, 26, 0); break;
        }
        if (*(float *)(actor + 0x7CC) <= lbl_801F83C0[0])
            *(float *)(actor + 0x7CC) = lbl_801F83C4[0];
        actor[0x92]++;
    case 1:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (actor[0x7D7] > 24) {
                fn_800FE8C0(actor, 1, 9);
            } else if (actor[0x7D5]) {
                if (*(int *)(lbl_803381B0 + 0xA90) < 0) {
                    if (actor[0x7D1] < ((fn_8019D630() & 3) + 2))
                        fn_800FE8C0(actor, 1, 9);
                    else
                        fn_800FE8C0(actor, 1, 3);
                } else {
                    fn_800FE8C0(actor, 1, 10);
                }
            } else {
                if (actor[0x7D1] >= ((fn_8019D630() & 3) + 2)) {
                    fn_800FE8C0(actor, 1, 3);
                } else if (*(int *)(lbl_803381B0 + 0xA90) < 0) {
                    fn_800FE8C0(actor, 1, 4);
                } else {
                    fn_800FE8C0(actor, 1, 7);
                }
            }
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    }
}

void fn_800279B8(unsigned char *actor)
{
    extern int fn_80129E1C(void *, int, int);
    extern void fn_80027E28(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800E9668(void *, float *);
    extern const float lbl_801F83C8[], lbl_801F83CC[], lbl_801F83D0[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;
    unsigned char *context;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x17, 0, 0x11, 4);
        if (*(unsigned int *)(actor + 0x7A8) & 0x200)
            fn_80027E28(actor);
        actor[0x7D0] &= ~3;
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xA90) &= ~0x80000000U;
        *(unsigned int *)(context + 0xAAC) |= 0x08000000U;
        *(unsigned int *)(context + 0xA90) |= 0x40000000U;
        actor[0x7D5] = 0;
        actor[0x830] = 0;
        fn_80129E1C(actor, 7, 0);
        effect = fn_800C503C(0x126, 1, *(void **)(actor + 0x84), 4);
        if (effect) {
            *(unsigned int *)(effect + 0xD0) |= 0x2000;
            *(float *)(effect + 0x98) = lbl_801F83C8[0];
            *(float *)(effect + 0x9C) = lbl_801F83CC[0];
        }
        actor[0x92]++;
    case 1:
        if (fn_800E36CC(actor))
            fn_800FE8C0(actor, 1, 0);
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    }
    *(float *)(actor + 0x7EC) = step * lbl_801F83D0[0];
}

void fn_80027B04(unsigned char *actor)
{
    extern void fn_80027E28(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800E9668(void *, float *);
    extern const float lbl_801F83D4[], lbl_801F83D8[], lbl_801F83DC[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;
    unsigned char *context;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x17, 0, 0x11, 4);
        if (*(unsigned int *)(actor + 0x7A8) & 0x200)
            fn_80027E28(actor);
        actor[0x7D0] &= ~3;
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xA90) &= ~0x80000000U;
        *(unsigned int *)(context + 0xAAC) |= 0x08000000U;
        *(unsigned int *)(context + 0xA90) |= 0x40000000U;
        actor[0x7D5] = 0;
        actor[0x830] = 0;
        effect = fn_800C503C(0x126, 1, *(void **)(actor + 0x84), 4);
        if (effect) {
            *(unsigned int *)(effect + 0xD0) |= 0x2000;
            *(float *)(effect + 0x98) = lbl_801F83D4[0];
            *(float *)(effect + 0x9C) = lbl_801F83D8[0];
        }
        actor[0x92]++;
    case 1:
        if (fn_800E36CC(actor))
            fn_800FE8C0(actor, 1, 0);
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    }
    *(float *)(actor + 0x7EC) = step * lbl_801F83DC[0];
}

extern void fn_800A39E0(unsigned char *actor);

extern float fn_800E9F74(float value, int places);

extern const float lbl_801F83E0[], lbl_801F83E4[];

void fn_80027C40(unsigned char *actor)
{
    float step = *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0x8c) &= 0xffff6ffbU;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(float *)(actor + 0xa4) = lbl_801F83E0[0];
        fn_800A39E0(actor);
        actor[0x92]++;
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10:
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F83E0[0]) {
            *(float *)(actor + 0xa4) = lbl_801F83E4[0];
            actor[0x92]++;
        }
        break;
    case 11:
        *(unsigned int *)(actor + 0x8c) &= 0xffff6fffU;
        *(unsigned int *)(actor + 0x7a8) |= 0x80000000U;
        break;
    }
}

extern int fn_800E36CC(unsigned char *entity);

void fn_80027D4C(unsigned char *entity)
{
    fn_800E36CC(entity);
}

int fn_80027D6C(unsigned char *entity)
{
    return fn_800E36CC(entity);
}

extern int fn_800E36CC(unsigned char *entity);

void fn_80027D8C(unsigned char *entity)
{
    fn_800E36CC(entity);
}

void fn_80027DAC(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 7);
}

int fn_80027DD4(unsigned char *actor)
{
    if (*(float *)(actor + 0x64) < 0.0f)
        return 3;
    if (*(float *)(actor + 0x68) < 1800.0f)
        return 0;
    if (*(float *)(actor + 0x68) > 3100.0f)
        return 2;
    return 1;
}

void fn_80027E28(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern const float lbl_801F83F4[], lbl_801F83F8[], lbl_801F83FC[];
    struct TimerFields { unsigned char pad[0xFB0]; short timer; };
    unsigned char *effect;

    fn_80129D10(0, 0x46);
    ((struct TimerFields *)actor)->timer = 1800;
    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000U)
        ((struct TimerFields *)actor)->timer = 3600;
    if (*(int *)(actor + 0x7FC) == 0)
        *(int *)(actor + 0x7FC) = fn_80129D10(0, 0x49);
    if (*(void **)(actor + 0x834) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 4);
        *(void **)(actor + 0x834) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F83F4[0];
    }
    if (*(void **)(actor + 0x838) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 1);
        *(void **)(actor + 0x838) = effect;
        if (effect)
            *(float *)(effect + 0x98) = lbl_801F83F8[0];
    }
    if (*(void **)(actor + 0x83C) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 13);
        *(void **)(actor + 0x83C) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F83FC[0];
    }
    if (*(void **)(actor + 0x840) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 10);
        *(void **)(actor + 0x840) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F83FC[0];
    }
    if (*(void **)(actor + 0x844) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 12);
        *(void **)(actor + 0x844) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F83FC[0];
    }
    if (*(void **)(actor + 0x848) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 9);
        *(void **)(actor + 0x848) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F83FC[0];
    }
    if (*(void **)(actor + 0x84C) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 21);
        *(void **)(actor + 0x84C) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F83FC[0];
    }
    if (*(void **)(actor + 0x850) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 17);
        *(void **)(actor + 0x850) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F83FC[0];
    }
    if (*(void **)(actor + 0x854) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(actor + 0x84), 5);
        *(void **)(actor + 0x854) = effect;
        if (effect)
            *(float *)(effect + 0x98) = *(float *)(actor + 0x78) * lbl_801F83F4[0];
    }
}

void fn_800280D0(unsigned char *actor)
{
    extern int fn_801208B0(int handle);
    unsigned char **slot;
    int i;

    *(unsigned int *)(actor + 0x7A8) &= ~0x200U;
    *(short *)(actor + 0xFB0) = 0;
    fn_801208B0(*(int *)(actor + 0x7FC));
    *(int *)(actor + 0x7FC) = 0;
    slot = (unsigned char **)(actor + 0x834);
    for (i = 0; i < 9; i++, slot++) {
        if (*slot) {
            *(float *)(*slot + 0xC4) = 0.95f;
            *slot = 0;
        }
    }
}
