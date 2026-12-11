#include "include_asm.h"



extern double func_801B503C(double);

extern double func_801B535C(double);

extern const double lbl_80337900, lbl_80337908, lbl_80337910, lbl_80337918;

extern const double lbl_80337920, lbl_80337928, lbl_80337930, lbl_80337938;

extern const double lbl_80337940, lbl_80337948, lbl_80337950;

double func_801B4340(double y, double x)
{
    typedef union { double d; unsigned long long u; int w[2]; } Bits;
    Bits bx, by, bz;
    int hx, hy, ix, iy, m, k;
    unsigned int lx, ly, limit;
    double z;
    register double copy asm("fr0");

    /* Retain the original paired word extraction and floating copies. */
    copy = x;
    asm("" : "+f"(copy));
    bx.d = copy;
    {
        register unsigned int low asm("r8") = bx.w[1];
        asm("" : "+r"(low), "+r"(bx.u));
        lx = low;
    }
    hx = bx.w[0];
    ix = hx & 0x7fffffff;
    asm("" : "+f"(y) : "r"(hx), "r"(lx), "r"(ix));
    copy = y;
    asm("" : "+f"(copy));
    by.d = copy;
    hy = by.w[0];
    ly = by.w[1];
    iy = hy & 0x7fffffff;
    asm("" : : "r"(hy), "r"(ly), "r"(iy) : "r9", "r0");

    limit = 0x7ff00000U;
    if ((unsigned int)(ix | ((lx | -lx) >> 31)) > limit ||
        (unsigned int)(iy | ((ly | -ly) >> 31)) > limit)
        return x + y;
    if (((hx - 0x3ff00000) | lx) == 0)
        return func_801B503C(y);

    {
        int zero = ((iy | ly) == 0);
        /* Keep the zero predicate ahead of the quadrant calculation. */
        {
            register int high_x asm("r5") = hx, high_y asm("r10") = hy;
            asm("" : "+r"(high_x), "+r"(high_y));
            hx = high_x;
            hy = high_y;
        }
        m = ((hy >> 31) & 1) | ((hx >> 30) & 2);
        if (zero) {
            switch (m) {
            case 0: case 1: return y;
            case 2: return lbl_80337900;
            case 3: return lbl_80337908;
            }
        }
    }
    if ((ix | lx) == 0) {
vertical: {
        register double positive asm("fr1") = lbl_80337918;
        register double negative asm("fr0") = lbl_80337910;
        if (hy < 0)
            return negative;
        return positive;
    }}
    if (ix == 0x7ff00000) {
        if (iy == ix) {
            switch (m) {
            case 0: return lbl_80337920;
            case 1: return lbl_80337928;
            case 2: return lbl_80337930;
            case 3: return lbl_80337938;
            }
        } else {
            switch (m) {
            case 0: return lbl_80337940;
            case 1: return lbl_80337948;
            case 2: return lbl_80337900;
            case 3: return lbl_80337908;
            }
        }
    }
    if (iy == 0x7ff00000)
        goto vertical;

    k = (iy - ix) >> 20;
    if (k > 60)
        z = lbl_80337918;
    else if ((hx < 0) & (k < -60))
        z = lbl_80337940;
    else
        z = func_801B503C(func_801B535C(y / x));

    switch (m) {
    case 1: {
        register Bits high asm("r11"), result asm("r9");
        /* Flip only the sign word, retaining the original conversion path. */
        copy = z;
        asm("" : "+f"(copy));
        high.d = copy;
        asm("" : "+r"(high.u), "+f"(z));
        result.d = z;
        asm("" : "+r"(result.u));
        result.w[0] = high.w[0] ^ 0x80000000U;
        bz.u = result.u;
        asm("" : "=f"(copy) : "0"(bz.d));
        z = copy;
        asm("" : "+f"(z));
    }
    /* Fall through. */
    case 0: return z;
    case 2: return lbl_80337900 - (z - lbl_80337950);
    default: return (z - lbl_80337950) - lbl_80337900;
    }
}

INCLUDE_ASM(func_801B45C0)
{
#include "asm/nonmatchings/runtime/scalar_math/func_801B45C0.s"
}

double func_801B4DD8(double x)
{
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
    union { double d; unsigned long long u; unsigned int w[2]; } bits;
    register int ix0, s0 asm("r12"), q asm("r30");
    register int m asm("r6"), t asm("r8");
    int i;
    register unsigned int ix1, s1 asm("r28"), q1 asm("r31");
    register unsigned int r asm("r5");
    register unsigned int t1 asm("r6");
    register unsigned int sign asm("r29") = 0x80000000U;
    register int limit asm("r0");
    register int exponent asm("r27");
    register double copy asm("fr0") = x;
    register union { double d; unsigned long long u; unsigned int w[2]; } input asm("r9");
    asm("" : "+r"(sign), "+f"(copy));
    bits.d = copy;
    input.u = bits.u;
    asm("" : "+r"(input.u));
    {
        register unsigned int low asm("r7") = input.w[1];
        register int high asm("r10") = input.w[0];
        asm("" : "+r"(low), "+r"(high));
        ix1 = low;
        ix0 = high;
    }
    {
        register int masked asm("r11") = ix0 & 0x7ff00000;

        asm("" : "+r"(masked) : : "r0");
        limit = 0x7ff00000;
        if (masked == limit) return x * x + x;
    }

    if (ix0 <= 0) {
        if (((ix0 & 0x7fffffff) | ix1) == 0) return x;
        if (ix0 < 0) return (x - x) / (x - x);
    }
    m = ix0 >> 20;
    /* Keep the low word live as the exponent test sets CR0. The
     * low-half loop guard is scheduled separately in CR6. */
    asm("" : "+r"(ix1) : : "cr6");
    if (m == 0) {
        while (ix0 == 0) {
            m -= 21;
            ix0 |= ix1 >> 11;
            asm("" : "+r"(ix1));
            ix1 <<= 21;
        }
        {
            register int adjusted asm("r11"), test asm("r26");
            /* Normalize the two-word significand. For i == 0, srw by
             * 32 yields zero, unlike a C shift by the word width. */
            asm volatile("andis. %4,%0,0x10\n\t"
                "li %3,0\n\t"
                "addi %4,%2,1\n\t"
                "bne 2f\n\t"
                "1:\n\t"
                "slwi %0,%0,1\n\t"
                "addi %3,%3,1\n\t"
                "andis. %5,%0,0x10\n\t"
                "beq 1b\n\t"
                "2:\n\t"
                "subfic %6,%3,32\n\t"
                "subf %2,%3,%4\n\t"
                "srw %6,%1,%6\n\t"
                "or %0,%0,%6\n\t"
                "slw %1,%1,%3"
                : "+r"(ix0), "+r"(ix1), "+r"(m), "=&r"(i), "=&r"(adjusted), "=&r"(test), "=&r"(limit)
                :
                : "cr0");
        }
    }
    {
        register int odd asm("r9"), scratch asm("r0");
        /* Restore the hidden bit and double for an odd exponent. */
        asm volatile("addi %2,%2,-1023\n\t"
            "clrlwi %3,%0,12\n\t"
            "andi. %4,%2,1\n\t"
            "oris %0,%3,0x10\n\t"
            "beq 1f\n\t"
            "and %3,%1,%5\n\t"
            "srwi %3,%3,31\n\t"
            "add %1,%1,%1\n\t"
            "add %3,%0,%3\n\t"
            "add %0,%0,%3\n\t"
            "1:"
            : "+r"(ix0), "+r"(ix1), "+r"(m), "=&r"(scratch), "=&r"(odd)
            : "r"(sign)
            : "cr0");
    }
    {
        register unsigned int carry asm("r0");
        asm("and %0,%1,%2" : "=r"(carry) : "r"(ix1), "r"(sign));
        m >>= 1;
        carry >>= 31;
        ix1 += ix1;
        ix0 += ix0 + carry;
    }
    /* Accumulate the high and low root words by trial subtraction. */
    q = q1 = s0 = s1 = 0;
    r = 0x00200000;
    while (r != 0) {
        t = s0 + r;
        if (t <= ix0) {
            s0 = t + r;
            ix0 -= t;
            q += r;
        }
        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
        r >>= 1;
    }
    exponent = (int)((unsigned)m << 20);
    r = 0x80000000U;
    if (sign != 0) {
        while (r != 0) {
            t1 = s1 + r;
            t = s0;
            if ((t < ix0) || ((t == ix0) & (t1 <= ix1))) {
                s1 = t1 + r;
                if ((t1 & sign) == sign) {
                    int value = (int)(s1 & sign);
                    register int extension asm("r26") = value >> 31;
                    register unsigned int magnitude asm("r9") = (extension ^ (unsigned int)value) - extension;
                    register int incremented asm("r11") = t + 1;
                    int mask;
                    asm("" : "+r"(magnitude), "+r"(incremented));
                    mask = (int)(0U - magnitude) >> 31;
                    {
                        register int kept asm("r9") = t & mask;
                        int increased = incremented & ~mask;
                        asm("" : "+r"(kept), "+r"(increased));
                        s0 = kept | increased;
                    }
                }
                ix0 -= t;
                {
                    unsigned int mask = (ix1 >= t1);
                    mask = -mask;
                    ix0 = (ix0 & mask) | ((ix0 - 1) & ~mask);
                }
                ix1 -= t1;
                q1 += r;
            }
            ix0 += ix0 + ((ix1 & sign) >> 31);
            ix1 += ix1;
            r >>= 1;
        }
    }

    /* Round the low word and carry into the high word on overflow. */
    if ((ix0 | ix1) != 0) {
        if (q1 == 0xffffffffU) { q1 = 0; q += 1; }
        else q1 += q1 & 1;
    }
    {
        register int bit asm("r9"), mask asm("r0"), highhalf asm("r11");
        int predicate;
        register unsigned withsign asm("r9");
        unsigned kept, changed;
        bit = q & 1;
        predicate = (bit == 0);
        asm("" : "+r"(q1) : "r"(bit));
        ix1 = q1 >> 1;
        withsign = ix1 | 0x80000000U;
        asm("" : "+r"(q) : "r"(withsign) : "r0");
        highhalf = q >> 1;
        ix0 = highhalf + 0x3fe00000;
        asm("" : "+r"(ix0) : : "r0");
        mask = predicate;
        mask = -mask;
        kept = ix1 & mask;
        changed = withsign & ~mask;
        asm("" : "+r"(ix0) : "r"(changed));
        ix1 = kept | changed;
        ix0 += exponent;
    }
    {
        register union { double d; unsigned long long u; unsigned int w[2]; } result asm("r3");
        result.w[0] = ix0;
        result.w[1] = ix1;
        asm("" : "+r"(result.u));
        bits.u = result.u;
    }
    return bits.d;
}

extern const double lbl_803388E0[4] __attribute__((section(".sdata2")));

extern const double lbl_80338900[4] __attribute__((section(".sdata2")));

extern const double lbl_80338920[11] __attribute__((section(".sdata2")));

