#include "include_asm.h"

extern void *memset_like();

extern void fn_801C9174(float *, float *);

extern float lbl_8030BFA4[][12];

void fn_801A55DC(void *records, unsigned int count)
{
    struct Blend {
        unsigned char indices[3];
        unsigned char count;
        unsigned char weights[3];
        unsigned char reserved;
    };
    struct Blend *blend = records;
    unsigned int i, j;
    float matrix[12];
    float total, weight;
    for (i = 0; i < count; ++i, ++blend) {
        memset_like(matrix, 0, 48);
        total = 0.0f;
        for (j = 0; j < blend->count; ++j) {
            weight = (float)(int)blend->weights[j] / 100.0f;
            if (j == blend->count - 1)
                weight = 1.0f - total;
            total += weight;
            matrix[0] += lbl_8030BFA4[blend->indices[j]][0] * weight;
            matrix[1] += lbl_8030BFA4[blend->indices[j]][1] * weight;
            matrix[2] += lbl_8030BFA4[blend->indices[j]][2] * weight;
            matrix[3] += lbl_8030BFA4[blend->indices[j]][3] * weight;
            matrix[4] += lbl_8030BFA4[blend->indices[j]][4] * weight;
            matrix[5] += lbl_8030BFA4[blend->indices[j]][5] * weight;
            matrix[6] += lbl_8030BFA4[blend->indices[j]][6] * weight;
            matrix[7] += lbl_8030BFA4[blend->indices[j]][7] * weight;
            matrix[8] += lbl_8030BFA4[blend->indices[j]][8] * weight;
            matrix[9] += lbl_8030BFA4[blend->indices[j]][9] * weight;
            matrix[10] += lbl_8030BFA4[blend->indices[j]][10] * weight;
            matrix[11] += lbl_8030BFA4[blend->indices[j]][11] * weight;
        }
        fn_801C9174(matrix, (float *)(0xe0000000u + i * 48));
    }
}

typedef struct ActorModelScaleVector {
    float x, y, z;
} ActorModelScaleVector;

typedef struct ActorModelRootTransform {
    float matrix[12];
    unsigned char reserved_30[0x30];
    float position[3];
    ActorModelScaleVector rotation;
    ActorModelScaleVector scale;
    unsigned char reserved_84[0xf4];
    unsigned int flags;
    unsigned char reserved_17c[0xd8];
    float *parent_matrix;
} ActorModelRootTransform;

extern void fn_800F89C4(float *, void *);

extern void fn_800F8A3C(float *, float *);

extern void fn_800F8AB4(float *, ActorModelScaleVector *);

extern void fn_801C83C4(float *, float *, float *);

void fn_801A5810(void *actor)
{
    ActorModelRootTransform *root = actor;
    ActorModelScaleVector temporary;
    if (!(root->flags & 4)) {
        while (root->rotation.y >= 3.1415927f)
            root->rotation.y -= 6.2831855f;
        while (root->rotation.y <= -3.1415927f)
            root->rotation.y += 6.2831855f;
        if (root->flags & 0x08000000) {
            temporary = root->rotation;
            fn_800F8A3C(root->matrix, &temporary.x);
        } else {
            temporary = root->rotation;
            fn_800F89C4(root->matrix, &temporary);
        }
        root->matrix[3] = root->position[0];
        root->matrix[7] = root->position[1];
        root->matrix[11] = root->position[2];
        temporary = root->scale;
        fn_800F8AB4(root->matrix, &temporary);
        fn_801C83C4(root->parent_matrix, root->matrix, root->matrix);
    }
}



typedef struct ActorModelLocalLink {
    float matrix[12];
    float local_matrix[12];
    float position[3];
    unsigned char reserved_6c[0xc];
    ActorModelScaleVector scale;
    struct ActorModelLocalLink *next;
    unsigned char reserved_88[8];
    float quaternion[4];
    unsigned char reserved_a0[0x24];
    unsigned int flags;
} ActorModelLocalLink;

extern void fn_801C8754(float *, float *);
extern void fn_800F8AB4(float *, ActorModelScaleVector *);

void fn_801A596C(void *actor)
{
    ActorModelLocalLink *link = ((ActorModelLocalLink *)actor)->next;
    ActorModelScaleVector scale;
    while (link != 0) {
        if (!(link->flags & 2)) {
            fn_801C8754(link->local_matrix, link->quaternion);
            link->local_matrix[3] = link->position[0];
            link->local_matrix[7] = link->position[1];
            link->local_matrix[11] = link->position[2];
            scale = link->scale;
            fn_800F8AB4(link->local_matrix, &scale);
        }
        link = link->next;
    }
}

typedef struct ActorModelTransformLink {
    float matrix[12];
    float local_matrix[12];
    unsigned char reserved_60[0x24];
    struct ActorModelTransformLink *next;
    unsigned char reserved_88[0x18];
    float translation[3];
    unsigned char reserved_ac[0x18];
    unsigned int flags;
    float *parent_matrix;
} ActorModelTransformLink;

extern void fn_801C83C4(float *, float *, float *);

void fn_801A5A08(void *actor)
{
    ActorModelTransformLink *link = ((ActorModelTransformLink *)actor)->next;
    while (link != 0) {
        if (!(link->flags & 2)) {
            fn_801C83C4(link->parent_matrix, link->local_matrix, link->matrix);
            link->translation[0] = link->matrix[3];
            link->translation[1] = link->matrix[7];
            link->translation[2] = link->matrix[11];
        }
        link = link->next;
    }
}

extern void fn_801A5810(void *actor);
extern void fn_801A596C(void *actor);
extern void fn_801A5A08(void *actor);

void fn_801A5A78(void *actor)
{
    fn_801A5810(actor);
    fn_801A596C(actor);
    fn_801A5A08(actor);
}

typedef struct ActorModelChainLink {
    unsigned char reserved[0x84];
    struct ActorModelChainLink* next;
} ActorModelChainLink;

int fn_801A5AB4(ActorModelChainLink* actor) {
    ActorModelChainLink* link = actor->next;
    short count = 0;

    while (link != 0) {
        link = link->next;
        ++count;
    }
    return count;
}

typedef struct ActorModelAncestor {
    unsigned char reserved_00[0x88];
    unsigned char kind;
    unsigned char reserved_89[0x3F];
    struct ActorModelAncestor* parent;
} ActorModelAncestor;

ActorModelAncestor* fn_801A5ADC(ActorModelAncestor* actor)
{
    if (actor != 0) {
        short count = 0;
        while (count < 32 && actor->kind == 1) {
            actor = actor->parent;
            ++count;
        }
        if (count >= 32)
            goto limit_reached;
        if (actor->kind == 2)
            return actor;
    }
    return 0;
limit_reached:
    return 0;
}

typedef struct ActorVertexTransform {
    unsigned int flags;
    float translation[3];
    float rotation[3];
    unsigned char reserved_1c[0x12];
    unsigned char shift;
} ActorVertexTransform;

typedef struct ActorVertexOwner {
    unsigned char reserved[0x254];
    float *matrix;
} ActorVertexOwner;

extern void fn_801C86F8(void *, float, float, float);

extern void fn_800F8B00(float *, void *, float *, float *, float *, int);

extern void fn_801C8A50(float *, float *, float *);

void fn_801A5B34(ActorVertexOwner *actor, ActorVertexTransform *transform,
                 float vertices[][3], short packed[][4], int index)
{
    float matrix[12];
    vertices[index][0] = (float)(packed[index][0] >> transform->shift);
    vertices[index][1] = (float)(packed[index][1] >> transform->shift);
    vertices[index][2] = (float)(packed[index][2] >> transform->shift);
    fn_801C86F8(matrix, transform->translation[0], transform->translation[1], transform->translation[2]);
    fn_800F8B00(matrix, matrix, 0, transform->rotation, 0, 0);
    fn_801C83C4(actor->matrix, matrix, matrix);
    fn_801C8A50(matrix, vertices[index], vertices[index]);
}

extern float func_801B5900(float);

extern void fn_800EA3D0(float *, float *);

