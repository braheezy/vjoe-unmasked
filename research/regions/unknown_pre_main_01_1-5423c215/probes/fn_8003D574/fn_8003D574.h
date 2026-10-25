typedef struct Actor {
    unsigned char pad[0x6EA]; short contacts;
    unsigned char pad6ec[0x8C0]; short health;
} Actor;
typedef struct Context { unsigned char pad[0xAA4]; unsigned int flags; } Context;
extern Context *lbl_803381B0;
extern unsigned int fn_8019D630(void);
extern unsigned int fn_80129E1C(void *, unsigned int, unsigned int);
extern void fn_800A270C(Actor *, int);
extern void fn_800FE8C0(Actor *, int, int);
