typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef unsigned int u32;
typedef struct { u8 p[0x34]; int status; } CardMenu;
extern CardMenu *lbl_80338100; extern u32 lbl_8026E958[];
extern int fn_80009728(int); extern void fn_8011A628(int,int); extern int fn_80129D10(int,int);
