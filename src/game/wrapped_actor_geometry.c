#include "include_asm.h"

extern float lbl_802C62E0[3];

extern float fn_80033188(float *position, float *reference);

float fn_80032CF8(void *actor)
{
    return fn_80033188((float *)((char *)actor + 0x60), lbl_802C62E0);
}

struct WrappedPosition;
extern unsigned char lbl_802C6280[];
extern unsigned char *lbl_803381B0;
extern void fn_801C8C84(float *, float *, float *);
extern float fn_801C8D08(float *);
extern float fn_80032EF8(float value);

float fn_80032D24(struct WrappedPosition *position)
{
    struct ReferenceActor { char padding[0x60]; float position[3]; };
    struct ReferenceActor *reference = (struct ReferenceActor *)lbl_802C6280;
    float delta[3];

    fn_801C8C84(reference->position, (float *)position, delta);
    delta[2] = (float)((int)(reference->position[2] - ((float *)position)[2]) %
                       (int)*(float *)(lbl_803381B0 + 0xc9c));
    delta[2] = fn_80032EF8(delta[2]);
    return fn_801C8D08(delta);
}

typedef struct WrappedPosition {
    float x, y, z;
} WrappedPosition;

extern float fn_80032D24(WrappedPosition *position);

float fn_80032DE0(void *actor)
{
    WrappedPosition position = *(WrappedPosition *)((char *)actor + 0x60);
    return fn_80032D24(&position);
}

extern float fn_80032CF8(void *actor);

float fn_80032E28(void *actor)
{
    float angle = fn_80032CF8(actor);
    float result;
    if (angle < 0.0f)
        result = 3.1415927f;
    else
        result = 0.0f;
    return result;
}

float fn_80032E68(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern float fn_80032EF8(float value);
    extern float fn_800E91BC(void *lhs, void *rhs);
    typedef struct PositionActor {
        char padding[0x60];
        WrappedPosition position;
    } PositionActor;
    WrappedPosition position = ((PositionActor *)actor)->position;
    WrappedPosition reference = ((PositionActor *)lbl_802C6280)->position;

    position.z = fn_80032EF8(position.z);
    reference.z = fn_80032EF8(reference.z);
    return fn_800E91BC(&position, &reference);
}

float fn_80032EF8(float value)
{
    extern unsigned char *lbl_803381B0;
    float period = *(float *)(lbl_803381B0 + 0xc9c);
    float half_period = period * 0.5f;

again:
    if (value > half_period) {
        value -= period;
        goto again;
    }
    if (value < -half_period) {
        value += period;
        goto again;
    }
    return value;
}

int fn_80032F30(void *actor)
{
    if (fn_80032CF8(actor) > 0.0f) {
        if (*(float *)((char *)actor + 0x70) < 1.5707964f &&
            *(float *)((char *)actor + 0x70) > -1.5707964f)
            return 1;
    } else {
        if (*(float *)((char *)actor + 0x70) > 1.5707964f ||
            *(float *)((char *)actor + 0x70) < -1.5707964f)
            return 1;
    }
    return 0;
}

void fn_80032FC0(float *position, float *reference, float *output)
{
    extern unsigned char *lbl_803381B0;
    extern float fn_80032EF8(float value);
    unsigned char *context = lbl_803381B0;
    output[0] = position[0] - reference[0];
    output[1] = position[1] - reference[1];
    output[2] = (float)((int)(position[2] - reference[2]) %
                       (int)*(float *)(context + 0xc9c));
    output[2] = fn_80032EF8(output[2]);
}

float fn_8003307C(float *position, float *reference)
{
    extern const WrappedPosition lbl_801F8B00[];
    extern void fn_800EA3D0(float *, float *);
    extern float fn_801C8D4C(float *, float *);
    extern float func_801B5478(float);
    float delta[3];
    WrappedPosition axis = lbl_801F8B00[0];
    float angle;

    delta[0] = 0.0f;
    delta[1] = position[1] - reference[1];
    delta[2] = (float)((int)(position[2] - reference[2]) %
                       (int)*(float *)(lbl_803381B0 + 0xc9c));
    delta[2] = fn_80032EF8(delta[2]);
    fn_800EA3D0(delta, delta);
    angle = func_801B5478(fn_801C8D4C(delta, (float *)&axis));
    if (delta[1] < 0.0f)
        angle = -angle;
    return angle;
}

float fn_80033188(float *position, float *reference)
{
    extern unsigned char *lbl_803381B0;
    extern float fn_80032EF8(float value);
    return fn_80032EF8((float)((int)(reference[2] - position[2]) %
                              (int)*(float *)(lbl_803381B0 + 0xc9c)));
}

float fn_8003320C(float *position, float *reference)
{
    extern void fn_801C8C84(float *, float *, float *);
    extern float fn_801C8D08(float *);
    extern unsigned char *lbl_803381B0;
    extern float fn_80032EF8(float value);
    float delta[3];

    fn_801C8C84(reference, position, delta);
    delta[2] = (float)((int)(reference[2] - position[2]) %
                       (int)*(float *)(lbl_803381B0 + 0xc9c));
    delta[2] = fn_80032EF8(delta[2]);
    return fn_801C8D08(delta);
}

extern void fn_801C8CA8(float *, float *, float);

extern void fn_801C8C60(float *, float *, float *);

void fn_800332C4(float *position, float *direction, float *output, float scale)
{
    float scaled_direction[3];
    fn_801C8CA8(direction, scaled_direction, scale);
    fn_801C8C60(position, scaled_direction, output);
}
