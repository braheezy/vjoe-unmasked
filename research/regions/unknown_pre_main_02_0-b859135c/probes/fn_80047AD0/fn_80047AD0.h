#pragma once
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Actor Actor;
struct Actor {
    unsigned char pad_0[0x8c];
    u32 flags;
    u8 major;
    u8 action;
    u8 stage;
    unsigned char pad_93[0x1e4];
    u8 opacity;
    unsigned char pad_278[0x530];
    u32 flags2;
    unsigned char pad_7ac[0x18];
    float value7c4;
    unsigned char pad_7c8[0x14];
    float timer7dc;
    unsigned char pad_7e0[0x50];
    u8 active830;
};
extern int fn_800E348C(Actor *, unsigned int, unsigned int, int, unsigned int);
extern int fn_800E36CC(Actor *);
extern void fn_800FE8C0(Actor *, int, int);
