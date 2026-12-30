/*
 * app_fn_082A0C48 -- S865 stock function at 0x082a0c48.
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

uint32_t ext_082d189e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d18d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a0c48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t v = ext_082d189e(b, 3u, a2, a3);
    uint32_t q = (uint32_t)((int32_t)(0x271u * a1) / 1000);
    ext_082d18d0(v, q, a0 + 0x84u, 1000u);
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 132);
    return w != 0 ? 1u : 0u;
}
