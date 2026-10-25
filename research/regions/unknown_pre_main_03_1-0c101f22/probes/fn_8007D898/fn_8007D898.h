#pragma once
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define U(p,o) (*(u32*)((u8*)(p)+(o)))
#define H(p,o) (*(s16*)((u8*)(p)+(o)))
#define HU(p,o) (*(u16*)((u8*)(p)+(o)))
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
extern u8 *lbl_803381B0;
extern void fn_800FE8C0(void*,int,int);
extern void fn_800FE8D8(void*,int,int,int,int);
extern void *fn_800DD9A0(void*,void*);
extern void fn_800A28EC(void*,int);
extern void fn_8019C5C0(void*);
extern void fn_801A8D30(void*,float);
extern void *fn_800C503C(int,int,void*,int);

extern void fn_800E348C(void*,int,int,int,int);
extern int fn_800E36CC(void*);
extern void fn_800FE808(void*,float,float);
