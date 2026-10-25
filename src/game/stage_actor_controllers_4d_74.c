#include "include_asm.h"

INCLUDE_ASM(fn_8008131C)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_8008131C.s"
}

void fn_800813E4(void *actor)
{
}

INCLUDE_ASM(fn_800813E8)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_800813E8.s"
}

INCLUDE_ASM(fn_80081484)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80081484.s"
}

void fn_800815E0(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_80081628(void) {
}

void fn_8008162C(void* actor)
{
}

INCLUDE_ASM(fn_80081630)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80081630.s"
}

void fn_80081734(void *actor)
{
}

INCLUDE_ASM(fn_80081738)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80081738.s"
}

void fn_800817D0(void *actor)
{
}

void fn_800817D4(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char *lbl_803381B0;
    unsigned char *bytes = actor;
    unsigned char *state;

    bytes[0x830] = 0;
    fn_800A3F44(actor, 30);
    fn_800FE8C0(actor, 1, 0);
    state = lbl_803381B0;
    *(float *)(bytes + 0xA4) = 30.0f;
    *(unsigned int *)(state + 0xA90) |= 0x80000000u;
}

void fn_80081838(void *actor)
{
}

void fn_8008183C(void *actor) {
}

INCLUDE_ASM(fn_80081840)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80081840.s"
}

void fn_800819E0(void *actor) {
}

INCLUDE_ASM(fn_800819E4)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_800819E4.s"
}

INCLUDE_ASM(fn_80081ADC)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80081ADC.s"
}

INCLUDE_ASM(fn_80081C74)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80081C74.s"
}

INCLUDE_ASM(fn_80081FAC)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80081FAC.s"
}

INCLUDE_ASM(fn_8008269C)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_8008269C.s"
}

INCLUDE_ASM(fn_80082DB4)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80082DB4.s"
}

extern void fn_800833E0(void *actor);

void fn_800833C0(void *actor) {
    fn_800833E0(actor);
}

INCLUDE_ASM(fn_800833E0)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_800833E0.s"
}

extern void (*lbl_8021AF98[])(void *actor);

void fn_800838FC(void *actor)
{
    lbl_8021AF98[((unsigned char *)actor)[0x91]](actor);
}

INCLUDE_ASM(fn_80083934)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80083934.s"
}

INCLUDE_ASM(fn_80083AA4)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80083AA4.s"
}

void fn_80083BD4(void *actor) {
}

void fn_80083BD8(void *actor) {
}

void fn_80083BDC(void *actor)
{
}

INCLUDE_ASM(fn_80083BE0)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80083BE0.s"
}

void fn_80083CE0(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *state = (unsigned char *)actor + 0x5E8;
    unsigned char *linked;
    unsigned int flags;

    if (*(short *)(state + 0x102) != 0) {
        linked = *(unsigned char **)(state + 0xC0);
        flags = *(unsigned int *)(linked + 0x38);
        if (flags & 0x40)
            fn_800FE8C0(actor, 2, 1);
        else if (flags & 0x10)
            fn_800FE8C0(actor, 2, 5);
        else
            fn_800FE8C0(actor, 2, 4);
    }
}

void fn_80083D50(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021B0F8[];
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) &= ~0x700u;
    *(unsigned int *)(bytes + 0x8C) &= ~0x8000u;
    *(unsigned int *)(bytes + 0x8C) |= 0x00100000u;
    *(short *)(bytes + 0xFAC) = 0;
    *(float *)(bytes + 0x2E8) = 100.0f;
    fn_800DD9A0(actor, lbl_8021B0F8);
    *(float *)(bytes + 0x7F0) = 3.0f;
    fn_800FE8C0(actor, 1, 0);
}

void fn_80083DC8(void *actor)
{
    extern void (*lbl_8021B09C[])(void *);

    lbl_8021B09C[*((unsigned char *)actor + 0x91)](actor);
}

INCLUDE_ASM(fn_80083E00)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80083E00.s"
}

INCLUDE_ASM(fn_80083EF8)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80083EF8.s"
}

INCLUDE_ASM(fn_800840D4)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_800840D4.s"
}

INCLUDE_ASM(fn_80084194)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80084194.s"
}

INCLUDE_ASM(fn_800843D0)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_800843D0.s"
}

INCLUDE_ASM(fn_80084634)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80084634.s"
}