void fn_801A5C4C(const float *start, const float *target, float *out, float nominal, float upper, float lower, float damping) {
    float delta[3];
    float distance;
    int changed;
    delta[0] = target[0] - start[0];
    delta[1] = target[1] - start[1];
    delta[2] = target[2] - start[2];
    distance = func_801B5900(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
    changed = 0;
    if (distance > nominal * upper) {
        distance = nominal * upper;
        changed = 1;
    }
    if (distance < nominal * lower) {
        distance = nominal * lower;
        changed = 1;
    }
    if (changed) {
        distance = nominal + (distance - nominal) * (1.0f - damping);
        fn_800EA3D0(delta, delta);
        out[0] = start[0] + delta[0] * distance;
        out[1] = start[1] + delta[1] * distance;
        out[2] = start[2] + delta[2] * distance;
    }
}

typedef struct GridVec { float v[3]; } GridVec;

typedef struct GridShortVec { short v[3]; } GridShortVec;

typedef struct GridState {
    unsigned int flags;
    float translation[3];
    float rotation[3];
    float offset[3];
    signed char width, height, min_x, max_x, min_y, max_y;
    unsigned char shift, reserved_2f;
    unsigned int *marks;
    int marks_size;
    GridVec *vertices;
    float *distances;
} GridState;

typedef struct GridNeighborOffsets { short v[8]; } GridNeighborOffsets;

extern const GridNeighborOffsets lbl_8020DCE4[];

extern const GridNeighborOffsets lbl_8020DCF4[];

extern void fn_801A5C4C(const float *, const float *, float *, float, float, float, float);

void fn_801A5D70(short x, short y, short width, short height, int index, unsigned int *marks, GridVec *vertices, GridState *grid, void *actor)
{
    GridNeighborOffsets dx = lbl_8020DCE4[0];
    GridNeighborOffsets dy = lbl_8020DCF4[0];
    unsigned char *physics = *(unsigned char **)((unsigned char *)actor + 0x250);
    float *distances = grid->distances;
    short i;
    for (i = 0; i < 8; ++i) {
        short nx = x + dx.v[i];
        short ny = y + dy.v[i];
        int neighbor = (ny * width + nx) * 2;
        if (!(marks[neighbor] & 2) && nx >= 0 && nx < width && ny >= 0 && ny < height) {
            float upper, lower, damping;
            float nominal;
            if (i <= 3) {
                upper = *(float *)((unsigned char *)grid + 0x44);
                lower = *(float *)((unsigned char *)grid + 0x48);
                damping = *(float *)((unsigned char *)grid + 0x4c);
            } else {
                upper = *(float *)((unsigned char *)grid + 0x54);
                lower = *(float *)((unsigned char *)grid + 0x58);
                damping = *(float *)((unsigned char *)grid + 0x5c);
            }
            if (index < neighbor)
                nominal = distances[index * 2 + i / 2] * *(float *)(physics + 0x78);
            else
                nominal = distances[neighbor * 2 + i / 2] * *(float *)(physics + 0x78);
            fn_801A5C4C(vertices[index].v, vertices[neighbor].v, vertices[neighbor].v,
                        nominal, upper, lower, damping);
            marks[neighbor] |= 8;
        }
    }
}

typedef struct GridMesh {
    unsigned char reserved_00[0x28];
    unsigned char shift;
    unsigned char reserved_29[7];
    short (*packed)[4];
    unsigned char reserved_34[4];
    unsigned short count;
} GridMesh;

typedef struct GridResource {
    unsigned char reserved_00[4];
    GridMesh *mesh;
    unsigned char reserved_08[0x28];
    GridShortVec *positions;
    unsigned char reserved_34[4];
    GridShortVec *normals;
} GridResource;

extern unsigned char *lbl_803381B0;

extern void fn_801A5B34(ActorVertexOwner *, ActorVertexTransform *, float (*)[3], short (*)[4], int);

extern void fn_801A5D70(short, short, short, short, int, unsigned int *, GridVec *, GridState *, void *);

extern void fn_800DB468(int, void *);

extern void fn_800DB65C(int, void *, float *, float *);

extern void fn_800EA4BC(const float *, const float *, float *);

extern void func_801BEF58(void *, unsigned int);

extern void func_801BD650(void);

void fn_801A5F10(void *actor, void *unused, void *resource)
{
    extern void *memset_like(void *, int, unsigned int);
    GridResource *output = resource;
    unsigned char *actor_bytes = actor;
    unsigned char *physics = actor_bytes + 0xcc;
    GridState *grid = *(GridState **)(actor_bytes + 0x770);
    GridMesh *mesh = output->mesh;
    unsigned char *owner = *(unsigned char **)(actor_bytes + 0x250);
    unsigned int *marks = grid->marks;
    int marks_size = grid->marks_size;
    GridShortVec *normals = output->normals;
    signed char width = grid->width;
    signed char height = grid->height;
    short (*packed)[4] = mesh->packed;
    GridVec *vertices = grid->vertices;
    int i, neighbor, changed;
    signed char x, y, nx, ny;
    float *distances;
    float scale;
    float collision[3];
    float edges[4][3];
    float crosses[4][3];
    float normal[3];
    unsigned char valid[4];
    short j, k;
    if (!(grid->flags & 1)) {
        grid->flags |= 1;
        grid->shift = mesh->shift;
        for (i = 0; i < mesh->count; ++i) {
            vertices[i].v[0] = (float)(packed[i][0] >> grid->shift);
            vertices[i].v[1] = (float)(packed[i][1] >> grid->shift);
            vertices[i].v[2] = (float)(packed[i][2] >> grid->shift);
        }
        distances = grid->distances;
        for (y = 0; y < height; ++y) {
            for (x = 0; x < width; ++x) {
                nx = x;
                ny = y + 1;
                if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                    i = y * width + x;
                    neighbor = ny * width + nx;
                    distances[0] = func_801B5900(
                        (vertices[neighbor * 2].v[0] - vertices[i * 2].v[0]) * (vertices[neighbor * 2].v[0] - vertices[i * 2].v[0]) +
                        (vertices[neighbor * 2].v[1] - vertices[i * 2].v[1]) * (vertices[neighbor * 2].v[1] - vertices[i * 2].v[1]) +
                        (vertices[neighbor * 2].v[2] - vertices[i * 2].v[2]) * (vertices[neighbor * 2].v[2] - vertices[i * 2].v[2]));
                }
                nx = x + 1;
                ny = y;
                if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                    i = y * width + x;
                    neighbor = ny * width + nx;
                    distances[1] = func_801B5900(
                        (vertices[neighbor * 2].v[0] - vertices[i * 2].v[0]) * (vertices[neighbor * 2].v[0] - vertices[i * 2].v[0]) +
                        (vertices[neighbor * 2].v[1] - vertices[i * 2].v[1]) * (vertices[neighbor * 2].v[1] - vertices[i * 2].v[1]) +
                        (vertices[neighbor * 2].v[2] - vertices[i * 2].v[2]) * (vertices[neighbor * 2].v[2] - vertices[i * 2].v[2]));
                }
                nx = x + 1;
                ny = y + 1;
                if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                    i = y * width + x;
                    neighbor = ny * width + nx;
                    distances[2] = func_801B5900(
                        (vertices[neighbor * 2].v[0] - vertices[i * 2].v[0]) * (vertices[neighbor * 2].v[0] - vertices[i * 2].v[0]) +
                        (vertices[neighbor * 2].v[1] - vertices[i * 2].v[1]) * (vertices[neighbor * 2].v[1] - vertices[i * 2].v[1]) +
                        (vertices[neighbor * 2].v[2] - vertices[i * 2].v[2]) * (vertices[neighbor * 2].v[2] - vertices[i * 2].v[2]));
                }
                nx = x - 1;
                ny = y + 1;
                if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                    i = y * width + x;
                    neighbor = ny * width + nx;
                    distances[3] = func_801B5900(
                        (vertices[neighbor * 2].v[0] - vertices[i * 2].v[0]) * (vertices[neighbor * 2].v[0] - vertices[i * 2].v[0]) +
                        (vertices[neighbor * 2].v[1] - vertices[i * 2].v[1]) * (vertices[neighbor * 2].v[1] - vertices[i * 2].v[1]) +
                        (vertices[neighbor * 2].v[2] - vertices[i * 2].v[2]) * (vertices[neighbor * 2].v[2] - vertices[i * 2].v[2]));
                }
                distances += 4;
            }
        }
    }
    memset_like(marks, 0, marks_size);
    for (y = 0; y < height; ++y) {
        for (x = 0; x < width; ++x) {
            i = (y * width + x) * 2;
            if (x >= grid->min_x && x <= grid->max_x && y >= grid->min_y && y <= grid->max_y) {
                fn_801A5B34(actor, (ActorVertexTransform *)grid, (float (*)[3])vertices, packed, i);
                marks[i] |= 7;
            } else if (*(unsigned int *)(owner + 0x174) & 0x200) {
                vertices[i].v[1] += *(float *)(lbl_803381B0 + 0x52478) * 6.0f * *(float *)(physics + 0x38);
            } else {
                vertices[i].v[1] -= *(float *)(lbl_803381B0 + 0x52478) * 6.0f * *(float *)(physics + 0x38);
            }
        }
    }
    for (y = 0; y < height; ++y) {
        for (x = 0; x < width; ++x) {
            i = (y * width + x) * 2;
            if (vertices[i].v[1] < *(float *)(owner + 0x2d4))
                vertices[i].v[1] = *(float *)(owner + 0x2d4);
            vertices[i].v[0] += grid->offset[0];
            vertices[i].v[1] += grid->offset[1];
            vertices[i].v[2] += grid->offset[2];
        }
    }
    grid->offset[0] = 0.0f;
    grid->offset[1] = 0.0f;
    grid->offset[2] = 0.0f;
    fn_800DB468(5, actor);
    for (y = 0; y < height; ++y) {
        for (x = 0; x < width; ++x) {
            i = (y * width + x) * 2;
            if (!(marks[i] & 1)) {
                fn_800DB65C(5, actor, vertices[i].v, collision);
                vertices[i].v[0] += (collision[0] - vertices[i].v[0]) * 0.5f;
                vertices[i].v[1] += (collision[1] - vertices[i].v[1]) * 0.5f;
                vertices[i].v[2] += (collision[2] - vertices[i].v[2]) * 0.5f;
            }
        }
    }
    do {
        for (y = 0; y < height; ++y) {
            for (x = width / 2; x >= 0; --x) {
                i = (y * width + x) * 2;
                if (marks[i] & 4)
                    fn_801A5D70(x, y, width, height, i, marks, vertices, grid, actor);
            }
            for (x = width / 2 + 1; x < width; ++x) {
                i = (y * width + x) * 2;
                if (marks[i] & 4)
                    fn_801A5D70(x, y, width, height, i, marks, vertices, grid, actor);
            }
        }
        for (i = 0; i < (height * width + width) * 2; i += 2) {
            if (marks[i] & 4)
                marks[i] |= 2;
        }
        changed = 0;
        for (i = 0; i < (height * width + width) * 2; i += 2) {
            if (marks[i] & 8) {
                marks[i] &= ~8;
                marks[i] |= 4;
                changed = 1;
            }
        }
    } while (changed);
    for (y = 0; y < height; ++y) {
        for (x = 0; x < width; ++x) {
            for (j = 0; j < 4; ++j) {
                crosses[j][0] = 0.0f;
                crosses[j][1] = 0.0f;
                crosses[j][2] = 0.0f;
                valid[j] = 0;
            }
            i = (y * width + x) * 2;
            neighbor = ((y - 1) * width + x) * 2;
            if (y - 1 >= 0) {
                edges[0][0] = vertices[neighbor].v[0] - vertices[i].v[0];
                edges[0][1] = vertices[neighbor].v[1] - vertices[i].v[1];
                edges[0][2] = vertices[neighbor].v[2] - vertices[i].v[2];
                valid[0] = 1;
            }
            neighbor = (y * width + (x - 1)) * 2;
            if (x - 1 >= 0) {
                edges[1][0] = vertices[neighbor].v[0] - vertices[i].v[0];
                edges[1][1] = vertices[neighbor].v[1] - vertices[i].v[1];
                edges[1][2] = vertices[neighbor].v[2] - vertices[i].v[2];
                valid[1] = 1;
            }
            neighbor = ((y + 1) * width + x) * 2;
            if (y + 1 < height) {
                edges[2][0] = vertices[neighbor].v[0] - vertices[i].v[0];
                edges[2][1] = vertices[neighbor].v[1] - vertices[i].v[1];
                edges[2][2] = vertices[neighbor].v[2] - vertices[i].v[2];
                valid[2] = 1;
            }
            neighbor = (y * width + (x + 1)) * 2;
            if (x + 1 < width) {
                edges[3][0] = vertices[neighbor].v[0] - vertices[i].v[0];
                edges[3][1] = vertices[neighbor].v[1] - vertices[i].v[1];
                edges[3][2] = vertices[neighbor].v[2] - vertices[i].v[2];
                valid[3] = 1;
            }
            if (valid[0] && valid[1])
                fn_800EA4BC(edges[0], edges[1], crosses[0]);
            if (valid[1] && valid[2])
                fn_800EA4BC(edges[1], edges[2], crosses[1]);
            if (valid[2] && valid[3])
                fn_800EA4BC(edges[2], edges[3], crosses[2]);
            if (valid[3] && valid[0])
                fn_800EA4BC(edges[3], edges[0], crosses[3]);
            normal[0] = crosses[0][0] + crosses[1][0] + crosses[2][0] + crosses[3][0];
            normal[1] = crosses[0][1] + crosses[1][1] + crosses[2][1] + crosses[3][1];
            normal[2] = crosses[0][2] + crosses[1][2] + crosses[2][2] + crosses[3][2];
            fn_800EA3D0(normal, normal);
            scale = 1.0f;
            for (k = 0; k < 14; ++k)
                scale += scale;
            normals[i].v[0] = normal[0] * scale;
            normals[i].v[1] = normal[1] * scale;
            normals[i].v[2] = normal[2] * scale;
        }
    }
    for (i = 0; i < mesh->count; i += 2) {
        vertices[i + 1] = vertices[i];
        normals[i + 1].v[0] = normals[i].v[0];
        normals[i + 1].v[1] = normals[i].v[1];
        normals[i + 1].v[2] = normals[i].v[2];
    }
    for (i = 1; i < mesh->count; i += 2) {
        normals[i].v[0] = -normals[i].v[0];
        normals[i].v[1] = -normals[i].v[1];
        normals[i].v[2] = -normals[i].v[2];
    }
    vertices = grid->vertices;
    {
        GridShortVec *positions = output->positions;
        for (i = 0; i < mesh->count; ++i) {
            positions[i].v[0] = vertices[i].v[0];
            positions[i].v[1] = vertices[i].v[1];
            positions[i].v[2] = vertices[i].v[2];
        }
        func_801BEF58(positions, mesh->count * 6);
    }
    func_801BD650();
}

