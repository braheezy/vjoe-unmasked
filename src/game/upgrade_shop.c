#include "include_asm.h"

extern void (*lbl_8023B7EC[])(void *);

void fn_8011C8E8(void *object) {
    lbl_8023B7EC[((unsigned char *)object)[0x90]](object);
}

extern unsigned char lbl_802C6280[];

extern unsigned char *lbl_803381B0;

extern unsigned short lbl_80204EC8[][6];

extern unsigned short lbl_802D93B8[][8];

extern unsigned short lbl_802D93EC[], lbl_802D93FC[], lbl_802D940C[];

extern unsigned short lbl_802D941C[], lbl_802D942C[], lbl_802D943C[];

extern unsigned short lbl_802D944C[], lbl_802D945C[], lbl_802D946C[], lbl_802D947C[];

extern void *fn_800C5228(int, int, float *, int);

extern void fn_8019CAC0(void *);

extern void fn_8011F584(void *);

extern void fn_8011F7FC(void *);

extern void fn_8011E47C(void *);

extern void fn_8011F308(void *, int);

extern void fn_8011F3CC(void *, int, unsigned int);

typedef struct UpgradeShopInitEffect {
    unsigned char pad0[0x98];
    float scale;
    unsigned char pad9c[0xa8 - 0x9c];
    float value_a8, value_ac, value_b0;
    unsigned char padb4[0xd0 - 0xb4];
    unsigned int flags;
    unsigned char padd4[0x10b - 0xd4];
    unsigned char visible;
} UpgradeShopInitEffect;

typedef struct UpgradeShopInitTable {
    unsigned char pad0[0x60];
    unsigned char id, state;
    unsigned short a, b, c, d, e, f;
} UpgradeShopInitTable;

