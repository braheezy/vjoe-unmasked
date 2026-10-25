"""Create standalone ordinary-C compiler probes inside the assigned scratch unit."""
from pathlib import Path

ROOT=Path(__file__).resolve().parents[3]
OUT=ROOT/'scratch/unknown/pre_main_05_2'
OUT.mkdir(parents=True,exist_ok=True)
HEADER='''typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
#define B(p,o) (*(u8*)((u8*)(p)+(o)))
#define H(p,o) (*(u16*)((u8*)(p)+(o)))
#define S(p,o) (*(s16*)((u8*)(p)+(o)))
#define U(p,o) (*(u32*)((u8*)(p)+(o)))
#define I(p,o) (*(int*)((u8*)(p)+(o)))
#define F(p,o) (*(float*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
extern u8* lbl_803381B0;
extern void fn_800FE8C0(void*,int,int);
'''

PROBES={
'fn_800B3608':('''extern void fn_8019CAC0(void*);
''','''void fn_800B3608(void* actor) {
    unsigned int i;
    void** links=(void**)((u8*)actor+0x8b4);
    for(i=0;i<32;i++,links++) {
        if(*links) { fn_8019CAC0(*links); *links=0; }
    }
    B(actor,0x1041)=0;
    H(actor,0x1050)=0;
    B(actor,0x830)=0;
}
'''),
'fn_800B58B0':('','''void fn_800B58B0(void) {
    void* actor=P(lbl_803381B0,0xc78);
    while(actor) {
        if(B(actor,0x94)==0xa2 && (U(actor,0x8c)&1)) U(actor,0x7a8)|=0x80000000;
        actor=P(actor,0x784);
    }
}
'''),
'fn_800B5BF0':('''extern void (*lbl_8021E6B4[])(void*);
extern void fn_800A28EC(void*,int);
extern void fn_800A402C(void*);
''','''void fn_800B5BF0(void* actor) {
    if(H(lbl_803381B0,0x52430)==0) B(actor,0x15b)=0;
    if(B(actor,0x15b)==0) {
        if(!(U(lbl_803381B0,0xa80)&0x2000)) lbl_8021E6B4[B(actor,0x90)](actor);
        else B(actor,0x830)=0;
    } else if(B(actor,0x15b)==2) fn_800A28EC(actor,0);
    if(I(actor,0x7a8)<0) fn_800A402C(actor);
}
'''),
'fn_800B6010':('''extern void fn_800A270C(void*,int);
''','''void fn_800B6010(void* actor) {
    if(S(actor,0x6ea)) {
        fn_800A270C(actor,100);
        if(S(actor,0xfac)<=0) fn_800FE8C0(actor,3,0);
    }
}
'''),
'fn_800B7880':('','''void fn_800B7880(void* actor) {
    u8* contact=(u8*)actor+0x5e8;
    if(S(contact,0x102)) {
        u32 flags=U(P(contact,0xc0),0x38);
        if(flags&0x880) fn_800FE8C0(actor,2,7);
        else if(flags&0x40) fn_800FE8C0(actor,2,6);
        else if(flags&0x10) fn_800FE8C0(actor,2,5);
        else fn_800FE8C0(actor,2,4);
    }
}
'''),
'fn_800BAE20':('''extern float lbl_80338178;
extern void (*lbl_8021EF7C[])(void*);
extern void fn_800A28EC(void*,int);
extern void fn_800A402C(void*);
extern void fn_800A3EB0(void*);
extern void fn_800DD4C4(void*);
''','''void fn_800BAE20(void* actor) {
    lbl_80338178=F(lbl_803381B0,0x52484);
    if(H(lbl_803381B0,0x52430)==0) B(actor,0x15b)=0;
    if(B(actor,0x15b)==0) lbl_8021EF7C[B(actor,0x90)](actor);
    else if(B(actor,0x15b)==2) fn_800A28EC(actor,0);
    if(I(actor,0x7a8)<0) fn_800A402C(actor);
    else { fn_800A3EB0(actor); fn_800DD4C4(actor); }
}
'''),
'fn_800BBE50':('','''void fn_800BBE50(void* actor) {
    U(actor,0x8c)&=~0x700;
    U(actor,0x7a8)|=0x20;
    H(actor,0xfac)=1;
    U(actor,0x2c4)|=0x40000;
    if(B(actor,0x95)==0) fn_800FE8C0(actor,1,0);
    else fn_800FE8C0(actor,1,2);
}
'''),
'fn_800BD89C':('''extern void (*lbl_8021F20C[])(void*);
extern void fn_800054D8(void);
extern void fn_8019C5C0(void*);
extern void fn_8019CBF4(void*);
extern void fn_800A402C(void*);
''','''void fn_800BD89C(void* actor) {
    s16 i;
    lbl_8021F20C[B(actor,0x90)](actor);
    if(I(actor,0x7a8)<0) {
        fn_800054D8();
        for(i=0;i<S(actor,0x9ba);i++) fn_8019C5C0(P(actor,0x1060+i*4));
        for(i=0;i<S(actor,0x9b6);i++) {
            void* child=P(actor,0x1060+(S(actor,0x9ba)+i)*4);
            if(child) {
                void* geometry=P(child,0x78c);
                fn_8019CBF4(P(geometry,0));
                fn_8019CBF4(P(geometry,4));
                fn_800A402C(P(actor,0x1060+(S(actor,0x9ba)+i)*4));
            }
        }
        fn_800A402C(actor);
    }
}
'''),
'fn_800BEC4C':('''extern void (*lbl_8021F21C[])(void*);
extern void fn_801A8DA8(void*);
extern void fn_8019C5C0(void*);
''','''void fn_800BEC4C(void* actor) {
    lbl_8021F21C[B(actor,0x90)](actor);
    if(I(actor,0x7a8)<0) { fn_801A8DA8(actor); fn_8019C5C0(actor); }
}
'''),
'fn_800BF258':('''extern void (*lbl_8021F264[])(void*);
extern u8 lbl_8021F294[],lbl_8021F2CC[],lbl_8021F304[],lbl_8021F33C[],lbl_8021F374[],lbl_8021F3AC[];
extern void fn_800A28EC(void*,int);
extern void fn_800A402C(void*);
extern void fn_800DD9A0(void*,void*);
extern void fn_800DD4C4(void*);
''','''void fn_800BF258(void* actor) {
    if(H(lbl_803381B0,0x52430)==0) B(actor,0x15b)=0;
    if(B(actor,0x15b)==0) {
        if(!(U(lbl_803381B0,0xa80)&0x2000)) lbl_8021F264[B(actor,0x90)](actor);
        else B(actor,0x830)=0;
    } else if(B(actor,0x15b)==2) fn_800A28EC(actor,0);
    if(I(actor,0x7a8)<0) fn_800A402C(actor);
    else {
        if(!(U(actor,0x7a8)&0x10)) {
            fn_800DD9A0(actor,lbl_8021F294);fn_800DD9A0(actor,lbl_8021F2CC);
            fn_800DD9A0(actor,lbl_8021F304);fn_800DD9A0(actor,lbl_8021F33C);
            fn_800DD9A0(actor,lbl_8021F374);fn_800DD9A0(actor,lbl_8021F3AC);
        }
        fn_800DD4C4(actor);
    }
}
''')
}

for n,(h,c) in PROBES.items():
    for suffix,body in [('.h',HEADER+h),('.c',f'#include "{n}.h"\n'+c)]:
        path=OUT/(n+suffix)
        if path.exists(): raise SystemExit(f'preserve existing probe: {path}')
        path.write_text(body)
    (OUT/(n+'.notes.md')).write_text(f'# {n}: region compiler probe\n\nStandalone ordinary C reconstructed from original linked assembly; measured offsets only. ProDG 3.9.3 -c -O3, no promotion. See research/regions/unknown_pre_main_05_2-3e54a2f9/report.md. Fresh comparison required; do not treat initial candidate as exact.\n')
