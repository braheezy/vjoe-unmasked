#include "fn_8012A688.h"

void fn_8012A688(int *handle, int sound, Actor *actor, u32 request_flags, u32 flags)
{
    if (*handle && fn_801206C8(*handle)) return;
    if ((flags & 0x40) && fn_8012A0C4((u16)actor->sound_group, sound)) return;
    *handle = fn_80129E1C(actor, sound, request_flags);
}
