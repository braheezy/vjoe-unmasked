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
extern u8 lbl_8021BC28[],lbl_8021BC60[];
extern int fn_80129E1C(void*,int,int);
extern void* fn_800C503C(int,int,void*,int);
extern void fn_800EA618(void*,void*,int);
