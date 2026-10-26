#include "include_asm.h"

extern void (*lbl_8023E6D8[])(unsigned char *);

void fn_8013F268(unsigned char *event) {
    lbl_8023E6D8[event[0x90]](event);
}

void fn_8013F2A0(unsigned char *event) {
    event[0x90] = 1;
}

INCLUDE_ASM(fn_8013F2AC)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8013F2AC.s"
}

INCLUDE_ASM(fn_8013F924)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8013F924.s"
}

INCLUDE_ASM(fn_8013FDE0)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8013FDE0.s"
}

INCLUDE_ASM(fn_8013FE30)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8013FE30.s"
}

INCLUDE_ASM(fn_8013FF2C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8013FF2C.s"
}

INCLUDE_ASM(fn_80140338)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80140338.s"
}

INCLUDE_ASM(fn_8014066C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014066C.s"
}

INCLUDE_ASM(fn_80140758)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80140758.s"
}

INCLUDE_ASM(fn_80140CDC)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80140CDC.s"
}

INCLUDE_ASM(fn_8014143C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014143C.s"
}

INCLUDE_ASM(fn_8014148C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014148C.s"
}

INCLUDE_ASM(fn_801414D4)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801414D4.s"
}

INCLUDE_ASM(fn_80141728)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80141728.s"
}

extern void (*lbl_8023E6F4[3])(void *event);

void fn_80141D80(void *event) {
    lbl_8023E6F4[((unsigned char *)event)[0x90]](event);
}

INCLUDE_ASM(fn_80141DB8)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80141DB8.s"
}

INCLUDE_ASM(fn_80141E64)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80141E64.s"
}

INCLUDE_ASM(fn_801421B4)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801421B4.s"
}

INCLUDE_ASM(fn_80142200)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80142200.s"
}

INCLUDE_ASM(fn_80142254)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80142254.s"
}

INCLUDE_ASM(fn_801422E0)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801422E0.s"
}

INCLUDE_ASM(fn_801424B0)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801424B0.s"
}

INCLUDE_ASM(fn_8014253C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014253C.s"
}

INCLUDE_ASM(fn_801427D0)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801427D0.s"
}

INCLUDE_ASM(fn_80142A3C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80142A3C.s"
}

extern void (*lbl_8023E708[])(void *event);

void fn_80142BDC(void *event) {
    lbl_8023E708[((unsigned char *)event)[0x90]](event);
}

INCLUDE_ASM(fn_80142C14)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80142C14.s"
}

INCLUDE_ASM(fn_80142D44)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80142D44.s"
}

INCLUDE_ASM(fn_80142DE0)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80142DE0.s"
}

void fn_801430B4(void *event) {
    extern void (*lbl_8023E714[3])(void *);
    lbl_8023E714[((unsigned char *)event)[0x90]](event);
}

INCLUDE_ASM(fn_801430EC)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801430EC.s"
}

INCLUDE_ASM(fn_8014355C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014355C.s"
}

INCLUDE_ASM(fn_801436CC)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801436CC.s"
}

INCLUDE_ASM(fn_80143F10)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80143F10.s"
}

INCLUDE_ASM(fn_801440A0)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801440A0.s"
}

extern void (*lbl_8023E768[])(void *);

void fn_80144158(void *event) {
    lbl_8023E768[((unsigned char *)event)[0x90]](event);
}

void fn_80144190(void *event) {
    ((unsigned char *)event)[0x90] = 1;
}

INCLUDE_ASM(fn_8014419C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014419C.s"
}

INCLUDE_ASM(fn_801442A0)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801442A0.s"
}

void fn_80144318(void *event) {
}

INCLUDE_ASM(fn_8014431C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014431C.s"
}

extern void (*lbl_8023E770[3])(void *event);

void fn_80144494(void *event) {
    lbl_8023E770[((unsigned char *)event)[0x90]](event);
}

INCLUDE_ASM(fn_801444CC)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801444CC.s"
}

INCLUDE_ASM(fn_80144598)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80144598.s"
}

INCLUDE_ASM(fn_80144680)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80144680.s"
}

extern void (*lbl_8023E77C[4])(void *event);

void fn_80144828(void *event) {
    lbl_8023E77C[((unsigned char *)event)[0x90]](event);
}

INCLUDE_ASM(fn_80144860)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80144860.s"
}

INCLUDE_ASM(fn_80144B70)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80144B70.s"
}

INCLUDE_ASM(fn_80144E04)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80144E04.s"
}

INCLUDE_ASM(fn_801455B0)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801455B0.s"
}

