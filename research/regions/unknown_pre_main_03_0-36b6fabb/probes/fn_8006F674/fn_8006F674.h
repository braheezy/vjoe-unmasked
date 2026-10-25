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
typedef struct Matrix {float m[3][4];} Matrix;
typedef struct Actor {u8 pad[0x60]; Vec position; u8 pad6c[0x1204];} Actor;
extern void fn_800F89C4(Matrix*,Vec*);
extern void fn_801C8A50(Matrix*,Vec*,Vec*);

typedef char Actor_size_check[(sizeof(Actor)==0x1270)?1:-1];
