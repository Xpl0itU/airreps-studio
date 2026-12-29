/*
 * app_fn_0820ECD4 -- S865 stock function at 0x0820ecd4.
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

uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820ecd4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    if (a0 == 0)
        ext_08267e20(0x06072A47u + 0x4Du, 0x06072A47u, 0x112u, a3);
    uint32_t r = ext_08309260(0x08339484u, 0x06072A9Bu, 2u, a0);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 12) = (uint8_t)a1;
    return r;
}
