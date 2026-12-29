/*
 * app_fn_08358B58 -- S865 stock function at 0x08358b58.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The entry test is the signed
 * sign test on the sign-extended first byte; the negative
 * exit returns a0, as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08361ef0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836240c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08358b58(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    int32_t s = (int32_t)(*(volatile int8_t *)(uintptr_t)a0);
    if (s < 0)
        return a0;
    uint32_t b3 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 3);
    uint32_t t = ext_0836240c(b3, 2u, 2u, (uint32_t)s);
    if (t == 0)
        return 0;
    uint32_t u = ext_08361ef0(t, a1, 2u, (uint32_t)s);
    uint32_t b0 = *(volatile uint8_t *)(uintptr_t)a0;
    *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)(b0 | ~0x7Fu);
    return u;
}
