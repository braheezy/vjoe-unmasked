#pragma once
typedef unsigned int u32;
typedef struct { unsigned char pad0[0x8c]; u32 flags; unsigned char pad90[4]; unsigned char kind; unsigned char tail[0x1270-0x95]; } Actor;
typedef struct { u32 unknown; Actor *actors; unsigned char pad8[0x38-8]; u32 count; } Game;
extern Game *lbl_803381B0;
