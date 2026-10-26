#include "include_asm.h"

void fn_800F01F4(void *object)
{
    extern void (*lbl_802256A8[])(void *);
    lbl_802256A8[((unsigned char *)object)[0x90]](object);
}

void fn_800F022C(void *object)
{
    *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x700;
    *(unsigned int *)((unsigned char *)object + 0x178) |= 0xa0000;
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F0250)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0250.s"
}

void fn_800F0354(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0360(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F036C(void *object) {
}

void fn_800F0370(void *object)
{
    extern void (*lbl_802256C4[])(void *);
    lbl_802256C4[((unsigned char *)object)[0x90]](object);
}

void fn_800F03A8(void *object) {
    ((unsigned char *)object)[0x90]++;
}

void fn_800F03B8(void *object)
{
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    fn_801A7E7C(object, 0x10, 1, 2, 0x20, 8);
}

void fn_800F03EC(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F03F8(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

extern void (*lbl_802256D4[])(void *);

void fn_800F0404(void *object)
{
    lbl_802256D4[((unsigned char *)object)[0x90]](object);
}

void fn_800F043C(void *object)
{
    ((unsigned char *)object)[0x277] = 0x80;
    *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x10;
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F045C(void *object)
{
}

void fn_800F0460(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F046C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F0478)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0478.s"
}

void fn_800F04C4(void *object)
{
    ((unsigned char *)object)[0x90]++;
}

INCLUDE_ASM(fn_800F04D4)
{
#include "asm/nonmatchings/game/om_objects/fn_800F04D4.s"
}

void fn_800F0548(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0554(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F0560)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0560.s"
}

void fn_800F0598(void *object)
{
    *(float *)((unsigned char *)object + 0xAC) = 0.0f;
    *(float *)((unsigned char *)object + 0xB0) = 0.0f;
    ((unsigned char *)object)[0x90]++;
}

INCLUDE_ASM(fn_800F05B8)
{
#include "asm/nonmatchings/game/om_objects/fn_800F05B8.s"
}

void fn_800F096C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0978(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F0984)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0984.s"
}

void fn_800F09BC(void *object) {
    ++((unsigned char *)object)[0x90];
}

INCLUDE_ASM(fn_800F09CC)
{
#include "asm/nonmatchings/game/om_objects/fn_800F09CC.s"
}

void fn_800F0AD0(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0ADC(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F0AE8)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0AE8.s"
}

void fn_800F0B20(void *object) {
    *(unsigned int *)((unsigned char *)object + 0x8c) &= ~4u;
    ++((unsigned char *)object)[0x90];
}

INCLUDE_ASM(fn_800F0B3C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0B3C.s"
}

void fn_800F0C24(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0C30(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F0C3C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0C3C.s"
}

INCLUDE_ASM(fn_800F0C74)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0C74.s"
}

INCLUDE_ASM(fn_800F0CD8)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0CD8.s"
}

void fn_800F0D30(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0D3C(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F0D48)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0D48.s"
}

INCLUDE_ASM(fn_800F0D80)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0D80.s"
}

INCLUDE_ASM(fn_800F0E4C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0E4C.s"
}

void fn_800F0F54(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F0F60(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F0F6C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0F6C.s"
}

INCLUDE_ASM(fn_800F0FA4)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0FA4.s"
}

INCLUDE_ASM(fn_800F0FF0)
{
#include "asm/nonmatchings/game/om_objects/fn_800F0FF0.s"
}

extern void fn_8019C7CC(void *object);

void fn_800F1120(void *object) {
    fn_8019C7CC(object);
}

INCLUDE_ASM(fn_800F1140)
{
#include "asm/nonmatchings/game/om_objects/fn_800F1140.s"
}

INCLUDE_ASM(fn_800F1178)
{
#include "asm/nonmatchings/game/om_objects/fn_800F1178.s"
}

void fn_800F11D8(void *object)
{
    extern void fn_801A7E7C(void *object, int, int, int, int, int);
    fn_801A7E7C(object, 0x10, 2, 4, 0x18, 0x10);
}

void fn_800F120C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1218(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F1224)
{
#include "asm/nonmatchings/game/om_objects/fn_800F1224.s"
}

INCLUDE_ASM(fn_800F125C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F125C.s"
}

INCLUDE_ASM(fn_800F12AC)
{
#include "asm/nonmatchings/game/om_objects/fn_800F12AC.s"
}

void fn_800F1368(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1374(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F1380)
{
#include "asm/nonmatchings/game/om_objects/fn_800F1380.s"
}

INCLUDE_ASM(fn_800F13B8)
{
#include "asm/nonmatchings/game/om_objects/fn_800F13B8.s"
}

INCLUDE_ASM(fn_800F1408)
{
#include "asm/nonmatchings/game/om_objects/fn_800F1408.s"
}

INCLUDE_ASM(fn_800F16B8)
{
#include "asm/nonmatchings/game/om_objects/fn_800F16B8.s"
}

INCLUDE_ASM(fn_800F1BA8)
{
#include "asm/nonmatchings/game/om_objects/fn_800F1BA8.s"
}

void fn_800F1BE0(void *object)
{
    *(float *)((unsigned char *)object + 0xA4) = 0.0f;
    ((unsigned char *)object)[0x90]++;
}

void fn_800F1BFC(void *object)
{
    extern unsigned char *lbl_803381B0;
    *(float *)((unsigned char *)object + 0x74) +=
        *(float *)(lbl_803381B0 + 0x52478) * 0.06981317f;
}

void fn_800F1C20(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1C2C(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F1C38)
{
#include "asm/nonmatchings/game/om_objects/fn_800F1C38.s"
}

void fn_800F1C70(void *object)
{
    ((unsigned char *)object)[0x90]++;
}

INCLUDE_ASM(fn_800F1C80)
{
#include "asm/nonmatchings/game/om_objects/fn_800F1C80.s"
}

void fn_800F1D20(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1D2C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F1D38)
{
#include "asm/nonmatchings/game/om_objects/fn_800F1D38.s"
}

void fn_800F1D70(void *object)
{
    extern unsigned char *lbl_803381B0;
    *(float *)(lbl_803381B0 + 0x52424) = *(float *)((unsigned char *)object + 0x64);
    ((unsigned char *)object)[0x90]++;
}

void fn_800F1D90(void *object)
{
    extern void fn_801A7E7C(void *, int, int, int, int, int);
    fn_801A7E7C(object, 4, 2, 2, 10, 10);
}

void fn_800F1DC4(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F1DD0(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F1DDC)
{
#include "asm/nonmatchings/game/om_objects/fn_800F1DDC.s"
}

INCLUDE_ASM(fn_800F1E14)
{
#include "asm/nonmatchings/game/om_objects/fn_800F1E14.s"
}

INCLUDE_ASM(fn_800F1E68)
{
#include "asm/nonmatchings/game/om_objects/fn_800F1E68.s"
}

void fn_800F2054(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F2060(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F206C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F206C.s"
}

INCLUDE_ASM(fn_800F2104)
{
#include "asm/nonmatchings/game/om_objects/fn_800F2104.s"
}

INCLUDE_ASM(fn_800F236C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F236C.s"
}

void fn_800F23B8(void *object)
{
    *(float *)((unsigned char *)object + 0xB0) = 60.0f;
    ((unsigned char *)object)[0x90]++;
}

INCLUDE_ASM(fn_800F23D4)
{
#include "asm/nonmatchings/game/om_objects/fn_800F23D4.s"
}

void fn_800F2550(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F255C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F2568)
{
#include "asm/nonmatchings/game/om_objects/fn_800F2568.s"
}

void fn_800F25CC(void *object)
{
    *(void **)(*(unsigned char **)((unsigned char *)object + 0x304) + 0xc) =
        (unsigned char *)object + 0x220;
    ++((unsigned char *)object)[0x90];
}

void fn_800F25E8(void* object)
{
}

void fn_800F25EC(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F25F8(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F2604)
{
#include "asm/nonmatchings/game/om_objects/fn_800F2604.s"
}

INCLUDE_ASM(fn_800F263C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F263C.s"
}

INCLUDE_ASM(fn_800F26B8)
{
#include "asm/nonmatchings/game/om_objects/fn_800F26B8.s"
}

INCLUDE_ASM(fn_800F26F0)
{
#include "asm/nonmatchings/game/om_objects/fn_800F26F0.s"
}

INCLUDE_ASM(fn_800F29F0)
{
#include "asm/nonmatchings/game/om_objects/fn_800F29F0.s"
}

INCLUDE_ASM(fn_800F2C58)
{
#include "asm/nonmatchings/game/om_objects/fn_800F2C58.s"
}

extern void fn_8019C7CC(void *object);

void fn_800F2DA4(void *object)
{
    fn_8019C7CC(object);
}

INCLUDE_ASM(fn_800F2DC4)
{
#include "asm/nonmatchings/game/om_objects/fn_800F2DC4.s"
}

INCLUDE_ASM(fn_800F2F68)
{
#include "asm/nonmatchings/game/om_objects/fn_800F2F68.s"
}

void fn_800F2FA0(void *object)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(object, 1, 0);
}

INCLUDE_ASM(fn_800F2FC8)
{
#include "asm/nonmatchings/game/om_objects/fn_800F2FC8.s"
}

INCLUDE_ASM(fn_800F3000)
{
#include "asm/nonmatchings/game/om_objects/fn_800F3000.s"
}

INCLUDE_ASM(fn_800F3038)
{
#include "asm/nonmatchings/game/om_objects/fn_800F3038.s"
}

void fn_800F3550(void *object)
{
    fn_8019C7CC(object);
}

INCLUDE_ASM(fn_800F3570)
{
#include "asm/nonmatchings/game/om_objects/fn_800F3570.s"
}

INCLUDE_ASM(fn_800F35BC)
{
#include "asm/nonmatchings/game/om_objects/fn_800F35BC.s"
}

INCLUDE_ASM(fn_800F3640)
{
#include "asm/nonmatchings/game/om_objects/fn_800F3640.s"
}

INCLUDE_ASM(fn_800F3A2C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F3A2C.s"
}

INCLUDE_ASM(fn_800F3A7C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F3A7C.s"
}

INCLUDE_ASM(fn_800F3B20)
{
#include "asm/nonmatchings/game/om_objects/fn_800F3B20.s"
}

void fn_800F3B6C(void *object)
{
    unsigned char *linked = *(unsigned char **)((unsigned char *)object + 0x304);
    if (linked != 0) {
        linked[5] = 1;
    }
    ++((unsigned char *)object)[0x90];
}

void fn_800F3B90(void *object) {
}

void fn_800F3B94(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F3BA0(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F3BAC)
{
#include "asm/nonmatchings/game/om_objects/fn_800F3BAC.s"
}

INCLUDE_ASM(fn_800F3BE4)
{
#include "asm/nonmatchings/game/om_objects/fn_800F3BE4.s"
}

INCLUDE_ASM(fn_800F3D74)
{
#include "asm/nonmatchings/game/om_objects/fn_800F3D74.s"
}

void fn_800F3E18(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F3E24(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F3E30)
{
#include "asm/nonmatchings/game/om_objects/fn_800F3E30.s"
}

INCLUDE_ASM(fn_800F3EDC)
{
#include "asm/nonmatchings/game/om_objects/fn_800F3EDC.s"
}

INCLUDE_ASM(fn_800F3F44)
{
#include "asm/nonmatchings/game/om_objects/fn_800F3F44.s"
}

INCLUDE_ASM(fn_800F3F7C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F3F7C.s"
}

INCLUDE_ASM(fn_800F4174)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4174.s"
}

INCLUDE_ASM(fn_800F4380)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4380.s"
}

INCLUDE_ASM(fn_800F43FC)
{
#include "asm/nonmatchings/game/om_objects/fn_800F43FC.s"
}

INCLUDE_ASM(fn_800F4448)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4448.s"
}

INCLUDE_ASM(fn_800F4488)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4488.s"
}

INCLUDE_ASM(fn_800F4578)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4578.s"
}

INCLUDE_ASM(fn_800F46B0)
{
#include "asm/nonmatchings/game/om_objects/fn_800F46B0.s"
}

INCLUDE_ASM(fn_800F4758)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4758.s"
}

INCLUDE_ASM(fn_800F47C8)
{
#include "asm/nonmatchings/game/om_objects/fn_800F47C8.s"
}

INCLUDE_ASM(fn_800F48A4)
{
#include "asm/nonmatchings/game/om_objects/fn_800F48A4.s"
}

INCLUDE_ASM(fn_800F4974)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4974.s"
}