void fn_80084890(void *actor)
{
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *bytes = actor;
    void *effect;

    if (*(void **)(bytes + 0x834) == 0) {
        effect = fn_800C503C(0x105, 3, *(void **)(bytes + 0x84), 0);
        *(void **)(bytes + 0x834) = effect;
        if (effect != 0)
            *(float *)((unsigned char *)effect + 0x98) = 2.5f;
    }
}

INCLUDE_ASM(fn_800848F0)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_800848F0.s"
}

void fn_80084B60(void *actor) {
}

void fn_80084B64(void *actor) {
}

void fn_80084B68(void *actor) {
}

INCLUDE_ASM(fn_80084B6C)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80084B6C.s"
}

void fn_80084C3C(void *actor) {
}

void fn_80084C40(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) = (*(unsigned int *)(bytes + 0x8C) & 0xFFFF68FBu) | 0x00100000u;
    *(short *)(bytes + 0xFAC) = 0;
    *(float *)(bytes + 0x2E8) = 100.0f;
    fn_800FE8C0(actor, 1, 0);
}

INCLUDE_ASM(fn_80084C98)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80084C98.s"
}

void fn_80085044(void *actor)
{
}

void fn_80085048(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_80085058(void *actor) {
}

void fn_8008505C(void *actor) {
}

void fn_80085060(void *actor) {
}

INCLUDE_ASM(fn_80085064)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80085064.s"
}

INCLUDE_ASM(fn_8008525C)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_8008525C.s"
}

void fn_800852EC(void *actor)
{
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x7A8) &= ~0x10u;
    *(float *)(bytes + 0x270) -= 0.3f;
    if (*(float *)(bytes + 0x270) < 0.0f)
        *(float *)(bytes + 0x270) = 0.0f;
    *(float *)(bytes + 0x68) += *(float *)(bytes + 0x270);
}

INCLUDE_ASM(fn_80085334)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80085334.s"
}

INCLUDE_ASM(fn_80085580)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80085580.s"
}

void fn_8008561C(void *actor) {
}

INCLUDE_ASM(fn_80085620)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80085620.s"
}

void fn_800856DC(void *actor)
{
}

INCLUDE_ASM(fn_800856E0)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_800856E0.s"
}

INCLUDE_ASM(fn_80085854)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80085854.s"
}

void fn_8008626C(void *actor)
{
    extern void fn_8012A78C(int *);
    extern void fn_80005490(int);
    extern void fn_8019CAC0(void *);
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) &= ~0x10u;
    bytes[0x274] = 0xFF;
    bytes[0x275] = 0xFF;
    bytes[0x276] = 0xFF;
    bytes[0x277] = 0xFF;
    fn_8012A78C((int *)(bytes + 0xB34));
    fn_8012A78C((int *)(bytes + 0xB38));
    fn_80005490(*(short *)(bytes + 0x79A));
    *(short *)(bytes + 0x79A) = -1;
    fn_8019CAC0(*(void **)(bytes + 0xFE0));
    *(void **)(bytes + 0xFE0) = 0;
}

void fn_800862E4(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8008632C(void *actor)
{
}

void fn_80086330(void *actor)
{
}

INCLUDE_ASM(fn_80086334)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80086334.s"
}

void fn_80086404(void *actor) {
}

void fn_80086408(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801A8D30(void *, float);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021B6EC[];
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) |= 0x00100000u;
    *(float *)(bytes + 0x2E8) = 100.0f;
    *(short *)(bytes + 0xFAC) = 0;
    fn_800DD9A0(actor, lbl_8021B6EC);
    fn_801A8D30(actor, 1.0f);
    *(float *)(bytes + 0x7F0) = 3.0f;
    fn_800FE8C0(actor, 1, 1);
}

void fn_80086488(void *actor)
{
    extern void (*lbl_8021B6E0[3])(void *);
    lbl_8021B6E0[*((unsigned char *)actor + 0x91)](actor);
}

INCLUDE_ASM(fn_800864C0)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_800864C0.s"
}

INCLUDE_ASM(fn_80086570)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80086570.s"
}

INCLUDE_ASM(fn_80086730)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80086730.s"
}

void fn_80086D64(void *actor)
{
}

INCLUDE_ASM(fn_80086D68)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80086D68.s"
}

void fn_80086E20(void *actor)
{
}

void fn_80086E24(void *actor)
{
}

void fn_80086E28(void *actor)
{
}

INCLUDE_ASM(fn_80086E2C)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80086E2C.s"
}

