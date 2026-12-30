/*
 * app_fn_082D4B00 -- S865 stock function at 0x082d4b00.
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

uint32_t ext_082acbd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d4b00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t p = ext_082acbd0(4u, 3u, a2, a3);
    if (p == 0)
        return 0;
    *(volatile uint16_t *)(uintptr_t)p = 12u;
    uint32_t q = p + 12u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 3) = 1u;
    uint32_t inner = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 680);
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)inner;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 4) = (uint16_t)hw;
    return ext_082abc2c(p, 3u, hw, q);
}