void fn_8011C920(void *object)
{
    unsigned char *shop = lbl_802C6280;
    unsigned char *obj = object;
    UpgradeShopInitEffect *effect;
    unsigned int i;
    float position[3];
    for (i = 0; i < 16; ++i) {
        ((unsigned char *)lbl_802D93B8[i])[0] = 255;
        ((unsigned char *)lbl_802D93B8[i])[1] = 0;
        lbl_802D93B8[i][1] = 65535;
        lbl_802D93B8[i][2] = 65535;
        lbl_802D93B8[i][3] = 65535;
        lbl_802D93B8[i][4] = 65535;
        lbl_802D93B8[i][5] = 65535;
        lbl_802D93B8[i][6] = 65535;
    }
    for (i = 0; i < 13; ++i) {
        ((unsigned char *)lbl_802D93B8[i])[0] = i;
        lbl_802D93B8[i][1] = lbl_80204EC8[i][0];
        lbl_802D93B8[i][2] = lbl_80204EC8[i][1];
        lbl_802D93B8[i][3] = lbl_80204EC8[i][2];
        lbl_802D93B8[i][4] = lbl_80204EC8[i][3];
        lbl_802D93B8[i][5] = lbl_80204EC8[i][4];
        lbl_802D93B8[i][6] = lbl_80204EC8[i][5];
    }
    if (lbl_803381B0[0xf0] == 2) {
        ((UpgradeShopInitTable *)lbl_802D93B8)->id = 14;
        ((UpgradeShopInitTable *)lbl_802D93B8)->a = lbl_80204EC8[14][0];
        ((UpgradeShopInitTable *)lbl_802D93B8)->b = 32;
        ((UpgradeShopInitTable *)lbl_802D93B8)->c = lbl_80204EC8[14][2];
        ((UpgradeShopInitTable *)lbl_802D93B8)->d = lbl_80204EC8[14][3];
        ((UpgradeShopInitTable *)lbl_802D93B8)->e = lbl_80204EC8[14][4];
        ((UpgradeShopInitTable *)lbl_802D93B8)->f = lbl_80204EC8[14][5];
    } else if (lbl_803381B0[0xf0] == 1) {
        ((UpgradeShopInitTable *)lbl_802D93B8)->id = 14;
        ((UpgradeShopInitTable *)lbl_802D93B8)->a = lbl_80204EC8[14][0];
        ((UpgradeShopInitTable *)lbl_802D93B8)->b = lbl_80204EC8[14][1];
        ((UpgradeShopInitTable *)lbl_802D93B8)->c = lbl_80204EC8[14][2];
        ((UpgradeShopInitTable *)lbl_802D93B8)->d = lbl_80204EC8[14][3];
        ((UpgradeShopInitTable *)lbl_802D93B8)->e = lbl_80204EC8[14][4];
        ((UpgradeShopInitTable *)lbl_802D93B8)->f = lbl_80204EC8[14][5];
    } else {
        ((UpgradeShopInitTable *)lbl_802D93B8)->id = 13;
        ((UpgradeShopInitTable *)lbl_802D93B8)->a = lbl_80204EC8[13][0];
        ((UpgradeShopInitTable *)lbl_802D93B8)->b = lbl_80204EC8[13][1];
        ((UpgradeShopInitTable *)lbl_802D93B8)->c = lbl_80204EC8[13][2];
        ((UpgradeShopInitTable *)lbl_802D93B8)->d = lbl_80204EC8[13][3];
        ((UpgradeShopInitTable *)lbl_802D93B8)->e = lbl_80204EC8[13][4];
        ((UpgradeShopInitTable *)lbl_802D93B8)->f = lbl_80204EC8[13][5];
    }
    if (!(*(unsigned int *)(lbl_803381B0 + 0xf4) & 1)) lbl_802D941C[0] = 487;
    if (*(unsigned int *)(lbl_803381B0 + 0xf4) & 0x10) lbl_802D93EC[0] = 27;
    if (*(unsigned int *)(lbl_803381B0 + 0xf4) & 0x200) lbl_802D93FC[0] = 30;
    if (*(unsigned int *)(lbl_803381B0 + 0xf4) & 0x80) lbl_802D940C[0] = 31;
    if (*(unsigned int *)(lbl_803381B0 + 0xf4) & 0x400) lbl_802D942C[0] = 33;
    if (*(unsigned int *)(lbl_803381B0 + 0xf4) & 0x800) lbl_802D943C[0] = 34;
    if (!(*(unsigned int *)(lbl_803381B0 + 0xf4) & 4)) {
        lbl_802D93B8[7][2] = 487;
        lbl_802D93B8[8][2] = 487;
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xf4) & 0x1000) lbl_802D944C[0] = 37;
    if (lbl_803381B0[0xee] != 0) {
        if (lbl_803381B0[0xee] == 7) lbl_802D945C[0] = 413;
        else if (lbl_803381B0[0xee] == 8) lbl_802D945C[0] = 47;
        else if (lbl_803381B0[0xee] == 9) lbl_802D945C[0] = 48;
        else lbl_802D945C[0] = lbl_803381B0[0xee] + 406;
    } else lbl_802D945C[0] = 22;
    if (*(short *)(lbl_803381B0 + 0xe6) > 14) lbl_802D945C[0] = 38;
    if (*(unsigned int *)(lbl_803381B0 + 0xf4) & 0x4000) lbl_802D946C[0] = 39;
    if (lbl_803381B0[0xef] != 0) {
        if (lbl_803381B0[0xef] > 3) lbl_802D947C[0] = 417;
        else lbl_802D947C[0] = lbl_803381B0[0xef] + 413;
    } else lbl_802D947C[0] = 63;
    obj[0xce] = 255;
    *(int *)(shop + 0x2904) = -1;
    position[2] = 0.0f;
    position[0] = 38.0f;
    position[1] = 24.0f;
    effect = fn_800C5228(212, 50, position, 15);
    if (effect) {
        effect->scale = 0.8f;
        effect->flags |= 0x2000;
    }
    for (i = 0; i < (unsigned int)*(short *)(lbl_803381B0 + 0xe6); ++i) {
        effect = ((UpgradeShopInitEffect **)(shop + 0xff8))[i];
        if (effect) fn_8019CAC0(effect);
        position[0] = (float)(90 + i * 28);
        position[1] = 24.0f;
        effect = fn_800C5228(214, 50, position, 15);
        if (effect) {
            effect->flags |= 0x2000;
            if (i < (unsigned int)*(short *)(lbl_803381B0 + 0xe4)) effect->visible = 0;
        }
        ((UpgradeShopInitEffect **)(shop + 0xff8))[i] = effect;
    }
    position[0] = 433.0f;
    position[1] = 73.0f;
    effect = fn_800C5228(15, 50, position, 14);
    if (effect) {
        effect->flags |= 0x2000;
        effect->value_a8 = (float)*(short *)(lbl_803381B0 + 0x5245e);
        effect->value_ac = (float)*(short *)(lbl_803381B0 + 0x52460);
        effect->value_b0 = (float)*(short *)(lbl_803381B0 + 0x52462);
    }
    position[0] = 393.0f;
    position[1] = 70.0f;
    effect = fn_800C5228(194, 50, position, 13);
    if (effect) {
        effect->scale = 0.7f;
        effect->flags |= 0x2000;
    }
    fn_8011F584(shop);
    position[0] = 469.0f;
    position[1] = 300.0f;
    effect = fn_800C5228(4, 50, position, 13);
    if (effect) {
        effect->flags |= 0x2000;
        effect->value_a8 = (float)*(short *)(lbl_803381B0 + 0x5245e);
        effect->value_ac = (float)*(short *)(lbl_803381B0 + 0x52460);
        effect->value_b0 = (float)*(short *)(lbl_803381B0 + 0x52462);
    }
    position[0] = 451.0f;
    position[1] = 316.0f;
    effect = fn_800C5228(36, 50, position, 12);
    if (effect) {
        effect->flags |= 0x2000;
        effect->scale = 0.75f;
    }
    fn_8011F7FC(shop);
    position[0] = 256.0f;
    position[1] = 224.0f;
    effect = fn_800C5228(25, 50, position, 15);
    if (effect) effect->flags |= 0x2000;
    position[0] = 256.0f;
    position[1] = 224.0f;
    effect = fn_800C5228(26, 50, position, 16);
    if (effect) effect->flags |= 0x2000;
    fn_8011E47C(obj);
    fn_8011F308(obj, 0);
    position[0] = 73.0f;
    position[1] = 292.0f;
    effect = fn_800C5228(51, 50, position, 10);
    if (effect) effect->flags |= 0x2000;
    position[0] = 48.0f;
    position[1] = 293.0f;
    effect = fn_800C5228(52, 50, position, 11);
    if (effect) {
        effect->flags |= 0x2000;
        effect->value_a8 = effect->value_ac = effect->value_b0 = 72.0f;
    }
    *(UpgradeShopInitEffect **)(obj + 0x164) = effect;
    position[0] = 33.0f;
    position[1] = 339.0f;
    effect = fn_800C5228(53, 50, position, 14);
    if (effect) effect->flags |= 0x2000;
    position[0] = 44.0f;
    position[1] = 363.0f;
    effect = fn_800C5228(54, 50, position, 13);
    if (effect) effect->flags |= 0x2000;
    position[0] = 33.0f;
    position[1] = 385.0f;
    effect = fn_800C5228(55, 50, position, 14);
    if (effect) effect->flags |= 0x2000;
    position[0] = 53.0f;
    position[1] = 393.0f;
    effect = fn_800C5228(56, 50, position, 13);
    if (effect) effect->flags |= 0x2000;
    position[0] = 34.0f;
    position[1] = 420.0f;
    effect = fn_800C5228(57, 50, position, 14);
    if (effect) effect->flags |= 0x2000;
    position[0] = 43.0f;
    position[1] = 425.0f;
    effect = fn_800C5228(58, 50, position, 13);
    if (effect) effect->flags |= 0x2020;
    fn_8011F3CC(obj, obj[0xcc], 0);
    position[0] = 308.0f;
    position[1] = 367.0f;
    effect = fn_800C5228(69, 50, position, 14);
    if (effect) effect->flags |= 0x2000;
    ++obj[0x90];
    obj[0x91] = 0;
    obj[0x92] = 0;
    obj[0x93] = 0;
}