double func_801B503C(double x)
{
    double copy;
    register int limit asm("r0");
    extern double func_801B535C(double);
    extern const double lbl_803388F8, lbl_80338918;
    extern const double lbl_80337A68, lbl_80337A70, lbl_80337A78;
    extern const double lbl_80337A80, lbl_80337A88;
    union { double d; unsigned long long u; int w[2]; } bits, bits2;
    register double z asm("fr11");
    register double w asm("fr0");
    register double even asm("fr12"), odd asm("fr13");
    register double s1 asm("fr0"), s2 asm("fr1");
    int hx, ix;
    register int id asm("r0");
    register unsigned int low asm("r11");
    asm("" : "+f"(x));
    copy = x;
    asm("" : "+f"(copy));
    bits.d = copy;
    asm("" : "+r"(bits.u));
    hx = bits.w[0];
    ix = hx & 0x7fffffff;
    asm("" : "+r"(ix) : : "r0");
    limit = 0x440fffff;
    if (ix > limit) {
        asm("" : "+f"(copy));
        bits2.d = copy;
        asm("" : "+r"(bits2.u));
        low = (unsigned int)bits2.w[1];
        asm volatile("" : "+r"(low) : : "r0", "memory");
        limit = 0x7ff00000;
        if (ix > limit) return x+x;
        {
            register long equal asm("r9") = ix == limit;
            unsigned int flag;
            /* Unsigned magnitude and negation normalize any nonzero low word,
               including 0x80000000, without signed overflow. */
            flag = (int)low < 0 ? -low : low;
            flag = -flag;
            flag >>= 31;
            if (equal & flag) return x+x;
        }
        if (hx > 0) return lbl_803388F8+lbl_80338918;
        else return -lbl_803388F8-lbl_80338918;
    }
    if (ix < 0x3fdc0000) {
        if (ix < 0x3e200000) {
            if (x+lbl_80337A68 > lbl_80337A70) return x;
        }
        id = -1;
    } else {
        x = func_801B535C(x);
        if (ix < 0x3ff30000) {
            if (ix < 0x3fe60000) {
                register double num asm("fr0") = x+x;
                register double one asm("fr12");
                register double den asm("fr13");
                asm("" : "+f"(num));
                one = lbl_80337A70;
                den = lbl_80337A78;
                id = 0;
                asm("" : "+r"(id) : "f"(one), "f"(den));
                num -= one;
                asm("" : "+f"(num), "+f"(den));
                den = x+den;
                asm("" : "+f"(num), "+f"(den));
                x = num/den;
            } else {
                id = 1;
                x = (x-lbl_80337A70)/(x+lbl_80337A70);
            }
        } else {
            if (ix < 0x40038000) {
                id = 2;
                x = (x-lbl_80337A80)/(lbl_80337A70+x*lbl_80337A80);
            } else {
                id = 3;
                x = lbl_80337A88/x;
            }
        }
    }
    {
        register double value asm("fr2") = x;
        asm("" : "+f"(value));
        x = value;
    }
    z = x*x;
    asm volatile("" : "+f"(z) : : "memory");
    {
        register double a8 asm("fr10") = lbl_80338920[8];
        register double a7 asm("fr9");
        register double a6 asm("fr3"), a5 asm("fr7");
        register double a4 asm("fr5"), a3 asm("fr8");
        register double a2 asm("fr4"), a1 asm("fr10"), a0 asm("fr6");
        /* Retain the coefficient load before the final range comparison. */
        asm("" : : : "cr0");
        even = lbl_80338920[10];
        asm("" : "+f"(a8), "+f"(even), "+f"(z));
        odd = lbl_80338920[9];
        a7 = lbl_80338920[7];
        asm("" : "+f"(odd), "+f"(a7));
        w = z*z;
        asm("" : "+f"(w));
        a6 = lbl_80338920[6];
        a5 = lbl_80338920[5];
        a4 = lbl_80338920[4];
        a3 = lbl_80338920[3];
        asm("" : "+f"(odd), "+f"(w) : "f"(a7), "f"(a6), "f"(a5), "f"(a4), "f"(a3));
        even = w*even+a8;
        asm("" : "+f"(even) : : "fr4", "fr10");
        a2 = lbl_80338920[2];
        a1 = lbl_80338920[1];
        asm("" : "+f"(a2), "+f"(a1), "+f"(odd));
        odd = w*odd+a7;
        asm("" : "+f"(odd) : : "fr6");
        a0 = lbl_80338920[0];
        asm("" : "+f"(a0), "+f"(even), "+f"(odd));
        even = w*even+a6;
        odd = w*odd+a5;
        even = w*even+a4;
        odd = w*odd+a3;
        even = w*even+a2;
        odd = w*odd+a1;
        even = w*even+a0;
        asm("" : "+f"(even), "+f"(odd));
        s2 = w*odd;
        s1 = z*even;
    }
    if (id < 0) {
        s2 = s1+s2;
        asm("" : "+f"(s2));
        return x-x*s2;
    }
    {
        register double t asm("fr0") = s1+s2;
        register const double *lo asm("r9"), *hi asm("r11");
        register double low asm("fr13"), high asm("fr12");
        register double result asm("fr1");
        register int offset asm("r0");
        asm("" : "+f"(t) : : "r9", "r11");
        offset = id*8;
        asm("" : "+r"(offset) : "f"(t) : "r9", "r11");
        lo = lbl_80338900;
        hi = lbl_803388E0;
        asm("" : "+r"(lo), "+r"(hi), "+r"(hx));
        low = *(const double *)((const char *)lo+offset);
        asm("" : "+f"(low) : : "fr12");
        high = *(const double *)((const char *)hi+offset);
        asm("" : "+f"(low), "+f"(high));
        t = x*t-low;
        t = t-x;
        result = high-t;
        if (hx<0) return -result;
        return result;
    }
}

double func_801B527C(double x)
{
    extern double func_801B5F4C(double x, double y);
    extern double func_801B6040(double x, double y, int iy);
    extern int func_801B60EC(double x, double *y);
    extern const double lbl_80337A90;

    union { double d; unsigned long long u; int words[2]; } bits;
    double y[2];
    register double zero asm("fr2") = lbl_80337A90;
    int ix, n;
    register double copy asm("fr0");
    register int limit asm("r0");
    /* Empty constraints preserve the original load, copy and word extraction. */
    asm("" : "+f"(zero), "+f"(x));
    copy = x;
    asm("" : "+f"(copy));
    bits.d = copy;
    asm("" : "+r"(bits.u));
    ix = bits.words[0] & 0x7fffffff;
    asm("" : "+r"(ix) : : "r0");
    limit = 0x3fe921fb;
    if (ix <= limit)
        return func_801B5F4C(x, zero);
    if (ix >= 0x7ff00000)
        return x-x;
    /* Reduce to two parts and select the cosine quadrant. */
    n = func_801B60EC(x, y);
    switch (n & 3) {
    case 0: return func_801B5F4C(y[0], y[1]);
    case 1: return -func_801B6040(y[0], y[1], 1);
    case 2: return -func_801B5F4C(y[0], y[1]);
    default: return func_801B6040(y[0], y[1], 1);
    }
}

double func_801B535C(double x)
{
    union { double d; unsigned long long u; unsigned int words[2]; } input, result;
    register double copy asm("fr0") = x;
    /* Empty constraints retain the original copy and two word extractions. */
    asm("" : "+f"(copy));
    input.d = copy;
    asm("" : "+r"(input.u), "+f"(x));
    result.d = x;
    asm("" : "+r"(result.u));
    result.words[0] = input.words[0] & 0x7fffffffU;
    return result.d;
}

extern double func_801B6040(double x, double y, int iy);

extern double func_801B5F4C(double x, double y);

extern int func_801B60EC(double x, double *y);

extern const double lbl_80337A98;

double func_801B5398(double x)
{
    double y[2];
    union { double d; unsigned long long u; int words[2]; } bits;
    int ix;
    register int limit asm("r0");
    register double zero asm("fr2") = lbl_80337A98;
    /* Empty constraints preserve the original load/extraction schedule. */
    asm("" : "+f"(zero), "+f"(x) : : "r0");
    bits.d = x;
    ix = bits.words[0] & 0x7fffffff;
    asm("" : "+r"(ix) : : "r0");
    limit = 0x3fe921fb;
    if (ix <= limit)
        return func_801B6040(x, zero, 0);
    if (ix >= 0x7ff00000)
        return x - x;
    switch (func_801B60EC(x, y) & 3) {
    case 0: return func_801B6040(y[0], y[1], 1);
    case 1: return func_801B5F4C(y[0], y[1]);
    case 2: return -func_801B6040(y[0], y[1], 1);
    default: return -func_801B5F4C(y[0], y[1]);
    }
}





float func_801B5900(float x)
{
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
    union { float f; int i; } bits;
    int ix;
    register int m asm("r8");
    register int i asm("r9");
    int t;
    register int exponent asm("r9");
    register int limit asm("r0");
    register int q asm("r7");
    register int s asm("r6");
    register int raw asm("r10");
    register float copy asm("fr0") = x;
    register unsigned r asm("r10");
    asm("" : "+f"(copy));
    bits.f = copy;
    raw = bits.i;
    asm("" : "+r"(raw));
    ix = raw;
    asm("" : "+r"(ix) : : "r0");
    exponent = ix & 0x7f800000;
    asm("" : "+r"(exponent) : : "r0");
    limit = 0x7f800000;
    if (exponent == limit) return x * x + x;
    if (ix <= 0) {
        if ((ix & 0x7fffffff) == 0) return x;
        else if (ix < 0) return (x - x) / (x - x);
    }
    m = raw >> 23;
    if (m == 0) {
        /* Normalize a subnormal significand and count the shifts. */
        asm volatile("andis. %1,%0,0x80\n\t"
            "li %1,0\n\t"
            "bne 2f\n\t"
            "1:\n\t"
            "slwi %0,%0,1\n\t"
            "addi %1,%1,1\n\t"
            "andis. %2,%0,0x80\n\t"
            "beq 1b\n\t"
            "2:"
            : "+r"(ix), "=&r"(i), "=r"(limit)
            :
            : "cr0");
        m = 1 - i;
    }
    {
        register int mask asm("r0"), twice asm("r9");
        /* Restore the hidden bit. An even unbiased exponent selects ix,
         * an odd one selects twice its value. Halve the exponent for sqrt. */
        asm volatile("addi %1,%1,-127\n\t"
            "clrlwi %2,%0,9\n\t"
            "andi. %3,%1,1\n\t"
            "oris %0,%2,0x80\n\t"
            "add %3,%0,%0\n\t"
            "srawi %1,%1,1\n\t"
            "li %4,0\n\t"
            "li %5,0\n\t"
            "mfcr %2\n\t"
            "extrwi %2,%2,1,2"
            : "+r"(ix), "+r"(m), "=&r"(mask), "=&r"(twice), "=r"(s), "=r"(q)
            :
            : "cr0");
        r = 0x01000000;
        asm("" : "+r"(mask) : "r"(r));
        mask = -mask;
        ix = (ix & mask) | (twice & ~mask);
    }
    ix += ix;
    /* Accumulate one root bit per trial subtraction. */
    while (r != 0) {
        t = s + r;
        if (t <= ix) {
            s = t + r;
            ix -= t;
            q += r;
        }
        r >>= 1;
        asm("" : "+r"(ix));
        ix += ix;
    }
    /* Round the last bit when a remainder survives. */
    if (ix != 0) q += q & 1;
    { register int half asm("r11") = q >> 1; ix = half + 0x3f000000; }
    {
        register int shift asm("r9") = (int)((unsigned)m << 23);
        register int result asm("r0");
        asm("" : "+r"(shift));
        result = ix + shift;
        asm("" : "+r"(result));
        bits.i = result;
    }
    copy = bits.f;
    return copy;
}

extern float func_801B5CF8(float);

extern const float lbl_803389E0[4] __attribute__((section(".sdata2")));

