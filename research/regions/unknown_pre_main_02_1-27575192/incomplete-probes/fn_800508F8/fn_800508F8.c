#include "fn_800508F8.h"

void fn_800508F8(Actor *a) {
 a->flags17c &= ~0x04000000u;
 if (a->value9d4 <= 0.0f) a->mode=0; else a->mode=2;
 a->bits9b6 |= 2;
 a->flags7a8 &= ~0x10u;
 a->mode1041 = 0;
 a->value9dc = 0.0f;
 a->count1050 = 0;
}
