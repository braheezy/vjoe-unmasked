#include "include_asm.h"

extern void fn_8019CAC0(void *);

void fn_8011B2FC(void **list)
{
    int i;

    for (i = 0; i < 15; i++) {
        if (list[i]) {
            fn_8019CAC0(list[i]);
            list[i] = 0;
        }
    }
}

typedef struct MenuWidgetScaleNode {
    unsigned char pad00[0x98];
    float scale;
    unsigned char pad9C[0x222 - 0x9C];
    unsigned short resource;
} MenuWidgetScaleNode;

void fn_8011B354(MenuWidgetScaleNode **list, float scale, int unused)
{
    int i;

    for (i = 0; i < 15; i++) {
        float node_scale = scale;
        MenuWidgetScaleNode *node = *list++;

        if (node) {
            if (node->resource == 0x34C) {
                node_scale *= 1.5f;
            }
            node->scale = node_scale;
        }
    }
}

typedef struct MenuWidgetPositionNode {
    unsigned char pad00[0x40];
    float x, y;
} MenuWidgetPositionNode;

extern float lbl_80337828;

extern float func_801B5C1C(float);

void fn_8011B394(MenuWidgetPositionNode **list, float value, int mode)
{
    float base = -999.0f;
    int i;
    if (mode == 0) {
        lbl_80337828 -= 0.0872664600610733f;
        while (lbl_80337828 >= 3.1415927410125732f)
            lbl_80337828 -= 6.2831854820251465f;
        while (lbl_80337828 <= -3.1415927410125732f)
            lbl_80337828 += 6.2831854820251465f;
    }
    {
        MenuWidgetPositionNode **cursor = list;
        for (i = 0; i < 15; i++) {
            MenuWidgetPositionNode *node = *cursor++;
            if (node) {
                switch (mode) {
                case 0:
                default:
                    node->y = func_801B5C1C(lbl_80337828 + i * 0.5235987901687622f) * 10.0f + value;
                    break;
                case 1:
                    node->y = value;
                    break;
                case 2:
                    if (base == -999.0f)
                        base = node->x;
                    node->x = (node->x - base) + value;
                    break;
                }
            }
        }
    }
}

typedef struct MenuWidgetColorNode {
    unsigned char pad00[0xA8];
    float x, y, z, w;
    unsigned char padB8[0x10C - 0xB8];
    unsigned int flags;
    unsigned char pad110[0x222 - 0x110];
    unsigned short resource;
} MenuWidgetColorNode;

void fn_8011B53C(MenuWidgetColorNode **list, float x, float y, float z, float w)
{
    int i;
    for (i = 0; i < 15; ++i) {
        MenuWidgetColorNode *node = *list++;
        if (node) {
            node->x = x;
            node->y = y;
            node->z = z;
            node->w = w;
            if (w < 255.0f)
                node->flags = 0x01040100;
            else
                node->flags = 0;
            if (node->resource == 0x3A2 || node->resource == 0x34C) {
                if (node->x != 128.0f && node->y != 128.0f && node->z != 128.0f) {
                    node->x = 255.0f;
                    node->y = 255.0f;
                    node->z = 255.0f;
                }
            }
        }
    }
}

void fn_8011B5E0(MenuWidgetColorNode **list, float x, float y, float z, float w, unsigned short value)
{
    int i;
    for (i = 0; i < 15; ++i) {
        MenuWidgetColorNode *node = *list++;
        if (node) {
            node->x = x;
            node->y = y;
            node->z = z;
            node->w = w;
            if (w < 255.0f)
                node->flags = 0x01040100;
            else
                node->flags = 0;
            *(unsigned short *)((unsigned char *)node + 0x226) = value;
            if (node->resource == 0x3A2 || node->resource == 0x34C) {
                if (node->x != 128.0f && node->y != 128.0f && node->z != 128.0f) {
                    node->x = 255.0f;
                    node->y = 255.0f;
                    node->z = 255.0f;
                }
            }
        }
    }
}

typedef struct MenuGlyph {
    signed char character;
    unsigned char padding;
    unsigned short sprite;
    short offset;
    short width;
} MenuGlyph;

extern MenuGlyph *fn_8011B87C(int);
extern unsigned int func_801B8C2C(const signed char *);
extern void *fn_800C5228(int, int, float *, int);

void fn_8011B688(signed char *text, int x, int y, int layer, float scale, void **list)
{
    int i = 0;
    int count = func_801B8C2C(text);
    float position[3];
    void **cursor;
    if (i < count) {
        float depth = 0.0f;
        float space_width = 30.0f;
        float special_scale = 1.5f;
        cursor = list;
        do {
            float glyph_scale = scale;
            float current_x = x;
            int character = text[i];
            MenuGlyph *glyph;
            unsigned char *effect;
            position[0] = current_x;
            position[1] = y;
            position[2] = depth;
            if (character == ' ') {
                x = current_x + scale * space_width;
                goto next;
            }
            glyph = fn_8011B87C(character);
            if (!glyph)
                goto next;
            if (character == '#')
                glyph_scale *= special_scale;
            effect = fn_800C5228(glyph->sprite, 0, position, (unsigned short)layer);
            if (!effect)
                goto next;
            *(float *)(effect + 0x98) = glyph_scale;
            *(float *)(effect + 0x40) -= glyph->offset * scale;
            x = current_x + (92 - (glyph->offset + glyph->width)) * scale;
            if (list)
                *cursor = effect;
        next:
            ++i;
            ++cursor;
        } while (i < count);
    }
}

extern signed char lbl_8023AFCC[360];

MenuGlyph *fn_8011B87C(int character)
{
    MenuGlyph *entry = (MenuGlyph *)lbl_8023AFCC;
    int i;
    for (i = 0; i < 360; entry++, i += 8) {
        if (character == i[lbl_8023AFCC])
            return entry;
    }
    return 0;
}

extern unsigned char *lbl_803381B0;

void fn_8011B8BC(int kind)
{
    int i;
    unsigned int *active = (unsigned int *)(lbl_803381B0 + 0x4C2E0);
    for (i = 0; (unsigned int)i < *(unsigned int *)(lbl_803381B0 + 0x44); ++i) {
        if ((active[i >> 5] >> (i & 31)) & 1) {
            unsigned char *effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
            if (*(signed char *)(effect + 0xC9) == kind) {
                fn_8019CAC0(effect);
            }
        }
    }
}
