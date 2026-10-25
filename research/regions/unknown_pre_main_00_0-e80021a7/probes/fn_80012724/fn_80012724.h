typedef struct Effect { unsigned char pad[0xc4]; float parameter; } Effect;
typedef struct Actor { unsigned char pad[0x7a8]; unsigned int flags; unsigned char pad2[0x7fc-0x7ac]; unsigned int sound; unsigned char pad3[0x834-0x800]; Effect *effects[32]; unsigned char pad4[0xfb0-0x8b4]; short counter; } Actor;
extern void fn_801208B0(unsigned int);