extern const float lbl_803389F0[4] __attribute__((section(".sdata2")));

extern const float lbl_803389EC, lbl_803389FC;

extern const float lbl_80337B18, lbl_80337B1C, lbl_80337B20, lbl_80337B24, lbl_80337B28;

extern const float lbl_80338A00, lbl_80338A04, lbl_80338A08, lbl_80338A0C, lbl_80338A10, lbl_80338A14;

extern const float lbl_80338A18, lbl_80338A1C, lbl_80338A20, lbl_80338A24, lbl_80338A28;

float func_801B5A0C(float arg)
{
    union { float f; int i; } bits;
    register int hx asm("r30");
    int ix, id;
    register float x asm("fr3") = arg;
    register float copy asm("fr0") = x;
    register int limit asm("r0");
    register float z asm("fr10"), w asm("fr0");
    register float s1 asm("fr0"), s2 asm("fr1");
    /* Empty constraints preserve the original copies and instruction schedule. */
    asm("" : "+f"(copy), "+f"(x));
    bits.f = copy;
    hx = bits.i;
    ix = hx & 0x7fffffff;
    asm("" : : "r"(ix) : "r0");
    limit = 0x507fffff;
    if (ix > limit) {
        if (ix > 0x7f800000) return x + x;
        if (hx > 0) return lbl_803389EC + lbl_803389FC;
        else return -lbl_803389EC - lbl_803389FC;
    }
    if (ix <= 0x3edfffff) {
        if (ix <= 0x30ffffff) {
            register float huge asm("fr0") = lbl_80337B18;
            register float one asm("fr13") = lbl_80337B1C;
            huge = x + huge;
            asm("" : "+f"(huge), "+f"(one));
            if (huge > one) return x;
        }
        id = -1;
    } else {
        x = func_801B5CF8(x);
        if (ix <= 0x3f97ffff) {
            if (ix <= 0x3f2fffff) {
                register float num asm("fr0") = x + x;
                register float one asm("fr12");
                register float den asm("fr13");
                asm("" : "+f"(num));
                one = lbl_80337B1C;
                den = lbl_80337B20;
                id = 0;
                asm("" : "+r"(id) : "f"(one), "f"(den));
                num = num - one;
                asm("" : "+f"(num), "+f"(den));
                den = x + den;
                asm("" : "+f"(num), "+f"(den));
                x = num / den;
            }
            else {
                register float num asm("fr0") = lbl_80337B1C;
                register float den asm("fr13");
                id = 1;
                den = x + num;
                num = x - num;
                asm("" : "+f"(num), "+f"(den));
                x = num / den;
            }
        } else {
            if (ix <= 0x401bffff) {
                register float den asm("fr0") = lbl_80337B24;
                register float one asm("fr13") = lbl_80337B1C;
                register float num asm("fr12");
                id = 2;
                num = x - den;
                den = x * den + one;
                asm("" : "+f"(num), "+f"(den));
                x = num / den;
            }
            else {
                id = 3;
                x = lbl_80337B28 / x;
            }
        }
    }
    /* Interleave the odd and even polynomial chains in single precision. */
    z = x * x;
    {
        register float a8 asm("fr8") = lbl_80338A20;
        register float odd asm("fr12") = lbl_80338A28;
        register float a7 asm("fr11");
        register float even asm("fr13");
        register float a6 asm("fr5");
        register float a5 asm("fr9");
        register float a4 asm("fr4");
        register float a3 asm("fr8");
        register float a2 asm("fr6");
        register float a1 asm("fr11");
        register float a0 asm("fr7");
        asm("" : "+f"(a8), "+f"(odd), "+f"(z));
        a7 = lbl_80338A1C;
        w = z * z;
        even = lbl_80338A24;
        a6 = lbl_80338A18;
        a5 = lbl_80338A14;
        asm("" : "+f"(w), "+f"(even), "+f"(a6), "+f"(a5) : "f"(a7));
        odd = w * odd + a8;
        asm("" : "+f"(odd) : : "fr4");
        a4 = lbl_80338A10;
        asm("" : "+f"(a4), "+f"(even));
        even = w * even + a7;
        asm("" : "+f"(even) : "f"(a4) : "fr8", "fr6");
        a3 = lbl_80338A0C;
        a2 = lbl_80338A08;
        asm("" : "+f"(odd), "+f"(even), "+f"(a3), "+f"(a2) : "f"(a4));
        odd = w * odd + a6;
        asm("" : "+f"(odd) : : "fr11");
        a1 = lbl_80338A04;
        asm("" : "+f"(a1), "+f"(even));
        even = w * even + a5;
        asm("" : "+f"(even) : "f"(a1) : "fr7");
        a0 = lbl_80338A00;
        asm("" : "+f"(odd), "+f"(even), "+f"(a1), "+f"(a0));
        odd = w * odd + a4;
        even = w * even + a3;
        odd = w * odd + a2;
        even = w * even + a1;
        odd = w * odd + a0;
        asm("" : "+f"(odd), "+f"(even));
        s2 = w * even;
        s1 = z * odd;
    }
    if (id < 0) {
        s2 = s1 + s2;
        asm("" : "+f"(s2));
        return x - x * s2;
    }
    /* Restore the indexed high/low atan offset and the input sign. */
    {
        register float t asm("fr0") = s1 + s2;
        register const float *lo asm("r9");
        register const float *hi asm("r11");
        register float low asm("fr13");
        register float high asm("fr12");
        register float result asm("fr1");
        register int offset asm("r0");
        asm("" : "+f"(t), "+r"(id) : : "r9", "r11");
        offset = id * 4;
        asm("" : "+r"(offset) : "f"(t) : "r9", "r11");
        lo = lbl_803389F0;
        hi = lbl_803389E0;
        asm("" : "+r"(lo), "+r"(hi), "+r"(hx));
        low = *(const float *)((const char *)lo + offset);
        asm("" : "+f"(low) : : "fr12");
        high = *(const float *)((const char *)hi + offset);
        asm("" : "+f"(low), "+f"(high));
        t = x * t - low;
        t = t - x;
        result = high - t;
        if (hx < 0) return -result;
        return result;
    }
}

extern const float lbl_80337B2C;
extern float func_801B6450(float x, float y);
extern float func_801B6538(float x, float y, int iy);
extern int func_801B65E4(float x, float *y);

float func_801B5C1C(float x)
{
    /* Retain the two separate stack loads used by each reduced-argument call. */
    volatile float y[2];
    float z = lbl_80337B2C;
    int n, ix;
    register int limit asm("r0");
    union { float f; int i; } bits;
    /* Empty constraints preserve the original load/extraction schedule. */
    asm("" : "+f"(z), "+f"(x));
    bits.f = x;
    ix = bits.i & 0x7fffffff;
    asm("" : "+r"(ix) : : "r0");
    limit = 0x3f490fd8;
    if (ix <= limit)
        return func_801B6450(x, z);
    else if (ix > 0x7f7fffff)
        return x - x;
    else {
        n = func_801B65E4(x, (float *)y);
        switch (n & 3) {
        case 0: return func_801B6450(y[0], y[1]);
        case 1: return -func_801B6538(y[0], y[1], 1);
        case 2: return -func_801B6450(y[0], y[1]);
        default: return func_801B6538(y[0], y[1], 1);
        }
    }
}

float func_801B5CF8(float x)
{
    union { float f; unsigned int u; } bits;
    register unsigned int word asm("r0");
    register float result asm("fr0");
    bits.f = x;
    word = bits.u & 0x7fffffffU;
    /* Keep the mask result in r0; this constraint emits no instructions. */
    asm("" : "+r"(word));
    bits.u = word;
    result = bits.f;
    return result;
}

extern float func_801B6538(float, float, int);

extern float func_801B6450(float, float);

extern int func_801B65E4(float, float *);

extern const float lbl_80337B30;

float func_801B5D1C(float x)
{
    float y[2];
    float zero = lbl_80337B30;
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
    if (ix <= 0x3f490fd8)
        return func_801B6538(x, zero, 0);
    if (ix >= 0x7f800000)
        return x - x;
    {
        /* Keep the output address in the call argument register. */
        register float *out asm("r3") = y;
        asm("" : "+r"(out));
        n = func_801B65E4(x, out);
    }
    switch (n & 3) {
    case 0: return func_801B6538(y[0], y[1], 1);
    case 1: return func_801B6450(y[0], y[1]);
    case 2: return -func_801B6538(y[0], y[1], 1);
    default: return -func_801B6450(y[0], y[1]);
    }
}



double func_801B5F4C(double x, double y)
{
    extern const double lbl_80337B58, lbl_80337B60, lbl_80337B68;
    extern const double lbl_80337B70, lbl_80337B78, lbl_80337B80;
    extern const double lbl_80337B88, lbl_80337B90, lbl_80337B98;
    typedef union { double d; unsigned long long u; int words[2]; } Bits;
    Bits bits;
    register Bits input asm("r9");
    register double copy asm("fr0") = x;
    register int limit asm("r0");
    int ix;
    register double z asm("fr9");
    register double r asm("fr0");
    register double poly asm("fr11");
    register double qx asm("fr12");
    register double a asm("fr13");
    register double result asm("fr1");
    /* Empty constraints retain the original copy and full word extraction. */
    asm("" : "+f"(copy));
    bits.d = copy;
    input.u = bits.u;
    asm("" : "+r"(input.u));
    ix = input.words[0] & 0x7fffffff;
    asm("" : "+r"(ix) : : "r0");
    limit = 0x3e3fffff;
    if (ix <= limit) {
        if ((int)x == 0) return lbl_80337B58;
    }
    /* Evaluate C6 through C1 in the original contracted Horner order. */
    {
        register double c5 asm("fr12"), c4 asm("fr10"), c3 asm("fr11");
        register double c2 asm("fr13"), c1 asm("fr12");
        limit = 0x3fd33332;
        z = x*x;
        c5 = lbl_80337B68;
        r = lbl_80337B60;
        c4 = lbl_80337B70;
        c3 = lbl_80337B78;
        asm("" : "+f"(z), "+f"(r), "+f"(c5), "+f"(c4), "+f"(c3));
        r = z*r+c5;
        asm("" : "+f"(r) : : "fr13");
        c2 = lbl_80337B80;
        /* Release C5 before reusing f12 for C1, after loading C2. */
        asm("" : "+f"(c2) : : "fr12");
        c1 = lbl_80337B88;
        asm("" : "+f"(c1), "+f"(c2), "+f"(r));
        r = z*r+c4;
        r = z*r+c3;
        r = z*r+c2;
        r = z*r+c1;
        poly = z*r;
    }
    if (ix <= limit) {
        r = x*y;
        a = lbl_80337B58;
        result = lbl_80337B90;
        r = z*poly-r;
        result = z*result-r;
    } else {
        /* Form an exact offset with a zero low word for cancellation control. */
        if (ix > 0x3fe90000) qx = lbl_80337B98;
        else {
            register Bits qbits asm("r11");
            qbits.words[0] = ix-0x00200000;
            qbits.words[1] = 0;
            asm("" : "+r"(qbits.u));
            bits.u = qbits.u;
            asm("" : : "m"(bits.d));
            copy = bits.d;
            asm("" : "+f"(copy));
            qx = copy;
        }
        r = x*y;
        /* Keep the product before the two coefficient loads. No asm is emitted. */
        asm volatile("" : "+f"(r) : : "memory");
        a = lbl_80337B58;
        result = lbl_80337B90;
        a = a-qx;
        asm("" : "+f"(a), "+f"(r), "+f"(result));
        result = z*result-qx;
        asm("" : "+f"(result), "+f"(r));
        r = z*poly-r;
        result = result-r;
    }
    return a-result;
}

