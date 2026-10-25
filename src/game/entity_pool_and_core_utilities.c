#include "include_asm.h"

extern unsigned int lbl_803381B4;

extern unsigned char *lbl_803381B0;

void fn_8019BF80(int value)
{
    if (lbl_803381B4 & 0x04000000) {
        unsigned char *state = lbl_803381B0;
        if (*(int *)(state + 0xA80) >= 0) {
            *(int *)(state + 0x5242C) = value;
        }
    }
}

INCLUDE_ASM(fn_8019BFA8)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019BFA8.s"
}

void fn_8019C05C(void *entry)
{
    extern void memset_like(void *, int, int, ...);

    if (entry != 0) {
        memset_like(entry, 0, 0x44);
    }
}

INCLUDE_ASM(fn_8019C090)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019C090.s"
}

extern void memset_like(void *, int, int, ...);

void fn_8019C174(void *entity)
{
    if (entity) {
        memset_like(entity, 0, 0x14c);
    }
}

INCLUDE_ASM(fn_8019C1A8)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019C1A8.s"
}

INCLUDE_ASM(fn_8019C1E8)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019C1E8.s"
}

INCLUDE_ASM(fn_8019C228)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019C228.s"
}

INCLUDE_ASM(fn_8019C2C4)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019C2C4.s"
}

INCLUDE_ASM(fn_8019C378)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019C378.s"
}

void fn_8019C444(void *entity)
{
    extern void fn_8019C228(void *entity);

    if (entity && (*(unsigned int *)((unsigned char *)entity + 0x8C) & 1)) {
        fn_8019C228(entity);
    }
}

INCLUDE_ASM(fn_8019C478)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019C478.s"
}

INCLUDE_ASM(fn_8019C570)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019C570.s"
}

INCLUDE_ASM(fn_8019C5C0)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019C5C0.s"
}

INCLUDE_ASM(fn_8019C6E8)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019C6E8.s"
}

INCLUDE_ASM(fn_8019C7CC)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019C7CC.s"
}

INCLUDE_ASM(fn_8019C8AC)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019C8AC.s"
}

extern void fn_8019C228(void *entity);

void fn_8019C964(void *entity)
{
    if (entity && (*(unsigned int *)((unsigned char *)entity + 0x8C) & 1)) {
        fn_8019C228(entity);
    }
}

INCLUDE_ASM(fn_8019C998)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019C998.s"
}

INCLUDE_ASM(fn_8019CAC0)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019CAC0.s"
}

INCLUDE_ASM(fn_8019CB30)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019CB30.s"
}

void fn_8019CBF4(void *entry)
{
    extern void memset_like(void *, int, int, ...);

    if (entry != 0) {
        memset_like(entry, 0, 0x74);
    }
}

INCLUDE_ASM(fn_8019CC28)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019CC28.s"
}

void fn_8019CCCC(void *entry)
{
    if (entry != 0) {
        memset_like(entry, 0, 0x2c);
    }
}

INCLUDE_ASM(fn_8019CD00)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019CD00.s"
}

void fn_8019CD98(void *entry)
{
    if (entry != 0) {
        memset_like(entry, 0, 0x2c);
    }
}

INCLUDE_ASM(fn_8019CDCC)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019CDCC.s"
}

void fn_8019CE70(void *entry)
{
    if (entry != 0) {
        memset_like(entry, 0, 0x54);
    }
}

INCLUDE_ASM(fn_8019CEA4)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019CEA4.s"
}

INCLUDE_ASM(fn_8019CF9C)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019CF9C.s"
}

INCLUDE_ASM(fn_8019CFE4)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019CFE4.s"
}

void fn_8019D1D4(void *entity)
{
    if (entity) {
        memset_like(entity, 0, 0x120);
    }
}

INCLUDE_ASM(fn_8019D208)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019D208.s"
}

INCLUDE_ASM(fn_8019D2C8)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019D2C8.s"
}

INCLUDE_ASM(fn_8019D378)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019D378.s"
}

INCLUDE_ASM(fn_8019D3E8)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019D3E8.s"
}

INCLUDE_ASM(fn_8019D424)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019D424.s"
}

INCLUDE_ASM(fn_8019D47C)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019D47C.s"
}

INCLUDE_ASM(fn_8019D4E0)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019D4E0.s"
}

void *fn_8019D610(void *node, int count)
{
    while (count--) {
        node = *(void **)((char *)node + 0x84);
    }
    return node;
}

INCLUDE_ASM(fn_8019D630)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019D630.s"
}

INCLUDE_ASM(fn_8019D66C)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019D66C.s"
}

INCLUDE_ASM(fn_8019D6A4)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019D6A4.s"
}

INCLUDE_ASM(fn_8019D704)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019D704.s"
}

INCLUDE_ASM(fn_8019D768)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019D768.s"
}

INCLUDE_ASM(fn_8019D8A4)
{
#include "asm/nonmatchings/game/entity_pool_and_core_utilities/fn_8019D8A4.s"
}

void fn_8019D93C(unsigned char *entity)
{
    entity[0xb30] = entity[0x90];
    entity[0xb31] = entity[0x91];
    entity[0xb32] = entity[0x92];
    entity[0xb33] = entity[0x93];
}

void fn_8019D960(void *entity)
{
    unsigned char *bytes = entity;
    unsigned char a = bytes[0xB30];
    unsigned char b = bytes[0xB31];
    unsigned char c = bytes[0xB32];
    unsigned char d = bytes[0xB33];

    bytes[0x90] = a;
    bytes[0x91] = b;
    bytes[0x92] = c;
    bytes[0x93] = d;
}

int fn_8019D984(void)
{
    extern unsigned char *lbl_803381B0;
    unsigned int flags = *(unsigned int *)(lbl_803381B0 + 0xAA4);
    int result = 0;

    if (flags & 0x08000000U)
        result = 1;
    if (flags & 0x40000000U)
        result = 2;
    return result;
}
