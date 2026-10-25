#pragma once
typedef unsigned int u32;
typedef struct Effect { unsigned char pad[0xC4]; float fade; } Effect;
typedef struct Actor {
unsigned char pad_0[0x7a8];
u32 flags;
unsigned char pad_7ac[0x50];
u32 handle;
unsigned char pad_800[0x34];
Effect * effects[6];
unsigned char pad_84c[0x764];
short counter;
} Actor;
extern void fn_801208B0(u32);
