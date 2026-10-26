#pragma once
typedef struct { unsigned char p0[0x84]; void *node; unsigned char p88[0x184-0x88]; float x,y,z; unsigned char p190[0x794-0x190]; unsigned char kind794; unsigned char p795[0x831-0x795]; unsigned char kind831; } Actor;
typedef struct { unsigned char p0[0xd8]; Actor *actor; } Event;
typedef struct { unsigned char p0[0x5c]; float value5c; unsigned char p60[0x98-0x60]; float value98,value9c; unsigned char pa0[0xd0-0xa0]; unsigned int flags; short counter; unsigned char pd6[0x10c-0xd6]; unsigned int flags10c; } Effect;
extern Actor *fn_8009F3C4(int,unsigned int,int,int,int,int,float,float,float,float,int,int);
extern Effect *fn_800C503C(int,int,void *,int);
