#include "include_asm.h"

typedef unsigned char u8;
typedef unsigned int u32;

extern void fn_800E36CC(void*);
extern void fn_800E9408(void*);
extern void fn_8019C7CC(void*);

INCLUDE_ASM(fn_800E8D88)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E8D88.s"
}

INCLUDE_ASM(fn_800E8E18)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E8E18.s"
}

INCLUDE_ASM(fn_800E8F20)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E8F20.s"
}

INCLUDE_ASM(fn_800E900C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E900C.s"
}

float fn_800E906C(float* vector) {
    extern float func_801B5900(float);
    return func_801B5900(vector[0] * vector[0] + vector[1] * vector[1] +
                         vector[2] * vector[2]);
}

INCLUDE_ASM(fn_800E90A4)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E90A4.s"
}

float fn_800E90EC(void* lhs, void* rhs) {
    float dz = *(float*)((char*)rhs + 0x8) - *(float*)((char*)lhs + 0x8);
    float dx = *(float*)((char*)rhs + 0x0) - *(float*)((char*)lhs + 0x0);
    return dx * dx + dz * dz;
}

float fn_800E9110(void* lhs, void* rhs) {
    float delta = *(float*)((char*)rhs + 4) - *(float*)((char*)lhs + 4);
    return delta * delta;
}

INCLUDE_ASM(fn_800E9124)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9124.s"
}

INCLUDE_ASM(fn_800E91BC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E91BC.s"
}

INCLUDE_ASM(fn_800E9254)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9254.s"
}

INCLUDE_ASM(fn_800E92EC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E92EC.s"
}

INCLUDE_ASM(fn_800E9358)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9358.s"
}

INCLUDE_ASM(fn_800E93A0)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E93A0.s"
}

void fn_800E93E8(void* mvpl) {
    fn_800E9408(mvpl);
}

INCLUDE_ASM(fn_800E9408)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9408.s"
}

INCLUDE_ASM(fn_800E94BC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E94BC.s"
}

INCLUDE_ASM(fn_800E9510)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9510.s"
}

INCLUDE_ASM(fn_800E95A8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E95A8.s"
}

INCLUDE_ASM(fn_800E9668)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9668.s"
}

int fn_800E9704(void* value, void* mvpl) {
    int result = 0;
    if (*(void**)((char*)mvpl + 0x30C) == value) {
        result = *(float*)((char*)mvpl + 0x64) == *(float*)((char*)mvpl + 0x2D4);
    }
    return result;
}

INCLUDE_ASM(fn_800E9730)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9730.s"
}

INCLUDE_ASM(fn_800E9938)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9938.s"
}

void* fn_800E99CC(void* value, void* mvpl, int slot) {
    if (slot == 0 && *(void**)((char*)mvpl + 0x30C) == value) {
        return mvpl;
    }
    if (slot == 1 && *(void**)((char*)mvpl + 0x314) == value) {
        return mvpl;
    }
    return 0;
}

INCLUDE_ASM(fn_800E9A04)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9A04.s"
}

INCLUDE_ASM(fn_800E9AD8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9AD8.s"
}

INCLUDE_ASM(fn_800E9C34)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9C34.s"
}

INCLUDE_ASM(fn_800E9CF8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9CF8.s"
}

INCLUDE_ASM(fn_800E9D5C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9D5C.s"
}

INCLUDE_ASM(fn_800E9DD0)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9DD0.s"
}

INCLUDE_ASM(fn_800E9E94)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9E94.s"
}

INCLUDE_ASM(fn_800E9EF8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9EF8.s"
}

INCLUDE_ASM(fn_800E9F74)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800E9F74.s"
}

INCLUDE_ASM(fn_800EA148)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA148.s"
}

INCLUDE_ASM(fn_800EA2D4)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA2D4.s"
}

INCLUDE_ASM(fn_800EA358)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA358.s"
}

INCLUDE_ASM(fn_800EA3D0)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA3D0.s"
}

INCLUDE_ASM(fn_800EA4BC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA4BC.s"
}

INCLUDE_ASM(fn_800EA56C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA56C.s"
}

INCLUDE_ASM(fn_800EA58C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA58C.s"
}

INCLUDE_ASM(fn_800EA618)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA618.s"
}

INCLUDE_ASM(fn_800EA708)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA708.s"
}

INCLUDE_ASM(fn_800EA898)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EA898.s"
}

INCLUDE_ASM(fn_800EAA5C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EAA5C.s"
}

INCLUDE_ASM(fn_800EAC14)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EAC14.s"
}