extern unsigned int fn_801C84E0(float *, float *);

extern void fn_801A55DC(void *, unsigned int);

extern void fn_801A5588(unsigned int);

extern void fn_801A5590(void *, void *, void *);

extern void func_801BEF58(void *, unsigned int);

extern void func_801BD650(void);

extern float lbl_8030BFA4[][12];

void fn_801A6B70(void *actor, void *chain, void *meshes)
{
    struct Actor {
        unsigned char reserved_00[0x84];
        float *matrix;
        unsigned char reserved_88[0xe0];
        int enabled;
        unsigned char reserved_16c[0x10];
        unsigned int mask[8];
    };
    struct Link {
        float matrix[12];
        unsigned char reserved_30[0x54];
        struct Link *next;
        unsigned char reserved_88[0x18];
        struct { float x, y, z; } translation, saved_translation;
        unsigned char reserved_b8[0x14];
        float inverse_relative[12];
    };
    struct Vertex { short x, y, z, index; };
    struct MeshData {
        unsigned char reserved_00[0x14];
        void *blends;
        unsigned char count;
        unsigned char reserved_19[0xf];
        unsigned char format;
        unsigned char reserved_29[7];
        struct Vertex *vertices, *normals;
        unsigned short vertex_count, normal_count;
    };
    struct Mesh {
        unsigned int reserved_00;
        struct MeshData *data;
        unsigned int reserved_08;
        struct Mesh *next;
        unsigned char reserved_10[0x20];
        void *vertices;
        unsigned char reserved_34[4];
        void *normals;
    };
    float inverse[12], relative[12];
    struct MeshData *data;
    float *out;
    int i, j;
    void *buffer;
    struct Vertex *vertices;
    if (((struct Actor *)actor)->enabled == 0)
        return;
    fn_801C84E0(((struct Actor *)actor)->matrix, inverse);
    if (chain != 0) {
        out = lbl_8030BFA4[0];
        do {
            ((struct Link *)chain)->saved_translation = ((struct Link *)chain)->translation;
            fn_801C83C4(inverse, ((struct Link *)chain)->matrix, relative);
            fn_801C83C4(relative, ((struct Link *)chain)->inverse_relative, out);
            out += 12;
            chain = ((struct Link *)chain)->next;
        } while (chain != 0);
    }
    data = ((struct Mesh *)meshes)->data;
    fn_801A55DC(data->blends, data->count);
    i = 0;
    while (meshes != 0) {
        if (((struct Actor *)actor)->mask[i >> 5] & (0x80000000u >> (i & 31))) {
            data = ((struct Mesh *)meshes)->data;
            if (data->vertex_count != 0) {
                fn_801A5588((((unsigned int)data->format << 24) | ((unsigned int)data->format << 8)) | 0x00070007u);
                vertices = data->vertices;
                buffer = ((struct Mesh *)meshes)->vertices;
                for (j = 0; j < data->vertex_count; ++j) {
                    fn_801A5590((void *)(0xe0000000u + vertices[j].index * 48), &vertices[j], (char *)buffer + j * 6);
                }
                func_801BEF58(buffer, data->vertex_count * 6);
                fn_801A5588(0x32073207);
                vertices = data->normals;
                buffer = ((struct Mesh *)meshes)->normals;
                for (j = 0; j < data->normal_count; ++j) {
                    fn_801A5590((void *)(0xe0000000u + vertices[j].index * 48), &vertices[j], (char *)buffer + j * 6);
                }
                func_801BEF58(buffer, data->normal_count * 6);
                func_801BD650();
            }
        }
        meshes = ((struct Mesh *)meshes)->next;
        ++i;
    }
}