extern void (*lbl_8023B7F8[])(void *);
extern unsigned char lbl_802C6280[];
extern void fn_8011F584(void *);

void fn_8011D2D8(void *object)
{
    void *shop = lbl_802C6280;
    lbl_8023B7F8[((unsigned char *)object)[0x91]](object);
    fn_8011F584(shop);
}

extern void fn_8018A220(int, int, int, float, float, float);

extern void fn_8019CF9C(void*);

void fn_8011D328(void* object)
{
    fn_8018A220(8, 0, 0, 0.0f, 0.0f, 0.0f);
    fn_8019CF9C(object);
}

extern unsigned char lbl_8026E940[];

extern unsigned short lbl_802D93B8[][8];

extern int fn_80129D10(int, int);

extern int fn_8011F920(void *, int);

extern void fn_8011E47C(void *);

extern void fn_8011E9C8(void *);

extern void fn_8011EC30(void *);

extern void fn_8011EF08(void *);

extern void fn_8011F308(void *, int);

extern void fn_8019CAC0(void *);

extern void *fn_800C5228(int, int, float *, int);

typedef struct UpgradeShopInputObject {
    unsigned char pad[0x158];
    unsigned char *entries[12];
} UpgradeShopInputObject;

void fn_8011D378(void *object)
{
    unsigned char *shop = object;
    unsigned char *input = lbl_8026E940;
    unsigned char *effect;
    int result;
    unsigned int row;
    int state = shop[0x92];
    float position[3];
    position[2] = 0.0f;
    switch (state) {
    case 0:
        if ((*(unsigned int *)(input + 0x18) & 0x11201) && shop[0xcc] != 255) {
            goto exit_row;
        } else if ((*(unsigned int *)(input + 0x18) & 0x20002) && shop[0xcc] == 255) {
            goto return_row;
        } else if (*(unsigned int *)(input + 0x18) & 0x100) {
            shop[0x92] = state;
            shop[0x93] = state;
            if (shop[0xcc] == 255) {
                fn_80129D10(1, 9);
                shop[0x91] = state;
                shop[0x90] = 2;
            } else {
                result = fn_8011F920(shop, shop[0xcc]);
                if (result == 3)
                    break;
                effect = *(void **)(shop + 0x168);
                if (effect) {
                    effect[0x10b] = state;
                    *(float *)(effect + 0xa8) = *(float *)(effect + 0xac) = *(float *)(effect + 0xb0) = 168.0f;
                }
                if (result == 1) {
                    fn_80129D10(1, 4);
                    shop[0x91] = result;
                    shop[0x92] = 5;
                } else if (result == 2) {
                    fn_80129D10(1, 4);
                    shop[0x91] = 1;
                    shop[0x92] = 6;
                } else {
                    fn_80129D10(1, 2);
                    shop[0x90] = 1;
                    shop[0x91] = 1;
                }
            }
        } else if ((*(unsigned int *)(input + 0x20) & 0x40004) && shop[0xcc] != 255) {
            if (lbl_802D93B8[shop[0xcc] + 1][2] == 65535) {
                goto exit_row;
            }
            fn_80129D10(1, 0);
            shop[0xce] = shop[0xcc];
            ++shop[0xcc];
            if (shop[0xcc] <= 6) {
                fn_8011E47C(shop);
                fn_8011F308(shop, 0);
            } else {
                fn_8011E9C8(shop);
                fn_8011F308(shop, 1);
            }
            ++shop[0x92];
            break;
exit_row:
            fn_80129D10(1, 1);
            shop[0xce] = shop[0xcc];
            shop[0xcd] = shop[0xcc];
            shop[0xcc] = 255;
            fn_8011E47C(shop);
            effect = *(void **)(shop + 0x168);
            if (effect) {
                *(unsigned int *)(effect + 0x10c) = 0x01040100;
                *(float *)(effect + 0xc4) = 0.88f;
            }
            position[0] = 73.0f;
            position[1] = 292.0f;
            *(void **)(shop + 0x168) = fn_800C5228(50, 50, position, 12);
            effect = *(void **)(shop + 0x164);
            if (effect)
                fn_8019CAC0(effect);
            position[0] = 48.0f;
            position[1] = 293.0f;
            effect = fn_800C5228(52, 50, position, 11);
            if (effect) {
                effect[0x128] = 2;
                *(float *)(effect + 0xa8) = *(float *)(effect + 0xac) = *(float *)(effect + 0xb0) = 72.0f;
            }
            *(void **)(shop + 0x164) = effect;
            ++shop[0x92];
        } else if ((*(unsigned int *)(input + 0x20) & 0x80008) && shop[0xcc] != 0) {
            if (shop[0xcc] == 255) {
return_row:
                fn_80129D10(1, 0);
                shop[0xce] = shop[0xcc];
                shop[0xcc] = shop[0xcd];
                fn_8011E47C(shop);
                fn_8011F308(shop, 0);
                effect = *(void **)(shop + 0x164);
                if (effect)
                    fn_8019CAC0(effect);
                position[0] = 48.0f;
                position[1] = 293.0f;
                effect = fn_800C5228(52, 50, position, 11);
                if (effect) {
                    effect[0x128] = 4;
                    *(unsigned int *)(effect + 0xd0) |= 0x2000;
                    *(float *)(effect + 0xa8) = *(float *)(effect + 0xac) = *(float *)(effect + 0xb0) = 255.0f;
                }
                *(void **)(shop + 0x164) = effect;
                ++shop[0x92];
                break;
            }
            if (shop[0xcc] != 0) {
                fn_80129D10(1, 0);
                shop[0xce] = shop[0xcc];
                --shop[0xcc];
                if (shop[0xcc] <= 5) {
                    fn_8011E47C(shop);
                    fn_8011F308(shop, 0);
                } else {
                    fn_8011EC30(shop);
                    fn_8011F308(shop, 2);
                }
                ++shop[0x92];
            }
        }
        break;
    case 1:
        if (shop[0xce] != 255) {
            row = shop[0xce];
            if (row > 6)
                row = 6;
            effect = ((UpgradeShopInputObject *)shop)->entries[row + 5];
            if (effect && *(float *)(effect + 0xa8) <= 72.0f && *(float *)(effect + 0xac) <= 72.0f && *(float *)(effect + 0xb0) <= 72.0f) {
                fn_8011EF08(shop);
                shop[0x92] = 0;
                shop[0x93] = 0;
            }
        } else {
            effect = *(void **)(shop + 0x164);
            if (effect && *(float *)(effect + 0xa8) <= 72.0f && *(float *)(effect + 0xac) <= 72.0f && *(float *)(effect + 0xb0) <= 72.0f) {
                shop[0x92] = 0;
                shop[0x93] = 0;
            }
        }
        break;
    }
}