extern const double lbl_80337BA0, lbl_80337BA8, lbl_80337BB0, lbl_80337BB8;
extern const double lbl_80337BC0, lbl_80337BC8, lbl_80337BD0;

double func_801B6040(double x, double y, int iy)
{
    union { double d; unsigned long long u; int words[2]; } bits;
    register double xx asm("fr8") = x;
    register double copy asm("fr0");
    register double z asm("fr9");
    register double r asm("fr0");
    register double v asm("fr7");
    register double s5 asm("fr10");
    register double s4 asm("fr12");
    register double s3 asm("fr11");
    register double s2 asm("fr13");
    register double result asm("fr1");
    register int limit asm("r0");
    int ix;
    copy = xx;
    bits.d = copy;
    ix = bits.words[0] & 0x7fffffff;
    /* Empty constraints retain the original register lifetimes and schedule. */
    asm("" : "+r"(ix) : : "r0");
    limit = 0x3e3fffff;
    if (ix <= limit)
        if ((int)xx == 0) return x;

    /* Horner evaluation with the original S6 through S2 coefficients. */
    z = xx*xx;
    r = lbl_80337BA0;
    s5 = lbl_80337BA8;
    s4 = lbl_80337BB0;
    s3 = lbl_80337BB8;
    asm("" : "+f"(z), "+f"(r), "+f"(s5), "+f"(s4), "+f"(s3));
    r = z*r+s5;
    asm("" : "+f"(r) : : "fr13");
    s2 = lbl_80337BC0;
    asm("" : "+f"(s2), "+f"(z));
    v = z*xx;
    asm("" : "+f"(v), "+f"(r));
    r = z*r+s4;
    r = z*r+s3;
    r = z*r+s2;

    /* Select the direct kernel or the compensated argument-tail form. */
    if (iy == 0) {
        result = lbl_80337BC8;
        result = z*r+result;
        result = v*result+xx;
        return result;
    }
    r = v*r;
    result = lbl_80337BD0;
    s2 = lbl_80337BC8;
    asm("" : "+f"(r), "+f"(result), "+f"(s2));
    s2 = v*s2;
    asm("" : "+f"(s2), "+f"(result));
    result = y*result-r;
    result = z*result-y;
    result = result-s2;
    result = xx-result;
    return result;
}

extern const int lbl_80338BD0[] __attribute__((section(".sdata2")));

extern const int lbl_80338AC8[] __attribute__((section(".sdata2")));

int func_801B60EC(double x, double *out)
{

    /* @(#)e_rem_pio2.c 5.1 93/09/24 */
    /*
     * ====================================================
     * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
     *
     * Developed at SunPro, a Sun Microsystems, Inc. business.
     * Permission to use, copy, modify, and distribute this
     * software is freely granted, provided that this notice
     * is preserved.
     * ====================================================
     *
     */

    extern const double lbl_80337BD8, lbl_80337BE0, lbl_80337BE8, lbl_80337BF0, lbl_80337BF8;
    extern const double lbl_80337C00, lbl_80337C08, lbl_80337C18, lbl_80337C20;
    extern int func_801B698C(double *, double *, int, int, int, const int *);

    double z;
    double t;
    register double fn asm("fr9");
    double r;
    double w;
    double tx[3];
    union {
        double d;
        unsigned int w[2];
        unsigned long long u;
    } bits;
    int i, n, ix, hx;
    register int j asm("r8");
    int e0, nx;
    register double *y asm("r30") = out;
    asm("" : : "r"(y));

    {
        register double copy asm("fr0") = x;
        asm("" : "+f"(copy));
        bits.d = copy;
        {
            register unsigned msw asm("r9");
            asm("lwz %0,%1\n\tlwz 10,%L1" : "=r"(msw) : "m"(bits.u) : "r10");
            hx = msw;
        }
    } /* high word of x */
    ix = hx & 0x7fffffff;
    asm("" : : "r"(ix));
    if (ix <= 0x3fe921fb) /* |x| ~<= pi/4 , no need for reduction */
    {
        y[0] = x;
        y[1] = lbl_80337BD8;
        return 0;
    }
    if (ix < 0x4002d97c) { /* |x| < 3pi/4, special case with n=+-1 */
        if (hx > 0) {
            register int lim asm("r0") = 0x3ff921fb;
            int masked = ix;
            register double high asm("fr0") = lbl_80337BE0;
            asm("" : "+f"(high) : "r"(lim));
            {
                register double first asm("fr11") = x - high;
                asm("" : "+f"(first));
                z = first;
            }
            if (masked != lim) { /* 33+53 bit pi is good enough */
                y[0] = z - lbl_80337BE8;
                y[1] = (z - y[0]) - lbl_80337BE8;
            } else { /* near pi/2, use 33+33+53 bit pi */
                z -= lbl_80337BF0;
                y[0] = z - lbl_80337BF8;
                y[1] = (z - y[0]) - lbl_80337BF8;
            }
            return 1;
        } else { /* negative x */
            register int lim asm("r0") = 0x3ff921fb;
            int masked = ix;
            register double high asm("fr0") = lbl_80337BE0;
            asm("" : "+f"(high) : "r"(lim));
            {
                register double first asm("fr11") = x + high;
                asm("" : "+f"(first));
                z = first;
            }
            if (masked != lim) { /* 33+53 bit pi is good enough */
                y[0] = z + lbl_80337BE8;
                y[1] = (z - y[0]) + lbl_80337BE8;
            } else { /* near pi/2, use 33+33+53 bit pi */
                z += lbl_80337BF0;
                y[0] = z + lbl_80337BF8;
                y[1] = (z - y[0]) + lbl_80337BF8;
            }
            return -1;
        }
    }
    if (ix <= 0x413921fb) {
        register double inv asm("fr13"), rounding asm("fr12");
        double scaled;
        double head, tail;
        t = func_801B535C(x);
        rounding = lbl_80337C08;
        asm("" : : "f"(rounding));
        inv = lbl_80337C00;
        scaled = t * inv + rounding;
        asm("lfd %0,%2\n\tlfd %1,%3" : "=f"(head), "=f"(tail) : "m"(lbl_80337BE0), "m"(lbl_80337BE8));
        n = (int)scaled;
        fn = (double)n;
        asm("" : "+f"(fn));
        {
            register double product asm("fr12") = fn * head;
            w = fn * tail;
            asm("" : "+f"(w), "+f"(product));
            r = t - product;
        }
        if (n < 32 && ix != lbl_80338BD0[n - 1]) {
            y[0] = r - w; /* quick check no cancellation */
        } else {
            unsigned int high;
            asm("srawi %0,%1,20" : "=r"(j) : "r"(ix));
            y[0] = r - w;
            {
                bits.d = y[0];
                {
                    register unsigned msw asm("r9");
                    asm("lwz %0,%1\n\tlwz 10,%L1" : "=r"(msw) : "m"(bits.u) : "r10");
                    high = msw;
                }
            }
            i = j - ((high >> 20) & 0x7ff);
            if (i > 16) { /* 2nd iteration needed, good to 118 */
                t = r;
                w = fn * lbl_80337BF0;
                r = t - w;
                w = fn * lbl_80337BF8 - ((t - r) - w);
                y[0] = r - w;
                {
                    bits.d = y[0];
                    {
                        register unsigned msw asm("r9");
                        asm("lwz %0,%1\n\tlwz 10,%L1" : "=r"(msw) : "m"(bits.u) : "r10");
                        high = msw;
                    }
                }
                i = j - ((high >> 20) & 0x7ff);
                if (i > 49) { /* 3rd iteration need, 151 bits acc */
                    t = r;    /* will cover all possible cases */
                    w = fn * lbl_80337C18;
                    r = t - w;
                    w = fn * lbl_80337C20 - ((t - r) - w);
                    y[0] = r - w;
                }
            }
        }
        y[1] = (r - y[0]) - w;
        if (hx < 0) {
            y[0] = -y[0];
            y[1] = -y[1];
            return -n;
        } else
            return n;
    }

    if (ix >= 0x7ff00000) { /* x is inf or NaN */
        y[0] = y[1] = x - x;
        return 0;
    }
    /* Normalize the magnitude, then split it into base-2^24 digits. */
    {
        register int exp asm("r8");
        register unsigned shifted asm("r0");
        register unsigned long long raw asm("r11");
        register unsigned low asm("r10"), high asm("r9");
        bits.d = x;
        asm("" : : "m"(bits));
        raw = bits.u;
        /* Preserve the scratch store from f11. Both words are
         * replaced below before the normalized value is loaded. */
        asm("stfd 11,%0" : "=m"(bits) : "r"(raw));
        low = (unsigned)raw;
        asm("" : : "r"(low));
        asm("srawi %0,%1,20" : "=r"(exp) : "r"(ix));
        e0 = exp - 1046;
        shifted = (unsigned)e0 << 20;
        asm("" : "+r"(shifted));
        high = (unsigned)ix - shifted;
        asm("" : "+r"(high), "+r"(low) : "r"(e0));
        bits.w[0] = high;
        bits.w[1] = low;
        asm("" : : "m"(bits));
        asm("fmr %0,%1" : "=f"(z) : "f"(bits.d));
    }
    {
        double *base, *cursor, *last;
        double factor;
        asm volatile("" : "+f"(z) : : "memory");
        asm("la %0,%3\n\taddi %1,%0,8\n\tmr %2,%0"
            : "=&b"(base), "=r"(last), "=b"(cursor)
            : "m"(tx[0]));
        do {
            double part;
            asm("" : "+f"(z));
            /* Hoist the 24-bit radix with the signed conversion bias. */
            asm("" : "=f"(factor) : "0"(16777216.0), "f"(4503601774854144.0), "b"(0x43300000));
            *cursor = (double)(int)z;
            part = z - *cursor;
            ++cursor;
            asm("" : "+f"(part) : "r"(cursor));
            z = part * factor;
        } while ((int)cursor <= (int)last);
        tx[2] = z;
        nx = 3;
        while (base[nx - 1] == lbl_80337BD8)
            nx--;
    }
    n = func_801B698C(tx, y, e0, nx, 2, lbl_80338AC8);
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}

