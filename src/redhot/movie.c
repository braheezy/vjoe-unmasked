#include "include_asm.h"

typedef unsigned int u32;
typedef unsigned char u8;
typedef void (*MovieStateHandler)(void*);

extern u32* lbl_80337674;
extern MovieStateHandler lbl_80223B04[];
extern void fn_801D0E9C(void*);
extern void fn_8019C444(void*);
extern void fn_800E7168(void*, float, float, int, int, int, void*, void*, int, void*, void*, void*, int);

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

extern void* fn_800E8564(void*);

extern void* fn_800E842C(void*, u32*);

extern void func_801BEECC(void*, unsigned int);

extern void AIInitDMA(void*, unsigned int);

void fn_800E5DC4(void) {
    u32* base = lbl_80337674 + 3;
    u32 value;
    void* object;

    if (fn_800E8564((void*)base[2]) != 0) {
        object = fn_800E842C((void*)base[2], &value);
        if (object != 0) {
            func_801BEECC(object, value);
            AIInitDMA(object, value);
        }
    }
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
        fn_800E7168(movie, 29.0f, -5.0f, 3, 9, lbl_80337680,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 2);
    if (((u8*)movie)[0x94] == 1)
        fn_800E7168(movie, 21.0f, -16.0f, 9, 9, lbl_80337680,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 2);
    if (((u8*)movie)[0x94] == 2)
        fn_800E7168(movie, -5.0f, 17.0f, 5, 9, 0,
            lbl_8022348C, lbl_8022356C, 0, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 0);
    if (((u8*)movie)[0x94] == 3)
        fn_800E7168(movie, -4.0f, -11.0f, 9, 9, 0,
            lbl_8022348C, lbl_8022356C, 0, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 0);
    if (((u8*)movie)[0x94] == 4)
        fn_800E7168(movie, -9.0f, 1.0f, 7, 5, lbl_80337688,
            lbl_802237F8, lbl_802238D8, lbl_8033768C, lbl_802238DC, lbl_80223A9C,
            *(void**)((char*)movie + 0x250), 2);
    if (((u8*)movie)[0x94] == 5)
        fn_800E7168(movie, 15.0f, -7.0f, 2, 7, 0,
            lbl_802237F8, lbl_802238D8, 0, lbl_802238DC, lbl_80223A9C,
            *(void**)((char*)movie + 0x250), 4);
    if (((u8*)movie)[0x94] == 6)
        fn_800E7168(movie, 34.0f, -8.0f, 3, 9, lbl_80337680,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 4);
    if (((u8*)movie)[0x94] == 7)
        fn_800E7168(movie, 21.0f, -16.0f, 9, 9, lbl_80337680,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 2);
    if (((u8*)movie)[0x94] == 8)
        fn_800E7168(movie, 34.0f, -8.0f, 3, 9, lbl_80337680,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 4);
    if (((u8*)movie)[0x94] == 9)
        fn_800E7168(movie, 29.0f, -5.0f, 3, 9, lbl_80337680,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 2);
    if (((u8*)movie)[0x94] == 10)
        fn_800E7168(movie, 50.0f, -10.0f, 3, 9, 0,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 0);
    if (((u8*)movie)[0x94] == 11)
        fn_800E7168(movie, 40.0f, -15.0f, 9, 9, 0,
            lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, lbl_80223730,
            *(void**)((char*)movie + 0x250), 0);
    if (((u8*)movie)[0x94] == 12)
        fn_800E7168(movie, 80.0f, -10.0f, 3, 9, 0,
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
        fn_800E7168(movie, 21.0f, -16.0f, 9, 9, 4,
            lbl_80223B20, lbl_80223C00, 0, lbl_80223C04, lbl_80223DC4,
            *(void**)((char*)movie + 0x250), 2);
    } else {
        fn_800E7168(movie, 21.0f, -16.0f, 9, 9, 4,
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
    extern void fn_800E7168(void*, float, float, int, int, int, void*, void*, int, void*, void*, void*, int);
    fn_800E7168(movie, -6.0f, 18.0f, 5, 9, 0, lbl_80223E48, lbl_80223F28, 0, lbl_80223F2C,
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
    extern void fn_800E7168(void*, float, float, int, int, int, void*, void*, int, void*, void*, void*, int);
    void* handle = *(void**)((u8*)movie + 0x250);
    fn_800E7168(movie, -5.0f, -12.0f, 9, 9, 0, lbl_80224170, lbl_80224250, 0,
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

void fn_800E6988(void* movie) {
    extern char lbl_80224498[], lbl_80224578[], lbl_8022457C[], lbl_8022473C[];
    extern void fn_800E7168(void*, float, float, int, int, int, void*, void*, int, void*, void*, void*, int);
    fn_800E7168(movie, -9.0f, 1.0f, 7, 5, 4,
        lbl_80224498, lbl_80224578, 8, lbl_8022457C, lbl_8022473C,
        *(void**)((char*)movie + 0x250), 2);
    *(u32*)((char*)movie + 0x8C) &= ~0x100;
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
 extern void fn_800E7168(void*, float, float, int, int, int, void*, void*, int, void*, void*, void*, int);
 fn_800E7168(movie, 15.0f, -7.0f, 2, 7, 0, lbl_802247C0, lbl_802248A0, 0, lbl_802248A4, lbl_80224A64, *(void**)((char*)movie+0x250), 4);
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
    extern void fn_800E7168(void*, float, float, int, int, int, void*, void*, int, void*, void*, void*, int);
    void* resource = *(void**)((char*)movie + 0x250);
    fn_800E7168(movie, 34.0f, -8.0f, 3, 9, 4, lbl_80224AE8, lbl_80224BC8, 8, lbl_80224BCC,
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
    fn_800E7168(arg0, 21.0f, -16.0f, 9, 9, 4, lbl_80224E10, lbl_80224EF0, 8, lbl_80224EF4,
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
    fn_800E7168(arg0, 34.0f, -8.0f, 3, 9, 4, lbl_80225138, lbl_80225218, 8,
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

void* fn_800E6EAC(int a, int b, int c, int d, float e, int f, float g, float h, float i, void* j) {
    struct Params { int a,b,c,d; float e; int f; float xyz[3]; int k; u8 l,m,n,o; } p = {a,b,c,d,e,f,{g,h,i},0,0,0,0,0};
    extern void* fn_80117EB4(short);
    extern void* fn_800E6D78(void*, void*, void*, void*);
    extern u8* lbl_803381B0;
    void* result = fn_80117EB4((short)c);
    return fn_800E6D78(&p, result, lbl_803381B0+0xcbc,j);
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

void fn_800E7168(void *arg, float x, float y, int columns, int height_arg, int count, void *entries,
                 void *ids, int num_extra, void *extra_entries, void *unused, void *context, int mode)
{
    typedef struct State7168 {
        float f0, f4, x, y, f10, f14, f18;
        char pad1c[12];
        u8 columns, rows, b2a, last_column, b2c, b2d;
        char pad2e[2];
        void *cells;
        u32 cell_bytes;
        void *models;
        void *model_end;
        float f40, f44, f48, f4c, f50, f54, f58, f5c;
    } State7168;
    typedef struct Item7168 {
        char pad[0x28];
        u32 w28;
        void *p2c;
        u32 w30;
    } Item7168;
    extern const float lbl_80202040[], lbl_80202044[], lbl_80202048[], lbl_8020204C[], lbl_80202050[],
        lbl_80202054[], lbl_80202058[];
    extern void fn_800EA618(void *, void *, int);
    extern void memset_like(void *, int, u32, ...);
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_8019D610(void *, int);
    register void *movie asm("r28") = arg;
    u32 item_count = count, extra_count = num_extra;
    char *base;
    State7168 *state;
    Item7168 *item;
    register u32 bytes asm("r8");
    register u32 offset asm("r10");
    unsigned short model_count;
    void *model_data;
    short i;
    register int rows asm("r22");
    register u32 signed_height asm("r0");
    register u32 cell_count asm("r8");
    register u32 base44 asm("r11");
    register u32 base48 asm("r10");
    register u32 base4c asm("r7");
    register u32 base50 asm("r9");
    register u32 base54 asm("r11");
    register u32 base58 asm("r6");
    register float param44 asm("fr0");
    register float param48 asm("fr10");
    register float param4C asm("fr11");
    register float param50 asm("fr9");
    register float param54 asm("fr12");
    register float param58 asm("fr13");
    register u32 last_column asm("r9");
    register u32 clear asm("r0");
    register char *cells asm("r11");
    void *resource;
    u32 id;
    if ((*(float *)((char *)movie + 0x78)) > lbl_80202040[0])
        extra_count = 0;
    rows = height_arg;
    i = 0;
    /* Keep the flags update ahead of the byte store. */
    (*(volatile u32 *)((char *)movie + 0x8c)) = ((*(u32 *)((char *)movie + 0x8c)) & ~0x40000) | 0x40;
    (*(volatile u8 *)((char *)movie + 0x2c1)) = 2;
    (*(u8 *)((char *)movie + 0x90)) = 1;
    (*(u32 *)((char *)movie + 0x178)) |= 0x20000;
    fn_800EA618((char *)movie + 0x250, context, mode);
    base = (*(void **)((char *)movie + 0x78c));
    (*(void **)((char *)movie + 0x770)) = base;
    memset_like(base, 0, 0x6a0);

    /* ProDG interleaves the default float loads with the buffer layout.
     * Each cell takes eight bytes. Multiply the signed low bytes of the
     * dimensions, then round the byte count up to a 32-byte boundary. */
    asm volatile("extsb %0,%4\n\t"
                 "extsb %1,%5\n\t"
                 "lis %2,%6@ha\n\t"
                 "mullw %1,%1,%0\n\t"
                 "lfs %3,%6@l(%2)"
                 : "=&r"(signed_height), "=&r"(cell_count), "=&b"(base44), "=f"(param44)
                 : "r"(rows), "r"(columns), "i"(lbl_80202044));
    asm volatile("lis %0,%5@ha\n\t"
                 "lis %1,%6@ha\n\t"
                 "lis %2,%7@ha\n\t"
                 "lis %3,%8@ha\n\t"
                 "lis %4,%9@ha"
                 : "=b"(base48), "=b"(base4c), "=b"(base50), "=b"(base54), "=b"(base58)
                 : "i"(lbl_80202048), "i"(lbl_8020204C), "i"(lbl_80202050), "i"(lbl_80202054),
                   "i"(lbl_80202058));
    asm volatile("lwz %0,%2\n\t"
                 "li %1,0"
                 : "=b"(state), "=r"(clear)
                 : "m"(*(void **)((char *)movie + 0x770)));
    asm volatile("lfs %0,%8@l(%4)\n\t"
                 "slwi %1,%5,3\n\t"
                 "lfs %2,%9@l(%6)\n\t"
                 "addi %3,%7,-1"
                 : "=f"(param50), "=r"(bytes), "=f"(param48), "=r"(last_column)
                 : "b"(base50), "r"(cell_count), "b"(base48), "b"(columns), "i"(lbl_80202050),
                   "i"(lbl_80202048));
    asm volatile("lfs %0,lbl_8020204C@l(%4)\n\t"
                 "addi %1,%5,31\n\t"
                 "lfs %2,lbl_80202054@l(%6)\n\t"
                 "clrrwi %1,%1,5\n\t"
                 "lfs %3,lbl_80202058@l(%7)"
                 : "=f"(param4C), "=r"(offset), "=f"(param54), "=f"(param58)
                 : "b"(base4c), "b"(bytes), "b"(base54), "b"(base58));
    asm volatile("addi %0,%1,0x6a0" : "=b"(cells) : "b"(base));

    state->x = x;
    state->y = y;
    state->f4 = param44;
    state->f10 = param44;
    state->f14 = param44;
    state->f18 = param44;

    state->columns = columns;
    state->rows = rows;
    state->b2a = clear;
    state->last_column = last_column;
    state->b2c = clear;
    state->b2d = clear;

    state->f44 = param48;
    state->f4c = param50;
    state->f48 = param4C;
    state->f54 = param54;
    state->f58 = param58;
    state->f5c = param50;
    state->cells = cells;
    offset += 0x6a0;
    state->cell_bytes = bytes;

    model_data = *(void **)((char *)*(void **)((char *)movie + 0xc8) + 4);
    state->models = base + offset;
    model_count = *(unsigned short *)((char *)model_data + 0x38);
    offset += ((model_count * 12 + 31) & ~31);
    state->model_end = base + offset;

    if ((u32)i < item_count) {
        /* Keep both dimensions live through the last default store. */
        asm("" : : "r"(columns), "r"(rows));
        do {
            item = fn_800DD9A0(movie, (char *)entries + i * 0x38);
            resource = fn_8019D610((*(void **)((char *)context + 0x84)), ((u8 *)ids)[i]);
            id = ((u8 *)ids)[i];
            item->w28 = 0;
            item->w30 = id;
            item->p2c = resource;
        } while ((u32)++i < item_count);
    }
    i = 0;
    if ((u32)i < extra_count) {
        state = (State7168 *)((char *)state + 0x660);
        do {
            item = fn_800DD9A0(movie, (char *)extra_entries + i * 0x38);
            ((void **)state)[i] = item;
            item->w30 = -2;
            item->w28 = 0;
            item->p2c = context;
            i++;
        } while ((u32)i < extra_count);
    }
}

void fn_800E73B0(void* movie, int count, void* positions) {
    typedef struct Particle73 {
        u32 flags;
        float x, y, z;
    } Particle73;
    typedef struct Pool73 {
        u8 pad[0x660];
        Particle73* items[8];
    } Pool73;
    extern const float lbl_8020205C[];
    extern void fn_800E77E0(void*, unsigned int, int);
    extern int fn_8019D630(void);
    u8* m = movie;
    u8* sub = m + 0xcc;
    u8* parent = *(u8**)(m + 0x250);
    Pool73* pool = *(Pool73**)(m + 0x770);
    float offset;
    int mode;
    short i;
    u32 n = count;

    if (*(float*)(m + 0x78) > *lbl_8020205C)
        n = 0;
    if (*(u32*)(parent + 0x178) & 0x4000000)
        fn_800E77E0(m, n, 0);
    else
        fn_800E77E0(m, n, 1);
    if (*(u32*)(lbl_803381B0 + 0xa80) & 2)
        *(float*)(m + 0x104) = 0.1f;

    if (m[0x91] == 0) {
        {
            u8* g = lbl_803381B0;
            *(float*)(g + 0x52428) = *lbl_8020205C;
            if (*(u32*)(g + 0xa74) & 0x20000000)
                *(float*)(g + 0x52428) = 3.0f;
        }
        offset = 0.0f;
        if ((*(u32*)(lbl_803381B0 + 0xc8c) & 0xffff0000) == 0x09020000 &&
            (*(u32*)(lbl_803381B0 + 0xa70) & 0x8000000))
            offset = 40.0f;
        if (*(u32*)(lbl_803381B0 + 0xa74) & 0x20000000)
            offset = 50.0f;
        mode = 0;
        if (*(u32*)(parent + 0x174) & 0x200)
            mode = 1;
        if (*(u32*)(parent + 0x174) & 0x400)
            mode = 2;
        i = 0;
        if ((u32)i < n) {
            do {
                Particle73* p = pool->items[i];
                if (p->flags & 1) {
                    switch (mode) {
                    case 0:
                        if (*(short*)(m + 0x9c) != 0) {
                            p->x = *(float*)((u8*)positions + i * 12);
                            p->y = *(float*)((u8*)positions + i * 12 + 4) + offset;
                            p->z = *(float*)((u8*)positions + i * 12 + 8);
                        }
                        p->x += *(float*)(lbl_803381B0 + 0x52478) * 0.0f *
                            *(float*)(sub + 0x38) * *(float*)(lbl_803381B0 + 0x52428);
                        p->y += *(float*)(lbl_803381B0 + 0x52478) * 0.5f *
                            *(float*)(sub + 0x38) * *(float*)(lbl_803381B0 + 0x52428);
                        p->z += *(float*)(lbl_803381B0 + 0x52478) * -4.0f *
                            *(float*)(sub + 0x38) * *(float*)(lbl_803381B0 + 0x52428);
                        if (p->z < -300.0f) {
                            p->z = 300.0f;
                            p->y = *(float*)((u8*)positions + i * 12 + 4) + -10.0f + offset;
                        }
                        break;
                    case 1:
                        p->y += *(float*)(lbl_803381B0 + 0x52478) * 100.0f *
                            *(float*)(sub + 0x38);
                        if (p->y > 400.0f) {
                            p->z = (signed char)((signed char)fn_8019D630() % 50);
                            p->y = -fn_8019D630();
                        }
                        break;
                    case 2:
                        p->y -= *(float*)(lbl_803381B0 + 0x52478) * 100.0f *
                            *(float*)(sub + 0x38);
                        if (p->y < -200.0f) {
                            p->z = (signed char)((signed char)fn_8019D630() % 50);
                            p->y = fn_8019D630() + 100.0f;
                        }
                        break;
                    }
                }
                i++;
            } while ((u32)i < n);
        }
        *(short*)(m + 0x9c) = mode;
    }
}

typedef signed short s16;

typedef struct {
    char pad[0x660];
    u32* entries[1];
} EntryTable;

void fn_800E77E0(void* movie, u32 count, int set) {
    EntryTable* base;
    s16 i;

    base = *(EntryTable**)((char*)movie + 0x770);
    for (i = 0; i < count; i++) {
        u32* entry = base->entries[i];

        if (entry != 0) {
            if (set == 0) {
                *entry &= ~1;
            } else {
                *entry |= 1;
            }
        }
    }
}

void fn_800E7838(void) {
    extern void fn_801F3EB4(void);
    fn_801F3EB4();
}

void* fn_800E7858(void* name, u32* options) {
    extern void* (*lbl_803381DC)(u32);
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
    extern void* (*lbl_803381DC)(u32);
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
    extern void* (*lbl_803381DC)(u32);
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

extern void fn_801F5128(void*, void*, int, int, unsigned int, void*);

extern void func_801B89C8();

extern int fn_8012272C(void);

typedef struct MovieAudioEntry {
    u32 size;
    unsigned short index, pad;
    char* data;
} MovieAudioEntry;

int fn_800E80D8(void* arg) {
    char* p = arg;
    char* input;
    u32 size;
    MovieAudioEntry* entry;
    void* out;
    if (!((*(u32*)(p + 8))&4)) {
        input=(char*)(*(u32*)(p + 0xf8));
        fn_801F5128((void*)(*(u32*)(p + 0xf4)),input,*(u8*)(p+0x48),(*(unsigned short*)(p + 0xba)),(*(u32*)(p + 0xc0)),p+0xc4);
        size=(*(u32*)(p + 0xc8))-(u32)input;
        if ((*(u32*)(p + 0x100))+((size+31)&~31)>(*(u32*)(p + 0xfc))+(*(u32*)(p + 0x10c))) {
            if ((*(u32*)(p + 0x108))) {
                func_801B89C8((void*)(*(u32*)(p + 0xfc)),(void*)(*(u32*)(p + 0x104)),(*(u32*)(p + 0x108)));
                (*(u32*)(p + 0x104))=(*(u32*)(p + 0xfc));
                (*(u32*)(p + 0x100))=(*(u32*)(p + 0xfc))+(*(u32*)(p + 0x108));
            } else (*(u32*)(p + 0x100))=(*(u32*)(p + 0xfc));
        }
        func_801B89C8((void*)(*(u32*)(p + 0x100)),input,size);
        if ((*(unsigned short*)(p + 0x68))!=(*(u32*)(p + 0x28))-1) {
            entry=(MovieAudioEntry*)(p+0x118)+(unsigned short)((*(unsigned short*)(p + 0x68))%3);
            entry->size=(size+(*(u32*)(p + 0x108)))&~31;
            entry->index=(*(unsigned short*)(p + 0x68));
            entry->data=(char*)((*(u32*)(p + 0x108))?(*(u32*)(p + 0x104)):(*(u32*)(p + 0x100)));
            (*(u32*)(p + 0x100))+=size;
            (*(u32*)(p + 0x104))=(u32)(entry->data+entry->size);
            (*(u32*)(p + 0x108))=(*(u32*)(p + 0x100))-(*(u32*)(p + 0x104));
        } else {
            entry=(MovieAudioEntry*)(p+0x118)+(unsigned short)((*(unsigned short*)(p + 0x68))%3);
            entry->size=(size+(*(u32*)(p + 0x108))+31)&~31;
            entry->index=(*(unsigned short*)(p + 0x68));
            entry->data=(char*)((*(u32*)(p + 0x108))?(*(u32*)(p + 0x104)):(*(u32*)(p + 0x100)));
            out=entry->data+size+(*(u32*)(p + 0x108));
            do {
                *(char*)out = 0;
                size++;
                out = (char*)out + 1;
            } while ((size + (*(u32*)(p + 0x108))) & 31);
        }
        if (!fn_8012272C()) {
            out=entry->data;
            size=entry->size;
            if (size) do {
                int average=(((short*)out)[0]+((short*)out)[1])>>1;
                ((short*)out)[0]=average;
                ((short*)out)[1]=average;
                out=(short*)out+2;
                size-=4;
            } while(size);
        }
    }
    return 1;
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

typedef struct Movie842C {
    char pad0[8];
    u32 flags;
    char padc[0x1c];
    u32 count;
    char pad2c[0x38];
    unsigned short frame;
    char pad66[0x4e];
    u32 cursor;
    char padb8[0x58];
    void* fallback;
    u32 fallbackSize;
    /* Array views of size/data words in three records with 12-byte stride. */
    union {
        u32 sizes[9];
        struct {
            char pad[8];
            void* data[9];
        } payload;
    } entries;
} Movie842C;

void* fn_800E842C(void* movie, u32* output) {
    char* m = movie;
    Movie842C* state = movie;
    void* result = state->fallback;
    int i;

    *output = state->fallbackSize;
    if (!(state->flags & 2)) return result;
    if (state->flags & 4) return result;
    if (state->cursor >= state->count) return result;
    if ((u32)state->cursor > state->frame + 1u) return result;
    if (*(u32*)(m + 0x13c)) return result;

    for (i = 0; i < 3; i++) {
        if (state->cursor == *(short*)(m + 0x11c + i * 12)) break;
    }
    if (i < 3) {
        state->cursor = state->cursor + 1;
        *output = state->entries.sizes[i * 3];
        return state->entries.payload.data[i * 3];
    }
    if ((u32)state->cursor < state->frame) {
        state->cursor = state->frame;
        for (i = 0; i < 3; i++) {
            if (*(int*)(m + 0xb4) == *(short*)(m + 0x11c + i * 12)) break;
        }
        if (i >= 3) return result;
        state->cursor += 1;
        *output = state->entries.sizes[i * 3];
        return state->entries.payload.data[i * 3];
    }
    return result;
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
    extern int fn_801C91F8(const char *);
    extern void* (*lbl_803381DC)(u32);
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

extern int fn_801C94EC(void*, void*);

int fn_800E8700(void* movie) {
    unsigned int flags;
    void* value;
    if (!fn_801C94EC(*(void**)((char*)movie + 0x3c), movie)) return 0;
    flags = *(unsigned int*)((char*)movie + 0x4c);
    value = *(void**)((char*)movie + 0x34);
    flags |= 1;
    *(void* volatile*)((char*)movie + 0x40) = value;
    *(volatile unsigned int*)((char*)movie + 0x4c) = flags;
    return 1;
}

int fn_800E875C(void* movie) {
    extern int DVDGetCommandBlockStatus(void*);
    extern int fn_800E87B4(void*);
    if (!(*(u32*)((char*)movie + 0x4C) & 1)) {
        return 0;
    }
    if (DVDGetCommandBlockStatus(movie)) {
        return 1;
    }
    fn_800E87B4(movie);
    return 1;
}

int fn_800E87B4(void* movie) {
    extern int fn_801C9870(void*, void*, u32, u32, void (*)(int, void*), int);
    extern void dvd_read_callback(int, void*);
    extern void debug_printf(char*, ...);
    extern char lbl_802020A0[];
    u32 flags = *(u32*)((char*)movie + 0x4c);
    u32* entry;
    void* buffer;
    u32 size;
    u32 offset;
    u32 total;
    if (!(flags & 1)) return 0;
    if (flags & 2) return 0;
    entry = *(u32**)((char*)movie + 0x50) + *(u32*)((char*)movie + 0x60) * 4;
    if (entry[1] & 1) return 0;
    size = *(u32*)((char*)movie + 0x5c);
    offset = *(u32*)((char*)movie + 0x44);
    total = *(u32*)((char*)movie + 0x40);
    buffer = (void*)entry[0];
    if (size + offset > total) {
        size = total - offset;
        size = (size + 31) & ~31;
    }
    *(u32*)((char*)movie + 0x48) = size;
    if (fn_801C9870(movie, buffer, size, offset, dvd_read_callback, 2)) return 1;
    debug_printf(lbl_802020A0);
    return 0;
}

void dvd_read_callback(int result, void* arg) {
    extern void debug_printf(char*, ...);
    extern char lbl_802020BC[], lbl_802020D0[], lbl_802020E0[], lbl_802020EC[], lbl_802020F8[];
    extern int fn_800E8A34(void*);
    extern int fn_800E87B4(void*);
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
    extern int fn_800E8A34(void*);
    fn_800E8A34(value);
}

extern int fn_801C9628(void*);

int fn_800E8A34(void* movie) {
    unsigned int* flags = (unsigned int*)((char*)movie + 0x4c);
    if (!(*flags & 1)) return 1;
    if (fn_801C9628(movie)) {
        *flags &= ~1;
        return 1;
    } else {
        return 0;
    }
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

void fn_800E8CF0(void* value, void* end) {
    struct Arena;
    extern void fn_800E8D88(struct Arena*, void*);
    extern void* fn_800E8D38(u32);
    extern void fn_800E8D60(void*);
    extern void* (*lbl_803381DC)(u32);
    extern void (*lbl_803381E0)(void*);
    extern void* lbl_803381E4;
    fn_800E8D88(value, end);
    lbl_803381DC = fn_800E8D38;
    lbl_803381E0 = fn_800E8D60;
    lbl_803381E4 = value;
}

void* fn_800E8D38(u32 size) {
    extern void* lbl_803381E4;
    extern void* fn_800E8E18(void*, unsigned int);
    return fn_800E8E18(lbl_803381E4, size);
}

void fn_800E8D60(void* value) {
    extern void* lbl_803381E4;
    extern void fn_800E8F20(void*, void*);
    fn_800E8F20(lbl_803381E4, value);
}
