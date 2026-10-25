typedef unsigned int u32;
typedef unsigned short u16;
typedef struct Effect { char a[0xD0]; u32 flagsD0; char b[0x222-0xD4]; u16 resource; char c[0x388-0x224]; } Effect;
typedef struct Context { char a[0x10]; Effect *effects; char b[0x44-0x14]; u32 effect_count; char c[0x4C2E0-0x48]; u32 effect_bits[0]; } Context;
extern Context *lbl_803381B0;
