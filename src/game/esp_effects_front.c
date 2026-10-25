#include "include_asm.h"

int fn_800C3358(void *effect, unsigned short code)
{
    return *(unsigned short *)((unsigned char *)effect + 0x222) == (code & 0x7fff);
}

INCLUDE_ASM(fn_800C3370)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C3370.s"
}

INCLUDE_ASM(fn_800C35F4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C35F4.s"
}

INCLUDE_ASM(fn_800C37E0)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C37E0.s"
}

INCLUDE_ASM(fn_800C3C08)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C3C08.s"
}

INCLUDE_ASM(fn_800C418C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C418C.s"
}

extern unsigned char *lbl_803381B0;

typedef struct EffectPointerTables {
    unsigned char padding[0x4C308];
    void *values[0x500];
    unsigned short slots[0x500];
} EffectPointerTables;

int fn_800C429C(void *value, int index)
{
    EffectPointerTables *tables = (EffectPointerTables *)lbl_803381B0;
    tables->values[tables->slots[index]] = value;
    return 1;
}

INCLUDE_ASM(fn_800C42C4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C42C4.s"
}

INCLUDE_ASM(fn_800C4358)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C4358.s"
}

INCLUDE_ASM(fn_800C45D4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C45D4.s"
}

void fn_800C468C(int unused) {
    int i;
    unsigned short *slots = (unsigned short *)(lbl_803381B0 + 0x4D708);
    for (i = 0; i < 0x500; i++) {
        *slots++ = 0xFFFF;
    }
    *(unsigned short *)(lbl_803381B0 + 0x4E108) = 0;
}

INCLUDE_ASM(fn_800C46C4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C46C4.s"
}

INCLUDE_ASM(fn_800C4898)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C4898.s"
}

INCLUDE_ASM(fn_800C490C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C490C.s"
}

INCLUDE_ASM(fn_800C49D4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C49D4.s"
}

INCLUDE_ASM(fn_800C4A34)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C4A34.s"
}

INCLUDE_ASM(fn_800C4AE4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C4AE4.s"
}

INCLUDE_ASM(fn_800C4C4C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C4C4C.s"
}

INCLUDE_ASM(fn_800C503C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C503C.s"
}

INCLUDE_ASM(fn_800C513C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C513C.s"
}

INCLUDE_ASM(fn_800C5228)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C5228.s"
}

INCLUDE_ASM(fn_800C52FC)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C52FC.s"
}

void fn_800C53F8(void *actor)
{
    void **slot = (void **)((unsigned char *)actor + 0x934);
    int count;
    for (count = 0; count < 16; count++, slot++) {
        if (*slot) {
            *(float *)((unsigned char *)*slot + 0xC4) = 0.95f;
            *slot = 0;
        }
    }
}

INCLUDE_ASM(fn_800C5430)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C5430.s"
}

INCLUDE_ASM(fn_800C54D4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C54D4.s"
}

INCLUDE_ASM(fn_800C5588)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C5588.s"
}

INCLUDE_ASM(fn_800C562C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C562C.s"
}

INCLUDE_ASM(fn_800C56C0)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C56C0.s"
}

INCLUDE_ASM(fn_800C5758)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C5758.s"
}

extern void fn_800C49D4(void *effect);

void fn_800C590C(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

INCLUDE_ASM(fn_800C5940)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C5940.s"
}

void fn_800C5C38(void *effect)
{
    unsigned char *p = effect;
    *(float *)(p + 0xC4) = 0.9f;
    *(unsigned int *)(p + 0x10C) = 0x01040100;
    *(unsigned int *)(p + 0xD0) &= ~0x2000;
    if ((*(unsigned int *)(p + 0x114) & 2) == 0) {
        *(unsigned short *)(p + 0xD4) = 0;
    }
    p[0xA4] = 2;
    *(float *)(p + 0x9C) = 0.02f;
}

INCLUDE_ASM(fn_800C5C84)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C5C84.s"
}

