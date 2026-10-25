typedef struct Vec3 { float x,y,z; } Vec3;
typedef struct Effect {
    unsigned char pad00[0x5c]; float motion;
    unsigned char pad60[0x70]; unsigned int flags;
} Effect;
extern Effect *fn_800C513C(int, int, Vec3 *);
extern void fn_800C52FC(Effect *, int, int, int, int, float, float, float, float);
extern unsigned int fn_8019D630(void);
