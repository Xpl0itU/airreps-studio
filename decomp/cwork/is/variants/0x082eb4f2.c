/*
 * update_two_accumulator_fields__082eb4f2 -- S865 stock function at 0x082eb4f2.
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

uint32_t update_two_accumulator_fields__082eb4f2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t x = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 28);
    uint32_t q = a3 ? (x / a3) : 0u;
    if (a1 == 0) {
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 28)
            = x - q * (a3 - a2);
        return a0;
    }
    uint32_t y = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 32);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 32)
        = (y + x) - q * (a3 - a1);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 28) = q * (a2 - a1);
    return a0;
}
