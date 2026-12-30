/*
 * app_fn_082F3108 -- S865 stock function at 0x082F3108.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render is fixed-point
 * arithmetic only: mulhi below is its multiply expression
 * verbatim (signed 32x16 product, high word). The a2 == 0
 * path differs from the other in that its first four
 * outputs are the bare products, without the a1 base
 * added. Proof is the fw-opt adjudication of this source
 * (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

static inline uint32_t mulhi(uint32_t x, int32_t h)
{
    return (uint32_t)(((int64_t)(int32_t)x * h) >> 16);
}

uint32_t fn_082f3108(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t c0 = *(volatile uint32_t *)(uintptr_t)0x0833632Cu;
    uint32_t x0 = *(volatile uint32_t *)(uintptr_t)a0;
    uint32_t x60 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 60);
    uint32_t s1 = (uint32_t)((int32_t)mulhi(x0, (int16_t)(c0 >> 16))
        + (int32_t)mulhi(x60, (int16_t)(c0 & 0xFFFFu)));
    uint32_t d1 = mulhi(x0, (int16_t)(c0 & 0xFFFFu))
        - mulhi(x60, (int16_t)(c0 >> 16));
    uint32_t c1 = *(volatile uint32_t *)(uintptr_t)(0x0833632Cu + 4u);
    uint32_t x12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12);
    uint32_t x48 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 48);
    uint32_t s2 = (uint32_t)((int32_t)mulhi(x12, (int16_t)(c1 >> 16))
        + (int32_t)mulhi(x48, (int16_t)(c1 & 0xFFFFu)));
    uint32_t d2 = mulhi(x48, (int16_t)(c1 >> 16))
        - mulhi(x12, (int16_t)(c1 & 0xFFFFu));
    uint32_t c2 = *(volatile uint32_t *)(uintptr_t)(0x0833632Cu + 8u);
    uint32_t x24 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 24);
    uint32_t x36 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 36);
    uint32_t s3 = (uint32_t)((int32_t)mulhi(x24, (int16_t)(c2 >> 16))
        + (int32_t)mulhi(x36, (int16_t)(c2 & 0xFFFFu)));
    uint32_t d3 = mulhi(x24, (int16_t)(c2 & 0xFFFFu))
        - mulhi(x36, (int16_t)(c2 >> 16));
    uint32_t sumd;
    if (a2 != 0) {
        uint32_t t2 = (uint32_t)((int32_t)(uint32_t)((int32_t)s1 >> 1)
            - (int32_t)s2) + (uint32_t)((int32_t)s3 >> 1);
        uint32_t dd = d1 - d3;
        uint32_t m = mulhi(dd, (int16_t)0x6EDA);
        uint32_t u = t2 + (m << 1);
        uint32_t g72 = *(volatile uint32_t *)(uintptr_t)(0x08335C10u + 72u);
        *(volatile uint32_t *)(uintptr_t)a1
            = (uint32_t)((int32_t)*(volatile uint32_t *)(uintptr_t)a1
              + (int32_t)mulhi(u, (int16_t)(g72 >> 16)));
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4)
            = (uint32_t)((int32_t)*(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4)
              + (int32_t)mulhi(u, (int16_t)(g72 & 0xFFFFu)));
        uint32_t w = u - (m << 2);
        uint32_t g76 = *(volatile uint32_t *)(uintptr_t)(0x08335C10u + 76u);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 8)
            = (uint32_t)((int32_t)*(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 8)
              + (int32_t)mulhi(w, (int16_t)(g76 >> 16)));
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 12)
            = (uint32_t)((int32_t)*(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 12)
              + (int32_t)mulhi(w, (int16_t)(g76 & 0xFFFFu)));
        sumd = d1 + d2 + d3;
    } else {
        uint32_t t2 = (uint32_t)((int32_t)(uint32_t)((int32_t)s1 >> 1)
            - (int32_t)s2) + (uint32_t)((int32_t)s3 >> 1);
        uint32_t dd = d1 - d3;
        uint32_t m = mulhi(dd, (int16_t)0x6EDA);
        uint32_t mm = m << 1;
        uint32_t u = mm + t2;
        uint32_t g72 = *(volatile uint32_t *)(uintptr_t)(0x08335C10u + 72u);
        *(volatile uint32_t *)(uintptr_t)a1 = mulhi(u, (int16_t)(g72 >> 16));
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4)
            = mulhi(u, (int16_t)(g72 & 0xFFFFu));
        uint32_t w = t2 - mm;
        uint32_t g76 = *(volatile uint32_t *)(uintptr_t)(0x08335C10u + 76u);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 8)
            = mulhi(w, (int16_t)(g76 >> 16));
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 12)
            = mulhi(w, (int16_t)(g76 & 0xFFFFu));
        sumd = d1 + d2 + d3;
    }
    /* OC fix (NX R3 F24): stock writes the GAINS+0x50
     * (g20) pair at dest+0x10/+0x14 on both paths, from
     * sumd = d1 + d2 + d3: SMLAW accumulate on the a2 != 0
     * path (0x082F31B6/0x082F31BC), SMULW stores on the
     * plain path (0x082F3218/0x082F321C). */
    {
        uint32_t g80 = *(volatile uint32_t *)(uintptr_t)(0x08335C10u + 80u);
        if (a2 != 0) {
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 16)
                = (uint32_t)((int32_t)*(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 16)
                  + (int32_t)mulhi(sumd, (int16_t)(g80 >> 16)));
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 20)
                = (uint32_t)((int32_t)*(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 20)
                  + (int32_t)mulhi(sumd, (int16_t)(g80 & 0xFFFFu)));
        } else {
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 16)
                = mulhi(sumd, (int16_t)(g80 >> 16));
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 20)
                = mulhi(sumd, (int16_t)(g80 & 0xFFFFu));
        }
    }
    uint32_t out = a1 + 0x18u;
    uint32_t t4 = (uint32_t)((int32_t)(uint32_t)((int32_t)d1 >> 1)
        - (int32_t)d2) + (uint32_t)((int32_t)d3 >> 1);
    uint32_t dd2 = s3 - s1;
    uint32_t m2 = mulhi(dd2, (int16_t)0x6EDA);
    uint32_t mm2 = m2 << 1;
    uint32_t u2 = mm2 + t4;
    uint32_t g84 = *(volatile uint32_t *)(uintptr_t)(0x08335C10u + 84u);
    *(volatile uint32_t *)(uintptr_t)out = mulhi(u2, (int16_t)(g84 >> 16));
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)out + 4)
        = mulhi(u2, (int16_t)(g84 & 0xFFFFu));
    uint32_t w2 = mm2 - t4;
    uint32_t g88 = *(volatile uint32_t *)(uintptr_t)(0x08335C10u + 88u);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)out + 8)
        = mulhi(w2, (int16_t)(g88 >> 16));
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)out + 12)
        = mulhi(w2, (int16_t)(g88 & 0xFFFFu));
    uint32_t s3b = s3 + (s1 + s2);
    uint32_t g92 = *(volatile uint32_t *)(uintptr_t)(0x08335C10u + 92u);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)out + 16)
        = mulhi(s3b, (int16_t)(g92 >> 16));
    uint32_t o9 = mulhi(s3b, (int16_t)(g92 & 0xFFFFu));
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)out + 20) = o9;
    return o9;
}