float fn_800EAC80(float from, float to, float step, float scale) {
    return (((to - from) * step) / scale) + from;
}

void fn_800EAC94(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_80225494[];
    lbl_80225494[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

void fn_800EACCC(void* mvpl) {
    extern void fn_800FE8C0(void*, int, int);
    *(u32*)((char*)mvpl + 0x8C) |= 0x10;
    fn_800FE8C0(mvpl, 1, 0);
}

INCLUDE_ASM(fn_800EAD04)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EAD04.s"
}

INCLUDE_ASM(fn_800EAD94)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EAD94.s"
}

INCLUDE_ASM(fn_800EADE0)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EADE0.s"
}

void fn_800EAF2C(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_802254AC[];
    lbl_802254AC[*(u8*)((char*)mvpl + 0x91)](mvpl);
}

INCLUDE_ASM(fn_800EAF64)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EAF64.s"
}

INCLUDE_ASM(fn_800EB188)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EB188.s"
}

INCLUDE_ASM(fn_800EB7D8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EB7D8.s"
}

INCLUDE_ASM(fn_800EB9AC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EB9AC.s"
}

INCLUDE_ASM(fn_800EBA14)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EBA14.s"
}

void fn_800EBAC0(void) {
}

void fn_800EBAC4(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_802254F0[];
    lbl_802254F0[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

INCLUDE_ASM(fn_800EBAFC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EBAFC.s"
}

INCLUDE_ASM(fn_800EBD30)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EBD30.s"
}

void fn_800EBD70(void* mvpl) {
    fn_8019C7CC(mvpl);
}

void fn_800EBD90(void* mvpl) {
    fn_8019C7CC(mvpl);
}

void fn_800EBDB0(void* mvpl) {
    fn_8019C7CC(mvpl);
}

void fn_800EBDD0(void* mvpl) {
    fn_800E36CC(mvpl);
}

void fn_800EBDF0(void* mvpl) {
    typedef void (*Handler)(void*);
    extern Handler lbl_8022550C[];
    lbl_8022550C[*(u8*)((char*)mvpl + 0x90)](mvpl);
}

INCLUDE_ASM(fn_800EBE28)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EBE28.s"
}

INCLUDE_ASM(fn_800EBE88)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EBE88.s"
}

INCLUDE_ASM(fn_800EBF2C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EBF2C.s"
}

INCLUDE_ASM(fn_800EBF7C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EBF7C.s"
}

INCLUDE_ASM(fn_800EBFB4)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EBFB4.s"
}

INCLUDE_ASM(fn_800EC008)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC008.s"
}

INCLUDE_ASM(fn_800EC154)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC154.s"
}

INCLUDE_ASM(fn_800EC1CC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC1CC.s"
}

INCLUDE_ASM(fn_800EC204)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC204.s"
}

INCLUDE_ASM(fn_800EC244)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC244.s"
}

INCLUDE_ASM(fn_800EC30C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC30C.s"
}

INCLUDE_ASM(fn_800EC344)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC344.s"
}

INCLUDE_ASM(fn_800EC37C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC37C.s"
}

INCLUDE_ASM(fn_800EC3D8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC3D8.s"
}

INCLUDE_ASM(fn_800EC52C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC52C.s"
}

INCLUDE_ASM(fn_800EC6F4)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC6F4.s"
}

INCLUDE_ASM(fn_800EC72C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC72C.s"
}

INCLUDE_ASM(fn_800EC78C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC78C.s"
}

INCLUDE_ASM(fn_800EC864)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC864.s"
}

INCLUDE_ASM(fn_800EC89C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC89C.s"
}

INCLUDE_ASM(fn_800EC8E8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC8E8.s"
}

INCLUDE_ASM(fn_800EC900)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EC900.s"
}

void fn_800ECB04(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800ECB10(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800ECB1C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ECB1C.s"
}

INCLUDE_ASM(fn_800ECB54)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ECB54.s"
}

INCLUDE_ASM(fn_800ECB90)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ECB90.s"
}

INCLUDE_ASM(fn_800ECC90)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ECC90.s"
}

void fn_800ECCC8(void* mvpl) {
    *(u8*)((char*)mvpl + 0x93) = 10;
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800ECCDC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ECCDC.s"
}

void fn_800ECDD8(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800ECDE4(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800ECDF0)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ECDF0.s"
}

void fn_800ECE78(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800ECE84)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ECE84.s"
}

INCLUDE_ASM(fn_800ED040)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ED040.s"
}

