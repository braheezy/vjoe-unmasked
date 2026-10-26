#pragma once
typedef struct Event { unsigned char pad0[0x90]; unsigned char state; unsigned char pad91[0xd8-0x91]; void *actor0; void *actor1; } Event;
extern unsigned char lbl_802C6280[];
extern int fn_8018ADAC(Event *,int);
extern int fn_80188E78(Event *,int);
extern int fn_8018AF60(Event *,int);
extern void fn_8019C7CC(void *);
extern void fn_801894D8(int);
extern void fn_8018AB50(void *,int,float,float,float);
extern void fn_8018A744(Event *,int);
extern void fn_8019CF9C(Event *);
