#include "fn_8005D564.h"

void fn_8005D564(Actor *a, int x, int y) {
 if (y==2) a->flags17c &= ~0x03000000u;
 else if (y==0) { a->flags17c |= 0x02000000u; a->flags17c &= ~0x01000000u; }
 else { a->flags17c &= ~0x02000000u; a->flags17c |= 0x01000000u; }
 if (x==2) a->flags17c &= ~0x00c00000u;
 else if (x==0) { a->flags17c |= 0x00800000u; a->flags17c &= ~0x00400000u; }
 else { a->flags17c &= ~0x00800000u; a->flags17c |= 0x00400000u; }
 a->flags17c &= ~0x0000c000u;
 a->flags17c &= ~0x00000800u;
 a->flags17c |= 0x1000u;
}