void fn_800ED180(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800ED18C(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800ED198)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ED198.s"
}

INCLUDE_ASM(fn_800ED1D0)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ED1D0.s"
}

INCLUDE_ASM(fn_800ED9EC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800ED9EC.s"
}

INCLUDE_ASM(fn_800EDDDC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EDDDC.s"
}

INCLUDE_ASM(fn_800EDE94)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EDE94.s"
}

INCLUDE_ASM(fn_800EE084)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE084.s"
}

INCLUDE_ASM(fn_800EE210)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE210.s"
}

INCLUDE_ASM(fn_800EE260)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE260.s"
}

void fn_800EE298(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
    *(u32*)((char*)mvpl + 0x8C) &= ~4;
}

void fn_800EE2B0(void) {
}

void fn_800EE2B4(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EE2C0(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EE2CC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE2CC.s"
}

void fn_800EE304(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EE310)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE310.s"
}

void fn_800EE348(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EE354(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EE360)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE360.s"
}

INCLUDE_ASM(fn_800EE398)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE398.s"
}

INCLUDE_ASM(fn_800EE58C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE58C.s"
}

INCLUDE_ASM(fn_800EE754)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE754.s"
}

INCLUDE_ASM(fn_800EE918)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE918.s"
}

void fn_800EE9A8(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EE9B4(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EE9C0)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EE9C0.s"
}

INCLUDE_ASM(fn_800EEA0C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EEA0C.s"
}

void fn_800EEAA8(void) {
}

INCLUDE_ASM(fn_800EEAAC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EEAAC.s"
}

INCLUDE_ASM(fn_800EEBA8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EEBA8.s"
}

INCLUDE_ASM(fn_800EECA4)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EECA4.s"
}

void fn_800EECDC(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EECE8(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EECF4)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EECF4.s"
}

void fn_800EED2C(void* mvpl) {
    if (*(u8*)((char*)mvpl + 0x95) == 0) {
        u32* flags = *(u32**)((char*)mvpl + 0x304);
        *flags &= 0xFBFFFFFF;
    }
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EED54)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EED54.s"
}

INCLUDE_ASM(fn_800EED98)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EED98.s"
}

INCLUDE_ASM(fn_800EEEBC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EEEBC.s"
}

void fn_800EEF5C(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EEF68(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EEF74)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EEF74.s"
}

void fn_800EF018(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EF024)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF024.s"
}

void fn_800EF1B0(void* mvpl) {
    register u8 value asm("r9") = *(u8*)((char*)mvpl + 0x91);
    if (value != 0) {
        return;
    }
    *(u8*)((char*)mvpl + 0x91) = value + 1;
    *(u8*)((char*)mvpl + 0x277) = 0x80;
    *(u32*)((char*)mvpl + 0x8C) |= 0x10;
}

void fn_800EF1DC(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF1E8(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EF1F4)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF1F4.s"
}

void fn_800EF22C(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF238(void) {
}

void fn_800EF23C(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF248(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EF254)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF254.s"
}

INCLUDE_ASM(fn_800EF28C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF28C.s"
}

INCLUDE_ASM(fn_800EF2FC)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF2FC.s"
}

void fn_800EF420(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EF42C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF42C.s"
}

INCLUDE_ASM(fn_800EF488)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF488.s"
}

void fn_800EF4C0(void* mvpl) {
    *(u8*)((char*)mvpl + 0x277) = 0x80;
    *(u32*)((char*)mvpl + 0x8C) |= 0x10;
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF4E0(void* mvpl) {
    extern void fn_801A7E7C(void*, int, int, int, int, int);
    fn_801A7E7C(mvpl, 0x10, 2, 4, 0x18, 0x10);
}

void fn_800EF514(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EF520(void* mvpl) {
    fn_8019C7CC(mvpl);
}

INCLUDE_ASM(fn_800EF540)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF540.s"
}

INCLUDE_ASM(fn_800EF578)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF578.s"
}

INCLUDE_ASM(fn_800EF7A8)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EF7A8.s"
}

void fn_800EFB80(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800EFB8C(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

INCLUDE_ASM(fn_800EFB98)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EFB98.s"
}

INCLUDE_ASM(fn_800EFBD0)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EFBD0.s"
}

INCLUDE_ASM(fn_800EFD2C)
{
#include "asm/nonmatchings/redhot/mvpl_sub/fn_800EFD2C.s"
}

void fn_800F01D8(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800F01E4(void* mvpl) {
    *(u8*)((char*)mvpl + 0x90) = 1;
}

void fn_800F01F0(void) {
}
