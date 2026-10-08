#include "include_asm.h"

typedef unsigned int u32;
typedef unsigned char u8;
typedef void (*MovieStateHandler)(void*);

extern u32* lbl_80337674;
extern MovieStateHandler lbl_80223B04[];
extern void fn_801D0E9C(void*);
extern void fn_8019C444(void*);

INCLUDE_ASM(movie_audio_callback)
{
#include "asm/nonmatchings/redhot/movie/movie_audio_callback.s"
}

INCLUDE_ASM(fn_800E5DC4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E5DC4.s"
}

void fn_800E5E2C(int arg0) {
    u32* base = lbl_80337674;

    if (arg0 == (int)(base + 3) && (base[3] & 2)) {
        fn_801D0E9C(*(void**)(arg0 + 0x14));
    }
}

void fn_800E5E6C(void* movie) {
    extern void fn_800E7120(void*);
    lbl_80223B04[*(u8*)((char*)movie + 0x90)](movie);

    if (*(int*)((char*)movie + 0x7A8) < 0) {
        fn_8019C444(movie);
    } else {
        fn_800E7120(movie);
    }
}

INCLUDE_ASM(fn_800E5ED0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E5ED0.s"
}

INCLUDE_ASM(fn_800E649C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E649C.s"
}

void fn_800E6660(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E666C(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6678(void) {
}

void fn_800E667C(void) {
}

INCLUDE_ASM(fn_800E6680)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6680.s"
}

void fn_800E6764(void* movie) {
    extern char lbl_80202004[];
    extern char lbl_80223DCC[];
    extern void fn_800E73B0(void*, int, void*);
    if (*(float*)((char*)movie + 0x78) > *(float*)lbl_80202004) {
        fn_800E73B0(movie, 0, lbl_80223DCC);
    } else {
        fn_800E73B0(movie, 8, lbl_80223DCC);
    }
}

void fn_800E67B8(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E67C4(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E67D0(void) {
}

void fn_800E67D4(void) {
}

INCLUDE_ASM(fn_800E67D8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E67D8.s"
}

void fn_800E6864(void* movie) {
    extern char lbl_802240F4[];
    extern void fn_800E73B0(void*, int, void*);
    fn_800E73B0(movie, 0, lbl_802240F4);
}

void fn_800E6890(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E689C(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E68A8(void) {
}

void fn_800E68AC(void) {
}

INCLUDE_ASM(fn_800E68B0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E68B0.s"
}

void fn_800E693C(void* movie) {
    extern char lbl_8022441C[];
    extern void fn_800E73B0(void*, int, void*);
    fn_800E73B0(movie, 0, lbl_8022441C);
}

void fn_800E6968(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6974(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6980(void) {
}

void fn_800E6984(void) {
}

INCLUDE_ASM(fn_800E6988)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6988.s"
}

void fn_800E6A14(void* movie) {
    extern char lbl_80224744[];
    extern void fn_800E73B0(void*, int, void*);
    fn_800E73B0(movie, 8, lbl_80224744);
}

void fn_800E6A40(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6A4C(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6A58(void) {
}

void fn_800E6A5C(void) {
}

INCLUDE_ASM(fn_800E6A60)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6A60.s"
}

void fn_800E6AEC(void* movie) {
    extern char lbl_80224A6C[];
    extern void fn_800E73B0(void*, int, void*);
    fn_800E73B0(movie, 0, lbl_80224A6C);
}

void fn_800E6B18(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6B24(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6B30(void) {
}

void fn_800E6B34(void) {
}

INCLUDE_ASM(fn_800E6B38)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6B38.s"
}

void fn_800E6BAC(void* movie) {
    extern char lbl_80224D94[];
    extern void fn_800E73B0(void*, int, void*);
    fn_800E73B0(movie, 8, lbl_80224D94);
}

void fn_800E6BD8(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6BE4(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6BF0(void) {
}

void fn_800E6BF4(void) {
}

INCLUDE_ASM(fn_800E6BF8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6BF8.s"
}

void fn_800E6C6C(void* movie) {
    extern char lbl_802250BC[];
    extern void fn_800E73B0(void*, int, void*);
    fn_800E73B0(movie, 8, lbl_802250BC);
}

void fn_800E6C98(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6CA4(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6CB0(void) {
}

void fn_800E6CB4(void) {
}

INCLUDE_ASM(fn_800E6CB8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6CB8.s"
}

void fn_800E6D2C(void* movie) {
    extern char lbl_802253E4[];
    extern void fn_800E73B0(void*, int, void*);
    fn_800E73B0(movie, 8, lbl_802253E4);
}

void fn_800E6D58(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6D64(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6D70(void) {
}

void fn_800E6D74(void) {
}

INCLUDE_ASM(fn_800E6D78)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6D78.s"
}

INCLUDE_ASM(fn_800E6EAC)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6EAC.s"
}

INCLUDE_ASM(fn_800E6F30)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6F30.s"
}

INCLUDE_ASM(fn_800E7014)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7014.s"
}

INCLUDE_ASM(fn_800E7080)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7080.s"
}

void fn_800E7120(void* movie) {
    extern void fn_801C8398(void*);
    extern void fn_801A5F10(void*, void*, void*);
    *(u32*)((char*)movie + 0x178) |= 4;
    fn_801C8398(movie);
    fn_801A5F10(movie, *(void**)((char*)movie + 0x84),
                *(void**)((char*)movie + 0xC8));
}

INCLUDE_ASM(fn_800E7168)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7168.s"
}

INCLUDE_ASM(fn_800E73B0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E73B0.s"
}

INCLUDE_ASM(fn_800E77E0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E77E0.s"
}

void fn_800E7838(void) {
    extern void fn_801F3EB4(void);
    fn_801F3EB4();
}

INCLUDE_ASM(fn_800E7858)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7858.s"
}

INCLUDE_ASM(fn_800E78F8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E78F8.s"
}

INCLUDE_ASM(fn_800E79CC)
{
#include "asm/nonmatchings/redhot/movie/fn_800E79CC.s"
}

extern void fn_800E8AA4(void*);

extern int fn_800E8AF4(void*, void*, unsigned int);

extern void fn_800E7ADC(void*);

extern void fn_800E7BE8(void*);

extern void fn_800E8C98(void*);

int fn_800E7A64(void* arg) {
    void* stream = *(void**)arg;
    void* header = (char*)arg + 12;
    fn_800E8AA4(stream);
    if (fn_800E8AF4(stream, header, 68)) {
        fn_800E7ADC(arg);
        fn_800E7BE8(arg);
        fn_800E8C98(stream);
        *(int*)((char*)arg + 4) = 1;
        return 1;
    }
    return 0;
}

INCLUDE_ASM(fn_800E7ADC)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7ADC.s"
}

INCLUDE_ASM(fn_800E7BE8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7BE8.s"
}

INCLUDE_ASM(fn_800E7CD8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7CD8.s"
}

INCLUDE_ASM(fn_800E7E04)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7E04.s"
}

INCLUDE_ASM(fn_800E7E6C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7E6C.s"
}

INCLUDE_ASM(fn_800E7F68)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7F68.s"
}

INCLUDE_ASM(fn_800E80D8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E80D8.s"
}

void fn_800E8310(void* state) {
    extern unsigned int fn_800E8A94(void*);
    if (fn_800E8A94(*(void**)state)) {
        *(u32*)((char*)state + 8) |= 1;
    }
}

void fn_800E8354(void* state) {
    extern void fn_800E89A0(void*);
    *(u32*)((char*)state + 8) &= ~2;
    fn_800E89A0(*(void**)state);
    *(u32*)((char*)state + 4) = 2;
}

INCLUDE_ASM(fn_800E8398)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8398.s"
}

unsigned int fn_800E841C(void* movie) {
    return *(unsigned short*)((char*)movie + 0x8C);
}

unsigned int fn_800E8424(void* movie) {
    return *(unsigned short*)((char*)movie + 0x8E);
}

INCLUDE_ASM(fn_800E842C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E842C.s"
}

void* fn_800E8564(void* movie) {
    return *(void**)((char*)movie + 0x4C);
}

unsigned int fn_800E856C(void* movie) {
    return *(u32*)((char*)movie + 0x8) & 2;
}

unsigned int fn_800E8578(void* movie) {
    return *(u32*)((char*)movie + 0x8) & 1;
}

void fn_800E8584(void* movie, void* value) {
    *(void**)((char*)movie + 0x13C) = value;
}

INCLUDE_ASM(fn_800E858C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E858C.s"
}

extern void (*lbl_803381E0)(void*);

void fn_800E8690(void* arg0) {
    void* p;
    p = *(void**)((char*)arg0 + 0x50);
    if (p) lbl_803381E0(p);
    p = *(void**)((char*)arg0 + 0x54);
    if (p) lbl_803381E0(p);
    if (arg0) lbl_803381E0(arg0);
}

INCLUDE_ASM(fn_800E8700)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8700.s"
}

int fn_800E875C(void* movie) {
    extern int fn_801CB9A8(void*);
    extern void fn_800E87B4(void*);
    if (!(*(u32*)((char*)movie + 0x4C) & 1)) {
        return 0;
    }
    if (fn_801CB9A8(movie)) {
        return 1;
    }
    fn_800E87B4(movie);
    return 1;
}

INCLUDE_ASM(fn_800E87B4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E87B4.s"
}

INCLUDE_ASM(dvd_read_callback)
{
#include "asm/nonmatchings/redhot/movie/dvd_read_callback.s"
}

extern void fn_800E8A10(void*, void*);

extern int fn_801CBB00(void*, void (*)(void*, void*));

int fn_800E89A0(void* movie) {
    u32* flags = (u32*)((u8*)movie + 0x4c);
    if (*flags & 1) {
        if (*flags & 2) return 0;
        if (fn_801CBB00(movie, fn_800E8A10) == 0) return 0;
    } else {
        return 0;
    }
    *flags |= 2;
    return 1;
}

void fn_800E8A10(void* movie, void* value) {
    extern void fn_800E8A34(void*);
    fn_800E8A34(value);
}

INCLUDE_ASM(fn_800E8A34)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8A34.s"
}

unsigned int fn_800E8A94(void* movie) {
    return (*(u32*)((char*)movie + 0x4C) ^ 1) & 1;
}

void fn_800E8AA4(void* movie) {
    u32 i;
    char* entry;
    *(u32*)((char*)movie + 0x68) = *(u32*)((char*)movie + 0x64);
    entry = *(char**)((char*)movie + 0x50);
    for (i = 0; i < *(u32*)((char*)movie + 0x58); i++, entry += 0x10) {
        if (*(u32*)(entry + 4) & 1) {
            *(u32*)(entry + 4) &= ~2;
            *(u32*)(entry + 0xC) = *(u32*)(entry + 8);
        }
    }
}

INCLUDE_ASM(fn_800E8AF4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8AF4.s"
}

void fn_800E8C98(void* movie) {
    u32 i;
    char* entry;

    *(u32*)((char*)movie + 0x64) = *(u32*)((char*)movie + 0x68);
    entry = *(char**)((char*)movie + 0x50);
    for (i = 0; i < *(u32*)((char*)movie + 0x58); i++, entry += 0x10) {
        u32 flags = *(u32*)(entry + 4);
        if (flags & 1) {
            if (flags & 2) {
                *(u32*)(entry + 4) = flags & ~1;
            }
            *(u32*)(entry + 8) = *(u32*)(entry + 0xC);
        }
    }
}

void fn_800E8CF0(void* value) {
    extern void fn_800E8D88(void);
    extern void fn_800E8D38(void*);
    extern void fn_800E8D60(void*);
    extern void (*lbl_803381DC)(void*);
    extern void (*lbl_803381E0)(void*);
    extern void* lbl_803381E4;
    fn_800E8D88();
    lbl_803381DC = fn_800E8D38;
    lbl_803381E0 = fn_800E8D60;
    lbl_803381E4 = value;
}

void fn_800E8D38(void* value) {
    extern void* lbl_803381E4;
    extern void fn_800E8E18(void*, void*);
    fn_800E8E18(lbl_803381E4, value);
}

void fn_800E8D60(void* value) {
    extern void* lbl_803381E4;
    extern void fn_800E8F20(void*, void*);
    fn_800E8F20(lbl_803381E4, value);
}
