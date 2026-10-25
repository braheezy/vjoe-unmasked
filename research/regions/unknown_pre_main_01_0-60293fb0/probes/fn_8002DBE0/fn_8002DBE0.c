#include "fn_8002DBE0.h"
void fn_8002DBE0(ActorByte *actor, int first, int second)
{
    if (actor[0x94] == 4) {
        U32(actor,0x17c) &= ~0x3f0u;
        if (second == 0) U32(actor,0x17c) |= 0x200;
        else if (second == 1) U32(actor,0x17c) |= 0x100;
        else if (second == 2) U32(actor,0x17c) |= 0x80;
        if (first == 0) U32(actor,0x17c) |= 0x40;
        else if (first == 1) U32(actor,0x17c) |= 0x20;
        else if (first == 2) U32(actor,0x17c) |= 0x10;
    } else {
        U32(actor,0x17c) &= ~0x7e0000u;
        if (second == 0) U32(actor,0x17c) |= 0x400000;
        else if (second == 1) U32(actor,0x17c) |= 0x200000;
        else if (second == 2) U32(actor,0x17c) |= 0x100000;
        if (first == 0) U32(actor,0x17c) |= 0x80000;
        else if (first == 1) U32(actor,0x17c) |= 0x40000;
        else if (first == 2) U32(actor,0x17c) |= 0x20000;
    }
}