typedef struct ActorModelPackedVector {
    short x, y, z;
} ActorModelPackedVector;

typedef struct ActorModelIndexedVector {
    ActorModelPackedVector vector;
    short index;
} ActorModelIndexedVector;

typedef struct ActorModelVectorData {
    unsigned char reserved[0x30];
    ActorModelIndexedVector *positions;
    ActorModelIndexedVector *normals;
    unsigned short position_count;
    unsigned short normal_count;
} ActorModelVectorData;

typedef struct ActorModelVectorInstance {
    unsigned int flags;
    ActorModelVectorData *data;
    unsigned int reserved_08;
    struct ActorModelVectorInstance *next;
    unsigned char reserved_10[0x20];
    ActorModelPackedVector *positions;
    unsigned int reserved_34;
    ActorModelPackedVector *normals;
} ActorModelVectorInstance;

typedef struct ActorModelVectorMask {
    unsigned char reserved[0x17c];
    unsigned int mask[0];
} ActorModelVectorMask;

void fn_801A6D74(ActorModelVectorMask *actor, void *unused, ActorModelVectorInstance *instance)
{
    int index = 0;
    while (instance != 0) {
        if (actor->mask[index >> 5] & (0x80000000u >> (index & 31))) {
            ActorModelVectorData *data = instance->data;
            if (data->position_count != 0) {
                ActorModelIndexedVector *src = data->positions;
                ActorModelPackedVector *dst = instance->positions;
                int i;
                for (i = 0; i < data->position_count; i++) {
                    dst[i] = src[i].vector;
                }
                func_801BEF58(dst, data->position_count * 6);
                src = data->normals;
                dst = instance->normals;
                for (i = 0; i < data->normal_count; i++) {
                    dst[i] = src[i].vector;
                }
                func_801BEF58(dst, data->normal_count * 6);
                func_801BD650();
            }
        }
        instance = instance->next;
        index++;
    }
}

typedef struct ActorModelMaterialColor {
    unsigned char r, g, b, a;
} ActorModelMaterialColor;

typedef struct CoreEntry CoreEntry;

typedef struct _GXColor { unsigned char r, g, b, a; } GXColor;

typedef struct _GXLightObj {
    unsigned char field_0x0[0xc];
    GXColor color;
    float a0, a1, a2, k0, k1, k2;
    float posX, posY, posZ;
    float dirX, dirY, dirZ;
} GXLightObj;

extern unsigned char *lbl_803381B0;

extern const float lbl_8020DD20, lbl_8020DD24;

extern void fn_800E0830(unsigned char *, CoreEntry *, float *);

extern void fn_800E09D8(unsigned char *, float *, float *, float *);

extern void fn_801EB688(int, ActorModelMaterialColor);

extern void fn_801EB77C(int, ActorModelMaterialColor);

extern void GXInitLightColor(GXLightObj *, GXColor);

extern void GXInitLightDir(GXLightObj *, float, float, float);

extern void GXInitLightAttn(GXLightObj *, float, float, float, float, float, float);

extern void GXInitLightPos(GXLightObj *, float, float, float);

extern void fn_801EB60C(GXLightObj *, unsigned int);

extern void fn_801EB8B4(int, unsigned char, int, int, unsigned int, int, int);

extern void fn_801EB870(unsigned char);

