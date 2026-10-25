#include "include_asm.h"

INCLUDE_ASM(fn_8017B1BC)
{
#include "asm/nonmatchings/game/stage_scene_events_f8_103/fn_8017B1BC.s"
}

INCLUDE_ASM(fn_8017D8EC)
{
#include "asm/nonmatchings/game/stage_scene_events_f8_103/fn_8017D8EC.s"
}

INCLUDE_ASM(fn_8017D9D0)
{
#include "asm/nonmatchings/game/stage_scene_events_f8_103/fn_8017D9D0.s"
}

typedef struct SceneEventVector {
    float x, y, z;
} SceneEventVector;

typedef struct SceneEventObject {
    unsigned char pad0[0x7AC];
    SceneEventVector first;
    unsigned char pad7B8[0xC];
    SceneEventVector second;
    unsigned char pad7D0[0x208];
    float value;
} SceneEventObject;

void fn_8017DF54(SceneEventObject *object, const SceneEventVector *first,
                 const SceneEventVector *second, float value)
{
    object->value = value;
    object->first = *first;
    object->second = *second;
}

INCLUDE_ASM(fn_8017DF94)
{
#include "asm/nonmatchings/game/stage_scene_events_f8_103/fn_8017DF94.s"
}

INCLUDE_ASM(fn_8017E0C8)
{
#include "asm/nonmatchings/game/stage_scene_events_f8_103/fn_8017E0C8.s"
}

INCLUDE_ASM(fn_8017E564)
{
#include "asm/nonmatchings/game/stage_scene_events_f8_103/fn_8017E564.s"
}

INCLUDE_ASM(fn_8017E720)
{
#include "asm/nonmatchings/game/stage_scene_events_f8_103/fn_8017E720.s"
}

INCLUDE_ASM(fn_8017E7F8)
{
#include "asm/nonmatchings/game/stage_scene_events_f8_103/fn_8017E7F8.s"
}

INCLUDE_ASM(fn_8017E9D4)
{
#include "asm/nonmatchings/game/stage_scene_events_f8_103/fn_8017E9D4.s"
}

INCLUDE_ASM(fn_8017F0F8)
{
#include "asm/nonmatchings/game/stage_scene_events_f8_103/fn_8017F0F8.s"
}

INCLUDE_ASM(fn_8017F504)
{
#include "asm/nonmatchings/game/stage_scene_events_f8_103/fn_8017F504.s"
}

INCLUDE_ASM(fn_8017FBA4)
{
#include "asm/nonmatchings/game/stage_scene_events_f8_103/fn_8017FBA4.s"
}

INCLUDE_ASM(fn_8017FE10)
{
#include "asm/nonmatchings/game/stage_scene_events_f8_103/fn_8017FE10.s"
}

INCLUDE_ASM(fn_8017FE64)
{
#include "asm/nonmatchings/game/stage_scene_events_f8_103/fn_8017FE64.s"
}
