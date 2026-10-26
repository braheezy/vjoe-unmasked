#include "fn_80161938.h"
void fn_80161938(void *event) {
    Actor *actor = fn_8009F844(0xb7);
    if (!actor) {
        actor = fn_8009F3C4(-1,0x6b707,0xb7,0,255,0x202,255,0,0.0f,250.0f,-400.0f,10149.0f);
        if (actor) {
            actor->flagsa14 |= 0x20000000;
            actor->field9f0 = -300.0f;
        }
    } else {
        actor->x -= 4.0f;
        if (actor->x <= 0.0f) actor->x = 0.0f;
    }
}