extern void fn_800C49D4(void *effect);

void fn_800C5D38(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

INCLUDE_ASM(fn_800C5D6C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C5D6C.s"
}

INCLUDE_ASM(fn_800C5F84)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C5F84.s"
}

INCLUDE_ASM(fn_800C6068)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C6068.s"
}

INCLUDE_ASM(fn_800C609C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C609C.s"
}

INCLUDE_ASM(fn_800C6328)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C6328.s"
}

void fn_800C63DC(void *effect) {
    fn_800C49D4(effect);
    *(unsigned int *)((unsigned char *)effect + 0x10C) = 0x02000007;
    *(short *)((unsigned char *)effect + 0xD4) = -1;
    ((unsigned char *)effect)[0xA4] = 1;
}

INCLUDE_ASM(fn_800C6424)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C6424.s"
}

INCLUDE_ASM(fn_800C6474)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C6474.s"
}

INCLUDE_ASM(fn_800C6528)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C6528.s"
}

INCLUDE_ASM(fn_800C65BC)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C65BC.s"
}

INCLUDE_ASM(fn_800C66E8)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C66E8.s"
}

INCLUDE_ASM(fn_800C6804)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C6804.s"
}

INCLUDE_ASM(fn_800C688C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C688C.s"
}

INCLUDE_ASM(fn_800C6938)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C6938.s"
}

INCLUDE_ASM(fn_800C69A0)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C69A0.s"
}

INCLUDE_ASM(fn_800C6B4C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C6B4C.s"
}

INCLUDE_ASM(fn_800C6C00)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C6C00.s"
}

INCLUDE_ASM(fn_800C6CE8)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C6CE8.s"
}

INCLUDE_ASM(fn_800C6D6C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C6D6C.s"
}

INCLUDE_ASM(fn_800C6EC8)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C6EC8.s"
}

INCLUDE_ASM(fn_800C6FF8)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C6FF8.s"
}

INCLUDE_ASM(fn_800C7098)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C7098.s"
}

INCLUDE_ASM(fn_800C7134)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C7134.s"
}

INCLUDE_ASM(fn_800C7210)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C7210.s"
}

INCLUDE_ASM(fn_800C7320)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C7320.s"
}

INCLUDE_ASM(fn_800C74B0)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C74B0.s"
}

INCLUDE_ASM(fn_800C7548)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C7548.s"
}

INCLUDE_ASM(fn_800C76F4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C76F4.s"
}

INCLUDE_ASM(fn_800C7908)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C7908.s"
}

INCLUDE_ASM(fn_800C7954)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C7954.s"
}

INCLUDE_ASM(fn_800C7A60)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C7A60.s"
}

extern void (*lbl_80221088[])(void *effect);

void fn_800C7BB4(void *effect)
{
    lbl_80221088[((unsigned char *)effect)[0xA4]](effect);
}

void fn_800C7BEC(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

extern void fn_8019CAC0(void *effect);

void fn_800C7C20(void *effect)
{
    fn_8019CAC0(effect);
}

INCLUDE_ASM(fn_800C7C40)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C7C40.s"
}

void fn_800C7D2C(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

INCLUDE_ASM(fn_800C7D60)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C7D60.s"
}

extern void (*lbl_80221098[])(void *effect);

void fn_800C7F0C(void *effect)
{
    lbl_80221098[((unsigned char *)effect)[0xA4]](effect);
}

void fn_800C7F44(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

extern unsigned char *lbl_803381B0;

void fn_800C7F78(void *effect)
{
    if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x00200000) == 0) {
        fn_8019CAC0(effect);
    }
}

INCLUDE_ASM(fn_800C7FA8)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C7FA8.s"
}

INCLUDE_ASM(fn_800C8054)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C8054.s"
}

INCLUDE_ASM(fn_800C80C0)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C80C0.s"
}

INCLUDE_ASM(fn_800C821C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C821C.s"
}

INCLUDE_ASM(fn_800C82A4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C82A4.s"
}

