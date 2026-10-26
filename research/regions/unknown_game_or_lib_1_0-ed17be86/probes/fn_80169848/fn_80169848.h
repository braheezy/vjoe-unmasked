#pragma once
typedef unsigned int u32;
typedef struct Event { unsigned char pad0[0x90]; unsigned char state; } Event;
typedef struct Actor { unsigned char pad0[0x97]; unsigned char kind97; } Actor;
typedef struct Context { unsigned char pad0[0xa90]; u32 trigger; unsigned char padA94[0xab0-0xa94]; u32 flagsab0; } Context;
extern Context *lbl_803381B0;
extern int fn_800EA708(Actor **,u32,u32);
extern void fn_8018D8C0(Actor *,int);
