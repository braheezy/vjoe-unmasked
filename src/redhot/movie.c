#include "include_asm.h"

typedef unsigned int u32;
typedef unsigned char u8;
typedef void (*MovieStateHandler)(void*);

extern u32* lbl_80337674;
extern MovieStateHandler lbl_80223B04[];
extern void fn_801D0E9C(void*);
extern void fn_8019C444(void*);
extern void fn_800E7168(void*, int, int, float, float, int, void*, void*, int, void*, void*, void*, int);

void movie_audio_callback(u32* audio) {
    extern void* fn_800E8564(void*);
    extern void fn_801D1068(int);
    extern void fn_800E5DC4(void);
    extern void debug_printf(char*, ...);
    extern void debug_panic(char*, int, char*, ...);
    extern char lbl_80201F5C[], lbl_80201F70[], lbl_80201F8C[];
    unsigned int rate;
    if (audio == lbl_80337674 + 3) {
        rate = (unsigned int)fn_800E8564((void*)audio[2]);
        switch (rate) {
        case 48042:
        case 48043:
            fn_801D1068(1);
            break;
        case 32028:
            fn_801D1068(0);
            break;
        case 0:
            debug_printf(lbl_80201F5C);
            return;
        default:
            debug_panic(lbl_80201F70, 0x349, lbl_80201F8C);
            return;
        }
        if (rate) {
            audio[4] = 0;
            audio[5] = ((u32 (*)(void*))fn_801D0E9C)((void*)fn_800E5DC4);
            audio[0] |= 2;
            fn_800E5DC4();
        }
    }
}

INCLUDE_ASM(fn_800E5DC4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E5DC4.s"
}

void fn_800E5E2C(int arg0) {
    u32* base = lbl_80337674;

    if (arg0 == (int)(base + 3) && (base[3] & 2)) {
        fn_801D0E9C(*(void**)(arg0 + 0x14));
    }
}

void fn_800E5E6C(void* movie) {
    extern void fn_800E7120(void*);
    lbl_80223B04[*(u8*)((char*)movie + 0x90)](movie);

    if (*(int*)((char*)movie + 0x7A8) < 0) {
        fn_8019C444(movie);
    } else {
        fn_800E7120(movie);
    }
}

void fn_800E5ED0(void* movie) {
    extern int lbl_80337680, lbl_80337684, lbl_80337688, lbl_8033768C;
    extern char lbl_8022348C[], lbl_8022356C[], lbl_80223570[], lbl_80223730[];
    extern char lbl_802237F8[], lbl_802238D8[], lbl_802238DC[], lbl_80223A9C[];
    if (((u8*)movie)[0x94] == 0)
        fn_800E7168(movie, 3, 9, 29.0f, -5.0f, lbl_80337680,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 2);
    if (((u8*)movie)[0x94] == 1)
        fn_800E7168(movie, 9, 9, 21.0f, -16.0f, lbl_80337680,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 2);
    if (((u8*)movie)[0x94] == 2)
        fn_800E7168(movie, 5, 9, -5.0f, 17.0f, 0,
            lbl_8022348C, lbl_8022356C, 0, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 0);
    if (((u8*)movie)[0x94] == 3)
        fn_800E7168(movie, 9, 9, -4.0f, -11.0f, 0,
            lbl_8022348C, lbl_8022356C, 0, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 0);
    if (((u8*)movie)[0x94] == 4)
        fn_800E7168(movie, 7, 5, -9.0f, 1.0f, lbl_80337688,
            lbl_802237F8, lbl_802238D8, lbl_8033768C, lbl_802238DC, lbl_80223A9C,
            *(void**)((char*)movie + 0x250), 2);
    if (((u8*)movie)[0x94] == 5)
        fn_800E7168(movie, 2, 7, 15.0f, -7.0f, 0,
            lbl_802237F8, lbl_802238D8, 0, lbl_802238DC, lbl_80223A9C,
            *(void**)((char*)movie + 0x250), 4);
    if (((u8*)movie)[0x94] == 6)
        fn_800E7168(movie, 3, 9, 34.0f, -8.0f, lbl_80337680,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 4);
    if (((u8*)movie)[0x94] == 7)
        fn_800E7168(movie, 9, 9, 21.0f, -16.0f, lbl_80337680,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 2);
    if (((u8*)movie)[0x94] == 8)
        fn_800E7168(movie, 3, 9, 34.0f, -8.0f, lbl_80337680,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 4);
    if (((u8*)movie)[0x94] == 9)
        fn_800E7168(movie, 3, 9, 29.0f, -5.0f, lbl_80337680,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 2);
    if (((u8*)movie)[0x94] == 10)
        fn_800E7168(movie, 3, 9, 50.0f, -10.0f, 0,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 0);
    if (((u8*)movie)[0x94] == 11)
        fn_800E7168(movie, 9, 9, 40.0f, -15.0f, 0,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 0);
    if (((u8*)movie)[0x94] == 12)
        fn_800E7168(movie, 3, 9, 80.0f, -10.0f, 0,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 0);
    if (((u8*)movie)[0x94] == 2)
        *(u32*)((char*)movie + 0x8c) &= ~0x100;
    if (((u8*)movie)[0x94] == 3)
        *(u32*)((char*)movie + 0x8c) &= ~0x100;
    if (((u8*)movie)[0x94] == 4)
        *(u32*)((char*)movie + 0x8c) &= ~0x100;
    if (((u8*)movie)[0x94] == 5)
        *(u32*)((char*)movie + 0x8c) &= ~0x100;
}

