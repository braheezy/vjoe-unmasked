#include "include_asm.h"

extern void fn_800034A4(void);
extern void fn_80003568(void);

void fn_80003480(void)
{
    fn_800034A4();
    fn_80003568();
}

extern unsigned char *lbl_803381B0;

void fn_800034A4(void)
{
    unsigned char *state = lbl_803381B0;
    *(float *)(state + 0x1af4) = 0.0f;
    *(float *)(state + 0x1af8) = 200.0f;
    *(float *)(state + 0x1afc) = 0.0f;
    *(float *)(state + 0x1b00) = 0.0f;
    *(float *)(state + 0x1b04) = 200.0f;
    *(float *)(state + 0x1b08) = 0.0f;
    *(float *)(state + 0x1b0c) = 0.1483529955148697f;
    *(float *)(state + 0x1b10) = 4.71238899230957f;
    *(float *)(state + 0x1b14) = 0.0f;
    *(float *)(state + 0x1b18) = 0.0f;
    *(float *)(state + 0x1b1c) = 0.0f;
    *(float *)(state + 0x1b20) = 0.0f;
    *(float *)(state + 0x1b24) = 560.0f;
    *(float *)(state + 0x1b28) = 50.0f;
    *(float *)(state + 0x1b2c) = 209.99998474121094f;
    *(float *)(state + 0x1b30) = 110.0f;
    *(int *)(state + 0x1bf0) = 0;
    *(float *)(state + 0x1c68) = 1.0f;
    *(float *)(state + 0x1bfc) = 1.0f;
    *(float *)(state + 0x1c00) = 1.0f;
    *(unsigned int *)(state + 0xa78) &= ~0x08000000u;
    *(unsigned int *)(state + 0xa78) &= ~0x02000000u;
}

extern unsigned char *lbl_803381B0;

void fn_80003568(void)
{
    unsigned char *state = lbl_803381B0;
    *(unsigned int *)(state + 0xa78) &= ~0x00800000u;
    *(float *)(state + 0x1ba4) = 0.0f;
    *(float *)(state + 0x1ba8) = 0.0f;
    *(float *)(state + 0x1bac) = 0.0f;
    *(float *)(state + 0x1bb0) = 0.0f;
    *(float *)(state + 0x1bb4) = 0.0f;
    *(float *)(state + 0x1bb8) = 0.0f;
    *(float *)(state + 0x1bbc) = 0.0f;
    *(float *)(state + 0x1bc0) = 0.0f;
    *(float *)(state + 0x1bc4) = 0.0f;
    *(float *)(state + 0x1bc8) = 0.0f;
    *(float *)(state + 0x1bcc) = 0.0f;
}

void fn_800035B0(void)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern void fn_80003FEC(void);

    unsigned char *state = lbl_803381B0;
    unsigned char *camera;

    state[0x1a10] = 3;
    camera = lbl_803381B0;
    *(unsigned char **)(state + 0x1dcc) = lbl_802C6280;
    *(float *)(camera + 0x1bd0) = 32000.0f;
    *(float *)(camera + 0x1bd4) = -32000.0f;
    fn_80003480();
    *(float *)(lbl_803381B0 + 0x1bd8) = *(float *)(lbl_802C6280 + 0x64);
    fn_800050EC(0, 2, 0);
    *(unsigned int *)(lbl_803381B0 + 0xa78) |= 0x01000000u;
    fn_80003FEC();
    *(unsigned int *)(lbl_803381B0 + 0xa78) &= ~0x01000000u;
    fn_800050EC(0, 3, 1);
}

void fn_8000365C(void *data)
{
    struct Control {
        int flags;
        int index;
        void *data;
        unsigned char mode;
        unsigned char padding[3];
    };
    extern void memset_like(void *, int, int, ...);
    unsigned char *state = lbl_803381B0;
    struct Control *control = (struct Control *)(state + 0x1ca0);

    memset_like(control, 0, 0x10);
    ((struct Control *)(state + 0x1ca0))->flags = 3;
    control->data = data;
    control->mode = control->index = 0;
}

extern unsigned char *lbl_803381B0;

void fn_800036B8(int mode, float value)
{
    unsigned char *state;
    lbl_803381B0[0x1cac] = mode;
    state = lbl_803381B0;
    *(float *)(state + 0x1bfc) = value;
    *(float *)(state + 0x1c00) = value;
    *(unsigned int *)(state + 0xa78) &= ~0x08000000u;
}

extern unsigned char *lbl_803381B0;

void fn_800036DC(int index)
{
    *(int *)(lbl_803381B0 + 0x1ca4) = index;
}

void fn_800036E8(void)
{
    typedef struct Vector { float x, y, z; } Vector;
    typedef struct CameraFrame { Vector target, eye; float angle, field; } CameraFrame;
    typedef struct Clip { int count; unsigned char pad[12]; } Clip;
    typedef struct Sequence { unsigned int flags; int cursor; Clip *clip; unsigned char mode; unsigned char pad[3]; } Sequence;
    typedef struct Context { unsigned char pad[0x1b20]; float angle; unsigned char pad2[4]; float field; unsigned char pad3[0x1ca0 - 0x1b2c]; Sequence sequence; } Context;
    extern void fn_80005078(float, float, float, float, float, float);
    extern void fn_800050EC(int, int, int);
    Context *context = (Context *)lbl_803381B0;
    Sequence *sequence = &context->sequence;
    if ((sequence->flags & 3) == 3) {
        int offset = sequence->cursor * 0x20 + 0x10;
        Clip *clip = sequence->clip;
        CameraFrame *frame;
        fn_800050EC(0, 0, sequence->mode);
        frame = (CameraFrame *)((unsigned char *)clip + offset);
        fn_80005078(frame->eye.x, frame->eye.y, frame->eye.z,
                     frame->target.x, frame->target.y, frame->target.z);
        ((Context *)lbl_803381B0)->angle = -(frame->angle * 3.1415927f / 180.0f);
        ((Context *)lbl_803381B0)->field = frame->field;
        sequence->cursor++;
        if (sequence->cursor >= clip->count)
            context->sequence.flags = 0;
    }
}

int fn_800037B4(void)
{
    return *(unsigned int *)(lbl_803381B0 + 0x1CA0) == 0;
}

extern unsigned char *lbl_803381B0;

void fn_800037C8(void)
{
    *(unsigned int *)(lbl_803381B0 + 0x1CA0) = 0;
}

void fn_800037D8(void)
{
    typedef struct History {
        unsigned char pad[0x1c04];
        float horizontal[10];
        float vertical[10];
        int counter;
    } History;
    extern unsigned char *lbl_803381B0;
    extern float fn_800E90A4(float *, float *);
    extern float fn_800E90EC(void *, void *);
    extern float fn_800E9110(void *, void *);
    extern float func_801B5900(float);
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0x1dcc);
    int mode = 0;
    short i;
    float horizontal, vertical;

    if (*(unsigned int *)(lbl_803381B0 + 0xa78) & 0x20000000u)
        mode = 1;
    if (lbl_803381B0[0x1bf6] == 1)
        mode = 2;
    if (*(unsigned int *)(lbl_803381B0 + 0xa78) & 0x08000000u)
        mode = 4;
    switch (mode) {
    case 1:
        if (lbl_803381B0[0x5244d] == 9) {
            if (func_801B5900(fn_800E90A4((float *)(lbl_803381B0 + 0x1ab8), (float *)(lbl_803381B0 + 0x1ae8))) < 1.0f)
                *(float *)(lbl_803381B0 + 0x1c00) = *(float *)(lbl_803381B0 + 0x1bfc) = 0.03f;
            else
                *(float *)(lbl_803381B0 + 0x1c00) = *(float *)(lbl_803381B0 + 0x1bfc) = 0.1f;
            if (*(unsigned int *)(lbl_803381B0 + 0xa78) & 0x10000000u)
                *(float *)(lbl_803381B0 + 0x1c00) = *(float *)(lbl_803381B0 + 0x1bfc) = 0.3f;
        }
        {
            unsigned char *decay = lbl_803381B0;
            *(float *)(decay + 0x1bfc) -= 0.01f;
            *(float *)(decay + 0x1c00) -= 0.01f;
            if (*(float *)(decay + 0x1bfc) <= 0.0f)
                *(float *)(decay + 0x1bfc) = 0.0f;
        }
        if (*(float *)(lbl_803381B0 + 0x1c00) <= 0.0f)
            *(float *)(lbl_803381B0 + 0x1c00) = 0.0f;
        break;
    case 2:
        *(float *)(lbl_803381B0 + 0x1c00) = *(float *)(lbl_803381B0 + 0x1bfc) = 0.1f;
        break;
    case 4:
        break;
    default:
        if (((History *)lbl_803381B0)->counter <= 0) {
            History *history;
            /* Keep ten distance samples, newest first. */
            for (i = 9; i > 0; i--) {
                ((History *)lbl_803381B0)->horizontal[i] = ((History *)lbl_803381B0)->horizontal[i - 1];
                ((History *)lbl_803381B0)->vertical[i] = ((History *)lbl_803381B0)->vertical[i - 1];
            }
            {
                History *sample = (History *)lbl_803381B0;
                sample->horizontal[0] = func_801B5900(fn_800E90EC(actor + 0x60, actor + 0x25c));
            }
            {
                History *sample = (History *)lbl_803381B0;
                sample->vertical[0] = func_801B5900(fn_800E9110(actor + 0x60, actor + 0x25c));
            }
            horizontal = vertical = 0.0f;
            history = (History *)lbl_803381B0;
            for (i = 0; i <= 9; i++) {
                horizontal += history->horizontal[i];
                vertical += history->vertical[i];
            }
            horizontal /= 10.0f;
            vertical /= 10.0f;
            if (horizontal > 9.0f)
                horizontal = 9.0f;
            {
                unsigned char *clamp = lbl_803381B0;
                *(float *)(clamp + 0x1bfc) = 1.0f - horizontal / 11.0f;
                if (*(float *)(clamp + 0x1bfc) > 1.0f)
                    *(float *)(clamp + 0x1bfc) = 1.0f;
            }
            if (*(float *)(lbl_803381B0 + 0x1bfc) < 0.01f)
                *(float *)(lbl_803381B0 + 0x1bfc) = 0.01f;
            {
                unsigned char *clamp = lbl_803381B0;
                /* The vertical response uses double-precision arithmetic. */
                *(float *)(clamp + 0x1c00) = 1.0 - vertical / 27.0;
                if (*(unsigned int *)(clamp + 0xaa4) & 0x08000000u)
                    *(float *)(clamp + 0x1c00) /= 3.0f;
            }
            if (*(float *)(actor + 0x64) > *(float *)(lbl_803381B0 + 0x19ec))
                *(float *)(lbl_803381B0 + 0x1c00) *= 0.5f;
            if (*(float *)(lbl_803381B0 + 0x1c00) > 1.0f)
                *(float *)(lbl_803381B0 + 0x1c00) = 1.0f;
            if (*(float *)(lbl_803381B0 + 0x1c00) < 0.01f)
                *(float *)(lbl_803381B0 + 0x1c00) = 0.01f;
        } else {
            ((History *)lbl_803381B0)->counter--;
        }
        break;
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000u) &&
        (*(unsigned int *)(lbl_803381B0 + 0xa78) & 0x00200000u)) {
        {
            unsigned char *clamp = lbl_803381B0;
            *(float *)(clamp + 0x1bfc) *= 0.5f;
            if (*(float *)(clamp + 0x1bfc) > 1.0f)
                *(float *)(clamp + 0x1bfc) = 1.0f;
        }
        if (*(float *)(lbl_803381B0 + 0x1c00) > 1.0f)
            *(float *)(lbl_803381B0 + 0x1c00) = 1.0f;
        if (*(float *)(lbl_803381B0 + 0x1bfc) <= 0.0f)
            *(float *)(lbl_803381B0 + 0x1bfc) = 0.0f;
        if (*(float *)(lbl_803381B0 + 0x1c00) <= 0.0f)
            *(float *)(lbl_803381B0 + 0x1c00) = 0.0f;
    }
}

