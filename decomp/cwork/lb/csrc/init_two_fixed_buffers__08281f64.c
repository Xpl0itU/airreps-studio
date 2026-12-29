/*
 * init_two_fixed_buffers__08281f64 -- S865 stock function at 0x08281f64.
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

uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t init_two_fixed_buffers__08281f64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    ext_0828380c(0x14241700u, 0u, 0x198u, a3);
    uint32_t ret = ext_0828380c(0x1424189Cu, 0u, 0xCu, a3);
    *(volatile uint16_t *)(uintptr_t)0x14241700u = 0x9800u;
    *(volatile uint32_t *)(uintptr_t)a0 = 0x14241700u;
    *(volatile uint32_t *)(uintptr_t)a1 = 0x1424189Cu;
    return ret;
}
