typedef struct Effect Effect;
typedef struct Actor { unsigned char pad[0x8B4]; Effect *links[32]; } Actor;
extern int fn_800C3358(Effect *, int);
extern void fn_8019CAC0(Effect *);