float func_801B6450(float arg, float y)
{
    extern const float lbl_80337C30, lbl_80337C34, lbl_80337C38;
    extern const float lbl_80337C3C, lbl_80337C40, lbl_80337C44;
    extern const float lbl_80337C48, lbl_80337C4C, lbl_80337C50;

    union { float f; int i; } bits;
    register int qword asm("r0");
    float x = arg;
    int raw;
    register int limit asm("r0");
    int ix;
    register float copy asm("fr0") = x;
    float z;
    register float r asm("fr0");
    register float poly asm("fr12");
    register float result asm("fr1");
    float qx;
    register float a asm("fr13");

    /* Empty constraints retain the original copies and instruction schedule. */
    asm("" : "+f"(copy), "+f"(x));
    bits.f = copy;
    raw = bits.i;
    ix = raw & 0x7fffffff;
    asm("" : : "r"(ix) : "r0");
    limit = 0x31ffffff;
    if (ix <= limit) {
        if ((int)x == 0) return lbl_80337C30;
    }
    /* Evaluate the cosine polynomial in the original Horner order. */
    {
        register float c5 asm("fr13"), c4, c3 asm("fr12"), c2 asm("fr11");
        limit = 0x3e999999;
        z = x*x;
        c5 = lbl_80337C38;
        r = lbl_80337C34;
        c4 = lbl_80337C3C;
        asm("" : "+f"(z), "+f"(r), "+f"(c5), "+f"(c4));
        r = z*r+c5;
        asm volatile("" : "+f"(r) : "r"(limit) : "memory");
        c3 = lbl_80337C40;
        c2 = lbl_80337C44;
        asm volatile("" : "+r"(limit) : "f"(c2));
        asm("" : "+f"(r) : "f"(c3), "f"(c2), "r"(limit) : "fr13");
        c5 = lbl_80337C48;
        asm("" : "+f"(r) : "f"(c5));
        r = z*r+c4;
        r = z*r+c3;
        r = z*r+c2;
        r = z*r+c5;
        poly = z*r;
    }
    /* Use a cancellation-safe offset for the larger reduced arguments. */
    if (ix <= limit) {
        r = x*y;
        a = lbl_80337C30;
        result = lbl_80337C4C;
        r = z*poly-r;
        result = z*result-r;
    } else {
        if (ix > 0x3f480000) {
            union { float f; int i; } literal;
            literal.f = lbl_80337C50;
            qword = literal.i;
            asm("" : "+r"(qword));
        } else {
            qword = ix - 0x01000000;
            asm("" : "+r"(qword));
        }
        bits.i = qword;
        asm("" : : "m"(bits));
        r = x*y;
        result = lbl_80337C4C;
        asm volatile("" : "+f"(result) : : "memory");
        qx = bits.f;
        r = z*poly-r;
        a = lbl_80337C30;
        result = z*result-qx;
        a = a-qx;
        result = result-r;
    }
    return a-result;
}

float func_801B6538(float arg, float y, int iy)
{
    extern const float lbl_80337C54, lbl_80337C58, lbl_80337C5C;
    extern const float lbl_80337C60, lbl_80337C64, lbl_80337C68, lbl_80337C6C;

    union { float f; int i; } bits;
    register float x asm("fr8") = arg;
    int ix;
    float z;
    register float v asm("fr7");
    register float r asm("fr0");
    register float c5 asm("fr11");
    float c4;
    register float c3 asm("fr12"), c2 asm("fr13");
    register float result asm("fr1");

    /* Keep the original word extraction before forming the tiny-input limit. */
    bits.f = x;
    ix = bits.i & 0x7fffffff;
    asm("" : : "r"(ix));
    if (ix < 0x32000000) {
        if ((int)x == 0) return arg;
    }

    /* Empty constraints retain the original Horner evaluation schedule. */
    z = x * x;
    r = lbl_80337C54;
    asm volatile("" : "+f"(r));
    c5 = lbl_80337C58;
    c4 = lbl_80337C5C;
    r = z * r + c5;
    asm("" : "+f"(r) : "f"(c4) : "memory");
    c3 = lbl_80337C60;
    c2 = lbl_80337C64;
    asm("" : "+f"(x), "+f"(r) : "f"(c3), "f"(c2), "f"(c4));
    v = z * x;
    asm("" : "+f"(r) : "f"(v));
    r = z * r + c4;
    r = z * r + c3;
    r = z * r + c2;
    if (iy == 0) {
        result = lbl_80337C68;
        result = z * r + result;
        result = v * result + x;
        return result;
    } else {
        /* Compensate for the low part of the reduced argument. */
        r = v * r;
        asm("" : "+f"(r));
        result = lbl_80337C6C;
        c2 = lbl_80337C68;
        result = y * result - r;
        c2 = v * c2;
        asm("" : "+f"(result), "+f"(c2));
        result = z * result - y;
        result = result - c2;
        result = x - result;
        return result;
    }
}

extern const int lbl_80338FF0[] __attribute__((section(".sdata2")));

extern const int lbl_80338CD8[] __attribute__((section(".sdata2")));

int func_801B65E4(float x, float *argy)
{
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
    extern const float lbl_80337C70, lbl_80337C74, lbl_80337C78;
    extern const float lbl_80337C7C, lbl_80337C80, lbl_80337C84, lbl_80337C88;
    extern const float lbl_80337C98, lbl_80337C9C;
    extern int func_801B7384(float *, float *, int, int, int, const int *);

    float z, w, t, r, fn, tx[3];
    int e0, i, n, nx;
    register int j asm("r9");
    volatile union {
        double d;
        unsigned w[2];
        float f;
        int i;
    } cv;
    register float *y asm("r31") = argy;
    register int hx asm("r29");
    register int ix asm("r30");
    register int limit asm("r0");
    register float copy asm("fr0");

    asm("" : "+r"(y));
    copy = x;
    asm("" : "+f"(copy));
    cv.f = copy;
    asm("" : : "m"(cv));
    hx = cv.i;
    asm("" : "+r"(hx));
    ix = hx & 0x7fffffff;
    asm("" : "+r"(ix) : : "r0");
    limit = 0x3f490fd8;
    if (ix <= limit) {
        y[0] = x;
        y[1] = lbl_80337C70;
        return 0;
    }
    if (ix <= 0x4016cbe3) {
        if (hx > 0) {
            register int masked asm("r9") = hx & 0x7ffffff0;
            limit = 0x3fc90fd0;
            {
                float hi;
                asm("" : "+r"(masked), "+r"(limit));
                hi = lbl_80337C74;
                asm("" : "+f"(hi) : "r"(masked));
                z = x - hi;
            }
            if (masked != limit) {
                y[0] = z - lbl_80337C78;
                y[1] = (z - y[0]) - lbl_80337C78;
            } else {
                z -= lbl_80337C7C;
                y[0] = z - lbl_80337C80;
                y[1] = (z - y[0]) - lbl_80337C80;
            }
            return 1;
        } else {
            register int masked asm("r9") = hx & 0x7ffffff0;
            limit = 0x3fc90fd0;
            {
                float hi;
                asm("" : "+r"(masked), "+r"(limit));
                hi = lbl_80337C74;
                asm("" : "+f"(hi) : "r"(masked));
                z = x + hi;
            }
            if (masked != limit) {
                y[0] = z + lbl_80337C78;
                y[1] = (z - y[0]) + lbl_80337C78;
            } else {
                z += lbl_80337C7C;
                y[0] = z + lbl_80337C80;
                y[1] = (z - y[0]) + lbl_80337C80;
            }
            return -1;
        }
    }
    /* Repeat the subtraction if cancellation removed too many exponent bits. */
    if (ix <= 0x43490f80) {
        float half;
        float inv;
        float scaled;
        float head;
        float tail;
        t = func_801B5CF8(x);
        half = lbl_80337C88;
        asm("" : : "f"(half));
        inv = lbl_80337C84;
        scaled = t * inv + half;
        asm("lfs %0,%2\n\tlfs %1,%3" : "=f"(head), "=f"(tail) : "m"(lbl_80337C74), "m"(lbl_80337C78));
        n = (int)scaled;
        fn = (float)n;
        {
            register float product asm("fr12") = fn * head;
            w = fn * tail;
            asm("" : "+f"(w), "+f"(product));
            r = t - product;
        }
        if (n < 32 && (hx & 0x7fffff00) != lbl_80338FF0[n - 1]) {
            y[0] = r - w;
        } else {
            j = ix >> 23;
            asm("" : "+r"(j));
            {
                float result = r - w;
                y[0] = result;
                asm("" : "+f"(result) : "m"(y[0]));
                cv.f = result;
            }
            asm("" : : "m"(cv));
            i = j - ((cv.i >> 23) & 0xff);
            if (i > 8) {
                t = r;
                w = fn * lbl_80337C7C;
                r = t - w;
                w = fn * lbl_80337C80 - ((t - r) - w);
                {
                    float result = r - w;
                    y[0] = result;
                    asm("" : "+f"(result) : "m"(y[0]));
                    cv.f = result;
                }
                asm("" : : "m"(cv));
                i = j - ((cv.i >> 23) & 0xff);
                if (i > 25) {
                    t = r;
                    w = fn * lbl_80337C98;
                    r = t - w;
                    w = fn * lbl_80337C9C - ((t - r) - w);
                    y[0] = r - w;
                }
            }
        }
        y[1] = (r - y[0]) - w;
        if (hx < 0) {
            y[0] = -y[0];
            y[1] = -y[1];
            return -n;
        }
        return n;
    }
    if (ix >= 0x7f800000) {
        y[0] = y[1] = x - x;
        return 0;
    }
    /* Split a finite large magnitude into base-256 digits for the kernel. */
    e0 = (ix >> 23) - 134;
    cv.i = ix - ((unsigned)e0 << 23);
    z = cv.f;
    asm volatile("" : "+f"(z) : : "memory");
    {
        float factor;
        float *base, *last, *cursor;

        /* Form the first and last digit addresses together. Keep the
         * original base live for the trailing-zero scan. */
        asm("la %0,%3\n\tla %1,%4\n\tmr %2,%0"
            : "=&b"(base), "=r"(last), "=b"(cursor)
            : "m"(tx[0]), "m"(tx[1]));
        do {
            float part;
            asm("" : : "b"(base));
            {
                register float input asm("fr13") = z;
                asm("" : "+f"(input));
                /* Schedule 256 with the double bias (2^52 + 2^31) and
                 * high word used by the signed integer conversion. */
                asm("" : "=f"(factor) : "0"(256.0f), "f"(4503601774854144.0), "b"(0x43300000));
                *cursor = (float)(int)input;
            }
            part = z - *cursor;
            ++cursor;
            asm("" : "+f"(part) : "r"(cursor));
            z = part * factor;
        } while ((int)cursor <= (int)last);
        tx[2] = z;
        nx = 3;
        while (base[nx - 1] == lbl_80337C70)
            nx--;
    }
    n = func_801B7384(tx, y, e0, nx, 2, lbl_80338CD8);
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}

double func_801B6934(double x, double y)
{
    typedef union { double d; unsigned long long u; unsigned int words[2]; } Bits;
    register Bits input asm("r9");
    register Bits sign asm("r7");
    register Bits saved_sign asm("r11");
    register Bits result asm("r7");
    Bits storage[2];
    register double copy asm("fr0") = x;
    /* Empty constraints preserve the original copies and full word pairs. */
    asm("" : "+f"(copy));
    storage[0].d = copy;
    input.u = storage[0].u;
    asm("" : "+r"(input.u), "+f"(x), "+f"(y) : "m"(storage[0]));
    storage[1].d = y;
    sign.u = storage[1].u;
    asm("" : "+r"(sign.u), "+r"(input.u) : "m"(storage[1]));
    saved_sign.u = sign.u;
    asm("" : "+r"(saved_sign.u), "+f"(x));
    storage[0].d = x;
    result.u = storage[0].u;
    asm("" : "+r"(result.u), "+r"(input.u), "+r"(saved_sign.u));
    result.words[0] = (input.words[0] & 0x7fffffffU) | (saved_sign.words[0] & 0x80000000U);
    /* Use the first local slot again for the assembled double. */
    storage[0].u = result.u;
    asm("" : : "m"(storage[0]));
    copy = storage[0].d;
    asm("" : "+f"(copy));
    return copy;
}

INCLUDE_ASM(func_801B698C)
{
#include "asm/nonmatchings/runtime/scalar_math/func_801B698C.s"
}



