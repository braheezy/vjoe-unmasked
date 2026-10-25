#include "fn_80009080.h"

u32 fn_80009080(u32 *data, int size)
{
    u32 checksum = 0x20030528;
    int i;
    for (i = 0; i < size / 4; i++)
        checksum ^= *data++;
    return checksum;
}