INCLUDE_ASM(fn_800C835C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C835C.s"
}

INCLUDE_ASM(fn_800C85FC)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C85FC.s"
}

INCLUDE_ASM(fn_800C8834)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C8834.s"
}

INCLUDE_ASM(fn_800C8B24)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C8B24.s"
}

extern void *fn_800DD838(void *effect);

void fn_800C8BD0(void *effect)
{
    fn_800C49D4(effect);
    *(unsigned int *)((unsigned char *)effect + 0xD0) |= 0x20000;
    fn_800DD838(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

INCLUDE_ASM(fn_800C8C18)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C8C18.s"
}

INCLUDE_ASM(fn_800C8E90)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C8E90.s"
}

INCLUDE_ASM(fn_800C8F2C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C8F2C.s"
}

INCLUDE_ASM(fn_800C90CC)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C90CC.s"
}

INCLUDE_ASM(fn_800C9294)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C9294.s"
}

extern void (*lbl_802210D4[])(void *effect);

void fn_800C9314(void *effect)
{
    lbl_802210D4[((unsigned char *)effect)[0xA4]](effect);
}

INCLUDE_ASM(fn_800C934C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C934C.s"
}

INCLUDE_ASM(fn_800C93D0)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C93D0.s"
}

INCLUDE_ASM(fn_800C9488)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C9488.s"
}

void fn_800C9534(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

INCLUDE_ASM(fn_800C9568)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C9568.s"
}

INCLUDE_ASM(fn_800C95D0)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C95D0.s"
}

INCLUDE_ASM(fn_800C9A68)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C9A68.s"
}

INCLUDE_ASM(fn_800C9B38)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C9B38.s"
}

INCLUDE_ASM(fn_800C9CAC)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C9CAC.s"
}

extern unsigned char *lbl_803381B0;

void fn_800C9E94(void *effect)
{
    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0) {
        *(unsigned int *)((unsigned char *)effect + 0xD0) |= 1;
    }
}

INCLUDE_ASM(fn_800C9EB8)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800C9EB8.s"
}

INCLUDE_ASM(fn_800CA244)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CA244.s"
}

INCLUDE_ASM(fn_800CA2A4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CA2A4.s"
}

INCLUDE_ASM(fn_800CA34C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CA34C.s"
}

INCLUDE_ASM(fn_800CA478)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CA478.s"
}

INCLUDE_ASM(fn_800CA670)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CA670.s"
}

INCLUDE_ASM(fn_800CA6F0)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CA6F0.s"
}

INCLUDE_ASM(fn_800CA86C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CA86C.s"
}

INCLUDE_ASM(fn_800CB290)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CB290.s"
}

INCLUDE_ASM(fn_800CB344)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CB344.s"
}

INCLUDE_ASM(fn_800CB3A8)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CB3A8.s"
}

INCLUDE_ASM(fn_800CB448)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CB448.s"
}

void fn_800CB4FC(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

INCLUDE_ASM(fn_800CB530)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CB530.s"
}

INCLUDE_ASM(fn_800CB5A8)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CB5A8.s"
}

void fn_800CB65C(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

INCLUDE_ASM(fn_800CB690)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CB690.s"
}

INCLUDE_ASM(fn_800CB854)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CB854.s"
}

INCLUDE_ASM(fn_800CB904)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CB904.s"
}

INCLUDE_ASM(fn_800CBAD4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CBAD4.s"
}

INCLUDE_ASM(fn_800CBCF4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CBCF4.s"
}

INCLUDE_ASM(fn_800CBEF0)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CBEF0.s"
}

INCLUDE_ASM(fn_800CBF9C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CBF9C.s"
}

INCLUDE_ASM(fn_800CC1F0)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CC1F0.s"
}

INCLUDE_ASM(fn_800CC518)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CC518.s"
}

INCLUDE_ASM(fn_800CC8A4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CC8A4.s"
}