INCLUDE_ASM(func_801B7384)
{
#include "asm/nonmatchings/runtime/scalar_math/func_801B7384.s"
}

extern const float lbl_80337D20, lbl_80337D24;

float func_801B7C10(float x)
{
    union { float f; int i; } bits;
    register int i0 asm("r11");
    int j0, i;
    register int word asm("r0");
    bits.f = x;
    word = bits.i;
    asm("" : "+r"(word));
    i0 = word;
    j0 = ((i0 >> 23) & 0xff) - 0x7f;
    if (j0 < 23) {
        if (j0 < 0) {
            if (x + lbl_80337D20 > lbl_80337D24) {
                if (i0 >= 0) {
                    i0 = 0;
                } else {
                    register unsigned mask asm("r0") = i0 & 0x7fffffffU;
                    register unsigned inv asm("r9");
                    /* Empty constraints retain the original mask registers. */
                    asm("" : "+r"(mask));
                    /* Keep comparison and negation separate for borrow selection. */
                    mask = (mask == 0);
                    mask = -mask;
                    asm("" : "+r"(mask));
                    inv = ~mask;
                    asm("" : "+r"(inv));
                    i0 = (i0 & mask) | (0xbf800000U & inv);
                }
            }
        } else {
            i = 0x007fffff >> j0;
            if ((i0 & i) == 0) return x;
            if (x + lbl_80337D20 > lbl_80337D24) {
                if (i0 < 0) i0 += 0x00800000 >> j0;
                i0 &= ~i;
            }
        }
    } else {
        if (j0 == 0x80) return x + x;
        else return x;
    }
    bits.i = i0;
    return bits.f;
}

float func_801B7CE8(float x, int n)
{
    extern float lbl_80337D28, lbl_80337D2C, lbl_80337D30, lbl_80337D34;
    extern float func_801B7E04(float x, float y);
    union { float f; int i; } bits;
    register int word asm("r0");
    register int ix asm("r11");
    register int k asm("r9");

    /* Empty constraints preserve the original copies and register lifetimes. */
    bits.f = x;
    word = bits.i;
    asm("" : "+r"(word));
    ix = word;
    asm("" : "+r"(ix));
    k = (ix & 0x7f800000) >> 23;
    if (k == 0) {
        if ((ix & 0x7fffffff) == 0) return x;
        /* Normalize a subnormal input before adjusting its exponent. */
        x *= lbl_80337D28;
        bits.f = x;
        word = bits.i;
        asm("" : "+r"(word));
        ix = word;
        asm("" : "+r"(ix));
        k = (ix & 0x7f800000) >> 23;
        asm("" : "+r"(k) : : "r0");
        word = -50000;
        k -= 25;
        asm("" : "+r"(word), "+r"(k));
        if (n < word) return lbl_80337D2C*x;
    }
    if (k == 0xff) return x+x;
    k = k+n;
    if (k > 0xfe) return func_801B7E04(lbl_80337D30, x)*lbl_80337D30;
    if (k > 0) {
        k <<= 23;
        asm("" : "+r"(k));
        word = (ix & 0x807fffff) | k;
        asm("" : "+r"(word));
        bits.i = word;
        x = bits.f;
        asm("" : "+f"(x) : : "fr0", "fr1");
        return x;
    }
    if (k <= -25) {
        if (n > 50000) return func_801B7E04(lbl_80337D30, x)*lbl_80337D30;
        return func_801B7E04(lbl_80337D2C, x)*lbl_80337D2C;
    }
    /* Reassemble a normal value and scale it into the subnormal range. */
    k += 25;
    k <<= 23;
    asm("" : "+r"(k));
    word = (ix & 0x807fffff) | k;
    asm("" : "+r"(word));
    bits.i = word;
    x = bits.f;
    asm("" : "+f"(x) : : "memory");
    return x*lbl_80337D34;
}



extern double func_801B535C(double);
extern double func_801B4DD8(double);
extern const double lbl_80337880, lbl_80337888, lbl_80337890, lbl_80337898;
extern const double lbl_803378A0, lbl_803378A8, lbl_803378B0, lbl_803378B8;
extern const double lbl_803378C0, lbl_803378C8, lbl_803378D0, lbl_803378D8;
extern const double lbl_803378E0, lbl_803378E8, lbl_803378F0, lbl_803378F8;

double func_801B40E4(double arg)
{
    typedef union { double d; unsigned long long u; int w[2]; } Bits;
    Bits storage[2];
    register Bits input asm("r9");
    register double x asm("fr6") = arg;
    register double copy asm("fr0");
    register int limit asm("r0");
    double t, w;
    register double s asm("fr1");
    register double p asm("fr30"), q asm("fr29");
    register double rootarg asm("fr1");
    register double one asm("fr5");
    int hx, ix;
    /* Empty constraints preserve copies, word pairs and evaluation order. */
    copy = x;
    asm("" : "+f"(copy), "+f"(x));
    storage[0].d = copy;
    input.u = storage[0].u;
    asm("" : "+r"(input.u), "+f"(copy));
    hx = input.w[0];
    ix = hx & 0x7fffffff;
    asm("" : "+r"(ix) : : "r0");
    limit = 0x3fefffff;
    /* Handle endpoints and out-of-domain inputs without losing NaN arithmetic. */
    if (ix > limit) {
        storage[0].d = copy;
        input.u = storage[0].u;
        asm("" : "+r"(input.u), "+r"(ix) : : "r0");
        {
            register int low asm("r10") = input.w[1];
            asm("" : "+r"(low), "+r"(ix) : : "r0");
            limit = ix - 0x3ff00000;
            if ((low | limit)==0) {
                register double lo asm("fr1") = lbl_80337888;
                register double hi asm("fr0") = lbl_80337880;
                asm("" : : "r"(input.u));
                asm("" : "+f"(lo), "+f"(hi));
                lo = x * lo;
                asm("" : "+f"(lo));
                return x * hi + lo;
            }
            {
                register double result asm("fr1") = x - x;
                asm("" : "+f"(result));
                return result / result;
            }
        }
    } else if (ix < 0x3fe00000) {
        if (ix < 0x3e400000) {
            register double huge asm("fr0") = lbl_80337890;
            register double unity asm("fr13") = lbl_80337898;
            asm("" : "+f"(huge), "+f"(unity));
            huge = x + huge;
            one = unity;
            asm("" : "+f"(huge), "+f"(one));
            if (huge > unity) return x;
        } else {
            t = x * x;
            one = lbl_80337898;
        }
        {
            /* Horner evaluation of the numerator and denominator for |x| < 1/2. */
            register double pv asm("fr0"), qv asm("fr13");
            register double c4 asm("fr13"), c3 asm("fr12"), c2 asm("fr7");
            register double c1 asm("fr8"), c0 asm("fr9");
            register double d3 asm("fr11"), d2 asm("fr10"), d1 asm("fr12");
            register double div asm("fr8");
            c4 = lbl_803378A8;
            pv = lbl_803378A0;
            c3 = lbl_803378B0;
            asm("" : "+f"(c4), "+f"(pv), "+f"(c3));
            pv = t * pv + c4;
            asm volatile("" : "+f"(pv) : : "memory");
            c2 = lbl_803378B8;
            qv = lbl_803378D0;
            d3 = lbl_803378D8;
            c1 = lbl_803378C0;
            asm("" : "+f"(pv), "+f"(c2), "+f"(qv), "+f"(d3), "+f"(c1));
            pv = t * pv + c3;
            asm volatile("" : "+f"(pv) : : "memory");
            d2 = lbl_803378E0;
            c0 = lbl_803378C8;
            asm("" : "+f"(pv), "+f"(d2), "+f"(c0));
            asm("" : "+f"(qv) : "f"(c0));
            qv = t * qv + d3;
            asm volatile("" : "+f"(qv) : : "memory");
            d1 = lbl_803378E8;
            asm("" : "+f"(qv), "+f"(d1));
            asm("" : "+f"(pv) : "f"(d1));
            pv = t * pv + c2;
            asm("" : "+f"(qv) : "f"(pv));
            qv = t * qv + d2;
            asm("" : "+f"(pv) : "f"(qv));
            pv = t * pv + c1;
            asm("" : "+f"(qv) : "f"(pv));
            qv = t * qv + d1;
            asm("" : "+f"(pv) : "f"(qv));
            pv = t * pv + c0;
            asm("" : "+f"(qv) : "f"(pv));
            q = t * qv + one;
            asm("" : "+f"(pv) : "f"(q));
            p = t * pv;
            div = p / q;
            asm("" : "+f"(div));
            w = div;
        }
        return x + x * w;
    }
    /* Reduce around one, retaining the polynomial across the square-root call. */
    s = func_801B535C(x);
    {
        register double half asm("fr13");
        register double pv asm("fr0"), qv asm("fr13");
        register double c4 asm("fr12"), c3 asm("fr7"), c2 asm("fr6");
        register double c1 asm("fr9"), c0 asm("fr8"), diff asm("fr8");
        register double d3 asm("fr11"), d2 asm("fr10"), d1 asm("fr12");
        one = lbl_80337898;
        half = lbl_803378F0;
        diff = one - s;
        c4 = lbl_803378A8;
        pv = lbl_803378A0;
        c3 = lbl_803378B0;
        asm("" : "+f"(one), "+f"(half), "+f"(diff));
        asm("" : "+f"(c4), "+f"(pv), "+f"(c3));
        t = diff * half;
        asm volatile("" : "+f"(t) : : "memory");
        c2 = lbl_803378B8;
        qv = lbl_803378D0;
        d3 = lbl_803378D8;
        c1 = lbl_803378C0;
        asm("" : "+f"(t), "+f"(c2), "+f"(qv), "+f"(d3), "+f"(c1));
        pv = t * pv + c4;
        asm volatile("" : "+f"(pv) : : "memory");
        d2 = lbl_803378E0;
        c0 = lbl_803378C8;
        asm("" : "+f"(pv), "+f"(d2), "+f"(c0));
        asm("" : "+f"(qv) : "f"(c0));
        qv = t * qv + d3;
        asm volatile("" : "+f"(qv) : : "memory");
        d1 = lbl_803378E8;
        asm("" : "+f"(qv), "+f"(d1));
        asm("" : "+f"(pv) : "f"(d1));
        pv = t * pv + c3;
        asm("" : "+f"(qv) : "f"(pv));
        qv = t * qv + d2;
        asm("" : "+f"(pv) : "f"(qv));
        pv = t * pv + c2;
        asm("" : "+f"(qv) : "f"(pv));
        qv = t * qv + d1;
        asm("" : "+f"(pv) : "f"(qv));
        pv = t * pv + c1;
        asm("" : "+f"(t) : "f"(pv));
        rootarg = t;
        asm("" : "+f"(rootarg), "+f"(qv), "+f"(pv));
        q = t * qv + one;
        asm("" : "+f"(pv) : "f"(q));
        pv = t * pv + c0;
        p = t * pv;
    }
    s = func_801B4DD8(rootarg);
    if (ix>=0x3fef3333) {
        register double div asm("fr8") = p / q;
        register double lo asm("fr0"), hi asm("fr12"), val asm("fr13");
        asm("" : "+f"(div));
        lo = lbl_80337888;
        hi = lbl_80337880;
        val = s + s * div;
        asm("" : "+f"(val), "+f"(lo), "+f"(hi));
        val = val + val;
        val = val - lo;
        t = hi - val;
    } else {
        {
            /* Zero the root's low word before computing its correction. */
            register Bits saved asm("r11"), trunc asm("r9");
            storage[1].d = s;
            asm("" : : "m"(storage[1]));
            saved.u = storage[1].u;
            asm("" : "+r"(saved.u));
            trunc.u = saved.u;
            asm("" : "+r"(trunc.u));
            trunc.w[1] = 0;
            storage[0].u = trunc.u;
        }
        asm("" : : "m"(storage[0]));
        copy = storage[0].d;
        asm("" : "+f"(copy));
        {
            register double truncroot asm("fr8") = copy;
            register double err asm("fr0"), lo asm("fr12"), quarter asm("fr9");
            register double sum asm("fr13"), ratio asm("fr10"), twice_s asm("fr11");
            asm volatile("" : "+f"(truncroot) : : "memory");
            err = truncroot * truncroot;
            asm volatile("" : "+f"(err) : : "memory");
            lo = lbl_80337888;
            quarter = lbl_803378F8;
            asm("" : "+f"(err), "+f"(lo), "+f"(quarter));
            err = t - err;
            asm("" : "+f"(truncroot) : "f"(err));
            sum = s + truncroot;
            asm("" : "+f"(p), "+f"(q) : "f"(sum));
            ratio = p / q;
            asm("" : "+f"(err), "+f"(sum) : "f"(ratio));
            err = err / sum;
            err = err + err;
            asm("" : "+f"(s) : "f"(err));
            twice_s = s + s;
            asm("" : "+f"(truncroot) : "f"(twice_s));
            sum = truncroot + truncroot;
            asm("" : "+f"(lo) : "f"(sum));
            lo = lo - err;
            asm("" : "+f"(quarter) : "f"(lo));
            q = quarter - sum;
            asm("" : "+f"(twice_s) : "f"(q));
            p = twice_s * ratio - lo;
            asm("" : "+f"(err) : "f"(p));
            err = p - q;
            t = quarter - err;
        }
    }
    if (hx > 0) return t;
    return - t;
}

