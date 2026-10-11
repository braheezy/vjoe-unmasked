typedef unsigned int u32;
typedef struct CaptureState {
    char pad[0x4C];
    char capture[0x20];
} CaptureState;
extern CaptureState *lbl_80338248;
extern void fn_801A9BEC(int format, void *texture, void *buffer, int half);
extern void fn_8000A76C(u32 color);
extern void fn_801A94E0(void);
extern void fn_801A9614(int selector, u32 color, int a, int b, int c, int d);
extern void fn_801A9AE4(int x, int y, int w, int h, int s, int t, int u, int v);
extern void fn_800E2288(void);
