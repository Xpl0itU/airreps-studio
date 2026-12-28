/*
 * buffer_append_trailer_fields__0829b89c -- S865 stock function at 0x0829b89c.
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

uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t buffer_append_trailer_fields__0829b89c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    uint32_t p = ext_0829b5b2(0xFFu, 0u, 8u, a3);
    if (p == 0) return 0u;
    uint32_t h = *(volatile uint16_t *)(uintptr_t)p;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + h) = 6u;
    uint32_t q = p + h;
    uint32_t b0 = *(volatile uint8_t *)(uintptr_t)a0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 1) = (uint8_t)b0;
    uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 2) = (uint16_t)b2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)q + 4) = a1;
    ext_082d11a0(p, 0u, q, b2);
    return 1u;
}
