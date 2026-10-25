typedef struct Effect { unsigned char pad[0x222]; unsigned short id; } Effect;
typedef struct Actor { unsigned char pad[0x8B4]; Effect *links[32]; } Actor;
extern void fn_8019CAC0(Effect *);
