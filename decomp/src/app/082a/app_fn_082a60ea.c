/*
 * app_fn_082A60EA -- S865 stock function at 0x082a60ea.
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

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a60ea(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t v = ext_082abdb2(0x0C38u, 2u, a2, a3);
    if (v == 0) return 1;
    uint32_t p = v + *(volatile uint16_t *)(uintptr_t)v;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 6) = 2u;
    ext_08309150(a0, 2u, 2u, p);
    ext_082abc2c(v, 2u, 2u, p);
    return 0;
}
