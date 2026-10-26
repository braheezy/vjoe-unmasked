#pragma once
typedef unsigned int u32;
typedef struct Actor { unsigned char pad0[0x184]; float x; unsigned char pad188[0x9f0-0x188]; float field9f0; unsigned char pad9f4[0xa14-0x9f4]; u32 flagsa14; } Actor;
extern Actor *fn_8009F844(int);
extern Actor *fn_8009F3C4(int,u32,int,int,int,int,int,int,float,float,float,float);