void fn_80003B90(void)
{
    struct History {
        unsigned char padding[0x1c04];
        float first[10];
        float second[10];
        int counter;
    };
    struct History *state = (struct History *)lbl_803381B0;
    short i;

    for (i = 0; i < 10; i++) {
        state->first[i] = 0.0f;
        state->second[i] = 0.0f;
    }
    ((struct History *)lbl_803381B0)->counter = 0;
}

void fn_80003BD4(void *out)
{
    typedef struct Vector { float x, y, z; } Vector;
    typedef struct Boundary {
        unsigned int flags;
        float z, upper, lower;
        float front_range, unused14, back_range;
        float unused[4];
    } Boundary;
    typedef struct Context {
        unsigned char pad0[0x128];
        unsigned int stage_flags;
        unsigned char pad1[0xa78 - 0x12c];
        unsigned int flags;
        unsigned char pad2[0xc8c - 0xa7c];
        unsigned int stage;
        unsigned char pad3[0x1b6c - 0xc90];
        float response_x, response_y;
        unsigned char pad4[0x1bf4 - 0x1b74];
        unsigned char side;
        unsigned char pad5[0x1cb8 - 0x1bf5];
        float blend;
        unsigned char pad6[0x1dcc - 0x1cbc];
        unsigned char *actor;
        unsigned char pad7[0x1de4 - 0x1dd0];
        Boundary *boundaries;
    } Context;
    unsigned char *actor = ((Context *)lbl_803381B0)->actor;
    Vector position = *(Vector *)(actor + 0x184);
    float front_x, back_x, back_y, front_y;
    float front_distance, back_distance;
    Boundary *back, *front, *boundary;
    float upper, lower, plane, distance;
    short i;

    back_y = back_x = front_y = front_x = 0.0f;
    front = back = 0;
    boundary = ((Context *)lbl_803381B0)->boundaries;
    for (i = 0; i < 64; i++, boundary++) {
        if ((boundary->flags & 3) == 3 && (boundary->flags & 0xc0000000u)) {
            if ((((Context *)lbl_803381B0)->stage & 0xffff0000u) == 0x03010000 &&
                (((Context *)lbl_803381B0)->stage_flags & 0x40000000u)) {
                upper = -boundary->lower;
                lower = -boundary->upper;
            } else {
                upper = boundary->upper;
                lower = boundary->lower;
            }
            if (!(position.y > upper || position.y < lower)) {
                if ((boundary->flags & 0x40000000u) && position.z > boundary->z)
                    position.z = boundary->z - 1.0f;
                if ((boundary->flags & 0x80000000u) && position.z < boundary->z)
                    position.z = boundary->z + 1.0f;
            }
        }
    }
    back_distance = front_distance = 30000.0f;
    boundary = ((Context *)lbl_803381B0)->boundaries;
    for (i = 0; i < 64; i++, boundary++) {
        if ((boundary->flags & 3) == 3) {
            if ((((Context *)lbl_803381B0)->stage & 0xffff0000u) == 0x03010000 &&
                (((Context *)lbl_803381B0)->stage_flags & 0x40000000u)) {
                upper = -boundary->lower;
                lower = -boundary->upper;
            } else {
                upper = boundary->upper;
                lower = boundary->lower;
            }
            if (!(position.y > upper || position.y < lower)) {
                plane = boundary->z;
                if (((Context *)lbl_803381B0)->blend >= 0.00000011920928955078125f) {
                    if ((boundary->flags & 0x40000000u) && *(float *)(actor + 0x18c) >= plane) {
                        position.z += (*(float *)(actor + 0x18c) - position.z) * ((Context *)lbl_803381B0)->blend;
                        plane = position.z + 1.0f;
                    }
                    if ((boundary->flags & 0x80000000u) && *(float *)(actor + 0x18c) <= boundary->z) {
                        position.z += (*(float *)(actor + 0x18c) - position.z) * ((Context *)lbl_803381B0)->blend;
                        plane = position.z - 1.0f;
                    }
                }
                distance = __builtin_fabsf(position.z - plane);
                if (position.z < plane) {
                    if (distance < 1000.0f && boundary->back_range > distance && back_distance > distance) {
                        back_distance = distance;
                        back_x = ((Context *)lbl_803381B0)->response_x * ((back_distance - 500.0f) / 500.0f);
                        back_y = ((Context *)lbl_803381B0)->response_y * ((back_distance - 500.0f) / 500.0f);
                        back = boundary;
                    }
                } else {
                    if (distance < 1000.0f && boundary->front_range > distance && front_distance > distance) {
                        front_distance = distance;
                        front_x = ((Context *)lbl_803381B0)->response_x * ((front_distance - 500.0f) / 500.0f);
                        front_y = ((Context *)lbl_803381B0)->response_y * ((front_distance - 500.0f) / 500.0f);
                        front = boundary;
                    }
                }
            }
        }
    }
    if (back_distance != 30000.0f && front_distance != 30000.0f && back_distance + front_distance < 1000.0f) {
        ((Context *)lbl_803381B0)->flags |= 0x00200000u;
        if (((Context *)lbl_803381B0)->side == 0 && !(back->flags & 0x20000000u)) {
            ((Context *)lbl_803381B0)->response_x = back_x - front_x;
            ((Context *)lbl_803381B0)->response_y = back_y - front_y;
        }
        if (((Context *)lbl_803381B0)->side == 1 && !(front->flags & 0x10000000u)) {
            ((Context *)lbl_803381B0)->response_x = front_x - back_x;
            ((Context *)lbl_803381B0)->response_y = front_y - back_y;
        }
    } else {
        ((Context *)lbl_803381B0)->flags &= ~0x00200000u;
        if (back_distance != 30000.0f && ((Context *)lbl_803381B0)->side == 0 && !(back->flags & 0x20000000u)) {
            ((Context *)lbl_803381B0)->response_x = back_x;
            ((Context *)lbl_803381B0)->response_y = back_y;
        }
        if (front_distance != 30000.0f && ((Context *)lbl_803381B0)->side == 1 && !(front->flags & 0x10000000u)) {
            ((Context *)lbl_803381B0)->response_x = front_x;
            ((Context *)lbl_803381B0)->response_y = front_y;
        }
    }
    *(Vector *)out = position;
}