extern float func_801B5900(float x);

extern const float lbl_80337AA0, lbl_80337AA4, lbl_80337AA8;

extern const float lbl_80337AAC, lbl_80337AB0, lbl_80337AB4;

extern const float lbl_80337AB8, lbl_80337ABC, lbl_80337AC0;

extern const float lbl_80337AC4, lbl_80337AC8, lbl_80337ACC;

extern const float lbl_80337AD0, lbl_80337AD4, lbl_80337AD8;

extern const float lbl_80337ADC, lbl_80337AE0, lbl_80337AE4;

float func_801B5478(float arg)
{
    union { float f; int i; } bits;
    register int hx asm("r9");
    register int ix asm("r11");
    register int limit asm("r0");
    register float x asm("fr7") = arg;
    register float copy asm("fr0") = x;
    register float z asm("fr30");
    register float p asm("fr31");
    register float q asm("fr29");
    register float r asm("fr10");
    register float s asm("fr6");
    /* Empty constraints retain the original copies, FPR lifetimes and schedule. */
    asm("" : "+f"(copy), "+f"(x));
    bits.f = copy;
    hx = bits.i;
    ix = hx & 0x7fffffff;
    asm("" : "+r"(ix) : : "r0");
    limit = 0x3f800000;
    if (ix == limit) {
        register float zero asm("fr1") = lbl_80337AA0;
        register float pi asm("fr0") = lbl_80337AA4;
        if (hx > 0) return zero;
        else return pi;
    } else if (ix > 0x3f800000) {
        register float nan asm("fr1") = x-x;
        asm("" : "+f"(nan));
        return nan/nan;
    }
    if (ix < 0x3f000000) {
        if (ix <= 0x23000000) return lbl_80337AA8;
        /* acos(x) = pi/2 - (x - (pio2_lo - x*P(x*x)/Q(x*x))). */
        {
            register float rp asm("fr0");
            register float rq asm("fr13");
            register float c11 asm("fr11"), c10 asm("fr10");
            register float c12 asm("fr12"), c9 asm("fr9"), c8 asm("fr8");
            register float result asm("fr1");
            z = x*x;
            asm volatile("" : "+f"(z) : : "memory");
            rq = lbl_80337AB0;
            rp = lbl_80337AAC;
            c11 = lbl_80337AB4;
            asm volatile("" : "+f"(rq), "+f"(rp), "+f"(c11) : : "memory");
            rp = z*rp+rq;
            asm volatile("" : "+f"(rp) : : "memory");
            c10 = lbl_80337AB8;
            c12 = lbl_80337AC8;
            rq = lbl_80337AC4;
            asm volatile("" : "+f"(c10), "+f"(c12), "+f"(rq) : : "memory");
            rp = z*rp+c11;
            asm volatile("" : "+f"(rp) : : "memory");
            c9 = lbl_80337ABC;
            asm volatile("" : "+f"(c9) : : "memory");
            rq = z*rq+c12;
            asm volatile("" : "+f"(rq) : : "memory");
            c11 = lbl_80337ACC;
            c8 = lbl_80337AC0;
            asm volatile("" : "+f"(c11), "+f"(c8) : : "memory");
            rp = z*rp+c10;
            asm volatile("" : "+f"(rp) : : "memory");
            c12 = lbl_80337AD0;
            asm volatile("" : "+f"(c12) : : "memory");
            rq = z*rq+c11;
            asm volatile("" : "+f"(rq) : : "memory");
            c10 = lbl_80337AD4;
            result = lbl_80337AD8;
            asm volatile("" : "+f"(c10), "+f"(result) : : "memory");
            rp = z*rp+c9;
            asm volatile("" : "+f"(rp) : : "memory");
            c11 = lbl_80337ADC;
            asm volatile("" : "+f"(c11) : : "memory");
            rq = z*rq+c12;
            asm("" : "+f"(rq), "+f"(rp));
            rp = z*rp+c8;
            asm("" : "+f"(rp), "+f"(rq));
            q = z*rq+c10;
            asm("" : "+f"(q), "+f"(rp));
            p = z*rp;
            r = p/q;
            rp = x*r;
            asm("" : "+f"(rp));
            result = result-rp;
            result = x-result;
            result = c11-result;
            return result;
        }
    } else if (hx < 0) {
        /* Negative half-angle form: pi - 2*(sqrt(z) + r*sqrt(z) - pio2_lo). */
        register float one asm("fr6"), rp asm("fr0"), rq asm("fr13");
        register float c12 asm("fr12"), c11 asm("fr11"), c10 asm("fr10");
        register float c9 asm("fr9"), c8 asm("fr8"), c7 asm("fr7");
        register float sqrt_arg asm("fr1");
        register float result asm("fr1");
        one = lbl_80337AD4;
        c12 = lbl_80337AE0;
        asm volatile("" : "+f"(one), "+f"(c12) : : "memory");
        rq = x+one;
        asm volatile("" : "+f"(rq) : : "memory");
        c11 = lbl_80337AB0;
        rp = lbl_80337AAC;
        c8 = lbl_80337AB4;
        asm volatile("" : "+f"(c11), "+f"(rp), "+f"(c8) : : "memory");
        z = rq*c12;
        asm volatile("" : "+f"(z), "+f"(rq), "+f"(c12) : : "memory");
        c7 = lbl_80337AB8;
        c12 = lbl_80337AC8;
        rq = lbl_80337AC4;
        asm volatile("" : "+f"(c7), "+f"(c12), "+f"(rq) : : "memory");
        rp = z*rp+c11;
        asm volatile("" : "+f"(rp) : : "memory");
        c9 = lbl_80337ABC;
        asm volatile("" : "+f"(c9) : : "memory");
        rq = z*rq+c12;
        asm volatile("" : "+f"(rq) : : "memory");
        c11 = lbl_80337ACC;
        c10 = lbl_80337AC0;
        asm volatile("" : "+f"(c11), "+f"(c10) : : "memory");
        sqrt_arg = z;
        asm volatile("" : "+f"(sqrt_arg), "+f"(rp) : : "memory");
        rp = z*rp+c8;
        asm volatile("" : "+f"(rp) : : "memory");
        c12 = lbl_80337AD0;
        asm volatile("" : "+f"(c12) : : "memory");
        rq = z*rq+c11;
        asm("" : "+f"(rq), "+f"(rp));
        rp = z*rp+c7;
        asm("" : "+f"(rp), "+f"(rq));
        rq = z*rq+c12;
        asm("" : "+f"(rq), "+f"(rp));
        rp = z*rp+c9;
        asm("" : "+f"(rp));
        q = z*rq+one;
        asm("" : "+f"(q), "+f"(rp));
        rp = z*rp+c10;
        p = z*rp;
        s = func_801B5900(sqrt_arg);
        asm volatile("" : "+f"(s) : : "memory");
        rp = lbl_80337AD8;
        asm volatile("" : "+f"(rp) : : "memory");
        r = p/q;
        asm volatile("" : "+f"(r) : : "memory");
        rq = lbl_80337AE4;
        asm("" : "+f"(rq));
        rp = r*s-rp;
        result = s+rp;
        asm("" : "+f"(result));
        result = result+result;
        result = rq-result;
        return result;
    } else {
        /* Positive half-angle form with a truncated square root and its tail. */
        register float one asm("fr31");
        register float rp asm("fr0"), rq asm("fr13");
        register float c12 asm("fr12"), c11 asm("fr11"), c10 asm("fr10");
        register float c9 asm("fr9"), c8 asm("fr8"), c7 asm("fr7");
        register float df asm("fr1");
        register int word asm("r0"), masked asm("r9");
        one = lbl_80337AD4;
        rq = lbl_80337AE0;
        asm("" : "+f"(one), "+f"(rq));
        rp = one-x;
        z = rp*rq;
        s = func_801B5900(z);
        asm volatile("" : "+f"(s) : : "memory");
        rq = lbl_80337AB0;
        rp = lbl_80337AAC;
        c11 = lbl_80337AB4;
        asm volatile("" : "+f"(rq), "+f"(rp), "+f"(c11) : : "memory");
        c12 = s;
        asm volatile("" : "+f"(c12) : : "memory");
        c7 = lbl_80337AB8;
        asm volatile("" : "+f"(c7) : : "memory");
        rp = z*rp+rq;
        asm volatile("" : "+f"(rp) : : "memory");
        c9 = lbl_80337ABC;
        rq = lbl_80337AC4;
        asm volatile("" : "+f"(c9), "+f"(rq) : : "memory");
        bits.f = c12;
        asm volatile("" : : "m"(bits) : "memory");
        c12 = lbl_80337AC8;
        asm volatile("" : "+f"(c12) : : "memory");
        rp = z*rp+c11;
        asm volatile("" : "+f"(rp) : : "memory");
        word = bits.i;
        asm volatile("" : "+r"(word) : : "memory");
        rq = z*rq+c12;
        asm volatile("" : "+f"(rq) : : "memory");
        c11 = lbl_80337ACC;
        asm volatile("" : "+f"(c11) : : "memory");
        rp = z*rp+c7;
        asm volatile("" : "+f"(rp) : : "memory");
        masked = word & 0xfffff000;
        asm volatile("" : "+r"(masked) : : "memory");
        bits.i = masked;
        asm volatile("" : : "m"(bits) : "memory");
        rq = z*rq+c11;
        asm volatile("" : "+f"(rq) : : "memory");
        c10 = lbl_80337AD0;
        asm volatile("" : "+f"(c10) : : "memory");
        rp = z*rp+c9;
        asm volatile("" : "+f"(rp) : : "memory");
        df = bits.f;
        c8 = lbl_80337AC0;
        asm volatile("" : "+f"(df), "+f"(c8) : : "memory");
        rq = z*rq+c10;
        asm("" : "+f"(rq), "+f"(c12));
        c12 = df*df;
        asm("" : "+f"(c12), "+f"(rp));
        rp = z*rp+c8;
        asm("" : "+f"(rp), "+f"(rq));
        q = z*rq+one;
        asm("" : "+f"(q), "+f"(c11));
        c11 = s+df;
        asm("" : "+f"(c11), "+f"(rp));
        p = z*rp;
        asm("" : "+f"(p), "+f"(c12));
        c12 = z-c12;
        asm("" : "+f"(c12));
        r = p/q;
        asm("" : "+f"(r), "+f"(c12));
        c12 = c12/c11;
        rp = r*s+c12;
        df = df+rp;
        df = df+df;
        return df;
    }
}

