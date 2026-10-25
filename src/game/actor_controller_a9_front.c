#include "include_asm.h"

INCLUDE_ASM(fn_800AD3DC)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800AD3DC.s"
}

INCLUDE_ASM(fn_800AD870)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800AD870.s"
}

INCLUDE_ASM(fn_800ADA58)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800ADA58.s"
}

INCLUDE_ASM(fn_800ADB88)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800ADB88.s"
}

extern unsigned int *lbl_803381B0;

extern void fn_800FE8C0(void *, int, int);

int fn_800ADC24(void *actor) {
    if (lbl_803381B0[0xa70 / 4] & 0x8000) {
        fn_800FE8C0(actor, 1, 0);
        return 1;
    }
    if (*(unsigned int *)((char *)actor + 0x178) & 0x100) {
        fn_800FE8C0(actor, 1, 0x10);
        return 1;
    }
    return 0;
}

INCLUDE_ASM(fn_800ADC84)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800ADC84.s"
}

extern void fn_800FE8C0(void *, int, int);

int fn_800ADD10(void *actor) {
    if (*(unsigned int *)((char *)actor + 0x178) & 0x100) {
        fn_800FE8C0(actor, 1, 0x10);
        return 1;
    }
    return 0;
}

INCLUDE_ASM(fn_800ADD54)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800ADD54.s"
}

INCLUDE_ASM(fn_800AE1F0)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800AE1F0.s"
}

INCLUDE_ASM(fn_800AE3B4)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800AE3B4.s"
}

INCLUDE_ASM(fn_800AE92C)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800AE92C.s"
}

typedef struct ActorAED08 {
    unsigned char pad00[0x64];
    float position64;
    unsigned char pad68[0x2B];
    unsigned char phase93;
} ActorAED08;

extern float lbl_8021E4BC[8];

void fn_800AED08(ActorAED08* actor) {
    actor->phase93++;
    actor->position64 += lbl_8021E4BC[(actor->phase93 & 0x1C) >> 2];
}

extern void fn_8003B2D8(void *, int);
extern void fn_800B32FC(void *, void (*)(void *, int), int, unsigned int);
extern void fn_8003BF24(void *);

void fn_800AED34(void *actor) {
    if (*((unsigned char *)actor + 0x92) == 0) {
        fn_800B32FC(actor, fn_8003B2D8, 1000, 0);
    }
    fn_8003BF24(actor);
}

INCLUDE_ASM(fn_800AED84)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800AED84.s"
}

INCLUDE_ASM(fn_800AEF38)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800AEF38.s"
}

INCLUDE_ASM(fn_800AEFD0)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800AEFD0.s"
}

INCLUDE_ASM(fn_800AF2E4)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800AF2E4.s"
}

INCLUDE_ASM(fn_800AF4A4)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800AF4A4.s"
}

INCLUDE_ASM(fn_800AFAB8)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800AFAB8.s"
}

INCLUDE_ASM(fn_800AFF0C)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800AFF0C.s"
}

INCLUDE_ASM(fn_800B0438)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800B0438.s"
}

INCLUDE_ASM(fn_800B04F4)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800B04F4.s"
}

INCLUDE_ASM(fn_800B099C)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800B099C.s"
}

INCLUDE_ASM(fn_800B0B40)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800B0B40.s"
}

INCLUDE_ASM(fn_800B0E1C)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800B0E1C.s"
}

INCLUDE_ASM(fn_800B0FD0)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800B0FD0.s"
}

INCLUDE_ASM(fn_800B10A8)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800B10A8.s"
}

INCLUDE_ASM(fn_800B1444)
{
#include "asm/nonmatchings/game/actor_controller_a9_front/fn_800B1444.s"
}
