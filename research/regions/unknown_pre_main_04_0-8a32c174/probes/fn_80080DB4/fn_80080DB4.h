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
extern void fn_800DD9A0(void*, void*);
extern void fn_801A8D30(void*, float);
typedef struct Actor { u8 pad[0x84]; void* model; } Actor;
typedef struct Effect { u8 pad0[0x40]; Vec position; u8 pad1[0x5c-0x4c]; float field5c; u8 pad2[0x98-0x60]; float field98,field9c; u8 pad3[0x10c-0xa0]; u32 flags; } Effect;
extern Effect* fn_800C503C(int,int,void*,int);