INCLUDE_ASM(fn_8011D850)
{
#include "asm/nonmatchings/game/upgrade_shop/fn_8011D850.s"
}

void fn_8011E478(void *shop) {
}

INCLUDE_ASM(fn_8011E47C)
{
#include "asm/nonmatchings/game/upgrade_shop/fn_8011E47C.s"
}

extern void *fn_800C5228(int, int, float *, int);

extern unsigned short lbl_802D93B8[][8];

typedef struct UpgradeShopState {
    unsigned char pad0[0x14];
    unsigned char mode;
} UpgradeShopState;

typedef struct UpgradeShopEntry {
    unsigned char pad0[0x5c];
    float value_5c;
    unsigned char pad60[0x98-0x60];
    float scale;
    unsigned char pad9c[0xa8-0x9c];
    float value_a8, value_ac, value_b0;
    unsigned char padb4[0xd0-0xb4];
    unsigned int flags;
    unsigned char padd4[0x114-0xd4];
    UpgradeShopState state;
} UpgradeShopEntry;

extern UpgradeShopEntry *lbl_802D939C[7];

extern UpgradeShopEntry *lbl_802D9380[7];

void fn_8011E9C8(void *object)
{
    unsigned char *shop = object;
    UpgradeShopEntry *effect;
    UpgradeShopState *state;
    UpgradeShopEntry **a = lbl_802D939C;
    UpgradeShopEntry **b = lbl_802D9380;
    int i;
    unsigned int row;
    unsigned int y;
    float position[3];

    for (i = 0; i != 7; ++i) {
        effect = *a++;
        if (effect) {
            state = &effect->state;
            if (i == 6) state->mode = 6;
            else state->mode = 5;
            effect->value_5c = -3.0f;
        }
        effect = ((UpgradeShopEntry **)(shop + 0x16c))[i];
        if (effect) {
            state = &effect->state;
            if (i == 6) state->mode = 6;
            else state->mode = 5;
            effect->value_5c = -3.0f;
        }
        effect = *b;
        if (effect) {
            state = &effect->state;
            effect->value_5c = -3.0f;
            effect->value_a8 = effect->value_ac = effect->value_b0 = 72.0f;
            if (i == 6) {
                effect->scale = 1.0f;
                state->mode = 7;
            } else {
                effect->scale = 0.7f;
                state->mode = 5;
            }
        }
        ++b;
    }
    y = 283;
    row = shop[0xcc];
    position[2] = 0.0f;
    position[0] = 162.0f;
    position[1] = (float)y;
    effect = fn_800C5228(lbl_802D93B8[row][6], 50, position, 17);
    if (effect) {
        effect->state.mode = 5;
        effect->value_5c = -3.0f;
        effect->flags |= 0x2000;
    }
    position[0] = 96.0f;
    position[1] = (float)y;
    effect = fn_800C5228(lbl_802D93B8[row][2], 50, position, 18);
    if (effect) {
        effect->state.mode = 8;
        effect->value_a8 = effect->value_ac = effect->value_b0 = 72.0f;
        effect->value_5c = -3.0f;
        effect->flags |= 0x2000;
    }
    position[0] = 60.0f;
    position[1] = (float)y;
    effect = fn_800C5228(lbl_802D93B8[row][1], 50, position, 15);
    if (effect) {
        effect->state.mode = 9;
        effect->value_5c = -3.0f;
        effect->scale = 0.7f;
        effect->flags |= 0x2000;
    }
}

