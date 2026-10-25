#pragma once
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define U(p,o) (*(u32*)((u8*)(p)+(o)))
#define H(p,o) (*(s16*)((u8*)(p)+(o)))
#define HU(p,o) (*(u16*)((u8*)(p)+(o)))
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
extern u8* lbl_803381B0;
extern void fn_800FE8C0(void*,int,int);
extern void* fn_800C503C(int,int,void*,int);
extern void fn_800A28EC(void*,int);
extern void fn_800A402C(void*);
extern void fn_800A3EB0(void*);
extern void fn_800DD4C4(void*);
extern float lbl_80338160;
extern void (*lbl_8021C918[])(void*);
extern u8 lbl_8021C8E0[];
extern void fn_8019C7CC(void*);
extern void fn_800A3E60(void*,void*,int);
