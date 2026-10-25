typedef unsigned int u32;
typedef struct Sprite { char a[0xA8]; float red,green,blue; char b[0x224 - 0xB4]; unsigned short resource; } Sprite;
typedef struct Menu { char a[6]; signed char selection; char b[0x130 - 7]; Sprite *sprite0,*sprite1,*sprite2; } Menu;
typedef struct Context { char a[0xD4]; u32 flags; } Context;
extern Context *lbl_803381B0;