void fn_80003FEC(void)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern const Vector lbl_801F6C64;
    extern void fn_80004214(void);
    extern void fn_80005530(void);
    extern void fn_800041B8(void);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8AF8(float *, float, float, float, float);
    extern void fn_801EDE70(void *, int);
    extern float fn_800E91BC(void *, void *);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    float x_matrix[12];
    float y_matrix[12];
    float z_matrix[12];
    Vector up = lbl_801F6C64;
    float angle;

    fn_80004214();
    if (*(float *)(lbl_803381B0 + 0x19ec) > *(float *)(lbl_803381B0 + 0x1bd0)) {
        *(float *)(lbl_803381B0 + 0x19ec) = *(float *)(lbl_803381B0 + 0x1bd0) +
            __builtin_fabs(*(float *)(lbl_803381B0 + 0x1bd4) - *(float *)(lbl_803381B0 + 0x19ec)) * 0.5;
    }
    if (*(float *)(lbl_803381B0 + 0x19ec) < *(float *)(lbl_803381B0 + 0x1bd4)) {
        *(float *)(lbl_803381B0 + 0x19ec) = *(float *)(lbl_803381B0 + 0x1bd4) -
            __builtin_fabs(*(float *)(lbl_803381B0 + 0x1bd4) - *(float *)(lbl_803381B0 + 0x19ec)) * 0.5;
    }
    fn_801C8C84((float *)(lbl_803381B0 + 0x1ab8), (float *)(lbl_803381B0 + 0x19e8), (float *)(lbl_803381B0 + 0x1b74));
    fn_800EA3D0((float *)(lbl_803381B0 + 0x1b74), (float *)(lbl_803381B0 + 0x1b74));
    fn_801C8AF8((float *)(lbl_803381B0 + 0x1a18), *(float *)(lbl_803381B0 + 0x1b68), 1.3333334f, 1.0f, 100000.0f);
    fn_801EDE70(lbl_803381B0 + 0x1a18, 0);
    angle = fn_800E91BC(lbl_803381B0 + 0x19e8, lbl_803381B0 + 0x1ab8);
    fn_801C85D8(x_matrix, 'x', *(float *)(lbl_803381B0 + 0x1b58));
    fn_801C85D8(y_matrix, 'y', *(float *)(lbl_803381B0 + 0x1b5c) + angle);
    fn_801C85D8(z_matrix, 'z', *(float *)(lbl_803381B0 + 0x1b60));
    fn_801C8A50(z_matrix, (float *)&up, (float *)&up);
    fn_801C8A50(x_matrix, (float *)&up, (float *)&up);
    fn_801C8A50(y_matrix, (float *)&up, (float *)&up);
    *(Vector *)(lbl_803381B0 + 0x1b80) = up;
    fn_80005530();
    fn_800041B8();
}

extern void fn_801C8C60(float *, float *, float *);

extern void fn_801C87F8(float *, float *, float *, float *);

void fn_800041B8(void)
{
    fn_801C8C60((float *)(lbl_803381B0 + 0x19e8),
                (float *)(lbl_803381B0 + 0x1aa0),
                (float *)(lbl_803381B0 + 0x1a88));
    fn_801C8C60((float *)(lbl_803381B0 + 0x1ab8),
                (float *)(lbl_803381B0 + 0x1aac),
                (float *)(lbl_803381B0 + 0x1a94));
    fn_801C87F8((float *)(lbl_803381B0 + 0x1a58),
                (float *)(lbl_803381B0 + 0x1a88),
                (float *)(lbl_803381B0 + 0x1b80),
                (float *)(lbl_803381B0 + 0x1a94));
}

void fn_80004214(void)
{
    typedef struct Vector {
        float x, y, z;
    } Vector;
    extern unsigned char lbl_802C6280[];
    extern void fn_80003BD4(void *);
    extern void fn_800037D8(void);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void memset_like(void *, int, int, ...);
    extern void fn_80005108(int, int);
    extern void fn_800059C8(float *, float *, float *, int);
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0x1dcc);
    unsigned char *player = lbl_802C6280;
    Vector eye, target, world, constrained;
    Vector raw_eye, raw_target, clipped_eye, clipped_target, final_eye, final_target;
    Vector eye_offset, target_offset;
    float x_matrix[12], y_matrix[12];
    float blend, inverse, current, previous, progress, limit;
