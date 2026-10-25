typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Actor Actor;
typedef struct Event {
    u8 pad00[0x90];
    u8 state;
    u8 pad91[0x47];
    void *link0;
    void *link1;
} Event;
extern Actor lbl_802C6280;
extern int fn_8018ADAC(Event *, int);
extern int fn_80188E78(Event *, int);
extern int fn_8018AF60(Event *, int);
extern void fn_8019C7CC(void *);
extern void fn_801894D8(int);
extern void fn_8018AB50(Actor *, int, float, float, float);
extern void fn_8018A744(Event *, int);
extern void fn_8019CF9C(Event *);
