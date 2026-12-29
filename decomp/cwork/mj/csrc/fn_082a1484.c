/*
 * app_fn_082A1484 -- S865 stock function at 0x082a1484.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Returns 0 on both paths.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a1484(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t len = *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t end = len + a0;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)end - 3);
    uint32_t t = ext_082d0ab0(b, a1, a2, end);
    uint32_t f = *(volatile uint8_t *)((uint8_t *)(uintptr_t)t + 5);
    if (f == 1)
        ext_082d0d90(t, 0x44u, a0, f);
    else
        ext_08309150(a0, a1, a2, f);
    return 0;
}
