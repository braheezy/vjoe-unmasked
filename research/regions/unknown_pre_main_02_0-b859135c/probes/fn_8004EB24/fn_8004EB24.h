#pragma once
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Actor Actor;
struct Actor {
    unsigned char pad_0[0x91];
    u8 action;
    unsigned char pad_92[0x256];
    float value2e8;
    unsigned char pad_2ec[0x4f0];
    float timer;
    unsigned char pad_7e0[0x1da];
    short tier;
    unsigned char pad_9bc[0x20];
    float value9dc;
    unsigned char pad_9e0[0x5cc];
    short health;
    unsigned char pad_fae[0x93];
    u8 mode;
    unsigned char pad_1042[0xe];
    short countdown;
};
extern void (*lbl_80217138[])(Actor *);
