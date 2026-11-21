#include "include_asm.h"

extern unsigned char *lbl_803381B0;

extern unsigned char lbl_802C6280[];

extern unsigned int lbl_8026E958[];

extern const int lbl_8020D06C[10];

extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);

extern void fn_8009F65C(int);

extern void fn_8018A344(int, int);

extern void fn_8009FEC0(int, int, unsigned int);

extern void fn_800A0094(int, unsigned int);

extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);

extern void fn_8018A634(void *, int);

extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);

extern void fn_801C85D8(float *, char, float);

extern void fn_801C8A50(float *, float *, float *);

extern void fn_800050EC(int, int, int);

extern void fn_80005078(float, float, float, float, float, float);

extern void fn_80004FF8(float, float, float, float, float, float);

extern int fn_80129E1C(void *, int, int);

extern void fn_8018F4B8(int, void *, float, float, unsigned int, float);

extern void *fn_800C513C(int, int, float *);

extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);

extern int fn_80005378(int, int, float);

extern void fn_80096E88(void *, int);

extern void fn_8012A1C0(int);

extern int fn_8012A200(int);

extern int fn_8012A4FC(int, int);

extern void fn_8018AA64(void *, int);

extern void fn_800FE8D8(void *, int, int, int, int);

extern void fn_8019D768(float *, float *);

extern void fn_800FE8C0(void *, int, int);

extern void fn_8018AB50(void *, int, float, float, float);

extern void fn_8012A78C(int *);

extern void fn_8012A548(int, int);

extern int fn_8012A584(int, int);

extern void fn_8018A744(void *, int);