INCLUDE_ASM(fn_8014564C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014564C.s"
}

INCLUDE_ASM(fn_80145A60)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80145A60.s"
}

INCLUDE_ASM(fn_80146860)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80146860.s"
}

INCLUDE_ASM(fn_801468B0)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801468B0.s"
}

INCLUDE_ASM(fn_80146A8C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80146A8C.s"
}

INCLUDE_ASM(fn_80146E7C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80146E7C.s"
}

INCLUDE_ASM(fn_80147040)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80147040.s"
}

void fn_80147270(void *event) {
    extern void (*lbl_8023E79C[])(void *);
    lbl_8023E79C[((unsigned char *)event)[0x90]](event);
}

INCLUDE_ASM(fn_801472A8)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801472A8.s"
}

INCLUDE_ASM(fn_801474B4)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801474B4.s"
}

void fn_801476A8(void *event) {
    extern void (*lbl_8023E7A4[])(void *);
    lbl_8023E7A4[((unsigned char *)event)[0x90]](event);
}

INCLUDE_ASM(fn_801476E0)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801476E0.s"
}

INCLUDE_ASM(fn_801477C8)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801477C8.s"
}

void fn_8014798C(void *event) {
    extern void (*lbl_8023E7AC[3])(void *);
    lbl_8023E7AC[((unsigned char *)event)[0x90]](event);
}

INCLUDE_ASM(fn_801479C4)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801479C4.s"
}

INCLUDE_ASM(fn_80147AB4)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80147AB4.s"
}

INCLUDE_ASM(fn_80147CC8)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80147CC8.s"
}

extern void (*lbl_8023E8A8[4])(void *event);

void fn_80147EBC(void *event) {
    lbl_8023E8A8[((unsigned char *)event)[0x90]](event);
}

INCLUDE_ASM(fn_80147EF4)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80147EF4.s"
}

INCLUDE_ASM(fn_801480BC)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801480BC.s"
}

INCLUDE_ASM(fn_8014858C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014858C.s"
}

INCLUDE_ASM(fn_8014872C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014872C.s"
}

INCLUDE_ASM(fn_80148914)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80148914.s"
}

INCLUDE_ASM(fn_80148A00)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80148A00.s"
}

INCLUDE_ASM(fn_80148A48)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80148A48.s"
}

void fn_80148C94(void *event) {
    extern void (*lbl_8023E8B8[3])(void *);
    lbl_8023E8B8[((unsigned char *)event)[0x90]](event);
}

INCLUDE_ASM(fn_80148CCC)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80148CCC.s"
}

INCLUDE_ASM(fn_80148EC8)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80148EC8.s"
}

INCLUDE_ASM(fn_80149430)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80149430.s"
}

INCLUDE_ASM(fn_801499F8)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_801499F8.s"
}

void fn_80149A94(void *event) {
    extern void (*lbl_8023FA48[])(void *);
    lbl_8023FA48[((unsigned char *)event)[0x90]](event);
}

void fn_80149ACC(void *event) {
    ((unsigned char *)event)[0x90] = 1;
}

void fn_80149AD8(void *event) {
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_8023F928[];
    extern unsigned char lbl_8023F868[];

    fn_8018D1FC(event, 24, lbl_8023F928, lbl_8023F868, 0);
}

extern void (*lbl_8023FAE8[])(unsigned char *);

void fn_80149B10(unsigned char *event) {
    lbl_8023FAE8[event[0x90]](event);
}

void fn_80149B48(unsigned char *event) {
    event[0x90] = 1;
}

void fn_80149B54(void *event) {
    extern unsigned char lbl_8023FADC[];
    extern unsigned char lbl_8023FAD4[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    fn_8018D1FC(event, 1, lbl_8023FADC, lbl_8023FAD4, 1);
}

void fn_80149B8C(void *event) {
    extern void (*lbl_8023FAF0[])(void *);
    lbl_8023FAF0[((unsigned char *)event)[0x90]](event);
}

INCLUDE_ASM(fn_80149BC4)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80149BC4.s"
}

INCLUDE_ASM(fn_80149DF0)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80149DF0.s"
}

void fn_80149EA4(unsigned char *event) {
    extern void (*lbl_8023FAF8[])(unsigned char *);
    lbl_8023FAF8[event[0x90]](event);
}

void fn_80149EDC(unsigned char *event) {
    event[0x90] = 1;
}

INCLUDE_ASM(fn_80149EE8)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80149EE8.s"
}

INCLUDE_ASM(fn_80149FBC)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_80149FBC.s"
}

