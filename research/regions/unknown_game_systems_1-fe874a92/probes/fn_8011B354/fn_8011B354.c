#include "fn_8011B354.h"
void fn_8011B354(Widget **list,float scale) {
 int i;
 for(i=0;i<15;i++) { float s=scale; Widget *w=*list++; if(w) { if(w->resource==0x34c) s*=1.5f; w->scale=s; } }
}
