#pragma once
typedef unsigned int u32;
typedef unsigned short u16;
typedef struct Effect { unsigned char pad0[0x48]; float z48; unsigned char pad4c[0x388-0x4c]; } Effect;
typedef struct Context { unsigned char pad0[0x10]; Effect *effects; unsigned char pad14[0x44-0x14]; u32 count; unsigned char pad48[0x4c2e0-0x48]; u32 active_bits[0]; } Context;
extern Context *lbl_803381B0;
extern int fn_800C3358(Effect *,int);
