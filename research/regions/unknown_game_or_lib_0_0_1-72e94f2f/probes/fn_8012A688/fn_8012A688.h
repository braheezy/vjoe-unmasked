#pragma once
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Actor { unsigned char pad[0x795]; s8 sound_group; } Actor;
extern int fn_801206C8(int);
extern int fn_8012A0C4(u16, int);
extern int fn_80129E1C(Actor *, int, u32);