extern const float lbl_80205110[];

extern const float lbl_80205100[];

extern const float lbl_80205104[];

extern const float lbl_80205108[];

extern const float lbl_8020510C[];

extern const float lbl_80205128[];

extern const float lbl_8020512C[];

void fn_8011EC30(void *object)
{
    int i;
    unsigned char *item;
    UpgradeShopState *fade;
    UpgradeShopEntry **first = lbl_802D939C;
    float position[3];
    unsigned int y;
    int row;
    for (i = 0; i < 7; i++) {
        item = (void *)*first++;
        if (item) {
            fade = (UpgradeShopState *)(item + 0x114);
            if (i == 5) fade->mode = 8;
            else if (i == 6) fade->mode = 6;
            else fade->mode = 5;
            *(float *)(item + 0x5c) = lbl_80205100[0];
        }
        item = (void *)((void **)((unsigned char *)object + 0x16c))[i];
        if (item) {
            fade = (UpgradeShopState *)(item + 0x114);
            if (i == 5) fade->mode = 8;
            else if (i == 6) fade->mode = 6;
            else fade->mode = 5;
            *(float *)(item + 0x5c) = lbl_80205100[0];
        }
        item = (void *)lbl_802D9380[i];
        if (item) {
            fade = (UpgradeShopState *)(item + 0x114);
            *(float *)(item + 0x5c) = lbl_80205100[0];
            *(float *)(item + 0xa8) = *(float *)(item + 0xac) = *(float *)(item + 0xb0) = lbl_80205104[0];
            *(float *)(item + 0x98) = lbl_80205108[0];
            if (i == 5) {
                *(float *)(item + 0xa8) = *(float *)(item + 0xac) = *(float *)(item + 0xb0) = lbl_8020510C[0];
                fade->mode = 9;
                --*(unsigned short *)(item + 0x226);
            } else if (i == 6) {
                fade->mode = 7;
                *(float *)(item + 0x98) = lbl_80205110[0];
            } else fade->mode = 5;
        }
    }
    row = ((unsigned char *)object)[0xcc] - 6;
    y = 49;
    position[2] = 0.0f;
    position[0] = 162.0f;
    position[1] = (float)y;
    item = fn_800C5228(lbl_802D93B8[row][6], 50, position, 17);
    if (item) {
        item[0x128] = 5;
        *(float *)(item + 0x5c) = lbl_80205100[0];
        *(unsigned int *)(item + 0xd0) |= 0x2000;
    }
    position[0] = lbl_80205128[0];
    position[1] = (float)y;
    item = fn_800C5228(lbl_802D93B8[row][2], 50, position, 18);
    if (item) {
        item[0x128] = 5;
        *(float *)(item + 0xa8) = *(float *)(item + 0xac) = *(float *)(item + 0xb0) = lbl_80205104[0];
        *(float *)(item + 0x5c) = lbl_80205100[0];
        *(unsigned int *)(item + 0xd0) |= 0x2000;
    }
    position[0] = lbl_8020512C[0];
    position[1] = (float)y;
    item = fn_800C5228(lbl_802D93B8[row][1], 50, position, 15);
    if (item) {
        item[0x128] = 5;
        *(unsigned int *)(item + 0xd0) |= 0x2000;
        *(float *)(item + 0x5c) = lbl_80205100[0];
        *(float *)(item + 0xa8) = *(float *)(item + 0xac) = *(float *)(item + 0xb0) = lbl_80205104[0];
        *(float *)(item + 0x98) = lbl_80205108[0];
    }
}