void fn_800E649C(void* movie)
{
    extern void fn_800E73B0(void*, int, void*);
    extern int lbl_80337684, lbl_8033768C;
    extern unsigned char lbl_80223738[], lbl_80223798[], lbl_80223AA4[];
    if (((unsigned char*)movie)[0x94] == 0)
        fn_800E73B0(movie, lbl_80337684, lbl_80223738);
    if (((unsigned char*)movie)[0x94] == 1)
        fn_800E73B0(movie, lbl_80337684, lbl_80223738);
    if (((unsigned char*)movie)[0x94] == 2)
        fn_800E73B0(movie, 0, lbl_80223738);
    if (((unsigned char*)movie)[0x94] == 3)
        fn_800E73B0(movie, 0, lbl_80223738);
    if (((unsigned char*)movie)[0x94] == 4)
        fn_800E73B0(movie, lbl_8033768C, lbl_80223AA4);
    if (((unsigned char*)movie)[0x94] == 5)
        fn_800E73B0(movie, 0, lbl_80223AA4);
    if (((unsigned char*)movie)[0x94] == 6)
        fn_800E73B0(movie, lbl_80337684, lbl_80223738);
    if (((unsigned char*)movie)[0x94] == 7)
        fn_800E73B0(movie, lbl_80337684, lbl_80223738);
    if (((unsigned char*)movie)[0x94] == 8)
        fn_800E73B0(movie, lbl_80337684, lbl_80223738);
    if (((unsigned char*)movie)[0x94] == 9)
        fn_800E73B0(movie, lbl_80337684, lbl_80223738);
    if (((unsigned char*)movie)[0x94] == 10)
        fn_800E73B0(movie, lbl_80337684, lbl_80223798);
    if (((unsigned char*)movie)[0x94] == 11)
        fn_800E73B0(movie, lbl_80337684, lbl_80223798);
    if (((unsigned char*)movie)[0x94] == 12)
        fn_800E73B0(movie, lbl_80337684, lbl_80223798);
}

