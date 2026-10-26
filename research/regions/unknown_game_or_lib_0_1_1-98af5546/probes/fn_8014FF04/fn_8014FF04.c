#include "fn_8014FF04.h"
void fn_8014FF04(Event *event) {
    Actor *actor=event->actor;
    Effect *effect;
    fn_8009F3C4(-1,0x162007,0xbd,0,0xff,0x202,0.0f,actor->x,actor->y,actor->z,actor->kind831,actor->kind794);
    effect=fn_800C503C(0x128,1,actor->node,0xd);
    if(effect) {
        effect->flags10c=0x1040100;
        effect->value98=1.5f;
        effect->value5c=0.5f;
        effect->value9c=0.04f;
        effect->counter=50;
    }
    effect=fn_800C503C(0x128,1,actor->node,0xd);
    if(effect) {
        effect->flags10c=0x1040100;
        effect->value98=1.5f;
        effect->flags |= 4;
        effect->value5c=-0.5f;
        effect->value9c=0.04f;
        effect->counter=50;
    }
    effect=fn_800C503C(0x128,1,actor->node,0x10);
    if(effect) {
        effect->flags10c=0x1040100;
        effect->value98=1.5f;
        effect->value5c=0.5f;
        effect->value9c=0.04f;
        effect->counter=50;
    }
    effect=fn_800C503C(0x128,1,actor->node,0x10);
    if(effect) {
        effect->flags10c=0x1040100;
        effect->value98=1.5f;
        effect->flags |= 4;
        effect->value5c=-0.5f;
        effect->value9c=0.04f;
        effect->counter=50;
    }
}
