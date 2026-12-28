/*
 * init_fixed_struct_links__082d4d18 -- S865 stock function at 0x082d4d18.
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

uint32_t init_fixed_struct_links__082d4d18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    const uint32_t b = 0x04297350u;
    *(volatile uint32_t *)(uintptr_t)(b + 316u) = b + 316u;
    *(volatile uint32_t *)(uintptr_t)(b + 320u) = b + 316u;
    *(volatile uint32_t *)(uintptr_t)(b + 228u) = b + 308u;
    *(volatile uint32_t *)(uintptr_t)(b + 268u) = b + 228u;
    *(volatile uint32_t *)(uintptr_t)(b + 272u) = b + 308u;
    *(volatile uint32_t *)(uintptr_t)(b + 312u) = b + 228u;
    *(volatile uint32_t *)(uintptr_t)(b + 232u) = b + 268u;
    *(volatile uint32_t *)(uintptr_t)(b + 308u) = b + 268u;
    return a0;
}
