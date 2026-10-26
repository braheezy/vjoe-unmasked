#include "fn_800FE664.h"
void fn_800FE664(void *actor,u8 *row) {
 u8 cue=row[5];
 if(cue!=255) fn_80129E1C(actor,cue,0);
 cue=row[7];
 if(cue!=255) fn_80129E1C(actor,cue,0);
 fn_800E348C(actor,row[2],0,16,row[3]);
}
