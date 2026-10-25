#pragma once
typedef unsigned int u32;
typedef struct Event { unsigned char pad[0x90]; unsigned char state,phase; unsigned char pad2[0xa4-0x92]; float timer; } Event;
typedef struct Context { unsigned char pad[0xa70]; u32 flags_a70; unsigned char pad2[0xa80-0xa74]; u32 flags_a80; unsigned char pad3[0x52484-0xa84]; float step; } Context;
extern Context *lbl_803381B0;
extern void fn_8018A344(int,int);
