#include "fn_800C3294.h"
void fn_800C3294(int a,int b,u8* text) {
    int index=*lbl_8026468D*128;
    u8* pool=lbl_80338184;
    u8* output=0;
    int remaining=128;
    do {
        if(!lbl_80264710[index]) {
            output=pool;
            lbl_80264710[index]=output;
            break;
        }
        index++;
    } while(--remaining);
    if(output) {
        output[0]=lbl_80263680.x;
        output[1]=lbl_80263680.x>>8;
        output[2]=lbl_80263680.y;
        output[3]=lbl_80263680.y>>8;
        output[4]=lbl_80263680.color;
        output[5]=a;
        output[6]=b;
        output+=7;
        while(*text) *output++=*text++;
        *output=0;
        lbl_80338184=output+1;
    }
}
