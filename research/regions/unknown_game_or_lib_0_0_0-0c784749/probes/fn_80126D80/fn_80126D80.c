#include "fn_80126D80.h"

void fn_80126D80(SoundDebugState *state, DebugField *field) {
    unsigned int mask = field->type == 3 ? 0x2000 : 0;
    unsigned short value = *field->target;
    if (field->type == 4) mask = 0x4000;
    if (field->type == 5) mask = 0x4000;
    if (field->type == 6) mask = 0x100;
    if (field->type == 7) mask = 1;
    if (state->changed_keys & 3) value ^= mask;
    *field->target = value;
}
