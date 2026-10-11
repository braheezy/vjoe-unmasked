#pragma once
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Vec { float x,y,z; } Vec;
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define U(p,o) (*(u32*)((u8*)(p)+(o)))
#define H(p,o) (*(s16*)((u8*)(p)+(o)))
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
extern void fn_800FE8C0(void*, int, int);
extern void* fn_800DD9A0(void*, void*);
extern void fn_801A8D30(void*, float);
typedef signed int s32;
#define HU(p,o) (*(u16*)((u8*)(p)+(o)))
extern u8* lbl_803381B0;
extern void fn_800A28EC(void*,int);
extern void fn_800A402C(void*);
extern void fn_800A3EB0(void*);
extern void fn_800DD4C4(void*);
extern void fn_8019C7CC(void*);
extern float lbl_80338128;
extern void (*lbl_8021AE54[7])(void*);
extern u8 lbl_8021AAD4[];
extern void fn_800A3E60(void*,void*,int);
