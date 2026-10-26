#pragma once
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Actor Actor;
struct Actor { u8 pad0[0x90]; u8 state; u8 pad1[3]; u8 kind; u8 pad2[0x784-0x95]; Actor *next; u8 pad3[0x7A8-0x788]; int flags; };
typedef struct Context { u8 pad[0xC78]; Actor *head; } Context;
extern Context *lbl_803381B0;
extern void fn_8013B9D0(Actor *);