#define F(o) (*(float *)(lbl_803381B0 + (o)))
#define U(o) (*(unsigned int *)(lbl_803381B0 + (o)))
#define I(o) (*(int *)(lbl_803381B0 + (o)))
#define B(o) (lbl_803381B0[(o)])
#define V(o) (*(Vector *)(lbl_803381B0 + (o)))
#define A(o) (*(float *)(actor + (o)))
#define VS(o) (*(Vector *)(state + (o)))
#define FS(o) (*(float *)(state + (o)))
#define US(o) (*(unsigned int *)(state + (o)))
#define IS(o) (*(int *)(state + (o)))
#define BS(o) (state[(o)])
#define P(o) (*(float *)(player + (o)))
    {
        double angle = __builtin_fabs(A(0x2ec));
        B(0x1bf4) = angle < 1.5707963705062866 ? 0 : 1;
    }
    B(0x5244a) = B(0x52448);
    B(0x52448) = 0;
    if (U(0xaa4) & 0x40000000u) B(0x52448) += 1;
    if (U(0xaa4) & 0x01000000u) B(0x52448) += 3;
    if (B(0x5244a) != B(0x52448)) {
        B(0x52449) = B(0x5244a);
        B(0x5244b) = 10;
    }
    if (B(0x5244b)) B(0x5244b)--;
    if ((!(U(0xa8c) & 0x20000u) && (U(0xa70) & 0x08000000u)) ||
        (U(0xa78) & 0x00400000u)) {
        B(0x52448) = 0;
        B(0x52449) = 0;
        B(0x5244b) = 0;
    }
    {
        unsigned char *state = lbl_803381B0;
        current = (float)BS(0x52448) * 0.25f;
        previous = (float)BS(0x52449) * 0.25f;
        progress = (10.0f - (float)BS(0x5244b)) / 10.0f;
        blend = (current - previous) * progress + previous;
        inverse = 1.0f - blend;
        FS(0x1cb8) = blend;
        if (US(0xa78) & 0x20000u) {
            FS(0x1c68) = 0.45f;
            FS(0x1c6c) = 0.6f;
        } else {
            FS(0x1c6c) = FS(0x1c68) = 1.0f;
        }
    }
    {
        unsigned char *state = lbl_803381B0;
        if (!(US(0xa70) & 0x08000000u) || (US(0xa8c) & 0x20000u)) {
            FS(0x1b34) = (FS(0x1af4) + FS(0x1ba4)) * inverse * FS(0x1c68) + blend * 0.0f * FS(0x1c6c);
            FS(0x1b38) = (FS(0x1af8) + FS(0x1ba8)) * inverse * FS(0x1c68) + blend * 80.0f * FS(0x1c6c);
            FS(0x1b3c) = (FS(0x1afc) + FS(0x1bac)) * inverse * FS(0x1c68) + blend * 0.0f * FS(0x1c6c);
            FS(0x1b40) = (FS(0x1b00) + FS(0x1bb0)) * inverse * FS(0x1c68) + blend * 0.0f * FS(0x1c6c);
            FS(0x1b44) = (FS(0x1b04) + FS(0x1bb4)) * inverse * FS(0x1c68) + blend * 200.0f * FS(0x1c6c);
            FS(0x1b48) = (FS(0x1b08) + FS(0x1bb8)) * inverse * FS(0x1c68) + blend * 0.0f * FS(0x1c6c);
            FS(0x1b4c) = (FS(0x1b0c) + FS(0x1bbc)) * inverse + blend * 0.148353f;
            FS(0x1b50) = (FS(0x1b10) + FS(0x1bc0)) * inverse + blend * 4.712389f;
            FS(0x1b54) = (FS(0x1b14) + FS(0x1bc4)) * inverse + blend * 0.0f;
            FS(0x1b58) = FS(0x1b18) * inverse + blend * 0.0f;
            FS(0x1b5c) = FS(0x1b1c) * inverse + blend * 0.0f;
            FS(0x1b60) = FS(0x1b20) * inverse + blend * 0.0f;
            FS(0x1b64) = (FS(0x1b24) + FS(0x1bc8)) * inverse * FS(0x1c68) + blend * 560.0f * FS(0x1c6c);
            FS(0x1b68) = FS(0x1b28) * inverse + blend * 17.0f;
            FS(0x1b6c) = FS(0x1b2c) * inverse * FS(0x1c68) + blend * 209.99998474121094f * FS(0x1c6c);
            FS(0x1b70) = FS(0x1b30) * inverse * FS(0x1c68) + blend * 50.0f * FS(0x1c6c);
            if (US(0xa78) & 0x20000u) {
                FS(0x1b6c) *= 1.2f;
                FS(0x1b70) *= 1.2f;
            }
        } else {
            FS(0x1b34) = FS(0x1af4);
            FS(0x1b38) = FS(0x1af8);
            FS(0x1b3c) = FS(0x1afc);
            FS(0x1b40) = FS(0x1b00);
            FS(0x1b44) = FS(0x1b04);
            FS(0x1b48) = FS(0x1b08);
            FS(0x1b4c) = FS(0x1b0c);
            FS(0x1b50) = FS(0x1b10);
            FS(0x1b54) = FS(0x1b14);
            FS(0x1b58) = FS(0x1b18);
            FS(0x1b5c) = FS(0x1b1c);
            FS(0x1b60) = FS(0x1b20);
            FS(0x1b64) = FS(0x1b24);
            FS(0x1b68) = FS(0x1b28);
            FS(0x1b6c) = FS(0x1b2c);
            FS(0x1b70) = FS(0x1b30);
        }
    }
    fn_80003BD4(&constrained);
    V(0x1ac4) = V(0x19e8);
    V(0x1ad0) = V(0x1ab8);
    fn_800067D0(*(signed char *)(actor + 0x794), 0x80000u, &constrained, 0, 0, &world, 0, 0);
    if (U(0xa78) & 0x04000000u) {
        world.x += A(0x19c) - *(float *)(*(unsigned char **)(actor + 0x84) + 0xa0);
        world.y += A(0x1a0) - *(float *)(*(unsigned char **)(actor + 0x84) + 0xa4);
        world.z += A(0x1a4) - *(float *)(*(unsigned char **)(actor + 0x84) + 0xa8);
    }
    {
        unsigned char *state = lbl_803381B0;
        if (US(0xa78) & 0x40000000u) {
            FS(0x1bd8) = P(0x1a0);
            US(0x1c78) = *(unsigned int *)(player + 0x30c);
            US(0x1c7c) = *(unsigned int *)(player + 0x31c);
        }
    }
    {
        unsigned char *state = lbl_803381B0;
        if (US(0xa78) & 0x10000u) {
            FS(0x1bd8) = P(0x2d4);
            if (FS(0x1bd8) <= -30000.0f) FS(0x1bd8) = 0.0f;
            {
                unsigned char *state = lbl_803381B0;
                US(0x1c78) = *(unsigned int *)(player + 0x30c);
                US(0x1c7c) = *(unsigned int *)(player + 0x31c);
            }
        }
    }
    fn_800037D8();
    if (U(0xa78) & 0x02000000u) {
        eye.y = eye.x = 0.0f;
        eye.z = F(0x1b64);
        fn_801C85D8(x_matrix, 'x', F(0x1b4c));
        fn_801C85D8(y_matrix, 'y', F(0x1b50));
    } else {
        eye.y = eye.x = 0.0f;
        eye.z = F(0x1b64);
        fn_801C85D8(x_matrix, 'x', F(0x1b4c));
        fn_801C85D8(y_matrix, 'y', F(0x1b50) + A(0x214) + F(0x1bcc));
    }
    fn_801C8A50(x_matrix, (float *)&eye, (float *)&eye);
    fn_801C8A50(y_matrix, (float *)&eye, (float *)&eye);
    fn_801C8C60((float *)&eye, (float *)(lbl_803381B0 + 0x1b40), (float *)&eye);
    {
        /* Preserve ProDG size-before-pointer argument setup. */
        register int size_hint asm("r5") = 12;
        memset_like(&target, 0, 12);
    }
    fn_801C8C60((float *)&target, (float *)(lbl_803381B0 + 0x1b34), (float *)&target);
    raw_eye = eye;
    raw_target = target;
    eye.x += world.x;
    eye.y += F(0x1bd8);
    eye.z += world.z;
    target.x += world.x;
    target.y += F(0x1bd8);
    target.z += world.z;
    if (U(0xa78) & 0x00100000u) {
        eye.y += A(0x1a0) - F(0x1bd8);
        if (F(0x1cb8) >= 0.00000011920928955078125f) {
            {
                float bound = F(0x1c58) * inverse + F(0x1c60) * blend;
                if (eye.y >= bound) eye.y = bound;
            }
            {
                float bound = F(0x1c5c) * inverse + F(0x1c64) * blend;
                if (eye.y <= bound) eye.y = bound;
            }
            eye.z = eye.z * inverse + P(0x1a4) * blend;
            target.z = target.z * inverse + P(0x1a4) * blend;
        } else {
            if (eye.y >= F(0x1c58)) eye.y = F(0x1c58);
            if (eye.y <= F(0x1c5c)) eye.y = F(0x1c5c);
        }
        target.y = eye.y + raw_target.y - raw_eye.y;
    } else {
        if ((U(0x1c74) & 0x00ff0000u) == 0x007f0000u) {
            float offset = 100.0f;
            offset *= 1.0f - F(0x1cb8);
            eye.y -= offset;
            target.y -= offset;
        }
        if ((U(0x1c74) & 0x00ff0000u) == 0x007f0000u) limit = 60.0f;
        else limit = 180.0f;
        limit *= F(0x1c6c);
        limit = A(0x1a0) - F(0x1bd8) - limit * (1.0f - F(0x1cb8));
        if (limit > 0.00000011920928955078125f) target.y += limit;
    }
    clipped_eye = eye;
    clipped_target = target;
    eye_offset.x = 0.0f;
    eye_offset.y = 0.0f;
    eye_offset.z = F(0x1b6c);
    target_offset.y = target_offset.x = 0.0f;
    target_offset.z = F(0x1b70);
    fn_801C85D8(y_matrix, 'y', A(0x214) + F(0x1bcc));
    fn_801C8A50(y_matrix, (float *)&eye_offset, (float *)&eye_offset);
    fn_801C8A50(y_matrix, (float *)&target_offset, (float *)&target_offset);
    if (B(0x1bf4) == 1) {
        eye_offset.x = -eye_offset.x;
        eye_offset.z = -eye_offset.z;
        target_offset.x = -target_offset.x;
        target_offset.z = -target_offset.z;
    }
    eye.x += eye_offset.x;
    eye.z += eye_offset.z;
    target.x += target_offset.x;
    target.z += target_offset.z;
    final_eye = eye;
    final_target = target;
    {
        unsigned char *state = lbl_803381B0;
        if (BS(0x1bf4) != BS(0x1bf5)) {
            IS(0x1bf0)++;
            if ((float)IS(0x1bf0) >= FS(0x1bfc) * 30.0f) {
                BS(0x1bf5) = BS(0x1bf4);
                IS(0x1bf0) = 0;
            }
        } else IS(0x1bf0) = 0;
    }
    if (B(0x1bf6) == 1) {
        if (A(0x1a0) > 600.0f) {
            final_eye.y = A(0x1a0) - 200.0f;
            final_target.y = A(0x1a0) + 50.0f;
            if (B(0x1bf4) == 0) F(0x1b50) += 0.017453292f;
            else F(0x1b50) -= 0.017453292f;
        } else fn_80005108(1, 0);
    }
    switch (B(0x1bf7)) {
    case 0:
        V(0x1adc) = raw_eye;
        V(0x1ae8) = raw_target;
        break;
    case 1:
        V(0x1adc) = clipped_eye;
        V(0x1ae8) = clipped_target;
        break;
    case 2:
        V(0x1adc) = final_eye;
        V(0x1ae8) = final_target;
        break;
    default:
        {
            unsigned char *state = lbl_803381B0;
            if (IS(0x1bf0) <= 0) {
                FS(0x1adc) = final_eye.x;
                FS(0x1ae4) = final_eye.z;
                FS(0x1ae8) = final_target.x;
                FS(0x1af0) = final_target.z;
            }
            {
                unsigned char *state = lbl_803381B0;
                FS(0x1ae0) = final_eye.y;
                FS(0x1aec) = final_target.y;
            }
            break;
        }
    }
    switch (B(0x1bf8)) {
    case 1:
        if (!(U(0xa80) & 0x10000000u)) {
            fn_800059C8((float *)(lbl_803381B0 + 0x19e8), (float *)(lbl_803381B0 + 0x1adc), (float *)(lbl_803381B0 + 0x1b8c), 0);
            fn_800059C8((float *)(lbl_803381B0 + 0x1ab8), (float *)(lbl_803381B0 + 0x1ae8), (float *)(lbl_803381B0 + 0x1b98), 0);
        }
        if (!(U(0xa80) & 0x08000000u)) {
            fn_800059C8((float *)(lbl_803381B0 + 0x19e8), (float *)(lbl_803381B0 + 0x1adc), (float *)(lbl_803381B0 + 0x1b8c), 1);
            fn_800059C8((float *)(lbl_803381B0 + 0x1ab8), (float *)(lbl_803381B0 + 0x1ae8), (float *)(lbl_803381B0 + 0x1b98), 1);
        }
        break;
    case 0:
    default:
        {
            unsigned char *state = lbl_803381B0;
            VS(0x19e8) = VS(0x1adc);
            VS(0x1ab8) = VS(0x1ae8);
            FS(0x1ba0) = FS(0x1b9c) = FS(0x1b98) = FS(0x1b94) = FS(0x1b90) = FS(0x1b8c) = 0.0f;
            break;
        }
    }
#undef F
#undef U
#undef I
#undef B
#undef V
#undef A
#undef P
#undef VS
#undef FS
#undef US
#undef IS
#undef BS
}

void fn_80004FF8(float x, float y, float z, float a, float b, float c)
{
    struct Vector { float x, y, z; };
    struct State {
        unsigned char pad[0xa78];
        unsigned int flags;
        unsigned char pad2[0x1af4 - 0xa7c];
        struct Vector position, target;
        float a, b, d, e, f, g, c, h;
        unsigned char pad3[0x1bfc - 0x1b2c];
        float i, j;
    };
    struct State *state = (struct State *)lbl_803381B0;
    state->position.x = x;
    state->position.y = y;
    state->position.z = z;
    state->target = state->position;
    state->a = a;
    state->b = b;
    state->d = 0.0f;
    state->e = 0.0f;
    state->f = 0.0f;
    state->c = c;
    state->h = 50.0f;
    state->g = 0.0f;
    state->i = 0.5f;
    state->j = 0.5f;
    {
        register unsigned int flags asm("r11") = state->flags;
        flags |= 0x0a000000u;
        state->flags = flags;
    }
}

void fn_80005078(float a, float b, float c, float d, float e, float f)
{
    unsigned char *state = lbl_803381B0;
    *(float *)(state + 0x1af4) = a;
    *(float *)(state + 0x1af8) = b;
    *(float *)(state + 0x1afc) = c;
    *(float *)(state + 0x1b00) = d;
    *(float *)(state + 0x1b04) = e;
    *(float *)(state + 0x1b08) = f;
    *(float *)(state + 0x1b0c) = 0.0f;
    {
        /* Keep the original literal-register allocation in this scope. */
        register float default_one asm("fr12") = 1.0f;
        *(float *)(state + 0x1b10) = 0.0f;
        *(float *)(state + 0x1b14) = 0.0f;
        *(float *)(state + 0x1b18) = 0.0f;
        *(float *)(state + 0x1b1c) = 0.0f;
        *(float *)(state + 0x1b24) = 1.0f;
        *(float *)(state + 0x1b28) = 50.0f;
        *(float *)(state + 0x1b20) = 0.0f;
        *(float *)(state + 0x1bfc) = 0.5f;
        *(float *)(state + 0x1c00) = 0.5f;
        *(unsigned int *)(state + 0xa78) |= 0x0a000000u;
    }
}

