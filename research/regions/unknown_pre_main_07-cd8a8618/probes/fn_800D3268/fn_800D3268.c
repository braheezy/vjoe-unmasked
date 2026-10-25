#include "fn_800D3268.h"
void fn_800D3268(DrawNode* node,void (*draw)(void*),int depth,u32 flags) {
 DrawNode* head;
 if(depth<0) return;
 if(depth>0x415) depth=0x415;
 head=(DrawNode*)(lbl_803381B0+0x4e1ec)+depth;
 node->draw=draw;
 node->object=node;
 node->next=head->next;
 node->flags=flags;
 head->next=node;
}
