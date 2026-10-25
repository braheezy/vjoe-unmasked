#include "fn_800C53F8.h"
void fn_800C53F8(void* actor) {
    void** link=(void**)((u8*)actor+0x934);
    int i=16;
    do {
        if(*link) {F(*link,0xc4)=0.95f; *link=0;}
        link++;
    }while(--i);
}
