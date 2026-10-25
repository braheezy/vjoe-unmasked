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
typedef struct Other { u8 pad[0x38]; u32 flags; } Other;
typedef struct Contact {
    u8 pad[0xc0]; Other *other;
    u8 pad_c4[0x3c]; s16 hit100; s16 hit102;
} Contact;
typedef struct Actor {
    u8 pad[0x95]; u8 subtype;
    u8 pad96[0x552]; Contact contact;
    u8 pad6ec[0xab]; u8 gate797;
    u8 pad798[0xad8];
} Actor;
extern void fn_800FE8C0(Actor*,int,int);

typedef char Actor_size_check[(sizeof(Actor)==0x1270)?1:-1];