INCLUDE_ASM(fn_8011EF08)
{
#include "asm/nonmatchings/game/upgrade_shop/fn_8011EF08.s"
}

extern void *fn_800C5228(int, int, float *, int);

extern float lbl_80205168[];

typedef struct UpgradeShopEffect {
    unsigned char pad0[0xc4];
    float speed;
    unsigned char padc8[0x10c - 0xc8];
    unsigned int flags;
    unsigned char pad110[0x226 - 0x110];
    unsigned short count;
} UpgradeShopEffect;

void fn_8011F308(void *object, int unused)
{
    UpgradeShopEffect *effect = *(UpgradeShopEffect **)((unsigned char *)object + 0x168);
    unsigned int row;
    float position[3];

    if (effect) {
        effect->flags = 0x01040100;
        effect->speed = 0.88f;
        ++effect->count;
    }
    row = ((unsigned char *)object)[0xcc];
    if (row > 6) row = 6;
    position[0] = 165.0f;
    position[1] = (float)(row * 30 + 76);
    position[2] = lbl_80205168[0];
    *(void **)((unsigned char *)object + 0x168) = fn_800C5228(28, 50, position, 19);
}

extern void fn_8019CAC0(void *);
extern unsigned char *lbl_803381B0;
extern unsigned short lbl_802D93B8[][8];

void fn_8011F3CC(void *object, int row, unsigned int mode)
{
    unsigned char *shop = object;
    unsigned char *effect = *(void **)(shop + 0x158);
    float position[3];

    if (effect)
        fn_8019CAC0(effect);
    position[0] = 308.0f;
    position[1] = 367.0f;
    position[2] = 0.0f;
    if (row == 255) {
        effect = fn_800C5228(398, 50, position, 12);
    } else {
        switch (mode) {
        case 0:
            if (row == 6 && !(*(unsigned int *)(lbl_803381B0 + 0xf4) & 1))
                effect = fn_800C5228(40, 50, position, 12);
            else if (row == 7 && !(*(unsigned int *)(lbl_803381B0 + 0xf4) & 4))
                effect = fn_800C5228(40, 50, position, 12);
            else if (row == 8 && !(*(unsigned int *)(lbl_803381B0 + 0xf4) & 4))
                effect = fn_800C5228(40, 50, position, 12);
            else
                effect = fn_800C5228(lbl_802D93B8[row][3], 50, position, 12);
            break;
        case 1:
            effect = fn_800C5228(lbl_802D93B8[row][4], 50, position, 12);
            break;
        case 2:
            effect = fn_800C5228(lbl_802D93B8[row][5], 50, position, 12);
            break;
        case 3:
            effect = fn_800C5228(394, 50, position, 12);
            break;
        case 4:
            effect = fn_800C5228(395, 50, position, 12);
            break;
        case 5:
            effect = fn_800C5228(396, 50, position, 12);
            break;
        }
    }
    if (effect)
        *(unsigned int *)(effect + 0xd0) |= 0x2000;
    *(void **)(shop + 0x158) = effect;
}

