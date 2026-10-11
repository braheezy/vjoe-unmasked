#include "fn_80080DB4.h"

void fn_80080DB4(Actor* actor, int joint, Vec* position) {
    Effect* effect=fn_800C503C(0x128,1,actor->model,joint);
    if(effect) {
        effect->flags=0x1040100;
        effect->position.x=position->x;
        effect->position.z=position->z;
        effect->field98=1.2f;
        effect->field5c=1.7f;
        effect->field9c=0.05f;
    }
}