INCLUDE_ASM(fn_800CCB94)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CCB94.s"
}

void fn_800CCDFC(void* actor) {
}

INCLUDE_ASM(fn_800CCE00)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CCE00.s"
}

INCLUDE_ASM(fn_800CCE88)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CCE88.s"
}

INCLUDE_ASM(fn_800CCF10)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CCF10.s"
}

INCLUDE_ASM(fn_800CCF7C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CCF7C.s"
}

INCLUDE_ASM(fn_800CD2B0)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CD2B0.s"
}

INCLUDE_ASM(fn_800CD33C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CD33C.s"
}

INCLUDE_ASM(fn_800CD3E8)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CD3E8.s"
}

INCLUDE_ASM(fn_800CD48C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CD48C.s"
}

INCLUDE_ASM(fn_800CD5D0)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CD5D0.s"
}

INCLUDE_ASM(fn_800CD79C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CD79C.s"
}

INCLUDE_ASM(fn_800CD7F0)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CD7F0.s"
}

INCLUDE_ASM(fn_800CD89C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CD89C.s"
}

INCLUDE_ASM(fn_800CD934)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CD934.s"
}

INCLUDE_ASM(fn_800CDA40)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CDA40.s"
}

INCLUDE_ASM(fn_800CDB50)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CDB50.s"
}

INCLUDE_ASM(fn_800CDBE8)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CDBE8.s"
}

INCLUDE_ASM(fn_800CDCD4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CDCD4.s"
}

INCLUDE_ASM(fn_800CDE1C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CDE1C.s"
}

INCLUDE_ASM(fn_800CDF0C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CDF0C.s"
}

extern unsigned char *lbl_803381B0;

void fn_800CE0C0(void* actor) {
    if (*(unsigned int*)(lbl_803381B0 + 0xA88) & 0x00200000) {
        ((unsigned char*)actor)[0xA5] = 2;
    }
}

INCLUDE_ASM(fn_800CE0DC)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CE0DC.s"
}

INCLUDE_ASM(fn_800CE1B4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CE1B4.s"
}

INCLUDE_ASM(fn_800CE558)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CE558.s"
}

INCLUDE_ASM(fn_800CE620)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CE620.s"
}

INCLUDE_ASM(fn_800CE760)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CE760.s"
}

INCLUDE_ASM(fn_800CE824)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CE824.s"
}

INCLUDE_ASM(fn_800CE970)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CE970.s"
}

void fn_800CEA1C(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

INCLUDE_ASM(fn_800CEA50)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CEA50.s"
}

INCLUDE_ASM(fn_800CEB24)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CEB24.s"
}

INCLUDE_ASM(fn_800CEB8C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CEB8C.s"
}

INCLUDE_ASM(fn_800CEE88)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CEE88.s"
}

INCLUDE_ASM(fn_800CEF3C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CEF3C.s"
}

void fn_800CEFF0(void* effect) {
}

INCLUDE_ASM(fn_800CEFF4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CEFF4.s"
}

INCLUDE_ASM(fn_800CF254)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CF254.s"
}

void fn_800CF2D0(void* effect) {
    ((unsigned char*)effect)[0xA4] = 3;
    ((unsigned char*)effect)[0xA5] = 0;
}

INCLUDE_ASM(fn_800CF2E4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CF2E4.s"
}

void fn_800CF3B0(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
}

INCLUDE_ASM(fn_800CF3E4)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CF3E4.s"
}

INCLUDE_ASM(fn_800CF624)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CF624.s"
}

void fn_800CF6EC(void *effect)
{
    fn_800C49D4(effect);
    ((unsigned char *)effect)[0xA4] = 1;
    *(unsigned int *)((unsigned char *)effect + 0xD0) |= 0x6000;
}

INCLUDE_ASM(fn_800CF72C)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CF72C.s"
}

INCLUDE_ASM(fn_800CF8E0)
{
#include "asm/nonmatchings/game/esp_effects_front/fn_800CF8E0.s"
}
