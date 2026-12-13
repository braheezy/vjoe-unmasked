#include "include_asm.h"

extern const unsigned char lbl_8020E38D[];

int fn_801F673C(int c)
{
    if (c[lbl_8020E38D] & 1) c += 32;
    return c;
}

/* Caller evidence: debug_printf and debug_panic pass format plus a PowerPC
 * va_list record. The wrapper forwards the current reent's stdout at +8.
 * Both downstream formatting engines return their integer count in r3;
 * func_801B936C and this wrapper preserve r3. Direct callers discard it. */
typedef struct RuntimeVaList {
    unsigned char gpr;
    unsigned char fpr;
    unsigned short reserved;
    void *overflow_arg_area;
    void *reg_save_area;
} RuntimeVaList;

struct RuntimeReent;
typedef struct RuntimeFile {
    unsigned char padding[0x5c];
    struct RuntimeReent *reent;
} RuntimeFile;
struct RuntimeReent {
    int error;
    RuntimeFile *input;
    RuntimeFile *output;
    unsigned char before_cleanup[0x30];
    void (*cleanup)(struct RuntimeReent *);
    unsigned char before_exit_blocks[0x108];
    struct RuntimeExitBlock *exit_blocks;
};
extern struct RuntimeReent *lbl_80337D64;
extern int func_801B936C(RuntimeFile *stream, const char *format, RuntimeVaList *args);

int fn_801F6758(const char *format, RuntimeVaList *args)
{
    struct RuntimeReent *reent = lbl_80337D64;
    struct RuntimeFile *stream = reent->output;
    return func_801B936C(stream, format, args);
}

void* fn_801F681C(void* dst, const void* src, unsigned long size)
{
    const unsigned char* s = src;
    unsigned char* d = dst;
    unsigned long n = size;
    unsigned long* dw;
    const unsigned long* sw;
    if (s < d && d < s + n) {
        s += n;
        d += n;
        while (n--) *--d = *--s;
    } else {
        if (n > 15 && !(((unsigned long)s | (unsigned long)d) & 3)) {
            sw = (const unsigned long*)s;
            dw = (unsigned long*)d;
            do {
                *dw++ = *sw++;
                *dw++ = *sw++;
                *dw++ = *sw++;
                *dw++ = *sw++;
                n -= 16;
            } while (n > 15);
            while (n > 3) {
                *dw++ = *sw++;
                n -= 4;
            }
            s = (const unsigned char*)sw;
            d = (unsigned char*)dw;
        }
        while (n--) *d++ = *s++;
    }
    return dst;
}

int fn_801F678C(const void *left, const void *right, unsigned long count)
{
    const unsigned char *a = left;
    const unsigned char *b = right;

    if (count >= 4 && (((unsigned long)a | (unsigned long)b) & 3) == 0) {
        const unsigned long *words_a = (const unsigned long *)a;
        const unsigned long *words_b = (const unsigned long *)b;
        while (count >= 4 && *words_a == *words_b) {
            count -= 4;
            ++words_a;
            ++words_b;
        }
        a = (const unsigned char *)words_a;
        b = (const unsigned char *)words_b;
    }

    while (count--) {
        if (*a != *b)
            return *a - *b;
        ++a;
        ++b;
    }
    return 0;
}

int fn_801F6908(const char *a, const char *b, unsigned long count)
{
    if (count == 0)
        return 0;

    if ((((unsigned long)a | (unsigned long)b) & 3) == 0) {
        const unsigned long *words_a = (const unsigned long *)a;
        const unsigned long *words_b = (const unsigned long *)b;
        while (count >= 4 && *words_a == *words_b) {
            count -= 4;
            if (count == 0 || ((*words_a - 0x01010101UL) & ~*words_a & 0x80808080UL))
                return 0;
            ++words_a;
            ++words_b;
        }
        a = (const char *)words_a;
        b = (const char *)words_b;
    }

    while (count-- > 0 && *a == *b) {
        if (count == 0 || *a == 0)
            return 0;
        ++a;
        ++b;
    }
    return *(const unsigned char *)a - *(const unsigned char *)b;
}

char *fn_801F69E8(char *dst, const char *src, unsigned long count)
{
    char *out = dst;

    if ((((unsigned long)src | (unsigned long)out) & 3) == 0 && count >= 4) {
        const unsigned long *words = (const unsigned long *)src;
        while (count >= 4 && !((*words - 0x01010101UL) & ~*words & 0x80808080UL)) {
            *(unsigned long *)out = *words++;
            out += 4;
            count -= 4;
        }
        src = (const char *)words;
    }

    while (count > 0) {
        --count;
        if ((*out++ = *src++) == '\0')
            break;
    }
    while (count-- > 0)
        *out++ = '\0';
    return dst;
}

void fn_801F18E4(unsigned char *dst, int dst_stride, const unsigned char *src, int src_stride)
{
    unsigned int row;

    row = *(const unsigned int *)src;
    *(unsigned int *)dst = row;
    dst += dst_stride;
    src += src_stride;

    row = *(const unsigned int *)src;
    *(unsigned int *)dst = row;
    dst += dst_stride;
    src += src_stride;

    row = *(const unsigned int *)src;
    *(unsigned int *)dst = row;
    dst += dst_stride;
    src += src_stride;

    row = *(const unsigned int *)src;
    *(unsigned int *)dst = row;
}

int fn_801F5554(char *buffer, unsigned int count)
{
    extern int lbl_80257C88[];
    extern long fn_801C6828(unsigned long baud_rate);
    extern long fn_801C6898(char *buffer, unsigned long count);

    if (lbl_80257C88[0]) {
        lbl_80257C88[0] = 0;
        fn_801C6828(0);
    }
    fn_801C6898(buffer, count);
    return count;
}

int fn_801F55B0(int descriptor, const void *buffer, unsigned int count)
{
    extern int fn_801F5554(char *buffer, unsigned int count);
    extern int fn_801B26C8(int descriptor, const void *buffer, unsigned int count);

    switch ((unsigned int)descriptor - 1u) {
    case 0:
    case 1:
        return fn_801F5554((char *)buffer, count);
    default:
        if (!descriptor)
            return -1;
        return fn_801B26C8(descriptor, buffer, count);
    }
}

int fn_801F5600(int descriptor, const void *buffer, int count)
{
    extern int fn_801F55B0(int descriptor, const void *buffer, unsigned int count);
    return fn_801F55B0(descriptor, buffer, count);
}

float fn_801F6208(float x)
{
    extern float fn_801F6518(float, float, int);
    extern int func_801B65E4(float, float *);
    extern const float lbl_80338030;
    float y[2];
    float zero = lbl_80338030;
    int n;
    register int ix asm("r9");
    union { float f; int i; } bits;
    /* Empty constraints retain the entry copy and original load schedule. */
    asm("" : "+f"(x) : "f"(zero));
    {
        register float copy asm("fr0") = x;
        asm("" : "+f"(copy));
        bits.f = copy;
    }
    ix = bits.i;
    ix &= 0x7fffffff;
    asm("" : : "r"(ix));
    if (ix <= 0x3f490fda)
        return fn_801F6518(x, zero, 1);
    if (ix >= 0x7f800000)
        return x - x;
    {
        /* Keep the output address in the call argument register. */
        register float *out asm("r3") = y;
        asm("" : "+r"(out));
        n = func_801B65E4(x, out);
    }
    return fn_801F6518(y[0], y[1], 1 - ((n & 1) << 1));
}

#pragma push /* fn_801F5620 context */
__attribute__((section(".sdata2"))) extern const double lbl_80339BF8[2];

double fn_801F5620(double x, double y)
{
    /* fdlibm e_fmod.c, double-precision remainder by shift and subtract.
     * ====================================================
     * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
     *
     * Developed at SunSoft, a Sun Microsystems, Inc. business.
     * Permission to use, copy, modify, and distribute this
     * software is freely granted, provided that this notice
     * is preserved.
     * ====================================================
     */

    int hx, hy;
    register unsigned int max_finite_high asm("r0");
    register int n asm("r10");
    register int ix asm("r11");
    register int iy asm("r3");
    register int scan asm("r0"), biased_exponent asm("r9");
    register int hz asm("r11");
    register unsigned int raw_x asm("r9");
    register unsigned int raw_y asm("r11");
    register unsigned int lz asm("r8");
    register unsigned int sx asm("r27"), lx asm("r6"), ly asm("r5");
    typedef union {
        double d;
        unsigned long long pair;
        struct {
            unsigned int hi, lo;
        } w;
    } Words;
    volatile Words tmp;

    /* Read both halves through the same aligned transfer slot. */
    {
        register double value asm("fr0") = x;
        register Words halves asm("r9");
        tmp.d = value;
        halves.pair = tmp.pair;
        raw_x = halves.w.hi;
        lx = halves.w.lo;
        asm volatile("" : "+r"(lx) : : "fr0", "memory");
    }
    {
        register double value asm("fr0") = y;
        register Words halves asm("r11");
        tmp.d = value;
        halves.pair = tmp.pair;
        raw_y = halves.w.hi;
        ly = halves.w.lo;
        asm volatile("" : "+r"(ly) : "r"(raw_y) : "r0");
    }

    sx = raw_x & 0x80000000U;
    max_finite_high = 0x7fef0000u;
    asm("" : "+r"(max_finite_high) : "r"(sx));
    hx = raw_x & 0x7fffffff;
    asm("" : "+r"(hx));
    max_finite_high |= 0xffffu;
    hy = raw_y & 0x7fffffff;
    asm("" : "+r"(hy));

    /* Reject a zero divisor, nonfinite x or NaN y. */
    if (((hy | ly) == 0) | (hx > (int)max_finite_high))
        return (x * y) / (x * y);
    {
        register unsigned magnitude asm("r0");
        unsigned infinity;
        magnitude = -ly;
        magnitude = ly | magnitude;
        magnitude >>= 31;
        magnitude = hy | magnitude;
        infinity = 0x7ff00000U;
        if (magnitude > infinity) {
            return (x * y) / (x * y);
        }
    }

    if (hx <= hy) {
        if ((hx < hy) | (lx < ly))
            return x;
        if (lx == ly) {
            register unsigned sign asm("r0") = sx >> 31;
            return lbl_80339BF8[sign];
        }
    }

    /* Normal x has exponent (hx >> 20) - 1023. For subnormals, count
     * shifts until the first set fraction bit reaches the sign bit.
     * Start at -1043 for the low word or -1022 for the high word. */
    scan = 0xfffff;
    asm("cmpw %3,%0\n\t"
        "bgt 5f\n\t"
        "cmpwi %3,0\n\t"
        "bne 3f\n\t"
        "cmpwi %4,0\n\t"
        "li %1,-1043\n\t"
        "mr %0,%4\n\t"
        "ble 6f\n\t"
        "1: slwi. %0,%0,1\n\t"
        "addi %1,%1,-1\n\t"
        "bgt 1b\n\t"
        "b 6f\n\t"
        "3: slwi. %0,%3,11\n\t"
        "li %1,-1022\n\t"
        "ble 6f\n\t"
        "4: slwi. %0,%0,1\n\t"
        "addi %1,%1,-1\n\t"
        "bgt 4b\n\t"
        "b 6f\n\t"
        "5: srawi %2,%3,20\n\t"
        "addi %1,%2,-1023\n\t"
        "6:"
        : "+&r"(scan), "=&r"(ix), "=&r"(biased_exponent)
        : "r"(hx), "r"(lx)
        : "cr0");

    /* The same scan for y uses CR0. The compiler schedules the test
     * ix < -1022 in CR7 before each scan loop. Keep that test with
     * the following two-word normalization of x. */
    scan = 0xfffff;
    asm("cmpw %4,%0\n\t"
        "bgt 5f\n\t"
        "cmpwi %4,0\n\t"
        "bne 3f\n\t"
        "cmpwi %5,0\n\t"
        "li %1,-1043\n\t"
        "mr %0,%5\n\t"
        "cmpwi 7,%6,-1022\n\t"
        "ble 6f\n\t"
        "1: slwi. %0,%0,1\n\t"
        "addi %1,%1,-1\n\t"
        "bgt 1b\n\t"
        "b 6f\n\t"
        "3: slwi. %0,%4,11\n\t"
        "li %1,-1022\n\t"
        "cmpwi 7,%6,-1022\n\t"
        "ble 6f\n\t"
        "4: slwi. %0,%0,1\n\t"
        "addi %1,%1,-1\n\t"
        "bgt 4b\n\t"
        "b 6f\n\t"
        "5: cmpwi 7,%6,-1022\n\t"
        "srawi 9,%4,20\n\t"
        "addi %1,9,-1023\n\t"
        /* Restore the implicit 1 or left-shift the subnormal significand. */
        "6: blt 7,7f\n\t"
        "clrlwi %0,%2,12\n\t"
        "oris %2,%0,16\n\t"
        "b 9f\n\t"
        "7: subfic 10,%6,-1022\n\t"
        "cmpwi 10,31\n\t"
        "bgt 8f\n\t"
        "subfic %0,10,32\n\t"
        "slw 9,%2,10\n\t"
        "srw %0,%3,%0\n\t"
        "or %2,9,%0\n\t"
        "slw %3,%3,10\n\t"
        "b 9f\n\t"
        "8: addi %0,10,-32\n\t"
        "slw %2,%3,%0\n\t"
        "li %3,0\n\t"
        "9:"
        : "+&r"(scan), "=&r"(iy), "+&r"(hx), "+&r"(lx)
        : "r"(hy), "r"(ly), "r"(ix)
        : "cr0", "cr7", "r9", "r10");

    /* Normalize y to the same 53-bit representation. */
    if (iy >= -1022)
        hy = 0x00100000 | (0x000fffff & hy);
    else {
        n = -1022 - iy;
        if (n <= 31) {
            register unsigned int high asm("r9") = (unsigned)hy << n;
            register unsigned int low asm("r0") = ly >> (32 - n);
            hy = high | low;
            ly <<= n;
        } else {
            register int shift asm("r0") = n - 32;
            hy = ly << shift;
            ly = 0;
        }
    }

    /* Each step subtracts y if possible, then doubles the remainder.
     * The carry from subtracting the low words selects either hz or hz-1. */
    n = ix - iy;
    for (;;) {
        register int remaining asm("r0") = n;
        --n;
        if (!remaining)
            break;

        hz = hx - hy;
        lz = lx - ly;
        {
            register unsigned no_borrow asm("r0");
            asm("subfc %0,%2,%1\n\t"
                "subfe %0,%0,%0\n\t"
                "nand %0,%0,%0"
                : "=r"(no_borrow)
                : "r"(lx), "r"(ly)
                : "cc");
            hz = (int)((hz & no_borrow) | ((hz - 1) & ~no_borrow));
        }
        if (hz < 0) {
            hx = hx + hx + (lx >> 31);
            asm("add %0,%0,%0" : "+r"(lx));
        } else {
            if ((hz | lz) == 0) {
                register unsigned sign asm("r0") = sx >> 31;
                return lbl_80339BF8[sign];
            }
            {
                register int twice asm("r9");
                asm("add %0,%1,%1" : "=r"(twice) : "r"(hz));
                hx = twice + (lz >> 31);
                asm("add %0,%1,%1" : "=r"(lx) : "r"(lz));
            }
        }
    }

    /* Final subtraction at the divisor exponent. */
    hz = hx - hy;
    lz = lx - ly;
    {
        register unsigned no_borrow asm("r0");
        asm("subfc %0,%2,%1\n\t"
            "subfe %0,%0,%0\n\t"
            "nand %0,%0,%0"
            : "=r"(no_borrow)
            : "r"(lx), "r"(ly)
            : "cc");
        hz = (int)((hz & no_borrow) | ((hz - 1) & ~no_borrow));
    }
    if (hz >= 0) {
        hx = hz;
        lx = lz;
    }
    if ((hx | lx) == 0) {
        register unsigned sign asm("r0") = sx >> 31;
        return lbl_80339BF8[sign];
    }

    /* Renormalize and pack the result with the original sign of x. */
    while (hx < 0x00100000) {
        hx = hx + hx + (lx >> 31);
        asm("add %0,%0,%0" : "+r"(lx) : "r"(hx));
        asm("addi %0,%0,-1" : "+r"(iy) : "r"(lx));
    }
    if (iy >= -1022) {
        {
            register int exponent asm("r0") = iy + 1023;
            register int mantissa asm("r9") = hx - 0x100000;
            hx = mantissa | (exponent << 20);
        }
        {
            register Words out asm("r30");
            register double value asm("fr0");
            out.w.hi = hx | sx;
            out.w.lo = lx;
            asm("" : "+r"(out.pair));
            tmp.pair = out.pair;
            value = tmp.d;
            asm("" : "+f"(value));
            x = value;
        }
    } else {
        n = -1022 - iy;
        if (n <= 20) {
            register unsigned int shifted asm("r9") = lx >> n;
            lx = shifted | ((unsigned int)hx << (32 - n));
            hx >>= n;
        } else if (n <= 31) {
            register unsigned int shifted asm("r9") = lx >> n;
            lx = ((unsigned int)hx << (32 - n)) | shifted;
            hx = sx;
        } else {
            register int shift asm("r0") = n - 32;
            lx = hx >> shift;
            hx = sx;
        }
        {
            register Words out asm("r28");
            register double value asm("fr0");
            out.w.hi = hx | sx;
            out.w.lo = lx;
            asm("" : "+r"(out.pair));
            tmp.pair = out.pair;
            value = tmp.d;
            asm("" : "+f"(value));
            x = value;
        }
    }
    return x;
}
#pragma pop

float fn_801F5AD8(float xin, float yin)
{
    /* ef_pow.c -- float version of e_pow.c.
     * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
     */

    /*
     * ====================================================
     * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
     *
     * Developed at SunPro, a Sun Microsystems, Inc. business.
     * Permission to use, copy, modify, and distribute this
     * software is freely granted, provided that this notice
     * is preserved.
     * ====================================================
     */

    /* The overflow and underflow tests follow the branches in retail and newlib 1.8.2.
     * Constants remain owned by the original split data objects. */

    /* Runtime math helpers, evidenced by the original callees. */
    extern float func_801B5900(float);
    extern float func_801B5CF8(float);
    extern float func_801B7CE8(float, int);
    extern float lbl_80337FA0;
    extern float lbl_80337FA4;
    extern float lbl_80337FA8;
    extern float lbl_80337FAC;
    extern float lbl_80337FB0;
    extern float lbl_80337FB4;
    extern float lbl_80337FB8;
    extern float lbl_80337FBC;
    extern float lbl_80337FC0;
    extern float lbl_80337FC4;
    extern float lbl_80337FC8;
    extern float lbl_80337FCC;
    extern float lbl_80337FD0;
    extern float lbl_80337FD4;
    extern float lbl_80337FD8;
    extern float lbl_80337FDC;
    extern float lbl_80337FE0;
    extern float lbl_80337FE4;
    extern float lbl_80337FE8;
    extern double lbl_80337FF0;
    extern float lbl_80337FF8;
    extern float lbl_80337FFC;
    extern float lbl_80338000;
    extern float lbl_80338004;
    extern float lbl_80338008;
    extern float lbl_8033800C;
    extern float lbl_80338010;
    extern float lbl_80338014;
    extern float lbl_80338018;
    extern float lbl_8033801C;
    extern float lbl_80338020;
    extern float lbl_80338024;
    extern float lbl_80338028;
    extern float lbl_80339C30[2];
    extern float lbl_80339C38[2];
    extern float lbl_80339C40[2];

    register float y asm("fr28") = yin, x asm("fr31") = xin;
    /* The single-word transfers share a slot. Keep the double conversion separate.
     * Retain the do-while blocks from the fdlibm word macros for ProDG scheduling. */
    volatile union {
        float f;
        int i;
    } bits;
    union {
        unsigned w[2];
        double d;
    } biased;
    register float z asm("fr2");
    float ax;
    register float p_h asm("fr7"), p_l asm("fr8");
    float r;
    register int logWord asm("r11");
    register float t asm("fr1");
    register float y1 asm("fr12");
    register float t2 asm("fr0");
    register float u asm("fr30"), v asm("fr31"), s asm("fr29");
    float s_h, t_h;
    int j, n;
    register int k asm("r8");
    int hx, iy, yisint;
    register int hy asm("r29");
    int ix, is;
    register int savedWord asm("r7");
    register float unity asm("fr5");
    asm("" : "+f"(y), "+f"(x));
    {
        register float temp asm("fr0") = x;
        asm("" : "+f"(temp));
        bits.f = temp;
        hx = bits.i;
        /* Keep the first word separate from the incoming exponent. */
        asm("" : : "r"(hx) : "r29");
    }
    {
        register float temp asm("fr11") = y;
        asm("" : "+f"(temp));
        bits.f = temp;
        hy = bits.i;
        asm("" : "+r"(hy));
    }
    asm("clrlwi %0,%1,1" : "=r"(ix) : "r"(hx), "r"(hy));
    iy = hy & 0x7fffffff;
    if (iy == 0)
        return lbl_80337FA0;
    if ((ix > 0x7f800000) | (iy > 0x7f800000))
        return x + y;

    /* For negative bases classify y as nonintegral (0), odd (1) or even (2). */
    asm("li %0,0" : "=r"(yisint), "+r"(iy));
    if (hx < 0) {
        if (iy >= 0x4b800000)
            yisint = 2;
        else if (iy >= 0x3f800000) {
            k = (iy >> 23) - 0x7f;
            j = iy >> (23 - k);
            if ((j << (23 - k)) == iy)
                yisint = 2 - (j & 1);
        }
    }
    if (iy == 0x7f800000) {
        if (ix == 0x3f800000)
            return y - y;
        else if (ix > 0x3f800000) {
            register float result asm("fr1") = lbl_80337FA4;
            if (hy >= 0)
                result = y;
            return result;
        } else {
            register float result asm("fr1") = lbl_80337FA4;
            if (hy < 0)
                result = -y;
            return result;
        }
    }
    if (iy == 0x3f800000) {
        if (hy < 0)
            return lbl_80337FA0 / x;
        return x;
    }
    if (hy == 0x40000000)
        return x * x;
    if (hy == 0x3f000000 && hx >= 0)
        return func_801B5900(x);
    ax = func_801B5CF8(x);
    if (((ix == 0x7f800000) | (ix == 0)) || ix == 0x3f800000) {
        /* Reciprocal for negative y, including signed zero and infinity cases. */
        {
            register float divisor asm("fr0");
            register int sign asm("r29") = hy;
            asm("cmpwi %2,0\n\tfmr %0,%3\n\tbge 1f\n\tlfs %1,%4\n\tfdivs %0,%1,%0\n1:"
                : "=&f"(z), "=f"(divisor)
                : "r"(sign), "f"(ax), "m"(lbl_80337FA0)
                : "cr0");
        }
        if (hx < 0) {
            if (((ix - 0x3f800000) | yisint) == 0) {
                register float nan asm("fr0") = z - z;
                asm("" : "+f"(nan));
                z = nan / nan;
            } else if (yisint == 1)
                z = -z;
        }
        return z;
    }
    if (((((unsigned int)hx >> 31) - 1) | yisint) == 0)
        return (x - x) / (x - x);

    /* Only bases close to one need a logarithm for very large exponents. */
    if (iy > 0x4d000000) {
        if (ix < 0x3f7ffff8) {
            float result = lbl_80337FA4, inf = lbl_80337FA8;
            if (hy < 0)
                result = inf;
            return result;
        }
        if (ix > 0x3f800007) {
            float result = lbl_80337FA4, inf = lbl_80337FA8;
            if (hy > 0)
                result = inf;
            return result;
        }
        {
            register float t1 asm("fr11");
            register float unit asm("fr7"), a asm("fr13"), b asm("fr0");
            register float c asm("fr12"), factor asm("fr11"), hi asm("fr10");
            register float sq asm("fr9"), lo asm("fr8"), poly asm("fr4");
            asm("lfs %0,%2\n\tlfs %1,%3" : "=f"(unit), "=f"(a) : "m"(lbl_80337FA0), "m"(lbl_80337FAC));
            t = x - unit;
            asm("lfs %0,%3\n\tlfs %1,%4\n\tlfs %2,%5"
                : "=f"(b), "=f"(c), "=f"(factor)
                : "m"(lbl_80337FB0), "m"(lbl_80337FB4), "m"(lbl_80337FC0), "f"(t));
            asm("" : "+f"(a) : "f"(factor));
            a = t * a;
            asm("lfs %0,%1" : "=f"(hi) : "m"(lbl_80337FB8), "f"(a));
            asm("" : "+f"(t) : "f"(hi));
            sq = t * t;
            asm("lfs %0,%1" : "=f"(lo) : "m"(lbl_80337FBC), "f"(sq));
            asm("" : "+f"(hi) : "f"(lo));
            u = t * hi;
            asm("" : "+f"(a) : "f"(u));
            b = b - a;
            b = t * b;
            c = c - b;
            poly = sq * c;
            factor = poly * factor;
            v = t * lo - factor;
            {
                register float total asm("fr0") = u + v;
                asm("" : "+f"(total));
                bits.f = total;
                is = bits.i;
            }
            logWord = is & 0xfffff000;
            asm("" : "+r"(logWord));
            {
                register float highPart asm("fr11");
                do {
                    bits.i = logWord;
                    highPart = bits.f;
                } while (0);
                asm("" : "+f"(highPart));
                t1 = highPart;
            }
            t2 = v - (t1 - u);
            asm("fmr %0,%1" : "=f"(unity) : "f"(unit), "f"(t2));
        }
    } else {
        n = 0;
        if (ix < 0x00800000) {
            ax *= lbl_80337FC4;
            n -= 24;
            {
                register int word asm("r0");
                bits.f = ax;
                word = bits.i;
                asm("" : "+r"(word));
                ix = word;
            }
        }
        {

            /* Normalize the mantissa and select the pivot at 1 or 1.5. */
            register int cut asm("r0") = 0x1cc471;
            register int exp asm("r9");
            j = ix & 0x007fffff;
            asm("srawi %0,%1,23" : "=r"(exp) : "r"(ix), "r"(cut), "r"(j) : "cc");
            {
                register int adjust asm("r11");
                asm("" : "+r"(n) : "r"(exp), "r"(cut));
                asm("addi %0,%1,-127" : "=r"(adjust) : "b"(n), "r"(exp));
                n = adjust + exp;
                asm("oris %0,%1,0x3f80" : "=r"(ix) : "r"(j), "r"(n));
            }
            if (j <= cut)
                k = 0;
            else if (j < 0x5db3d7)
                k = 1;
            else {
                k = 0;
                n += 1;
                ix -= 0x00800000;
            }
        }
        asm("" : "+r"(k));
        {
            int choice = k;
            register int offset asm("r7");
            register float unit asm("fr4"), pivot asm("fr12");
            register float denom asm("fr0");
            register float *table asm("r9");
            {
                register float base asm("fr12");
                do {
                    bits.i = ix;
                    base = bits.f;
                } while (0);
                asm("" : "+f"(base));
                ax = base;
            }
            asm("slwi %0,%3,2\n\tla %1,%4\n\tlfs %2,%5"
                : "=r"(offset), "=b"(table), "=f"(unit)
                : "r"(choice), "m"(lbl_80339C30[0]), "m"(lbl_80337FA0), "f"(ax));
            asm("lfsx %0,%1,%2"
                : "=f"(pivot)
                : "b"(table), "r"(offset), "m"(*(float *)((char *)table + offset)));

            /* Split (ax - pivot) / (ax + pivot) and evaluate the log polynomial. */
            denom = ax + pivot;
            asm("" : "+f"(denom));
            u = ax - pivot;
            asm("" : "+f"(denom) : "f"(u));
            v = unit / denom;
            s = u * v;
            asm("" : "+f"(s));
            {
                register float full asm("fr13") = s;
                asm("" : "+f"(full));
                s_h = full;
            }
            {
                bits.f = s_h;
                is = bits.i;
            }

            {
                register float qh asm("fr9");
                register float tmp asm("fr12"), poly asm("fr13");
                register float a asm("fr0"), b asm("fr8"), c asm("fr7");
                register float d asm("fr6"), e asm("fr5"), threeVal asm("fr10");
                register float sq asm("fr3"), err asm("fr11"), low asm("fr1");
                {
                    register int hi asm("r9") = is & 0xfffff000;
                    asm("" : "+r"(hi));
                    do {
                        bits.i = hi;
                        qh = bits.f;
                    } while (0);
                }
                asm("" : "+f"(qh));
                {
                    register int halfWord asm("r11");
                    register int pivotWord asm("r9");
                    asm("srawi %0,%2,1\n\tslwi %1,%3,21\n\toris %0,%0,0x2000\n\taddis %1,%1,4"
                        : "=&r"(halfWord), "=b"(pivotWord)
                        : "r"(ix), "r"(choice));
                    {
                        register int w asm("r0") = halfWord + pivotWord;
                        register float primary asm("fr0"), copy asm("fr11");
                        asm("" : "+r"(w));
                        bits.i = w;
                        primary = bits.f;
                        copy = bits.f;
                        asm("" : "+f"(primary), "+f"(copy));
                        t_h = copy;
                        tmp = primary - pivot;
                    }
                }
                asm("lfs %0,%2\n\tlfs %1,%3"
                    : "=f"(a), "=f"(poly)
                    : "m"(lbl_80337FCC), "m"(lbl_80337FC8), "f"(tmp));
                asm("" : "+f"(s) : "f"(poly));
                sq = s * s;
                asm("lfs %0,%1" : "=f"(b) : "m"(lbl_80337FD0), "f"(sq));
                asm("" : "+f"(tmp) : "f"(b));
                low = ax - tmp;
                asm("lfs %0,%1" : "=f"(c) : "m"(lbl_80337FB0), "f"(low));
                asm("" : "+f"(qh) : "f"(c));
                tmp = qh * t_h;
                asm("lfs %0,%1" : "=f"(d) : "m"(lbl_80337FD4), "f"(tmp));
                asm("" : "+f"(poly) : "f"(d));
                poly = sq * poly + a;
                asm("lfs %0,%1" : "=f"(e) : "m"(lbl_80337FD8), "f"(poly));
                asm("" : "+f"(low) : "f"(e));
                a = qh * low;
                asm("lfs %0,%1" : "=f"(threeVal) : "m"(lbl_80337FDC), "f"(a));
                asm("" : "+f"(tmp) : "f"(threeVal));
                tmp = u - tmp;
                asm("" : "+f"(poly) : "f"(tmp));
                poly = sq * poly + b;
                asm("" : "+f"(qh) : "f"(poly));
                err = qh + s;
                asm("" : "+f"(tmp) : "f"(err));
                tmp = tmp - a;
                asm("" : "+f"(poly) : "f"(tmp));
                poly = sq * poly + c;
                asm("" : "+f"(sq) : "f"(poly));
                b = sq * sq;
                asm("" : "+f"(tmp) : "f"(b));
                tmp = v * tmp;
                asm("" : "+f"(poly) : "f"(tmp));
                poly = sq * poly + d;
                asm("" : "+f"(err) : "f"(poly));
                err = tmp * err;
                asm("" : "+f"(err));
                asm("" : "+f"(poly) : "f"(err));
                poly = sq * poly + e;
                sq = qh * qh;
                low = b * poly + err;
                a = sq + threeVal;
                {
                    register float total asm("fr0") = a + low;
                    asm("" : "+f"(total));
                    bits.f = total;
                    is = bits.i;
                }
                {
                    register float highDen asm("fr13");
                    do {
                        bits.i = is & 0xfffff000;
                        highDen = bits.f;
                    } while (0);
                    asm("" : "+f"(highDen));
                    threeVal = (highDen - threeVal) - sq;
                    asm("" : "+f"(qh) : "f"(threeVal));
                    u = qh * highDen;
                    asm("" : "+f"(low) : "f"(u));
                    low = low - threeVal;
                    a = low * s;
                    asm("" : "+f"(a));
                    v = tmp * highDen + a;
                }
            }
            {
                register float total asm("fr0") = u + v;
                asm("" : "+f"(total));
                bits.f = total;
                is = bits.i;
            }
            {
                register int hi asm("r9") = is & 0xfffff000;
                asm("" : "+r"(hi));
                do {
                    bits.i = hi;
                    p_h = bits.f;
                } while (0);
            }
            {
                register float t1 asm("fr13");

                /* Combine the split logarithm with the table entry and integer exponent. */
                register float delta asm("fr0") = p_h - u;
                register float scale asm("fr11"), correction asm("fr10");
                register float mainTerm asm("fr12"), tail asm("fr9"), head asm("fr11");
                register float *lower asm("r11"), *upper asm("r8");
                register float sum asm("fr0");
                asm("lfs %0,%3\n\tlfs %1,%4\n\tla %2,%5"
                    : "=f"(scale), "=f"(correction), "=b"(lower)
                    : "m"(lbl_80337FE8), "m"(lbl_80337FE4), "m"(lbl_80339C40[0]), "f"(delta));
                asm("fsubs %0,%1,%2" : "=f"(p_l) : "f"(v), "f"(delta), "f"(scale));
                {

                    /* Convert signed n with the bias 2^52 + 2^31, interleaving both table loads. */
                    register unsigned low asm("r0"), high asm("r10");
                    register double bias asm("fr0"), dn asm("fr13");
                    asm("xoris %0,%3,0x8000\n\tstw %0,%1\n\tlis %2,0x4330"
                        : "=&r"(low), "=m"(biased.w[1]), "=b"(high)
                        : "r"(n), "f"(p_l));
                    asm("lfsx %0,%2,%3\n\tla %1,%4"
                        : "=f"(tail), "=b"(upper)
                        : "b"(lower), "r"(offset), "m"(lbl_80339C38[0]),
                          "m"(*(float *)((char *)lower + offset)), "b"(high));
                    asm("" : "+f"(p_l) : "f"(tail));
                    asm("fmuls %0,%3,%0\n\tlfs %1,%4\n\tstw %5,%2"
                        : "+f"(scale), "=f"(mainTerm), "=m"(biased.w[0])
                        : "f"(p_l), "m"(lbl_80337FE0), "r"(high));
                    asm("lfd %0,%1" : "=f"(bias) : "m"(lbl_80337FF0), "f"(mainTerm));
                    asm("" : "+f"(mainTerm) : "f"(bias));
                    mainTerm = p_h * mainTerm;
                    asm("" : "+f"(scale) : "f"(mainTerm));
                    correction = p_h * correction + scale;
                    asm("lfd %0,%1" : "=f"(dn) : "m"(biased.d), "f"(correction));
                    asm("lfsx %0,%1,%2"
                        : "=f"(head)
                        : "b"(upper), "r"(offset), "m"(*(float *)((char *)upper + offset)), "f"(dn));
                    asm("" : "+f"(dn) : "f"(head));
                    asm("" : "+f"(correction) : "f"(dn));
                    dn = dn - bias;
                    asm("" : "+f"(dn));
                    t = (float)dn;
                }
                asm("" : "+f"(t));
                correction += tail;
                sum = ((mainTerm + correction) + head) + t;
                asm("" : "+f"(sum));
                bits.f = sum;
                is = bits.i;
                logWord = is & 0xfffff000;
                asm("" : "+r"(logWord));
                {
                    register float highPart asm("fr13");
                    do {
                        bits.i = logWord;
                        highPart = bits.f;
                    } while (0);
                    asm("" : "+f"(highPart));
                    t1 = highPart;
                }
                delta = (t1 - t) - head;
                asm("fmr %0,%1" : "=f"(unity) : "f"(unit), "f"(delta));
                asm("" : "+f"(delta) : "f"(unity));
                delta = delta - mainTerm;
                asm("" : "+f"(delta));
                t2 = correction - delta;
            }
        }
    }
    {
        register float neg asm("fr13");
        s = unity;
        asm("lfs %0,%1" : "=f"(neg) : "m"(lbl_80337FF8));
        if (((((unsigned int)hx >> 31) - 1) | (yisint - 1)) == 0)
            s = neg;
    }

    /* Split y before multiplying by the high and low parts of log2(|x|). */
    {
        register float cpY asm("fr11") = y;
        asm("" : "+f"(cpY));
        y1 = cpY;
    }
    bits.f = y1;
    is = bits.i;
    {
        register int hi asm("r9") = is & 0xfffff000;
        asm("" : "+r"(hi));
        do {
            bits.i = hi;
            y1 = bits.f;
        } while (0);
    }
    asm("" : "+f"(y1));
    bits.i = logWord;
    {
        register float t1 asm("fr11");
        register float diff asm("fr13") = y - y1;
        register float lp asm("fr0");
        asm("" : "+f"(diff));
        {
            register float hiPart asm("fr11") = bits.f;
            asm("" : "+f"(hiPart));
            t1 = hiPart;
        }
        asm("" : "+f"(t2));
        lp = y * t2;
        asm("" : "+f"(lp));
        p_h = y1 * t1;
        p_l = diff * t1 + lp;
    }

    /* Check for overflow and underflow before rounding to an integer. */
    z = p_l + p_h;
    {
        register float copy asm("fr12") = z;
        register int word asm("r7");
        asm("" : "+f"(copy));
        bits.f = copy;
        word = bits.i;
        asm("" : "+r"(word));

        savedWord = word;
        {
            register int compare asm("r10");
            asm("mr %0,%1" : "=r"(compare) : "r"(word));
            j = compare;
        }
    }
    {
        register float scale asm("fr0");
        register int upper asm("r0");
        asm("lis %0,0x4300" : "=r"(upper) : "r"(j));
        if (j > upper) {
            scale = lbl_80337FFC;
            asm("" : "+f"(scale));
            goto limit;
        }
        if (j == upper) {
            register float err asm("fr13") = z - p_h;
            register float threshold asm("fr0") = p_l + lbl_80338000;
            asm("" : "+f"(err));
            if (threshold > err) {
                scale = lbl_80337FFC;
                goto limit;
            }
        } else if ((j & 0x7fffffff) > 0x43160000 ||
                   ((unsigned)j == 0xc3160000 && p_l <= ({
                                                     register float gap asm("fr0") = z - p_h;
                                                     asm("" : "+f"(gap));
                                                     gap;
                                                 }))) {
            scale = lbl_80338004;
            goto limit;
        }
        goto finite;
    limit:
        return s * scale * scale;
    }
finite:

    /* Remove the integral part n and evaluate the exponential on the remainder. */
    {
        register int shift asm("r11");
        register int mag asm("r0") = j & 0x7fffffff;
        register int cut asm("r9") = 0x3f000000;
        asm("srawi %0,%2,23\n\tli %1,0" : "=r"(shift), "=r"(n) : "r"(mag), "r"(cut));
        if (mag > cut) {
            cut = shift - 126;
            asm("" : "+r"(cut));
            n = savedWord + (0x00800000 >> cut);
            {
                register int exp asm("r9") = (n & 0x7fffffff) >> 23;
                asm("" : "+r"(exp));
                k = exp - 0x7f;
            }
            do {
                bits.i = n & ~(0x007fffff >> k);
                t = bits.f;
            } while (0);
            {
                register int down asm("r11");
                register int fraction asm("r9") = (n & 0x007fffff) | 0x00800000;
                register int mask asm("r0");
                register int neg asm("r9");
                register int original asm("r7") = savedWord;
                register int amount asm("r3");

                /* Extract the integer magnitude and its negation for sign selection. */
                asm("subfic %2,%5,23\n\tnor %0,%4,%4\n\tsraw %1,%3,%2\n\tsrawi %0,%0,31\n\tneg %3,%1"
                    : "=&r"(mask), "=&r"(amount), "=&r"(down), "+r"(fraction)
                    : "r"(original), "r"(k), "f"(p_h)
                    : "cc");
                n = amount;
                neg = fraction;
                down = n & mask;
                asm("" : "+r"(down), "+r"(neg));
                p_h -= t;
                n = down | (neg & ~mask);
            }
        }
    }
    {
        register float joined asm("fr13") = p_l + p_h;
        asm("" : "+f"(joined));
        t = joined;
    }
    {
        bits.f = t;
        is = bits.i;
    }
    {
        register int hi asm("r9") = is & 0xfffff000;
        asm("" : "+r"(hi));
        do {
            bits.i = hi;
            t = bits.f;
        } while (0);
    }
    {
        register float t1 asm("fr0");
        register float hi asm("fr11"), lo asm("fr12"), ln asm("fr10");
        register float delta asm("fr13");
        register float c5 asm("fr0"), c4 asm("fr9"), c3 asm("fr8");
        register float c2 asm("fr7"), c1 asm("fr6"), den asm("fr11");
        register float err asm("fr4");
        register float corr asm("fr12");
        asm("lfs %0,%2\n\tlfs %1,%3" : "=f"(hi), "=f"(lo) : "m"(lbl_80338008), "m"(lbl_80338010));
        delta = t - p_h;
        asm("lfs %0,%1" : "=f"(ln) : "m"(lbl_8033800C), "f"(delta));
        asm("" : "+f"(lo) : "f"(ln));
        lo = t * lo;
        asm("lfs %0,%1" : "=f"(c5) : "m"(lbl_80338014), "f"(lo));
        asm("" : "+f"(hi) : "f"(c5));
        u = t * hi;
        asm("lfs %0,%1" : "=f"(c4) : "m"(lbl_80338018), "f"(u));
        asm("" : "+f"(delta) : "f"(c4));
        delta = p_l - delta;
        asm("lfs %0,%3\n\tlfs %1,%4\n\tlfs %2,%5"
            : "=f"(c2), "=f"(c3), "=f"(c1)
            : "m"(lbl_80338020), "m"(lbl_8033801C), "m"(lbl_80338024), "f"(delta));
        asm("" : "+f"(delta) : "f"(c1));
        v = delta * ln + lo;
        asm("lfs %0,%1" : "=f"(den) : "m"(lbl_80338028), "f"(v));
        asm("" : "+f"(v) : "f"(den));
        z = u + v;
        t = z * z;
        delta = z - u;
        asm("" : "+f"(delta) : "f"(t));
        c5 = t * c5 + c4;
        asm("" : "+f"(c5) : "f"(delta));
        err = v - delta;
        asm("" : "+f"(err) : "f"(c5));
        c5 = t * c5 + c3;
        asm("" : "+f"(c5) : "f"(err));
        corr = z * err + err;
        asm("" : "+f"(corr) : "f"(c5));
        c5 = t * c5 + c2;
        asm("" : "+f"(c5) : "f"(corr));
        c5 = t * c5 + c1;
        {
            register float numerator asm("fr0") = z - t * c5;
            asm("" : "+f"(numerator));
            t1 = numerator;
        }
        den = t1 - den;
        asm("" : "+f"(den));
        bits.f = t1;
        c5 = (z * t1) / den;
        asm("" : "+f"(c5));
        r = c5 - corr;
        {
            register float value asm("fr1") = r;
            asm("" : "+f"(value));
            delta = value - z;
        }
        asm("" : "+f"(delta));
        z = unity - delta;
    }

    /* Scale by 2^n. Use scalbnf when the result may be subnormal. */
    {
        register int last asm("r9");
        register float value asm("fr11") = z;
        asm("" : "+f"(value));
        do {
            bits.f = value;
            last = bits.i;
        } while (0);
        asm("" : "+r"(last));
        j = last;
    }
    j = (unsigned int)j + ((unsigned int)n << 23);
    {
        register int exponent asm("r0") = j >> 23;
        if (exponent <= 0)
            z = func_801B7CE8(z, n);
        else {
            register float value asm("fr0");
            asm("" : "+r"(j) : "r"(exponent));
            do {
                bits.i = j;
                value = bits.f;
            } while (0);
            asm("" : "+f"(value));
            z = value;
        }
    }
    return s * z;
}

double fn_801F59AC(double x)
{
    extern double fn_801F6288(double);
    extern const double lbl_80337F68, lbl_80337F70, lbl_80337F78, lbl_80337F80;
    extern const double lbl_80337F88, lbl_80337F90, lbl_80337F98;
    typedef union { double d; unsigned long long u; int w[2]; } Bits;
    volatile Bits words, converted;
    register Bits input asm("r9"), output asm("r11");
    register double copy asm("fr0"), y asm("fr31");
    register int hx asm("r8"), k asm("r7"), lx asm("r11");
    register int i asm("r0"), limit asm("r0");

    /* Transfer both IEEE words through the original stack slot. */
    copy = x;
    asm("" : "+f"(copy));
    words.d = copy;
    input.u = words.u;
    asm("" : "+r"(input.u));
    hx = input.w[0];
    asm("" : "+r"(hx) : "r"(input.u));
    lx = input.w[1];
    asm("" : "+r"(hx), "+r"(lx) : : "r0", "r7");
    k = 0;
    asm("" : "+r"(k) : : "r0");
    limit = 0xfffff;
    asm("" : "+r"(limit) : "r"(k));
    if (hx <= limit) {
        if (((hx & 0x7fffffff) | lx) == 0)
            return lbl_80337F68;
        if (hx < 0) {
            register double zero asm("fr1");
            copy = x - x;
            asm("" : "+f"(copy));
            zero = lbl_80337F70;
            asm("" : "+f"(zero) : "f"(copy));
            return copy / zero;
        }
        /* Scale a subnormal before extracting its exponent. */
        k = -54;
        x *= lbl_80337F78;
        copy = x;
        asm("" : "+f"(copy));
        words.d = copy;
        input.u = words.u;
        asm("" : "+r"(input.u));
        hx = input.w[0];
    }
    if (hx > 0x7fefffff)
        return x + x;

    {
        register int offset asm("r9") = k - 1023;
        register int exponent asm("r0") = hx >> 20;
        asm("" : "+r"(offset) : "r"(exponent));
        k = offset + exponent;
    }
    asm("" : "+r"(k) : : "memory");
    {
        /* Normalize the mantissa and convert the signed exponent to double. */
        register unsigned int w asm("r9");
        register double bias asm("fr0");
        words.d = x;
        asm("" : "+r"(k) : "m"(words));
        i = (unsigned int)k >> 31;
        w = k + i;
        asm("" : "+r"(w) : : "memory");
        output.u = words.u;
        asm("" : "+r"(output.u), "+r"(w), "+r"(i));
        i = 0x3ff - i;
        w ^= 0x80000000U;
        i <<= 20;
        converted.w[1] = w;
        hx = (hx & 0xfffff) | i;
        asm("" : "+r"(hx) : : "r9");
        w = 0x43300000U;
        output.w[0] = hx;
        asm("" : "+r"(output.u) : "r"(w));
        converted.w[0] = w;
        words.u = output.u;
        y = converted.d;
        copy = words.d;
        asm("" : "+f"(copy) : "f"(y));
        x = copy;
        asm("" : "+f"(x) : : "fr0");
        bias = lbl_80337F80;
        asm("" : "+f"(bias));
        y -= bias;
        asm("" : "+f"(y));
    }
    {
        register double product asm("fr1") = fn_801F6288(x);
        register double invln10 asm("fr13") = lbl_80337F90;
        register double low asm("fr0") = lbl_80337F88;
        register double high asm("fr12");
        asm("" : "+f"(invln10), "+f"(low));
        product *= invln10;
        asm("" : "+f"(product) : : "fr12");
        high = lbl_80337F98;
        asm("" : "+f"(high), "+f"(low));
        low = y * low + product;
        asm("" : "+f"(low));
        return y * high + low;
    }
}

double fn_801F6288(double x)
{
    extern const double lbl_80338038, lbl_80338040, lbl_80338048;
    extern const double lbl_80338050, lbl_80338060, lbl_80338068;
    extern const double lbl_80338070, lbl_80338078;
    extern const volatile double lbl_80338080, lbl_80338088, lbl_80338090;
    extern const volatile double lbl_80338098, lbl_803380A0, lbl_803380A8;
    extern const volatile double lbl_803380B0, lbl_803380B8, lbl_80338058;
    register double f asm("fr3"), s asm("fr2"), dk asm("fr4"), R asm("fr12");
    register int i asm("r11");
    register int interval asm("r10");
    register double term asm("fr1"), high_part asm("fr13");
    typedef union {
        double d;
        unsigned long long u;
        int w[2];
    } Bits;
    volatile Bits words, converted;
    register Bits input asm("r9");
    register double copy asm("fr0");
    register int hx asm("r7"), k asm("r6"), lx asm("r11");
    register int limit asm("r0");

    /* Transfer both IEEE words through the original stack slot. */
    copy = x;
    asm("" : "+f"(copy));
    words.d = copy;
    input.u = words.u;
    asm("" : "+r"(input.u));
    hx = input.w[0];
    asm("" : "+r"(hx) : "r"(input.u));
    lx = input.w[1];
    asm("" : "+r"(hx), "+r"(lx) : : "r0", "r6");
    k = 0;
    asm("" : "+r"(k) : : "r0");
    limit = 0xfffff;
    asm("" : "+r"(limit) : "r"(k));
    if (hx <= limit) {
        if (((hx & 0x7fffffff) | lx) == 0)
            return lbl_80338038;
        if (hx < 0) {
            register double zero asm("fr1");
            copy = x - x;
            asm("" : "+f"(copy));
            zero = lbl_80338040;
            asm("" : "+f"(zero) : "f"(copy));
            return copy / zero;
        }
        /* Scale a subnormal before extracting its exponent. */
        k = -54;
        x *= lbl_80338048;
        copy = x;
        asm("" : "+f"(copy));
        words.d = copy;
        input.u = words.u;
        asm("" : "+r"(input.u));
        hx = input.w[0];
    }
    if (hx > 0x7fefffff)
        return x + x;

    {
        register int exp asm("r9") = hx >> 20, offset asm("r0");
        asm("" : "+r"(k) : "r"(exp));
        offset = k - 1023;
        asm("" : "+r"(hx) : "r"(offset));
        hx &= 0xfffff;
        asm("" : "+r"(offset) : "r"(hx));
        k = offset + exp;
        asm("" : "+r"(hx) : "r"(k));
    }
    /* Reduce x to a mantissa near one and an integer power of two. */
    i = (hx + 0x95f64) & 0x100000;
    asm("" : "+r"(i) : : "memory");
    words.d = x;
    input.u = words.u;
    asm("" : "+r"(input.u), "+r"(i));
    input.w[0] = hx | (i ^ 0x3ff00000);
    asm("" : "+r"(input.u));
    words.u = input.u;
    copy = words.d;
    asm("" : "+f"(copy));
    x = copy;
    asm("" : "+f"(x), "+r"(hx), "+r"(i) : : "fr0");
    {
        register int small asm("r0");
        register double one asm("fr0");
        i >>= 20;
        small = 2 + hx;
        one = lbl_80338050;
        asm("" : "+f"(one), "+r"(small) : "r"(i));
        small &= 0xfffff;
        asm volatile("" : "+r"(k) : "r"(small));
        k += i;
        asm("" : "+f"(x), "+f"(one) : "r"(k), "r"(small));
        f = x - one;
        /* Near one, the short expansion avoids cancellation. */
        if (small <= 2) {
            if (f == lbl_80338040) {
                if (k == 0) return lbl_80338040;
                {
                    register unsigned int bottom asm("r0") = k ^ 0x80000000U, top asm("r11");
                    register double bias asm("fr13"), low asm("fr1"), high asm("fr0");
                    asm("" : "+r"(bottom));
                    converted.w[1] = bottom;
                    asm("" : : "m"(converted) : "r11");
                    top = 0x43300000U;
                    asm("" : "+r"(top) : : "memory");
                    bias = lbl_80338058;
                    asm("" : "+r"(top), "+f"(bias));
                    converted.w[0] = top;
                    asm("" : : "m"(converted) : "fr1");
                    low = lbl_80338068;
                    asm("" : "+f"(low) : : "memory");
                    dk = converted.d;
                    asm("" : "+f"(dk) : : "fr0", "memory");
                    high = lbl_80338060;
                    asm("" : "+f"(low), "+f"(dk), "+f"(high));
                    dk -= bias;
                    low = dk * low;
                    asm("" : "+f"(low));
                    return dk * high + low;
                }
            }
            {
                register double third asm("fr0") = lbl_80338070, half asm("fr13") = lbl_80338078;
                R = f * f;
                asm("" : "+f"(R), "+f"(third), "+f"(half));
                third = f * third;
                asm("" : "+f"(third));
                half -= third;
                R *= half;
                asm("" : "+f"(R));
            }
            if (k == 0) return f - R;
            {
                register unsigned int bottom asm("r0") = k ^ 0x80000000U, top asm("r11");
                register double bias asm("fr0"), low asm("fr1"), high asm("fr13");
                asm("" : "+r"(bottom));
                converted.w[1] = bottom;
                asm("" : : "m"(converted) : "r11");
                top = 0x43300000U;
                asm("" : "+r"(top) : : "memory");
                bias = lbl_80338058;
                asm("" : "+r"(top), "+f"(bias));
                converted.w[0] = top;
                asm("" : : "m"(converted) : "fr1");
                low = lbl_80338068;
                asm("" : "+f"(low) : : "memory");
                dk = converted.d;
                asm("" : "+f"(dk) : : "fr13", "memory");
                high = lbl_80338060;
                asm("" : "+f"(low), "+f"(dk), "+f"(high));
                dk -= bias;
                low = dk * low;
                term = R - low;
                high_part = high;
                goto correction;
            }
        }
    }
    {
        /* Evaluate the odd and even polynomial coefficients in parallel. */
        register double den asm("fr0") = lbl_80338080;
        register double b3 asm("fr12") = lbl_803380A0, b2 asm("fr6");
        register double b1 asm("fr5"), b0 asm("fr7");
        register double a2 asm("fr10"), a1 asm("fr8"), a0 asm("fr9");
        register double bias asm("fr11"), sq asm("fr13"), w4 asm("fr0");
        register unsigned int lower asm("r10"), upper asm("r8");
        register int edge asm("r0");
        asm volatile("" : "+f"(den), "+f"(b3) : : "r10");
        lower = k ^ 0x80000000U;
        asm volatile("" : "+f"(den) : "r"(lower));
        den = f + den;
        asm volatile("" : "+f"(den) : : "memory");
        b2 = lbl_803380A8;
        b1 = lbl_803380B0;
        asm volatile("" : "+f"(b2), "+f"(b1) : : "r8", "memory");
        upper = 0x43300000U;
        asm volatile("" : "+r"(upper) : : "memory");
        a2 = lbl_80338088;
        asm volatile("" : "+f"(den) : "f"(a2) : "r0");
        edge = 0x60000;
        asm volatile("" : "+f"(den) : "r"(edge));
        s = f / den;
        asm volatile("" : "+f"(s) : : "memory");
        a1 = lbl_80338090;
        b0 = lbl_803380B8;
        asm volatile("" : "+r"(hx) : "f"(a1), "f"(b0));
        i = hx - 0x60000;
        asm volatile("" : "+r"(i) : : "memory");
        converted.w[1] = lower;
        asm volatile("" : "+r"(edge) : "m"(converted));
        edge |= 0xb851;
        asm volatile("" : "+r"(edge) : : "memory");
        a0 = lbl_80338098;
        asm volatile("" : "+r"(edge) : "f"(a0));
        edge -= hx;
        asm volatile("" : "+r"(edge) : : "memory");
        converted.w[0] = upper;
        asm volatile("" : "+r"(i) : "m"(converted));
        i -= 0x147a;
        asm volatile("" : "+r"(i) : : "memory");
        bias = lbl_80338058;
        interval = i | edge;
        dk = converted.d;
        sq = s * s;
        dk -= bias;
        w4 = sq * sq;
        asm("" : "+f"(w4), "+f"(dk));
        b3 = w4 * b3 + b2;
        a2 = w4 * a2 + a1;
        asm("" : "+f"(b3), "+f"(a2));
        b3 = w4 * b3 + b1;
        a2 = w4 * a2 + a0;
        asm("" : "+f"(b3), "+f"(a2));
        b3 = w4 * b3 + b0;
        sq = sq * b3;
        asm("" : "+f"(sq));
        R = w4 * a2 + sq;
        asm("" : "+f"(R));
    }
    /* Select the compensated reconstruction for this mantissa interval. */
    if (interval > 0) {

        register double half asm("fr0") = lbl_80338078;
        register double hsq asm("fr11");
        half = f * half;
        hsq = half * f;
        if (!k) {
            term = hsq + R;
            term = s * term;
            term = hsq - term;
            goto unscaled;
        }
        {
            register double low asm("fr0") = lbl_80338068;
            asm("" : "+f"(R) : "f"(low));
            term = hsq + R;
            asm("" : "+f"(term) : : "fr13");
            high_part = lbl_80338060;
            asm("" : "+f"(term), "+f"(low), "+f"(high_part));
            low = dk * low;
            asm("" : "+f"(low));
            term = s * term + low;
            term = hsq - term;
            goto correction;
        }
    }
    asm("" : : "r"(interval));
    if (!k) goto small_f;
    {
        register double low asm("fr0") = lbl_80338068;
        asm("" : "+f"(R) : "f"(low));
        term = f - R;
        asm("" : "+f"(term) : : "fr13");
        high_part = lbl_80338060;
        asm("" : "+f"(term), "+f"(low), "+f"(high_part));
        low = dk * low;
        term = s * term - low;
    }
correction:
    asm("" : "+f"(term), "+f"(high_part));
    term = term - f;
    return dk * high_part - term;
small_f:
    term = f - R;
    term = s * term;
unscaled:
    asm("" : "+f"(term));
    return f - term;
}

float fn_801F6518(float input, float tail, int iy)
{
    /* kf_tan.c -- float version of k_tan.c
     * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
     */

    /*
     * ====================================================
     * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
     *
     * Developed at SunPro, a Sun Microsystems, Inc. business.
     * Permission to use, copy, modify, and distribute this
     * software is freely granted, provided that this notice
     * is preserved.
     * ====================================================
     */

    extern float func_801B5CF8(float);
    extern float lbl_803380C0, lbl_803380C4, lbl_803380C8, lbl_803380CC;
    extern float lbl_803380D0;
    extern const float lbl_80339D1C, lbl_80339D24, lbl_80339D2C, lbl_80339D34;
    extern const float lbl_80339D3C, lbl_80339D44, lbl_80339D4C;
    extern const float lbl_80339D20, lbl_80339D28, lbl_80339D30, lbl_80339D48;
    extern double lbl_803380D8;

    register float x asm("fr3") = input, y asm("fr1") = tail;
    float odd, even;
    int transformed;
    register float z asm("fr4");
    register float w asm("fr5");
    register float s asm("fr2");
    float r;
    register int ix asm("r11"), hx asm("r8");
    union {
        float f;
        int i;
    } bits;
    union {
        double d;
        struct {
            unsigned hi, lo;
        } w;
    } cv;

    asm("" : "+f"(x), "+f"(y));
    {
        float temp = x;
        asm("" : "+f"(temp));
        bits.f = temp;
        asm("" : : "m"(bits));
    }
    hx = bits.i;
    ix = hx & 0x7fffffff;
    {
        register int limit asm("r0");
        asm("" : "+r"(ix) : : "r0");
        limit = 0x317fffff;
        if (ix <= limit) {
            register float copy asm("fr0") = x;
            register double tmp asm("fr13");
            register int integer asm("r9");
            asm("fctiwz %0,%1" : "=f"(tmp) : "f"(copy));
            cv.d = tmp;
            asm("" : : "m"(cv));
            integer = cv.w.lo;
            if (integer == 0) {
                if ((ix | (iy + 1)) == 0)
                    return lbl_803380C0 / func_801B5CF8(x);
                return iy == 1 ? x : lbl_803380C4 / x;
            }
        }
    }
    /* Fold angles near pi/4 before evaluating the polynomial. */
    if (ix >= 0x3f2ca140) {
        if (hx < 0) {
            x = -x;
            y = -y;
        }
        {
            register float high asm("fr0") = lbl_803380C8, low asm("fr13") = lbl_803380CC;
            asm("" : "+f"(low) : "f"(high));
            z = high - x;
            w = low - y;
        }
        x = z + w;
        y = lbl_803380D0;
    }

    {
        /* Evaluate the odd and even coefficients in parallel. Preserve the
         * interleaving of the coefficient loads with the fused operations. */
        register int bound asm("r0");
        register float k0 asm("fr9");
        register float k1 asm("fr12");
        register float k2 asm("fr11");
        register float k3 asm("fr6");
        register float k4 asm("fr10");
        register float k5 asm("fr8");
        register float k6 asm("fr7");
        register float k7 asm("fr11");
        register float k8 asm("fr9");
        register float k9 asm("fr10");
        register float k10 asm("fr12");
        register float k11 asm("fr13");
        register float k12 asm("fr0");
        z = x * x;
        asm("" : "+f"(z));
        k9 = 7.81794442e-05f;
        k10 = lbl_80339D44;
        asm("lis %0,0x3f2c\n\tlfs %1,%2\n\tori %0,%0,0xa13f"
            : "=r"(bound), "=f"(k11)
            : "m"(lbl_80339D48), "f"(k9), "f"(k10));
        asm volatile("" : "+f"(z) : "r"(bound) : "memory");
        w = z * z;
        k12 = lbl_80339D4C;
        k7 = 0.000588041265f;
        asm("" : "+f"(z) : "f"(k12));
        s = z * x;
        k8 = lbl_80339D3C;
        transformed = ix > bound;
        asm("" : "+f"(w) : "f"(s), "f"(k8), "f"(k7));
        odd = w * k11 + k9;
        even = w * k12 + k10;
        asm("lfs %0,%1" : "=f"(k5) : "m"(lbl_80339D30), "f"(w));
        asm("lfs %0,%2\n\tlfs %1,%3"
            : "=f"(k6), "=f"(k4)
            : "m"(lbl_80339D34), "m"(lbl_80339D2C), "f"(w));
        odd = w * odd + k7;
        asm("" : "+f"(odd) : "f"(w));
        asm("lfs %0,%1" : "=f"(k3) : "m"(lbl_80339D28), "f"(even));
        even = w * even + k8;
        asm("lfs %0,%1" : "=f"(k1) : "m"(lbl_80339D20), "f"(odd));
        asm("lfs %0,%1" : "=f"(k2) : "m"(lbl_80339D24), "f"(even));
        odd = w * odd + k5;
        asm("lfs %0,%1" : "=f"(k0) : "m"(lbl_80339D1C), "f"(odd));
        asm("" : "+f"(even) : "f"(k2));
        even = w * even + k6;
        odd = w * odd + k3;
        asm("" : "+f"(even) : "f"(odd));
        even = w * even + k4;
        {
            register float sum asm("fr10") = w * odd + k1;
            asm("" : "+f"(sum));
            odd = sum;
        }
        even = w * even + k2;
        even = z * even + odd;
        even = s * even + y;
        r = z * even + y;
        r = k0 * s + r;
        w = x + r;
    }

    if (transformed) {
        register float squared asm("fr13");
        register float quadrant asm("fr11");
        register float sign_value asm("fr1");
        register float denominator asm("fr0");
        int sign_word;
        register float ratio asm("fr13");
        register double wide asm("fr0");
        register double sign_wide asm("fr1");
        register double bias asm("fr12");
        register unsigned high asm("r10");
        register unsigned mag asm("r9");
        register unsigned low asm("r0") = (unsigned)iy ^ 0x80000000;
        /* Convert iy and the sign through the same double slot. Each
         * low-word store is followed by the 0x4330 exponent word
         * before the double is read. The bias is 2^52 + 2^31. */
        asm("stw %2,%L0\n\tlis %1,0x4330" : "=m"(cv.d), "=b"(high) : "r"(low));
        asm("lfd %0,%1" : "=f"(bias) : "m"(lbl_803380D8), "m"(cv));
        asm("" : "+f"(w) : "f"(bias), "m"(cv));
        squared = w * w;
        cv.w.hi = high;
        asm("" : "+r"(hx) : "f"(squared), "m"(cv));
        sign_word = 1 - ((hx >> 30) & 2);
        /* ProDG keeps a redundant copy of the magnitude here. */
        asm volatile("mr %0,%1" : "=r"(mag) : "r"(ix));
        wide = cv.d;
        low = (unsigned)sign_word ^ 0x80000000;
        asm("stw %1,%L0" : "=m"(cv.d) : "r"(low));
        wide -= bias;
        asm("" : "+b"(high) : "f"(wide));
        cv.w.hi = high;
        asm("frsp %0,%1" : "=f"(quadrant) : "f"(wide), "m"(cv));
        sign_wide = cv.d;
        sign_wide -= bias;
        asm("" : "+f"(quadrant) : "f"(sign_wide));
        denominator = w + quadrant;
        asm("" : "+f"(sign_wide) : "f"(denominator));
        sign_value = (float)sign_wide;
        asm("" : "+f"(sign_value) : "f"(squared), "f"(quadrant));
        ratio = squared / denominator;
        ratio -= r;
        ratio = x - ratio;
        ratio += ratio;
        return sign_value * (quadrant - ratio);
    }

    if (iy == 1)
        return w;
    {
        /* Split the sum and its reciprocal to recover the low part. */
        float minus_one;
        register float delta asm("fr12");
        float reciprocal;
        register float one asm("fr0");
        register float truncated_sum asm("fr4");
        register float residue asm("fr11");
        register float truncated_recip asm("fr1");
        register float correction asm("fr2");
        register float sum_copy asm("fr0");
        register float recip_copy asm("fr11");
        minus_one = lbl_803380C4;
        sum_copy = w;
        asm("" : "+f"(sum_copy));
        reciprocal = minus_one / w;
        bits.f = sum_copy;
        {
            register int raw asm("r0") = bits.i;
            register int word asm("r9");
            word = raw & 0xfffff000;
            bits.i = word;
        }
        truncated_sum = bits.f;
        one = lbl_803380C0;

        delta = truncated_sum - x;
        recip_copy = reciprocal;
        asm("" : "+f"(recip_copy));
        bits.f = recip_copy;
        residue = r - delta;
        {
            register int raw asm("r0") = bits.i;
            register int word asm("r9");
            word = raw & 0xfffff000;
            bits.i = word;
        }
        truncated_recip = bits.f;
        correction = one + truncated_recip * truncated_sum;
        {
            register float err asm("fr0") = correction + truncated_recip * residue;
            return truncated_recip + reciprocal * err;
        }
    }
}

/* Wind Waker SDK reuse, revision 8b93b372dc8e841f12ddfb7e0215626f62b05417.
 * Macro constants/types retain upstream semantics; see research/sdk/tww-comparison. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;
typedef int BOOL;
typedef u8 GXBool;
typedef struct _GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor;
typedef struct _GXTexObj {
    /* 0x00 */ u32 texture_filter;
    /* 0x04 */ u32 texture_lod;
    /* 0x08 */ u32 texture_size;
    /* 0x0C */ u32 texture_address;
    /* 0x10 */ u32 user_data;
    /* 0x14 */ u32 texture_format;
    /* 0x18 */ u32 tlut_name;
    /* 0x1C */ u16 texture_time_count;
    /* 0x1E */ u8 texture_tile_type;
    /* 0x1F */ u8 texture_flags;
} GXTexObj;
typedef struct _GXTlutObj {
    /* 0x0 */ u32 format;
    /* 0x4 */ u32 address;
    /* 0x8 */ u32 numEntries;
} GXTlutObj;
typedef struct _GXLightObj {
    /* 0x00 */ u8 field_0x0[0xc];
    /* 0x0C */ GXColor color;
    /* 0x10 */ f32 a0;
    /* 0x14 */ f32 a1;
    /* 0x18 */ f32 a2;
    /* 0x1C */ f32 k0;
    /* 0x20 */ f32 k1;
    /* 0x24 */ f32 k2;
    /* 0x28 */ f32 posX;
    /* 0x2C */ f32 posY;
    /* 0x30 */ f32 posZ;
    /* 0x34 */ f32 dirX;
    /* 0x38 */ f32 dirY;
    /* 0x3C */ f32 dirZ;
} GXLightObj;
typedef struct _GXFifoObj {
    /* 0x00 */ void* base;
    /* 0x04 */ void* end;
    /* 0x08 */ u32 size;
    /* 0x0C */ u32 high_wtrmark;
    /* 0x10 */ u32 low_wtrmark;
    /* 0x14 */ void* read_ptr;
    /* 0x18 */ void* write_ptr;
    /* 0x1C */ s32 rw_dst;
    /* 0x20 */ u8 fifo_wrap;
    /* 0x21 */ u8 cpu_fifo_ready;
    /* 0x22 */ u8 gp_fifo_ready;
    /* 0x23 */ u8 field_0x23[93];
} GXFifoObj;
typedef struct _GXTexRegion {
    u32 unk0;      // _00
    u32 unk4;      // _04
    u32 unk8;      // _08
    u8 unkC;       // _0C
    u8 unkD;       // _0D
} GXTexRegion;
typedef struct _GXTlutRegion {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ GXTlutObj tlutObj;
} GXTlutRegion;
typedef enum _GXTexFmt {
    // Intensities (I) and RGB/RGBA.
    GX_TF_I4 = 0x0,      // 4-bit I
    GX_TF_I8 = 0x1,      // 8-bit I
    GX_TF_IA4 = 0x2,     // 8-bit I + alpha (4+4).
    GX_TF_IA8 = 0x3,     // 16-bit I + alpha (8+8).
    GX_TF_RGB565 = 0x4,  // 16-bit RGB.
    GX_TF_RGB5A3 = 0x5,  // MSB=1, RGB555 (opaque). MSB=0, RGBA4443 (transparent).
    GX_TF_RGBA8 = 0x6,   // 32-bit RGB.
    GX_TF_CI14 = 0x9,
    GX_TF_CMPR = 0xE,  // Compressed 4-bit texel.

    // Z-texture format.
    GX_TF_Z8 = 0x11,     // Unsigned 8-bit Z. For texture copies, specify the upper 8 bits of Z.
    GX_TF_Z16 = 0x13,    // Unsigned 16-bit Z. For texture copies, specify the upper 16 bits of Z.
    GX_TF_Z24X8 = 0x16,  // Unsigned 24-bit (32-bit texture) Z. For texture copies, copy the 24-bit
                         // Z and 0xff.

    // Copy-texture format.
    GX_CTF_R4 = 0x20,   // 4-bit red. For copying 4 bits from red.
    GX_CTF_RA4 = 0x22,  // 4-bit red + 4-bit alpha. For copying 4 bits from red, 4 bits from alpha.
    GX_CTF_RA8 = 0x23,  // 8-bit red + 8-bit alpha. For copying 8 bits from red, 8 bits from alpha.
    GX_CTF_YUVA8 = 0x26,  // 8-bit YUV + alpha. For copying 8 bits from YUV, 8 bits from alpha.
    GX_CTF_A8 = 0x26,     // 8-bit alpha. For copying 8 bits from alpha.
    GX_CTF_R8 = 0x27,     // 8-bit red. For copying 8 bits from red.
    GX_CTF_G8 = 0x28,     // 8-bit green. For copying 8 bits from green.
    GX_CTF_B8 = 0x29,     // 8-bit blue. For copying 8 bits from blue.
    GX_CTF_RG8 = 0x2A,    // 8-bit red +8-bit green. For copying 8 bits from red, 8 bits from green.
    GX_CTF_GB8 = 0x2B,  // 8-bit green +8-bit blue. For copying 8 bits from green, 8 bits from blue.

    // Copy-Z-texture format.
    GX_CTF_Z4 = 0x30,    // 4-bit Z. For copying the 4 upper bits from Z.
    GX_CTF_Z8M = 0x39,   // 8-bit Z (median byte). For copying the middle 8 bits of Z.
    GX_CTF_Z8L = 0x3A,   // 8-bit Z (lower byte). For copying the lower 8 bits of Z.
    GX_CTF_Z16L = 0x3C,  // 16-bit Z (lower portion). For copying the lower 16 bits of Z.
} GXTexFmt;
typedef enum _GXTexCacheSize {
    /* 0x0 */ GX_TEXCACHE_32K,
    /* 0x1 */ GX_TEXCACHE_128K,
    /* 0x2 */ GX_TEXCACHE_512K,
    /* 0x3 */ GX_TEXCACHE_NONE,
} GXTexCacheSize;
typedef enum _GXTlutSize {
    /* 0x001 */ GX_TLUT_16 = 1,
    /* 0x002 */ GX_TLUT_32 = 2,
    /* 0x004 */ GX_TLUT_64 = 4,
    /* 0x008 */ GX_TLUT_128 = 8,
    /* 0x010 */ GX_TLUT_256 = 16,
    /* 0x020 */ GX_TLUT_512 = 32,
    /* 0x040 */ GX_TLUT_1K = 64,
    /* 0x080 */ GX_TLUT_2K = 128,
    /* 0x100 */ GX_TLUT_4K = 256,
    /* 0x200 */ GX_TLUT_8K = 512,
    /* 0x400 */ GX_TLUT_16K = 1024,
} GXTlutSize;
typedef union PPCWGPipe { u8 u8; s8 s8; u32 u32; s32 s32; } PPCWGPipe;
extern volatile PPCWGPipe GXFIFO : 0xCC008000;
extern BOOL fn_801C0D3C(void);
extern BOOL fn_801C0D64(BOOL level);
extern void GXInitFifoLimits(GXFifoObj* fifo, u32 hi, u32 lo);
extern void GXInitFifoPtrs(GXFifoObj* fifo, void* readPtr, void* writePtr);

/* GXInvalidateVtxCache — zeldaret/tww src/dolphin/gx/GXAttr.c CC0-1.0. */
void GXInvalidateVtxCache(void) {
    GXFIFO.u8 = 0x48;
}

/* GXInitFifoLimits — zeldaret/tww src/dolphin/gx/GXFifo.c CC0-1.0. */
void GXInitFifoLimits(GXFifoObj* fifo, u32 hi_watermark, u32 lo_watermark) {
    fifo->high_wtrmark = hi_watermark;
    fifo->low_wtrmark = lo_watermark;
}

/* GXInitFifoBase — zeldaret/tww src/dolphin/gx/GXFifo.c CC0-1.0. */
void GXInitFifoBase(GXFifoObj* fifo, void* base, u32 size) {
    fifo->base = base;
    fifo->end = (void*)((u32)base + size - 4);
    fifo->size = size;
    fifo->rw_dst = 0;
    GXInitFifoLimits(fifo, size - 0x4000, ((size / 2) & ~(32-1)));
    GXInitFifoPtrs(fifo, base, base);
}

/* GXInitFifoPtrs — zeldaret/tww src/dolphin/gx/GXFifo.c CC0-1.0. */
void GXInitFifoPtrs(GXFifoObj* fifo, void* readPtr, void* writePtr) {
    int interrupts = fn_801C0D3C();
    fifo->read_ptr = readPtr;
    fifo->write_ptr = writePtr;
    fifo->rw_dst = (u32)writePtr - (u32)readPtr;
    if (fifo->rw_dst < 0) {
        fifo->rw_dst += fifo->size;
    }
    fn_801C0D64(interrupts);
}

/* GXInitLightAttn — zeldaret/tww src/dolphin/gx/GXLight.c CC0-1.0. */
void GXInitLightAttn(GXLightObj* obj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    obj->a0 = a0;
    obj->a1 = a1;
    obj->a2 = a2;
    obj->k0 = k0;
    obj->k1 = k1;
    obj->k2 = k2;
}

/* GXInitLightPos — zeldaret/tww src/dolphin/gx/GXLight.c CC0-1.0. */
void GXInitLightPos(GXLightObj* obj, f32 x, f32 y, f32 z) {
    obj->posX = x;
    obj->posY = y;
    obj->posZ = z;
}

/* GXInitLightDir — zeldaret/tww src/dolphin/gx/GXLight.c CC0-1.0. */
void GXInitLightDir(GXLightObj* obj, f32 x, f32 y, f32 z) {
    obj->dirX = -x;
    obj->dirY = -y;
    obj->dirZ = -z;
}

/* GXInitLightColor — zeldaret/tww src/dolphin/gx/GXLight.c CC0-1.0. */
void GXInitLightColor(GXLightObj* obj, GXColor color) {
    *(u32*)&obj->color = *(u32*)&color;
}

/* GXGetTexObjFmt — zeldaret/tww src/dolphin/gx/GXTexture.c CC0-1.0. */
GXTexFmt GXGetTexObjFmt(const GXTexObj* obj) {
    return obj->texture_format;
}

/* GXInitTexCacheRegion — zeldaret/tww src/dolphin/gx/GXTexture.c CC0-1.0. */
void GXInitTexCacheRegion(GXTexRegion* region, GXBool is32bMIPmap, u32 memEven,
                          GXTexCacheSize sizeEven, u32 memOdd, GXTexCacheSize sizeOdd) {
    GXTexRegion* internal = (GXTexRegion*)region;
    u32 reg;
    switch (sizeEven) {
    case 0:
        reg = 3;
        break;
    case 1:
        reg = 4;
        break;
    case 2:
        reg = 5;
        break;
    }
    internal->unk0 = 0;
    (internal->unk0) = (internal->unk0 & ~(((1 << ((31 -17 +1))) - 1) << (31 - (17) - ((31 -17 +1)) + 1))) | ((int)(memEven >> 5) << (31 - (17) - ((31 -17 +1)) + 1));
    (internal->unk0) = (internal->unk0 & ~(((1 << ((16 -14 +1))) - 1) << (31 - (14) - ((16 -14 +1)) + 1))) | ((int)(reg) << (31 - (14) - ((16 -14 +1)) + 1));
    (internal->unk0) = (internal->unk0 & ~(((1 << ((13 -11 +1))) - 1) << (31 - (11) - ((13 -11 +1)) + 1))) | ((int)(reg) << (31 - (11) - ((13 -11 +1)) + 1));
    (internal->unk0) = (internal->unk0 & ~(((1 << ((10 -10 +1))) - 1) << (31 - (10) - ((10 -10 +1)) + 1))) | ((int)(0) << (31 - (10) - ((10 -10 +1)) + 1));
    switch (sizeOdd) {
    case 0:
        reg = 3;
        break;
    case 1:
        reg = 4;
        break;
    case 2:
        reg = 5;
        break;
    case 3:
        reg = 0;
        break;
    }
    internal->unk4 = 0;
    (internal->unk4) = (internal->unk4 & ~(((1 << ((31 -17 +1))) - 1) << (31 - (17) - ((31 -17 +1)) + 1))) | ((int)(memOdd >> 5) << (31 - (17) - ((31 -17 +1)) + 1));
    (internal->unk4) = (internal->unk4 & ~(((1 << ((16 -14 +1))) - 1) << (31 - (14) - ((16 -14 +1)) + 1))) | ((int)(reg) << (31 - (14) - ((16 -14 +1)) + 1));
    (internal->unk4) = (internal->unk4 & ~(((1 << ((13 -11 +1))) - 1) << (31 - (11) - ((13 -11 +1)) + 1))) | ((int)(reg) << (31 - (11) - ((13 -11 +1)) + 1));
    internal->unkC = is32bMIPmap;
    internal->unkD = 1;
}

/* GXInitTlutRegion — zeldaret/tww src/dolphin/gx/GXTexture.c CC0-1.0. */
void GXInitTlutRegion(GXTlutRegion* region, u32 memAddr, GXTlutSize tlutSize) {
    GXTlutRegion* internal = (GXTlutRegion*)region;
    internal->unk0 = 0;
    (internal->unk0) = (internal->unk0 & ~(((1 << ((31 -22 +1))) - 1) << (31 - (22) - ((31 -22 +1)) + 1))) | ((int)((memAddr - 0x80000) >> 9) << (31 - (22) - ((31 -22 +1)) + 1));
    (internal->unk0) = (internal->unk0 & ~(((1 << ((21 -11 +1))) - 1) << (31 - (11) - ((21 -11 +1)) + 1))) | ((int)(tlutSize) << (31 - (11) - ((21 -11 +1)) + 1));
    (internal->unk0) = (internal->unk0 & ~(((1 << ((7 -0 +1))) - 1) << (31 - (0) - ((7 -0 +1)) + 1))) | ((int)(0x65) << (31 - (0) - ((7 -0 +1)) + 1));
}

/* __GXSetTmemConfig — zeldaret/tww src/dolphin/gx/GXTexture.c CC0-1.0. */
void __GXSetTmemConfig(u32 config) {
    switch (config) {
    case 1:
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x8c0d8000);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x900dc000);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x8d0d8800);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x910dc800);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x8e0d9000);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x920dd000);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x8f0d9800);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x930dd800);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xac0da000);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xb00de000);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xad0da800);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xb10de800);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xae0db000);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xb20df000);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xaf0db800);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xb30df800);
        break;
    case 0:
    default:
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x8c0d8000);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x900dc000);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x8d0d8400);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x910dc400);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x8e0d8800);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x920dc800);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x8f0d8c00);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0x930dcc00);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xac0d9000);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xb00dd000);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xad0d9400);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xb10dd400);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xae0d9800);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xb20dd800);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xaf0d9c00);
        GXFIFO.s8 = 0x61; GXFIFO.s32 = (0xb30ddc00);
        break;
    }
}


extern GXFifoObj* fn_801E85D0(void); /* GXGetGPFifo */

extern GXFifoObj* fn_801E85C8(void); /* GXGetCPUFifo */

extern void GXSetGPFifo(GXFifoObj* fifo);

extern void GXSetCPUFifo(GXFifoObj* fifo);

void __GXCleanGPFifo(void) {
    /* TWW src/dolphin/gx/GXFifo.c: __GXCleanGPFifo; CC0-1.0.
     * Snapshot 7a39a186f800b0d11ec3fb939fbf5d2b99742663652d0ccbfdc697eeaaf194a8.
     * Source SHA256 4a003796c20c9cde9215776cc0382bcc9fec7e440309521a6b4a8e1ba15b12a8. */
    BOOL interrupts;
    GXFifoObj tempObj;   // 0x14
    u32 i, j, k;         // stack alloc
    GXFifoObj* gpFifo;   // r31
    GXFifoObj* cpuFifo;  // r30
    void* tempPtr;       // r29

    gpFifo = fn_801E85D0();
    if (!gpFifo) {
        return;
    }

    cpuFifo = fn_801E85C8();
    tempPtr = gpFifo->base;

    tempObj = *gpFifo;

    interrupts = fn_801C0D3C();

    tempObj.read_ptr = tempPtr;
    tempObj.write_ptr = tempPtr;
    tempObj.rw_dst = 0;
    if (tempObj.rw_dst < 0) {
        tempObj.rw_dst += tempObj.size;
    }

    fn_801C0D64(interrupts);

    GXSetGPFifo(&tempObj);

    if (cpuFifo == gpFifo) {
        GXSetCPUFifo(&tempObj);
    }

    interrupts = fn_801C0D3C();

    gpFifo->read_ptr = tempPtr;
    gpFifo->write_ptr = tempPtr;
    gpFifo->rw_dst = 0;

    if (gpFifo->rw_dst < 0) {
        gpFifo->rw_dst += gpFifo->size;
    }
    fn_801C0D64(interrupts);

    GXSetGPFifo(gpFifo);
    if (cpuFifo == gpFifo) {
        GXSetCPUFifo(cpuFifo);
    }
}


typedef enum _GXTexWrapMode { GX_CLAMP, GX_REPEAT, GX_MIRROR, GX_MAX_TEXWRAP_MODE } GXTexWrapMode;

typedef enum _GXCITexFmt { GX_TF_C4 = 8, GX_TF_C8, GX_TF_C14X2 } GXCITexFmt;

extern void fn_801EBC08(GXTexObj*, void*, u16, u16, GXTexFmt, GXTexWrapMode, GXTexWrapMode, GXBool);

void GXInitTexObjCI(GXTexObj* obj, void* imagePtr, u16 width, u16 height, GXCITexFmt format,
                    GXTexWrapMode sWrap, GXTexWrapMode tWrap, GXBool useMIPmap, u32 tlut_name) {
    /* TWW src/dolphin/gx/GXTexture.c: GXInitTexObjCI; CC0-1.0.
     * Snapshot 7a39a186f800b0d11ec3fb939fbf5d2b99742663652d0ccbfdc697eeaaf194a8.
     * Source SHA256 b52092553f56941fcdbaafff97eb2a30b8b848b5b37eca31fa2cdebac1baabbe. */
    GXTexObj* internal = (GXTexObj*)obj;

    fn_801EBC08(obj, imagePtr, width, height, format, sWrap, tWrap, useMIPmap);

    internal->texture_flags &= ~2;
    internal->tlut_name = tlut_name;
}

extern void __GXFlushTextureState(void);

void GXInvalidateTexAll(void) {
    /* TWW src/dolphin/gx/GXTexture.c: GXInvalidateTexAll; CC0-1.0.
     * Snapshot 7a39a186f800b0d11ec3fb939fbf5d2b99742663652d0ccbfdc697eeaaf194a8.
     * Source SHA256 b52092553f56941fcdbaafff97eb2a30b8b848b5b37eca31fa2cdebac1baabbe. */
    __GXFlushTextureState();
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = 0x66001000;
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = 0x66001100;
    __GXFlushTextureState();
}

typedef struct GXInitState {
    // Bypass and vertex info
    /* 0x000 */ u16 vNumNot;
    /* 0x002 */ u16 bpSentNot;
    /* 0x004 */ u16 vNum;
    /* 0x006 */ u16 vLim;

    // Command process (CP) regs
    /* 0x008 */ u32 cpEnable;
    /* 0x00C */ u32 cpStatus;
    /* 0x010 */ u32 cpClr;
    /* 0x014 */ u32 vcdLo;
    /* 0x018 */ u32 vcdHi;
    /* 0x01C */ u32 vatA[8];
    /* 0x03C */ u32 vatB[8];
    /* 0x05C */ u32 vatC[8];
    /* 0x07C */ u32 lpSize;
    /* 0x080 */ u32 matIdxA;
    /* 0x084 */ u32 matIdxB;

    // Index loading base/stride regs (pos, nrm, tex, light)
    /* 0x088 */ u32 indexBase[4];
    /* 0x098 */ u32 indexStride[4];

    // Transform and lighting regs
    /* 0x0A8 */ u32 ambColor[2];
    /* 0x0B0 */ u32 matColor[2];

    // Setup regs
    /* 0x0B8 */ u32 suTs0[8];
    /* 0x0D8 */ u32 suTs1[8];
    /* 0x0F8 */ u32 suScis0;
    /* 0x0FC */ u32 suScis1;

    // Raster regs
    /* 0x100 */ u32 tref[8];
    /* 0x120 */ u32 iref;

    // Bump/Indirect texture regs
    /* 0x124 */ u32 bpMask;
    /* 0x128 */ u32 IndTexScale0;
    /* 0x12C */ u32 IndTexScale1;

    // Tev regs
    /* 0x130 */ u32 tevc[16];
    /* 0x170 */ u32 teva[16];
    /* 0x1B0 */ u32 tevKsel[8];

    // Performance regs
    /* 0x1D0 */ u32 cmode0;
    /* 0x1D4 */ u32 cmode1;
    /* 0x1D8 */ u32 zmode;
    /* 0x1DC */ u32 peCtrl;

    // Display copy regs
    /* 0x1E0 */ u32 cpDispSrc;
    /* 0x1E4 */ u32 cpDispSize;
    /* 0x1E8 */ u32 cpDispStride;
    /* 0x1EC */ u32 cpDisp;

    // Texture copy regs
    /* 0x1F0 */ u32 cpTexSrc;
    /* 0x1F4 */ u32 cpTexSize;
    /* 0x1F8 */ u32 cpTexStride;
    /* 0x1FC */ u32 cpTex;
    /* 0x200 */ GXBool cpTexZ;

    // General raster mode
    /* 0x204 */ u32 genMode;

    // Texture regions
    /* 0x208 */ GXTexRegion TexRegions0[8];
    /* 0x288 */ GXTexRegion TexRegions1[4];
    /* 0x2C8 */ u32 nextTexRgn;
    /* 0x2C8 */ u32 nextTexRgnCI;

    // Texture lookup table regions
    /* 0x2D0 */ GXTlutRegion TlutRegions[20];
    /* 0x410 */ u32 texRegionCallback;
    /* 0x414 */ u32 tlutRegionCallback;

    // Command processor vars
    /* 0x418 */ u32 nrmType;
    /* 0x41C */ GXBool hasNrms;
    /* 0x41D */ GXBool hasBiNrms;
    /* 0x420 */ u32 projType;
    /* 0x424 */ f32 projMtx[6];

    // Viewport parms
    /* 0x43C */ f32 vpLeft;
    /* 0x440 */ f32 vpTop;
    /* 0x444 */ f32 vpWd;
    /* 0x448 */ f32 vpHt;
    /* 0x44C */ f32 vpNearz;
    /* 0x450 */ f32 vpFarz;
    /* 0x454 */ f32 zOffset;
    /* 0x458 */ f32 zScale;

    // Texture regs
    /* 0x45C */ u32 tImage0[8];
    /* 0x47C */ u32 tMode0[8];
    /* 0x49C */ u32 texmapId[16];
    /* 0x4DC */ u32 tcsManEnab;
    /* 0x4E0 */ u32 tevTcEnab;

    // Performance metrics
    /* 0x4E4 */ u32 perf0;
    /* 0x4E8 */ u32 perf1;
    /* 0x4EC */ u32 perfSel;

    // Flags
    /* 0x4F0 */ GXBool inDispList;
    /* 0x4F1 */ GXBool dlSaveContext;
    /* 0x4F2 */ u8 vatDirty;
    /* 0x4F3 */ u8 dirtyVAT;
    /* 0x4F4 */ u32 dirtyState;
} GXInitState;


#pragma push /* GXInit context */

static GXInitState gxData;
static GXFifoObj FifoObj;
u8* const gx = (u8*)&gxData;
extern char* __GXVersion;
#pragma dollar_identifiers on

extern u8 GXResetFuncInfo[];
extern volatile u16* __cpReg;
extern volatile u16* __peReg;
extern volatile u16* __memReg;
extern volatile u32* __piReg;
extern void func_801BE1EC(const char* version);
extern void GXSetMisc(int token, u32 value);
extern void __GXFifoInit(void);
extern void OSRegisterResetFunction(void* info);
extern void __GXPEInit(void);
extern u32 func_801BD6E4(void);
extern void func_801BD6F4(u32 value);
extern void func_801BD6EC(u32 value);
extern void GXInitTexCacheRegion(GXTexRegion*, GXBool, u32, GXTexCacheSize, u32, GXTexCacheSize);
extern void GXInitTlutRegion(GXTlutRegion*, u32, GXTlutSize);
extern void __GXSetTmemConfig(u32 config);
extern void __GXInitGX(void);
#define INIT_GX ((GXInitState*)gx)
#define INIT_FIELD(reg, size, shift, val) ((reg) = ((u32)(reg) & ~(((1U << (size))-1U) << (shift))) | ((u32)(val) << (shift)))
#define INIT_BP(value) (GXFIFO.u8=0x61, GXFIFO.u32=(value))
#define INIT_FIFO (&FifoObj)


GXFifoObj* GXInit(void* base, u32 size) {
#pragma peephole off
    extern u32 resetFuncRegistered$63;
    extern void GXInitFifoBase(GXFifoObj*, void*, u32);
    u32 i;
    u32 pad2[6];
    func_801BE1EC(__GXVersion);
    INIT_GX->inDispList = 0;
    INIT_GX->dlSaveContext = 1;
    INIT_GX->vatDirty = 1;
    INIT_GX->tcsManEnab = 0;
    INIT_GX->tevTcEnab = 0;
    GXSetMisc(1, 0);
    __piReg = (void*)0xCC003000;
    __cpReg = (void*)0xCC000000;
    __peReg = (void*)0xCC001000;
    __memReg = (void*)0xCC004000;
    __GXFifoInit();
    GXInitFifoBase(INIT_FIFO, base, size);
    GXSetCPUFifo(INIT_FIFO);
    GXSetGPFifo(INIT_FIFO);
    if (!resetFuncRegistered$63) {
        OSRegisterResetFunction(GXResetFuncInfo);
        resetFuncRegistered$63 = 1;
    }
    __GXPEInit();
    {
        u32 hid2 = func_801BD6E4();
        func_801BD6F4(0x0C008000);
        hid2 |= 0x40000000;
        func_801BD6EC(hid2);
    }
    INIT_GX->genMode = 0;
    INIT_FIELD(INIT_GX->genMode, 8, 24, 0);
    INIT_GX->bpMask = 255;
    INIT_FIELD(INIT_GX->bpMask, 8, 24, 0x0F);
    INIT_GX->lpSize = 0;
    INIT_FIELD(INIT_GX->lpSize, 8, 24, 0x22);
    for (i = 0; i < 16; i++) {
        INIT_GX->tevc[i] = 0;
        INIT_GX->teva[i] = 0;
        INIT_GX->tref[i/2] = 0;
        INIT_GX->texmapId[i] = 255;
        INIT_FIELD(INIT_GX->tevc[i], 8, 24, 0xC0 + 2*i);
        INIT_FIELD(INIT_GX->teva[i], 8, 24, 0xC1 + 2*i);
        INIT_FIELD(INIT_GX->tevKsel[i/2], 8, 24, 0xF6 + i/2);
        INIT_FIELD(INIT_GX->tref[i/2], 8, 24, 0x28 + i/2);
    }
    INIT_GX->iref = 0;
    INIT_FIELD(INIT_GX->iref, 8, 24, 0x27);
    for (i = 0; i < 8; i++) {
        INIT_GX->suTs0[i] = 0;
        INIT_GX->suTs1[i] = 0;
        INIT_FIELD(INIT_GX->suTs0[i], 8, 24, 0x30 + 2*i);
        INIT_FIELD(INIT_GX->suTs1[i], 8, 24, 0x31 + 2*i);
    }
    INIT_FIELD(INIT_GX->suScis0, 8, 24, 0x20);
    INIT_FIELD(INIT_GX->suScis1, 8, 24, 0x21);
    INIT_FIELD(INIT_GX->cmode0, 8, 24, 0x41);
    INIT_FIELD(INIT_GX->cmode1, 8, 24, 0x42);
    INIT_FIELD(INIT_GX->zmode, 8, 24, 0x40);
    INIT_FIELD(INIT_GX->peCtrl, 8, 24, 0x43);
    INIT_FIELD(INIT_GX->cpTex, 2, 7, 0);
    INIT_GX->dirtyState = 0;
    INIT_GX->dirtyVAT = 0;
    {
        u32 val1;
        u32 val2;
        val2 = *(volatile u32*)0x800000F8 / 500;
        __GXFlushTextureState();
        val1 = (val2 / 2048) | 0x69000400;
        INIT_BP(val1);
        __GXFlushTextureState();
        val1 = (val2 / 4224) | 0x46000200;
        INIT_BP(val1);
    }
    for (i = 0; i != 8; i++) {
        INIT_FIELD(INIT_GX->vatA[i], 1, 30, 1);
        INIT_FIELD(INIT_GX->vatB[i], 1, 31, 1);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 0x80 | i;
        GXFIFO.u32 = INIT_GX->vatB[i];
    }
    GXFIFO.u8 = 0x10;
    GXFIFO.u32 = 0x1000;
    GXFIFO.u32 = 0x3F;
    GXFIFO.u8 = 0x10;
    GXFIFO.u32 = 0x1012;
    GXFIFO.u32 = 1;
    INIT_BP(0x5800000F);
    for (i = 0; i < 8; i++) {
        GXInitTexCacheRegion(&INIT_GX->TexRegions0[i], 0, i*0x8000, 0, 0x80000+i*0x8000, 0);
    }
    for (i = 0; i < 4; i++) {
        GXInitTexCacheRegion(&INIT_GX->TexRegions1[i], 0, (8+2*i)*0x8000, 0, (9+2*i)*0x8000, 0);
    }
    for (i = 0; i < 16; i++) {
        GXInitTlutRegion(&INIT_GX->TlutRegions[i], 0xC0000+0x2000*i, 16);
    }
    for (i = 0; i < 4; i++) {
        GXInitTlutRegion(&INIT_GX->TlutRegions[16+i], 0xE0000+0x8000*i, 64);
    }
    __cpReg[3] = 0;
    INIT_FIELD(INIT_GX->perfSel, 4, 4, 0);
    GXFIFO.u8 = 8;
    GXFIFO.u8 = 0x20;
    GXFIFO.u32 = INIT_GX->perfSel;
    GXFIFO.u8 = 0x10;
    GXFIFO.u32 = 0x1006;
    GXFIFO.u32 = 0;
    INIT_BP(0x23000000);
    INIT_BP(0x24000000);
    INIT_BP(0x67000000);
    __GXSetTmemConfig(0);
    __GXInitGX();
    return INIT_FIFO;
}

#pragma pop

extern void fn_801E9EB0(int count);

extern void fn_801E9120(void);

extern void fn_801E9B44(int attr, void* base_ptr, u8 stride);

extern void fn_801EA95C(int coord, GXBool line, GXBool point);

extern void fn_801EE0E4(unsigned int matrix);

extern void fn_801EE2D4(float left, float top, float width, float height,
                 float nearZ, float farZ);

extern void fn_801EDF24(const f32* projection);

extern void fn_801EAA04(GXBool enable);

extern void fn_801EA9B8(int mode);

extern void fn_801EE330(u32 left, u32 top, u32 width, u32 height);

extern void fn_801EE3C0(s32 x, s32 y);

extern void fn_801EB870(u8 numChans);

extern void fn_801EB8B4(int channel, u8 doEnable, int ambSrc, int matSrc,
                 unsigned int mask, int diffFunc, int attnFunc);

extern void fn_801EB688(int channel, GXColor color);

extern void fn_801EB77C(int channel, GXColor color);

extern void GXInvalidateTexAll(void);

extern void fn_801ECFCC(int stage, int mode);

extern void fn_801ED1B0(int stage, int sel);

extern void fn_801ED21C(int stage, int selection);

extern void fn_801ECE08(u8 num);

extern void fn_801ED870(GXBool enable, u16 center, u16* table);

extern void fn_801EDA50(GXBool dither);

extern void fn_801EDB9C(GXBool enable, u8 alpha);

extern void fn_801EDA88(int pixelFmt, int zFmt);

extern void fn_801EDBD8(GXBool evenMask, GXBool oddMask);

extern void fn_801EDC10(GXBool fieldMode, GXBool halfAspectRatio);

extern void fn_801EAA64(u16 left, u16 top, u16 width, u16 height);

extern void fn_801EAB84(u16 width, u16 height);

extern void fn_801EAD3C(int mode);

extern void fn_801EB0FC(int mode);

extern void fn_801EAD14(u32 mode);

extern void fn_801EB3F0(void);

extern void fn_801EA42C(GXBool enable);

extern void fn_801EA388(GXBool dither);

extern void fn_801EA45C(GXBool dither);

extern void fn_801EA478(GXBool compare_enable, int func, GXBool update_enable);

extern void fn_801EEE9C(void);

typedef struct GXInitRenderMode {
    u32 tvMode;
    u16 fbWidth, efbHeight, xfbHeight;
    u16 viXOrigin, viYOrigin, viWidth, viHeight;
    u32 xfbMode;
    u8 field_rendering, aa;
    u8 sample_pattern[12][2];
    u8 vfilter[7];
} GXInitRenderMode;

extern u8* const gx;

extern GXInitRenderMode lbl_802562E0, lbl_802566A0, lbl_80256844, lbl_802564FC;

extern const GXColor lbl_80339A64, lbl_80339A68, lbl_80339A6C;

extern const f32 lbl_80339A70, lbl_80339A74, lbl_80339A78;

typedef struct GXVtxAttrFmtList {
    int attr;
    int cnt;
    int type;
    u8 frac;
} GXVtxAttrFmtList;

extern const GXVtxAttrFmtList lbl_80255E24[];

extern f32 lbl_80255EF4[];

extern u32 fn_801CF0C4(void);

extern void GXSetCopyClear(GXColor color, u32 depth);

extern void fn_801E9BE0(int coord, int func, int source, u32 matrix, GXBool normalize, u32 postMatrix);

extern void fn_801E94B0(int format, const GXVtxAttrFmtList* list);

extern void fn_801EA8CC(u8 width, int offset);

extern void fn_801EA914(u8 width, int offset);

extern void fn_801EE044(const f32 matrix[3][4], u32 index);

extern void fn_801EE094(const f32 matrix[3][4], u32 index);

extern void fn_801EE11C(const f32 matrix[3][4], u32 index, int type);

extern void fn_801EE400(int mode);

extern GXTexRegion* fn_801E6ACC(const GXTexObj* texture, int map);

extern GXTlutRegion* fn_801E6B48(u32 name);

typedef GXTexRegion* (*GXInitTexRegionCallback)(const GXTexObj*, int);

extern GXInitTexRegionCallback fn_801EC4E0(GXInitTexRegionCallback callback);

typedef GXTlutRegion* (*GXInitTlutRegionCallback)(u32);

extern GXInitTlutRegionCallback fn_801EC4F4(GXInitTlutRegionCallback callback);

extern void fn_801ED44C(int stage, int coord, int map, int color);

extern void fn_801ED624(u8 count);

extern void fn_801ED374(int compare0, u8 reference0, int op, int compare1, u8 reference1);

extern void fn_801ED3C8(int op, GXTexFmt format, u32 bias);

extern void fn_801ED288(int stage, int raster, int texture);

extern void fn_801ED2DC(int table, int red, int green, int blue, int alpha);

extern void fn_801ECE30(int stage);

extern void fn_801ECB78(int stage, int texCoord, int texMap);

extern void fn_801ED654(int type, f32 start, f32 end, f32 nearZ, f32 farZ, GXColor color);

extern void fn_801ED970(int mode, int source, int destination, int op);

extern void fn_801ED9C4(GXBool enable);

extern void fn_801ED9F0(GXBool enable);

extern void fn_801EDA1C(int enable, int func, int update);

extern void fn_801EDB70(GXBool enable);

extern u32 fn_801EADA4(f32 scale);

extern void fn_801EAED4(GXBool aa, const u8 pattern[12][2], GXBool filter, const u8 coefficients[7]);

extern void fn_801EA3A4(int op, int logic, int source, int destination);

extern void fn_801EA360(int func, u8 threshold);

typedef enum _GXAlphaReadMode {
    GX_READ_00 = 0,
    GX_READ_FF = 1,
    GX_READ_NONE = 2
} GXAlphaReadMode;

extern void fn_801EA374(GXAlphaReadMode mode);

extern void fn_801EA448(GXBool enable, u8 alpha);

extern void fn_801EE4AC(int perf0, int perf1);

extern const double lbl_80339A80;

void __GXInitGX(void)
{
#pragma push
#pragma peephole off
    f32 identity[3][4];
    GXColor clear = lbl_80339A64;
    GXColor black = lbl_80339A68;
    GXColor white = lbl_80339A6C;
    GXInitRenderMode* mode;
    u32 i;

    switch (fn_801CF0C4()) {
    case 0: mode = &lbl_802562E0; break;
    case 1: mode = &lbl_802566A0; break;
    case 5: mode = &lbl_80256844; break;
    case 2: mode = &lbl_802564FC; break;
    default: mode = &lbl_802562E0; break;
    }
    GXSetCopyClear(clear, 0xFFFFFF);
    fn_801E9BE0(0, 1, 4, 60, 0, 125);
    fn_801E9BE0(1, 1, 5, 60, 0, 125);
    fn_801E9BE0(2, 1, 6, 60, 0, 125);
    fn_801E9BE0(3, 1, 7, 60, 0, 125);
    fn_801E9BE0(4, 1, 8, 60, 0, 125);
    fn_801E9BE0(5, 1, 9, 60, 0, 125);
    fn_801E9BE0(6, 1, 10, 60, 0, 125);
    fn_801E9BE0(7, 1, 11, 60, 0, 125);
    fn_801E9EB0(1);
    fn_801E9120();
    GXInvalidateVtxCache();
    for (i = 9; i <= 24; i++) fn_801E9B44(i, gx, 0);
    for (i = 0; i < 8; i++) fn_801E94B0(i, lbl_80255E24);
    fn_801EA8CC(6, 0);
    fn_801EA914(6, 0);
    fn_801EA95C(0, 0, 0);
    fn_801EA95C(1, 0, 0);
    fn_801EA95C(2, 0, 0);
    fn_801EA95C(3, 0, 0);
    fn_801EA95C(4, 0, 0);
    fn_801EA95C(5, 0, 0);
    fn_801EA95C(6, 0, 0);
    fn_801EA95C(7, 0, 0);
    identity[0][0] = lbl_80339A70;
    identity[0][1] = lbl_80339A74;
    identity[0][2] = lbl_80339A74;
    identity[0][3] = lbl_80339A74;
    identity[1][0] = lbl_80339A74;
    identity[1][1] = lbl_80339A70;
    identity[1][2] = lbl_80339A74;
    identity[1][3] = lbl_80339A74;
    identity[2][0] = lbl_80339A74;
    identity[2][1] = lbl_80339A74;
    identity[2][2] = lbl_80339A70;
    identity[2][3] = lbl_80339A74;
    fn_801EE044(identity, 0);
    fn_801EE094(identity, 0);
    fn_801EE0E4(0);
    fn_801EE11C(identity, 60, 0);
    fn_801EE11C(identity, 125, 0);
    fn_801EE2D4(lbl_80339A74, lbl_80339A74, mode->fbWidth, mode->xfbHeight, lbl_80339A74, lbl_80339A70);
    fn_801EDF24(lbl_80255EF4);
    fn_801EAA04(0);
    fn_801EA9B8(2);
    fn_801EE400(0);
    fn_801EE330(0, 0, mode->fbWidth, mode->efbHeight);
    fn_801EE3C0(0, 0);
    fn_801EB870(0);
    fn_801EB8B4(4, 0, 0, 1, 0, 0, 2);
    fn_801EB688(4, black);
    fn_801EB77C(4, white);
    fn_801EB8B4(5, 0, 0, 1, 0, 0, 2);
    fn_801EB688(5, black);
    fn_801EB77C(5, white);
    GXInvalidateTexAll();
    *(u32*)(gx + 0x2C8) = 0;
    *(u32*)(gx + 0x2CC) = 0;
    fn_801EC4E0(fn_801E6ACC);
    fn_801EC4F4(fn_801E6B48);
    fn_801ED44C(0, 0, 0, 4);
    fn_801ED44C(1, 1, 1, 4);
    fn_801ED44C(2, 2, 2, 4);
    fn_801ED44C(3, 3, 3, 4);
    fn_801ED44C(4, 4, 4, 4);
    fn_801ED44C(5, 5, 5, 4);
    fn_801ED44C(6, 6, 6, 4);
    fn_801ED44C(7, 7, 7, 4);
    fn_801ED44C(8, 255, 255, 255);
    fn_801ED44C(9, 255, 255, 255);
    fn_801ED44C(10, 255, 255, 255);
    fn_801ED44C(11, 255, 255, 255);
    fn_801ED44C(12, 255, 255, 255);
    fn_801ED44C(13, 255, 255, 255);
    fn_801ED44C(14, 255, 255, 255);
    fn_801ED44C(15, 255, 255, 255);
    fn_801ED624(1);
    fn_801ECFCC(0, 3);
    fn_801ED374(7, 0, 0, 7, 0);
    fn_801ED3C8(0, GX_TF_Z8, 0);
    for (i = 0; i < 16; i++) {
        fn_801ED1B0(i, 6);
        fn_801ED21C(i, 0);
        fn_801ED288(i, 0, 0);
    }
    fn_801ED2DC(0, 0, 1, 2, 3);
    fn_801ED2DC(1, 0, 0, 0, 3);
    fn_801ED2DC(2, 1, 1, 1, 3);
    fn_801ED2DC(3, 2, 2, 2, 3);
    for (i = 0; i < 16; i++) fn_801ECE30(i);
    fn_801ECE08(0);
    fn_801ECB78(0, 0, 0);
    fn_801ECB78(1, 0, 0);
    fn_801ECB78(2, 0, 0);
    fn_801ECB78(3, 0, 0);
    fn_801ED654(0, lbl_80339A74, lbl_80339A70, lbl_80339A78, lbl_80339A70, black);
    fn_801ED870(0, 0, 0);
    fn_801ED970(0, 4, 5, 0);
    fn_801ED9C4(1);
    fn_801ED9F0(1);
    fn_801EDA1C(1, 3, 1);
    fn_801EDA50(1);
    fn_801EDB70(1);
    fn_801EDB9C(0, 0);
    fn_801EDA88(0, 0);
    fn_801EDBD8(1, 1);
    fn_801EDC10(mode->field_rendering, (mode->viHeight == 2 * mode->xfbHeight) ? (GXBool)1 : (GXBool)0);
    fn_801EAA64(0, 0, mode->fbWidth, mode->efbHeight);
    fn_801EAB84(mode->fbWidth, mode->efbHeight);
    fn_801EADA4((f32)mode->xfbHeight / (f32)mode->efbHeight);
    fn_801EAD3C(3);
    fn_801EAED4(mode->aa, mode->sample_pattern, 1, mode->vfilter);
    fn_801EB0FC(0);
    fn_801EAD14(0);
    fn_801EB3F0();
    fn_801EA42C(1);
    fn_801EA388(1);
    fn_801EA45C(0);
    fn_801EA3A4(0, 0, 1, 15);
    fn_801EA360(7, 0);
    fn_801EA374(1);
    fn_801EA448(0, 0);
    fn_801EA478(1, 7, 1);
    fn_801EE4AC(35, 22);
    fn_801EEE9C();
}

typedef signed short SDKInterrupt;

typedef struct OSThread OSThread;

typedef struct OSContext {
    u32 gpr[32];
    u32 cr, lr, ctr, xer;
    double fpr[32];
    u32 fpscr_pad, fpscr;
    u32 srr0, srr1;
    u16 mode, state;
    u32 gqr[8];
    u32 psf_pad;
    double psf[32];
} OSContext;

typedef void (*GXBreakPtCallback)(void);

extern GXBreakPtCallback lbl_803386C4;

extern OSThread* lbl_803386B8;

extern u32 lbl_803386C0;

extern u32 lbl_803386C8;

extern u8* const gx;

extern volatile u16* __cpReg;

extern s32 fn_801C392C(OSThread* thread);

extern s32 fn_801C3BB4(OSThread* thread);

extern void fn_801E8440(GXBool hi, GXBool lo);

extern void fn_801E8404(u8 hiWatermarkEn, u8 loWatermarkEn);

extern void func_801BF810(OSContext* context);

extern void func_801BF648(OSContext* context);

/* GXCPInterruptHandler: TWW GXFifo.c (CC0-1.0), adapted to canonical symbols. */
void fn_801E7E50(SDKInterrupt interrupt, OSContext* context) {
    OSContext bpContext;
    *(u32*)(gx + 0xC) = __cpReg[0];
    if ((*(u32*)(gx + 8) >> 3 & 1) && (*(u32*)(gx + 0xC) >> 1 & 1)) {
        fn_801C392C(lbl_803386B8);
        lbl_803386C0 = 0;
        fn_801E8440(1, 1);
        fn_801E8404(1, 0);
    }
    if ((*(u32*)(gx + 8) >> 2 & 1) && (*(u32*)(gx + 0xC) & 1)) {
        lbl_803386C8 += 1;
        fn_801E8404(0, 1);
        fn_801E8440(1, 0);
        lbl_803386C0 = 1;
        fn_801C3BB4(lbl_803386B8);
    }
    {
        u8* state = gx;
        u32* reg = (u32*)(state + 8);
        u32 enabled = *reg;
        if ((*reg >> 5 & 1) && (*(u32*)(state + 0xC) >> 4 & 1)) {
            *reg = enabled & ~0x20UL;
            __cpReg[1] = *(u32*)(state + 8);
            if (lbl_803386C4) {
                func_801BF810(&bpContext);
                func_801BF648(&bpContext);
                lbl_803386C4();
                func_801BF810(&bpContext);
                func_801BF648(context);
            }
        }
    }
}

extern GXFifoObj* lbl_803386B0;
extern GXFifoObj* lbl_803386B4;
extern GXBool lbl_803386BC;
extern volatile u32* __piReg;
extern void fn_801E8440(GXBool hi, GXBool lo);
extern void fn_801E8404(u8 hiWatermarkEn, u8 loWatermarkEn);
extern void fn_801E83C8(GXBool enable);
extern void func_801BD650(void);

/* Set the CPU FIFO and update its PI registers under the interrupt lock. */
void GXSetCPUFifo(GXFifoObj* fifo) {
    BOOL interrupts = fn_801C0D3C();
    u32 reg;
    lbl_803386B0 = fifo;
    if (fifo == lbl_803386B4) {
        __piReg[3] = (u32)fifo->base & 0x3FFFFFFF;
        __piReg[4] = (u32)fifo->end & 0x3FFFFFFF;
        reg = (u32)fifo->write_ptr & 0x3FFFFFE0;
        reg &= ~0x04000000;
        __piReg[5] = reg;
        lbl_803386BC = 1;
        fn_801E8440(1, 1);
        fn_801E8404(1, 0);
        fn_801E83C8(1);
    } else {
        if (lbl_803386BC) {
            fn_801E83C8(0);
            lbl_803386BC = 0;
        }
        fn_801E8404(0, 0);
        __piReg[3] = (u32)fifo->base & 0x3FFFFFFF;
        __piReg[4] = (u32)fifo->end & 0x3FFFFFFF;
        reg = (u32)fifo->write_ptr & 0x3FFFFFE0;
        reg &= ~0x04000000;
        __piReg[5] = reg;
    }
    func_801BD650();
    fn_801C0D64(interrupts);
}

extern void fn_801E83A8(void);
extern void fn_801E8384(void);

/* Program the GP FIFO under the interrupt lock and restore the read/link state. */
void GXSetGPFifo(GXFifoObj* fifo) {
    BOOL interrupts = fn_801C0D3C();
    fn_801E83A8();
    fn_801E8404(0, 0);
    lbl_803386B4 = fifo;
    __cpReg[16] = (u32)fifo->base;
    __cpReg[18] = (u32)fifo->end;
    __cpReg[24] = fifo->rw_dst;
    __cpReg[26] = (u32)fifo->write_ptr;
    __cpReg[28] = (u32)fifo->read_ptr;
    __cpReg[20] = fifo->high_wtrmark;
    __cpReg[22] = fifo->low_wtrmark;
    __cpReg[17] = ((u32)fifo->base & 0x3FFFFFFF) >> 16;
    __cpReg[19] = ((u32)fifo->end & 0x3FFFFFFF) >> 16;
    __cpReg[25] = fifo->rw_dst >> 16;
    __cpReg[27] = ((u32)fifo->write_ptr & 0x3FFFFFFF) >> 16;
    __cpReg[29] = ((u32)fifo->read_ptr & 0x3FFFFFFF) >> 16;
    __cpReg[21] = fifo->high_wtrmark >> 16;
    __cpReg[23] = fifo->low_wtrmark >> 16;
    func_801BD650();
    if (lbl_803386B0 == lbl_803386B4) {
        lbl_803386BC = 1;
        fn_801E8404(1, 0);
        fn_801E83C8(1);
    } else {
        lbl_803386BC = 0;
        fn_801E8404(0, 0);
        fn_801E83C8(0);
    }
    fn_801E8440(1, 1);
    fn_801E8384();
    fn_801C0D64(interrupts);
}

typedef void (*GXBreakPtCallback)(void);
extern GXBreakPtCallback lbl_803386C4;

/* GXSetBreakPtCallback — TWW GXFifo.c, CC0-1.0. */
GXBreakPtCallback fn_801E82F4(GXBreakPtCallback cb) {
    GXBreakPtCallback oldCallback = lbl_803386C4;
    int interrupts = fn_801C0D3C();
    lbl_803386C4 = cb;
    fn_801C0D64(interrupts);
    return oldCallback;
}

typedef struct OSContext OSContext;

typedef struct OSThread OSThread;

typedef signed short SDKInterrupt;

typedef void (*SDKInterruptHandler)(SDKInterrupt interrupt, OSContext* context);

extern SDKInterruptHandler fn_801C0D88(SDKInterrupt interrupt, SDKInterruptHandler handler);

extern u32 fn_801C118C(u32 mask);

extern OSThread* OSGetCurrentThread(void);

extern void fn_801E7E50(SDKInterrupt interrupt, OSContext* context);

extern OSThread* lbl_803386B8;

extern u32 lbl_803386C0;

extern GXFifoObj* lbl_803386B0;

extern GXFifoObj* lbl_803386B4;

/* TWW SDK GXFifo.c __GXFifoInit (CC0-1.0); canonical address names. */
void __GXFifoInit(void) {
    fn_801C0D88(0x11, fn_801E7E50);
    fn_801C118C(0x4000);
    lbl_803386B8 = OSGetCurrentThread();
    lbl_803386C0 = 0;
    lbl_803386B0 = 0;
    lbl_803386B4 = 0;
}

/* gx is an immutable pointer in .sdata2; the pointed-to GX state is mutable. */
extern u8* const gx;
extern volatile u16* __cpReg;

/* __GXFifoReadEnable — TWW GXFifo.c, CC0-1.0. */
void fn_801E8384(void) {
    u8* state = gx;
    *(u32*)(state + 8) = (*(u32*)(state + 8) & ~1UL) | 1UL;
    __cpReg[1] = *(u32*)(state + 8);
}

extern u8* const gx;
extern volatile u16* __cpReg;

/* __GXFifoReadDisable — TWW GXFifo.c, CC0-1.0. */
void fn_801E83A8(void) {
    u8* state = gx;
    *(u32*)(state + 8) &= ~1UL;
    __cpReg[1] = *(u32*)(state + 8);
}

void fn_801E83C8(GXBool enable) {
    u32 value = enable ? 1 : 0;
    u8* state = gx;
    *(u32*)(state + 8) = (*(u32*)(state + 8) & ~0x10UL) | (value << 4);
    __cpReg[1] = *(u32*)(state + 8);
}

/* __GXWriteFifoIntEnable — TWW GXFifo.c, CC0-1.0. */
void fn_801E8404(u8 hiWatermarkEn, u8 loWatermarkEn) {
    u8* state = gx;
    *(u32*)(state + 8) = (*(u32*)(state + 8) & ~4UL) | ((u32)hiWatermarkEn << 2);
    *(u32*)(state + 8) = (*(u32*)(state + 8) & ~8UL) | ((u32)loWatermarkEn << 3);
    __cpReg[1] = *(u32*)(state + 8);
}

void fn_801E8440(GXBool hi, GXBool lo) {
    u8* state = gx;
    *(u32*)(state + 0x10) = (*(u32*)(state + 0x10) & ~1UL) | hi;
    *(u32*)(state + 0x10) = (*(u32*)(state + 0x10) & ~2UL) | (lo << 1);
    __cpReg[2] = *(u32*)(state + 0x10);
}

typedef struct OSThread OSThread;
extern OSThread* lbl_803386B8;
extern OSThread* OSGetCurrentThread(void);

/* Replace the GX owner thread under the interrupt lock; return the old owner. */
void* fn_801E857C(void) {
    BOOL interrupts = fn_801C0D3C();
    OSThread* previous = lbl_803386B8;
    lbl_803386B8 = OSGetCurrentThread();
    fn_801C0D64(interrupts);
    return previous;
}

GXFifoObj* fn_801E85C8(void)
{
    return lbl_803386B0;
}

GXFifoObj* fn_801E85D0(void)
{
    return lbl_803386B4;
}



void fn_801E8730(int attr, int type) {
    switch (attr) {
    case 0:
        *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x1UL) | ((u32)type << 0);
        break;
    case 1:
        *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x2UL) | ((u32)type << 1);
        break;
    case 2:
        *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x4UL) | ((u32)type << 2);
        break;
    case 3:
        *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x8UL) | ((u32)type << 3);
        break;
    case 4:
        *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x10UL) | ((u32)type << 4);
        break;
    case 5:
        *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x20UL) | ((u32)type << 5);
        break;
    case 6:
        *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x40UL) | ((u32)type << 6);
        break;
    case 7:
        *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x80UL) | ((u32)type << 7);
        break;
    case 8:
        *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x100UL) | ((u32)type << 8);
        break;
    case 9:
        *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x600UL) | ((u32)type << 9);
        break;
    case 10:
        if (type != 0) {
            gx[0x41C] = 1;
            gx[0x41D] = 0;
            *(int*)(gx + 0x418) = type;
        } else {
            gx[0x41C] = 0;
        }
        break;
    case 25:
        if (type != 0) {
            gx[0x41D] = 1;
            gx[0x41C] = 0;
            *(int*)(gx + 0x418) = type;
        } else {
            gx[0x41D] = 0;
        }
        break;
    case 11:
        *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x6000UL) | ((u32)type << 13);
        break;
    case 12:
        *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x18000UL) | ((u32)type << 15);
        break;
    case 13:
        *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0x3UL) | ((u32)type << 0);
        break;
    case 14:
        *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0xCUL) | ((u32)type << 2);
        break;
    case 15:
        *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0x30UL) | ((u32)type << 4);
        break;
    case 16:
        *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0xC0UL) | ((u32)type << 6);
        break;
    case 17:
        *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0x300UL) | ((u32)type << 8);
        break;
    case 18:
        *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0xC00UL) | ((u32)type << 10);
        break;
    case 19:
        *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0x3000UL) | ((u32)type << 12);
        break;
    case 20:
        *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0xC000UL) | ((u32)type << 14);
        break;
    }
    if (gx[0x41C] || gx[0x41D]) {
        *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x1800UL) | (*(u32*)(gx + 0x418) << 11);
    } else {
        *(u32*)(gx + 0x14) = *(u32*)(gx + 0x14) & ~0x1800UL;
    }
    *(u32*)(gx + 0x4F4) |= 8;
}

typedef struct GXVtxDescList { int attr; int type; } GXVtxDescList;

void fn_801E8A80(GXVtxDescList* list) {
    for (; *(const volatile int*)&list->attr != 255; list++) {
        int attr = list->attr;
        int type = list->type;
        switch (attr) {
        case 0:
            *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x1UL) | (type << 0);
            break;
        case 1:
            *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x2UL) | (type << 1);
            break;
        case 2:
            *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x4UL) | (type << 2);
            break;
        case 3:
            *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x8UL) | (type << 3);
            break;
        case 4:
            *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x10UL) | (type << 4);
            break;
        case 5:
            *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x20UL) | (type << 5);
            break;
        case 6:
            *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x40UL) | (type << 6);
            break;
        case 7:
            *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x80UL) | (type << 7);
            break;
        case 8:
            *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x100UL) | (type << 8);
            break;
        case 9:
            *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x600UL) | (type << 9);
            break;
        case 10:
            if (type != 0) {
                *(u8*)(gx + 0x41c) = 1;
                *(u8*)(gx + 0x41d) = 0;
                *(int*)(gx + 0x418) = type;
            } else {
                *(u8*)(gx + 0x41c) = 0;
            }
            break;
        case 25:
            if (type != 0) {
                *(u8*)(gx + 0x41d) = 1;
                *(u8*)(gx + 0x41c) = 0;
                *(int*)(gx + 0x418) = type;
            } else {
                *(u8*)(gx + 0x41d) = 0;
            }
            break;
        case 11:
            *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x6000UL) | (type << 13);
            break;
        case 12:
            *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x18000UL) | (type << 15);
            break;
        case 13:
            *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0x3UL) | (type << 0);
            break;
        case 14:
            *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0xcUL) | (type << 2);
            break;
        case 15:
            *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0x30UL) | (type << 4);
            break;
        case 16:
            *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0xc0UL) | (type << 6);
            break;
        case 17:
            *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0x300UL) | (type << 8);
            break;
        case 18:
            *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0xc00UL) | (type << 10);
            break;
        case 19:
            *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0x3000UL) | (type << 12);
            break;
        case 20:
            *(u32*)(gx + 0x18) = (*(u32*)(gx + 0x18) & ~0xc000UL) | (type << 14);
            break;
        }
    }
    if (*(u8*)(gx + 0x41c) || *(u8*)(gx + 0x41d)) {
        *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x1800UL) | (*(int*)(gx + 0x418) << 11);
    } else {
        *(u32*)(gx + 0x14) = *(u32*)(gx + 0x14) & ~0x1800UL;
    }
    *(u32*)(gx + 0x4f4) |= 8;
}



/* __GXCalculateVLim, adapted from TWW GXAttr.c (CC0-1.0),
 * revision 8b93b372dc8e841f12ddfb7e0215626f62b05417.
 * The three lookup tables retain their original storage. */
extern unsigned char* const gx;
extern unsigned char lbl_80337F08[4];
extern unsigned char lbl_80337F0C[4];
extern unsigned char lbl_80337F10[8];

void fn_801E8E48(void) {
    unsigned long vlim;
    unsigned long vcdLoReg;
    unsigned long vcdHiReg;
    signed long compCnt;

    if (*(unsigned short*)(gx + 4) == 0) return;
    vcdLoReg = *(unsigned long*)(gx + 0x14);
    vcdHiReg = *(unsigned long*)(gx + 0x18);
    compCnt = *(unsigned long*)(gx + 0x1c);
    compCnt = (compCnt & 0x200) >> 9;
    vlim = vcdLoReg & 1;
    vlim += (vcdLoReg >> 1) & 1;
    vlim += (vcdLoReg >> 2) & 1;
    vlim += (vcdLoReg >> 3) & 1;
    vlim += (vcdLoReg >> 4) & 1;
    vlim += (vcdLoReg >> 5) & 1;
    vlim += (vcdLoReg >> 6) & 1;
    vlim += (vcdLoReg >> 7) & 1;
    vlim += (vcdLoReg >> 8) & 1;
    vlim += lbl_80337F10[(vcdLoReg >> 9) & 3];
    vlim += lbl_80337F10[(vcdLoReg >> 11) & 3] * (compCnt == 1 ? 3 : 1);
    vlim += lbl_80337F08[(vcdLoReg >> 13) & 3];
    vlim += lbl_80337F08[(vcdLoReg >> 15) & 3];
    vlim += lbl_80337F0C[(vcdHiReg >> 0) & 3];
    vlim += lbl_80337F0C[(vcdHiReg >> 2) & 3];
    vlim += lbl_80337F0C[(vcdHiReg >> 4) & 3];
    vlim += lbl_80337F0C[(vcdHiReg >> 6) & 3];
    vlim += lbl_80337F0C[(vcdHiReg >> 8) & 3];
    vlim += lbl_80337F0C[(vcdHiReg >> 10) & 3];
    vlim += lbl_80337F0C[(vcdHiReg >> 12) & 3];
    vlim += lbl_80337F0C[(vcdHiReg >> 14) & 3];
    *(unsigned short*)(gx + 6) = vlim;
}

void fn_801E8F6C(unsigned int attr, unsigned int* type) {
    u32 cpType;
    switch (attr) {
    case 0: cpType = (((*(u32*)(gx + 0x14)) >> (0)) & ((1UL << (1)) - 1)); break;
    case 1: cpType = (((*(u32*)(gx + 0x14)) >> (1)) & ((1UL << (1)) - 1)); break;
    case 2: cpType = (((*(u32*)(gx + 0x14)) >> (2)) & ((1UL << (1)) - 1)); break;
    case 3: cpType = (((*(u32*)(gx + 0x14)) >> (3)) & ((1UL << (1)) - 1)); break;
    case 4: cpType = (((*(u32*)(gx + 0x14)) >> (4)) & ((1UL << (1)) - 1)); break;
    case 5: cpType = (((*(u32*)(gx + 0x14)) >> (5)) & ((1UL << (1)) - 1)); break;
    case 6: cpType = (((*(u32*)(gx + 0x14)) >> (6)) & ((1UL << (1)) - 1)); break;
    case 7: cpType = (((*(u32*)(gx + 0x14)) >> (7)) & ((1UL << (1)) - 1)); break;
    case 8: cpType = (((*(u32*)(gx + 0x14)) >> (8)) & ((1UL << (1)) - 1)); break;
    case 9: cpType = (((*(u32*)(gx + 0x14)) >> (9)) & ((1UL << (2)) - 1)); break;
    case 10: cpType = gx[0x41C] ? (((*(u32*)(gx + 0x14)) >> (11)) & ((1UL << (2)) - 1)) : 0; break;
    case 25: cpType = gx[0x41D] ? (((*(u32*)(gx + 0x14)) >> (11)) & ((1UL << (2)) - 1)) : 0; break;
    case 11: cpType = (((*(u32*)(gx + 0x14)) >> (13)) & ((1UL << (2)) - 1)); break;
    case 12: cpType = (((*(u32*)(gx + 0x14)) >> (15)) & ((1UL << (2)) - 1)); break;
    case 13: cpType = (((*(u32*)(gx + 0x18)) >> (0)) & ((1UL << (2)) - 1)); break;
    case 14: cpType = (((*(u32*)(gx + 0x18)) >> (2)) & ((1UL << (2)) - 1)); break;
    case 15: cpType = (((*(u32*)(gx + 0x18)) >> (4)) & ((1UL << (2)) - 1)); break;
    case 16: cpType = (((*(u32*)(gx + 0x18)) >> (6)) & ((1UL << (2)) - 1)); break;
    case 17: cpType = (((*(u32*)(gx + 0x18)) >> (8)) & ((1UL << (2)) - 1)); break;
    case 18: cpType = (((*(u32*)(gx + 0x18)) >> (10)) & ((1UL << (2)) - 1)); break;
    case 19: cpType = (((*(u32*)(gx + 0x18)) >> (12)) & ((1UL << (2)) - 1)); break;
    case 20: cpType = (((*(u32*)(gx + 0x18)) >> (14)) & ((1UL << (2)) - 1)); break;
    default: cpType = 0; break;
    }
    *type = cpType;
}

/* GXClearVtxDesc — TWW GXAttr.c, CC0-1.0; preserve the canonical symbol. */
void fn_801E9120(void) {
    *(u32*)(gx + 0x14) = 0;
    *(u32*)(gx + 0x14) = (*(u32*)(gx + 0x14) & ~0x600UL) | 0x200UL;
    *(u32*)(gx + 0x18) = 0;
    gx[0x41C] = 0;
    gx[0x41D] = 0;
    *(u32*)(gx + 0x4F4) |= 8;
}

void fn_801E9158(int format, int attr, int count, int type, u8 frac) {
    u8* base = gx + format * 4;
    u32* vA = (u32*)(base + 0x1C);
    u32* vB = (u32*)(base + 0x3C);
    u32* vC = (u32*)(base + 0x5C);

    switch (attr) {
    case 9:
        *vA = (*vA & ~0x00000001UL) | count;
        *vA = (*vA & ~0x0000000EUL) | (type << 1);
        *vA = (*vA & ~0x000001F0UL) | (frac << 4);
        break;
    case 10:
    case 25:
        *vA = (*vA & ~0x00001C00UL) | (type << 10);
        if (count == 2) {
        *vA = (*vA & ~0x00000200UL) | (1 << 9);
        *vA = (*vA & ~0x80000000UL) | (1UL << 31);
        } else {
        *vA = (*vA & ~0x00000200UL) | (count << 9);
        *vA = (*vA & ~0x80000000UL) | (0 << 31);
        }
        break;
    case 11:
        *vA = (*vA & ~0x00002000UL) | (count << 13);
        *vA = (*vA & ~0x0001C000UL) | (type << 14);
        break;
    case 12:
        *vA = (*vA & ~0x00020000UL) | (count << 17);
        *vA = (*vA & ~0x001C0000UL) | (type << 18);
        break;
    case 13:
        *vA = (*vA & ~0x00200000UL) | (count << 21);
        *vA = (*vA & ~0x01C00000UL) | (type << 22);
        *vA = (*vA & ~0x3E000000UL) | (frac << 25);
        break;
    case 14:
        *vB = (*vB & ~0x00000001UL) | count;
        *vB = (*vB & ~0x0000000EUL) | (type << 1);
        *vB = (*vB & ~0x000001F0UL) | (frac << 4);
        break;
    case 15:
        *vB = (*vB & ~0x00000200UL) | (count << 9);
        *vB = (*vB & ~0x00001C00UL) | (type << 10);
        *vB = (*vB & ~0x0003E000UL) | (frac << 13);
        break;
    case 16:
        *vB = (*vB & ~0x00040000UL) | (count << 18);
        *vB = (*vB & ~0x00380000UL) | (type << 19);
        *vB = (*vB & ~0x07C00000UL) | (frac << 22);
        break;
    case 17:
        *vB = (*vB & ~0x08000000UL) | (count << 27);
        *vB = (*vB & ~0x70000000UL) | (type << 28);
        *vC = (*vC & ~0x0000001FUL) | frac;
        break;
    case 18:
        *vC = (*vC & ~0x00000020UL) | (count << 5);
        *vC = (*vC & ~0x000001C0UL) | (type << 6);
        *vC = (*vC & ~0x00003E00UL) | (frac << 9);
        break;
    case 19:
        *vC = (*vC & ~0x00004000UL) | (count << 14);
        *vC = (*vC & ~0x00038000UL) | (type << 15);
        *vC = (*vC & ~0x007C0000UL) | (frac << 18);
        break;
    case 20:
        *vC = (*vC & ~0x00800000UL) | (count << 23);
        *vC = (*vC & ~0x07000000UL) | (type << 24);
        *vC = (*vC & ~0xF8000000UL) | (frac << 27);
        break;
    }

    *(u32*)(gx + 0x4F4) |= 0x10;
    gx[0x4F3] |= (u8)(1 << (u8)format);
}

void fn_801E94B0(int format, const GXVtxAttrFmtList* list) {
    int compCnt;
    int compType;
    u8 shift;
    u32* vatA;
    u32* vatB;
    u32* vatC;
    int attr;
    vatA = (u32*)(gx + 0x1c + format * 4);
    vatB = (u32*)(gx + 0x3c + format * 4);
    vatC = (u32*)(gx + 0x5c + format * 4);
    for (; *(const volatile int*)&list->attr != 255; list++) {
        attr = list->attr;
        shift = list->frac;
        compType = list->type;
        compCnt = list->cnt;
        switch (attr) {
        case 9:
            *vatA = (*vatA & ~0x00000001UL) | ((u32)compCnt << 0);
            *vatA = (*vatA & ~0x0000000EUL) | ((u32)compType << 1);
            *vatA = (*vatA & ~0x000001F0UL) | ((u32)shift << 4);
            break;
        case 10:
        case 25:
            *vatA = (*vatA & ~0x00001C00UL) | ((u32)compType << 10);
            if (compCnt == 2) {
                *vatA = (*vatA & ~0x00000200UL) | ((u32)1 << 9);
                *vatA = (*vatA & ~0x80000000UL) | ((u32)1 << 31);
            } else {
                *vatA = (*vatA & ~0x00000200UL) | ((u32)compCnt << 9);
                *vatA = (*vatA & ~0x80000000UL) | ((u32)0 << 31);
            }
            break;
        case 11:
            *vatA = (*vatA & ~0x00002000UL) | ((u32)compCnt << 13);
            *vatA = (*vatA & ~0x0001C000UL) | ((u32)compType << 14);
            break;
        case 12:
            *vatA = (*vatA & ~0x00020000UL) | ((u32)compCnt << 17);
            *vatA = (*vatA & ~0x001C0000UL) | ((u32)compType << 18);
            break;
        case 13:
            *vatA = (*vatA & ~0x00200000UL) | ((u32)compCnt << 21);
            *vatA = (*vatA & ~0x01C00000UL) | ((u32)compType << 22);
            *vatA = (*vatA & ~0x3E000000UL) | ((u32)shift << 25);
            break;
        case 14:
            *vatB = (*vatB & ~0x00000001UL) | ((u32)compCnt << 0);
            *vatB = (*vatB & ~0x0000000EUL) | ((u32)compType << 1);
            *vatB = (*vatB & ~0x000001F0UL) | ((u32)shift << 4);
            break;
        case 15:
            *vatB = (*vatB & ~0x00000200UL) | ((u32)compCnt << 9);
            *vatB = (*vatB & ~0x00001C00UL) | ((u32)compType << 10);
            *vatB = (*vatB & ~0x0003E000UL) | ((u32)shift << 13);
            break;
        case 16:
            *vatB = (*vatB & ~0x00040000UL) | ((u32)compCnt << 18);
            *vatB = (*vatB & ~0x00380000UL) | ((u32)compType << 19);
            *vatB = (*vatB & ~0x07C00000UL) | ((u32)shift << 22);
            break;
        case 17:
            *vatB = (*vatB & ~0x08000000UL) | ((u32)compCnt << 27);
            *vatB = (*vatB & ~0x70000000UL) | ((u32)compType << 28);
            *vatC = (*vatC & ~0x0000001FUL) | ((u32)shift << 0);
            break;
        case 18:
            *vatC = (*vatC & ~0x00000020UL) | ((u32)compCnt << 5);
            *vatC = (*vatC & ~0x000001C0UL) | ((u32)compType << 6);
            *vatC = (*vatC & ~0x00003E00UL) | ((u32)shift << 9);
            break;
        case 19:
            *vatC = (*vatC & ~0x00004000UL) | ((u32)compCnt << 14);
            *vatC = (*vatC & ~0x00038000UL) | ((u32)compType << 15);
            *vatC = (*vatC & ~0x007C0000UL) | ((u32)shift << 18);
            break;
        case 20:
            *vatC = (*vatC & ~0x00800000UL) | ((u32)compCnt << 23);
            *vatC = (*vatC & ~0x07000000UL) | ((u32)compType << 24);
            *vatC = (*vatC & ~0xF8000000UL) | ((u32)shift << 27);
            break;
        }
    }
    *(u32*)(gx + 0x4f4) |= 0x10;
    gx[0x4f3] |= (u8)(1 << (u8)format);
}



void fn_801E98C4(int fmt, int attr, int* cnt, int* type, u8* frac) {
    u32 *va;
    u32 *vb;
    u32 *vc;
    va = (u32*)(gx + 0x1C + fmt * 4);
    vb = (u32*)(gx + 0x3C + fmt * 4);
    vc = (u32*)(gx + 0x5C + fmt * 4);
    switch (attr) {
    case 9:
        *cnt = (((*va) >> (0)) & ((1UL << (1)) - 1));
        *type = (((*va) >> (1)) & ((1UL << (3)) - 1));
        *frac = (((*va) >> (4)) & ((1UL << (5)) - 1));
        return;
    case 10:
    case 25:
        *cnt = (((*va) >> (9)) & ((1UL << (1)) - 1));
        if (*cnt == 1 && (u8)(*va >> 0x1F) != 0) {
            *cnt = 2;
        }
        *type = (((*va) >> (10)) & ((1UL << (3)) - 1));
        {
            u8 normalFrac;
            switch (*type) {
            case 1: normalFrac = 6; break;
            case 3: normalFrac = 14; break;
            default:
            case 2: normalFrac = 0; break;
            }
            *frac = normalFrac;
        }
        return;
    case 11:
        *cnt = (((*va) >> (13)) & ((1UL << (1)) - 1));
        *type = (((*va) >> (14)) & ((1UL << (3)) - 1));
        *frac = 0;
        return;
    case 12:
        *cnt = (((*va) >> (17)) & ((1UL << (1)) - 1));
        *type = (((*va) >> (18)) & ((1UL << (3)) - 1));
        *frac = 0;
        return;
    case 13:
        *cnt = (((*va) >> (21)) & ((1UL << (1)) - 1));
        *type = (((*va) >> (22)) & ((1UL << (3)) - 1));
        *frac = (u8)(*va >> 0x19U) & 0x1F;
        return;
    case 14:
        *cnt = (((*vb) >> (0)) & ((1UL << (1)) - 1));
        *type = (((*vb) >> (1)) & ((1UL << (3)) - 1));
        *frac = (u8)(*vb >> 4U) & 0x1F;
        return;
    case 15:
        *cnt = (((*vb) >> (9)) & ((1UL << (1)) - 1));
        *type = (((*vb) >> (10)) & ((1UL << (3)) - 1));
        *frac = (u8)(*vb >> 0xDU) & 0x1F;
        return;
    case 16:
        *cnt = (((*vb) >> (18)) & ((1UL << (1)) - 1));
        *type = (((*vb) >> (19)) & ((1UL << (3)) - 1));
        *frac = (u8)(*vb >> 0x16U) & 0x1F;
        return;
    case 17:
        *cnt = (((*vb) >> (27)) & ((1UL << (1)) - 1));
        *type = (((*vb) >> (28)) & ((1UL << (3)) - 1));
        *frac = (((*vc) >> (0)) & ((1UL << (5)) - 1));
        return;
    case 18:
        *cnt = (((*vc) >> (5)) & ((1UL << (1)) - 1));
        *type = (((*vc) >> (6)) & ((1UL << (3)) - 1));
        *frac = (u8)(*vc >> 9U) & 0x1F;
        return;
    case 19:
        *cnt = (((*vc) >> (14)) & ((1UL << (1)) - 1));
        *type = (((*vc) >> (15)) & ((1UL << (3)) - 1));
        *frac = (u8)(*vc >> 0x12) & 0x1F;
        return;
    case 20:
        *cnt = (((*vc) >> (23)) & ((1UL << (1)) - 1));
        *type = (((*vc) >> (24)) & ((1UL << (3)) - 1));
        *frac = (int)(*vc >> 0x1BU);
        return;
    default:
        *cnt = 1;
        *type = 0;
        *frac = 0;
        return;
    }
}

void fn_801E9B44(int attr, void* base_ptr, u8 stride) {
    int cpAttr;
    u32 phyAddr;

    if (attr == 25) {
        attr = 10;
    }
    cpAttr = attr - 9;
    phyAddr = (u32)base_ptr & 0x3FFFFFFF;
    GXFIFO.u8 = 8;
    GXFIFO.u8 = cpAttr | 0xA0;
    GXFIFO.u32 = phyAddr;
    {
        long regAddr = cpAttr - 12;
        if (regAddr >= 0 && regAddr < 4) {
            ((u32*)(gx + 0x88))[regAddr] = phyAddr;
        }
    }
    GXFIFO.u8 = 8;
    GXFIFO.u8 = cpAttr | 0xB0;
    GXFIFO.u32 = stride;
    {
        long regAddr = cpAttr - 12;
        if (regAddr >= 0 && regAddr < 4) {
            ((u32*)(gx + 0x98))[regAddr] = stride;
        }
    }
}

extern void fn_801EE428(int index);

void fn_801E9BE0(int dst_coord, int func, int src_param, u32 mtx, GXBool normalize, u32 pt_texmtx) {
    u32 reg = 0;
    u32 row;
    u32 form;
    int mtxIdAttr;

    form = 0;
    row = 5;
    switch (src_param) {
    case 0: row = 0; form = 1; break;
    case 1: row = 1; form = 1; break;
    case 2: row = 3; form = 1; break;
    case 3: row = 4; form = 1; break;
    case 19: row = 2; break;
    case 20: row = 2; break;
    case 4: row = 5; break;
    case 5: row = 6; break;
    case 6: row = 7; break;
    case 7: row = 8; break;
    case 8: row = 9; break;
    case 9: row = 10; break;
    case 10: row = 11; break;
    case 11: row = 12; break;
    case 12: break;
    case 13: break;
    case 14: break;
    case 15: break;
    case 16: break;
    case 17: break;
    case 18: break;
    default: break;
    }
    switch (func) {
    case 1:
        reg = 0;
        reg = (reg & ~(1UL << 2)) | (form << 2);
        reg = (reg & ~(7UL << 4)) | (0 << 4);
        reg = (reg & ~(31UL << 7)) | (row << 7);
        break;
    case 0:
        reg = 2;
        reg = (reg & ~(1UL << 2)) | (form << 2);
        reg = (reg & ~(7UL << 4)) | (0 << 4);
        reg = (reg & ~(31UL << 7)) | (row << 7);
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        reg = 0;
        reg = (reg & ~(1UL << 2)) | (form << 2);
        reg = (reg & ~(7UL << 4)) | (1 << 4);
        reg = (reg & ~(31UL << 7)) | (row << 7);
        reg = (reg & ~(7UL << 12)) | ((src_param - 12) << 12);
        reg = (reg & ~(7UL << 15)) | ((func - 2) << 15);
        break;
    case 10:
        reg = 0;
        reg = (reg & ~(1UL << 2)) | (form << 2);
        if (src_param == 19) {
            reg = (reg & ~(7UL << 4)) | (2 << 4);
        } else {
            reg = (reg & ~(7UL << 4)) | (3 << 4);
        }
        reg = (reg & ~(31UL << 7)) | (2 << 7);
        break;
    default: break;
    }
    GXFIFO.u8 = 0x10;
    GXFIFO.u32 = 0x1000 + (dst_coord + 0x40);
    GXFIFO.u32 = reg;
    reg = 0;
    reg = (reg & ~63UL) | (pt_texmtx - 64);
    reg = (reg & ~(1UL << 8)) | (normalize << 8);
    GXFIFO.u8 = 0x10;
    GXFIFO.u32 = 0x1000 + (dst_coord + 0x50);
    GXFIFO.u32 = reg;
    switch (dst_coord) {
    case 0: *(u32*)(gx + 0x80) = (*(u32*)(gx + 0x80) & ~(63UL << 6)) | (mtx << 6); break;
    case 1: *(u32*)(gx + 0x80) = (*(u32*)(gx + 0x80) & ~(63UL << 12)) | (mtx << 12); break;
    case 2: *(u32*)(gx + 0x80) = (*(u32*)(gx + 0x80) & ~(63UL << 18)) | (mtx << 18); break;
    case 3: *(u32*)(gx + 0x80) = (*(u32*)(gx + 0x80) & ~(63UL << 24)) | (mtx << 24); break;
    case 4: *(u32*)(gx + 0x84) = (*(u32*)(gx + 0x84) & ~(63UL << 0)) | (mtx << 0); break;
    case 5: *(u32*)(gx + 0x84) = (*(u32*)(gx + 0x84) & ~(63UL << 6)) | (mtx << 6); break;
    case 6: *(u32*)(gx + 0x84) = (*(u32*)(gx + 0x84) & ~(63UL << 12)) | (mtx << 12); break;
    default: *(u32*)(gx + 0x84) = (*(u32*)(gx + 0x84) & ~(63UL << 18)) | (mtx << 18); break;
    }
    mtxIdAttr = dst_coord + 1;
    fn_801EE428(mtxIdAttr);
}

void fn_801E9EB0(int count) {
    u32 value = count & 0xFF;
    u8* state = gx;
    *(u32*)(state + 0x204) = (*(u32*)(state + 0x204) & ~0xFUL) | value;
    GXFIFO.u8 = 0x10;
    GXFIFO.u32 = 0x103F;
    GXFIFO.u32 = value;
    *(u32*)(state + 0x4F4) |= 4;
}

void GXSetMisc(int token, u32 value)
{
    switch (token) {
    case 0: break;
    case 1:
        *(u16*)(gx + 4) = value;
        *(u16*)gx = !*(u16*)(gx + 4);
        *(u16*)(gx + 2) = 1;
        if (*(u16*)(gx + 4))
            *(u32*)(gx + 0x4F4) |= 8;
        break;
    case 2: gx[0x4F1] = value != 0; break;
    case 3: gx[0x4F2] = value != 0; break;
    }
}

extern void fn_801EA6B4(void);
extern void func_801BD650(void);

void fn_801E9F84(void) {
    if (*(u32*)(gx + 0x4F4) != 0) {
        fn_801EA6B4();
    }
    GXFIFO.u32 = 0;
    GXFIFO.u32 = 0;
    GXFIFO.u32 = 0;
    GXFIFO.u32 = 0;
    GXFIFO.u32 = 0;
    GXFIFO.u32 = 0;
    GXFIFO.u32 = 0;
    GXFIFO.u32 = 0;
    func_801BD650();
}











extern volatile u16* __peReg;

void fn_801EA374(GXAlphaReadMode mode) {
    u32 val = mode;
    val = (val & ~4u) | 4u;
    __peReg[4] = val;
}

extern volatile unsigned short* __peReg;

void fn_801EA388(GXBool dither)
{
    __peReg[1] = (__peReg[1] & ~0x10) | (dither << 4);
}



void fn_801EA42C(GXBool enable) {
    extern volatile u16* __peReg;
    __peReg[1] = (__peReg[1] & ~8) | (enable << 3);
}

extern volatile u16* __peReg;

void fn_801EA448(GXBool enable, u8 alpha) {
    u16 reg = 0;
    reg = (reg & ~0xFF) | alpha;
    reg = (reg & ~0x100) | (enable << 8);
    __peReg[2] = reg;
}

extern volatile u16* __peReg;

/* GXPokeDither: update the PE poke blend-mode dither bit. */
void fn_801EA45C(GXBool dither) {
    u32 reg = __peReg[1];
    reg = (reg & ~4u) | ((u32)dither << 2);
    __peReg[1] = (u16)reg;
}

/* GXPokeZMode: construct the PE poke Z-mode register. */
void fn_801EA478(GXBool compare_enable, int func, GXBool update_enable)
{
    u32 reg = compare_enable;
    reg = (reg & ~0xEu) | ((u32)func << 1);
    reg = (reg & ~0x10u) | ((u32)update_enable << 4);
    __peReg[0] = (u16)reg;
}

/* GXSetDrawSyncCallback: TWW GXMisc.c, revision
 * 8b93b372dc8e841f12ddfb7e0215626f62b05417 (CC0-1.0).
 */
typedef void (*GXDrawSyncCallback)(u16 token);
extern GXDrawSyncCallback lbl_803386D0;

GXDrawSyncCallback fn_801EA4A0(GXDrawSyncCallback callback)
{
    GXDrawSyncCallback previous = lbl_803386D0;
    BOOL enabled = fn_801C0D3C();
    lbl_803386D0 = callback;
    fn_801C0D64(enabled);
    return previous;
}



typedef void (*GXDrawDoneCallback)(void);
extern GXDrawDoneCallback lbl_803386D4;

/* GXSetDrawDoneCallback: exchange the draw-done callback with interrupts disabled. */
GXDrawDoneCallback fn_801EA56C(GXDrawDoneCallback callback)
{
    GXDrawDoneCallback previous = lbl_803386D4;
    BOOL enabled = fn_801C0D3C();
    lbl_803386D4 = callback;
    fn_801C0D64(enabled);
    return previous;
}



/* Initialize the PE interrupt handlers, wait queue, and control bits. */
typedef struct OSThreadQueue {
    OSThread* head;
    OSThread* tail;
} OSThreadQueue;
extern OSThreadQueue lbl_803386DC;
extern void OSInitThreadQueue(OSThreadQueue* queue);
extern void fn_801EA4E4(SDKInterrupt interrupt, OSContext* context);
extern void fn_801EA5B0(SDKInterrupt interrupt, OSContext* context);

void __GXPEInit(void)
{
    u32 reg;
    fn_801C0D88(0x12, fn_801EA4E4);
    fn_801C0D88(0x13, fn_801EA5B0);
    OSInitThreadQueue(&lbl_803386DC);
    fn_801C118C(0x2000);
    fn_801C118C(0x1000);
    reg = __peReg[5];
    reg = (reg & ~4u) | 4u;
    reg = (reg & ~8u) | 8u;
    reg = (reg & ~1u) | 1u;
    reg = (reg & ~2u) | 2u;
    __peReg[5] = (u16)reg;
}



void fn_801EA754(int primitive, int vtxfmt, u16 count) {
    extern void fn_801EC5C0(void);
    extern void fn_801ECEDC(void);
    extern void fn_801EAA40(void);
    extern void fn_801E8DF4(void);
    extern void fn_801E9828(void);
    extern void fn_801E8E48(void);
    extern void fn_801EA844(void);

    if (*(u32*)(gx + 0x4f4) != 0) {
        if (*(u32*)(gx + 0x4f4) & 1) fn_801EC5C0();
        if (*(u32*)(gx + 0x4f4) & 2) fn_801ECEDC();
        if (*(u32*)(gx + 0x4f4) & 4) fn_801EAA40();
        if (*(u32*)(gx + 0x4f4) & 8) fn_801E8DF4();
        if (*(u32*)(gx + 0x4f4) & 0x10) fn_801E9828();
        if (*(u32*)(gx + 0x4f4) & 0x18) fn_801E8E48();
        *(u32*)(gx + 0x4f4) = 0;
    }
    if (*(u32*)gx == 0) fn_801EA844();
    *(volatile u8*)0xCC008000 = vtxfmt | primitive;
    *(volatile u16*)0xCC008000 = count;
}







/* GXEnableTexOffsets — TWW GXGeometry.c, CC0-1.0; preserve the canonical symbol. */
extern volatile PPCWGPipe fn_801EA95C_fifo : 0xCC008000;

void fn_801EA95C(int coord, GXBool line, GXBool point)
{
    typedef struct {
        u16 vNumNot;
        u16 bpSentNot;
        u8 pad[0xB4];
        u32 suTs0[8];
    } TexOffsetState;
    u8* state = gx;
    TexOffsetState* data = (TexOffsetState*)state;
    data->suTs0[coord] = (data->suTs0[coord] & ~0x40000) | ((int)line << 18);
    data = (TexOffsetState*)state;
    data->suTs0[coord] = (data->suTs0[coord] & ~0x80000) | ((int)point << 19);
    data = (TexOffsetState*)state;
    fn_801EA95C_fifo.u8 = 0x61;
    fn_801EA95C_fifo.u32 = data->suTs0[coord];
    data->bpSentNot = 0;
}

void fn_801EA9B8(int mode)
{
    u8* state;
    switch (mode) {
    case 1:
        mode = 2;
        break;
    case 2:
        mode = 1;
        break;
    }
    state = gx;
    *(u32*)(state + 0x204) = (*(u32*)(state + 0x204) & ~0xC000UL) | ((u32)mode << 14);
    *(u32*)(state + 0x4F4) |= 4;
}

extern volatile PPCWGPipe fn_801EAA04_fifo : 0xCC008000;

/* Update coplanar mode and emit the BP mask followed by the cached mode. */
void fn_801EAA04(GXBool enable)
{
    u8* state = gx;
    *(u32*)(state + 0x204) = (*(u32*)(state + 0x204) & ~0x80000UL) | ((u32)enable << 19);
    fn_801EAA04_fifo.u8 = 0x61;
    fn_801EAA04_fifo.u32 = 0xFE080000;
    fn_801EAA04_fifo.u8 = 0x61;
    fn_801EAA04_fifo.u32 = *(u32*)(state + 0x204);
}



void fn_801EAA64(u16 left, u16 top, u16 width, u16 height)
{
    *(u32*)(gx + 0x1E0) = 0;
    *(u32*)(gx + 0x1E0) = (*(u32*)(gx + 0x1E0) & ~0x3FFUL) | left;
    *(u32*)(gx + 0x1E0) = (*(u32*)(gx + 0x1E0) & ~0xFFC00UL) | (top << 10);
    *(u32*)(gx + 0x1E0) = (*(u32*)(gx + 0x1E0) & 0xFFFFFFUL) | 0x49000000UL;
    *(u32*)(gx + 0x1E4) = 0;
    *(u32*)(gx + 0x1E4) = (*(u32*)(gx + 0x1E4) & ~0x3FFUL) | (width - 1);
    *(u32*)(gx + 0x1E4) = (*(u32*)(gx + 0x1E4) & ~0xFFC00UL) | ((height - 1) << 10);
    *(u32*)(gx + 0x1E4) = (*(u32*)(gx + 0x1E4) & 0xFFFFFFUL) | 0x4A000000UL;
}

/* Cache the texture-copy source rectangle. */
void fn_801EAAF4(u16 left, u16 top, u16 width, u16 height)
{
    *(u32*)(gx + 0x1F0) = 0;
    *(u32*)(gx + 0x1F0) = (*(u32*)(gx + 0x1F0) & ~0x3FFUL) | left;
    *(u32*)(gx + 0x1F0) = (*(u32*)(gx + 0x1F0) & ~0xFFC00UL) | ((u32)top << 10);
    *(u32*)(gx + 0x1F0) = (*(u32*)(gx + 0x1F0) & 0xFFFFFFUL) | 0x49000000UL;
    *(u32*)(gx + 0x1F4) = 0;
    *(u32*)(gx + 0x1F4) = (*(u32*)(gx + 0x1F4) & ~0x3FFUL) | (width - 1);
    *(u32*)(gx + 0x1F4) = (*(u32*)(gx + 0x1F4) & ~0xFFC00UL) | ((u32)(height - 1) << 10);
    *(u32*)(gx + 0x1F4) = (*(u32*)(gx + 0x1F4) & 0xFFFFFFUL) | 0x4A000000UL;
}

/* Display-copy destination: height is unused by the cached stride setup. */
void fn_801EAB84(u16 width, u16 height)
{
    u16 stride = width * 2;
    u8* state = gx;
    u32* reg;
    *(u32*)(state + 0x1E8) = 0;
    reg = (u32*)(state + 0x1E8);
    *reg = (*reg & ~0x3FFUL) | (stride >> 5);
    *reg = (*reg & 0xFFFFFFUL) | 0x4D000000UL;
}

extern void fn_801EBB40(GXTexFmt format, u16 width, u16 height, u32* tileCountX, u32* tileCountY, u32* planeCount);

void fn_801EABC0(u16 width, u16 height, GXTexFmt format, GXBool mipmap)
{
    u32 tileCountX;
    u32 tileCountY;
    u32 planeCount;
    u32 copyFormat = format & 0xF;

    *(u8*)(gx + 0x200) = 0;
    if (format == GX_TF_Z16) {
        copyFormat = 0xB;
    }
    switch (format) {
    case GX_TF_I4:
    case GX_TF_I8:
    case GX_TF_IA4:
    case GX_TF_IA8:
    case GX_CTF_A8:
        *(u32*)(gx + 0x1FC) = (*(u32*)(gx + 0x1FC) & ~0x18000UL) | 0x18000UL;
        break;
    default:
        *(u32*)(gx + 0x1FC) = (*(u32*)(gx + 0x1FC) & ~0x18000UL) | 0x10000UL;
        break;
    }
    *(u8*)(gx + 0x200) = (format & 0x10) == 0x10;
    {
        u32 formatHi = (copyFormat & 8) >> 3;
        *(u32*)(gx + 0x1FC) = (*(u32*)(gx + 0x1FC) & ~8UL) | (formatHi << 3);
    }
    copyFormat &= 7;
    fn_801EBB40(format, width, height, &tileCountX, &tileCountY, &planeCount);
    *(u32*)(gx + 0x1F8) = 0;
    *(u32*)(gx + 0x1F8) = (*(u32*)(gx + 0x1F8) & ~0x3FFUL) | (tileCountX * planeCount);
    *(u32*)(gx + 0x1F8) = (*(u32*)(gx + 0x1F8) & 0xFFFFFFUL) | 0x4D000000UL;
    *(u32*)(gx + 0x1FC) = (*(u32*)(gx + 0x1FC) & ~0x200UL) | ((u32)mipmap << 9);
    *(u32*)(gx + 0x1FC) = (*(u32*)(gx + 0x1FC) & ~0x70UL) | (copyFormat << 4);
}

void fn_801EAD14(u32 mode) {
    u8* state = gx;
    u32* texture = (u32*)(state + 0x1FC);
    *(u32*)(state + 0x1EC) = (*(u32*)(state + 0x1EC) & ~0x3000UL) | (mode << 12);
    *texture = *texture & ~0x3000UL;
}

void fn_801EAD3C(int mode)
{
    GXBool top = ((mode & 1) == 1);
    GXBool bottom = ((mode & 2) == 2);
    *(u32*)(gx + 0x1EC) = (*(u32*)(gx + 0x1EC) & ~1UL) | top;
    *(u32*)(gx + 0x1EC) = (*(u32*)(gx + 0x1EC) & ~2UL) | (bottom << 1);
    *(u32*)(gx + 0x1FC) = (*(u32*)(gx + 0x1FC) & ~1UL) | top;
    *(u32*)(gx + 0x1FC) = (*(u32*)(gx + 0x1FC) & ~2UL) | (bottom << 1);
}



void GXSetCopyClear(GXColor color, u32 clear_z) {
#define GX_COPY_CLEAR_SET(field, pos, size, value)                                                   \
    (field) =                                                                                      \
    (field & ~(((1 << (size)) - 1) << (31 - (pos) - (size) + 1))) |                                \
    ((int)(value) << (31 - (pos) - (size) + 1))
    u32 r6 = 0;
    GX_COPY_CLEAR_SET(r6, 24, 8, color.r);
    GX_COPY_CLEAR_SET(r6, 16, 8, color.a);
    GX_COPY_CLEAR_SET(r6, 0, 8, 0x4f);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = r6;

    r6 = 0;
    GX_COPY_CLEAR_SET(r6, 24, 8, color.b);
    GX_COPY_CLEAR_SET(r6, 16, 8, color.g);
    GX_COPY_CLEAR_SET(r6, 0, 8, 0x50);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = r6;

    r6 = 0;
    GX_COPY_CLEAR_SET(r6, 8, 24, clear_z);
    GX_COPY_CLEAR_SET(r6, 0, 8, 0x51);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = r6;

    ((GXInitState *)gx)->bpSentNot = 0;
#undef GX_COPY_CLEAR_SET
}

/* Copy filter sample positions and vertical weights (GXSetCopyFilter). */


void fn_801EAED4(GXBool aa, const u8 sample_pattern[12][2], GXBool vf, const u8 vfilter[7])
{
    u32 msLoc[4];
    u32 vFilter0, vFilter1;

    if (aa) {
        msLoc[0] = 0;
        msLoc[0] = (msLoc[0] & ~0xFUL) | ((u32)sample_pattern[0][0] << 0);
        msLoc[0] = (msLoc[0] & ~0xF0UL) | ((u32)sample_pattern[0][1] << 4);
        msLoc[0] = (msLoc[0] & ~0xF00UL) | ((u32)sample_pattern[1][0] << 8);
        msLoc[0] = (msLoc[0] & ~0xF000UL) | ((u32)sample_pattern[1][1] << 12);
        msLoc[0] = (msLoc[0] & ~0xF0000UL) | ((u32)sample_pattern[2][0] << 16);
        msLoc[0] = (msLoc[0] & ~0xF00000UL) | ((u32)sample_pattern[2][1] << 20);
        msLoc[0] = (msLoc[0] & 0xFFFFFFUL) | 0x01000000UL;
        msLoc[1] = 0;
        msLoc[1] = (msLoc[1] & ~0xFUL) | ((u32)sample_pattern[3][0] << 0);
        msLoc[1] = (msLoc[1] & ~0xF0UL) | ((u32)sample_pattern[3][1] << 4);
        msLoc[1] = (msLoc[1] & ~0xF00UL) | ((u32)sample_pattern[4][0] << 8);
        msLoc[1] = (msLoc[1] & ~0xF000UL) | ((u32)sample_pattern[4][1] << 12);
        msLoc[1] = (msLoc[1] & ~0xF0000UL) | ((u32)sample_pattern[5][0] << 16);
        msLoc[1] = (msLoc[1] & ~0xF00000UL) | ((u32)sample_pattern[5][1] << 20);
        msLoc[1] = (msLoc[1] & 0xFFFFFFUL) | 0x02000000UL;
        msLoc[2] = 0;
        msLoc[2] = (msLoc[2] & ~0xFUL) | ((u32)sample_pattern[6][0] << 0);
        msLoc[2] = (msLoc[2] & ~0xF0UL) | ((u32)sample_pattern[6][1] << 4);
        msLoc[2] = (msLoc[2] & ~0xF00UL) | ((u32)sample_pattern[7][0] << 8);
        msLoc[2] = (msLoc[2] & ~0xF000UL) | ((u32)sample_pattern[7][1] << 12);
        msLoc[2] = (msLoc[2] & ~0xF0000UL) | ((u32)sample_pattern[8][0] << 16);
        msLoc[2] = (msLoc[2] & ~0xF00000UL) | ((u32)sample_pattern[8][1] << 20);
        msLoc[2] = (msLoc[2] & 0xFFFFFFUL) | 0x03000000UL;
        msLoc[3] = 0;
        msLoc[3] = (msLoc[3] & ~0xFUL) | ((u32)sample_pattern[9][0] << 0);
        msLoc[3] = (msLoc[3] & ~0xF0UL) | ((u32)sample_pattern[9][1] << 4);
        msLoc[3] = (msLoc[3] & ~0xF00UL) | ((u32)sample_pattern[10][0] << 8);
        msLoc[3] = (msLoc[3] & ~0xF000UL) | ((u32)sample_pattern[10][1] << 12);
        msLoc[3] = (msLoc[3] & ~0xF0000UL) | ((u32)sample_pattern[11][0] << 16);
        msLoc[3] = (msLoc[3] & ~0xF00000UL) | ((u32)sample_pattern[11][1] << 20);
        msLoc[3] = (msLoc[3] & 0xFFFFFFUL) | 0x04000000UL;
    } else {
        msLoc[0] = 0x01666666UL;
        msLoc[1] = 0x02666666UL;
        msLoc[2] = 0x03666666UL;
        msLoc[3] = 0x04666666UL;
    }
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = msLoc[0];
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = msLoc[1];
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = msLoc[2];
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = msLoc[3];

    if (vf) {
        vFilter0 = 0x53000000UL;
        vFilter0 = (vFilter0 & ~0x3FUL) | ((u32)vfilter[0] << 0);
        vFilter0 = (vFilter0 & ~0xFC0UL) | ((u32)vfilter[1] << 6);
        vFilter0 = (vFilter0 & ~0x3F000UL) | ((u32)vfilter[2] << 12);
        vFilter0 = (vFilter0 & ~0xFC0000UL) | ((u32)vfilter[3] << 18);
        vFilter1 = 0x54000000UL;
        vFilter1 = (vFilter1 & ~0x3FUL) | ((u32)vfilter[4] << 0);
        vFilter1 = (vFilter1 & ~0xFC0UL) | ((u32)vfilter[5] << 6);
        vFilter1 = (vFilter1 & ~0x3F000UL) | ((u32)vfilter[6] << 12);
    } else {
        vFilter0 = 0x53595000UL;
        vFilter1 = 0x54000015UL;
    }
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = vFilter0;
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = vFilter1;
    *(u16*)(gx + 2) = 0;
}

extern u8* const gx;

void fn_801EB0FC(int mode) {
    u32* control = (u32*)(gx + 0x1EC);
    *control = (*control & ~0x180UL) | ((u32)mode << 7);
}





/* Texture-copy register setup and temporary render-state restoration. */
void fn_801EB274(void* dest, GXBool clear)
{
    u32 reg;
    u32 peControl;
    u32 dstReg;
    GXBool restore;

    if (clear) {
        reg = *(u32*)(gx + 0x1D8);
        reg = (reg & ~1UL) | 1;
        reg = (reg & ~0xEUL) | 0xE;
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = reg;
        reg = *(u32*)(gx + 0x1D0);
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = reg & ~3UL;
    }
    restore = 0;
    peControl = *(u32*)(gx + 0x1DC);
    if (*(u8*)(gx + 0x200) && (peControl & 7) != 3) {
        peControl = (peControl & ~7UL) | 3;
        restore = 1;
    }
    if ((clear || (peControl & 7) == 3) && ((peControl >> 6) & 1) == 1) {
        restore = 1;
        peControl &= ~0x40UL;
    }
    if (restore) {
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = peControl;
    }
    dstReg = (u32)dest & 0x3FFFFFFFUL;
    dstReg >>= 5;
    dstReg = (dstReg & 0xFFFFFFUL) | 0x4B000000UL;
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *(u32*)(gx + 0x1F0);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *(u32*)(gx + 0x1F4);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *(u32*)(gx + 0x1F8);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = dstReg;
    *(u32*)(gx + 0x1FC) = (*(u32*)(gx + 0x1FC) & ~0x800UL) | ((u32)clear << 11);
    *(u32*)(gx + 0x1FC) &= ~0x4000UL;
    *(u32*)(gx + 0x1FC) = (*(u32*)(gx + 0x1FC) & 0xFFFFFFUL) | 0x52000000UL;
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *(u32*)(gx + 0x1FC);
    if (clear) {
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = *(u32*)(gx + 0x1D8);
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = *(u32*)(gx + 0x1D0);
    }
    if (restore) {
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = *(u32*)(gx + 0x1DC);
    }
    *(u16*)(gx + 2) = 0;
}

extern volatile PPCWGPipe fn_801EB3F0_fifo : 0xCC008000;

void fn_801EB3F0(void)
{
    fn_801EB3F0_fifo.u8 = 0x61;
    fn_801EB3F0_fifo.u32 = 0x550003FF;
    fn_801EB3F0_fifo.u8 = 0x61;
    fn_801EB3F0_fifo.u32 = 0x560003FF;
    *(u16*)(gx + 2) = 0;
}

extern f32 func_801B5C1C(f32 angle);

void fn_801EB444(GXLightObj* obj, f32 cutoff, unsigned int fn)
{
    f32 a0, a1, a2;
    f32 cr, d;
    if (cutoff <= 0.0f || cutoff > 90.0f) {
        fn = 0;
    }
    cr = func_801B5C1C((3.1415927f * cutoff) / 180.0f);
    switch (fn) {
    case 1:
        a0 = -1000.0f * cr;
        a1 = 1000.0f;
        a2 = 0.0f;
        break;
    case 2:
        d = 1.0f / (1.0f - cr);
        a0 = -cr * d;
        a1 = d;
        a2 = 0.0f;
        break;
    case 3:
        d = 1.0f / (1.0f - cr);
        a0 = 0.0f;
        a1 = -cr * d;
        a2 = d;
        break;
    case 4:
        d = 1.0f / ((1.0f - cr) * (1.0f - cr));
        a0 = (cr * (cr - 2.0f)) * d;
        a1 = 2.0f * d;
        a2 = -d;
        break;
    case 5:
        d = 1.0f / ((1.0f - cr) * (1.0f - cr));
        a0 = (-4.0f * d) * cr;
        a1 = 4.0f * (1.0f + cr) * d;
        a2 = -4.0f * d;
        break;
    case 6:
        d = 1.0f / ((1.0f - cr) * (1.0f - cr));
        a0 = 1.0f - (2.0f * cr * cr) * d;
        a1 = 4.0f * cr * d;
        a2 = -2.0f * d;
        break;
    case 0:
    default:
        a0 = 1.0f;
        a1 = 0.0f;
        a2 = a1;
        break;
    }
    obj->a0 = a0;
    obj->a1 = a1;
    obj->a2 = a2;
}

void fn_801EB688(int channel, GXColor color)
{
    struct ChannelState { u16 first; u16 bpSent; u8 pad[0xa4]; u32 ambient[2]; };
    u32 reg;
    u32 index;
    switch (channel) {
    case 0:
        reg = *(u32*)(gx + 0xA8);
        reg = (reg & 0xFF) | ((*(u32*)&color >> 8) << 8);
        index = 0;
        break;
    case 1:
        reg = *(u32*)(gx + 0xAC);
        reg = (reg & 0xFF) | ((*(u32*)&color >> 8) << 8);
        index = 1;
        break;
    case 2:
        reg = *(u32*)(gx + 0xA8);
        reg = (reg & 0xFFFFFF00UL) | color.a;
        index = 0;
        break;
    case 3:
        reg = *(u32*)(gx + 0xAC);
        reg = (reg & 0xFFFFFF00UL) | color.a;
        index = 1;
        break;
    case 4:
        reg = *(u32*)&color;
        index = 0;
        break;
    case 5:
        reg = *(u32*)&color;
        index = 1;
        break;
    default:
        return;
    }
    fn_801EB3F0_fifo.u8 = 0x10;
    fn_801EB3F0_fifo.u32 = 0x100A + index;
    fn_801EB3F0_fifo.u32 = reg;
    *(u16*)(gx + 2) = 1;
    {
        struct ChannelState* state = (struct ChannelState*)gx;
        state->ambient[index] = reg;
    }
}

extern volatile PPCWGPipe fn_801EB77C_fifo : 0xCC008000;

typedef struct GXChanState { u16 first; u16 sent; u8 pad[0xAC]; u32 material[2]; } GXChanState;

/* Material channel color update, reconstructed from the original assembly. */
void fn_801EB77C(int channel, GXColor color)
{
    u32 reg;
    u32 index;
    switch (channel) {
    case 0:
        reg = *(u32*)(gx + 0xB0);
        reg = (reg & 0xFF) | ((*(u32*)&color >> 8) << 8);
        index = 0;
        break;
    case 1:
        reg = *(u32*)(gx + 0xB4);
        reg = (reg & 0xFF) | ((*(u32*)&color >> 8) << 8);
        index = 1;
        break;
    case 2:
        reg = *(u32*)(gx + 0xB0);
        reg = (reg & 0xFFFFFF00UL) | color.a;
        index = 0;
        break;
    case 3:
        reg = *(u32*)(gx + 0xB4);
        reg = (reg & 0xFFFFFF00UL) | color.a;
        index = 1;
        break;
    case 4:
        reg = *(u32*)&color;
        index = 0;
        break;
    case 5:
        reg = *(u32*)&color;
        index = 1;
        break;
    default:
        return;
    }
    fn_801EB77C_fifo.u8 = 0x10;
    fn_801EB77C_fifo.u32 = 0x100C + index;
    fn_801EB77C_fifo.u32 = reg;
    *(u16*)(gx + 2) = 1;
    {
        GXChanState* state = (GXChanState*)gx;
        state->material[index] = reg;
    }
}

extern volatile PPCWGPipe fn_801EB870_fifo : 0xCC008000;

void fn_801EB870(u8 numChans)
{
    u8* state = gx;
    *(u32*)(state + 0x204) = (*(u32*)(state + 0x204) & ~0x70UL) | ((u32)numChans << 4);
    fn_801EB870_fifo.u8 = 0x10;
    fn_801EB870_fifo.u32 = 0x1009;
    fn_801EB870_fifo.u32 = numChans;
    *(u32*)(state + 0x4F4) |= 4;
}

extern volatile PPCWGPipe fn_801EB8B4_fifo : 0xCC008000;

/* GXSetChanCtrl — Wind Waker SDK GXLight.c, CC0-1.0. */
void fn_801EB8B4(int channel, u8 doEnable, int ambSrc, int matSrc,
                 unsigned int mask, int diffFunc, int attnFunc)
{
    const u32 colorID = (u32)channel & 3;
    u32 reg = 0;
    reg = (reg & ~2UL) | ((u32)doEnable << 1);
    reg = (reg & ~1UL) | (u32)matSrc;
    reg = (reg & ~0x40UL) | ((u32)ambSrc << 6);
    reg = (reg & ~0x180UL) | ((u32)(attnFunc == 0 ? 0 : diffFunc) << 7);
    reg = (reg & ~0x200UL) | ((u32)(attnFunc != 2) << 9);
    reg = (reg & ~0x400UL) | ((u32)(attnFunc != 0) << 10);
    reg = (reg & ~0x3CUL) | ((mask & 0xF) << 2);
    reg = (reg & ~0x7800UL) | ((mask & 0xF0) << 7);

    fn_801EB8B4_fifo.u8 = 0x10;
    fn_801EB8B4_fifo.u32 = 0x100E + colorID;
    fn_801EB8B4_fifo.u32 = reg;
    if (channel == 4) {
        fn_801EB8B4_fifo.u8 = 0x10;
        fn_801EB8B4_fifo.u32 = 0x1010;
        fn_801EB8B4_fifo.u32 = reg;
    } else if (channel == 5) {
        fn_801EB8B4_fifo.u8 = 0x10;
        fn_801EB8B4_fifo.u32 = 0x1011;
        fn_801EB8B4_fifo.u32 = reg;
    }
    *(u16*)(gx + 2) = 1;
}

void fn_801EB980(GXTexFmt format, u32* widthShift, u32* heightShift) {
    switch (format) {
    case 0x0:
    case 0x8:
    case 0xE:
    case 0x20:
    case 0x30:
        *widthShift = 3;
        *heightShift = 3;
        break;
    case 0x1:
    case 0x2:
    case 0x9:
    case 0x11:
    case 0x22:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x39:
    case 0x3A:
        *widthShift = 3;
        *heightShift = 2;
        break;
    case 0x3:
    case 0x4:
    case 0x5:
    case 0x6:
    case 0xA:
    case 0x13:
    case 0x16:
    case 0x23:
    case 0x2B:
    case 0x2C:
    case 0x3C:
        *widthShift = 2;
        *heightShift = 2;
        break;
    default:
        *widthShift = *heightShift = 0;
        break;
    }
}

u32 fn_801EB9E4(u16 width, u16 height, u32 format, GXBool mipmap, u8 max_lod) {
    u32 widthTiles, heightTiles, tileSize, bufferSize, numX, numY, i;

    switch (format) {
    case 0x0:
    case 0x8:
    case 0xe:
    case 0x20:
    case 0x30:
        widthTiles = 3;
        heightTiles = 3;
        break;

    case 0x1:
    case 0x2:
    case 0x9:
    case 0x11:
    case 0x22:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x39:
    case 0x3a:
        widthTiles = 3;
        heightTiles = 2;
        break;

    case 0x3:
    case 0x4:
    case 0x5:
    case 0x6:
    case 0xa:
    case 0x13:
    case 0x16:
    case 0x23:
    case 0x2b:
    case 44:
    case 0x3c:
        widthTiles = 2;
        heightTiles = 2;
        break;

    default:
        heightTiles = 0;
        widthTiles = 0;
        break;
    }

    if (format == GX_TF_RGBA8 || format == GX_TF_Z24X8) {
        tileSize = 0x40;
    } else {
        tileSize = 0x20;
    }

    if (mipmap == 1) {
        bufferSize = 0;

        for (i = 0; i < max_lod; i++) {
            numX = (((width) + (1 << (widthTiles)) - 1) >> (widthTiles));
            numY = (((height) + (1 << (heightTiles)) - 1) >> (heightTiles));

            bufferSize += numX * numY * tileSize;
            if (width == 1 && height == 1) {
                break;
            }

            width = (width > 1) ? (width >> 1) : 1;
            height = (height > 1) ? (height >> 1) : 1;
        }

    } else {
        numX = (((width) + (1 << (widthTiles)) - 1) >> (widthTiles));
        numY = (((height) + (1 << (heightTiles)) - 1) >> (heightTiles));
        bufferSize = numX * numY * tileSize;
    }

    return bufferSize;
}

void fn_801EBB40(GXTexFmt format, u16 width, u16 height, u32* a, u32* b, u32* c)
{
    u32 widthTiles, heightTiles;

    switch (format) {
    case 0: case 8: case 14: case 32: case 48:
        widthTiles = 3;
        heightTiles = 3;
        break;
    case 1: case 2: case 9: case 17: case 34: case 39:
    case 40: case 41: case 42: case 57: case 58:
        widthTiles = 3;
        heightTiles = 2;
        break;
    case 3: case 4: case 5: case 6: case 10: case 19:
    case 22: case 35: case 43: case 44: case 60:
        widthTiles = 2;
        heightTiles = 2;
        break;
    default:
        heightTiles = 0;
        widthTiles = 0;
        break;
    }

    if (width <= 0) {
        width = 1;
    }
    if (height <= 0) {
        height = 1;
    }

    *a = (width + (1 << widthTiles) - 1) >> widthTiles;
    *b = (height + (1 << heightTiles) - 1) >> heightTiles;
    *c = (format == GX_TF_RGBA8 || format == GX_TF_Z24X8) ? 2 : 1;
}

extern void* memset_like(void*, int, u32);

void fn_801EBC08(GXTexObj* obj, void* imagePtr, u16 width, u16 height, GXTexFmt format,
                  GXTexWrapMode sWrap, GXTexWrapMode tWrap, GXBool useMIPmap) {
    u32 imageBase;
    u16 a, b;
    GXTexObj* internal = (GXTexObj*)obj;
    memset_like(internal, 0, sizeof(*internal));
    internal->texture_filter = (internal->texture_filter & ~0x00000003UL) | ((u32)(sWrap) << 0);
    internal->texture_filter = (internal->texture_filter & ~0x0000000cUL) | ((u32)(tWrap) << 2);
    internal->texture_filter = (internal->texture_filter & ~0x00000010UL) | ((u32)(1) << 4);
    if (useMIPmap) {
        u32 maxDimSize;
        internal->texture_flags |= 1;
        if (format == 8 || format == 9 || format == 10) {
            internal->texture_filter = (internal->texture_filter & ~0x000000e0UL) | ((u32)(5) << 5);
        } else {
            internal->texture_filter = (internal->texture_filter & ~0x000000e0UL) | ((u32)(6) << 5);
        }
        maxDimSize = width > height ? 31 - __cntlzw(width) : 31 - __cntlzw(height);
        internal->texture_lod = (internal->texture_lod & ~0x0000ff00UL) | ((u32)((u8)((maxDimSize) * 16.f)) << 8);
    } else {
        internal->texture_filter = (internal->texture_filter & ~0x000000e0UL) | ((u32)(4) << 5);
    }
    internal->texture_format = format;
    internal->texture_size = (internal->texture_size & ~0x000003ffUL) | ((u32)(width - 1) << 0);
    internal->texture_size = (internal->texture_size & ~0x000ffc00UL) | ((u32)(height - 1) << 10);
    internal->texture_size = (internal->texture_size & ~0x00f00000UL) | ((u32)(format & 0xf) << 20);
    imageBase = ((u32)imagePtr & 0x3fffffffU) >> 5;
    internal->texture_address = (internal->texture_address & ~0x001fffffUL) | ((u32)(imageBase) << 0);
    switch (format & 0xf) {
    case 0:
    case 8:
        internal->texture_tile_type = 1;
        a = 3;
        b = 3;
        break;
    case 1:
    case 2:
    case 9:
        internal->texture_tile_type = 2;
        a = 3;
        b = 2;
        break;
    case 3:
    case 4:
    case 5:
    case 10:
        internal->texture_tile_type = 2;
        a = 2;
        b = 2;
        break;
    case 6:
        internal->texture_tile_type = 3;
        a = 2;
        b = 2;
        break;
    case 0xe:
        internal->texture_tile_type = 0;
        a = 3;
        b = 3;
        break;
    default:
        internal->texture_tile_type = 2;
        a = 2;
        b = 2;
        break;
    }
    internal->texture_time_count = ((((width) + (1 << (a)) - 1) >> (a)) * (((height) + (1 << (b)) - 1) >> (b))) & 0x7fff;
    internal->texture_flags |= 2;
}

extern u8 lbl_80337F50[6];

void fn_801EBEC4(void* obj, unsigned int minFilter, unsigned int maxFilter, f32 minLOD,
                     f32 maxLOD, f32 lodBias, GXBool doBiasClamp, GXBool doEdgeLOD,
                     int maxAniso) {
    GXTexObj* internal = (GXTexObj*)obj;
    u8 reg1, reg2;
    if (lodBias < -4.0f) {
        lodBias = -4.0f;
    } else if (lodBias >= 4.0f) {
        lodBias = 3.99f;
    }
    ((internal->texture_filter) = ((internal->texture_filter) & ~(((1UL << ((22)-(15)+1))-1) << (31-(22)))) | ((u32)((u8)(lodBias * 32.0f)) << (31-(22))));
    ((internal->texture_filter) = ((internal->texture_filter) & ~(((1UL << ((27)-(27)+1))-1) << (31-(27)))) | ((u32)((int)maxFilter == 1 ? 1 : 0) << (31-(27))));
    ((internal->texture_filter) = ((internal->texture_filter) & ~(((1UL << ((26)-(24)+1))-1) << (31-(26)))) | ((u32)(lbl_80337F50[minFilter]) << (31-(26))));
    ((internal->texture_filter) = ((internal->texture_filter) & ~(((1UL << ((23)-(23)+1))-1) << (31-(23)))) | ((u32)(doEdgeLOD ? 0 : 1) << (31-(23))));
    ((internal->texture_filter) = ((internal->texture_filter) & ~(((1UL << ((14)-(14)+1))-1) << (31-(14)))) | ((u32)(0) << (31-(14))));
    ((internal->texture_filter) = ((internal->texture_filter) & ~(((1UL << ((13)-(13)+1))-1) << (31-(13)))) | ((u32)(0) << (31-(13))));
    ((internal->texture_filter) = ((internal->texture_filter) & ~(((1UL << ((12)-(11)+1))-1) << (31-(12)))) | ((u32)(maxAniso) << (31-(12))));
    ((internal->texture_filter) = ((internal->texture_filter) & ~(((1UL << ((10)-(10)+1))-1) << (31-(10)))) | ((u32)(doBiasClamp) << (31-(10))));
    if (minLOD < 0.0f) {
        minLOD = 0.0f;
    } else if (minLOD > 10.0f) {
        minLOD = 10.0f;
    }
    reg1 = minLOD * 16.0f;
    if (maxLOD < 0.0f) {
        maxLOD = 0.0f;
    } else if (maxLOD > 10.0f) {
        maxLOD = 10.0f;
    }
    reg2 = maxLOD * 16.0f;
    ((internal->texture_lod) = ((internal->texture_lod) & ~(((1UL << ((31)-(24)+1))-1) << (31-(31)))) | ((u32)(reg1) << (31-(31))));
    ((internal->texture_lod) = ((internal->texture_lod) & ~(((1UL << ((23)-(16)+1))-1) << (31-(23)))) | ((u32)(reg2) << (31-(23))));
}

extern u8 lbl_80337F18[8];

extern u8 lbl_80337F20[8];

extern u8 lbl_80337F28[8];

extern u8 lbl_80337F30[8];

extern u8 lbl_80337F38[8];

extern u8 lbl_80337F40[8];

extern u8 lbl_80337F48[8];

extern volatile PPCWGPipe fn_801EC060_fifo : 0xCC008000;

/* GXLoadTexObjPreLoaded — Wind Waker GXTexture.c, CC0-1.0. */
void fn_801EC060(GXTexObj* obj, GXTexRegion* region, int map)
{
    GXTexObj* internalObj = obj;
    GXTexRegion* internalRegion = region;

    internalObj->texture_filter = (internalObj->texture_filter & ~0xFF000000UL) | ((u32)lbl_80337F18[map] << 24);
    internalObj->texture_lod = (internalObj->texture_lod & ~0xFF000000UL) | ((u32)lbl_80337F20[map] << 24);
    internalObj->texture_size = (internalObj->texture_size & ~0xFF000000UL) | ((u32)lbl_80337F28[map] << 24);
    internalRegion->unk0 = (internalRegion->unk0 & ~0xFF000000UL) | ((u32)lbl_80337F30[map] << 24);
    internalRegion->unk4 = (internalRegion->unk4 & ~0xFF000000UL) | ((u32)lbl_80337F38[map] << 24);
    internalObj->texture_address = (internalObj->texture_address & ~0xFF000000UL) | ((u32)lbl_80337F40[map] << 24);

    fn_801EC060_fifo.u8 = 0x61;
    fn_801EC060_fifo.u32 = internalObj->texture_filter;
    fn_801EC060_fifo.u8 = 0x61;
    fn_801EC060_fifo.u32 = internalObj->texture_lod;
    fn_801EC060_fifo.u8 = 0x61;
    fn_801EC060_fifo.u32 = internalObj->texture_size;
    fn_801EC060_fifo.u8 = 0x61;
    fn_801EC060_fifo.u32 = internalRegion->unk0;
    fn_801EC060_fifo.u8 = 0x61;
    fn_801EC060_fifo.u32 = internalRegion->unk4;
    fn_801EC060_fifo.u8 = 0x61;
    fn_801EC060_fifo.u32 = internalObj->texture_address;

    if ((internalObj->texture_flags & 2) == 0) {
        GXTlutObj* tlut = (GXTlutObj*)(*(GXTlutRegion* (**)(u32))(gx + 0x414))(internalObj->tlut_name);
        tlut->address = (tlut->address & ~0xFF000000UL) | ((u32)lbl_80337F48[map] << 24);
        fn_801EC060_fifo.u8 = 0x61;
        fn_801EC060_fifo.u32 = tlut->address;
    }

    {
        typedef struct TexLoadState {
            u16 first;
            u16 bpSentNot;
            u8 pad0[0x45C - 4];
            u32 tImage0[8];
            u32 tMode0[8];
            u8 pad1[0x4F4 - 0x49C];
            u32 dirtyState;
        } TexLoadState;
        TexLoadState* state = (TexLoadState*)gx;
        state->tImage0[map] = internalObj->texture_size;
        state->tMode0[map] = internalObj->texture_filter;
        state->dirtyState |= 1;
        state->bpSentNot = 0;
    }
}





extern volatile PPCWGPipe fn_801EC294_fifo : 0xCC008000;

void fn_801EC294(GXTlutObj* obj, u32 tlut_name)
{
    GXTlutRegion* region;
    u32 stack_pad[2]; /* Preserve the original 0x20-byte stack frame. */

    region = (*(GXTlutRegion* (**)(u32))(gx + 0x414))(tlut_name);
    __GXFlushTextureState();
    fn_801EC294_fifo.u8 = 0x61;
    fn_801EC294_fifo.u32 = obj->address;
    fn_801EC294_fifo.u8 = 0x61;
    fn_801EC294_fifo.u32 = region->unk0;
    __GXFlushTextureState();
    obj->format = (obj->format & ~0x3FFUL) | (region->unk0 & 0x3FF);
    region->tlutObj = *obj;
}

GXInitTexRegionCallback fn_801EC4E0(GXInitTexRegionCallback callback) {
    /* GXSetTexRegionCallback, TWW GXTexture.c (CC0-1.0).
     * Callback storage at gx + 0x410 is evidenced by the original code. */
    GXInitTexRegionCallback* slot = (GXInitTexRegionCallback*)(gx + 0x410);
    GXInitTexRegionCallback prev = *slot;
    *slot = callback;
    return prev;
}



void fn_801EC508(u32 texImgIndex, u32 setUpRegIndex)
{
    typedef struct {
        u16 vNumNot;
        u16 bpSentNot;
        u8 pad0[0xB4];
        u32 suTs0[8];
        u32 suTs1[8];
        u8 pad1[0x45C - 0xF8];
        u32 tImage0[8];
        u32 tMode0[8];
    } SUState;
    u8* state = gx;
    SUState* data = (SUState*)state;
    u16 a1, a2;
    register u16 mode;
    register GXBool b; register GXBool c;

    a1 = data->tImage0[texImgIndex] & 0x3FF;
    a2 = __rlwinm(data->tImage0[texImgIndex], 22, 22, 31);
    data = (SUState*)state;
    data->suTs0[setUpRegIndex] = (data->suTs0[setUpRegIndex] & ~0xFFFFUL) | a1;
    data = (SUState*)state;
    data->suTs1[setUpRegIndex] = (data->suTs1[setUpRegIndex] & ~0xFFFFUL) | a2;
    data = (SUState*)state;
    mode = data->tMode0[texImgIndex];
    b = (mode & 3) == 1;
    data = (SUState*)state;
    c = __rlwinm(mode, 30, 30, 31) == 1;
    data = (SUState*)state;
    data->suTs0[setUpRegIndex] = (data->suTs0[setUpRegIndex] & ~0x10000UL) | (b << 16);
    data = (SUState*)state;
    data->suTs1[setUpRegIndex] = (data->suTs1[setUpRegIndex] & ~0x10000UL) | (c << 16);
    data = (SUState*)state;
    fn_801EA95C_fifo.u8 = 0x61;
    fn_801EA95C_fifo.u32 = data->suTs0[setUpRegIndex];
    data = (SUState*)state;
    fn_801EA95C_fifo.u8 = 0x61;
    fn_801EA95C_fifo.u32 = data->suTs1[setUpRegIndex];
    data = (SUState*)state;
    data->bpSentNot = 0;
}



/* GXSetTevIndirect; BP indirect-texture stage register packing. */
extern volatile PPCWGPipe fn_801EC97C_fifo : 0xCC008000;

void fn_801EC97C(int stage, int ind_stage, int format, int bias, int matrix,
                int wrap_s, int wrap_t, GXBool add_prev, GXBool utc_lod, int alpha)
{
    u32 reg = ind_stage;
    reg = (reg & ~0xCUL) | ((u32)format << 2);
    reg = (reg & ~0x70UL) | ((u32)bias << 4);
    reg = (reg & ~0x180UL) | ((u32)alpha << 7);
    reg = (reg & ~0x1E00UL) | ((u32)matrix << 9);
    reg = (reg & ~0xE000UL) | ((u32)wrap_s << 13);
    reg = (reg & ~0x70000UL) | ((u32)wrap_t << 16);
    reg = (reg & ~0x80000UL) | ((u32)utc_lod << 19);
    reg = (reg & ~0x100000UL) | ((u32)add_prev << 20);
    reg = (reg & 0xFFFFFFUL) | ((u32)(stage + 0x10) << 24);
    fn_801EC97C_fifo.u8 = 0x61;
    fn_801EC97C_fifo.u32 = reg;
    *(u16*)(gx + 2) = 0;
}





extern volatile PPCWGPipe fn_801ECCF4_fifo : 0xCC008000;

/* BP indirect-texture reference fields, GXSetIndTexOrder semantics. */
void fn_801ECCF4(int stage, int coord, int map)
{
    switch (stage) {
    case 0:
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0x7UL) | ((u32)map << 0);
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0x38UL) | ((u32)coord << 3);
        break;
    case 1:
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0x1C0UL) | ((u32)map << 6);
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0xE00UL) | ((u32)coord << 9);
        break;
    case 2:
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0x7000UL) | ((u32)map << 12);
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0x38000UL) | ((u32)coord << 15);
        break;
    case 3:
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0x1C0000UL) | ((u32)map << 18);
        *(u32*)(gx + 0x120) = (*(u32*)(gx + 0x120) & ~0xE00000UL) | ((u32)coord << 21);
        break;
    }
    fn_801ECCF4_fifo.u8 = 0x61;
    fn_801ECCF4_fifo.u32 = *(u32*)(gx + 0x120);
    *(u32*)(gx + 0x4F4) |= 3;
    *(u16*)(gx + 2) = 0;
}

/* GXSetNumIndStages — TWW GXBump.c, CC0-1.0. */
void fn_801ECE08(u8 num) {
    u8* data = gx;
    *(u32*)(data + 0x204) = (*(u32*)(data + 0x204) & ~0x70000UL) | ((u32)num << 16);
    *(u32*)(data + 0x4F4) |= 6;
}



extern void fn_801EC97C(int stage, int ind_stage, int format, int bias, int matrix,
                       int wrap_s, int wrap_t, GXBool add_prev, GXBool utc_lod, int alpha);

void fn_801ECE78(int stage, int ind_stage, GXBool signed_offset, GXBool replace_mode, int matrix_sel)
{
    int wrap = replace_mode ? 6 : 0;
    fn_801EC97C(stage, ind_stage, 0, signed_offset ? 7 : 0, matrix_sel, wrap, wrap, 0, 0, 0);
}

void fn_801ECEDC(void)
{
    u8* data = gx;
    int i;
    u32 oldMask;
    u32 map;
    u32 mask = 0;
    u32 count = (*(u32*)(data + 0x204) >> 16) & 7;

    for (i = 0; i < count; ++i) {
        switch (i) {
        case 0:
            map = *(u32*)(data + 0x120) & 7;
            break;
        case 1:
            map = (*(u32*)(data + 0x120) >> 6) & 7;
            break;
        case 2:
            map = (*(u32*)(data + 0x120) >> 12) & 7;
            break;
        case 3:
            map = (*(u32*)(data + 0x120) >> 18) & 7;
            break;
        }
        mask |= 1u << map;
    }
    data = (u8*)(data + 0x124);
    oldMask = *(u32*)data;
    if ((oldMask & 0xff) != mask) {
        *(u32*)data = (oldMask & ~0xffUL) | mask;
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = *(u32*)(gx + 0x124);
        *(u16*)(gx + 2) = 0;
    }
}

void __GXFlushTextureState(void)
{
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *(u32*)(gx + 0x124);
    *(u16*)(gx + 2) = 0;
}

extern u32 lbl_80256C70[4][5];

/* GXSetTevOp — TWW GXTev.c, CC0-1.0; original table ownership retained. */
void fn_801ECFCC(int stage, int mode)
{
    u32* alpha;
    u32 table = (u32)lbl_80256C70;
    u32 reg;
    /* Keep the GX base and the stage-indexed base together. */
    u8* stateBases[2];
    u32* color;

    if (stage == 0) {
        color = (u32*)(table + mode * 4);
        alpha = (u32*)(table + 0x28 + mode * 4);
    } else {
        color = (u32*)(table + 0x14 + mode * 4);
        alpha = (u32*)(table + 0x3C + mode * 4);
    }
    stateBases[0] = gx;
    stateBases[1] = stateBases[0] + stage * 4;
    reg = *(u32*)(stateBases[1] + 0x130);
    reg = (*color & ~0xFF000000UL) | (reg & 0xFF000000UL);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg;
    *(u32*)(stateBases[1] + 0x130) = reg;
    reg = *(u32*)(stateBases[1] + 0x170);
    reg = (*alpha & ~0xFF00000FUL) | (reg & 0xFF00000FUL);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg;
    *(u32*)(stateBases[1] + 0x170) = reg;
    *(u16*)(stateBases[0] + 2) = 0;
}

void fn_801ED058(int stage, int a, int b, int c, int d)
{
    struct LocalGX { u16 pad; u16 sent; u8 rest[0x12C]; u32 colors[16]; };
    struct LocalGX* state = (struct LocalGX*)gx;
    u32 reg = state->colors[stage];
    reg = __rlwimi(reg, a, 12, 16, 19);
    reg = __rlwimi(reg, b, 8, 20, 23);
    reg = __rlwimi(reg, c, 4, 24, 27);
    reg = __rlwimi(reg, d, 0, 28, 31);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg;
    state->colors[stage] = reg;
    state->sent = 0;
}

void fn_801ED09C(u32 stage, u32 a, u32 b, u32 c, u32 d)
{
    struct TevAlphaState {
        u16 reserved;
        u16 bpSent;
        u8 padding[0x16C];
        u32 alpha[16];
    };
    struct TevAlphaState* state = (struct TevAlphaState*)gx;
    u32 reg = state->alpha[stage];
    reg = __rlwimi(reg, a, 13, 16, 18);
    reg = __rlwimi(reg, b, 10, 19, 21);
    reg = __rlwimi(reg, c, 7, 22, 24);
    reg = __rlwimi(reg, d, 4, 25, 27);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg;
    state->alpha[stage] = reg;
    state->bpSent = 0;
}



void fn_801ED148(int stage, int op, int bias, int scale, GXBool clamp, int out_reg)
{
    struct AlphaOpState { u8 pad[0x170]; u32 alpha[16]; };
    struct AlphaOpState* state = (struct AlphaOpState*)gx;
    u32 before;
    u32 reg;
    before = state->alpha[stage];
    reg = before;
    reg = __rlwimi(reg, (u8)op, 18, 13, 13);
    if (op <= 1) {
        reg = __rlwimi(reg, scale, 20, 10, 11);
        reg = __rlwimi(reg, bias, 16, 14, 15);
    } else {
        reg = __rlwimi(reg, op, 19, 10, 11);
        reg = __rlwimi(reg, 3, 16, 14, 15);
    }
    reg = __rlwimi(reg, clamp, 19, 12, 12);
    reg = __rlwimi(reg, out_reg, 22, 8, 9);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg;
    state = (struct AlphaOpState*)gx;
    state->alpha[stage] = reg;
    *(u16*)(gx + 2) = 0;
}

void fn_801ED1B0(int stage, int sel)
{
    u32* reg = (u32*)(gx + 0x1B0 + (stage >> 1) * 4);
    if (stage & 1) {
        *reg = (*reg & ~0x7C000) | (sel << 14);
    } else {
        *reg = (*reg & ~0x1F0) | (sel << 4);
    }
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *reg;
    *(u16*)(gx + 2) = 0;
}

void fn_801ED21C(int stage, int selection)
{
    struct TevKSelState { u8 padding[0x1B0]; u32 ksel[8]; };
    u32* reg = &((struct TevKSelState*)gx)->ksel[stage >> 1];
    if (stage & 1) {
        *reg = (*reg & ~0x00F80000UL) | ((u32)selection << 19);
    } else {
        *reg = (*reg & ~0x00003E00UL) | ((u32)selection << 9);
    }
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *reg;
    *(u16*)(gx + 2) = 0;
}



/* GXSetTevSwapModeTable — preserved TWW GXTev.c, CC0-1.0. */
void fn_801ED2DC(int table, int red, int green, int blue, int alpha)
{
    struct SwapTableState { u8 padding[0x1B0]; u32 ksel[8]; };
    u32* reg;

    reg = &((struct SwapTableState*)gx)->ksel[table << 1];
    *reg = (*reg & ~3UL) | red;
    *reg = (*reg & ~12UL) | (green << 2);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *reg;

    reg = &((struct SwapTableState*)gx)->ksel[(table << 1) + 1];
    *reg = (*reg & ~3UL) | blue;
    *reg = (*reg & ~12UL) | (alpha << 2);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *reg;
    *(u16*)(gx + 2) = 0;
}

void fn_801ED374(int comp0, unsigned char ref0, int op, int comp1, u8 ref1)
{
    u32 reg = 0;
    reg = (reg & ~0xFF000000UL) | (0xF3UL << 24);
    reg = (reg & ~0xFFUL) | ref0;
    reg = (reg & ~0xFF00UL) | (((u32)ref1 << 8) & 0xFF00UL);
    reg = (reg & ~0x70000UL) | ((u32)comp0 << 16);
    reg = (reg & ~0x380000UL) | ((u32)comp1 << 19);
    reg = (reg & ~0xC00000UL) | ((u32)op << 22);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg;
    *(u16*)(gx + 2) = 0;
}



/* GXSetTevOrder: adapted from TWW GXTev.c, CC0-1.0.
 * Source revision 8b93b372dc8e841f12ddfb7e0215626f62b05417.
 * Keep the original color-channel table storage and the signed enum ABI. */
extern int lbl_80256CC0[];
extern volatile PPCWGPipe fn_801ED44C_fifo : 0xCC008000;

void fn_801ED44C(int stage, int coord, int map, int color)
{
    struct TevOrderState {
        u8 pad0[0x100];
        u32 tref[8];
        u8 pad1[0x49C - 0x120];
        int texmapId[16];
        u8 pad2[4];
        u32 tevTcEnab;
        u8 pad3[0x10];
        u32 dirtyState;
    };
    u32* reg;
    u32 tempMap;
    u32 tempCoord;

    reg = &((struct TevOrderState*)gx)->tref[stage / 2];
    ((int*)(gx + 0x49C))[stage] = map;
    tempMap = map & ~0x100;
    tempMap = (tempMap >= 8) ? 0 : tempMap;
    if (coord >= 8) {
        tempCoord = 0;
        ((struct TevOrderState*)gx)->tevTcEnab = ((struct TevOrderState*)gx)->tevTcEnab & ~(1 << stage);
    } else {
        tempCoord = coord;
        ((struct TevOrderState*)gx)->tevTcEnab = ((struct TevOrderState*)gx)->tevTcEnab | (1 << stage);
    }
    if (stage & 1) {
        *reg = (*reg & ~0x00007000UL) | (tempMap << 12);
        *reg = (*reg & ~0x00038000UL) | (tempCoord << 15);
        *reg = (*reg & ~0x00380000UL) | ((color == 0xFF ? 7 : lbl_80256CC0[color]) << 19);
        *reg = (*reg & ~0x00040000UL) | (((map != 0xFF) && !(map & 0x100)) << 18);
    } else {
        *reg = (*reg & ~0x00000007UL) | tempMap;
        *reg = (*reg & ~0x00000038UL) | (tempCoord << 3);
        *reg = (*reg & ~0x00000380UL) | ((color == 0xFF ? 7 : lbl_80256CC0[color]) << 7);
        *reg = (*reg & ~0x00000040UL) | (((map != 0xFF) && !(map & 0x100)) << 6);
    }
    fn_801ED44C_fifo.u8 = 0x61;
    fn_801ED44C_fifo.u32 = *reg;
    *(u16*)(gx + 2) = 0;
    ((struct TevOrderState*)gx)->dirtyState |= 1;
}



extern unsigned int func_801B3124(double value);

void fn_801ED654(int type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color)
{
    u32 reg_a, reg_c, reg_color;
    union { f32 value; u32 bits; } a, c;
    u32 reg_b, reg_exp;
    u8 blue, green;
    u16 red;
    int exp;
    f32 A, B, C;
    u32 fsel = type & 7;
    u32 b_mant, b_exp;
    u32 proj = (type >> 3) & 1;
    u32 c_bits, a_bits;
    reg_exp = reg_b = 0;
    if (proj) {
        if (farz == nearz || endz == startz) {
            a.value = 0.0f;
            c.value = 0.0f;
        } else {
            f32 range = 1.0f / (endz - startz);
            a.value = range * (farz - nearz);
            c.value = range * (startz - nearz);
        }
    } else {
        if (farz == nearz || endz == startz) {
            A = 0.0f;
            B = 0.5f;
            C = 0.0f;
        } else {
            A = (farz * nearz) / ((farz - nearz) * (endz - startz));
            B = farz / (farz - nearz);
            C = startz / (endz - startz);
        }
        exp = 0;
        while (B > 1.0) {
            B *= 0.5f;
            ++exp;
        }
        while (B > 0.0f && B < 0.5) {
            B *= 2.0f;
            --exp;
        }
        b_exp = exp + 1;
        a.value = A / (1 << b_exp);
        c.value = C;
        b_mant = func_801B3124(8388638.0f * B);
        reg_b = (b_mant & 0xFFFFFF) | 0xEF000000;
        reg_exp = (b_exp & 0xFFFFFF) | 0xF0000000;
    }
    a_bits = a.bits;
    c_bits = c.bits;
    reg_a = ((a_bits >> 12) & 0x7FF);
    reg_a = __rlwimi(((a_bits >> 12) & 0x7F800), reg_a, 0, 21, 31);
    reg_a = __rlwimi(((a_bits >> 12) & 0x80000), reg_a, 0, 13, 31);
    reg_a = (reg_a & 0xFFFFFF) | 0xEE000000;
    {
        u32 value = c_bits;
        u32 fraction = (value >> 12) & 0x7ff;
        reg_c = __rlwimi(((value >> 12) & 0x80000), __rlwimi(((value >> 12) & 0x7f800), fraction, 0, 21, 31), 0, 13, 31);
    }
    reg_c = (reg_c & ~0x100000UL) | (proj << 20);
    reg_c = (reg_c & ~0xE00000UL) | (fsel << 21);
    reg_c = (reg_c & 0xFFFFFF) | 0xF1000000;
    blue = color.b;
    green = color.g;
    red = color.r;
    reg_color = blue;
    reg_color = (reg_color & ~0xff00UL) | (green << 8);
    reg_color = (reg_color & ~0xff0000UL) | (red << 16);
    reg_color = (reg_color & 0xffffff) | 0xf2000000;
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg_a;
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg_b;
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg_exp;
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg_c;
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg_color;
    *(u16*)(gx + 2) = 0;
}

/* GXSetFogRangeAdj: fog coefficient pairs and center/enable BP register.
 * Adapted from TWW GXPixel.c, CC0-1.0; preserved upstream provenance in scratch. */
void fn_801ED870(GXBool enable, u16 center, u16* table)
{
    u32 fogRangeReg;
    u32 fogRangeRegK;
    u32 i;

    if (enable) {
        for (i = 0; i < 10; i += 2) {
            fogRangeRegK = 0;
            fogRangeRegK = (fogRangeRegK & ~0xfffUL) | (u32)table[i];
            fogRangeRegK = (fogRangeRegK & ~0xfff000UL) | ((u32)table[i + 1] << 12);
            fogRangeRegK = (fogRangeRegK & ~0xff000000UL) | ((0xe9 + i / 2) << 24);
            GXFIFO.s8 = 0x61;
            GXFIFO.s32 = fogRangeRegK;
        }
    }
    fogRangeReg = 0;
    fogRangeReg = (fogRangeReg & ~0x3ffUL) | (u32)(center + 342);
    fogRangeReg = (fogRangeReg & ~0x400UL) | ((u32)enable << 10);
    fogRangeReg = (fogRangeReg & ~0xff000000UL) | 0xe8000000UL;
    GXFIFO.s8 = 0x61;
    GXFIFO.s32 = fogRangeReg;
    *(u16*)(gx + 2) = 0;
}







void fn_801EDA1C(int enable, int compare, int update)
{
    u8* state = gx;
    u32 mode = *(u32*)(state + 0x1D8);
    mode = __rlwimi(mode, enable, 0, 31, 31);
    mode = __rlwimi(mode, compare << 1, 0, 28, 30);
    mode = __rlwimi(mode, update << 4, 0, 27, 27);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = mode;
    *(u32*)(state + 0x1D8) = mode;
    *(u16*)(state + 2) = 0;
}

/* GXSetDither: update the cached blend-mode bit and emit a BP write. */
void fn_801EDA50(GXBool dither)
{
    u8* state = gx;
    *(u32*)(state + 0x1DC) = (*(u32*)(state + 0x1DC) & ~0x40UL) | ((u32)dither << 6);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *(u32*)(state + 0x1DC);
    *(u16*)(state + 2) = 0;
}

extern u32 lbl_80256CE8[8];

/* Pixel-format selection, PE control and multisample state. */
void fn_801EDA88(int pixelFmt, int zFmt)
{
    /* Keep the saved control word in an addressable local for original register allocation. */
    u32 old[1];
    old[0] = *(u32*)(gx + 0x1DC);
    *(u32*)(gx + 0x1DC) = (old[0] & ~7UL) | lbl_80256CE8[pixelFmt];
    *(u32*)(gx + 0x1DC) = (*(u32*)(gx + 0x1DC) & ~0x38UL) | (zFmt << 3);
    if (old[0] != *(u32*)(gx + 0x1DC)) {
        GXBool multisample;
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = *(u32*)(gx + 0x1DC);
        if (pixelFmt == 2) multisample = 1;
        else multisample = 0;
        *(u32*)(gx + 0x204) = (*(u32*)(gx + 0x204) & ~0x200UL) | ((u32)multisample << 9);
        *(u32*)(gx + 0x4F4) |= 4;
    }
    if (lbl_80256CE8[pixelFmt] == 4) {
        pixelFmt -= 4;
        *(u32*)(gx + 0x1D4) = (*(u32*)(gx + 0x1D4) & ~0x600UL) | ((pixelFmt & 3) << 9);
        *(u32*)(gx + 0x1D4) = (*(u32*)(gx + 0x1D4) & 0xFFFFFFUL) | 0x42000000UL;
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = *(u32*)(gx + 0x1D4);
    }
    *(u16*)(gx + 2) = 0;
}



void fn_801EDB9C(GXBool enable, u8 alpha)
{
    u8* state = gx;
    u32 reg = *(u32*)(state + 0x1D4);
    reg = __rlwimi(reg, alpha, 0, 24, 31);
    reg = __rlwimi(reg, enable, 8, 23, 23);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg;
    *(u32*)(state + 0x1D4) = reg;
    *(u16*)(state + 2) = 0;
}

void fn_801EDBD8(GXBool evenMask, GXBool oddMask)
{
    u32 reg = 0;
    reg = (reg & ~1u) | oddMask;
    reg = (reg & ~2u) | (evenMask << 1);
    reg = (reg & 0x00FFFFFFu) | 0x44000000u;
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg;
    *(u16*)(gx + 2) = 0;
}

void fn_801EDC10(GXBool fieldMode, GXBool halfAspectRatio)
{
    u8* state = gx;
    *(u32*)(state + 0x7C) = (*(u32*)(state + 0x7C) & ~0x400000UL) | ((u32)halfAspectRatio << 22);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *(u32*)(state + 0x7C);
    __GXFlushTextureState();
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = 0x68000000UL | fieldMode;
    __GXFlushTextureState();
}

extern void fn_801EA844(void);

void fn_801EDC8C(void* list, u32 size) {
    if (*(u32*)(gx + 0x4F4) != 0) {
        fn_801EA6B4();
    }
    if (*(u32*)gx == 0) {
        fn_801EA844();
    }
    GXFIFO.u8 = 0x40;
    GXFIFO.u32 = (u32)list;
    GXFIFO.u32 = size;
}

/* GXProject: scalar transform, projection, and viewport mapping. */
extern const f32 lbl_80339BC8, lbl_80339BCC, lbl_80339BD0;

void fn_801EDCFC(f32 x, f32 y, f32 z, const f32 m[3][4],
                 const f32 projection[7], const f32 viewport[6],
                 f32* sx, f32* sy, f32* sz)
{
    f32 tx, ty, tz;
    f32 px, py, pz, rw;
    f32 scaled_x;
    tx = m[0][0]*x + m[0][1]*y + m[0][2]*z + m[0][3];
    ty = m[1][0]*x + m[1][1]*y + m[1][2]*z + m[1][3];
    tz = m[2][0]*x + m[2][1]*y + m[2][2]*z + m[2][3];
    if (lbl_80339BC8 == projection[0]) {
        rw = lbl_80339BCC / -tz;
        px = tx*projection[1] + tz*projection[2];
        py = ty*projection[3] + tz*projection[4];
        pz = tz*projection[5] + projection[6];
    } else {
        px = tx*projection[1] + projection[2];
        py = ty*projection[3] + projection[4];
        pz = tz*projection[5] + projection[6];
        rw = lbl_80339BCC;
    }
    scaled_x = px*viewport[2];
    *sx = viewport[2]*lbl_80339BD0 + (viewport[0] + rw*(scaled_x*lbl_80339BD0));
    py = -py*viewport[3];
    py = py*lbl_80339BD0;
    *sy = viewport[3]*lbl_80339BD0 + (viewport[1] + rw*py);
    *sz = viewport[5] + rw*(pz*(viewport[5]-viewport[4]));
}

typedef union fn_801EDE70_Pipe {
    u8 u8;
    u32 u32;
    f32 f32;
} fn_801EDE70_Pipe;
extern volatile fn_801EDE70_Pipe fn_801EDE70_fifo : 0xCC008000;

void fn_801EDE70(const f32 matrix[4][4], int type)
{
    *(u32*)(gx + 0x420) = type;
    *(f32*)(gx + 0x424) = matrix[0][0];
    *(f32*)(gx + 0x42C) = matrix[1][1];
    *(f32*)(gx + 0x434) = matrix[2][2];
    *(f32*)(gx + 0x438) = matrix[2][3];
    if (type == 1) {
        *(f32*)(gx + 0x428) = matrix[0][3];
        *(f32*)(gx + 0x430) = matrix[1][3];
    } else {
        *(f32*)(gx + 0x428) = matrix[0][2];
        *(f32*)(gx + 0x430) = matrix[1][2];
    }
    fn_801EDE70_fifo.u8 = 0x10;
    fn_801EDE70_fifo.u32 = 0x00061020;
    fn_801EDE70_fifo.f32 = *(f32*)(gx + 0x424);
    fn_801EDE70_fifo.f32 = *(f32*)(gx + 0x428);
    fn_801EDE70_fifo.f32 = *(f32*)(gx + 0x42C);
    fn_801EDE70_fifo.f32 = *(f32*)(gx + 0x430);
    fn_801EDE70_fifo.f32 = *(f32*)(gx + 0x434);
    fn_801EDE70_fifo.f32 = *(f32*)(gx + 0x438);
    fn_801EDE70_fifo.u32 = *(u32*)(gx + 0x420);
    *(u16*)(gx + 2) = 1;
}

extern unsigned int func_801B3124(double value);

void fn_801EDF24(const f32* projection)
{
    *(u32*)(gx + 0x420) = func_801B3124(projection[0]);
    *(f32*)(gx + 0x424) = projection[1];
    *(f32*)(gx + 0x428) = projection[2];
    *(f32*)(gx + 0x42C) = projection[3];
    *(f32*)(gx + 0x430) = projection[4];
    *(f32*)(gx + 0x434) = projection[5];
    *(f32*)(gx + 0x438) = projection[6];
    fn_801EDE70_fifo.u8 = 0x10;
    fn_801EDE70_fifo.u32 = 0x00061020;
    fn_801EDE70_fifo.f32 = *(f32*)(gx + 0x424);
    fn_801EDE70_fifo.f32 = *(f32*)(gx + 0x428);
    fn_801EDE70_fifo.f32 = *(f32*)(gx + 0x42C);
    fn_801EDE70_fifo.f32 = *(f32*)(gx + 0x430);
    fn_801EDE70_fifo.f32 = *(f32*)(gx + 0x434);
    fn_801EDE70_fifo.f32 = *(f32*)(gx + 0x438);
    fn_801EDE70_fifo.u32 = *(u32*)(gx + 0x420);
    *(u16*)(gx + 2) = 1;
}

void fn_801EDFE4(f32* output)
{
    u8* state = gx;
    output[0] = *(u32*)(state + 0x420);
    output[1] = *(f32*)(state + 0x424);
    output[2] = *(f32*)(state + 0x428);
    output[3] = *(f32*)(state + 0x42C);
    output[4] = *(f32*)(state + 0x430);
    output[5] = *(f32*)(state + 0x434);
    output[6] = *(f32*)(state + 0x438);
}

extern void fn_801EE428(int index);

void fn_801EE0E4(unsigned int matrix) {
    u32* matrixIndex = (u32*)(gx + 0x80);
    *matrixIndex = (*matrixIndex & ~0x3FUL) | matrix;
    fn_801EE428(0);
}

extern void fn_801EEEAC(float, float);

void fn_801EE1D0(float left, float top, float width, float height, float nearZ, float farZ, unsigned int field)
{
  float sx, t0, sy, sz, ox, oy, oz, t1;
  if (field == 0) top -= 0.5f;
  sx = width / 2.0f;
  sy = -height / 2.0f;
  ox = 342.0f + (left + width / 2.0f);
  t1 = 16777215.0f * nearZ;
  t0 = height / 2.0f;
  oy = 342.0f + (top + t0);
  oz = 16777215.0f * farZ;
  sz = 16777215.0f * farZ - t1;
  *((f32 *) (gx + 0x43C)) = left;
  *((f32 *) (gx + 0x440)) = top;
  *((f32 *) (gx + 0x444)) = width;
  *((f32 *) (gx + 0x448)) = height;
  *((f32 *) (gx + 0x44C)) = nearZ;
  *((f32 *) (gx + 0x450)) = farZ;
  if (*((u8 *) (gx + 0x454)))
  {
    fn_801EEEAC(nearZ, *((f32 *) (gx + 0x458)));
  }
  fn_801EDE70_fifo.u8 = 0x10;
  fn_801EDE70_fifo.u32 = 0x0005101A;
  fn_801EDE70_fifo.f32 = sx;
  fn_801EDE70_fifo.f32 = sy;
  fn_801EDE70_fifo.f32 = sz;
  fn_801EDE70_fifo.f32 = ox;
  fn_801EDE70_fifo.f32 = oy;
  fn_801EDE70_fifo.f32 = oz;
  *((u16 *) (gx + 2)) = 1;
}

extern void fn_801EE1D0(float, float, float, float, float, float, unsigned int);

void fn_801EE2D4(float left, float top, float width, float height,
                 float nearZ, float farZ) {
    fn_801EE1D0(left, top, width, height, nearZ, farZ, 1);
}

void fn_801EE2F8(f32* output) {
    u8* state = gx;
    output[0] = *(f32*)(state + 0x43c);
    output[1] = *(f32*)(state + 0x440);
    output[2] = *(f32*)(state + 0x444);
    output[3] = *(f32*)(state + 0x448);
    output[4] = *(f32*)(state + 0x44c);
    output[5] = *(f32*)(state + 0x450);
}

void fn_801EE330(u32 left, u32 top, u32 width, u32 height)
{
    u32 x1 = left + 342;
    u32 y1 = top + 342;
    u32 x2 = x1 + width - 1;
    u32 y2 = y1 + height - 1;

    *(u32*)(gx + 0xF8) = (*(u32*)(gx + 0xF8) & ~0x7FFUL) | y1;
    *(u32*)(gx + 0xF8) = (*(u32*)(gx + 0xF8) & ~0x7FF000UL) | (x1 << 12);
    *(u32*)(gx + 0xFC) = (*(u32*)(gx + 0xFC) & ~0x7FFUL) | y2;
    *(u32*)(gx + 0xFC) = (*(u32*)(gx + 0xFC) & ~0x7FF000UL) | (x2 << 12);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *(u32*)(gx + 0xF8);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *(u32*)(gx + 0xFC);
    *(u16*)(gx + 2) = 0;
}

/* GXSetScissorBoxOffset — adapted from Wind Waker SDK GXTransform.c (CC0-1.0). */
void fn_801EE3C0(s32 x, s32 y)
{
    u32 cmd = 0;
    u32 x1;
    u32 y1;

    x1 = (u32)(x + 342) / 2;
    y1 = (u32)(y + 342) / 2;
    cmd = (cmd & ~0x3FFu) | x1;
    cmd = (cmd & ~0xFFC00u) | (y1 << 10);
    cmd = (cmd & 0x00FFFFFFu) | 0x59000000u;
    GXFIFO.s8 = 0x61;
    GXFIFO.s32 = cmd;
    *(u16*)(gx + 2) = 0;
}





void fn_801EE4AC(int perf0, int perf1) {
    switch ((*(u32*)(gx + 0x4E4))) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 34:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0;
        break;

    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x23000000;
        break;

    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x24000000;
        break;

    case 35:
        break;
    }

    switch ((*(u32*)(gx + 0x4E8))) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 21:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x67000000;
        break;

    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        (*(u32*)(gx + 0x4EC)) = ((*(u32*)(gx + 0x4EC)) & ~0xF0UL) | (0 << 4);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = (*(u32*)(gx + 0x4EC));
        break;

    case 17:
    case 18:
    case 19:
    case 20:
        __cpReg[3] = 0;
        break;

    case 22:
        break;
    }

    (*(u32*)(gx + 0x4E4)) = perf0;

    switch ((*(u32*)(gx + 0x4E4))) {
    case 0:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x273;
        break;
    case 1:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x14A;
        break;
    case 2:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x16B;
        break;
    case 3:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x84;
        break;
    case 4:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0xC6;
        break;
    case 5:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x210;
        break;
    case 6:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x252;
        break;
    case 7:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x231;
        break;
    case 8:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x1AD;
        break;
    case 9:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x1CE;
        break;
    case 34:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x21;
        break;
    case 10:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x153;
        break;

    case 11:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2300AE7F;
        break;
    case 12:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x23008E7F;
        break;
    case 13:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x23009E7F;
        break;
    case 14:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x23001E7F;
        break;
    case 15:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2300AC3F;
        break;
    case 16:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2300AC7F;
        break;
    case 17:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2300ACBF;
        break;
    case 18:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2300ACFF;
        break;
    case 19:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2300AD3F;
        break;
    case 20:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2300AD7F;
        break;
    case 21:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2300ADBF;
        break;
    case 22:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2300ADFF;
        break;
    case 23:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2300AE3F;
        break;
    case 24:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2300A27F;
        break;
    case 25:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2300A67F;
        break;
    case 26:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2300AA7F;
        break;

    case 27:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2402C0C6;
        break;
    case 28:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2402C16B;
        break;
    case 29:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2402C0E7;
        break;
    case 30:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2402C108;
        break;
    case 31:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2402C129;
        break;
    case 32:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2402C14A;
        break;
    case 33:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x2402C1AD;
        break;

    case 35:
        break;
    }

    (*(u32*)(gx + 0x4E8)) = perf1;

    switch ((*(u32*)(gx + 0x4E8))) {
    case 0:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x67000042;
        break;
    case 1:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x67000084;
        break;
    case 2:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x67000063;
        break;
    case 3:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x67000129;
        break;
    case 8:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x67000252;
        break;
    case 21:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x67000021;
        break;
    case 4:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x6700014B;
        break;
    case 5:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x6700018D;
        break;
    case 6:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x670001CF;
        break;
    case 7:
        GXFIFO.u8 = 0x61;
        GXFIFO.u32 = 0x67000211;
        break;

    case 9:
        (*(u32*)(gx + 0x4EC)) = ((*(u32*)(gx + 0x4EC)) & ~0xF0UL) | (2 << 4);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = (*(u32*)(gx + 0x4EC));
        break;
    case 10:
        (*(u32*)(gx + 0x4EC)) = ((*(u32*)(gx + 0x4EC)) & ~0xF0UL) | (3 << 4);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = (*(u32*)(gx + 0x4EC));
        break;
    case 11:
        (*(u32*)(gx + 0x4EC)) = ((*(u32*)(gx + 0x4EC)) & ~0xF0UL) | (4 << 4);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = (*(u32*)(gx + 0x4EC));
        break;
    case 12:
        (*(u32*)(gx + 0x4EC)) = ((*(u32*)(gx + 0x4EC)) & ~0xF0UL) | (5 << 4);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = (*(u32*)(gx + 0x4EC));
        break;
    case 13:
        (*(u32*)(gx + 0x4EC)) = ((*(u32*)(gx + 0x4EC)) & ~0xF0UL) | (6 << 4);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = (*(u32*)(gx + 0x4EC));
        break;
    case 14:
        (*(u32*)(gx + 0x4EC)) = ((*(u32*)(gx + 0x4EC)) & ~0xF0UL) | (7 << 4);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = (*(u32*)(gx + 0x4EC));
        break;
    case 15:
        (*(u32*)(gx + 0x4EC)) = ((*(u32*)(gx + 0x4EC)) & ~0xF0UL) | (9 << 4);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = (*(u32*)(gx + 0x4EC));
        break;
    case 16:
        (*(u32*)(gx + 0x4EC)) = ((*(u32*)(gx + 0x4EC)) & ~0xF0UL) | (8 << 4);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = (*(u32*)(gx + 0x4EC));
        break;

    case 17:
        __cpReg[3] = 2;
        break;
    case 18:
        __cpReg[3] = 3;
        break;
    case 19:
        __cpReg[3] = 4;
        break;
    case 20:
        __cpReg[3] = 5;
        break;

    case 22:
        break;
    }

    *(u16*)(gx + 2) = 0;
}

static inline u32 readCPMetric(u32 lowIndex, u32 highIndex)
{
    volatile u16* high = __cpReg + highIndex;
    volatile u16* low;
    u32 highValue, lowValue, previous;

    highValue = *high;
    low = __cpReg + lowIndex;
    do {
        previous = highValue;
        lowValue = *low;
        highValue = *high;
    } while (highValue != previous);

    return (highValue << 16) | lowValue;
}

void fn_801EECF4(u32* count0, u32* count1)
{
#pragma push
#pragma scheduling off
    u32 cnt0, cnt1, cnt2, cnt3;
    cnt0 = readCPMetric(32, 33);
    cnt1 = readCPMetric(34, 35);
    cnt2 = readCPMetric(36, 37);
    cnt3 = readCPMetric(38, 39);
    switch (*(s32 *)(gx + 0x4e4)) {
    case 10:
        *count0 = cnt1 * 1000 / cnt0;
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
        *count0 = cnt0;
        break;
    case 35:
        *count0 = 0;
        break;
    default:
        *count0 = 0;
        break;
    }
    switch (*(s32 *)(gx + 0x4e8)) {
    case 0:
        *count1 = cnt3 * 4;
        break;
    case 4:
        *count1 = cnt2 + cnt3 * 2;
        break;
    case 5:
        *count1 = cnt2 * 3 + cnt3 * 4;
        break;
    case 6:
        *count1 = cnt2 * 5 + cnt3 * 6;
        break;
    case 7:
        *count1 = cnt2 * 7 + cnt3 * 8;
        break;
    case 1:
    case 2:
    case 3:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 21:
        *count1 = cnt3;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
        *count1 = cnt2;
        break;
    case 22:
        *count1 = 0;
        break;
    default:
        *count1 = 0;
        break;
    }
}
#pragma pop

extern volatile u16* __cpReg;

/* GXClearGPMetric: reset GP metric counters through CP register 2. */
void fn_801EEE9C(void) {
    __cpReg[2] = 4;
}

void fn_801EEEAC(f32 arg0, f32 arg1) {
}

typedef struct ActorTextureDescriptor {
    struct ActorTextureImage *image;
    void *palette;
} ActorTextureDescriptor;

typedef struct ActorTextureResource {
    unsigned char pad[6];
    short count;
    ActorTextureDescriptor *descriptors;
} ActorTextureResource;

ActorTextureDescriptor *fn_801EEEB0(void *resource, unsigned int index)
{
    return &((ActorTextureResource *)resource)->descriptors[index];
}

void fn_801EEEC0(unsigned char **input_pending,
                 void (*callback)(int, void *)) {
}

void fn_801EEEC4(void) {
}

int fn_801EEEC8(void) {
    return 0;
}

int fn_801EEED0(void) {
    return 0;
}

int fn_801EEED8(void) {
    return 0;
}

/* Callback table slot +0x14; called without arguments at 0x801B0618. */
void fn_801EEEE0(void) {
}

void fn_801EEEE4(void) {
}

void fn_801EEEE8(void) {
}

void fn_801EEEEC(void) {
}



int fn_801EF150(void* buffer, u32 size)
{
    extern u32 lbl_80338700;
    extern u32 lbl_80338704;
    extern volatile u8 lbl_8033870C;
    extern BOOL fn_801EF548(u32 address, void* buffer, s32 size);
    BOOL enabled = fn_801C0D3C();
    u32 offset = (lbl_80338700 & 0x10000) ? 0x1000 : 0;

    fn_801EF548(0x1E000 + offset, buffer, (size + 3) & ~3UL);
    lbl_80338704 = 0;
    lbl_8033870C = 0;
    fn_801C0D64(enabled);
    return 0;
}

u32 fn_801EF1DC(void)
{
    extern u32 lbl_80338700;
    extern u32 lbl_80338704;
    extern volatile u8 lbl_8033870C;
    extern BOOL fn_801EF3C0(u32* value);
    extern BOOL fn_801EF624(u32* value);
    u32 value;
    BOOL enabled;

    lbl_8033870C = 0;
    if ((s32)lbl_80338704 == 0) {
        enabled = fn_801C0D3C();
        fn_801EF3C0(&value);
        if (value & 1) {
            fn_801EF624(&value);
            value &= 0x1FFFFFFF;
            if ((value & 0x1F000000) == 0x1F000000) {
                lbl_80338700 = value;
                lbl_80338704 = value & 0x7FFF;
                lbl_8033870C = 1;
            }
        }
        fn_801C0D64(enabled);
    }
    return lbl_80338704;
}



extern volatile u32 fn_801EF2CC_exi_regs[15] : 0xCC006800;

void fn_801EF2CC(volatile u8** status, void (*callback)(int))
{
    extern volatile u8 lbl_8033870C;
    extern volatile u8* lbl_80338708;
    extern void (*lbl_803386F8)(int);
    extern u32 fn_801C1104(u32 mask);
    BOOL enabled = fn_801C0D3C();

    lbl_80338708 = &lbl_8033870C;
    *status = lbl_80338708;
    lbl_803386F8 = callback;
    fn_801C1104(0x18000);
    fn_801EF2CC_exi_regs[10] = 0;
    fn_801C0D64(enabled);
}

extern volatile unsigned long fn_801EF344_pi_ack : 0xCC003000;

void fn_801EF344(int interrupt, void* context)
{
    extern void (*lbl_803386FC)(short, void*);

    fn_801EF344_pi_ack = 0x1000;
    if (lbl_803386FC != 0) {
        lbl_803386FC((short)interrupt, context);
    }
}

/* Called by fn_801EF344 with a signed-short interrupt number. */
void fn_801EF384(short interrupt)
{
    extern void (*lbl_803386F8)(int);
    extern volatile unsigned char lbl_8033870C;

    lbl_8033870C = 1;
    if (lbl_803386F8 != 0) {
        lbl_803386F8(0);
    }
}

BOOL fn_801EF3C0(u32* value)
{
    extern BOOL fn_801EF6D0(void* buffer, s32 size, u32 write);
    BOOL error = 0;
    u32 command;
    /* Retain the stack space left by the original inlined EXI helpers. */
    u32 unused[3];
    {
        u32 regs = fn_801EF2CC_exi_regs[10];
        regs &= 0x405;
        regs |= 0xc0;
        fn_801EF2CC_exi_regs[10] = regs;
    }
    command = 1 << 30;
    error |= !(fn_801EF6D0(&command, 2, 1) != 0);
    while (fn_801EF2CC_exi_regs[13] & 1) {}
    error |= !(fn_801EF6D0(value, 4, 0) != 0);
    while (fn_801EF2CC_exi_regs[13] & 1) {}
    fn_801EF2CC_exi_regs[10] &= 0x405;
    return !(error != 0);
}

BOOL fn_801EF46C(u32 address, void* buffer, s32 size)
{
    extern BOOL fn_801EF6D0(void* buffer, s32 size, u32 write);
    u32 command;
    u32 data;
    /* Preserve the original inlined EXI helpers' stack space. */
    u32 unused[3];
    BOOL error = 0;
    u32* source = (u32*)buffer;

    {
        u32 regs = fn_801EF2CC_exi_regs[10];
        regs &= 0x405;
        regs |= 0xC0;
        fn_801EF2CC_exi_regs[10] = regs;
    }
    command = ((address << 8) & 0x01FFFC00) | 0xA0000000;
    error |= !fn_801EF6D0(&command, 4, 1);
    while (fn_801EF2CC_exi_regs[13] & 1) {}
    while (size != 0) {
        data = *source++;
        error |= !fn_801EF6D0(&data, 4, 1);
        while (fn_801EF2CC_exi_regs[13] & 1) {}
        size -= 4;
        if (size < 0) size = 0;
    }
    fn_801EF2CC_exi_regs[10] &= 0x405;
    return !error;
}

BOOL fn_801EF548(u32 address, void* buffer, s32 size)
{
    extern BOOL fn_801EF6D0(void* buffer, s32 size, u32 write);
    u32 command;
    u32 data;
    /* Preserve frame space from the original inlined EXI operations. */
    u32 unused[3];
    BOOL error;
    u32* dest = buffer;

    {
        u32 regs = fn_801EF2CC_exi_regs[10];
        regs &= 0x405;
        regs |= 0xC0;
        fn_801EF2CC_exi_regs[10] = regs;
    }
    command = ((address << 8) & 0x01FFFC00) | 0x20000000;
    error = !fn_801EF6D0(&command, 4, 1);
    while (fn_801EF2CC_exi_regs[13] & 1) {}
    while (size != 0) {
        error |= !fn_801EF6D0(&data, 4, 0);
        while (fn_801EF2CC_exi_regs[13] & 1) {}
        *dest++ = data;
        size -= 4;
        if (size < 0) size = 0;
    }
    fn_801EF2CC_exi_regs[10] &= 0x405;
    return !error;
}

BOOL fn_801EF624(u32* value)
{
    extern BOOL fn_801EF6D0(void* buffer, s32 size, u32 write);
    /* Keep named control fields: their lifetimes also preserve the MWCC frame. */
    u32 command;
    u32 busy = 1;
    u32 mask = 0x405;
    u32 select = 0xC0;
    s32 length = 2;
    u32 csr;
    BOOL error;

    csr = fn_801EF2CC_exi_regs[10];
    csr &= mask;
    csr |= select;
    fn_801EF2CC_exi_regs[10] = csr;
    command = 0x60000000;
    error = !fn_801EF6D0(&command, length, 1);
    while (fn_801EF2CC_exi_regs[13] & busy) {}
    error |= !fn_801EF6D0(value, 4, 0);
    while (fn_801EF2CC_exi_regs[13] & busy) {}
    fn_801EF2CC_exi_regs[10] &= mask;
    return !error;
}

BOOL fn_801EF6D0(void* buffer, s32 size, u32 write)
{
    if (write != 0) {
        u32 data;
        int i;
        data = 0;
        for (i = 0; i < size; i++) {
            data |= ((u8*)buffer)[i] << ((3 - i) * 8);
        }
        fn_801EF2CC_exi_regs[14] = data;
    }
    fn_801EF2CC_exi_regs[13] = 1 | (write << 2) | ((size - 1) << 4);
    while (fn_801EF2CC_exi_regs[13] & 1) {}
    if (write == 0) {
        u8* bytes = buffer;
        u32 data = fn_801EF2CC_exi_regs[14];
        int i;
        for (i = 0; i < size; i++) {
            *bytes++ = (u8)((data >> ((3 - i) * 8)) & 0xff);
        }
    }
    return 1;
}

/* Buffered bit reader; state layout corroborated by fn_801EF968 and fn_801EFF7C. */
typedef struct fn_801EFFDC_State {
    u32 *next_word;
    u32 unknown_04;
    u32 word;
    s32 bit_index;
} fn_801EFFDC_State;

typedef struct MovieHuffmanTree {
    u32 node_count;
    s32 root;
    s32 left[512];
    s32 right[512];
} MovieHuffmanTree;

extern s32 lbl_80337368[];
extern s32 lbl_8033736C[];

#pragma push /* context for fn_801EF968 */
#pragma section code_type ".text.decoder_readers"
short fn_801EFF7C(fn_801EFFDC_State *state)
{
    u32 bits;
    s32 bit_index = state->bit_index;
    if (bit_index >= 7) {
        bits = state->word;
        bits >>= bit_index - 7;
        bit_index -= 8;
    } else {
        bits = state->word;
        bits <<= 7 - bit_index;
        state->word = *state->next_word++;
        bits |= state->word >> (bit_index + 25);
        bit_index += 24;
    }
    state->bit_index = bit_index;
    return bits & 255;
}

int fn_801EFFDC(fn_801EFFDC_State *state)
{
    s32 bit_index = state->bit_index;
    u32 word;
    u32 bit;
    if (bit_index < 0) {
        bit_index = 31;
        state->word = word = *state->next_word++;
    } else {
        word = state->word;
    }
    bit = (word >> bit_index) & 1;
    word = bit_index;
    word--;
    state->bit_index = word;
    return bit;
}

#pragma section code_type ".text"
#pragma pop

#pragma push /* fn_801EF968 context */
#pragma use_lmw_stmw off
short fn_801EF968(MovieHuffmanTree *const tree, fn_801EFFDC_State *const bits)
{
    if (fn_801EFFDC(bits)) {
        int index = tree->node_count++;
        tree->left[index] = fn_801EF968(tree, bits);
        tree->right[index] = fn_801EF968(tree, bits);
        return index;
    } else {
        short index = fn_801EFF7C(bits);
        short value = index;
        if (lbl_80337368[0] && index > 127) value -= 256;
        tree->left[index] = (short)((u32)value << lbl_8033736C[0]);
        return index;
    }
}
#pragma pop

typedef struct MovieTreeReader {
    fn_801EFFDC_State bits;
    MovieHuffmanTree *tree;
} MovieTreeReader;

extern short fn_801EF968(MovieHuffmanTree *tree, fn_801EFFDC_State *bits);

void fn_801F001C(MovieTreeReader *reader, s32 signed_values, s32 shift)
{
    MovieHuffmanTree *tree = reader->tree;

    lbl_80337368[0] = signed_values;
    lbl_8033736C[0] = shift;
    tree->node_count = 256;
    if (reader->bits.unknown_04 != 0) {
        tree->root = fn_801EF968(tree, &reader->bits);
    } else {
        tree->root = 0;
    }
}

typedef struct MovieBlockHuffmanTree {
    s32 unknown_00;
    int root;
    int nodes[2][512];
} MovieBlockHuffmanTree;

typedef struct MovieBlockBitReader {
    u32 *next_word;
    u32 unknown_04;
    u32 word;
    s32 bit_index;
    MovieBlockHuffmanTree *tree;
} MovieBlockBitReader;

typedef struct MovieCodedBlock {
    u8 value;
    u8 mode;
} MovieCodedBlock;

static inline int readMovieBlockSymbol(MovieBlockBitReader *reader)
{
    MovieBlockHuffmanTree *tree = reader->tree;
    int node = tree->root;
    while (node >= 256) {
        int bit = reader->bit_index;
        u32 word;
        u32 direction;

        if (bit < 0) {
            word = *reader->next_word++;
            reader->word = word;
            bit = 31;
        } else {
            word = reader->word;
        }
        direction = (word >> bit) & 1;
        reader->bit_index = bit - 1;
        node = tree->nodes[direction][node];
    }
    return tree->nodes[0][node];
}

typedef struct MoviePictureComponent {
    u32 unknown;
    MovieCodedBlock *blocks;
    u16 width, height, stride;
    u8 pad[0x38 - 0xe];
} MoviePictureComponent;

struct MovieBasisReader {
    fn_801EFFDC_State bits;
    MovieBlockHuffmanTree *table;
};

typedef struct MoviePictureCodes {
    MoviePictureComponent planes[3];
    u8 pad0[0x60d8 - 0xa8];
    struct MovieBasisReader delta[3], delta_run[3];
    u8 pad1[0x618c - 0x6150];
    MovieBlockBitReader code[2], run[2];
    u8 pad2[0x8190 - 0x61dc];
    int maximum, minimum;
} MoviePictureCodes;

void fn_801F008C(void *decoder)
{
    MoviePictureCodes *ctx = decoder;
    MovieCodedBlock *y, *u, *v;
    int width, height, x, row;
    short label;
    int run;
    MovieBlockBitReader *symbols, *runs;

    y = ctx->planes[0].blocks;
    width = ctx->planes[0].width;
    height = ctx->planes[0].height;
    symbols = &ctx->code[0];
    runs = &ctx->run[0];
    run = 0;
    for (row = height; row > 0; --row) {
        for (x = width; x > 0; --x) {
            if (run == 0) {
                label = readMovieBlockSymbol(symbols);
                if (!label) run = readMovieBlockSymbol(runs);
                (y++)->mode = label;
            } else {
                (y++)->mode = 0;
                --run;
            }
        }
        y += 2;
    }

    u = ctx->planes[1].blocks;
    v = ctx->planes[2].blocks;
    width = ctx->planes[1].width;
    height = ctx->planes[1].height;
    symbols = &ctx->code[1];
    runs = &ctx->run[1];
    run = 0;
    for (row = height; row > 0; --row) {
        for (x = width; x > 0; --x) {
            if (run == 0) {
                label = readMovieBlockSymbol(symbols);
                if (!label) run = readMovieBlockSymbol(runs);
                (u++)->mode = label & 15;
                (v++)->mode = (label >> 4) & 15;
            } else {
                (u++)->mode = 0;
                (v++)->mode = 0;
                --run;
            }
        }
        u += 2;
        v += 2;
    }
}

#pragma push /* fn_801F0348 context */
#pragma use_lmw_stmw off
static inline u32 moviePlaneBit(fn_801EFFDC_State *const stream)
{
    u32 word;
    int position = stream->bit_index;

    if (position < 0) {
        word = *stream->next_word++;
        position = 31;
        stream->word = word;
    } else {
        word = stream->word;
    }
    word = (word >> position) & 1;
    stream->bit_index = position - 1;
    return word;
}

static inline int moviePlaneSymbol(struct MovieBasisReader *stream)
{
    MovieBlockHuffmanTree *table = stream->table;
    fn_801EFFDC_State *bits;
    int node;

    bits = &stream->bits;
    node = table->root;

    while (node >= 256) {
        node = table->nodes[moviePlaneBit(bits)][node];
    }
    return table->nodes[0][node];
}

static inline int moviePlaneOverflow(struct MovieBasisReader *reader, int minimum, int maximum)
{
    int sum = 0;
    int value;
    do {
        value = moviePlaneSymbol(reader);
        sum += value;
    } while (minimum >= value || value >= maximum);
    return sum;
}

static inline int moviePictureDelta(MoviePictureCodes *ctx, int c, int *run)
{
    if (!*run) {
        int delta = moviePlaneOverflow(&ctx->delta[c], ctx->minimum, ctx->maximum);
        if (!delta) {
            *run = moviePlaneSymbol(&ctx->delta_run[c]);
        }
        return delta;
    }
    --*run;
    return 0;
}

void fn_801F0348(void *decoder)
{
    MoviePictureCodes *ctx = decoder;
    int c;
    MovieCodedBlock *out, *above;
    int run, pred, width, height, stride, x, row;
    for (c = 0; c < 3; c++) {
        run = 0;
        width = ctx->planes[c].width;
        height = ctx->planes[c].height;
        stride = ctx->planes[c].stride;
        out = ctx->planes[c].blocks;
        for (row = height; row > 0; --row) {
            pred = (above = out - stride)->value;
            for (x = width; x > 0; --x) {
                pred = (((++above)->value + ((out++)->value = pred + moviePictureDelta(ctx, c, &run))) + 1) >> 1;
            }
            out += 2;
        }
    }
}
#pragma pop

void fn_801F0520(void *decoder, int x, int y)
{
    struct PadContext {
        u8 reserved0[4];
        u8 *pixels;
        u16 width;
        u16 height;
        u16 stride;
        u8 reserved0e[0x625c - 0x0e];
        u16 outputWidth;
        u16 outputHeight;
        u8 reserved6260;
        u8 output[0x6cc5 - 0x6261];
    };
    struct PadContext *ctx = decoder;
    int width = ctx->width;
    int stride = ctx->stride;
    int height = ctx->height;
    u8 *row = ctx->pixels + 2 * (x + y * stride);
    int copyWidth, copyHeight, mirrorWidth, mirrorHeight, zeroWidth, zeroHeight;
    int i, j;
    u8 *dst, *back, *src, *mirrorSrc;

    if (width < ctx->outputWidth) {
        copyWidth = width;
        mirrorWidth = ctx->outputWidth - width;
        if (mirrorWidth > width) {
            mirrorWidth = width;
        }
        zeroWidth = ctx->outputWidth - (copyWidth + mirrorWidth);
    } else {
        copyWidth = ctx->outputWidth;
        mirrorWidth = zeroWidth = 0;
    }
    if (height < ctx->outputHeight) {
        copyHeight = height;
        mirrorHeight = ctx->outputHeight - height;
        if (mirrorHeight > height) {
            mirrorHeight = height;
        }
        zeroHeight = ctx->outputHeight - (copyHeight + mirrorHeight);
    } else {
        copyHeight = ctx->outputHeight;
        mirrorHeight = zeroHeight = 0;
    }
    dst = ctx->output;
    for (i = copyHeight; i > 0; --i) {
        src = row;
        for (j = copyWidth; j > 0; --j) {
            *dst++ = (*src >> 4) & 15;
            src += 2;
        }
        for (j = mirrorWidth; j > 0; --j) {
            src -= 2;
            *dst++ = (*src >> 4) & 15;
        }
        for (j = zeroWidth; j > 0; --j) {
            *dst++ = 0;
        }
        row += stride * 2;
    }
    back = dst - ctx->outputWidth;
    for (i = mirrorHeight; i > 0; --i) {
        mirrorSrc = back;
        for (j = ctx->outputWidth; j > 0; --j) {
            *dst++ = *mirrorSrc++;
        }
        back -= ctx->outputWidth;
    }
    for (i = zeroHeight; i > 0; --i) {
        for (j = ctx->outputWidth; j > 0; --j) {
            *dst++ = 0;
        }
    }
}

void fn_801F08C0(void *state)
{
    u8 *workspace = state;
    u32 x, y, twoRowStride;
    u8 *samples, *maxPtr, *minPtr;
    u8 left, right, max, min, lowerMax, lowerMin;

    samples = workspace + 0x6261;
    maxPtr = workspace + 0x7729;
    minPtr = workspace + 0x6cc5;
    for (y = 0; y < *(u16 *)(workspace + 0x625e); ++y) {
        for (x = 0; x < *(u16 *)(workspace + 0x625c) - 2; ++x) {
            left = samples[0];
            right = samples[2];
            if (left > right) {
                *maxPtr++ = left;
                *minPtr++ = right;
            } else {
                *maxPtr++ = right;
                *minPtr++ = left;
            }
            ++samples;
        }
        samples += 2;
        maxPtr += 2;
        minPtr += 2;
    }

    twoRowStride = *(u16 *)(workspace + 0x625c) * 2;
    maxPtr = workspace + 0x7729;
    minPtr = workspace + 0x6cc5;
    for (y = 0; y < *(u16 *)(workspace + 0x625e) - 2; ++y) {
        for (x = 0; x < *(u16 *)(workspace + 0x625c) - 2; ++x) {
            max = *maxPtr;
            min = *minPtr;
            lowerMax = maxPtr[twoRowStride];
            lowerMin = minPtr[twoRowStride];
            if (max <= lowerMax) {
                *maxPtr = lowerMax;
            }
            if (min >= lowerMin) {
                *minPtr = lowerMin;
            }
            ++maxPtr;
            ++minPtr;
        }
        maxPtr += 2;
        minPtr += 2;
    }
}

extern u8 lbl_80336928[512];

void fn_801F09D8(u8 *block, u32 stride, u8 center, u8 above, u8 below, u8 left, u8 right) {
#pragma push
#pragma use_lmw_stmw off
    int vertical = above - below;
    int horizontal = left - right;
    int v1 = vertical + horizontal;
    int v2 = vertical - horizontal;
    int c2 = center << 1;
    int c3 = (center << 3) + 4;
    int t1 = above + left - c2;
    int t2 = above + right - c2;
    int t3 = below + right - c2;
    int t4 = left + below - c2;
    int t5 = above - left;
    int t6 = above - right;
    int t7 = below - right;
    int t8 = below - left;

    block[0] = (lbl_80336928 + 128)[(t1 + (c3 + v1)) >> 3];
    block[1] = (lbl_80336928 + 128)[(t5 + (c3 + v1)) >> 3];
    block[2] = (lbl_80336928 + 128)[(t6 + (c3 + v2)) >> 3];
    block[3] = (lbl_80336928 + 128)[(t2 + (c3 + v2)) >> 3];

    block += stride;
    block[0] = (lbl_80336928 + 128)[((c3 + v1) - t5) >> 3];
    block[1] = (lbl_80336928 + 128)[(c3 - t3) >> 3];
    block[2] = (lbl_80336928 + 128)[(c3 - t4) >> 3];
    block[3] = (lbl_80336928 + 128)[((c3 + v2) - t6) >> 3];

    block += stride;
    block[0] = (lbl_80336928 + 128)[((c3 - v2) - t8) >> 3];
    block[1] = (lbl_80336928 + 128)[(c3 - t2) >> 3];
    block[2] = (lbl_80336928 + 128)[(c3 - t1) >> 3];
    block[3] = (lbl_80336928 + 128)[((c3 - v1) - t7) >> 3];

    block += stride;
    block[0] = (lbl_80336928 + 128)[(t4 + (c3 - v2)) >> 3];
    block[1] = (lbl_80336928 + 128)[(t8 + (c3 - v2)) >> 3];
    block[2] = (lbl_80336928 + 128)[(t7 + (c3 - v1)) >> 3];
    block[3] = (lbl_80336928 + 128)[(t3 + (c3 - v1)) >> 3];
}
#pragma pop

struct MovieDecoderContext;

extern s32 fn_801F0DB0(struct MovieDecoderContext *context, s32 *output, u8 count, int channel);

extern s32 fn_801F12C8(void *decoder, s32 *block, int channel);

extern u8 lbl_80336928[];

typedef struct MovieRawBlockWorkspace {
    u8 before_streams[0x61dc];
    fn_801EFFDC_State streams[3];
} MovieRawBlockWorkspace;

extern inline void movieCopyRawBlock(void *decoder, u8 *dst, int stride, int channel) {
    fn_801EFFDC_State *stream;
    u32 *src;
    u32 a, b, c, d;
    stream = &((MovieRawBlockWorkspace *)decoder)->streams[channel];
    src = stream->next_word;
    a = src[0];
    b = src[1];
    c = src[2];
    d = src[3];
    *(u32 *)dst = a;
    dst += stride;
    *(u32 *)dst = b;
    dst += stride;
    *(u32 *)dst = c;
    dst += stride;
    *(u32 *)dst = d;
    stream->next_word = src + 4;
};

void fn_801F0B88(void *decoder, u8 *dst, u32 stride, u8 value, u8 supplied_mode, u32 channel) {
    s32 block[16];
    unsigned int mode = supplied_mode;
    int shift;
    s32 base;
    s32 bias;
    if (mode == 6) {
        movieCopyRawBlock(decoder, dst, stride, channel);
    } else {
        shift = *((u8*)decoder + 0x8198);
        base = value << shift;
        if (mode == 1) {
            bias = base - fn_801F12C8(decoder, block, channel);
        } else {
            bias = base - fn_801F0DB0(decoder, block, mode, channel);
        }
        dst[0] = (lbl_80336928 + 128)[(block[0] + bias) >> shift];
        dst[1] = (lbl_80336928 + 128)[(block[1] + bias) >> shift];
        dst[2] = (lbl_80336928 + 128)[(block[2] + bias) >> shift];
        dst[3] = (lbl_80336928 + 128)[(block[3] + bias) >> shift];
        dst += stride;
        dst[0] = (lbl_80336928 + 128)[(block[4] + bias) >> shift];
        dst[1] = (lbl_80336928 + 128)[(block[5] + bias) >> shift];
        dst[2] = (lbl_80336928 + 128)[(block[6] + bias) >> shift];
        dst[3] = (lbl_80336928 + 128)[(block[7] + bias) >> shift];
        dst += stride;
        dst[0] = (lbl_80336928 + 128)[(block[8] + bias) >> shift];
        dst[1] = (lbl_80336928 + 128)[(block[9] + bias) >> shift];
        dst[2] = (lbl_80336928 + 128)[(block[10] + bias) >> shift];
        dst[3] = (lbl_80336928 + 128)[(block[11] + bias) >> shift];
        dst += stride;
        dst[0] = (lbl_80336928 + 128)[(block[12] + bias) >> shift];
        dst[1] = (lbl_80336928 + 128)[(block[13] + bias) >> shift];
        dst[2] = (lbl_80336928 + 128)[(block[14] + bias) >> shift];
        dst[3] = (lbl_80336928 + 128)[(block[15] + bias) >> shift];
    }
}

struct MovieDecoderContext;

extern s32 fn_801F1028(struct MovieDecoderContext *context, u8 *block, s32 *state, s32 channel);

s32 fn_801F0DB0(struct MovieDecoderContext *context, s32* output, u8 count, int channel) {
    u8 block[16];
    s32 state = 0;
    s32 weight;
    output[0] = output[1] = output[2] = output[3] =
    output[4] = output[5] = output[6] = output[7] =
    output[8] = output[9] = output[10] = output[11] =
    output[12] = output[13] = output[14] = output[15] = 0;
    while (count--) {
        weight = fn_801F1028(context, block, &state, channel);
        output[0] += weight * block[0];
        output[1] += weight * block[1];
        output[2] += weight * block[2];
        output[3] += weight * block[3];
        output[4] += weight * block[4];
        output[5] += weight * block[5];
        output[6] += weight * block[6];
        output[7] += weight * block[7];
        output[8] += weight * block[8];
        output[9] += weight * block[9];
        output[10] += weight * block[10];
        output[11] += weight * block[11];
        output[12] += weight * block[12];
        output[13] += weight * block[13];
        output[14] += weight * block[14];
        output[15] += weight * block[15];
    }
    return (output[0] + output[1] + output[2] + output[3] +
            output[4] + output[5] + output[6] + output[7] +
            output[8] + output[9] + output[10] + output[11] +
            output[12] + output[13] + output[14] + output[15]) >> 4;
}

typedef struct MovieIntraHuffmanTree {
    s32 unknown_00;
    int root;
    int nodes[2][512];
} MovieIntraHuffmanTree;

struct MovieIntraScaleReader {
    fn_801EFFDC_State bits;
    MovieIntraHuffmanTree *table;
};

struct MovieIntraCodeBytes {
    u8 *data;
    u8 pad04[12];
};

struct MovieIntraBasisWorkspace {
    u8 pad00[0x6150];
    struct MovieIntraScaleReader scales[3];
    u8 pad618c[0x61dc - 0x618c];
    struct MovieIntraCodeBytes bytes[3];
    u8 pad620c[0x625c - 0x620c];
    u16 width;
    u16 height;
    u8 landscape;
    u8 samples[0xa64];
    u8 minimum[0xa64];
    u8 maximum[0xa64];
};

extern s32 lbl_80336B28[16];

static inline u32 movieIntraBasisBit(fn_801EFFDC_State *stream)
{
    u32 word;
    int position = stream->bit_index;

    if (position < 0) {
        word = *stream->next_word++;
        position = 31;
        stream->word = word;
    } else {
        word = stream->word;
    }
    word = (word >> position) & 1;
    stream->bit_index = position - 1;
    return word;
}

static inline int movieIntraScaleSymbol(struct MovieIntraScaleReader *stream)
{
    MovieIntraHuffmanTree *table = stream->table;
    fn_801EFFDC_State *bits = &stream->bits;
    int node = table->root;

    while (node >= 256) {
        u32 direction = movieIntraBasisBit(bits);
        node = table->nodes[direction][node];
    }
    return table->nodes[0][node];
}

s32 fn_801F1028(struct MovieDecoderContext *context, u8 *samples, s32 *accumulator, s32 channel)
{
    struct MovieIntraBasisWorkspace *decoder = (struct MovieIntraBasisWorkspace *)context;
    int width = decoder->width;
    u16 code;
    s32 scale;
    int offset, sx, sy;
    int minimum, maximum, value;
    int range_x, range_y;
    u8 *range;
    u8 *pixel, *row;
    int step_x, step_y;

    code = *decoder->bytes[channel].data++ << 8;
    code |= *decoder->bytes[channel].data++;
    if (decoder->landscape) {
        offset = (code & 63) + ((code >> 6) & 31) * width;
        sx = (code >> 11) & 1;
        sy = (code >> 12) & 1;
    } else {
        offset = ((code >> 6) & 31) + (code & 63) * width;
        sx = (code >> 12) & 1;
        sy = (code >> 11) & 1;
    }
    range_x = 1 << (sx << 1);
    range_y = width << (sy << 1);

    range = &decoder->minimum[offset];
    minimum = range[0];
    value = range[range_x];
    if (value < minimum) {
        minimum = value;
    }
    value = range[range_y];
    if (value < minimum) {
        minimum = value;
    }
    value = range[range_y + range_x];
    if (value < minimum) {
        minimum = value;
    }

    range = &decoder->maximum[offset];
    maximum = range[0];
    value = range[range_x];
    if (value > maximum) {
        maximum = value;
    }
    value = range[range_y];
    if (value > maximum) {
        maximum = value;
    }
    value = range[range_y + range_x];
    if (value > maximum) {
        maximum = value;
    }

    *accumulator += movieIntraScaleSymbol(&decoder->scales[channel]);
    scale = (*accumulator + ((code >> 13) & 3)) * lbl_80336B28[maximum - minimum];
    if (code & 0x8000) {
        scale = -scale;
    }

    step_x = 1 << sx;
    step_y = width << sy;
    samples[0] = *(pixel = row = &decoder->samples[offset]);
    samples[1] = *(pixel += step_x);
    samples[2] = *(pixel += step_x);
    samples[3] = *(pixel += step_x);

    samples[4] = *(pixel = row += step_y);
    samples[5] = *(pixel += step_x);
    samples[6] = *(pixel += step_x);
    samples[7] = *(pixel += step_x);

    samples[8] = *(pixel = row += step_y);
    samples[9] = *(pixel += step_x);
    samples[10] = *(pixel += step_x);
    samples[11] = *(pixel += step_x);

    samples[12] = *(pixel = row += step_y);
    samples[13] = *(pixel += step_x);
    samples[14] = *(pixel += step_x);
    samples[15] = *(pixel += step_x);
    return scale;
}

s32 fn_801F12C8(void *context, s32 *output, int channel)
{
    struct MovieIntraBasisWorkspace *decoder = (struct MovieIntraBasisWorkspace *)context;
    int width = decoder->width;
    u16 code;
    s32 scale, sum;
    int offset, sx, sy;
    int minimum, maximum, value;
    int range_x, range_y;
    u8 *range;
    u8 *pixel, *row;
    int step_x, step_y;

    code = *decoder->bytes[channel].data++ << 8;
    code |= *decoder->bytes[channel].data++;
    if (decoder->landscape) {
        offset = (code & 63) + ((code >> 6) & 31) * width;
        sx = (code >> 11) & 1;
        sy = (code >> 12) & 1;
    } else {
        offset = ((code >> 6) & 31) + (code & 63) * width;
        sx = (code >> 12) & 1;
        sy = (code >> 11) & 1;
    }
    range_x = 1 << (sx << 1);
    range_y = width << (sy << 1);

    range = &decoder->minimum[offset];
    minimum = range[0];
    value = range[range_x];
    if (value < minimum) {
        minimum = value;
    }
    value = range[range_y];
    if (value < minimum) {
        minimum = value;
    }
    value = range[range_y + range_x];
    if (value < minimum) {
        minimum = value;
    }

    range = &decoder->maximum[offset];
    maximum = range[0];
    value = range[range_x];
    if (value > maximum) {
        maximum = value;
    }
    value = range[range_y];
    if (value > maximum) {
        maximum = value;
    }
    value = range[range_y + range_x];
    if (value > maximum) {
        maximum = value;
    }

    scale = lbl_80336B28[maximum - minimum] * (movieIntraScaleSymbol(&decoder->scales[channel]) + ((code >> 13) & 3));
    if (code & 0x8000) {
        scale = -scale;
    }

    step_x = 1 << sx;
    step_y = width << sy;
    sum = (output[0] = scale * *(pixel = row = &decoder->samples[offset]));
    sum += (output[1] = scale * *(pixel += step_x));
    sum += (output[2] = scale * *(pixel += step_x));
    sum += (output[3] = scale * *(pixel += step_x));

    sum += (output[4] = scale * *(pixel = row += step_y));
    sum += (output[5] = scale * *(pixel += step_x));
    sum += (output[6] = scale * *(pixel += step_x));
    sum += (output[7] = scale * *(pixel += step_x));

    sum += (output[8] = scale * *(pixel = row += step_y));
    sum += (output[9] = scale * *(pixel += step_x));
    sum += (output[10] = scale * *(pixel += step_x));
    sum += (output[11] = scale * *(pixel += step_x));

    sum += (output[12] = scale * *(pixel = row += step_y));
    sum += (output[13] = scale * *(pixel += step_x));
    sum += (output[14] = scale * *(pixel += step_x));
    sum += (output[15] = scale * *(pixel += step_x));
    return sum >> 4;
}

typedef struct MovieBlockRow {
    u32 index;
    u8 *above;
    u8 *current;
    u8 *below;
    u8 next;
    u8 next_mode;
    u8 value;
    u8 mode;
    u8 previous;
} MovieBlockRow;

extern void fn_801F09D8(u8 *out, u32 stride, u8 value, u8 above, u8 below, u8 previous, u8 next);

extern void fn_801F0B88(void *decoder, u8 *out, u32 stride, u8 value, u8 mode, u32 index);

void fn_801F15D0(void *decoder, u8 *out, u32 stride, MovieBlockRow *state)
{
    if (state->mode == 0) {
        u8 value = state->value;
        u8 above, below, previous, next;

        if (state->above[1] & 0x77) {
            above = value;
        } else {
            above = state->above[0];
        }
        if (state->below[1] & 0x77) {
            below = value;
        } else {
            below = state->below[0];
        }
        previous = state->previous;
        if (state->next_mode & 0x77) {
            next = value;
        } else {
            next = state->next;
        }
        fn_801F09D8(out, stride, value, (u8)above, (u8)below, previous, (u8)next);
        state->previous = value;
    } else if (state->mode == 8) {
        u8 value = state->value;
        u8 *row = out + stride;

        out[0] = out[1] = out[2] = out[3] = value;
        row[0] = row[1] = row[2] = row[3] = value;
        row += stride;
        row[0] = row[1] = row[2] = row[3] = value;
        row += stride;
        row[0] = row[1] = row[2] = row[3] = value;
        state->previous = value;
    } else {
        fn_801F0B88(decoder, out, stride, state->value, state->mode, state->index);
        state->previous = state->next;
    }

    state->above += 2;
    state->below += 2;
}

extern void fn_801F15D0(void *decoder, u8 *out, u32 stride, MovieBlockRow *state);

void fn_801F1714(void *decoder, u8 *output, u32 stride, MovieBlockRow *state, s32 count)
{
#pragma push
#pragma use_lmw_stmw off
    s32 remaining;

    /* Each row entry packs a value and mode in one aligned halfword. */
    *(u16 *)&state->next = *(const u16 *)state->current;
    state->previous = state->current[0];
    for (remaining = count - 1; remaining > 0; --remaining) {
        u8 *next;

        *(u16 *)&state->value = *(const u16 *)&state->next;
        next = state->current + 2;
        state->current = next;
        *(u16 *)&state->next = *(const u16 *)next;
        fn_801F15D0(decoder, output, stride, state);
        output += 4;
    }
    *(u16 *)&state->value = *(const u16 *)&state->next;
    state->current += 6;
    fn_801F15D0(decoder, output, stride, state);
    state->above += 4;
    state->below += 4;
}
#pragma pop

extern void fn_801F1714(void *decoder, u8 *output, u32 stride, MovieBlockRow *state, s32 count);

void fn_801F17F0(void *decoder, int channel, void *destination)
{
#pragma push
#pragma use_lmw_stmw off
    struct Component {
        u32 reserved;
        u8 *data;
        u16 width;
        u16 height;
        u16 rowOffset;
        u8 reserved0e[0x1a];
        u16 stride;
        u8 reserved2a[0xe];
    };
    struct Component *components = decoder;
    MovieBlockRow row;
    int stride, advance, width, row_offset, height;

    height = components[channel].height;
    stride = components[channel].stride;
    advance = components[channel].stride * 4;
    width = components[channel].width;
    row_offset = components[channel].rowOffset;
    row.index = channel;
    row.current = row.above = components[channel].data;
    row.below = row.current + 2 * row_offset;

    if (height > 0) {
        fn_801F1714(decoder, destination, stride, &row, width);
        destination = (u8 *)destination + advance;
        --height;
    }

    row.above = components[channel].data;
    while (height > 1) {
        fn_801F1714(decoder, destination, stride, &row, width);
        destination = (u8 *)destination + advance;
        --height;
    }

    if (height > 0) {
        row.below = row.current;
        fn_801F1714(decoder, destination, stride, &row, width);
    }
}
#pragma pop


INCLUDE_ASM(fn_801F1908)
{
#include "asm/nonmatchings/dolphin/gx/fn_801F1908.s"
}

INCLUDE_ASM(fn_801F1A2C)
{
#include "asm/nonmatchings/dolphin/gx/fn_801F1A2C.s"
}

INCLUDE_ASM(fn_801F1B40)
{
#include "asm/nonmatchings/dolphin/gx/fn_801F1B40.s"
}

typedef struct MovieBlockComponent {
    u8 unknown_00[0x10];
    u16 indices[4];
    u8 unknown_18[0x34 - 0x18];
    u8 count;
    u8 unknown_35[3];
} MovieBlockComponent;

typedef struct MovieBlockDecoder {
    MovieBlockComponent component[3];
    u8 unknown_00A8[0x618c-0xa8];
    MovieBlockBitReader value_y;
    MovieBlockBitReader value_uv;
    MovieBlockBitReader run_y;
    MovieBlockBitReader run_uv;
} MovieBlockDecoder;

typedef struct MovieBlockOutput {
    s32 run;
    s32 unknown_04;
    MovieCodedBlock *buffer;
    u8 unknown_0C[0x34-0xc];
} MovieBlockOutput;

#pragma push /* fn_801F1CB4 context */
void fn_801F1CB4(MovieBlockDecoder *context, MovieBlockOutput *output, int mode, int type)
{
    u8 code;
    short label;
    MovieCodedBlock *blocks, *y, *u, *v;
    MovieBlockComponent *plane;
    u16 *indices;
    int channel, i, index, count;
    MovieBlockBitReader *symbol, *run;

    code = ((u32)type << 5) | ((u32)mode << 4);
    if (mode == 1) {
        for (channel = 0; channel < 3; channel++) {
            blocks = output[channel].buffer;
            plane = &context->component[channel];
            indices = plane->indices;
            count = plane->count;
            for (i = 0; i < count; i++) {
                index = *indices++;
                blocks[index].mode = code;
            }
        }
    } else {
        symbol = &context->value_y;
        run = &context->run_y;
        y = output[0].buffer;
        plane = &context->component[0];
        indices = plane->indices;
        count = plane->count;
        for (i = 0; i < count; i++) {
            index = *indices++;
            if (output[0].run == 0) {
                label = readMovieBlockSymbol(symbol);
                if (label == 0) {
                    y[index].mode = code;
                    output[0].run = readMovieBlockSymbol(run);
                } else {
                    y[index].mode = code | label;
                }
            } else {
                y[index].mode = code;
                output[0].run--;
            }
        }

        symbol = &context->value_uv;
        run = &context->run_uv;
        u = output[1].buffer;
        v = output[2].buffer;
        plane = &context->component[1];
        indices = plane->indices;
        count = plane->count;
        for (i = 0; i < count; i++) {
            index = *indices++;
            if (output[1].run == 0) {
                label = readMovieBlockSymbol(symbol);
                if (label == 0) {
                    u[index].mode = code;
                    v[index].mode = code;
                    output[1].run = readMovieBlockSymbol(run);
                } else {
                    u[index].mode = code | (label & 15);
                    v[index].mode = code | ((label >> 4) & 15);
                }
            } else {
                u[index].mode = code;
                v[index].mode = code;
                output[1].run--;
            }
        }
    }
}
#pragma pop

extern s32 fn_801F2DB4(struct MovieDecoderContext *context, s32 *output, const u8 *source, s32 stride, s32 channel);

extern s32 fn_801F2750(struct MovieDecoderContext *context, s32 *output, u8 count, const u8 *source, s32 stride, s32 channel);

extern void fn_801F1908(u8 *, int, const u8 *, int);

extern void fn_801F1A2C(u8 *, int, const u8 *, int);

extern void fn_801F1B40(u8 *, int, const u8 *, int);

extern void fn_801F18E4(u8 *, int, const u8 *, int);

extern s32 lbl_80336B68[512];

#pragma push /* fn_801F20A8 context */
#pragma use_lmw_stmw off
#pragma peephole on
struct MoviePredictionContext {
    u8 pad0000[0x60d8];
    MovieBlockBitReader streams[3];
    u8 pad6114[0x8190 - 0x6114];
    s32 upper, lower;
    u8 shift, value_shift;
};

static inline u32 moviePredictBit(MovieBlockBitReader *const stream)
{
    u32 word;
    int position;
    if ((position = stream->bit_index) < 0) {
        word = stream->word = *stream->next_word++;
        position = 31;
    } else {
        word = stream->word;
    }
    word = (word >> position) & 1;
    stream->bit_index = position - 1;
    return word;
}

static inline int moviePredictSymbol(MovieBlockBitReader *stream)
{
    MovieBlockHuffmanTree *table = stream->tree;
    MovieBlockBitReader *bits;
    int node;
    bits = stream;
    node = table->root;

    while (node >= 256) {
        node = table->nodes[moviePredictBit(bits)][node];
    }
    return table->nodes[0][node];
}
static inline int moviePredictDC(MovieBlockBitReader *stream, int minimum, int maximum)
{
    int total = 0, value;
    do {
        value = moviePredictSymbol(stream);
        total += value;
    } while (minimum >= value || value >= maximum);
    return total;
}

void fn_801F20A8(struct MoviePredictionContext *ctx, u8 *dst, const u8 *ref, s32 stride,
                 u8 count, const u8 *source, s32 source_stride, s32 channel,
                 s32 horizontal, s32 vertical)
{
    s32 coeff[16];
    s32 centered[16];
    u8 pixels[16];
    s32 dc;
    s32 scale;
    s32 average;
    int max;
    int min;
    int i;
    int pos;
    int shift;
    count--;
    if (count == 1) {
        dc = fn_801F2DB4((struct MovieDecoderContext *)ctx, coeff, source, source_stride, channel);
    } else {
        dc = fn_801F2750((struct MovieDecoderContext *)ctx, coeff, count, source, source_stride, channel);
    }
    if (vertical) {
        if (horizontal) fn_801F1B40(pixels, 4, ref, stride);
        else fn_801F1A2C(pixels, 4, ref, stride);
    } else {
        if (horizontal) fn_801F1908(pixels, 4, ref, stride);
        else fn_801F18E4(pixels, 4, ref, stride);
    }
    {
        s32 sample;

        average = (pixels[0] + pixels[1] + pixels[2] + pixels[3] + pixels[4] + pixels[5] + pixels[6] + pixels[7] + pixels[8] + pixels[9] + pixels[10] + pixels[11] + pixels[12] + pixels[13]
                + pixels[14] + pixels[15] + 8)
            >> 4;

        max = min = pixels[0] - average;
        centered[0] = min;

        sample = pixels[1] - average;
        centered[1] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

        sample = pixels[2] - average;
        centered[2] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

        sample = pixels[3] - average;
        centered[3] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

        sample = pixels[4] - average;
        centered[4] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

        sample = pixels[5] - average;
        centered[5] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

        sample = pixels[6] - average;
        centered[6] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

        sample = pixels[7] - average;
        centered[7] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

        sample = pixels[8] - average;
        centered[8] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

        sample = pixels[9] - average;
        centered[9] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

        sample = pixels[10] - average;
        centered[10] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

        sample = pixels[11] - average;
        centered[11] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

        sample = pixels[12] - average;
        centered[12] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

        sample = pixels[13] - average;
        centered[13] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

        sample = pixels[14] - average;
        centered[14] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

        sample = pixels[15] - average;
        centered[15] = sample;
        if (sample < min) {
            min = sample;
        } else if (sample > max) {
            max = sample;
        }

    }
    shift = ctx->shift;
    average = ((moviePredictDC(&ctx->streams[channel], ctx->lower, ctx->upper) >> ctx->value_shift) << shift) - dc;

    scale = lbl_80336B68[max - min] * (moviePredictDC(&ctx->streams[channel], ctx->lower, ctx->upper) >> ctx->value_shift);
    for (i = 0; i < 16; i++) {
        coeff[i] = (average + (scale * centered[i])) + coeff[i];
    }
    {
        pos = 0;
        for (i = 0; i < 4; i++) {
            dst[0] = lbl_80336928[pixels[pos] + ((coeff[pos] >> shift) + 128)];
            pos++;
            dst[1] = lbl_80336928[pixels[pos] + ((coeff[pos] >> shift) + 128)];
            pos++;
            dst[2] = lbl_80336928[pixels[pos] + ((coeff[pos] >> shift) + 128)];
            pos++;
            dst[3] = lbl_80336928[pixels[pos] + ((coeff[pos] >> shift) + 128)];
            pos++;
            dst += stride;
        }
    }
}
#pragma pop

extern s32 fn_801F29C8(struct MovieDecoderContext *context, u8 *samples, s32 *state, const u8 *source, s32 stride, s32 channel);

s32 fn_801F2750(struct MovieDecoderContext *context, s32* output, u8 count, const u8 *source, s32 stride, s32 channel)
{
#pragma push
#pragma use_lmw_stmw off
    u8 block[16];
    s32 state = 0;
    s32 weight;
    output[0] = output[1] = output[2] = output[3] =
    output[4] = output[5] = output[6] = output[7] =
    output[8] = output[9] = output[10] = output[11] =
    output[12] = output[13] = output[14] = output[15] = 0;
    while (count--) {
        weight = fn_801F29C8(context, block, &state, source, stride, channel);
        output[0] += weight * block[0];
        output[1] += weight * block[1];
        output[2] += weight * block[2];
        output[3] += weight * block[3];
        output[4] += weight * block[4];
        output[5] += weight * block[5];
        output[6] += weight * block[6];
        output[7] += weight * block[7];
        output[8] += weight * block[8];
        output[9] += weight * block[9];
        output[10] += weight * block[10];
        output[11] += weight * block[11];
        output[12] += weight * block[12];
        output[13] += weight * block[13];
        output[14] += weight * block[14];
        output[15] += weight * block[15];
    }
    return (output[0] + output[1] + output[2] + output[3] +
            output[4] + output[5] + output[6] + output[7] +
            output[8] + output[9] + output[10] + output[11] +
            output[12] + output[13] + output[14] + output[15]) >> 4;
}
#pragma pop

struct MovieBasisBytes {
    u8 *data;
    u8 pad04[12];
};

struct MovieDecoderContext {
    u8 pad00[0x6150];
    struct MovieBasisReader scales[3];
    u8 pad618c[0x61dc - 0x618c];
    struct MovieBasisBytes bytes[3];
    u8 pad620c[0x6260 - 0x620c];
    u8 landscape;
};

extern s32 lbl_80336B28[16];

#pragma push /* fn_801F29C8 context */
static inline u32 movieBasisBit(fn_801EFFDC_State *stream)
{
    u32 word;
    int position = stream->bit_index;

    if (position < 0) {
        word = *stream->next_word++;
        position = 31;
        stream->word = word;
    } else {
        word = stream->word;
    }
    word = (word >> position) & 1;
    stream->bit_index = position - 1;
    return word;
}

static inline int movieBasisScaleSymbol(struct MovieBasisReader *stream)
{
    MovieBlockHuffmanTree *table = stream->table;
    fn_801EFFDC_State *bits = &stream->bits;
    int node = table->root;

    while (node >= 256) {
        u32 direction = movieBasisBit(bits);
        node = table->nodes[direction][node];
    }
    return table->nodes[0][node];
}

static inline void movieRecordBasisSample(u8 *output, const u8 *pixel, int *minimum, int *maximum)
{
    int value = *output = (*pixel >> 4) & 15;
    if (value > *maximum) {
        *maximum = value;
    } else if (value < *minimum) {
        *minimum = value;
    }
}

s32 fn_801F29C8(struct MovieDecoderContext *decoder, u8 *samples, s32 *accumulator, const u8 *row, s32 width, s32 channel)
{
    u16 code;
    s32 scale;
    int step_x, step_y;
    int minimum, maximum;
    const u8 *pixel;

    code = *decoder->bytes[channel].data++ << 8;
    code |= *decoder->bytes[channel].data++;
    if (decoder->landscape) {
        row = &row[(code & 63) + ((code >> 6) & 31) * width];
        step_x = 1 << ((code >> 11) & 1);
        step_y = width << ((code >> 12) & 1);
    } else {
        row = &row[((code >> 6) & 31) + (code & 63) * width];
        step_x = 1 << ((code >> 12) & 1);
        step_y = width << ((code >> 11) & 1);
    }

    pixel = row;
    minimum = maximum = samples[0] = (*pixel >> 4) & 15;
    pixel += step_x;
    movieRecordBasisSample(&samples[1], pixel, &minimum, &maximum);
    pixel += step_x;
    movieRecordBasisSample(&samples[2], pixel, &minimum, &maximum);
    pixel += step_x;
    movieRecordBasisSample(&samples[3], pixel, &minimum, &maximum);
    row += step_y;
    pixel = row;
    movieRecordBasisSample(&samples[4], pixel, &minimum, &maximum);
    pixel += step_x;
    movieRecordBasisSample(&samples[5], pixel, &minimum, &maximum);
    pixel += step_x;
    movieRecordBasisSample(&samples[6], pixel, &minimum, &maximum);
    pixel += step_x;
    movieRecordBasisSample(&samples[7], pixel, &minimum, &maximum);
    row += step_y;
    pixel = row;
    movieRecordBasisSample(&samples[8], pixel, &minimum, &maximum);
    pixel += step_x;
    movieRecordBasisSample(&samples[9], pixel, &minimum, &maximum);
    pixel += step_x;
    movieRecordBasisSample(&samples[10], pixel, &minimum, &maximum);
    pixel += step_x;
    movieRecordBasisSample(&samples[11], pixel, &minimum, &maximum);
    row += step_y;
    pixel = row;
    movieRecordBasisSample(&samples[12], pixel, &minimum, &maximum);
    pixel += step_x;
    movieRecordBasisSample(&samples[13], pixel, &minimum, &maximum);
    pixel += step_x;
    movieRecordBasisSample(&samples[14], pixel, &minimum, &maximum);
    pixel += step_x;
    movieRecordBasisSample(&samples[15], pixel, &minimum, &maximum);

    *accumulator += movieBasisScaleSymbol(&decoder->scales[channel]);
    scale = (*accumulator + ((code >> 13) & 3)) * lbl_80336B28[maximum - minimum];
    if (code & 0x8000) {
        scale = -scale;
    }
    return scale;
}
#pragma pop

extern s32 fn_801F29C8(struct MovieDecoderContext *context, u8 *samples, s32 *state, const u8 *source, s32 stride, s32 channel);

s32 fn_801F2DB4(struct MovieDecoderContext *context, s32* output, const u8* source, s32 stride, s32 channel)
{
    s32 accumulator = 0;
    unsigned char samples[16];
    s32 scale;

    scale = fn_801F29C8(context, samples, &accumulator, source, stride, channel);
    output[0] = scale * samples[0];
    output[1] = scale * samples[1];
    output[2] = scale * samples[2];
    output[3] = scale * samples[3];
    output[4] = scale * samples[4];
    output[5] = scale * samples[5];
    output[6] = scale * samples[6];
    output[7] = scale * samples[7];
    output[8] = scale * samples[8];
    output[9] = scale * samples[9];
    output[10] = scale * samples[10];
    output[11] = scale * samples[11];
    output[12] = scale * samples[12];
    output[13] = scale * samples[13];
    output[14] = scale * samples[14];
    output[15] = scale * samples[15];
    return (output[0] + output[1] + output[2] + output[3] +
            output[4] + output[5] + output[6] + output[7] +
            output[8] + output[9] + output[10] + output[11] +
            output[12] + output[13] + output[14] + output[15]) >> 4;
}

struct MoviePredictionContext;

#pragma push /* fn_801F2F40 context */
#pragma use_lmw_stmw off
#pragma inline_max_size(1000)

extern void fn_801F20A8(struct MoviePredictionContext *, u8 *, const u8 *, s32, u8,
                        const u8 *, s32, s32, s32, s32);

static inline void movieNestCompBlock(u8 *dst, int dw, u8 *block, int sw, int oddx, int oddy)
{
    if (oddy) {
        if (oddx) {
            fn_801F1B40(dst, dw, block, sw);
        } else {
            fn_801F1A2C(dst, dw, block, sw);
        }
    } else {
        if (oddx) {
            fn_801F1908(dst, dw, block, sw);
        } else {
            fn_801F18E4(dst, dw, block, sw);
        }
    }
}

struct MovieNestPlane {
    u8 pad00[0x10];
    u16 indices[4];
    u32 offsets[4];
    u16 stride;
    u8 pad2a[6];
    u8 shift_x, shift_y;
    u8 pad32[2];
    u8 count;
    u8 pad35[3];
};

struct MovieNestHandler {
    u8 pad00[8];
    MovieCodedBlock *blocks;
    u8 pad0c[8];
    u8 *dst, *ref;
    u8 pad1c[0x18];
};

static inline void movieDecodeNestPlanes(register void *in_decoder, void *handlers, register s32 in_x, register s32 in_y)
{
    register s32 channel;
    register void *decoder;
    register s32 x;
    register s32 y;
    int count;
    u32 *offsets;
    u16 *indices;
    u8 *top;
    int odd_y;
    int odd_x;
    u8 *nest;
    register int i;
    register unsigned int landscape;

    /* Keep the layout read ahead of the three input copies across block calls. */
    asm {
        lbz landscape, 0x6260(in_decoder)
        mr decoder, in_decoder
        mr x, in_x
        mr y, in_y
    }

    if (landscape) {
        nest = ((struct MovieNestHandler *)handlers)->ref + ((x >> 1) - 32)
             + ((y >> 1) - 16) * ((struct MovieNestPlane *)decoder)->stride;
    } else {
        nest = ((struct MovieNestHandler *)handlers)->ref + ((x >> 1) - 16)
             + ((y >> 1) - 32) * ((struct MovieNestPlane *)decoder)->stride;
    }

    for (channel = 0; channel < 3; channel++) {
        int py;
        int px;
        register struct MovieNestHandler *handler;
        struct MovieNestPlane *plane;

        handler = &((struct MovieNestHandler *)handlers)[channel];
        plane = &((struct MovieNestPlane *)decoder)[channel];
        px = x >> plane->shift_x;
        py = y >> plane->shift_y;
        odd_x = px & 1;
        odd_y = py & 1;
        px >>= 1;
        py >>= 1;
        top = &handler->ref[px + py * plane->stride];
        indices = plane->indices;
        offsets = plane->offsets;
        count = plane->count;

        for (i = 0; i < count; ++i) {
            u8 mode;
            u8 *dst;
            u32 offset;
            int index = *indices++;

            mode = handler->blocks[index].mode & 15;
            offset = *offsets++;
            dst = handler->dst + offset;
            if (mode == 6) {
                movieCopyRawBlock(decoder, dst, plane->stride, channel);
            } else {
                u8 *src = top + offset;
                if (mode == 0) {
                    movieNestCompBlock(dst, plane->stride, src, plane->stride, odd_x, odd_y);
                } else {
                    fn_801F20A8(decoder, dst, src, plane->stride, mode, nest,
                                ((struct MovieNestPlane *)decoder)->stride, channel, odd_x, odd_y);
                }
            }
        }
    }
}

void fn_801F2F40(void *decoder, void *handlers, s32 x, s32 y)
{
    movieDecodeNestPlanes(decoder, handlers, x, y);
}
#pragma pop

extern void fn_801F09D8(u8 *, u32, u8, u8, u8, u8, u8);

extern void fn_801F0B88(void *, u8 *, u32, u8, u8, u32);

#pragma push /* fn_801F3148 context */
static inline void fillMovieDCBlock(u8 *out, u32 stride, u8 value)
{
    u8 *row = out + stride;
    out[0] = out[1] = out[2] = out[3] = value;
    row[0] = row[1] = row[2] = row[3] = value;
    row += stride;
    row[0] = row[1] = row[2] = row[3] = value;
    row += stride;
    row[0] = row[1] = row[2] = row[3] = value;
}

void fn_801F3148(void *decoder, void *handlers) {
#pragma use_lmw_stmw off
    struct Block {
        u8 value;
        u8 mode;
    };
    struct Plane {
        u8 pad00[0x0c];
        u16 width;
        u8 pad0e[2];
        u16 indices[4];
        u32 offsets[4];
        u16 stride;
        u8 pad2a[0x0a];
        u8 count;
        u8 pad35[3];
    };
    struct Handler {
        u8 pad00[8];
        struct Block *data;
        u8 pad0c[8];
        u8 *output;
        u8 pad18[0x1c];
    };
    int channel;

    for (channel = 0; channel < 3; channel++) {
        struct Handler *handler;
        struct Plane *plane;
        struct Block *data;
        int width, stride;
        u16 *indices;
        u32 *offsets;
        int count, i;

        handler = &((struct Handler *)handlers)[channel];
        data = handler->data;
        plane = &((struct Plane *)decoder)[channel];
        stride = plane->stride;
        width = plane->width;
        indices = plane->indices;
        offsets = plane->offsets;
        count = plane->count;

        for (i = 0; i < count; i++) {
            u8 *out = handler->output + *offsets++;
            int index = *indices++;
            u8 value = data[index].value;
            u8 mode = data[index].mode & 15;
            if (mode == 0) {
                u8 above = (data[index - width].mode & 0x77) ? value : data[index - width].value;
                u8 left = (data[index - 1].mode & 0x77) ? value : data[index - 1].value;
                u8 right = (data[index + 1].mode & 0x77) ? value : data[index + 1].value;
                u8 below = (data[index + width].mode & 0x77) ? value : data[index + width].value;
                fn_801F09D8(out, stride, value, (u8)above, (u8)below, (u8)left, (u8)right);
            } else if (mode == 8) {
                fillMovieDCBlock(out, stride, value);
            } else {
                fn_801F0B88(decoder, out, stride, value, mode, channel);
            }
        }
    }
}
#pragma pop

extern void fn_801F1CB4(MovieBlockDecoder *context, MovieBlockOutput *output, int mode, int type);

extern const u32 lbl_8020E374[2][3];

#pragma push /* fn_801F32F8 context */
#pragma use_lmw_stmw off
/* HVQM4 descriptor-map control flow follows the Pikmin decoder. */
struct MovieMapDecoder {
    MovieBlockComponent planes[3];
    u8 pad00A8[0x60d8 - 0xa8];
    struct MovieBasisReader delta[3];
    u8 pad6114[0x6234 - 0x6114];
    struct MovieBasisReader proc, type;
    u8 pad625C[0x8190 - 0x625c];
    int max, min;
};

struct MovieMapFrame {
    struct MovieMapDecoder *decoder;
    u16 width, height;
};

struct MovieMapPlane {
    int run, previous;
    MovieCodedBlock *block, *row;
    u8 *line, *dst;
    u8 pad18[0x24 - 0x18];
    u16 block_step;
    u32 line_step;
    int map_step, map_row_step;
};

struct MovieMapHandler {
    struct MovieMapPlane planes[3];
};

struct MovieMapRun {
    int status, count;
};
static inline u32 movieMapReadBit(fn_801EFFDC_State *stream)
{
    u32 value;
    int bit;

    if ((bit = stream->bit_index) < 0) {
        value = stream->word = *stream->next_word++;
        bit = 31;
    } else {
        value = stream->word;
    }
    value = (value >> bit) & 1;
    stream->bit_index = bit - 1;
    return value;
}

static inline int movieMapSymbol(struct MovieBasisReader *code)
{
    MovieBlockHuffmanTree *tree = code->table;
    fn_801EFFDC_State *bits = &code->bits;
    int node = tree->root;
    while (node >= 256) {
        node = tree->nodes[movieMapReadBit(bits)][node];
    }
    return tree->nodes[0][node];
}

static inline int movieMapDelta(struct MovieBasisReader *code, int min, int max)
{
    int total = 0, value;
    do {
        value = movieMapSymbol(code);
        total += value;
    } while (!(min < value && value < max));
    return total;
}

static inline int movieMapRunLength(struct MovieBasisReader *code, int range_max)
{
    int ret = 0;
    int num;

    do {
        num = movieMapSymbol(code);
        ret += num;
    } while (num >= range_max);

    return ret;
}

static inline void movieMapSetTop(struct MovieMapHandler *mch)
{
    int i;
    struct MovieMapPlane *pmc;

    for (i = 0; i < 3; i++) {
        pmc = &mch->planes[i];
        pmc->dst = pmc->line;
    }
}

static inline void movieMapNextBlock(struct MovieMapHandler *mch)
{
    int i;
    struct MovieMapPlane *pmc;

    for (i = 0; i < 3; i++) {
        pmc = &mch->planes[i];
        pmc->dst += pmc->block_step;
        pmc->block += pmc->map_step;
    }
}

static inline void movieMapNextRow(struct MovieMapHandler *mch)
{
    int i;
    struct MovieMapPlane *pmc;

    for (i = 0; i < 3; i++) {
        pmc = &mch->planes[i];
        pmc->line += pmc->line_step;
        pmc->block = pmc->row = pmc->row + pmc->map_row_step;
    }
}

static inline void movieMapDecodeDC(struct MovieMapDecoder *ws, struct MovieMapHandler *mch)
{
    int c, i, j;
    int blocks;
    struct MovieMapPlane *pmc;
    u16 *bofsP;

    for (c = 0; c < 3; c++) {
        pmc = &mch->planes[c];
        bofsP = ws->planes[c].indices;
        blocks = ws->planes[c].count;
        for (i = 0; i < blocks; i++) {
            j = *bofsP++;
            pmc->block[j].value = pmc->previous = pmc->previous + movieMapDelta(&ws->delta[c], ws->min, ws->max);
        }
    }
}

static inline void movieMapResetDC(struct MovieMapHandler *mch)
{
    int i;
    struct MovieMapPlane *pmc;

    for (i = 0; i < 3; i++) {
        pmc = &mch->planes[i];
        pmc->previous = 0x7F;
    }
}
/* The presence check and the refill each read the stream cursor. */
static inline void movieMapInitProc(struct MovieBasisReader *code, struct MovieMapRun *flag)
{
    if (((volatile fn_801EFFDC_State *)&code->bits)->next_word) {
        flag->status = movieMapReadBit(&code->bits);
        flag->count = movieMapRunLength(code, 0xFF);
    }
}

static inline int movieMapNextProc(struct MovieBasisReader *code, struct MovieMapRun *flag)
{
    if (flag->count == 0) {
        flag->status ^= 1;
        flag->count = movieMapRunLength(code, 0xFF);
    }
    flag->count--;
    return flag->status;
}

static inline void movieMapInitType(struct MovieBasisReader *code, struct MovieMapRun *flag)
{
    if (((volatile fn_801EFFDC_State *)&code->bits)->next_word) {
        flag->status = movieMapReadBit(&code->bits) << 1;
        flag->status |= movieMapReadBit(&code->bits);
        flag->count = movieMapRunLength(code, 0xFF);
    }
}

static inline int movieMapNextType(struct MovieBasisReader *code, struct MovieMapRun *flag)
{

    if (flag->count == 0) {

        flag->status = lbl_8020E374[movieMapReadBit(&code->bits)][flag->status];
        flag->count = movieMapRunLength(code, 0xFF);
    }
    flag->count--;
    return flag->status;
}

void fn_801F32F8(void *obj, void *mch)
{
    struct MovieMapDecoder *ws = ((struct MovieMapFrame *)obj)->decoder;
    struct MovieMapRun proc;
    struct MovieMapRun type;
    int i, j;

    movieMapInitProc(&ws->proc, &proc);
    movieMapInitType(&ws->type, &type);
    for (j = 0; j < ((struct MovieMapFrame *)obj)->height; j += 8) {
        movieMapSetTop(mch);
        for (i = 0; i < ((struct MovieMapFrame *)obj)->width; i += 8) {
            movieMapNextType(&ws->type, &type);
            if (type.status == 0) {
                movieMapDecodeDC(ws, mch);
                fn_801F1CB4((MovieBlockDecoder *)ws, (MovieBlockOutput *)mch, 0, type.status);
            } else {
                movieMapResetDC(mch);
                fn_801F1CB4((MovieBlockDecoder *)ws, (MovieBlockOutput *)mch, movieMapNextProc(&ws->proc, &proc), type.status);
            }
            movieMapNextBlock(mch);
        }
        movieMapNextRow(mch);
    }
}
#pragma pop

extern void fn_801F32F8(void *, void *);

extern void fn_801F3148(void *, void *);

extern void fn_801F2F40(void *, void *, s32, s32);

extern void fn_801F1B40(u8 *, int, const u8 *, int);

extern void fn_801F1A2C(u8 *, int, const u8 *, int);

extern void fn_801F1908(u8 *, int, const u8 *, int);

extern void fn_801F18E4(u8 *, int, const u8 *, int);

#pragma push /* fn_801F38C0 context */
#pragma use_lmw_stmw off
struct MovieMotionPlane {
    s32 unused0;
    u8 *map;
    s32 unused8;
    u16 map_stride;
    u16 unusedE;
    u16 blocks[4];
    s32 offsets[4];
    u16 stride;
    u16 unused2A;
    s32 size;
    u8 xshift, yshift, map_xstep, map_ystep;
    u8 count, pad[3];
};

struct MovieMotionTree {
    s32 count, root;
    s32 child[2][512];
};

struct MovieMotionStream {
    fn_801EFFDC_State bits;
    struct MovieMotionTree *table;
};

struct MovieMotionDecoder {
    struct MovieMotionPlane planes[3];
    u8 padA8[0x620C-0xA8];
    struct MovieMotionStream dx, dy;
    u8 pad6234[0x819A-0x6234];
    u8 xbits[2], ybits[2];
};

struct MovieMotionImage {
    struct MovieMotionDecoder *decoder;
    u16 width, height;
};

struct MovieMotionHandler {
    s32 run, value;
    u8 *map_x, *map_y, *row, *dst, *ref, *ref0, *ref1;
    u16 xstep, pad;
    s32 rowstep, map_xstep, map_ystep;
};

static inline u32 movieNextBit(struct MovieMotionStream *stream)
{
    u32 word;
    int position = stream->bits.bit_index;

    if (position < 0) {
        word = *stream->bits.next_word++;
        position = 31;
        stream->bits.word = word;
    } else {
        word = stream->bits.word;
    }
    word = (word >> position) & 1;
    stream->bits.bit_index = position - 1;
    return word;
}

static inline int movieSymbol(struct MovieMotionStream *stream)
{
    struct MovieMotionTree *table = stream->table;
    int node = table->root;

    while (node >= 256) {
        u32 direction = movieNextBit(stream);
        node = table->child[direction][node];
    }
    return table->child[0][node];
}

static inline void movieMotion(s32 *value, struct MovieMotionStream *stream, int shift)
{
    int bound = 1 << (shift + 5);
    int delta = (u32)movieSymbol(stream) << shift;
    int i;

    for (i = shift - 1; i >= 0; i--) {
        delta += movieNextBit(stream) << i;
    }
    *value += delta;
    if (*value >= bound) {
        *value -= bound * 2;
    } else if (*value < -bound) {
        *value += bound * 2;
    }
}

static inline void movieInitHandler(struct MovieMotionDecoder *decoder, struct MovieMotionHandler *state, u8 *out, u8 *reference0, u8 *reference1)
{
    int i;

    for (i = 0; i < 3; i++) {
        struct MovieMotionHandler *st = &state[i];
        struct MovieMotionPlane *plane = &decoder->planes[i];
        st->run = 0;
        st->value = 127;
        st->row = out;
        st->ref0 = reference0;
        st->ref1 = reference1;
        st->map_y = st->map_x = plane->map;
        st->xstep = 8 >> plane->xshift;
        st->rowstep = (8 >> plane->yshift) * plane->stride;
        st->map_xstep = plane->map_xstep;
        st->map_ystep = plane->map_stride * plane->map_ystep;
        out += plane->size;
        reference0 += plane->size;
        reference1 += plane->size;
    }
}

static inline void movieResetHandler(struct MovieMotionDecoder *decoder, struct MovieMotionHandler *state, u8 *out)
{
    int i;

    for (i = 0; i < 3; i++) {
        struct MovieMotionHandler *st = &state[i];
        st->row = out;
        st->map_y = st->map_x = decoder->planes[i].map;
        out += decoder->planes[i].size;
    }
}

static inline void movieCompBlock(u8 *dst, int dw, u8 *block, int sw, int oddx, int oddy)
{
    if (oddy) {
        if (oddx) {
            fn_801F1B40(dst, dw, block, sw);
        } else {
            fn_801F1A2C(dst, dw, block, sw);
        }
    } else {
        if (oddx) {
            fn_801F1908(dst, dw, block, sw);
        } else {
            fn_801F18E4(dst, dw, block, sw);
        }
    }
}

static inline void movieMotionComp(struct MovieMotionDecoder *decoder, struct MovieMotionHandler *state, int sx, int sy)
{
    int channel, i, oddx, oddy;
    for (channel = 0; channel < 3; channel++) {
        struct MovieMotionHandler *st;
        struct MovieMotionPlane *plane;
        int px, py;
        u8 *src;
        s32 *offsets;
        int count;

        st = &state[channel];
        plane = &decoder->planes[channel];
        px = sx >> plane->xshift;
        py = sy >> plane->yshift;
        oddx = px & 1;
        oddy = py & 1;
        px >>= 1;
        py >>= 1;
        src = &st->ref[px + py * plane->stride];
        offsets = plane->offsets;
        count = plane->count;
        for (i = 0; i < count; i++) {
            u8 *dst, *block;
            u32 offset = *offsets++;
            dst = st->dst + offset;
            block = src + offset;
            movieCompBlock(dst, plane->stride, block, plane->stride, oddx, oddy);
        }
    }
}

static inline void movieAdvanceBlock(struct MovieMotionHandler *state)
{
    state->dst += state->xstep;
    state->map_x += state->map_xstep * 2;
}

static inline void movieAdvanceBlocks(struct MovieMotionHandler *state)
{
    int i;

    for (i = 0; i < 3; i++) {
        movieAdvanceBlock(&state[i]);
    }
}

static inline void movieAdvanceRow(struct MovieMotionHandler *state)
{
    state->row += state->rowstep;
    state->map_x = state->map_y += state->map_ystep * 2;
}

static inline void movieAdvanceRows(struct MovieMotionHandler *state)
{
    int i;

    for (i = 0; i < 3; i++) {
        movieAdvanceRow(&state[i]);
    }
}

static inline void movieSelectReference(struct MovieMotionHandler *state, int direction)
{
    if (direction == 0) {
        state[0].ref = state[0].ref0;
        state[1].ref = state[1].ref0;
        state[2].ref = state[2].ref0;
    } else {
        state[0].ref = state[0].ref1;
        state[1].ref = state[1].ref1;
        state[2].ref = state[2].ref1;
    }
}

void fn_801F38C0(void *image, void *output, void *reference0, void *reference1)
{
    struct MovieMotionDecoder *decoder = ((struct MovieMotionImage *)image)->decoder;
    struct MovieMotionHandler state[3];
    s32 vx, vy;
    int previous, y, x;
    u8 flags;
    u8 type;
    int reference;

    movieInitHandler(decoder, state, output, reference0, reference1);
    fn_801F32F8(image, state);
    previous = -1;
    movieResetHandler(decoder, state, output);
    for (y = 0; y < ((struct MovieMotionImage *)image)->height; y += 8) {
        state[0].dst = state[0].row;
        state[1].dst = state[1].row;
        state[2].dst = state[2].row;
        for (x = 0; x < ((struct MovieMotionImage *)image)->width; x += 8) {
            flags = state[0].map_x[1];
            type = (flags >> 5) & 3;
            if (type == 0) {
                fn_801F3148(decoder, state);
            } else {
                reference = type - 1;
                if (reference != previous) {
                    previous = reference;
                    movieSelectReference(state, previous);
                    vy = 0;
                    vx = 0;
                }
                movieMotion(&vx, &decoder->dx, decoder->xbits[previous]);
                movieMotion(&vy, &decoder->dy, decoder->ybits[previous]);
                if (((flags >> 4) & 1) == 0) {
                    fn_801F2F40(decoder, state, (x << 1) + vx, (y << 1) + vy);
                } else {
                    movieMotionComp(decoder, state, (x << 1) + vx, (y << 1) + vy);
                }
            }
            movieAdvanceBlocks(state);
        }
        movieAdvanceRows(state);
    }
}
#pragma pop

extern s32 lbl_80336B68[512];

#pragma push /* fn_801F3EB4 context */
/* Isolated MWCC BSS array [512]. */
static u8 *const movieClipTable = lbl_80336928;
/* Isolated MWCC BSS array [16]. */
static s32 *const movieDivTable = lbl_80336B28;
/* Isolated MWCC BSS array [512]. */
static s32 *const movieMCDivTable = lbl_80336B68;

static inline void initMovieClip(void)
{
    int position, value;
    for (position = 0, value = -128; position < 512; position++, value++) {
        movieClipTable[position] = value < 0 ? 0 : value > 255 ? 255 : (u8)value;
    }
}

static inline void initMovieDivision(void)
{
    int i;
    movieDivTable[0] = 0;
    for (i = 1; i < 16; i++) {
        movieDivTable[i] = (4096 / (i << 4)) << 4;
    }
}

void fn_801F3EB4(void)
{
    int i;
    initMovieClip();
    initMovieDivision();
    movieMCDivTable[0] = 0;
    for (i = 1; i < 512; i++) {
        movieMCDivTable[i] = 4096 / i;
    }
}
#pragma pop

void fn_801F40D8(void* decoder, void* format) {
    struct Format {
        u16 width;
        u16 height;
        u8 mode_x;
        u8 mode_y;
    };
    struct Decoder {
        u8 prefix[4];
        struct Format format;
    };
    struct Decoder* dst = decoder;
    struct Format* src = format;

    dst->format.width = src->width;
    dst->format.height = src->height;
    dst->format.mode_x = src->mode_x;
    dst->format.mode_y = src->mode_y;
}

u32 fn_801F40FC(void *decoder)
{
    struct Decoder {
        void *workspace;
        u16 width;
        u16 height;
        u8 mode_x;
        u8 mode_y;
    };
    struct Decoder *state = decoder;
    s32 width = (u32)state->width >> 2;
    s32 chroma_width;
    s32 height;
    s32 chroma_height;
    s32 area;

    chroma_width = state->mode_x == 2 ? width >> 1 : width;
    chroma_width += 2;
    height = (u32)state->height >> 2;
    area = (width + 2) * (height + 2);
    chroma_height = state->mode_y == 2 ? height >> 1 : height;
    return 0x81a0 + 2 * (area + (chroma_width * (chroma_height + 2)) * 2);
}

struct HVQPlaneDesc {
    unsigned char *border;
    unsigned char *data;
    unsigned short blocks_x;
    unsigned short blocks_y;
    unsigned short stride;
    unsigned short rows;
    unsigned short neighbor0;
    unsigned short neighbor1;
    unsigned short neighbor2;
    unsigned short neighbor3;
    int offset0;
    int offset1;
    int offset2;
    int offset3;
    unsigned short width;
    unsigned short height;
    int pixels;
    unsigned char shift_x;
    unsigned char shift_y;
    unsigned char step_x;
    unsigned char step_y;
    unsigned char steps;
    unsigned char pad[3];
};

struct HVQBufferDecoder {
    struct HVQPlaneDesc *work;
    unsigned short width;
    unsigned short height;
    unsigned char mode_x;
    unsigned char mode_y;
};

static inline void setHVQPlaneDesc(struct HVQBufferDecoder *d, int channel,
                                   unsigned char x, unsigned char y)
{
    struct HVQPlaneDesc *p = &d->work[channel];

    p->shift_x = x == 2 ? (unsigned char)1 : (unsigned char)0;
    p->width = d->width >> p->shift_x;
    p->shift_y = y == 2 ? (unsigned char)1 : (unsigned char)0;
    p->height = d->height >> p->shift_y;
    p->pixels = p->width * p->height;
    p->step_x = 2 >> p->shift_x;
    p->step_y = 2 >> p->shift_y;
    p->steps = p->step_x * p->step_y;
    p->blocks_x = d->width / (x * 4);
    p->blocks_y = d->height / (y * 4);
    p->stride = p->blocks_x + 2;
    p->rows = p->blocks_y + 2;
    p->neighbor0 = 0;
    p->neighbor2 = (p->neighbor3 = 1) + (p->neighbor1 = p->stride);
    p->offset0 = 0;
    p->offset2 = (p->offset3 = 4) + (p->offset1 = p->width * 4);
}

void fn_801F4164(void *decoder, void *memory)
{
    struct HVQBufferDecoder *d = decoder;
    struct HVQPlaneDesc *p;
    unsigned char *base = memory;
    unsigned char *next;
    unsigned char *edge;
    int i;
    int n;
    int orientation;
    unsigned int w;
    unsigned int h;

    d->work = memory;
    setHVQPlaneDesc(d, 0, 1, 1);
    setHVQPlaneDesc(d, 1, d->mode_x, d->mode_y);
    setHVQPlaneDesc(d, 2, d->mode_x, d->mode_y);
    w = d->width;
    h = d->height;
    orientation = w >= h;
    base[0x6260] = orientation;
    if (orientation) {
        *(unsigned short *)(base + 0x625c) = 0x46;
        *(unsigned short *)(base + 0x625e) = 0x26;
    }
    else {
        *(unsigned short *)(base + 0x625c) = 0x26;
        *(unsigned short *)(base + 0x625e) = 0x46;
    }
    *(void **)(base + 0x61b0) = base + 0x30c0;
    *(void **)(base + 0x619c) = base + 0x30c0;
    *(void **)(base + 0x61d8) = base + 0x10b0;
    *(void **)(base + 0x61c4) = base + 0x10b0;
    *(void **)(base + 0x6110) = base + 0xa8;
    *(void **)(base + 0x60fc) = base + 0xa8;
    *(void **)(base + 0x60e8) = base + 0xa8;
    *(void **)(base + 0x614c) = base + 0x10b0;
    *(void **)(base + 0x6138) = base + 0x10b0;
    *(void **)(base + 0x6124) = base + 0x10b0;
    *(void **)(base + 0x6188) = base + 0x20b8;
    *(void **)(base + 0x6174) = base + 0x20b8;
    *(void **)(base + 0x6160) = base + 0x20b8;
    *(void **)(base + 0x6230) = base + 0x40c8;
    *(void **)(base + 0x621c) = base + 0x40c8;
    *(void **)(base + 0x6258) = base + 0x50d0;
    *(void **)(base + 0x6244) = base + 0x50d0;
    next = base + 0x81a0;
    p = memory;
    for (i = 0; i < 3; i++, p++) {
        p->border = next;
        p->data = (next + (p->stride * 2)) + 2;
        next += (p->stride * p->rows) * 2;
        edge = p->border;
        for (n = p->stride; n > 0; n--) {
            edge[0] = 0x7f;
            edge[1] = 0xff;
            edge += 2;
        }

        edge = next;
        for (n = p->stride; n > 0; n--) {
            edge -= 2;
            edge[0] = 0x7f;
            edge[1] = 0xff;
        }

        edge = p->border + (p->stride * 2);
        for (n = p->rows - 2; n > 0; n--) {
            edge[0] = 0x7f;
            edge[1] = 0xff;
            edge += p->stride * 2;
        }

        edge = (p->border + (p->stride * 4)) - 2;
        for (n = p->rows - 2; n > 0; n--) {
            edge[0] = 0x7f;
            edge[1] = 0xff;
            edge += p->stride * 2;
        }
    }
}

extern void fn_801F008C(void *);

extern void fn_801F0348(void *);

extern void fn_801F0520(void *, int, int);

extern void fn_801F08C0(void *);

extern void fn_801F17F0(void *, int, void *);

extern void fn_801F001C(MovieTreeReader *, s32, s32);

void fn_801F4828(void *decoder, void *input, void *output)
{
    struct PictureHeader {
        u8 shift;
        u8 mode;
        u16 reserved;
        u16 x;
        u16 y;
        u32 offsets[16];
    };
    struct DecoderState {
        u8 planes_and_workspace[0x60d8];
        MovieTreeReader readers[13];
        fn_801EFFDC_State extra_readers[3];
        u8 workspace[0x8190 - 0x620c];
        u32 low_mask;
        u32 high_mask;
        u8 mode;
    };
    struct DecoderState *state = *(struct DecoderState **)decoder;
    struct PictureHeader *header = input;
    u8 *dst = output;
    u8 *base = (u8 *)(header + 1);
    u32 *table;
    u8 *component;
    int i;

    state->mode = header->mode;
    table = (u32 *)(base + header->offsets[0]);
    if ((state->readers[9].bits.unknown_04 = *table) == 0) {
        state->readers[9].bits.next_word = 0;
    } else {
        state->readers[9].bits.next_word = table + 1;
    }
    state->readers[9].bits.bit_index = -1;

    table = (u32 *)(base + header->offsets[1]);
    if ((state->readers[11].bits.unknown_04 = *table) == 0) {
        state->readers[11].bits.next_word = 0;
    } else {
        state->readers[11].bits.next_word = table + 1;
    }
    state->readers[11].bits.bit_index = -1;

    table = (u32 *)(base + header->offsets[2]);
    if ((state->readers[10].bits.unknown_04 = *table) == 0) {
        state->readers[10].bits.next_word = 0;
    } else {
        state->readers[10].bits.next_word = table + 1;
    }
    state->readers[10].bits.bit_index = -1;

    table = (u32 *)(base + header->offsets[3]);
    if ((state->readers[12].bits.unknown_04 = *table) == 0) {
        state->readers[12].bits.next_word = 0;
    } else {
        state->readers[12].bits.next_word = table + 1;
    }
    state->readers[12].bits.bit_index = -1;

    table = (u32 *)(base + header->offsets[4]);
    if ((state->readers[0].bits.unknown_04 = *table) == 0) {
        state->readers[0].bits.next_word = 0;
    } else {
        state->readers[0].bits.next_word = table + 1;
    }
    state->readers[0].bits.bit_index = -1;

    table = (u32 *)(base + header->offsets[5]);
    if ((state->readers[6].bits.unknown_04 = *table) == 0) {
        state->readers[6].bits.next_word = 0;
    } else {
        state->readers[6].bits.next_word = table + 1;
    }
    state->readers[6].bits.bit_index = -1;

    table = (u32 *)(base + header->offsets[6]);
    if ((state->extra_readers[0].unknown_04 = *table) == 0) {
        state->extra_readers[0].next_word = 0;
    } else {
        state->extra_readers[0].next_word = table + 1;
    }
    state->extra_readers[0].bit_index = -1;

    table = (u32 *)(base + header->offsets[7]);
    if ((state->readers[1].bits.unknown_04 = *table) == 0) {
        state->readers[1].bits.next_word = 0;
    } else {
        state->readers[1].bits.next_word = table + 1;
    }
    state->readers[1].bits.bit_index = -1;

    table = (u32 *)(base + header->offsets[8]);
    if ((state->readers[7].bits.unknown_04 = *table) == 0) {
        state->readers[7].bits.next_word = 0;
    } else {
        state->readers[7].bits.next_word = table + 1;
    }
    state->readers[7].bits.bit_index = -1;

    table = (u32 *)(base + header->offsets[9]);
    if ((state->extra_readers[1].unknown_04 = *table) == 0) {
        state->extra_readers[1].next_word = 0;
    } else {
        state->extra_readers[1].next_word = table + 1;
    }
    state->extra_readers[1].bit_index = -1;

    table = (u32 *)(base + header->offsets[10]);
    if ((state->readers[2].bits.unknown_04 = *table) == 0) {
        state->readers[2].bits.next_word = 0;
    } else {
        state->readers[2].bits.next_word = table + 1;
    }
    state->readers[2].bits.bit_index = -1;

    table = (u32 *)(base + header->offsets[11]);
    if ((state->readers[8].bits.unknown_04 = *table) == 0) {
        state->readers[8].bits.next_word = 0;
    } else {
        state->readers[8].bits.next_word = table + 1;
    }
    state->readers[8].bits.bit_index = -1;

    table = (u32 *)(base + header->offsets[12]);
    if ((state->extra_readers[2].unknown_04 = *table) == 0) {
        state->extra_readers[2].next_word = 0;
    } else {
        state->extra_readers[2].next_word = table + 1;
    }
    state->extra_readers[2].bit_index = -1;

    table = (u32 *)(base + header->offsets[13]);
    if ((state->readers[3].bits.unknown_04 = *table) == 0) {
        state->readers[3].bits.next_word = 0;
    } else {
        state->readers[3].bits.next_word = table + 1;
    }
    state->readers[3].bits.bit_index = -1;

    table = (u32 *)(base + header->offsets[14]);
    if ((state->readers[4].bits.unknown_04 = *table) == 0) {
        state->readers[4].bits.next_word = 0;
    } else {
        state->readers[4].bits.next_word = table + 1;
    }
    state->readers[4].bits.bit_index = -1;

    table = (u32 *)(base + header->offsets[15]);
    if ((state->readers[5].bits.unknown_04 = *table) == 0) {
        state->readers[5].bits.next_word = 0;
    } else {
        state->readers[5].bits.next_word = table + 1;
    }
    state->readers[5].bits.bit_index = -1;



    fn_801F001C(&state->readers[9], 0, 0);
    fn_801F001C(&state->readers[11], 0, 0);
    fn_801F001C(&state->readers[0], 1, header->shift);
    fn_801F001C(&state->readers[6], 0, 2);
    state->low_mask = 0x7fU << header->shift;
    state->high_mask = 0xffffff80U << header->shift;
    fn_801F008C(state);
    fn_801F0348(state);
    fn_801F0520(state, header->x, header->y);
    fn_801F08C0(state);

    i = 0;
    component = (u8 *)state;
    for (; i < 3; ++i) {
        fn_801F17F0(state, i, dst);
        dst += *(u32 *)(component + 0x2c);
        component += 0x38;
    }
}

extern void fn_801F4CA0(void *, void *, void *, void *, void *);

void fn_801F4C7C(void* header, void* input, void* output, void* previous)
{
    fn_801F4CA0(header, input, output, previous, output);
}

extern void fn_801F38C0(void *, void *, void *, void *);

void fn_801F4CA0(void *decoder, void *input, void *output, void *previous, void *next)
{
#pragma push
#pragma use_lmw_stmw off
    struct PictureHeader {
        u8 shift, mode, field2, field3, field4, field5;
        u8 reserved[2];
        u32 offsets[17];
    };
    struct DecoderState {
        u8 planes_and_workspace[0x60d8];
        MovieTreeReader readers[13];
        fn_801EFFDC_State extraReaders[3];
        MovieTreeReader motionReaders[4];
        u8 workspace[0x8190 - 0x625c];
        u32 lowMask, highMask;
        u8 mode, shift, field2, field4, field3, field5;
    };
    struct DecoderState *state = *(struct DecoderState **)decoder;
    struct PictureHeader *header = input;
    u8 *base = (u8 *)(header + 1);
    u32 *table;
    state->mode = header->mode;
    state->shift = header->shift;
    state->field2 = header->field2;
    state->field3 = header->field3;
    state->field4 = header->field4;
    state->field5 = header->field5;

#define INIT_MOVIE_READER(bits, entry) \
    do { \
        table = (u32 *)(base + header->offsets[entry]); \
        if (((bits).unknown_04 = *table) == 0) { \
            (bits).next_word = 0; \
        } else { \
            (bits).next_word = table + 1; \
        } \
        (bits).bit_index = -1; \
    } while (0)
    INIT_MOVIE_READER(state->readers[9].bits, 0);
    INIT_MOVIE_READER(state->readers[11].bits, 1);
    INIT_MOVIE_READER(state->readers[10].bits, 2);
    INIT_MOVIE_READER(state->readers[12].bits, 3);
    INIT_MOVIE_READER(state->readers[0].bits, 4);
    INIT_MOVIE_READER(state->readers[6].bits, 5);
    INIT_MOVIE_READER(state->extraReaders[0], 6);
    INIT_MOVIE_READER(state->readers[1].bits, 7);
    INIT_MOVIE_READER(state->readers[7].bits, 8);
    INIT_MOVIE_READER(state->extraReaders[1], 9);
    INIT_MOVIE_READER(state->readers[2].bits, 10);
    INIT_MOVIE_READER(state->readers[8].bits, 11);
    INIT_MOVIE_READER(state->extraReaders[2], 12);
    INIT_MOVIE_READER(state->motionReaders[0].bits, 13);
    INIT_MOVIE_READER(state->motionReaders[1].bits, 14);
    INIT_MOVIE_READER(state->motionReaders[3].bits, 15);
    INIT_MOVIE_READER(state->motionReaders[2].bits, 16);
#undef INIT_MOVIE_READER

    fn_801F001C(&state->readers[9], 0, 0);
    fn_801F001C(&state->readers[11], 0, 0);
    fn_801F001C(&state->readers[0], 1, header->shift);
    fn_801F001C(&state->readers[6], 0, 2);
    fn_801F001C(&state->motionReaders[0], 1, 0);
    fn_801F001C(&state->motionReaders[3], 0, 0);
    state->lowMask = 0x7fU << header->shift;
    state->highMask = 0xffffff80U << header->shift;
    fn_801F38C0(decoder, output, previous, next);
}
#pragma pop

typedef struct MovieADPCMState {
    u8 *src;
    short *dst;
    short sample;
    u8 high_nibble;
    u8 index;
    u32 reserved;
    short *begin;
    short *end;
} MovieADPCMState;

extern int lbl_80256EA0[89][8];

extern u8 lbl_802579C0[89][8];

void fn_801F5128(u8 *src, short *dst, int channels, u32 mode, u32 count, MovieADPCMState *state)
{
    u8 code;
    short *begin, *end;
    u8 header;
    short initial;
    if (src == 0) {
        return;
    }
    begin = state[0].begin;
    end = state[0].end;
    if (channels == 2) {
        int sample;
        int index;
        int sample2;
        int index2;
        int magnitude;
        if (mode == 1) {
            header = src[1];
            state[0].sample = (src[0] << 8) | (header & 0x80);
            state[0].index = header & 0x7f;
            header = src[3];
            state[1].sample = (src[2] << 8) | (header & 0x80);
            state[1].index = header & 0x7f;
            src += 4;
            dst[1] = state[0].sample;
            dst[0] = state[1].sample;
            dst += 2;
            if (dst >= end) {
                dst = begin;
            }
            --count;
        } else if (mode == 3) {
            state[0].sample = (src[0] << 8) | src[1];
            state[0].index = src[2];
            state[1].sample = (src[3] << 8) | src[4];
            state[1].index = src[5];
            src += 6;
            dst[1] = state[0].sample;
            dst[0] = state[1].sample;
            dst += 2;
            if (dst >= end) {
                dst = begin;
            }
            --count;
        }
        sample = state[0].sample;
        index = state[0].index;
        sample2 = state[1].sample;
        index2 = state[1].index;
        while (count--) {
            code = *src++;
            magnitude = (code >> 4) & 7;
            if ((code & 0x80) == 0) {
                sample += lbl_80256EA0[index][magnitude];
                if (sample > 32767) {
                    sample = 32767;
                }
            } else {
                sample -= lbl_80256EA0[index][magnitude];
                if (sample < -32768) {
                    sample = -32768;
                }
            }
            index = lbl_802579C0[index][magnitude];
            magnitude = code & 7;
            if ((code & 8) == 0) {
                sample2 += lbl_80256EA0[index2][magnitude];
                if (sample2 > 32767) {
                    sample2 = 32767;
                }
            } else {
                sample2 -= lbl_80256EA0[index2][magnitude];
                if (sample2 < -32768) {
                    sample2 = -32768;
                }
            }
            index2 = lbl_802579C0[index2][magnitude];
            dst[1] = sample;
            dst[0] = sample2;
            dst += 2;
            if (dst >= end) {
                dst = begin;
            }
        }
        state[0].sample = sample;
        state[0].index = index;
        state[1].sample = sample2;
        state[1].index = index2;
        state[0].src = src;
        state[1].src = src;
        state[0].dst = dst;
        state[1].dst = dst;
    } else {
        int sample;
        int index;
        int magnitude;
        if (mode == 1) {
            header = src[1];
            state[0].sample = (src[0] << 8) | (header & 0x80);
            state[0].index = header & 0x7f;
            src += 2;
            initial = state[0].sample;
            dst[1] = initial;
            dst[0] = initial;
            dst += 2;
            if (dst >= end) {
                dst = begin;
            }
            --count;
        } else if (mode == 3) {
            state[0].sample = (src[0] << 8) | src[1];
            state[0].index = src[2];
            src += 3;
            initial = state[0].sample;
            dst[1] = initial;
            dst[0] = initial;
            dst += 2;
            if (dst >= end) {
                dst = begin;
            }
            --count;
        }
        sample = state[0].sample;
        index = state[0].index;
        while (count != 0) {
            code = *src++;
            magnitude = (code >> 4) & 7;
            if ((code & 0x80) == 0) {
                sample += lbl_80256EA0[index][magnitude];
                if (sample > 32767) {
                    sample = 32767;
                }
            } else {
                sample -= lbl_80256EA0[index][magnitude];
                if (sample < -32768) {
                    sample = -32768;
                }
            }
            index = lbl_802579C0[index][magnitude];
            dst[1] = sample;
            dst[0] = sample;
            dst += 2;
            if (dst >= end) {
                dst = begin;
            }
            if (count == 1) {
                break;
            }
            magnitude = code & 7;
            if ((code & 8) == 0) {
                sample += lbl_80256EA0[index][magnitude];
                if (sample > 32767) {
                    sample = 32767;
                }
            } else {
                sample -= lbl_80256EA0[index][magnitude];
                if (sample < -32768) {
                    sample = -32768;
                }
            }
            index = lbl_802579C0[index][magnitude];
            dst[1] = sample;
            dst[0] = sample;
            dst += 2;
            if (dst >= end) {
                dst = begin;
            }
            count -= 2;
        }
        state[0].sample = sample;
        state[0].index = index;
        state[0].src = src;
        state[0].dst = dst;
    }
}











/* Derive the XF vertex specification from the cached vertex descriptors. */
void fn_801E85D8(void) {
    u32 colors, normals, texcoords;
    u32 lo = *(u32*)(gx + 0x14);
    u32 hi;

    colors = ((lo >> 13) & 3) ? 1 : 0;
    colors += ((lo >> 15) & 3) ? 1 : 0;
    normals = gx[0x41d] ? 2 : (gx[0x41c] ? 1 : 0);
    hi = *(u32*)(gx + 0x18);
    texcoords = ((hi & 3) ? 1 : 0);
    texcoords += (((hi >> 2) & 3) ? 1 : 0);
    texcoords += (((hi >> 4) & 3) ? 1 : 0);
    texcoords += (((hi >> 6) & 3) ? 1 : 0);
    texcoords += (((hi >> 8) & 3) ? 1 : 0);
    texcoords += (((hi >> 10) & 3) ? 1 : 0);
    texcoords += (((hi >> 12) & 3) ? 1 : 0);
    texcoords += (((hi >> 14) & 3) ? 1 : 0);
    GXFIFO.u8 = 0x10;
    GXFIFO.u32 = 0x1008;
    GXFIFO.u32 = colors | (normals << 2) | (texcoords << 4);
    *(u16*)(gx + 2) = 1;
}

extern volatile PPCWGPipe fn_801E8DF4_fifo : 0xCC008000;
extern void fn_801E85D8(void);

/* Emit the cached vertex descriptors, then update the vertex specification. */
void fn_801E8DF4(void) {
    fn_801E8DF4_fifo.u8 = 8;
    fn_801E8DF4_fifo.u8 = 0x50;
    fn_801E8DF4_fifo.u32 = *(u32*)(gx + 0x14);
    fn_801E8DF4_fifo.u8 = 8;
    fn_801E8DF4_fifo.u8 = 0x60;
    fn_801E8DF4_fifo.u32 = *(u32*)(gx + 0x18);
    fn_801E85D8();
}



/* Flush dirty vertex-attribute formats to the command processor. */
void fn_801E9828(void) {
    u8* state = gx;
    u32 offset;
    u8 i;
    for (i = 0, offset = 0; i < 8; offset += 4, ++i) {
        if (state[0x4F3] & (1 << i)) {
            GXFIFO.u8 = 8;
            GXFIFO.u8 = 0x70 | i;
            GXFIFO.u32 = *(u32*)(gx + offset + 0x1C);
            GXFIFO.u8 = 8;
            GXFIFO.u8 = 0x80 | i;
            GXFIFO.u32 = *(u32*)(gx + offset + 0x3C);
            GXFIFO.u8 = 8;
            GXFIFO.u8 = 0x90 | i;
            GXFIFO.u32 = *(u32*)(gx + offset + 0x5C);
        }
    }
    gx[0x4F3] = 0;
}

typedef signed long long fn_801E9FE0_Time;

extern fn_801E9FE0_Time fn_801C3FC0(void);

extern volatile u16* __memReg;

extern volatile u32 __GXAbortPI[16] : 0xCC003000;

extern inline u32 fn_801E9FE0_readCounter(volatile u16* high, volatile u16* low) {
    u32 hi, lo, previousHi;
    hi = *high;
    do {
        previousHi = hi;
        hi = *high;
        lo = *low;
    } while (hi != previousHi);
    return (hi << 16) | lo;
};

extern inline void fn_801E9FE0_wait(u32 clocks) {
    fn_801E9FE0_Time start = fn_801C3FC0();
    while (fn_801C3FC0() - start <= clocks / 4) {}
};

extern inline void fn_801E9FE0_waitIdle(void) {
    u32 lastCount, count;
    lastCount = fn_801E9FE0_readCounter(__memReg + 0x27, __memReg + 0x28);
    do {
        count = lastCount;
        fn_801E9FE0_wait(32);
        lastCount = fn_801E9FE0_readCounter(__memReg + 0x27, __memReg + 0x28);
    } while (lastCount != count);
};

void fn_801E9FE0(void) {
    if (gx[0x4F2] && fn_801E85D0()) {
        fn_801E9FE0_waitIdle();
    }
    __GXAbortPI[6] = 1;
    fn_801E9FE0_wait(200);
    __GXAbortPI[6] = 0;
    fn_801E9FE0_wait(20);
}


extern void __GXCleanGPFifo(void);

void fn_801EA14C(void) {
    if (gx[0x4F2] && fn_801E85D0()) {
        fn_801E9FE0_waitIdle();
    }
    __GXAbortPI[6] = 1;
    fn_801E9FE0_wait(200);
    __GXAbortPI[6] = 0;
    fn_801E9FE0_wait(20);
    __GXCleanGPFifo();
}

extern volatile PPCWGPipe fn_801EA2BC_fifo : 0xCC008000;



extern u8 lbl_803386D8;



extern void fn_801C3D24(OSThreadQueue* queue);

extern void fn_801E9F84(void);

/* GXDrawDone — adapted from TWW GXMisc.c, CC0-1.0. */
void fn_801EA2BC(void) {
    u8 padding[8];
    BOOL restore;
    restore = fn_801C0D3C();
    fn_801EA2BC_fifo.u8 = 0x61;
    fn_801EA2BC_fifo.u32 = 0x45000002;
    fn_801E9F84();
    lbl_803386D8 = 0;
    fn_801C0D64(restore);
    restore = fn_801C0D3C();
    while (lbl_803386D8 == 0) {
        fn_801C3D24(&lbl_803386DC);
    }
    fn_801C0D64(restore);
}



void fn_801EA33C(void)
{
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *(u32*)(gx + 0x1DC);
    *(u16*)(gx + 2) = 0;
}

/* GXPokeBlendMode: operation order from zeldaret/tww GXMisc.c,
 * revision 8b93b372dc8e841f12ddfb7e0215626f62b05417 (CC0-1.0).
 * Integer parameters preserve the SDK enum ABI (-enum int). */
void fn_801EA3A4(int mode, int srcFactor, int destFactor, int op)
{
    u32 reg;

    reg = __peReg[1];
    reg = (reg & ~1u) | (u32)((mode == 1) || (mode == 3));
    reg = (reg & ~0x800u) | ((u32)(mode == 3) << 11);
    reg = (reg & ~2u) | ((u32)(mode == 2) << 1);
    reg = (reg & ~0xF000u) | ((u32)op << 12);
    reg = (reg & ~0x700u) | ((u32)srcFactor << 8);
    reg = (reg & ~0xE0u) | ((u32)destFactor << 5);
    reg = (reg & ~0xFF000000u) | (0x41u << 24);
    __peReg[1] = reg;
}

/* Dispatch dirty GX state in dependency order, then clear the flags. */
extern void fn_801EC5C0(void);
extern void fn_801ECEDC(void);
extern void fn_801EAA40(void);
extern void fn_801E8DF4(void);
extern void fn_801E9828(void);
extern void fn_801E8E48(void);

void fn_801EA6B4(void)
{
    if (*(u32*)(gx + 0x4F4) & 1) {
        fn_801EC5C0();
    }
    if (*(u32*)(gx + 0x4F4) & 2) {
        fn_801ECEDC();
    }
    if (*(u32*)(gx + 0x4F4) & 4) {
        fn_801EAA40();
    }
    if (*(u32*)(gx + 0x4F4) & 8) {
        fn_801E8DF4();
    }
    if (*(u32*)(gx + 0x4F4) & 0x10) {
        fn_801E9828();
    }
    if (*(u32*)(gx + 0x4F4) & 0x18) {
        fn_801E8E48();
    }
    *(u32*)(gx + 0x4F4) = 0;
}

void fn_801EA844(void)
{
    u32 i;
    u16 count = *(u16*)(gx + 4);
    u32 size = count * *(u16*)(gx + 6);
    (*(volatile u8*)0xCC008000) = 0x98;
    (*(volatile u16*)0xCC008000) = count;
    for (i = 0; i < size; i += 4) {
        (*(volatile u32*)0xCC008000) = 0;
    }
    *(u16*)(gx + 2) = 1;
}



void fn_801EA8CC(u8 width, int texOffsets)
{
    u8* state = gx;
    *(u32*)(state + 0x7C) = (*(u32*)(state + 0x7C) & ~0xFFUL) | width;
    *(u32*)(state + 0x7C) = (*(u32*)(state + 0x7C) & ~0x70000UL) | ((u32)texOffsets << 16);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *(u32*)(state + 0x7C);
    *(u16*)(state + 2) = 0;
}

/* GXSetPointSize pattern — TWW GXGeometry.c, CC0-1.0. */
void fn_801EA914(u8 size, int offsets)
{
    u8* state = gx;
    *(u32*)(state + 0x7C) = (*(u32*)(state + 0x7C) & ~0xFF00UL) | ((u32)size << 8);
    *(u32*)(state + 0x7C) = (*(u32*)(state + 0x7C) & ~0x380000UL) | ((u32)offsets << 19);
    (*(volatile PPCWGPipe*)0xCC008000).u8 = 0x61;
    (*(volatile PPCWGPipe*)0xCC008000).u32 = *(u32*)(state + 0x7C);
    *(u16*)(state + 2) = 0;
}



void fn_801EAA40(void)
{
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *(u32*)(gx + 0x204);
    *(u16*)(gx + 2) = 0;
}

/* Display-copy Y scale and output line count; reconstructed from original bytes. */

extern f32 lbl_80339A88;


u32 fn_801EADA4(f32 scale)
{
    u32 yscale;
    u32 height;
    u32 lines;
    u32 odd;
    GXBool enable;
    yscale = func_801B3124(lbl_80339A88 / scale) & 0x1ff;
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = yscale | 0x4e000000;
    *(u16*)(gx + 2) = 0;
    enable = yscale != 256;
    *(u32*)(gx + 0x1ec) = (*(u32*)(gx + 0x1ec) & ~0x400UL) | ((u32)enable << 10);
    height = ((*(u32*)(gx + 0x1e4) >> 10) & 0x3ff) + 1;
    lines = ((height - 1) * 256) / yscale + 1;
    odd = yscale;
    if (yscale > 128 && yscale < 256) {
        while (!(odd & 1)) odd >>= 1;
        if (height % odd == 0) ++lines;
    }
    if (lines > 1024) lines = 1024;
    return lines;
}

extern volatile PPCWGPipe fn_801EB118_fifo : 0xCC008000;

void fn_801EB118(void* destination, GXBool clear)
{
    u32 reg, address;
    GXBool restore;
    if (clear) {
        reg = *(u32*)(gx + 0x1D8);
        reg = (reg & ~1UL) | 1;
        reg = (reg & ~0xEUL) | 0xE;
        fn_801EB118_fifo.u8 = 0x61;
        fn_801EB118_fifo.u32 = reg;
        reg = *(u32*)(gx + 0x1D0);
        fn_801EB118_fifo.u8 = 0x61;
        fn_801EB118_fifo.u32 = reg & ~3UL;
    }
    restore = 0;
    if (clear || (*(u32*)(gx + 0x1DC) & 7) == 3) {
        reg = *(u32*)(gx + 0x1DC);
        if (((reg >> 6) & 1) == 1) {
            fn_801EB118_fifo.u8 = 0x61;
            fn_801EB118_fifo.u32 = reg & ~0x40UL;
            restore = 1;
        }
    }
    fn_801EB118_fifo.u8 = 0x61;
    fn_801EB118_fifo.u32 = *(u32*)(gx + 0x1E0);
    fn_801EB118_fifo.u8 = 0x61;
    fn_801EB118_fifo.u32 = *(u32*)(gx + 0x1E4);
    fn_801EB118_fifo.u8 = 0x61;
    fn_801EB118_fifo.u32 = *(u32*)(gx + 0x1E8);
    address = (u32)destination >> 5;
    address = (address & 0xFFFFFFUL) | 0x4B000000UL;
    fn_801EB118_fifo.u8 = 0x61;
    fn_801EB118_fifo.u32 = address;
    *(u32*)(gx + 0x1EC) = (*(u32*)(gx + 0x1EC) & ~0x800UL) | (clear << 11);
    *(u32*)(gx + 0x1EC) = (*(u32*)(gx + 0x1EC) & ~0x4000UL) | 0x4000;
    *(u32*)(gx + 0x1EC) = (*(u32*)(gx + 0x1EC) & 0xFFFFFFUL) | 0x52000000UL;
    fn_801EB118_fifo.u8 = 0x61;
    fn_801EB118_fifo.u32 = *(u32*)(gx + 0x1EC);
    if (clear) {
        fn_801EB118_fifo.u8 = 0x61;
        fn_801EB118_fifo.u32 = *(u32*)(gx + 0x1D8);
        fn_801EB118_fifo.u8 = 0x61;
        fn_801EB118_fifo.u32 = *(u32*)(gx + 0x1D0);
    }
    if (restore) {
        fn_801EB118_fifo.u8 = 0x61;
        fn_801EB118_fifo.u32 = *(u32*)(gx + 0x1DC);
    }
    *(u16*)(gx + 2) = 0;
}

extern void fn_801EC060(GXTexObj* obj, GXTexRegion* region, int map);

/* Texture-region callback wrapper, reconstructed from the original assembly. */
void fn_801EC1F8(GXTexObj* obj, int map)
{
    GXTexRegion* region;
    region = (*(GXTexRegion* (**)(GXTexObj*, int))(gx + 0x410))(obj, map);
    fn_801EC060(obj, region, map);
}

void fn_801EC24C(void* obj, void* palette, unsigned int format, unsigned short count) {
    volatile u32* words = (volatile u32*)obj;
    words[0] = 0;
    words[0] = (words[0] & ~0xC00UL) | (format << 10);
    words[1] = (words[1] & ~0x1FFFFFUL) | (((u32)palette & 0x3FFFFFFFUL) >> 5);
    words[1] = (words[1] & 0xFFFFFFUL) | 0x64000000UL;
    *(u16*)((u8*)obj + 8) = count;
}

/* __GXSetSUTexRegs — adapted from TWW GXTexture.c (CC0-1.0),
 * revision 8b93b372dc8e841f12ddfb7e0215626f62b05417. */
void fn_801EC5C0(void) {
    typedef struct {
        u8 pad0[0x100];
        u32 tref[8];
        u32 iref;
        u8 pad1[0x204 - 0x124];
        u32 genMode;
        u8 pad2[0x49C - 0x208];
        u32 texmapId[16];
        u32 tcsManEnab;
        u32 tevTcEnab;
    } SUTexState;
    extern void fn_801EC508(u32 texImgIndex, u32 setUpRegIndex);
    u32 i;
    u32 b;
    u32 a;
    u32 c;
    u32 d;
    u32 stackFiller;
    if (((SUTexState*)gx)->tcsManEnab != 0xff) {
        a = ((((SUTexState*)gx)->genMode >> 10) & 15) + 1;
        b = (((SUTexState*)gx)->genMode >> 16) & 7;
        for (i = 0; i < b; i++) {
            switch (i) {
            case 0:
                c = ((SUTexState*)gx)->iref & 7;
                d = (((SUTexState*)gx)->iref >> 3) & 7;
                break;
            case 1:
                c = (((SUTexState*)gx)->iref >> 6) & 7;
                d = (((SUTexState*)gx)->iref >> 9) & 7;
                break;
            case 2:
                c = (((SUTexState*)gx)->iref >> 12) & 7;
                d = (((SUTexState*)gx)->iref >> 15) & 7;
                break;
            case 3:
                c = (((SUTexState*)gx)->iref >> 18) & 7;
                d = (((SUTexState*)gx)->iref >> 21) & 7;
                break;
            }
            if (!(((SUTexState*)gx)->tcsManEnab & (1 << d))) {
                fn_801EC508(c, d);
            }
        }
        for (i = 0; i < a; i++) {
            u32* g = &((SUTexState*)gx)->tref[i / 2];
            c = ((SUTexState*)gx)->texmapId[i] & ~0x100;
            if (i & 1) {
                d = (*g >> 15) & 7;
            } else {
                d = (*g >> 3) & 7;
            }
            if (c != 0xff && !(((SUTexState*)gx)->tcsManEnab & (1 << d)) &&
                ((SUTexState*)gx)->tevTcEnab & (1 << i)) {
                fn_801EC508(c, d);
            }
        }
    }
}

/* GXSetIndTexMtx — TWW GXBump.c (CC0-1.0), revision
 * 8b93b372dc8e841f12ddfb7e0215626f62b05417. */
extern const f32 lbl_80339B38;

void fn_801ECA18(int mtxID, f32 offset[6], s8 scale_exp)
{
    u32 val;
    u32 field;
    f32 mtx2[6];
    u32 stack_padding[6];

    scale_exp += 17;
    switch (mtxID) {
    case 1: case 2: case 3:
        val = mtxID - 1;
        break;
    case 5: case 6: case 7:
        val = mtxID - 5;
        break;
    case 9: case 10: case 11:
        val = mtxID - 9;
        break;
    case 4: case 8: default:
        val = 0;
    }

    field = 0;
    field = (s32)(lbl_80339B38 * offset[0]) & 0x7FF;
    field = (field & ~0x3FF800UL) | (((u32)(s32)(lbl_80339B38 * offset[3]) << 11) & 0x3FF800UL);
    field = (field & ~0xC00000UL) | (((scale_exp >> 0) & 3) << 22);
    field = (field & 0xFFFFFFUL) | ((val * 3 + 6) << 24);
    fn_801EC97C_fifo.u8 = 0x61;
    fn_801EC97C_fifo.s32 = field;

    field = 0;
    field = (s32)(lbl_80339B38 * offset[1]) & 0x7FF;
    field = (field & ~0x3FF800UL) | (((u32)(s32)(lbl_80339B38 * offset[4]) << 11) & 0x3FF800UL);
    field = (field & ~0xC00000UL) | (((scale_exp >> 2) & 3) << 22);
    field = (field & 0xFFFFFFUL) | ((val * 3 + 7) << 24);
    fn_801EC97C_fifo.u8 = 0x61;
    fn_801EC97C_fifo.s32 = field;

    field = 0;
    field = (s32)(lbl_80339B38 * offset[2]) & 0x7FF;
    field = (field & ~0x3FF800UL) | (((u32)(s32)(lbl_80339B38 * offset[5]) << 11) & 0x3FF800UL);
    field = (field & ~0xC00000UL) | (((scale_exp >> 4) & 3) << 22);
    field = (field & 0xFFFFFFUL) | ((val * 3 + 8) << 24);
    fn_801EC97C_fifo.u8 = 0x61;
    fn_801EC97C_fifo.s32 = field;
    *(u16*)(gx + 2) = 0;
}

void fn_801ECB78(int stage, int scaleS, int scaleT)
{
    u8* data;
    switch (stage) {
    case 0:
        data = gx;
        *(u32*)(data + 0x128) = (*(u32*)(data + 0x128) & ~0xFUL) | ((u32)scaleS << 0);
        *(u32*)(data + 0x128) = (*(u32*)(data + 0x128) & ~0xF0UL) | ((u32)scaleT << 4);
        *(u32*)(data + 0x128) = (*(u32*)(data + 0x128) & 0xFFFFFFUL) | 0x25000000UL;
        fn_801EC97C_fifo.u8 = 0x61;
        fn_801EC97C_fifo.u32 = *(u32*)(data + 0x128);
        break;
    case 1:
        data = gx;
        *(u32*)(data + 0x128) = (*(u32*)(data + 0x128) & ~0xF00UL) | ((u32)scaleS << 8);
        *(u32*)(data + 0x128) = (*(u32*)(data + 0x128) & ~0xF000UL) | ((u32)scaleT << 12);
        *(u32*)(data + 0x128) = (*(u32*)(data + 0x128) & 0xFFFFFFUL) | 0x25000000UL;
        fn_801EC97C_fifo.u8 = 0x61;
        fn_801EC97C_fifo.u32 = *(u32*)(data + 0x128);
        break;
    case 2:
        data = gx;
        *(u32*)(data + 0x12C) = (*(u32*)(data + 0x12C) & ~0xFUL) | ((u32)scaleS << 0);
        *(u32*)(data + 0x12C) = (*(u32*)(data + 0x12C) & ~0xF0UL) | ((u32)scaleT << 4);
        *(u32*)(data + 0x12C) = (*(u32*)(data + 0x12C) & 0xFFFFFFUL) | 0x26000000UL;
        fn_801EC97C_fifo.u8 = 0x61;
        fn_801EC97C_fifo.u32 = *(u32*)(data + 0x12C);
        break;
    case 3:
        data = gx;
        *(u32*)(data + 0x12C) = (*(u32*)(data + 0x12C) & ~0xF00UL) | ((u32)scaleS << 8);
        *(u32*)(data + 0x12C) = (*(u32*)(data + 0x12C) & ~0xF000UL) | ((u32)scaleT << 12);
        *(u32*)(data + 0x12C) = (*(u32*)(data + 0x12C) & 0xFFFFFFUL) | 0x26000000UL;
        fn_801EC97C_fifo.u8 = 0x61;
        fn_801EC97C_fifo.u32 = *(u32*)(data + 0x12C);
        break;
    }
    *(u16*)(gx + 2) = 0;
}

void fn_801ECE30(int stage)
{
    extern void fn_801EC97C(int tevStage, int texStage, int texFmt,
                           int biasSel, int mtxID, int wrapS, int wrapT,
                           u8 addPrev, u8 utcLod, int alphaSel);
    fn_801EC97C(stage, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void fn_801ED0E0(int stage, int op, int bias, int scale, GXBool clamp, int out_reg)
{
    struct ColorOpState { u8 pad[0x130]; u32 color[16]; };
    struct ColorOpState* state = (struct ColorOpState*)gx;
    u32 before;
    u32 reg;
    before = state->color[stage];
    reg = before;
    reg = __rlwimi(reg, (u8)op, 18, 13, 13);
    if (op <= 1) {
        reg = __rlwimi(reg, scale, 20, 10, 11);
        reg = __rlwimi(reg, bias, 16, 14, 15);
    } else {
        reg = __rlwimi(reg, op, 19, 10, 11);
        reg = __rlwimi(reg, 3, 16, 14, 15);
    }
    reg = __rlwimi(reg, clamp, 19, 12, 12);
    reg = __rlwimi(reg, out_reg, 22, 8, 9);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg;
    state = (struct ColorOpState*)gx;
    state->color[stage] = reg;
    *(u16*)(gx + 2) = 0;
}

/* GXSetTevSwapMode — TWW GXTev.c, CC0-1.0; canonical symbol preserved. */
void fn_801ED288(int stage, int rasSel, int texSel) {
    u32* reg = (u32*)(gx + 0x170 + stage * 4);
    *reg = (*reg & ~3UL) | rasSel;
    *reg = (*reg & ~12UL) | (texSel << 2);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = *reg;
    *(u16*)(gx + 2) = 0;
}

/* GXSetZTexture: Wind Waker GXTev.c structure, reconstructed BP fields.
 * Donor revision 8b93b372dc8e841f12ddfb7e0215626f62b05417, CC0-1.0. */
void fn_801ED3C8(int op, GXTexFmt format, u32 bias) {
    u32 val1;
    u32 val2;
    u32 val3;

    val1 = bias & 0x00FFFFFFUL;
    val1 = (val1 & 0x00FFFFFFUL) | 0xF4000000UL;
    val2 = 0;
    switch (format) {
    case GX_TF_Z8:
        val3 = 0;
        break;
    case GX_TF_Z16:
        val3 = 1;
        break;
    case GX_TF_Z24X8:
        val3 = 2;
        break;
    default:
        val3 = 2;
        break;
    }
    val2 = (val2 & ~3UL) | val3;
    val2 = (val2 & ~12UL) | ((u32)op << 2);
    val2 = (val2 & 0x00FFFFFFUL) | 0xF5000000UL;
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = val1;
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = val2;
    *(u16*)(gx + 2) = 0;
}

/* GXSetNumTevStages — TWW GXTev.c, CC0-1.0. */
void fn_801ED624(u8 count) {
    u8* state = gx;
    *(u32*)(state + 0x204) = (*(u32*)(state + 0x204) & ~0x3C00UL) |
                         (((u32)count - 1) << 10);
    *(u32*)(state + 0x4F4) |= 4;
}

/* Blend/subtract/logic mode, factors and logic operation. */
void fn_801ED970(int type, int srcFactor, int dstFactor, int logicOp)
{
    u8* state = gx;
    u32 reg = *(u32*)(state + 0x1D0);
    reg = __rlwimi(reg, type == 3, 11, 20, 20);
    reg = __rlwimi(reg, type, 0, 31, 31);
    reg = __rlwimi(reg, type == 2, 1, 30, 30);
    reg = __rlwimi(reg, logicOp, 12, 16, 19);
    reg = __rlwimi(reg, srcFactor, 8, 21, 23);
    reg = __rlwimi(reg, dstFactor, 5, 24, 26);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = reg;
    *(u32*)(state + 0x1D0) = reg;
    *(u16*)(state + 2) = 0;
}

void fn_801EDB70(GXBool enable) {
    u8* state = gx;
    u32 value = *(u32*)(state + 0x1D0);
    value = __rlwimi(value, enable, 2, 29, 29);
    (*(volatile PPCWGPipe*)0xCC008000).u8 = 0x61;
    (*(volatile PPCWGPipe*)0xCC008000).u32 = value;
    *(u32*)(state + 0x1D0) = value;
    *(u16*)(state + 2) = 0;
}



void fn_801EE400(int mode) {
    GXFIFO.u8 = 0x10;
    GXFIFO.u32 = 0x1005;
    GXFIFO.u32 = mode;
    *(u16 *)(gx + 2) = 1;
}

void fn_801EE428(int index)
{
    if (index < 5) {
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 0x30;
        GXFIFO.u32 = *(u32*)(gx + 0x80);
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1018;
        GXFIFO.u32 = *(u32*)(gx + 0x80);
    } else {
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 0x40;
        GXFIFO.u32 = *(u32*)(gx + 0x84);
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1019;
        GXFIFO.u32 = *(u32*)(gx + 0x84);
    }
    *(u16*)(gx + 2) = 1;
}

extern volatile u32 fn_801EEEF0_exi_regs[15] : 0xCC006800;

extern BOOL fn_801EF6D0(void* buffer, s32 size, u32 write);

extern inline BOOL fn_801EEEF0_read_status(u32* value, u32* command)
{
    BOOL error = 0;
    fn_801EEEF0_exi_regs[10] = (fn_801EEEF0_exi_regs[10] & 0x405) | 0xC0;
    *command = 0x40000000;
    error |= !fn_801EF6D0(command, 2, 1);
    while (fn_801EEEF0_exi_regs[13] & 1) {}
    error |= !fn_801EF6D0(value, 4, 0);
    while (fn_801EEEF0_exi_regs[13] & 1) {}
    fn_801EEEF0_exi_regs[10] &= 0x405;
    return !error;
};

extern inline BOOL fn_801EEEF0_write_mail(u32 value, u32* command)
{
    BOOL error;
    fn_801EEEF0_exi_regs[10] = (fn_801EEEF0_exi_regs[10] & 0x405) | 0xC0;
    *command = (value & 0x1FFFFFFF) | 0xC0000000;
    error = !fn_801EF6D0(command, 4, 1);
    while (fn_801EEEF0_exi_regs[13] & 1) {}
    fn_801EEEF0_exi_regs[10] &= 0x405;
    return !error;
};

int fn_801EEEF0(void* buffer, u32 size)
{
    extern volatile u8 lbl_80337F60;
    extern BOOL fn_801EF6D0(void* buffer, s32 size, u32 write);
    extern BOOL fn_801EF46C(u32 address, void* buffer, s32 size);
    /* Preserve the original inlined helpers' command slots and stack frame. */
    u32 status;
    u32 initial_command;
    u32 ready_command;
    u32 mail_frame[1];
    u32 mail_command;
    u32 ack_frame[1];
    u32 ack_command;
    u32 unused[11];
    BOOL enabled = fn_801C0D3C();
    u32 offset;
    do {
        fn_801EEEF0_read_status(&status, &initial_command);
    } while (status & 2);
    ++lbl_80337F60;
    offset = (lbl_80337F60 & 1) ? 0x1000 : 0;
    while (!fn_801EF46C(0x1C000 | offset, buffer, (size + 3) & ~3UL)) {}
    do {
        fn_801EEEF0_read_status(&status, &ready_command);
    } while (status & 2);
    {
        u32 value = 0x1F000000 | (lbl_80337F60 << 16) | size;
        while (!fn_801EEEF0_write_mail(value, &mail_command)) {}
    }
    do {
        while (!fn_801EEEF0_read_status(&status, &ack_command)) {}
    } while (status & 2);
    fn_801C0D64(enabled);
    return 0;
}

void fn_801EF278(void)
{
    extern u32 fn_801C1104(u32 mask);
    extern void fn_801EF384(short interrupt);
    extern void fn_801EF344(int interrupt, void* context);
    extern void (*lbl_803386FC)(short, void*);

    fn_801C1104(0x18000);
    fn_801C1104(0x40);
    lbl_803386FC = (void (*)(short, void*))fn_801EF384;
    fn_801C0D88(0x19, (SDKInterruptHandler)fn_801EF344);
    fn_801C118C(0x40);
}


void fn_801EA360(int compare, u8 threshold) {
    extern volatile unsigned short* __peReg;

    __peReg[3] = (compare << 8) | threshold;
}



void fn_801EA4E4(SDKInterrupt interrupt, OSContext* context)
{
    OSContext temporary;
    u16 token = __peReg[7];
    u32 reg;
    if (lbl_803386D0) {
        func_801BF810(&temporary);
        func_801BF648(&temporary);
        lbl_803386D0(token);
        func_801BF810(&temporary);
        func_801BF648(context);
    }
    reg = __peReg[5];
    reg = (reg & ~4u) | 4u;
    __peReg[5] = (u16)reg;
}



void fn_801EA5B0(SDKInterrupt interrupt, OSContext* context)
{
    OSContext temporary;
    u32 reg;

    reg = __peReg[5];
    reg = (reg & ~8u) | 8u;
    __peReg[5] = (u16)reg;
    lbl_803386D8 = 1;
    if (lbl_803386D4) {
        func_801BF810(&temporary);
        func_801BF648(&temporary);
        lbl_803386D4();
        func_801BF810(&temporary);
        func_801BF648(context);
    }
    fn_801C3E10(&lbl_803386DC);
}



void fn_801ED9C4(GXBool enable) {
    u32 value;
    u8* bpSent;
    u32 cached;
    u8* state = gx;
    cached = *(u32*)(state + 0x1D0);
    value = __rlwimi(cached, enable, 3, 28, 28);
    (*(volatile PPCWGPipe*)0xCC008000).u8 = 0x61;
    (*(volatile PPCWGPipe*)0xCC008000).u32 = value;
    *(u32*)(state + 0x1D0) = value;
    *(u16*)(bpSent = state + 2) = 0;
}



void fn_801ED9F0(GXBool enable) {
    u8* state = gx;
    u32 value = *(u32*)(state + 0x1D0);
    value = __rlwimi(value, (u8)enable, 4, 27, 27);
    GXFIFO.u8 = 0x61;
    GXFIFO.u32 = value;
    *(u32*)(state + 0x1D0) = value;
    *(u16*)(state + 2) = 0;
}


typedef GXTlutRegion* (*GXTlutRegionCallback)(u32 tlut);
typedef struct GXStateForTlutCallback {
    u8 padding[0x414];
    GXTlutRegionCallback tlutRegionCallback;
} GXStateForTlutCallback;
GXTlutRegionCallback fn_801EC4F4(GXTlutRegionCallback callback) {
    GXTlutRegionCallback previous = (*(GXTlutRegionCallback *)(gx + 0x414));
    (*(GXTlutRegionCallback *)(gx + 0x414)) = callback;
    return previous;
}

