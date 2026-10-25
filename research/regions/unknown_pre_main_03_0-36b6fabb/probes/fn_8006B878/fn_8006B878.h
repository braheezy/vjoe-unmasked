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
typedef struct Other {u8 pad[0x38];u32 flags;} Other;
typedef struct Contact {u8 pad[0xc0]; Other *other; u8 padc4[0x3c]; s16 hit100,hit102;} Contact;
typedef struct Actor {u8 pad[0x5e8]; Contact contact; u8 pad6ec[0xb84];} Actor;
extern u8 *lbl_803381B0;
extern void fn_800A3F44(Actor*,int);

typedef char Actor_size_check[(sizeof(Actor)==0x1270)?1:-1];
