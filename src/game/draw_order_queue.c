#include "include_asm.h"

extern unsigned char *lbl_803381B0;
extern void fn_801C8C84(float *, float *, float *);
extern float fn_801C8D4C(float *, float *);

int fn_800D31B8(const float *position, int mode)
{
    float delta[3];
    float depth;

    fn_801C8C84((float *)position, (float *)(lbl_803381B0 + 0x19E8), delta);
    depth = fn_801C8D4C((float *)(lbl_803381B0 + 0x1B74), delta);
    if (mode == 1 && depth <= 1.0f)
        depth = 1.1f;
    if (depth > 1.0f) {
        int bucket = (unsigned short)(int)(depth * 0.1f);

        if (bucket > 0x400)
            bucket = 0x3FF;
        return bucket + 0x16;
    }
    return -1;
}

typedef struct DrawOrderNode {
    void *object;
    void (*callback)(void *);
    struct DrawOrderNode *next;
    unsigned int flags;
} DrawOrderNode;

extern unsigned char *lbl_803381B0;

void fn_800D3268(DrawOrderNode *node, void (*callback)(void *), int order, unsigned int flags)
{
    DrawOrderNode *bucket;

    if (order < 0)
        return;
    if (order > 0x415)
        order = 0x415;
    bucket = (DrawOrderNode *)(lbl_803381B0 + 0x4E1EC + order * 16);
    node->callback = callback;
    node->object = node;
    node->next = bucket->next;
    node->flags = flags;
    bucket->next = node;
}

extern void fn_801A8EF0(void);

extern void fn_800E23A0(int);

extern void fn_800D3440(int, int, unsigned int, unsigned int);

extern void fn_801A9188(void);

extern void fn_800E24E4(int);

extern void fn_801A9228(void);

extern void fn_801A92C8(void);

extern void fn_8000A7F0(void);

void fn_800D32AC(void)
{
    int mode;
    fn_801A8EF0();
    mode = 0;
    fn_800E23A0(0);
    if (*(unsigned int *)(lbl_803381B0 + 0xA9C) & 0x00400000)
        mode = 1;
    if (*(unsigned int *)(lbl_803381B0 + 0xA9C) & 0x00800000)
        mode = 2;
    if (*(unsigned int *)(lbl_803381B0 + 0xA9C) & 0x01000000)
        mode = 3;
    switch (mode) {
    case 1:
    case 2:
    case 3:
        fn_800D3440(0x415, 0x15, 0, 0x20000);
        fn_801A9188();
        fn_800D3440(0x415, 0x15, 0x20000, -1);
        fn_800E24E4(2);
        fn_801A9228();
        fn_801A92C8();
        fn_800D3440(0x15, 1, 0, -1);
        fn_800E24E4(0);
        fn_800E24E4(1);
        fn_800D3440(1, 0, 0, -1);
        break;
    case 0:
    default:
        fn_800D3440(0x415, 0x15, 0x40000, -1);
        fn_800E24E4(2);
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x20))
            fn_801A92C8();
        fn_800D3440(0x15, 1, 0x40000, -1);
        fn_800E24E4(0);
        fn_8000A7F0();
        fn_800D3440(0x415, 0x15, 0, 0x40000);
        if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x20)
            fn_801A92C8();
        fn_800D3440(0x15, 1, 0, 0x40000);
        fn_800E24E4(1);
        fn_800D3440(1, 0, 0, -1);
        break;
    }
}

void fn_800D3440(int first, int last, unsigned int exclude, unsigned int include)
{
    DrawOrderNode *node;

    node = (DrawOrderNode *)(lbl_803381B0 + 0x4E1EC + first * 16);
    while (node != (DrawOrderNode *)(lbl_803381B0 + 0x4E1EC + last * 16) && node != 0) {
        if (!(node->flags & 0x10000) && node->object != 0 &&
            !(node->flags & exclude) && (node->flags & include))
            node->callback(node->object);
        node = node->next;
    }
    node = (DrawOrderNode *)(lbl_803381B0 + 0x4E1EC + first * 16);
    while (node != (DrawOrderNode *)(lbl_803381B0 + 0x4E1EC + last * 16) && node != 0) {
        if ((node->flags & 0x10000) && node->object != 0 &&
            !(node->flags & exclude) && (node->flags & include))
            node->callback(node->object);
        node = node->next;
    }
}

void fn_800D3580(void)
{
    extern void memset_like(void *, int, int, ...);
    DrawOrderNode *node = (DrawOrderNode *)(lbl_803381B0 + 0x5233C);
    DrawOrderNode *previous;

    do {
        previous = node--;
        memset_like(previous, 0, 0x10);
        previous->next = node;
    } while (previous > (DrawOrderNode *)(lbl_803381B0 + 0x4E1EC));
    previous->next = 0;
}
