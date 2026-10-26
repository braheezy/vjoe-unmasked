#include "fn_8010F73C.h"
void fn_8010F73C(Player *p,int a,int b) {
 if (p->kind==4) return;
 if(a==10 || a==18) a=0;
 else if(a==11 || a==19) a=1;
 else if(a==12 || a==20) a=2;
 if(b==7 || b==15) b=0;
 else if(b==8 || b==16) b=1;
 else if(b==9 || b==17) b=2;
 p->bits[0] &= ~0x01f80000u;
 p->bits[0] &= ~0x0001f800u;
 { u32 *bits; u32 index,old,mask,high;
 if(p->mode) { b+=7; bits=p->bits; index=((u32)b>>5)*4; old=*(u32*)((u8*)bits+index); high=0x80000000u; mask=high>>(b&31); a+=10; }
 else { b+=15; bits=p->bits; index=((u32)b>>5)*4; old=*(u32*)((u8*)bits+index); high=0x80000000u; mask=high>>(b&31); a+=18; }
 *(u32*)((u8*)bits+index)=old|mask;
 bits[(u32)a>>5] |= high >> (a&31);
 }
 if(p->kind==6 && p->mode) p->bits[0] |= 0x01200000;
}