void fn_800050EC(int arg0, int arg1, int arg2)
{
    lbl_803381B0[0x1bf6] = arg0;
    lbl_803381B0[0x1bf7] = arg1;
    lbl_803381B0[0x1bf8] = arg2;
}

void fn_80005108(int mode, int immediate)
{
    typedef struct Settings { float values[4][6]; } Settings;
    extern const Settings lbl_801F6D1C;
    extern unsigned char lbl_802C6280[];
    extern void fn_800050EC(int, int, int);
    extern void fn_800E0744(int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    unsigned char *state = lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(state + 0x1dcc);
    unsigned char *entry = *(unsigned char **)(state + 0x18);
    unsigned char *player = lbl_802C6280;
    float position[3];
    Settings settings = lbl_801F6D1C;

    switch (mode) {
    case 1:
        if (immediate == 1) {
            unsigned char *state;
            fn_800050EC(1, 2, 1);
            state = lbl_803381B0;
            *(float *)(state + 0x1b64) = 112.0f;
            *(float *)(state + 0x1b50) = 4.712389f;
            *(float *)(state + 0x1b6c) = 104.99999f;
            *(float *)(state + 0x1b70) = 55.0f;
            if (__builtin_fabs(*(float *)(actor + 0x70)) < 1.5707963705062866)
                *(float *)(entry + 0xc) = 117.99999f;
            else
                *(float *)(entry + 0xc) = -117.99999f;
        } else {
            unsigned char *state;
            fn_80005108(0, 1);
            state = lbl_803381B0;
            *(float *)(state + 0x1bfc) = 0.1f;
            *(float *)(state + 0x1c00) = 0.1f;
            *(int *)(state + 0x1c54) = 30;
            fn_800E0744(0);
        }
        break;
    case 2: {
        unsigned char *state;
        fn_800050EC(0, 2, 0);
        fn_800067D0(*(signed char *)(player + 0x794), *(unsigned int *)(player + 0x8c) & 0x80000u,
                    player + 0x60, player + 0x6c, 0, position, 0, 0);
        position[1] -= 25.0f;
        if (position[1] < 50.0f)
            position[1] = 50.0f;
        state = lbl_803381B0;
        *(float *)(state + 0x1b24) = settings.values[player[0x1115]][0];
        *(float *)(state + 0x1b28) = 50.0f - settings.values[player[0x1115]][1];
        *(float *)(state + 0x1b2c) = settings.values[player[0x1115]][2];
        *(float *)(state + 0x1b30) = settings.values[player[0x1115]][3];
        *(float *)(state + 0x1b04) = position[1] + 200.0f + settings.values[player[0x1115]][4];
        *(float *)(state + 0x1af8) = position[1] + 200.0f + settings.values[player[0x1115]][5];
        break;
    }
    default:
        fn_800050EC(0, 3, 1);
        fn_800034A4();
        break;
    }
}

int fn_80005378(int duration, int mode, float value)
{
    typedef struct Vector { float x, y, z; } Vector;
    typedef struct Entry {
        unsigned int flags;
        Vector position;
        unsigned char pad0[0xc];
        Vector target;
        unsigned char pad1[0xc];
        float value, duration, mode, doubled;
    } Entry;
    typedef struct State {
        unsigned char pad0[0x19e8];
        Vector position;
        unsigned char pad1[0x1ab8 - 0x19f4];
        Vector target;
        unsigned char pad2[0x1cbc - 0x1ac4];
        Entry entries[4];
    } State;
    short i;
    for (i = 0; i <= 3; i++) {
        Entry *entry = &((State *)lbl_803381B0)->entries[i];
        if (!(entry->flags & 1)) {
            entry->flags |= 1;
            entry->position = ((State *)lbl_803381B0)->position;
            entry->target = ((State *)lbl_803381B0)->target;
            entry->value = value;
            entry->duration = duration;
            entry->mode = mode;
            entry->doubled = duration * 2;
            break;
        }
    }
    return i > 3 ? -1 : i;
}

void fn_80005490(short index)
{
    extern void memset_like(void *, int, int, ...);

    if ((unsigned short)index <= 3) {
        memset_like(lbl_803381B0 + 0x1cbc + index * 0x44, 0, 0x44);
    }
}

void fn_800054D8(void)
{
    extern void memset_like(void *, int, int, ...);
    short index;

    for (index = 0; index <= 3; index++) {
        memset_like(lbl_803381B0 + 0x1cbc + index * 0x44, 0, 0x44);
    }
}

void fn_80005530(void)
{
    typedef struct Vector { float x, y, z; } Vector;
    typedef struct Entry {
        unsigned int flags;
        Vector position, position_end, target, target_end;
        float amplitude, duration, lifetime, phase;
    } Entry;
    typedef struct State {
        unsigned char pad0[0x19e8];
        Vector position;
        unsigned char pad1[0x1aa0 - 0x19f4];
        Vector position_offset, target_offset, target;
        unsigned char pad2[0x1cbc - 0x1ac4];
        Entry entries[4];
        unsigned char pad3[0x52484 - 0x1dcc];
        float speed;
    } State;
    extern float fn_800E91BC(void *, void *);
    extern int fn_8019D630(void);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern const float lbl_801F6DD4[];
    State *state = (State *)lbl_803381B0;
    float step = state->speed;
    float maximum;
    Entry *selected;
    short i;
    Vector vector;
    float y_matrix[12];
    float z_matrix[12];
    float angle, phase;

    state->position_offset.x = 0.0f;
    state->position_offset.y = 0.0f;
    state->position_offset.z = 0.0f;
    state->target_offset.x = 0.0f;
    state->target_offset.y = 0.0f;
    state->target_offset.z = 0.0f;
    step += step;
    if (step >= 1.0f)
        step = 1.0f;
    maximum = 0.0f;
    selected = 0;
    for (i = 0; i <= 3; i++) {
        Entry *entry = &((State *)lbl_803381B0)->entries[i];
        if ((entry->flags & 1) && maximum <= entry->amplitude) {
            selected = entry;
            maximum = entry->amplitude;
        }
    }
    if (selected && i >= 0) {
        if (selected->lifetime > 0.0f) {
            selected->lifetime -= step;
            if (selected->lifetime <= 0.00000011920928955078125f) {
                selected->flags = 0;
                selected->amplitude = 0.0f;
                selected->duration = 0.0f;
            }
        }
        if (selected->duration == 0.0f) {
            selected->flags = 0;
            return;
        }
        if (selected->phase >= selected->duration * 2.0f) {
            vector.x = selected->amplitude;
            vector.y = 0.0f;
            vector.z = 0.0f;
            angle = fn_800E91BC(&((State *)lbl_803381B0)->position, &((State *)lbl_803381B0)->target);
            fn_801C85D8(z_matrix, 'z', (float)((fn_8019D630() * 10) % 360) * 3.1415927f / lbl_801F6DD4[0]);
            fn_801C85D8(y_matrix, 'y', angle);
            fn_801C8A50(z_matrix, (float *)&vector, (float *)&vector);
            fn_801C8A50(y_matrix, (float *)&vector, (float *)&vector);
            fn_801C8C60((float *)&vector, (float *)&selected->position, (float *)&selected->position_end);
            fn_801C8C60((float *)&vector, (float *)&selected->target, (float *)&selected->target_end);
            selected->phase = 0.0f;
        }
        selected->phase += step;
        phase = selected->phase;
        if (phase > selected->duration)
            phase = selected->duration * 2.0f - phase;
        fn_801C8C84((float *)&selected->position_end, (float *)&selected->position, (float *)&vector);
        fn_801C8CA8((float *)&vector, (float *)&vector, phase / selected->duration);
        ((State *)lbl_803381B0)->position_offset = vector;
        fn_801C8C84((float *)&selected->target_end, (float *)&selected->target, (float *)&vector);
        fn_801C8CA8((float *)&vector, (float *)&vector, phase / selected->duration);
        ((State *)lbl_803381B0)->target_offset = vector;
    }
}

void *fn_8000583C(unsigned int flags, float a, float b, float c, float d, float e)
{
    extern void *fn_8019CD00(void);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *entry = fn_8019CD00();
    void *result;

    if (entry != 0) {
        *(unsigned int *)(entry + 0x00) = flags | 0x01000003u;
        *(float *)(entry + 0x04) = a;
        *(float *)(entry + 0x10) = b;
        *(float *)(entry + 0x18) = c;
        *(float *)(entry + 0x08) = d;
        *(float *)(entry + 0x0c) = e;
        fn_800EA618(entry + 0x20, 0, -2);
        result = entry;
    } else {
        result = 0;
    }
    return result;
}

extern void fn_801A4904(float *, float *, float);
extern void fn_800EA3D0(float *, float *);
extern float fn_801C8D4C(float *, float *);
extern const float lbl_801F6DDC[];

int fn_800058E8(float *position, float distance)
{
    unsigned char *state = lbl_803381B0;
    unsigned char *camera = state + 0x1988;
    float direction[3];
    float delta[3];
    float adjusted[3];

    if (*(unsigned int *)(state + 0xa70) & 0x08001000u) {
        return 0;
    } else {
        fn_801A4904(position, adjusted, distance);
        direction[0] = *(float *)(camera + 0x130) - *(float *)(camera + 0x60);
        direction[1] = *(float *)(camera + 0x134) - *(float *)(camera + 0x64);
        direction[2] = *(float *)(camera + 0x138) - *(float *)(camera + 0x68);
        fn_800EA3D0(direction, direction);
        delta[0] = adjusted[0] - *(float *)(camera + 0x60);
        delta[1] = adjusted[1] - *(float *)(camera + 0x64);
        delta[2] = adjusted[2] - *(float *)(camera + 0x68);
        if (fn_801C8D4C(direction, delta) > lbl_801F6DDC[0])
            return 0;
        return 1;
    }
}

void fn_800059C8(float *position, float *target, float *velocity, int mode)
{
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern float fn_800E906C(float *);
    extern float fn_800E92EC(void *, void *);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern const float lbl_801F6DE0[], lbl_801F6DE4[], lbl_801F6DE8[];
    extern const float lbl_801F6DEC[], lbl_801F6DF0[];
    extern const double lbl_801F6DF8[];
    float current[3];
    float goal[3];
    float speed[3];
    float direction[3];
    float matrix[12];
    float time = lbl_801F6DE0[0];
    float horizontal = time - *(float *)(lbl_803381B0 + 0x1cb8) + lbl_801F6DE4[0];
    float vertical = time - *(float *)(lbl_803381B0 + 0x1cb8) + lbl_801F6DE8[0];
    float maximum, acceleration, angle;

    if (horizontal > lbl_801F6DE0[0])
        horizontal = lbl_801F6DE0[0];
    if (vertical > lbl_801F6DE0[0])
        vertical = lbl_801F6DE0[0];
    switch (mode) {
    case 0:
        current[0] = position[0];
        current[2] = position[2];
        goal[0] = target[0];
        goal[2] = target[2];
        speed[0] = velocity[0];
        current[1] = lbl_801F6DEC[0];
        goal[1] = lbl_801F6DEC[0];
        speed[1] = lbl_801F6DEC[0];
        speed[2] = velocity[2];
        time = *(float *)(lbl_803381B0 + 0x1bfc) * lbl_801F6DF0[0] * horizontal;
        break;
    case 1:
        current[1] = position[1];
        goal[1] = target[1];
        speed[1] = velocity[1];
        current[0] = lbl_801F6DEC[0];
        current[2] = lbl_801F6DEC[0];
        goal[0] = lbl_801F6DEC[0];
        goal[2] = lbl_801F6DEC[0];
        speed[0] = lbl_801F6DEC[0];
        speed[2] = lbl_801F6DEC[0];
        time = *(float *)(lbl_803381B0 + 0x1c00) * lbl_801F6DF0[0] * vertical;
        break;
    }
    if (time < lbl_801F6DE0[0])
        time = lbl_801F6DE0[0];
    maximum = func_801B5900(fn_800E90A4(goal, current)) / time;
    acceleration = func_801B5900(fn_800E90A4(goal, current)) / time / time;
    fn_801C8C84(goal, current, direction);
    fn_800EA3D0(direction, direction);
    fn_801C8CA8(direction, direction, acceleration);
    fn_801C8C60(speed, direction, speed);
    if (fn_800E906C(speed) > maximum) {
        fn_800EA3D0(speed, speed);
        fn_801C8CA8(speed, speed, maximum);
    }
    switch (mode) {
    case 0:
        velocity[0] = speed[0];
        velocity[2] = speed[2];
        position[0] += velocity[0];
        position[2] += velocity[2];
        break;
    case 1:
        velocity[1] = speed[1];
        position[1] += velocity[1];
        break;
    }
    fn_800EA3D0(direction, direction);
    fn_800EA3D0(speed, speed);
    angle = fn_800E92EC(direction, speed);
    if (__builtin_fabs(angle) < lbl_801F6DF8[0]) {
        fn_801C85D8(matrix, 'y', angle);
        fn_801C8A50(matrix, velocity, velocity);
    }
}

void fn_80005C8C(void)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern void fn_801C8C84(float *, float *, float *);
    extern float fn_800E906C(float *);
    extern float func_801B56C8(float, float);
    extern float fn_800EA2D4(float);
    extern void fn_801C85D8(float *, char, float);
    extern unsigned int fn_801C84E0(float *, float *);
    extern void fn_801C8A50(float *, float *, float *);
    Vector delta;
    Vector angles;
    float matrix[12];
    float length;
    unsigned char *state;
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0x1dcc);

    fn_801C8C84((float *)(lbl_803381B0 + 0x19e8),
                (float *)(lbl_803381B0 + 0x1ab8), (float *)&delta);
    length = fn_800E906C((float *)&delta);
    state = lbl_803381B0;
    *(float *)(state + 0x1b64) = length;
    *(Vector *)(state + 0x1b34) = *(Vector *)(state + 0x1ab8);
    *(Vector *)(state + 0x1b40) = *(Vector *)(state + 0x1ab8);
    angles.y = fn_800EA2D4(func_801B56C8(delta.x, delta.z));
    fn_801C85D8(matrix, 'y', angles.y);
    fn_801C84E0(matrix, matrix);
    fn_801C8A50(matrix, (float *)&delta, (float *)&delta);
    angles.x = fn_800EA2D4(-func_801B56C8(delta.y, delta.z));
    angles.y -= *(float *)(actor + 0x214);
    angles.z = 0.0f;
    *(Vector *)(lbl_803381B0 + 0x1b4c) = angles;
}

