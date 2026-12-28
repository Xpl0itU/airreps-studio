/*
 * app_fn_082E5E74 -- S865 stock function at 0x082e5e74.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Pure bit-field extraction
 * from a0 into the record at 0x1424603C, no calls; the
 * return value is the render's final r0 (the three-bit
 * combination also OR-ed into the byte at +13), computed
 * here once as ret.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e5e74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    const uint32_t G = 0x1424603Cu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 10) =
        (uint8_t)((a0 >> 23) & 0x1Fu);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 11) =
        (uint8_t)((a0 >> 19) & 0xFu);
    uint32_t f6 = (a0 >> 3) & 0xFFu;
    uint32_t f3 = (a0 >> 4) & 0xFFu;
    uint32_t f5 = (a0 >> 2) & 0xFFu;
    uint32_t f4 = (a0 >> 1) & 0xFFu;
    uint32_t b12 = (f3 & 0x10u) | (f6 & 8u) | (a0 & 1u) | (f5 & 4u)
                   | (f4 & 2u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 12) = (uint8_t)b12;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 8) =
        (uint16_t)((a0 >> 10) & 0x1FFu);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 4) = a0;
    uint32_t ret = ((a0 >> 5) & 0x10u) | ((a0 >> 7) & 0x40u)
                   | ((a0 >> 6) & 0x20u);
    uint32_t b13 = (f3 & 8u) | ret | (f6 & 4u) | (f5 & 2u) | (f4 & 1u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 13) = (uint8_t)b13;
    return ret;
}