INCLUDE_ASM(fn_800F49B4)
{
#include "asm/nonmatchings/game/om_objects/fn_800F49B4.s"
}

INCLUDE_ASM(fn_800F4A14)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4A14.s"
}

INCLUDE_ASM(fn_800F4A80)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4A80.s"
}

INCLUDE_ASM(fn_800F4AF0)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4AF0.s"
}

INCLUDE_ASM(fn_800F4C28)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4C28.s"
}

INCLUDE_ASM(fn_800F4D18)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4D18.s"
}

void fn_800F4D50(void *object)
{
    ((unsigned char *)object)[0x277] = 0x80;
    *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x10;
    ((unsigned char *)object)[0x90]++;
}

INCLUDE_ASM(fn_800F4D74)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4D74.s"
}

void fn_800F4DEC(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F4DF8(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F4E04)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4E04.s"
}

INCLUDE_ASM(fn_800F4E3C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F4E3C.s"
}

INCLUDE_ASM(fn_800F50FC)
{
#include "asm/nonmatchings/game/om_objects/fn_800F50FC.s"
}

INCLUDE_ASM(fn_800F5528)
{
#include "asm/nonmatchings/game/om_objects/fn_800F5528.s"
}

void fn_800F55EC(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F55F8(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F5604)
{
#include "asm/nonmatchings/game/om_objects/fn_800F5604.s"
}

INCLUDE_ASM(fn_800F56A0)
{
#include "asm/nonmatchings/game/om_objects/fn_800F56A0.s"
}

INCLUDE_ASM(fn_800F5C88)
{
#include "asm/nonmatchings/game/om_objects/fn_800F5C88.s"
}

void fn_800F629C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F62A8(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F62B4)
{
#include "asm/nonmatchings/game/om_objects/fn_800F62B4.s"
}

void fn_800F6300(void *object)
{
    *(unsigned short *)((unsigned char *)object + 0xA2) = 0;
    *(float *)((unsigned char *)object + 0xB0) = *(float *)((unsigned char *)object + 0x64);
    ((unsigned char *)object)[0x90]++;
}

void fn_800F6320(void *object) {
}

INCLUDE_ASM(fn_800F6324)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6324.s"
}