extern int fn_800EA708(void **, int, int);
extern void fn_80005E84(void *, int);
extern void fn_80006260(void *, int);

void fn_80005DB0(int mode)
{
    void *objects[256];
    unsigned int *bits = (unsigned int *)(lbl_803381B0 + 0x4c2e0);
    int count;
    short i;

    count = fn_800EA708(objects, 3, 0);
    for (i = 0; i < count; i++) {
        fn_80005E84(objects[i], mode);
    }
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); i++) {
        if ((bits[i >> 5] >> (i & 31)) & 1) {
            fn_80006260(*(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388, mode);
        }
    }
}

void fn_80005E84(void *object, int mode)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern void fn_80006A60(int, float, float *, float *, float *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern float fn_800E9CF8(float, float);
    extern float fn_800EA2D4(float);
    unsigned char *actor = object;
    Vector position, rotation, direction;
#define V(offset) (*(Vector *)(actor + (offset)))
#define F(offset) (*(float *)(actor + (offset)))
#define U(offset) (*(unsigned int *)(actor + (offset)))
    switch (mode) {
    case 0:
        if (U(0x8c) & 0x40000u) {
            V(0x60) = V(0x184);
            V(0x6c) = V(0x190);
            if (*(unsigned int *)(lbl_803381B0 + 0xa74) & 0x10000000u) {
                V(0x25c) = V(0x1f0);
                V(0x1cc) = V(0x1fc);
            } else {
                V(0x25c) = V(0x184);
                V(0x1cc) = V(0x190);
            }
        } else {
            V(0x25c) = V(0x60);
            V(0x1cc) = V(0x6c);
        }
        U(0x8c) |= 0x80000u;
        break;
    case 1:
        if (U(0x8c) & 0x40000u) {
            V(0x1f0) = V(0x60);
            V(0x184) = V(0x1f0);
            V(0x1fc) = V(0x6c);
            V(0x190) = V(0x1fc);
            V(0x1b4) = V(0x25c);
            V(0x1d8) = V(0x1cc);
            fn_80006A60(*(signed char *)(actor + 0x794), F(0x18c), (float *)&position, (float *)&rotation, (float *)&direction);
            F(0x214) = rotation.y;
            fn_800067D0(*(signed char *)(actor + 0x794), 0x80000u,
                        actor + 0x184, actor + 0x190, 0, actor + 0x60, actor + 0x208, 0);
            fn_800067D0(*(signed char *)(actor + 0x794), 0x80000u,
                        actor + 0x1b4, actor + 0x1d8, 0, actor + 0x25c, actor + 0x1cc, 0);
            F(0x6c) = F(0x208);
            F(0x74) = F(0x210);
            if (!(U(0x8c) & 0x800000u)) {
                F(0x70) = F(0x1ac) + fn_800EA2D4(fn_800E9CF8(F(0x20c), F(0x1ac)) * F(0x218));
            } else {
                F(0x70) = F(0x20c);
            }
        }
        V(0x19c) = V(0x60);
        V(0x1a8) = V(0x6c);
        V(0x1c0) = V(0x25c);
        V(0x1e4) = V(0x1cc);
        U(0x8c) &= ~0x80000u;
        U(0x21c) |= 1;
        break;
    case 2:
        if (U(0x8c) & 0x40000u) {
            V(0x25c) = V(0x184);
            V(0x1cc) = V(0x190);
        } else {
            V(0x25c) = V(0x60);
            V(0x1cc) = V(0x6c);
        }
        break;
    }
#undef V
#undef F
#undef U
}