void fn_8014A04C(unsigned char *event) {
    if (event[0xCD] == 0) {
        event[0xCD]++;
    }
}

void fn_8014A064(void *event) {
    unsigned char *bytes = event;
    if (bytes[0x92] == 0) {
        bytes[0x92]++;
    }
}

INCLUDE_ASM(fn_8014A07C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014A07C.s"
}

INCLUDE_ASM(fn_8014A0CC)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014A0CC.s"
}

INCLUDE_ASM(fn_8014A134)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014A134.s"
}

INCLUDE_ASM(fn_8014A240)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014A240.s"
}

INCLUDE_ASM(fn_8014A418)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014A418.s"
}

INCLUDE_ASM(fn_8014A4E4)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014A4E4.s"
}

void fn_8014A620(void *event) {
    extern void (*lbl_8023FCE0[3])(void *);
    lbl_8023FCE0[((unsigned char *)event)[0x90]](event);
}

INCLUDE_ASM(fn_8014A658)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014A658.s"
}

INCLUDE_ASM(fn_8014A73C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014A73C.s"
}

INCLUDE_ASM(fn_8014A784)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014A784.s"
}

void fn_8014AE24(void *event) {
    extern void (*lbl_8023FCEC[3])(void *);
    lbl_8023FCEC[((unsigned char *)event)[0x90]](event);
}

INCLUDE_ASM(fn_8014AE5C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014AE5C.s"
}

INCLUDE_ASM(fn_8014AF40)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014AF40.s"
}

INCLUDE_ASM(fn_8014AFA8)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014AFA8.s"
}

INCLUDE_ASM(fn_8014B210)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014B210.s"
}

INCLUDE_ASM(fn_8014B26C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014B26C.s"
}

INCLUDE_ASM(fn_8014B54C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014B54C.s"
}

INCLUDE_ASM(fn_8014B610)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014B610.s"
}

INCLUDE_ASM(fn_8014B8EC)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014B8EC.s"
}

INCLUDE_ASM(fn_8014B934)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014B934.s"
}

INCLUDE_ASM(fn_8014B990)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014B990.s"
}

extern void fn_8018A744(void *event, int flag);
extern void fn_8019CF9C(void *event);

void fn_8014BACC(void *event) {
    fn_8018A744(event, 0);
    fn_8019CF9C(event);
}

INCLUDE_ASM(fn_8014BB04)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014BB04.s"
}

INCLUDE_ASM(fn_8014BE5C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014BE5C.s"
}

INCLUDE_ASM(fn_8014C2A8)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014C2A8.s"
}

INCLUDE_ASM(fn_8014C634)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014C634.s"
}

INCLUDE_ASM(fn_8014CAD4)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014CAD4.s"
}

INCLUDE_ASM(fn_8014CE20)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014CE20.s"
}

INCLUDE_ASM(fn_8014CF18)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014CF18.s"
}

INCLUDE_ASM(fn_8014D014)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014D014.s"
}

INCLUDE_ASM(fn_8014D098)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014D098.s"
}

INCLUDE_ASM(fn_8014D544)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014D544.s"
}

INCLUDE_ASM(fn_8014DAA8)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014DAA8.s"
}

INCLUDE_ASM(fn_8014E15C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014E15C.s"
}

INCLUDE_ASM(fn_8014E644)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014E644.s"
}

void fn_8014E73C(void *event) {
    extern void (*lbl_80240AB4[])(void *);
    lbl_80240AB4[((unsigned char *)event)[0x90]](event);
}

void fn_8014E774(void *event) {
    ((unsigned char *)event)[0x90] = 1;
}

void fn_8014E780(void *event) {
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_80240988[];
    extern unsigned char lbl_802408C0[];

    fn_8018D1FC(event, 25, lbl_80240988, lbl_802408C0, 0);
}

INCLUDE_ASM(fn_8014E7B8)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014E7B8.s"
}

INCLUDE_ASM(fn_8014E7F0)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014E7F0.s"
}

INCLUDE_ASM(fn_8014E83C)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014E83C.s"
}

INCLUDE_ASM(fn_8014E874)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014E874.s"
}

INCLUDE_ASM(fn_8014E8D0)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014E8D0.s"
}

void fn_8014E984(void *event) {
}

INCLUDE_ASM(fn_8014E988)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014E988.s"
}

INCLUDE_ASM(fn_8014E9E8)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014E9E8.s"
}

INCLUDE_ASM(fn_8014EBE0)
{
#include "asm/nonmatchings/game/stage_scene_events_028_054_front/fn_8014EBE0.s"
}
