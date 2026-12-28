/*
 * app_fn_082D1E44 -- S865 stock function at 0x082d1e44.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d1e44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    const uint32_t s = 0x14242C67u;
    const uint32_t sv = s - 0x13u;
    uint32_t dst = a1 + 2u + *(volatile uint16_t *)(uintptr_t)a1;
    ext_08309de0(dst + 5u, s, 6u, a3);
    uint32_t ret = ext_08309de0(dst + 0x13u, s - 0x12u, 6u, a3);
    uint8_t *d = (uint8_t *)(uintptr_t)dst;
    const uint8_t *sp = (const uint8_t *)(uintptr_t)s;
    const uint8_t *vp = (const uint8_t *)(uintptr_t)sv;
    *(volatile uint8_t *)(d + 4) = *(const volatile uint8_t *)(sp - 1);
    *(volatile uint8_t *)(d + 18) = *(const volatile uint8_t *)(sp - 19);
    *(volatile uint16_t *)(d + 2) = *(const volatile uint8_t *)(sp - 2);
    *(volatile uint8_t *)(d + 11) = *(const volatile uint8_t *)(sp - 12);
    *(volatile uint8_t *)(d + 12) = *(const volatile uint8_t *)(sp - 11);
    *(volatile uint16_t *)(d + 16) = *(const volatile uint16_t *)(vp + 14);
    *(volatile uint8_t *)(d + 15) = *(const volatile uint8_t *)(vp + 11);
    *(volatile uint8_t *)(d + 14) = *(const volatile uint8_t *)(vp + 12);
    *(volatile uint8_t *)(d + 1) = 1u;
    *(volatile uint8_t *)(d + 25) = (uint8_t)a2;
    uint32_t v = (*(const volatile uint8_t *)(vp + 16) & 1u)
                 ? (*(const volatile uint8_t *)(vp + 26) >> 4)
                 : 0xFFu;
    *(volatile uint8_t *)(d + 13) = (uint8_t)v;
    if (*(const volatile uint8_t *)(vp + 9) == 0) return ret;
    uint32_t h0 = *(volatile uint16_t *)(uintptr_t)a0;
    return ext_08309de0(dst + 0x1Au,
                        h0 + a0 + *(const volatile uint8_t *)(vp + 10),
                        a2, a3);
}