void fn_80006260(void *object, int mode)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern void fn_80006A60(int, float, float *, float *, float *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern float fn_800E9CF8(float, float);
    extern float fn_800EA2D4(float);
    unsigned char *actor = object;
    Vector position, rotation, direction;
#define V(offset) (*(Vector *)(actor + (offset)))
#define F(offset) (*(float *)(actor + (offset)))
#define U(offset) (*(unsigned int *)(actor + (offset)))
    switch (mode) {
    case 0:
        if (U(0x248) & 0x40000u) {
            V(0x27c) = V(0x40);
            V(0x288) = V(0x74);
            V(0x40) = V(0x264);
            V(0x74) = V(0x270);
            V(0x294) = V(0x264);
            V(0x2b8) = V(0x270);
            V(0x4c) = V(0x264);
            V(0x2ac) = V(0x270);
            V(0x2a0) = V(0x27c);
            V(0x2c4) = V(0x288);
        } else {
            V(0x4c) = V(0x40);
            V(0x2ac) = V(0x74);
        }
        U(0x248) |= 0x80000u;
        break;
    case 1:
        if (U(0x248) & 0x40000u) {
            if ((U(0x2fc) & 1) &&
                F(0x40) == F(0x4c) && F(0x44) == F(0x50) && F(0x48) == F(0x54) &&
                F(0x74) == F(0x2ac) && F(0x78) == F(0x2b0) && F(0x7c) == F(0x2b4)) {
                V(0x40) = V(0x27c);
                V(0x74) = V(0x288);
                V(0x4c) = V(0x2a0);
                V(0x2ac) = V(0x2c4);
            } else {
                V(0x2d0) = V(0x40);
                V(0x264) = V(0x2d0);
                V(0x2dc) = V(0x74);
                V(0x270) = V(0x2dc);
                V(0x294) = V(0x4c);
                V(0x2b8) = V(0x2ac);
                fn_80006A60(*(signed char *)(actor + 0x24c), F(0x26c), (float *)&position, (float *)&rotation, (float *)&direction);
                F(0x2f4) = rotation.y;
                fn_800067D0(*(signed char *)(actor + 0x24c), 0x80000u,
                            actor + 0x264, actor + 0x270, 0, actor + 0x40, actor + 0x74, 0);
                fn_800067D0(*(signed char *)(actor + 0x24c), 0x80000u,
                            actor + 0x294, actor + 0x2b8, 0, actor + 0x4c, actor + 0x2ac, 0);
            }
            F(0x78) = F(0x2b0) + fn_800EA2D4(fn_800E9CF8(F(0x78), F(0x2b0)) * 0.05f);
        }
        V(0x27c) = V(0x40);
        V(0x288) = V(0x74);
        U(0x248) &= ~0x80000u;
        U(0x2fc) |= 1;
        break;
    case 2:
        if (U(0x248) & 0x40000u) {
            V(0x294) = V(0x264);
            V(0x2b8) = V(0x270);
            V(0x4c) = V(0x264);
            V(0x2ac) = V(0x270);
            V(0x2a0) = V(0x27c);
            V(0x2c4) = V(0x288);
        } else {
            V(0x4c) = V(0x40);
            V(0x2ac) = V(0x74);
        }
        break;
    }
#undef V
#undef F
#undef U
}

void fn_800067D0(int route, unsigned int flags, void *position, void *rotation,
                 void *offset, void *out_position, void *out_rotation, void *out_direction)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern void memset_like(void *, int, int, ...);
    extern void fn_80006A60(int, float, float *, float *, float *);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern float fn_800EA2D4(float);
    Vector pos;
    Vector rot;
    Vector off;
    Vector result_pos;
    Vector result_rot;
    Vector direction;
    float matrix[12];

    if (!position) {
        Vector *temp = &pos;
        memset_like(temp, 0, 12);
    } else {
        pos = *(Vector *)position;
    }
    if (!rotation)
        memset_like(&rot, 0, 12);
    else
        rot = *(Vector *)rotation;
    if (!offset)
        memset_like(&off, 0, 12);
    else
        off = *(Vector *)offset;

    if (flags & 0x80000u) {
        fn_80006A60(route, pos.z, (float *)&result_pos, (float *)&result_rot, (float *)&direction);
        off.x += pos.x;
        off.y += pos.y;
        fn_801C85D8(matrix, 'y', result_rot.y);
        fn_801C8A50(matrix, (float *)&off, (float *)&off);
        result_pos.x = off.x + result_pos.x;
        result_pos.y = off.y;
        result_pos.z = off.z + result_pos.z;
        result_rot.x = rot.x;
        result_rot.y = fn_800EA2D4(rot.y + result_rot.y);
        result_rot.z = rot.z;
    } else {
        fn_801C8C60((float *)&pos, (float *)&off, (float *)&result_pos);
        result_rot = rot;
        direction = pos;
    }
    if (out_position)
        *(Vector *)out_position = result_pos;
    if (out_rotation)
        *(Vector *)out_rotation = result_rot;
    if (out_direction)
        *(Vector *)out_direction = direction;
}

void fn_80006A60(int route_index, float distance, float *out_position,
                 float *out_rotation, float *out_direction)
{
    typedef struct Vector { float x, y, z; } Vector;
    typedef struct Sample { Vector position; float distance; } Sample;
    typedef struct Route {
        int flags, point_count;
        void *points;
        int count;
        Sample *samples;
    } Route;
    extern void fn_800D81CC(int);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern float fn_800E91BC(void *, void *);
    Vector delta, position, next, a, b;
    unsigned char *state = lbl_803381B0;
    Route *route = *(Route **)(state + 0xc90);
    int i;

    if (*(unsigned int *)(state + 0xa8c) & 0x40000000u) {
        while (distance < 0.0f)
            distance += *(float *)(lbl_803381B0 + 0xc9c);
        while (distance >= *(float *)(lbl_803381B0 + 0xc9c))
            distance -= *(float *)(lbl_803381B0 + 0xc9c);
    } else if (route_index != -1 && (*(unsigned int *)(state + 0xa70) & 0x00100000u)) {
        fn_800D81CC(route_index);
    }
    if (distance < route->samples[0].distance) {
        position = route->samples[0].position;
        next = route->samples[1].position;
    } else {
        for (i = 0; i < route->count; i++) {
            if (distance <= route->samples[i].distance)
                break;
        }
        if (i >= route->count) {
            position = route->samples[route->count - 1].position;
            next = route->samples[route->count - 2].position;
        } else if (distance == route->samples[i].distance) {
            position = route->samples[i].position;
            next = route->samples[i + 1].position;
        } else {
            a = route->samples[i].position;
            b = route->samples[i - 1].position;
            fn_801C8C84((float *)&a, (float *)&b, (float *)&delta);
            fn_800EA3D0((float *)&delta, (float *)&delta);
            fn_801C8CA8((float *)&delta, (float *)&delta, distance - route->samples[i - 1].distance);
            fn_801C8C60((float *)&delta, (float *)&route->samples[i - 1], (float *)&delta);
            position.y = delta.y;
            b.y = a.y = 0.0f;
            fn_801C8C84((float *)&a, (float *)&b, (float *)&delta);
            fn_800EA3D0((float *)&delta, (float *)&delta);
            fn_801C8CA8((float *)&delta, (float *)&delta, distance - route->samples[i - 1].distance);
            fn_801C8C60((float *)&delta, (float *)&route->samples[i - 1], (float *)&delta);
            position.x = delta.x;
            position.z = delta.z;
            next = route->samples[i].position;
        }
    }
    *(Vector *)out_position = position;
    out_rotation[0] = 0.0f;
    out_rotation[1] = fn_800E91BC(&position, &next);
    out_rotation[2] = 0.0f;
    fn_801C8C84((float *)&next, (float *)&position, out_direction);
}

void fn_80006D98(float position, float radius, float strength)
{
    unsigned char *state = lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(state + 0x1dcc);
    float distance = __builtin_fabsf(*(float *)(actor + 0x18c) - position);
    if (distance > radius) {
        *(float *)(state + 0x1bcc) = 0.0f;
    } else {
        *(float *)(state + 0x1bcc) = strength * (radius - distance) / radius;
    }
}

void fn_80006DD8(void *samples)
{
    typedef struct Vector { float x, y, z; } Vector;
    typedef struct Point {
        Vector position;
        signed char previous[4];
        signed char next[4];
        signed char previous_index;
        signed char next_index;
        unsigned char subdivisions;
        unsigned char padding[5];
    } Point;
    typedef struct Sample { Vector position; float distance; } Sample;
    typedef struct Route {
        int flags;
        int count;
        Point *points;
        int sample_count;
        Sample *samples;
    } Route;
    extern void fn_80007464(int, int, int, int, void *, void *, int);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    Vector buffer[101];
    unsigned char *state = lbl_803381B0;
    unsigned char *flags_state;
    Route *route = *(Route **)(state + 0xc90);
    int start = 0;
    short visited;
    int subdivisions = 10;
    signed char current;
    signed char next;
    signed char previous;
    signed char after;
    int i;
    float distance;

    route->samples = samples;
    route->points = (Point *)((unsigned char *)route + 0x14);
    route->sample_count = 0;
    state[0xc95] = 0;
    flags_state = lbl_803381B0;
    *(unsigned int *)(flags_state + 0xa8c) &= ~0x40000000u;
    current = route->count - 1;
    next = route->points[current].next[route->points[current].next_index];
    if (next == 0) {
        *(unsigned int *)(flags_state + 0xa8c) |= 0x40000000u;
        start = next;
    }
    current = *(signed char *)(lbl_803381B0 + 0xc95);
    for (visited = 0; ; ) {
        next = route->points[current].next[route->points[current].next_index];
        previous = route->points[current].previous[route->points[current].previous_index];
        after = route->points[next].next[route->points[next].next_index];
        if (next == -1)
            goto finish;
        subdivisions = route->points[current].subdivisions;
        fn_80007464(previous, current, next, after, buffer, route, subdivisions);
        for (i = 0; i < subdivisions; i++) {
            route->samples[route->sample_count].position = buffer[i];
            route->sample_count++;
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xa8c) & 0x40000000u) && start == next)
            goto finish;
        visited++;
        if (visited >= route->count)
            return;
        current = next;
    }
finish:
    route->samples[route->sample_count].position = buffer[subdivisions];
    route->sample_count++;
    lbl_803381B0[0xc96] = current;
    route->samples[0].distance = distance = 0.0f;
    for (i = 1; i < route->sample_count; i++) {
        Sample *sample;
        /* Retain the index-first address calculation used by this target. */
        sample = (Sample *)(i * sizeof(Sample) + (unsigned int)route->samples);
        sample->distance = func_801B5900(fn_800E90EC(&route->samples[i - 1], sample)) + distance;
        distance = sample->distance;
    }
    *(float *)(lbl_803381B0 + 0xc9c) = distance;
}

