/*
 * app_fn_08308AD0 -- S865 stock function at 0x08308ad0.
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

uint32_t ext_08309010(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08308ad0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t tgt = a1 + 0x44u;
    uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 52);
    if (p != tgt) {
        uint32_t sz = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 56);
        uint32_t n = ext_08309fc0(a0, p, sz << 1, tgt);
        if (n == 0) return 0xFFFFFFFFu;
        /* OC fix (NX R3 F12): stock calls thunk 0x08309DE0
         * (n + sz, n, sz, tgt) at 0x08308B36 between the
         * realloc call and the descriptor stores, copying
         * the first half into the grown second half. */
        ext_08309de0(n + sz, n, sz, tgt);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 52) = n;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 56) = sz << 1;
        *(volatile uint32_t *)(uintptr_t)a1 = n + sz;
        return 0;
    }
    uint32_t v = ext_08309010(a0, 0x400u, a2, tgt);
    if (v == 0) return 0xFFFFFFFFu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 56) = 0x400u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 52) = v;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 1023)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 70);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 1022)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 69);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 1021)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 68);
    *(volatile uint32_t *)(uintptr_t)a1 = v + 0x3FDu;
    return 0;
}
