#include "fn_800DFDBC.h"
float fn_800DFDBC(int index) {
 Contact* pool;
 short count;
 Vec result;
 Contact* c;
 float height;
 fn_800DDBAC(7,0,&pool,&count);
 c=&pool[index];
 if(c->flags&1) {
  fn_801C8A50(c->matrix,&c->local,&result);
  result.y+=c->extent.y;
  height=result.y;
 } else height=0.0f;
 return height;
}
