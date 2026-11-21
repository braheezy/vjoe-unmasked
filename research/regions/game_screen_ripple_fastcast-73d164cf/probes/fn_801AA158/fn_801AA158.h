/* Reconstructed prefixes, not recovered original type names. The callback
 * dispatcher supplies indices 0..25; active/previous each contain one word.
 * Addresses/offsets are verified from the original instructions and resetter. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Vector { float x,y,z; } Vector;
typedef struct RippleState {
    u32 flags;
    Vector origin;
    u8 pad10[0xC4-0x10];
    u8 *texture;
    u8 padC8[4];
    u8 width;
    u8 padCD[0x21A0-0xCD];
    u8 texture_storage[64 * 64 * 2];
    u8 pad41A0[0x8000];
    float grid0[4096];
    float grid1[4096];
    u8 pad141A0[0x4000];
    float *current;
} RippleState;
typedef struct ActorPrefix {
    u8 pad0[0x60]; Vector position;
    u8 pad6C[0x84-0x6C]; u8 *model;
} ActorPrefix;
extern RippleState *lbl_80338248;
extern u8 *lbl_803381B0;
extern ActorPrefix lbl_802C6280;
extern void fn_8019D768(float *, float *);
extern void fn_8019D8A4(float *);
extern float func_801B5D1C(float);

typedef struct EffectContext {
    u8 padA9C[0xA9C]; u32 active[1],previous[1];
} EffectContext;
extern const float lbl_8020DDA0[];
