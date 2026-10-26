#pragma once
typedef struct { unsigned char p0[0x91]; unsigned char phase; } Event;
typedef struct { unsigned char p0[0x184]; float x,y,z; } Actor;
typedef struct { unsigned char p0[0x120]; unsigned int progress; unsigned char p124[0xa78-0x124]; unsigned int flagsa78; unsigned char pa7c[0xa98-0xa7c]; unsigned int flagsa98; unsigned char pa9c[0xc5c-0xa9c]; unsigned int flagsc5c; } Context;
extern unsigned char lbl_802C6280[];
extern Context *lbl_803381B0;
extern void fn_8018A744(Event *,int);
extern void fn_800FE8C0(Actor *,int,int);
extern void fn_8012A1C0(int);
extern int fn_8012A200(int);
extern void fn_8012A0E4(int,int);
extern void fn_8019CF9C(Event *);
