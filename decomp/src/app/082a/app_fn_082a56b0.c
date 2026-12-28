/*
 * app_fn_082A56B0 -- S865 stock function at 0x082a56b0.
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

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a56b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t p = ext_082abdb2(0x0C09u, 2u, a2, a3);
    if (p == 0)
        return 1;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x142422A4u
                                       + 16);
    uint32_t len = *(volatile uint16_t *)(uintptr_t)p;
    uint32_t end = len + p;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)end + 6) = (uint8_t)b;
    ext_08309150(a0, 2u, b, end);
    ext_082abc2c(p, 2u, b, end);
    return 0;
}
