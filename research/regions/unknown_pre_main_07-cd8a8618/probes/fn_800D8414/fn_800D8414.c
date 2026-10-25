#include "fn_800D8414.h"
void fn_800D8414(CueState* state,int count) {
 int i;
 for(i=0;i<count;i++) {
  if(state->countdown<=0) {
   state->countdown=state->cursor->duration;
   if(state->countdown) state->cursor++;
   else state->flags=0;
  }
  state->countdown--;
 }
}
