#include "include_asm.h"

INCLUDE_ASM(fn_80126BCC)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80126BCC.s"
}

INCLUDE_ASM(fn_80126C5C)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80126C5C.s"
}

INCLUDE_ASM(fn_80126CEC)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80126CEC.s"
}

typedef struct SoundDebugState { unsigned char pad00[0x44]; unsigned int changed_keys; } SoundDebugState;

typedef struct DebugField { unsigned short *target; signed char type; } DebugField;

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

void fn_80126DE8(void *context, void *entry) {
}

INCLUDE_ASM(fn_80126DEC)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80126DEC.s"
}

INCLUDE_ASM(fn_80126EA4)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80126EA4.s"
}

INCLUDE_ASM(fn_8012702C)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_8012702C.s"
}

INCLUDE_ASM(fn_80127150)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80127150.s"
}

INCLUDE_ASM(fn_80127278)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80127278.s"
}

INCLUDE_ASM(fn_8012733C)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_8012733C.s"
}

INCLUDE_ASM(fn_80127874)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80127874.s"
}

INCLUDE_ASM(fn_80127B5C)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80127B5C.s"
}

INCLUDE_ASM(fn_80127C14)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80127C14.s"
}

INCLUDE_ASM(fn_80128218)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80128218.s"
}

INCLUDE_ASM(fn_801282E4)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_801282E4.s"
}

INCLUDE_ASM(fn_801283A4)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_801283A4.s"
}

INCLUDE_ASM(fn_80128944)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80128944.s"
}

INCLUDE_ASM(fn_80128D38)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80128D38.s"
}

INCLUDE_ASM(fn_80128DEC)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80128DEC.s"
}

extern void *fn_8012658C(unsigned int handle);

void fn_80128F6C(void *context)
{
    unsigned int handle = *(unsigned int *)((char *)context + 0x10);
    void *entry;
    void *state;

    if (handle != 0) {
        entry = fn_8012658C(handle);
        if (entry != 0) {
            state = *(void **)((char *)entry + 0x14);
            if (state != 0)
                *(void **)((char *)context + 0x754) = state;
        }
    }
}

INCLUDE_ASM(fn_80128FBC)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80128FBC.s"
}

INCLUDE_ASM(fn_8012927C)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_8012927C.s"
}

INCLUDE_ASM(fn_80129384)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80129384.s"
}

INCLUDE_ASM(fn_80129468)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80129468.s"
}

INCLUDE_ASM(fn_80129504)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80129504.s"
}

INCLUDE_ASM(fn_80129678)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_80129678.s"
}

INCLUDE_ASM(fn_8012975C)
{
#include "asm/nonmatchings/audio/sound_debugger_body/fn_8012975C.s"
}