void fn_800E6660(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E666C(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6678(void) {
}

void fn_800E667C(void) {
}

void fn_800E6680(void* movie) {
    extern char lbl_80201FF8[];
    extern char lbl_80223B20[], lbl_80223C00[], lbl_80223C04[], lbl_80223DC4[];
    if (*(float*)((char*)movie + 0x78) > *(float*)lbl_80201FF8) {
        fn_800E7168(movie, 9, 9, 21.0f, -16.0f, 4,
            lbl_80223B20, lbl_80223C00, 0, lbl_80223C04, lbl_80223DC4,
            *(void**)((char*)movie + 0x250), 2);
    } else {
        fn_800E7168(movie, 9, 9, 21.0f, -16.0f, 4,
            lbl_80223B20, lbl_80223C00, 8, lbl_80223C04, lbl_80223DC4,
            *(void**)((char*)movie + 0x250), 2);
    }
}

void fn_800E6764(void* movie) {
    extern char lbl_80202004[];
    extern char lbl_80223DCC[];
    extern void fn_800E73B0(void*, int, void*);
    if (*(float*)((char*)movie + 0x78) > *(float*)lbl_80202004) {
        fn_800E73B0(movie, 0, lbl_80223DCC);
    } else {
        fn_800E73B0(movie, 8, lbl_80223DCC);
    }
}

void fn_800E67B8(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E67C4(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E67D0(void) {
}

void fn_800E67D4(void) {
}

void fn_800E67D8(void* movie) {
    extern char lbl_80223E48[], lbl_80223F28[], lbl_80223F2C[], lbl_802240EC[];
    extern void fn_800E7168(void*, int, int, float, float, int, void*, void*, int, void*, void*, void*, int);
    fn_800E7168(movie, 5, 9, -6.0f, 18.0f, 0, lbl_80223E48, lbl_80223F28, 0, lbl_80223F2C,
        lbl_802240EC, *(void**)((char*)movie + 0x250), 1);
    *(u32*)((char*)movie + 0x8c) &= ~0x100;
}

void fn_800E6864(void* movie) {
    extern char lbl_802240F4[];
    extern void fn_800E73B0(void*, int, void*);
    fn_800E73B0(movie, 0, lbl_802240F4);
}

void fn_800E6890(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E689C(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E68A8(void) {
}

void fn_800E68AC(void) {
}

void fn_800E68B0(void* movie) {
    extern unsigned char lbl_80202010[], lbl_80202014[];
    extern unsigned char lbl_80224170[], lbl_80224250[], lbl_80224254[], lbl_80224414[];
    extern void fn_800E7168(void*, int, int, float, float, int, void*, void*, int, void*, void*, void*, int);
    void* handle = *(void**)((u8*)movie + 0x250);
    fn_800E7168(movie, 9, 9, -5.0f, -12.0f, 0, lbl_80224170, lbl_80224250, 0,
                lbl_80224254, lbl_80224414, handle, 1);
    *(u32*)((u8*)movie + 0x8c) &= ~0x100;
}

void fn_800E693C(void* movie) {
    extern char lbl_8022441C[];
    extern void fn_800E73B0(void*, int, void*);
    fn_800E73B0(movie, 0, lbl_8022441C);
}

void fn_800E6968(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6974(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6980(void) {
}

void fn_800E6984(void) {
}

INCLUDE_ASM(fn_800E6988)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6988.s"
}

void fn_800E6A14(void* movie) {
    extern char lbl_80224744[];
    extern void fn_800E73B0(void*, int, void*);
    fn_800E73B0(movie, 8, lbl_80224744);
}

void fn_800E6A40(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6A4C(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6A58(void) {
}

void fn_800E6A5C(void) {
}

void fn_800E6A60(void* movie) {
 extern char lbl_80202020[], lbl_80202024[];
 extern char lbl_80224A64[], lbl_802247C0[], lbl_802248A0[], lbl_802248A4[];
 extern void fn_800E7168(void*, int, int, float, float, int, void*, void*, int, void*, void*, void*, int);
 fn_800E7168(movie, 2, 7, 15.0f, -7.0f, 0, lbl_802247C0, lbl_802248A0, 0, lbl_802248A4, lbl_80224A64, *(void**)((char*)movie+0x250), 4);
 *(u32*)((char*)movie+0x8c) &= ~0x100;
}

void fn_800E6AEC(void* movie) {
    extern char lbl_80224A6C[];
    extern void fn_800E73B0(void*, int, void*);
    fn_800E73B0(movie, 0, lbl_80224A6C);
}

void fn_800E6B18(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6B24(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6B30(void) {
}

void fn_800E6B34(void) {
}

void fn_800E6B38(void* movie) {
    extern unsigned char lbl_80224AE8[], lbl_80224BC8[], lbl_80224BCC[], lbl_80224D8C[];
    extern void fn_800E7168(void*, int, int, float, float, int, void*, void*, int, void*, void*, void*, int);
    void* resource = *(void**)((char*)movie + 0x250);
    fn_800E7168(movie, 3, 9, 34.0f, -8.0f, 4, lbl_80224AE8, lbl_80224BC8, 8, lbl_80224BCC,
                lbl_80224D8C, resource, 4);
}

void fn_800E6BAC(void* movie) {
    extern char lbl_80224D94[];
    extern void fn_800E73B0(void*, int, void*);
    fn_800E73B0(movie, 8, lbl_80224D94);
}

void fn_800E6BD8(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6BE4(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6BF0(void) {
}

void fn_800E6BF4(void) {
}

extern const float lbl_80202030[], lbl_80202034[];

extern unsigned char lbl_802250B4[], lbl_80224E10[], lbl_80224EF0[], lbl_80224EF4[];

void fn_800E6BF8(void* arg0) {
    void* resource = *(void**)((unsigned char*)arg0 + 0x250);
    fn_800E7168(arg0, 9, 9, 21.0f, -16.0f, 4, lbl_80224E10, lbl_80224EF0, 8, lbl_80224EF4,
        lbl_802250B4, resource, 2);
}

void fn_800E6C6C(void* movie) {
    extern char lbl_802250BC[];
    extern void fn_800E73B0(void*, int, void*);
    fn_800E73B0(movie, 8, lbl_802250BC);
}

void fn_800E6C98(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6CA4(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6CB0(void) {
}

void fn_800E6CB4(void) {
}

extern char lbl_80225138[];

extern char lbl_80225218[];

extern char lbl_8022521C[];

extern char lbl_802253DC[];

extern float lbl_80202038;

extern float lbl_8020203C;

void fn_800E6CB8(void* arg0) {
    fn_800E7168(arg0, 3, 9, 34.0f, -8.0f, 4, lbl_80225138, lbl_80225218, 8,
                lbl_8022521C, lbl_802253DC, *(void**)((char*)arg0 + 0x250),
                4);
}

void fn_800E6D2C(void* movie) {
    extern char lbl_802253E4[];
    extern void fn_800E73B0(void*, int, void*);
    fn_800E73B0(movie, 8, lbl_802253E4);
}

void fn_800E6D58(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6D64(void* movie) {
    *(u8*)((char*)movie + 0x90) = 1;
}

void fn_800E6D70(void) {
}

void fn_800E6D74(void) {
}

void* fn_800E6D78(void* arg, void* context, void* table, void* config) {
    extern void* fn_8019C378(int, int);
    extern void* fn_800E2DF8(int, int);
    extern int fn_801A4FD4(void*, void*, void*, void*, void*);
    extern void fn_800EA618(void*, void*, int);
    short i = 0;
    void* object;
    void* resource;
    int result;
    if (table) {
        for (i = 0; i < *(int*)table; i++) {
            if (*(int*)((char*)arg + 8) == *(unsigned short*)(*(char**)((char*)table + 8) + i * 24)) break;
        }
        if (i >= *(int*)table) return 0;
    }
    if (*(u8*)((char*)config + 0x97) == 1)
        object = fn_8019C378(*(u8*)((char*)arg + 11), 0);
    else
        object = fn_8019C378(*(u8*)((char*)arg + 11), -1);
    if (object) {
        resource = fn_800E2DF8(0x201, *(int*)(*(char**)((char*)table + 8) + i * 24 + 20));
        *(void**)((char*)object + 0x77c) = resource;
        if (resource) {
            result = fn_801A4FD4(object, arg, context, *(char**)((char*)table + 8) + i * 24, *(void**)((char*)resource + 12)) + 31;
            fn_800EA618((char*)object + 0x250, config, 0);
            if (result >= 0) goto done;
        }
        fn_8019C444(object);
        return 0;
    }
done:
    return object;
}

INCLUDE_ASM(fn_800E6EAC)
{
#include "asm/nonmatchings/redhot/movie/fn_800E6EAC.s"
}

extern u8 *lbl_803381B0;
extern MovieStateHandler lbl_80225460[];

void fn_800E6F30(int enable, int mode) {
    short i;
    for (i = 0; i < *(u32 *)(lbl_803381B0 + 0x34); i++) {
        u8 *movie = *(u8 **)lbl_803381B0 + i * 0xfa8;
        if ((*(u32 *)(movie + 0x8c) & 3) != 3) continue;
        {
            u8 *parent = *(u8 **)(movie + 0x250);
            if (parent) {
                if (parent[0x97] == 1) {
                    if (mode == 1) continue;
                } else {
                    if (mode == 0) continue;
                }
            }
        }
        if (enable) *(u32 *)(movie + 0x8c) |= 0x400000;
        else *(u32 *)(movie + 0x8c) &= ~0x400000;
        lbl_80225460[movie[0x94]](movie);
    }
}

struct Movie7080;

extern int fn_800E7080(struct Movie7080 *arg);

void fn_800E7014(void) {
    short i;
    for (i = 0; i < *(u32 *)(lbl_803381B0 + 0x34); i++) {
        u8 *movie = *(u8 **)lbl_803381B0 + i * 0xfa8;
        if (*(u32 *)(movie + 0x8c) & 1)
            fn_800E7080((struct Movie7080 *)movie);
    }
}

typedef struct Movie7080 {
    u8 pad0[0x8c];
    u32 flags;
    u8 pad90[7];
    u8 mode;
    u8 pad98[0xe0];
    u32 flags178;
    u8 pad17c[0xd4];
    struct Movie7080 *parent;
} Movie7080;

extern u8 *lbl_803381B0;

int fn_800E7080(Movie7080 *arg) {
    Movie7080 *parent = arg->parent;
    if (parent->mode == 1) {
        if ((parent->flags & 4) && !(*(u32 *)(lbl_803381B0 + 0xa80) & 0x80000) && lbl_803381B0[0x52432])
            arg->flags |= 4;
        else
            arg->flags &= ~4;
    } else {
        if ((parent->flags & 4) && !(*(u32 *)(lbl_803381B0 + 0xa80) & 0x20000) && !(parent->flags178 & 0x1000000))
            arg->flags |= 4;
        else
            arg->flags &= ~4;
    }
    if (arg->flags & 4)
        return 1;
    return 0;
}

void fn_800E7120(void* movie) {
    extern void fn_801C8398(void*);
    extern void fn_801A5F10(void*, void*, void*);
    *(u32*)((char*)movie + 0x178) |= 4;
    fn_801C8398(movie);
    fn_801A5F10(movie, *(void**)((char*)movie + 0x84),
                *(void**)((char*)movie + 0xC8));
}

INCLUDE_ASM(fn_800E7168)
{
#include "asm/nonmatchings/redhot/movie/fn_800E7168.s"
}

INCLUDE_ASM(fn_800E73B0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E73B0.s"
}

INCLUDE_ASM(fn_800E77E0)
{
#include "asm/nonmatchings/redhot/movie/fn_800E77E0.s"
}

void fn_800E7838(void) {
    extern void fn_801F3EB4(void);
    fn_801F3EB4();
}

void* fn_800E7858(void* name, u32* options) {
    extern void (*lbl_803381DC)(void*);
    extern void memset_like(void*, int, u32, ...);
    extern void* fn_800E858C(void*, u32, u32);
    extern int fn_800E8700(void*);
    extern void fn_800E78F8(void*);
    void** movie = ((void* (*)(u32))lbl_803381DC)(0x140);
    if (movie) {
        memset_like(movie, 0, 0x140);
        movie[0] = fn_800E858C(name, options ? options[0] : 0, options ? options[1] : 0);
        if (movie[0]) {
            fn_800E8700(movie[0]);
            return movie;
        }
    }
    fn_800E78F8(movie);
    return 0;
}

void fn_800E78F8(void* movie) {
    extern void fn_800E8690(void*);
    extern void (*lbl_803381E0)(void*);
    void* p;
    if (movie) {
        fn_800E8690(*(void**)movie);
        p = *(void**)((char*)movie + 0x84);
        if (p) lbl_803381E0(p);
        p = *(void**)((char*)movie + 0x88);
        if (p) lbl_803381E0(p);
        p = *(void**)((char*)movie + 0xf4);
        if (p) lbl_803381E0(p);
        p = *(void**)((char*)movie + 0x98);
        if (p) lbl_803381E0(p);
        p = *(void**)((char*)movie + 0xf8);
        if (p) lbl_803381E0(p);
        p = *(void**)((char*)movie + 0xfc);
        if (p) lbl_803381E0(p);
        lbl_803381E0(movie);
    }
}

extern int fn_800E875C(void*);
extern int fn_800E7A64(void*);
extern int fn_800E7CD8(void*);
extern void fn_800E8310(void*);

void fn_800E79CC(void* state) {
    if (*(int*)((char*)state + 0x13c))
        --*(int*)((char*)state + 0x13c);
    if (*(unsigned int*)((char*)state + 4) != 2)
        fn_800E875C(*(void**)state);
    switch (*(unsigned int*)((char*)state + 4)) {
    case 0:
        if (!fn_800E7A64(state)) break;
    case 1:
        if (!fn_800E7CD8(state)) break;
    case 2:
        fn_800E8310(state);
        break;
    }
}

extern void fn_800E8AA4(void*);

extern int fn_800E8AF4(void*, void*, unsigned int);

extern void fn_800E7ADC(void*);

extern void fn_800E7BE8(void*);

extern void fn_800E8C98(void*);

int fn_800E7A64(void* arg) {
    void* stream = *(void**)arg;
    void* header = (char*)arg + 12;
    fn_800E8AA4(stream);
    if (fn_800E8AF4(stream, header, 68)) {
        fn_800E7ADC(arg);
        fn_800E7BE8(arg);
        fn_800E8C98(stream);
        *(int*)((char*)arg + 4) = 1;
        return 1;
    }
    return 0;
}

void fn_800E7ADC(void* arg) {
    extern void (*lbl_803381DC)(void*);
    extern void fn_801F40D8(void*, void*);
    extern u32 fn_801F40FC(void*);
    extern void fn_801F4164(void*, void*);
    char* movie = arg;
    void* decoder = movie + 0x78;
    u32 width, height, size, stride, offset;
    int i;
    void* buffer;
    void* (*allocate)(u32);
    char* entry;
    *(void**)(movie + 0x88) = ((void* (*)(u32))lbl_803381DC)(*(u32*)(movie + 0x34));
    fn_801F40D8(decoder, movie + 0x40);
    buffer = ((void* (*)(u32))lbl_803381DC)(fn_801F40FC(decoder));
    *(void**)(movie + 0x84) = buffer;
    fn_801F4164(decoder, buffer);
    allocate = (void* (*)(u32))lbl_803381DC;
    width = *(unsigned short*)((char*)decoder + 4);
    *(unsigned short*)(movie + 0x8c) = width;
    height = *(unsigned short*)((char*)decoder + 6);
    *(unsigned short*)(movie + 0x8e) = height;
    size = width * height + (width >> 1) * (height >> 1) * 2;
    *(u32*)(movie + 0x90) = size;
    stride = ((size + 31) >> 5) << 5;
    *(void**)(movie + 0x98) = allocate(stride * 3);
    entry = movie + 0xa0;
    offset = 0;
    for (i = 0; i < 3; i++) {
        *(unsigned short*)(entry - 4) = -1;
        *(u32*)(entry) = *(u32*)(movie + 0x98) + offset;
        offset += stride;
        entry += 8;
    }
    movie[0x94] = 0;
    movie[0x95] = 1;
    movie[0x96] = 2;
}

void fn_800E7BE8(void* arg) {
    extern void (*lbl_803381DC)(void*);
    extern void memset_like(void*, int, u32, ...);
    u32* movie = arg;
    u32* header = movie + 3;
    u32 size;
    void* buffer;
    if (header[16] == 0) {
        movie[2] |= 4;
    } else {
        movie[61] = (u32)((void* (*)(u32))lbl_803381DC)(header[12]);
        size = ((header[16] & 0x3fffffff) + 31) & ~31;
        movie[64] = movie[63] = (u32)((void* (*)(u32))lbl_803381DC)(size);
        movie[67] = size;
        size = ((header[12] * 4 + 31) & ~31) + 32;
        movie[62] = (u32)((void* (*)(u32))lbl_803381DC)(size);
        buffer = ((void* (*)(u32))lbl_803381DC)(size);
        movie[69] = size;
        movie[68] = (u32)buffer;
        ((void (*)(void*, int, u32))memset_like)(buffer, 0, size);
        movie[53] = movie[62];
        movie[54] = movie[62] + size;
        movie[59] = movie[62];
        movie[60] = movie[62] + size;
    }
}

extern int fn_800E7E04(void*);
extern int fn_800E7E6C(void*);
extern int fn_800E7F68(void*);
extern int fn_800E80D8(void*);

int fn_800E7CD8(void* arg) {
    char* p = arg;
    void* stream = *(void**)p;
    fn_800E8AA4(stream);
    if (!fn_800E7E04(p)) return 0;
    if (*(u32*)(p + 8) & 4) {
        if (!fn_800E7E6C(p)) return 0;
    } else {
        if (!fn_800E7E6C(p)) return 0;
        if (!fn_800E7E6C(p)) return 0;
    }
    if (!fn_800E7F68(p)) return 0;
    if (!fn_800E80D8(p)) return 0;
    ++*(unsigned short*)(p + 0x68);
    ++*(unsigned short*)(p + 0x6a);
    if (*(unsigned short*)(p + 0x6a) == *(int*)(p + 0x58))
        *(unsigned short*)(p + 0x6a) = 0;
    if (*(unsigned short*)(p + 0x68) == *(int*)(p + 0x28))
        *(int*)(p + 4) = 2;
    if (*(unsigned short*)(p + 0x68) == 3)
        *(u32*)(p + 8) |= 2;
    fn_800E8C98(stream);
    return *(int*)(p + 4) == 2;
}

int fn_800E7E04(void* arg) {
    unsigned char* movie = arg;
    void* dest = movie + 0x50;
    void* stream = *(void**)movie;
    if (*(unsigned short*)(movie + 0x6a) != 0) return 1;
    if (!fn_800E8AF4(stream, dest, 20)) return 0;
    *(unsigned short*)(movie + 0x66) = *(unsigned short*)(movie + 0x68);
    return 1;
}

typedef struct ChunkHeader { unsigned short type, flags; unsigned int size; } ChunkHeader;
int fn_800E7E6C(void* arg) {
    char* movie = arg;
    void* stream = *(void**)movie;
    ChunkHeader header;
    unsigned int size;
    void* first = movie + 0x74;
    void* second = movie + 0xc0;
    if (!fn_800E8AF4(stream, &header, 8)) return 0;
    if (header.type == 1) {
        size = header.size - 4;
        *(ChunkHeader*)(movie + 0x6c) = header;
        if (!fn_800E8AF4(stream, first, 4)) return 0;
        if (!fn_800E8AF4(stream, *(void**)(movie + 0x88), size)) return 0;
    } else {
        size = header.size - 4;
        *(ChunkHeader*)(movie + 0xb8) = header;
        if (!fn_800E8AF4(stream, second, 4)) return 0;
        if (!fn_800E8AF4(stream, *(void**)(movie + 0xf4), size)) return 0;
    }
    return 1;
}

extern void fn_801F4828(void*, void*, void*);

extern void fn_801F4C7C(void*, void*, void*, void*);

extern void fn_801F4CA0(void*, void*, void*, void*, void*);

extern void func_801BEECC(void*, unsigned int);

typedef struct BufferSlot { short frame; short pad; void* data; } BufferSlot;

typedef struct MovieBuffers { char pad[0x9c]; BufferSlot slots[3]; } MovieBuffers;

int fn_800E7F68(void* arg) {
    char* p = arg;
    int type = *(unsigned short*)(p + 0x6e);
    void* header = p + 0x78;
    void* input = *(void**)(p + 0x88);
    int a = (unsigned char)p[0x94];
    int b = (unsigned char)p[0x95];
    int c = (unsigned char)p[0x96];
    int selected;
    void* output;
    if (type == 0x10 || type == 0x20) {
        selected = a;
        if (((MovieBuffers*)p)->slots[c].frame < ((MovieBuffers*)p)->slots[a].frame) selected = c;
    } else selected = a;
    if (((MovieBuffers*)p)->slots[a].frame >= *(unsigned short*)(p + 0x64)) return 0;
    switch(type) {
    case 0x10:
    default:
        output = ((MovieBuffers*)p)->slots[selected].data;
        fn_801F4828(header, input, output);
        break;
    case 0x20:
        output = ((MovieBuffers*)p)->slots[selected].data;
        fn_801F4C7C(header, input, output, ((MovieBuffers*)p)->slots[b].data);
        break;
    case 0x30:
        output = ((MovieBuffers*)p)->slots[selected].data;
        fn_801F4CA0(header, input, output, ((MovieBuffers*)p)->slots[b].data, ((MovieBuffers*)p)->slots[c].data);
        break;
    }
    ((MovieBuffers*)p)->slots[selected].frame = *(unsigned short*)(p + 0x66) + *(unsigned short*)(p + 0x76);
    func_801BEECC(output, *(unsigned int*)(p + 0x90));
    if (type == 0x10 || type == 0x20) {
        if (selected == a) {
            ((volatile char*)p)[0x96] = b; ((volatile char*)p)[0x94] = c; ((volatile char*)p)[0x95] = a;
        } else { ((volatile char*)p)[0x96] = b; ((volatile char*)p)[0x95] = c; }
    }
    return 1;
}

INCLUDE_ASM(fn_800E80D8)
{
#include "asm/nonmatchings/redhot/movie/fn_800E80D8.s"
}

void fn_800E8310(void* state) {
    extern unsigned int fn_800E8A94(void*);
    if (fn_800E8A94(*(void**)state)) {
        *(u32*)((char*)state + 8) |= 1;
    }
}

void fn_800E8354(void* state) {
    extern void fn_800E89A0(void*);
    *(u32*)((char*)state + 8) &= ~2;
    fn_800E89A0(*(void**)state);
    *(u32*)((char*)state + 4) = 2;
}

void* fn_800E8398(void* movie) {
    unsigned int current;
    unsigned int last;
    unsigned int next;
    int i;
    char* entry;
    if (!(*(u32*)((char*)movie + 8) & 2)) return 0;
    if (*(int*)((char*)movie + 0x13c)) return 0;
    current = *(unsigned short*)((char*)movie + 0x64);
    last = *(u32*)((char*)movie + 0x28) - 1;
    next = (unsigned short)current < last ? (unsigned short)current + 1 : last;
    entry = (char*)movie + 0xa0;
    for (i = 0; i < 3; i++, entry += 8) {
        if (*(short*)(entry - 4) == next) {
            if ((unsigned short)current < last) *(unsigned short*)((char*)movie + 0x64) = current + 1;
            return *(void**)entry;
        }
    }
    return 0;
}

unsigned int fn_800E841C(void* movie) {
    return *(unsigned short*)((char*)movie + 0x8C);
}

unsigned int fn_800E8424(void* movie) {
    return *(unsigned short*)((char*)movie + 0x8E);
}

INCLUDE_ASM(fn_800E842C)
{
#include "asm/nonmatchings/redhot/movie/fn_800E842C.s"
}

void* fn_800E8564(void* movie) {
    return *(void**)((char*)movie + 0x4C);
}

unsigned int fn_800E856C(void* movie) {
    return *(u32*)((char*)movie + 0x8) & 2;
}

unsigned int fn_800E8578(void* movie) {
    return *(u32*)((char*)movie + 0x8) & 1;
}

void fn_800E8584(void* movie, void* value) {
    *(void**)((char*)movie + 0x13C) = value;
}

void* fn_800E858C(void* name, u32 size, u32 count) {
    extern int fn_801C91F8(void*);
    extern void (*lbl_803381DC)(void*);
    extern void memset_like(void*, int, u32, ...);
    int handle = fn_801C91F8(name);
    u32* result;
    u32 bytes;
    u32 i, offset;
    u32* entry;
    if (handle == -1) return 0;
    result = ((void* (*)(u32))lbl_803381DC)(0x6c);
    memset_like(result, 0, 0x6c);
    if (!size) size = 0x8000;
    if (!count) count = 8;
    result[15] = handle;
    result[22] = count;
    result[23] = size;
    bytes = count * 16;
    result[20] = (u32)((void* (*)(u32))lbl_803381DC)(bytes);
    result[21] = (u32)((void* (*)(u32))lbl_803381DC)(size * count);
    ((void (*)(void*, int, u32))memset_like)((void*)result[20], 0, bytes);
    entry = (u32*)result[20];
    i = 0;
    if (i < count) {
        offset = 0;
        do {
            entry[0] = result[21] + offset;
            offset += size;
            entry += 4;
            i++;
        } while (i < count);
    }
    return result;
}

extern void (*lbl_803381E0)(void*);

void fn_800E8690(void* arg0) {
    void* p;
    p = *(void**)((char*)arg0 + 0x50);
    if (p) lbl_803381E0(p);
    p = *(void**)((char*)arg0 + 0x54);
    if (p) lbl_803381E0(p);
    if (arg0) lbl_803381E0(arg0);
}

INCLUDE_ASM(fn_800E8700)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8700.s"
}

int fn_800E875C(void* movie) {
    extern int fn_801CB9A8(void*);
    extern void fn_800E87B4(void*);
    if (!(*(u32*)((char*)movie + 0x4C) & 1)) {
        return 0;
    }
    if (fn_801CB9A8(movie)) {
        return 1;
    }
    fn_800E87B4(movie);
    return 1;
}

INCLUDE_ASM(fn_800E87B4)
{
#include "asm/nonmatchings/redhot/movie/fn_800E87B4.s"
}

void dvd_read_callback(int result, void* arg) {
    extern void debug_printf(char*, ...);
    extern char lbl_802020BC[], lbl_802020D0[], lbl_802020E0[], lbl_802020EC[], lbl_802020F8[];
    extern void fn_800E8A34(void*);
    extern void fn_800E87B4(void*);
    u32* movie = arg;
    u32* entry;
    if (result != movie[18]) {
        debug_printf(lbl_802020BC);
        switch (result) {
        case -1: debug_printf(lbl_802020D0); break;
        case -2: debug_printf(lbl_802020E0); break;
        case -3: debug_printf(lbl_802020EC); break;
        default: debug_printf(lbl_802020F8, result); break;
        }
        fn_800E8A34(movie);
    } else {
        entry = (u32*)movie[20] + movie[24] * 4;
        entry[2] = 0;
        entry[1] = 1;
        entry[3] = 0;
        movie[24] = (movie[24] + 1) % movie[22];
        movie[17] += movie[18];
        if (movie[17] < movie[16]) fn_800E87B4(movie);
        else fn_800E8A34(movie);
    }
}

extern void fn_800E8A10(void*, void*);

extern int fn_801CBB00(void*, void (*)(void*, void*));

int fn_800E89A0(void* movie) {
    u32* flags = (u32*)((u8*)movie + 0x4c);
    if (*flags & 1) {
        if (*flags & 2) return 0;
        if (fn_801CBB00(movie, fn_800E8A10) == 0) return 0;
    } else {
        return 0;
    }
    *flags |= 2;
    return 1;
}

void fn_800E8A10(void* movie, void* value) {
    extern void fn_800E8A34(void*);
    fn_800E8A34(value);
}

INCLUDE_ASM(fn_800E8A34)
{
#include "asm/nonmatchings/redhot/movie/fn_800E8A34.s"
}

unsigned int fn_800E8A94(void* movie) {
    return (*(u32*)((char*)movie + 0x4C) ^ 1) & 1;
}

void fn_800E8AA4(void* movie) {
    u32 i;
    char* entry;
    *(u32*)((char*)movie + 0x68) = *(u32*)((char*)movie + 0x64);
    entry = *(char**)((char*)movie + 0x50);
    for (i = 0; i < *(u32*)((char*)movie + 0x58); i++, entry += 0x10) {
        if (*(u32*)(entry + 4) & 1) {
            *(u32*)(entry + 4) &= ~2;
            *(u32*)(entry + 0xC) = *(u32*)(entry + 8);
        }
    }
}

int fn_800E8AF4(void* movie, void* dest, unsigned int size) {
    extern void func_801B89C8();
    char* m = movie;
    u32 i, index, total, remaining;
    u32* entry;
    char* out;
    char* input;
    index = (*(u32*)(m + 0x68));
    total = 0;
    for (i = 0; i < (*(u32*)(m + 0x58)); i++, index = (index + 1) % (*(u32*)(m + 0x58))) {
        entry = (u32*)(*(u32*)(m + 0x50)) + index * 4;
        if (!(entry[1] & 1)) break;
        if (entry[1] & 2) break;
        total += (*(u32*)(m + 0x5c)) - entry[3];
        if (total >= size) break;
    }
    if (total < size) return 0;
    index = (*(u32*)(m + 0x68));
    out = dest;
    remaining = size;
    for (i = 0; i < (*(u32*)(m + 0x58)); i++, index = (index + 1) % (*(u32*)(m + 0x58))) {
        entry = (u32*)(*(u32*)(m + 0x50)) + index * 4;
        total = (*(u32*)(m + 0x5c)) - entry[3];
        input = (char*)entry[0] + entry[3];
        if (total > remaining) total = remaining;
        func_801B89C8(out, input, total);
        entry[3] += total;
        if (entry[3] == (*(u32*)(m + 0x5c))) {
            entry[1] |= 2;
            (*(u32*)(m + 0x68)) = (index + 1) % (*(u32*)(m + 0x58));
        }
        out += total;
        remaining -= total;
        if (!remaining) break;
    }
    return size;
}

void fn_800E8C98(void* movie) {
    u32 i;
    char* entry;

    *(u32*)((char*)movie + 0x64) = *(u32*)((char*)movie + 0x68);
    entry = *(char**)((char*)movie + 0x50);
    for (i = 0; i < *(u32*)((char*)movie + 0x58); i++, entry += 0x10) {
        u32 flags = *(u32*)(entry + 4);
        if (flags & 1) {
            if (flags & 2) {
                *(u32*)(entry + 4) = flags & ~1;
            }
            *(u32*)(entry + 8) = *(u32*)(entry + 0xC);
        }
    }
}

void fn_800E8CF0(void* value) {
    extern void fn_800E8D88(void);
    extern void fn_800E8D38(void*);
    extern void fn_800E8D60(void*);
    extern void (*lbl_803381DC)(void*);
    extern void (*lbl_803381E0)(void*);
    extern void* lbl_803381E4;
    fn_800E8D88();
    lbl_803381DC = fn_800E8D38;
    lbl_803381E0 = fn_800E8D60;
    lbl_803381E4 = value;
}

void fn_800E8D38(void* value) {
    extern void* lbl_803381E4;
    extern void fn_800E8E18(void*, void*);
    fn_800E8E18(lbl_803381E4, value);
}

void fn_800E8D60(void* value) {
    extern void* lbl_803381E4;
    extern void fn_800E8F20(void*, void*);
    fn_800E8F20(lbl_803381E4, value);
}
