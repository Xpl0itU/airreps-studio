/*
 * init_buffer_descriptor__082ee9f8 -- S865 stock function at 0x082ee9f8.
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

uint32_t init_buffer_descriptor__082ee9f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    if (a0 == 0 || (a0 & 3u) != 0 || a1 == 0 || (a1 & 3u) != 0)
        return 0u;
    *(volatile uint16_t *)(uintptr_t)a0 = 0xFFFFu;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 2) = 2u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) = a0 + 0x68u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12) = a1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 16) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 20) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 24) = 0u;
    return a0;
}
