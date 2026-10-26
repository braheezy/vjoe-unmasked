#include "fn_800FD5D8.h"
void fn_800FD5D8(PlayerHistory *player) {
 int i;
 player->history[0].anim=player->anim;
 player->history[0].x=player->x;
 player->history[0].y=player->y;
 player->history[0].z=player->z;
 player->history[0].facing=player->facing;
 for(i=1;i<60;i++) i[player->history]=player->history[0];
}
