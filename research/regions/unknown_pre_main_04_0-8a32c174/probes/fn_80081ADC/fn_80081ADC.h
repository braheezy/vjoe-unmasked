#pragma once
typedef unsigned char u8;
typedef unsigned int u32;
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
extern u8* lbl_803381B0;
extern void (*lbl_8021AF88[])(void*);
