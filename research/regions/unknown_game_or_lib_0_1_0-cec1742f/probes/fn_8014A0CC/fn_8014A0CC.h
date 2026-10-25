#pragma once
typedef struct Event { unsigned char pad[0x90]; unsigned char state; } Event;
extern unsigned char lbl_802C6280[];
extern void fn_8018A344(int,int);
extern void fn_8009FEC0(int,int,int);
extern void fn_800F93A4(void*,int,int,int,int);
