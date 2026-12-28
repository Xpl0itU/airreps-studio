/*
 * advance_wrapping_cursor__081e31bc -- S865 stock function at 0x081e31bc.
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

uint32_t advance_wrapping_cursor__081e31bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t f32 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 32);
    uint32_t f44 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 44);
    uint32_t v;
    if (f32 + a1 >= f44) {
        uint32_t f40 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 40);
        v = f40 + f32 + a1 - f44;
    } else {
        v = f32 + a1;
    }
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 32) = v;
    uint32_t f56 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 56);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 56) = a1 + f56;
    return a0;
}
