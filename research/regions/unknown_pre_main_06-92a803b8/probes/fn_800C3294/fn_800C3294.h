typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct TextState {u8 text[0x1000];u16 x,y;u32 color;u32 option;u8 pad,bank;} TextState;
extern TextState lbl_80263680;
extern u8 lbl_8026468D[];
extern u8* lbl_80338184;
extern u8* lbl_80264710[256];
