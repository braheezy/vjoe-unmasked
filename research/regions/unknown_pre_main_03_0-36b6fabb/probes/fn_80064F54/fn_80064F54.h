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
extern void (*lbl_80218520[])(void*);
extern void (*lbl_80218540[])(void*,void*);
extern void (*lbl_80218550[])(void*,void*);
extern void (*lbl_80218560[])(void*,void*);
extern void (*lbl_80218570[])(void*,void*);
extern float lbl_8033810C;
extern void fn_8019D93C(void*);
