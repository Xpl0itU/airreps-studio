/*
 * app_fn_0820E544 -- S865 stock function at 0x0820e544.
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

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820e544(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    if (a0 == 0) return 0u;
    ext_08309260(0x08339484u, 0x06072052u, 1u, a1);
    uint8_t *p = (uint8_t *)(uintptr_t)a0;
    *(volatile uint32_t *)(p + 44) = 0x20u;
    *(volatile uint8_t *)(p + 4) = 3u;
    *(volatile uint32_t *)(p + 8) = 1u;
    *(volatile uint8_t *)(p + 48) = (uint8_t)a1;
    *(volatile uint32_t *)(p + 12) = 0x08310904u;
    *(volatile uint32_t *)(p + 16) = 0u;
    *(volatile uint8_t *)(p + 0) = 0u;
    *(volatile uint8_t *)(p + 20) = 2u;
    *(volatile uint8_t *)(p + 56) = 0u;
    return a0;
}