int fn_8018F740(void *object, int arg_flag, int arg_value, int arg_mode, float height, float depth, float angle)
{
#define U(p,o) (*(unsigned int *)((p)+(o)))
#define F(p,o) (*(float *)((p)+(o)))
#define S(p,o) (*(short *)((p)+(o)))
#define P(p,o) (*(unsigned char **)((p)+(o)))
#define STAGE (U(lbl_803381B0,0xc8c)&0xffff0000U)
#define ID (*(signed char *)(lbl_803381B0+0xc8c))
#define TIMER F(actor,0xa4)
#define STATE actor[0x92]
    /* Preserve the incoming integer values in the original callee-save registers. */
    register int flag asm("r27") = arg_flag;
    register int value asm("r23") = arg_value;
    register int mode asm("r21") = arg_mode;

    typedef struct { float x, y, z; } Vector;
    unsigned char *actor = object;
    unsigned char *first = P(actor,0xd8);
    unsigned char *second = P(actor,0xdc);
    unsigned char *player = lbl_802C6280;
    unsigned char *context = lbl_803381B0+0xdf20;
    float pos[4], eye[4], rot[4], offset[4], matrix[12];
    int ids[10];
    Vector copy;
    float scale, extra;
    register int variant asm("r25");
    __builtin_memcpy(ids,lbl_8020D06C,sizeof(ids));
    if (STAGE==0x1000000) scale=0.25f;
    else scale=1.0f;
    if (STAGE==0x4000000) extra=0.0f;
    else extra=500.0f;
    variant=STAGE==0x1000000;
    if (STAGE==0x1010000) variant=2;
    if (STAGE==0x2010000) variant=2;
    if (STAGE==0x4000000) variant=3;
    if (STAGE==0x6030000) variant=4;
    if (STATE>=2 && STATE<100 && (lbl_8026E958[0]&0x10)) {
        fn_800E28FC(0x14000000,255,0,20,0);
        STATE=100;
    }
    switch (STATE) {
    case 0:
        fn_8009F65C(1);
        U(lbl_803381B0,0xa70)|=0x1000000;
        S(actor,0x9c)=0;
        TIMER=0.0f;
        STATE++;
        break;
    case 1:
        fn_8018A344(3,3);
        U(lbl_803381B0,0xa80)|=0xc0000;
        fn_8009FEC0(0x89,3,6);
        fn_8009FEC0(0xbe,4,6);
        fn_8009FEC0(0x14,3,6);
        if (STAGE==0x1000000) fn_8009FEC0(0xc6,4,6);
        if (STAGE==0x4000000) fn_8009FEC0(0xd8,4,6);
        if (STAGE==0) fn_8009FEC0(0x43,3,6);
        if (STAGE==0x1010000) {
            fn_8009FEC0(0x86,3,4);
            fn_8009FEC0(0x21,4,6);
            fn_800A0094(0x22d,6);
            fn_800A0094(0x296,6);
        }
        if (STAGE==0x2010000) {
            fn_8009FEC0(0xa3,4,6);
            fn_8009FEC0(0xdf,4,6);
            fn_8009FEC0(0xe0,4,6);
            fn_8009FEC0(0xe1,4,6);
        }
        if (STAGE==0x6030000) {
            fn_8009FEC0(0xdc,3,4);
            fn_8009FEC0(0x86,3,4);
            fn_8009FEC0(0x20,4,6);
            fn_8009FEC0(0xa2,4,6);
            fn_8009FEC0(0x22,4,6);
            fn_800A0094(0x22d,6);
            fn_800A0094(0x296,6);
        }
        F(actor,0xb0)=height;
        pos[0]=0.0f;
        pos[1]=height+extra;
        pos[2]=depth;
        first=fn_8009F3C4(-1,0x6b747,0x89,0,0.0f,value,
                           pos[0],pos[1],pos[2],0x20202,255,0);
        P(actor,0xd8)=first;
        if (first) {
            S(first,0xa0)=mode;
            U(first,0xa14)|=0x400000;
            F(first,0x78)=scale;
            F(first,0x7c)=scale;
            F(first,0x80)=scale;
        }
        second=fn_8009F3C4(-1,0x6b747,0x14,variant,angle,value,
                            pos[0],pos[1],pos[2],0x110201,255,0);
        P(actor,0xdc)=second;
        fn_8018A634(second,1);
        U(second,0x8c)&=~6U;
        fn_800067D0(*(signed char *)(first+0x794),0x80000,pos,0,0,eye,rot,0);
        offset[0]=-223.15f;
        offset[1]=100.0f;
        offset[2]=-317.66f;
        fn_801C85D8(matrix,'y',rot[1]);
        fn_801C8A50(matrix,offset,offset);
        fn_800050EC(0,0,0);
        fn_80005078(eye[0],eye[1]+50.0f,eye[2],eye[0]+offset[0],
                    F(actor,0xb0)+offset[1],eye[2]+offset[2]);
        TIMER=0.0f;
        STATE++;
        break;
    case 2:
        fn_800050EC(0,0,1);
        fn_80005078(F(first,0x19c),F(first,0x1a0)+scale*50.0f,F(first,0x1a4),
                    F(lbl_803381B0,0x19e8),F(lbl_803381B0,0x19ec),F(lbl_803381B0,0x19f0));
        F(lbl_803381B0,0x1c00)=F(lbl_803381B0,0x1bfc)=0.2f;
        F(first,0x188)-=15.0f;
        if (F(first,0x188)<=F(actor,0xb0)) {
            F(first,0x188)=F(actor,0xb0);
            fn_80129E1C(first,5,0);
            if (STAGE!=0x6030000) {
                unsigned char *effect;
                pos[0]=F(first,0x19c)+scale*100.0f;
                pos[1]=F(first,0x1a0)+scale*50.0f;
                pos[2]=F(first,0x1a4);
                if (STAGE==0x2010000)
                    fn_8018F4B8(0,pos,30.0f,0.02f,248,30000.0f);
                else {
                    effect=fn_800C513C(0x128,0,pos);
                    if (effect) fn_800C52FC(effect, 0x8000, 240, 16, 0.96f, 1, scale*3.0f, 0.06f, 0.0f);
                }
                pos[0]=F(first,0x19c)-scale*100.0f;
                pos[1]=F(first,0x1a0)+scale*50.0f;
                pos[2]=F(first,0x1a4);
                if (STAGE==0x2010000)
                    fn_8018F4B8(0,pos,10.0f,0.02f,248,30000.0f);
                else {
                    effect=fn_800C513C(0x128,0,pos);
                    if (effect) fn_800C52FC(effect, 0x8000, 240, 16, 0.96f, 1, scale*3.0f, 0.06f, 0.0f);
                }
                pos[0]=F(first,0x19c);
                pos[1]=F(first,0x1a0)+scale*50.0f;
                pos[2]=F(first,0x1a4)+scale*100.0f;
                if (STAGE==0x2010000)
                    fn_8018F4B8(0,pos,50.0f,0.02f,248,30000.0f);
                else {
                    effect=fn_800C513C(0x128,0,pos);
                    if (effect) fn_800C52FC(effect, 0x8000, 240, 16, 0.96f, 1, scale*3.0f, 0.06f, 0.0f);
                }
                pos[0]=F(first,0x19c);
                pos[1]=F(first,0x1a0)+scale*50.0f;
                pos[2]=F(first,0x1a4)-scale*100.0f;
                if (STAGE==0x2010000)
                    fn_8018F4B8(0,pos,100.0f,0.02f,248,30000.0f);
                else {
                    effect=fn_800C513C(0x128,0,pos);
                    if (effect) fn_800C52FC(effect, 0x8000, 240, 8, 0.96f, 1, scale*3.0f, 0.06f, 0.0f);
                }
            }
            fn_80005378(2,20,5.0f);
            TIMER=0.0f;
            STATE++;
        }
        break;
    case 3:
        if (TIMER++>2.0f) {
            U(first,0xa14)|=0x54000000;
            S(actor,0xa2)=9;
            fn_800050EC(0,0,1);
            fn_80004FF8(F(first,0x19c),F(first,0x1a0)+scale*130.0f,F(first,0x1a4),
                        0.0f,F(first,0x214)+4.68f,280.0f);
            TIMER=0.0f;
            STATE++;
        }
        break;
    case 4:
        if (TIMER++>30.0f && (U(first,0x90)&0xffff0000)==0x1010000) {
            fn_80096E88(first,S(actor,0xa2));
            TIMER=0.0f;
            STATE++;
        }
        break;
    case 5:
        if (TIMER++>20.0f) {
            fn_80096E88(first,S(actor,0xa2));
            TIMER=0.0f;
            STATE++;
        }
        break;
    case 6:
        if (TIMER++>20.0f) {
            fn_80096E88(first,S(actor,0xa2));
            TIMER=0.0f;
            STATE++;
        }
        break;
    case 7:
        if (++TIMER>30.0f) {
            offset[0]=-560.0f;
            offset[1]=100.0f;
            offset[2]=0.0f;
            fn_801C85D8(matrix,'y',F(player,0x214));
            fn_801C8A50(matrix,offset,offset);
            fn_800050EC(0,0,1);
            fn_80005078(F(first,0x19c),F(first,0x1a0)+scale*150.0f,F(first,0x1a4),
                        F(first,0x19c)+offset[0],F(actor,0xb0)+offset[1]*scale,F(first,0x1a4)+offset[2]);
            fn_8012A1C0(0);
            TIMER=0.0f;
            STATE++;
        }
        break;
    case 8:
        if (TIMER++<30.0f) return 0;
        if (fn_8012A200(0)) {
            fn_8012A4FC(0,ids[ID]);
            F(second,0x184)=F(first,0x184);
            F(second,0x188)=F(first,0x188)+scale*200.0f;
            F(second,0x18c)=F(first,0x18c);
            F(second,0x2d4)=F(second,0x188);
            fn_8018AA64(second,0);
            fn_800FE8D8(second,1,9,4,0);
            U(second,0x8c)|=6;
            fn_80129E1C(second,0x35,0);
            U(context,0)|=1;
            copy=*(Vector *)(second+0x19c);
            fn_8019D768(&copy.x,(float *)(context+4));
            U(lbl_803381B0,0xa98)|=0x100;
            TIMER=0.0f;
            STATE++;
        }
        break;
    case 9:
        copy=*(Vector *)(second+0x19c);
        fn_8019D768(&copy.x,(float *)(context+4));
        fn_800050EC(0,0,1);
        fn_80005078(F(second,0x19c),F(second,0x1a0)+50.0f,F(second,0x1a4),
                    F(lbl_803381B0,0x1b00),F(lbl_803381B0,0x1b04),F(lbl_803381B0,0x1b08));
        F(lbl_803381B0,0x1c00)=F(lbl_803381B0,0x1bfc)=0.3f;
        if ((int)TIMER==30) fn_80129E1C(second,0x35,0);
        if (TIMER++>60.0f) STATE=200;
        break;
    case 100: {
        short i;
        unsigned char **children=(unsigned char **)(first+0x1060);
        fn_800FE8C0(first,1,0);
        fn_8018AB50(first,0,F(actor,0xb0),depth,0.0f);
        fn_8012A78C((int *)(first+0xb38));
        first[0x2bf]=0;
        U(first,0xa14)|=0x50000000;
        U(first,0xa14)&=~0x400000;
        U(first,0xa14)&=~0x8000000;
        U(first,0x8c)|=0x800000;
        for(i=0;i<=2;i++) {
            unsigned char *child=children[i];
            S(child,0xa0)=9;
            fn_800FE8C0(child,1,4);
        }
        fn_8012A548(0,ids[ID]);
        STATE++;
        break;
    }
    case 101:
        if (fn_8012A584(0,ids[ID])) {
            fn_8018AB50(second,1,F(actor,0xb0)+300.0f,depth-200.0f,3.1415927f);
            fn_8012A4FC(0,ids[ID]);
            STATE=200;
            TIMER=0.0f;
        }
        break;
    case 200: {
        int flag_copy = flag;
        if (flag_copy!=-1) {
            struct Flags { unsigned char pad[0xc5c]; unsigned int words[1]; };
            ((struct Flags *)lbl_803381B0)->words[flag_copy>>5]|=0x80000000U>>(flag_copy&31);
        }
        fn_8018A744(actor,0);
        return 1;
    }
    }
    return 0;

#undef U
#undef F
#undef S
#undef P
#undef STAGE
#undef ID
#undef TIMER
#undef STATE
}

