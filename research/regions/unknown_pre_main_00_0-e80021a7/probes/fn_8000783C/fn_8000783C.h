typedef struct Vector { float x,y,z; } Vector;
typedef struct Context { unsigned char pad[0xa8c]; unsigned int flags; unsigned char pad2[0xc9c-0xa90]; float period; } Context;
extern Context *lbl_803381B0;