extern int fn_800C3358(void *, unsigned short);

typedef struct ShopDigit {
 unsigned char pad0[0x98];
 float scale, drift;
 unsigned char pada0[4];
 unsigned char mode;
 unsigned char pada5[0xc4 - 0xa5];
 float speed;
 unsigned char padc8[8];
 unsigned int flags;
 unsigned short timer;
 unsigned char padd6[0x10c - 0xd6];
 unsigned int animation;
 unsigned char pad110[0x226 - 0x110];
 unsigned short count;
} ShopDigit;

void fn_8011F584(void *object)
{
    unsigned char *shop = object;
    unsigned int i, value, digits, code;
    unsigned char *digit;
    float position[3];
    int pending;
    unsigned int balance;

    unsigned char **display;

    if (*(int *)(shop + 0x28e8) > 0) {
        pending = *(int *)(shop + 0x28e8) - 1000;
        if (pending < 0) {
            unsigned char *state = lbl_803381B0;
            *(int *)(shop + 0x28e8) = 0;
            balance = *(unsigned int *)(state + 0xf8) - 1000;
            *(int *)(state + 0xf8) = balance - pending;
        } else {
            *(int *)(shop + 0x28e8) = pending;
            *(int *)(lbl_803381B0 + 0xf8) -= 1000;
        }
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xf8) != *(unsigned int *)(shop + 0x2904)) {
        value = *(unsigned int *)(lbl_803381B0 + 0xf8);
        digits = 1;
        if (value > 999999) value = 999999;
        for (i = 0; i < 6; ++i) {
            if (value % 10) digits = i + 1;
            value /= 10;
        }
        display = (unsigned char **)(shop + 0x291c);
        value = *(unsigned int *)(lbl_803381B0 + 0xf8);
        if (value > 999999) value = 999999;
        for (i = 0; i < 6; ++i) {
            digit = display[i];
            if (digit) fn_8019CAC0(digit);
            display[i] = 0;
        }
        position[1] = 74.0f;
        position[2] = 0.0f;
        for (i = 0; i < digits; ++i) {
            unsigned char *created;
            digit = display[i];
            code = value % 10;
            code += 127;
            if (!digit || !fn_800C3358(digit, (unsigned short)code)) {
                if (digit) {
                    ShopDigit *effect = (ShopDigit *)digit;
                    effect->flags &= ~0x2000;
                    effect->animation = 0x01040100;
                    effect->speed = 0.85f;
                    effect->drift = 0.03f;
                    effect->timer = 0;
                    effect->mode = 2;
                    --effect->count;
                }
                position[0] = (float)(480 - i * 14);
                created = fn_800C5228(code, 50, position, 10);
                if (created) *(float *)(created + 0x98) = 0.5f;
                display[i] = created;
            }
            value /= 10;
        }
        *(unsigned int *)(shop + 0x2904) = *(unsigned int *)(lbl_803381B0 + 0xf8);
    }
}

extern unsigned char *lbl_803381B0;

extern void fn_8019CAC0(void *);

void fn_8011F7FC(void *object)
{
    unsigned char *shop = object;
    int count;
    int value;
    unsigned int tens;
    unsigned char *digit;
    float position[3];

    position[2] = 0.0f;
    value = *(short *)(lbl_803381B0 + 0xf2);
    if (value > 98)
        count = 99;
    else
        count = value;
    if (*(void **)(shop + 0x1064))
        fn_8019CAC0(*(void **)(shop + 0x1064));
    tens = (unsigned int)count / 10;
    position[0] = 471.0f;
    position[1] = 300.0f;
    digit = fn_800C5228(tens + 127, 50, position, 11);
    if (digit) {
        *(float *)(digit + 0x98) = 0.5f;
        *(unsigned int *)(digit + 0xd0) |= 0x2000;
    }
    *(void **)(shop + 0x1064) = digit;
    digit = *(void **)(shop + 0x1068);
    if (digit)
        fn_8019CAC0(digit);
    position[0] = 487.0f;
    position[1] = 300.0f;
    digit = fn_800C5228(count - tens * 10 + 127, 50, position, 11);
    if (digit) {
        *(float *)(digit + 0x98) = 0.5f;
        *(unsigned int *)(digit + 0xd0) |= 0x2000;
    }
    *(void **)(shop + 0x1068) = digit;
}

