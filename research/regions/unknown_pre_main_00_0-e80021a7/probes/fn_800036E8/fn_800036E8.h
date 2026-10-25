typedef struct Vector { float x,y,z; } Vector;
typedef struct CameraFrame { Vector target,eye; float angle,field; } CameraFrame;
typedef struct Clip { int count; unsigned char pad[12]; } Clip;
typedef struct Sequence { unsigned int flags; int cursor; Clip *clip; unsigned char mode; unsigned char pad[3]; } Sequence;
typedef struct Context { unsigned char pad[0x1b20]; float angle; unsigned char pad2[4]; float field; unsigned char pad3[0x1ca0-0x1b2c]; Sequence sequence; } Context;
extern Context *lbl_803381B0;
extern void fn_800050EC(int,int,int);
extern void fn_80005078(float,float,float,float,float,float);
