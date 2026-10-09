#include "include_asm.h"

INCLUDE_ASM(main_sub_video_init)
{
#include "asm/nonmatchings/redhot/main_sub/main_sub_video_init.s"
}

INCLUDE_ASM(fn_800E2074)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E2074.s"
}

INCLUDE_ASM(fn_800E2230)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E2230.s"
}

INCLUDE_ASM(fn_800E2288)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E2288.s"
}

extern unsigned char* lbl_803381B0;

extern void fn_801EA2BC(void);

extern void fn_801EDA1C(int, int, int);

extern void fn_801ED9C4(int);

extern void fn_801EB118(void *, int);

extern void fn_801CEE2C(void *);

extern void fn_801CECFC(void);

struct DisplayState { unsigned char pad[0xc4]; void *first; void *second; void *current; };

void fn_800E22A8(void) {
    struct DisplayState *state;
    fn_801EA2BC();
    fn_801EDA1C(1, 3, 1);
    fn_801ED9C4(1);
    fn_801EB118(((struct DisplayState *)lbl_803381B0)->current, 1);
    fn_801EA2BC();
    fn_801CEE2C(((struct DisplayState *)lbl_803381B0)->current);
    fn_801CECFC();
    state = (struct DisplayState *)lbl_803381B0;
    if (state->current == state->first)
        state->current = state->second;
    else
        state->current = state->first;
}

extern unsigned char* lbl_803381B0;

extern void memset_like(void*, int, int, ...);

extern float lbl_80201D88[];

extern float lbl_80201D8C[];

extern float lbl_80201D90[];

void fn_800E2328(void)
{
    unsigned char* entry = lbl_803381B0 + 0x5234c;
    int i;
    memset_like(entry, 0, 0xd8);
    {
        float x = lbl_80201D88[0];
        float y = lbl_80201D8C[0];
        float z = lbl_80201D90[0];
        for (i = 0; i < 6; i++, entry += 0x24) {
            *(float*)(entry + 0xc) = x;
            *(float*)(entry + 0x10) = y;
            *(float*)(entry + 0x14) = z;
        }
    }
}

extern void fn_800E2418(void*);

void fn_800E23A0(int mode)
{
    int offset;
    int count;
    if (mode == 0) {
        offset = 0x5234c;
        count = 2;
        do {
            fn_800E2418(lbl_803381B0 + offset);
            offset += 0x24;
        } while (--count);
    } else {
        offset = 0x52394;
        count = 4;
        do {
            fn_800E2418(lbl_803381B0 + offset);
            offset += 0x24;
        } while (--count);
    }
}

INCLUDE_ASM(fn_800E2418)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E2418.s"
}

INCLUDE_ASM(fn_800E24E4)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E24E4.s"
}

INCLUDE_ASM(fn_800E259C)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E259C.s"
}

INCLUDE_ASM(fn_800E28FC)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E28FC.s"
}

INCLUDE_ASM(fn_800E2A20)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E2A20.s"
}

INCLUDE_ASM(fn_800E2A5C)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E2A5C.s"
}

INCLUDE_ASM(fn_800E2A84)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E2A84.s"
}

INCLUDE_ASM(fn_800E2AB4)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E2AB4.s"
}

INCLUDE_ASM(fn_800E2BD4)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E2BD4.s"
}

INCLUDE_ASM(fn_800E2D54)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E2D54.s"
}

INCLUDE_ASM(fn_800E2DF8)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E2DF8.s"
}

INCLUDE_ASM(fn_800E2E40)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E2E40.s"
}

INCLUDE_ASM(fn_800E2F00)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E2F00.s"
}

INCLUDE_ASM(fn_800E3064)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E3064.s"
}

INCLUDE_ASM(fn_800E3114)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E3114.s"
}

extern unsigned char lbl_802C6020[];

extern unsigned char lbl_802C6040[];

extern unsigned char lbl_802C1340[];

extern unsigned char lbl_802C3020[];

extern void fn_801C15C0(void *, void *, int);

extern void fn_801C2F4C(void *);

