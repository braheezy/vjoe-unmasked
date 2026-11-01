#include "include_asm.h"

void fn_800F89C4(float *matrix, void *rotation)
{
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C83C4(float *, float *, float *);
    float temporary[12];
    float *angles = rotation;

    fn_801C85D8(matrix, 'z', angles[2]);
    fn_801C85D8(temporary, 'y', angles[1]);
    fn_801C83C4(matrix, temporary, matrix);
    fn_801C85D8(temporary, 'x', angles[0]);
    fn_801C83C4(matrix, temporary, matrix);
}

extern void fn_801C85D8(float *, char, float);
extern void fn_801C83C4(float *, float *, float *);

void fn_800F8A3C(float *matrix, float *angles)
{
    float rotation[12];
    fn_801C85D8(matrix, 'y', angles[1]);
    fn_801C85D8(rotation, 'x', angles[0]);
    fn_801C83C4(matrix, rotation, matrix);
    fn_801C85D8(rotation, 'z', angles[2]);
    fn_801C83C4(matrix, rotation, matrix);
}

typedef struct ActorModelScaleVector {
    float x, y, z;
} ActorModelScaleVector;

extern void fn_801C872C(float *, float, float, float);

extern void fn_801C83C4(float *, float *, float *);

void fn_800F8AB4(float *matrix, ActorModelScaleVector *scale)
{
    float scale_matrix[12];
    fn_801C872C(scale_matrix, scale->x, scale->y, scale->z);
    fn_801C83C4(matrix, scale_matrix, matrix);
}

void fn_800F8B00(float *output, void *parent, float *translation, float *rotation, float *scale, int mode)
{
    extern void fn_801C8398(void *);
    extern void fn_801C86F8(void *, float, float, float);
    typedef struct TransformHelperMatrix { float m[12]; } TransformHelperMatrix;

    TransformHelperMatrix result;
    float x_matrix[12];
    float y_matrix[12];
    float z_matrix[12];
    float rotation_matrix[12];
    float translation_matrix[12];
    float scale_matrix[12];
    fn_801C8398(rotation_matrix);
    fn_801C8398(translation_matrix);
    fn_801C8398(scale_matrix);
    if (scale) fn_801C872C(scale_matrix, scale[0], scale[1], scale[2]);
    if (rotation) {
        fn_801C85D8(x_matrix, 'x', rotation[0]);
        fn_801C85D8(y_matrix, 'y', rotation[1]);
        fn_801C85D8(z_matrix, 'z', rotation[2]);
        fn_801C83C4(y_matrix, x_matrix, rotation_matrix);
        fn_801C83C4(z_matrix, rotation_matrix, rotation_matrix);
    }
    if (translation) fn_801C86F8(translation_matrix, translation[0], translation[1], translation[2]);
    if (mode == 0) {
        fn_801C83C4(rotation_matrix, scale_matrix, result.m);
        fn_801C83C4(translation_matrix, result.m, result.m);
        fn_801C83C4(parent, result.m, result.m);
        *(TransformHelperMatrix *)output = result;
    } else {
        fn_801C83C4(rotation_matrix, scale_matrix, result.m);
        fn_801C83C4(parent, translation_matrix, translation_matrix);
        translation_matrix[0] = 1.0f;
        translation_matrix[1] = 0.0f;
        translation_matrix[2] = 0.0f;
        translation_matrix[4] = 0.0f;
        translation_matrix[5] = 1.0f;
        translation_matrix[6] = 0.0f;
        translation_matrix[8] = 0.0f;
        translation_matrix[9] = 0.0f;
        translation_matrix[10] = 1.0f;
        fn_801C83C4(translation_matrix, result.m, result.m);
        *(TransformHelperMatrix *)output = result;
    }
}
