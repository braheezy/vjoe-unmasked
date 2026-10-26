#pragma once
typedef struct { unsigned char p0[0xa4]; float timer; unsigned char pa8[0x178-0xa8]; unsigned int flags; unsigned char p17c[0x27c-0x17c]; float matrix[12]; } Object;
typedef struct { unsigned char pad[0x52484]; float step; } Context;
extern Context *lbl_803381B0;
extern void fn_801C86F8(float *, float, float, float);
