typedef unsigned short u16;
typedef struct StreamRecord {
    u16 flags;
    unsigned char reserved02[0x44];
    short volume;
    short field48, field4a;
    short fade_step, fade_target;
    short step50, target52;
} StreamRecord;
extern void fn_801249BC(StreamRecord *);
extern void fn_801248F8(StreamRecord *, int, int);