int fn_80190690(void *object)
{
    typedef struct {
        unsigned char pad0[0x90];
        unsigned int state;
        unsigned char pad94[0xa14 - 0x94];
        unsigned int flags;
    } LinkedActor;
    typedef struct {
        unsigned char pad0[0x92];
        unsigned char substate;
        unsigned char pad93[0xa2 - 0x93];
        short marker;
        float timer;
        unsigned char padA8[0xd8 - 0xa8];
        LinkedActor *linked;
    } SequenceRecord;
    typedef struct {
        unsigned char pad0[0xaac];
        unsigned int flags;
    } SequenceContext;
    extern unsigned char *lbl_803381B0;
    extern void fn_80097028(void *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8009F7C4(int);
    extern void fn_80096E88(void *, int);
    SequenceRecord *actor = object;
    LinkedActor *linked = actor->linked;

    switch (actor->substate) {
    case 0:
        if (((SequenceContext *)lbl_803381B0)->flags & 0x03800000) {
            fn_80097028(linked);
            linked->flags |= 0x5c000000;
            fn_80129E1C(linked, 3, 0);
            do {
                register short marker asm("r11") = 10;
                actor->marker = marker;
            } while (0);
            if (((SequenceContext *)lbl_803381B0)->flags & 0x00800000)
                actor->marker = 12;
            ((SequenceContext *)lbl_803381B0)->flags &= ~0x03800000;
            actor->timer = 0.0f;
            actor->substate++;
            return 0;
        } else if (fn_8009F7C4(20)) {
            return 1;
        }
        break;
    case 1:
        if ((linked->state & 0xffff0000) == 0x01010000) {
            actor->timer = 0.0f;
            actor->substate++;
        }
        break;
    case 2:
        if (actor->timer++ > 30.0f) {
            fn_80096E88(linked, actor->marker);
            actor->timer = 0.0f;
            actor->substate++;
        }
        break;
    case 3:
        if (actor->timer++ > 20.0f) {
            fn_80096E88(linked, actor->marker);
            actor->timer = 0.0f;
            actor->substate++;
        }
        break;
    case 4:
        if (actor->timer++ > 20.0f) {
            fn_80096E88(linked, actor->marker);
            actor->timer = 0.0f;
            actor->substate++;
        }
        break;
    case 5:
        if ((linked->state & 0xffff0000) == 0x01000000) {
            actor->substate = 0;
            actor->timer = 0.0f;
        }
        break;
    }
    return 0;
}

int fn_801908C8(void *object, int mode)
{
    typedef struct {
        unsigned char pad0[0x790];
        unsigned int flags790;
        unsigned char pad794[0xa14 - 0x794];
        unsigned int flagsA14;
        unsigned char padA18[0x1060 - 0xa18];
        void *entries[3];
    } LinkedActor;
    typedef struct {
        unsigned char pad0[0x92];
        unsigned char substate;
        unsigned char pad93[0xa2 - 0x93];
        short marker;
        float timer;
        unsigned char padA8[0xd8 - 0xa8];
        LinkedActor *linked;
    } SequenceRecord;
    typedef struct {
        unsigned char pad0[0x52440];
        unsigned short sequence;
    } SequenceContext;
    extern unsigned char *lbl_803381B0;
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_800970B0(void *);
    extern void fn_800F6B54(void *, int);
    SequenceRecord *actor = object;
    LinkedActor *linked = actor->linked;

    switch (actor->substate) {
    case 0:
        fn_8012A1C0(0);
        goto advance;
    case 1:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, ((SequenceContext *)lbl_803381B0)->sequence);
advance:
            actor->timer = 0.0f;
            actor->substate++;
        }
        break;
    case 2:
        if (linked->flags790 & 0x40000) {
            linked->flags790 &= ~0x40000;
            actor->timer = 0.0f;
            actor->substate++;
        }
        break;
    case 3: {
        short i;
        fn_800970B0(linked);
        for (i = 0; i <= 2; i++)
            fn_800F6B54(linked->entries[i], mode);
        linked->flagsA14 = (linked->flagsA14 & ~0x10000000) | 0x45000000;
        actor->marker = -1;
        actor->substate++;
        return 1;
    }
    }
    return 0;
}