void fn_80086FA4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *state = (unsigned char *)actor + 0x5E8;
    unsigned char *linked;

    if (*(short *)(state + 0x102) == 0)
        return;
    linked = *(unsigned char **)(state + 0xC0);
    if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000u) == 0)
        return;
    if ((*(unsigned int *)(linked + 0x38) & 0x40) == 0)
        return;
    *(float *)((unsigned char *)actor + 0x7EC) = 8.0f;
}

INCLUDE_ASM(fn_80086FE4)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80086FE4.s"
}

INCLUDE_ASM(fn_80087188)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80087188.s"
}

INCLUDE_ASM(fn_80087764)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80087764.s"
}

void fn_800879B8(void *actor)
{
}

void fn_800879BC(void *actor) {
}

INCLUDE_ASM(fn_800879C0)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_800879C0.s"
}

void fn_80087ADC(void *actor)
{
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *state = bytes + 0x5E8;

    if (bytes[0x90] == 3)
        return;
    if (*(short *)(state + 0x102) == 0)
        return;
    if (bytes[0x830] != 0xFF)
        fn_800A270C(actor, 50);
    if (*(short *)(bytes + 0xFAC) <= 0)
        fn_800FE8C0(actor, 3, 0);
}

INCLUDE_ASM(fn_80087B50)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80087B50.s"
}

INCLUDE_ASM(fn_80087CE4)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80087CE4.s"
}

INCLUDE_ASM(fn_80087F1C)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80087F1C.s"
}

INCLUDE_ASM(fn_8008805C)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_8008805C.s"
}

extern void (*lbl_8021B9C4[])(void *actor);

void fn_800881EC(void *actor)
{
    lbl_8021B9C4[((unsigned char *)actor)[0x91]](actor);
}

void fn_80088224(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FA450(void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_802C6280[];
    unsigned char *bytes = actor;
    unsigned char *player = lbl_802C6280;

    bytes[0x830] = 0;
    fn_800A3F44(actor, 4);
    fn_800FA450(player, 1);
    fn_80129E1C(actor, 1, 0);
    if (bytes[0x95] == 2)
        fn_800FE8C0(actor, 1, 2);
    else
        fn_800FE8C0(actor, 1, 1);
}

INCLUDE_ASM(fn_800882B0)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_800882B0.s"
}

void fn_80088454(void *actor)
{
}

void fn_80088458(void *actor)
{
}

INCLUDE_ASM(fn_8008845C)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_8008845C.s"
}

INCLUDE_ASM(fn_80088610)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80088610.s"
}

void fn_80088708(void *actor) {
}

void fn_8008870C(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021BA6C[];
    unsigned char *bytes = actor;

    *(unsigned int *)(bytes + 0x8C) = (*(unsigned int *)(bytes + 0x8C) & 0xFFFF68FFu) | 0x00100010u;
    *(float *)(bytes + 0x2E8) = 100.0f;
    fn_800DD9A0(actor, lbl_8021BA6C);
    *(short *)(bytes + 0xFAC) = 5000;
    bytes[0x277] = 0;
    fn_800FE8C0(actor, 1, bytes[0x95]);
}

extern void (*lbl_8021B9EC[])(void *actor);

void fn_80088788(void *actor)
{
    lbl_8021B9EC[((unsigned char *)actor)[0x91]](actor);
}

INCLUDE_ASM(fn_800887C0)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_800887C0.s"
}

INCLUDE_ASM(fn_80088BB4)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80088BB4.s"
}

INCLUDE_ASM(fn_8008908C)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_8008908C.s"
}

INCLUDE_ASM(fn_80089408)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80089408.s"
}

void fn_80089624(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;

    bytes[0x830] = 0;
    *(unsigned int *)(bytes + 0x7A8) |= 0x10u;
    *(unsigned int *)(bytes + 0x8C) |= 0x10u;
    bytes[0x274] = 0xFF;
    bytes[0x275] = 0x80;
    bytes[0x276] = 0x80;
    bytes[0x277] = 0xFF;
    fn_800FE8C0(actor, 1, 3);
}

void fn_80089688(void *actor)
{
    unsigned char *bytes = actor;
    unsigned int *flags = (unsigned int *)(bytes + 0x7A8);

    *flags |= 0x10;
    bytes[0x277] -= 8;
    if (bytes[0x277] <= 9) {
        *flags |= 0x80000000u;
    }
}

void fn_800896B8(void *actor)
{
}

