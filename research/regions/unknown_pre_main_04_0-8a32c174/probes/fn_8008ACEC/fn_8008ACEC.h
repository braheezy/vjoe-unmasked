#pragma once
typedef unsigned char u8;
typedef struct Vec { float x,y,z; } Vec;
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
extern void (*lbl_8021BCB4[])(void*);
extern void fn_800E9730(void*, Vec*, int, int);
