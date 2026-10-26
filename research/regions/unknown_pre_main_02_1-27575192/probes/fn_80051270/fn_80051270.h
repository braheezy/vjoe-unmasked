typedef struct Actor Actor;
typedef struct Effect { unsigned char pad[0x98]; float value98; } Effect;
struct Actor {
    unsigned char pad0000[0x60];
    float x; /* +0x60 */
    float y; /* +0x64 */
    float z; /* +0x68 */
    float pitch; /* +0x6C */
    float heading; /* +0x70 */
    float roll; /* +0x74 */
    float sx; /* +0x78 */
    float sy; /* +0x7C */
    float sz; /* +0x80 */
    void * model; /* +0x84 */
    unsigned char pad0088[0x4];
    unsigned int flags; /* +0x8C */
    unsigned char major; /* +0x90 */
    unsigned char action; /* +0x91 */
    unsigned char stage; /* +0x92 */
    unsigned char variant; /* +0x93 */
    unsigned char kind; /* +0x94 */
    unsigned char subtype; /* +0x95 */
    unsigned char pad0096[0x2];
    unsigned short params; /* +0x98 */
    unsigned char selector; /* +0x9A */
    unsigned char pad009b; unsigned short toggle; unsigned char pad009e[0x6];
    float timer; /* +0xA4 */
    unsigned char pad00a8[0xd4];
    unsigned int flags17c; /* +0x17C */
    unsigned char pad0180[0xd0];
    Actor * parent; /* +0x250 */
    unsigned char pad0254[0x80];
    float floor; /* +0x2D4 */
    unsigned char pad02d8[0x4d0];
    unsigned int flags7a8; /* +0x7A8 */
    unsigned char pad07ac[0x10];
    float vy; /* +0x7BC */
    float vx; /* +0x7C0 */
    unsigned char pad07c4[0x1c]; float count7e0; unsigned char pad07e4[3];
    unsigned char airborne; /* +0x7E7 */
    unsigned int motionFlags; /* +0x7E8 */
    float velocityY; /* +0x7EC */
    float speed; /* +0x7F0 */
    unsigned char pad07f4[0xc];
    void * link800; /* +0x800 */
    unsigned char pad0804[0x2c];
    unsigned char timer8; /* +0x830 */
    unsigned char pad0831[0x3];
    Effect * attached; /* +0x834 */
    unsigned char pad0838[0x17c];
    short mode; /* +0x9B4 */
    unsigned short bits9b6; /* +0x9B6 */
    unsigned char pad09b8[0x1c];
    float value9d4; /* +0x9D4 */
    unsigned char pad09d8[0x4];
    float value9dc; /* +0x9DC */
    unsigned char pad09e0[0x661];
    unsigned char mode1041; /* +0x1041 */
    unsigned char mode1042; /* +0x1042 */
    unsigned char pad1043[0xd];
    short count1050; /* +0x1050 */
};
typedef struct Context { unsigned char pad[0xAA4]; unsigned int input; unsigned char tail[0x52484-0xAA8]; float frame; } Context;
extern Context *lbl_803381B0;
extern void fn_800FE8C0(Actor *, int, int);
extern void fn_800FE8D8(Actor *, int, int, int, int);
extern int fn_800E348C(Actor *, int, int, int, int);
extern int fn_800E36CC(Actor *);
extern void fn_800FE808(Actor *, float, float);
extern Actor lbl_802C6280;
extern float fn_800E90A4(const float *, const float *);
extern void fn_8004D6F4(Actor *,int,int);
