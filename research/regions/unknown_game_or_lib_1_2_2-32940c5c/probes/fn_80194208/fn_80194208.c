#include "fn_80194208.h"
void fn_80194208(Actor *actor, float distance, float angle) {
 Vec input;
 Vec output;
 Mtx matrix;
 Vec angles;
 input.x=0.0f; input.y=0.0f; input.z=distance;
 output.x=0.0f; output.y=angle; output.z=0.0f;
 angles=output;
 fn_800F89C4(matrix,&angles);
 fn_801C8A50(matrix,&input,&output);
 actor->displacement.x+=output.x;
 actor->displacement.y+=output.y;
 actor->displacement.z+=output.z;
}