void fn_80007034(void *samples, int start, int end)
{
    typedef struct Vector { float x, y, z; } Vector;
    typedef struct Point {
        Vector position;
        signed char previous[4];
        signed char next[4];
        signed char previous_index;
        signed char next_index;
        unsigned char subdivisions;
        unsigned char padding[5];
    } Point;
    typedef struct Sample { Vector position; float distance; } Sample;
    typedef struct Route {
        int flags;
        int count;
        Point *points;
        int sample_count;
        Sample *samples;
    } Route;
    extern void fn_80007464(int, int, int, int, void *, void *, int);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    Vector buffer[101];
    unsigned char *state = lbl_803381B0;
    Route *route = *(Route **)(state + 0xc90);
    signed char marker = 0;
    int offset = 0;
    int subdivisions = 10;
    signed char current, next, previous, after;
    int i;
    float distance, total;

    route->samples = samples;
    route->points = (Point *)((unsigned char *)route + 0x14);
    route->sample_count = 0;
    state[0xc95] = 0;
    current = *(signed char *)(lbl_803381B0 + 0xc95);
    do {
        next = route->points[current].next[route->points[current].next_index];
        previous = route->points[current].previous[route->points[current].previous_index];
        after = route->points[next].next[route->points[next].next_index];
        if (next == -1)
            goto first_finish;
        subdivisions = route->points[current].subdivisions;
        fn_80007464(previous, current, next, after, buffer, route, subdivisions);
        for (i = 0; i < subdivisions; i++) {
            route->samples[route->sample_count].position = buffer[i];
            route->sample_count++;
        }
        current = next;
    } while (current != end + 2);
first_finish:
    route->samples[route->sample_count].position = buffer[subdivisions];
    route->sample_count++;
    lbl_803381B0[0xc96] = current;
    route->samples[0].distance = distance = 0.0f;
    for (i = 1; i < route->sample_count; i++) {
        Sample *sample = (Sample *)(i * sizeof(Sample) + (unsigned int)route->samples);
        sample->distance = func_801B5900(fn_800E90EC(&route->samples[i - 1], sample)) + distance;
        distance = sample->distance;
    }
    current = 0;
    do {
        offset += route->points[current].subdivisions;
        current = route->points[current].next[route->points[current].next_index];
    } while (current != end);
    distance = route->samples[offset].distance;
    route->sample_count = 0;
    lbl_803381B0[0xc95] = start;
    current = *(signed char *)(lbl_803381B0 + 0xc95);
    for (;;) {
        next = route->points[current].next[route->points[current].next_index];
        previous = route->points[current].previous[route->points[current].previous_index];
        after = route->points[next].next[route->points[next].next_index];
        if (next == -1)
            goto second_finish;
        subdivisions = route->points[current].subdivisions;
        fn_80007464(previous, current, next, after, buffer, route, subdivisions);
        for (i = 0; i < subdivisions; i++) {
            route->samples[route->sample_count].position = buffer[i];
            route->sample_count++;
        }
        current = next;
        if (end == current)
            marker = route->sample_count;
    }
second_finish:
    route->samples[route->sample_count].position = buffer[subdivisions];
    route->sample_count++;
    lbl_803381B0[0xc96] = current;
    route->samples[0].distance = total = 0.0f;
    for (i = 1; i < route->sample_count; i++) {
        Sample *sample = (Sample *)(i * sizeof(Sample) + (unsigned int)route->samples);
        sample->distance = func_801B5900(fn_800E90EC(&route->samples[i - 1], sample)) + total;
        total = sample->distance;
    }
    *(float *)(lbl_803381B0 + 0xc9c) = total;
    distance -= route->samples[marker].distance;
    route->samples[0].distance += distance;
    for (i = 1; i < route->sample_count; i++)
        route->samples[i].distance += distance;
}

void fn_80007464(int previous, int current, int next, int after,
                 void *samples, void *route_data, int count)
{
    typedef struct Vector { float x, y, z; } Vector;
    typedef struct Point { Vector position; unsigned char pad[16]; } Point;
    typedef struct Route { int flags, count; Point *points; } Route;
    extern void fn_801C8C84(float *, float *, float *);
    extern float fn_800E90A4(float *, float *);
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    extern void fn_800E9D5C(float *, float *, float *, float);
    extern void fn_800E9DD0(float *, float *, float *, float *, float *, float, float);
    extern const float lbl_801F6E18[];
    Route *route = route_data;
    Vector *out = samples;
    Vector a = route->points[previous].position;
    Vector b = route->points[current].position;
    Vector c = route->points[next].position;
    Vector d = route->points[after].position;
    float tension = lbl_801F6E18[0];
    float first, last, height, total, distance;
    short i;

    if (previous < 0) {
        fn_801C8C84((float *)&b, (float *)&c, (float *)&a);
        fn_801C8C60((float *)&b, (float *)&a, (float *)&a);
    }
    if (after < 0) {
        fn_801C8C84((float *)&c, (float *)&b, (float *)&d);
        fn_801C8C60((float *)&c, (float *)&d, (float *)&d);
    }
    first = func_801B5900(fn_800E90A4((float *)&a, (float *)&b));
    last = func_801B5900(fn_800E90A4((float *)&d, (float *)&c));
    if (first > last && first > last + last)
        fn_800E9D5C((float *)&b, (float *)&a, (float *)&a, last);
    if (first < last && last > first + first)
        fn_800E9D5C((float *)&c, (float *)&d, (float *)&d, first);
    for (i = 0; i <= count; i++)
        fn_800E9DD0((float *)&a, (float *)&b, (float *)&c, (float *)&d,
                    (float *)&out[i], (float)i / (float)count, tension);
    height = c.y - b.y;
    out[0].y = b.y;
    total = lbl_801F6E18[0];
    for (i = 0; i < count; i++)
        total += func_801B5900(fn_800E90EC(&out[i + 1], &out[i]));
    distance = lbl_801F6E18[0];
    for (i = 0; i < count; i++) {
        distance += func_801B5900(fn_800E90EC(&out[i + 1], &out[i]));
        out[i + 1].y = height * (distance / total) + b.y;
    }
}

void fn_80007738(void)
{
    struct Object {
        unsigned char pad0[0x60];
        float position[3];
        unsigned char pad1[0x8c - 0x6c];
        unsigned int flags;
        unsigned char pad2[7];
        unsigned char kind;
        unsigned char pad3[0x25c - 0x98];
        float other[3];
    };
    extern unsigned char lbl_802C6280[];
    extern int fn_800EA898(void **, int, int);
    extern void fn_8000783C(float *, float *);
    extern void fn_800078C0(float *, float *);
    void *objects[256];
    int count;
    short i;
    int stage;
    struct Object *object;

    if (*(unsigned int *)(lbl_803381B0 + 0xa8c) & 0x40000000u) {
        object = (struct Object *)lbl_802C6280;
        if (object->flags & 0x00040000u)
            fn_8000783C(object->position, object->other);
        stage = *(int *)(lbl_803381B0 + 0xc8c) & 0xffff0000;
        if (stage == 0x05050000 || stage == 0x03020000 ||
            stage == 0x05040000 || stage == 0x04020000) {
            count = fn_800EA898(objects, 3, 0);
            for (i = 0; i < count; i++) {
                object = objects[i];
                if ((object->flags & 0x00040000u) && object->kind == 3) {
                    fn_8000783C(object->position, object->other);
                    fn_800078C0(object->position, object->other);
                }
            }
        }
    }
}

void fn_8000783C(float *position, float *other)
{
    unsigned char *state = lbl_803381B0;
    if (*(unsigned int *)(state + 0xa8c) & 0x40000000u) {
        if (position[2] >= *(float *)(state + 0xc9c)) {
            position[2] -= *(float *)(state + 0xc9c);
            if (other) {
                other[2] -= *(float *)(state + 0xc9c);
            }
        }
        if (position[2] < 0.0f) {
            position[2] += *(float *)(lbl_803381B0 + 0xc9c);
            if (other) {
                other[2] += *(float *)(lbl_803381B0 + 0xc9c);
            }
        }
    }
}

void fn_800078C0(float *position, float *other)
{
    extern unsigned char lbl_802C6280[];
    struct Camera { unsigned char padding[0x18c]; float z; };
    struct Camera *camera = (struct Camera *)lbl_802C6280;
    float width = *(float *)(lbl_803381B0 + 0xc9c);
    float half = width * 0.5f;
    float distance;

    if (*(unsigned int *)(lbl_803381B0 + 0xa8c) & 0x40000000u) {
        distance = position[2] - camera->z;
        if (distance > half) {
            position[2] -= width;
        }
        if (distance < -half) {
            position[2] += *(float *)(lbl_803381B0 + 0xc9c);
        }
        if (other) {
            distance = other[2] - camera->z;
            if (distance > half) {
                other[2] -= *(float *)(lbl_803381B0 + 0xc9c);
            }
            if (distance < -half) {
                other[2] += *(float *)(lbl_803381B0 + 0xc9c);
            }
        }
    }
}

float fn_80007970(float a, float b)
{
    unsigned char *state = lbl_803381B0;
    int i;
    a -= b;
    if (*(unsigned int *)(state + 0xa8c) & 0x40000000u) {
        for (i = 0; i < 100000; i++) {
            if (a >= *(float *)(lbl_803381B0 + 0xc9c) * 0.5f)
                a -= *(float *)(lbl_803381B0 + 0xc9c);
            else
                break;
        }
        for (i = 0; i < 100000; i++) {
            if (a <= -(*(float *)(lbl_803381B0 + 0xc9c) * 0.5f))
                a += *(float *)(lbl_803381B0 + 0xc9c);
            else
                break;
        }
    }
    return a;
}
