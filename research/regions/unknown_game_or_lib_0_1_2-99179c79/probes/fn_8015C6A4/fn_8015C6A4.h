#pragma once
typedef unsigned int u32;
typedef struct { unsigned char pad0[0x90]; unsigned char state; unsigned char pad91[0xa4-0x91]; float timer; } Event;
typedef struct { unsigned char pad0[0xa70]; u32 gate; unsigned char pada74[0xa90-0xa74]; u32 flags; unsigned char pada94[0x1b20-0xa94]; float output; } Game;
extern Game *lbl_803381B0;
extern double func_801B5398(double);
