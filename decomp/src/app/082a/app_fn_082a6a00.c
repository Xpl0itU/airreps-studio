/*
 * app_fn_082A6A00 -- S865 stock function at 0x082a6a00.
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
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a6a00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t t = ext_082abdb2(0x1003u, 9u, a2, a3);
    if (t == 0) return 1;
    ext_08309de0(*(volatile uint16_t *)(uintptr_t)t + t + 6u,
                 0x142423D0u, 8u, a3);
    ext_08309150(a0, 0x142423D0u, 8u, a3);
    ext_082abc2c(t, 0x142423D0u, 8u, a3);
    return 0;
}
