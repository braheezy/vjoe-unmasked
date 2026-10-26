typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef unsigned int u32;
typedef struct { u16 id; u8 p[0x12]; void *value; } Resource;
typedef struct { int count0; int p; int count2; } Counts;
typedef struct { u8 p[0xc8c]; s8 stage,room; u8 p2[0xcac-0xc8e]; Resource *objects; } Context;
extern Context *lbl_803381B0; extern Counts *lbl_8023AEA4[][7];
