#pragma once
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define U(p,o) (*(u32*)((u8*)(p)+(o)))
#define H(p,o) (*(s16*)((u8*)(p)+(o)))
#define HU(p,o) (*(u16*)((u8*)(p)+(o)))
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
typedef struct Vec {float x,y,z;} Vec;
extern void (*lbl_80218924[])(void*);
extern float lbl_80338110;
extern void fn_800E9730(void*,Vec*,int,int);
extern void fn_8019D93C(void*);
