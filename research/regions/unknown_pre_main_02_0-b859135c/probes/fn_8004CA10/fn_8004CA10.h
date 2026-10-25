#pragma once
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Actor Actor;
struct Actor {
    unsigned char pad_0[0x91];
    u8 action;
    unsigned char pad_92[0x926];
    short tier;
    unsigned char pad_9ba[0x5f2];
    short health;
};
extern void (*lbl_8021708C[])(Actor *);
