#include "include_asm.h"

INCLUDE_ASM(fn_80018E80)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_80018E80.s"
}

INCLUDE_ASM(fn_80019184)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_80019184.s"
}

INCLUDE_ASM(fn_800194B0)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_800194B0.s"
}

extern void fn_800A2260(unsigned char *actor);
extern void (*lbl_80214994[])(unsigned char *actor);
extern const float lbl_801F799C[];

void fn_800196C8(unsigned char *actor)
{
    if (*(short *)(actor + 0x1050) > 0)
        fn_800A2260(actor);
    lbl_80214994[actor[0x91]](actor);
    if ((*(unsigned int *)(actor + 0x90) & 0xffff0000) == 0x01050000 &&
        *(float *)(actor + 0xf4) >= lbl_801F799C[0])
        return;
    if ((!actor[0x7d0] || actor[0x91] == 9) && actor[0x91] != 10)
        actor[0x830] = 0;
    else
        actor[0x830] = 0xff;
}

INCLUDE_ASM(fn_80019778)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_80019778.s"
}

INCLUDE_ASM(fn_80019A50)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_80019A50.s"
}

INCLUDE_ASM(fn_8001A168)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_8001A168.s"
}

INCLUDE_ASM(fn_8001AADC)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_8001AADC.s"
}

INCLUDE_ASM(fn_8001B1B4)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_8001B1B4.s"
}

extern unsigned char lbl_802C6280[];

extern const float lbl_801F7B38[];

extern float fn_800E90A4(float*, float*);

int fn_8001B8C0(void* actor) {
    unsigned char* player = lbl_802C6280;
    if (fn_800E90A4((float*)((unsigned char*)actor + 0x60),
                    (float*)(player + 0x60)) < lbl_801F7B38[0] &&
        (*(unsigned int*)(player + 0x90) & 0xFFFF0000u) == 0x01060000u) {
        return 2;
    }
    return 0;
}

INCLUDE_ASM(fn_8001B924)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_8001B924.s"
}

INCLUDE_ASM(fn_8001BE60)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_8001BE60.s"
}

INCLUDE_ASM(fn_8001C094)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_8001C094.s"
}

INCLUDE_ASM(fn_8001C8D0)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_8001C8D0.s"
}

INCLUDE_ASM(fn_8001CD14)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_8001CD14.s"
}

INCLUDE_ASM(fn_8001CF60)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_8001CF60.s"
}

INCLUDE_ASM(fn_8001D398)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_8001D398.s"
}

INCLUDE_ASM(fn_8001DC6C)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_8001DC6C.s"
}

INCLUDE_ASM(fn_8001DFB4)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_8001DFB4.s"
}

extern void (*lbl_802149CC[])(unsigned char *entity);

extern void fn_800A1B68(unsigned char *entity);

extern const float lbl_801F7D68[];

extern const float lbl_801F7D6C[];

void fn_8001E41C(unsigned char *entity)
{
    float zero;

    lbl_802149CC[entity[0x91]](entity);
    *(float *)(entity + 0x7DC) -= lbl_801F7D68[0];
    zero = lbl_801F7D6C[0];
    if (*(float *)(entity + 0x7DC) < zero) {
        fn_800A1B68(entity);
        *(float *)(entity + 0x7DC) = zero;
        *(unsigned int *)(entity + 0x7A8) &= ~0x100U;
    }
}

INCLUDE_ASM(fn_8001E4A4)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_8001E4A4.s"
}

INCLUDE_ASM(fn_8001E79C)
{
#include "asm/nonmatchings/game/actor_controller_01_b3/fn_8001E79C.s"
}

extern unsigned char *lbl_803381B0;

extern const float lbl_801F7DA4[];

extern const float lbl_801F7DA8[];

extern void fn_800A39E0(unsigned char *actor);

extern float fn_800E9F74(float value, int places);

void fn_8001E9A8(unsigned char *actor)
{
    float step = *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0x8c) &= 0xffff6ffbU;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(float *)(actor + 0xa4) = lbl_801F7DA4[0];
        fn_800A39E0(actor);
        actor[0x7d0] = 0;
        actor[0x92]++;
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10:
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F7DA4[0]) {
            *(float *)(actor + 0xa4) = lbl_801F7DA8[0];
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

void fn_8001EAB8(unsigned char *entity)
{
    fn_800E36CC(entity);
}

extern int fn_800E36CC(unsigned char *);

void fn_8001EAD8(unsigned char *actor)
{
    fn_800E36CC(actor);
}

extern int fn_800E36CC(unsigned char *);

void fn_8001EAF8(unsigned char *entity)
{
    fn_800E36CC(entity);
}

extern void fn_800FE8C0(void *, int, int);

extern void fn_800FE8D8(void *, int, int, int, int);

void fn_8001EB18(unsigned char *actor, int action)
{
    actor[0x7d3] = 0;
    if (actor[0x7d0]) {
        if (action == 6 || action == 7) {
            if (actor[0x7d5])
                fn_800FE8C0(actor, 1, 7);
            else
                fn_800FE8C0(actor, 1, 6);
            actor[0x7d5] = (actor[0x7d5] + 1) & 1;
        } else if (action == 5) {
            if (actor[0x7d4] > 2) {
                actor[0x7d4] = 0;
                fn_800FE8C0(actor, 1, 4);
            } else {
                fn_800FE8C0(actor, 1, 5);
            }
        } else {
            fn_800FE8C0(actor, 1, action);
        }
    } else {
        if (action == 3 || action == 4)
            fn_800FE8D8(actor, 1, 2, 0, 2);
        else
            fn_800FE8C0(actor, 1, 11);
    }
}
