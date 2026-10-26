typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef unsigned int u32;
typedef struct { u8 p0[0x94]; u8 kind; u8 p95[0x17c-0x95]; u32 bits[1]; u8 p180[0x10e4-0x180]; u8 mode; } Player;
