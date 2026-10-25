#include "fn_8000AE3C.h"
void fn_8000AE3C(int result, DiscInfo *info)
{
    Request *request = info->request;
    request->flags &= ~0x20000000u;
    switch (result) {
    case -3: request->flags |= 0x10000000u; break;
    case -2:
    case -1: request->flags |= 0x08000000u; break;
    default:
        if (result != request->count)
            request->flags |= 0x08000000u;
    }
}
