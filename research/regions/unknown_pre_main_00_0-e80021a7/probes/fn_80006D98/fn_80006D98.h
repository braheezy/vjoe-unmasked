typedef struct Target { unsigned char pad[0x18c]; float z; } Target;
typedef struct Context { unsigned char pad[0x1bcc]; float amount; unsigned char pad2[0x1dcc-0x1bd0]; Target *target; } Context;
extern Context *lbl_803381B0;