int fn_8011F920(void *shop, int index)
{
    unsigned int kind;
    unsigned char *catalog = (void *)lbl_802D93B8;

    kind = *((index << 4) + catalog);
    switch (kind) {
    case 0:
        if (*(short *)(lbl_803381B0 + 0xe6) <= *(short *)(lbl_803381B0 + 0xe4))
            return 1;
        break;
    case 1:
        if (*(short *)(lbl_803381B0 + 0xfe) > 98)
            return 1;
        break;
    case 2:
        if (*(short *)(lbl_803381B0 + 0xfc) > 98)
            return 1;
        break;
    case 3:
        if (*(unsigned int *)(lbl_803381B0 + 0xf4) & 0x10)
            return 2;
        break;
    case 4:
        if (*(unsigned int *)(lbl_803381B0 + 0xf4) & 0x200)
            return 2;
        break;
    case 5:
        if (*(unsigned int *)(lbl_803381B0 + 0xf4) & 0x80)
            return 2;
        break;
    case 6:
        return 1;
    case 7:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xf4) & 4))
            return 3;
        if (*(unsigned int *)(lbl_803381B0 + 0xf4) & 0x400)
            return 2;
        break;
    case 8:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xf4) & 4))
            return 3;
        if (*(unsigned int *)(lbl_803381B0 + 0xf4) & 0x800)
            return 2;
        break;
    case 9:
        if (*(unsigned int *)(lbl_803381B0 + 0xf4) & 0x1000)
            return 2;
        break;
    case 10:
        if (*(short *)(lbl_803381B0 + 0xe6) > 14)
            return 1;
        break;
    case 11:
        if (*(unsigned int *)(lbl_803381B0 + 0xf4) & 0x4000)
            return 1;
        break;
    case 12:
        if (*(short *)(lbl_803381B0 + 0xf2) > 98)
            return 1;
        break;
    case 13:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xf4) & 1))
            return 3;
        break;
    case 14:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xf4) & 1))
            return 3;
        if (lbl_803381B0[0xf0] > 1)
            return 2;
        break;
    }
    return 0;
}

extern unsigned char lbl_80204F88[];
extern unsigned char lbl_80204F94[];

int fn_8011FADC(void *object)
{
    unsigned char *shop = lbl_802C6280;
    unsigned int price;

    switch ((unsigned int)*(unsigned char *)lbl_802D93B8[((unsigned char *)object)[0xcc]]) {
    case 0:
        if (*(int *)(lbl_803381B0 + 0xf8) >= 1000) {
            *(int *)(shop + 0x28e8) = 1000;
            return 1;
        }
        break;
    case 1:
        if (*(int *)(lbl_803381B0 + 0xf8) >= 1500) {
            *(int *)(shop + 0x28e8) = 1500;
            return 1;
        }
        break;
    case 2:
        if (*(int *)(lbl_803381B0 + 0xf8) >= 2000) {
            *(int *)(shop + 0x28e8) = 2000;
            return 1;
        }
        break;
    case 3:
        if (*(int *)(lbl_803381B0 + 0xf8) >= 5000) {
            *(int *)(shop + 0x28e8) = 5000;
            return 1;
        }
        break;
    case 4:
        if (*(int *)(lbl_803381B0 + 0xf8) >= 5000) {
            *(int *)(shop + 0x28e8) = 5000;
            return 1;
        }
        break;
    case 5:
        if (*(int *)(lbl_803381B0 + 0xf8) >= 8000) {
            *(int *)(shop + 0x28e8) = 8000;
            return 1;
        }
        break;
    case 6:
        return 2;
    case 7:
        if (*(int *)(lbl_803381B0 + 0xf8) >= 20000) {
            *(int *)(shop + 0x28e8) = 20000;
            return 1;
        }
        break;
    case 8:
        if (*(int *)(lbl_803381B0 + 0xf8) >= 30000) {
            *(int *)(shop + 0x28e8) = 30000;
            return 1;
        }
        break;
    case 9:
        if (*(int *)(lbl_803381B0 + 0xf8) >= 30000) {
            *(int *)(shop + 0x28e8) = 30000;
            return 1;
        }
        break;
    case 10:
        price = lbl_80204F88[lbl_803381B0[0xee]] * 1000;
        if (*(unsigned int *)(lbl_803381B0 + 0xf8) >= price) {
            *(unsigned int *)(shop + 0x28e8) = price;
            return 1;
        }
        break;
    case 11:
        if (*(int *)(lbl_803381B0 + 0xf8) >= 10000) {
            *(int *)(shop + 0x28e8) = 10000;
            return 1;
        }
        break;
    case 12:
        price = lbl_80204F94[lbl_803381B0[0xef]] * 100;
        if (*(unsigned int *)(lbl_803381B0 + 0xf8) >= price) {
            *(unsigned int *)(shop + 0x28e8) = price;
            return 1;
        }
        break;
    case 13:
        if (*(int *)(lbl_803381B0 + 0xf8) >= 10000) {
            *(int *)(shop + 0x28e8) = 10000;
            return 1;
        }
        break;
    case 14:
        if (*(int *)(lbl_803381B0 + 0xf8) >= 30000) {
            *(int *)(shop + 0x28e8) = 30000;
            return 1;
        }
        break;
    }
    return 0;
}
