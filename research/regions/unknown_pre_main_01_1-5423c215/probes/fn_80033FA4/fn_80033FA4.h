typedef struct Actor { unsigned char pad[0x91]; unsigned char action; } Actor;
extern int fn_800A214C(Actor *, int);
extern void fn_80036EB8(Actor *);
extern void (*lbl_802168C0[])(Actor *);
