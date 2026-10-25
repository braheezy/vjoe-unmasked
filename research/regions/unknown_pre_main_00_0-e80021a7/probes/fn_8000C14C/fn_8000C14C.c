#include "fn_8000C14C.h"
char *fn_8000C14C(char *text, void *glyph, u32 *width)
{
    memset_like(glyph, 0, 0x120);
    return fn_801C0A38(text, glyph, 0, 6, width);
}
