typedef unsigned char u8;
typedef struct Waypoint {u8 pad[0x14];u8 flag0,flag1;u8 tail[6];} Waypoint;
typedef struct Route {int flags;int count;Waypoint* points;int sample_count;void* samples;} Route;
extern u8* lbl_803381B0;
extern void fn_80006DD8(void*);
extern void* fn_800D8108(void);
extern void* lbl_8026E910[];
