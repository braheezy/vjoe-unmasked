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
typedef struct Other { u8 pad[0x38]; u32 flags; } Other;
typedef struct Contact { u8 pad[0xc0]; Other* other; u8 pad2[0x102-0xc4]; s16 count; } Contact;
typedef struct Actor { u8 pad[0x5e8]; Contact contact; } Actor;