void fn_801A6E94(void *actor, void *entry)
{
    float input[4];
    float first[4];
    float second[4];
    GXLightObj light0;
    GXLightObj light1;
    union { ActorModelMaterialColor material; GXColor gx; } colors[2][3];
    unsigned char *a = actor;
    unsigned char *parent = *((unsigned char **) (a + 0x250));
    int enabled;
    if (parent != 0)
    {
        fn_800E0830(parent, entry, input);
        fn_800E09D8(parent, input, first, second);
    }
    else
    {
        fn_800E0830(a, entry, input);
        fn_800E09D8(a, input, first, second);
    }
    if ((*((int *) (a + 0x8c))) & 0x100)
    {
        colors[0][0].material.g = (((*((unsigned int *) (lbl_803381B0 + 0xa9c))) & 0x1000000) || ((*((unsigned int *) (lbl_803381B0 + 0xa70))) & 0x8000800)) ? (255) : (0);
        colors[0][0].material.r = 128;
        colors[0][0].material.b = 0;
        colors[0][0].material.a = 0;
        colors[0][1].material.r = 255;
        colors[0][1].material.g = 255;
        colors[0][1].material.b = 0;
        colors[0][1].material.a = 0;
        colors[0][2].material.r = 128;
        colors[0][2].material.g = 0;
        colors[0][2].material.b = 0;
        colors[0][2].material.a = 0;
        if ((*((int *) (a + 0x8c))) & 0x10)
        {
            colors[1][0].material = *((ActorModelMaterialColor *) (lbl_803381B0 + 0x1dd0));
            colors[1][1].material = *((ActorModelMaterialColor *) (a + 0x274));
            colors[1][2].material = *((ActorModelMaterialColor *) (((unsigned char *) entry) + 0x24));
        }
        else
        {
            colors[1][0].material = colors[0][0].material;
            colors[1][1].material = colors[0][1].material;
            colors[1][2].material = colors[0][2].material;
        }
    }
    else
    {
        {
            colors[0][0].material = *((ActorModelMaterialColor *) (lbl_803381B0 + 0x1dd0));
            colors[0][1].material = *((ActorModelMaterialColor *) (a + 0x274));
            colors[0][2].material = *((ActorModelMaterialColor *) (((unsigned char *) entry) + 0x24));
            colors[1][1].material = colors[0][1].material;
            colors[1][0].material = colors[0][0].material;
            colors[1][2].material = colors[0][2].material;
        }
    }
    fn_801EB688(4, colors[0][0].material);
    fn_801EB77C(4, colors[0][1].material);
    GXInitLightColor(&light0, colors[0][2].gx);
    GXInitLightDir(&light0, 0.0f, 0.0f, 0.0f);
    GXInitLightAttn(&light0, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    GXInitLightPos(&light0, first[0], first[1], first[2]);
    fn_801EB688(5, colors[1][0].material);
    fn_801EB77C(5, colors[1][1].material);
    GXInitLightColor(&light1, colors[1][2].gx);
    GXInitLightDir(&light1, 0.0f, 0.0f, 0.0f);
    GXInitLightAttn(&light1, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    GXInitLightPos(&light1, second[0], second[1], second[2]);
    fn_801EB60C(&light0, 1);
    fn_801EB60C(&light1, 2);
    if ((*((int *) (a + 0x8c))) & 0x100)
    {
        enabled = 1;
        if ((*((int *) (a + 0x8c))) & 0x10)
        {
            enabled = 0;
        }
        fn_801EB8B4(4, 1, 0, 0, 1, 1, 1);
        fn_801EB8B4(5, enabled, 0, 0, 2, 1, 1);
    }
    else
    {
        unsigned char enabled;
        if ((*((int *) (a + 0x8c))) & 0x20)
        {
            enabled = 1;
        }
        else
        {
            enabled = 0;
        }
        fn_801EB8B4(4, enabled, 0, 0, 1, 1, 1);
        fn_801EB8B4(5, enabled, 0, 0, 2, 1, 1);
    }
    fn_801EB870(2);
}

typedef struct ActorModelMaterialState {
    unsigned char reserved[0x274];
    ActorModelMaterialColor material_color;
} ActorModelMaterialState;

extern void fn_801EB77C(int, ActorModelMaterialColor);

extern void fn_801EB870(unsigned char);

extern void fn_801EB8B4(int, unsigned char, int, int, unsigned int, int, int);

void fn_801A71E4(ActorModelMaterialState* actor, void* unused)
{
    ActorModelMaterialColor color = actor->material_color;
    fn_801EB77C(4, color);
    fn_801EB8B4(4, 0, 0, 0, 0, 0, 2);
    fn_801EB870(1);
}

extern void fn_801ED970(int, int, int, int);

extern void fn_801EDA1C(int, int, int);

extern void fn_801C8490(float *, float *);

extern void fn_800EA148(float *);

extern void fn_801EE044(void *, unsigned int);

extern void fn_801EE094(void *, unsigned int);

extern void fn_801EE0E4(unsigned int);

extern void fn_801E9120(void);

extern void fn_801E8730(int, int);

extern void fn_801E9158(int, int, int, int, unsigned char);

extern void fn_801E9B44(int, void *, unsigned char);

extern void fn_801EA9B8(int);

extern void fn_801A7560(void *, unsigned char *);

extern void fn_801EDC8C(void *, unsigned int);

extern void fn_801A4E04(void *, void *);

extern void fn_801A7C94(void *, unsigned char *);

void fn_801A723C(void *actor, void *mesh, void *view, int direct, int skip_material)
{
    struct Actor {
        unsigned char reserved_00[0x84];
        float *matrix;
        unsigned int reserved_88, flags;
        unsigned char reserved_90[0xe8];
        int render_flags;
        unsigned int mask[8];
        unsigned char reserved_19c[0x125];
        unsigned char kind;
    };
    struct MeshData {
        unsigned char reserved_00[0x10];
        void *colors;
        unsigned char reserved_14[6];
        unsigned short count;
        unsigned char *materials;
        unsigned int flags;
        unsigned char reserved_24[4];
        unsigned char format;
        unsigned char reserved_29[7];
        void *vertices, *normals;
    };
    struct Mesh {
        unsigned int reserved_00;
        struct MeshData *data;
        unsigned int reserved_08;
        struct Mesh *next;
        unsigned char reserved_10[0x20];
        void *vertices, *extra_vertices, *normals;
    };
    float matrix[12], normal[12], inverse[12];
    struct Actor *a = actor;
    struct MeshData *data;
    unsigned char *material, *commands;
    unsigned int j, count;
    short i;
    int depth, write;

    if (a->flags & 0x10)
        fn_801ED970(1, 4, 5, 0);
    depth = 1;
    write = 1;
    if (a->render_flags & 2)
        depth = 0;
    if (a->render_flags & 1)
        write = 0;
    fn_801EDA1C(depth, 3, write);
    fn_801C83C4(view, a->matrix, matrix);
    fn_801C84E0(matrix, inverse);
    fn_801C8490(inverse, normal);
    fn_800EA148(matrix);
    fn_800EA148(normal);
    fn_801EE044(matrix, 0);
    fn_801EE094(normal, 0);
    fn_801EE0E4(0);
    fn_801E9120();
    fn_801E8730(9, 3);
    fn_801E8730(10, 3);
    fn_801E8730(13, 3);
    fn_801E9158(0, 10, 0, 3, 14);
    fn_801E9158(0, 13, 1, 2, 15);
    i = 0;
    while (mesh != 0) {
        if (a->mask[i >> 5] & (0x80000000u >> (i & 31))) {
            data = ((struct Mesh *)mesh)->data;
            if (direct) {
                fn_801E9B44(9, data->vertices, 6);
                fn_801E9B44(10, data->normals, 6);
                fn_801E9B44(13, data->colors, 4);
            } else {
                fn_801E9B44(9, ((struct Mesh *)mesh)->vertices, 6);
                fn_801E9B44(10, ((struct Mesh *)mesh)->normals, 6);
                fn_801E9B44(13, data->colors, 4);
            }
            if (a->kind == 2)
                fn_801E9158(0, 9, 1, 3, 0);
            else
                fn_801E9158(0, 9, 1, 3, data->format);
            if (data->flags & 1)
                fn_801EA9B8(2);
            else
                fn_801EA9B8(0);
            count = data->count;
            material = data->materials;
            for (j = 0; j < count; ++j) {
                if (!skip_material)
                    fn_801A7560(actor, material);
                commands = material + 0x20;
                fn_801EDC8C(commands, *(unsigned int *)(material + 0x18));
                material = commands + *(unsigned int *)(material + 0x18);
            }
            if (a->flags & 0x400) {
                fn_801A4E04(actor, mesh);
                fn_801E9B44(9, ((struct Mesh *)mesh)->extra_vertices, 6);
                fn_801EA9B8(1);
                count = data->count;
                material = data->materials;
                for (j = 0; j < count; ++j) {
                    if (!skip_material)
                        fn_801A7C94(actor, material);
                    commands = material + 0x20;
                    fn_801EDC8C(commands, *(unsigned int *)(material + 0x18));
                    material = commands + *(unsigned int *)(material + 0x18);
                }
            }
        }
        mesh = ((struct Mesh *)mesh)->next;
        ++i;
    }
}

extern void func_801BEECC(void *, unsigned int);

extern void fn_801EBC08(void *, void *, unsigned short, unsigned short, unsigned int, int, int, unsigned char);

extern void fn_801ECA18(int, void *, int);

extern void fn_801ECB78(int, int, int);

extern void fn_801E9BE0(int, int, int, int, int, int);

extern void fn_801EC1F8(void *, int);

extern void fn_801ECCF4(int, int, int);

extern void fn_801ECE78(int, int, int, int, int);

extern void fn_801EE11C(float *, int, int);

extern void fn_801C8984(float *, float, float, float, float, float, float);

extern void fn_801ED44C(int, int, int, int);

extern void fn_801ED058(int, int, int, int, int);

extern void fn_801ED0E0(int, int, int, int, int, int);

extern void fn_801ED09C(int, int, int, int, int);

extern void fn_801ED148(int, int, int, int, int, int);

extern void fn_801A8B38(int, int);

extern void fn_801EDA50(int);

extern void fn_801ED374(int, unsigned char, int, int, unsigned char);

extern void fn_801E9EB0(int);

extern void fn_801ED624(unsigned char);

extern void fn_801ECE08(int);

void fn_801A7560(void *actor, unsigned char *material)
{
    float projection[12];
    float projected[12];
    float indirect_matrix[6];
    unsigned char *a = actor;
    int texgens = 0, indirect = 0, texmap = 0;
    int matrix_id = 30;
    int color, operation;
    int texture, stages;
    int mode;
    struct Remap {
        unsigned char reserved[0x2ac];
        signed char from[8];
        unsigned char to[8];
        unsigned char reserved_2bc[3];
        signed char count;
    };
    short i;
    if (*(unsigned int *)(a + 0x8c) & 0x10) {
        color = (*(unsigned int *)(a + 0x8c) & 0x100) ? 5 : 4;
        operation = 0;
    } else {
        color = 255;
        operation = 3;
    }
    texture = material[0xc];
    for (i = 0; i < ((struct Remap *)a)->count; ++i) {
        if (texture == ((struct Remap *)a)->from[i])
            texture = ((struct Remap *)a)->to[i];
    }
    if (*(unsigned int *)(a + 0x178) & 8) {
        func_801BEECC(*(void **)(a + 0x154), a[0x158] * a[0x158] * 2);
        fn_801EBC08(a + 0x134, *(void **)(a + 0x154), a[0x158], a[0x158], 3, 1, 1, 0);
        indirect_matrix[0] = 0.5f;
        indirect_matrix[1] = 0.0f;
        indirect_matrix[2] = 0.0f;
        indirect_matrix[3] = 0.0f;
        indirect_matrix[4] = 0.5f;
        indirect_matrix[5] = 0.0f;
        fn_801ECA18(1, indirect_matrix, 0);
        fn_801ECB78(0, 0, 0);
        fn_801E9BE0(0, 1, 4, 60, 0, 125);
        fn_801EC1F8(a + 0x134, 0);
        fn_801ECCF4(0, 0, 0);
        fn_801ECE78(0, 0, 1, 0, 1);
        texmap = 1;
        indirect = 1;
        texgens = 1;
    }
    mode = 0;
    if (*(unsigned int *)(a + 0x178) & 0x10)
        mode = 0x10;
    if (*(unsigned int *)(a + 0x178) & 0x40)
        mode = 0x40;
    switch (mode) {
    case 0x10:
        matrix_id = 34;
        fn_800EA148((float *)(a + 0x27c));
        fn_801EE11C((float *)(a + 0x27c), 30, 1);
        fn_801E9BE0(texgens, 1, 4, 30, 0, 125);
        break;
    case 0x40:
        fn_801C8984(projection, *(float *)(lbl_803381B0 + 0x1b68), 1.3333334f,
                   0.5f, -0.5f, 0.5f, 0.5f);
        matrix_id = 34;
        fn_801C83C4((float *)(lbl_803381B0 + 0x1a58), *(float **)(a + 0x84), projected);
        fn_801C83C4(projection, projected, projected);
        fn_800EA148(projected);
        fn_801EE11C(projected, 30, 0);
        fn_801E9BE0(texgens, 0, 0, 30, 0, 125);
        break;
    default:
        fn_801E9BE0(texgens, 1, 4, 60, 0, 125);
        break;
    }
    if (*(unsigned int *)(a + 0x178) & 0x40)
        fn_801EC1F8(a + 0x114, texmap);
    else
        fn_801EC1F8(*(unsigned char **)(a + 0x10c) + texture * 32, texmap);
    if (*(unsigned int *)(a + 0x178) & 0x80) {
        fn_801ED44C(0, texgens, texmap, 4);
        ++texmap;
        stages = 2;
        fn_801ED058(0, 8, 15, 15, 10);
        ++texgens;
        fn_801ED0E0(0, 0, 0, 0, 1, 0);
        fn_801ED09C(0, 7, 0, 4, 7);
        fn_801ED148(0, 0, 0, 0, 1, 0);
        fn_801ED44C(1, 255, 255, 5);
        fn_801ED058(1, 10, 15, 15, 0);
        fn_801ED0E0(1, 1, 0, 0, 1, 0);
        fn_801ED09C(1, 7, 0, 4, 7);
        fn_801ED148(1, 0, 0, 0, 1, 0);
    } else {
        fn_801ED44C(0, texgens, texmap, color);
        ++texmap;
        fn_801A8B38(0, operation);
        ++texgens;
        stages = 1;
    }
    if (material[0xb] & 4) {
        *(unsigned int *)(a + 0x178) |= 0x400;
        if (*(unsigned int *)(a + 0x178) & 8) {
            fn_801ECB78(indirect, 0, 0);
            fn_801E9BE0(texgens, 1, 4, 60, 0, 125);
            fn_801EC1F8(a + 0x134, texmap);
            fn_801ECCF4(indirect, texgens, texmap);
            ++texgens;
            ++texmap;
            fn_801ECE78(stages, indirect, 1, 0, 1);
            ++indirect;
        }
        fn_801EDA50(0);
        fn_801ED374(4, material[0x14], 1, 4, 255);
        fn_801EC1F8(*(unsigned char **)(a + 0x10c) + material[0xe] * 32, texmap);
        if ((*(unsigned int *)(a + 0x178) & 0x30) == 0x10) {
            fn_800EA148((float *)(a + 0x27c));
            fn_801EE11C((float *)(a + 0x27c), matrix_id, 1);
            fn_801E9BE0(texgens, 1, 4, matrix_id, 0, 125);
        } else {
            fn_801E9BE0(texgens, 1, 4, 60, 0, 125);
        }
        fn_801ED44C(stages, texgens, texmap, 255);
        ++texmap;
        fn_801A8B38(stages, 0);
        ++texgens;
        ++stages;
    } else {
        fn_801EDA50(1);
        fn_801ED374(7, 0, 0, 7, 0);
    }
    if (*(unsigned int *)(a + 0x8c) & 0x100) {
        fn_801EC1F8(lbl_803381B0 + 0x670, texmap);
        fn_801E9BE0(texgens, 10, 19, 60, 0, 125);
        fn_801ED44C(stages, texgens, texmap, 255);
        ++texmap;
        ++texgens;
        fn_801ED058(stages, 15, 8, 0, 15);
        fn_801ED0E0(stages, 0, 0, 0, 1, 0);
        fn_801ED09C(stages, 7, 4, 0, 7);
        fn_801ED148(stages, 0, 0, 0, 1, 0);
        ++stages;
    }
    if ((*(unsigned int *)(a + 0x8c) & 0x210) == 0x200) {
        fn_801EC1F8(lbl_803381B0 + 0x690, texmap);
        fn_801E9BE0(texgens, 10, 20, 60, 0, 125);
        fn_801ED44C(stages, texgens, texmap, 255);
        ++texgens;
        fn_801ED058(stages, 8, 15, 15, 0);
        fn_801ED0E0(stages, 0, 0, 0, 1, 0);
        fn_801ED09C(stages, 7, 4, 0, 7);
        fn_801ED148(stages, 0, 0, 0, 1, 0);
        ++stages;
    }
    fn_801E9EB0((unsigned char)texgens);
    fn_801ED624((unsigned char)stages);
    fn_801ECE08((unsigned char)indirect);
}

extern unsigned char *lbl_803381B0;

extern void fn_801EC1F8(void *, int);

extern void fn_801E9BE0(int, int, int, int, int, int);

extern void fn_801ED44C(int, int, int, int);

extern void fn_801A8B38(int, int);

extern void fn_801EDA50(int);

extern void fn_801ED374(int, unsigned char, int, int, unsigned char);

extern void fn_801E9EB0(int);

extern void fn_801ED624(unsigned char);

extern void fn_801ECE08(int);

void fn_801A7C94(void *actor, unsigned char *material)
{
    int texture;
    int operation;
    int texgens;
    unsigned char stages;

    if (*(unsigned int *)((char *)actor + 0x8c) & 0x10) {
        texture = 5;
        operation = 0;
    } else {
        texture = 255;
        operation = 3;
    }
    texgens = 1;
    stages = 1;
    fn_801EC1F8(lbl_803381B0 + 0x6f0, 0);
    fn_801E9BE0(0, 1, 4, 60, 0, 125);
    fn_801ED44C(0, 0, 0, texture);
    fn_801A8B38(0, operation);
    if (material[0xb] & 4) {
        do {
            texgens = 2;
            stages = 2;
            *(unsigned int *)((char *)actor + 0x178) |= 0x400;
            fn_801EDA50(0);
            fn_801ED374(4, material[0x14], 1, 4, 255);
            fn_801EC1F8(*(unsigned char **)((char *)actor + 0x10c) + material[0xe] * 32, 1);
            fn_801E9BE0(1, 1, 4, 60, 0, 125);
            fn_801ED44C(1, 1, 1, 255);
        } while (0);
        fn_801A8B38(1, 0);
    } else {
        fn_801EDA50(1);
        fn_801ED374(7, 0, 0, 7, 0);
    }
    fn_801E9EB0(texgens);
    fn_801ED624(stages);
    fn_801ECE08(0);
}

extern unsigned char* lbl_803381B0;
extern void fn_801EDE70(void *, int);
extern void fn_801EDA1C(int, int, int);
extern void fn_801EDA50(int);
extern void fn_801EA9B8(int);
extern void fn_801ED374(int, unsigned char, int, int, unsigned char);
extern void fn_801ED970(int, int, int, int);

void fn_801A7E04(void)
{
    fn_801EDE70(lbl_803381B0 + 0x1A18, 0);
    fn_801EDA1C(1, 3, 1);
    fn_801EDA50(1);
    fn_801EA9B8(0);
    fn_801ED374(7, 0, 0, 7, 0);
    fn_801ED970(0, 1, 0, 0);
}

void fn_801A7E7C(void *actor, int size, int speed0, int speed1, int amplitude0, int amplitude1)
{
    extern double func_801B5398(double);
    unsigned char *base = actor;
    int x, y, offset;
    short angle, angle1;
    unsigned char a, b;
    double amplitude;

    *(unsigned int *)(base + 0x178) |= 8;
    *(unsigned char **)(base + 0x154) = *(unsigned char **)(base + 0x78c);
    base[0x158] = size;
    *(short *)(base + 0x15c) += speed0;
    *(short *)(base + 0x15e) += speed1;
    if (*(short *)(base + 0x15c) > 359)
        *(short *)(base + 0x15c) -= 360;
    if (*(short *)(base + 0x15e) > 359)
        *(short *)(base + 0x15e) -= 360;
    for (x = 0; x < base[0x158]; ++x) {
        angle = *(short *)(base + 0x15c) + x * (360 / base[0x158]);
        if (angle > 359)
            angle -= 360;
        amplitude = amplitude0;
        amplitude = amplitude * func_801B5398((float)angle * 3.1415927f / 180.0f) + 128.0;
        a = (int)amplitude;
        angle1 = *(short *)(base + 0x15e) + x * (360 / base[0x158]);
        if (angle1 > 359)
            angle1 -= 360;
        amplitude = amplitude1;
        amplitude = amplitude * func_801B5398((float)angle1 * 3.1415927f / 180.0f) + 128.0;
        b = (int)amplitude;
        for (y = 0; y < base[0x158]; ++y) {
            offset = ((y % 4) + (y / 4) * 16 + (x % 4) * 4 + ((x / 4) << 2) * base[0x158]) * 2;
            *(unsigned char *)(offset + *(unsigned int *)(base + 0x154)) = a;
            (*(unsigned char **)(base + 0x154))[offset + 1] = b;
        }
    }
}

extern int fn_8019D630(void);

void fn_801A80F8(void *actor, int size, int mod_x, int mod_y, int range_x, int range_y)
{
    struct TextureState {
        unsigned char reserved_0[0x154];
        unsigned char *data;
        unsigned char size;
        unsigned char reserved_159[0x1f];
        unsigned int flags;
        unsigned char reserved_17c[0x610];
        unsigned char *source;
    };
    struct TextureState *state = actor;
    int x, y, offset;
    state->flags |= 8;
    state->data = state->source;
    state->size = size;
    for (y = 0; y < size; ++y) {
        for (x = 0; x < state->size; ++x) {
            offset = ((x % 4) + (x / 4) * 16 + (y % 4) * 4 + ((y / 4) << 2) * state->size) * 2;
            *(unsigned char *)(offset + (unsigned int)state->data) += (signed char)fn_8019D630() % mod_x;
            state->data[offset+1] += (signed char)fn_8019D630() % mod_y;
            if (*(unsigned char *)(offset + (unsigned int)state->data) > 128 + range_x)
                *(unsigned char *)(offset + (unsigned int)state->data) = range_x - 128;
            if (*(unsigned char *)(offset + (unsigned int)state->data) < 128 - range_x)
                *(unsigned char *)(offset + (unsigned int)state->data) = -128 - range_x;
            if (state->data[offset+1] > 128 + range_y)
                state->data[offset+1] = range_y - 128;
            if (state->data[offset+1] < 128 - range_y)
                state->data[offset+1] = -128 - range_y;
        }
        size = state->size;
    }
}

extern void fn_801ECE30(int);

void fn_801A829C(void)
{
    fn_801ECE08(0);
    fn_801ECE30(0);
    fn_801ECE30(1);
}

extern int fn_800EA708(void **, int, int);

extern int fn_801A8614(float *);

extern int fn_800058E8(float *, float);

extern int fn_801A47E4(float *, float);

extern int fn_800EAC14(float *, float);

void fn_801A82D0(void)
{
    struct Vector { float x, y, z; };
    struct Actor {
        unsigned char reserved_00[0x60];
        float position[3];
        unsigned char reserved_6c[0x20];
        unsigned int flags;
        unsigned char reserved_90[0x1c4];
        float *matrix;
        unsigned char reserved_258[0xe4];
        float radius;
        unsigned char reserved_340[0x450];
        unsigned int extra_flags;
        unsigned char reserved_794[0x34];
    };
    struct Effect {
        unsigned char reserved_00[0x40];
        struct Vector position;
        unsigned char reserved_4c[0x40];
        float *matrix;
        float scale[3];
        unsigned char reserved_9c[0x34];
        unsigned int flags;
        unsigned char reserved_d4[0x18];
        float width, height;
        unsigned char reserved_f4[0x168];
        float *matrix2;
        unsigned char reserved_260[0x128];
    };
    void *actors[256];
    struct Vector position;
    struct Actor *actor;
    struct Effect *effect;
    int i, count;
    int parity = *(unsigned int *)(lbl_803381B0 + 0xb4) & 1;
    unsigned int *mask = (unsigned int *)(lbl_803381B0 + 0x4c2e0);
    float radius, width, height;

    count = fn_800EA708(actors, 1, 0);
    for (i = 0; i < count; ++i) {
        if ((i & 1) != parity) {
            actor = actors[i];
            fn_801C8A50(actor->matrix, actor->position, (float *)&position);
            actor->flags &= ~0x80u;
            if (!(actor->flags & 0x40)) {
                if (fn_801A8614((float *)&position))
                    actor->flags |= 0x80;
                else if (fn_800058E8((float *)&position, actor->radius))
                    actor->flags |= 0x80;
                else if (fn_801A47E4((float *)&position, actor->radius))
                    actor->flags |= 0x80;
                else if ((actor->extra_flags & 0x1000400) &&
                         fn_800EAC14((float *)&position, 1200.0f))
                    actor->flags |= 0x80;
            }
        }
    }
    for (i = 0; (unsigned int)i < *(unsigned int *)(lbl_803381B0 + 0x40); ++i) {
        if ((i & 1) != parity) {
            actor = &(*(struct Actor **)(lbl_803381B0 + 0xc))[i];
            if (actor->flags & 1) {
                fn_801C8A50(actor->matrix, actor->position, (float *)&position);
                actor->flags &= ~0x80u;
                if (!(actor->flags & 0x40)) {
                    if (fn_801A8614((float *)&position) ||
                        fn_800058E8((float *)&position, actor->radius) ||
                        fn_801A47E4((float *)&position, actor->radius))
                        actor->flags |= 0x80;
                }
            }
        }
    }
    for (i = 0; (unsigned int)i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
        if ((i & 1) != parity && ((mask[i >> 5] >> (i & 31)) & 1)) {
            effect = &(*(struct Effect **)(lbl_803381B0 + 0x10))[i];
            position = effect->position;
            if (effect->flags & 0x10)
                fn_801C8A50(effect->matrix, (float *)&effect->position, (float *)&position);
            if (effect->flags & 0x40)
                fn_801C8A50(effect->matrix2, (float *)&effect->position, (float *)&position);
            width = effect->width * effect->scale[0] * effect->scale[2];
            height = effect->height * effect->scale[1] * effect->scale[2];
            radius = func_801B5900(width * width + height * height);
            effect->flags &= ~0x200000u;
            if (!(effect->flags & 0x100000)) {
                effect->flags |= 0x200000;
                if (!fn_801A8614((float *)&position) &&
                    !fn_800058E8((float *)&position, radius) &&
                    !fn_801A47E4((float *)&position, radius) &&
                    !fn_800EAC14((float *)&position, 1200.0f))
                    effect->flags &= ~0x200000u;
            }
        }
    }
}

int fn_801A8614(float *position)
{
    struct Bounds {
        unsigned int flags;
        float center[3];
        unsigned char reserved[12];
        float extent[3];
    };
    struct BoundsState {
        unsigned char reserved[0x1de8];
        struct Bounds *entries[2];
        signed char indices[2];
        signed char used;
    };
    short i;
    for (i = 0; i < ((struct BoundsState *)lbl_803381B0)->used; ++i) {
        struct Bounds *box = ((struct BoundsState *)lbl_803381B0)->entries[i];
        if (box->center[0] - box->extent[0] <= position[0] &&
            position[0] <= box->center[0] + box->extent[0] &&
            box->center[1] - box->extent[1] <= position[1] &&
            position[1] <= box->center[1] + box->extent[1] &&
            box->center[2] - box->extent[2] <= position[2] &&
            position[2] <= box->center[2] + box->extent[2])
            return 0;
    }
    return 1;
}

extern int fn_800DDBAC(int, void *, void **, short *);

void fn_801A86EC(float *position)
{
    struct Bounds {
        unsigned int flags;
        float center[3];
        unsigned char reserved_10[12];
        float extent[3];
        unsigned char reserved_28[0x38];
    };
    struct SelectionState {
        unsigned char reserved_0[0xa70];
        unsigned int flags;
        unsigned char reserved_a74[0x74];
        unsigned int mask[(0x1de8-0xae8)/4];
        struct Bounds *entries[2];
        signed char indices[2];
        signed char used;
    };
    void *table;
    short count, i;
    if (((struct SelectionState *)lbl_803381B0)->flags & 0x80000)
        return;
    fn_800DDBAC(6, 0, &table, &count);
    ((struct SelectionState *)lbl_803381B0)->used = 0;
    for (i = 0; i < count; ++i) {
        struct Bounds *box = &((struct Bounds *)table)[i];
        if ((box->flags & 1) &&
            box->center[0] - box->extent[0] <= position[0] &&
            position[0] <= box->center[0] + box->extent[0] &&
            box->center[1] - box->extent[1] <= position[1] &&
            position[1] <= box->center[1] + box->extent[1] &&
            box->center[2] - box->extent[2] <= position[2] &&
            position[2] <= box->center[2] + box->extent[2]) {
            struct SelectionState *state = (struct SelectionState *)lbl_803381B0;
            state->entries[state->used] = box;
            state->indices[state->used] = i;
            ++((struct SelectionState *)lbl_803381B0)->used;
            ((struct SelectionState *)lbl_803381B0)->mask[i >> 5] |= 0x80000000u >> (i & 31);
            if (((struct SelectionState *)lbl_803381B0)->used > 1)
                break;
        } else {
            ((struct SelectionState *)lbl_803381B0)->mask[i >> 5] &= ~(0x80000000u >> (i & 31));
        }
    }
}

extern int fn_800DDBAC(int, void*, void**, short*);

extern unsigned char* lbl_803381B0;

void fn_801A8898(int index)
{
    void* table;
    short count;
    unsigned char* entry;

    fn_800DDBAC(6, 0, &table, &count);
    entry = (unsigned char*)table + index * 0x60;
    if (*(unsigned int*)entry & 1) {
        unsigned char* state = lbl_803381B0;
        *(void**)(state + 0x1DE8) = entry;
        state[0x1DF0] = index;
        lbl_803381B0[0x1DF2] = 1;
    }
}

void fn_801A8904(int index)
{
    struct SelectionState {
        unsigned char reserved[0x1DE8];
        void* entries[2];
        signed char indices[2];
        signed char used;
    };
    void* table;
    short count;
    unsigned char* entry;

    fn_800DDBAC(6, 0, &table, &count);
    entry = (unsigned char*)table + index * 0x60;
    if (*(unsigned int*)entry & 1) {
        struct SelectionState* state = (struct SelectionState*)lbl_803381B0;
        state->entries[state->used] = entry;
        state->indices[state->used] = index;
        ++((struct SelectionState*)lbl_803381B0)->used;
    }
}

void fn_801A8990(void *actor)
{
    struct Bounds {
        unsigned int flags;
        float center[3];
        unsigned char reserved_10[12];
        float extent[3];
        unsigned char reserved_28[0x38];
    };
    struct ActorBounds {
        unsigned char reserved_00[0x19c];
        float position[3];
        unsigned char reserved_1a8[0x114];
        signed char indices[2];
        signed char used;
    };
    void *table;
    short count;
    short i;
    struct ActorBounds *state = actor;
    fn_800DDBAC(6, 0, &table, &count);
    state->used = 0;
    for (i = 0; i < count; ++i) {
        struct Bounds *box = &((struct Bounds *)table)[i];
        if ((box->flags & 1) &&
            box->center[0] - box->extent[0] <= state->position[0] &&
            state->position[0] <= box->center[0] + box->extent[0] &&
            box->center[1] - box->extent[1] <= state->position[1] &&
            state->position[1] <= box->center[1] + box->extent[1] &&
            box->center[2] - box->extent[2] <= state->position[2] &&
            state->position[2] <= box->center[2] + box->extent[2]) {
            state->indices[state->used] = i;
            if (++state->used > 1)
                break;
        }
    }
}

typedef struct ActorModelMotionVectors {
    unsigned char reserved[0x324];
    float position[3];
    float direction[3];
    float length;
    float horizontal_length;
} ActorModelMotionVectors;

extern float fn_800E906C(float *vector);

extern float func_801B5900(float value);

void fn_801A8ABC(ActorModelMotionVectors *actor, float *position, float *direction)
{
    actor->position[0] = position[0];
    actor->position[1] = position[1];
    actor->position[2] = position[2];
    actor->direction[0] = direction[0];
    actor->direction[1] = direction[1];
    actor->direction[2] = direction[2];
    actor->length = fn_800E906C(actor->direction);
    actor->horizontal_length = func_801B5900(actor->direction[0] * actor->direction[0] +
                                           actor->direction[2] * actor->direction[2]);
}

extern void fn_801ED058(int, int, int, int, int);

extern void fn_801ED09C(int, int, int, int, int);

extern void fn_801ED0E0(int, int, int, int, int, int);

extern void fn_801ED148(int, int, int, int, int, int);

void fn_801A8B38(int stage, int mode)
{
    int color, alpha;
    if (stage == 0) {
        color = 10;
        alpha = 5;
    } else {
        color = 0;
        alpha = 0;
    }
    switch ((unsigned int)mode) {
    case 1:
        fn_801ED058(stage, color, 8, 4, 15);
        fn_801ED0E0(stage, 0, 0, 0, 1, 0);
        fn_801ED09C(stage, 7, 7, 7, alpha);
        fn_801ED148(stage, 0, 0, 0, 1, 0);
        break;
    case 0:
        fn_801ED058(stage, 15, color, 8, 15);
        fn_801ED0E0(stage, 0, 0, 0, 1, 0);
        fn_801ED09C(stage, 7, alpha, 4, 7);
        fn_801ED148(stage, 0, 0, 0, 1, 0);
        break;
    case 3:
        fn_801ED058(stage, 15, 15, 15, 8);
        fn_801ED0E0(stage, 0, 0, 0, 1, 0);
        fn_801ED09C(stage, 7, 7, 7, 4);
        fn_801ED148(stage, 0, 0, 0, 1, 0);
        break;
    case 4:
        fn_801ED058(stage, 15, 15, 15, color);
        fn_801ED0E0(stage, 0, 0, 0, 1, 0);
        fn_801ED09C(stage, 7, 7, 7, alpha);
        fn_801ED148(stage, 0, 0, 0, 1, 0);
        break;
    case 2:
        fn_801ED058(stage, color, 15, 8, 8);
        fn_801ED0E0(stage, 0, 0, 0, 1, 0);
        fn_801ED09C(stage, 7, alpha, 4, 7);
        fn_801ED148(stage, 0, 0, 0, 1, 0);
        break;
    }
}

extern void *fn_800C513C(int, int, void *);

extern void fn_800EA618(void *, void *, int);

void fn_801A8D30(void *actor, float value)
{
    float position[3];
    unsigned char *effect;
    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    effect = fn_800C513C(14, 19, position);
    if (effect != 0) {
        fn_800EA618(effect + 0x258, actor, -1);
        *(float *)(effect + 0x98) = value;
        *(void **)((char *)actor + 0x774) = effect;
    }
}

extern void fn_8019CAC0(void *);

void fn_801A8DA8(void *actor)
{
    void *effect = *(void **)((char *)actor + 0x774);
    if (effect) {
        *(void **)((char *)actor + 0x774) = 0;
        fn_8019CAC0(effect);
    }
}

extern void fn_800D3580(void);
extern void fn_801A9400(void);

void fn_801A8DE0(void)
{
    fn_800D3580();
    fn_801A9400();
}

typedef struct ActorTextureImage {
    unsigned short height;
    unsigned short width;
    unsigned int format;
    void *image;
    unsigned int reserved_0c[2];
    unsigned int min_filter;
    unsigned int mag_filter;
    float lod_bias;
    unsigned char edge_lod;
    unsigned char min_lod;
    unsigned char max_lod;
    unsigned char unpacked;
} ActorTextureImage;

typedef struct ActorTextureDescriptor {
    ActorTextureImage *image;
    void *palette;
} ActorTextureDescriptor;

extern void fn_801A4BD8(void *);

extern ActorTextureDescriptor *fn_801EEEB0(void *, unsigned int);

extern void fn_801EBC08(void *, void *, unsigned short, unsigned short, unsigned int, int, int, unsigned char);

extern void fn_801EBEC4(void *, unsigned int, unsigned int, float, float, float, unsigned char, unsigned char, int);

void fn_801A8E04(void *resource, void *object, int repeat)
{
    ActorTextureDescriptor *descriptor;
    int wrap_s, wrap_t;
    if (repeat == 0) {
        wrap_s = 0;
        wrap_t = 0;
    } else {
        wrap_s = 1;
        wrap_t = 1;
    }
    fn_801A4BD8(resource);
    descriptor = fn_801EEEB0(resource, 0);
    fn_801EBC08(object, descriptor->image->image,
               descriptor->image->width, descriptor->image->height,
               descriptor->image->format, wrap_s, wrap_t, 0);
    fn_801EBEC4(object, descriptor->image->min_filter,
               descriptor->image->mag_filter,
               (float)descriptor->image->min_lod,
               (float)descriptor->image->max_lod,
               descriptor->image->lod_bias, 0, descriptor->image->edge_lod, 0);
}
