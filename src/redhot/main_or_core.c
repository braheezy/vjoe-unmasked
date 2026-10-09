#include "include_asm.h"

extern unsigned char *lbl_803381B0;
extern int fn_800EA708(void **, int, int);
extern void fn_800E01F8(void *);

void fn_800E0178(void) {
    void *objects[256];
    int count;
    short i;
    if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x400)) {
        count = fn_800EA708(objects, 3, 0x80);
        for (i = 0; i < count; i++) {
            if (*(unsigned int *)((unsigned char *)objects[i] + 0x8c) & 0x800)
                fn_800E01F8(objects[i]);
        }
    }
}

INCLUDE_ASM(fn_800E01F8)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E01F8.s"
}

INCLUDE_ASM(fn_800E0550)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E0550.s"
}

INCLUDE_ASM(fn_800E0624)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E0624.s"
}

INCLUDE_ASM(fn_800E06F8)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E06F8.s"
}

INCLUDE_ASM(fn_800E0744)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E0744.s"
}

INCLUDE_ASM(fn_800E0794)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E0794.s"
}

INCLUDE_ASM(fn_800E0830)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E0830.s"
}

INCLUDE_ASM(fn_800E09D8)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E09D8.s"
}

INCLUDE_ASM(fn_800E0C1C)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E0C1C.s"
}

INCLUDE_ASM(title_data_load)
{
#include "asm/nonmatchings/redhot/main_or_core/title_data_load.s"
}

INCLUDE_ASM(fn_800E0C94)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E0C94.s"
}

INCLUDE_ASM(fn_800E0D70)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E0D70.s"
}

extern int fn_8000ACF8(void);

extern int lbl_803381A8;

extern int fn_8000B844(int, int, int, int);

extern void fn_800C468C(int);

extern void* fn_800E1464(void*, int, void*);

extern void fn_800C4898(void*, int);

int fn_800E0DB8(void) {
    if (fn_8000ACF8() < 0) {
fail:
        return 0;
    }
    if (fn_8000B844(lbl_803381A8, 0, 0, 0) != 1) goto fail;
    fn_800C468C(0);
    fn_800C4898(fn_800E1464((void*)0x811F8000, 2, 0), 1);
    return 1;
}

INCLUDE_ASM(fn_800E0E2C)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E0E2C.s"
}

INCLUDE_ASM(fn_800E0E7C)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E0E7C.s"
}

INCLUDE_ASM(fn_800E0FF0)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E0FF0.s"
}

INCLUDE_ASM(fn_800E1090)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E1090.s"
}

INCLUDE_ASM(fn_800E1384)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E1384.s"
}

extern unsigned int lbl_803381B4[1];

extern void fn_8000BE1C(int);

extern void fn_80117F20(void);

void fn_800E13E0(void) {
    unsigned char *base = lbl_803381B0;
    if (*(int *)(base + 0xa48) == 0) {
        if (base[0xc8c] == 8 && base[0x158] == 8 && base[0xc8d] != base[0x159])
            lbl_803381B4[0] |= 0x400000;
        fn_8000BE1C(4);
        { unsigned char *copy = lbl_803381B0;
          unsigned int a = *(unsigned int *)(copy + 0x580);
          unsigned int b = *(unsigned int *)(copy + 0x584);
          *(unsigned int *)(copy + 0xa48) = a;
          *(unsigned int *)(copy + 0xa4c) = b; }
        fn_80117F20();
    }
}

INCLUDE_ASM(fn_800E1464)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E1464.s"
}

INCLUDE_ASM(fn_800E14C0)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E14C0.s"
}

INCLUDE_ASM(fn_800E1528)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E1528.s"
}

void fn_800E165C(void) {
}

INCLUDE_ASM(fn_800E1660)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E1660.s"
}

INCLUDE_ASM(fn_800E1664)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E1664.s"
}

INCLUDE_ASM(game_main_loop)
{
#include "asm/nonmatchings/redhot/main_or_core/game_main_loop.s"
}

INCLUDE_ASM(fn_800E1758)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E1758.s"
}

typedef struct MainState {
 unsigned char pad0[0xc0];
 unsigned char flag;
 unsigned char pad1;
 unsigned short mode;
 unsigned char pad2[0xc];
 unsigned int value;
 unsigned char pad3[0x4a0];
 unsigned int flags;
 unsigned char pad4[8];
 unsigned int high;
 unsigned int low;
} MainState;

extern unsigned int fn_801CEF14(void);

extern void fn_800E0C1C(void);

extern void fn_8000BF14(void);

extern void fn_800C3194(void);

extern void fn_80129B5C(void);

extern void fn_800D868C(void);

extern void fn_8019D9AC(void);

extern void fn_800E3380(void (*)(void));

void fn_800E19F0(void) {
    unsigned int value = fn_801CEF14();
    MainState *p = (MainState *)lbl_803381B0;
    p->flag = 1;
    p->mode = 0xd37;
    p->value = value;
    ((MainState *)lbl_803381B0)->high = 0x808d0000;
    ((MainState *)lbl_803381B0)->low = 0;
    fn_800E0C1C();
    fn_8000BF14();
    fn_800C3194();
    fn_80129B5C();
    if (((MainState *)lbl_803381B0)->flags & 0x40000)
        fn_800E3380(fn_800D868C);
    else
        fn_800E3380(fn_8019D9AC);
}

INCLUDE_ASM(main_work_alloc)
{
#include "asm/nonmatchings/redhot/main_or_core/main_work_alloc.s"
}

void fn_800E1B18(void) {
}

INCLUDE_ASM(fn_800E1B1C)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E1B1C.s"
}

INCLUDE_ASM(fn_800E1C04)
{
#include "asm/nonmatchings/redhot/main_or_core/fn_800E1C04.s"
}

extern int fn_801CBF40(void);

extern void fn_800E1C04(void);

extern void fn_801CEE98(int);

extern void fn_801CECFC(void);

extern void fn_801CE00C(void);

extern void fn_801EA14C(void);

extern void fn_801EA2BC(void);

extern void fn_801CFD0C(unsigned int);

extern void fn_801C1BD8(int, int, int);

void fn_800E1D5C(void) {
    if (!(lbl_803381B4[0] & 0x200) ||
        (fn_801CBF40() == 1 && !(lbl_803381B4[0] & 0x2000000))) {
        fn_800E1C04();
    } else {
        fn_801CEE98(1);
        fn_801CECFC();
        fn_801CE00C();
        fn_801EA14C();
        fn_801EA2BC();
        fn_801CFD0C(0xf0000000);
        if (lbl_803381B4[0] & 0x2000000)
            fn_801C1BD8(1, 0, 1);
        else
            fn_801C1BD8(1, 0, 0);
    }
}
