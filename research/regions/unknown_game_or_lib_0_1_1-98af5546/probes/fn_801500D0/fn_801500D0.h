#pragma once
typedef struct { unsigned char pad[0x90]; unsigned char state; unsigned char pad91[0xd8-0x91]; void *actor0; void *actor1; } Event;
typedef struct { unsigned char pad[0xc5c]; unsigned int flags; } Context;
extern Context *lbl_803381B0;
extern void fn_8018ADAC(Event *, int);
extern int fn_80188E78(Event *, int);
extern int fn_8018AF60(Event *, int);
extern void fn_8019C7CC(void *);
extern void fn_801894D8(int);
extern void fn_8018A744(Event *, int);
extern void fn_8019CF9C(Event *);