INCLUDE_ASM(fn_800F64A4)
{
#include "asm/nonmatchings/game/om_objects/fn_800F64A4.s"
}

INCLUDE_ASM(fn_800F6618)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6618.s"
}

void fn_800F6650(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F665C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F6668)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6668.s"
}

INCLUDE_ASM(fn_800F66B4)
{
#include "asm/nonmatchings/game/om_objects/fn_800F66B4.s"
}

INCLUDE_ASM(fn_800F6704)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6704.s"
}

void fn_800F694C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F6958(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F6964)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6964.s"
}

INCLUDE_ASM(fn_800F6A1C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6A1C.s"
}

INCLUDE_ASM(fn_800F6B10)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6B10.s"
}

INCLUDE_ASM(fn_800F6B54)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6B54.s"
}

INCLUDE_ASM(fn_800F6C50)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6C50.s"
}

INCLUDE_ASM(fn_800F6C88)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6C88.s"
}

INCLUDE_ASM(fn_800F6CE0)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6CE0.s"
}

INCLUDE_ASM(fn_800F6E58)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6E58.s"
}

INCLUDE_ASM(fn_800F6ECC)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6ECC.s"
}

INCLUDE_ASM(fn_800F6F70)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6F70.s"
}

INCLUDE_ASM(fn_800F6FBC)
{
#include "asm/nonmatchings/game/om_objects/fn_800F6FBC.s"
}

