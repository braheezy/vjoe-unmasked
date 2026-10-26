#pragma once
typedef struct { unsigned char p0[0x78]; float sx,sy,sz; unsigned char p84[0x188-0x84]; float y,z; unsigned char p190[8]; float velocity; } Actor;
extern float fn_8019D704(void);
