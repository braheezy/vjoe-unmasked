typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Effect {
    u8 pad00[0x98]; float scale;
    u8 pad9c[0x34]; u32 flags;
    u8 padd4[0x37]; u8 variant;
    u8 pad10c[0x116]; u16 resource;
    u8 pad224[0x29]; u8 mode;
} Effect;
extern int lbl_8033823C;
extern Effect *fn_800C5228(int, int, void *, int);
extern void fn_800C4AE4(Effect *, int, int);
