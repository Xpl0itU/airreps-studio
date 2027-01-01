/*
 * app_fn_082D5F30 -- S865 stock function at 0x082d5f30.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d5efc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308f30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083091d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309320(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309970(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d5f30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a2; (void)a3;
    uint32_t base = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0402445C
                                           + 32);
    uint32_t n1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 28);
    uint32_t n2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)n1 + 4);
    uint32_t v = *(volatile uint32_t *)((uint8_t *)(uintptr_t)n2 + 4);
    if (v != 0) {
        uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)n1 + 252);
        if (w != v) {
            ext_08309150(v, a1, n2, w);
            uint32_t m1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base
                                                 + 28);
            uint32_t m2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)m1
                                                 + 4);
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)m2 + 4) = 0u;
        }
    }
    uint32_t hw = *(volatile uint16_t *)((uint8_t *)(uintptr_t)0xB0010000u
                                         + 1544);
    uint32_t c1 = a1, c2 = n2;
    if ((0x6004u & hw) == 0) {
        ext_08309970(base, a1, n2, hw);
    } else {
        c2 = 0x6004u;
        uint32_t q = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 28);
        uint32_t r = ext_08309320(q, a1, 0x6004u, hw);
        if (r != 0) {
            uint32_t q2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base
                                                 + 28);
            ext_08308f30(q2, 0u, 0x6004u, hw);
            c1 = 0;
        }
    }
    ext_083091d0(base, c1, c2, hw);
    /* OZ P1-L6 fix (ASM-AUDIT-P1K5 §2.3): stock's main
     * exit tail-calls the finaliser 0x82d5efc (pop.w
     * {r4, lr}, b.w @0x082d5f7c) with r0 = base and
     * r1/r2/r3 = the closing call's arguments; the twin
     * returned base. The finaliser reads r0. */
    return ext_082d5efc(base, c1, c2, hw);
}