void fn_800E3164(void) {
    int i;
    unsigned char *buffer;
    fn_801C15C0(lbl_802C6020, lbl_802C6040, 4);
    buffer = lbl_802C3020;
    for (i = 0; i < 4; i++, buffer += 0x1000) {
        *(void **)(lbl_802C1340 + i * 0x338) = buffer;
        *(int *)(lbl_802C1340 + i * 0x338 + 4) = 0;
        fn_801C2F4C(lbl_802C1340 + i * 0x338 + 0x330);
    }
}

INCLUDE_ASM(fn_800E31E4)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E31E4.s"
}

INCLUDE_ASM(fn_800E32D0)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E32D0.s"
}

INCLUDE_ASM(fn_800E32FC)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E32FC.s"
}

INCLUDE_ASM(fn_800E3330)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E3330.s"
}

INCLUDE_ASM(fn_800E3380)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E3380.s"
}

INCLUDE_ASM(fn_800E33D0)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E33D0.s"
}

extern unsigned char lbl_802C1340[];
extern char lbl_80201DD0[];
extern int func_801B7E38(const char*, ...);
extern void fn_801C3770(void*);

void fn_800E341C(int index)
{
    unsigned char* entry = lbl_802C1340 + index * 0x338;
    if (*(int*)(entry + 4) != 0) {
        func_801B7E38(lbl_80201DD0, index, *(int*)(entry + 4));
        if (*(int*)(entry + 4) != 1) {
            fn_801C3770(entry + 0x18);
        }
        *(int*)(entry + 4) = 0;
    }
}

INCLUDE_ASM(fn_800E348C)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E348C.s"
}

INCLUDE_ASM(fn_800E36CC)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E36CC.s"
}

INCLUDE_ASM(fn_800E37E8)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E37E8.s"
}

INCLUDE_ASM(fn_800E3A28)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E3A28.s"
}

INCLUDE_ASM(fn_800E3F34)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E3F34.s"
}

INCLUDE_ASM(fn_800E4050)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E4050.s"
}

INCLUDE_ASM(fn_800E4358)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E4358.s"
}

INCLUDE_ASM(fn_800E442C)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E442C.s"
}

INCLUDE_ASM(fn_800E490C)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E490C.s"
}

INCLUDE_ASM(fn_800E4A44)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E4A44.s"
}

INCLUDE_ASM(fn_800E4B58)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E4B58.s"
}

INCLUDE_ASM(fn_800E4BC4)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E4BC4.s"
}

INCLUDE_ASM(fn_800E4BE4)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E4BE4.s"
}

INCLUDE_ASM(fn_800E4C88)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E4C88.s"
}

INCLUDE_ASM(fn_800E4CEC)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E4CEC.s"
}

INCLUDE_ASM(fn_800E4D38)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E4D38.s"
}

INCLUDE_ASM(fn_800E4D6C)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E4D6C.s"
}

INCLUDE_ASM(fn_800E4E14)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E4E14.s"
}

extern unsigned char *lbl_80337674;

extern void memset_like(void *, int, int, ...);

void fn_800E4FFC(int arg0) {
    unsigned char *p = lbl_80337674 + 12;
    int i = 0;
    do {
        if (!(*(unsigned int *)p & 1)) {
            memset_like(p, 0, 24);
            p[5] = arg0;
            *(unsigned int *)p |= 1;
            break;
        }
        p += 24;
    } while (++i <= 0);
}

INCLUDE_ASM(fn_800E5070)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E5070.s"
}

INCLUDE_ASM(fn_800E50A4)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E50A4.s"
}

extern unsigned int lbl_803381B4;

extern int fn_800E58E8(void *, int);

extern int fn_800E518C(void *, int);

int fn_800E5104(int arg)
{
    int result = 0;
    unsigned char *p = lbl_80337674 + 12;
    int count = 1;
    do {
        if (*(unsigned int *)p & 1) {
            if (lbl_803381B4 & 0x1000) {
                if (fn_800E58E8(p, arg) == 0) result++;
            } else {
                if (fn_800E518C(p, arg) == 0) result++;
            }
        }
        p += 24;
    } while (--count);
    return result;
}

INCLUDE_ASM(fn_800E518C)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E518C.s"
}

INCLUDE_ASM(fn_800E58E8)
{
#include "asm/nonmatchings/redhot/main_sub/fn_800E58E8.s"
}
