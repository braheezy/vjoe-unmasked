typedef unsigned int u32;
typedef unsigned char u8;
typedef short s16;
typedef struct Vec {float x,y,z;} Vec;
typedef struct Contact {u32 flags; Vec local; u8 pad10[0xc]; Vec extent; u32 pad28; void* matrix; u8 pad30[0x30];} Contact;
extern int fn_800DDBAC(int,void*,Contact**,s16*);
extern void fn_801C8A50(void*,const Vec*,Vec*);
