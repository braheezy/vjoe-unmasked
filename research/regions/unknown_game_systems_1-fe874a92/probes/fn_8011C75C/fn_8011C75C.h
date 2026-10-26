typedef unsigned char u8; typedef unsigned int u32;
typedef struct { u8 p0[0x8c]; u32 flags; u8 p90[0x274-0x90]; union { u32 word; u8 bytes[4]; } current; union { u32 word; u8 bytes[4]; } original; } Scr;
typedef struct { u8 p0[0xa8c]; u32 flags_a8c; u8 pa90[12]; u32 flags_a9c; u8 paa0[0x1bf6-0xaa0]; u8 mode; u8 p1bf7[0x1df8-0x1bf7]; float scale; } Context;
typedef struct { u8 p[0xdc]; u8 mode; } Control;
extern Context *lbl_803381B0; extern Control *lbl_80338248;