INCLUDE_ASM(fn_800F724C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F724C.s"
}

INCLUDE_ASM(fn_800F72D0)
{
#include "asm/nonmatchings/game/om_objects/fn_800F72D0.s"
}

INCLUDE_ASM(fn_800F731C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F731C.s"
}

INCLUDE_ASM(fn_800F7384)
{
#include "asm/nonmatchings/game/om_objects/fn_800F7384.s"
}

void fn_800F74E8(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F74F4(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F7500)
{
#include "asm/nonmatchings/game/om_objects/fn_800F7500.s"
}

INCLUDE_ASM(fn_800F75B4)
{
#include "asm/nonmatchings/game/om_objects/fn_800F75B4.s"
}

INCLUDE_ASM(fn_800F761C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F761C.s"
}

void fn_800F766C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F7678(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F7684)
{
#include "asm/nonmatchings/game/om_objects/fn_800F7684.s"
}

INCLUDE_ASM(fn_800F76D0)
{
#include "asm/nonmatchings/game/om_objects/fn_800F76D0.s"
}

INCLUDE_ASM(fn_800F775C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F775C.s"
}

void fn_800F7C20(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F7C2C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F7C38)
{
#include "asm/nonmatchings/game/om_objects/fn_800F7C38.s"
}

void fn_800F7C90(void *object) {
}

void fn_800F7C94(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F7CA0(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F7CAC)
{
#include "asm/nonmatchings/game/om_objects/fn_800F7CAC.s"
}

INCLUDE_ASM(fn_800F7CF8)
{
#include "asm/nonmatchings/game/om_objects/fn_800F7CF8.s"
}

INCLUDE_ASM(fn_800F7D5C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F7D5C.s"
}

void fn_800F7EB8(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F7EC4(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F7ED0)
{
#include "asm/nonmatchings/game/om_objects/fn_800F7ED0.s"
}

INCLUDE_ASM(fn_800F8000)
{
#include "asm/nonmatchings/game/om_objects/fn_800F8000.s"
}

INCLUDE_ASM(fn_800F8088)
{
#include "asm/nonmatchings/game/om_objects/fn_800F8088.s"
}

void fn_800F8218(void *object) {
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F8224(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F8230)
{
#include "asm/nonmatchings/game/om_objects/fn_800F8230.s"
}

void fn_800F8268(void *object)
{
    typedef struct { float x, y, z; } Vector;
    *(Vector *)((unsigned char *)object + 0x7AC) =
        *(Vector *)((unsigned char *)object + 0x60);
    ((unsigned char *)object)[0x90]++;
}

INCLUDE_ASM(fn_800F8298)
{
#include "asm/nonmatchings/game/om_objects/fn_800F8298.s"
}

void fn_800F8378(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F8384(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F8390)
{
#include "asm/nonmatchings/game/om_objects/fn_800F8390.s"
}

INCLUDE_ASM(fn_800F83C8)
{
#include "asm/nonmatchings/game/om_objects/fn_800F83C8.s"
}

INCLUDE_ASM(fn_800F84A0)
{
#include "asm/nonmatchings/game/om_objects/fn_800F84A0.s"
}

void fn_800F8614(void *object)
{
    fn_8019C7CC(object);
}

INCLUDE_ASM(fn_800F8634)
{
#include "asm/nonmatchings/game/om_objects/fn_800F8634.s"
}

INCLUDE_ASM(fn_800F866C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F866C.s"
}

INCLUDE_ASM(fn_800F87D4)
{
#include "asm/nonmatchings/game/om_objects/fn_800F87D4.s"
}

INCLUDE_ASM(fn_800F8834)
{
#include "asm/nonmatchings/game/om_objects/fn_800F8834.s"
}

void fn_800F886C(void *object)
{
    *(short *)((unsigned char *)object + 0x9c) = 0;
    *(unsigned int *)((unsigned char *)object + 0x8c) |= 0x10;
    ((unsigned char *)object)[0x90] = 1;
}

INCLUDE_ASM(fn_800F888C)
{
#include "asm/nonmatchings/game/om_objects/fn_800F888C.s"
}

void fn_800F891C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F8928(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F8934(void *object)
{
}

INCLUDE_ASM(fn_800F8938)
{
#include "asm/nonmatchings/game/om_objects/fn_800F8938.s"
}

void fn_800F8970(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F897C(void *object) {
}

void fn_800F8980(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F898C(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

void fn_800F8998(void *object)
{
    ((unsigned char *)object)[0x90] = 1;
}

extern int fn_800E36CC(unsigned char *entity);

void fn_800F89A4(unsigned char *entity)
{
    fn_800E36CC(entity);
}
