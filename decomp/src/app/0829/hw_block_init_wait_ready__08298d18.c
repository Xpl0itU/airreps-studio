/*
 * hw_block_init_wait_ready__08298d18 -- S865 stock function at 0x08298d18.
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

uint32_t hw_block_init_wait_ready__08298d18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    const uint32_t b = 0xB0000000u;
    *(volatile uint32_t *)(uintptr_t)(b + 4u) = 0x10040u;
    *(volatile uint32_t *)(uintptr_t)(b + 8u) = 0u;
    *(volatile uint32_t *)(uintptr_t)b = 1u;
    while ((*(volatile uint32_t *)(uintptr_t)(b + 16u) & 1u) == 0) {
    }
    *(volatile uint32_t *)(uintptr_t)(b + 256u) = 0u;
    *(volatile uint32_t *)(uintptr_t)(b + 272u) = 1u;
    *(volatile uint32_t *)(uintptr_t)(b + 276u) = 1u;
    return 0x040041E5u;
}