float func_801B56C8(float y, float x)
{
    extern float func_801B5A0C(float x);
    extern float func_801B5CF8(float x);
    extern const float lbl_80337AE8, lbl_80337AEC;
    extern const float lbl_80337AF0, lbl_80337AF4;
    extern const float lbl_80337AF8, lbl_80337AFC, lbl_80337B00, lbl_80337B04;
    extern const float lbl_80337B08, lbl_80337B0C, lbl_80337B10, lbl_80337B14;
    union { float f; int i; } xbits, ybits;
    register int hx asm("r7");
    register int hy asm("r8");
    register int ix asm("r10");
    int iy;
    int m;
    register int k asm("r0");
    register int limit asm("r0");
    float z;
    /* Empty constraints retain the original word extraction and load schedule. */
    xbits.f = x;
    hx = xbits.i;
    asm("" : "+r"(hx));
    ix = hx & 0x7fffffff;
    asm("" : "+r"(ix), "+f"(y));
    ybits.f = y;
    hy = ybits.i;
    asm("" : "+r"(hy));
    iy = hy & 0x7fffffff;
    asm("" : "+r"(iy), "+r"(ix) : : "r0");
    limit = 0x7f800000;
    if ((ix > limit) | (iy > limit)) return x + y;
    if (hx == 0x3f800000) return func_801B5A0C(y);
    /* This spelling retains the zero comparison before the sign-bit shifts. */
    if (iy == 0) {
        m = ((hy >> 31) & 1) | ((hx >> 30) & 2);
    } else {
        m = ((hy >> 31) & 1) | ((hx >> 30) & 2);
    }
    if (iy == 0) {
        switch (m) {
        case 0: case 1: return y;
        case 2: return lbl_80337AE8;
        case 3: return lbl_80337AEC;
        }
    }
    if (ix == 0) {
    axis:
        {
            register float p asm("fr1") = lbl_80337AF4;
            register float n asm("fr0") = lbl_80337AF0;
            /* Keep both vertical-axis constants loaded before selecting the sign. */
            if (hy < 0) {
                asm("" : : "f"(p));
                p = n;
            }
            return p;
        }
    }
    if (ix == 0x7f800000) {
        if (iy == ix) {
            switch (m) {
            case 0: return lbl_80337AF8;
            case 1: return lbl_80337AFC;
            case 2: return lbl_80337B00;
            case 3: return lbl_80337B04;
            }
        } else {
            switch (m) {
            case 0: return lbl_80337B08;
            case 1: return lbl_80337B0C;
            case 2: return lbl_80337AE8;
            case 3: return lbl_80337AEC;
            }
        }
    }
    if (iy == 0x7f800000) goto axis;
    k = (iy - ix) >> 23;
    if (k > 60) z = lbl_80337B10;
    else if ((hx < 0) & (k < -60)) {
        /* Retain hx until the sign test has consumed it, selecting r9. */
        asm("" : : "r"(hx));
        z = lbl_80337B08;
    } else z = func_801B5A0C(func_801B5CF8(y / x));
    switch (m) {
    case 1: {
        register int word asm("r0");
        union { float f; int i; } sign;
        sign.f = z;
        word = sign.i;
        asm("" : "+r"(word));
        word ^= 0x80000000U;
        sign.i = word;
        z = sign.f;
    }
    /* Fall through to the common result move. */
    case 0: return z;
    case 2: return lbl_80337AE8 - (z - lbl_80337B14);
    default: return (z - lbl_80337B14) - lbl_80337AE8;
    }
}

double func_801B5DF8(double arg, int n)
{
    extern double lbl_80337B38, lbl_80337B40, lbl_80337B48, lbl_80337B50;
    extern double func_801B6934(double x, double y);

    typedef union { double d; unsigned long long u; unsigned int words[2]; } Bits;
    Bits bits;
    register double x asm("fr2") = arg;
    register double copy asm("fr0");
    register Bits input asm("r9");
    register int k asm("r11"), hx asm("r8");
    register int limit asm("r0");
    register int lx asm("r7");
    /* Empty constraints retain the original copies and word-pair lifetimes. */
    asm("" : "+f"(x));
    copy = x;
    asm("" : "+f"(copy));
    bits.d = copy;
    input.u = bits.u;
    asm("" : "+r"(input.u));
    lx = input.words[1];
    asm("" : "+r"(lx), "+r"(input.u));
    hx = input.words[0];
    asm("" : "+r"(lx), "+r"(hx));
    k = (hx & 0x7ff00000) >> 20;
    /* Normalize subnormals before adjusting the binary exponent. */
    if (k == 0) {
        register int test asm("r9");
        limit = hx & 0x7fffffff;
        asm("" : "+r"(limit));
        test = lx | limit;
        if (test == 0) return arg;
        asm("" : : "r"(test));
        x *= lbl_80337B38;
        copy = x;
        asm("" : "+f"(copy));
        bits.d = copy;
        input.u = bits.u;
        asm("" : "+r"(input.u));
        hx = input.words[0];
        asm("" : "+r"(hx));
        k = (hx & 0x7ff00000) >> 20;
        asm("" : "+r"(k) : : "r0");
        limit = -50000;
        k -= 54;
        if (n < limit) return lbl_80337B40*x;
    }
    if (k == 0x7ff) return x+x;
    k = k+n;
    if (k > 0x7fe) return func_801B6934(lbl_80337B48, x)*lbl_80337B48;
    if (k > 0) {
        bits.d = x;
        asm("" : "+r"(k) : "m"(bits));
        k <<= 20;
        asm("" : "+r"(k), "+r"(hx));
        limit = hx & 0x800fffff;
        asm volatile("" : "+r"(limit) : : "memory");
        input.u = bits.u;
        asm("" : "+r"(input.u));
        input.words[0] = limit | k;
        bits.u = input.u;
        asm("" : : "m"(bits));
        copy = bits.d;
        asm("" : "+f"(copy));
        x = copy;
        asm("" : "+f"(x));
        return x;
    }
    /* Preserve signed overflow/underflow through the sign-transfer helper. */
    if (k <= -54) {
        if (n > 50000) return func_801B6934(lbl_80337B48, x)*lbl_80337B48;
        return func_801B6934(lbl_80337B40, x)*lbl_80337B40;
    }
    /* Assemble a normal intermediate, then scale into the subnormal range. */
    k += 54;
    asm volatile("" : "+r"(k), "+f"(x) : : "memory");
    bits.d = x;
    input.u = bits.u;
    asm("" : "+r"(input.u), "+r"(k), "+r"(hx));
    k <<= 20;
    asm("" : "+r"(k), "+r"(hx));
    limit = hx & 0x800fffff;
    asm("" : "+r"(limit));
    input.words[0] = limit | k;
    bits.u = input.u;
    asm("" : : "m"(bits));
    copy = bits.d;
    asm("" : "+f"(copy));
    x = copy;
    asm volatile("" : "+f"(x) : : "memory");
    return x*lbl_80337B50;
}

double func_801B7218(double x)
{
    extern const double lbl_80337CE8, lbl_80337CF0;
    typedef union { double d; unsigned long long u; unsigned int w[2]; } Bits;
    Bits bits;
    register int i0 asm("r10"), j0 asm("r11");
    register unsigned int i1 asm("r6");
    register unsigned int i asm("r5");
    register unsigned int j asm("r9");
    register Bits input asm("r9");
    register double copy asm("fr0") = x;
    /* Empty constraints preserve the original word copies and schedule. */
    asm("" : "+f"(copy));
    input.d = copy;
    asm("" : "+r"(input.u));
    i1 = input.w[1];
    i0 = input.w[0];
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        /* Subunit inputs round to signed zero or negative one. */
        if (j0 < 0) {
            /* The huge addition raises inexact for a fractional input. */
            if (x + lbl_80337CE8 > lbl_80337CF0) {
                if (i0 >= 0) { i1 = 0; i0 = 0; }
                else if (((i0 & 0x7fffffff) | i1) != 0) {
                    i0 = 0xbff00000; i1 = 0;
                }
            }
        } else {
            register int constant asm("r0") = 0x000fffff;
            register unsigned int test asm("r9");
            asm("" : "+r"(constant));
            i = constant >> j0;
            test = i0 & i;
            asm("" : "+r"(test));
            if ((test | i1) == 0) return x;
            if (x + lbl_80337CE8 > lbl_80337CF0) {
                if (i0 < 0) i0 += 0x00100000 >> j0;
                i0 &= ~i;
                i1 = 0;
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400) return x+x;
        else return x;
    } else {
        register int shift asm("r9") = j0-20;
        register unsigned int constant asm("r0");
        asm("" : "+r"(shift));
        constant = 0xffffffffU;
        asm("" : "+r"(constant));
        i = constant >> shift;
        if ((i1 & i) == 0) return x;
        if (x + lbl_80337CE8 > lbl_80337CF0) {
            if (i0 < 0) {
                if (j0 == 20) i0 += 1;
                else {
                    register int increment asm("r11");
                    register int shift asm("r0") = 52-j0;
                    asm("" : "+r"(shift));
                    j = 1U << shift;
                    asm("" : "+r"(j), "+r"(i0));
                    increment = i0+1;
                    asm("" : "+r"(increment));
                    j = i1 + j;
                    {
                        /* Carry from the low word selects the incremented high word. */
                        register unsigned int mask asm("r0") = (j < i1);
                        mask = -mask;
                        mask = ~mask;
                        increment &= ~mask;
                        i1 = j;
                        mask = i0 & mask;
                        asm("" : "+r"(mask));
                        i0 = mask | increment;
                    }
                }
            }
            i1 &= ~i;
        }
    }
    {
        register Bits result asm("r7");
        result.w[0] = i0;
        result.w[1] = i1;
        asm("" : "+r"(result.u));
        bits.u = result.u;
        return bits.d;
    }
}

float func_801B7E04(float x, float y)
{
    union { float f; unsigned int u; } bits;
    unsigned int a, b;
    register unsigned int magnitude asm("r9");
    register unsigned int sign asm("r0");
    register float result asm("fr0");
    /* Reuse one binary32 bit-transfer slot, retaining each input load. */
    bits.f = x;
    asm("" : : "m"(bits));
    a = bits.u;
    bits.f = y;
    asm("" : : "m"(bits));
    b = bits.u;
    magnitude = a & 0x7fffffffU;
    sign = b & 0x80000000U;
    magnitude |= sign;
    /* Empty constraints retain the original integer and return registers. */
    asm("" : "+r"(magnitude));
    bits.u = magnitude;
    result = bits.f;
    asm("" : "+f"(result));
    return result;
}