void fn_800896BC(void *actor) {
}

void fn_800896C0(void *actor) {
}

void fn_800896C4(void *actor)
{
    extern void (*lbl_8021BB4C[7])(void *);
    extern void fn_800A402C(void *);

    lbl_8021BB4C[((unsigned char *)actor)[0x90]](actor);
    if (*(int *)((unsigned char *)actor + 0x7A8) < 0)
        fn_800A402C(actor);
}

void fn_8008971C(void *actor)
{
}

void fn_80089720(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);

    fn_800FE8C0(actor, 1, 0);
}

void fn_80089748(void *actor)
{
    extern void (*lbl_8021BB68[])(void *);

    lbl_8021BB68[((unsigned char *)actor)[0x91]](actor);
}

INCLUDE_ASM(fn_80089780)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80089780.s"
}

INCLUDE_ASM(fn_800898B4)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_800898B4.s"
}

void fn_800899E8(void *actor) {
}

void fn_800899EC(void *actor)
{
}

void fn_800899F0(void *actor) {
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_80089A00(void *actor)
{
}

void fn_80089A04(void *actor) {
}

void fn_80089A08(void *actor)
{
}

void fn_80089A0C(void *actor)
{
    extern void (*lbl_8021BB74[])(void *);
    extern void fn_800A402C(void *);

    lbl_8021BB74[((unsigned char *)actor)[0x90]](actor);
    if (*(int *)((unsigned char *)actor + 0x7A8) < 0)
        fn_800A402C(actor);
}

void fn_80089A64(void *actor)
{
}

void fn_80089A68(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

INCLUDE_ASM(fn_80089A90)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80089A90.s"
}

void fn_80089C18(void *actor)
{
}

void fn_80089C1C(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_80089C2C(void *actor) {
}

void fn_80089C30(void *actor) {
}

void fn_80089C34(void *actor) {
}

void fn_80089C38(void *actor)
{
    extern void (*lbl_8021BB90[])(void *);
    extern void fn_800A402C(void *);
    extern void fn_800DD4C4(void *);

    lbl_8021BB90[((unsigned char *)actor)[0x90]](actor);
    if (*(int *)((unsigned char *)actor + 0x7A8) < 0)
        fn_800A402C(actor);
    else
        fn_800DD4C4(actor);
}

void fn_80089C9C(void *actor) {
}

INCLUDE_ASM(fn_80089CA0)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80089CA0.s"
}

void fn_80089DB4(void *actor)
{
    extern void (*lbl_8021BBAC[])(void *);

    lbl_8021BBAC[((unsigned char *)actor)[0x91]](actor);
}

INCLUDE_ASM(fn_80089DEC)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80089DEC.s"
}

INCLUDE_ASM(fn_80089E98)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_80089E98.s"
}

INCLUDE_ASM(fn_8008A2D0)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_8008A2D0.s"
}

void fn_8008A56C(void *actor) {
}

void fn_8008A570(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_8008A580(void *actor) {
}

void fn_8008A584(void *actor)
{
}

void fn_8008A588(void *actor) {
}

INCLUDE_ASM(fn_8008A58C)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_8008A58C.s"
}

void fn_8008A650(void *actor)
{
}

INCLUDE_ASM(fn_8008A654)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_8008A654.s"
}

INCLUDE_ASM(fn_8008A758)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_8008A758.s"
}

INCLUDE_ASM(fn_8008AAA8)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_8008AAA8.s"
}

INCLUDE_ASM(fn_8008ABD0)
{
#include "asm/nonmatchings/game/stage_actor_controllers_4d_74/fn_8008ABD0.s"
}

void fn_8008ACEC(void *actor)
{
    extern void (*lbl_8021BCB4[])(void *);
    extern void fn_800E9730(void *, float *, int, int);
    unsigned char *bytes = actor;
    float delta[3];

    lbl_8021BCB4[bytes[0x91]](actor);
    delta[0] = *(float *)(bytes + 0x60) - *(float *)(bytes + 0x25C);
    delta[1] = *(float *)(bytes + 0x64) - *(float *)(bytes + 0x260);
    delta[2] = *(float *)(bytes + 0x68) - *(float *)(bytes + 0x264);
    fn_800E9730(*(void **)(bytes + 0x304), delta, 1, 1);
}

void fn_8008AD74(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8008ADBC(void *actor)
{
}

void fn_8008ADC0(void *actor) {
}
