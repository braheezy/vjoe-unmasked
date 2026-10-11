#include "fn_801A5A08.h"
void fn_801A5A08(Joint *actor) {
    Joint *joint = actor->next;
    while (joint) {
        if (!(joint->flags & 2)) {
            fn_801C83C4(joint->parent->world, joint->local, joint->world);
            joint->world_position.x = joint->world[0][3];
            joint->world_position.y = joint->world[1][3];
            joint->world_position.z = joint->world[2][3];
        }
        joint = joint->next;
    }
}
