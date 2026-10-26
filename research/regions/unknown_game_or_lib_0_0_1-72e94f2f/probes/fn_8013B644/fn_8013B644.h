#pragma once
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Actor { u8 pad0[0x8C]; u32 flags; u8 pad1[0x188-0x90]; float y; u8 pad2[0x7A8-0x18C]; u32 flags7a8; } Actor;
typedef struct Context { u8 pad[0x118]; u32 flags118; } Context;
extern Actor lbl_802C6280;
extern Context *lbl_803381B0;
extern Actor *fn_800F49B4(int);
extern void fn_8018A744(void *, int);
extern void fn_8019CF9C(void *);
