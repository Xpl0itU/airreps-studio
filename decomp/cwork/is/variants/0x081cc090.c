/*
 * store_value_split_bytes__081cc090 -- S865 stock function at 0x081cc090.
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

uint32_t store_value_split_bytes__081cc090(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    if (a0 > 5u) return a0;
    *(volatile uint8_t *)(uintptr_t)a1 = (uint8_t)(a0 & 1u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 1) = (uint8_t)(a0 >> 1);
    return a0;
}
